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

// @f4 0x140f566f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f56700 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f56700

// @f4 0x140f56740
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f56750 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f56750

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

// @f4 0x140f56f30
// <lambda_4b021c5f9f3e8ba7979c6b3fd2d8291b>::operator()   aiprocess.h:1380
namespace f4m_140f56f40 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_4b021c5f_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140f56f40

// @f4 0x140f56f60
// <lambda_d0d9c3a4126083f2df93183c2f6cc32f>::operator()   aiprocess.h:1395
namespace f4m_140f56f70 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_d0d9c3a4_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140f56f70

// @f4 0x140f56f90
// <lambda_62ff928996a1e1f7900e06f4265026bf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f56fa0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_62ff9289_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f56fa0

// @f4 0x140f57010
// <lambda_83b8a3e69f0bb62d46e27cf7db8e7f04>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f57020 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_83b8a3e6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f57020

// @f4 0x140f570a0
// <lambda_aa0c30e9d892f7b3bdad06bdf51d904a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f570b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_aa0c30e9_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f570b0

// @f4 0x140f570c0
// <lambda_aa0c30e9d892f7b3bdad06bdf51d904a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f570d0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_aa0c30e9(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f570d0

// @f4 0x140f57110
// <lambda_5e4fd1115134cfa73a1796c0f25d550e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f57120 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f57120 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f57120 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f57120* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140f57120* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_5e4fd111_op_call(void* context, Entry140f57120** item)
{
    EntryManager140f57120* manager = DAT_1438ccfd0;
    Entry140f57120* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f57120

// @f4 0x140f57160
// <lambda_5e4fd1115134cfa73a1796c0f25d550e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f57170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5e4fd111(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f57170

// @f4 0x140f57200
// <lambda_8d59dfbeff0bb42b70fd044d4462d591>::operator()   aiprocess.h:1441
namespace f4m_140f57210 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_8d59dfbe_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f57210

// @f4 0x140f57240
// <lambda_38cb66cb5941a963056765fa0844fcbb>::operator()   aiprocess.h:1453
namespace f4m_140f57250 {
void BSTArray_Add_2(void* apArg1);

int lambda_38cb66cb_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140f57250

// @f4 0x140f57280
// <lambda_9c1c5d6b2ab6bf3ca36cf35f16d6e78d>::operator()   aiprocess.h:1441
namespace f4m_140f57290 {
struct Form_140f57290
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f57290
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140f57290** form);

struct Functor_140f57290
{
    const uint8_t* formType;
    Collector_140f57290** collector;

    uint32_t operator()(Form_140f57290** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_9c1c5d6b_op_call(Functor_140f57290* self, Form_140f57290** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f57290

// @f4 0x140f572b0
// GuardActorPackageData::`scalar deleting destructor'
namespace f4m_140f572c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class GuardActorPackageData;

void GuardActorPackageData_dtor(GuardActorPackageData* object);  // GuardActorPackageData's destructor

// src: RTTI (slot 0 of GuardActorPackageData's vtable, .?AVGuardActorPackageData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GuardActorPackageData* object, unsigned int flags)
{
    GuardActorPackageData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f572c0

// @f4 0x140f57310
// GuardPackageData::`scalar deleting destructor'
namespace f4m_140f57320 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVTESPackageData@@)
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// src: RTTI (.?AVGuardPackageData@@)
class GuardPackageData : public TESPackageData {
public:
    virtual ~GuardPackageData() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of GuardPackageData's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* GuardPackageData::ScalarDeletingDestructor(unsigned int flags)
{
    this->GuardPackageData::~GuardPackageData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f57320

// @f4 0x140f57360
// GuardActorPackageData::GetPackageType   guardpackage.h:83
namespace f4m_140f57370 {
class GuardActorPackageData;

unsigned int GuardActorPackageData_GetPackageType(const GuardActorPackageData*)
{
    return 0xeu;
}
}   // namespace f4m_140f57370

// @f4 0x142ab1ee0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab1ef0 {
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
}   // namespace f4m_142ab1ef0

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

// @f4 0x142ab1f20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab1f30 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab1f30

// @f4 0x142ab1f30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab1f40 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab1f40

// @f4 0x142ab1f40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab1f50 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab1f50

// @f4 0x142ab1f50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab1f60 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab1f60

// @f4 0x142ab1f60
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab1f70 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab1f70

// @f4 0x142ab1f80
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab1f90 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab1f90

// @f4 0x142ab1fa0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab1fb0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab1fb0

// @f4 0x142ab1fb0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab1fc0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab1fc0

// @f4 0x142ab1fd0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab1fe0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab1fe0

// @f4 0x142ab1ff0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab2000 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab2000

// @f4 0x142ab2010
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab2020 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab2020

// @f4 0x142ab2030
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab2040 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab2040

// @f4 0x142ab2050
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab2060 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad4774;
extern float DAT_145ad4778;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad4774 = fBS2HkScaleSC_f;
    DAT_145ad4778 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab2060

// @f4 0x142ab2080
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab2090 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad4764;
extern float DAT_145ad4768;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad4764 = fHk2BSScaleSC;
    DAT_145ad4768 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab2090

// @f4 0x142be6850
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be6860 {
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
void DestroyNiPtrArray_142be6860() {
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
}   // namespace f4m_142be6860

// @f4 0x142be68b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be68c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be68c0

// @f4 0x142be68c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be68d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be68d0

// @f4 0x142be68d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be68e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be68e0

// @f4 0x142be68e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be68f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be68f0
