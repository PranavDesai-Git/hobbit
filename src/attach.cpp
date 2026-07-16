#include <stdio.h>
#include <stdlib.h>
#include <sys/ptrace.h>
#include <sys/types.h>
#include <sys/user.h>
#include <sys/wait.h>
#include <unistd.h>

int attach(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <PID>\n", argv[0]);
    return 1;
  }

  pid_t target_pid = atoi(argv[1]);
  struct user_regs_struct regs;
  int status;

  if (ptrace(PTRACE_ATTACH, target_pid, NULL, NULL) < 0) {
    perror("ptrace attach failed");
    return 1;
  }
  printf("Attached to process %d. Waiting for it to stop...\n", target_pid);

  if (waitpid(target_pid, &status, 0) < 0) {
    perror("waitpid failed");
    return 1;
  }

  if (WIFSTOPPED(status)) {
    printf("Process stopped successfully.\n");

    if (ptrace(PTRACE_GETREGS, target_pid, NULL, &regs) < 0) {
      perror("ptrace getregs failed");
      return 1;
    }

    printf("Current Instruction Pointer (RIP): 0x%llx\n", regs.rip);
  } else {
    fprintf(stderr, "Process did not stop as expected.\n");
  }

  printf("Detaching from process %d...\n", target_pid);
  if (ptrace(PTRACE_DETACH, target_pid, NULL, NULL) < 0) {
    perror("ptrace detach failed");
    return 1;
  }

  printf("Done.\n");
  return 0;
}
