#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140b9ffa0
// PipboySubMenu::InvalidateData   pipboysubmenu.cpp:39
namespace f4m_140b9ffb0 {
void Value_ObjectInterface_Invoke(char*, char*, uint32_t, const char*, char*, char*, uint8_t);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboySubMenu_InvalidateData(char* arg0)
{
    uint32_t value1 = etMemContextS;
    etMemContextS = 0x44;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    uint32_t value3 = *reinterpret_cast<uint32_t*>((value2 + 0x8));
    char* value4 = *reinterpret_cast<char**>((value2 + 0x10));
    char* value5 = *reinterpret_cast<char**>(value2);
    uint32_t value6 = value3 & 0x8f;
    bool value7 = value6 == 0xA;
    Value_ObjectInterface_Invoke(value5, value4, 0, "InvalidateData", 0, 0, value7);
    etMemContextS = value1;
}
}   // namespace f4m_140b9ffb0

// @f4 0x142a897d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a897e0 {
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
}   // namespace f4m_142a897e0

// @f4 0x142a89800
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a89810 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a89810

// @f4 0x142a89810
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a89820 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a89820()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a89820

// @f4 0x142bcf8b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcf8c0 {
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
void DestroyNiPtrArray_142bcf8c0() {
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
}   // namespace f4m_142bcf8c0
