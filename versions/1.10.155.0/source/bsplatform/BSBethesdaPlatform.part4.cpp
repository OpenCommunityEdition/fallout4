#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"
#include <memory>
#include <map>
#include "BSSpinLock.h"
#include <Windows.h>
#include <type_traits>
#include <stdarg.h>
#include <stdio.h>
#include <emmintrin.h>
#include <windows.h>

// @f4 0x142576c00
// BSPlatform::BSBethesdaPlatform::HandleFirstPartyUserSignedIn   bsbethesdaplatform.cpp:3782
namespace f4m_142576c10 {
extern uint8_t DAT_143038630;
void* BSPlatform_LogLocalOnlyMessage(void*);

void* BSPlatform_BSBethesdaPlatform_HandleFirstPartyUserSignedIn(void) {
    return BSPlatform_LogLocalOnlyMessage(&DAT_143038630);
}
}   // namespace f4m_142576c10

// @f4 0x142576c20
// BSPlatform::BSBethesdaPlatform::HandleFirstPartyUserSignedOut   bsbethesdaplatform.cpp:3794
namespace f4m_142576c30 {
extern uint8_t DAT_143038680;
void* BSPlatform_LogLocalOnlyMessage(void*);

void* BSPlatform_BSBethesdaPlatform_HandleFirstPartyUserSignedOut(void) {
    return BSPlatform_LogLocalOnlyMessage(&DAT_143038680);
}
}   // namespace f4m_142576c30

// @f4 0x142576c40
// BSPlatform::BSBethesdaPlatform::HandleAppConstrained   bsbethesdaplatform.cpp:3812
namespace f4m_142576c50 {
extern "C" void BSPlatform_LogLocalOnlyMessage(void* self);
extern "C" void BSPlatform_BSBizIntEventManager_HandleAppConstrained(void* self, uint8_t flag);
extern "C" void* DAT_1430386c8;

extern "C" void BSPlatform_BSBethesdaPlatform_HandleAppConstrained(void* self, uint8_t flag)
{
    uint8_t saved = flag;
    BSPlatform_LogLocalOnlyMessage(&DAT_1430386c8);
    BSPlatform_BSBizIntEventManager_HandleAppConstrained(reinterpret_cast<uint8_t*>(self) + 0xC0, saved);
}
}   // namespace f4m_142576c50

// @f4 0x142576c80
// BSPlatform::BSBethesdaPlatform::SubmitBizIntClientTrackingEvent   bsbethesdaplatform.cpp:3823
namespace f4m_142576c90 {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
};

void BSPlatform_BSBizIntEventManager_HandleClientTrackingEvent(void*);

void BSPlatform_BSBethesdaPlatform_SubmitBizIntClientTrackingEvent(Object* apArg1)
{
    BSPlatform_BSBizIntEventManager_HandleClientTrackingEvent(&apArg1->mc0);
}
}   // namespace f4m_142576c90

// @f4 0x142576ca0
// BSPlatform::BSBethesdaPlatform::LogClientErrorToBNet   bsbethesdaplatform.cpp:3468
namespace f4m_142576cb0 {
namespace BSPlatform
{
    struct Pair50 { Pair50() throw() : v(_mm_setzero_si128()) {} __m128i v; };
    struct BSErrorLogInfo
    {
        BSErrorLogInfo(uint32_t k, uint32_t m, int64_t p0, int64_t p1) throw()
            : kind(k), module(m), a10(0), a18(0), a20(0), a28(0), a30(0), a38(0), param0(p0), param1(p1), a60(0)
        {
        }
        uint32_t kind;          // 0x00
        uint64_t module;         // 0x08
        uint32_t a10;           // 0x10
        uint64_t a18;
        uint64_t a20;
        uint64_t a28;
        uint32_t a30;           // 0x30
        uint64_t a38;
        int64_t param0;         // 0x40
        int64_t param1;         // 0x48
        Pair50 a50;        // 0x50
        uint64_t a60;           // 0x60
    };

    void LogErrorToBNet(const BSErrorLogInfo& info, const char* message);

    namespace Logger
    {
        enum ClientModule { ClientModule_None };
    }

    class BSBethesdaPlatform
    {
    public:
        static void LogClientErrorToBNet(Logger::ClientModule aeClientModule, __int64 aParam0, __int64 aParam1, const char* apFormat, ...);
    };
}

// src: PC_PDB_2019 0x142576cb0
void BSPlatform::BSBethesdaPlatform::LogClientErrorToBNet(Logger::ClientModule aeClientModule, __int64 aParam0, __int64 aParam1, const char* apFormat, ...)
{
    char szBuffer[0x400] = { 0 };
    va_list args;
    va_start(args, apFormat);
    vsprintf_s(szBuffer, sizeof(szBuffer), apFormat, args);
    va_end(args);

    BSErrorLogInfo logErrorInfo(0x63, aeClientModule, aParam0, aParam1);
    LogErrorToBNet(logErrorInfo, szBuffer);
}
}   // namespace f4m_142576cb0
