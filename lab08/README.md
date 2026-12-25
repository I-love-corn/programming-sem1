# DeviceDB (Lab 08, Variant 2)

Modular multi-file binary database for datacenter servers (`Server`).

## Structure
- `include/config.h` — project constants, `STRICT_MODE` profile, `LOG_DEBUG` macro
- `include/server.h`, `src/server.c` — `Server` struct, `IS_OVERLOADED`, `is_overloaded_inline`, table I/O
- `include/storage.h`, `src/storage.c` — binary storage (`fwrite`, `fseek`/`ftell`/`malloc`/`fread`, `rb+`), `g_io_ops`, `s_error_count`
- `include/analysis.h`, `src/analysis.c` — overloaded filter and online server RAM statistics
- `src/main.c` — CLI menu
- `experiments/macro_pitfalls.c` — macro precedence and side-effect experiments
- `Makefile` — incremental and debug builds

## Build
- `make` — release build (`devicedb`)
- `make debug` — debug build (`-DDEBUG -g -O0`)
- `make clean` — remove `build/` and binaries
- `gcc -std=c11 -Wall -Wextra -Iinclude -DSTRICT_MODE src/*.c -o devicedb` — strict CPU threshold (75%)
