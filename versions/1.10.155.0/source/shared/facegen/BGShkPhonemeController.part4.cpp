#include "f4_common.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "NiRefObject.h"
#include <string.h>
#include <atomic>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x140666770
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140666780 {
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
}   // namespace f4m_140666780

// @f4 0x1406667c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406667d0 {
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
}   // namespace f4m_1406667d0

// @f4 0x1406668d0
// BGShkPhonemeController::Init   bgshkphonemecontroller.cpp:155
namespace f4m_1406668e0 {
// The phoneme source data passed in by the caller.  src: layout derived from the
// field offsets used by this function.
struct PhonemeSetupData {
    void*    field_0;   // 0x00
    void*    field_8;   // 0x08
    uint32_t field_10;  // 0x10
    uint32_t field_14;  // 0x14
    uint32_t field_18;  // 0x18
    uint32_t field_1C;  // 0x1C
    uint32_t field_20;  // 0x20
    uint32_t field_24;  // 0x24
    uint32_t field_28;  // 0x28
    uint32_t field_2C;  // 0x2C
    uint32_t field_30;  // 0x30
    uint8_t  field_34;  // 0x34
};

struct BGShkPhonemeController;

// First three slots are unused here; slot 3 receives the phoneme setup data.
struct BGShkPhonemeControllerVTable {
    void* slot0;
    void* slot1;
    void* slot2;
    void (*slot3)(BGShkPhonemeController* self, void* data, void* field8);
};

struct BGShkPhonemeController {
    BGShkPhonemeControllerVTable* vtable;  // 0x00
    uint32_t field_8;                      // 0x08
    uint32_t field_C;                      // 0x0C
    uint32_t field_10;                     // 0x10
    uint32_t field_14;                     // 0x14
    uint32_t field_18;                     // 0x18
    uint32_t field_1C;                     // 0x1C
    uint16_t field_20;                     // 0x20
};

extern "C" uint16_t BSFaceGenUtils_GetFaceGenMorphFromText(void* arg);

bool BGShkPhonemeController_Init(BGShkPhonemeController* pThis, PhonemeSetupData* pData)
{
    pThis->field_8 = pData->field_10;
    pThis->vtable->slot3(pThis, (char*)pData + 0x54, pData->field_8);
    if (pData->field_34) {
        pThis->field_20 = BSFaceGenUtils_GetFaceGenMorphFromText(&pData->field_34);
        return true;
    }
    return false;
}
}   // namespace f4m_1406668e0

// @f4 0x140666930
// BGShkPhonemeController::FindTarget   bgshkphonemecontroller.cpp:185
namespace f4m_140666940 {
extern const char DAT_142c5f408[];   // "F"
extern const char DAT_142ce9b18[];   // "BSFaceGenNiNodeSkinned"

// NiRefObject.h is layout-only for the reference count; BSFixedString.h has no members yet, so the
// string handle is declared here with the members this controller uses.
class BSFixedString  // src: CommonLibF4
{
public:
    BSFixedString(const char* apString) throw();                 // Q14: nothrow callees
    BSFixedString& operator=(BSFixedString&& arString) throw();  // Q14: nothrow callees
    ~BSFixedString() throw();                                    // Q14: nothrow callees
    const char* pData;
};

class NiRTTI;
extern const NiRTTI BSFaceGenNiNode_ms_RTTI;   // BSFaceGenNiNode::ms_RTTI

// The engine's runtime type record; IsKindOf walks the base chain.
class NiRTTI  // src: CommonLibF4
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject : public NiRefObject  // src: CommonLibF4
{
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)

    bool IsKindOf(const NiRTTI* apRTTI) const
    {
        for (const NiRTTI* pRTTI = GetRTTI(); pRTTI; pRTTI = pRTTI->m_pkBaseRTTI)
        {
            if (pRTTI == apRTTI)
                return true;
        }
        return false;
    }

    static bool IsKindOf(const NiRTTI* apRTTI, const NiObject* apObject)
    {
        if (!apObject)
            return false;
        return apObject->IsKindOf(apRTTI);
    }
};

class NiAVObject : public NiObject  // src: PDB 1.10.155
{
public:
};

template <class T>
class NiPointer  // src: CommonLibF4
{
public:
    T* m_pObject;

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

class BShkNonTransformController  // src: PDB 1.10.155
{
public:
    virtual ~BShkNonTransformController();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual bool FindTarget(const char* apName, NiAVObject* apRoot);

    unsigned int uiSource;              // 0x8
    unsigned char pad_000c[0x4];
    NiPointer<NiAVObject> spTarget;     // 0x10 (the base declares NiPointer<NiRefObject>)
};

class BShkFloatController : public BShkNonTransformController  // src: PDB 1.10.155
{
public:
};

class BGShkPhonemeController : public BShkFloatController  // src: PDB 1.10.155
{
public:
    virtual bool FindTarget(const char* apName, NiAVObject* apRoot);

    BSFixedString TargetName;
    unsigned short nTarget;
    short iTargetState;
};

// Moves the phoneme controller onto apRoot (or onto the face gen node when apName is "F") and keeps
// the target string and the countdown state in step with the base controller's lookup.
// src: PC_PDB_2019 0x140666940
bool BGShkPhonemeController::FindTarget(const char* apName, NiAVObject* apRoot)
{
    if (_stricmp(apName, DAT_142c5f408) == 0)
        apName = DAT_142ce9b18;

    // The base looks the name up; a phoneme target has to be a BSFaceGenNiNode to stay attached.

    bool bResult = BShkNonTransformController::FindTarget(apName, apRoot);
    if (bResult)
    {
        iTargetState = -1;
        bResult = NiObject::IsKindOf(&BSFaceGenNiNode_ms_RTTI, spTarget.m_pObject);
        if (!bResult)
            spTarget = 0;
    }
    else
    {
        // Nothing found yet: hold the countdown and keep the current root as a provisional target.
        iTargetState--;
        if (iTargetState >= 1)
        {
            spTarget = apRoot;
            TargetName = BSFixedString(apName);
        }
        else
        {
            spTarget = 0;
            iTargetState = 0;
        }
    }
    return bResult;
}
}   // namespace f4m_140666940

// @f4 0x140666b90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<BShkNonTransformController> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashM   bstscattertable.h:438
namespace f4m_140666ba0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_140666ba0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_140666ba0* m_next;     // 10

	ScatterEntry_140666ba0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_140666ba0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_140666ba0* a_entry, ScatterEntry_140666ba0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_140666ba0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_140666ba0* m_eolPtr;   // 10

	ScatterEntry_140666ba0* BSTScatterTableKernel_GetNewEntry(ScatterEntry_140666ba0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_140666ba0* Find(ScatterEntry_140666ba0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_140666ba0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_140666ba0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_140666ba0::BSTScatterTableKernel_SetAt(ScatterEntry_140666ba0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_140666ba0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_140666ba0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_140666ba0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_140666ba0* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_140666ba0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_140666ba0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_140666ba0), entry, sizeof(ScatterEntry_140666ba0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_140666ba0

// @f4 0x140666d00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<BShkNonTransformController> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMap   bstscattertable.h:1058
namespace f4m_140666d10 {
void BSCRC32_GenerateCRC(uint32_t* crc, const void* key, uint32_t seed); // CRC-32 of a pointer

// src: modding community (BSTHashMap)
struct HashMap_140666d10
{
    void BSTScatterTableBase_SetAtImpl(void* const* key, void* value, void* extra);
    bool BSTScatterTableKernel_SetAt(void* entries, uint32_t hash, void* const* key, void* value, void* extra); // tries to insert
    void BSTScatterTableBase_Rehash();                                                                       // grows the table

    uint8_t unk000[0x318];
    void*   entries; // 0x318
};

// insert: retries after growing the table until the entry fits.
void HashMap_140666d10::BSTScatterTableBase_SetAtImpl(void* const* key, void* value, void* extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    uint32_t h = hash;
    while (!BSTScatterTableKernel_SetAt(entries, h, key, value, extra))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_140666d10

// @f4 0x140666ff0
// BGShkPhonemeController::BGShkPhonemeController   bgshkphonemecontroller.cpp:53
namespace f4m_140667000 {
struct Object;

struct Member18_Object
{
	char data[0xa];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	Member18_Object k18;
	unsigned short u22;
};

extern void* DAT_142ce9a68[];
void BSFixedString_ctor_2(void*);

Object* BGShkPhonemeController_ctor(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->pVtable = DAT_142ce9a68;
	BSFixedString_ctor_2(&apThis->k18);
	apThis->u22 = 6;
	return apThis;
}
}   // namespace f4m_140667000

// @f4 0x1406671f0
// BGShkPhonemeController::~BGShkPhonemeController
namespace f4m_140667200 {
uint64_t BSFixedString_dtor(uint64_t);
class DispatchInterface140667200_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142ce9a18[];

void BGShkPhonemeController_dtor(uint64_t arg1)
{
    BSFixedString_dtor((arg1 + 0x18));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142ce9a18);
    if (value2 == 0) {
        return;
    }
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface140667200_33*>(value2)->Invoke();
    return;
}
}   // namespace f4m_140667200

// @f4 0x140667480
// BGShkPhonemeController::`scalar deleting destructor'
namespace f4m_140667490 {
extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);

// Destroys the interned string at +0x18.  src: reasoned name
extern "C" void BSFixedString_dtor(void* string);

// The base class's vtable, restored by the destructor.  src: RTTI
extern "C" char DAT_142ce9a18[];  // ??_7BShkNonTransformController@@6B@

// One reference-counted object held by the controller.  src: reasoned name
class RefCounted {
public:
    virtual void Slot0();
    virtual void Release();  // vtable slot 1

    long m_count;  // +0x08
};

// The controller: a reference-counted object and an interned name.  src: RTTI
struct BGShkPhonemeController {
    void** m_vtable;    // +0x00
    uint8_t m_pad08[8];
    RefCounted* m_ref;  // +0x10
    void* m_name;       // +0x18
};

// Destroys the controller and frees its storage when the deleting flag is set.
// src: RTTI (BGShkPhonemeController scalar deleting destructor)
void* DestroyPhonemeController(BGShkPhonemeController* self, unsigned int flags)
{
    BSFixedString_dtor(&self->m_name);
    self->m_vtable = reinterpret_cast<void**>(DAT_142ce9a18);

    RefCounted* ref = self->m_ref;
    if (ref != NULL && _InterlockedDecrement(&ref->m_count) == 0)
        ref->Release();

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(self, false);
    }

    return self;
}
}   // namespace f4m_140667490

// @f4 0x140667500
// BShkFloatController::`scalar deleting destructor'
namespace f4m_140667510 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	NiRefObject* p10;
};
extern void* DAT_142ce9a18[];

Object* BShkFloatController_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142ce9a18;
	if (NiRefObject* p10 = apThis->p10)
	{
		if (_InterlockedDecrement(&p10->m_uiRefCount) == 0)
			p10->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140667510

// @f4 0x140667570
// BShkNonTransformController::`scalar deleting destructor'
namespace f4m_140667580 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	NiRefObject* p10;
};
extern void* DAT_142ce9a18[];

Object* BShkNonTransformController_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142ce9a18;
	if (NiRefObject* p10 = apThis->p10)
	{
		if (_InterlockedDecrement(&p10->m_uiRefCount) == 0)
			p10->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140667580

// @f4 0x140667640
// BSTDerivedCreator<BGShkPhonemeController,BShkNonTransformController>::Create   bstcreatefactory.h:110
namespace f4m_140667650 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void BSFixedString_ctor_2(void* self) throw();

// src: RTTI (BShkNonTransformController base of BGShkPhonemeController)
class BShkNonTransformController
{
public:
    BShkNonTransformController() throw() : field08(0), field10(0) {}
    virtual ~BShkNonTransformController();
    uint32_t field08;
    uint64_t field10;
};

// src: RTTI
class BGShkPhonemeController : public BShkNonTransformController
{
public:
    BGShkPhonemeController() throw()
    {
        BSFixedString_ctor_2(&sub);
        flags = 6;
    }
    virtual ~BGShkPhonemeController();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    uint8_t sub[0x8];       // 0x18
    uint8_t pad20[2];
    uint16_t flags;         // 0x22
    uint8_t pad24[4];
};

BShkNonTransformController* BSTDerivedCreator_Create()
{
    return new BGShkPhonemeController;
}
}   // namespace f4m_140667650

// @f4 0x140667700
// BShkNonTransformController::FindTarget   bshknontransformcontroller.h:120
namespace f4m_140667710 {
struct Arg1;
class Object;

struct Member54_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x44];
	Member54_Arg1 k54;
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3(void*, unsigned __int64);
};



void BShkNonTransformController_FindTarget(Object* apThis, Arg1* apArg1)
{
	apThis->V3(&apArg1->k54, apArg1->u8);
}
}   // namespace f4m_140667710

// @f4 0x140667710
// BSFaceGenAnimationData::GetMorphValue   bsfacegenanimationdata.h:162
namespace f4m_140667720 {
extern "C" {
    extern float DAT_142c4b1f0;
}

struct TargetStruct
{
    uint8_t unk00[0x18];
    float data[54];
};

extern "C" float BSFaceGenAnimationData_GetMorphValue(TargetStruct* self, uint32_t index)
{
    if (index < 0x36)
    {
        return self->data[index];
    }

    return DAT_142c4b1f0;
}
}   // namespace f4m_140667720

// @f4 0x1406677c0
// BShkNonTransformController::Init   bshknontransformcontroller.h:102
namespace f4m_1406677d0 {
class DispatchSlots1406677d0 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};

uint8_t BShkNonTransformController_Init(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    reinterpret_cast<DispatchSlots1406677d0*>(arg1)->Invoke((arg2 + 0x54), value3, arg4);
    return 1;
}
}   // namespace f4m_1406677d0

// @f4 0x140667820
// BGShkPhonemeController::QFaceGenNiNodeTarget   bgshkphonemecontroller.cpp:63
namespace f4m_140667830 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BGShkPhonemeController_QFaceGenNiNodeTarget(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140667830

// @f4 0x142bb6190
// `dynamic atexit destructor for 'registerPhonemeController''
namespace f4m_142bb61a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ce9a90;
extern void* registerPhonemeController_f;

void destroy_registerPhonemeController()
{
    registerPhonemeController_f = &DAT_142ce9a90;
}
}   // namespace f4m_142bb61a0
