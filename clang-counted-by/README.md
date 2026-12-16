# Clang counted_by example

A small checked integer buffer built on a flexible array member annotated with `counted_by` (when the compiler supports it).

Run `make test` for the Unity tests, `make run` for the demo, and `make oob CC=clang` to see the out-of-bounds read get caught.

# Related articles

- [Expressing Pointer Bounds in C with Clang counted_by](https://medium.com/@kasra_mp/clang-counted-by-pointer-bounds-in-c/)
