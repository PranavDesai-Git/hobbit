# HOBBIT
analysis tool for binaries on linux

## Phases
### Phase 1 the profiler

 - [ ] ptrace-attach to a running process on Linux
 - [ ] interrupt it on a timer, walk its stack each tick
 - [ ] DWARF CFI unwinding 
 - [ ] resolve return addresses → function names via the binary's symbol table (ELF parsing, ya basically write a mini nm)

### Phase 2 folded-stack emission

aggregate your samples into frame;frame;frame count lines — this part's easy once phase 1 works, it's just a hashmap of stack-vec → count

### Phase 3 analyzer
display a flame graph
