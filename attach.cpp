#include <stdio.h>
#include <stdlib.h>
#include <sys/ptrace.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/user.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <PID>\n", argv[0]);
        return 1;
    }

    pid_t target_pid = atoi(argv[1]);
    struct user_regs_struct regs;
    int status;

    // 1. Attach to the target process
    if (ptrace(PTRACE_ATTACH, target_pid, NULL, NULL) < 0) {
        perror("ptrace attach failed");
        return 1;
    }
    printf("Attached to process %d. Waiting for it to stop...\n", target_pid);

    // 2. Wait for the tracee to enter the stopped state
    if (waitpid(target_pid, &status, 0) < 0) {
        perror("waitpid failed");
        return 1;
    }

    if (WIFSTOPPED(status)) {
        printf("Process stopped successfully.\n");

        // 3. Read the processor registers
        if (ptrace(PTRACE_GETREGS, target_pid, NULL, &regs) < 0) {
            perror("ptrace getregs failed");
            return 1;
        }

        // Print the Instruction Pointer (RIP on x86_64)
        printf("Current Instruction Pointer (RIP): 0x%llx\n", regs.rip);
    } else {
        fprintf(stderr, "Process did not stop as expected.\n");
    }

    // 4. Detach and let the process continue running
    printf("Detaching from process %d...\n", target_pid);
    if (ptrace(PTRACE_DETACH, target_pid, NULL, NULL) < 0) {
        perror("ptrace detach failed");
        return 1;
    }

    printf("Done.\n");
    return 0;
}
