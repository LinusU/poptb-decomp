# Masked list byte lookup blocker

Status: **blocked; no reconstruction committed**.

`FUNC-00001A40` at `0x00001a40` is a 67-byte masked list lookup. It zero-extends byte argument `index`, loads a node pointer from `slots[index]` relative to `ecx`, and initializes the selected-node result to zero. In the loop it reloads byte argument `mask` from the stack, reads the node type byte, computes `masked=type&mask`, records the node when `type==masked`, stops when `masked==mask`, advances through `node+4`, and finally returns zero or byte `+1` of the selected node.

Readable C++ now reproduces the exact frame, exact control-flow layout, exact node/result allocation, exact terminal blocks, and 62 of 67 bytes. The remaining five bytes are a register-allocation rotation inside the loop:

- reference: reload `mask` into `dl` each iteration, keep node byte in `bl`, copy it to `cl`, use `and cl,dl`, compare `bl,cl`, then `cl,dl`;
- closest probe: hoist `mask` into `cl`, keep node byte in `bl`, copy it to `dl`, use `and dl,cl`, compare `bl,dl`, then `dl,cl`.

Negative results preserved in `build/next-small/gmx*.c`, `gmv*.c`, `gma*.c`, `gmp*.c`, `gml*.c`, `gmr*.c`, and `gmcombined.c` include:

- reusing the index variable as the result slot fixes the reference's `esi` node / `eax` selected-node allocation;
- separate type/masked declarations fix the node byte's `ebx` allocation;
- loop forms (`while`, `for`, guarded `do`, and explicit infinite loop) canonicalize to the same hoisted form;
- `register` hints are ignored;
- taking the address of the mask can force stack reloads but then MSVC uses direct memory operands, frees `ecx` for the node, and loses the separate masked-byte copy;
- `/O1` disables the hoisting but changes the node allocation, memory operands, frame shape, and terminal layout;
- compiling the adjacent list search and vector-add functions in the same translation unit changes the masked expression shape but not the key hoisting/allocation rotation.

The useful probe formulation should be resumed rather than restarted. No nonmatching source was added under `src/reconstructed/`.
