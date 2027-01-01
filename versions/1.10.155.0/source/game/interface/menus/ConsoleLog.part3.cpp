#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include <stdarg.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x141262e80
// ConsoleLog::PrintLine   consolelog.cpp:113
namespace f4m_141262e90 {
void ConsoleLog_Print(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of ConsoleLog_Print: it packs its arguments into a va_list and forwards them).
void ConsoleLog_PrintLine(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    ConsoleLog_Print(target, format, args);
    va_end(args);
}
}   // namespace f4m_141262e90

// @f4 0x141262eb0
// ConsoleLog::Print   consolelog.cpp:124
namespace f4m_141262ec0 {
extern "C" __declspec(dllimport) int vsprintf(char* buffer, const char* format, va_list arguments);

struct Log;

extern __declspec(thread) int32_t etMemContextS;
void ConsoleLog_AddString(Log* log, const char* text);

struct AllocationScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void ConsoleLog_Print(Log* log, const char* format, va_list arguments)
{
    AllocationScope scope;
    scope.Enter(0x42);
    char message[4096];
    int count = vsprintf(message, format, arguments);
    if (count > 0)
    {
        message[count] = '\n';
        message[count + 1] = '\0';
        ConsoleLog_AddString(log, message);
    }
    scope.Leave();
}
}   // namespace f4m_141262ec0

// @f4 0x142ac7680
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac7690 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ac7690

// @f4 0x142ac76b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac76c0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac76c0

// @f4 0x142ac76c0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142ac76d0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac76d0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ac76d0

// @f4 0x142ac7730
// `dynamic initializer for 'AddStringLock''   consolelog.cpp:137
namespace f4m_142ac7740 {
extern int DAT_145adb544;

void init_AddStringLock()
{
    DAT_145adb544 = 0;
}
}   // namespace f4m_142ac7740

// @f4 0x142bf0e80
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf0e90 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bf0e90() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bf0e90
