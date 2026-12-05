# GCC runtime libraries (ppc)

`/usr/lib/darling/libdarling_stdcxx.6.dylib` and `/usr/lib/darling/libdarling_gcc_s.1.dylib` (the C++ runtime of the ppc
code of the tree, which the ppc slice of `/usr/lib/libstdc++.6.dylib` also re-exports for exceptions and type information) are the ppc
libraries of the GCC 16.2.0 powerpc-apple-darwin8 cross toolchain, unmodified except for their install names
and the paths of their dependencies (`install_name_tool`).

GCC 16.2.0 is free software, licensed under the GNU General Public License version 3 or later, with the
**GCC Runtime Library Exception** (version 3.1) for these runtime libraries: programs that use them are not
subject to the GPL because of it. The source of the GCC release is available from
https://ftp.gnu.org/gnu/gcc/gcc-16.2.0/ (libstdc++-v3 and libgcc directories); the texts of the licence and
of the exception are in that source (COPYING3, COPYING.RUNTIME).

The libraries of the other slices (this directory) are not these.
