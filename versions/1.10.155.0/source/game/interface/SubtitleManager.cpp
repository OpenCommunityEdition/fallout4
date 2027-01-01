#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <stdint.h>

// @f4 0x1412b2ec0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412b2ed0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b2ed0

// @f4 0x1412b2f10
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412b2f20 {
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
}   // namespace f4m_1412b2f20

// @f4 0x1412b33d0
// SubtitleManager::UpdateSubtitles   subtitlemanager.cpp:229
namespace f4m_1412b33e0 {
// The growable array of entries kept by the registry.  src: reasoned name
struct EntryArray {
    void* data;         // +0x00
    char pad08[8];
    uint32_t count;     // +0x10
    char pad14[4];
};

// The registry guarded by the global lock.  src: reasoned name
struct Registry {
    char pad00[8];
    EntryArray array;   // +0x08
    uint32_t id;        // +0x20
    char pad24[4];
    void* field28;      // +0x28
};

// A stored copy of the registry id token.  src: reasoned name
struct IdSnapshot {
    uint32_t value;
};

extern "C" char nsSubtitleMgr_SubtitleLock[];
extern "C" uint32_t BSUntypedPointerHandle_hNull;

extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void SubtitleManager_ApplyDistanceCheck(Registry* self);
extern "C" void QuickSort_f(EntryArray* array, Registry* self);
extern "C" bool SubtitleManager_DisplayNextSubtitle(Registry* self);
extern "C" void BSTValueEventSource_ClearValueIfHasValue(void* field);

// Drops stale entries from the registry, then refreshes its current id.
// src: reasoned name
void SubtitleManager_UpdateSubtitles(Registry* self)
{
    BSReadWriteLock_LockForWrite(nsSubtitleMgr_SubtitleLock);

    if (self->array.count != 0) {
        IdSnapshot saved;
        saved.value = self->id;

        SubtitleManager_ApplyDistanceCheck(self);
        QuickSort_f(&self->array, self);

        if (!SubtitleManager_DisplayNextSubtitle(self)) {
            uint32_t current = BSUntypedPointerHandle_hNull;
            if (saved.value != current || self->id != current)
                BSTValueEventSource_ClearValueIfHasValue(&self->field28);
        }
    }

    BSReadWriteLock_UnlockWrite(nsSubtitleMgr_SubtitleLock);
}
}   // namespace f4m_1412b33e0

// @f4 0x1412b3450
// SubtitleManager::GetGeneralSubtitlesEnabled   subtitlemanager.cpp:313
namespace f4m_1412b3460 {
extern uint8_t DAT_143809e28;

uint32_t SubtitleManager_GetGeneralSubtitlesEnabled()
{
    return DAT_143809e28;
}
}   // namespace f4m_1412b3460

// @f4 0x1412b3460
// SubtitleManager::GetDialogueSubtitlesEnabled   subtitlemanager.cpp:314
namespace f4m_1412b3470 {
extern uint8_t DAT_143809e40;

uint32_t SubtitleManager_GetDialogueSubtitlesEnabled()
{
    return DAT_143809e40;
}
}   // namespace f4m_1412b3470

// @f4 0x1412b3470
// SubtitleManager::SetGeneralSubtitlesEnabled   subtitlemanager.cpp:315
namespace f4m_1412b3480 {
extern char bGeneralSubtitles_G;
extern uint8_t DAT_143809e28;
void SettingHandlerMap_SettingUpdated(void *object);

void SubtitleManager_SetGeneralSubtitlesEnabled(void *, uint8_t value) {
  void *global = &bGeneralSubtitles_G;
  DAT_143809e28 = value;
  SettingHandlerMap_SettingUpdated(global);
}
}   // namespace f4m_1412b3480

// @f4 0x1412b3490
// SubtitleManager::SetDialogueSubtitlesEnabled   subtitlemanager.cpp:316
namespace f4m_1412b34a0 {
void SettingHandlerMap_SettingUpdated(char*);
extern char bDialogueSubtitles_G[];
extern uint8_t DAT_143809e40;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void SubtitleManager_SetDialogueSubtitlesEnabled(void* p0, uint8_t p1)
{
    DAT_143809e40 = p1;
    SettingHandlerMap_SettingUpdated(bDialogueSubtitles_G);
}
}   // namespace f4m_1412b34a0

// @f4 0x1412b38f0
// <lambda_e9c973e33097f22f7dbacc3750e11c1d>::operator()   aiprocess.h:1380
namespace f4m_1412b3900 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_e9c973e3_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1412b3900

// @f4 0x1412b3920
// <lambda_108e8e09db9fc5b303964ffedd2f11cb>::operator()   aiprocess.h:1395
namespace f4m_1412b3930 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_108e8e09_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1412b3930

// @f4 0x1412b3940
// <lambda_bbd91febf94f305ea3d14af926a931de>::operator()   bgsbasealias.h:166
namespace f4m_1412b3950 {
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
int lambda_bbd91feb_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1412b3950

// @f4 0x1412b3970
// <lambda_bbd91febf94f305ea3d14af926a931de>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1412b3980 {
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
int lambda_bbd91feb(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1412b3980

// @f4 0x1412b39c0
// <lambda_28f1639018a5d2e442513a87856fbc6f>::operator()   subtitlemanager.cpp:62
namespace f4m_1412b39d0 {
extern "C" {
void* TESQuest_GetAliasedRef(void* object, void* result, unsigned int arg);
}

// The leading value of the record produced by the lookup.
struct LookupResult {
    int code;
};

// Holds the object the lookup runs against.
struct LookupHolder {
    void* object;
};

// Caches the last comparison alongside the inputs that produced it.
struct LookupContext {
    bool* matched;
    LookupHolder* holder;
    int* expected;
};

bool lambda_28f16390_op_call(LookupContext* self, unsigned int arg)
{
    LookupResult result;
    int* expected = self->expected;
    int* found = (int*)TESQuest_GetAliasedRef(self->holder->object, &result, arg);
    *self->matched = (*found == *expected);
    return *self->matched == false;
}
}   // namespace f4m_1412b39d0

// @f4 0x1412b3a70
// <lambda_a9ed18cf0a38beb83829b5515ada7324>::operator()   subtitlemanager.cpp:190
namespace f4m_1412b3a80 {
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, NiPointer<TESObjectREFR>& ref) throw();  // look up a reference by its handle

// Visits stored reference handles: a handle counts as found when it is the wanted one,
// or when it no longer resolves to a live reference.  src: reasoned name
struct StaleOrMatchingHandleFunctor
{
    const uint32_t* wanted;

    uint32_t operator()(const uint32_t& handle, bool& found) const;
};

uint32_t StaleOrMatchingHandleFunctor::operator()(const uint32_t& handle, bool& found) const
{
    found = handle == *wanted;
    if (!found)
    {
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface_GetSmartPointer(handle, ref);
        found = ref == 0;
    }
    return 1;
}
}   // namespace f4m_1412b3a80

// @f4 0x1412b3af0
// <lambda_11fe2e829cc71444914936620adb71b9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412b3b00 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_11fe2e82_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b3b00

// @f4 0x1412b3b70
// <lambda_a765fed28dd46a68cced7cdf3b154925>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412b3b80 {
struct BSResource_Entry;

struct BSResource_RHandleType
{
    uint32_t pEntry; // src: PDB 1.10.155
};

extern void *DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void *streamer, BSResource_Entry *entry, uint32_t pEntry);

bool lambda_a765fed2_op_call(BSResource_RHandleType *aHandle, BSResource_Entry **a2)
{
    BSResource_Entry *v2 = *a2;
    if (v2 != nullptr) {
        BSResource_Streamer_RescheduleEntry_3((char *)DAT_1438ccfd8 + 0x200, v2, aHandle->pEntry);
    }
    return false;
}
}   // namespace f4m_1412b3b80

// @f4 0x1412b3c00
// <lambda_f6db2dd7e39130aa1066bf69058c84b5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412b3c10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f6db2dd7_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412b3c10

// @f4 0x1412b3c50
// <lambda_f6db2dd7e39130aa1066bf69058c84b5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412b3c60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f6db2dd7(ManagedObject* const& object)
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
}   // namespace f4m_1412b3c60

// @f4 0x1412b3cd0
// <lambda_8d40e1aa5bdc81d997cd979b134161ee>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412b3ce0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8d40e1aa_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412b3ce0

// @f4 0x1412b3cf0
// <lambda_8d40e1aa5bdc81d997cd979b134161ee>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412b3d00 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_8d40e1aa(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412b3d00

// @f4 0x1412b3d60
// <lambda_f03a75bb5c5fda16c0ab1205c11f04a0>::operator()   aiprocess.h:1441
namespace f4m_1412b3d70 {
struct EntryFilter1412b3d70 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_f03a75bb_op_call(const EntryFilter1412b3d70* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1412b3d70

// @f4 0x1412b3da0
// <lambda_2ce740c6b523de25b43a640f7e0cea32>::operator()   aiprocess.h:1453
namespace f4m_1412b3db0 {
void BSTArray_Add_2(void* apArg1);

int lambda_2ce740c6_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1412b3db0

// @f4 0x1412b3de0
// <lambda_4b61fa80f9131ba1f6247074ec931b03>::operator()   aiprocess.h:1441
namespace f4m_1412b3df0 {
struct Form_1412b3df0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1412b3df0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1412b3df0** form);

struct Functor_1412b3df0
{
    const uint8_t* formType;
    Collector_1412b3df0** collector;

    uint32_t operator()(Form_1412b3df0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_4b61fa80_op_call(Functor_1412b3df0* self, Form_1412b3df0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1412b3df0

// @f4 0x1412b3f80
// ArrayQuickSortRecursive<SubtitleInfo,SubtitleManager,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_1412b3f90 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1412b3f90

// @f4 0x1412b4370
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ForEach<<lambda_28f1639018a5d2e442513a87856fbc6f> >   bstarray.h:712
namespace f4m_1412b4380 {
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ForEach<<lambda_28f1639018a5d2e442513a87856fbc6f> >
// src: PC_PDB_2019 0x1412b4380
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class TESObjectREFR;
template <int A, int B> class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
    bool operator==(const BSUntypedPointerHandle& o) const { return uiHandle == o.uiHandle; }
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : H(o) {}
};

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;
};

template <class T> class Array_1412b4380 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return size == 0 ? NULL : (T*)data; }
    T* end() const { return size == 0 ? NULL : (T*)data + size; }
    template <class F> BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (T* it = begin(), *last = end(); it != last; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

struct Lambda_1412b4380
{
    bool* pbFound;
    TESQuest** ppQuest;
    const BSPointerHandle<TESObjectREFR>* phTarget;
    BSContainer::ForEachResult operator()(const unsigned int& auiAliasID) const
    {
        *pbFound = (*ppQuest)->GetAliasedRef(auiAliasID) == *phTarget;
        return (BSContainer::ForEachResult)(*pbFound == false);
    }
};

template BSContainer::ForEachResult Array_1412b4380<unsigned int>::ForEach<Lambda_1412b4380>(const Lambda_1412b4380&) const;
}   // namespace f4m_1412b4380

// @f4 0x1412b4420
// QuickSort<SubtitleInfo,SubtitleManager,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_1412b4430 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1412b4430

// @f4 0x1412b44e0
// HUDSubtitleDisplayData::HUDSubtitleDisplayData   subtitlemanager.h:32
namespace f4m_1412b44f0 {
void BSFixedStringCS_ctor(char*);
void BSFixedStringCS_ctor_2(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* HUDSubtitleDisplayData_ctor(char* p0, void* p1, void* p2)
{
    BSFixedStringCS_ctor(p0);
    BSFixedStringCS_ctor_2((p0 + 0x8), p2);
    return p0;
}
}   // namespace f4m_1412b44f0

// @f4 0x1412b4510
// SubtitleInfo::SubtitleInfo
namespace f4m_1412b4520 {
void BSFixedStringCS_ctor_2(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* SubtitleInfo_ctor(char* p0, char* p1)
{
    uint32_t v1 = *reinterpret_cast<uint32_t*>(p1);
    *reinterpret_cast<uint32_t*>(p0) = v1;
    BSFixedStringCS_ctor_2((p0 + 0x8), (p1 + 0x8));
    char* v3 = *reinterpret_cast<char**>((p1 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x10)) = v3;
    uint32_t v4 = *reinterpret_cast<uint32_t*>((p1 + 0x18));
    *reinterpret_cast<uint32_t*>((p0 + 0x18)) = v4;
    uint32_t v5 = *reinterpret_cast<uint32_t*>((p1 + 0x1C));
    *reinterpret_cast<uint32_t*>((p0 + 0x1C)) = v5;
    return p0;
}
}   // namespace f4m_1412b4520

// @f4 0x1412b4560
// SubtitleInfo::SubtitleInfo   subtitlemanager.h:50
namespace f4m_1412b4570 {
uint64_t BSFixedStringCS_ctor_2(uint64_t, uint64_t);

uint64_t SubtitleInfo_ctor_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, float arg6)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>((arg1 + 8) - 0x8) = value1;
    BSFixedStringCS_ctor_2((arg1 + 8), arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg4;
    *reinterpret_cast<float*>(arg1 + 0x1c) = arg6;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = static_cast<uint32_t>(arg5);
    return arg1;
}
}   // namespace f4m_1412b4570

// @f4 0x1412b46f0
// BSTArray<SubtitleInfo,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1412b4700 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace f4m_1412b4700

// @f4 0x1412b47e0
// BSTArray<SubtitleInfo,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1412b47f0 {
void BSTArrayBase_MoveItems(char*, char*, uint32_t, uint32_t, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTArray_MoveItems(char* p0, uint32_t p1, uint32_t p2, uint32_t p3)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    BSTArrayBase_MoveItems((p0 + 0x10), v1, p1, p2, p3, 0x20);
}
}   // namespace f4m_1412b47f0

// @f4 0x1412b4810
// BSTArray<SubtitleInfo,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1412b4820 {
struct Member_1412b4820
{
    char pad[0x18];
};

void BSFixedStringCS_dtor(Member_1412b4820* m) throw();

struct Element_1412b4820
{
    uint64_t pad00;
    Member_1412b4820 member;
};

class ElementArray_1412b4820
{
public:
    Element_1412b4820* data;
    uint64_t capacity;
    BSTArrayBase base;

    void BSTArray_Remove(uint32_t index, uint32_t count);
};

void ElementArray_1412b4820::BSTArray_Remove(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        Element_1412b4820* e = data;
        if (e)
        {
            uint32_t size = base.size;
            for (uint32_t i = 0; i < size; ++i)
                BSFixedStringCS_dtor(&e[i].member);
            base.size = 0;
        }
        return;
    }
    Element_1412b4820* e = data + index;
    for (uint32_t i = 0; i < count; ++i)
        BSFixedStringCS_dtor(&e[i].member);
    base.MoveItems(data, index, index + count, base.size - index - count, sizeof(Element_1412b4820));
    base.size -= count;
}
}   // namespace f4m_1412b4820

// @f4 0x1412b48e0
// BSTArray<SubtitleInfo,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1412b48f0 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
struct SubtitleInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1412b48f0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<SubtitleInfo> BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<SubtitleInfo>);
}   // namespace f4m_1412b48f0

// @f4 0x1412b4950
// BSTArray<SubtitleInfo,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1412b4960 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (struct name)
struct SubtitleInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    // src: PC_PDB_2019
    void RemoveFast(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1412b4960
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveFast(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    RemoveFast(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<SubtitleInfo> BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<SubtitleInfo>);
}   // namespace f4m_1412b4960

// @f4 0x1412b49c0
// BSTArray<SubtitleInfo,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1412b49d0 {
class BSFixedStringCS;
extern void BSFixedStringCS_dtor(BSFixedStringCS*);

class BSFixedStringCS {
    const char* data;
public:
    ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};

struct SubtitleInfo {
    unsigned char speakerData[8];
    BSFixedStringCS subtitle;
    unsigned char subtitleData[16];
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void RemoveFast(unsigned aiIndex, unsigned aiHowMany);
};

template<>
// src: PC_PDB_2019 0x1412b49d0
void BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::RemoveFast(unsigned aiIndex, unsigned aiHowMany)
{
    unsigned remaining = size - aiIndex - aiHowMany;
    unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    SubtitleInfo* first = static_cast<SubtitleInfo*>(data) + aiIndex;
    for (unsigned i = 0; i < aiHowMany; ++i)
        first[i].~SubtitleInfo();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(SubtitleInfo));
    size -= aiHowMany;
}
}   // namespace f4m_1412b49d0

// @f4 0x1412b4a70
// BSTOptional<HUDSubtitleDisplayData>::SetValueIfDifferent   bstoptional.h:275
namespace f4m_1412b4a80 {
struct Handle {
    uint64_t value;
};

struct Pair {
    Handle first;       // 00
    Handle second;      // 08
};

struct Optional {
    Handle first;       // 00
    Handle second;      // 08
    bool hasValue;      // 10
};

void BSFixedStringCS_op_assign(Handle* dest, const Handle* src) throw();
void BSFixedStringCS_ctor_2(Handle* dest, const Handle* src) throw();

static inline bool Equal(Optional* self, const Pair* other)
{
    return self->hasValue && self->first.value == other->first.value && self->second.value == other->second.value;
}

bool BSTOptional_SetValueIfDifferent(Optional* self, const Pair* other)
{
    bool changed = !Equal(self, other);
    if (changed) {
        if (self->hasValue) {
            BSFixedStringCS_op_assign(&self->first, &other->first);
            BSFixedStringCS_op_assign(&self->second, &other->second);
        } else {
            BSFixedStringCS_ctor_2(&self->first, &other->first);
            BSFixedStringCS_ctor_2(&self->second, &other->second);
            self->hasValue = true;
        }
    }
    return changed;
}
}   // namespace f4m_1412b4a80

// @f4 0x1412b4ba0
// BSTArray<SubtitleInfo,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_1412b4bb0 {
// Copies or compares one element.  src: traced callee
extern "C" void BSTArrayInternal_SwapElements(void* pFirst, void* pSecond, void* pBuffer,
                              int iSize);

// The 0x20-byte element.  src: reasoned name
struct Element {
    uint8_t m_pad00[0x20];
};

// The object holding the element array.  src: reasoned name
struct Self {
    void* m_pField00;   // +0x00
};

// Runs the element operation for the two indices.  src: reasoned name
//
// The unsigned indices make cl zero-extend and use the game's 64-bit
// `shl r10,5` / `shl rcx,5` instead of `shl r8d,5` plus `movsxd`.
void BSTArray_Swap(Self* self, uint32_t uFirst, uint32_t uSecond)
{
    Element* pArray = (Element*)self->m_pField00;
    Element kBuffer;

    BSTArrayInternal_SwapElements(&pArray[uFirst], &pArray[uSecond], &kBuffer, 0x20);
}
}   // namespace f4m_1412b4bb0

// @f4 0x1412b4be0
// BSTArrayInternal::SwapItems<SubtitleInfo,32>::Swap   bstarray.inl:1231
namespace f4m_1412b4bf0 {
// BSTArrayInternal::SwapItems<SubtitleInfo,32>::Swap  // src: PDB 1.10.155
// Swaps two elements by copying one through the caller's scratch buffer.
extern "C" void BSTArrayInternal_SwapElements(void* apItem1, void* apItem2, void* tempBuffer, unsigned int byteCount);

void BSTArrayInternal_SwapItems_Swap(void* apItem1, void* apItem2)
{
    char tempBuffer[32];
    BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 32);
}
}   // namespace f4m_1412b4bf0

// @f4 0x142acef20
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142acef30 {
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
}   // namespace f4m_142acef30

// @f4 0x142acef50
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142acef60 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142acef60

// @f4 0x142acef60
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142acef70 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142acef70()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142acef70

// @f4 0x142acefb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142acefc0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142acefc0

// @f4 0x142acefc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142acefd0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142acefd0

// @f4 0x142acefd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142acefe0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142acefe0

// @f4 0x142acefe0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aceff0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aceff0

// @f4 0x142aceff0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142acf000 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142acf000

// @f4 0x142acf010
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142acf020 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142acf020

// @f4 0x142acf030
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142acf040 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142acf040

// @f4 0x142acf040
// nsSubtitleMgr::`dynamic initializer for 'SubtitleLock''   subtitlemanager.cpp:30
namespace f4m_142acf050 {
extern unsigned char nsSubtitleMgr_SubtitleLock[];
void BSReadWriteLock_ctor(void*);

void nsSubtitleMgr_init_SubtitleLock()
{
    BSReadWriteLock_ctor(nsSubtitleMgr_SubtitleLock);
}
}   // namespace f4m_142acf050

// @f4 0x142acf110
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142acf120 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142acf120

// @f4 0x142acf130
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142acf140 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142acf140

// @f4 0x142acf150
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142acf160 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142acf160

// @f4 0x142acf1e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142acf1f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142acf1f0

// @f4 0x142acf200
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142acf210 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142acf210

// @f4 0x142acf220
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142acf230 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adc4d4;
extern float DAT_145adc4d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adc4d4 = fBS2HkScaleSC_f;
	DAT_145adc4d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142acf230

// @f4 0x142acf250
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142acf260 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adc4c4;
extern float DAT_145adc4c8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adc4c4 = fHk2BSScaleSC;
	DAT_145adc4c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142acf260

// @f4 0x142bf5530
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf5540 {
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
}   // namespace f4m_142bf5540

// @f4 0x142bf5590
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf55a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf55a0

// @f4 0x142bf55a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf55b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf55b0

// @f4 0x142bf55b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bf55c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bf55c0

// @f4 0x142bf55c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf55d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bf55d0
