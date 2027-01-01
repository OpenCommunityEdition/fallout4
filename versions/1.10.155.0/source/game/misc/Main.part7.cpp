#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>

// @f4 0x140d40770
// `anonymous namespace'::ShaderError   main.cpp:2675
namespace f4m_140d40780 {
extern "C" void* TESObjectREFR_FindReferenceFor3D(void* self);
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char* dest, size_t size, const char* src);

struct Obj_140d40780 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct RefCounted_140d40780 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void ShaderError_f(char* buffer, void* arg)
{
    if (arg == nullptr) {
        return;
    }
    Obj_140d40780* obj = static_cast<Obj_140d40780*>(TESObjectREFR_FindReferenceFor3D(arg));
    if (obj != nullptr) {
        _InterlockedIncrement(&obj->refCount);
        void** vtbl = *reinterpret_cast<void***>(obj);
        const char* s1 = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(obj);
        if (s1 != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(obj);
            const char* s2 = reinterpret_cast<const char*(*)(void*)>(vtbl2[0x3a])(obj);
            char local[0x100];
            BSsprintf(local, 0xff, "%s :: %s", s2, buffer);
            strcat_s(local, 0xff, buffer);
        }
        RefCounted_140d40780* rc = reinterpret_cast<RefCounted_140d40780*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl3 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl3[1])(rc);
        }
    }
}
}   // namespace f4m_140d40780
