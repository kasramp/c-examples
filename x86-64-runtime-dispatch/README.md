# x86-64 Runtime Dispatch

A float dot product with a scalar and an AVX2 variant. `dot()` picks one at runtime with `__builtin_cpu_supports`.

Run `make test` for the Unity tests, `make run` for the demo and `make asm` to compile the loop with `-march=x86-64-v3`.

# Related articles

- [x86-64 Microarchitecture Levels in GCC and Runtime CPU Dispatch](https://medium.com/@kasra_mp/x86-64-microarchitecture-levels-gcc-runtime-dispatch/)
