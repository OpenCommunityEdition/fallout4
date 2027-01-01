#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x1406b1100
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406b1110 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406b1110

// @f4 0x1406b1150
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406b1160 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406b1160

// @f4 0x1406b11b0
// <lambda_04a6b6429653e2cb1616324fe64c939c>::operator()   aiprocess.h:1380
namespace f4m_1406b11c0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_04a6b642_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406b11c0

// @f4 0x1406b11e0
// <lambda_9316c347a924f2b10935167fecb10e95>::operator()   aiprocess.h:1395
namespace f4m_1406b11f0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_9316c347_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406b11f0

// @f4 0x1406b1200
// BGSPackageDataRef::AllocateLocation   bgspackagedataref.cpp:95
namespace f4m_1406b1210 {
// Private declarations: the shared headers do not define these yet.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    volatile long refCount;
};

class ExtraDataList;
class BGSPrimitive;

class TESForm {
public:
    virtual ~TESForm();
    uint32_t formFlags;
    uint32_t formID;
    uint64_t sourceFiles;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t formPad;
    uint32_t formExtra;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint64_t fields_30[26];
    ExtraDataList* extraDataList;
};

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
};

class TESQuest;
class BGSPackageDataList;

struct AIWorldLocationContext {
    TESObjectREFR* rUser;
    const BGSPackageDataList* rPackageData;
    const TESQuest* pQuest;
};

struct AITargetContext {
    TESObjectREFR* rUser;
    const TESQuest* pQuest;
};

struct ObjectHandle {
    uint32_t value;
    ObjectHandle() throw() : value(0) {}
};

struct SmartRef {
    TESObjectREFR* ptr;
    SmartRef() throw() : ptr(0) {}
    explicit SmartRef(TESObjectREFR* p) throw() : ptr(p)
    {
        if (ptr) _InterlockedIncrement(&static_cast<BSHandleRefObject*>(ptr)->refCount);
    }
    ~SmartRef() throw()
    {
        if (ptr) {
            BSHandleRefObject* object = ptr;
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0) object->DeleteThis();
        }
    }
    explicit SmartRef(const ObjectHandle& handle) throw();
    operator bool() const { return ptr != 0; }
};


bool BSPointerHandleManagerInterface_GetSmartPointer(const ObjectHandle& handle, SmartRef& out) throw();

inline SmartRef::SmartRef(const ObjectHandle& handle) throw() : ptr(0) { BSPointerHandleManagerInterface_GetSmartPointer(handle, *this); }

class PackageTarget {
public:
    ObjectHandle PackageTarget_GetRef(AITargetContext& context) const throw();
};


BGSPrimitive* ExtraDataList_GetPrimitive(const ExtraDataList* list) throw();
IAIWorldLocation* BGSAIWorldLocationPrimitive_Allocate(const SmartRef& ref) throw();
IAIWorldLocation* BGSAIWorldLocationRefRadius_Allocate(const SmartRef& ref, float radius) throw();

class BGSPackageDataRef {
public:
    uint64_t fields_08[2];
    PackageTarget* target;
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const;
};

extern float DAT_14371b438;
float TESObjectREFR_GetRadius(const TESObjectREFR* ref) throw();

// Files allocations under a memory context for the lifetime of the object.
struct MemoryContextScope {
    uint32_t previous;
    explicit MemoryContextScope(uint32_t context) throw() : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() throw() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x1406b1210
const IAIWorldLocation* BGSPackageDataRef::AllocateLocation(AIWorldLocationContext& arContext) const
{
    MemoryContextScope memoryContext(0x70);
    SmartRef spUser(arContext.rUser);
    AITargetContext targContext = { arContext.rUser, arContext.pQuest };
    SmartRef spRef(target->PackageTarget_GetRef(targContext));
    float radius = DAT_14371b438;
    IAIWorldLocation* result;
    if (spRef) {
        TESObjectREFR* ref = spRef.ptr->formType == 0x41 ? spRef.ptr : 0;
        if (ref) radius += TESObjectREFR_GetRadius(spRef.ptr);
    }
    if (spRef && ExtraDataList_GetPrimitive(spRef.ptr->extraDataList)) {
        result = BGSAIWorldLocationPrimitive_Allocate(spRef);
    } else {
        const SmartRef& location = spRef ? spRef : spUser;
        result = BGSAIWorldLocationRefRadius_Allocate(location, radius);
    }
    return result;
}
}   // namespace f4m_1406b1210

// @f4 0x1406b1370
// BGSPackageDataRef::GetRefOrContainer   bgspackagedataref.cpp:158
namespace f4m_1406b1380 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void PackageTarget_GetRef(unsigned __int64);

unsigned __int64 BGSPackageDataRef_GetRefOrContainer(Object* apThis, unsigned __int64 auiArg1)
{
	PackageTarget_GetRef(apThis->u18);
	return auiArg1;
}
}   // namespace f4m_1406b1380

// @f4 0x1406b1420
// BGSPackageDataRef::GetAcquireType   bgspackagedataref.cpp:185
namespace f4m_1406b1430 {
// src: RTTI .?AVBGSPackageDataRef@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRef {
public:
    virtual uint32_t BGSPackageDataRef_GetAcquireType();  // vtable slot 6
    virtual bool BGSPackageDataRef_GetHasFurtherTargets();  // vtable slot 8
    virtual void BGSPackageDataRef_AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t BGSPackageDataRef_GetCount();  // vtable slot 10
};

// Returns the constant 1 for this class.
uint32_t BGSPackageDataRef::BGSPackageDataRef_GetAcquireType()
{
    return 1;
}
}   // namespace f4m_1406b1430

// @f4 0x1406b1430
// BGSPackageDataRef::IsValidTarget   bgspackagedataref.cpp:196
namespace f4m_1406b1440 {
struct Handle {
    uint32_t value;
};

struct HandleRefCount {
    virtual ~HandleRefCount();
    virtual void DeleteThis();

    volatile long count;

    void Release()
    {
        if (!(_InterlockedDecrement(&count) & 0x3ff))
            DeleteThis();
    }
};

struct Reference {
    uint64_t formState[4];
    HandleRefCount handleRefCount;
};

struct ReferencePointer {
    Reference* object;

    void Release()
    {
        if (object)
            object->handleRefCount.Release();
    }
};

struct Alias;
struct AliasContext;

struct AliasCondition {
    void* conditionType;
    void* conditionData;
    void* next;
    Alias* alias;
};

const Handle* PackageTarget_GetRef(const Alias*, Handle*, const AliasContext*);
bool BSPointerHandleManagerInterface_GetSmartPointer(const Handle*, ReferencePointer*);

bool BGSPackageDataRef_IsValidTarget(const AliasCondition* condition, const AliasContext* context, const Reference* expected)
{
    Handle handleStorage;
    const Handle* handle = PackageTarget_GetRef(condition->alias, &handleStorage, context);
    ReferencePointer resolved = {0};
    BSPointerHandleManagerInterface_GetSmartPointer(handle, &resolved);
    ReferencePointer reference = resolved;
    const bool matches = reference.object && reference.object == expected;
    reference.Release();
    return matches;
}
}   // namespace f4m_1406b1440

// @f4 0x1406b14b0
// BGSPackageDataRef::GetHasFurtherTargets   bgspackagedataref.cpp:208
namespace f4m_1406b14c0 {
// src: RTTI .?AVBGSPackageDataRef@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRef {
public:
    virtual uint32_t BGSPackageDataRef_GetAcquireType();  // vtable slot 6
    virtual bool BGSPackageDataRef_GetHasFurtherTargets();  // vtable slot 8
    virtual void BGSPackageDataRef_AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t BGSPackageDataRef_GetCount();  // vtable slot 10
};

// Always answers false for this class.
bool BGSPackageDataRef::BGSPackageDataRef_GetHasFurtherTargets()
{
    return false;
}
}   // namespace f4m_1406b14c0

// @f4 0x1406b14c0
// BGSPackageDataRef::AdvanceToNextTarget   bgspackagedataref.cpp:219
namespace f4m_1406b14d0 {
// src: RTTI .?AVBGSPackageDataRef@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRef {
public:
    virtual uint32_t BGSPackageDataRef_GetAcquireType();  // vtable slot 6
    virtual bool BGSPackageDataRef_GetHasFurtherTargets();  // vtable slot 8
    virtual void BGSPackageDataRef_AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t BGSPackageDataRef_GetCount();  // vtable slot 10
};

// Does nothing in this class.
void BGSPackageDataRef::BGSPackageDataRef_AdvanceToNextTarget()
{
}
}   // namespace f4m_1406b14d0

// @f4 0x1406b14d0
// BGSPackageDataRef::GetCount   bgspackagedataref.cpp:245
namespace f4m_1406b14e0 {
// src: RTTI .?AVBGSPackageDataRef@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRef {
public:
    virtual uint32_t BGSPackageDataRef_GetAcquireType();  // vtable slot 6
    virtual bool BGSPackageDataRef_GetHasFurtherTargets();  // vtable slot 8
    virtual void BGSPackageDataRef_AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t BGSPackageDataRef_GetCount();  // vtable slot 10
};

// Returns the constant 1 for this class.
uint32_t BGSPackageDataRef::BGSPackageDataRef_GetCount()
{
    return 1;
}
}   // namespace f4m_1406b14e0

// @f4 0x1406b14e0
// BGSPackageDataRef::Validate   bgspackagedataref.cpp:227
namespace f4m_1406b14f0 {
class TESObjectREFR;
class TESQuest;

extern const uint32_t BSUntypedPointerHandle_hNull;    // invalid handle

struct HandleEntry
{
    uint32_t flags;         // bit 26 = in use, bits 21..25 = serial
    uint32_t pad;
    struct HandleObject* object;
};

struct HandleObject
{
    char pad00[8];
    uint32_t refCountAndIndex;  // 0x08: handle index in the upper bits
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T, class Base>
class BSPointerHandle : public Base
{
public:
    BSPointerHandle() { this->iBits = BSUntypedPointerHandle_hNull; }
    BSPointerHandle(const BSPointerHandle& o) { this->iBits = o.iBits; }
};

inline bool IsHandleValid(uint32_t handle)
{
    uint32_t index = handle & 0x1FFFFF;
    const HandleEntry* entry = &BSPointerHandleManager_HandleEntries[index];
    uint32_t flags = entry->flags;
    bool valid = false;
    if (((flags >> 26) & 1) && !((handle ^ flags) & 0x3E00000))
        valid = (entry->object->refCountAndIndex >> 11) == index;
    return valid;
}

class BGSPackageDataValidationContext
{
public:
    TESObjectREFR* rUser;
    const TESQuest* pQuest;
};

class AITargetContext
{
public:
    TESObjectREFR* rUser;
    const TESQuest* pQuest;
};

class PackageTarget
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRef(AITargetContext& arContext) const;
};

class BGSPackageData
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool Validate(BGSPackageDataValidationContext& arContext) const;
};

class BGSPackageDataRef : public BGSPackageData
{
public:
    // src: PC_PDB_2019 0x1406b14f0
    virtual bool Validate(BGSPackageDataValidationContext& arContext) const;

    char pad08[8];
    PackageTarget* pData;       // 0x10
};

bool BGSPackageDataRef::Validate(BGSPackageDataValidationContext& arContext) const
{
    AITargetContext context;
    context.rUser = arContext.rUser;
    context.pQuest = arContext.pQuest;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = pData->GetRef(context);
    return IsHandleValid(href.iBits);
}
}   // namespace f4m_1406b14f0

// @f4 0x1406b1560
// BGSPackageDataRef::RemapInterruptData   bgspackagedataref.cpp:259
namespace f4m_1406b1570 {
struct Object;
struct Arg3;
struct Local8;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg3
{
	unsigned int u0;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

unsigned int PackageTarget_GetTargType(unsigned __int64);
unsigned int PackageTarget_GetTargInterruptData(unsigned __int64);
void PackageTarget_SetTargType(unsigned __int64, unsigned int);
void PackageTarget_SetTargReference(unsigned __int64, void*);

void BGSPackageDataRef_RemapInterruptData(Object* apThis, unsigned int auiArg1, void*, Arg3* apArg3)
{
	Local8 kLocal8;
	unsigned int r0 = PackageTarget_GetTargType(apThis->u10);
	if ((unsigned int)r0 == 5)
	{
	unsigned int r1 = PackageTarget_GetTargInterruptData(apThis->u10);
	if ((unsigned int)r1 == (unsigned int)auiArg1)
	{
	PackageTarget_SetTargType(apThis->u10, 0);
	unsigned __int64 v0 = apThis->u10;
	kLocal8.u0 = apArg3->u0;
	PackageTarget_SetTargReference(v0, &kLocal8);
	}
	}
}
}   // namespace f4m_1406b1570

// @f4 0x1406b1710
// BGSPackageDataRef::GetDescription   bgspackagedataref.cpp:272
namespace f4m_1406b1720 {
struct Part;
void PackageTarget_GetDescription(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void BGSPackageDataRef_GetDescription();
};

// Hands the part on when there is one.
void Owner::BGSPackageDataRef_GetDescription()
{
    if (part)
        PackageTarget_GetDescription(part);
}
}   // namespace f4m_1406b1720

// @f4 0x1406b1730
// BGSPackageDataRef::SaveGame   bgspackagedataref.cpp:283
namespace f4m_1406b1740 {
// BGSPackageDataRef_SaveGame: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner_1406b1740 {
    uint64_t unk00;  // 00

    void PackageTarget_SaveGame();
};

struct Object_1406b1740 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1406b1740* inner;  // 10

    void BGSPackageDataRef_SaveGame();
};

void Object_1406b1740::BGSPackageDataRef_SaveGame()
{
    inner->PackageTarget_SaveGame();
}
}   // namespace f4m_1406b1740

// @f4 0x1406b1740
// BGSPackageDataRef::LoadGame   bgspackagedataref.cpp:290
namespace f4m_1406b1750 {
// BGSPackageDataRef_LoadGame: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner_1406b1750 {
    uint64_t unk00;  // 00

    void PackageTarget_LoadGame();
};

struct Object_1406b1750 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1406b1750* inner;  // 10

    void BGSPackageDataRef_LoadGame();
};

void Object_1406b1750::BGSPackageDataRef_LoadGame()
{
    inner->PackageTarget_LoadGame();
}
}   // namespace f4m_1406b1750

// @f4 0x1406b1750
// BGSPackageDataRef::InitLoadGame   bgspackagedataref.cpp:297
namespace f4m_1406b1760 {
// BGSPackageDataRef_InitLoadGame: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner_1406b1760 {
    uint64_t unk00;  // 00

    void PackageTarget_LoadGame();
};

struct Object_1406b1760 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1406b1760* inner;  // 10

    void BGSPackageDataRef_InitLoadGame();
};

void Object_1406b1760::BGSPackageDataRef_InitLoadGame()
{
    inner->PackageTarget_LoadGame();
}
}   // namespace f4m_1406b1760

// @f4 0x1406b1760
// BGSPackageDataRef::InternalLoad   bgspackagedataref.cpp:58
namespace f4m_1406b1770 {
struct SaveRecord;

struct LegacyPackedValue
{
    uint32_t kind;
    uint32_t value;
    uint32_t auxiliary;
};

struct PackedValue
{
    uint32_t kind;
    uint32_t value;
    uint32_t auxiliary;
    uint32_t additionalData;
};

struct DecodedValue
{
    uint64_t kind;
    uint64_t value;
    uint64_t auxiliary;
};

struct ValueReader
{
    void* dispatch;
    SaveRecord* record;
    void* context;
    DecodedValue* value;
};

uint32_t TESFile_GetTESChunk(SaveRecord* record);
void TESFile_NextChunk(SaveRecord* record);
bool TESFile_GetChunkData(SaveRecord* record, void* data, uint32_t size);
DecodedValue* PackageTarget_ctor(DecodedValue* value, const LegacyPackedValue* packed);
DecodedValue* PackageTarget_ctor_2(DecodedValue* value, const PackedValue* packed);
void PackageTarget_dtor(DecodedValue* value);

void BGSPackageDataRef_InternalLoad(ValueReader* reader, SaveRecord* record)
{
    DecodedValue temporary;

    const uint32_t tag = TESFile_GetTESChunk(record);
    if (tag == 'ADTP')
    {
        LegacyPackedValue packed = {};
        TESFile_GetChunkData(record, &packed, sizeof(packed));
        TESFile_NextChunk(record);
        *reader->value = *PackageTarget_ctor(&temporary, &packed);
    }
    else if (tag == 'TDTP')
    {
        PackedValue packed = {};
        TESFile_GetChunkData(record, &packed, sizeof(packed));
        TESFile_NextChunk(record);
        *reader->value = *PackageTarget_ctor_2(&temporary, &packed);
    }
    else
    {
        return;
    }

    PackageTarget_dtor(&temporary);
}
}   // namespace f4m_1406b1770

// @f4 0x1406b1910
// <lambda_b2dd4ca36f767581ebde4548e98fe8cb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406b1920 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_b2dd4ca3_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406b1920

// @f4 0x1406b1990
// <lambda_a5b171e1d088765d6dec2a15d370c67e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406b19a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a5b171e1_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406b19a0

// @f4 0x1406b1a40
// <lambda_7c816417b7eb8a483071923bbd801fb6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406b1a50 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_7c816417_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406b1a50

// @f4 0x1406b1a90
// <lambda_7c816417b7eb8a483071923bbd801fb6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406b1aa0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7c816417(ManagedObject* const& object)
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
}   // namespace f4m_1406b1aa0

// @f4 0x1406b1b10
// <lambda_fc05bb69ddd4b71f2535938205d5979d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406b1b20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_fc05bb69_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406b1b20

// @f4 0x1406b1b30
// <lambda_fc05bb69ddd4b71f2535938205d5979d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406b1b40 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_fc05bb69(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406b1b40

// @f4 0x1406b1b80
// <lambda_c22820d63f98a8eaf9b1860e95d32c6d>::operator()   aiprocess.h:1441
namespace f4m_1406b1b90 {
class TESForm;
class FormEntryArray;

struct FormEntry1406b1b90 {
    TESForm* form;
};

struct FormTypeCollector1406b1b90 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1406b1b90* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1406b1b90(FormTypeCollector1406b1b90* collector, const FormEntry1406b1b90& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1406b1b90

// @f4 0x1406b1bc0
// <lambda_2cc2ed8e9cc7bb2323c31c2081799b93>::operator()   aiprocess.h:1453
namespace f4m_1406b1bd0 {
void BSTArray_Add_2(void* apArg1);

int lambda_2cc2ed8e_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406b1bd0

// @f4 0x1406b1c00
// <lambda_26a78cf4edf9dfd4616ae3b411e961f1>::operator()   aiprocess.h:1441
namespace f4m_1406b1c10 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_26a78cf4_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406b1c10

// @f4 0x1406b1c30
// AutoRegisterCreator<BGSPackageDataRef,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterCreator<BGSPackageDataRef,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >   bstcreatefactory.h:124
namespace f4m_1406b1c40 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef3e8;
// vtable of AutoRegisterCreator<BGSPackageDataRef, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef408;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataRef, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataRef(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cef3e8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142cef408;
    return creator;
}
}   // namespace f4m_1406b1c40

// @f4 0x1406b1c80
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef,IPackageData>,B   bstfactory.h:205
namespace f4m_1406b1c90 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef3e8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataRef(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cef3e8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b1c90

// @f4 0x1406b1d90
// BGSPackageDataRef::BGSPackageDataRef
namespace f4m_1406b1da0 {
struct Object
{
	void** pVtable;
	void** pVtable8;
};
extern void* DAT_142cef2d8[];
void BGSPackageDataPointerTemplate_ctor(Object* apThis);
extern void* DAT_142cef348[];

Object* BGSPackageDataRef_ctor(Object* apThis)
{
	BGSPackageDataPointerTemplate_ctor(apThis);
	apThis->pVtable = DAT_142cef2d8;
	apThis->pVtable8 = DAT_142cef348;
	return apThis;
}
}   // namespace f4m_1406b1da0

// @f4 0x1406b1de0
// BGSPackageDataPointerTemplate<IAITarget,PackageTarget,kPackageDataRef2TypeName>::~BGSPackageDataPointerTemplate<IAITarget,PackageTarget,kPackageDataRef2TypeName>   bgsnamedpackagedata.h:465
namespace f4m_1406b1df0 {
extern uint8_t DAT_142cee048[];
extern uint8_t DAT_142cee0b8[];
extern uint8_t DAT_142cee638[];
extern uint8_t DAT_142cee6a8[];
extern uint8_t DAT_142cef1f8[];
extern uint8_t DAT_142cef268[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void PackageTarget_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

void BGSPackageDataPointerTemplate_dtor(uint64_t *argument1)

{
  int64_t value1;
  
  value1 = argument1[3];
  *argument1 = (uint64_t)DAT_142cef1f8;
  argument1[1] = (uint64_t)DAT_142cef268;
  if (value1 != 0) {
    PackageTarget_dtor((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  argument1[2] = argument1[2] & 0xfffffffffffffffc;
  *argument1 = (uint64_t)DAT_142cee638;
  argument1[1] = (uint64_t)DAT_142cee6a8;
  BSFixedString_dtor((uint64_t)(argument1 + 2));
  argument1[1] = (uint64_t)DAT_142cee048;
  *argument1 = (uint64_t)DAT_142cee0b8;
  return;
}
}   // namespace f4m_1406b1df0

// @f4 0x1406b1ec0
// AutoRegisterCreator<BGSPackageDataRef,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406b1ed0 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataRef, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataRef_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b1ed0

// @f4 0x1406b1f10
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406b1f20 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataRef_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b1f20

// @f4 0x1406b1f60
// BGSPackageDataPointerTemplate<IAITarget,PackageTarget,kPackageDataRef2TypeName>::`scalar deleting destructor'
namespace f4m_1406b1f70 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSPackageDataPointerTemplate_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataPointerTemplate_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSPackageDataPointerTemplate_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406b1f70

// @f4 0x1406b1fc0
// BSTDerivedCreator<BGSPackageDataRef,IPackageData>::`scalar deleting destructor'
namespace f4m_1406b1fd0 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataRef, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataRef_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b1fd0

// @f4 0x1406b2010
// BGSPackageDataRef::`scalar deleting destructor'
namespace f4m_1406b2020 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSPackageDataPointerTemplate_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataRef_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSPackageDataPointerTemplate_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406b2020

// @f4 0x1406b2070
// BGSPackageDataPointerTemplate<IAITarget,PackageTarget,kPackageDataRef2TypeName>::Compare   bgsnamedpackagedata.h:488
namespace f4m_1406b2080 {
// src: PC_PDB_2019 0x1406b2080

// The interface every piece of package data implements.
class IPackageData
{
public:
	virtual ~IPackageData();
	virtual bool Compare(const IPackageData* apCompare) const;
};

// A resolved package target: what the package acts on.
class PackageTarget
{
public:
	bool Compare(PackageTarget* apTarget);
};

// The AI side a package data is built for.
class IAITarget : public IPackageData
{
public:
	virtual ~IAITarget();

	void* m_pOwner;   // 0x08
};

// The name of the package-data type this selector stores.
extern const BSFixedString kPackageDataRef2TypeName;

// Package data that carries an interned name; the low two bits of the name are flags.
template <class T>
class BGSNamedPackageData : public T
{
public:
	uintptr_t m_name;   // 0x10
};

// Package data holding a pointer to a package target.
template <class Base, class Target, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate : public BGSNamedPackageData<Base>
{
public:
	virtual bool Compare(const IPackageData* apCompare) const;

	Target* m_pPointer;   // 0x18
};

// How this selector's own storage is laid out: its name, then the target pointer.
struct PointerDataStorage
{
	void* m_pVtable;            // 0x00
	uintptr_t m_name;           // 0x08
	PackageTarget* m_pPointer;  // 0x10
};

// Tells whether this package data differs from apCompare: another name, or another target.
template <class Base, class Target, const BSFixedString& TypeName>
bool BGSPackageDataPointerTemplate<Base, Target, TypeName>::Compare(const IPackageData* apCompare) const
{
	const PointerDataStorage* pSelf = (const PointerDataStorage*)this;
	const BGSNamedPackageData<Base>* pNamed = dynamic_cast<const BGSNamedPackageData<Base>*>(apCompare);
	bool bDiffers = pNamed == 0 || ((pNamed->m_name ^ pSelf->m_name) & ~(uintptr_t)3) != 0;
	if (bDiffers << 1)
		return bDiffers;

	const BGSPackageDataPointerTemplate* pOther = dynamic_cast<const BGSPackageDataPointerTemplate*>(apCompare);
	if (pOther == 0 || pSelf->m_pPointer->Compare(pOther->m_pPointer))
		return true;
	return false;
}

template class BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>;
}   // namespace f4m_1406b2080

// @f4 0x1406b2110
// BGSPackageDataPointerTemplate<IAITarget,PackageTarget,kPackageDataRef2TypeName>::Copy   bgsnamedpackagedata.h:471
namespace f4m_1406b2120 {
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void PackageTarget_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool b, bool c);
extern "C" uint8_t* PackageTarget_ctor_3(uint8_t* self);
extern "C" void PackageTarget_Copy(void* self, void* src);
extern "C" void* DAT_143736360;
extern "C" void* DAT_143734e60;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1406b2120 {
    uint8_t unk00[0x10];
    void* unk10;
};

extern "C" void BGSPackageDataPointerTemplate_Copy(Cls_1406b2120* self, void* obj)
{
    void* casted = RTDynamicCast(obj, nullptr, &DAT_143734e60, &DAT_143736360, 0);
    if (casted == nullptr) {
        return;
    }
    void* rsi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(casted) + 0x18);
    if (rsi == nullptr) {
        return;
    }
    void* rdi = self->unk10;
    if (rdi != nullptr) {
        PackageTarget_dtor(rdi);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
    }
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x18, false, false);
    void* rbx = nullptr;
    if (mem != nullptr) {
        rbx = PackageTarget_ctor_3(static_cast<uint8_t*>(mem));
    }
    self->unk10 = rbx;
    PackageTarget_Copy(rbx, rsi);
}
}   // namespace f4m_1406b2120

// @f4 0x1406b2210
// BSTDerivedCreator<BGSPackageDataRef,IPackageData>::Create   bstcreatefactory.h:110
namespace f4m_1406b2220 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7BGSPackageDataRef@@6B@
extern const void* const DAT_142cef2d8[];
// src: RTTI vtable ??_7BGSPackageDataRef@@6BIPackageData@@@
extern const void* const DAT_142cef348[];

// BGSPackageDataRef (src: RTTI), 0x20 bytes
struct BGSPackageDataRef {
    const void* const* vtable;
    const void* const* vtableIPackageData;
    char unknown10[0x10];
};

// base class constructor
void BGSPackageDataPointerTemplate_ctor(BGSPackageDataRef* object);

// src: RTTI (allocates and constructs a BGSPackageDataRef)
void* CreateBGSPackageDataRef()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    BGSPackageDataRef* object = static_cast<BGSPackageDataRef*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(BGSPackageDataRef), 0, false));
    if (object) {
        BGSPackageDataPointerTemplate_ctor(object);
        object->vtable = DAT_142cef2d8;
        object->vtableIPackageData = DAT_142cef348;
        return &object->vtableIPackageData;
    }
    return 0;
}
}   // namespace f4m_1406b2220

// @f4 0x1406b2280
// BSTDerivedCreator<BGSPackageDataRef,IPackageData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406b2290 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void BSTDerivedCreator_Destroy(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406b2290
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406b22a0
// BGSPackageDataPointerTemplate<IAITarget,PackageTarget,kPackageDataRef2TypeName>::InitItem   bgsnamedpackagedata.h:532
namespace f4m_1406b22b0 {
struct Part;
void PackageTarget_InitItem(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void BGSPackageDataPointerTemplate_InitItem();
};

// Hands the part on when there is one.
void Owner::BGSPackageDataPointerTemplate_InitItem()
{
    if (part)
        PackageTarget_InitItem(part);
}
}   // namespace f4m_1406b22b0

// @f4 0x1406b22b0
// BGSPackageDataPointerTemplate<IAITarget,PackageTarget,kPackageDataRef2TypeName>::Load   bgsnamedpackagedata.h:546
namespace f4m_1406b22c0 {
extern "C" {
    void BGSNamedPackageData_Load(void* param);
}

struct TargetObject {
    const void* vtable;
};

void BGSPackageDataPointerTemplate_Load(void* param_rcx, void* param_rdx) {
    BGSNamedPackageData_Load(param_rcx);

    void* rbx = param_rcx;
    void* rdi = param_rdx;

    void* vtable_ptr_addr = (uint8_t*)rbx - 8;
    void* vtable_ptr = *(void**)vtable_ptr_addr;

    typedef void (*VirtualFuncPtr)(void*, void*);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(*(void**)((uintptr_t)vtable_ptr + 0x60));

    func(vtable_ptr_addr, rdi);
}
}   // namespace f4m_1406b22c0

// @f4 0x1406b2310
// BGSPackageDataPointerTemplate<IAITarget,PackageTarget,kPackageDataRef2TypeName>::QType   bgsnamedpackagedata.h:553
namespace f4m_1406b2320 {
class BSFixedString;
extern const BSFixedString kPackageDataRef2TypeName_f;

class IAITarget;
class PackageTarget;

template <class Base, class Value, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate;

template <>
class BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName_f> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName_f>::GetTypeName() const
{
    return kPackageDataRef2TypeName_f;
}
}   // namespace f4m_1406b2320

// @f4 0x1406b2320
// BGSPackageDataValidationContext::QUser   bgspackagedata.h:66
namespace f4m_1406b2330 {
// Returns the pointer stored first in the given object.
// src: reasoned name from the field read
void* BGSPackageDataValidationContext_QUser(void** object)
{
    return *object;
}
}   // namespace f4m_1406b2330

// @f4 0x1406b2330
// BGSPackageDataPointerTemplate<IAITarget,PackageTarget,kPackageDataRef2TypeName>::Validate   bgsnamedpackagedata.h:551
namespace f4m_1406b2340 {
// Always true (a trivial override).
bool BGSPackageDataPointerTemplate_Validate()
{
    return true;
}
}   // namespace f4m_1406b2340

// @f4 0x142a56be0
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationPrimitive,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a56bf0 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a56bf0

// @f4 0x142a56c00
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a56c10 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_2();
extern uint64_t BGSTypedItem_TypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_2() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a56c10

// @f4 0x142a56c20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a56c30 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a56c30

// @f4 0x142a56c40
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a56c50 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a56c50

// @f4 0x142a56c60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a56c70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a56c70

// @f4 0x142a56c70
// `dynamic initializer for 'autoRegBGSPackageDataRef''   bgspackagedataref.cpp:305
namespace f4m_142a56c80 {
struct BSTScatterTable_142a56c80 {
    uint8_t pad[0x1818];
    void* entries;
};

struct BSTFactoryManager_142a56c80 {
    uint64_t pad;
    BSTScatterTable_142a56c80 table;
};

struct NoOpPreviousValueFunctor_142a56c80 {};

extern "C" {
    extern void* autoRegBGSPackageDataRef_f;
    extern uint64_t kPackageDataRef2TypeName_f;
    extern const void* DAT_142cef408[];
    void destroy_autoRegBGSPackageDataRef();
    int atexit(void (*func)(void));
    BSTFactoryManager_142a56c80& BSTSingletonImplicit_QInstance();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142a56c80* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor_142a56c80& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142a56c80* tbl);
}

static inline void InsertEntry_142a56c80(BSTScatterTable_142a56c80* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a56c80 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56c80
int InitCreator_142a56c80() {
    {
        void* creator = &autoRegBGSPackageDataRef_f;
        BSTFactoryManager_142a56c80& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry_142a56c80(&mgr.table, kPackageDataRef2TypeName_f, creator);
        autoRegBGSPackageDataRef_f = const_cast<void*>(static_cast<const void*>(DAT_142cef408));
    }
    return atexit(destroy_autoRegBGSPackageDataRef);
}
}   // namespace f4m_142a56c80

// @f4 0x142a56d40
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a56d50 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a56d50

// @f4 0x142a56d60
// `dynamic initializer for 'kPackageDataRef2TypeName''   bgspackagedataref.cpp:45
namespace f4m_142a56d70 {
class BSFixedString;

extern BSFixedString kPackageDataRef2TypeName_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void destroy_kPackageDataRef2TypeName();
extern int atexit_f(void (*cleanup)());

void init_kPackageDataRef2TypeName()
{
    BSFixedString_ctor_2(&kPackageDataRef2TypeName_f, "SingleRef");
    atexit_f(destroy_kPackageDataRef2TypeName);
}
}   // namespace f4m_142a56d70

// @f4 0x142bb86c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb86d0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bb86d0

// @f4 0x142bb8760
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationPrimitive,BGSAIWorldLocation>::TypeName''
namespace f4m_142bb8770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bb8770

// @f4 0x142bb8770
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bb8780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bb8780

// @f4 0x142bb8780
// `dynamic atexit destructor for 'autoRegBGSPackageDataRef''
namespace f4m_142bb8790 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataRef_f;

void destroy_autoRegBGSPackageDataRef()
{
    autoRegBGSPackageDataRef_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8790

// @f4 0x142bb8790
// `dynamic atexit destructor for 'kPackageDataRef2TypeName''
namespace f4m_142bb87a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataRef2TypeName_f;
void BSFixedString_dtor(void *object);

void destroy_kPackageDataRef2TypeName() { BSFixedString_dtor(&kPackageDataRef2TypeName_f); }
}   // namespace f4m_142bb87a0
