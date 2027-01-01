#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstscattertable.h"

// A set is a scatter table whose entries have the key only.
template <class T, class U>
struct BSTSetKeyValuePolicy {
    typedef const T &KeyArgType;
    typedef const T &KeyRetType;
    typedef const T &ValueArgType;
    typedef const T &ValueRetType;

    BSTSetKeyValuePolicy(const T &arKey, const T &) : Item(arKey) {}
    BSTSetKeyValuePolicy(const BSTSetKeyValuePolicy &arRhs) : Item(arRhs.Item) {}
    ~BSTSetKeyValuePolicy() {}

    const T &QKey() const { return Item; }
    const T &QValue() const { return Item; }
    void SetValue(const T &) {}
    void Set(const T &arKey, const T &) { Item = arKey; }
    void Set(const BSTSetKeyValuePolicy &arRhs) { Item = arRhs.Item; }

private:
    T Item;
};

template <class T, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits {
    typedef T ElemType;
    typedef BSTScatterTable<T, T, BSTSetKeyValuePolicy, HashPolicy, Allocator, 8> MapType;
};

template <class SetTraits>
class BSTSetBase : public SetTraits, protected SetTraits::MapType {
public:
    typedef typename SetTraits::MapType BaseType;
    typedef typename SetTraits::ElemType ElemType;

    BSTSetBase() {}
    BSTSetBase(unsigned int auiSize) : BaseType(auiSize) {}
    BSTSetBase(const BSTSetBase &arSource) { arSource.CopyTo(*this); }
    ~BSTSetBase() {}

    bool GetIsElement(const ElemType &arElem) const {
        ElemType Elem;
        return BaseType::GetAtImpl(arElem, Elem);
    }
    bool AddElement(const ElemType &arElem) { return BaseType::SetAtImpl(arElem, arElem); }
    bool AddElementUnique(const ElemType &arElem) { return BaseType::SetAtIfNotPresentImpl(arElem, arElem); }
    bool RemoveElement(const ElemType &arElem) { return BaseType::RemoveImpl(arElem); }
    void Clear(bool abFreeMemory = BaseType::bFreeMemoryOnClearC) { BaseType::ClearImpl(abFreeMemory); }
    unsigned int QSize() const { return BaseType::QSizeImpl(); }

    template <class Functor>
    void ForEach(Functor &arFunctor) const {
        SetForEachShimFunctor<Functor> Shim(arFunctor);
        BaseType::ForEachImpl(Shim);
    }

    template <class Functor>
    void ForEach(const Functor &arFunctor) const {
        BaseType::ForEachImpl(SetForEachConstShimFunctor<Functor>(arFunctor));
    }

    template <class TargetTraits>
    void CopyTo(BSTSetBase<TargetTraits> &arTarget) const {
        if (static_cast<const void *>(this) != &arTarget) {
            arTarget.Clear(false);
            ForEach(CopyValues<TargetTraits>(arTarget));
        }
    }

    void Swap(BSTSetBase &arOther) { BaseType::SwapImpl(*static_cast<BaseType *>(&arOther)); }

private:
    const BSTSetBase &operator=(const BSTSetBase &);

public:
    template <class Functor>
    class SetForEachShimFunctor {
    public:
        SetForEachShimFunctor(Functor &arFunctor) : rFunctor(arFunctor) {}

        BSContainer::ForEachResult operator()(const ElemType &arElem, const ElemType &) { return rFunctor(arElem); }

    private:
        SetForEachShimFunctor &operator=(const SetForEachShimFunctor &);

        Functor &rFunctor;
    };

    template <class Functor>
    class SetForEachConstShimFunctor {
    public:
        SetForEachConstShimFunctor(const Functor &arFunctor) : rFunctor(arFunctor) {}

        BSContainer::ForEachResult operator()(const ElemType &arElem, const ElemType &) const { return rFunctor(arElem); }

    private:
        SetForEachConstShimFunctor &operator=(const SetForEachConstShimFunctor &);

        const Functor &rFunctor;
    };

    template <class TargetTraits>
    struct CopyValues {
        typedef BSTSetBase<TargetTraits> TargetType;

        CopyValues(TargetType &arTarget) : rTarget(arTarget) {}

        BSContainer::ForEachResult operator()(const ElemType &aValue) const {
            rTarget.AddElement(aValue);
            return BSContainer::Continue;
        }

    private:
        CopyValues();
        const CopyValues &operator=(const CopyValues &);

        TargetType &rTarget;
    };
};

template <class T, template <class> class HashPolicy = BSTScatterTableDefaultHashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<T, HashPolicy, BSTScatterTableHeapAllocator> > {
public:
    typedef BSTSetBase<BSTSetTraits<T, HashPolicy, ::BSTScatterTableHeapAllocator> > BaseType;

    BSTSet() {}
    BSTSet(unsigned int auiSize) : BaseType(auiSize) {}
};
