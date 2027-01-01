#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include <cstdint>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1407d3140
// BGSWaterAudio::BGSWaterAudio   bgswateraudio.cpp:115
namespace f4m_1407d3150 {
struct TerrainManager;

// The allocator that keeps a bounded array's first elements inside itself.  src: RTTI
template <unsigned int InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndStorage;
};

typedef BSTSmallArrayHeapAllocator<108> EntryStorage;
typedef BSTArrayAllocatorFunctor<EntryStorage> EntryAllocator;

extern __declspec(thread) int32_t etMemContextS;
extern TerrainManager* DAT_145a57a20;
extern EntryStorage DAT_143749fe0;
extern uint32_t DAT_14374a058;
extern uint32_t DAT_143749f88;
extern uint32_t DAT_143749fa0;
extern bool DAT_145a579f0;

bool BSTArrayBase_SetAllocSize(uint32_t* count, EntryAllocator* allocator, uint32_t capacity,
                   uint32_t minimumCapacity, uint32_t elementSize);

// Puts the per-thread allocation context back when the block ends.
struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

// Opens the terrain entry table for a new manager and reports whether it was rebuilt.
TerrainManager* BGSWaterAudio_ctor(TerrainManager* manager)
{
    DAT_145a57a20 = manager;
    AllocationContextScope scope;
    scope.Enter(0x2f);

    EntryAllocator allocator(&DAT_143749fe0);
    BSTArrayBase_SetAllocSize(&DAT_14374a058, &allocator, DAT_143749fe0.capacityAndStorage & 0x7fffffffu,
                  DAT_143749f88 + 1, 12);

    if (DAT_143749f88 > 0)
    {
        DAT_145a579f0 = true;
        if (DAT_143749fa0 > 0)
        {
            scope.Leave();
            return manager;
        }
    }
    DAT_145a579f0 = false;
    scope.Leave();
    return manager;
}
}   // namespace f4m_1407d3150

// @f4 0x1407d3ee0
// BGSWaterAudio::IsSoundNode   bgswateraudio.cpp:143
namespace f4m_1407d3ef0 {
extern "C" void* SoundNodeNameC_f;

struct TargetStruct
{
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x132 - 0x18];
    uint16_t unk132;
};

extern "C" bool BGSWaterAudio_IsSoundNode(void* unused, TargetStruct* self)
{
    if (self != nullptr)
    {
        if (self->unk10 == SoundNodeNameC_f)
        {
            if (self->unk132 > 0)
            {
                return true;
            }
        }
    }

    return false;
}
}   // namespace f4m_1407d3ef0

// @f4 0x1407d4070
// `anonymous namespace'::EndSoundsIfPlaying   bgswateraudio.cpp:103
namespace f4m_1407d4080 {
extern float DAT_143749f70;
extern unsigned char DAT_143749fc8[];
extern unsigned char DAT_143749fd0[];

uint8_t BSSoundHandle_IsPlaying(void*);
void BSSoundHandle_FadeOutAndRelease(void*, uint32_t);
uint16_t BSAudioUtil_ClampFadeTimeSeconds(float);

void EndSoundsIfPlaying_f()
{
    if (BSSoundHandle_IsPlaying(DAT_143749fc8) != 0) {
        BSSoundHandle_FadeOutAndRelease(DAT_143749fc8, BSAudioUtil_ClampFadeTimeSeconds(DAT_143749f70));
    }
    if (BSSoundHandle_IsPlaying(DAT_143749fd0) != 0) {
        BSSoundHandle_FadeOutAndRelease(DAT_143749fd0, BSAudioUtil_ClampFadeTimeSeconds(DAT_143749f70));
    }
}
}   // namespace f4m_1407d4080

// @f4 0x1407d41e0
// <lambda_2b96fc87e54bef8a8c4b11f4c16e0218>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407d41f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2b96fc87_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407d41f0

// @f4 0x1407d4260
// <lambda_6620fe2d53386912ef28cc8d91c5160b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407d4270 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_6620fe2d_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407d4270

// @f4 0x1407d42f0
// <lambda_210f967be6f2ca7f454e5a8ac8d74823>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407d4300 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_210f967b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407d4300

// @f4 0x1407d4310
// <lambda_210f967be6f2ca7f454e5a8ac8d74823>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407d4320 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_210f967b(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407d4320

// @f4 0x1407d43a0
// <lambda_7c36c1649bd8a0eb422ddf81b6026ba6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407d43b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7c36c164_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407d43b0

// @f4 0x1407d43f0
// <lambda_7c36c1649bd8a0eb422ddf81b6026ba6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407d4400 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7c36c164(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407d4400

// @f4 0x1407d4470
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >::ConditionalRemove<<lambda_65388e111fa30917d77350efad2a1403> >   bstarray.h:614
namespace f4m_1407d4480 {
struct SamplePoint {
    float x, y, z;
    float squaredDistance(const SamplePoint& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float dz = z - other.z;
        return dx * dx + dy * dy + dz * dz;
    }
    void add(const SamplePoint& other) {
        x += other.x;
        y += other.y;
        z += other.z;
    }
};

struct SampleArray;
struct SampleIterator {
    SampleIterator(SampleArray& points, bool atEnd);
    SamplePoint* point;
    SampleIterator(const SampleIterator& other) : point(other.point) {}
    ~SampleIterator() {}
    bool operator!=(const SampleIterator& other) const { return point != other.point; }
};

struct SampleArray {
    unsigned capacity : 31;
    unsigned local : 1;
    union { SamplePoint* heap; SamplePoint stored[9]; };
    BSTArrayBase count;
    SamplePoint* data() { return local ? stored : heap; }
    SampleIterator BSTArray_RemoveFast(SampleIterator);  // Erase by moving the last point into the gap.
};

inline SampleIterator::SampleIterator(SampleArray& points, bool atEnd) {
    point = points.count.size == 0 ? 0 : points.data() + (atEnd ? points.count.size : 0);
}

enum VisitAction { Stop, Continue };

struct SampleStats {
    const SamplePoint& origin;
    float& maxDistance;
    SamplePoint*& farthest;
    SamplePoint& sum;
    const float& cutoff;
    VisitAction operator()(SamplePoint& point, bool& remove) const {
        const float distance = origin.squaredDistance(point);
        if (distance > maxDistance) {
            maxDistance = distance;
            farthest = &point;
        }
        sum.add(point);
        remove = distance > cutoff;
        return Continue;
    }
};

void BSTArray_ConditionalRemove(SampleArray& points, SampleStats& visitor, bool unordered) {
    VisitAction action = Continue;
    SampleIterator it(points, false);
    while (it != SampleIterator(points, true) && action == Continue) {
        bool remove;
        action = visitor(*it.point, remove);
        if (remove) {
            if (unordered) {
                it = points.BSTArray_RemoveFast(it);
            } else {
                unsigned index = static_cast<unsigned>(it.point - (points.local ? points.stored : points.heap));
                if (points.count.size == 1) {
                    if ((points.local ? points.stored : points.heap)) points.count.size = 0;
                } else {
                    unsigned remaining = points.count.size - index - 1;
                    points.count.MoveItems((points.local ? points.stored : points.heap), index, index + 1, remaining, sizeof(SamplePoint));
                    --points.count.size;
                }
                it.point = !points.count.size ? 0 : (points.local ? points.stored : points.heap) + index;
            }
        } else {
            ++it.point;
        }
    }
}
}   // namespace f4m_1407d4480

// @f4 0x1407d4840
// BSTScatterTableKernel<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAlloc   bstscattertable.h:606
namespace f4m_1407d4850 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t& key)
{
    bool removed = false;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next)
        {
            const uint64_t lookupKey = key;
            HashEntry* previous = nullptr;
            do
            {
                if (entry->key == lookupKey)
                {
                    removed = true;
                    HashEntry* next = entry->next;
                    HashEntry* chainEnd = table->chainEnd;
                    if (next == chainEnd)
                    {
                        if (previous)
                        {
                            previous->next = chainEnd;
                        }
                        entry->next = nullptr;
                    }
                    else
                    {
                        entry->next = nullptr;
                        memcpy_s(entry, sizeof(HashEntry), next, sizeof(HashEntry));
                        next->next = nullptr;
                    }
                    ++table->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            }
            while (!removed && entry != table->chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_1407d4850

// @f4 0x1407d4a40
// BSTArray<BSSoundHandle,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::SoundIDReleaseFunc>   bstarray.h:676
namespace f4m_1407d4a50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 1
    };
}

class BSSoundHandle
{
public:
    bool Release(bool release);

    uint8_t unknown000[0x8];
};

struct SoundIDReleaseFunc
{
};

extern "C" void BSSoundHandle_Stop(BSSoundHandle* handle);

class BSTArray
{
public:
    BSContainer::ForEachResult BSTArray_ForEach(SoundIDReleaseFunc& functor);

    BSSoundHandle* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

BSContainer::ForEachResult BSTArray::BSTArray_ForEach(SoundIDReleaseFunc& functor)
{
    BSSoundHandle* current = count == 0 ? 0 : entries;
    BSSoundHandle* end = count == 0 ? 0 : entries + count;
    for (; current != end; ++current)
    {
        BSSoundHandle_Stop(current);
        current->Release(true);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1407d4a50

// @f4 0x1407d4aa0
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::UnderwaterCategoryManipulator>   tesdatahandler.h:384
namespace f4m_1407d4ab0 {
enum ENUM_FORM_ID : int;

class TESFile;
struct TESFileContainer
{
    TESFile** files;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    uint8_t uiUnknown1F;   // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
};

class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
};

class BGSSoundCategory : public TESForm, public BSISoundCategory
{
public:
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint8_t ucCategoryFlags;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Mute(bool abMute, unsigned short ausFadeTime);
    void Unmute(bool abUnmute, unsigned short ausFadeTime);

    uint64_t uiHandle;
};

namespace {
struct UnderwaterCategoryManipulator
{
    void operator()(TESForm* apForm)
    {
        BGSSoundCategory* pCategory = static_cast<BGSSoundCategory*>(apForm);
        if (pCategory && !pCategory->IsDeleted() && (pCategory->ucCategoryFlags & 1))
        {
            BSSoundCategoryHandle kHandle(pCategory);
            if (bMute)
                kHandle.Mute(true, 100);
            else
                kHandle.Unmute(true, 100);
        }
    }

    bool bMute;
};
}

class TESDataHandler
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc);

    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x1407d4ab0
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it)
        arFunc(*it);
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, UnderwaterCategoryManipulator&);
}   // namespace f4m_1407d4ab0

// @f4 0x1407d4c70
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAllocat   bstscattertable.h:962
namespace f4m_1407d4c80 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry_1407d4c80
{
    void* key;                      // 0x00
    uint64_t value;                 // 0x08
    MapEntry_1407d4c80* next;       // 0x10
};

// src: reasoned name
struct HashMap_1407d4c80
{
    uint32_t unk00;
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry_1407d4c80* buckets;    // 0x20
};

// The object that receives each entry.  src: reasoned name
struct EntryOwner_1407d4c80;

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void SoundIDReleaseFunc_op_call(EntryOwner_1407d4c80* owner, void* key, uint64_t value);
void MemoryManager_UpdateInitState(uint64_t* global, int* flag);
struct OwnedObject;
void MemoryManager_Deallocate(uint64_t* global, OwnedObject* block, int mode);

// Hands every chained entry to the owner, then frees the bucket block when asked to.
void BSTScatterTableBase_KillTable_2(HashMap_1407d4c80* map, EntryOwner_1407d4c80* owner, bool freeBuckets)
{
    MapEntry_1407d4c80* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    SoundIDReleaseFunc_op_call(owner, entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1407d4c80

// @f4 0x1407d53e0
// BSTSmallArray<NiPoint3,9>::~BSTSmallArray<NiPoint3,9>
namespace f4m_1407d53f0 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1407d53f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1407d53f0 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_1407d53f0 allocator;  // 00
    BSTArrayBase              base;       // 78
};

void SmallArray_1407d53f0::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1407d53f0

// @f4 0x1407d54a0
// `anonymous namespace'::SoundIDReleaseFunc::operator()   bgswateraudio.cpp:90
namespace f4m_1407d54b0 {
void BSSoundHandle_Stop(void*, void*);
void BSSoundHandle_Release(void*, unsigned char);

int SoundIDReleaseFunc_op_call_2(void* apArg1, void* apArg2)
{
    BSSoundHandle_Stop(apArg2, apArg2);
    BSSoundHandle_Release(apArg2, 1);
    return 1;
}
}   // namespace f4m_1407d54b0

// @f4 0x1407d54d0
// `anonymous namespace'::SoundIDReleaseFunc::operator()   bgswateraudio.cpp:81
namespace f4m_1407d54e0 {
struct SignalHandle
{
    uint32_t id;
    uint32_t state;
};
struct SignalList;
struct SignalCount;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

bool BSSoundHandle_Stop(SignalHandle* signal) throw();
void BSSoundHandle_Release(SignalHandle* signal, bool release) throw();
void BSTArrayHeapAllocator_Deallocate(SignalList* signals) throw();
void BSTArrayBase_dtor(SignalCount* count) throw();
void BSTArrayHeapAllocator_dtor(SignalList* signals) throw();
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct SignalCount
{
    uint32_t value;
    __forceinline ~SignalCount() throw() { BSTArrayBase_dtor(this); }
};

struct SignalAllocator
{
    SignalHandle* entries;
    uint32_t capacity;
    uint32_t allocationFlags;

    __forceinline ~SignalAllocator() throw()
    {
        BSTArrayHeapAllocator_dtor(reinterpret_cast<SignalList*>(this));
    }
};

struct SignalList : SignalAllocator
{
    SignalCount count;

    SignalHandle* Begin() const { return count.value == 0 ? 0 : entries; }
    SignalHandle* End() const { return count.value == 0 ? 0 : entries + count.value; }

    __forceinline ~SignalList() throw()
    {
        SignalHandle* current = Begin();
        SignalHandle* end = End();
        while (current != end)
        {
            BSSoundHandle_Stop(current);
            BSSoundHandle_Release(current, true);
            ++current;
        }
        if (entries)
        {
            BSTArrayHeapAllocator_Deallocate(this);
            count.value = 0;
        }
    }
};

struct Callback;
struct CallbackData;

void SoundIDReleaseFunc_op_call(Callback*, CallbackData*, SignalList* signals)
{
    if (signals)
    {
        signals->SignalList::~SignalList();
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, signals, false);
    }
}
}   // namespace f4m_1407d54e0

// @f4 0x1407d55a0
// `anonymous namespace'::UnderwaterCategoryManipulator::operator()   bgswateraudio.cpp:375
namespace f4m_1407d55b0 {
struct Arg1;
struct Local10;
struct Object;

struct Member30_Arg1
{
	char data[0x30];
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x1c];
	Member30_Arg1 k30;
	unsigned char u60;
};

struct Local10
{
	char pad00[0x8];
};

struct Object
{
	unsigned char u0;
};

void BSSoundCategoryHandle_ctor(void*, void*);
void BSSoundCategoryHandle_Mute(void*, unsigned char, unsigned int);
void BSSoundCategoryHandle_Unmute(void*, unsigned char, unsigned int);

unsigned int UnderwaterCategoryManipulator_op_call(Object* apThis, Arg1* apArg1)
{
	Local10 kLocal10;
	if (apArg1)
	{
	if (!((unsigned char)(apArg1->u10 >> 5) & 1))
	{
	if ((apArg1->u60 & 1))
	{
	BSSoundCategoryHandle_ctor(&kLocal10, &apArg1->k30);
	if (apThis->u0)
	{
	BSSoundCategoryHandle_Mute(&kLocal10, 1, 0x64);
	return 1;
	}
	BSSoundCategoryHandle_Unmute(&kLocal10, 1, 0x64);
	}
	}
	}
	return 1;
}
}   // namespace f4m_1407d55b0

// @f4 0x1407d5600
// BSTArray<BSSoundHandle,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_1407d5610 {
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
}   // namespace f4m_1407d5610

// @f4 0x1407d5c90
// BSTArray<BSSoundHandle,BSTArrayHeapAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_1407d5ca0 {
class BSSoundHandle {
public:
    BSSoundHandle() : uiSoundID(0xFFFFFFFF), bAssumeSuccess(false), uiState(0) {}

    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t uiState;
};

bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t reserveSize, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize);
};

// src: PC_PDB_2019 0x1407d5ca0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize) {
    size = 0;
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    bool ok = BSTArrayBase_InitialReserve(this, functor, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, sizeof(T));
    if (ok && aiInitialSize > 0) {
        T* items = static_cast<T*>(data);
        for (uint32_t i = 0; i < aiInitialSize; ++i) {
            new (&items[i]) T();
        }
        size = aiInitialSize;
    }
    return ok;
}

template bool BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
}   // namespace f4m_1407d5ca0

// @f4 0x1407d6030
// BSTHashMapBase<BSTHashMapTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *> > >::Remove   bsthashmap.h:238
namespace f4m_1407d6040 {
struct UnkTable_1407d6040
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1407d6040
{
    uint64_t unk00;
    UnkTable_1407d6040 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_1407d6040* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_1407d6040* owner, uint64_t* key)
{
    UnkTable_1407d6040* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1407d6040

// @f4 0x1407d6080
// BSTScatterTableKernel<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAlloc   bstscattertable.h:691
namespace f4m_1407d6090 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, entries, count, key, &removed);
}
}   // namespace f4m_1407d6090

// @f4 0x1407d6280
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAllocat   bstscattertable.h:1159
namespace f4m_1407d6290 {
struct HashMap_1407d6290
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_1407d6290* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_1407d6290* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1407d6290

// @f4 0x142a67ec0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a67ed0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a67ed0

// @f4 0x142a67ed0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a67ee0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a67ee0

// @f4 0x142a67ee0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a67ef0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a67ef0

// @f4 0x142a67ef0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a67f00 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a67f00

// @f4 0x142a67f00
// `anonymous namespace'::`dynamic initializer for 'AudioRegistrationLock''   bgswateraudio.cpp:70
namespace f4m_142a67f10 {
extern uint32_t DAT_145a57a14;

void init_AudioRegistrationLock()
{
    DAT_145a57a14 = 0;
}
}   // namespace f4m_142a67f10

// @f4 0x142a67f10
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a67f20 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a67f20

// @f4 0x142a67f20
// `anonymous namespace'::`dynamic initializer for 'LastPosition''   bgswateraudio.cpp:59
namespace f4m_142a67f30 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_145a57a00;
extern float DAT_145a57a04;
extern float DAT_145a57a08;

void init_LastPosition()
{
    DAT_145a57a00 = NiPoint3_ZERO;
    DAT_145a57a04 = DAT_145c08da4;
    DAT_145a57a08 = DAT_145c08da8;
}
}   // namespace f4m_142a67f30

// @f4 0x142a67f60
// `anonymous namespace'::`dynamic initializer for 'PlacedWaterEmittersA''   bgswateraudio.cpp:72
namespace f4m_142a67f70 {
extern uint8_t destroy_PlacedWaterEmittersA;
void* atexit_f(void*);

void* init_PlacedWaterEmittersA(void) {
    return atexit_f(&destroy_PlacedWaterEmittersA);
}
}   // namespace f4m_142a67f70

// @f4 0x142a67f70
// `anonymous namespace'::`dynamic initializer for 'SoundNodeNameC''   bgswateraudio.cpp:73
namespace f4m_142a67f80 {
struct BSFixedString;
extern BSFixedString SoundNodeNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_SoundNodeNameC();
int atexit_f(void (*function)());

// Builds the global "SoundNode" string and schedules its release.  src: STRING "SoundNode"
int init_SoundNodeNameC()
{
    BSFixedString_ctor(&SoundNodeNameC_f, "SoundNode");
    return atexit_f(destroy_SoundNodeNameC);
}
}   // namespace f4m_142a67f80

// @f4 0x142a67fa0
// `anonymous namespace'::`dynamic initializer for 'WaterPointsA''   bgswateraudio.cpp:62
namespace f4m_142a67fb0 {
struct GlobalObject;
extern GlobalObject DAT_14374a058;
void BSTArrayBase_ctor(GlobalObject* object);
void destroy_WaterPointsA();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_WaterPointsA()
{
    BSTArrayBase_ctor(&DAT_14374a058);
    return atexit_f(destroy_WaterPointsA);
}
}   // namespace f4m_142a67fb0

// @f4 0x142bbf2d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbf2e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbf2e0

// @f4 0x142bbf2e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbf2f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbf2f0

// @f4 0x142bbf2f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbf300 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bbf300

// @f4 0x142bbf300
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbf310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bbf310

// @f4 0x142bbf310
// `anonymous namespace'::`dynamic atexit destructor for 'PlacedWaterEmittersA''
namespace f4m_142bbf320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14374a068;
void BSTScatterTableBase_dtor(void *object);

void destroy_PlacedWaterEmittersA_2() { BSTScatterTableBase_dtor(&DAT_14374a068); }
}   // namespace f4m_142bbf320

// @f4 0x142bbf320
// `anonymous namespace'::`dynamic atexit destructor for 'SoundNodeNameC''
namespace f4m_142bbf330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SoundNodeNameC_f;
void BSFixedString_dtor(void *object);

void destroy_SoundNodeNameC() { BSFixedString_dtor(&SoundNodeNameC_f); }
}   // namespace f4m_142bbf330

// @f4 0x142bbf330
// `anonymous namespace'::`dynamic atexit destructor for 'WaterPointsA''
namespace f4m_142bbf340 {
extern uint32_t DAT_143749fe0;
extern uint64_t DAT_143749fe8;
extern uint32_t DAT_14374a058;

void BSTArray_DestructItems(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void destroy_WaterPointsA()
{
    if ((DAT_143749fe0 & 0x80000000u) != 0 || DAT_143749fe8 != 0)
    {
        BSTArray_DestructItems(&DAT_143749fe0, 0, DAT_14374a058);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&DAT_143749fe0);
        DAT_14374a058 = 0;
    }
    BSTArrayBase_dtor(&DAT_14374a058);
}
}   // namespace f4m_142bbf340
