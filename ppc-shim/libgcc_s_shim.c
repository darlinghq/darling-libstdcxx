/*
 * Copyright (C) 2026 Lubos Dolezel
 *
 * /usr/lib/libgcc_s.1.dylib of the ppc slice. It re-exports the GCC runtime of the toolchain, which is installed under
 * a private name, so that programs that link libgcc_s.1 directly bind to it.
 *
 * On Mac OS X 10.4 and 10.5 libgcc_s.1 was also the unwinder: a C++ program of that time binds _Unwind_Resume and the
 * other _Unwind_* functions to it. The unwinder is libunwind now (in libSystem, as from 10.6), which hides these
 * names from a link for 10.4 and 10.5 so that such a link takes them from libgcc_s. So libgcc_s.1 exports them itself:
 * each one calls libunwind's function of the same name, which it finds when it is first called.
 */

#include <dlfcn.h>
#include <stddef.h>
#include <stdint.h>

struct _Unwind_Context;
struct _Unwind_Exception;
typedef int _Unwind_Reason_Code;
typedef int _Unwind_Action;
typedef uintptr_t _Unwind_Word;
typedef uintptr_t _Unwind_Ptr;
typedef _Unwind_Reason_Code (*_Unwind_Stop_Fn)(int, _Unwind_Action, uint64_t, struct _Unwind_Exception*,
	struct _Unwind_Context*, void*);
typedef _Unwind_Reason_Code (*_Unwind_Trace_Fn)(struct _Unwind_Context*, void*);

// libunwind's function `name`
static void* unwinder(const char* name)
{
	static void* libunwind;
	if (libunwind == NULL)
		libunwind = dlopen("/usr/lib/system/libunwind.dylib", RTLD_LAZY | RTLD_LOCAL);
	return libunwind != NULL ? dlsym(libunwind, name) : NULL;
}

// Defines `name` with its parameters, calling libunwind's function through a pointer that is looked up once (every
// thread that finds it unset writes the same value)
#define TARGET(type, name, params) \
	static type (*target) params; \
	if (target == NULL) \
		target = (type (*) params) unwinder(#name);
#define FORWARD(type, name, params, args) \
	type name params \
	{ \
		TARGET(type, name, params) \
		return target args; \
	}
#define FORWARD_VOID(name, params, args) \
	void name params \
	{ \
		TARGET(void, name, params) \
		target args; \
	}

FORWARD(_Unwind_Reason_Code, _Unwind_RaiseException, (struct _Unwind_Exception* e), (e))
FORWARD_VOID(_Unwind_Resume, (struct _Unwind_Exception* e), (e))
FORWARD(_Unwind_Reason_Code, _Unwind_Resume_or_Rethrow, (struct _Unwind_Exception* e), (e))
FORWARD(_Unwind_Reason_Code, _Unwind_ForcedUnwind, (struct _Unwind_Exception* e, _Unwind_Stop_Fn stop, void* arg),
	(e, stop, arg))
FORWARD_VOID(_Unwind_DeleteException, (struct _Unwind_Exception* e), (e))
FORWARD(_Unwind_Reason_Code, _Unwind_Backtrace, (_Unwind_Trace_Fn trace, void* arg), (trace, arg))
FORWARD(_Unwind_Word, _Unwind_GetGR, (struct _Unwind_Context* c, int index), (c, index))
FORWARD_VOID(_Unwind_SetGR, (struct _Unwind_Context* c, int index, _Unwind_Word value), (c, index, value))
FORWARD(_Unwind_Ptr, _Unwind_GetIP, (struct _Unwind_Context* c), (c))
FORWARD(_Unwind_Ptr, _Unwind_GetIPInfo, (struct _Unwind_Context* c, int* before), (c, before))
FORWARD_VOID(_Unwind_SetIP, (struct _Unwind_Context* c, _Unwind_Ptr value), (c, value))
FORWARD(_Unwind_Word, _Unwind_GetCFA, (struct _Unwind_Context* c), (c))
FORWARD(void*, _Unwind_GetLanguageSpecificData, (struct _Unwind_Context* c), (c))
FORWARD(_Unwind_Ptr, _Unwind_GetRegionStart, (struct _Unwind_Context* c), (c))
FORWARD(_Unwind_Ptr, _Unwind_GetDataRelBase, (struct _Unwind_Context* c), (c))
FORWARD(_Unwind_Ptr, _Unwind_GetTextRelBase, (struct _Unwind_Context* c), (c))
FORWARD(void*, _Unwind_FindEnclosingFunction, (void* pc), (pc))
FORWARD(const void*, _Unwind_Find_FDE, (const void* pc, void* bases), (pc, bases))
FORWARD_VOID(__register_frame, (const void* fde), (fde))
FORWARD_VOID(__deregister_frame, (const void* fde), (fde))
