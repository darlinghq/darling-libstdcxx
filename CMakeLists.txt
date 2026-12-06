project(darling-libstdcxx)

add_compile_options(
	-nostdinc
	-nostdinc++
	-w
	-std=c++14
)

include_directories(BEFORE
	${CMAKE_CURRENT_SOURCE_DIR}/include/c++/4.2.1
	${CMAKE_CURRENT_SOURCE_DIR}/include/c++/4.2.1/backward
)

add_definitions(
	-DBUILDING_LIBSTDCXX
	-D_LIBCPPABI_VERSION=1
)

set(libstdcxx_sources
	src/allocator-inst.cc
	src/atomicity.cc
	src/basic_file.cc
	src/bitmap_allocator.cc
	src/c++locale.cc
	src/codecvt.cc
	src/codecvt_members.cc
	src/collate_members.cc
	src/compatibility.cc
	src/compatibility-ldbl.cc
	src/complex_io.cc
	src/concept-inst.cc
	src/ctype.cc
	src/ctype_members.cc
	src/debug.cc
	src/debug_list.cc
	src/del_op.cc
	src/del_opnt.cc
	src/del_opv.cc
	src/del_opvnt.cc
	src/eh_exception.cc
	src/eh_terminate.cc
	src/ext-inst.cc
	src/fstream-inst.cc
	src/functexcept.cc
	src/globals_io.cc
	src/ios.cc
	src/ios_failure.cc
	src/ios_init.cc
	src/ios_locale.cc
	src/ios-inst.cc
	src/iostream-inst.cc
	src/istream.cc
	src/istream-inst.cc
	src/limits.cc
	src/list.cc
	src/locale.cc
	src/locale_facets.cc
	src/locale_init.cc
	src/locale-inst.cc
	src/localename.cc
	src/messages_members.cc
	src/misc-inst.cc
	src/monetary_members.cc
	src/mt_allocator.cc
	src/new_handler.cc
	src/new_op.cc
	src/new_opnt.cc
	src/new_opv.cc
	src/new_opvnt.cc
	src/numeric_members.cc
	src/ostream-inst.cc
	src/pool_allocator.cc
	src/sstream-inst.cc
	src/stdexcept.cc
	src/streambuf.cc
	src/streambuf-inst.cc
	src/string-inst.cc
	src/strstream.cc
	src/time_members.cc
	src/tinfo.cc
	src/tree.cc
	src/valarray-inst.cc
	src/wlocale-inst.cc
	src/wstring-inst.cc
)

set_property(SOURCE src/concept-inst.cc APPEND_STRING
	PROPERTY COMPILE_DEFINITIONS
		"_GLIBCXX_CONCEPT_CHECKS"
)

set(DYLIB_INSTALL_NAME "/usr/lib/libstdc++.6.dylib")
set(DYLIB_COMPAT_VERSION "7.0.0")
set(DYLIB_CURRENT_VERSION "104.1.0")

add_darling_library(stdcxx SHARED ${libstdcxx_sources})
make_fat(stdcxx)
target_link_libraries(stdcxx PRIVATE system cxxabi)
set_target_properties(stdcxx PROPERTIES
	OUTPUT_NAME "stdc++.6"
)
set_property(TARGET stdcxx APPEND_STRING
	PROPERTY LINK_FLAGS 
		" -Wl,-force_symbols_not_weak_list,${CMAKE_CURRENT_SOURCE_DIR}/exports/notweak.exp -Wl,-force_symbols_weak_list,${CMAKE_CURRENT_SOURCE_DIR}/exports/weak.exp -Wl,-reexport_library,${CMAKE_BINARY_DIR}/src/external/libcxxabi/libc++abi.dylib "
)
add_dependencies(stdcxx cxxabi)

install(TARGETS stdcxx DESTINATION libexec/darling/usr/lib)

# The ppc slices (opt-in, see cmake/darling_ppc.cmake):
#  - /usr/lib/libstdc++.6.dylib, for programs of Mac OS X 10.4 and 10.5, is built from the sources above
#    (Apple's libstdc++ 4.2.1), like the other slices. It has no exception and type information support of its own
#    (the x86 slices re-export libc++abi for that), so it takes it from the toolchain's runtime below.
#  - The C++ runtime of the GCC 16.2.0 toolchain (libstdc++ with libsupc++, and libgcc_s) is what the ppc C++ code
#    of the tree is compiled against. It is installed under private names, which do not clash with the library
#    above: /usr/lib/darling/libdarling_stdcxx.6.dylib and /usr/lib/darling/libdarling_gcc_s.1.dylib.
#    See GCC-RUNTIME-LICENSE.md.
if (DARLING_PPC)
	darling_ppc_prebuilt_library(gcc_s_private libgcc_s.1.1.dylib
		INSTALL_NAME /usr/lib/darling/libdarling_gcc_s.1.dylib)
	darling_ppc_prebuilt_library(gcc_stdcxx libstdc++.6.dylib
		INSTALL_NAME /usr/lib/darling/libdarling_stdcxx.6.dylib
		CHANGE @executable_path/libgcc_s.1.1.dylib /usr/lib/darling/libdarling_gcc_s.1.dylib
			@executable_path/libstdc++.6.dylib /usr/lib/darling/libdarling_stdcxx.6.dylib
			# the GCC runtime of the toolchain is the libgcc_s.1.1 library: it is also what the older name stands for
			/usr/lib/libgcc_s.1.dylib /usr/lib/darling/libdarling_gcc_s.1.dylib)
	add_custom_target(gcc_runtime_private_ppc_all ALL DEPENDS gcc_s_private_ppc gcc_stdcxx_ppc)
	# under their install names, which are not the names of the toolchain's files
	install(FILES "$<TARGET_PROPERTY:gcc_s_private_ppc,PPC_FILE>" DESTINATION libexec/darling/usr/lib/darling
		RENAME libdarling_gcc_s.1.dylib)
	install(FILES "$<TARGET_PROPERTY:gcc_stdcxx_ppc,PPC_FILE>" DESTINATION libexec/darling/usr/lib/darling
		RENAME libdarling_stdcxx.6.dylib)
	install(FILES GCC-RUNTIME-LICENSE.md DESTINATION libexec/darling/usr/share/licenses/gcc-runtime)

	# programs of Mac OS X 10.4 and 10.5 link /usr/lib/libgcc_s.1.dylib directly
	darling_ppc_library(gcc_s_1
		SOURCES ppc-shim/libgcc_s_shim.c
		INSTALL_NAME /usr/lib/libgcc_s.1.dylib
		OUTPUT_NAME libgcc_s.1.dylib
		LIBRARIES system launch system_notify system_asl system_dnssd system_kernel system_c system_malloc system_pthread
			platform system_dyld compiler_rt macho keymgr unwind system_m system_blocks system_info system_coreservices
		REEXPORT gcc_s_private)
	add_custom_target(gcc_s_1_ppc_all ALL DEPENDS gcc_s_1_ppc)
	install(FILES "$<TARGET_PROPERTY:gcc_s_1_ppc,PPC_FILE>" DESTINATION libexec/darling/usr/lib)

	set(DARLING_PPC_OWN_CXX_RUNTIME TRUE)
	darling_ppc_library(stdcxx
		SOURCES ${libstdcxx_sources}
		INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/include/c++/4.2.1 ${CMAKE_CURRENT_SOURCE_DIR}/include/c++/4.2.1/backward
		INSTALL_NAME /usr/lib/libstdc++.6.dylib
		COMPATIBILITY_VERSION 7.0.0
		CURRENT_VERSION 104.1.0
		OUTPUT_NAME libstdc++.6.dylib
		LIBRARIES system launch system_notify system_asl system_dnssd system_kernel system_c system_malloc system_pthread
			platform system_dyld compiler_rt macho keymgr unwind system_m system_blocks system_info system_coreservices
			gcc_s_private iconv charset
		# what libc++abi is for the other slices: exceptions, type information, std::exception and the like
		REEXPORT gcc_stdcxx
		# the unwinder (_Unwind_*) is not in the toolchain's libgcc_s but in libunwind, which hides it from a 10.5 link
		ALLOW_UNDEFINED)
	darling_ppc_merge(stdcxx stdcxx)
	set(DARLING_PPC_OWN_CXX_RUNTIME FALSE)
endif ()
