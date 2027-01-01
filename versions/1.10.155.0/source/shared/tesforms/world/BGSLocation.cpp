#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSReadWriteLock.h"
#include <atomic>
#include <new>
#include <cstdint>
#include "BSScrapArray.h"

// @f4 0x14037d3f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14037d400 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14037d400

// @f4 0x14037d440
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14037d450 {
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
}   // namespace f4m_14037d450

// @f4 0x14037d490
// LocationCleared::RegisterSink   bgslocation.cpp:95
namespace f4m_14037d4a0 {
struct Object;
struct Owner;
Owner* LocationCleared_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocationCleared_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(LocationCleared_QEventSource(object), object);
}
}   // namespace f4m_14037d4a0

// @f4 0x14037d4c0
// LocationCleared::UnregisterSink   bgslocation.cpp:100
namespace f4m_14037d4d0 {
struct Object;
struct Owner;
Owner* LocationCleared_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocationCleared_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(LocationCleared_QEventSource(object), object);
}
}   // namespace f4m_14037d4d0

// @f4 0x14037d4f0
// LocationLinked::RegisterSink   bgslocation.cpp:129
namespace f4m_14037d500 {
struct Object;
struct Owner;
Owner* LocationLinked_QEventSource(Object* object);
void BSTEventSource_RegisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocationLinked_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_2(LocationLinked_QEventSource(object), object);
}
}   // namespace f4m_14037d500

// @f4 0x14037d520
// LocationLinked::UnregisterSink   bgslocation.cpp:138
namespace f4m_14037d530 {
struct Object;
struct Owner;
Owner* LocationLinked_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocationLinked_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_2(LocationLinked_QEventSource(object), object);
}
}   // namespace f4m_14037d530

// @f4 0x14037d740
// BGSLocation::BGSLocation   bgslocation.cpp:157
namespace f4m_14037d750 {
extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *self) throw();

class BaseFormComponent {
public:
    virtual ~BaseFormComponent() throw() {}
};

class TESForm : public BaseFormComponent {
public:
    TESForm() throw();
    virtual ~TESForm() throw();
    char formData[0x12];
    unsigned char formType;
    char formTail[5];
};

class BGSLocalizedString {
    const char *data;
public:
    BGSLocalizedString() throw();
};

class TESFullName : public BaseFormComponent {
public:
    BGSLocalizedString fullName;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() throw();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    BGSKeywordForm() throw();
    virtual ~BGSKeywordForm() throw();
    void *keywords;
    unsigned numKeywords;
};

struct BSReadWriteLock {
    unsigned uiWriterThread;
    volatile unsigned uiLock;
    BSReadWriteLock() throw();
};

struct BSSpinLockMember : BSSpinLock {
    BSSpinLockMember() throw() {
        owningThread = 0;
        lockCount = 0;
    }
};

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned uiHandle;
    BSUntypedPointerHandle() throw() : uiHandle(0) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    Handle hHandle;
    BSPointerHandle() throw() {}
    BSPointerHandle &operator=(const BSPointerHandle &h) throw() {
        hHandle.uiHandle = h.hHandle.uiHandle;
        return *this;
    }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
extern const ObjectRefHandle BSUntypedPointerHandle_hNull;

template <class T> class BSTArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArray() throw() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

template <class T> class NiPointer {
public:
    T *pObject;
    NiPointer() throw() : pObject(0) {}
};

class TESFaction;
class BGSMusicType;
class BGSEncounterZone;
class QueuedPromoteLocationReferencesTask;

class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm {
public:
    struct SpecialRefData;
    struct UniqueNPCData;
    struct OverrideData;
    struct KEYWORD_DATA;

    BGSLocation() throw();
    virtual ~BGSLocation() throw();

    BGSLocation *pParentLoc;
    TESFaction *pUnreportedCrimeFaction;
    BGSMusicType *pMusicType;
    BGSEncounterZone *pZone;
    ObjectRefHandle hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    ObjectRefHandle hHorseLocMarker;
    BSTArray<SpecialRefData> SpecialRefsA;
    BSTArray<UniqueNPCData> UniqueNPCsA;
    OverrideData *pOverrideData;
    BSTArray<unsigned int> NewUnloadedRefsA;
    BSTArray<void *> NewSpecialRefsA;
    NiPointer<QueuedPromoteLocationReferencesTask> spPromoteRefsTask;
    BSTArray<ObjectRefHandle> PromotedRefsArray;
    volatile int iLoadedCount;
    unsigned int uiFileOffset;
    BSTArray<KEYWORD_DATA> KeywordDataA;
    BSSpinLockMember LocLoadedLock;
    unsigned int uiLastChecked;
    bool bCleared;
    bool bEverCleared;
    BSReadWriteLock kLocker;
};

// src: PC_PDB_2019 0x14037d750
BGSLocation::BGSLocation() throw() : iLoadedCount(0), LocLoadedLock(), kLocker() {
    uiFileOffset = 0;
    pOverrideData = 0;
    pParentLoc = 0;
    pMusicType = 0;
    pZone = 0;
    pUnreportedCrimeFaction = 0;
    formType = 0x6b;
    hWorldLocMarker = BSUntypedPointerHandle_hNull;
    hHorseLocMarker = BSUntypedPointerHandle_hNull;
    fWorldLocRadius = 0.0f;
    bCleared = false;
    bEverCleared = false;
    uiLastChecked = 0;
    fActorFadeMult = 1.0f;
}
}   // namespace f4m_14037d750

// @f4 0x14037db60
// BGSLocation::InitializeData   bgslocation.cpp:188
namespace f4m_14037db70 {
// Gives the form its default data: no parent, crime faction, music type or zone; both location markers set to
// the null handle; zero radius; actor fade 1.0; not cleared; last checked 0.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class TESFaction;
class BGSMusicType;
class BGSEncounterZone;

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h and BSPointerHandle.h.
class TESObjectREFR;

class BSUntypedPointerHandle
{
public:
    uint32_t _handle;
};

template <class T>
class BSPointerHandle
{
public:
    BSPointerHandle& operator=(BSPointerHandle other)
    {
        _handle = other._handle;
        return *this;
    }

    BSUntypedPointerHandle _handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

extern ObjectRefHandle BSUntypedPointerHandle_hNull;   // the null handle

// src: RTTI (BGSLocation)
class BGSLocation
{
public:
    virtual ~BGSLocation();
    void BGSLocation_InitializeData();   // InitializeData (src: CommonLibF4 TESForms.h, slot 0x07)

    unsigned char unknown008[0x48];
    BGSLocation* parentLoc;
    TESFaction* unreportedCrimeFaction;
    BGSMusicType* musicType;
    BGSEncounterZone* zone;
    ObjectRefHandle worldLocMarker;
    float worldLocRadius;
    float actorFadeMult;
    ObjectRefHandle horseLocMarker;
    unsigned char unknown080[0xB0];
    uint32_t lastChecked;
    bool cleared;
    bool everCleared;
};

void BGSLocation::BGSLocation_InitializeData()
{
    parentLoc = 0;
    musicType = 0;
    zone = 0;
    unreportedCrimeFaction = 0;
    worldLocMarker = BSUntypedPointerHandle_hNull;
    horseLocMarker = BSUntypedPointerHandle_hNull;
    worldLocRadius = 0.0f;
    actorFadeMult = 1.0f;
    cleared = false;
    everCleared = false;
    lastChecked = 0;
}
}   // namespace f4m_14037db70

// @f4 0x14037eaf0
// BGSLocation::LoadPartial   bgslocation.cpp:235
namespace f4m_14037eb00 {
class DispatchInterface14037eb00_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BGSLocation_LoadPartial(uint64_t arg1)
{
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14037eb00_13*>(arg1)->Invoke();
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value2;
    return callResult1;
}
}   // namespace f4m_14037eb00

// @f4 0x14037efe0
// BGSLocation::FindInFileFast   bgslocation.cpp:212
namespace f4m_14037eff0 {
// Forward declarations
struct TESFile;
struct BGSLocation;

enum ENUM_FORM_ID : __int32
{
    LCTN_ID = 0x6B
};

// Minimal TESFile - only what this function needs
struct TESFile
{
    char _pad[0x2A8];
    unsigned int m_currentform_iFormID; // FORM::iFormID at offset 0x2A8
};

// Minimal BGSLocation - only what this function needs
struct BGSLocation
{
    char _pad[0x14];
    unsigned int iFormID;          // offset 0x14 (from TESForm) // src: PDB 1.10.155
    char _pad2[0xF4];
    unsigned int uiFileOffset;     // offset 0x10C // src: PDB 1.10.155
};

// Callee declarations // src: PDB 1.10.155
bool __fastcall TESFile_GetMaster(TESFile *apFile);           // TESFile::GetMaster
void __fastcall TESFile_SetOffset(TESFile *apFile, unsigned int uiOffset); // TESFile::SetOffset
ENUM_FORM_ID __fastcall TESFile_GetTESForm(TESFile *apFile);  // TESFile::GetTESForm

// BGSLocation::FindInFileFast // src: PDB 1.10.155
unsigned __int8 __fastcall BGSLocation_FindInFileFast(BGSLocation *thisPtr, TESFile *apFile)
{
    unsigned __int8 result = 0;
    if (apFile != nullptr
        && TESFile_GetMaster(apFile)
        && (thisPtr->uiFileOffset != 0)
        && (TESFile_SetOffset(apFile, thisPtr->uiFileOffset), TESFile_GetTESForm(apFile) == LCTN_ID)
        && (apFile->m_currentform_iFormID == thisPtr->iFormID))
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_14037eff0

// @f4 0x14037f070
// BGSLocation::GetEncounterZone   bgslocation.cpp:896
namespace f4m_14037f080 {
// name: solver name (callers: location conditions, LocationAllowsReset)

struct LazyChildNode {
    uint64_t pad_00[10];
    LazyChildNode* child;
    uint64_t pad_58[2];
    LazyChildNode* created;

    LazyChildNode* GetChild(bool create);
};

// src: reasoned name (returns the cached child, creating it from the source node when asked)
LazyChildNode* LazyChildNode::GetChild(bool create)
{
    LazyChildNode* result = created;
    if (create && !result && child) {
        result = child->GetChild(true);
    }
    return result;
}
}   // namespace f4m_14037f080

// @f4 0x14037f0a0
// BGSLocation::FindLocationWithKeyword   bgslocation.cpp:911
namespace f4m_14037f0b0 {
struct MatchKey;

// Embedded matcher: slot 1 tests a key.
class Matcher
{
public:
    virtual ~Matcher();
    virtual bool Matches(MatchKey* key, void* context);
};

// Node of a singly linked chain of matchers.
struct MatcherNode
{
    uint8_t unk00[0x38];
    Matcher matcher;     // 0x38
    uint8_t unk40[0x10];
    MatcherNode* next;   // 0x50
};

// Returns the first node from node onwards whose matcher accepts key (the start node when there is no key).
MatcherNode* BGSLocation_FindLocationWithKeyword(MatcherNode* node, MatchKey* key)
{
    if (key)
    {
        bool found = false;
        while (node && !found)
        {
            if (!node->matcher.Matches(key, 0))
                node = node->next;
            else
                found = true;
        }
    }
    return node;
}
}   // namespace f4m_14037f0b0

// @f4 0x14037f120
// BGSLocation::SetLocationCleared   bgslocation.cpp:1560
namespace f4m_14037f130 {
// BGSLocation::SetLocationCleared  // src: PDB 1.10.155

struct BGSLocation {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void AddChange(uint32_t changeMask); // 0x68

    char pad08[0x12c];
    bool bCleared;     // 0x134
    bool bEverCleared; // 0x135

    void SetLocationCleared(bool val);
};

struct BGSClearLocationEvent {
    BGSLocation* pLocation;
};

extern unsigned int BGSClearLocationEvent_uiIndex;

BGSClearLocationEvent* BGSClearLocationEvent_ctor(BGSClearLocationEvent* event, BGSLocation* location);
void* BSTSingletonImplicit_QInstance();
void BGSStoryEventManager_AddEvent(void* manager, unsigned int eventIndex, BGSClearLocationEvent* event);
void TESObjectREFR_Events_SendLocationClearedChange(BGSLocation* location);

void BGSLocation::SetLocationCleared(bool val) {
    bCleared = val;
    bEverCleared = bEverCleared || val;
    if (val) {
        BGSClearLocationEvent clearLocationEvent;
        BGSClearLocationEvent_ctor(&clearLocationEvent, this);
        void* manager = BSTSingletonImplicit_QInstance();
        BGSStoryEventManager_AddEvent(manager, BGSClearLocationEvent_uiIndex, &clearLocationEvent);
        AddChange(0x80000000);
    }
    TESObjectREFR_Events_SendLocationClearedChange(this);
}
}   // namespace f4m_14037f130

// @f4 0x14037f1a0
// BGSLocation::Reset   bgslocation.cpp:1576
namespace f4m_14037f1b0 {
class BGSLocation;
struct TESDataHandlerPostBuildFileListEvent;
class TESObjectList;
class TESRegionList;

template <class Event>
class BSTEventSink;

// src: reasoned names for the typed interface over the shared array bases.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin()
    {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(data);
        return first;
    }

    T* end()
    {
        if (!size)
            return nullptr;
        return static_cast<T*>(data) + size;
    }
};

// src: modding community (event source layout).
template <class Event>
class BSTEventSource
{
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

// src: modding community (NetImmerse primitive array layout).
template <class T>
class NiTPrimitiveArray
{
public:
    virtual ~NiTPrimitiveArray();

    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t filledSize;
    uint16_t growBy;
};

// src: modding community (encounter-zone data).
class BGSEncounterZone : public TESForm
{
public:
    void SetDetachTime(unsigned int time);

    TESForm* zoneOwner;
    BGSLocation* location;
};

// src: PC_PDB_2019 (callee names).
class TESObjectCELL : public TESForm
{
public:
    BGSLocation* GetLocation();
    void SetDetachTime(unsigned int time, bool resetAll);
};

// src: modding community (form arrays and interior cell array).
class TESDataHandler
{
public:
    bool singletonInitialized;
    BSTEventSource<TESDataHandlerPostBuildFileListEvent> postBuildFileListEventSource;
    TESObjectList* objectList;
    BSTArray<TESForm*> formArrays[159];
    TESRegionList* regionList;
    NiTPrimitiveArray<TESObjectCELL*> interiorCells;
};

// src: PC_PDB_2019 (singleton pointer).
extern TESDataHandler* DAT_1458cf080;

// src: PC_PDB_2019 (class name and primary base).
class BGSLocation : public TESForm
{
public:
    void Reset();
};

// src: PC_PDB_2019 0x14037f1b0
void BGSLocation::Reset()
{
    // src: modding community (ECZN form type).
    const unsigned int encounterZoneFormType = 0x6a;
    const unsigned int resetDetachTime = UINT32_MAX;

    for (TESForm* form : DAT_1458cf080->formArrays[encounterZoneFormType]) {
        BGSEncounterZone* zone = static_cast<BGSEncounterZone*>(form);
        if (zone && zone->location == this)
            zone->SetDetachTime(resetDetachTime);
    }

    TESDataHandler* handler = DAT_1458cf080;
    const unsigned int cellCount = handler->interiorCells.size;
    for (unsigned int cellIndex = 0; cellIndex < cellCount; ++cellIndex) {
        TESObjectCELL* cell = handler->interiorCells.data[cellIndex];
        if (cell && cell->GetLocation() == this)
            cell->SetDetachTime(resetDetachTime, false);
    }
}
}   // namespace f4m_14037f1b0

// @f4 0x14037f290
// BGSLocation::IsBoss   bgslocation.cpp:1308
namespace f4m_14037f2a0 {
// addr: 0x14037f2a0
// src: public symbol name, PC_PDB_2019 0x14037f2a0
// BGSLocation::IsBoss: true when the reference carries any boss location ref type

class BGSLocationRefType_14037f2a0;

class TESObjectREFR_14037f2a0
{
public:
    // HasLocationRefType
    bool TESObjectREFR_HasLocationRefType(BGSLocationRefType_14037f2a0* apRefType) const;
};

class TESForm_14037f2a0
{
public:
    char pad00[0x1a];
    unsigned char ucFormType;                                   // 0x1a
};

enum ForEachResult_14037f2a0
{
    kContinue_14037f2a0 = 0,
    kStop_14037f2a0 = 1
};

struct BossRefTypeChecker_14037f2a0
{
    const TESObjectREFR_14037f2a0* pRef;
    bool& bFound;

    ForEachResult_14037f2a0 operator()(TESForm_14037f2a0* apForm)
    {
        bFound = apForm && apForm->ucFormType == 5 && pRef->TESObjectREFR_HasLocationRefType((BGSLocationRefType_14037f2a0*)apForm);
        return bFound ? kStop_14037f2a0 : kContinue_14037f2a0;
    }
};

struct FormArray_14037f2a0
{
    TESForm_14037f2a0** data;                                             // 0x00
    uint32_t capacity;                                          // 0x08
    uint32_t pad0c;
    uint32_t size;                                              // 0x10

    struct iterator_14037f2a0
    {
        TESForm_14037f2a0** p;
        TESForm_14037f2a0*& operator*() const { return *p; }
        iterator_14037f2a0& operator++() { ++p; return *this; }
        bool operator!=(TESForm_14037f2a0** o) const { return p != o; }
    };
    iterator_14037f2a0 begin() { iterator_14037f2a0 r; r.p = size == 0 ? 0 : data; return r; }
    TESForm_14037f2a0** end() { return size == 0 ? 0 : data + size; }

    __forceinline ForEachResult_14037f2a0 ForEach(BossRefTypeChecker_14037f2a0& arFunctor)
    {
        iterator_14037f2a0 it = begin();
        TESForm_14037f2a0** itEnd = end();
        for (; it != itEnd; ++it)
        {
            if (arFunctor(*it) == kStop_14037f2a0)
                return kStop_14037f2a0;
        }
        return kContinue_14037f2a0;
    }
};

class BGSListForm_14037f2a0
{
public:
    char pad00[0x20];
    FormArray_14037f2a0 forms;                                            // 0x20
};

extern BGSListForm_14037f2a0* DAT_1459d6520;

class BGSLocation_14037f2a0
{
public:
    // IsBoss
    static bool BGSLocation_IsBoss(const TESObjectREFR_14037f2a0& arRef);
};

bool BGSLocation_14037f2a0::BGSLocation_IsBoss(const TESObjectREFR_14037f2a0& arRef)
{
    bool bFound = false;
    if (DAT_1459d6520 && arRef.TESObjectREFR_HasLocationRefType(0))
    {
        BossRefTypeChecker_14037f2a0 checker = { &arRef, bFound };
        DAT_1459d6520->forms.ForEach(checker);
    }
    return bFound;
}
}   // namespace f4m_14037f2a0

// @f4 0x14037f350
// BGSLocation::GetBossCount   bgslocation.cpp:1328
namespace f4m_14037f360 {
// Asks the manager in DAT_1459d6520, when there is one, to fill in a 32-bit result for the given key through a visitor
// (BGSListForm_ForEachInList walks the manager with a two-word context: the key and where to write the result).
struct ResultRequest
{
	void* m_key;
	unsigned int* m_result;
};

void BGSListForm_ForEachInList(void* a_manager, ResultRequest* a_request);

extern void* DAT_1459d6520;

unsigned int BGSLocation_GetBossCount(void* a_key)
{
	unsigned int result = 0;
	if (DAT_1459d6520)
	{
		ResultRequest request;
		request.m_key = a_key;
		request.m_result = &result;
		BGSListForm_ForEachInList(DAT_1459d6520, &request);
		return result;
	}
	return 0;
}
}   // namespace f4m_14037f360

// @f4 0x14037f3a0
// BGSLocation::GetMusicType   bgslocation.cpp:932
namespace f4m_14037f3b0 {
// src: reasoned — resolves the first available data pointer in an object's
// parent chain.
void *FindInheritedObjectData(const void *object) {
  const uint8_t *data = static_cast<const uint8_t *>(object);
  void *value = *reinterpret_cast<void *const *>(data + 0x60);
  if (value)
    return value;
  const void *parent = *reinterpret_cast<void *const *>(data + 0x50);
  return parent ? FindInheritedObjectData(parent) : 0;
}
}   // namespace f4m_14037f3b0

// @f4 0x14037f740
// BGSLocation::LoadLocation   bgslocation.cpp:1084
namespace f4m_14037f750 {
extern unsigned tls_index;                // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;  // thread-local load marker

// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

// BGSLocation::HandleLocationLoad  // src: PDB 1.10.155
extern void BGSLocation_HandleLocationLoad(void* apLocation);

// src: PDB 1.10.155
struct BGSLocation
{
    char pad0[0x50];
    BGSLocation* pParentLoc;   // 0x50
    char pad58[0xB0];
    volatile int iLoadedCount; // 0x108
    char pad10C[0x1C];
    BSSpinLock LocLoadedLock;  // 0x128
};

// Holds the location's spin lock.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(BGSLocation* apLocation) : lock(&apLocation->LocLoadedLock) {}
};

// Saves the thread-local load marker on entry; the caller restores it when done.
struct GuardHolder
{
    int saved;
    GuardHolder() : saved(etMemContextS) { etMemContextS = 104; }
};

// BGSLocation::LoadLocation  // src: PDB 1.10.155
void BGSLocation_LoadLocation(BGSLocation* apLocation)
{
    GuardHolder guard;
    LockHolder holder(apLocation);

    BSSpinLock_Lock(holder.lock, nullptr);

    if (++apLocation->iLoadedCount == 1)
        BGSLocation_HandleLocationLoad(apLocation);

    BGSLocation* pParentLoc = apLocation->pParentLoc;
    if (pParentLoc != nullptr)
        BGSLocation_LoadLocation(pParentLoc);

    if (holder.lock != nullptr)
    {
        holder.lock->Unlock();
    }

    etMemContextS = guard.saved;
}
}   // namespace f4m_14037f750

// @f4 0x14037fbf0
// BGSLocation::FillUnloadedRefDataForRef   bgslocation.cpp:1208
namespace f4m_14037fc00 {
// BGSLocation_FillUnloadedRefDataForRef: fills a location record for a reference: its form ID, its worldspace (or its
// interior cell) and the packed coordinates of its exterior cell, 0x7fff7fff when there are none.

class TESObjectCELL;

class TESWorldSpace
{
public:
    unsigned char pad00[0x14];
    unsigned int formID;
};

class TESObjectCELL
{
public:
    void TESObjectCELL_GetDataXandY(short* a_x, short* a_y);

    bool IsInterior() const { return (cellFlags & 1) != 0; }

    unsigned char pad00[0x14];
    unsigned int formID;
    unsigned char pad18[0x28];
    unsigned char cellFlags;
};

class TESObjectREFR
{
public:
    unsigned char pad00[0x14];
    unsigned int formID;
    unsigned char pad18[0xa0];
    TESObjectCELL* parentCell;
};

TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* a_ref);

struct RefLocation
{
    unsigned int refID;
    unsigned int spaceID;
    unsigned int cellCoords;
};

void BGSLocation_FillUnloadedRefDataForRef(TESObjectREFR* a_ref, RefLocation* a_location)
{
    if (!a_ref) {
        return;
    }
    a_location->refID = a_ref->formID;
    TESWorldSpace* worldSpace = TESObjectREFR_GetWorldSpace(a_ref);
    TESObjectCELL* cell = a_ref->parentCell;
    if (worldSpace) {
        a_location->spaceID = worldSpace->formID;
        if (cell && !cell->IsInterior()) {
            short x;
            short y;
            cell->TESObjectCELL_GetDataXandY(&x, &y);
            a_location->cellCoords = (x << 16) | static_cast<unsigned short>(y);
            return;
        }
    } else if (cell && cell->IsInterior()) {
        a_location->spaceID = cell->formID;
        a_location->cellCoords = 0x7fff7fff;
        return;
    } else {
        a_location->spaceID = 0;
    }
    a_location->cellCoords = 0x7fff7fff;
}
}   // namespace f4m_14037fc00

// @f4 0x14037fca0
// BGSLocation::HasRefType   bgslocation.cpp:1250
namespace f4m_14037fcb0 {
struct Local20;
struct Arg2;
struct Localm28;

struct Local20
{
	unsigned char u0;
};

struct Arg2
{
	unsigned int u0;
};

struct Localm28
{
	void* p0;
	void* p8;
	void* p10;
};

void BGSLocation_ForEachSpecialRef(unsigned __int64, void*);

unsigned int BGSLocation_HasRefType(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2)
{
	Localm28 kLocalm28;
	Local20 kLocal20;
	kLocal20.u0 = 0;
	if (apArg2)
	{
	apArg2->u0 = 0;
	}
	kLocalm28.p0 = &auiArg1;
	kLocalm28.p8 = &kLocal20;
	kLocalm28.p10 = &apArg2;
	BGSLocation_ForEachSpecialRef(auiArg0, &kLocalm28);
	return kLocal20.u0;
}
}   // namespace f4m_14037fcb0

// @f4 0x14037fd00
// BGSLocation::IsRefAtLocation   bgslocation.cpp:1280
namespace f4m_14037fd10 {
extern "C" void* TESObjectREFR_GetCurrentLocation(void* self);

struct Cls_14037fd10 {
    uint8_t unk00[0x50];
    Cls_14037fd10* next;
};

extern "C" bool BGSLocation_IsRefAtLocation(Cls_14037fd10* self, Cls_14037fd10* obj, bool flag)
{
    bool found = false;
    if (obj != nullptr) {
        Cls_14037fd10* node;
        if (flag) {
            void** vtable = *reinterpret_cast<void***>(obj);
            typedef void* (__fastcall *Fn)(Cls_14037fd10*);
            node = static_cast<Cls_14037fd10*>(reinterpret_cast<Fn>(vtable[0x260 / 8])(obj));
        } else {
            node = static_cast<Cls_14037fd10*>(TESObjectREFR_GetCurrentLocation(obj));
        }
        while (node != nullptr && !found) {
            if (node == self) {
                found = true;
            } else {
                node = node->next;
            }
        }
    }
    return found;
}
}   // namespace f4m_14037fd10

// @f4 0x14037fd60
// BGSLocation::GetKeywordData   bgslocation.cpp:1684
namespace f4m_14037fd70 {
void BSReadWriteLock_LockForRead( void* lock ) throw();
void BSReadWriteLock_UnlockRead( void* lock ) throw();

struct LookupEntry  // src: reasoned
{
	void* key;
	float value;
};

struct LookupArray  // src: reasoned
{
	LookupEntry* data;
	uint64_t capacity;
	uint32_t count;

	LookupEntry* find( void* key )
	{
		LookupEntry* stop = nullptr;
		LookupEntry* it = nullptr;
		if ( count != 0 )
		{
			it = data;
			stop = it + count;
		}
		LookupEntry* found = nullptr;
		for ( ; it != stop; ++it )
		{
			if ( it->key == key )
			{
				found = it;
				break;
			}
		}
		return found;
	}
};

struct ScopedLock  // src: reasoned
{
	void* lock;
	ScopedLock( void* l ) : lock( l ) { BSReadWriteLock_LockForRead( lock ); }
	~ScopedLock()
	{
		if ( lock )
		{
			BSReadWriteLock_UnlockRead( lock );
		}
	}
};

struct LookupTableOwner  // src: reasoned
{
	uint64_t header[0x22];
	LookupArray entries;
	uint64_t extra[2];
	uint64_t lockStorage;

	float BGSLocation_GetKeywordData( void* key );  // src: reasoned
};

float LookupTableOwner::BGSLocation_GetKeywordData( void* key )
{
	ScopedLock guard( &lockStorage );
	float result = 0.0f;
	if ( key )
	{
		LookupEntry* found = entries.find( key );
		if ( found )
		{
			result = found->value;
		}
	}
	return result;
}
}   // namespace f4m_14037fd70

// @f4 0x14037ff50
// BGSLocation::GetRefTypeFlagValueCount   bgslocation.cpp:1471
namespace f4m_14037ff60 {
struct Query {
    __forceinline Query(void* owner, void* target, uint32_t flags, bool first, bool second) : owner(owner), result(0), target(target), flags(flags), first(first), second(second), results(0) {}

    void* owner;
    void* result;
    void* target;
    uint32_t flags;
    bool first;
    bool second;
    uint8_t pad1e[2];
    union {
        uint64_t results;
        struct {
            uint32_t value;
            uint32_t extra;
        };
    };
};

void BGSLocation_ForEachSpecialRef_2(void* owner, Query* query);

// Runs a query and returns its value.
uint32_t BGSLocation_GetRefTypeFlagValueCount(void* owner, void* target, uint32_t flags, bool first, uint32_t* extra, bool second) {
    Query query(owner, target, flags, first, second);
    BGSLocation_ForEachSpecialRef_2(owner, &query);
    if (extra) {
        *extra = query.extra;
    }
    return query.value;
}
}   // namespace f4m_14037ff60

// @f4 0x14037ffb0
// BGSLocation::CheckLocationCleared   bgslocation.cpp:1484
namespace f4m_14037ffc0 {
// src: PC_PDB_2019 0x14037ffc0 — BGSLocation::CheckLocationCleared

extern "C" void* DAT_1459d6520;
extern "C" char DAT_142c4bb83[];

extern "C" void BGSLocation_ForEachSpecialRef_2(void* location, void* counter);
extern "C" void BGSLocation_SetLocationCleared(void* location, bool cleared);
extern "C" void* BSTSingletonImplicit_QInstance_2();
extern "C" void* BGSAudio_QDungeonClearedMusic();
extern "C" void BSMusicEvent_ProcessEvent(const void* event);
extern "C" void* LocationCleared_QEventSource();
extern "C" void BSTEventSource_Notify(void* source, const void* event);

// The keyword-form subobject at offset 0x38: virtual slot 1 tests a keyword.
class KeywordChecker {
public:
    virtual bool FirstSlot(void* keyword, unsigned int flags);
    virtual bool HasKeyword(void* keyword, unsigned int flags);
};

struct DefaultObjectManager {
    char pad[0x818];
    void* clearedKeyword;
};

struct RefTypeFlagCheckCounter {
    void* location;
    void* flagTable;
    uint64_t reserved10;
    uint32_t reserved18;
    uint8_t flag1c;
    uint8_t flag1d;
    uint32_t matched20;
    uint32_t count;
};

struct BSMusicEvent {
    void* source;
    uint32_t type;
    const char* name;
};

struct LocationClearedEvent {
    uint32_t cleared;
};

class BGSLocation {
public:
    char pad00[0x38];
    KeywordChecker keywordChecker;
    char pad40[0xF0];
    uint32_t uiLastChecked;
    bool bCleared;
    char pad138[0x8];

    bool CheckLocationCleared(unsigned int auiCurrentTime, bool abForceCheck);
};

bool BGSLocation::CheckLocationCleared(unsigned int auiCurrentTime, bool abForceCheck)
{
    if (!abForceCheck && auiCurrentTime - uiLastChecked == 0)
        return bCleared;

    uiLastChecked = auiCurrentTime;
    const bool wasCleared = bCleared;

    {
        RefTypeFlagCheckCounter counter;
        counter.flagTable = DAT_1459d6520;
        counter.location = this;
        counter.reserved10 = 0;
        counter.reserved18 = 0;
        counter.flag1c = 1;
        counter.flag1d = 1;
        counter.matched20 = 0;
        counter.count = 0;

        BGSLocation_ForEachSpecialRef_2(this, &counter);

        if (counter.count != 0)
            BGSLocation_SetLocationCleared(this, counter.matched20 >= counter.count);
    }

    LocationClearedEvent clearedEvent;
    if (wasCleared != bCleared && bCleared) {
        DefaultObjectManager* manager = static_cast<DefaultObjectManager*>(BSTSingletonImplicit_QInstance_2());
        if (keywordChecker.HasKeyword(manager->clearedKeyword, 0)) {
            void* music = BGSAudio_QDungeonClearedMusic();
            if (music) {
                BSMusicEvent event = { static_cast<char*>(music) + 0x20, 0, DAT_142c4bb83 };
                BSMusicEvent_ProcessEvent(&event);
            }
            BSTEventSource_Notify(LocationCleared_QEventSource(), &clearedEvent);
        }
    }

    return bCleared;
}
}   // namespace f4m_14037ffc0

// @f4 0x1403800c0
// BGSLocation::OutputSpecialRefData   bgslocation.cpp:1522
namespace f4m_1403800d0 {
// Formats the object into the supplied result record.
void BGSLocation_ForEachSpecialRef_3(void* object, void* result);

// A single boolean result slot, zero-initialized before the formatter runs.
struct ResultRecord {
    bool ready;
};

class SomeClass {
public:
    void BGSLocation_OutputSpecialRefData();
};

void SomeClass::BGSLocation_OutputSpecialRefData() {
    ResultRecord result = {};
    BGSLocation_ForEachSpecialRef_3(this, &result);
}
}   // namespace f4m_1403800d0

// @f4 0x140380310
// BGSLocation::AddNewUnloadedRef   bgslocation.cpp:2165
namespace f4m_140380320 {
template <class T>
struct BSTArray
{
    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

struct TESObjectREFR;
struct BGSLocation;
struct Object5;

struct VTable13
{
    void* pad0[0x0d];
    void* vf13;
};

struct TESObjectREFR
{
    VTable13* vtable;
    uint8_t pad8[0xc];
    int m14;
    uint8_t pad18[0xe8];
    void* m100;
};

struct BGSLocation
{
    VTable13* vtable;
    uint8_t pad8[0xb0];
    BSTArray<uint32_t> NewUnloadedRefsA;
    uint8_t padd0[0x38];
    volatile int iLoadedCount;
};

struct Object5
{
    uint8_t pad0[0xb8];
    BSTArray<uint32_t> NewUnloadedRefsA;
    uint8_t padd0[0x38];
    volatile int iLoadedCount;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c4a948[];
extern void* DAT_1458d0888;
BGSLocation* ExtraDataList_GetLocation(void*);
void ExtraDataList_SetLocation(void*, BGSLocation*);
unsigned char TESForm_IsCreated(void*, void*);
void* BGSDynamicPersistenceManager_PromoteReference(void*, void*, void*);
void* BGSDynamicPersistenceManager_DemoteReference(void*, void*, void*, bool);
void* RemoveFirstEqual_f(void*, void*);
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

void BGSLocation_AddNewUnloadedRef(BGSLocation* apThis, TESObjectREFR* apRef)
{
    StackObj20 tmp;
    uint32_t tmp2;
    if (apRef)
    {
        if (TESForm_IsCreated(apRef, apRef) != 0)
        {
            Object5* result = (Object5*)ExtraDataList_GetLocation(*(void**)((uint8_t*)apRef + 0x100));
            uint32_t value = *(uint32_t*)((uint8_t*)apRef + 0x14);
            BSTArray<uint32_t>* arr = &apThis->NewUnloadedRefsA;
            tmp.m0 = DAT_142c4a948;
            tmp.m8 = arr;
            auto t2 = arr->capacity;
            uint32_t index = BSTArrayBase_AddUninitialized((uint8_t*)arr + 0x10, &tmp, t2, 4);
            uint32_t* dst = arr->data + index;
            if (dst != 0)
                *dst = value;
            ExtraDataList_SetLocation(*(void**)((uint8_t*)apRef + 0x100), apThis);
            ((void (__fastcall *)(TESObjectREFR*, int))apRef->vtable->vf13)(apRef, 0x40000000);
            auto t1 = apThis->vtable->vf13;
            ((void (__fastcall *)(BGSLocation*, int))t1)(apThis, 0x20000000);
            if ((apThis->iLoadedCount) != 0)
                BGSDynamicPersistenceManager_PromoteReference(DAT_1458d0888, apRef, apThis);
            if (result != 0)
            {
                tmp2 = *(uint32_t*)((uint8_t*)apRef + 0x14);
                RemoveFirstEqual_f(&result->NewUnloadedRefsA, &tmp2);
                if (result->iLoadedCount != 0)
                    BGSDynamicPersistenceManager_DemoteReference(DAT_1458d0888, apRef, result, false);
            }
        }
    }
}
}   // namespace f4m_140380320

// @f4 0x140380440
// BGSLocation::AddNewSpecialRef   bgslocation.cpp:2197
namespace f4m_140380450 {
// src: PC_PDB_2019 0x140380450
// BGSLocation::AddNewSpecialRef

class BGSLocation;
class BGSLocationRefType;
class ExtraDataList;
class TESObjectREFR;

template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

struct Ctx_140383b40
{
    TESObjectREFR* ref;
    bool* removed;
};

class Array_140383b40
{
public:
    void ForEachRemovable(Ctx_140383b40& ctx, bool remove);
};

template <class T, class Allocator>
class BSTArray : public Array_140383b40
{
public:
    Allocator allocator;
    BSTArrayBase base;
    T* data;
};

class TESForm
{
public:
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void SetModified(uint32_t flags) = 0;

    bool IsCreated() const;

    unsigned char pad0[0x0c];
    uint32_t uiFileOffset;
    unsigned char pad1[0x08];
};

class TESObjectREFR : public TESForm
{
public:
    BGSLocationRefType* GetFirstLocationRefType() const;

    unsigned char pad2[0xe0];
    ExtraDataList* spExtraList;
};

class ExtraDataList
{
public:
    BGSLocation* GetLocation() const;
    void SetLocation(BGSLocation* location);
    void AddLocationRefType(BGSLocationRefType* type);
};

typedef BSTTuple<BGSLocationRefType*, uint32_t> SpecialRefData;

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& array, const T& value);

class BGSLocation : public TESForm
{
public:
    void AddNewSpecialRef(TESObjectREFR* apRef, BGSLocationRefType* apLRT);

    unsigned char pad3[0xb0];
    BSTArray<SpecialRefData, BSTArrayHeapAllocator> NewSpecialRefsA;
};

// src: PC_PDB_2019 0x140380450
void BGSLocation::AddNewSpecialRef(TESObjectREFR* apRef, BGSLocationRefType* apLRT)
{
    if (!apRef)
        return;
    if (!apRef->IsCreated())
        return;

    BGSLocation* loc = apRef->spExtraList->GetLocation();
    if (loc && apRef->GetFirstLocationRefType())
    {
        bool bremoved = false;
        Ctx_140383b40 ctx = {apRef, &bremoved};
        loc->NewSpecialRefsA.ForEachRemovable(ctx, true);
        if (bremoved && (loc != this || !apLRT))
            loc->SetModified(0x10000000);
    }

    if (apLRT)
    {
        SpecialRefData newdata = {apLRT, apRef->uiFileOffset};
        AddUnique<SpecialRefData>(NewSpecialRefsA, newdata);
        SetModified(0x10000000);
        apRef->spExtraList->AddLocationRefType(apLRT);
        apRef->spExtraList->SetLocation(this);
        apRef->SetModified(0x40000000);
    }
}
}   // namespace f4m_140380450

// @f4 0x140380560
// BGSLocation::RemoveNewRefFromInvalidLocations   bgslocation.cpp:2240
namespace f4m_140380570 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    bool IsCreated() const;

    char cTESForm[0x20];
};

class BGSLocation;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BGSLocation* GetLocation() const;
};

// src: PC_PDB_2019 (TESObjectREFR: its extra data list at 0x100)
class TESObjectREFR : public TESForm
{
public:
    char cTESObjectREFR[0x100 - sizeof(TESForm)];
    ExtraDataList* pExtraList;   // 0x100
};

enum
{
    FORM_TYPE_LOCATION = 107,   // 'LCTN'
};

// src: PC_PDB_2019 (TESDataHandler: the form arrays by type at 0x68)
class TESDataHandler
{
public:
    // Calls the functor for each set form of a type until it stops.
    template <class F>
    __forceinline void ForEachFormOfType(int aeType, F& arFunc)
    {
        const BSTArray<TESForm*>& kForms = pFormArrayA[aeType];
        for (BSTArray<TESForm*>::const_iterator it = kForms.begin(), itEnd = kForms.end(); it != itEnd; ++it)
        {
            if (*it && arFunc(*it) == BSContainer::Stop)
                break;
        }
    }

    char cTESDataHandler[0x68];
    BSTArray<TESForm*> pFormArrayA[159];
};

extern TESDataHandler* DAT_1458cf080;    // TESDataHandler::pinstanceS

// The lambda in BGSLocation.cpp that drops a new reference from the locations it does not belong to.
class lambda_140383260
{
public:
    lambda_140383260(BGSLocation*& arpLocation, TESObjectREFR& arRef) : rpLocation(arpLocation), rRef(arRef) {}
    BSContainer::ForEachResult lambda_15106a3c_op_call(TESForm* apForm) const;
    __forceinline BSContainer::ForEachResult operator()(TESForm* apForm) const { return lambda_15106a3c_op_call(apForm); }

    BGSLocation*& rpLocation;
    TESObjectREFR& rRef;
};

// src: PC_PDB_2019 (BGSLocation)
class BGSLocation : public TESForm
{
public:
    static void RemoveNewRefFromInvalidLocations(TESObjectREFR& arRef);
};

// src: PC_PDB_2019 0x140380570
void BGSLocation::RemoveNewRefFromInvalidLocations(TESObjectREFR& arRef)
{
    if (arRef.IsCreated())
    {
        BGSLocation* pvalidloc = arRef.pExtraList->GetLocation();
        lambda_140383260* pkRemove = &lambda_140383260(pvalidloc, arRef);
        DAT_1458cf080->ForEachFormOfType(FORM_TYPE_LOCATION, *pkRemove);
    }
}
}   // namespace f4m_140380570

// @f4 0x140380810
// BGSLocation::IsRefDead   bgslocation.cpp:1774
namespace f4m_140380820 {
extern uint8_t DAT_1459d6538;

struct HashEntry {
    uint32_t key;
    uint32_t first;
    uint32_t second;
    uint32_t unk0C;
    HashEntry* next;
    uint64_t unk18;
};

extern HashEntry* DAT_1436e8d68;
extern uint32_t DAT_1436e8d4c;
extern HashEntry* DAT_1436e8d58;

struct Pair {
    uint32_t first;
    uint32_t second;
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool IsRefMetaDataDead(uint32_t key, Pair* value);

bool BGSLocation_IsRefDead(uint32_t key)
{
    uint32_t keyCopy = key;
    Pair value;
    value.first = 0;
    value.second = 0;
    BSReadWriteLock_LockForRead(&DAT_1459d6538);
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, keyCopy, 0);
    HashEntry* found = 0;
    HashEntry* entry = 0;
    if (DAT_1436e8d68)
        entry = (HashEntry*)((uint8_t*)DAT_1436e8d68 + (size_t)((DAT_1436e8d4c - 1) & hash) * 0x18);
    if (entry && entry->next) {
        do {
            if (entry->key == keyCopy) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != DAT_1436e8d58);
    }
    bool ok = found != 0;
    if (ok) {
        value.first = found->first;
        value.second = found->second;
    }
    BSReadWriteLock_UnlockRead(&DAT_1459d6538);
    if (ok)
        return IsRefMetaDataDead(keyCopy, &value);
    return false;
}
}   // namespace f4m_140380820

// @f4 0x1403808f0
// BGSLocation::IsRefDestroyed   bgslocation.cpp:1790
namespace f4m_140380900 {
extern unsigned char DAT_1436e8d4c[];
extern unsigned char DAT_1436e8d58[];
extern unsigned char DAT_1436e8d68[];
extern unsigned char DAT_1459d6538[];
void BSCRC32_GenerateCRC(__int64, int, int);
void BSReadWriteLock_LockForRead(__int64);
unsigned char BSReadWriteLock_UnlockRead(__int64, __int64, __int64);

bool BGSLocation_IsRefDestroyed(int a0)
{
    unsigned int v1003;
    __int64 v1004;
    __int64 v1005;
    unsigned int v1020;
    __int64 v1019;
    
    unsigned int v1021;
    __int64 v1035;
    __int64 v1038;
    __int64 v1036;
    unsigned int v1037;
    
    int v_lh0;
    __int64 v1039;
    __int64 v1040;
    
    __int64 v1042;
    __int64 v1043;
    unsigned char v1044;
    __int64 v1045;
    unsigned char v1050;
    unsigned int v1059;
    unsigned char v1060;
    unsigned int v1061;
    unsigned char v1064;
    __int64 t6;
    __int64 t7;
    v1003 = (unsigned int)((unsigned int)(a0));
    v1004 = (__int64)((__int64)DAT_1459d6538);
    v1005 = (unsigned int)((unsigned int)0);
    BSReadWriteLock_LockForRead((__int64)(v1004));
    v1019 = (__int64)((__int64)&v_lh0);
    v1020 = (unsigned int)((unsigned int)0);
    v1021 = (unsigned int)(v1003);
    BSCRC32_GenerateCRC((__int64)(v1019), (int)((int)(v1021)), (int)((int)(v1020)));
    v1035 = (__int64)((__int64)(*(__int64*)DAT_1436e8d68));
    v1036 = (unsigned int)((unsigned int)(v1005));
    if (v1035 != (__int64)0) {
        __int64 v1041;
        v1037 = (unsigned int)((int)(*(int*)DAT_1436e8d4c));
        v1038 = (unsigned int)(v_lh0);
        v1039 = (unsigned int)(v1037 - (unsigned int)1);
        v1040 = (__int64)(v1039 & v1038);
        t6 = (__int64)(v1040 << (int)1);
        v1041 = (__int64)(v1040 + t6);
        t7 = (__int64)(v1041 << (int)3);
        v1042 = (__int64)(v1035 + t7);
        if (v1042 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1042) + 16) != v1005) {
                v1043 = (__int64)((__int64)(*(__int64*)DAT_1436e8d58));
                L140380960:;
                if ((int)*(int*)((char*)(v1042)) != (int)(v1003)) {
                    v1042 = (__int64)(*(__int64*)((char*)(v1042) + 16));
                    if (v1042 == (__int64)0) goto L140380977;
                    if (v1042 != v1043) goto L140380960;
                    goto L140380977;
                }
                v1036 = (__int64)(v1042);
            }
        }
    }
    L140380977:;
    v1044 = (unsigned char)(v1036 != (__int64)0);
    if (v1044 != (unsigned char)0) {
        v1005 = (unsigned int)(*(int*)((char*)(v1036) + 4));
    }
    v1045 = (__int64)((__int64)DAT_1459d6538);
    v1050 = (unsigned char)BSReadWriteLock_UnlockRead((__int64)(v1045), (__int64)(v1036), (__int64)(v1035));
    if (v1044 != (unsigned char)0) {
        v1059 = (unsigned int)((unsigned int)(v1005) >> (unsigned char)2);
        v1060 = (unsigned char)((unsigned char)(v1059) & (unsigned char)1);
        v1061 = (unsigned int)(v1060);
        return (bool)(((__int64)((int)(v1061))) != 0);
    }
    v1064 = (unsigned char)((unsigned char)0);
    return ((__int64)(v1064)) != 0;
}
}   // namespace f4m_140380900

// @f4 0x1403809b0
// BGSLocation::GetRefMetaData   bgslocation.cpp:1807
namespace f4m_1403809c0 {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

class LookupTable;
class LookupValue;
extern LookupTable DAT_1436e8d48;
extern BSSpinLock DAT_1459d6538;
bool BSTScatterTableBase_GetAtImpl(LookupTable* table, const uint32_t& key, LookupValue* value);

// src: locked hash lookup by a 32-bit key; the callee copies the mapped value on a hit.
bool FindLockedMapValue(uint32_t key, LookupValue* value)
{
    BSReadWriteLock_LockForRead(&DAT_1459d6538);
    bool found = BSTScatterTableBase_GetAtImpl(&DAT_1436e8d48, key, value);
    BSReadWriteLock_UnlockRead(&DAT_1459d6538);
    return found;
}
}   // namespace f4m_1403809c0

// @f4 0x140380cc0
// BGSLocation::SetRefMetaDataFlag   bgslocation.cpp:1850
namespace f4m_140380cd0 {
// src: PC_PDB_2019 0x140380cd0
// BGSLocation::SetRefMetaDataFlag

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiKey, unsigned int uiSeed);
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

struct SpecialRefMetaData
{
    enum FLAG
    {
        kFlag_0 = 0,
        kFlag_1 = 1
    };

    unsigned int uiFlags;       // 0x00
    unsigned int uiUnknown04;   // 0x04
};

struct SpecialRefMetaDataEntry
{
    unsigned int             uiRefID;      // 0x00
    SpecialRefMetaData       value;        // 0x04
    unsigned int             uiUnknown0C;  // 0x0C
    SpecialRefMetaDataEntry* pNext;        // 0x10
};

class SpecialRefMetaDataMap
{
public:
    unsigned int             uiUnknown00;   // 0x00
    unsigned int             uiCapacity;    // 0x04
    unsigned int             uiUnknown08;   // 0x08
    unsigned int             uiUnknown0C;   // 0x0C
    SpecialRefMetaDataEntry* pChainEnd;     // 0x10
    unsigned int             uiUnknown18;   // 0x18
    unsigned int             uiUnknown1C;   // 0x1C
    SpecialRefMetaDataEntry* pTable;        // 0x20
};

extern SpecialRefMetaDataMap DAT_1436e8d48;
extern BSReadWriteLock DAT_1459d6538;

class BGSLocation
{
public:
    static bool IsRefDisabled(unsigned int auiRefID);
    static void SetRefMetaData(unsigned int auiRefID, const SpecialRefMetaData& arMetaData);
    static void SetRefMetaDataFlag(unsigned int auiRefID, SpecialRefMetaData::FLAG aeFlag, bool abVal);
};

void BGSLocation::SetRefMetaDataFlag(unsigned int auiRefID, SpecialRefMetaData::FLAG aeFlag, bool abVal)
{
    unsigned int uiFlags = 0;
    SpecialRefMetaData metadata;

    metadata.uiUnknown04 = 0;

    DAT_1459d6538.LockForRead();

    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, auiRefID, 0);

    SpecialRefMetaDataEntry* pEntry = 0;
    SpecialRefMetaDataEntry* pBucket = DAT_1436e8d48.pTable;
    if (pBucket)
    {
        pBucket += uiCRC & (DAT_1436e8d48.uiCapacity - 1);
        if (pBucket && pBucket->pNext)
        {
            do
            {
                if (pBucket->uiRefID == auiRefID)
                {
                    pEntry = pBucket;
                    break;
                }
                pBucket = pBucket->pNext;
            }
            while (pBucket && pBucket != DAT_1436e8d48.pChainEnd);
        }
    }

    bool bFound = pEntry != 0;
    if (bFound)
    {
        uiFlags = pEntry->value.uiFlags;
        metadata.uiUnknown04 = pEntry->value.uiUnknown04;
    }

    DAT_1459d6538.UnlockRead();

    if (abVal)
        uiFlags |= 1 << aeFlag;
    else
        uiFlags &= ~(1 << aeFlag);

    metadata.uiFlags = uiFlags;

    if (!bFound && aeFlag != 1)
    {
        if (BGSLocation::IsRefDisabled(auiRefID))
            uiFlags |= 2;
        else
            uiFlags &= ~2u;

        metadata.uiFlags = uiFlags;
    }

    BGSLocation::SetRefMetaData(auiRefID, metadata);
}
}   // namespace f4m_140380cd0

// @f4 0x140380dd0
// BGSLocation::SetRefMetaDataSeenTime   bgslocation.cpp:1867
namespace f4m_140380de0 {
extern unsigned char g_1436e8d4c[];
extern unsigned char g_1436e8d58[];
extern unsigned char g_1436e8d68[];
extern unsigned char g_1459d6538[];
unsigned char BGSLocation_IsRefDisabled(int);
void BGSLocation_SetRefMetaData(int, __int64);
void BSCRC32_GenerateCRC(__int64, int, int);
void BSReadWriteLock_LockForRead(__int64);
void BSReadWriteLock_UnlockRead(__int64, __int64, __int64);

void BGSLocation_SetRefMetaDataSeenTime(int a0, int a1)
{
    unsigned int v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    struct { int f0; int f4; } v_lh2;
    unsigned int v1010;
    __int64 v1024;
    unsigned int v1025;
    unsigned int v1026;
    __int64 v1040;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;
    int v_lh0;
    __int64 v1044;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1048;
    unsigned char v1049;
    __int64 v1050;
    unsigned int v1064;
    unsigned char v1069;
    unsigned int v1078;
    __int64 v1079;
    unsigned int v1080;
    __int64 t6;
    __int64 t7;
    v1006 = (unsigned int)((unsigned int)(a0));
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (__int64)((__int64)g_1459d6538);
    v1009 = (unsigned int)((unsigned int)(a1));
    v_lh2.f0 = (int)((unsigned int)(v1007));
    v1010 = (unsigned int)((unsigned int)(v1007));
    BSReadWriteLock_LockForRead((__int64)(v1008));
    v1024 = (__int64)((__int64)&v_lh0);
    v1025 = (unsigned int)((unsigned int)0);
    v1026 = (unsigned int)(v1006);
    BSCRC32_GenerateCRC((__int64)(v1024), (int)((int)(v1026)), (int)((int)(v1025)));
    v1040 = (__int64)((__int64)(*(__int64*)g_1436e8d68));
    v1041 = (unsigned int)((unsigned int)(v1007));
    if (v1040 != (__int64)0) {
        v1042 = (unsigned int)((int)(*(int*)g_1436e8d4c));
        v1043 = (unsigned int)(v_lh0);
        v1044 = (unsigned int)(v1042 - (unsigned int)1);
        v1045 = (__int64)(v1044 & v1043);
        t6 = (__int64)(v1045 << (int)1);
        v1046 = (__int64)(v1045 + t6);
        t7 = (__int64)(v1046 << (int)3);
        v1047 = (__int64)(v1040 + t7);
        if (v1047 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1047) + 16) != v1007) {
                v1048 = (__int64)((__int64)(*(__int64*)g_1436e8d58));
                L140380e52:;
                if ((int)*(int*)((char*)(v1047)) != (int)(v1006)) {
                    v1047 = (__int64)(*(__int64*)((char*)(v1047) + 16));
                    if (v1047 == (__int64)0) goto L140380e69;
                    if (v1047 != v1048) goto L140380e52;
                    goto L140380e69;
                }
                v1041 = (__int64)(v1047);
            }
        }
    }
    L140380e69:;
    v1049 = (unsigned char)(v1041 != (__int64)0);
    if (v1049 != (unsigned char)0) {
        v1007 = (unsigned int)(*(int*)((char*)(v1041) + 4));
        v1010 = (unsigned int)(*(int*)((char*)(v1041) + 8));
        v_lh2.f0 = (int)((unsigned int)(v1007));
    }
    v1050 = (__int64)((__int64)g_1459d6538);
    BSReadWriteLock_UnlockRead((__int64)(v1050), (__int64)(v1040), (__int64)(v1041));
    if (v1010 != v1009) {
        v_lh2.f4 = (int)(v1009);
        if (v1049 == (unsigned char)0) {
            v1064 = (unsigned int)(v1006);
            v1069 = (unsigned char)BGSLocation_IsRefDisabled((int)((int)(v1064)));
            if (v1069 != (unsigned char)0) {
                v1078 = (unsigned int)((unsigned int)(v1007) | (unsigned int)2);
            } else {
                v1078 = (unsigned int)((unsigned int)(v1007) & (unsigned int)(-3));
            }
            v_lh2.f0 = (int)(v1078);
        }
        v1079 = (__int64)((__int64)&v_lh2);
        v1080 = (unsigned int)(v1006);
        BGSLocation_SetRefMetaData((int)((int)(v1080)), (__int64)(v1079));
    }
    return;
}
}   // namespace f4m_140380de0

// @f4 0x140380ed0
// BGSLocation::GetUnreportedCrimeFactionForRef   bgslocation.cpp:1887
namespace f4m_140380ee0 {
struct ChainNode_140380ee0 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint64_t unk28;      
    uint64_t unk30;      
    uint64_t unk38;      
    uint64_t unk40;      
    uint64_t unk48;      
    ChainNode_140380ee0* next;      
    void* value;                    
};

ChainNode_140380ee0* TESObjectREFR_GetCurrentLocation(void* owner);

void* BGSLocation_GetUnreportedCrimeFactionForRef(void* owner)
{
    void* result = nullptr;
    if (owner != nullptr)
    {
        ChainNode_140380ee0* node = TESObjectREFR_GetCurrentLocation(owner);
        while (node != nullptr && result == nullptr)
        {
            result = node->value;
            node = node->next;
        }
    }
    return result;
}
}   // namespace f4m_140380ee0

// @f4 0x140380f10
// BGSLocation::SetPluginLocData   bgslocation.cpp:1907
#pragma push_macro("BGSLocation_140380f20")
#pragma push_macro("BSPointerHandle_140380f20")
#pragma push_macro("BSUntypedPointerHandle_140380f20")
namespace f4m_140380f20 {
// addr: 0x140380f20
// src: reasoned from PC_PDB_2019 0x140380f20
// BGSLocation::SetPluginLocData: keeps the plugin-supplied location data of one reference.
// A non-zero location id stores reference to location in the plugin location table,
// id 0 removes the reference from it.

#define BGSLocation_140380f20 BGSLocation
#define BSUntypedPointerHandle_140380f20 BSUntypedPointerHandle
#define BSPointerHandle_140380f20 BSPointerHandle

// The memory context of the current thread; the table work below runs in context 0x68.
extern __declspec(thread) unsigned int etMemContextS;

class TESObjectREFR;

// A raw pointer handle: the index into the engine's reference table plus a tag.
template <int A, int B>
class BSUntypedPointerHandle_140380f20
{
public:
    unsigned int m_uiHandle;   // +0x00
};

// A typed wrapper around one of those handles, passed by address.
template <class T, class H>
class BSPointerHandle_140380f20 : public H
{
public:
    BSPointerHandle_140380f20(const BSPointerHandle_140380f20& arOther);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed) throw();
}

// The lookup table that keeps one value per reference.
struct ScatterTable_140380f20
{
    uint8_t unk00[0x40];
};

extern ScatterTable_140380f20 DAT_1436e8c88;   // the table itself
extern void* DAT_1436e8ca8;                     // the free-entry sentinel of the table

struct NoOpPreviousValueFunctor_140380f20
{
    uint8_t unk00;
};

typedef BSPointerHandle_140380f20<TESObjectREFR, BSUntypedPointerHandle_140380f20<21, 5> > Handle_140380f20;

extern "C" bool BSTScatterTableKernel_SetAt(ScatterTable_140380f20& arTable, void* apEntry, unsigned int auiHash,
                              const Handle_140380f20& akKey, const unsigned int& auiValue,
                              NoOpPreviousValueFunctor_140380f20& arFunctor) throw();
extern "C" void BSTScatterTableBase_Rehash(ScatterTable_140380f20& arTable) throw();
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable_140380f20& arTable, void* apEntry, unsigned int auiHash,
                              const Handle_140380f20& akKey, unsigned int& arValue) throw();

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext_140380f20
{
public:
    explicit ScopedMemoryContext_140380f20(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext_140380f20() { etMemContextS = uiPrevious; }

private:
    unsigned int uiPrevious;
};

// Store one reference in the table, rehashing while it is full.
static inline void InsertLocData_140380f20(ScatterTable_140380f20& arTable, unsigned int auiHash,
                                           const Handle_140380f20& akKey, const unsigned int& auiValue)
{
    NoOpPreviousValueFunctor_140380f20 kFunctor;
    while (!BSTScatterTableKernel_SetAt(arTable, DAT_1436e8ca8, auiHash, akKey, auiValue, kFunctor))
        BSTScatterTableBase_Rehash(arTable);
}

// Drop the reference from the table; the value slot is handed over for the removed entry.
static inline void RemoveLocData_140380f20(ScatterTable_140380f20& arTable, unsigned int auiHash,
                                           const Handle_140380f20& akKey, unsigned int& arValue)
{
    BSTScatterTableKernel_ConditionalRemoveAt(arTable, DAT_1436e8ca8, auiHash, akKey, arValue);
}

class BGSLocation_140380f20
{
public:
    static void SetPluginLocData(Handle_140380f20 ahRef, unsigned int auiLocID);
};

void BGSLocation_140380f20::SetPluginLocData(Handle_140380f20 ahRef, unsigned int auiLocID)
{
    ScopedMemoryContext_140380f20 kContext(0x68);

    if (auiLocID)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, ahRef.m_uiHandle, 0);
        InsertLocData_140380f20(DAT_1436e8c88, uiHash, ahRef, auiLocID);
    }
    else
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, ahRef.m_uiHandle, 0);
        RemoveLocData_140380f20(DAT_1436e8c88, uiHash, ahRef, auiLocID);
    }
}
}   // namespace f4m_140380f20
#pragma pop_macro("BGSLocation_140380f20")
#pragma pop_macro("BSPointerHandle_140380f20")
#pragma pop_macro("BSUntypedPointerHandle_140380f20")

// @f4 0x140381020
// BGSLocation::GetPluginLocData   bgslocation.cpp:1920
namespace f4m_140381030 {
// src: PC_PDB_2019 0x140381030
// Shared/TESForms/World/BGSLocation.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
        {
            rValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& kOther) : uiHandle(kOther.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& kOther) const { return uiHandle == kOther.uiHandle; }

    unsigned int uiHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <>
struct BSTScatterTableDefaultHashPolicy<ObjectRefHandle>
{
    unsigned int operator()(const ObjectRefHandle& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey.uiHandle, 0);
        return uiHash;
    }
};

class BGSLocation
{
public:
    static unsigned int GetPluginLocData(ObjectRefHandle ahRef);
};

// plugin location data, by reference handle
extern BSTHashMap<ObjectRefHandle, unsigned int, BSTDefaultScatterTable> BGSLocation_PluginLocData;

unsigned int BGSLocation::GetPluginLocData(ObjectRefHandle ahRef)
{
    unsigned int uiData = 0;
    BGSLocation_PluginLocData.GetValue(ahRef, uiData);
    return uiData;
}
}   // namespace f4m_140381030

// @f4 0x140381320
// BGSLocation::RemoveLocationLink   bgslocation.cpp:1982
namespace f4m_140381330 {
extern void BSCRC32_GenerateCRC(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
};

template <class T> class BSTArray {
public:
  BSTArrayHeapAllocator alloc;
  BSTArrayBase base;
  unsigned size() const { return base.size; }
  T &operator[](unsigned i) { return static_cast<T *>(alloc.data)[i]; }
};
typedef BSTArray<BSTTuple<unsigned, unsigned> > LinkArray;
extern void BSTArray_Remove(LinkArray *self, unsigned aiIndex,
                          unsigned aiHowMany);
extern void *BSTArray_scalar_deleting_destructor(LinkArray *self, unsigned arg0);

template <class Key, class Value> struct BSTHashMap {
  struct Entry {
    Key key;
    Value value;
    Entry *next;
  };
  void *allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
extern BSTHashMap<unsigned, LinkArray *> BGSLocation_LocLinkMap;

class BGSKeyword : public TESForm {};
class BGSLocation : public TESForm {
public:
  static void RemoveLocationLink(const BGSLocation &arLoc1,
                                 const BGSLocation &arLoc2,
                                 const BGSKeyword &arKey);
};

namespace LocationLinked {
struct Event {
  const BGSLocation *pLoc1;
  const BGSLocation *pLoc2;
  const BGSKeyword *pKey;
  bool bAdded;
};
}
struct LocationLinkedSource;
extern LocationLinkedSource *LocationLinked_QEventSource();
extern void BSTEventSource_Notify_2(LocationLinkedSource *self,
                          const LocationLinked::Event &arEvent);

// src: PC_PDB_2019 0x140381330
void BGSLocation::RemoveLocationLink(const BGSLocation &arLoc1,
                                     const BGSLocation &arLoc2,
                                     const BGSKeyword &arKey) {
  typedef BSTHashMap<unsigned, LinkArray *>::Entry Entry;
  unsigned uiFirst, uiSecond;
  if (arLoc1.iFormID > arLoc2.iFormID) {
    uiFirst = arLoc1.iFormID;
    uiSecond = arLoc2.iFormID;
  } else {
    uiFirst = arLoc2.iFormID;
    uiSecond = arLoc1.iFormID;
  }
  unsigned uiKey = arKey.iFormID;
  unsigned hash;
  BSCRC32_GenerateCRC(hash, uiKey, 0);
  Entry *found = 0;
  if (BGSLocation_LocLinkMap.entries) {
    Entry *cursor =
        BGSLocation_LocLinkMap.entries + ((BGSLocation_LocLinkMap.capacity - 1) & size_t(hash));
    if (cursor && cursor->next) {
      do {
        if (cursor->key == uiKey) {
          found = cursor;
          break;
        }
        cursor = cursor->next;
      } while (cursor && cursor != BGSLocation_LocLinkMap.sentinel);
    }
  }
  bool hit = found != 0;
  LinkArray *pArray;
  if (hit)
    pArray = found->value;
  if (hit && pArray) {
    unsigned uiIndex = (unsigned)-1;
    for (unsigned i = 0; i < pArray->size() && uiIndex == (unsigned)-1; ++i) {
      if ((*pArray)[i].first == uiFirst && (*pArray)[i].second == uiSecond)
        uiIndex = i;
    }
    if (uiIndex != (unsigned)-1) {
      BSTArray_Remove(pArray, uiIndex, 1);
      if (pArray->size() == 0) {
        unsigned uiEraseKey = arKey.iFormID;
        unsigned eraseHash;
        BSCRC32_GenerateCRC(eraseHash, uiEraseKey, 0);
        if (BGSLocation_LocLinkMap.entries) {
          Entry *entry = BGSLocation_LocLinkMap.entries +
                         ((BGSLocation_LocLinkMap.capacity - 1) & size_t(eraseHash));
          if (entry->next) {
            Entry *previous = 0;
            do {
              if (entry->key == uiEraseKey) {
                Entry *next = entry->next;
                if (next == BGSLocation_LocLinkMap.sentinel) {
                  if (previous)
                    previous->next = BGSLocation_LocLinkMap.sentinel;
                  entry->next = 0;
                } else {
                  entry->next = 0;
                  memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                  next->next = 0;
                }
                ++BGSLocation_LocLinkMap.freeCount;
                break;
              }
              previous = entry;
              entry = entry->next;
            } while (entry != BGSLocation_LocLinkMap.sentinel);
          }
        }
        BSTArray_scalar_deleting_destructor(pArray, 1);
      }
      LocationLinked::Event kEvent = {&arLoc1, &arLoc2, &arKey, false};
      BSTEventSource_Notify_2(LocationLinked_QEventSource(), kEvent);
    }
  }
}
}   // namespace f4m_140381330

// @f4 0x140381520
// BGSLocation::AreLocationsLinked   bgslocation.cpp:2011
namespace f4m_140381530 {
// TESForm  // src: PDB 1.10.155
struct TESForm {
    void* vftable;                  // +0x00
    void* pSourceFiles;             // +0x08
    uint32_t iFormFlags;            // +0x10
    uint32_t iFormID;               // +0x14
};

// BGSLocation  // src: PDB 1.10.155
struct BGSLocation : TESForm {
};

// BGSKeyword  // src: PDB 1.10.155
struct BGSKeyword : TESForm {
};

// BSTTuple<unsigned int, unsigned int>  // src: PDB 1.10.155
struct LocPair {
    uint32_t first;                 // +0x00
    uint32_t second;                // +0x04
};

// BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct LocationLinkArray {
    BSTArrayHeapAllocator allocator;   // +0x00
    BSTArrayBase base;                 // +0x10
};

// BSTScatterTableEntry<unsigned int, LocationLinkArray *>  // src: PDB 1.10.155
struct LocLinkEntry {
    uint32_t Key;                   // +0x00
    uint32_t pad04;                 // +0x04
    LocationLinkArray* Value;       // +0x08
    LocLinkEntry* pNext;            // +0x10
};

extern unsigned DAT_1436e8cec;          // LocLinkMap.uiSize
extern LocLinkEntry* DAT_1436e8cf8;     // LocLinkMap.pTerminator
extern LocLinkEntry* DAT_1436e8d08;     // LocLinkMap.pTable

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC(uint32_t* outCRC, uint32_t value, uint32_t initialCRC);

// The location link map is a scatter table keyed by keyword form id.  // src: PDB 1.10.155
struct Table_140381530 {
    static bool Find(uint32_t hash, uint32_t key, LocLinkEntry*& outEntry)
    {
        LocLinkEntry* result = 0;
        LocLinkEntry* entries = DAT_1436e8d08;
        if (entries) {
            LocLinkEntry* entry = &entries[hash & (DAT_1436e8cec - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != DAT_1436e8cf8);
            }
        }
        outEntry = result;
        return result != 0;
    }
};

// BGSLocation::AreLocationsLinked  // src: PDB 1.10.155
bool BGSLocation_AreLocationsLinked(const BGSLocation* arLoc1, const BGSLocation* arLoc2, const BGSKeyword* arKey)
{
    uint32_t id1 = arLoc1->iFormID;
    uint32_t id2 = arLoc2->iFormID;
    uint32_t high_id;
    uint32_t low_id;
    if (id1 > id2) {
        high_id = id1;
        low_id = id2;
    } else {
        high_id = id2;
        low_id = id1;
    }
    uint32_t key_id = arKey->iFormID;
    uint32_t key_crc;
    BSCRC32_GenerateCRC(&key_crc, key_id, 0);
    LocLinkEntry* entry = 0;
    bool has_entry = Table_140381530::Find(key_crc, key_id, entry);
    bool result = false;
    LocationLinkArray* Value;
    if ((has_entry & has_entry) != 0 && (Value = entry->Value) != 0) {
        uint32_t iSize = Value->base.size;
        int found = -1;
        uint32_t i = 0;
        if (iSize != 0) {
            uint64_t offset = 0;
            do {
                if (found != -1)
                    break;
                const LocPair* pair = reinterpret_cast<const LocPair*>(reinterpret_cast<const char*>(Value->allocator.data) + offset);
                if (pair->first == high_id && pair->second == low_id)
                    found = i;
                ++i;
                offset += 8;
            } while (i < iSize);
        }
        result = found != -1;
    }
    return result;
}
}   // namespace f4m_140381530

// @f4 0x140381890
// BGSLocation::GetLinkedLocations   bgslocation.cpp:2073
namespace f4m_1403818a0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& aruiCRC, uint32_t auiValue, uint32_t auiSeed);
}

class BGSKeyword
{
public:
    void* pVTable;
    uint64_t uiSourceFiles;
    uint32_t uiFlags;
    uint32_t uiFormID;
};

// BSTArray<BSTTuple<unsigned int, unsigned int>>: pairs of location form ids.
class LinkedLocationArray
{
public:
    void Clear()
    {
        if (kAllocator.data)
        {
            kAllocator.Deallocate();
            kBase.size = 0;
        }
    }

    bool BSTArray_CopyTo(LinkedLocationArray& arDestination) const;

    BSTArrayHeapAllocator kAllocator;
    BSTArrayBase kBase;
};

// One slot of the keyword -> linked locations scatter table.
struct LinkedLocationEntry
{
    uint32_t uiKeywordID;
    LinkedLocationArray* pLocations;
    LinkedLocationEntry* pNext;
};

class LinkedLocationMap
{
public:
    bool GetAt(uint32_t auiKeywordID, LinkedLocationArray*& arpLocations) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKeywordID, 0);
        const LinkedLocationEntry* pFound = 0;
        if (pEntries)
        {
            const LinkedLocationEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->uiKeywordID == auiKeywordID)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = (pFound != 0);
        if (bFound)
            arpLocations = pFound->pLocations;
        return bFound;
    }

    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiFreeIndex;
    const LinkedLocationEntry* pSentinel;
    uint64_t uiAllocatorPad;
    LinkedLocationEntry* pEntries;
};

extern LinkedLocationMap BGSLocation_LocLinkMap;

class BGSLocation
{
public:
    static void GetLinkedLocations(const BGSKeyword& arKey, LinkedLocationArray& arOutArray);
};

// src: PC_PDB_2019 0x1403818a0
// Copies the location pairs linked by the keyword into the output array.
void BGSLocation::GetLinkedLocations(const BGSKeyword& arKey, LinkedLocationArray& arOutArray)
{
    arOutArray.Clear();
    LinkedLocationArray* pLocations;
    if (BGSLocation_LocLinkMap.GetAt(arKey.uiFormID, pLocations) && pLocations)
        pLocations->BSTArray_CopyTo(arOutArray);
}
}   // namespace f4m_1403818a0

// @f4 0x140381950
// BGSLocation::SaveGameStaticData   bgslocation.cpp:2083
namespace f4m_140381960 {
class BSReadWriteLock;
extern BSReadWriteLock DAT_1459d6538;
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);

class BGSSaveGameBuffer {
public:
  void SaveVariableSizedValue(unsigned aiVariableValue);
  void SaveFormID(unsigned aiFormID, unsigned aiUnusuedMetaDataArg);
};

template <class T> struct Slot {
  unsigned key;
  T value;
  Slot *next;
};
template <class T> struct Table {
  unsigned allocatorState, capacity, freeCount, freeOffset;
  Slot<T> *sentinel;
  void *allocator;
  Slot<T> *entries;
  unsigned size() const { return capacity - freeCount; }
  struct iterator {
    Slot<T> *cur;
    Slot<T> *end;
    iterator &operator++() {
      do {
        ++cur;
      } while (cur < end && !cur->next);
      return *this;
    }
    bool operator!=(const iterator &other) const { return cur != other.cur; }
  };
  iterator begin() const {
    iterator it;
    it.cur = 0;
    it.end = 0;
    if (entries) {
      it.cur = entries;
      it.end = entries + capacity;
      bool bDone = false;
      do {
        if (it.cur >= it.end)
          bDone = true;
        else if (it.cur->next)
          bDone = true;
        else
          ++it.cur;
      } while (!bDone);
    }
    return it;
  }
  Slot<T> *endSlot() const { return entries ? entries + capacity : 0; }
};

struct RefFlags {
  unsigned flags, referenceState;
};
struct FormPair {
  unsigned first, second;
};
struct PairArray {
  FormPair *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
};
struct SaveRefFlags {
  BGSSaveGameBuffer *&rBuffer;
};

extern Table<RefFlags> DAT_1436e8d48;
extern Table<PairArray *> DAT_1436e8ce8;
extern void BSTScatterTableBase_ForEachImpl(Table<RefFlags> *, SaveRefFlags *);

class BGSLocation {
public:
  static void SaveGameStaticData(BGSSaveGameBuffer *apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140381960
void BGSLocation::SaveGameStaticData(BGSSaveGameBuffer *apSaveGameBuffer) {
  BSReadWriteLock_LockForRead(&DAT_1459d6538);
  apSaveGameBuffer->SaveVariableSizedValue(DAT_1436e8d48.size());
  SaveRefFlags functor = {apSaveGameBuffer};
  BSTScatterTableBase_ForEachImpl(&DAT_1436e8d48, &functor);
  BSReadWriteLock_UnlockRead(&DAT_1459d6538);
  apSaveGameBuffer->SaveVariableSizedValue(DAT_1436e8ce8.size());
  for (Table<PairArray *>::iterator it = DAT_1436e8ce8.begin(); it.cur != DAT_1436e8ce8.endSlot(); ++it) {
    Slot<PairArray *> *pSlot = it.cur;
    if (pSlot) {
      PairArray *pArray = pSlot->value;
      if (pArray && pArray->size) {
        apSaveGameBuffer->SaveFormID(pSlot->key, 0);
        unsigned uiCount = pArray->size;
        apSaveGameBuffer->SaveVariableSizedValue(uiCount);
        for (unsigned i = 0; i < uiCount; ++i) {
          const FormPair &rPair = pArray->data[i];
          apSaveGameBuffer->SaveFormID(rPair.first, 0);
          apSaveGameBuffer->SaveFormID(rPair.second, 0);
        }
      }
    }
  }
}
}   // namespace f4m_140381960

// @f4 0x140381ee0
// BGSLocation::RevertStaticData   bgslocation.cpp:2145
namespace f4m_140381ef0 {
void BGSLocation_KillSDM();

void BGSLocation_RevertStaticData(void)
{
    BGSLocation_KillSDM();
    return;
}
}   // namespace f4m_140381ef0

// @f4 0x140381ef0
// BGSLocation::KillSDM   bgslocation.cpp:2151
namespace f4m_140381f00 {
class BGSLocation {
public:
    static void KillSDM();
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& Instance() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    void Deallocate(void* block, bool aligned);

protected:
    static void UpdateInitState(char* storage, uint32_t* initState);
};

struct SpecialRefMetaData {
    uint32_t flags;
    uint32_t seenTime;
};

void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSTScatterTableKernel_NoOpFunctor(uint32_t& formID, SpecialRefMetaData& metadata);

class LocationLinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Delete() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
        MemoryManager::Instance().Deallocate(this, false);
    }
};

template <class Value>
struct LocationMap {
    struct Entry {
        uint32_t formID;
        Value value;
        Entry* next;
    };

    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
    uint8_t unknown18[8];
    Entry* entries;
};

extern LocationMap<SpecialRefMetaData> DAT_1436e8d48;
extern LocationMap<LocationLinkArray*> DAT_1436e8ce8;
extern BSReadWriteLock DAT_1459d6538;
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextChange {
public:
    explicit MemoryContextChange(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    void Restore() const { etMemContextS = previous; }

private:
    uint32_t previous;
};

// src: PC_PDB_2019 0x140381f00
void BGSLocation::KillSDM() {
    const MemoryContextChange context(0x68);
    DAT_1459d6538.LockForWrite();
    LocationMap<SpecialRefMetaData>::Entry* metadata = DAT_1436e8d48.entries;
    if (metadata) {
        for (uint32_t remaining = DAT_1436e8d48.capacity; remaining; ++metadata) {
            --remaining;
            if (metadata->next) {
                BSTScatterTableKernel_NoOpFunctor(metadata->formID, metadata->value);
                metadata->next = nullptr;
            }
        }
    } else {
        DAT_1436e8d48.capacity = 0;
    }
    DAT_1436e8d48.freeCount = DAT_1436e8d48.capacity;
    DAT_1436e8d48.lastFree = DAT_1436e8d48.capacity;
    DAT_1459d6538.UnlockWrite();

    LocationMap<LocationLinkArray*>::Entry* links = DAT_1436e8ce8.entries;
    if (links) {
        for (uint32_t remaining = DAT_1436e8ce8.capacity; remaining; ++links) {
            --remaining;
            if (links->next) {
                if (links->value) {
                    links->value->Delete();
                }
                links->next = nullptr;
            }
        }
    } else {
        DAT_1436e8ce8.capacity = 0;
    }
    DAT_1436e8ce8.freeCount = DAT_1436e8ce8.capacity;
    DAT_1436e8ce8.lastFree = DAT_1436e8ce8.capacity;
    context.Restore();
}
}   // namespace f4m_140381f00

// @f4 0x140382060
// BGSLocation::SaveGame   bgslocation.cpp:2279
namespace f4m_140382070 {
class TESForm;
class BGSKeyword;
class BGSLocationRefType;

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveVariableSizedValue(unsigned aiVariableValue);
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveFormID(unsigned aiFormID, unsigned aiUnusuedMetaDataArg);
  template <class T> void Write(T aValue) {
    unsigned end = uiBufferPosition + sizeof(T);
    if (end > uiBufferSize)
      ExpandBuffer(end);
    *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = aValue;
    uiBufferPosition = end;
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};

#pragma pack(push, 1)
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
  unsigned char formID[3];
  unsigned changeFlags;
  bool GetFlag(unsigned bit) const { return (changeFlags >> bit) & 1; }
};
#pragma pack(pop)

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  T *entries() const { return static_cast<T *>(data); }
};

template <class K, class V> struct BSTTuple {
  K first;
  V second;
};

class TESForm {
public:
  virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
  char formData[0x18];
};

class BGSLocation : public TESForm {
public:
  struct KEYWORD_DATA {
    BGSKeyword *pKeyword;
    float fValue;
  };
  virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
  char baseData[0x98];
  BSTArray<unsigned int, BSTArrayHeapAllocator> NewUnloadedRefsA;
  BSTArray<BSTTuple<BGSLocationRefType *, unsigned int>, BSTArrayHeapAllocator>
      NewSpecialRefsA;
  char promoteData[0x28];
  BSTArray<KEYWORD_DATA, BSTArrayHeapAllocator> KeywordDataA;
  char lockData[0x8];
  unsigned uiLastChecked;
  bool bCleared;
  bool bEverCleared;
};

// src: PC_PDB_2019 0x140382070
void BGSLocation::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
  TESForm::SaveGame(apSaveGameBuffer);
  if (apSaveGameBuffer->changeFlags & 0x80000000) {
    apSaveGameBuffer->Write(bCleared);
    apSaveGameBuffer->Write(bEverCleared);
  }
  if (apSaveGameBuffer->GetFlag(30)) {
    const BSTArray<KEYWORD_DATA, BSTArrayHeapAllocator> &rArray = KeywordDataA;
    const BSTArray<KEYWORD_DATA, BSTArrayHeapAllocator> *pArray = &rArray;
    unsigned uiCount = pArray ? KeywordDataA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    for (unsigned i = 0; i < uiCount; ++i) {
      const KEYWORD_DATA &rData = pArray->entries()[i];
      apSaveGameBuffer->SaveFormID(
          reinterpret_cast<const TESForm *>(rData.pKeyword), 0);
      apSaveGameBuffer->Write(rData.fValue);
    }
  }
  if (apSaveGameBuffer->GetFlag(29)) {
    const BSTArray<unsigned int, BSTArrayHeapAllocator> &rArray =
        NewUnloadedRefsA;
    const BSTArray<unsigned int, BSTArrayHeapAllocator> *pArray = &rArray;
    unsigned uiCount = pArray ? NewUnloadedRefsA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    for (unsigned i = 0; i < uiCount; ++i)
      apSaveGameBuffer->SaveFormID(pArray->entries()[i], 0);
  }
  if (apSaveGameBuffer->GetFlag(28)) {
    const BSTArray<BSTTuple<BGSLocationRefType *, unsigned int>,
                   BSTArrayHeapAllocator> &rArray = NewSpecialRefsA;
    const BSTArray<BSTTuple<BGSLocationRefType *, unsigned int>,
                   BSTArrayHeapAllocator> *pArray = &rArray;
    unsigned uiCount = pArray ? NewSpecialRefsA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    for (unsigned i = 0; i < uiCount; ++i) {
      const BSTTuple<BGSLocationRefType *, unsigned int> &rData =
          pArray->entries()[i];
      apSaveGameBuffer->SaveFormID(
          reinterpret_cast<const TESForm *>(rData.first), 0);
      apSaveGameBuffer->SaveFormID(rData.second, 0);
    }
  }
}
}   // namespace f4m_140382070

// @f4 0x140382250
// BGSLocation::LoadGame   bgslocation.cpp:2315
namespace f4m_140382260 {
extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

// src: reasoned name (sets the thread's memory context form type, restored by hand)
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: symbol map (BSTArrayHeapAllocator::Allocate)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: symbol map (BSTArrayHeapAllocator::Reallocate)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t count)
    {
        if (count == 0) {
            if (data)
                size = 0;
        } else if (count != size && count > capacity) {
            bool allocated;
            if (capacity == 0)
                allocated = BSTArrayHeapAllocator_Allocate(this, count, sizeof(T));
            else
                allocated = BSTArrayHeapAllocator_Reallocate(this, count, size, 0, 0, sizeof(T));
            if (!allocated)
                return false;
        }
        size = count;
        return true;
    }

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// out of line in the game (symbol map)
template <>
bool BSTArray<uint32_t, BSTArrayHeapAllocator>::SetSize(uint32_t count);

// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& formID);

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormData)
class BGSLoadFormData
{
public:
    // src: reasoned name (bit of the change flags saved with the form)
    bool GetChangeFlag(uint32_t bit) const { return (uiChangeFlags >> bit) & 1; }

    uint8_t pad00[0x18];
    uint32_t uiChangeFlags;     // 18
    uint8_t pad1c[0x28 - 0x1c];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);    // slot 18

    // src: symbol map (TESForm::GetFormByNumericID)
    static TESForm* TESForm_GetFormByNumericID(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

class BGSKeyword : public TESForm
{
};

class BGSLocationRefType : public TESForm
{
};

class BGSLocation : public TESForm
{
public:
    // src: PC_PDB_2019 (BGSLocation::KEYWORD_DATA)
    struct KEYWORD_DATA
    {
        BGSKeyword* pKeyword;   // 00
        float fData;            // 08
    };

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad20[0xb8 - 0x20];
    BSTArray<uint32_t, BSTArrayHeapAllocator> NewUnloadedRefsA;                                  // b8
    BSTArray<BSTTuple<BGSLocationRefType*, uint32_t>, BSTArrayHeapAllocator> NewSpecialRefsA;   // d0
    uint8_t padE8[0x110 - 0xe8];
    BSTArray<KEYWORD_DATA, BSTArrayHeapAllocator> KeywordDataA;                                  // 110
    uint8_t pad128[0x134 - 0x128];
    bool bCleared;              // 134
    bool bEverCleared;          // 135
    uint8_t pad136[0x140 - 0x136];
};

// out of line in the game (symbol map)
template <>
bool BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator>::SetSize(uint32_t count);

// src: PC_PDB_2019 0x140382260
void BGSLocation::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FormTypeScope scope(0x68);
    TESForm::LoadGame(apLoadGameBuffer);
    if ((apLoadGameBuffer->uiChangeFlags & 0x80000000) != 0) {
        apLoadGameBuffer->LoadDataEndian(&bCleared, 1, 1);
        apLoadGameBuffer->LoadDataEndian(&bEverCleared, 1, 1);
    }
    if (apLoadGameBuffer->GetChangeFlag(30)) {
        const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
        KeywordDataA.SetSize(count);
        for (uint32_t i = 0; i < count; ++i) {
            KEYWORD_DATA& data = KeywordDataA[i];
            uint32_t formID = 0;
            apLoadGameBuffer->LoadFormID(formID);
            data.pKeyword = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(formID));
            apLoadGameBuffer->LoadDataEndian(&data.fData, 4, 4);
        }
    }
    if (apLoadGameBuffer->GetChangeFlag(29)) {
        const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
        NewUnloadedRefsA.SetSize(count);
        for (uint32_t i = 0; i < count; ++i)
            apLoadGameBuffer->LoadFormID(NewUnloadedRefsA[i]);
    }
    if (apLoadGameBuffer->GetChangeFlag(28)) {
        const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
        NewSpecialRefsA.SetSize(count);
        for (uint32_t i = 0; i < count; ++i) {
            BSTTuple<BGSLocationRefType*, uint32_t>& data = NewSpecialRefsA[i];
            uint32_t formID = 0;
            apLoadGameBuffer->LoadFormID(formID);
            data.first = dynamic_cast<BGSLocationRefType*>(TESForm_GetFormByNumericID(formID));
            apLoadGameBuffer->LoadFormID(data.second);
        }
    }
    scope.Restore();
}
}   // namespace f4m_140382260

// @f4 0x1403825b0
// <lambda_78a43bf7e52fbc5e01b0fe11406a6d10>::operator()   bgsbasealias.h:166
namespace f4m_1403825c0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_78a43bf7_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1403825c0

// @f4 0x1403825e0
// <lambda_78a43bf7e52fbc5e01b0fe11406a6d10>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1403825f0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_78a43bf7(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1403825f0

// @f4 0x140382610
// LocationCleared::`anonymous namespace'::QEventSource   bgslocation.cpp:88
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140382620 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState evtSource_f;
extern uint32_t DAT_1459d65b8;
extern void QEventSource_2_destroy_evtSource();
extern int atexit_f(void (*cleanup)());

EventSourceState* LocationCleared_QEventSource()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d65b8 & initialized) == 0) {
        DAT_1459d65b8 |= initialized;
        evtSource_f.Initialize();
        atexit_f(&QEventSource_2_destroy_evtSource);
    }
    return &evtSource_f;
}
}   // namespace f4m_140382620
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1403826b0
// LocationCleared::Notify   bgslocation.cpp:105
namespace f4m_1403826c0 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* LocationCleared_QEventSource();
void BSTEventSource_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void LocationCleared_Notify()
{
    Scratch scratch;
    BSTEventSource_Notify(LocationCleared_QEventSource(), &scratch);
}
}   // namespace f4m_1403826c0

// @f4 0x1403826e0
// LocationLinked::`anonymous namespace'::QEventSource   bgslocation.cpp:118
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1403826f0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState evtSource_2;
extern uint32_t DAT_1459d6618;
extern void QEventSource_2_destroy_evtSource_2();
extern int atexit_f(void (*cleanup)());

EventSourceState* LocationLinked_QEventSource()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d6618 & initialized) == 0) {
        DAT_1459d6618 |= initialized;
        evtSource_2.Initialize();
        atexit_f(&QEventSource_2_destroy_evtSource_2);
    }
    return &evtSource_2;
}
}   // namespace f4m_1403826f0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140382780
// LocationLinked::Notify   bgslocation.cpp:150
namespace f4m_140382790 {
// Returns the shared dispatch table.  src: reasoned name
void* LocationLinked_QEventSource();

// Dispatches a call with the packed argument block.  src: reasoned name
void BSTEventSource_Notify_2(void* table, void* arguments);

// Argument block passed to the dispatcher.  src: reasoned name
struct CallArguments {
    void* first;    // +0
    void* second;   // +8
    void* third;    // +0x10
    uint8_t flag;   // +0x18
};

// Packs the arguments and dispatches the call.  src: reasoned name
void LocationLinked_Notify(void* first, void* second, void* third, uint8_t flag)
{
    CallArguments arguments;
    arguments.first = first;
    arguments.second = second;
    arguments.third = third;
    arguments.flag = flag;
    BSTEventSource_Notify_2(LocationLinked_QEventSource(), &arguments);
}
}   // namespace f4m_140382790

// @f4 0x1403827e0
// <lambda_05377137acf1c597efe587037ff8974a>::operator()   bgslocation.cpp:868
namespace f4m_1403827f0 {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
};

struct Lambda_1403827f0
{
    TESForm** form;
    bool* changed;
    uint32_t* original;
    bool lambda_05377137_op_call(uint64_t id);
};
bool Lambda_1403827f0::lambda_05377137_op_call(uint64_t id)
{
    uint32_t formId = (uint32_t)id;
    TESForm::AddCompileIndex(formId, (*form)->GetFile(-1));
    *changed = formId != *original;
    return *changed != 0;
}
}   // namespace f4m_1403827f0

// @f4 0x140382850
// <lambda_6abf1cb53fece6a24bd0583769ccb4ff>::operator()   bgslocation.cpp:1045
namespace f4m_140382860 {
typedef uint64_t (*StoredCallback1)(uint64_t);
extern uint64_t DAT_1458d0888;
extern uint64_t pSaveLoadGame;
uint64_t TESForm_GetFormByNumericID(uint64_t);
void BGSSaveLoadGame_LoadCreatedReference(uint64_t, uint64_t);
void BGSDynamicPersistenceManager_PromoteReference(uint64_t, uint64_t, uint64_t);

uint64_t lambda_6abf1cb5_op_call(int64_t *argument1,uint32_t argument2)

{
  int64_t *value1;
  int64_t value2;
  
  value1 = (int64_t *)TESForm_GetFormByNumericID((uint64_t)(argument2));
  if (value1 == (int64_t *)0x0) {
    BGSSaveLoadGame_LoadCreatedReference((uint64_t)(pSaveLoadGame),(uint64_t)(argument2));
    value1 = (int64_t *)TESForm_GetFormByNumericID((uint64_t)(argument2));
    if (value1 == (int64_t *)0x0) {
      return 1;
    }
  }
  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x198)))((uint64_t)(value1));
  if (value2 != 0) {
    BGSDynamicPersistenceManager_PromoteReference((uint64_t)(DAT_1458d0888),(uint64_t)(value1),(uint64_t)(*(uint64_t *)(*argument1 + 0x78)));
  }
  return 1;
}
}   // namespace f4m_140382860

// @f4 0x1403828f0
// <lambda_765fab1f215d6c99b4bdf070f7c880b2>::operator()   bgslocation.cpp:1111
namespace f4m_140382900 {
// Applies the change to the object.  src: reasoned name
extern "C" void TESQuest_SetWantDormant(void* aObject, bool aFlag);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;  // 0x00
};

// The object being changed.  src: reasoned name
struct Object
{
    char pad000[0xd8];
    void* m_pD8;  // 0xD8
};

// Applies the default change when the object belongs to the owner.
// src: reasoned name
int lambda_765fab1f_op_call(Self* self, Object* obj)
{
    if (obj != NULL && obj->m_pD8 == self->m_p0)
        TESQuest_SetWantDormant(obj, false);

    return 1;
}
}   // namespace f4m_140382900

// @f4 0x140382940
// <lambda_9034dfe26c3761bfb33c610432309eb6>::operator()   bgslocation.cpp:1153
namespace f4m_140382950 {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void BGSDynamicPersistenceManager_DemoteReference(void* a, void* b, void* c, void* d);
extern "C" void* DAT_1458d0888;

extern "C" uint32_t lambda_9034dfe2_op_call(void** self, uint32_t id)
{
    void* obj = TESForm_GetFormByNumericID(id);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void* (*Fn)(void*);
        void* result = reinterpret_cast<Fn>(vtable[0x198 / 8])(obj);
        if (result != nullptr) {
            void* a = *self;
            void* b = DAT_1458d0888;
            BGSDynamicPersistenceManager_DemoteReference(b, obj, a, nullptr);
        }
    }
    return 1;
}
}   // namespace f4m_140382950

// @f4 0x1403829b0
// <lambda_9923557d297e2be7459bc7f4713eb312>::operator()   bgslocation.cpp:1163
namespace f4m_1403829c0 {
// Applies the change to the object.  src: reasoned name
extern "C" void TESQuest_SetWantDormant(void* aObject, bool aFlag);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;  // 0x00
};

// The object being changed.  src: reasoned name
struct Object
{
    char pad000[0xd8];
    void* m_pD8;  // 0xD8
};

// Applies the flagged change when the object belongs to the owner.
// src: reasoned name
int lambda_9923557d_op_call(Self* self, Object* obj)
{
    if (obj != NULL && obj->m_pD8 == self->m_p0)
        TESQuest_SetWantDormant(obj, true);

    return 1;
}
}   // namespace f4m_1403829c0

// @f4 0x140382a10
// <lambda_5dbb4ee0f7644fc3d62f6a4d42ac4a82>::operator()   bgslocation.cpp:1256
namespace f4m_140382a20 {
bool TESQuest_IsFormReserved(uint32_t id);
bool BGSLocation_IsRefDisabled(uint32_t id);
bool BGSLocation_IsRefDead(uint32_t id);

struct KeyedEntry
{
    uint64_t key;
    uint32_t id;
};

struct MatchVisitor
{
    const uint64_t* key;
    bool* found;
    int** counter;

    int lambda_5dbb4ee0_op_call(const KeyedEntry& entry);
};

int MatchVisitor::lambda_5dbb4ee0_op_call(const KeyedEntry& entry)
{
    if (entry.key == *key)
    {
        uint32_t id = entry.id;
        if (!TESQuest_IsFormReserved(id) && !BGSLocation_IsRefDisabled(id) && !BGSLocation_IsRefDead(id))
            *found = true;
        if (*counter)
            ++**counter;
    }
    if (*found && !*counter)
        return 0;
    return 1;
}
}   // namespace f4m_140382a20

// @f4 0x140382ac0
// <lambda_e4c28a652a82a5237d340bf4af195cda>::operator()   bgslocation.cpp:1314
namespace f4m_140382ad0 {
struct Form {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Container {
    bool TESObjectREFR_HasLocationRefType(Form* form);
};

// Looks through forms for one of type 5 that the container accepts.
struct FindAcceptedForm {
    uint32_t lambda_e4c28a65_op_call(Form* form);

    bool* found;
    Container* container;
};

// Checks one form and records whether it is the one looked for. Returns 1 to go on while it is not.
uint32_t FindAcceptedForm::lambda_e4c28a65_op_call(Form* form)
{
    *found = form && form->formType == 5 && container->TESObjectREFR_HasLocationRefType(form);
    return *found == false;
}
}   // namespace f4m_140382ad0

// @f4 0x140382b30
// <lambda_6733fb5b956178fa0575a24c39cae9d8>::operator()   bgslocation.cpp:1334
namespace f4m_140382b40 {
uint64_t BGSLocation_ForEachSpecialRef(uint64_t, uint64_t);

uint32_t lambda_6733fb5b_op_call(uint64_t arg1, uint64_t arg2)
{
    uint64_t localRecord1;
    struct LocalRecord2 {
        uint64_t value0;
        uint64_t value8;
        uint64_t value10;
    };
    LocalRecord2 localRecord2;
    uint8_t localRecord3;
    uint32_t localRecord4;
    uint64_t localRecord5;
    if (!(arg2 == 0)) {
        const uint8_t value161 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
        if (!(value161 != 5)) {
            const uint64_t value221 = *reinterpret_cast<const uint64_t*>(arg1);
            localRecord5 = arg2;
            localRecord1 = reinterpret_cast<uintptr_t>(&localRecord4);
            localRecord2.value0 = reinterpret_cast<uintptr_t>(&localRecord5);
            localRecord3 = 0;
            localRecord2.value8 = reinterpret_cast<uintptr_t>(&localRecord3);
            localRecord4 = 0;
            localRecord2.value10 = reinterpret_cast<uintptr_t>(&localRecord1);
            BGSLocation_ForEachSpecialRef(value221, reinterpret_cast<uintptr_t>(&localRecord2));
            const uint64_t value831 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint32_t value871 = localRecord4;
            *reinterpret_cast<uint32_t*>(value831) = (*reinterpret_cast<const uint32_t*>(value831) + value871);
        }
    }
    return 1;
}
}   // namespace f4m_140382b40

// @f4 0x140382cd0
// <lambda_b6e3d9044e7c990fec09445e9887acf9>::operator()   bgslocation.cpp:1525
namespace f4m_140382ce0 {
// src: PC_PDB_2019 0x140382ce0

class BGSListForm;
class Calendar;
class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

extern "C" const char DAT_142c4bb83[];
extern "C" const char DAT_142c50118[];

extern Calendar* DAT_1458d0ac0;
extern ConsoleLog* DAT_1458e0ae0;
extern BGSListForm* DAT_1459d6520;
extern BSReadWriteLock DAT_1459d6538;

void BSStringT_Set(void* status, const char* text, unsigned int length);
void* BSStringT_op_add(void* status, const char* text);
unsigned char BGSLocation_IsRefDisabled(unsigned int refID);
unsigned char TESObjectCELL_CheckShouldReset(unsigned int hoursPassed, unsigned int lastSeenTime, bool reset);
int BGSListForm_GetItemIndex(BGSListForm* listForm, TESForm* form);
unsigned int Calendar_GetHoursPassed(Calendar* calendar);
void BSCRC32_GenerateCRC(unsigned int& crc, unsigned int value, unsigned int initialCRC);

struct SpecialRefMetaData
{
    enum FLAG
    {
        DEAD = 0,
        DISABLED = 1,
        DESTROYED = 2,
    };

    SpecialRefMetaData() : uiFlags(0), uiLastSeenTime(0) {}
    const SpecialRefMetaData& operator=(const SpecialRefMetaData& other)
    {
        uiFlags = other.uiFlags;
        uiLastSeenTime = other.uiLastSeenTime;
        return *this;
    }
    bool GetFlag(FLAG flag) const { return (uiFlags >> flag) & 1; }

    unsigned int uiFlags;
    unsigned int uiLastSeenTime;
};

struct StatusString
{
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

struct SpecialRefData
{
    TESForm* form;
    unsigned int refID;
};

template <class T0, class T1>
struct BSTDefaultScatterTable
{
};

template <class TKey, class TValue, template <class, class> class TTable>
class BSTHashMap
{
public:
    struct Entry
    {
        TKey Key;
        TValue Value;
        unsigned char unknown00c[4];
        Entry* pNext;
    };

    bool GetAt(const TKey& key, TValue& value) const
    {
        unsigned int hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        const Entry* result = 0;
        const Entry* entry = pTable ? &pTable[(uiSize - 1) & hash] : 0;
        if (entry && entry->pNext)
        {
            const Entry* terminator = pTerminator;
            do
            {
                if (entry->Key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != terminator);
        }
        bool bFound = result != 0;
        if (bFound)
            value = result->Value;
        return bFound;
    }

    unsigned char unknown000[0xC];
    unsigned int uiSize;
    unsigned char unknown010[4];
    Entry* pTerminator;
    unsigned char unknown020[8];
    Entry* pTable;
};

extern BSTHashMap<unsigned int, SpecialRefMetaData, BSTDefaultScatterTable> BGSLocation_MetaDataMap;

int lambda_b6e3d904_op_call(void* capture, SpecialRefData* arData)
{
    (void)capture;
    unsigned int uiFlags = 0;
    StatusString status;
    status.pString = 0;
    status.sLen = 0;
    BSStringT_Set(&status, DAT_142c50118, 0);
    if (BGSLocation_IsRefDisabled(arData->refID) != 0)
        BSStringT_op_add(&status, "Disabled  ");

    unsigned int refID = arData->refID;
    SpecialRefMetaData metadata;
    unsigned int uiLastSeenTime = 0;
    DAT_1459d6538.LockForRead();
    bool found = BGSLocation_MetaDataMap.GetAt(refID, metadata);
    if (found)
    {
        uiFlags = metadata.uiFlags;
        uiLastSeenTime = metadata.uiLastSeenTime;
        metadata.uiFlags = uiFlags;
    }
    DAT_1459d6538.UnlockRead();

    if (found)
    {
        if (metadata.GetFlag(SpecialRefMetaData::DEAD))
        {
            BSStringT_op_add(&status, "Dead");
            if (uiLastSeenTime == 0xFFFFFFFFu)
            {
                BSStringT_op_add(&status, "[NR]  ");
            }
            else
            {
                unsigned int hoursPassed = Calendar_GetHoursPassed(DAT_1458d0ac0);
                if (TESObjectCELL_CheckShouldReset(hoursPassed, uiLastSeenTime, true) != 0)
                    BSStringT_op_add(&status, "[R]  ");
                else
                    BSStringT_op_add(&status, "  ");
            }
        }
        if (metadata.GetFlag(SpecialRefMetaData::DESTROYED))
            BSStringT_op_add(&status, "Destroyed  ");
    }

    const char* statusText = DAT_142c4bb83;
    const char* bossMarker = DAT_142c4bb83;
    if (DAT_1459d6520 != 0)
    {
        int itemIndex = BGSListForm_GetItemIndex(DAT_1459d6520, arData->form);
        bossMarker = itemIndex < 0 ? statusText : "[B]";
    }

    TESForm* form = arData->form;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    char* pString = status.pString;
    ConsoleLog* consoleLog = DAT_1458e0ae0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (pString != 0)
        statusText = pString;
    consoleLog->PrintLine("%s%s:  (%08X) %s", form->GetFormEditorID(), bossMarker, arData->refID, statusText);

    if (pString != 0)
        MemoryManager::Instance().Deallocate(pString, false);

    return 1;
}
}   // namespace f4m_140382ce0

// @f4 0x140382f20
// <lambda_870b872366caba6ac3437610975fd924>::operator()   bgslocation.cpp:1578
namespace f4m_140382f30 {
struct FUN_140382f30_Ref
{
    uint8_t unk00[0x28];
    void*   owner; // 0x28
};

void BGSEncounterZone_SetDetachTime(FUN_140382f30_Ref* ref, int32_t value);

// Reasoned: functor; resets references owned by the owner; continues.
struct FUN_140382f30_Functor
{
    int32_t lambda_870b8723_op_call(FUN_140382f30_Ref* ref);
    void* owner; // 0x00
};

int32_t FUN_140382f30_Functor::lambda_870b8723_op_call(FUN_140382f30_Ref* ref)
{
    if (ref->owner == owner)
        BGSEncounterZone_SetDetachTime(ref, -1);
    return 1;
}
}   // namespace f4m_140382f30

// @f4 0x140382f60
// <lambda_cc98261c4792a43c2e9e050c268c3a28>::operator()   bgslocation.cpp:1587
namespace f4m_140382f70 {
struct Target_140382f70
{
    void* current;      // 0x00

    int lambda_cc98261c_op_call(void* object);
};

void* TESObjectCELL_GetLocation(void* object);
void TESObjectCELL_SetDetachTime(void* object, int a, int b);

int Target_140382f70::lambda_cc98261c_op_call(void* object)
{
    if (TESObjectCELL_GetLocation(object) == current)
        TESObjectCELL_SetDetachTime(object, -1, 0);
    return 1;
}
}   // namespace f4m_140382f70

// @f4 0x140383050
// <lambda_91538c641aa3c1072d0359d29d6bc1cd>::operator()   bgslocation.cpp:2045
namespace f4m_140383060 {
extern "C" bool BSTSetBase_GetIsElement(void* self, void* ptr);
extern "C" void BSTScatterTableBase_SetAtIfNotPresentImpl(void* self, void* a, void* b);

struct Cls_140383060 {
    void* field0;
};

extern "C" int lambda_91538c64_op_call(Cls_140383060* self, uint8_t* ptr)
{
    void* obj = self->field0;
    bool first = BSTSetBase_GetIsElement(obj, ptr);
    if (first) {
        BSTScatterTableBase_SetAtIfNotPresentImpl(static_cast<uint8_t*>(self->field0) + 8, ptr + 4, ptr + 4);
    } else {
        bool second = BSTSetBase_GetIsElement(self->field0, ptr + 4);
        if (second) {
            BSTScatterTableBase_SetAtIfNotPresentImpl(static_cast<uint8_t*>(self->field0) + 8, ptr, ptr);
        }
    }
    return 1;
}
}   // namespace f4m_140383060

// @f4 0x1403830d0
// <lambda_af5c56db1121a4ed73ade630c3dfe139>::operator()   bgslocation.cpp:2056
namespace f4m_1403830e0 {
struct Form
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t revision;
    uint8_t type;
};

Form* TESForm_GetFormByNumericID(uint32_t formId);

struct ScrapArray;

struct ScrapAllocatorFunctor
{
    const void* dispatch;
    ScrapArray* allocator;
};

extern const void* DAT_142c49db8[];
uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ScrapAllocatorFunctor* allocator,
                       uint32_t capacity, uint32_t elementSize);

struct ScrapArray
{
    void* heap;
    Form** entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;

};

struct FormCollector
{
    const Form* source;
    ScrapArray* results;

    uint32_t lambda_af5c56db_op_call(uint32_t formId);
};

uint32_t FormCollector::lambda_af5c56db_op_call(uint32_t formId)
{
    if (formId != source->id)
    {
        Form* form = TESForm_GetFormByNumericID(formId);
        if (form && form->type == 0x6b)
        {
            ScrapArray* array = results;
            const uint32_t available = array->capacity;
            ScrapAllocatorFunctor allocator = {DAT_142c49db8, array};
            const uint32_t index = BSTArrayBase_AddUninitialized(&array->count, &allocator, available, sizeof(Form*));
            Form** slot = array->entries + index;
            if (!slot)
                return 1;
            *slot = form;
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1403830e0

// @f4 0x140383180
// <lambda_b76d3fb3e5be4f827fe5a29525598bbe>::operator()   bgslocation.cpp:2090
namespace f4m_140383190 {
// The referenced object: its first word is the target of the two calls.  src: reasoned name
struct ObjectRef {
    void* m_pObject;            // 0x00
};

// Prepares the object for the data that follows.  src: traced callee
extern "C" void BGSSaveGameBuffer_SaveFormID(void* object, int32_t value, uint32_t extra);

// Appends the data block to the object.  src: traced callee
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* object, void* data, uint32_t size,
                              uint32_t flag, uint32_t reserved);

// Prepares the referenced object and then appends an eight-byte data block.
// src: reasoned name
int32_t lambda_b76d3fb3_op_call(ObjectRef** self, const int32_t* value, void* data)
{
    BGSSaveGameBuffer_SaveFormID((*self)->m_pObject, *value, 0);
    BGSSaveGameBuffer_SaveDataEndian((*self)->m_pObject, data, 8, 1, 0);
    return 1;
}
}   // namespace f4m_140383190

// @f4 0x140383430
// <lambda_04fb77c5734a9d772b1ac16251ece864>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140383440 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_04fb77c5_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140383440

// @f4 0x1403834b0
// <lambda_1f0fef14b63b1a924df53e14ea82f3c2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403834c0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1f0fef14_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403834c0

// @f4 0x140383540
// <lambda_30beadaafcd4625d0bcd7ff57060f7e4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140383550 {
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

bool lambda_30beadaa_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140383550

// @f4 0x140383590
// <lambda_30beadaafcd4625d0bcd7ff57060f7e4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403835a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_30beadaa(ManagedObject* const& object)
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
}   // namespace f4m_1403835a0

// @f4 0x140383610
// <lambda_927fc9ce73b74bee49b4678c3615dd68>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140383620 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_927fc9ce_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140383620

// @f4 0x140383630
// <lambda_927fc9ce73b74bee49b4678c3615dd68>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140383640 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_927fc9ce(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140383640

// @f4 0x1403836e0
// <lambda_8bef89a6e378a6097ebd7c215afa58c9>::operator()   bgslocation.h:408
namespace f4m_1403836f0 {
extern "C" uint32_t lambda_5dbb4ee0_op_call(void* self, void* param);

struct FUN_1403836f0_Struct {
    void* unk00;
    uint32_t* unk08;
    void* unk10;
};

extern "C" uint32_t lambda_8bef89a6_op_call(FUN_1403836f0_Struct* self, void* src)
{
    uint64_t value = *reinterpret_cast<uint64_t*>(src);
    uint8_t* dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint64_t*>(dst) = value;
    dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint32_t*>(dst + 8) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 8);
    uint32_t result = lambda_5dbb4ee0_op_call(self->unk10, self->unk00);
    *self->unk08 = result;
    return *self->unk08;
}
}   // namespace f4m_1403836f0

// @f4 0x140383740
// <lambda_66e7241648e9237d87f19aefc8d4d945>::operator()   bgslocation.h:376
namespace f4m_140383750 {
extern "C" uint32_t RefTypeFlagCheckCounter_op_call(void* self, void* param);

struct FUN_1403836f0_Struct {
    void* unk00;
    uint32_t* unk08;
    void* unk10;
};

extern "C" uint32_t lambda_66e72416_op_call(FUN_1403836f0_Struct* self, void* src)
{
    uint64_t value = *reinterpret_cast<uint64_t*>(src);
    uint8_t* dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint64_t*>(dst) = value;
    dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint32_t*>(dst + 8) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 8);
    uint32_t result = RefTypeFlagCheckCounter_op_call(self->unk10, self->unk00);
    *self->unk08 = result;
    return *self->unk08;
}
}   // namespace f4m_140383750

// @f4 0x1403837a0
// <lambda_04c0e35ea47cff76dd84e247abd5ae5c>::operator()   bgslocation.h:408
namespace f4m_1403837b0 {
// The cached payload copied into the work item.  src: reasoned name from the access pattern.
struct CachedValue
{
    uint64_t m_first;    // +0x00
    uint32_t m_second;   // +0x08
};

struct ResultSlot
{
    uint32_t m_value;    // +0x00
};

struct Processor;

// Recomputes a result from the work item.  src: call target lambda_b6e3d904_op_call.
extern "C" uint32_t lambda_b6e3d904_op_call(Processor* processor, CachedValue* value);

// Owner holding the work item, the result slot and the processor.  src: reasoned name from field layout.
struct Context
{
    CachedValue* m_value;      // +0x00
    ResultSlot* m_result;      // +0x08
    Processor* m_processor;    // +0x10
};

// lambda_04c0e35e_op_call: copy the incoming payload, recompute the result and return it.
uint32_t lambda_04c0e35e_op_call(Context* self, const CachedValue* src)
{
    self->m_value->m_first = src->m_first;
    self->m_value->m_second = src->m_second;
    self->m_result->m_value = lambda_b6e3d904_op_call(self->m_processor, self->m_value);
    return self->m_result->m_value;
}
}   // namespace f4m_1403837b0

// @f4 0x140383820
// AddUnique<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_140383830 {
// src: PC_PDB_2019 0x140383830

class BGSLocationRefType;

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T, class U>
bool operator==(BSTTuple<T, U> const& lhs, BSTTuple<T, U> const& rhs)
{
    return lhs.first == rhs.first && lhs.second == rhs.second;
}

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

typedef BSTTuple<BGSLocationRefType*, unsigned int> LocationRefTypeIndexPair;
typedef BSTArray<LocationRefTypeIndexPair, BSTArrayHeapAllocator> LocationRefTypeIndexArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
        {
            pEntry->first = arValue.first;
            pEntry->second = arValue.second;
        }
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}

template unsigned int AddUnique<LocationRefTypeIndexPair, BSTArrayHeapAllocator>(
    LocationRefTypeIndexArray& arArray, LocationRefTypeIndexPair const& arValue);
}   // namespace f4m_140383830

// @f4 0x1403838e0
// AllocateSufficient<SpecialRefData,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_1403838f0 {
struct BSTArrayBase {
    struct IAllocatorFunctor {
        const void* dispatch;
    };

    uint32_t size;
    bool BSTArrayBase_SetAllocSize(IAllocatorFunctor& allocator, uint32_t capacity,
                       uint32_t requested, uint32_t elementSize);
};

struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;
};

struct HeapArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct HeapArrayAllocatorFunctor {
    BSTArrayBase::IAllocatorFunctor dispatch;
    BSTArrayHeapAllocator* allocator;
};

extern "C" const void* const DAT_142c4a948[];

extern "C" void AllocateSufficient_f(HeapArrayStorage& array, uint32_t additional)
{
    const uint32_t requested = array.elements.size + additional;
    if (requested > array.allocator.capacity) {
        HeapArrayAllocatorFunctor allocator = { { DAT_142c4a948 }, &array.allocator };
        array.elements.BSTArrayBase_SetAllocSize(allocator.dispatch, array.allocator.capacity, requested, 24);
    }
}
}   // namespace f4m_1403838f0

// @f4 0x140383920
// AllocateSufficient<UniqueNPCData,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_140383930 {
// A heap-allocated array of 0x18-byte entries: the block and its capacity, then
// the element count of BSTArrayBase.
struct UnkEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t newCount, uint32_t itemSize);

// Grows the array when the requested number of extra entries does not fit.
void AllocateSufficient_2(UnkEntryArray* array, uint32_t extra)
{
    if (array->size + extra > array->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor(array);
        BSTArrayBase_SetAllocSize(array, allocatorFunctor, array->capacity, array->size + extra, 0x18);
    }
}
}   // namespace f4m_140383930

// @f4 0x140383960
// AllocateSufficient<UnloadedRefData,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_140383970 {
struct TwelveByteArrayStorage {
    void* data;
    uint32_t capacity;
};
struct TwelveByteArray : TwelveByteArrayStorage {
    uint32_t size;
};
struct HeapAllocatorView {
    const void* dispatch;
    TwelveByteArray* array;
};
extern "C" const void* const DAT_142c4a948[];
extern "C" bool BSTArrayBase_SetAllocSize(uint32_t* size, HeapAllocatorView* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t elementSize);

extern "C" void AllocateSufficient_3(TwelveByteArray* array, uint32_t additional)
{
    const uint32_t elementSize = 12;
    const uint32_t requested = array->size + additional;
    if (requested > array->capacity) {
        HeapAllocatorView allocator = { DAT_142c4a948, array };
        BSTArrayBase_SetAllocSize(&array->size, &allocator, array->capacity, requested, elementSize);
    }
}
}   // namespace f4m_140383970

// @f4 0x140383e00
// BSTArray<SpecialRefData,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_dfdbac48832fb5b8e227b79ad705c74b> >   bstarray.h:614
namespace f4m_140383e10 {
// One special reference of a location: the reference type, the reference and its position.
// src: PC_PDB_2019 0x140383e10
struct SpecialRefData {
    void* pType;
    uint32_t iRefID;
    uint32_t iCellID;
    int16_t sX;
    int16_t sY;
};

struct MatchesSpecialRef;

// src: PC_PDB_2019 0x140383e10
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: reasoned from pointer traversal and index recovery.
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        iterator(BSTArray& arArray, uint32_t auiIndex) : pEntry(arArray.size == 0 ? 0 : arArray.GetData() + auiIndex) {}
        ~iterator() {}

        T& operator*() const { return *pEntry; }
        iterator& operator++()
        {
            ++pEntry;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }

        T* pEntry;
    };

    T* GetData() { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(*this, 0); }
    iterator end() { return iterator(*this, size); }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t moveCount = auiCount;
        if (size - auiIndex - auiCount < moveCount)
            moveCount = size - auiIndex - auiCount;
        MoveItems(GetData(), auiIndex, size - moveCount, moveCount, sizeof(T));
        size -= auiCount;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount) {
            if (GetData())
                size = 0;
        } else {
            MoveItems(GetData(), auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // ConditionalRemove for the special-reference matcher.
    void BSTArray_ConditionalRemove(const MatchesSpecialRef& aFunctor, bool abRemoveFast);
};

// src: reasoned from the form ID comparison.
struct MatchesSpecialRef {
    const TESForm*& pRef;

    bool operator()(const SpecialRefData& arData) const { return arData.iRefID == pRef->iFormID; }

private:
    MatchesSpecialRef& operator=(const MatchesSpecialRef&);
};

// src: PC_PDB_2019 0x140383e10
template <class T, class Allocator>
void BSTArray<T, Allocator>::BSTArray_ConditionalRemove(const MatchesSpecialRef& aFunctor, bool abRemoveFast)
{
    iterator it(0);
    if (size != 0)
        it.pEntry = GetData();
    while (true && it != iterator(*this, size)) {
        if (aFunctor(*it)) {
            if (abRemoveFast) {
                const uint32_t index = static_cast<uint32_t>(it.pEntry - GetData());
                RemoveFast(index, 1);
                it = iterator(*this, index);
            } else {
                const uint32_t index = static_cast<uint32_t>(it.pEntry - GetData());
                Remove(index, 1);
                it = iterator(*this, index);
            }
        } else {
            ++it;
        }
    }
}

template void BSTArray<SpecialRefData, BSTArrayHeapAllocator>::BSTArray_ConditionalRemove(const MatchesSpecialRef& aFunctor, bool abRemoveFast);
}   // namespace f4m_140383e10

// @f4 0x140383fa0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:606
namespace f4m_140383fb0 {
struct ScatterTableEntry140383fb0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140383fb0* next;
};

struct ScatterTable140383fb0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140383fb0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140383fb0(ScatterTable140383fb0* table, ScatterTableEntry140383fb0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140383fb0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140383fb0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140383fb0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140383fb0

// @f4 0x140384070
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:606
namespace f4m_140384080 {
struct ScatterTableEntry140384080
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140384080* next;
};

struct ScatterTable140384080
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140384080* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140384080(ScatterTable140384080* table, ScatterTableEntry140384080* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140384080* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140384080* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140384080* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140384080

// @f4 0x140384140
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:606
namespace f4m_140384150 {
struct ScatterTableEntry140384150
{
    uint32_t key;
    ScatterTableEntry140384150* next;
};

struct ScatterTable140384150
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140384150* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140384150(ScatterTable140384150* table, ScatterTableEntry140384150* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140384150* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140384150* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140384150* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140384150

// @f4 0x140384370
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::CopyTo<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140384380 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140384380Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown140384380Array;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown140384380Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_SetSize(Unknown140384380Array* array, uint32_t count);

// A pair of 32-bit values.
struct Unknown140384380Item {
    Unknown140384380Item(const Unknown140384380Item& other) : first(other.first), second(other.second) {}
    Unknown140384380Item& operator=(const Unknown140384380Item& other)
    {
        if (&other != this) {
            first = other.first;
            second = other.second;
        }
        return *this;
    }

    uint32_t first;
    uint32_t second;
};

// A position in an array.
template <class T>
class Unknown140384380Iterator {
public:
    explicit Unknown140384380Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140384380Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140384380Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pairs on the heap allocator.
class Unknown140384380Array {
public:
    typedef Unknown140384380Item Item;

    Item* Data() const { return static_cast<Item*>(allocator.data); }

    Unknown140384380Iterator<Item> begin() const
    {
        Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown140384380Iterator<Item>(first);
    }
    Unknown140384380Iterator<Item> end() const
    {
        Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140384380Iterator<Item>(last);
    }

    void Push(const Item& item)
    {
        Unknown140384380Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Item(item);
        }
    }

    bool CopyTo(Unknown140384380Array& other) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown140384380Array::CopyTo(Unknown140384380Array& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        BSTArray_SetSize(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown140384380Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &other.allocator;
        if (!BSTArrayBase_SetAllocSize(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_140384380

// @f4 0x140384510
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::CopyTo<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140384520 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140384520Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown140384520Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140384520Iterator {
public:
    explicit Unknown140384520Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140384520Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140384520Iterator& other) const { return item != other.item; }

    T* item;
};

// An item of the array: one 32-bit value.
struct Unknown140384520Item {
    Unknown140384520Item(const Unknown140384520Item& other) : value(other.value) {}
    Unknown140384520Item& operator=(const Unknown140384520Item& other)
    {
        value = other.value;
        return *this;
    }

    uint32_t value;
};

// A BSTArray of 32-bit values on the heap allocator.
class Unknown140384520 {
public:
    Unknown140384520Iterator<const Unknown140384520Item> begin() const
    {
        const Unknown140384520Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown140384520Iterator<const Unknown140384520Item>(first);
    }
    Unknown140384520Iterator<const Unknown140384520Item> end() const
    {
        const Unknown140384520Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140384520Iterator<const Unknown140384520Item>(last);
    }

    Unknown140384520Item* Data() const { return static_cast<Unknown140384520Item*>(allocator.data); }
    Unknown140384520Item& operator[](uint32_t index) const { return Data()[index]; }

    void BSTArray_SetSize_2(uint32_t count);

    void Push(const Unknown140384520Item& item)
    {
        Unknown140384520Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 4);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) Unknown140384520Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies source into dest, reusing dest's items and growing its block first when it is too small; false when the
// block could not grow.
bool BSTArray_CopyTo_2(const Unknown140384520& source, Unknown140384520& dest)
{
    if (dest.base.size >= source.base.size) {
        uint32_t i = 0;
        for (auto& item : source) {
            dest[i++] = item;
        }
        dest.BSTArray_SetSize_2(source.base.size);
        return true;
    }
    if (dest.allocator.capacity < source.base.size) {
        Unknown140384520Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &dest.allocator;
        bool grown = BSTArrayBase_SetAllocSize(&dest.base, functor, dest.allocator.capacity, source.base.size, 4);
        functor.vtable = DAT_142c496c8;
        if (!grown) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = dest.base.size;
    for (auto& item : source) {
        if (i < count) {
            dest[i++] = item;
        } else {
            dest.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_140384520

// @f4 0x1403846a0
// Find<BSTEventSink<LocationCleared::Event> *,ArrayEqualFunctor<BSTEventSink<LocationCleared::Event> *,BSTEventSink<LocationCleared::Event> *>,BSTArrayHeapAllocator,BSTEventSink<LocationCleared::Event>    bstarrayalg.h:197
namespace f4m_1403846b0 {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocationCleared::Event>*, BSTEventSink<LocationCleared::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocationCleared_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocationCleared_Event* a, const BSTEventSinkLocationCleared_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_f(BSTEventSinkLocationCleared_EventPtrArray& array, BSTEventSinkLocationCleared_Event*& key, uint32_t start, BSTEventSinkLocationCleared_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLocationCleared_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1403846b0

// @f4 0x1403846f0
// Find<BSTEventSink<LocationCleared::Event> *,BSTArrayHeapAllocator,BSTEventSink<LocationCleared::Event> *>   bstarrayalg.h:220
namespace f4m_140384700 {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BSTEventSinkLocationCleared_EventPtrArray& array, BSTEventSinkLocationCleared_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocationCleared_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140384700

// @f4 0x140384740
// Find<BSTEventSink<LocationLinked::Event> *,ArrayEqualFunctor<BSTEventSink<LocationLinked::Event> *,BSTEventSink<LocationLinked::Event> *>,BSTArrayHeapAllocator,BSTEventSink<LocationLinked::Event> *>   bstarrayalg.h:197
namespace f4m_140384750 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocationLinked::Event>*, BSTEventSink<LocationLinked::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocationLinked_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocationLinked_Event* a, const BSTEventSinkLocationLinked_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_3(BSTEventSinkLocationLinked_EventPtrArray& array, BSTEventSinkLocationLinked_Event*& key, uint32_t start, BSTEventSinkLocationLinked_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLocationLinked_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140384750

// @f4 0x140384790
// Find<BSTEventSink<LocationLinked::Event> *,BSTArrayHeapAllocator,BSTEventSink<LocationLinked::Event> *>   bstarrayalg.h:220
namespace f4m_1403847a0 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_4(BSTEventSinkLocationLinked_EventPtrArray& array, BSTEventSinkLocationLinked_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocationLinked_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1403847a0

// @f4 0x1403847e0
// Find<BSTTuple<unsigned int,unsigned int>,TupleUtils::BothObjectsComparisonFunctor<unsigned int,unsigned int>,BSTArrayHeapAllocator,BSTTuple<unsigned int,unsigned int> >   bstarrayalg.h:197
namespace f4m_1403847f0 {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    Entry* entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int Find_5(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int found = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = &object->entries[index];
        if (entry->first == target->first && entry->second == target->second)
            found = (int)startIndex;
    }
    return found;
}
}   // namespace f4m_1403847f0

// @f4 0x140384840
// Find<BSTTuple<BGSLocationRefType *,unsigned int>,ArrayEqualFunctor<BSTTuple<BGSLocationRefType *,unsigned int>,BSTTuple<BGSLocationRefType *,unsigned int> >,BSTArrayHeapAllocator,BSTTuple<BGSLocationR   bstarrayalg.h:197
namespace f4m_140384850 {
struct Entry_140384850 {
    uint64_t key;
    uint32_t value;
    uint32_t pad0c;
};

struct Container_140384850 {
    Entry_140384850* data;
    uint64_t unk08;
    uint32_t size;
};

extern "C" uint32_t Find_6(Container_140384850* self, const Entry_140384850* key, uint32_t start)
{
    uint32_t count = self->size;
    uint32_t idx = 0xFFFFFFFFU;
    uint32_t i = start;
    if (start < count) {
        uint64_t offset = static_cast<uint64_t>(start) << 4;
        do {
            if (idx != 0xFFFFFFFFU) {
                break;
            }
            Entry_140384850* data = self->data;
            if (data[i].key == key->key && data[i].value == key->value) {
                idx = i;
            }
            ++i;
            offset += 0x10;
        } while (i < count);
    }
    return idx;
}
}   // namespace f4m_140384850

// @f4 0x140384890
// Find<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator,BSTTuple<BGSLocationRefType *,unsigned int> >   bstarrayalg.h:220
namespace f4m_1403848a0 {
// A 16-byte key.
struct Key_1403848a0
{
    uint64_t first;  // 0x00
    uint32_t second; // 0x08
    uint32_t unk0C;
};

struct List_1403848a0
{
    uint32_t Find_7(const Key_1403848a0& key) const;

    Key_1403848a0* keys;  // 0x00
    uint64_t       unk08;
    uint32_t       count; // 0x10
};

// The index of the key, or 0xFFFFFFFF.
uint32_t List_1403848a0::Find_7(const Key_1403848a0& key) const
{
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i)
    {
        if (keys[i].first == key.first && keys[i].second == key.second)
        {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_1403848a0

// @f4 0x1403848e0
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::ForEach<<lambda_04c0e35ea47cff76dd84e247abd5ae5c> >   bstarray.h:712
namespace f4m_1403848f0 {
struct Entry {
    void* node;
    uint32_t count;
};

struct Cursor {
    void* node;
    uint32_t count;
};

struct Visitor;

int lambda_b6e3d904_op_call(Visitor* visitor, Cursor* cursor);

struct VisitClosure {
    Cursor* cursor;
    int* result;
    Visitor* visitor;

    int operator()(Entry& entry) const
    {
        cursor->node = entry.node;
        cursor->count = entry.count;
        *result = lambda_b6e3d904_op_call(visitor, cursor);
        return *result;
    }
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    Entry* begin() { Entry* first = 0; if (size) first = static_cast<Entry*>(data); return first; }
    Entry* end() { Entry* last = 0; if (size) last = static_cast<Entry*>(data) + size; return last; }

    int BSTArray_ForEach(VisitClosure& closure);
};

// Visits every entry through the closure until the visitor stops.
int EntryArray::BSTArray_ForEach(VisitClosure& closure)
{
    int result = 1;
    for (Entry& entry : *this) {
        result = closure(entry);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1403848f0

// @f4 0x140384970
// BSTArray<BGSLocationRefType *,BSTArrayHeapAllocator>::ForEach<<lambda_05377137acf1c597efe587037ff8974a> >   bstarray.h:700
#pragma push_macro("TESFile_140384980")
#pragma push_macro("TESForm_140384980")
namespace f4m_140384980 {
// addr: 0x140384980
// src: public symbol name, PC_PDB_2019 0x140384980
// BSTArray<BGSLocationRefType*,BSTArrayHeapAllocator>::ForEach with the form-ID check lambda

#define TESForm_140384980 TESForm
#define TESFile_140384980 TESFile

class TESFile_140384980;

class TESForm_140384980
{
public:
    TESFile_140384980* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& auiFormID, TESFile_140384980* apFile);
};

class BGSLocationRefType_140384980;

enum ForEachResult_140384980
{
    kStop_140384980 = 0,
    kContinue_140384980 = 1
};

struct LocationRefLambda_140384980
{
    TESForm_140384980** ppForm;                                 // 0x00
    bool* pbContinue;                                           // 0x08
    uint32_t* puiFormID;                                        // 0x10

    ForEachResult_140384980 operator()(BGSLocationRefType_140384980* apRefType) const
    {
        uint32_t uiFormID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apRefType));
        TESForm_140384980::AddCompileIndex(uiFormID, (*ppForm)->GetFile(-1));
        *pbContinue = (uiFormID != *puiFormID);
        return *pbContinue ? kContinue_140384980 : kStop_140384980;
    }
};

struct RefTypeArray_140384980 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    struct iterator_140384980
    {
        BGSLocationRefType_140384980** p;
        BGSLocationRefType_140384980*& operator*() const { return *p; }
        iterator_140384980& operator++() { ++p; return *this; }
        bool operator!=(BGSLocationRefType_140384980** o) const { return p != o; }
    };
    iterator_140384980 begin()
    {
        iterator_140384980 r;
        r.p = size == 0 ? 0 : static_cast<BGSLocationRefType_140384980**>(data);
        return r;
    }
    BGSLocationRefType_140384980** end()
    {
        return size == 0 ? 0 : static_cast<BGSLocationRefType_140384980**>(data) + size;
    }

    ForEachResult_140384980 BSTArray_ForEach_2(const LocationRefLambda_140384980& arFunctor);
};

ForEachResult_140384980 RefTypeArray_140384980::BSTArray_ForEach_2(const LocationRefLambda_140384980& arFunctor)
{
    iterator_140384980 it = begin();
    BGSLocationRefType_140384980** itEnd = end();
    ForEachResult_140384980 eResult = kContinue_140384980;
    for (; it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != kContinue_140384980)
            break;
    }
    return eResult;
}
}   // namespace f4m_140384980
#pragma pop_macro("TESFile_140384980")
#pragma pop_macro("TESForm_140384980")

// @f4 0x140384a30
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::ForEach<<lambda_66e7241648e9237d87f19aefc8d4d945> >   bstarray.h:712
namespace f4m_140384a40 {
struct Entry {
    uint64_t first;
    uint32_t second;
};

struct EntryArray {
    Entry* entries;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

struct Out {
    Entry* cur;
    int* result;
    void* target;
};

extern "C" int RefTypeFlagCheckCounter_op_call(void* target, Entry* e);

int BSTArray_ForEach_3(EntryArray* arr, Out* holder)
{
    Entry* end = nullptr;
    Entry* it = nullptr;
    if (arr->count != 0) {
        it = arr->entries;
        end = it + arr->count;
    }
    int r = 1;
    while (it != end) {
        holder->cur->first = it->first;
        holder->cur->second = it->second;
        *holder->result = RefTypeFlagCheckCounter_op_call(holder->target, holder->cur);
        r = *holder->result;
        if (r != 1)
            break;
        ++it;
    }
    return r;
}
}   // namespace f4m_140384a40

// @f4 0x140384ac0
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ForEach<<lambda_6abf1cb53fece6a24bd0583769ccb4ff> >   bstarray.h:712
namespace f4m_140384ad0 {
struct IdArray_140384ad0
{
    uint32_t* data;          
    uint64_t unk08;          
    uint32_t count;          

    uint32_t* begin() const
    {
        if (!count)
            return 0;
        return data;
    }
    uint32_t* end() const
    {
        if (!count)
            return 0;
        return data + count;
    }
};

struct GameObject_140384ad0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void* unk198();
};

struct Holder_140384ad0
{
    uint8_t unk00[0x78];     
    void* item;              
};

extern void* pSaveLoadGame;
extern void* DAT_1458d0888;

GameObject_140384ad0* TESForm_GetFormByNumericID(uint32_t id);
void BGSSaveLoadGame_LoadCreatedReference(void* global, uint32_t id);
void BGSDynamicPersistenceManager_PromoteReference(void* global, GameObject_140384ad0* object, void* item);

int BSTArray_ForEach_4(IdArray_140384ad0* array, Holder_140384ad0** holder)
{
    uint32_t* it = array->begin();
    uint32_t* last = array->end();
    for (; it != last; ++it)
    {
        uint32_t id = *it;
        GameObject_140384ad0* object = TESForm_GetFormByNumericID(id);
        if (object == 0)
        {
            BGSSaveLoadGame_LoadCreatedReference(pSaveLoadGame, id);
            object = TESForm_GetFormByNumericID(id);
            if (object == 0)
                continue;
        }
        if (object->unk198() == 0)
            continue;
        BGSDynamicPersistenceManager_PromoteReference(DAT_1458d0888, object, (*holder)->item);
    }
    return 1;
}
}   // namespace f4m_140384ad0

// @f4 0x140384b80
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::ForEach<<lambda_8bef89a6e378a6097ebd7c215afa58c9> >   bstarray.h:712
#pragma push_macro("BGSLocation_140384b90")
#pragma push_macro("TESQuest_140384b90")
#pragma push_macro("begin_140384b90")
#pragma push_macro("end_140384b90")
namespace f4m_140384b90 {
// addr: 0x140384b90
// src: public symbol name, PC_PDB_2019 0x140384b90
// BSTArray<BSTTuple<BGSLocationRefType*,unsigned int>,BSTArrayHeapAllocator>::ForEach
// with the lambda that checks a location ref type against reserved, disabled and dead refs

#define TESQuest_140384b90 TESQuest
#define BGSLocation_140384b90 BGSLocation

class TESQuest_140384b90
{
public:
    static bool IsFormReserved(uint32_t auiFormID);
};

class BGSLocation_140384b90
{
public:
    static bool IsRefDisabled(uint32_t auiFormID);
    static bool IsRefDead(uint32_t auiFormID);
};

class BGSLocationRefType_140384b90;

struct BSTTuple_140384b90
{
    BGSLocationRefType_140384b90* pType;                         // 0x00
    uint32_t uiFormID;                                           // 0x08
    uint32_t pad;                                                // 0x0c
};

struct Captures_140384b90
{
    BGSLocationRefType_140384b90** ppType;                       // 0x00
    bool* pbFound;                                               // 0x08
    int** ppCount;                                               // 0x10
};

enum ForEachResult_140384b90
{
    kStop_140384b90 = 0,
    kContinue_140384b90 = 1
};

#define begin_140384b90(p) ((p)->size == 0 ? 0 : static_cast<BSTTuple_140384b90*>((p)->data))
#define end_140384b90(p) ((p)->size == 0 ? 0 : static_cast<BSTTuple_140384b90*>((p)->data) + (p)->size)

struct RefTypeLambda_140384b90
{
    BSTTuple_140384b90* pCur;                                    // 0x00
    ForEachResult_140384b90* pResult;                            // 0x08
    Captures_140384b90* pCaptures;                               // 0x10
};

struct RefTypeArray_140384b90 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    struct iterator_140384b90
    {
        BSTTuple_140384b90* p;
        BSTTuple_140384b90& operator*() const { return *p; }
        iterator_140384b90& operator++() { ++p; return *this; }
        bool operator!=(BSTTuple_140384b90* o) const { return p != o; }
    };

};

ForEachResult_140384b90 BSTArray_ForEach_5(const RefTypeArray_140384b90* apArray, const RefTypeLambda_140384b90* apFunctor)
{
    RefTypeArray_140384b90::iterator_140384b90 it;
    it.p = begin_140384b90(const_cast<RefTypeArray_140384b90*>(apArray));
    BSTTuple_140384b90* itEnd = end_140384b90(const_cast<RefTypeArray_140384b90*>(apArray));
    ForEachResult_140384b90 eResult = kContinue_140384b90;
    for (; it != itEnd; ++it)
    {
        apFunctor->pCur->pType = (*it).pType;
        apFunctor->pCur->uiFormID = (*it).uiFormID;
        Captures_140384b90* pCap = apFunctor->pCaptures;
        if (apFunctor->pCur->pType == *pCap->ppType)
        {
            uint32_t uiFormID = apFunctor->pCur->uiFormID;
            if (!TESQuest::IsFormReserved(uiFormID) &&
                !BGSLocation::IsRefDisabled(uiFormID) &&
                !BGSLocation::IsRefDead(uiFormID))
                *pCap->pbFound = true;
            if (*pCap->ppCount)
                ++**pCap->ppCount;
        }
        *apFunctor->pResult = (*pCap->pbFound && !*pCap->ppCount) ? kStop_140384b90 : kContinue_140384b90;
        eResult = *apFunctor->pResult;
        if (eResult != kContinue_140384b90)
            break;
    }
    return eResult;
}
}   // namespace f4m_140384b90
#pragma pop_macro("BGSLocation_140384b90")
#pragma pop_macro("TESQuest_140384b90")
#pragma pop_macro("begin_140384b90")
#pragma pop_macro("end_140384b90")

// @f4 0x140384ca0
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ForEach<<lambda_9034dfe26c3761bfb33c610432309eb6> >   bstarray.h:700
namespace f4m_140384cb0 {
// BSTArray<unsigned int, BSTArrayHeapAllocator>::ForEach, the form of it that
// demotes every reference still loaded: the array holds form IDs, each ID is
// resolved to its form and a reference that reports one is demoted.

class BGSDynamicPersistenceManager;

// The first seven vtable slots of a form, inherited from its base component.
// src: CommonLibF4 BaseFormComponent
class FormBase_140384cb0 {
public:
    virtual void Dtor();
    virtual void DeletingDtor();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void UnknownSlot04();
    virtual void UnknownSlot05();
    virtual void CopyComponent();
};

// The form vtable up to slot 0x198, the constant IsReference() the loop tests.
// src: CommonLibF4 TESForm
class TESForm_140384cb0 : public FormBase_140384cb0 {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load();
    virtual bool LoadPartial();
    virtual bool LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual bool FindInFileFast();
    virtual bool CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual bool GetKnown();
    virtual bool GetRandomAnim();
    virtual bool GetPlayable();
    virtual bool IsHeadingMarker();
    virtual bool IsHeadtrackMarker();
    virtual bool GetDangerous();
    virtual bool QHasCurrents();
    virtual bool GetObstacle();
    virtual bool QIsLODLandObject();
    virtual bool GetOnLocalMap();
    virtual bool GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual bool GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual bool IsBoundObject();
    virtual bool IsObject();
    virtual bool IsMagicItem();
    virtual bool IsWater();
    virtual void* IsReference();
    virtual const void* IsReference() const;
};

// The closure the loop runs with; it captured one pointer.  src: PDB 1.10.155
struct DemoteFunctor_140384cb0 {
    void* owner;  // 0
};

// A dynamic array of form IDs: the heap block at 0, the count at 0x10.
// src: PDB 1.10.155 BSTArray<unsigned int, BSTArrayHeapAllocator>
struct FormIDArray_140384cb0 : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t* begin() {
        if (size == 0)
            return nullptr;
        return static_cast<uint32_t*>(data);
    }

    uint32_t* end() {
        uint32_t* p = nullptr;
        if (size != 0)
            p = static_cast<uint32_t*>(data) + size;
        return p;
    }
};

// The persistence manager, reached through its only instance.  src: PDB 1.10.155
extern BGSDynamicPersistenceManager* DAT_1458d0888;

extern TESForm_140384cb0* TESForm_GetFormByNumericID(uint32_t formID);                                             // src: PDB 1.10.155 TESForm::GetFormByNumericID
extern void BGSDynamicPersistenceManager_DemoteReference(BGSDynamicPersistenceManager* manager, TESForm_140384cb0* form, void* owner, bool force);  // src: PDB 1.10.155 BGSDynamicPersistenceManager::DemoteReference

// src: PC_PDB_2019 0x140384cb0
int32_t BSTArray_ForEach_6(FormIDArray_140384cb0* array, const DemoteFunctor_140384cb0* functor) {
    for (uint32_t* it = array->begin(), *itEnd = array->end(); it != itEnd; ++it) {
        TESForm_140384cb0* form = TESForm_GetFormByNumericID(*it);
        if (form != nullptr && form->IsReference() != nullptr) {
            BGSDynamicPersistenceManager_DemoteReference(DAT_1458d0888, form, functor->owner, false);
        }
    }
    return 1;
}
}   // namespace f4m_140384cb0

// @f4 0x140384d30
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::ForEach<<lambda_91538c641aa3c1072d0359d29d6bc1cd> >   bstarray.h:700
namespace f4m_140384d40 {
// addr: 0x140384d40
// src: public symbol name, PC_PDB_2019 0x140384d40

namespace BSCRC32
{
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiValue, uint32_t auiSeed) throw();
}

extern "C" bool BSTScatterTableBase_SetAtIfNotPresentImpl(void* apTable, const uint32_t& akKey, const uint32_t& akValue) throw();

struct TableEntry_140384d40
{
    uint32_t key;
    uint32_t value;
    TableEntry_140384d40* next;
};

struct TableBase_140384d40
{
    char reserved0[4];
    uint32_t bucketCount;
    char reserved1[8];
    TableEntry_140384d40* endEntry;
    char reserved2[8];
    TableEntry_140384d40* buckets;
};

struct Table_140384d40
{
    void* allocator;
    TableBase_140384d40 base;
};

struct Functor_140384d40
{
    Table_140384d40* table;
};

struct Tuple_140384d40
{
    uint32_t first;
    uint32_t second;
};

struct Array_140384d40 : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

int BSTArray_ForEach_7(const Array_140384d40* apArray, const Functor_140384d40& arFunctor)
{
    Tuple_140384d40* it = apArray->size == 0 ? 0 : static_cast<Tuple_140384d40*>(apArray->data);
    Tuple_140384d40* itEnd = apArray->size == 0 ? 0 : static_cast<Tuple_140384d40*>(apArray->data) + apArray->size;
    for (; it != itEnd; ++it)
    {
        {
            Table_140384d40* pTable = arFunctor.table;
            uint32_t uiCRC;
            BSCRC32::GenerateCRC(uiCRC, it->first, 0);
            TableEntry_140384d40* pBuckets = pTable->base.buckets;
            if (pBuckets)
            {
                uint32_t uiIndex = (pTable->base.bucketCount - 1) & uiCRC;
                TableEntry_140384d40* pEntry = &pBuckets[uiIndex];
                if (pEntry && pEntry->next)
                {
                    uint32_t uiKey = it->first;
                    do
                    {
                        if (pEntry->key == uiKey)
                        {
                            BSTScatterTableBase_SetAtIfNotPresentImpl(&arFunctor.table->base, it->second, it->second);
                            goto advance;
                        }
                        pEntry = pEntry->next;
                    } while (pEntry && pEntry != pTable->base.endEntry);
                }
            }
        }
        {
            Table_140384d40* pTable = arFunctor.table;
            uint32_t uiCRC;
            BSCRC32::GenerateCRC(uiCRC, it->second, 0);
            TableEntry_140384d40* pBuckets = pTable->base.buckets;
            if (pBuckets)
            {
                uint32_t uiIndex = (pTable->base.bucketCount - 1) & uiCRC;
                TableEntry_140384d40* pEntry = &pBuckets[uiIndex];
                if (pEntry && pEntry->next)
                {
                    uint32_t uiKey = it->second;
                    do
                    {
                        if (pEntry->key == uiKey)
                        {
                            BSTScatterTableBase_SetAtIfNotPresentImpl(&arFunctor.table->base, it->first, it->first);
                            break;
                        }
                        pEntry = pEntry->next;
                    } while (pEntry && pEntry != pTable->base.endEntry);
                }
            }
        }
    advance: ;
    }
    return 1;
}
}   // namespace f4m_140384d40

// @f4 0x140384e40
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_af5c56db1121a4ed73ade630c3dfe139> >   bstset.h:102
namespace f4m_140384e50 {
void BSTScatterTableBase_ForEachImpl_2(void* self, void** value);

void BSTSetBase_ForEach(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_2((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140384e50

// @f4 0x140384ed0
// TESDataHandler::ForEachFormOfType<<lambda_765fab1f215d6c99b4bdf070f7c880b2> >   tesdatahandler.h:413
namespace f4m_140384ee0 {
enum ENUM_FORM_ID {};
namespace BSContainer {enum ForEachResult {Stop,Continue};}
 class BGSLocation;
class TESQuest:public TESForm {public:BGSLocation* NonDormantLocation()const{return *reinterpret_cast<BGSLocation*const*>(reinterpret_cast<const char*>(this)+216);}void SetWantDormant(bool);};
class WakeLocationQuests {public:BGSLocation* location;};template<class T>class BSTArrayConstIterator {const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T*p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T*end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}};
class TESDataHandler {public:
 const BSTArray<TESForm*>& Forms(ENUM_FORM_ID type)const{return reinterpret_cast<const BSTArray<TESForm*>*>(reinterpret_cast<const char*>(this)+104)[type];}
 template<class F>void ForEachFormOfType(ENUM_FORM_ID,const F&);
};
// src: PC_PDB_2019 0x140384ee0
// lambda_765fab1f215d6c99b4bdf070f7c880b2 capture equivalent WakeLocationQuests.
template<>void TESDataHandler::ForEachFormOfType<WakeLocationQuests>(ENUM_FORM_ID type,const WakeLocationQuests&functor){
 auto callback=[&functor](TESForm*form)->BSContainer::ForEachResult {
  TESQuest*quest=static_cast<TESQuest*>(form);
  if(quest&&quest->NonDormantLocation()==functor.location)quest->SetWantDormant(false);
  return BSContainer::Continue;
 };
 const BSTArray<TESForm*>& forms=Forms(type);BSTArrayConstIterator<TESForm*> current=forms.begin();TESForm*const*finish=forms.end();
 for(;current!=finish;++current){if(callback(*current)==BSContainer::Stop)break;}
}
}   // namespace f4m_140384ee0

// @f4 0x140384f50
// TESDataHandler::ForEachFormOfType<<lambda_870b872366caba6ac3437610975fd924> >   tesdatahandler.h:413
namespace f4m_140384f60 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1B[0x5];
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kRACE = 0x11,
    kLCTN = 0x6b
};

// A location.  src: RTTI
class BGSLocation;

// An encounter zone.  src: RTTI; layout src: modding community (CommonLibF4 ENCOUNTER_ZONE_DATA, location at +0x28)
class BGSEncounterZone : public TESForm {
public:
    // BGSEncounterZone::SetDetachTime  // src: modding community (Buffout 4 PDB)
    void BGSEncounterZone_SetDetachTime(uint32_t time);

    TESForm* zoneOwner;
    BGSLocation* location;
};

// _lambda_870b872366caba6ac3437610975fd924_: resets the detach time of the encounter zones of one location (its type
// has no name in C++).
struct ResetZones870b8723 {
    BSContainer::ForEachResult operator()(TESForm* form)
    {
        BGSEncounterZone* zone = static_cast<BGSEncounterZone*>(form);
        if (zone->location == location) {
            zone->BGSEncounterZone_SetDetachTime(0xFFFFFFFF);
        }
        return BSContainer::kContinue;
    }

    BGSLocation* location;
};

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<_lambda_870b872366caba6ac3437610975fd924_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void TESDataHandler_ForEachFormOfType(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the functor on each form of one type until it says to stop.
template <>
void TESDataHandler::TESDataHandler_ForEachFormOfType<ResetZones870b8723>(ENUM_FORM_ID type, ResetZones870b8723& functor)
{
    for (TESForm*& form : formArrays[type]) {
        if (form && functor(form) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace f4m_140384f60

// @f4 0x140384fd0
// TESDataHandler::ForEachFormOfType<<lambda_9923557d297e2be7459bc7f4713eb312> >   tesdatahandler.h:413
namespace f4m_140384fe0 {
enum ENUM_FORM_ID : int32_t {};

struct TESQuest140384fe0
{
    uint8_t unk00[0xd8];
    void* field_d8;
};

struct Lambda140384fe0
{
    void* value;
};

struct FormArray140384fe0
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESDataHandler140384fe0
{
    uint8_t unk00[0x68];
    FormArray140384fe0 formArrays[1];
};

void TESQuest_SetWantDormant(TESQuest140384fe0* quest, bool value);

// src: PC_PDB_2019 0x140384fe0
void TESDataHandler_ForEachFormOfType_2(TESDataHandler140384fe0* handler, ENUM_FORM_ID aeType, Lambda140384fe0 const& arFunc)
{
    FormArray140384fe0& array = handler->formArrays[static_cast<int32_t>(aeType)];
    TESQuest140384fe0** current = array.base.size == 0 ? nullptr : static_cast<TESQuest140384fe0**>(array.allocator.data);
    TESQuest140384fe0** end = array.base.size == 0 ? nullptr : static_cast<TESQuest140384fe0**>(array.allocator.data) + array.base.size;
    for (; current != end; ++current) {
        TESQuest140384fe0* form = *current;
        if (form && form->field_d8 == arFunc.value)
            TESQuest_SetWantDormant(form, true);
    }
}
}   // namespace f4m_140384fe0

// @f4 0x140385050
// TESDataHandler::ForEachFormOfTypeT<BGSLocation,<lambda_15106a3c1d8b865cc749c66cef9b00d1> >   tesdatahandler.h:442
namespace f4m_140385060 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1B[0x5];
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kRACE = 0x11,
    kLCTN = 0x6b
};

// A location.  src: RTTI
class BGSLocation : public TESForm {
};

// _lambda_15106a3c1d8b865cc749c66cef9b00d1_: the work done on each location (its type has no name in C++).
struct LocationWork15106a3c {
    // _lambda_15106a3c1d8b865cc749c66cef9b00d1_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_15106a3c_op_call(BGSLocation* location);

    BSContainer::ForEachResult operator()(BGSLocation* location) { return lambda_15106a3c_op_call(location); }
};

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfTypeT<BGSLocation,_lambda_15106a3c1d8b865cc749c66cef9b00d1_>  // src: modding community (Buffout 4 PDB)
    template <class T, class F>
    void TESDataHandler_ForEachFormOfTypeT(F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the lambda on each location until it says to stop.
template <>
void TESDataHandler::TESDataHandler_ForEachFormOfTypeT<BGSLocation, LocationWork15106a3c>(LocationWork15106a3c& functor)
{
    for (TESForm*& form : formArrays[kLCTN]) {
        if (form && functor(static_cast<BGSLocation*>(form)) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace f4m_140385060

// @f4 0x1403850c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1505
namespace f4m_1403850d0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveFormID(uint32_t formID, uint32_t flags);
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveFormID_2(TESForm* form, uint32_t flags);
    // BGSSaveGameBuffer::SaveDataEndian  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveDataEndian(void* data, uint32_t size, uint32_t elementSize, uint32_t flags);
};

// The data of a special reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (8 bytes)
struct SpecialRefMetaData {
    uint32_t data[2];
};

// A hash table: form ids to special reference data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SpecialRefTable {
public:
    struct Entry {
        uint32_t key;
        SpecialRefMetaData value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_b76d3fb3e5be4f827fe5a29525598bbe_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_b76d3fb3e5be4f827fe5a29525598bbe_: saves each form id with its data (its type has no name in C++).
struct SaveSpecialRefs {
    BSContainer::ForEachResult operator()(uint32_t& formID, SpecialRefMetaData& data)
    {
        buffer->BGSSaveGameBuffer_SaveFormID(formID, 0);
        buffer->BGSSaveGameBuffer_SaveDataEndian(&data, 8, 1, 0);
        return BSContainer::kContinue;
    }

    BGSSaveGameBuffer*& buffer;
};

// Calls the functor on each used entry until it says to stop.
template <>
void SpecialRefTable::BSTScatterTableBase_ForEachImpl<SaveSpecialRefs>(SaveSpecialRefs& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1403850d0

// @f4 0x140385190
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1505
namespace f4m_1403851a0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The base of every form.  src: PC_PDB_2019 (BaseFormComponent, TESForm layouts), f4decomp_symbols.json
class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// The scrap-heap block of a BSTArray.  src: PC_PDB_2019 (BSScrapArrayAllocator layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

class Unknown1403851a0Array;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1403851a0Functor {
    const void* const* vtable;
    Unknown1403851a0Array* allocator;
};

// A BSTArray<BGSLocation*, BSScrapArrayAllocator>.
class Unknown1403851a0Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(TESForm* const& item)
    {
        Unknown1403851a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(TESForm*));
        functor.vtable = DAT_142c496c8;
        new (static_cast<TESForm**>(pBuffer) + index) TESForm*(item);
    }
};

// The lambda of a location: collects every other location of a set of form IDs.
struct Unknown1403851a0Lambda {
    void operator()(const uint32_t& id) const
    {
        if (id != location->iFormID) {
            TESForm* form = TESForm::GetFormByNumericID(id);
            if (form && form->cFormType == 0x6b) {
                locations->Add(form);
            }
        }
    }

    TESForm* location;
    Unknown1403851a0Array* locations;
};

// BSTSetBase<...>::SetForEachConstShimFunctor<lambda>: hands each key to the lambda.
struct Unknown1403851a0Shim {
    bool operator()(const uint32_t& key) const
    {
        functor(key);
        return true;
    }

    const Unknown1403851a0Lambda& functor;
};

// One entry of a BSTSet<unsigned int>; a free entry has no next pointer.  src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown1403851a0Entry {
    uint32_t key;
    Unknown1403851a0Entry* pNext;
};

// Whether entry is a free entry before last.
inline bool Unknown1403851a0SkipEntry(const Unknown1403851a0Entry* entry, const Unknown1403851a0Entry* last)
{
    return entry < last && !entry->pNext;
}

// src: PC_PDB_2019 (empty bases of BSTScatterTableKernel and BSTScatterTableBase)
struct Unknown1403851a0Traits {
};
struct Unknown1403851a0HashPolicy {
};
struct Unknown1403851a0HeapAllocator {
};

// src: PC_PDB_2019 (BSTScatterTableKernel layout)
class Unknown1403851a0Kernel : public Unknown1403851a0Traits, public Unknown1403851a0HashPolicy {
public:
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Unknown1403851a0Entry* pTerminator;
};

// A BSTScatterTableBase of a BSTSet<unsigned int>.  src: PC_PDB_2019 0x1403851a0
class Unknown1403851a0Table : public Unknown1403851a0Kernel, public Unknown1403851a0HeapAllocator {
protected:
    // Calls aFunctor on every key of the table.
    void BSTScatterTableBase_ForEachImpl_2(const Unknown1403851a0Shim& aFunctor) const;

public:
    Unknown1403851a0Entry* pTable;
};

void Unknown1403851a0Table::BSTScatterTableBase_ForEachImpl_2(const Unknown1403851a0Shim& aFunctor) const
{
    Unknown1403851a0Entry* entry = nullptr;
    Unknown1403851a0Entry* last = nullptr;
    if (pTable) {
        entry = pTable;
        last = pTable + uiSize;
        while (Unknown1403851a0SkipEntry(entry, last)) {
            ++entry;
        }
    }
    Unknown1403851a0Entry* end;
    if (pTable) {
        end = pTable + uiSize;
    } else {
        end = nullptr;
    }
    while (entry != end) {
        aFunctor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace f4m_1403851a0

// @f4 0x1403852b0
// BGSListForm::ForEachInList<<lambda_6733fb5b956178fa0575a24c39cae9d8> >   bgslistform.h:75
namespace f4m_1403852c0 {
// src: PC_PDB_2019 (FormType, reduced)
enum FormType
{
    kLCRT = 5   // BGSLocationRefType
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();

    char pad08[0x1a - 0x08];
    unsigned char formType;   // 1a
};

class BGSLocation;

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced to iteration)
template <class T>
class BSTHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return !size ? 0 : (T*)data; }

    T* end() const { return !size ? 0 : (T*)data + size; }
};

// src: PC_PDB_2019 (BGSListForm, reduced)
class BGSListForm : public TESForm
{
public:
    template <class Func>
    void ForEachInList(const Func& arFunc)
    {
        TESForm** it = ArrayOfForms.begin();
        TESForm** last = ArrayOfForms.end();
        for (; it != last; ++it)
            arFunc(*it);
    }


    BSTHeapArray<TESForm*> ArrayOfForms;   // 20
};

// The counting lambda handed down to the special-reference walk (captures the count by reference).
struct CountRefFunc
{
    unsigned int& ruiCount;

private:
    CountRefFunc& operator=(const CountRefFunc&);
};

// The per-reference lambda of BGSLocation::ForEachSpecialRef (captures by reference).
struct MatchRefTypeFunc
{
    TESForm*& rpRefType;
    bool& rbFound;
    CountRefFunc& rCounter;

private:
    MatchRefTypeFunc& operator=(const MatchRefTypeFunc&);
};

// BGSLocation::ForEachSpecialRef<lambda>
void BGSLocation_ForEachSpecialRef(BGSLocation* apLocation, const MatchRefTypeFunc& arFunc);

// The lambda of the original: counts the location's special references of each ref type in the list.
struct CountSpecialRefsFunc
{
    void operator()(TESForm* apForm) const
    {
        if (apForm && apForm->formType == kLCRT)
        {
            bool bFound = false;
            unsigned int uiCount = 0;
            CountRefFunc counter = { uiCount };
            TESForm* pRefType = apForm;
            MatchRefTypeFunc func = { pRefType, bFound, counter };
            BGSLocation_ForEachSpecialRef(pLocation, func);
            ruiTotal += uiCount;
        }
    }

    BGSLocation* pLocation;
    unsigned int& ruiTotal;

private:
    CountSpecialRefsFunc& operator=(const CountSpecialRefsFunc&);
};

// src: PC_PDB_2019 0x1403852c0
template void BGSListForm::ForEachInList<CountSpecialRefsFunc>(const CountSpecialRefsFunc& arFunc);
}   // namespace f4m_1403852c0

// @f4 0x140385360
// BGSListForm::ForEachInList<<lambda_e4c28a652a82a5237d340bf4af195cda> >   bgslistform.h:75
namespace f4m_140385370 {
struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t formType;  // 0x1a
};

struct FormTarget;

bool TESObjectREFR_HasLocationRefType(FormTarget* target, TESForm* form);

// Search state: where to write the answer and what to look for.
struct FormSearch
{
    bool* found;         // 0x00
    FormTarget* target;  // 0x08
};

struct FormArray
{
    uint8_t pad00[0x20];
    TESForm** forms;     // 0x20
    uint8_t pad28[8];
    uint32_t count;      // 0x30

    TESForm** begin() { return count == 0 ? 0 : forms; }
    TESForm** end() { return count == 0 ? 0 : forms + count; }

    void BGSListForm_ForEachInList_2(FormSearch* search);
};

// Stops at the first type-5 form the target accepts, recording whether one was found.
void FormArray::BGSListForm_ForEachInList_2(FormSearch* search)
{
    TESForm** it = begin();
    TESForm** last = end();
    for (; it != last; ++it)
    {
        TESForm* form = *it;
        *search->found = form && form->formType == 5 && TESObjectREFR_HasLocationRefType(search->target, form);
        if (*search->found)
            break;
    }
}
}   // namespace f4m_140385370

// @f4 0x1403853f0
// TESDataHandler::ForEachInteriorCell<<lambda_cc98261c4792a43c2e9e050c268c3a28> >   tesdatahandler.h:719
namespace f4m_140385400 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSLocation;
class TESObjectCELL {
public:
    BGSLocation* GetLocation();
    void SetDetachTime(unsigned int detachTime, bool update);
};

struct ResetDetachTime {
    BGSLocation* location;

    BSContainer::ForEachResult operator()(TESObjectCELL* cell) const {
        if (cell->GetLocation() == location)
            cell->SetDetachTime(~0u, false);
        return BSContainer::kContinue;
    }
};

template<class T> struct NiTPrimitiveArray {
    virtual ~NiTPrimitiveArray();
    T* data;
    uint16_t capacity, size, effectiveSize, growBy;
};

class TESDataHandler {
public:
    uint8_t precedingFields[3928];
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;

    template<class F> BSContainer::ForEachResult ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt);
};

// src: PC_PDB_2019 0x140385400
template<class F> BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt)
{
    unsigned int count = arrayInteriorCells.size;
    unsigned int i = 0;
    if (apStartInt) {
        for (; i < count; ++i)
            if (apStartInt == arrayInteriorCells.data[i])
                break;
    }
    for (; i < count; ++i) {
        TESObjectCELL* cell = arrayInteriorCells.data[i];
        if (cell && arFunc(cell) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell(const ResetDetachTime&, TESObjectCELL*);
}   // namespace f4m_140385400

// @f4 0x140385500
// ExtraDataList::ForEachLocRefType<<lambda_05377137acf1c597efe587037ff8974a> >   extradatalist.h:1149
namespace f4m_140385510 {
struct ReadWriteLock
{
    uint32_t writerThread;
    uint32_t lockCount;
};

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);

struct ReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* source)
    {
        lock = source;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct ExtraDataList
{
    void* first;
    void* last;
    const uint8_t* presence;
};

struct EntryArray
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};
struct Visitor;
struct ExtraData
{
    void* vtable;
    ExtraData* next;
    uint16_t flags;
    uint8_t type;
};

ExtraData* BaseExtraList_GetExtraData(const ExtraDataList* extraData, uint8_t type);
void BSTArray_ForEach_2(EntryArray* entries, Visitor* visitor);

struct ArrayExtra
{
    ExtraData header;
    EntryArray entries;
};

struct LockedExtraDataList
{
    void* owner;
    ExtraDataList extraData;
    ReadWriteLock lock;

    void ExtraDataList_ForEachLocRefType(Visitor* visitor);
};

void LockedExtraDataList::ExtraDataList_ForEachLocRefType(Visitor* visitor)
{
    ReadScope scope;
    scope.Enter(&lock);
    ArrayExtra* extra = reinterpret_cast<ArrayExtra*>(BaseExtraList_GetExtraData(&extraData, 0x8b));
    scope.Leave();

    if (extra)
        BSTArray_ForEach_2(&extra->entries, visitor);
}
}   // namespace f4m_140385510

// @f4 0x140385650
// BGSLocation::ForEachSpecialRef<<lambda_5dbb4ee0f7644fc3d62f6a4d42ac4a82> >   bgslocation.h:394
namespace f4m_140385660 {
struct RefCounted {
    int32_t refCount;
};

struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
    uint64_t field_10;
};

struct Query {
    uint64_t* key;
    uint8_t* found;
    RefCounted** target;
};

struct Range {
    uint64_t first;
    uint64_t second;
    uint32_t bounds;
};

struct Collector {
    Range* range;
    uint32_t* result;
    Query* query;
};

struct Registry {
    char field_00[0x80];
    Entry* entries;
    char field_88[8];
    uint32_t entryCount;
    char field_94[0x3c];
    char table[1];
};

bool TESQuest_IsFormReserved(uint32_t value);
bool BGSLocation_IsRefDisabled(uint32_t value);
bool BGSLocation_IsRefDead(uint32_t value);
void BSTArray_ForEach_5(void* table, Collector* collector);

uint32_t BGSLocation_ForEachSpecialRef(Registry* registry, Query* query)
{
    uint32_t result = 1;
    uint32_t count = registry->entryCount;
    for (uint32_t i = 0; i < count && result == 1; ++i) {
        Entry* entry = &registry->entries[i];
        if (entry->key == *query->key) {
            uint32_t value = entry->value;
            if (!TESQuest_IsFormReserved(value) && !BGSLocation_IsRefDisabled(value) && !BGSLocation_IsRefDead(value)) {
                *query->found = 1;
            }
            RefCounted* target = *query->target;
            if (target) {
                ++target->refCount;
            }
        }
        result = (!*query->found || *query->target != 0) ? 1 : 0;
    }
    if (result == 1) {
        Range range = { 0, 0, 0x7fff7fff };
        Collector collector = { &range, &result, query };
        BSTArray_ForEach_5(registry->table, &collector);
    }
    return result;
}
}   // namespace f4m_140385660

// @f4 0x140385780
// BGSLocation::ForEachSpecialRef<<lambda_b6e3d9044e7c990fec09445e9887acf9> >   bgslocation.h:394
namespace f4m_140385790 {
struct Item
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

struct Pair
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
};

struct ItemList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Item& operator[](uint32_t index) const { return static_cast<Item*>(allocator.data)[index]; }
};

struct PairList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Pair* begin() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data) + base.size; }
};

struct Container
{
    uint8_t gap0[0x80];
    ItemList items;
    uint8_t gap1[0x38];
    PairList pairs;
};

extern int lambda_b6e3d904_op_call(void* context, const void* item);

// Passes every element of two lists to a callee, stopping at the first result that is not 1.
int BGSLocation_ForEachSpecialRef_3(Container* container, void* context)
{
    int result = 1;
    uint32_t count = container->items.base.size;
    for (uint32_t index = 0; index < count && result == 1; ++index) {
        Item* entries = static_cast<Item*>(container->items.allocator.data);
        result = lambda_b6e3d904_op_call(context, entries + index);
    }
    if (result == 1) {
        Item item = { 0, 0, 0, 0x7fff7fff };
        for (Pair* pair = container->pairs.begin(), *end = container->pairs.end(); pair != end; ++pair) {
            item.first = pair->first;
            item.second = pair->second;
            result = lambda_b6e3d904_op_call(context, &item);
            if (result != 1)
                break;
        }
    }
    return result;
}
}   // namespace f4m_140385790

// @f4 0x140385870
// BGSLocation::ForEachSpecialRef<RefTypeFlagCheckCounter>   bgslocation.h:362
namespace f4m_140385880 {
struct Item
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

struct Pair
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
};

struct ItemList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Item& operator[](uint32_t index) const { return static_cast<Item*>(allocator.data)[index]; }
};

struct PairList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Pair* begin() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data) + base.size; }
};

struct Container
{
    uint8_t gap0[0x80];
    ItemList items;
    uint8_t gap1[0x38];
    PairList pairs;
};

extern int RefTypeFlagCheckCounter_op_call(void* context, const void* item);

// Passes every element of two lists to a callee, stopping at the first result that is not 1.
int BGSLocation_ForEachSpecialRef_2(Container* container, void* context)
{
    int result = 1;
    uint32_t count = container->items.base.size;
    for (uint32_t index = 0; index < count && result == 1; ++index) {
        Item* entries = static_cast<Item*>(container->items.allocator.data);
        result = RefTypeFlagCheckCounter_op_call(context, entries + index);
    }
    if (result == 1) {
        Item item = { 0, 0, 0, 0x7fff7fff };
        for (Pair* pair = container->pairs.begin(), *end = container->pairs.end(); pair != end; ++pair) {
            item.first = pair->first;
            item.second = pair->second;
            result = RefTypeFlagCheckCounter_op_call(context, &item);
            if (result != 1)
                break;
        }
    }
    return result;
}
}   // namespace f4m_140385880

// @f4 0x1403859c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:342
namespace f4m_1403859d0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1403859d0

// @f4 0x140385a30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:342
namespace f4m_140385a40 {
struct HashEntry_140385a40 {
    uint32_t key;      
    uint32_t value;    
    uint8_t flag;      
    uint8_t pad[7];    
    HashEntry_140385a40* next;   
};

struct HashTable_140385a40 {
    uint32_t unk00;       
    uint32_t bucketCount; 
    uint32_t unk08;       
    uint32_t unk0c;       
    HashEntry_140385a40* end;       
};

struct Result {
    uint32_t value;  
    uint8_t flag;    
};

bool BSTScatterTableKernel_GetAt_2(HashTable_140385a40* table, HashEntry_140385a40* buckets, uint32_t hash, uint32_t* key, Result* out)
{
    HashEntry_140385a40* found = 0;
    if (buckets != 0) {
        HashEntry_140385a40* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        out->value = found->value;
        out->flag = found->flag;
    }
    return ok;
}
}   // namespace f4m_140385a40

// @f4 0x140385aa0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:342
namespace f4m_140385ab0 {
struct HashEntry_140385ab0 {
    uint32_t key;      
    uint32_t value0;   
    uint32_t value1;   
    uint32_t unk0c;    
    HashEntry_140385ab0* next;   
};

struct HashTable_140385ab0 {
    uint32_t unk00;       
    uint32_t bucketCount; 
    uint32_t unk08;       
    uint32_t unk0c;       
    HashEntry_140385ab0* end;       
};

bool BSTScatterTableKernel_GetAt_3(HashTable_140385ab0* table, HashEntry_140385ab0* buckets, uint32_t hash, const uint32_t* key, uint32_t* out)
{
    HashEntry_140385ab0* found = 0;
    if (buckets != 0) {
        HashEntry_140385ab0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        out[0] = found->value0;
        out[1] = found->value1;
    }
    return ok;
}
}   // namespace f4m_140385ab0

// @f4 0x140385b90
// TESFile::GetChunkDataStructArrayStream<SpecialRefData>   tesfile.h:665
namespace f4m_140385ba0 {
struct PluginFile;

struct ScratchBuffer
{
    uint8_t* data;
    uint32_t size;
};

struct SubrecordHeader
{
    uint16_t recordTag;
    uint32_t compressionFlags;
    uint32_t size;
};

struct SubrecordReader
{
    const uint8_t* cursor;
    uint16_t recordTag;

    void ReadByte(uint8_t& destination)
    {
        uint8_t byte = *cursor;
        ++cursor;
        destination = byte;
    }

    void ReadWord(void* destination)
    {
        uint8_t* bytes = static_cast<uint8_t*>(destination);
        ReadByte(bytes[0]);
        ReadByte(bytes[1]);
        ReadByte(bytes[2]);
        ReadByte(bytes[3]);
    }
};

struct LoadedEntry
{
    uint64_t identifier;
    uint8_t payload[12];
};

struct BufferedSubrecord
{
    ScratchBuffer storage;
    SubrecordReader reader;
};

void BSStreamer_ScrapAllocator_Allocate(BufferedSubrecord* buffer);
void BSStreamer_ScrapAllocator_Free(BufferedSubrecord* buffer);
bool TESFile_GetChunkData(PluginFile* file, void* buffer, uint32_t size);

bool TESFile_GetChunkDataStructArrayStream(PluginFile* file, LoadedEntry* entries, uint32_t count)
{
    const SubrecordHeader& subrecord = *reinterpret_cast<const SubrecordHeader*>(
        reinterpret_cast<const uint8_t*>(file) + 0x2b0);
    BufferedSubrecord buffer;
    buffer.storage.size = subrecord.size;
    BSStreamer_ScrapAllocator_Allocate(&buffer);

    buffer.reader.cursor = buffer.storage.data;
    buffer.reader.recordTag = subrecord.recordTag;
    bool loaded = TESFile_GetChunkData(file, buffer.storage.data, subrecord.size);
    if (loaded)
    {
        for (uint32_t index = 0; index < count; ++index)
        {
            uint32_t identifier = 0;
            buffer.reader.ReadWord(&identifier);
            buffer.reader.ReadWord(entries[index].payload);
            buffer.reader.ReadWord(entries[index].payload + 4);
            buffer.reader.ReadWord(entries[index].payload + 8);
            entries[index].identifier = identifier;
        }
    }

    BSStreamer_ScrapAllocator_Free(&buffer);
    return loaded;
}
}   // namespace f4m_140385ba0

// @f4 0x140385d20
// TESFile::GetChunkDataStructArrayStream<UniqueNPCData>   tesfile.h:665
namespace f4m_140385d30 {
struct TESFile;
struct UniqueNPCData;
bool TESFile_GetChunkDataStructArrayStream_2(TESFile* self, UniqueNPCData* apData, unsigned int auiCount);

struct BSStreamer {
    struct ScrapAllocator {
        void* pData;
        uint32_t uiSize;
        uint32_t pad;
    protected:
        friend bool TESFile_GetChunkDataStructArrayStream_2(TESFile* self, UniqueNPCData* apData, unsigned int auiCount);
        void Allocate();
        void Free();
    };
};

struct TESFile {
    uint8_t unk00[0x2b0];
    uint16_t usChunkFlags;
    uint8_t unk2b2[6];
    uint32_t uiActualChunkSize;
    bool GetChunkData(void* apBuffer, unsigned int auiSize);
};

struct UniqueNPCData {
    uint64_t first;
    uint32_t mid;
    uint32_t pad;
    uint64_t third;
};

struct ChunkStream : BSStreamer::ScrapAllocator {
    const uint8_t* pCursor;
    uint16_t usFlags;
    __forceinline void Read(uint32_t& value)
    {
        uint8_t* dst = (uint8_t*)&value;
        dst[0] = *pCursor++;
        dst[1] = *pCursor++;
        dst[2] = *pCursor++;
        dst[3] = *pCursor++;
    }
};

union StreamWord {
    uint32_t value;
    uint8_t bytes[4];
};

// src: PC_PDB_2019 0x140385d30
bool TESFile_GetChunkDataStructArrayStream_2(TESFile* self, UniqueNPCData* apData, unsigned int auiCount)
{
    ChunkStream streamer;
    streamer.uiSize = self->uiActualChunkSize;
    streamer.Allocate();
    streamer.pCursor = (const uint8_t*)streamer.pData;
    streamer.usFlags = self->usChunkFlags;
    bool ok = self->GetChunkData(streamer.pData, self->uiActualChunkSize);
    if (ok) {
        for (unsigned int i = 0; i < auiCount; i++) {
            uint32_t a = 0;
            streamer.Read(a);
            streamer.Read(apData[i].mid);
            uint32_t c = 0;
            streamer.Read(c);
            apData[i].first = a;
            apData[i].third = c;
        }
    }
    streamer.Free();
    return ok;
}
}   // namespace f4m_140385d30

// @f4 0x140385f30
// TESForm::InitItemTT<TESFaction,TESForm::DefaultFormIDResolver<TESFaction> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESFaction_DEFINED")
namespace f4m_140385f40 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESFaction_DEFINED
#define F4_FORM_REFERENCE_TESFaction_DEFINED
class TESFaction : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<TESFaction>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESFaction*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140385f40
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESFaction_DEFINED")

// @f4 0x140385fb0
// TESForm::InitItemTT<TESNPC,TESForm::DefaultFormIDResolver<TESNPC> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESNPC_DEFINED")
namespace f4m_140385fc0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESNPC_DEFINED
#define F4_FORM_REFERENCE_TESNPC_DEFINED
class TESNPC : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_2(FormReference<TESNPC>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESNPC*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140385fc0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESNPC_DEFINED")

// @f4 0x140386030
// IsInArray<BSTEventSink<LocationCleared::Event> *,ArrayEqualFunctor<BSTEventSink<LocationCleared::Event> *,BSTEventSink<LocationCleared::Event> *>,BSTArrayHeapAllocator,BSTEventSink<LocationCleared::Ev   bstarrayalg.h:305
namespace f4m_140386040 {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocationCleared::Event>*, BSTEventSink<LocationCleared::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocationCleared_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocationCleared_Event* a, const BSTEventSinkLocationCleared_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkLocationCleared_EventPtrArray& array, BSTEventSinkLocationCleared_Event*& key, BSTEventSinkLocationCleared_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLocationCleared_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140386040

// @f4 0x140386090
// IsInArray<BSTEventSink<LocationCleared::Event> *,BSTArrayHeapAllocator,BSTEventSink<LocationCleared::Event> *>   bstarrayalg.h:310
namespace f4m_1403860a0 {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkLocationCleared_EventPtrArray& array, BSTEventSinkLocationCleared_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocationCleared_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1403860a0

// @f4 0x1403860f0
// IsInArray<BSTEventSink<LocationLinked::Event> *,ArrayEqualFunctor<BSTEventSink<LocationLinked::Event> *,BSTEventSink<LocationLinked::Event> *>,BSTArrayHeapAllocator,BSTEventSink<LocationLinked::Event>   bstarrayalg.h:305
namespace f4m_140386100 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocationLinked::Event>*, BSTEventSink<LocationLinked::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocationLinked_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocationLinked_Event* a, const BSTEventSinkLocationLinked_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_3(BSTEventSinkLocationLinked_EventPtrArray& array, BSTEventSinkLocationLinked_Event*& key, BSTEventSinkLocationLinked_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLocationLinked_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140386100

// @f4 0x140386150
// IsInArray<BSTEventSink<LocationLinked::Event> *,BSTArrayHeapAllocator,BSTEventSink<LocationLinked::Event> *>   bstarrayalg.h:310
namespace f4m_140386160 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_4(BSTEventSinkLocationLinked_EventPtrArray& array, BSTEventSinkLocationLinked_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocationLinked_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140386160

// @f4 0x1403861b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned i   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403861c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1403861c0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140386270
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140386280 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_2(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 4);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140386280
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140386330
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140386340 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_3(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 4);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140386340
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403863f0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TES   bstscattertable.h:962
namespace f4m_140386400 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_140386400
{
    uint32_t key;               // 0x00
    uint32_t value;             // 0x04
    HashEntry_140386400* next;  // 0x08
};

// The table: bucket array at 0x20.
struct HashTable_140386400
{
    int unk00;
    uint32_t count;      // 0x04
    uint32_t limit;      // 0x08
    uint32_t unk0C;      // 0x0C
    void* end;           // 0x10
    int unk18;
    HashEntry_140386400* buckets;   // 0x20
};

typedef void (*ReleaseEntryFn_140386400)(uint32_t* key, uint32_t* value);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Releases every node of the table with the given callback and optionally frees its bucket array.
void BSTScatterTableBase_KillTable_4(HashTable_140386400* table, ReleaseEntryFn_140386400 release, bool freeBuckets)
{
    HashEntry_140386400* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                uint32_t key = entry->key;
                release(&key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeBuckets)
        {
            HashEntry_140386400* block = table->buckets;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)block, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace f4m_140386400

// @f4 0x1403864b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned i   bstscattertable.h:962
namespace f4m_1403864c0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TableEntry {
    uint64_t field_00;
    ArrayHolder* holder;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void BSTScatterTableBase_KillTable_5(Table* table, int unused, bool freeEntries) {
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            TableEntry* entry = entries;
            do {
                --remaining;
                if (entry->field_10) {
                    ArrayHolder* holder = entry->holder;
                    if (holder) {
                        if (holder->allocator.data) {
                            holder->allocator.Deallocate();
                            holder->base.size = 0;
                        }
                        BSTArrayBase_dtor(&holder->base);
                        BSTArrayHeapAllocator_dtor(&holder->allocator);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, holder, false);
                    }
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeEntries) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1403864c0

// @f4 0x1403865d0
// RemoveFirstEqual<unsigned int,ArrayEqualFunctor<unsigned int,unsigned int>,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:409
namespace f4m_1403865e0 {
// RemoveFirstEqual_2: removes the given value from an array of 32-bit values and says whether it was there: the first
// equal element is found, and the elements after it move down one place (an array of one element is just emptied).
// The array uses include/ BSTArray.h; the owning struct is a private stand-in in own words.

struct ValueArray
{
    bool RemoveFirstEqual_2(const uint32_t& value);

    uint32_t Find(const uint32_t& value) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<uint32_t*>(allocator.data)[i] == value)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(uint32_t));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool ValueArray::RemoveFirstEqual_2(const uint32_t& value)
{
    uint32_t index = Find(value);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1403865e0

// @f4 0x140386670
// RemoveFirstEqual<unsigned int,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:417
namespace f4m_140386680 {
void BSTArrayBase_MoveItems(uint32_t* count, uint32_t* entries, uint32_t destination,
                   uint32_t source, uint32_t amount, uint32_t elementSize);

struct IdArray
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find(const uint32_t& value) const
    {
        uint32_t found = uint32_t(-1);
        const uint32_t size = count;
        uint32_t index = 0;
        if (size)
        {
            size_t byteOffset = 0;
            do
            {
                if (found != uint32_t(-1))
                    break;
                const uint32_t* entry = reinterpret_cast<const uint32_t*>(
                    reinterpret_cast<const uint8_t*>(entries) + byteOffset);
                if (*entry == value)
                    found = index;
                ++index;
                byteOffset += sizeof(*entry);
            }
            while (index < size);
        }
        return found;
    }

    void Erase(uint32_t index)
    {
        if (count == 1)
        {
            if (entries)
                count = 0;
        }
        else
        {
            BSTArrayBase_MoveItems(&count, entries, index, index + 1, count - index - 1, sizeof(*entries));
            --count;
        }
    }
};

bool RemoveFirstEqual_f(IdArray* array, const uint32_t& value)
{
    const uint32_t index = array->Find(value);
    if (index != uint32_t(-1))
        array->Erase(index);
    return index != uint32_t(-1);
}
}   // namespace f4m_140386680

// @f4 0x140386710
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:438
namespace f4m_140386720 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140386720

// @f4 0x140386a10
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:438
namespace f4m_140386a20 {
struct Val8_140386a20 { uint32_t lo; uint32_t hi; };

struct ScatterEntry_140386a20 {
    uint32_t key;
    Val8_140386a20 value;
    ScatterEntry_140386a20* next;

    void Set(const uint32_t& newKey, const Val8_140386a20& newValue, ScatterEntry_140386a20* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_140386a20;
extern ScatterEntry_140386a20* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_140386a20* table, ScatterEntry_140386a20* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140386a20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140386a20* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_140386a20* entries, uint32_t hash, const uint32_t* key, const Val8_140386a20* value);
};

bool ScatterTable_140386a20::InsertEntry(ScatterEntry_140386a20* entries, uint32_t hash, const uint32_t* key, const Val8_140386a20* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140386a20* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140386a20* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value.lo = value->lo;
                    cur->value.hi = value->hi;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140386a20* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140386a20* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140386a20), entry, sizeof(ScatterEntry_140386a20));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140386a20

// @f4 0x140386b90
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:438
namespace f4m_140386ba0 {
struct HandleKey_140386ba0 {
    uint32_t raw;
    HandleKey_140386ba0() : raw(0) {}
    HandleKey_140386ba0(const HandleKey_140386ba0& o) : raw(o.raw) {}
};


struct ScatterEntry_140386ba0 {
    HandleKey_140386ba0 key;
    uint32_t value;
    ScatterEntry_140386ba0* next;

    ScatterEntry_140386ba0(const HandleKey_140386ba0& newKey, const uint32_t& newValue, ScatterEntry_140386ba0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140386ba0;
extern ScatterEntry_140386ba0* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_140386ba0* table, ScatterEntry_140386ba0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140386ba0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140386ba0* sentinel;

    bool SetAt(ScatterEntry_140386ba0* entries, uint32_t hash, const HandleKey_140386ba0* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x140386ba0
bool ScatterTable_140386ba0::SetAt(ScatterEntry_140386ba0* entries, uint32_t hash, const HandleKey_140386ba0* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140386ba0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140386ba0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140386ba0* cur = entry;
            do {
                if (cur->key.raw == key->raw) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140386ba0* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.raw, 0);
                    ScatterEntry_140386ba0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140386ba0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140386ba0), entry, sizeof(ScatterEntry_140386ba0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140386ba0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140386ba0

// @f4 0x140386d00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:527
namespace f4m_140386d10 {
struct ScatterEntry_140386d10 {
    uint32_t key;
    ScatterEntry_140386d10* next;
    ScatterEntry_140386d10(const uint32_t& newKey, ScatterEntry_140386d10* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140386d10;
extern ScatterEntry_140386d10* BSTScatterTableKernel_GetNewEntry_4(ScatterTable_140386d10* table, ScatterEntry_140386d10* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140386d10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140386d10* sentinel;
    int SetAtIfNotPresent(ScatterEntry_140386d10* entries, uint32_t hash, const uint32_t* key);
};

// src: PC_PDB_2019 0x140386d10
int ScatterTable_140386d10::SetAtIfNotPresent(ScatterEntry_140386d10* entries, uint32_t hash, const uint32_t* key) {
    int result = 0;
    if (entries) {
        ScatterEntry_140386d10* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140386d10(*key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_140386d10* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140386d10* freeEntry = BSTScatterTableKernel_GetNewEntry_4(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140386d10* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140386d10(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140386d10), entry, sizeof(ScatterEntry_140386d10));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140386d10(*key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140386d10

// @f4 0x140386e50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1098
namespace f4m_140386e60 {
// src: PDB 1.10.155 (BSTScatterTableBase for unsigned key/value pairs)
struct LocationScatterTable
{
    char reserved[0x20];
    void* pTable; // src: PDB 1.10.155, +0x20
};

struct NoOpPreviousValueFunctor {};       // src: PDB 1.10.155

unsigned int BSCRC32_GenerateCRC(unsigned int* out, unsigned int value, unsigned int seed); // src: PDB 1.10.155 (BSCRC32::GenerateCRC)
int BSTScatterTableKernel_SetAtIfNotPresent(LocationScatterTable* self, void* table, unsigned int crc, unsigned int* key,
                  const unsigned int* value, NoOpPreviousValueFunctor* functor); // src: PDB 1.10.155 (SetAtIfNotPresent)
void BSTScatterTableBase_Rehash_2(LocationScatterTable* self); // src: PDB 1.10.155 (Rehash)

// BSTScatterTableBase<...>::SetAtIfNotPresentImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtIfNotPresentImpl_2(LocationScatterTable* self, unsigned int* aKey, const unsigned int* aValue,
                   NoOpPreviousValueFunctor* arPreviousValue)
{
    unsigned int aiCRC;
    BSCRC32_GenerateCRC(&aiCRC, *aKey, 0);
    unsigned int v6 = aiCRC;
    int i = BSTScatterTableKernel_SetAtIfNotPresent(self, self->pTable, v6, aKey, aValue, arPreviousValue);
    while ( i == 0 )
    {
        BSTScatterTableBase_Rehash_2(self);
        i = BSTScatterTableKernel_SetAtIfNotPresent(self, self->pTable, v6, aKey, aValue, arPreviousValue);
    }
    return i == 1;
}
}   // namespace f4m_140386e60

// @f4 0x140386ef0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned i   bstscattertable.h:1058
namespace f4m_140386f00 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_140386f00

// @f4 0x140386f80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1058
namespace f4m_140386f90 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_4(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_4(object);
}
}   // namespace f4m_140386f90

// @f4 0x140387010
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1058
namespace f4m_140387020 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_5(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_4(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_5(object);
}
}   // namespace f4m_140387020

// @f4 0x1403870a0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TES   bstscattertable.h:1058
namespace f4m_1403870b0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_4(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_1403870b0

// @f4 0x140387150
// BSTArray<BSTEventSink<LocationCleared::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<LocationCleared::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140387160 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140387160

// @f4 0x140387170
// BSTArray<BSTEventSink<LocationLinked::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<LocationLinked::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140387180 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140387180

// @f4 0x140387190
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1403871a0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1403871a0

// @f4 0x1403871b0
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1403871c0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1403871c0

// @f4 0x1403871d0
// BSTArray<BGSLocation::KEYWORD_DATA,BSTArrayHeapAllocator>::BSTArray<BGSLocation::KEYWORD_DATA,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1403871e0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1403871e0

// @f4 0x1403871f0
// BSTArray<SpecialRefData,BSTArrayHeapAllocator>::BSTArray<SpecialRefData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140387200 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140387200

// @f4 0x140387210
// BSTArray<UniqueNPCData,BSTArrayHeapAllocator>::BSTArray<UniqueNPCData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140387220 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_7(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140387220

// @f4 0x1403873b0
// BSTEventSource<LocationCleared::Event>::BSTEventSource<LocationCleared::Event>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1403873c0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1403873c0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140387420
// BSTEventSource<LocationLinked::Event>::BSTEventSource<LocationLinked::Event>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140387430 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ctor_2(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140387430
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140387920
// ConcreteFormFactory<BGSLocation,107>::ConcreteFormFactory<BGSLocation,107>   tesform.h:206
namespace f4m_140387930 {
class TESForm;
class BGSLocation;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSLocation, 107>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(107, this);
}
}   // namespace f4m_140387930

// @f4 0x140387a90
// OverrideData::OverrideData
namespace f4m_140387aa0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The end mark of the index.  src: reasoned (.data)
extern uint32_t DAT_1436d13e4;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// The overrides of one form, and an index of them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class OverrideData {
public:
    OverrideData();

    BSTArray overrides;
    BSTHashMap<&DAT_1436d13e4> index;
};

// src: modding community (Buffout 4 PDB)
OverrideData::OverrideData()
{
}
}   // namespace f4m_140387aa0

// @f4 0x140387ba0
// BSTArray<BSTEventSink<LocationCleared::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<LocationCleared::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140387bb0 {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLocationCleared_EventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140387bb0

// @f4 0x140387be0
// BSTArray<BSTEventSink<LocationLinked::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<LocationLinked::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140387bf0 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLocationLinked_EventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140387bf0

// @f4 0x140387c20
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140387c30 {
struct BSTTupleUintUint;  // BSTTuple<uint,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleUintUintArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140387c30

// @f4 0x140387c60
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140387c70 {
struct BSTTupleBGSLocationRefTypeUint;  // BSTTuple<BGSLocationRefType*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSLocationRefTypeUintArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140387c70

// @f4 0x140387ca0
// BSTArray<BGSLocation::KEYWORD_DATA,BSTArrayHeapAllocator>::~BSTArray<BGSLocation::KEYWORD_DATA,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140387cb0 {
struct BGSLocation_KEYWORD_DATA;  // BGSLocation::KEYWORD_DATA
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator>
struct BGSLocation_KEYWORD_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSLocation_KEYWORD_DATAArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140387cb0

// @f4 0x140387ce0
// BSTArray<SpecialRefData,BSTArrayHeapAllocator>::~BSTArray<SpecialRefData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140387cf0 {
struct SpecialRefData;  // SpecialRefData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void SpecialRefDataArray::BSTArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140387cf0

// @f4 0x140387d20
// BSTArray<UniqueNPCData,BSTArrayHeapAllocator>::~BSTArray<UniqueNPCData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140387d30 {
struct UniqueNPCData;  // UniqueNPCData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UniqueNPCDataArray::BSTArray_dtor_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140387d30

// @f4 0x140387e40
// BSTEventSource<LocationCleared::Event>::~BSTEventSource<LocationCleared::Event>
namespace f4m_140387e50 {
struct LocationCleared_EventSink;  // BSTEventSink<LocationCleared::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct LocationCleared_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<LocationCleared::Event>
struct LocationCleared_EventSource {
    BSSpinLock lock;
    LocationCleared_EventSinkPtrArray sinks;
    LocationCleared_EventSinkPtrArray pendingRegisters;
    LocationCleared_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void LocationCleared_EventSource::BSTEventSource_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140387e50

// @f4 0x140387ee0
// BSTEventSource<LocationLinked::Event>::~BSTEventSource<LocationLinked::Event>
namespace f4m_140387ef0 {
struct LocationLinked_EventSink;  // BSTEventSink<LocationLinked::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct LocationLinked_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<LocationLinked::Event>
struct LocationLinked_EventSource {
    BSSpinLock lock;
    LocationLinked_EventSinkPtrArray sinks;
    LocationLinked_EventSinkPtrArray pendingRegisters;
    LocationLinked_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_2();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void LocationLinked_EventSource::BSTEventSource_dtor_2()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140387ef0

// @f4 0x140388040
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned i   bstscattertable.h:1024
namespace f4m_140388050 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140388050

// @f4 0x140388100
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1024
namespace f4m_140388110 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_3(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor_2(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 16)) {
                BSTScatterTableKernel_NoOpFunctor_3(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 16) = nullptr;
            }
            entries += 24;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_140388110

// @f4 0x1403881c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1024
namespace f4m_1403881d0 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor_3(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 16)) {
                BSTScatterTableKernel_NoOpFunctor(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 16) = nullptr;
            }
            entries += 24;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_1403881d0

// @f4 0x140388280
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TES   bstscattertable.h:1024
namespace f4m_140388290 {
// One chained hash-table slot.
struct HashEntry_140388290
{
    uint32_t key;               // 0x00
    uint32_t value;             // 0x04
    HashEntry_140388290* next;  // 0x08
};

// The table: bucket array at 0x20.
struct HashTable_140388290
{
    int unk00;
    uint32_t count;      // 0x04
    uint32_t limit;      // 0x08
    uint32_t unk0C;      // 0x0C
    void* end;           // 0x10
    int unk18;
    HashEntry_140388290* buckets;   // 0x20
};

struct OwnedObject;

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor_4(uint32_t* key, uint32_t* value);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Releases every node of the table and frees its bucket array.
void BSTScatterTableBase_dtor_4(HashTable_140388290* table)
{
    HashEntry_140388290* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                uint32_t key = entry->key;
                BSTScatterTableKernel_NoOpFunctor_4(&key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        entry = table->buckets;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)entry, 0);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace f4m_140388290

// @f4 0x140388420
// ConcreteFormFactory<BGSLocation,107>::~ConcreteFormFactory<BGSLocation,107>   tesform.h:207
namespace f4m_140388430 {
class TESForm;
class BGSLocation;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSLocation, 107>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(107);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140388430

// @f4 0x1403884d0
// OverrideData::~OverrideData
namespace f4m_1403884e0 {
uint64_t BSTScatterTableBase_dtor_5(uint64_t);
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);

uint64_t OverrideData_dtor(uint64_t arg1)
{
    BSTScatterTableBase_dtor_5((arg1 + 0x20));
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value181 == 0)) {
        BSTArrayHeapAllocator_Deallocate(arg1);
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    }
    BSTArrayBase_dtor(arg1 + 0x10);
    return BSTArrayHeapAllocator_dtor(arg1);
}
}   // namespace f4m_1403884e0

// @f4 0x140388560
// NiPointer<QueuedPromoteLocationReferencesTask>::operator=   nismartpointer.h:155
namespace f4m_140388570 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140388570

// @f4 0x1403888f0
// TESForm::DefaultFormIDResolver<TESFaction>::operator()   tesform.h:1147
namespace f4m_140388900 {
// src: RTTI
class TESFaction : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESFaction.
TESFaction* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESFaction*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140388900

// @f4 0x140388920
// TESForm::DefaultFormIDResolver<TESNPC>::operator()   tesform.h:1147
namespace f4m_140388930 {
// src: RTTI
class TESNPC : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESNPC.
TESNPC* TESForm_DefaultFormIDResolver_op_call_2(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESNPC*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140388930

// @f4 0x140388950
// BSContainer::HashMapDeleter<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *>::operator()   bsthashmaputils.h:36
namespace f4m_140388960 {
struct MemoryManager;

// A heap-allocated resource that owns a buffer and a state block.
struct OwnedResource
{
    void* buffer;
    uint64_t reserved;
    int32_t stateCount;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void BSTArrayHeapAllocator_Deallocate(OwnedResource* resource);
void BSTArrayBase_dtor(int32_t* state);
void BSTArrayHeapAllocator_dtor(OwnedResource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t alignment);

// Releases a resource and returns its memory to the memory manager; always returns 1.
int32_t BSContainer_HashMapDeleter_op_call(void* context, void* unused, OwnedResource* resource)
{
    if (resource)
    {
        if (resource->buffer)
        {
            BSTArrayHeapAllocator_Deallocate(resource);
            resource->stateCount = 0;
        }
        BSTArrayBase_dtor(&resource->stateCount);
        BSTArrayHeapAllocator_dtor(resource);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
    }
    return 1;
}
}   // namespace f4m_140388960

// @f4 0x140388bd0
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_140388be0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140388be0

// @f4 0x140388c50
// BSTScatterTableEntry<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140388c60 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140388c60

// @f4 0x140388ca0
// BSTScatterTableEntry<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140388cb0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140388cb0

// @f4 0x140388cf0
// BSTScatterTableEntry<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140388d00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140388d00

// @f4 0x140388d40
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140388d50 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, uint>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintEntry {
    uint32_t key;
    uint32_t value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintEntry* BSTScatterTableEntry_scalar_deleting_destructor_4(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintEntry::BSTScatterTableEntry_scalar_deleting_destructor_4(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140388d50

// @f4 0x140388d90
// ConcreteFormFactory<BGSLocation,107>::`scalar deleting destructor'
namespace f4m_140388da0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSLocation (form type 0x6b).
struct BGSLocationFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c83818; // ConcreteFormFactory<BGSLocation, 107> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSLocationFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSLocation,107> (scalar deleting destructor)
BGSLocationFormFactory* BGSLocationFormFactory_DeletingDestructor(BGSLocationFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c83818;
    IFormFactory_UnregisterFormFactory(0x6b);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_140388da0

// @f4 0x140388e00
// ConcreteObjectFormFactory<BGSLocation,107,71,7>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140388e10 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSLocation;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSLocation, 107>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSLocation, 107>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLocation, 107>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140388e10
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140388e70
// BGSLocation::`scalar deleting destructor'
namespace f4m_140388e80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSLocation_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSLocation_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140388e80

// @f4 0x140388ed0
// OverrideData::`scalar deleting destructor'
namespace f4m_140388ee0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0xc];
    unsigned char m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSTScatterTableBase_dtor_5(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* OverrideData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_5(&apArg1->m20, apArg2);
    if (apArg1->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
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
}   // namespace f4m_140388ee0

// @f4 0x140388f50
// QueuedPromoteLocationReferencesTask::`scalar deleting destructor'
namespace f4m_140388f60 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void QueuedPromoteReferencesTask_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* QueuedPromoteLocationReferencesTask_scalar_deleting_destructor(void* object, uint32_t flags)
{
    QueuedPromoteReferencesTask_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140388f60

// @f4 0x140388fc0
// BSTArray<BSTEventSink<LocationCleared::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140388fd0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140388fd0

// @f4 0x140389020
// BSTArray<BSTEventSink<LocationLinked::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140389030 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_2(BSTEventSinkLocationLinked_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkLocationLinked_EventPtrArray::BSTArray_Add_2(BSTEventSinkLocationLinked_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkLocationLinked_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkLocationLinked_Event**>(data)[index]) BSTEventSinkLocationLinked_Event*(item);
    }
    return index;
}
}   // namespace f4m_140389030

// @f4 0x140389080
// BSTArray<BGSLocation *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140389090 {
// Element type of the array; only its pointer is ever stored.
struct ArrayItem;

// Allocator that keeps its items in the scrap heap's block.
class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    ArrayItem** buffer;
    uint32_t capacity;
};

// A BSTArray of ArrayItem pointers on the scrap allocator.
struct PointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends the pointer, growing the block when needed; returns its index.
uint32_t BSTArray_Add_3(PointerArray* array, ArrayItem* const& entry)
{
    uint32_t available = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(entry));
    new (array->allocator.buffer + index) ArrayItem*(entry);
    return index;
}
}   // namespace f4m_140389090

// @f4 0x1403890e0
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1403890f0 {
// BSTTuple<uint,uint>
struct BSTTupleUintUint {
    BSTTupleUintUint(const BSTTupleUintUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleUintUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintUintArray::Add(const BSTTupleUintUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUintUint*>(data)[index]) BSTTupleUintUint(item);
    }
    return index;
}
}   // namespace f4m_1403890f0

// @f4 0x140389150
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140389160 {
// BSTTuple<BGSLocationRefType*,uint>
struct BSTTupleBGSLocationRefTypeUint {
    BSTTupleBGSLocationRefTypeUint(const BSTTupleBGSLocationRefTypeUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSLocationRefTypeUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSLocationRefTypeUintArray::Add(const BSTTupleBGSLocationRefTypeUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSLocationRefTypeUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSLocationRefTypeUint*>(data)[index]) BSTTupleBGSLocationRefTypeUint(item);
    }
    return index;
}
}   // namespace f4m_140389160

// @f4 0x1403891b0
// BSTArray<BGSLocation::KEYWORD_DATA,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1403891c0 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_4(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_1403891c0

// @f4 0x140389220
// BSTArray<SpecialRefData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140389230 {
// SpecialRefData
struct SpecialRefData {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const SpecialRefData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t SpecialRefDataArray::Add(const SpecialRefData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(SpecialRefData));
    if (index != (uint32_t)-1) {
        new (&static_cast<SpecialRefData*>(data)[index]) SpecialRefData(item);
    }
    return index;
}
}   // namespace f4m_140389230

// @f4 0x1403892a0
// BSTArray<UniqueNPCData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1403892b0 {
// UniqueNPCData
struct UniqueNPCData {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const UniqueNPCData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t UniqueNPCDataArray::Add(const UniqueNPCData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(UniqueNPCData));
    if (index != (uint32_t)-1) {
        new (&static_cast<UniqueNPCData*>(data)[index]) UniqueNPCData(item);
    }
    return index;
}
}   // namespace f4m_1403892b0

// @f4 0x140389330
// BSTArray<BSTEventSink<LocationCleared::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140389340 {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocationCleared_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocationCleared_Event*));
}
}   // namespace f4m_140389340

// @f4 0x140389370
// BSTArray<BSTEventSink<LocationLinked::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140389380 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocationLinked_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocationLinked_Event*));
}
}   // namespace f4m_140389380

// @f4 0x1403893b0
// BSTArray<BGSLocation *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1403893c0 {
struct BGSLocation;  // BGSLocation
class ScrapHeap;

// BSTArray<BGSLocation*, BSScrapArrayAllocator>
struct BGSLocationPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSLocationPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSLocation*));
}
}   // namespace f4m_1403893c0

// @f4 0x1403893f0
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140389400 {
struct BSTTupleUintUint;  // BSTTuple<uint,uint>

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<uint,uint>) */);
}
}   // namespace f4m_140389400

// @f4 0x140389430
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140389440 {
struct BSTTupleBGSLocationRefTypeUint;  // BSTTuple<BGSLocationRefType*,uint>

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSLocationRefTypeUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BGSLocationRefType*,uint>) */);
}
}   // namespace f4m_140389440

// @f4 0x140389470
// BSTArray<BGSLocation::KEYWORD_DATA,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140389480 {
struct BGSLocation_KEYWORD_DATA;  // BGSLocation::KEYWORD_DATA

// BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator>
struct BGSLocation_KEYWORD_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSLocation_KEYWORD_DATAArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSLocation::KEYWORD_DATA) */);
}
}   // namespace f4m_140389480

// @f4 0x1403894b0
// BSTArray<SpecialRefData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1403894c0 {
struct SpecialRefData;  // SpecialRefData

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SpecialRefDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(SpecialRefData) */);
}
}   // namespace f4m_1403894c0

// @f4 0x1403894f0
// BSTArray<UniqueNPCData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140389500 {
struct UniqueNPCData;  // UniqueNPCData

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UniqueNPCDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(UniqueNPCData) */);
}
}   // namespace f4m_140389500

// @f4 0x140389530
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140389540 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>*>>
struct UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace f4m_140389540

// @f4 0x140389580
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140389590 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries_140389590(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, static_cast<size_t>(count) * 24, 0, false);
}
}   // namespace f4m_140389590

// @f4 0x1403895d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1403895e0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries_1403895e0(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, static_cast<size_t>(count) * 24, 0, false);
}
}   // namespace f4m_1403895e0

// @f4 0x140389620
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140389630 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_140389630

// @f4 0x140389730
// BSTArray<BSTEventSink<LocationCleared::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140389740 {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocationCleared_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140389740

// @f4 0x140389760
// BSTArray<BSTEventSink<LocationLinked::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140389770 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocationLinked_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140389770

// @f4 0x140389790
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403897a0 {
struct BSTTupleUintUint;  // BSTTuple<uint,uint>

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleUintUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403897a0

// @f4 0x1403897c0
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403897d0 {
struct BSTTupleBGSLocationRefTypeUint;  // BSTTuple<BGSLocationRefType*,uint>

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSLocationRefTypeUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403897d0

// @f4 0x1403897f0
// BSTArray<BGSLocation::KEYWORD_DATA,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140389800 {
struct BGSLocation_KEYWORD_DATA;  // BGSLocation::KEYWORD_DATA

// BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator>
struct BGSLocation_KEYWORD_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSLocation_KEYWORD_DATAArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140389800

// @f4 0x140389820
// BSTArray<SpecialRefData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140389830 {
struct SpecialRefData;  // SpecialRefData

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void SpecialRefDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140389830

// @f4 0x140389850
// BSTArray<UniqueNPCData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140389860 {
struct UniqueNPCData;  // UniqueNPCData

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UniqueNPCDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140389860

// @f4 0x140389900
// BSTArray<UnloadedRefData,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140389910 {
struct FUN_140389910_Struct {
    uint64_t unk00;
};

struct FUN_140389910_Element {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void BSTArray_ConstructDefaultItems(FUN_140389910_Struct* self, uint32_t index, uint32_t count)
{
    FUN_140389910_Element* elem = reinterpret_cast<FUN_140389910_Element*>(
        reinterpret_cast<uint8_t*>(self->unk00) + static_cast<uint64_t>(index) * 0xC);
    if (count != 0) {
        uint64_t n = count;
        uint64_t zero = 0;
        do {
            if (elem != nullptr) {
                elem->unk00 = zero;
                elem->unk08 = 0x7FFF7FFF;
            }
            elem = reinterpret_cast<FUN_140389910_Element*>(reinterpret_cast<uint8_t*>(elem) + 0xC);
        } while (--n);
    }
}
}   // namespace f4m_140389910

// @f4 0x140389940
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:209
namespace f4m_140389950 {
void BSTScatterTableKernel_ConstructEntry(void *destination, void *value, const uint32_t *first,
                   const void *const *second) {
  if (destination) {
    char *bytes = static_cast<char *>(destination);
    *reinterpret_cast<uint32_t *>(destination) = *first;
    const void *secondValue = *second;
    *reinterpret_cast<void **>(bytes + 0x10) = value;
    *reinterpret_cast<const void **>(bytes + 8) = secondValue;
  }
}
}   // namespace f4m_140389950

// @f4 0x140389960
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:209
namespace f4m_140389970 {
// The second part of the record: a word and a flag.
struct FUN_140389970_Info
{
    FUN_140389970_Info(const FUN_140389970_Info& o) : value(o.value), flag(o.flag) {}
    uint32_t value;
    bool     flag;
};

// Reasoned: a record built in place (the storage may be NULL).
struct FUN_140389970_Record
{
    FUN_140389970_Record(void* owner, const uint32_t& id, const FUN_140389970_Info& info) throw()
        : id(id), info(info), owner(owner)
    {
    }

    uint32_t           id;     // 0x00
    FUN_140389970_Info info;   // 0x04
    void*              owner;  // 0x10
};

// Constructs the record in place (the allocator's construct: the storage may be NULL).
void BSTScatterTableKernel_ConstructEntry_2(FUN_140389970_Record* record, void* owner, const uint32_t& id, const FUN_140389970_Info& info)
{
    new (record) FUN_140389970_Record(owner, id, info);
}
}   // namespace f4m_140389970

// @f4 0x140389980
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:209
namespace f4m_140389990 {
struct Value
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct Target
{
    uint32_t unknown000;
    Value unknown004;
    uint8_t unknown00c[0x4];
    uint64_t unknown010;
};

void BSTScatterTableKernel_ConstructEntry_3(Target* object, uint64_t value, const uint32_t* source, const Value* data)
{
    if (object == nullptr)
        return;
    object->unknown000 = *source;
    Value copy = *data;
    object->unknown010 = value;
    object->unknown004 = copy;
}
}   // namespace f4m_140389990

// @f4 0x1403899a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:209
namespace f4m_1403899b0 {
struct PairEntry_1403899b0
{
    uint32_t first;
    uint32_t second;
    uint64_t data;
};

void BSTScatterTableKernel_ConstructEntry_4(PairEntry_1403899b0* dest, uint64_t data, uint32_t* srcFirst, uint32_t* srcSecond)
{
    if (dest == 0)
        return;
    dest->first = *srcFirst;
    dest->second = *srcSecond;
    dest->data = data;
}
}   // namespace f4m_1403899b0

// @f4 0x1403899c0
// ConcreteFormFactory<BGSLocation,107>::Create   tesform.h:210
namespace f4m_1403899d0 {
class BGSLocation;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BGSLocation* BGSLocation_ctor(void* storage);

BGSLocation* ConcreteFormFactory_Create()
{
    const size_t locationSize = 0x140;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, locationSize, 0, false);
    return storage ? BGSLocation_ctor(storage) : 0;
}
}   // namespace f4m_1403899d0

// @f4 0x140389a10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140389a20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140389a20

// @f4 0x140389a50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140389a60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140389a60

// @f4 0x140389a90
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140389aa0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140389aa0

// @f4 0x140389ad0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140389ae0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140389ae0

// @f4 0x140389b50
// BSTArray<BSTEventSink<LocationCleared::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140389b60 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140389b60

// @f4 0x140389b60
// BSTArray<BSTEventSink<LocationLinked::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140389b70 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140389b70

// @f4 0x140389b70
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140389b80 {
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140389b80

// @f4 0x140389b80
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140389b90 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_140389b90

// @f4 0x140389b90
// BSTArray<BGSLocation::KEYWORD_DATA,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140389ba0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_5()
{
}
}   // namespace f4m_140389ba0

// @f4 0x140389ba0
// BSTArray<SpecialRefData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140389bb0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_6()
{
}
}   // namespace f4m_140389bb0

// @f4 0x140389bb0
// BSTArray<UniqueNPCData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140389bc0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_7()
{
}
}   // namespace f4m_140389bc0

// @f4 0x140389bc0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTA   bsthashmap.h:361
namespace f4m_140389bd0 {
void** BSTHashMapBase_End(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_140389bd0

// @f4 0x140389bf0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned i   bstscattertable.h:1354
namespace f4m_140389c00 {
// A 24-byte table entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// A table with a current index at +0x04 and its entries at +0x20.  src: reasoned name
struct Table {
    uint32_t unknown000;
    uint32_t index;
    char unknown008[0x18];
    Entry* entries;
};

// A pair of entry pointers.  src: reasoned name
struct Range {
    Entry* first;
    Entry* last;
};

// The current entry as a range, or an empty range when there are no entries.
Range* BSTScatterTableBase_EndImpl(const Table* table, Range* out)
{
    if (table->entries) {
        Entry* entry = &table->entries[table->index];
        out->first = entry;
        out->last = entry;
    } else {
        out->first = 0;
        out->last = 0;
    }
    return out;
}
}   // namespace f4m_140389c00

// @f4 0x140389c20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1340
namespace f4m_140389c30 {
// A 24-byte table entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// A table with a current index at +0x04 and its entries at +0x20.  src: reasoned name
struct Table {
    uint32_t unknown000;
    uint32_t index;
    char unknown008[0x18];
    Entry* entries;
};

// A pair of entry pointers.  src: reasoned name
struct Range {
    Entry* first;
    Entry* last;
};

// The current entry as a range, or an empty range when there are no entries.
Range* BSTScatterTableBase_EndImpl_2(const Table* table, Range* out)
{
    if (table->entries) {
        Entry* entry = &table->entries[table->index];
        out->first = entry;
        out->last = entry;
    } else {
        out->first = 0;
        out->last = 0;
    }
    return out;
}
}   // namespace f4m_140389c30

// @f4 0x140389c50
// QueuedPromoteLocationReferencesTask::Finish   bgslocation.cpp:1070
namespace f4m_140389c60 {
struct Object;

struct Object
{
	char pad00[0x78];
	unsigned __int64 u78;
};

void QueuedPromoteReferencesTask_Finish();
void BGSLocation_FinishLoadingLocation(unsigned __int64);

void QueuedPromoteLocationReferencesTask_Finish(Object* apThis)
{
	QueuedPromoteReferencesTask_Finish();
	BGSLocation_FinishLoadingLocation(apThis->u78);
}
}   // namespace f4m_140389c60

// @f4 0x140389ce0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:301
namespace f4m_140389cf0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140389cf0

// @f4 0x140389d40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:301
namespace f4m_140389d50 {
struct TableEntry
{
    uint32_t key;
    void* value;
    TableEntry* next;
};

struct LookupTable
{
    uint32_t size;
    uint32_t capacity;
    uintptr_t unknown08;
    TableEntry* chainEnd;

    TableEntry* BSTScatterTableKernel_GetAt_5(TableEntry* buckets, uint32_t hash, const uint32_t& key);
};

TableEntry* LookupTable::BSTScatterTableKernel_GetAt_5(TableEntry* buckets, uint32_t hash, const uint32_t& key)
{
    TableEntry* result = 0;
    if (buckets)
    {
        TableEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return result;
}
}   // namespace f4m_140389d50

// @f4 0x140389da0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:301
namespace f4m_140389db0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140389db0

// @f4 0x140389e70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned i   bstscattertable.h:1133
namespace f4m_140389e80 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_2(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140389e80

// @f4 0x140389f00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1133
namespace f4m_140389f10 {
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation::EnableParentData, ...>, 8>::GetAtImpl  // src: PDB 1.10.155

struct ParentHandle {
  uint32_t iBits;
};

struct EnableParentData {
  ParentHandle hParent;
  bool bInverse;
};

struct ScatterEntry {
  uint32_t Key;              // 0x00
  EnableParentData Value;    // 0x04
  ScatterEntry* pNext;       // 0x10
};

struct ScatterTable {
  char gap0;                 // 0x00
  uint32_t uiSize;           // 0x04
  uint32_t uiFree;           // 0x08
  uint32_t uiLastFree;       // 0x0c
  ScatterEntry* pTerminator; // 0x10
  char gap18;                // 0x18
  ScatterEntry* pTable;      // 0x20
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_3(ScatterTable* table, const uint32_t* aKey, EnableParentData* aValue)
{
  uint32_t hash;
  BSCRC32_GenerateCRC(&hash, *aKey, 0);

  ScatterEntry* pTable = table->pTable;
  const ScatterEntry* found = nullptr;
  if (pTable != nullptr)
  {
    const ScatterEntry* entry = &pTable[hash & (table->uiSize - 1)];
    if (entry != nullptr && entry->pNext != nullptr)
    {
    checkEntry:
      if (entry->Key == *aKey)
        goto foundEntry;
      entry = entry->pNext;
      if (entry == nullptr)
        goto done;
      if (entry != table->pTerminator)
        goto checkEntry;
      goto done;
    foundEntry:
      found = entry;
    }
  }
done:
  const bool result = found != nullptr;
  if (result)
  {
    aValue->hParent.iBits = found->Value.hParent.iBits;
    aValue->bInverse = found->Value.bInverse;
  }
  return result;
}
}   // namespace f4m_140389f10

// @f4 0x140389fa0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1133
namespace f4m_140389fb0 {
extern void BSCRC32_GenerateCRC(uint32_t* out, uint32_t value, uint32_t seed);

struct LookupNode {
    uint32_t id;
    uint32_t value1;
    uint32_t value2;
    uint32_t pad0c;
    LookupNode* next;
};

struct LookupKey {
    uint32_t id;
};

struct LookupResult {
    uint32_t value1;
    uint32_t value2;
};

struct LookupTable {
    uint32_t unk00;
    uint32_t count;
    uint64_t unk08;
    LookupNode* end;
    uint64_t unk18;
    LookupNode* nodes;
};

bool BSTScatterTableBase_GetAtImpl(LookupTable* table, const LookupKey* key, LookupResult* result) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key->id, 0);

    LookupNode* found = nullptr;
    LookupNode* nodes = table->nodes;
    if (nodes != nullptr) {
        uint32_t index = (table->count - 1) & hash;
        LookupNode* node = &nodes[index];
        if (node != nullptr && node->next != nullptr) {
            for (;;) {
                if (node->id == key->id) {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr) {
                    break;
                }
                if (node != table->end) {
                    continue;
                }
                break;
            }
        }
    }

    bool bFound = (found != nullptr);
    if (bFound) {
        result->value1 = found->value1;
        result->value2 = found->value2;
    }
    return bFound;
}
}   // namespace f4m_140389fb0

// @f4 0x14038a040
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned in   bstscattertable.h:1133
namespace f4m_14038a050 {
struct HashEntry {
    int key;
    uint8_t value;
    uint8_t unk_05[3];
    HashEntry* next;
};

struct HashTable {
    uint8_t unk_00[4];
    uint32_t bucketCount;
    uint8_t unk_08[8];
    HashEntry* end;
    uint8_t unk_18[8];
    HashEntry* buckets;
};

void BSCRC32_GenerateCRC(uint32_t* hash, int key, int seed);

// BSTScatterTableBase_GetAtImpl_4: finds the entry for a key in the bucket table and copies its byte value out.
bool BSTScatterTableBase_GetAtImpl_4(HashTable* table, const int* keyRef, uint8_t* valueOut)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyRef, 0);
    HashEntry* match = 0;
    if (table->buckets) {
        HashEntry* node = table->buckets + ((table->bucketCount - 1) & hash);
        if (node && node->next) {
            int key = *keyRef;
            do {
                if (node->key == key) {
                    match = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool found = match != 0;
    if (found) {
        *valueOut = match->value;
    }
    return found;
}
}   // namespace f4m_14038a050

// @f4 0x14038a0d0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TES   bstscattertable.h:1133
namespace f4m_14038a0e0 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_5(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_14038a0e0

// @f4 0x14038a170
// ConcreteFormFactory<BGSLocation,107>::GetFormID   tesform.h:219
namespace f4m_14038a180 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSLocation factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSLocationFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x6b);
}
}   // namespace f4m_14038a180

// @f4 0x14038a180
// ConcreteFormFactory<BGSLocation,107>::GetFormName   tesform.h:215
namespace f4m_14038a190 {
class BGSLocationFactory
{
public:
    virtual ~BGSLocationFactory();
    virtual const char* ConcreteFormFactory_GetFormName() const;

private:
    const char* formName;
};

const char* BGSLocationFactory::ConcreteFormFactory_GetFormName() const
{
    return formName;
}
}   // namespace f4m_14038a190

// @f4 0x14038a190
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_14038a1a0 {
typedef uint8_t Entry[16];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count10ByteEntriesFrom0To0(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[0];
}
}   // namespace f4m_14038a1a0

// @f4 0x14038a1a0
// BSTArray<SpecialRefData,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_14038a1b0 {
typedef uint8_t Entry[24];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count18ByteEntriesFrom0To0(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[0];
}
}   // namespace f4m_14038a1b0

// @f4 0x14038a1d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:236
namespace f4m_14038a1e0 {
// BSTScatterTableEntry<uint, BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>*: the counts of a hash table.
struct UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* BSTScatterTableKernel_GetNewEntry(UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntryKernel::BSTScatterTableKernel_GetNewEntry(UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* entries)
{
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14038a1e0

// @f4 0x14038a230
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:236
namespace f4m_14038a240 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* BSTScatterTableKernel_GetNewEntry_5(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    const uint32_t freeCount = table->freeCount;
    if (freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace f4m_14038a240

// @f4 0x14038a290
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:236
namespace f4m_14038a2a0 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_2(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_2(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14038a2a0

// @f4 0x14038a2f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:236
namespace f4m_14038a300 {
struct HashEntry_14038a300
{
    uint64_t value;     // 00
    HashEntry_14038a300* next;    // 08
};

struct HashTable_14038a300
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_14038a300* BSTScatterTableKernel_GetNewEntry_3(HashTable_14038a300* table, HashEntry_14038a300* entries)
{
    HashEntry_14038a300* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_14038a300* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_14038a300

// @f4 0x14038a340
// ConcreteObjectFormFactory<BGSLocation,107,71,7>::GetObjectCategory   tesform.h:235
namespace f4m_14038a350 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSLocation factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSLocationFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_14038a350

// @f4 0x14038a350
// ConcreteObjectFormFactory<BGSLocation,107,71,7>::GetObjectName   tesform.h:233
namespace f4m_14038a360 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14038a360

// @f4 0x14038a360
// ConcreteObjectFormFactory<BGSLocation,107,71,7>::GetObjectType   tesform.h:234
namespace f4m_14038a370 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSLocation factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(71);
}
}   // namespace f4m_14038a370

// @f4 0x14038a370
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:171
namespace f4m_14038a380 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_14038a380

// @f4 0x14038a390
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:171
namespace f4m_14038a3a0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied_2(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_14038a3a0

// @f4 0x14038a3b0
// QueuedPromoteReferencesTask::GetPromotedRefsArray   bgsdynamicpersistencemanager.h:48
namespace f4m_14038a3c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint8_t unk58;
};

void* QueuedPromoteReferencesTask_GetPromotedRefsArray(UnkObject* self) {
    return &self->unk58;
}
}   // namespace f4m_14038a3c0

// @f4 0x14038a3c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:217
namespace f4m_14038a3d0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14038a3d0

// @f4 0x14038a3e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:215
namespace f4m_14038a3f0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14038a3f0

// @f4 0x14038a400
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:217
namespace f4m_14038a410 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_3(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14038a410

// @f4 0x14038a420
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:215
namespace f4m_14038a430 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_4(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14038a430

// @f4 0x14038a440
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:217
namespace f4m_14038a450 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_5(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14038a450

// @f4 0x14038a460
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:215
namespace f4m_14038a470 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_6(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14038a470

// @f4 0x14038a480
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:217
namespace f4m_14038a490 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_7(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_14038a490

// @f4 0x14038a4a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:215
namespace f4m_14038a4b0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_8(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_14038a4b0

// @f4 0x14038a4c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:213
namespace f4m_14038a4d0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14038a4d0

// @f4 0x14038a4d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:213
namespace f4m_14038a4e0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14038a4e0

// @f4 0x14038a4e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:213
namespace f4m_14038a4f0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_3(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14038a4f0

// @f4 0x14038a4f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:213
namespace f4m_14038a500 {
class DecrementAndMask {
public:
    uint32_t BSTScatterTableKernel_HashToIndex_4(uint32_t mask) const;

    uint32_t value;
    uint32_t count;
};

uint32_t DecrementAndMask::BSTScatterTableKernel_HashToIndex_4(uint32_t mask) const
{
    return (count - 1) & mask;
}
}   // namespace f4m_14038a500

// @f4 0x14038a500
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:701
namespace f4m_14038a510 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_14038a510

// @f4 0x14038a520
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:701
namespace f4m_14038a530 {
// BSTScatterTableKernel_InitializeTable_2: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_14038a530 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_14038a530 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_2(Entry_14038a530* a_entries);
};

void Table_14038a530::BSTScatterTableKernel_InitializeTable_2(Entry_14038a530* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_14038a530

// @f4 0x14038a540
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:701
namespace f4m_14038a550 {
// BSTScatterTableKernel_InitializeTable_3: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_14038a550 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_14038a550 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_3(Entry_14038a550* a_entries);
};

void Table_14038a550::BSTScatterTableKernel_InitializeTable_3(Entry_14038a550* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_14038a550

// @f4 0x14038a560
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:701
namespace f4m_14038a570 {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots_14038a570(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_14038a570

// @f4 0x14038a580
// BSTArray<BSTEventSink<LocationCleared::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14038a590 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_14038a590

// @f4 0x14038a5b0
// BSTArray<BSTEventSink<LocationLinked::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14038a5c0 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLocationLinked_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkLocationLinked_Event*));
}
}   // namespace f4m_14038a5c0

// @f4 0x14038a5e0
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14038a5f0 {
struct BSTTupleUintUint;  // BSTTuple<uint,uint>

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUintUintArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTTuple<uint,uint>) */);
}
}   // namespace f4m_14038a5f0

// @f4 0x14038a610
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14038a620 {
struct BSTTupleBGSLocationRefTypeUint;  // BSTTuple<BGSLocationRefType*,uint>

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBGSLocationRefTypeUintArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<BGSLocationRefType*,uint>) */);
}
}   // namespace f4m_14038a620

// @f4 0x14038a640
// BSTArray<SpecialRefData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14038a650 {
struct SpecialRefData;  // SpecialRefData

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void SpecialRefDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(SpecialRefData) */);
}
}   // namespace f4m_14038a650

// @f4 0x14038a670
// BSTArray<UniqueNPCData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14038a680 {
struct UniqueNPCData;  // UniqueNPCData

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void UniqueNPCDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(UniqueNPCData) */);
}
}   // namespace f4m_14038a680

// @f4 0x14038a6a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:148
namespace f4m_14038a6b0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_14038a6b0

// @f4 0x14038a6b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:148
namespace f4m_14038a6c0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_14038a6c0

// @f4 0x14038a6c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:148
namespace f4m_14038a6d0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14038a6d0

// @f4 0x14038a6d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:148
namespace f4m_14038a6e0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_14038a6e0

// @f4 0x14038a6e0
// BSTEventSource<LocationCleared::Event>::Notify   bstevent.h:207
namespace f4m_14038a6f0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14038a6f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14038a6f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent14038a6f0;
class Unknown14038a6f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14038a6f0 {
public:
    virtual ~UnknownSink14038a6f0();
    virtual int ProcessEvent(const UnknownEvent14038a6f0* event, Unknown14038a6f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14038a6f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14038a6f0*> sinks;
    BSTArray<UnknownSink14038a6f0*> pendingRegisters;
    BSTArray<UnknownSink14038a6f0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent14038a6f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14038a6f0::BSTEventSource_Notify(const UnknownEvent14038a6f0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_14038a6f0

// @f4 0x14038a9e0
// BSTEventSource<LocationLinked::Event>::Notify   bstevent.h:207
namespace f4m_14038a9f0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14038a9f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14038a9f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent14038a9f0;
class Unknown14038a9f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14038a9f0 {
public:
    virtual ~UnknownSink14038a9f0();
    virtual int ProcessEvent(const UnknownEvent14038a9f0* event, Unknown14038a9f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14038a9f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14038a9f0*> sinks;
    BSTArray<UnknownSink14038a9f0*> pendingRegisters;
    BSTArray<UnknownSink14038a9f0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent14038a9f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14038a9f0::BSTEventSource_Notify_2(const UnknownEvent14038a9f0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_14038a9f0

// @f4 0x14038ad60
// BSTSingletonImplicit<BGSStoryEventManager>::QInstance   bstsingleton.h:412
namespace f4m_14038ad70 {
struct LS { volatile long v; };
extern LS DAT_1459d661c;
extern "C" {
    extern int DAT_1459d6688;
    extern char DAT_1459d6620;
    extern char QInstance_10_destroy_instance;
    void BGSStoryEventManager_ctor(void*);
    void atexit_f(void*);
    __declspec(dllimport) void __stdcall Sleep(uint32_t);
}

class Factory {
public:
    void* BSTSingletonImplicit_QInstance();
};

void* Factory::BSTSingletonImplicit_QInstance()
{
    long state = DAT_1459d661c.v;
    if (state != 2) {
        long old = _InterlockedCompareExchange(&DAT_1459d661c.v, 1, 0);
        state = old;
        if (old == 1) {
            for (uint32_t i = 0; ; ) {
                if (i < 10000) { ++i; Sleep(0); }
                else Sleep(1);
                state = DAT_1459d661c.v;
                if (state != 1) break;
            }
        }
    }
    int flags = DAT_1459d6688;
    void* obj = &DAT_1459d6620;
    if (!(flags & 1)) {
        flags |= 1;
        DAT_1459d6688 = flags;
        BGSStoryEventManager_ctor(obj);
        atexit_f(&QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_1459d661c.v = 2;
    }
    return obj;
}
}   // namespace f4m_14038ad70

// @f4 0x14038afc0
// BSTEventSource<LocationCleared::Event>::RegisterSink   bstevent.h:131
namespace f4m_14038afd0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_14038afd0

// @f4 0x14038b170
// BSTEventSource<LocationLinked::Event>::RegisterSink   bstevent.h:131
namespace f4m_14038b180 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_14038b180

// @f4 0x14038b320
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned i   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14038b330 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_5(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_3(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_5(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14038b330
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14038b430
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14038b440 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_6(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_4(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_6(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14038b440
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14038b540
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14038b550 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_7(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_5(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_7(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14038b550
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14038b650
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TES   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14038b660 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_8(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_8(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14038b660
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14038b780
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14038b790 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14038b790

// @f4 0x14038b7e0
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14038b7f0 {
void BSTArray_Remove_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14038b7f0

// @f4 0x14038b840
// BSTArray<SpecialRefData,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14038b850 {
void BSTArray_Remove_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 24);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14038b850

// @f4 0x14038b8a0
// BSTArray<UniqueNPCData,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14038b8b0 {
void BSTArray_Remove_4(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 24);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14038b8b0

// @f4 0x14038b900
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTA   bsthashmap.h:238
namespace f4m_14038b910 {
struct UnkMap_14038b910
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14038b910
{
    uint64_t unk00;
    UnkMap_14038b910 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_14038b910* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_14038b910* a_this, const uint32_t* a_key)
{
    UnkMap_14038b910* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14038b910

// @f4 0x14038b950
// BSTHashMapBase<BSTHashMapTraits<unsigned int,SpecialRefMetaData,BSTDefaultScatterTable<unsigned int,SpecialRefMetaData> > >::Remove   bsthashmap.h:238
namespace f4m_14038b960 {
struct UnkMap_14038b960
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14038b960
{
    uint64_t unk00;
    UnkMap_14038b960 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(UnkMap_14038b960* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_2(UnkOwner_14038b960* a_this, const uint32_t* a_key)
{
    UnkMap_14038b960* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_3(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14038b960

// @f4 0x14038b9a0
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned i   bsthashmap.h:238
namespace f4m_14038b9b0 {
struct UnkMap_14038b9b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14038b9b0
{
    uint64_t unk00;
    UnkMap_14038b9b0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_14038b9b0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_3(UnkOwner_14038b9b0* a_this, const uint32_t* a_key)
{
    UnkMap_14038b9b0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14038b9b0

// @f4 0x14038b9f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:691
namespace f4m_14038ba00 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_14038ba00

// @f4 0x14038ba10
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:691
namespace f4m_14038ba20 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_3(self, a, b, c, scratch);
}
}   // namespace f4m_14038ba20

// @f4 0x14038ba30
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:691
namespace f4m_14038ba40 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_3(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_14038ba40

// @f4 0x14038ba50
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_14038ba60 {
class BGSLocationRefType;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14038ba60
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTTuple<BGSLocationRefType*, uint32_t> > BSTArray<BSTTuple<BGSLocationRefType*, uint32_t>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<BGSLocationRefType*, uint32_t> >);
}   // namespace f4m_14038ba60

// @f4 0x14038baf0
// BSTArray<SpecialRefData,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_14038bb00 {
struct ColorValue {
    uint32_t a; // +0x0
    uint32_t b; // +0x4
    uint32_t c; // +0x8
    uint32_t d; // +0xc
    uint32_t e; // +0x10
    uint32_t f; // +0x14
};

struct VoltIter {
    __int64 volatile ptr; // +0x0
};

struct Iter {
    ColorValue* ptr; // +0x0
    Iter(ColorValue* p) : ptr(p) {}
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Iter BSTArray_RemoveAt(const VoltIter& it);
};

Iter NodeArray::BSTArray_RemoveAt(const VoltIter& it)
{
    uint32_t index = (uint32_t)(((__int64)it.ptr - (__int64)data) / (__int64)sizeof(ColorValue));
    if (size == 1) {
        if (data) size = 0;
    } else {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(ColorValue));
        --size;
    }
    return Iter(size == 0 ? 0 : (ColorValue*)data + index);
}
}   // namespace f4m_14038bb00

// @f4 0x14038bbb0
// BSTArray<BSTEventSink<LocationCleared::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14038bbc0 {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkLocationCleared_EventPtrArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkLocationCleared_Event*));
    size -= count;
}
}   // namespace f4m_14038bbc0

// @f4 0x14038bc10
// BSTArray<BSTEventSink<LocationLinked::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14038bc20 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkLocationLinked_EventPtrArray::BSTArray_RemoveFast_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkLocationLinked_Event*));
    size -= count;
}
}   // namespace f4m_14038bc20

// @f4 0x14038bc70
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_14038bc80 {
class BGSLocationRefType;
template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<BGSLocationRefType*, unsigned> LocationEntry;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<LocationEntry, BSTArrayHeapAllocator> LocationEntryArray;
typedef BSTArrayIterator<LocationEntry> LocationEntryIterator;

template<>
// src: PC_PDB_2019 0x14038bc80
LocationEntryIterator LocationEntryArray::RemoveFast(LocationEntryIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(LocationEntry));
    --size;
    return LocationEntryIterator(*this, index);
}
}   // namespace f4m_14038bc80

// @f4 0x14038bd00
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14038bd10 {
struct BSTTupleBGSLocationRefTypeUint;  // BSTTuple<BGSLocationRefType*,uint>

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_3(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTTupleBGSLocationRefTypeUintArray::BSTArray_RemoveFast_3(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 16  /* sizeof(BSTTuple<BGSLocationRefType*,uint>) */);
    size -= count;
}
}   // namespace f4m_14038bd10

// @f4 0x14038bd60
// BSTArray<SpecialRefData,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_14038bd70 {
// A 0x18-byte element.
struct Item_14038bd70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// An iterator over the array: a pointer to the current item, NULL at the end.
struct Iterator_14038bd70
{
    Iterator_14038bd70(Item_14038bd70* item) : item(item) {}

    Item_14038bd70* item;
};

struct Array_14038bd70 : BSTArrayHeapAllocator, BSTArrayBase
{
    Iterator_14038bd70 BSTArray_RemoveFast_4(const Iterator_14038bd70& position);
};

// Removes the item by moving the last item into its place; returns an iterator to that place, or the end when the array is now empty.
Iterator_14038bd70 Array_14038bd70::BSTArray_RemoveFast_4(const Iterator_14038bd70& position)
{
    Item_14038bd70* items = static_cast<Item_14038bd70*>(data);
    uint32_t index = static_cast<uint32_t>(position.item - items);
    uint32_t after = size - index - 1;
    uint32_t count = after < 1 ? after : 1;
    MoveItems(items, index, size - count, count, sizeof(Item_14038bd70));
    if (--size == 0)
    {
        return Iterator_14038bd70(NULL);
    }
    return Iterator_14038bd70(static_cast<Item_14038bd70*>(data) + index);
}
}   // namespace f4m_14038bd70

// @f4 0x14038be10
// BSTArray<SpecialRefData,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14038be20 {
struct SpecialRefData;  // SpecialRefData

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_5(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void SpecialRefDataArray::BSTArray_RemoveFast_5(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 24  /* sizeof(SpecialRefData) */);
    size -= count;
}
}   // namespace f4m_14038be20

// @f4 0x14038be70
// BSTArray<UniqueNPCData,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14038be80 {
struct UniqueNPCData;  // UniqueNPCData

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_6(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void UniqueNPCDataArray::BSTArray_RemoveFast_6(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 24  /* sizeof(UniqueNPCData) */);
    size -= count;
}
}   // namespace f4m_14038be80

// @f4 0x14038bed0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned i   bstscattertable.h:1159
namespace f4m_14038bee0 {
struct UnkMap_14038bee0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_14038bee0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_14038bee0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, key, &found);
}
}   // namespace f4m_14038bee0

// @f4 0x14038bf20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1159
namespace f4m_14038bf30 {
struct ScatterEntry;
struct ScatterTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ScatterEntry* endOfChain;
    void* allocator;
    ScatterEntry* entries;

    bool BSTScatterTableBase_RemoveImpl_2(const uint32_t& formId);
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t formId, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(ScatterTable* table, ScatterEntry* entries,
                   uint32_t hash, const uint32_t& formId, bool* removed);

bool ScatterTable::BSTScatterTableBase_RemoveImpl_2(const uint32_t& formId)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, formId, 0);
    bool removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(this, entries, hash, formId, &removed);
}
}   // namespace f4m_14038bf30

// @f4 0x14038bf70
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TES   bstscattertable.h:1159
namespace f4m_14038bf80 {
struct UnkMap_14038bf80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_14038bf80* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_3(UnkMap_14038bf80* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_14038bf80

// @f4 0x14038bfc0
// QueuedPromoteLocationReferencesTask::Run   bgslocation.cpp:1033
namespace f4m_14038bfd0 {
struct Object;
struct Local8;
struct Type2_78;

struct Member40_Object
{
	char data[0x38];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	Type2_78* p78;
};

struct Local8
{
	Object* p0;
};

struct Memberb8_Type2_78
{
	char data[0x8];
};

struct Type2_78
{
	char pad00[0xb8];
	Memberb8_Type2_78 kb8;
};

extern __declspec(thread) unsigned int etMemContextS;
void BGSLocation_LoadPersistentRefChunk(Type2_78*, void*);
void QueuedPromoteReferencesTask_Run(Object*);
void BSTArray_ForEach_4(void*, void*);

void QueuedPromoteLocationReferencesTask_Run(Object* apThis)
{
	Local8 kLocal8;
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x64;
	BGSLocation_LoadPersistentRefChunk(apThis->p78, &apThis->k40);
	QueuedPromoteReferencesTask_Run(apThis);
	kLocal8.p0 = apThis;
	BSTArray_ForEach_4(&apThis->p78->kb8, &kLocal8);
	etMemContextS = v0;
}
}   // namespace f4m_14038bfd0

// @f4 0x14038c050
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14038c060 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14038c060

// @f4 0x14038c090
// BSTArray<SpecialRefData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14038c0a0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_14038c0a0

// @f4 0x14038c0d0
// BSTArray<UniqueNPCData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14038c0e0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_3(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_3(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_14038c0e0

// @f4 0x14038c110
// BSTArray<UnloadedRefData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14038c120 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_4(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_4(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_14038c120

// @f4 0x14038c190
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:370
namespace f4m_14038c1a0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14038c1a0

// @f4 0x14038c2e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:370
namespace f4m_14038c2f0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_5(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14038c2f0

// @f4 0x14038c430
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:370
namespace f4m_14038c440 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_7(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14038c440

// @f4 0x14038c580
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:370
namespace f4m_14038c590 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_8(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_14038c590

// @f4 0x14038c710
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1120
namespace f4m_14038c720 {
// src: PC_PDB_2019 0x14038c720

extern "C" void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);
extern "C" int BSTScatterTableKernel_SetAtIfNotPresent(void* self, void* table, uint32_t crc, const uint32_t& key, const uint32_t& value, void* functor);
extern "C" void BSTScatterTableBase_Rehash_2(void* self);

struct NoOpFunctor { };
struct Table { uint8_t pad[0x20]; void* entries; };

bool SetAtIfNotPresent(Table* self, const uint32_t& key, const uint32_t& value)
{
    uint32_t crcRaw;
    BSCRC32_GenerateCRC(crcRaw, key, 0);
    uint32_t crc = crcRaw;
    NoOpFunctor functor;
    int result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->entries, crc, key, value, &functor);
    while (result == 0) {
        BSTScatterTableBase_Rehash_2(self);
        result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->entries, crc, key, value, &functor);
    }
    return result == 1;
}
}   // namespace f4m_14038c720

// @f4 0x14038c7b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned i   bstscattertable.h:1077
namespace f4m_14038c7c0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14038c7c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_14038c7c0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_14038c7c0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_5(HashMap_14038c7c0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_14038c7c0

// @f4 0x14038c840
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1077
namespace f4m_14038c850 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14038c850
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_14038c850* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_4(HashMap_14038c850* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_6(HashMap_14038c850* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_4(map);
    }
}
}   // namespace f4m_14038c850

// @f4 0x14038c8d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1077
namespace f4m_14038c8e0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14038c8e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_14038c8e0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_5(HashMap_14038c8e0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_7(HashMap_14038c8e0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_5(map);
    }
}
}   // namespace f4m_14038c8e0

// @f4 0x14038c960
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TES   bstscattertable.h:1077
namespace f4m_14038c970 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14038c970
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14038c970* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_14038c970* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_8(HashMap_14038c970* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_14038c970

// @f4 0x14038ca10
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14038ca20 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_14038ca20 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize(PointerArray_14038ca20* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_14038ca20

// @f4 0x14038caa0
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14038cab0 {
struct BSTTupleBGSLocationRefTypeUint;  // BSTTuple<BGSLocationRefType*,uint>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSLocationRefTypeUintArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 16  /* sizeof(BSTTuple<BGSLocationRefType*,uint>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSLocationRefType*,uint>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14038cab0

// @f4 0x14038cb30
// BSTArray<BGSLocation::KEYWORD_DATA,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14038cb40 {
class BGSKeyword;

class BGSLocation {
public:
	// One keyword attached to a location and its value: 16 bytes, a keyword pointer then a float
	// (layout inferred from the element size and the default constructor this function inlines;
	// field names and the float type are not PDB facts).
	struct KEYWORD_DATA {
		KEYWORD_DATA() : pKeyword(NULL), fData(0.0f) {}

		BGSKeyword* pKeyword;
		float fData;
	};
};

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x14038cb40
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	// Default-constructs aiCount elements in place, starting at aiStartIndex.
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* pItem = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++pItem) {
			new (pItem) T();
		}
	}

	// Runs the destructor of aiCount elements, starting at aiStartIndex.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* pItem = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++pItem) {
			pItem->~T();
		}
	}
};

typedef BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator> KeywordDataArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x14038cb40
template <>
bool KeywordDataArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		if (data) {
			DestructItems(0, size);
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BGSLocation::KEYWORD_DATA));
		} else {
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BGSLocation::KEYWORD_DATA));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		DestructItems(aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace f4m_14038cb40

// @f4 0x14038cc20
// BSTArray<UnloadedRefData,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14038cc30 {
struct UnloadedRefData;  // UnloadedRefData
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<UnloadedRefData, BSTArrayHeapAllocator>
struct UnloadedRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool UnloadedRefDataArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 12  /* sizeof(UnloadedRefData) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 12  /* sizeof(UnloadedRefData) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14038cc30

// @f4 0x14038cd80
// BSTEventSource<LocationCleared::Event>::UnregisterSink   bstevent.h:166
namespace f4m_14038cd90 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_14038cd90

// @f4 0x14038cf20
// BSTEventSource<LocationLinked::Event>::UnregisterSink   bstevent.h:166
namespace f4m_14038cf30 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_2(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_2(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_14038cf30

// @f4 0x1429cad50
// `dynamic initializer for 'BGSLocation::EnableParentMap''   bgslocation.cpp:62
namespace f4m_1429cad60 {
void destroy_EnableParentMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_EnableParentMap()
{
    atexit_f(destroy_EnableParentMap);
}
}   // namespace f4m_1429cad60

// @f4 0x1429cad60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429cad70 {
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
}   // namespace f4m_1429cad70

// @f4 0x1429cad90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429cada0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429cada0

// @f4 0x1429cada0
// `dynamic initializer for 'BGSLocation::InitDisableMap''   bgslocation.cpp:65
namespace f4m_1429cadb0 {
void destroy_InitDisableMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_InitDisableMap()
{
    atexit_f(destroy_InitDisableMap);
}
}   // namespace f4m_1429cadb0

// @f4 0x1429cadb0
// `dynamic initializer for 'BGSLocation::LocLinkMap''   bgslocation.cpp:67
namespace f4m_1429cadc0 {
void destroy_LocLinkMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LocLinkMap()
{
    atexit_f(destroy_LocLinkMap);
}
}   // namespace f4m_1429cadc0

// @f4 0x1429cadc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429cadd0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429cadd0

// @f4 0x1429cadd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429cade0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429cade0

// @f4 0x1429cade0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429cadf0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429cadf0

// @f4 0x1429cadf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429cae00 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429cae00

// @f4 0x1429cae00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429cae10 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429cae10

// @f4 0x1429cae10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429cae20 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429cae20

// @f4 0x1429cae20
// `dynamic initializer for 'BGSLocation::MetaDataMap''   bgslocation.cpp:66
namespace f4m_1429cae30 {
void destroy_MetaDataMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MetaDataMap()
{
    atexit_f(destroy_MetaDataMap);
}
}   // namespace f4m_1429cae30

// @f4 0x1429cae30
// `dynamic initializer for 'BGSLocation::PluginLocData''   bgslocation.cpp:68
namespace f4m_1429cae40 {
void destroy_PluginLocData();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_PluginLocData()
{
    atexit_f(destroy_PluginLocData);
}
}   // namespace f4m_1429cae40

// @f4 0x1429cae40
// `anonymous namespace'::`dynamic initializer for 'BossLocRefTypeList''   bgslocation.cpp:79
namespace f4m_1429cae50 {
extern unsigned char DAT_1459d6500[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_BossLocRefTypeList();

void init_BossLocRefTypeList()
{
    BGSDefaultObject_ctor(DAT_1459d6500, "BossLocRefTypeList_DO", 0x5e, "LocRefTypes that indicate actor is a boss.");
    atexit_f(destroy_BossLocRefTypeList);
}
}   // namespace f4m_1429cae50

// @f4 0x1429cae80
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429cae90 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429cae90

// @f4 0x1429caea0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429caeb0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429caeb0

// @f4 0x1429caec0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429caed0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429caed0

// @f4 0x1429caed0
// `anonymous namespace'::`dynamic initializer for 'MetaMapLock''   bgslocation.cpp:81
namespace f4m_1429caee0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_1459d6538[];
void BSReadWriteLock_ctor(void*);

void init_MetaMapLock()
{
    BSReadWriteLock_ctor(DAT_1459d6538);
}
}   // namespace f4m_1429caee0

// @f4 0x1429caee0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429caef0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429caef0

// @f4 0x1429caf00
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429caf10 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429caf10

// @f4 0x1429caf20
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429caf30 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429caf30

// @f4 0x1429caf40
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429caf50 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429caf50

// @f4 0x1429caf60
// `anonymous namespace'::`dynamic initializer for 'sLocationFactory''   bgslocation.cpp:77
namespace f4m_1429caf70 {
class TESForm_FUN_140151e30;
class BGSLocation;

void IFormFactory_RegisterFormFactory(uint8_t formType, void* factory) throw();
void destroy_sLocationFactory();
int atexit_f(void (*function)());

class __declspec(novtable) FormFactoryBase_FUN_140151bd0
{
public:
    virtual TESForm_FUN_140151e30* Create() = 0;
    FormFactoryBase_FUN_140151bd0(uint8_t formType) throw()
    {
        IFormFactory_RegisterFormFactory(formType, this);
    }
};

template <class T, int TypeID, int ClassID, int Flags>
class ConcreteObjectFormFactory : public FormFactoryBase_FUN_140151bd0
{
public:
    ConcreteObjectFormFactory() throw() : FormFactoryBase_FUN_140151bd0(TypeID) {}
    virtual TESForm_FUN_140151e30* Create();
};

extern ConcreteObjectFormFactory<BGSLocation, 107, 71, 7> sLocationFactory_f;

void init_sLocationFactory()
{
    new (&sLocationFactory_f) ConcreteObjectFormFactory<BGSLocation, 107, 71, 7>();
    atexit_f(destroy_sLocationFactory);
}
}   // namespace f4m_1429caf70

// @f4 0x1429caf90
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429cafa0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1459d6554;
extern "C" float DAT_1459d6558;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1459d6554 = v;
    DAT_1459d6558 = v;
}
}   // namespace f4m_1429cafa0

// @f4 0x1429cafc0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429cafd0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1459d6544;
extern "C" float DAT_1459d6548;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1459d6544 = v;
    DAT_1459d6548 = v;
}
}   // namespace f4m_1429cafd0

// @f4 0x142b68230
// `dynamic atexit destructor for 'BGSLocation::EnableParentMap''
namespace f4m_142b68240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e8cb8;
void BSTScatterTableBase_dtor_2(void *object);

void destroy_EnableParentMap() { BSTScatterTableBase_dtor_2(&DAT_1436e8cb8); }
}   // namespace f4m_142b68240

// @f4 0x142b68240
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b68250 {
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
void DestroyNiPtrArray_142b68250() {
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
}   // namespace f4m_142b68250

// @f4 0x142b682a0
// `dynamic atexit destructor for 'BGSLocation::InitDisableMap''
namespace f4m_142b682b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e8d18;
void BSTScatterTableBase_dtor_6(void *object);

void destroy_InitDisableMap() { BSTScatterTableBase_dtor_6(&DAT_1436e8d18); }
}   // namespace f4m_142b682b0

// @f4 0x142b682b0
// `dynamic atexit destructor for 'BGSLocation::LocLinkMap''
namespace f4m_142b682c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e8ce8;
void BSTScatterTableBase_dtor(void *object);

void destroy_LocLinkMap() { BSTScatterTableBase_dtor(&DAT_1436e8ce8); }
}   // namespace f4m_142b682c0

// @f4 0x142b682c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b682d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b682d0

// @f4 0x142b682d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b682e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b682e0

// @f4 0x142b682e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b682f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b682f0

// @f4 0x142b682f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b68300 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b68300

// @f4 0x142b68300
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b68310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b68310

// @f4 0x142b68310
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b68320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b68320

// @f4 0x142b68320
// `dynamic atexit destructor for 'BGSLocation::MetaDataMap''
namespace f4m_142b68330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e8d48;
void BSTScatterTableBase_dtor_3(void *object);

void destroy_MetaDataMap() { BSTScatterTableBase_dtor_3(&DAT_1436e8d48); }
}   // namespace f4m_142b68330

// @f4 0x142b68330
// `dynamic atexit destructor for 'BGSLocation::PluginLocData''
namespace f4m_142b68340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e8c88;
void BSTScatterTableBase_dtor_4(void *object);

void destroy_PluginLocData() { BSTScatterTableBase_dtor_4(&DAT_1436e8c88); }
}   // namespace f4m_142b68340

// @f4 0x142b68340
// `anonymous namespace'::`dynamic atexit destructor for 'BossLocRefTypeList''
namespace f4m_142b68350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6500;
void BGSDefaultObject_dtor(void *object);

void destroy_BossLocRefTypeList() { BGSDefaultObject_dtor(&DAT_1459d6500); }
}   // namespace f4m_142b68350

// @f4 0x142b68350
// `LocationCleared::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142b68360 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1459d6598;
extern ElementArray DAT_1459d6580;
extern ElementArray DAT_1459d6568;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_1459d6598);
    DestroyArray(&DAT_1459d6580);
    DestroyArray(&DAT_1459d6568);
}
}   // namespace f4m_142b68360

// @f4 0x142b68440
// `LocationLinked::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142b68450 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_2(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1459d65f8;
extern ElementArray DAT_1459d65e0;
extern ElementArray DAT_1459d65c8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_2(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource_2() {
    DestroyArray(&DAT_1459d65f8);
    DestroyArray(&DAT_1459d65e0);
    DestroyArray(&DAT_1459d65c8);
}
}   // namespace f4m_142b68450

// @f4 0x142b68530
// `BSTSingletonImplicit<BGSStoryEventManager>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142b68540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6620;
void BGSStoryEventManager_dtor(void *object);

void QInstance_10_destroy_instance_2() { BGSStoryEventManager_dtor(&DAT_1459d6620); }
}   // namespace f4m_142b68540
