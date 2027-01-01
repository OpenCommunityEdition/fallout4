#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include "BSFixedString.h"
#include <stdint.h>
#include <cstdint>
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141cc1870
// BSPSysArrayEmitter::CreateObject   bspsysarrayemitter.cpp:230
namespace f4m_141cc1880 {
extern unsigned DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern const void* const DAT_142e2fed8[];
extern const void* const DAT_142e2fec0[];

void MemoryManager_UpdateInitState(void* manager, unsigned* initState);
void* MemoryManager_Allocate(void* manager, size_t size, unsigned alignment, bool aligned);

struct NiObject;

// src: PDB 1.10.155 -- layout of BSPSysArrayEmitter
struct BSPSysArrayEmitter {
    const void* const* vtable;
    unsigned char reserved[0x70];
    unsigned eType;
    unsigned reserved2;
    const void* const* arrayVtable;
    void* field88;
    unsigned field90;
    unsigned field94;

    void NiPSysVolumeEmitter_ctor();
    static NiObject* CreateObject();
};

// src: PC_PDB_2019 0x141cc1880
NiObject* BSPSysArrayEmitter::CreateObject()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    BSPSysArrayEmitter* result = static_cast<BSPSysArrayEmitter*>(MemoryManager_Allocate(DAT_1438cc980, 0x98, 0, false));
    if (result) {
        result->NiPSysVolumeEmitter_ctor();
        result->eType = 2;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->vtable = DAT_142e2fed8;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->field94 = 0x10000;
        result->field90 = 0;
        result->field88 = 0;
        result->arrayVtable = DAT_142e2fec0;
        return static_cast<NiObject*>(static_cast<void*>(result));
    }
    return 0;
}
}   // namespace f4m_141cc1880

// @f4 0x141cc1c10
// BSPSysArrayEmitter::SetupArray   bspsysarrayemitter.cpp:356
namespace f4m_141cc1c20 {
struct Item_141cc1c20
{
    uint64_t unk00;
};

struct Ref_141cc1c20
{
    virtual void unk00() = 0;
    virtual void Release() = 0;

    long refCount;
};

struct Node_141cc1c20
{
    char unk00[0x128];
    Item_141cc1c20** items;
    char unk130[2];
    uint16_t count;
};

struct Source_141cc1c20
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual Node_141cc1c20* GetCollection() = 0;
};

struct Context_141cc1c20
{
    float unk00;
    char unk04[4];
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

struct Owner_141cc1c20
{
    char unk00[0x70];
    Source_141cc1c20* source;
    char unk78[0x10];
    Ref_141cc1c20** refs;
    char unk90[2];
    uint16_t count;
    uint16_t unk94;
};

extern "C" void NiAVObject_Update(Node_141cc1c20* node, Context_141cc1c20* context);
extern "C" Node_141cc1c20* BSPSysArrayEmitter_Add(Owner_141cc1c20* owner, Item_141cc1c20* item);
extern "C" void BSPSysArrayEmitter_SetObjectPointers(Owner_141cc1c20* owner, Item_141cc1c20* item);

// src: PC_PDB_2019 0x141cc1c20
void BSPSysArrayEmitter_SetupArray(Owner_141cc1c20* owner)
{
    uint16_t i = 0;
    while (i < owner->count) {
        Ref_141cc1c20* ref = owner->refs[i];
        if (ref != 0) {
            owner->refs[i] = 0;
            long count0 = _InterlockedDecrement(&ref->refCount);
            if (count0 == 0)
                ref->Release();
        }
        ++i;
    }
    (&owner->count)[0] = 0;
    owner->unk94 = 0;

    Source_141cc1c20* source = owner->source;
    if (source == 0)
        return;

    Node_141cc1c20* node = source->GetCollection();
    if (node == 0)
        return;

    Context_141cc1c20 context;
    context.unk00 = 0.0f;
    context.unk08 = 0;
    context.unk10 = 0;
    context.unk18 = 0;
    NiAVObject_Update(node, &context);

    unsigned int outer = node->count;
    while (outer != 0) {
        --outer;
        Item_141cc1c20* item = node->items[outer];
        Node_141cc1c20* child = BSPSysArrayEmitter_Add(owner, item);
        if (child != 0) {
            unsigned int inner = child->count;
            while (inner != 0) {
                --inner;
                BSPSysArrayEmitter_SetObjectPointers(owner, child->items[inner]);
            }
        }
    }
}
}   // namespace f4m_141cc1c20

// @f4 0x141cc1d30
// BSPSysArrayEmitter::Add   bspsysarrayemitter.cpp:389
namespace f4m_141cc1d40 {
template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T>
class NiTMallocInterface {
};

template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();
    // Q14: declared throw() so the caller keeps no unwind frame for its NiPointer
    void SetSize(unsigned int uiMaxSize) throw();
    void SetAt(unsigned int uiIndex, const T& element) throw();

    __forceinline unsigned int Add(const T& element) {
        unsigned int uiIndex = m_usSize;
        if (uiIndex >= m_usMaxSize)
            SetSize(uiIndex + m_usGrowBy);
        SetAt(uiIndex, element);
        return uiIndex;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
};

class NiNode;
class NiExtraData;

class NiObject : public NiRefObject {
public:
    virtual void* GetRTTI() const;
    virtual void* IsFadeNode();
    virtual NiNode* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsLeafAnimNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriStrips();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsParticlesGeom();
};

class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

class NiAVObject : public NiObjectNET {
};

extern BSFixedString PArrayPoint_TagS;

class BSPSysArrayEmitter {
public:
    enum PARTICLEARRAYTYPE { kGeometry = 0, kExtraData = 1, kNode = 2 };

    NiNode* Add(NiAVObject* apObject);

    void* vtbl00;
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68;
    NiAVObject* pEmitterObj;
    PARTICLEARRAYTYPE eType;
    NiTPrimitiveArray<NiPointer<NiAVObject> > aObjects;
};

// src: PC_PDB_2019 0x141cc1d40
NiNode* BSPSysArrayEmitter::Add(NiAVObject* apObject) {
    NiNode* pNode = 0;
    if (apObject) {
        pNode = apObject->IsNode();
        if (apObject == pEmitterObj)
            return 0;
        bool bValid;
        switch (eType) {
        case kGeometry:
            bValid = apObject->IsGeometry() || apObject->IsParticlesGeom();
            break;
        case kExtraData:
            bValid = apObject->GetExtraData(PArrayPoint_TagS) != 0;
            break;
        default:
            bValid = pNode != 0;
            break;
        }
        if (bValid) {
            {
                NiPointer<NiAVObject> spObject = { apObject };
                apObject->IncRefCount();
                aObjects.Add(spObject);
            }
            apObject->DecRefCount();
        }
    }
    return pNode;
}
}   // namespace f4m_141cc1d40

// @f4 0x141cc1e30
// BSPSysArrayEmitter::ClearAll   bspsysarrayemitter.cpp:380
namespace f4m_141cc1e40 {
struct ItemObject_141cc1e40
{
    virtual void unk00() = 0;
    virtual void Release() = 0;
    long refCount;                     
};

struct ItemArray_141cc1e40
{
    uint8_t unk00[0x88];               
    ItemObject_141cc1e40** items;      
    uint16_t unk90;                    
    uint16_t count;                    
    uint16_t unk94;                    
};

void BSPSysArrayEmitter_ClearAll(ItemArray_141cc1e40* array)
{
    uint16_t index = 0;
    while (index < array->count)
    {
        ItemObject_141cc1e40** slot = &array->items[index];
        ItemObject_141cc1e40* item = *slot;
        if (item != 0)
        {
            *slot = 0;
            long count0 = _InterlockedDecrement(&item->refCount);
            if (count0 == 0)
                item->Release();
        }
        ++index;
    }
    array->count = 0;
    array->unk94 = 0;
}
}   // namespace f4m_141cc1e40

// @f4 0x141cc1f50
// BSPSysArrayEmitter::SetObjectPointers   bspsysarrayemitter.cpp:431
namespace f4m_141cc1f60 {
extern "C" void* BSPSysArrayEmitter_Add(void* self);

struct Cls_141cc1f60 {
    uint8_t unk00[0x128];
    void** array128;
    uint8_t unk130[2];
    uint16_t count132;
};

extern "C" void BSPSysArrayEmitter_SetObjectPointers(void* self, void* item)
{
    Cls_141cc1f60* obj = static_cast<Cls_141cc1f60*>(BSPSysArrayEmitter_Add(self));
    if (obj != nullptr) {
        uint32_t count = obj->count132;
        if (count != 0) {
            do {
                void** array = obj->array128;
                --count;
                BSPSysArrayEmitter_SetObjectPointers(self, array[count]);
            } while (count != 0);
        }
    }
}
}   // namespace f4m_141cc1f60

// @f4 0x142af4910
// `dynamic initializer for 'BSPSysArrayEmitter::ms_RTTI''   bspsysarrayemitter.cpp:24
namespace f4m_142af4920 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysArrayEmitter_ms_RTTI;
extern TypeInfo NiPSysVolumeEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysArrayEmitter type by name.  src: STRING "BSPSysArrayEmitter"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysArrayEmitter_ms_RTTI, "BSPSysArrayEmitter", &NiPSysVolumeEmitter_ms_RTTI);
}
}   // namespace f4m_142af4920

// @f4 0x142af4930
// `dynamic initializer for 'PArrayPoint::ms_RTTI''   bspsysarrayemitter.cpp:25
namespace f4m_142af4940 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration PArrayPoint_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the PArrayPoint type by name.  src: STRING "PArrayPoint"
void init_ms_RTTI_2()
{
    NiRTTI_ctor(&PArrayPoint_ms_RTTI, "PArrayPoint", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af4940
