#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSTArray.h"


// 1.10.163: 0x1412f4350
namespace f4m_1412f4350 {
// src: PC_PDB_2019 (BSTTuple, BSTArrayIterator, BSTArray::RemoveAt/RemoveFast/begin/end take and return the iterator by value)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;     // 00
    T2 second;    // 08
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T* operator->() const { return pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }

    T* pItem;    // 00
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = (uint32_t)(aIter.pItem - (T*)this->data);
        uint32_t uiMove = size - uiIndex - 1;
        uiMove = uiMove < 1 ? uiMove : 1;
        MoveItems(this->data, uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        return iterator(!size ? 0 : (T*)this->data + uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = (uint32_t)(aIter.pItem - (T*)this->data);
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        return iterator(!size ? 0 : (T*)this->data + uiIndex);
    }
};

class TESForm;

// Removes every tuple whose key is akKey; abFast swaps the last element in instead of keeping the order.
void FUN_1412f4350(BSTArray<BSTTuple<TESForm*, uint64_t> >& arArray, TESForm* const& arKey, bool abFast)
{
    BSTArray<BSTTuple<TESForm*, uint64_t> >::iterator it = arArray.begin();
    // the condition's second operand is always true; its && makes the end() temporary a conditionally destroyed one
    while (it != arArray.end() && true)
    {
        if (it->first == arKey)
        {
            if (abFast)
                it = arArray.RemoveFast(it);
            else
                it = arArray.RemoveAt(it);
        }
        else
            ++it;
    }
}
}   // namespace f4m_1412f4350

// 1.10.163: 0x1412f44a0
namespace f4m_1412f44a0 {
// src: PC_PDB_2019 (BSTTuple, BSTArrayIterator, BSTArray::RemoveAt/RemoveFast/begin/end take and return the iterator by value)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;     // 00
    T2 second;    // 08
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T* operator->() const { return pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }

    T* pItem;    // 00
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = (uint32_t)(aIter.pItem - (T*)this->data);
        uint32_t uiMove = size - uiIndex - 1;
        uiMove = uiMove < 1 ? uiMove : 1;
        MoveItems(this->data, uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        return iterator(!size ? 0 : (T*)this->data + uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = (uint32_t)(aIter.pItem - (T*)this->data);
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        return iterator(!size ? 0 : (T*)this->data + uiIndex);
    }
};

class TESForm;

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}


namespace GameScript
{
	namespace
	{
		// 0x28 bytes; only PassesFilter is called here
		class HitFilter
		{
		public:
			bool FUN_1412ec830(unsigned __int64 auiTargetID, const TESForm* apSource, const TESForm* apProjectile, bool abPowerAttack,
				bool abSneakAttack, bool abBashAttack, bool abHitBlocked, const bool& arbExtra) const;   // PassesFilter

			unsigned __int64 auiData[5];
		};
	}
}

// the inlined lambda (by-reference captures): [&](const HitFilter& akFilter) { bool bFound = akFilter.PassesFilter(...); rbFound = bFound; return bFound; }
struct Lambda_1412f44a0
{
	bool& rbFound;
	const unsigned __int64& ruiTargetID;
	const TESForm* const& rpSource;
	const TESForm* const& rpProjectile;
	const bool& rbPowerAttack;
	const bool& rbSneakAttack;
	const bool& rbBashAttack;
	const bool& rbHitBlocked;
	const bool& rbExtra;

	bool operator()(const GameScript::HitFilter& akFilter) const
	{
		bool bFound = akFilter.FUN_1412ec830(ruiTargetID, rpSource, rpProjectile, rbPowerAttack, rbSneakAttack, rbBashAttack, rbHitBlocked, rbExtra);
		rbFound = bFound;
		return bFound;
	}
};

// Removes the first element the functor accepts (BSContainer::ForEachResult loop flag); abFast swaps the last element in instead of keeping the order.
void FUN_1412f44a0(BSTArray<GameScript::HitFilter>& arArray, const Lambda_1412f44a0& aFunctor, bool abFast)
{
	BSTArray<GameScript::HitFilter>::iterator it = arArray.begin();
	BSContainer::ForEachResult eResult = BSContainer::kContinue;
	while (it != arArray.end() && eResult == BSContainer::kContinue)
	{
		bool bRemove = aFunctor(*it.pItem);
		eResult = bRemove ? BSContainer::kStop : BSContainer::kContinue;
		if (bRemove)
		{
			if (abFast)
				it = arArray.RemoveFast(it);
			else
				it = arArray.RemoveAt(it);
		}
		else
			++it;
	}
}
}   // namespace f4m_1412f44a0

// 1.10.163: 0x1412f46a0
namespace f4m_1412f46a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast);
};

namespace GameScript
{
    namespace
    {
        // One hit filter: the object it was registered for first (40 bytes; the rest is the filter).
        struct HitFilter
        {
            bool operator==(const HitFilter& arOther) const
            {
                return uiObject == arOther.uiObject && uiFilter08 == arOther.uiFilter08 && uiFilter0C == arOther.uiFilter0C
                    && uiFilter10 == arOther.uiFilter10 && uiFilter14 == arOther.uiFilter14 && uiFilter18 == arOther.uiFilter18
                    && uiFilter1C == arOther.uiFilter1C && bFilter20 == arOther.bFilter20;
            }

            unsigned __int64 uiObject;
            unsigned int uiFilter08;
            unsigned int uiFilter0C;
            unsigned int uiFilter10;
            unsigned int uiFilter14;
            unsigned int uiFilter18;
            unsigned int uiFilter1C;
            bool bFilter20;
        };
    }
}

using GameScript::HitFilter;

// The functor (a lambda in the source) that finds and removes the first hit filter equal to a given one.
class EqualHitFilterFinder
{
public:
    BSContainer::ForEachResult operator()(const HitFilter& arFilter, bool& rbRemove) const
    {
        const bool bEqual = arFilter == rFilter;
        rbRemove = bEqual;
        return bEqual ? BSContainer::Stop : BSContainer::Continue;
    }

    const HitFilter& rFilter;
};

// The hit filters of a script event registration.
struct HitFilterArray : public BSTArray<HitFilter>
{
    void FUN_1412f46a0(const EqualHitFilterFinder& aFunctor, bool abRemoveFast);
};

// The array's ConditionalRemove with that functor: removes the filters it marks, until it stops.
// src: reasoned 0x1412f46a0 (no symbol: a BSTArray ConditionalRemove instance; the type names are PC_PDB_2019)
void HitFilterArray::FUN_1412f46a0(const EqualHitFilterFinder& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<HitFilter> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}
}   // namespace f4m_1412f46a0

// 1.10.163: 0x1412f48a0
namespace f4m_1412f48a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast);
};

namespace GameScript
{
    namespace
    {
        // One hit filter: the object it was registered for first (40 bytes; the rest is the filter).
        struct HitFilter
        {
            unsigned __int64 uiObject;
            char cFilter08[0x20];
        };
    }
}

using GameScript::HitFilter;

// The functor (a lambda in the source) that marks the hit filters registered for an object.
class ObjectHitFilterMatcher
{
public:
    BSContainer::ForEachResult operator()(const HitFilter& arFilter, bool& rbRemove) const
    {
        rbRemove = arFilter.uiObject == uiObject;
        return BSContainer::Continue;
    }

    unsigned __int64 uiObject;
};

// The hit filters of a script event registration.
struct HitFilterArray : public BSTArray<HitFilter>
{
    void FUN_1412f48a0(const ObjectHitFilterMatcher& aFunctor, bool abRemoveFast);
};

// The array's ConditionalRemove with that functor: removes the filters it marks, until it stops.
// src: reasoned 0x1412f48a0 (no symbol: a BSTArray ConditionalRemove instance; the type names are PC_PDB_2019)
void HitFilterArray::FUN_1412f48a0(const ObjectHitFilterMatcher& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<HitFilter> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}
}   // namespace f4m_1412f48a0

// 1.10.163: 0x1412f4a60
namespace f4m_1412f4a60 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast);
};

class TESObjectREFR;
class EffectSetting;

namespace BSScript
{
    struct IObjectHandlePolicy;
}

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 (MagicEffectApplyFilter, 16 bytes)
        class MagicEffectApplyFilter
        {
        public:
            bool PassesFilter(const TESObjectREFR& arTarget, const EffectSetting* apEffect, const BSScript::IObjectHandlePolicy& arPolicy) const;

            char cData[0x10];
        };
    }
}

using GameScript::MagicEffectApplyFilter;

// The functor (a lambda in the source) that finds and removes the first filter the effect passes.
class FirstPassingFilterFinder
{
public:
    BSContainer::ForEachResult operator()(const MagicEffectApplyFilter& arFilter, bool& rbRemove) const
    {
        const bool bPassed = arFilter.PassesFilter(rTarget, rpEffect, rPolicy);
        rbPassed = bPassed;
        rbRemove = bPassed;
        return bPassed ? BSContainer::Stop : BSContainer::Continue;
    }

    bool& rbPassed;
    const TESObjectREFR& rTarget;
    const EffectSetting*& rpEffect;
    const BSScript::IObjectHandlePolicy& rPolicy;
};

// The magic effect apply filters of a script event registration.
struct MagicEffectApplyFilterArray : public BSTArray<MagicEffectApplyFilter>
{
    void FUN_1412f4a60(const FirstPassingFilterFinder& aFunctor, bool abRemoveFast);
};

// The array's ConditionalRemove with that functor: removes the filters it marks, until it stops.
// src: reasoned 0x1412f4a60 (no symbol: a BSTArray ConditionalRemove instance; the callee and type names are PC_PDB_2019)
void MagicEffectApplyFilterArray::FUN_1412f4a60(const FirstPassingFilterFinder& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<MagicEffectApplyFilter> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}
}   // namespace f4m_1412f4a60

// 1.10.163: 0x1412f4bf0
namespace f4m_1412f4bf0 {
struct Entry_1412f4bf0
{
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t pad0d[3];

    bool operator==(const Entry_1412f4bf0& aRhs) const
    {
        return unk00 == aRhs.unk00 && unk08 == aRhs.unk08 && unk0c == aRhs.unk0c;
    }
};

struct RemoveFunctor_1412f4bf0
{
    const Entry_1412f4bf0* pTarget;

    bool operator()(const Entry_1412f4bf0& aItem, int& aeContinue) const
    {
        bool bMatch = (aItem == *pTarget);
        aeContinue = bMatch ? 0 : 1;
        return bMatch;
    }
};

struct BSTArrayHeapAllocator_1412f4bf0
{
    void* pData;
    uint32_t uiCapacity;

    void* QBuffer() { return pData; }
};

template <class T>
class BSTArray_1412f4bf0 : public BSTArrayHeapAllocator_1412f4bf0, public BSTArrayBase
{
public:
    struct iterator
    {
        T* pCur;
        iterator(T* ap) : pCur(ap) {}
        ~iterator() {}
        bool operator!=(const iterator& aRhs) const { return pCur != aRhs.pCur; }
        T& operator*() const { return *pCur; }
        iterator& operator++() { ++pCur; return *this; }
    };

    uint32_t QSize() const { return size; }

    iterator begin()
    {
        if (!QSize())
            return iterator(0);
        return iterator(static_cast<T*>(QBuffer()));
    }

    iterator end()
    {
        T* pEnd;
        if (!size)
            pEnd = 0;
        else
            pEnd = static_cast<T*>(QBuffer()) + size;
        return iterator(pEnd);
    }

    iterator RemoveFast(iterator aIt)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIt.pCur - static_cast<T*>(QBuffer()));
        uint32_t uiMove = 1;
        uint32_t uiTail = size - uiIndex - 1;
        if (uiTail < uiMove)
            uiMove = uiTail;
        MoveItems(QBuffer(), uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        if (!size)
            return iterator(0);
        return iterator(static_cast<T*>(QBuffer()) + uiIndex);
    }

    iterator Remove(iterator aIt)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIt.pCur - static_cast<T*>(QBuffer()));
        if (size == 1)
        {
            if (QBuffer())
                size = 0;
        }
        else
        {
            MoveItems(QBuffer(), uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        if (!size)
            return iterator(0);
        return iterator(static_cast<T*>(QBuffer()) + uiIndex);
    }

    void FUN_1412f4bf0(const RemoveFunctor_1412f4bf0& aFunctor, bool abFastRemove);
};

// src: reasoned name (BSTArray::ConditionalRemove)
void BSTArray_1412f4bf0<Entry_1412f4bf0>::FUN_1412f4bf0(const RemoveFunctor_1412f4bf0& aFunctor, bool abFastRemove)
{
    iterator it = begin();
    int eContinue = 1;
    while (it != end() && eContinue == 1)
    {
        if (aFunctor(*it, eContinue))
        {
            if (abFastRemove)
            {
                it = RemoveFast(it);
            }
            else
            {
                it = Remove(it);
            }
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace f4m_1412f4bf0
