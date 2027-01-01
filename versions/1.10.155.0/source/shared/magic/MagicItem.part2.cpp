#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140078740
// MagicItem::RemoveEffect   magicitem.cpp:618
namespace f4m_140078740 {
class Effect
{
public:
    bool EffectItem_IsHostile() const;
};

class EffectItem : public Effect
{
};

class EffectSetting;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiRemaining = size - auiIndex - auiCount;
        uint32_t uiMove = (uiRemaining < auiCount) ? uiRemaining : auiCount;
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arFunctor(*it) != BSContainer::FER_CONTINUE)
                return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }
};

template <class T>
class FindFunctorRoot
{
public:
    virtual ~FindFunctorRoot() {}
    virtual BSContainer::ForEachResult operator()(T aItem);
    virtual bool Matches(T aItem) = 0;

    struct Result
    {
        uint32_t uiFoundIndex;
        uint32_t uiUnused;
    };
    FindFunctorRoot() : kResult() {}
    Result kResult;
};

template <class T>
class FindFunctorBase : public FindFunctorRoot<T>
{
public:
    FindFunctorBase() : uiCurrentIndex(0) { this->kResult.uiFoundIndex = 0xFFFFFFFF; }
    virtual ~FindFunctorBase() {}

    uint32_t uiCurrentIndex;
};

class FindEqualsFunctor : public FindFunctorBase<EffectItem*>
{
public:
    FindEqualsFunctor(EffectItem* apTarget) : pTarget(apTarget) {}
    virtual ~FindEqualsFunctor() {}
    virtual bool Matches(EffectItem* apItem);

    EffectItem* pTarget;
};

class MagicItem
{
public:
    void RemoveEffect(EffectItem* apEffect);

    uint8_t pad00[0x98];
    BSTArray<EffectItem*> listOfEffects;
    int iHostileCount;
    EffectSetting* pAVEffectSetting;
};

// src: PC_PDB_2019 0x140078740
void MagicItem::RemoveEffect(EffectItem* apEffect)
{
    FindEqualsFunctor findItem(apEffect);
    listOfEffects.ForEach(findItem);
    uint32_t uiIndex = findItem.kResult.uiFoundIndex;
    if (uiIndex < listOfEffects.size)
    {
        BSTArray<EffectItem*>& rList = listOfEffects;
        rList.RemoveFast(uiIndex);
        if (apEffect->EffectItem_IsHostile())
            --iHostileCount;
    }
    pAVEffectSetting = 0;
}
}   // namespace f4m_140078740

// @f4 0x140079080
// MagicItem::GetCostliestEffect   magicitem.cpp:873
namespace f4m_140079080 {
class EffectItem;
namespace MagicSystem { enum Delivery { DELIVERY_SELF = 0 }; }

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arFunctor(*it) != BSContainer::FER_CONTINUE)
                return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }
};

template <class T>
class FunctorRoot
{
public:
    virtual ~FunctorRoot() {}
    virtual BSContainer::ForEachResult operator()(T aItem) = 0;

    struct Result
    {
        int32_t iValue;
        uint32_t uiUnused;
    };
    FunctorRoot() : kResult() {}
    Result kResult;
};

class GetCostliestEffectFunctor : public FunctorRoot<EffectItem*>
{
public:
    GetCostliestEffectFunctor(MagicSystem::Delivery aeDelivery, bool abAreaOnly)
        : pCostliest(0), iHighestCost(-1), eDelivery(aeDelivery), bAreaOnly(abAreaOnly) {}
    virtual ~GetCostliestEffectFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apItem);

    EffectItem* pCostliest;
    int32_t iHighestCost;
    MagicSystem::Delivery eDelivery;
    bool bAreaOnly;
};

class MagicItem
{
public:
    EffectItem* GetCostliestEffect(MagicSystem::Delivery aeDelivery, bool abAreaOnly) const;

    uint8_t pad00[0x98];
    BSTArray<EffectItem*> listOfEffects;
};

// src: PC_PDB_2019 0x140079080
EffectItem* MagicItem::GetCostliestEffect(MagicSystem::Delivery aeDelivery, bool abAreaOnly) const
{
    GetCostliestEffectFunctor findHighestCost(aeDelivery, abAreaOnly);
    listOfEffects.ForEach(findHighestCost);
    return findHighestCost.pCostliest;
}
}   // namespace f4m_140079080

// @f4 0x1400791e0
// MagicItem::GetLongestDuration   magicitem.cpp:968
namespace f4m_1400791e0 {
class EffectItem;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arFunctor(*it) != BSContainer::FER_CONTINUE)
                return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }
};

template <class T>
class FunctorRoot
{
public:
    virtual ~FunctorRoot() {}
    virtual BSContainer::ForEachResult operator()(T aItem) = 0;

    struct Result
    {
        int32_t iValue;
        uint32_t uiUnused;
    };
    FunctorRoot() : kResult() {}
    Result kResult;
};

class LongestDurationFunctor : public FunctorRoot<EffectItem*>
{
public:
    virtual ~LongestDurationFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apItem);
};

class MagicItem
{
public:
    int GetLongestDuration() const;

    uint8_t pad00[0x98];
    BSTArray<EffectItem*> listOfEffects;
};

// src: PC_PDB_2019 0x1400791e0
int MagicItem::GetLongestDuration() const
{
    LongestDurationFunctor functor;
    listOfEffects.ForEach(functor);
    return functor.kResult.iValue;
}
}   // namespace f4m_1400791e0

// @f4 0x140079270
// MagicItem::GetLargestArea   magicitem.cpp:996
namespace f4m_140079270 {
class EffectItem;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arFunctor(*it) != BSContainer::FER_CONTINUE)
                return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }
};

template <class T>
class FunctorRoot
{
public:
    virtual ~FunctorRoot() {}
    virtual BSContainer::ForEachResult operator()(T aItem) = 0;

    struct Result
    {
        int32_t iValue;
        uint32_t uiUnused;
    };
    FunctorRoot() : kResult() {}
    Result kResult;
};

class LargestAreaFunctor : public FunctorRoot<EffectItem*>
{
public:
    virtual ~LargestAreaFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apItem);
};

class MagicItem
{
public:
    int GetLargestArea() const;

    uint8_t pad00[0x98];
    BSTArray<EffectItem*> listOfEffects;
};

// src: PC_PDB_2019 0x140079270
int MagicItem::GetLargestArea() const
{
    LargestAreaFunctor functor;
    listOfEffects.ForEach(functor);
    return functor.kResult.iValue;
}
}   // namespace f4m_140079270

// @f4 0x140079300
// MagicItem::GetEffectItemIndex   magicitem.cpp:884
namespace f4m_140079300 {
class EffectItem;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arFunctor(*it) != BSContainer::FER_CONTINUE)
                return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }
};

template <class T>
class FindFunctorRoot
{
public:
    virtual ~FindFunctorRoot() {}
    virtual BSContainer::ForEachResult operator()(T aItem);
    virtual bool Matches(T aItem) = 0;

    struct Result
    {
        uint32_t uiFoundIndex;
        uint32_t uiUnused;
    };
    FindFunctorRoot() : kResult() {}
    Result kResult;
};

template <class T>
class FindFunctorBase : public FindFunctorRoot<T>
{
public:
    FindFunctorBase() : uiCurrentIndex(0) { this->kResult.uiFoundIndex = 0xFFFFFFFF; }
    virtual ~FindFunctorBase() {}

    uint32_t uiCurrentIndex;
};

class FindEqualsFunctor : public FindFunctorBase<EffectItem*>
{
public:
    FindEqualsFunctor(EffectItem* apTarget) : pTarget(apTarget) {}
    virtual ~FindEqualsFunctor() {}
    virtual bool Matches(EffectItem* apItem);

    EffectItem* pTarget;
};

class MagicItem
{
public:
    unsigned int GetEffectItemIndex(EffectItem* apEffect) const;

    uint8_t pad00[0x98];
    BSTArray<EffectItem*> listOfEffects;
};

// src: PC_PDB_2019 0x140079300
unsigned int MagicItem::GetEffectItemIndex(EffectItem* apEffect) const
{
    FindEqualsFunctor findItem(apEffect);
    listOfEffects.ForEach(findItem);
    return findItem.kResult.uiFoundIndex;
}
}   // namespace f4m_140079300

// @f4 0x14007a0e0
// AnimationSystemUtils::TESModelAndAnimationHandles::TESModelAndAnimationHandles   animationsystemfileloadutils.h:63
namespace f4m_14007a0e0 {
enum IO_TASK_PRIORITY
{
};

// src: PC_PDB_2019 (QueuedFile, reduced: an IOTask, 0x60 bytes)
class QueuedFile
{
public:
    virtual ~QueuedFile();

    char unk08[0x60 - 0x08];
};

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::IEntryDB)
    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();
        };
    };

    template <class Traits>
    class EntryDB;
}

namespace BSModelDB
{
    struct DBTraits;
}

// src: PC_PDB_2019 (BSQueuedResourceCollectionBase, reduced)
class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);
    virtual ~BSQueuedResourceCollectionBase();

    char unk68[0x88 - 0x68];
};

// src: PC_PDB_2019 (BSTSmallArray allocator: inline storage for N handles, the top bit marks it local)
template <class T, unsigned int N>
struct BSTSmallArrayHeapAllocator
{
    BSTSmallArrayHeapAllocator() : uiCapacityAndLocal(0x80000000) {}

    unsigned int uiCapacityAndLocal;
    union
    {
        T* pHeap;
        char cLocal[N * sizeof(T)];
    };
};

// BSTArrayBase::BSTArrayBase (out of line; the shared header declares no constructor)
void BSTArrayBase_ctor(BSTArrayBase* apArray);

// src: PC_PDB_2019 (BSTSmallArray<T,N>: inline storage for N elements, then the element count)
template <class T, unsigned int N>
struct BSTSmallArray : BSTSmallArrayHeapAllocator<T, N>
{
    BSTSmallArray() { BSTArrayBase_ctor(&Base); }

    BSTArrayBase Base;
};

// src: PC_PDB_2019 (BSQueuedResourceCollection<T,N>, reduced)
template <class DB, unsigned int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    struct Handle
    {
        void* pEntry;
        void* pData;
        unsigned int uiID;
    };

    BSQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : BSQueuedResourceCollectionBase(aePriority, apParent, true)
    {
    }
    virtual ~BSQueuedResourceCollection();

    BSTSmallArray<Handle, N> Handles;  // 88
};

// src: PC_PDB_2019 (TESModelDB::TESQueuedHandles)
class TESModelDB
{
public:
    class TESQueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>
    {
    public:
        TESQueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
            : BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>(aePriority, apParent), iIndex(-1)
        {
        }
        virtual ~TESQueuedHandles();

        int iIndex;  // c8
    };
};

namespace AnimationSystemUtils
{
    // src: PC_PDB_2019 (AnimationSystemUtils::TESModelAndAnimationHandles)
    class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles
    {
    public:
        typedef void function(void* apArg);

        TESModelAndAnimationHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
        virtual ~TESModelAndAnimationHandles();

        void* pArg;           // d0
        function* pCallback;  // d8
    };

    // src: PC_PDB_2019 0x14007a0e0
    TESModelAndAnimationHandles::TESModelAndAnimationHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : TESModelDB::TESQueuedHandles(aePriority, apParent), pArg(0), pCallback(0)
    {
    }
}
}   // namespace f4m_14007a0e0
