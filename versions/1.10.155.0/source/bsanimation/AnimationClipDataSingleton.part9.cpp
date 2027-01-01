// @f4 0x14160e380
// AnimationClipDataSingleton::~AnimationClipDataSingleton   animationclipdatasingleton.cpp:230
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTSingletonSDM.h"
#include "BSTEventSource.h"
#include "BSTArray.h"
#include "MemoryManager.h"
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;
class AnimationClipDataSingleton;
extern AnimationClipDataSingleton* DAT_1458d0770;
struct SingletonRegistration : BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>
{
    ~SingletonRegistration() { DAT_1458d0770 = 0; }
};
// Both sink base destructors restore the base vtable inline.
template <class E> inline BSTEventSink<E>::~BSTEventSink() {}
template <class E> struct EventDispatcher
{
    char state[16];
    BSTEventSource<E> source;
};
extern EventDispatcher<AnimationDataSetupEvent>* DAT_1458cec78;
extern EventDispatcher<AnimationDataCleanupEvent>* DAT_1458cec80;
extern void BSTEventSource_UnregisterSink(BSTEventSource<AnimationDataSetupEvent>*, BSTEventSink<AnimationDataSetupEvent>*);
extern void BSTEventSource_UnregisterSink_2(BSTEventSource<AnimationDataCleanupEvent>*,
                          BSTEventSink<AnimationDataCleanupEvent>*);
// Each free checks the initialization fence inline before calling Deallocate.
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
inline void FreeAnimationMemory(void* data)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(data, false);
}
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};
struct LoadedGraphData
{
    ~LoadedGraphData();
};
class BoundAnimationData;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefCount> class BSTSmartPointer;
typedef BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> BoundAnimationPtr;
extern void BSTScatterTableKernel_NoOpFunctor(const BSFixedString&, const BSFixedString&);
extern void BSTScatterTableKernel_NoOpFunctor_2(const BSFixedString&, BoundAnimationData* const&);
struct SubgraphClipData;
template <class K, class V> struct ClipTable;
extern void BSTScatterTableBase_dtor(ClipTable<SubgraphIdentifier, SubgraphClipData*>*);
extern void BSTScatterTableBase_dtor_2(ClipTable<BSFixedString, BoundAnimationData*>*);
extern void BSTScatterTableBase_dtor_3(ClipTable<BSFixedString, const LoadedGraphData*>*);
extern void BSTArray_Clear(BSTArray<BoundAnimationPtr, BSTArrayHeapAllocator>*, bool);
struct ReleaseEntry
{
    static __forceinline void apply(const BSFixedString& key, BSFixedString& value)
    {
        BSTScatterTableKernel_NoOpFunctor(key, value);
    }
    static __forceinline void apply(const BSFixedString& key, BoundAnimationData*& value)
    {
        BSTScatterTableKernel_NoOpFunctor_2(key, value);
    }
    static __forceinline void apply(const BSFixedString&, const LoadedGraphData*& value)
    {
        if (value)
        {
            const LoadedGraphData* old = value;
            old->~LoadedGraphData();
            FreeAnimationMemory(const_cast<LoadedGraphData*>(old));
        }
    }
    static __forceinline void apply(const SubgraphIdentifier&, SubgraphClipData*& value);
};
template <class K, class V> struct ClipTable
{
    struct Entry
    {
        K key;
        V value;
        Entry* next;
    };
    unsigned allocatorState, capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    __forceinline void erase(Entry* item, unsigned n)
    {
        while (n--)
        {
            if (item->next)
            {
                ReleaseEntry::apply(item->key, item->value);
                item->next = 0;
                item->~Entry();
            }
            ++item;
        }
    }
    __forceinline void clear(bool freeMemory = false)
    {
        if (entries)
        {
            erase(entries, capacity);
            if (freeMemory)
            {
                FreeAnimationMemory(entries);
                entries = 0;
                capacity = 0;
            }
        }
        else
        {
            capacity = 0;
        }
        freeCount = capacity;
        freeIndex = capacity;
    }
};
template <class K, class V> struct ClipMap
{
    void* hashPolicy;
    ClipTable<K, V> table;
};
struct SubgraphClipData
{
    BSFixedString RootBehaviorName;
    ClipMap<BSFixedString, BSFixedString> mAnimationToAnimationFilepath;
    struct BoundArray : BSTArray<BoundAnimationPtr, BSTArrayHeapAllocator>
    {
        ~BoundArray() { BSTArray_Clear(this, true); }
    } spBoundAnimHolderA;
    __forceinline void releaseMembers()
    {
        spBoundAnimHolderA.~BoundArray();
        mAnimationToAnimationFilepath.table.clear(true);
        RootBehaviorName.~BSFixedString();
    }
};
__forceinline void ReleaseEntry::apply(const SubgraphIdentifier&, SubgraphClipData*& value)
{
    if (value)
    {
        SubgraphClipData* p = value;
        p->releaseMembers();
        FreeAnimationMemory(p);
    }
}
class AnimationClipDataSingleton : public SingletonRegistration,
                                   public BSTEventSink<AnimationDataSetupEvent>,
                                   public BSTEventSink<AnimationDataCleanupEvent>
{
    ClipMap<BSFixedString, const LoadedGraphData*> mClipGeneratorData;
    ClipMap<BSFixedString, BoundAnimationData*> mAnimationOffsetData;
    ClipMap<SubgraphIdentifier, SubgraphClipData*> mSubgraphData;

  public:
    virtual ~AnimationClipDataSingleton();
    virtual int ProcessEvent(const AnimationDataSetupEvent&, void*);
    virtual int ProcessEvent(const AnimationDataCleanupEvent&, void*);
};
// src: PC_PDB_2019 0x14160e390
AnimationClipDataSingleton::~AnimationClipDataSingleton()
{
    if (DAT_1458cec78)
        BSTEventSource_UnregisterSink(&DAT_1458cec78->source, this);
    if (DAT_1458cec80)
        BSTEventSource_UnregisterSink_2(&DAT_1458cec80->source, this);
    mClipGeneratorData.table.clear();
    mSubgraphData.table.clear();
    mAnimationOffsetData.table.clear();
    BSTScatterTableBase_dtor(&mSubgraphData.table);
    BSTScatterTableBase_dtor_2(&mAnimationOffsetData.table);
    BSTScatterTableBase_dtor_3(&mClipGeneratorData.table);
}
