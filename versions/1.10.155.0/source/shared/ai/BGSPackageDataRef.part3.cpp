#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <new>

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
