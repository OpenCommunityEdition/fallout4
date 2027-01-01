#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140c6a1c0
// MagicLight::MagicLight   magiclight.cpp:35
namespace f4m_140c6a1d0 {
struct HeldObject {
    virtual ~HeldObject() {}
    virtual void DeleteThis() {}
    uint32_t refCount; // +8
};

struct SourceObject {
    void** vtable;
};

static inline void ReleaseRef(HeldObject*& ref) {
    HeldObject* old = ref;
    if (old) {
        ref = 0;
        uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
        if (remaining == 0) old->DeleteThis();
    }
}

struct HolderRecord {
    void* field00;
    void* field08;
    HeldObject* first;   // +0x10
    HeldObject* second;  // +0x18
    float scale;         // +0x20
    uint32_t pad24;
    void* field28;
    uint8_t flag30;
};

extern void MagicLight_Init(HolderRecord* self, uint32_t id, void* target);

HolderRecord* MagicLight_ctor(HolderRecord* self, uint32_t id, SourceObject* source)
{
    HeldObject** slots = &self->first;
    self->field00 = 0;
    slots[0] = 0;
    slots[1] = 0;
    self->field08 = 0;
    ReleaseRef(slots[0]);
    ReleaseRef(slots[1]);
    self->scale = 1.0f;
    self->flag30 = 0;
    self->field28 = 0;
    typedef void* (*GetTarget)(SourceObject*);
    if (((GetTarget)source->vtable[0x460 / 8])(source))
        MagicLight_Init(self, id, ((GetTarget)source->vtable[0x460 / 8])(source));
    return self;
}
}   // namespace f4m_140c6a1d0

// @f4 0x140c6a280
// MagicLight::MagicLight   magiclight.cpp:51
namespace f4m_140c6a290 {
// addr: 0x140c6a290
// src: public, PC_PDB_2019 0x140c6a290
// MagicLight::MagicLight(aiLightID, apObj)

struct NiRefObject_140c6a290
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();

    unsigned int DecRefCount() throw()
    {
        unsigned int uiCount = (unsigned int)_InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    volatile long m_uiRefCount;
};

struct NiAVObject_140c6a290;

struct NiPointer_140c6a290
{
    NiPointer_140c6a290() throw() : m_pObject(0) {}

    void Reset() throw()
    {
        NiRefObject_140c6a290* pObject = m_pObject;
        if (pObject)
        {
            m_pObject = 0;
            pObject->DecRefCount();
        }
    }

    NiRefObject_140c6a290* m_pObject;
};

struct REFR_LIGHT_140c6a290
{
    void Clear() throw()
    {
        spLight.Reset();
        spShadowLight.Reset();
    }

    NiPointer_140c6a290 spLight;
    NiPointer_140c6a290 spShadowLight;
    float fFade;
};

struct MagicLight_140c6a290
{
    MagicLight_140c6a290(unsigned int aiLightID, NiAVObject_140c6a290* apObj);
    void MagicLight_Init(unsigned int aiLightID, NiAVObject_140c6a290* apObj) throw();

    NiPointer_140c6a290 pParent;
    void* pLightObject;
    REFR_LIGHT_140c6a290 LightData;
    float fFadeTimer;
    float fFadeTargetTime;
    bool bFadeIn;
};

MagicLight_140c6a290::MagicLight_140c6a290(unsigned int aiLightID, NiAVObject_140c6a290* apObj)
{
    pLightObject = 0;
    LightData.Clear();
    LightData.fFade = 1.0f;
    bFadeIn = false;
    fFadeTimer = 0.0f;
    fFadeTargetTime = 0.0f;
    MagicLight_Init(aiLightID, apObj);
}
}   // namespace f4m_140c6a290

// @f4 0x140c6a320
// MagicLight::~MagicLight   magiclight.cpp:96
namespace f4m_140c6a330 {
struct Object2;
struct Object3;
struct Object4;

struct MagicLight
{
    Object2* pParent;
    void* pLightObject;
    Object3* LightData;
    Object4* field_18;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51() throw();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*);
    int refCount;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int refCount;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int refCount;
};

extern void* BSShaderManager_St;
void ShadowSceneNode_RemoveLight(void*, void*);

void MagicLight_dtor(MagicLight* apThis)
{
    if (apThis->pParent != 0)
    {
        apThis->pParent->vf61(apThis->LightData);
    }
    if ((&apThis->pParent)[0] != 0)
    {
        Object2* parent = apThis->pParent;
        (&apThis->pParent)[0] = 0;
        unsigned long count0 = _InterlockedDecrement((long*)&parent->refCount);
        if (count0 == 0)
        {
            parent->vf1();
        }
    }
    if (BSShaderManager_St != 0)
    {
        ShadowSceneNode_RemoveLight(BSShaderManager_St, apThis->LightData);
    }
    if (apThis->LightData != 0)
    {
        Object3* lightData = apThis->LightData;
        (&apThis->LightData)[0] = 0;
        if (_InterlockedDecrement((long*)&lightData->refCount) == 0)
        {
            lightData->vf1();
        }
    }
    if (apThis->field_18 != 0)
    {
        Object4* field18 = apThis->field_18;
        (&apThis->field_18)[0] = 0;
        if (_InterlockedDecrement((long*)&field18->refCount) == 0)
        {
            field18->vf1();
        }
    }
    (&apThis->pLightObject)[0] = 0;
    if (apThis->field_18 != 0)
    {
        Object4* field18 = apThis->field_18;
        if (_InterlockedDecrement((long*)&apThis->field_18->refCount) == 0)
        {
            field18->vf1();
        }
    }
    if (apThis->LightData != 0)
    {
        Object3* lightData = apThis->LightData;
        if (_InterlockedDecrement((long*)&apThis->LightData->refCount) == 0)
        {
            lightData->vf1();
        }
    }
    if (apThis->pParent != 0)
    {
        Object2* parent = apThis->pParent;
        if (_InterlockedDecrement((long*)&apThis->pParent->refCount) == 0)
        {
            parent->vf1();
        }
    }
}
}   // namespace f4m_140c6a330

// @f4 0x140c6a540
// MagicLight::Transfer   magiclight.cpp:166
namespace f4m_140c6a550 {
struct Cls_140c6a550 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct RefCounted_140c6a550 {
    void* vtable;
    volatile long refCount;
};

extern "C" void MagicLight_Transfer(Cls_140c6a550* self, void* arg)
{
    void** vtbl = *reinterpret_cast<void***>(arg);
    void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(arg);
    if (rax != nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(arg);
        void* rax2 = reinterpret_cast<void*(*)(void*)>(vtbl2[0x8c])(arg);
        if (self->unk08 != nullptr) {
            void* rcx = self->unk00;
            if (rcx != rax2) {
                if (rax2 != nullptr) {
                    _InterlockedIncrement(&reinterpret_cast<RefCounted_140c6a550*>(rax2)->refCount);
                }
                self->unk00 = rax2;
                if (rcx != nullptr) {
                    if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140c6a550*>(rcx)->refCount) == 0) {
                        void** vtbl3 = *reinterpret_cast<void***>(rcx);
                        reinterpret_cast<void(*)(void*)>(vtbl3[1])(rcx);
                    }
                }
            }
            void* rcx2 = self->unk00;
            void* rdx = self->unk10;
            void** vtbl4 = *reinterpret_cast<void***>(rcx2);
            reinterpret_cast<void(*)(void*, void*, bool)>(vtbl4[0x3a])(rcx2, rdx, true);
        }
    }
}
}   // namespace f4m_140c6a550

// @f4 0x140c6a5c0
// MagicLight::Transfer   magiclight.cpp:174
namespace f4m_140c6a5d0 {
struct RefCounted_140c6a5d0 {
    void* vtable;
    volatile long refCount;
};

struct Cls_140c6a5d0 {
    RefCounted_140c6a5d0* ptr;
    void* unk08;
    void* unk10;
};

extern "C" void MagicLight_Transfer_2(Cls_140c6a5d0* self, RefCounted_140c6a5d0* ptr)
{
    if (self->unk08 == nullptr) {
        return;
    }
    RefCounted_140c6a5d0* old = self->ptr;
    if (old != ptr) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        self->ptr = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<void(*)(RefCounted_140c6a5d0*)>(vtbl[1])(old);
            }
        }
    }
    RefCounted_140c6a5d0* p = self->ptr;
    void* arg = self->unk10;
    void** vtbl = *reinterpret_cast<void***>(p);
    reinterpret_cast<void(*)(RefCounted_140c6a5d0*, void*, bool)>(vtbl[0x3a])(p, arg, true);
}
}   // namespace f4m_140c6a5d0

// @f4 0x140c6a8d0
// <lambda_ff080bf82c63369d052983965edd5357>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c6a8e0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ff080bf8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c6a8e0

// @f4 0x140c6aa50
// <lambda_0eff11d88fdf8d35b592ccce6fd0d829>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c6aa60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_0eff11d8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c6aa60

// @f4 0x140c6aa70
// <lambda_0eff11d88fdf8d35b592ccce6fd0d829>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c6aa80 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_0eff11d8(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c6aa80

// @f4 0x142a96d30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a96d40 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a96d40

// @f4 0x142bd5660
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd5670 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd5670
