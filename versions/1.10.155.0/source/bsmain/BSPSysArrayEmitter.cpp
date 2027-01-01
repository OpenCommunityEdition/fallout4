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

// @f4 0x141cc1610
// PArrayPoint::CreateClone   bspsysarrayemitter.cpp:44
namespace f4m_141cc1620 {
class PArrayPoint;

PArrayPoint* PArrayPoint_CreateClone(PArrayPoint* self)
{
    return self;
}
}   // namespace f4m_141cc1620

// @f4 0x141cc1620
// PArrayPoint::CopyMembers   bspsysarrayemitter.cpp:54
namespace f4m_141cc1630 {
void NiExtraData_CopyMembers();

void PArrayPoint_CopyMembers(void)
{
    NiExtraData_CopyMembers();
    return;
}
}   // namespace f4m_141cc1630

// @f4 0x141cc1630
// PArrayPoint::CreateObject   bspsysarrayemitter.cpp:66
namespace f4m_141cc1640 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142e2fd48[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458d4170[];
extern unsigned char PArrayPoint_TagS[];
Object* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_ctor(void*, void*);
void* NiExtraData_ctor(Object*, void*);
void* NiExtraData_SetName(Object*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

Object* PArrayPoint_CreateObject()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object* result2 = (Object*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x18, 0, 0));
    Object* value5;
    if (result2 != 0)
    {
        NiExtraData_ctor(result2, PArrayPoint_TagS);
        result2->m0 = DAT_142e2fd48;
        value5 = result2;
    }
    else
    {
        value5 = 0;
    }
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    NiExtraData_SetName(value5, DAT_1458d4170);
    return value5;
}
}   // namespace f4m_141cc1640

// @f4 0x141cc16e0
// BSPSysArrayEmitter::CreateClone   bspsysarrayemitter.cpp:145
namespace f4m_141cc16f0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class NiCloningProcess;

class NiObject : public NiRefObject
{
public:
    virtual NiObject* v2();
};

class NiAVObject;

template <class T> class NiPointer
{
public:
    T* ptr;
};

template <class T> class NiTArray
{
public:
    NiTArray() throw()
    {
        m_usESize = 0;
        m_usGrowBy = 1;
        m_usMaxSize = 0;
        m_usSize = 0;
        m_pBase = 0;
    }
    virtual ~NiTArray() throw();
    T* m_pBase;                 // 0x08
    uint16_t m_usMaxSize;       // 0x10
    uint16_t m_usSize;          // 0x12
    uint16_t m_usESize;         // 0x14
    uint16_t m_usGrowBy;        // 0x16
};

template <class T> class NiTPrimitiveArray : public NiTArray<T>
{
public:
    NiTPrimitiveArray() throw() {}
    virtual ~NiTPrimitiveArray() throw();
};

class NiPSysVolumeEmitter : public NiObject
{
public:
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

protected:
    NiPSysVolumeEmitter() throw();

    char pad10[0x78 - 0x10];
};

// src: RTTI
class BSPSysArrayEmitter : public NiPSysVolumeEmitter
{
public:
    BSPSysArrayEmitter() throw() : eType(2) {}
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

    void CopyMembers(BSPSysArrayEmitter* kDest, NiCloningProcess& kCloning) throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    int eType;                                          // 0x78
    NiTPrimitiveArray<NiPointer<NiAVObject> > aObjects;  // 0x80
};

// src: PC_PDB_2019 0x141cc16f0
NiObject* BSPSysArrayEmitter::CreateClone(NiCloningProcess& arCloneData)
{
    BSPSysArrayEmitter* pClone = new BSPSysArrayEmitter;
    CopyMembers(pClone, arCloneData);
    return pClone;
}
}   // namespace f4m_141cc16f0

// @f4 0x141cc17a0
// BSPSysArrayEmitter::CopyMembers   bspsysarrayemitter.cpp:157
namespace f4m_141cc17b0 {
class NiCloningProcess;

class NiAVObject;

template <class T> class NiPointer {
public:
    T* ptr;
};

template <class T, class A> class NiTArray {
public:
    uint8_t data[0x80];
};

class NiPSysVolumeEmitter {
public:
    uint8_t unk00[0x78];
};

class BSPSysArrayEmitter : public NiPSysVolumeEmitter {
public:
    uint8_t unk78[0x10];
    NiPointer<NiAVObject>* objects;
    uint8_t unk90[2];
    uint16_t count;
    NiTArray<NiPointer<NiAVObject>, int> array;

    void CopyMembers(BSPSysArrayEmitter* apDest, NiCloningProcess& arCloneData);
};

void NiPSysVolumeEmitter_CopyMembers(NiPSysVolumeEmitter* source, NiPSysVolumeEmitter* dest, NiCloningProcess& cloneData);
void NiTArray_SetSize(void* array, uint32_t size);
void NiTArray_SetAt(void* array, uint32_t index, const NiPointer<NiAVObject>& value);

// src: PC_PDB_2019 0x141cc17b0
void BSPSysArrayEmitter::CopyMembers(BSPSysArrayEmitter* apDest, NiCloningProcess& arCloneData)
{
    NiPSysVolumeEmitter_CopyMembers(this, apDest, arCloneData);

    uint32_t index = count;
    if (index != 0) {
        NiTArray_SetSize((uint8_t*)apDest + 0x80, index);
        do {
            --index;
            NiTArray_SetAt((uint8_t*)apDest + 0x80, index, objects[index]);
        } while (index != 0);
    }
}
}   // namespace f4m_141cc17b0

// @f4 0x141cc1820
// BSPSysArrayEmitter::LoadBinary   bspsysarrayemitter.cpp:240
namespace f4m_141cc1830 {
void NiPSysVolumeEmitter_LoadBinary();

void BSPSysArrayEmitter_LoadBinary(void)
{
    NiPSysVolumeEmitter_LoadBinary();
    return;
}
}   // namespace f4m_141cc1830

// @f4 0x141cc1830
// BSPSysArrayEmitter::LinkObject   bspsysarrayemitter.cpp:252
namespace f4m_141cc1840 {
void NiPSysVolumeEmitter_LinkObject();

void BSPSysArrayEmitter_LinkObject(void)
{
    NiPSysVolumeEmitter_LinkObject();
    return;
}
}   // namespace f4m_141cc1840

// @f4 0x141cc1840
// BSPSysArrayEmitter::RegisterStreamables   bspsysarrayemitter.cpp:276
namespace f4m_141cc1850 {
void NiPSysVolumeEmitter_RegisterStreamables();

void BSPSysArrayEmitter_RegisterStreamables(void)
{
    NiPSysVolumeEmitter_RegisterStreamables();
    return;
}
}   // namespace f4m_141cc1850

// @f4 0x141cc1850
// BSPSysArrayEmitter::SaveBinary   bspsysarrayemitter.cpp:285
namespace f4m_141cc1860 {
void NiPSysVolumeEmitter_SaveBinary();

void BSPSysArrayEmitter_SaveBinary(void)
{
    NiPSysVolumeEmitter_SaveBinary();
    return;
}
}   // namespace f4m_141cc1860

// @f4 0x141cc1860
// BSPSysArrayEmitter::IsEqual   bspsysarrayemitter.cpp:297
namespace f4m_141cc1870 {
void NiPSysVolumeEmitter_IsEqual();

void BSPSysArrayEmitter_IsEqual(void)
{
    NiPSysVolumeEmitter_IsEqual();
    return;
}
}   // namespace f4m_141cc1870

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

// @f4 0x141cc1a30
// BSPSysArrayEmitter::SetEmitterObj   bspsysarrayemitter.cpp:595
namespace f4m_141cc1a40 {
struct Record_141cc1a40
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68;
    void* object;
};
extern void BSPSysArrayEmitter_SetupArray(Record_141cc1a40* record);

void BSPSysArrayEmitter_SetEmitterObj(Record_141cc1a40* record, void* object)
{
    record->object = object;
    BSPSysArrayEmitter_SetupArray(record);
}
}   // namespace f4m_141cc1a40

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

// @f4 0x141cc1ea0
// BSPSysArrayEmitter::BSPSysArrayEmitter   bspsysarrayemitter.cpp:102
namespace f4m_141cc1eb0 {
struct Object
{
	void** pVtable;
	char pad08[0x70];
	volatile unsigned int u78;
	char pad7c[0x4];
	void** pVtable80;
	volatile unsigned __int64 u88;
	volatile unsigned int u90;
	volatile unsigned int u94;
};
void NiPSysVolumeEmitter_ctor(Object* apThis);
extern void* DAT_142e2fed8[];
extern void* DAT_142e2fec0[];

Object* BSPSysArrayEmitter_ctor(Object* apThis)
{
	NiPSysVolumeEmitter_ctor(apThis);
	apThis->u78 = 2;
	apThis->pVtable = DAT_142e2fed8;
	apThis->u90 = 0;
	apThis->pVtable80 = DAT_142e2fec0;
	apThis->u94 = 0x10000;
	apThis->u88 = 0;
	return apThis;
}
}   // namespace f4m_141cc1eb0

// @f4 0x141cc1f00
// BSPSysArrayEmitter::ComputeVolumeInitialPositionAndVelocity   bspsysarrayemitter.cpp:114
namespace f4m_141cc1f10 {
void BSPSysArrayEmitter_GetAPoint(void*, void*, void*, void*);

void BSPSysArrayEmitter_ComputeVolumeInitialPositionAndVelocity(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    BSPSysArrayEmitter_GetAPoint(apArg1, apArg3, apArg4, apArg4);
}
}   // namespace f4m_141cc1f10

// @f4 0x141cc1f20
// BSPSysArrayEmitter::PostLinkObject   bspsysarrayemitter.cpp:260
namespace f4m_141cc1f30 {
void NiObject_PostLinkObject(void*, void*);
void BSPSysArrayEmitter_SetupArray(void*, void*);

void BSPSysArrayEmitter_PostLinkObject(void* apArg1, void* apArg2)
{
    BSPSysArrayEmitter_SetupArray(apArg1, apArg2);
    NiObject_PostLinkObject(apArg1, apArg2);
}
}   // namespace f4m_141cc1f30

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

// @f4 0x141cc1fb0
// BSPSysArrayEmitter::GetAPoint   bspsysarrayemitter.cpp:451
namespace f4m_141cc1fc0 {
extern "C" {
float BSRandom_Float0To1(void);
void BSPSysArrayEmitter_GetPointFromObject(void* self, void* item, float* out, void* arg3);
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

// src: RTTI vtable ??_7?$CombatPathT@... at 0x142d7e468 (cover-path request object)
struct CoverPath {
    uint64_t unk00, unk08, unk10, unk18;
    uint64_t unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70;
    uint32_t unk78;
    uint32_t unk7C;
    uint64_t unk80;
    void** entries88;
    uint16_t unk90;
    uint16_t count92;
};

void BSPSysArrayEmitter_GetAPoint(CoverPath* self, float* out, void* arg3)
{
    uint32_t count = self->count92;
    void* item;
    if (count != 0) {
        float fraction = BSRandom_Float0To1();
        uint32_t index = (uint32_t)(fraction * (float)count);
        if (index == count)
            --index;
        item = self->entries88[index];
    } else {
        item = nullptr;
    }

    if (self->unk78 != 0) {
        BSPSysArrayEmitter_GetPointFromObject(self, item, out, arg3);
    } else {
        out[0] = NiPoint3_ZERO;
        out[1] = DAT_145c08da4;
        out[2] = DAT_145c08da8;
    }
}
}   // namespace f4m_141cc1fc0

// @f4 0x141cc22b0
// CreateNS_BSPSysArrayEmitter::Create   bspsysarrayemitter.cpp:233
namespace f4m_141cc22c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysArrayEmitter_CreateObject();

void CreateNS_BSPSysArrayEmitter_Create(void)
{
    BSPSysArrayEmitter_CreateObject();
    return;
}
}   // namespace f4m_141cc22c0

// @f4 0x141cc22c0
// NiTArray<NiPointer<NiAVObject>,NiTMallocInterface<NiPointer<NiAVObject> > >::NiTArray<NiPointer<NiAVObject>,NiTMallocInterface<NiPointer<NiAVObject> > >   nitarray.inl:19
namespace f4m_141cc22d0 {
// NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>> (Gamebryo array of 8-byte NiPointer<NiAVObject> elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiPointer_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>> (src: RTTI)
extern const void* const DAT_142e2feb0[];
// NiTMallocInterface allocation
void* NiMalloc_f(size_t bytes);

// src: RTTI: constructor of NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>>(maxSize, growBy)
NiTArray_NiPointer_NiAVObject* ConstructNiTArray_NiPointer_NiAVObject(NiTArray_NiPointer_NiAVObject* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e2feb0;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc_f(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_141cc22d0

// @f4 0x141cc2310
// NiTPrimitiveArray<NiPointer<NiAVObject> >::NiTPrimitiveArray<NiPointer<NiAVObject> >   nitarray.inl:471
namespace f4m_141cc2320 {
// NiTPrimitiveArray<NiPointer<NiAVObject>>, a NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_NiPointer_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>> base and of NiTPrimitiveArray<NiPointer<NiAVObject>> (src: RTTI)
extern const void* const DAT_142e2feb0[];
extern const void* const DAT_142e2fec0[];
// NiTMallocInterface allocation
void* NiMalloc_f(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<NiPointer<NiAVObject>>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_NiPointer_NiAVObject* ConstructNiTPrimitiveArray_NiPointer_NiAVObject(NiTPrimitiveArray_NiPointer_NiAVObject* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e2feb0;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc_f(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_142e2fec0;
    return array;
}
}   // namespace f4m_141cc2320

// @f4 0x141cc2370
// PArrayPoint::PArrayPoint   bspsysarrayemitter.h:50
namespace f4m_141cc2380 {
struct Object;

struct Object
{
	void** pVtable;
};

extern char PArrayPoint_TagS[];
extern void* DAT_142e2fd48[];
void NiExtraData_ctor(Object*, void*);

Object* PArrayPoint_ctor(Object* apThis)
{
	NiExtraData_ctor(apThis, PArrayPoint_TagS);
	apThis->pVtable = DAT_142e2fd48;
	return apThis;
}
}   // namespace f4m_141cc2380

// @f4 0x141cc23e0
// BSPSysArrayEmitter::~BSPSysArrayEmitter
namespace f4m_141cc23f0 {
uint64_t NiFree_f(uint64_t);
uint64_t NiPSysModifier_dtor(uint64_t);

extern unsigned char DAT_142e2feb0[];

uint64_t BSPSysArrayEmitter_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = reinterpret_cast<uintptr_t>(DAT_142e2feb0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x88);
    NiFree_f(value2);
    return NiPSysModifier_dtor(arg1);
}
}   // namespace f4m_141cc23f0

// @f4 0x141cc2420
// NiTArray<NiPointer<NiAVObject>,NiTMallocInterface<NiPointer<NiAVObject> > >::`scalar deleting destructor'
namespace f4m_141cc2430 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e2feb0[];
void NiFree_f(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiTArray_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142e2feb0;
    NiFree_f(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141cc2430

// @f4 0x141cc2490
// NiTPrimitiveArray<NiPointer<NiAVObject> >::`scalar deleting destructor'
namespace f4m_141cc24a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e2feb0[];
void NiFree_f(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiTPrimitiveArray_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142e2feb0;
    NiFree_f(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141cc24a0

// @f4 0x141cc2500
// BSPSysArrayEmitter::`scalar deleting destructor'
namespace f4m_141cc2510 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class NiAVObject;
template <class T> class NiPointer;
template <class T> class NiTMallocInterface;

void NiFree_f(void* block) throw(); // NiFree

// src: RTTI
template <class T, class Alloc>
class NiTArray
{
public:
    virtual ~NiTArray() { NiFree_f(base); }

    T* base; // 0x08
};

class BSPSysArrayEmitter;
void NiPSysModifier_dtor(BSPSysArrayEmitter* emitter) throw(); // base class destructor (NiPSysEmitter)

// src: RTTI
class BSPSysArrayEmitter
{
public:
    BSPSysArrayEmitter* BSPSysArrayEmitter_scalar_deleting_destructor(uint32_t flags);

    uint8_t                                                                     unk00[0x80];
    NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject> > > objects; // 0x80
};

// Virtual slot 0, the scalar deleting destructor: frees the object array, destroys the base part and frees the
// block when asked.
BSPSysArrayEmitter* BSPSysArrayEmitter::BSPSysArrayEmitter_scalar_deleting_destructor(uint32_t flags)
{
    objects.NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject> > >::~NiTArray();
    NiPSysModifier_dtor(this);
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_141cc2510

// @f4 0x141cc2580
// PArrayPoint::`scalar deleting destructor'
namespace f4m_141cc2590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiExtraData_dtor(void*, int);

void* PArrayPoint_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiExtraData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cc2590

// @f4 0x141cc25e0
// NiTArray<NiPointer<NiAVObject>,NiTMallocInterface<NiPointer<NiAVObject> > >::Add   nitarray.inl:203
namespace f4m_141cc25f0 {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void NiTArray_SetSize(unsigned int capacity);
    void NiTArray_SetAt(unsigned int index, char*& element);
    unsigned int NiTArray_Add(char*& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::NiTArray_Add(char*& element)
{
    unsigned int index = size;
    if (index >= capacity)
        NiTArray_SetSize(index + growth);
    NiTArray_SetAt(index, element);
    return index;
}
}   // namespace f4m_141cc25f0

// @f4 0x141cc2640
// NiTArray<NiPointer<NiAVObject>,NiTMallocInterface<NiPointer<NiAVObject> > >::Compact   nitarray.inl:400
namespace f4m_141cc2650 {
void* NiMalloc(size_t size);
void NiFree(void* pMemory);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    long uiRefCount;
};

class NiAVObject : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& aPointer)
    {
        if (m_pObject != aPointer.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = aPointer.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    bool operator!=(const NiPointer& aPointer) const { return m_pObject != aPointer.m_pObject; }

private:
    T* m_pObject;
};

template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int uiCount) { return static_cast<T*>(NiMalloc(sizeof(T) * uiCount)); }
    static void Deallocate(T* pArray) { NiFree(pArray); }
};

template <class T, class TAlloc>
class NiTArray
{
public:
    virtual ~NiTArray();

    void Compact();

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 0x141cc2650
template <class T, class TAlloc>
void NiTArray<T, TAlloc>::Compact()
{
    if (m_usESize == m_usSize)
        return;

    // Move the non-null entries to the front.
    if (m_usESize)
    {
        for (unsigned short i = 0, j = 0; i < m_usSize; i++)
        {
            if (m_pBase[i] != T(0))
            {
                if (m_pBase[j] != m_pBase[i])
                    m_pBase[j] = m_pBase[i];
                j++;
            }
        }
    }

    // Shrink the storage to the used size.
    T* pOldBase = m_pBase;
    m_usSize = m_usESize;
    m_usMaxSize = m_usSize;
    if (m_usMaxSize > 0)
    {
        m_pBase = TAlloc::Allocate(m_usMaxSize);
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = pOldBase[i];
    }
    else
    {
        m_pBase = 0;
    }
    TAlloc::Deallocate(pOldBase);
}

template void NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject> > >::Compact();
}   // namespace f4m_141cc2650

// @f4 0x141cc27c0
// BSPSysArrayEmitter::GetRTTI   bspsysarrayemitter.h:72
namespace f4m_141cc27d0 {
struct NiRTTI;
extern const NiRTTI BSPSysArrayEmitter_ms_RTTI;

class BSPSysArrayEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysArrayEmitter::GetRTTI() const
{
    return &BSPSysArrayEmitter_ms_RTTI;
}
}   // namespace f4m_141cc27d0

// @f4 0x141cc27d0
// PArrayPoint::GetRTTI   bspsysarrayemitter.h:47
namespace f4m_141cc27e0 {
struct NiRTTI;
extern const NiRTTI PArrayPoint_ms_RTTI;

class PArrayPoint {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* PArrayPoint::GetRTTI() const
{
    return &PArrayPoint_ms_RTTI;
}
}   // namespace f4m_141cc27e0

// @f4 0x141cc27e0
// NiTArray<NiPointer<NiAVObject>,NiTMallocInterface<NiPointer<NiAVObject> > >::GetSize   nitarray.inl:53
namespace f4m_141cc27f0 {
// Stand-in for the object layout this getter reads: a 16-bit field at offset 0x12.
struct S {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint16_t unk0C;
    uint16_t unk0E;
    uint16_t unk10;
    uint16_t unk12;
};

static_assert(offsetof(S, unk12) == 0x12, "");

// Reads the 16-bit field at offset 0x12 and returns it zero-extended to 32 bits.
int NiTArray_GetSize(S *obj) {
    return obj->unk12;
}
}   // namespace f4m_141cc27f0

// @f4 0x141cc27f0
// NiTArray<NiPointer<NiAVObject>,NiTMallocInterface<NiPointer<NiAVObject> > >::RemoveAll   nitarray.inl:362
namespace f4m_141cc2800 {
// Reference-counted base object; slot 1 of its vtable is the self-delete entry.
struct UnkRefObject {
    virtual void Unk00();
    virtual void DeleteThis();
    long refCount;      // 0x08

    bool DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        return count == 0;
    }
};

// Pointer array with a 16-bit element count.
struct UnkPointerArray {
    uint64_t unk00;         // 0x00
    UnkRefObject** data;    // 0x08
    uint16_t capacity;      // 0x10
    uint16_t size;          // 0x12
    uint16_t growBy;        // 0x14
};

// NiTArray_RemoveAll: releases every element, then marks the array empty.
void NiTArray_RemoveAll(UnkPointerArray* self) {
    for (uint16_t i = 0; i < self->size; ++i) {
        UnkRefObject* item = self->data[i];
        if (item) {
            self->data[i] = 0;
            if (item->DecRefCount())
                item->DeleteThis();
        }
    }
    self->size = 0;
    self->growBy = 0;
}
}   // namespace f4m_141cc2800

// @f4 0x141cc2850
// NiTArray<NiPointer<NiAVObject>,NiTMallocInterface<NiPointer<NiAVObject> > >::RemoveAt   nitarray.inl:298
namespace f4m_141cc2860 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        unsigned int newRefCount = (unsigned int)_InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    long refCount; // 0x08
};

class NiAVObject : public NiRefObject
{
};

class NiPointer
{
public:
    NiPointer() throw() : object(0) {}

    NiPointer(NiAVObject* p) throw() : object(p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }

    NiPointer(const NiPointer& other) throw()
    {
        object = other.object;
        NiAVObject* p = other.object;
        if (p)
            _InterlockedIncrement(&p->refCount);
        object = p;
    }

    ~NiPointer() throw()
    {
        if (object)
            object->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& other) throw()
    {
        object = other.object;
        if (object)
            _InterlockedIncrement(&object->refCount);
        return *this;
    }

    void Reset() throw()
    {
        NiAVObject* p = object;
        if (p)
        {
            object = 0;
            p->DecRefCount();
        }
    }

    NiAVObject* object;
};

class NiTArrayAV
{
public:
    NiPointer NiTArray_RemoveAt(uint32_t index) throw();

    void* vtable;        // 0x00
    NiPointer* base;     // 0x08
    uint16_t maxSize;    // 0x10
    uint16_t size;       // 0x12
    uint16_t usedSize;   // 0x14
    uint16_t growBy;     // 0x16
};

NiPointer NiTArrayAV::NiTArray_RemoveAt(uint32_t index) throw()
{
    if (index >= size)
        return NiPointer();

    NiPointer element = base[index];
    base[index].Reset();
    if (element.object)
        --usedSize;

    uint32_t last = (uint16_t)(size - 1);
    if (index == last)
        size = (uint16_t)last;

    return element;
}
}   // namespace f4m_141cc2860

// @f4 0x141cc2920
// NiTArray<NiPointer<NiAVObject>,NiTMallocInterface<NiPointer<NiAVObject> > >::SetAt   nitarray.inl:151
namespace f4m_141cc2930 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
    volatile long m_uiRefCount;  // 08
};

class NiAVObject : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
    T* m_pObject;

    bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
    bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
    NiPointer& operator=(const NiPointer& p)
    {
        T* old = m_pObject;
        T* next = p.m_pObject;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

extern "C" {
    extern unsigned int DAT_146098d08;
    extern NiPointer<NiAVObject> DAT_146098d00;
    void SetAt_2_destroy_tcmp();
    int atexit_f(void (*)());
}

template <class Element> class NiTMallocInterface;
template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject> > >
{
public:
    virtual ~NiTArray();
    NiPointer<NiAVObject>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetAt(unsigned int uiIndex, const NiPointer<NiAVObject>& element);
};

// src: PC_PDB_2019 0x141cc2930
void NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject> > >::SetAt(unsigned int uiIndex, const NiPointer<NiAVObject>& element)
{
    if (!(DAT_146098d08 & 1)) {
        DAT_146098d08 |= 1;
        DAT_146098d00.m_pObject = 0;
        atexit_f(SetAt_2_destroy_tcmp);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != DAT_146098d00)
            ++m_usESize;
    } else if (element != DAT_146098d00) {
        if (m_pBase[uiIndex] == DAT_146098d00)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != DAT_146098d00) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace f4m_141cc2930

// @f4 0x141cc29f0
// NiTArray<NiPointer<NiAVObject>,NiTMallocInterface<NiPointer<NiAVObject> > >::SetAtGrow   nitarray.inl:189
namespace f4m_141cc2a00 {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void NiTArray_SetSize(unsigned int capacity);
    void NiTArray_SetAt(unsigned int index, char* const& element);
    unsigned int NiTArray_SetAtGrow(unsigned int index, char* const& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::NiTArray_SetAtGrow(unsigned int index, char* const& element)
{
    if (index >= capacity)
        NiTArray_SetSize(index + growth);
    NiTArray_SetAt(index, element);
    return index;
}
}   // namespace f4m_141cc2a00

// @f4 0x142af48e0
// `dynamic initializer for 'PArrayPoint::TagS''   bspsysarrayemitter.cpp:34
namespace f4m_142af48f0 {
class BSFixedString;

extern BSFixedString PArrayPoint_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializePAPFixedString()
{
    BSFixedString_ctor(&PArrayPoint_TagS, "PAP");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af48f0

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

// @f4 0x142bfe520
// `dynamic atexit destructor for 'PArrayPoint::TagS''
namespace f4m_142bfe530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PArrayPoint_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&PArrayPoint_TagS); }
}   // namespace f4m_142bfe530

// @f4 0x142bfe530
// `NiTArray<NiPointer<NiAVObject>,NiTMallocInterface<NiPointer<NiAVObject> > >::SetAt'::`2'::`dynamic atexit destructor for 'tcmp''
namespace f4m_142bfe540 {
struct RefObject_142bfe540
{
    virtual ~RefObject_142bfe540();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe540* DAT_146098d00;

void SetAt_2_destroy_tcmp()
{
    RefObject_142bfe540* object = DAT_146098d00;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe540
