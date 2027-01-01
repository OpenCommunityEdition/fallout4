#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x140a0de50
// HUDActorValueMeterBase::ProcessHUDMessage   hudactorvaluemeterbase.cpp:126
namespace f4m_140a0de60 {
extern const void* HUDCRC32_HDT_HIDE_METER;
extern const void* HUDCRC32_HDT_REFRESH_METERS;
extern const void* HUDCRC32_HDT_FLASH_METER;
struct FormLike { char unk00[0x14]; unsigned int m_id; };
class HUDDataBase { public: void* vtbl; char unk08[0x10]; const void* MessageType; int eClassType; char unk24[0x1c]; unsigned int m_value; };
class HUDMeter
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void SetFlag(bool b);
    virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d();
    virtual FormLike* GetForm();
protected:
    virtual bool ProcessHUDMessage(const HUDDataBase& d);
public:
    char unk08[0x318];
    float m_pct;
};
class HUDActorValueMeterBase : public HUDMeter
{
protected:
    void BeginFlashingMeterBar();
    virtual bool ProcessHUDMessage(const HUDDataBase& d);
};
// src: PC_PDB_2019 0x140a0de60
bool HUDActorValueMeterBase::ProcessHUDMessage(const HUDDataBase& d)
{
    bool r = HUDMeter::ProcessHUDMessage(d);
    if (!r && d.eClassType == 1)
    {
        FormLike* f = GetForm();
        unsigned int val = d.m_value;
        if (val == f->m_id || d.MessageType == HUDCRC32_HDT_HIDE_METER || d.MessageType == HUDCRC32_HDT_REFRESH_METERS)
        {
            if (d.MessageType == HUDCRC32_HDT_HIDE_METER)
            {
                m_pct = (float)(unsigned long long)val;
            }
            else if (d.MessageType == HUDCRC32_HDT_FLASH_METER)
            {
                BeginFlashingMeterBar();
                r = true;
            }
            else if (d.MessageType == HUDCRC32_HDT_REFRESH_METERS)
            {
                SetFlag(true);
                r = false;
            }
        }
    }
    return r;
}
}   // namespace f4m_140a0de60

// @f4 0x140a0e410
// HUDActorValueMeterBase::`scalar deleting destructor'
namespace f4m_140a0e420 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (HUDActorValueMeterBase), seen only as the parts its destructor destroys.
struct HUDActorValueMeterBaseView {
    char unk000[0x330];
    char part330[8];  // 330
    char unk338[0xa8];
    char part3E0[8];  // 3E0
    char part3E8[8];  // 3E8
    char part3F0[8];  // 3F0
};

void BSFixedString_dtor(void* part);  // destroys a member
void BSGFxShaderFXTarget_dtor(void* part);  // destroys a member
void HUDMeterBase_dtor(void* object);  // a base part's destructor

// src: RTTI (slot 0 of HUDActorValueMeterBase's vtable: its scalar deleting destructor, written out). Destroys the member at +0x3f0, the member at +0x3e8, the member at +0x3e0, the member at +0x330, the base part,
// then returns the memory to the engine heap when bit 0 of flags is set.
void* HUDActorValueMeterBase_scalar_deleting_destructor(HUDActorValueMeterBaseView* object, unsigned int flags)
{
    BSFixedString_dtor(object->part3F0);
    BSFixedString_dtor(object->part3E8);
    BSFixedString_dtor(object->part3E0);
    BSGFxShaderFXTarget_dtor(object->part330);
    HUDMeterBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140a0e420

// @f4 0x142a782a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a782b0 {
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
}   // namespace f4m_142a782b0

// @f4 0x142a782d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a782e0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a782e0

// @f4 0x142a782e0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a782f0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a782f0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a782f0

// @f4 0x142bc7f90
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc7fa0 {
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
void DestroyNiPtrArray_142bc7fa0() {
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
}   // namespace f4m_142bc7fa0
