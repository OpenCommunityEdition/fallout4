#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <float.h>
#include "hkPlanarPrelude.h"

// @f4 0x14161b780
// BShkbAnimationGraph::BShkbAnimationGraph   bshkbanimationgraph.cpp:623
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14161b790 {
#define BSTARRAY_SPECIAL_MEMBERS

// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The allocator of a BSTSmallArray: the items live in the local buffer while the top bit of the capacity is set.
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000) {}

    unsigned int uiCapacity;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[SIZE];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Event>
class BSTEventSink;

// src: modding community (member names)
template <class Event>
class BSTEventSource
{
public:
    BSTEventSource() : lock(), notifying(false) {}

    InitializedSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;
};

class BSIRagdollDriver
{
public:
    virtual ~BSIRagdollDriver();
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}

    T* m_pObject;
};

class BSFixedString
{
public:
    BSFixedString();

    const char* pString;
};

// Havok's character instance (0xD8 bytes); only its constructor is used here.
class hkbCharacter
{
public:
    hkbCharacter();

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
};

class BSAnimationDBData;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
class BSMovementDataChangedEvent;
class BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class BSFlattenedBoneRef;
class BShkNonTransformController;
class BSBoneLODSetting;
class hkbEventPayload : public hkReferencedObject
{
};

class hkbBehaviorGraph : public hkReferencedObject
{
};

class hkbGeneratorOutput;
class NiAVObject;
class BShkbAnimationGraphSwapData;
class bhkWorld;

namespace BShkbHkxDB
{
    struct DBTraits;
    struct ProjectDBData;
}

namespace BSResource
{
    template <class T_TRAITS>
    class EntryDB;

    template <class T_TRAITS, class T_DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T_DATA, class T_ARGS>
    class Entry;

    template <class T_ENTRY, class T_DB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}

        T_ENTRY* pEntry;
    };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> AnimationDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, AnimationDB>::CArgs> AnimationDBEntry;

class BShkbAnimationGraph : public BSIntrusiveRefCounted,
                            public BSIRagdollDriver,
                            public BSTEventSource<BSActiveGraphIfInactiveEvent>,
                            public BSTEventSource<BSAnimationGraphEvent>,
                            public BSTEventSource<BSMovementDataChangedEvent>,
                            public BSTEventSource<BSSubGraphActivationUpdate>,
                            public BSTEventSource<BSTransformDeltaEvent>
{
public:
    struct PushediStateInfo
    {
        void* unk00;
        void* unk08;
    };

    struct PushedSpeedContourInfo
    {
        void* unk00;
        void* unk08;
        void* unk10;
    };

    BShkbAnimationGraph(unsigned __int64 auiHolderID, bool abSetupBoneLOD);
    virtual ~BShkbAnimationGraph();

    hkbCharacter CharacterInstance;
    BSTArray<BSFlattenedBoneRef> BoneMappingA;
    BSTArray<BShkNonTransformController*> NonTransControllerA;
    BSTArray<BSBoneLODSetting> BoneLODA;
    BSTSmallArray<hkRefPtr<hkbEventPayload>, 1> LoadedEventPayloadA;
    BSTSmallArray<BSTTuple<int, PushediStateInfo>, 1> iStateQueueA;
    BSTSmallArray<PushedSpeedContourInfo, 1> SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2];
    InitializedSpinLock SwapDataLock;
    BSFixedString ProjectName;
    BSResource::RHandleType<AnimationDBEntry, AnimationDB> ProjectHandle;
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
    unsigned __int64 uiHolderID;
    NiPointer<NiAVObject> spSkeletonRoot;
    hkbGeneratorOutput* pOutput;
    hkbGeneratorOutput* pLastOutput;
    BShkbAnimationGraphSwapData* pSwapData;
    float fTimestep;
    float fCurrentOutputWeight;
    float fPreviousOutputWeight;
    bhkWorld* pPhysicsWorld;
    unsigned short usNumBones;
    bool bDirtyNonTransTargets;
    bool bIsInLoad;
    bool bIsInActivate;
    bool bUpdate;
    bool bGenerate;
    bool bUseBoneLOD;
    bool bControlsGamebryoAnimation;
    bool bFootIKEnabled;
    bool bQueuedRelinkGlobalTransitions;
};

// src: PC_PDB_2019 0x14161b790
BShkbAnimationGraph::BShkbAnimationGraph(unsigned __int64 auiHolderID, bool abSetupBoneLOD)
    : SwapDataLock(),
      pProjectDBData(0),
      uiHolderID(auiHolderID),
      pOutput(0),
      pLastOutput(0),
      pSwapData(0),
      fTimestep(0.0f),
      fCurrentOutputWeight(0.0f),
      fPreviousOutputWeight(0.0f),
      pPhysicsWorld(0),
      usNumBones(0),
      bDirtyNonTransTargets(false),
      bIsInLoad(false),
      bIsInActivate(false),
      bUpdate(false),
      bGenerate(false),
      bUseBoneLOD(abSetupBoneLOD),
      bControlsGamebryoAnimation(false),
      bFootIKEnabled(false),
      bQueuedRelinkGlobalTransitions(false)
{
    for (int i = 0; i < 2; ++i)
        fInterpolationTimeOffsetA[i] = -FLT_MAX;
}
}   // namespace f4m_14161b790
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14162fba0
// BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>::BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>   bstarray.inl:102
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14162fbb0 {
// The shared header's own switch: it declares the array base's constructor and the allocator functor's virtual
// destructor and const members, which the game's code uses.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14162fbb0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

class ScrapHeap;

// src: PDB 1.10.155 (members, the constructor, QAllocSize and QBuffer; the constructor and QBuffer with the bodies of
// the game's own copies 0x140013d30 and 0x140036310); a private stand-in until include/ has it
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    unsigned int QAllocSize() const { return uiAllocSize; }
    const void* QBuffer() const { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PDB 1.10.155 (member, the constructor, comparison, dereference and increment)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    const T* pCurrent;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the copy constructor, QAllocSize, begin, end,
// Add, ConstructItems and InitialReserve with their parameters); the inline members with their bodies as the template
// defines them, ConstructItems declared (the game calls it); an empty array gives null iterators, as the game's own
// copies of begin and end do (0x140709390, 0x1407093b0); InitialReserve after the game's own copy 0x140014730
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray(const BSTArray& aCopy);

    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    BSTArrayConstIterator<T> begin() const
    {
        if (!size)
            return BSTArrayConstIterator<T>(0);
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->QBuffer()));
    }

    BSTArrayConstIterator<T> end() const
    {
        if (!size)
            return BSTArrayConstIterator<T>(0);
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->QBuffer()) + size);
    }

    unsigned int Add(const T& aValue)
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
        if (index != 0xFFFFFFFF)
            ConstructItems<const T&>(index, 1, aValue);
        return index;
    }

private:
    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0);

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }
};

// src: PDB 1.10.155 (the size, 0xFC; the members are not used here); a private stand-in until include/ has it
namespace BShkbUtils
{
struct SavedLookAtModifierBoneData
{
    float unknown000[0x3F];
};
}

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element. A copy of the given array: room for all of
// its items is reserved, then each item is added in turn.
template <>
BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>::BSTArray(const BSTArray& aCopy)
{
    InitialReserve(aCopy.size);
    for (const BShkbUtils::SavedLookAtModifierBoneData& item : aCopy)
        Add(item);
}
}   // namespace f4m_14162fbb0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
