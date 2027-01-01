#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include <type_traits>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include "NiPointer.h"

// @f4 0x140f567e0
// GuardPackageData::SaveGame   guardpackage.cpp:51
namespace f4m_140f567f0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Src_140f567f0 {
    uint8_t unk00[8];
    float unk08;
    uint32_t unk0c;
    uint8_t unk10;
};

struct Dst_140f567f0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void GuardPackageData_SaveGame(Src_140f567f0* src, Dst_140f567f0* dst)
{
    uint32_t idx = dst->size;
    float f = src->unk08;
    idx += 4;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    uint32_t v = src->unk0c;
    idx += 4;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v;
    dst->size = idx;

    uint8_t b = src->unk10;
    ++idx;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    dst->data[dst->size] = b;
    dst->size = idx;
}
}   // namespace f4m_140f567f0

// @f4 0x140f56890
// GuardPackageData::LoadGame   guardpackage.cpp:60
namespace f4m_140f568a0 {
struct Object;

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x4];
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Memberc_Object kc;
	Member10_Object k10;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void GuardPackageData_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k8, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->kc, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k10, 1, 1);
}
}   // namespace f4m_140f568a0

// @f4 0x140f568f0
// GuardActorPackageData::GuardActorPackageData   guardpackage.cpp:79
namespace f4m_140f56900 {
extern "C" uint8_t DAT_142d4ac18;
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" float DAT_143719450;

struct GuardActorPackageData_140f56900 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    float unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
};

extern "C" GuardActorPackageData_140f56900* GuardActorPackageData_ctor(GuardActorPackageData_140f56900* self)
{
    self->vtable = &DAT_142d4ac18;
    self->unk08 = 0;
    self->unk0c = BSUntypedPointerHandle_hNull;
    self->unk10 = 0;
    GuardActorPackageData_140f56900* result = self;
    float f = DAT_143719450;
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk14 = f;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk40 = 0;
    return result;
}
}   // namespace f4m_140f56900

// @f4 0x140f56940
// GuardActorPackageData::~GuardActorPackageData   guardpackage.cpp:83
namespace f4m_140f56950 {
struct Object;
class Type1_20;
class Type2_18;
class Type3_28;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Type2_18* p18;
	Type1_20* p20;
	Type3_28* p28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};

class Type1_20
{

public:
	virtual void V0(unsigned int);
};

class Type2_18
{

public:
	virtual void V0(unsigned int);
};

class Type3_28
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d4ac18[];
void PackageTarget_dtor(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void ActorPackageData_dtor(Object*);

void GuardActorPackageData_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u30;
	apThis->pVtable = DAT_142d4ac18;
	if (v0)
	{
	PackageTarget_dtor(v0);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	Type1_20* v1 = apThis->p20;
	apThis->u30 = 0;
	if (v1)
	{
	v1->V0(1);
	}
	Type2_18* v2 = apThis->p18;
	apThis->u38 = 0;
	if (v2)
	{
	v2->V0(1);
	}
	Type3_28* v3 = apThis->p28;
	apThis->u38 = 0;
	if (v3)
	{
	v3->V0(1);
	}
	apThis->u38 = 0;
	ActorPackageData_dtor(apThis);
}
}   // namespace f4m_140f56950

// @f4 0x140f56a00
// GuardActorPackageData::SaveGame   guardpackage.cpp:104
namespace f4m_140f56a10 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class IAIWorldLocation;

// src: symbol map (IAIWorldLocationSaveLoadUtils::SaveGame)
namespace IAIWorldLocationSaveLoadUtils
{
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const IAIWorldLocation* apLocation);
}

// src: PC_PDB_2019
class PackageTarget
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class ActorPackageData
{
public:
    virtual ~ActorPackageData();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class GuardActorPackageData : public ActorPackageData
{
public:
    // src: PC_PDB_2019
    enum GUARD_STATE
    {
        GUARD_STATE_NONE = 0,
    };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    GUARD_STATE eState;                                 // 08
    ActorHandle hGuardWarnedActor;                      // 0c
    int32_t iWarningCount;                              // 10
    float fGuardTimer;                                  // 14
    const IAIWorldLocation* pWarnOnlyArea;              // 18
    const IAIWorldLocation* pWarnAndAttackArea;         // 20
    const IAIWorldLocation* pAttackImmediatelyArea;     // 28
    PackageTarget* pSuspiciousOf;                       // 30
    const IAIWorldLocation* pWarnFromLoc;               // 38
    bool bInterruptMode;                                // 40
    bool bWaitingForWarnAnimToFinish;                   // 41
};

// src: PC_PDB_2019 0x140f56a10
void GuardActorPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    const bool bspecificSuspicions = pSuspiciousOf != 0;
    apSaveGameBuffer->SaveDataEndian(&eState, 4, 4, 0);
    apSaveGameBuffer->Write(fGuardTimer);
    apSaveGameBuffer->Write(iWarningCount);
    HandlePointer<Actor> spwarnedActor = LookupHandle(hGuardWarnedActor);
    apSaveGameBuffer->SaveFormID(spwarnedActor.m_pointer, 0);
    if (spwarnedActor.m_pointer)
        spwarnedActor.m_pointer->DecRefCount();
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pWarnAndAttackArea);
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pWarnOnlyArea);
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pAttackImmediatelyArea);
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pWarnFromLoc);
    apSaveGameBuffer->Write(bInterruptMode);
    apSaveGameBuffer->Write(bWaitingForWarnAnimToFinish);
    apSaveGameBuffer->Write(bspecificSuspicions);
    if (bspecificSuspicions)
        pSuspiciousOf->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140f56a10

// @f4 0x140f56cf0
// GuardActorPackageData::InitLoadGame   guardpackage.cpp:155
namespace f4m_140f56d00 {
class GuardPackageBuffer;

// src: reasoned layout from this function: the package data's members (slot 26 takes the buffer)
class GuardPackageMember {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void v26(GuardPackageBuffer* buffer);
};

// src: reasoned layout from this function: the argument holds the buffer first
struct GuardPackageContext {
    GuardPackageBuffer* buffer;
};

// src: RTTI (.?AVGuardActorPackageData@@); fields from this function
struct GuardActorPackageDataView {
    uint8_t unk00[0x18];
    GuardPackageMember* unk18;   // 18
    GuardPackageMember* unk20;   // 20
    GuardPackageMember* unk28;   // 28
    void* unk30;
    GuardPackageMember* unk38;   // 38
};

// src: RTTI (slot 7 of GuardActorPackageData's vtable); the function's name is not known. Calls slot 26 with the
// context's buffer on each member that is set: +0x20, +0x18, +0x28, then +0x38.
void GuardActorPackageData_InitLoadGame(GuardActorPackageDataView* data, GuardPackageContext* context)
{
    GuardPackageBuffer* buffer = context->buffer;
    if (data->unk20) {
        data->unk20->v26(buffer);
    }
    if (data->unk18) {
        data->unk18->v26(buffer);
    }
    if (data->unk28) {
        data->unk28->v26(buffer);
    }
    if (data->unk38) {
        data->unk38->v26(buffer);
    }
}
}   // namespace f4m_140f56d00

// @f4 0x140f56de0
// GuardActorPackageData::SetAreas   guardpackage.cpp:202
namespace f4m_140f56df0 {
// src: REASONED stores the three arguments in the observed fields.
void StoreQwordArgumentsAt18And20And28(uint64_t* fields, uint64_t first, uint64_t second, uint64_t third) {
    fields[3] = first;
    fields[4] = second;
    fields[5] = third;
}
}   // namespace f4m_140f56df0

// @f4 0x140f56ed0
// GuardActorPackageData::SetWarnFromLoc   guardpackage.cpp:211
namespace f4m_140f56ee0 {
class Cloneable_140f56ee0
{
public:
    virtual void* Destroy(uint32_t flags);      // 0x00: scalar deleting destructor
    virtual Cloneable_140f56ee0* Clone();       // 0x08
};

struct Owner_140f56ee0
{
    char pad00[0x38];
    Cloneable_140f56ee0* object;    // 0x38

    void GuardActorPackageData_SetWarnFromLoc(Cloneable_140f56ee0* source);
};

void Owner_140f56ee0::GuardActorPackageData_SetWarnFromLoc(Cloneable_140f56ee0* source)
{
    if (object)
    {
        object->Destroy(1);
        object = 0;
    }
    if (source)
        object = source->Clone();
}
}   // namespace f4m_140f56ee0

// @f4 0x142ab1f10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab1f20 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab1f20
