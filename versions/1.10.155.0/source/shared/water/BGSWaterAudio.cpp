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

// @f4 0x1407d4940
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >::ConstructItems<NiPoint3 const &>   bstarray.inl:1352
namespace f4m_1407d4950 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
protected:
    void* QBuffer() {
        return (capacityAndLocalFlag & 0x80000000u) ? localStorage : heapStorage;
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x1407d4950
void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::ConstructItems<const NiPoint3&>(unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0)
{
    NiPoint3* next = static_cast<NiPoint3*>(QBuffer()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3(aP0);
}
}   // namespace f4m_1407d4950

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

// @f4 0x1407d4b40
// BSTScatterTableKernel<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAlloc   bstscattertable.h:342
namespace f4m_1407d4b50 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1407d4b50

// @f4 0x1407d4bb0
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAllocat   bstscattertable.h:962
namespace f4m_1407d4bc0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in for the collection class (Q5 flagged until include/ has the class).
struct StoreItem {
    uint64_t unk00;     // +0x00
    uint64_t unk08;     // +0x08
    void* field10;      // +0x10
};

class CollectionStore {
public:
    uint32_t unk00;             // +0x00
    BSTArrayBase m_items;       // +0x04
    uint32_t unk08;             // +0x08
    uint32_t unk0c;             // +0x0C
    uint64_t unk10;             // +0x10
    uint64_t unk18;             // +0x18
    StoreItem* data;            // +0x20

    void BSTScatterTableBase_KillTable(void (*release)(StoreItem*, void*), bool freeData);
};

void CollectionStore::BSTScatterTableBase_KillTable(void (*release)(StoreItem*, void*), bool freeData)
{
    StoreItem* items = data;
    if (items) {
        uint32_t count = m_items.size;
        while (count != 0) {
            count--;
            if (items->field10) {
                release(items, &items->unk08);
                items->field10 = NULL;
            }
            items++;
        }
        if (freeData) {
            StoreItem* block = data;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            m_items.size = 0;
            data = NULL;
        }
    } else {
        m_items.size = 0;
    }
    unk08 = m_items.size;
    unk0c = m_items.size;
}
}   // namespace f4m_1407d4bc0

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

// @f4 0x1407d4d30
// BSTScatterTableKernel<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAlloc   bstscattertable.h:438
namespace f4m_1407d4d40 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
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
}   // namespace f4m_1407d4d40

// @f4 0x1407d4ea0
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAllocat   bstscattertable.h:1058
namespace f4m_1407d4eb0 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, arg1, arg2)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1407d4eb0

// @f4 0x1407d4f30
// BSTArray<BSSoundHandle,BSTArrayHeapAllocator>::BSTArray<BSSoundHandle,BSTArrayHeapAllocator>   bstarray.inl:72
namespace f4m_1407d4f40 {
void BSTArray_InitialSetup(void*, int, int);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTArray_ctor(void* apArg1, int apArg2, int apArg3)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    BSTArray_InitialSetup(apArg1, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_1407d4f40

// @f4 0x1407d4f80
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >::BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >   bstarray.inl:43
namespace f4m_1407d4f90 {
extern "C" {
    void BSTArrayBase_ctor(void* param1);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint32_t unk_field_9;
};

TargetObject* BSTArray_ctor_2(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x78);
    return self;
}
}   // namespace f4m_1407d4f90

// @f4 0x1407d5160
// BSTSmallArray<NiPoint3,9>::BSTSmallArray<NiPoint3,9>   bstsmallarray.inl:129
namespace f4m_1407d5170 {
extern "C" {
    void BSTArrayBase_ctor(void* param1);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint32_t unk_field_9;
};

TargetObject* BSTSmallArray_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x78);
    return self;
}
}   // namespace f4m_1407d5170

// @f4 0x1407d51c0
// BSTArray<BSSoundHandle,BSTArrayHeapAllocator>::~BSTArray<BSSoundHandle,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407d51d0 {
struct BSSoundHandle;  // BSSoundHandle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSSoundHandle, BSTArrayHeapAllocator>
struct BSSoundHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSSoundHandleArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1407d51d0

// @f4 0x1407d5200
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >::~BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >   bstarray.inl:155
namespace f4m_1407d5210 {
// BSTArray_dtor_2: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1407d5210 {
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

struct SmallArray_1407d5210 {
    void BSTArray_dtor_2();

    SmallArrayAllocator_1407d5210 allocator;  // 00
    BSTArrayBase              base;       // 78
};

void SmallArray_1407d5210::BSTArray_dtor_2()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1407d5210

// @f4 0x1407d52c0
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAllocat   bstscattertable.h:1024
namespace f4m_1407d52d0 {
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

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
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
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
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
}   // namespace f4m_1407d52d0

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

// @f4 0x1407d5680
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108> >::`scalar deleting destructor'
namespace f4m_1407d5690 {
extern char DAT_142c496c8;                 // ??_7IAllocatorFunctor@BSTArrayBase@@6B@
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1407d5690 {
public:
    void* vtbl;             // +0x00

    Cls1407d5690* BSTArrayAllocatorFunctor_scalar_deleting_destructor(int flags);
};

Cls1407d5690* Cls1407d5690::BSTArrayAllocatorFunctor_scalar_deleting_destructor(int flags)
{
    vtbl = &DAT_142c496c8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1407d5690

// @f4 0x1407d56d0
// BSTScatterTableEntry<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1407d56e0 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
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
}   // namespace f4m_1407d56e0

// @f4 0x1407d5720
// BSTArray<BSSoundHandle,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1407d5730 {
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
}   // namespace f4m_1407d5730

// @f4 0x1407d5780
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >::Add   bstarray.inl:584
namespace f4m_1407d5790 {
// src: reasoned name (BSTSmallArray<NiPoint3, 108-byte inline buffer>::push_back): appends a copy of the point and
// returns its index, or -1 if the block could not grow.

// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// src: Gamebryo (NiPoint3)
struct NiPoint31407d5790
{
    float x, y, z;
};

class PointSmallArray1407d5790 : public BSTSmallArrayHeapAllocator<108>, public BSTArrayBase
{
public:
    uint32_t PushBack(const NiPoint31407d5790& item);
};

uint32_t PointSmallArray1407d5790::PushBack(const NiPoint31407d5790& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108> > functor(this);
    uint32_t index = AddUninitialized(functor, capacity & 0x7FFFFFFF, sizeof(NiPoint31407d5790));
    if (index != 0xFFFFFFFF) {
        NiPoint31407d5790* items = (capacity & 0x80000000) ? (NiPoint31407d5790*)local : (NiPoint31407d5790*)heap;
        new (&items[index]) NiPoint31407d5790(item);
    }
    return index;
}
}   // namespace f4m_1407d5790

// @f4 0x1407d5810
// BSTArray<BSSoundHandle,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407d5820 {
struct BSSoundHandle;  // BSSoundHandle

// BSTArray<BSSoundHandle, BSTArrayHeapAllocator>
struct BSSoundHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSSoundHandleArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSSoundHandle) */);
}
}   // namespace f4m_1407d5820

// @f4 0x1407d5850
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >::AddUninitialized   bstarray.inl:731
namespace f4m_1407d5860 {
extern const void* const DAT_142d02518[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSizeC(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142d02518, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x78)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc);
}
}   // namespace f4m_1407d5860

// @f4 0x1407d5890
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108> >::Allocate   bstarray.h:838
namespace f4m_1407d58a0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 108); }
}   // namespace f4m_1407d58a0

// @f4 0x1407d58a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1407d58b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1407d58b0

// @f4 0x1407d5900
// BSTArray<BSSoundHandle,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407d5910 {
struct BSSoundHandle;  // BSSoundHandle

// BSTArray<BSSoundHandle, BSTArrayHeapAllocator>
struct BSSoundHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSSoundHandleArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407d5910

// @f4 0x1407d5930
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >::Clear   bstarray.inl:1188
namespace f4m_1407d5940 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1407d5940 {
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

struct SmallArray_1407d5940 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_1407d5940 allocator;  // 00
    BSTArrayBase              base;       // 78
};

void SmallArray_1407d5940::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1407d5940

// @f4 0x1407d59c0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108> >::Deallocate   bstarray.h:847
namespace f4m_1407d59d0 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_1407d59d0

// @f4 0x1407d59d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1407d59e0 {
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
}   // namespace f4m_1407d59e0

// @f4 0x1407d5a40
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >::DestructItems   bstarray.inl:1452
namespace f4m_1407d5a50 {
// Empty stub: performs no work and returns to the caller.
void __stdcall BSTArray_DestructItems() {}
}   // namespace f4m_1407d5a50

// @f4 0x1407d5a50
// BSTHashMapBase<BSTHashMapTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *> > >::GetAt   bsthashmap.h:211
namespace f4m_1407d5a60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_1407d5a60

// @f4 0x1407d5a60
// BSTScatterTableKernel<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAlloc   bstscattertable.h:301
namespace f4m_1407d5a70 {
struct FUN_1407d5a70_Entry {
    uint64_t key;
    uint64_t value;
    FUN_1407d5a70_Entry* next;
};

struct FUN_1407d5a70_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    FUN_1407d5a70_Entry* sentinel;
};

// Finds the entry holding the key in the hash chain selected by the hash, or null.
FUN_1407d5a70_Entry* BSTScatterTableKernel_GetAt_2(FUN_1407d5a70_Table* table, FUN_1407d5a70_Entry* entries, uint32_t hash, const uint64_t* key)
{
    FUN_1407d5a70_Entry* result = 0;
    if (entries) {
        FUN_1407d5a70_Entry* entry = &entries[(table->capacity - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1407d5a70

// @f4 0x1407d5ac0
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAllocat   bstscattertable.h:1133
namespace f4m_1407d5ad0 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1407d5ad0

// @f4 0x1407d5ba0
// BSTScatterTableKernel<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAlloc   bstscattertable.h:236
namespace f4m_1407d5bb0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1407d5bb0

// @f4 0x1407d5c50
// BSTArray<BSSoundHandle,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1407d5c60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_1407d5c60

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

// @f4 0x1407d5d40
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >::MoveItems   bstarray.inl:1478
namespace f4m_1407d5d50 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSizeC(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x78)->MoveItems(items, dest, source, count, 0xc);
}
}   // namespace f4m_1407d5d50

// @f4 0x1407d5d80
// BSTScatterTableKernel<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAlloc   bstscattertable.h:148
namespace f4m_1407d5d90 {
// Empty stub: performs no work and returns to the caller.
void __stdcall BSTScatterTableKernel_NoOpFunctor() {}
}   // namespace f4m_1407d5d90

// @f4 0x1407d5d90
// BSTSmallArrayHeapAllocator<108>::QAllocSize   bstsmallarray.inl:28
namespace f4m_1407d5da0 {
// Stand-in for the object whose word at 0 has its sign bit cleared.
struct WordHolder_1407d5da0
{
    uint32_t unk00;                 // 0x00
};

// Returns the stored word with the top bit cleared.
uint32_t BSTSmallArrayHeapAllocator_QAllocSize(const WordHolder_1407d5da0* self)
{
    return self->unk00 & 0x7FFFFFFFu;
}
}   // namespace f4m_1407d5da0

// @f4 0x1407d5da0
// BSTSmallArrayHeapAllocator<108>::QBuffer   bstsmallarray.inl:68
namespace f4m_1407d5db0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1407d5db0 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_QBuffer();
};

void* Cls1407d5db0::BSTSmallArrayHeapAllocator_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_1407d5db0

// @f4 0x1407d5dc0
// BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio,BSTSingletonSDMOpStaticBuffer<BGSWaterAudio> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_1407d5dd0 {
// src: reasoned name

extern unsigned char DAT_145a57a20[];

void* BSTSingletonSDMBase_QInstancePtr()
{
    return DAT_145a57a20;
}
}   // namespace f4m_1407d5dd0

// @f4 0x1407d5dd0
// BSTScatterTableDefaultKVStorage<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *>::QKey   bstscattertable.h:1615
namespace f4m_1407d5de0 {
// Returns the object it is given unchanged.
void* BSTScatterTableDefaultKVStorage_QKey(void* self)
{
    return self;
}
}   // namespace f4m_1407d5de0

// @f4 0x1407d5de0
// BSTScatterTableEntry<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1407d5df0 {
struct Holder_1407db430;

// Returns the object it was handed unchanged.
Holder_1407db430* BSTScatterTableEntry_QKey(Holder_1407db430* self)
{
    return self;
}
}   // namespace f4m_1407d5df0

// @f4 0x1407d5df0
// BGSSoundCategory::QMuteWhenSubmerged   bgssoundcategory.h:87
namespace f4m_1407d5e00 {
// Stand-in for the object whose flag word at 0x60 is tested.
struct FlagWord_1407d5e00
{
    uint8_t unk00[0x60];
    uint32_t unk60;                 // 0x60
};

// Reports whether the low flag bit is set.
int32_t BGSSoundCategory_QMuteWhenSubmerged(const FlagWord_1407d5e00* self)
{
    return self->unk60 & 1;
}
}   // namespace f4m_1407d5e00

// @f4 0x1407d5e00
// BSTScatterTableKernel<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAlloc   bstscattertable.h:163
namespace f4m_1407d5e10 {
// src: reasoned name

extern unsigned char DAT_14374a090[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_14374a090;
}
}   // namespace f4m_1407d5e10

// @f4 0x1407d5e10
// BSTScatterTableDefaultKVStorage<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *>::QValue   bstscattertable.h:1616
namespace f4m_1407d5e20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407d5e20

// @f4 0x1407d5e20
// BSTScatterTableEntry<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1407d5e30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407d5e30

// @f4 0x1407d5e30
// TESWaterForm::QWaterSound   teswaterform.h:272
namespace f4m_1407d5e40 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void* TESWaterForm_QWaterSound(Obj* self) { return self->m_value; }
}   // namespace f4m_1407d5e40

// @f4 0x1407d5e70
// BSTSmallArrayHeapAllocator<108>::Reallocate   bstsmallarray.inl:50
namespace f4m_1407d5e80 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
};

// Moves the items into a block with room for minCount (local or on the heap).  src: modding community (Buffout 4 PDB)
template <>
bool BSTSmallArrayHeapAllocator<108>::Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, 108);
}
}   // namespace f4m_1407d5e80

// @f4 0x1407d5ea0
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAllocat   bstscattertable.h:916
namespace f4m_1407d5eb0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1407d5eb0

// @f4 0x1407d5fb0
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >::Remove   bstarray.inl:1040
namespace f4m_1407d5fc0 {
struct SmallArray12 {
    uint32_t flags;
    uint32_t pad04;
    union {
        void* ptr;
        uint64_t inline08;
    };
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    BSTArrayBase base;

    void* GetBuffer() {
        if ((flags & 0x80000000u) != 0) {
            return &inline08;
        }
        return ptr;
    }

    void BSTArray_Remove(uint32_t a_index, uint32_t a_count);
};

void SmallArray12::BSTArray_Remove(uint32_t a_index, uint32_t a_count) {
    uint32_t count = base.size;
    if (a_count == count) {
        if (GetBuffer() != nullptr) {
            base.size = 0;
        }
    } else {
        uint32_t moveCount = count - a_index - a_count;
        void* buf = GetBuffer();
        base.MoveItems(buf, a_index, a_index + a_count, moveCount, 12);
        base.size -= a_count;
    }
}
}   // namespace f4m_1407d5fc0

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

// @f4 0x1407d60a0
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >::RemoveAt   bstarray.inl:1076
namespace f4m_1407d60b0 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class NiPoint3
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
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

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->GetData())); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1407d60b0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->GetData()) + index);
}

template BSTArrayIterator<NiPoint3> BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108 > >::RemoveAt(BSTArrayIterator<NiPoint3>);
}   // namespace f4m_1407d60b0

// @f4 0x1407d6140
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >::RemoveFast   bstarray.inl:1121
namespace f4m_1407d6150 {
class NiPoint3 {
public:
    float x, y, z;
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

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
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>> PointArray;
typedef BSTArrayIterator<NiPoint3> PointIterator;

template<>
// src: PC_PDB_2019 0x1407d6150
PointIterator PointArray::RemoveFast(PointIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(NiPoint3));
    --size;
    return PointIterator(*this, index);
}
}   // namespace f4m_1407d6150

// @f4 0x1407d6220
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >::RemoveFast   bstarray.inl:1146
namespace f4m_1407d6230 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSizeC(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x78);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0xc);
    entries->size -= count;
}
}   // namespace f4m_1407d6230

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

// @f4 0x1407d62d0
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >::SetAllocSize   bstarray.inl:451
namespace f4m_1407d62e0 {
struct NiPoint3;  // NiPoint3

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>
struct NiPoint3ArraySmall108 : BSTSmallArrayHeapAllocator<108>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void NiPoint3ArraySmall108::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 12  /* sizeof(NiPoint3) */);
}
}   // namespace f4m_1407d62e0

// @f4 0x1407d6320
// BSTScatterTableKernel<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAlloc   bstscattertable.h:370
namespace f4m_1407d6330 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1407d6330

// @f4 0x1407d6470
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAllocat   bstscattertable.h:1077
namespace f4m_1407d6480 {
struct HashMap_1407d6480
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1407d6480* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1407d6480* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1407d6480* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1407d6480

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

// @f4 0x142a67fc0
// `anonymous namespace'::`dynamic initializer for 'fWaterAudioFadeInSeconds''   bgswateraudio.cpp:41
namespace f4m_142a67fd0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_143749f50;
void DestroyINISetting_fWaterAudioFadeInSeconds_Audio();
int atexit_f(void (*apFunc)());

// src: STRING "fWaterAudioFadeInSeconds:Audio"
void InitINISetting_fWaterAudioFadeInSeconds_Audio()
{
    INISettingCollection::Register(&DAT_143749f50, 3.0f);
    atexit_f(DestroyINISetting_fWaterAudioFadeInSeconds_Audio);
}
}   // namespace f4m_142a67fd0

// @f4 0x142a680a0
// `anonymous namespace'::`dynamic initializer for 'uiWaterAudioAmbientAttenuation''   bgswateraudio.cpp:49
namespace f4m_142a680b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143749fb0;   // INISetting "uWaterAudioAmbientAttenuation:Audio"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_uiWaterAudioAmbientAttenuation();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uWaterAudioAmbientAttenuation:Audio": registers it with the INISettingCollection.
// src: STRING "uWaterAudioAmbientAttenuation:Audio" (the key of the setting at DAT_143749fb0)
void InitINISetting_uWaterAudioAmbientAttenuation_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143749fb0);
    etMemContextS = uiSaved;
    atexit_f(destroy_uiWaterAudioAmbientAttenuation);
}
}   // namespace f4m_142a680b0

// @f4 0x142a68100
// `anonymous namespace'::`dynamic initializer for 'uiWaterAudioAxisSamplePoints''   bgswateraudio.cpp:46
namespace f4m_142a68110 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143749f98;   // INISetting "uWaterAudioAxisSamplePoints:Audio"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_uiWaterAudioAxisSamplePoints();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uWaterAudioAxisSamplePoints:Audio": registers it with the INISettingCollection.
// src: STRING "uWaterAudioAxisSamplePoints:Audio" (the key of the setting at DAT_143749f98)
void InitINISetting_uWaterAudioAxisSamplePoints_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143749f98);
    etMemContextS = uiSaved;
    atexit_f(destroy_uiWaterAudioAxisSamplePoints);
}
}   // namespace f4m_142a68110

// @f4 0x142a68160
// `anonymous namespace'::`dynamic initializer for 'uiWaterAudioSamplePointsToUse''   bgswateraudio.cpp:45
namespace f4m_142a68170 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143749f80;   // INISetting "uWaterAudioSamplePointsToUse:Audio"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_uiWaterAudioSamplePointsToUse();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uWaterAudioSamplePointsToUse:Audio": registers it with the INISettingCollection.
// src: STRING "uWaterAudioSamplePointsToUse:Audio" (the key of the setting at DAT_143749f80)
void InitINISetting_uWaterAudioSamplePointsToUse_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143749f80);
    etMemContextS = uiSaved;
    atexit_f(destroy_uiWaterAudioSamplePointsToUse);
}
}   // namespace f4m_142a68170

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

// @f4 0x142bbf390
// `anonymous namespace'::`dynamic atexit destructor for 'fWaterAudioFadeInSeconds''
namespace f4m_142bbf3a0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWaterAudioFadeInSeconds:Audio".
extern SettingT<INISettingCollection> DAT_143749f50;

// Exit-time destructor of the INI setting "fWaterAudioFadeInSeconds:Audio".  src: STRING "fWaterAudioFadeInSeconds:Audio" (the setting's key)
void DestroyINISetting_fWaterAudioFadeInSeconds_Audio()
{
    DAT_143749f50.~SettingT();
}
}   // namespace f4m_142bbf3a0

// @f4 0x142bbf3d0
// `anonymous namespace'::`dynamic atexit destructor for 'fWaterAudioFadeOutSeconds''
namespace f4m_142bbf3e0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWaterAudioFadeOutSeconds:Audio".
extern SettingT<INISettingCollection> DAT_143749f68;

// Exit-time destructor of the INI setting "fWaterAudioFadeOutSeconds:Audio".  src: STRING "fWaterAudioFadeOutSeconds:Audio" (the setting's key)
void DestroyINISetting_fWaterAudioFadeOutSeconds_Audio()
{
    DAT_143749f68.~SettingT();
}
}   // namespace f4m_142bbf3e0

// @f4 0x142bbf410
// `anonymous namespace'::`dynamic atexit destructor for 'uiWaterAudioAmbientAttenuation''
namespace f4m_142bbf420 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uWaterAudioAmbientAttenuation:Audio".
extern SettingT<INISettingCollection> DAT_143749fb0;

// Exit-time destructor of the INI setting "uWaterAudioAmbientAttenuation:Audio".  src: STRING "uWaterAudioAmbientAttenuation:Audio" (the setting's key)
void DestroyINISetting_uWaterAudioAmbientAttenuation_Audio()
{
    DAT_143749fb0.~SettingT();
}
}   // namespace f4m_142bbf420

// @f4 0x142bbf450
// `anonymous namespace'::`dynamic atexit destructor for 'uiWaterAudioAxisSamplePoints''
namespace f4m_142bbf460 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uWaterAudioAxisSamplePoints:Audio".
extern SettingT<INISettingCollection> DAT_143749f98;

// Exit-time destructor of the INI setting "uWaterAudioAxisSamplePoints:Audio".  src: STRING "uWaterAudioAxisSamplePoints:Audio" (the setting's key)
void DestroyINISetting_uWaterAudioAxisSamplePoints_Audio()
{
    DAT_143749f98.~SettingT();
}
}   // namespace f4m_142bbf460

// @f4 0x142bbf490
// `anonymous namespace'::`dynamic atexit destructor for 'uiWaterAudioSamplePointsToUse''
namespace f4m_142bbf4a0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uWaterAudioSamplePointsToUse:Audio".
extern SettingT<INISettingCollection> DAT_143749f80;

// Exit-time destructor of the INI setting "uWaterAudioSamplePointsToUse:Audio".  src: STRING "uWaterAudioSamplePointsToUse:Audio" (the setting's key)
void DestroyINISetting_uWaterAudioSamplePointsToUse_Audio()
{
    DAT_143749f80.~SettingT();
}
}   // namespace f4m_142bbf4a0
