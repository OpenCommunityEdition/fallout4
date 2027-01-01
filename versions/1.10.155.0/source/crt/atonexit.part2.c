#include "f4_common.h"


// @f4 0x142936abc
// __atonexitinit   atonexit.c:63
namespace f4m_142936acc {
typedef void (__cdecl* _PVFV)(void);

extern "C" __declspec(dllimport) void* __cdecl _calloc_crt(size_t count, size_t size);
extern "C" __declspec(dllimport) void* __stdcall EncodePointer(void* ptr);

extern _PVFV* onexitbegin_f;   // __onexitbegin (encoded)
extern _PVFV* onexitend;   // __onexitend (encoded)

// src: reasoned name unknown; kept as the placeholder (the CRT's __atonexitinit: sets up the atexit table)
int atonexitinit()
{
    _PVFV* onexitbegin;

    if (onexitbegin_f != 0)
        return 0;

    onexitbegin = (_PVFV*)_calloc_crt(32, sizeof(_PVFV));
    onexitend = onexitbegin_f = (_PVFV*)EncodePointer(onexitbegin);

    if (onexitbegin == 0)
        return 24;

    *onexitbegin = (_PVFV)0;
    return 0;
}
}   // namespace f4m_142936acc
