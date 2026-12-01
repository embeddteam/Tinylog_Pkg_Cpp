# tinylog examples

Small standalone programs that show the public API of the header-only
`tinylog` library.

| File | Shows |
| --- | --- |
| `hello.cpp` | `tinylog::print` / `tinylog::println`, `{}` fields, escaped braces |
| `format_n.cpp` | `tinylog::format_n` into a buffer, measuring and truncation |
| `fmt_literal.cpp` | reusable `_fmt` format tags |
| `macros.cpp` | `TINYLOG_PRINT`, `TINYLOG_PRINTLN`, `TINYLOG_FORMAT_N` |

## Building

Examples are built when `TINYLOG_BUILD_EXAMPLES` is `ON` (the default at the
repository root).

```sh
cmake -S . -B build -DTINYLOG_BUILD_EXAMPLES=ON
cmake --build build --target tinylog_examples
```

That aggregate target builds every example; individual targets are named
`tinylog_example_<name>` (for example `tinylog_example_hello`). The executables
are written to `<build-dir>/examples/`.
