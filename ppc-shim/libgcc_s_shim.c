/*
 * Copyright (C) 2026 Lubos Dolezel
 *
 * /usr/lib/libgcc_s.1.dylib of the ppc slice has no code of its own: it re-exports the GCC runtime of the
 * toolchain, which is installed under a private name, so that programs that link libgcc_s.1 directly bind to it.
 */
int __darling_libgcc_s_shim;
