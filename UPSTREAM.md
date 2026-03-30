# miniaudio upstream

- Repository: `https://github.com/mackron/miniaudio`
- Vendored commit: `9634bedb5b5a2ca38c1ee7108a9358a4e233f14d`
- Version: `0.11.25`

Notes:
- The Chemical module vendors the upstream single-file implementation inside [`upstream`](./upstream).
- The binding uses a small static C shim in [`shim/chem_miniaudio.c`](./shim/chem_miniaudio.c) to keep the Chemical FFI narrow and stable.
