#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142936b0c
// _onexit   atonexit.c:127
#pragma push_macro("_EXIT_LOCK1")
namespace f4m_142936b1c {
// src: PC_PDB_2019 0x142936b1c
// _onexit (CRT/atonexit.c): registers an exit function. An EXE whose table is not set up (-1) hands it to the CRT
// DLL; otherwise it goes into this module's own encoded onexit table under the exit lock.

typedef int (__cdecl* _onexit_t)(void);
typedef void (__cdecl* _PVFV)(void);

extern "C" __declspec(dllimport) void* __stdcall DecodePointer(void* Ptr);
extern "C" __declspec(dllimport) void* __stdcall EncodePointer(void* Ptr);

extern "C" void __cdecl _lock(int locknum);
extern "C" void __cdecl _unlock(int locknum);
extern "C" _onexit_t __cdecl __dllonexit(_onexit_t func, _PVFV** pbegin, _PVFV** pend);

extern "C" _onexit_t (__cdecl* __imp__onexit)(_onexit_t func);   // the CRT DLL's _onexit

extern "C" _PVFV* onexitbegin_f;   // __onexitbegin (encoded)
extern "C" _PVFV* onexitend_f;   // __onexitend (encoded)

#define _EXIT_LOCK1 8

extern "C" _onexit_t __cdecl _onexit(_onexit_t func)
{
    _PVFV* onexitbegin;
    _PVFV* onexitend;
    _onexit_t retval;

    onexitbegin = (_PVFV*)DecodePointer(onexitbegin_f);

    if (onexitbegin == (_PVFV*)-1)
    {
        /* EXE */
        return __imp__onexit(func);
    }

    _lock(_EXIT_LOCK1);

    __try
    {
        onexitbegin = (_PVFV*)DecodePointer(onexitbegin_f);
        onexitend = (_PVFV*)DecodePointer(onexitend_f);

        retval = __dllonexit((_onexit_t)EncodePointer(func), &onexitbegin, &onexitend);

        onexitbegin_f = (_PVFV*)EncodePointer(onexitbegin);
        onexitend_f = (_PVFV*)EncodePointer(onexitend);
    }
    __finally
    {
        _unlock(_EXIT_LOCK1);
    }

    return retval;
}
}   // namespace f4m_142936b1c
#pragma pop_macro("_EXIT_LOCK1")

// @f4 0x142936bbc
// atexit   atonexit.c:174
namespace f4m_142936bcc {
typedef int (__cdecl* _onexit_t)();

// _onexit  src: reasoned (the CRT's exit-function list)
_onexit_t __cdecl onexit_f(_onexit_t function);

// Registers a function to run at exit; 0 on success, -1 on failure.  src: Microsoft CRT (atexit.c)
int __cdecl atexit(void (__cdecl* function)())
{
    return (onexit_f((_onexit_t)function) == 0) ? -1 : 0;
}
}   // namespace f4m_142936bcc
