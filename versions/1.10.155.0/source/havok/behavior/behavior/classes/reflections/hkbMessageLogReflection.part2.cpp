#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9870
// finishLoadedObjecthkbMessageLog   hkbmessagelogreflection.cpp:65
namespace f4m_141de9880 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbMessageLog_f() {
}
}   // namespace f4m_141de9880

// @f4 0x141de9880
// cleanupLoadedObjecthkbMessageLog   hkbmessagelogreflection.cpp:71
namespace f4m_141de9890 {
void hkbMessageLog_dtor();

void cleanupLoadedObjecthkbMessageLog_f(void)
{
    hkbMessageLog_dtor();
    return;
}
}   // namespace f4m_141de9890

// @f4 0x141de9890
// hkbMessageLog::hkbMessageLog   hkbmessagelog.h:48
namespace f4m_141de98a0 {
struct Obj_141de98a0
{
    void* hkbMessageLog_ctor();
};

void* Obj_141de98a0::hkbMessageLog_ctor()
{
    return this;
}
}   // namespace f4m_141de98a0

// @f4 0x141de98f0
// hkbMessageLog::`scalar deleting destructor'
namespace f4m_141de9900 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbMessageLog_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141de9900(void* self, uint32_t flags) {
    hkbMessageLog_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141de9900

// @f4 0x142b018e0
// `dynamic initializer for 'hkbMessageLogClass''   hkbmessagelogreflection.cpp:55
namespace f4m_142b018f0 {
extern unsigned char hkbMessageLog_Members[];
extern unsigned char hkbMessageLogClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbMessageLogClass()
{
    hkClass_ctor(hkbMessageLogClass_f, "hkbMessageLog", 0, 16, 0, 0, 0, 0, hkbMessageLog_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b018f0
