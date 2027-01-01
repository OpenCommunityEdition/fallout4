#pragma once
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_array.h"

namespace Scaleform { class MemoryHeap; struct ArrayDefaultPolicy; template <class T, class U> struct Pair; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class AbsoluteIndex; class ArrayBase; class CheckResult; class GlobalSlotIndex; class Object; class StringManager; class VM; class Value; template <class T> class VectorBase; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl { class CompareAsNumberInd; class CompareAsStringInd; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace Impl {

// Calls the function of a sort: less than 0 when a comes before b.
int CompareFunct(VM &vm, const Value &func, const Value &a, const Value &b);

class CompareAsNumberInd {
public:
    typedef Pair<double, unsigned long> DataType;
    typedef double KeyType;
    CompareAsNumberInd(bool desc) : Desc(desc) { }
    bool operator()(const DataType &a, const DataType &b) const { return Desc ? a.First > b.First : a.First < b.First; }
    bool Equal(const DataType &a, const DataType &b) const { return a.First == b.First; }
private:
    CompareAsNumberInd &operator=(const CompareAsNumberInd &);
    const bool Desc;
};

class CompareAsStringInd {
public:
    typedef Pair<ASString, unsigned long> DataType;
    typedef ASString KeyType;
    CompareAsStringInd(bool desc, bool caseInsensitive, bool useLocale)
        : Desc(desc), CaseInsensitive(caseInsensitive), UseLocale(useLocale) {

    }
    bool operator()(const DataType &a, const DataType &b) const { return Compare(a.First, b.First) < 0; }
    bool Equal(const DataType &a, const DataType &b) const { return Compare(a.First, b.First) == 0; }
private:
    CompareAsStringInd &operator=(const CompareAsStringInd &);
    int Compare(const ASString &, const ASString &) const;
    const bool Desc;
    const bool CaseInsensitive;
    const bool UseLocale;
};

}  // namespace Impl

class ArrayBase {
public:
    virtual ~ArrayBase() { }
    virtual unsigned long GetArraySize() const = 0;
    virtual void GetValue(unsigned long, Value &) const = 0;
    virtual void GetValueUnsafe(unsigned long, Value &) const = 0;
protected:
    virtual void PushBackValueUnsafe(const Value &) = 0;
public:
    ArrayBase(VM &vm) : Fixed(false), VMRef(vm) { }
    VM &GetVM() const { return VMRef; }
    StringManager &GetStringManager() const { return VMRef.GetStringManager(); }
    bool GetFixed() const { return Fixed; }
    void SetFixed(bool f) { Fixed = f; }
    CheckResult OfCorrectType(const Instances::fl::Array &, const ClassTraits::Traits &) const;
    CheckResult OfCorrectType(unsigned, const Value *const, const ClassTraits::Traits &) const;
    CheckResult OfCorrectType(const Value &v, const ClassTraits::Traits &tr) const {
        return tr.IsParentTypeOf(GetVM().GetClassTraits(v));
    }
    CheckResult CheckFixed() const;
    CheckResult CheckCorrectType(const Instances::fl::Array &, const ClassTraits::Traits &) const;
    CheckResult CheckCorrectType(unsigned, const Value *const, const ClassTraits::Traits &) const;
    CheckResult CheckCallable(const Value &) const;
    CheckResult CheckCoerce(const ClassTraits::Traits &, const Value &, Value &) const;
    ASString ToString(const ASString &) const;
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex) const;
    void GetNextValue(Value &, GlobalSlotIndex) const;
    void Append(const Instances::fl::Array &, const ClassTraits::Traits &);
    void Append(unsigned, const Value *const, const ClassTraits::Traits &);
    bool AppendCoerce(const Value &, const ClassTraits::Traits &);
    void AppendCoerce(const ArrayBase &, const ClassTraits::Traits &);
    void AppendCoerce(const Instances::fl::Array &, const ClassTraits::Traits &);
    bool Every(const Value &, const Value &, Object &);
    void ForEach(const Value &, const Value &, Object &);
    bool Some(const Value &, const Value &, Object &);
private:
    ArrayBase &operator=(const ArrayBase &);
    bool Fixed;
    VM &VMRef;
};

// The elements of a Vector of ActionScript. The methods with an argument Arr are for the class of the Vector itself, which takes the result.
template <class T>
class VectorBase : public ArrayBase {
public:
    typedef ArrayBase ParentType;
    typedef VectorBase<T> SelfType;
    typedef ArrayDH<const T *> ValuePtrArray;

    class ArrayFunc {
    public:
        virtual ~ArrayFunc() { }
        virtual void operator()(unsigned long ind, const T &v) = 0;
    };

    void ForEach(ArrayFunc &f) const {
        const UPInt size = ValueA.GetSize();
        for (unsigned long i = 0; i < size; ++i)
            f(i, ValueA[i]);
    }

    void ForEach(const Value &callback, const Value &thisObject, Object &_this) { ArrayBase::ForEach(callback, thisObject, _this); }

    class CompareValuePtr {
    public:
        typedef Value *DataType;
        typedef Value *KeyType;

        CompareValuePtr(VM &vm, const Value &func) : Vm(vm), Func(func) { }

        bool operator()(const T *a, const T *b) const { return Impl::CompareFunct(GetVM(), Func, Value(*a), Value(*b)) < 0; }
        bool Equal(const T *a, const T *b) const { return Impl::CompareFunct(GetVM(), Func, Value(*a), Value(*b)) == 0; }

        VM &GetVM() const { return Vm; }

    private:
        CompareValuePtr &operator=(const CompareValuePtr &);

        VM &Vm;
        const Value &Func;
    };

    class Value2NumberCollector : public ArrayFunc {
    public:
        Value2NumberCollector(ArrayDH<Pair<double, unsigned long> > &pairs) : Pairs(pairs) { }
        virtual void operator()(unsigned long ind, const T &v);

    private:
        Value2NumberCollector &operator=(const Value2NumberCollector &);

        ArrayDH<Pair<double, unsigned long> > &Pairs;
    };

    class Value2StrCollector : public ArrayFunc {
    public:
        Value2StrCollector(VM &vm, ArrayDH<Pair<ASString, unsigned long> > &pairs) : Vm(vm), Pairs(pairs) { }
        virtual void operator()(unsigned long ind, const T &v);

    private:
        Value2StrCollector &operator=(const Value2StrCollector &);

        VM &GetVM() { return Vm; }

        VM &Vm;
        ArrayDH<Pair<ASString, unsigned long> > &Pairs;
    };

    class ValuePtrCollector : public ArrayFunc {
    public:
        ValuePtrCollector(ValuePtrArray &ptrs) : Ptrs(ptrs) { }
        virtual void operator()(unsigned long, const T &v) { Ptrs.PushBack(&v); }

    private:
        ValuePtrCollector &operator=(const ValuePtrCollector &);

        ValuePtrArray &Ptrs;
    };

    VectorBase(MemoryHeap *heap, VM &vm) : ArrayBase(vm), ValueA(heap) { }

    unsigned long GetSize() const { return static_cast<unsigned long>(ValueA.GetSize()); }
    virtual unsigned long GetArraySize() const { return static_cast<unsigned long>(ValueA.GetSize()); }
    virtual void GetValue(unsigned long ind, Value &v) const { v.Assign(ValueA[ind]); }
    virtual void GetValueUnsafe(unsigned long ind, Value &v) const { v.AssignUnsafe(ValueA[ind]); }

    T GetDefaultValue() const { return 0; }

    void Append(const VectorBase<T> &other) {
        if (CheckFixed()) {
            for (UPInt i = 0; i < other.GetSize(); ++i)
                ValueA.PushBack(other.ValueA[i]);
        }
    }

    void Append(const ArrayDH<T> &other) {
        if (CheckFixed()) {
            for (UPInt i = 0; i < other.GetSize(); ++i)
                ValueA.PushBack(other[i]);
        }
    }

    void Append(const Instances::fl::Array &other, const ClassTraits::Traits &tr) { ArrayBase::Append(other, tr); }
    void Append(unsigned argc, const Value *const argv, const ClassTraits::Traits &tr) { ArrayBase::Append(argc, argv, tr); }
    bool AppendCoerce(const Value &v, const ClassTraits::Traits &tr) { return ArrayBase::AppendCoerce(v, tr); }
    void AppendCoerce(const ArrayBase &other, const ClassTraits::Traits &tr) { ArrayBase::AppendCoerce(other, tr); }
    void AppendCoerce(const Instances::fl::Array &other, const ClassTraits::Traits &tr) { ArrayBase::AppendCoerce(other, tr); }

    CheckResult Resize(UPInt newSize) {
        if (!CheckFixed())
            return false;

        const UPInt oldSize = ValueA.GetSize();
        ValueA.Resize(newSize);
        for (UPInt i = oldSize; i < newSize; ++i)
            ValueA[i] = GetDefaultValue();
        return true;
    }

    CheckResult Set(unsigned long ind, const Value &v, const ClassTraits::Traits &tr) {
        if ((GetFixed() && ind >= GetSize()) || ind > GetSize()) {
            GetVM().ThrowRangeError(VM::Error(VM::eOutOfRangeError, GetVM()));
            return false;
        }
        if (ind == GetSize() && !Resize(ind + 1))
            return false;

        Value r;
        if (!CheckCoerce(tr, v, r))
            return false;
        SetUnsafe(ind, r);
        return true;
    }

    void Get(unsigned long ind, Value &v) const {
        if (ind < GetSize())
            v.Assign(ValueA[ind]);
    }

    CheckResult RemoveAt(unsigned long ind) {
        if (ind >= GetSize())
            return false;
        ValueA.RemoveAt(ind);
        return true;
    }

    template <class Arr> void Map(SPtr<Arr> &result, const Value &callback, const Value &thisObject, Arr *_this);
    template <class Arr> void Concat(Value &result, unsigned argc, const Value *const argv, Arr &_this);
    template <class Arr> void Filter(SPtr<Arr> &result, const Value &callback, const Value &thisObject, Arr &_this);

    template <class R>
    void Pop(R &result) {
        if (CheckFixed() && GetSize() > 0)
            result = ValueA.Pop();
    }

    void PushBack(const T &v) {
        if (CheckFixed())
            ValueA.PushBack(v);
    }

    void PushBack(unsigned argc, const Value *const argv, const ClassTraits::Traits &tr) {
        if (CheckFixed()) {
            for (unsigned i = 0; i < argc; ++i) {
                Value v;
                if (!tr.Coerce(argv[i], v)) {
                    GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                    return;
                }
                PushBackUnsafe(v);
            }
        }
    }

    void Unshift(unsigned argc, const Value *const argv, const ClassTraits::Traits &tr) {
        const T defaultValue = GetDefaultValue();
        if (CheckFixed() && CheckCorrectType(argc, argv, tr)) {
            ValueA.InsertMultipleAt(0, argc, defaultValue);
            for (unsigned i = 0; i < argc; ++i)
                SetUnsafe(i, argv[i]);
        }
    }

    void Reverse() { Alg::ReverseArray(ValueA); }

    template <class R>
    void Shift(R &result) {
        if (CheckFixed() && ValueA.GetSize() != 0) {
            result = ValueA[0];
            ValueA.RemoveAt(0);
        }
    }

    template <class Arr> void Sort(SPtr<Arr> &result, const Value &compare, Arr &_this);
    template <class Arr> void Slice(Value &result, unsigned argc, const Value *const argv, Arr &_this);
    template <class Arr> void Splice(Value &result, unsigned argc, const Value *const argv, Arr &_this);

    void IndexOf(long &result, const T &v, long from) {
        if (from < 0)
            from += GetSize();
        for (UPInt i = from; i < GetSize(); ++i) {
            if (ValueA[i] == v) {
                result = static_cast<long>(i);
                return;
            }
        }
        result = -1;
    }

    void LastIndexOf(long &result, const T &v, long from) {
        if (from < 0)
            from += GetSize();
        for (SPInt i = Alg::Min<SPInt>(SPInt(GetSize()) - 1, from); i >= 0; --i) {
            if (ValueA[i] == v) {
                result = static_cast<long>(i);
                return;
            }
        }
        result = -1;
    }

    void ForEachChild_GC(RefCountCollector<328> *prcc, RefCountBaseGC<328>::GcOp op) const {
        const UPInt size = ValueA.GetSize();
        for (UPInt i = 0; i < size; ++i)
            AS3::ForEachChild_GC(prcc, ValueA[i], op);
    }

protected:
    template <class Arr>
    void DeleteMultipleAt(UPInt start, UPInt count, Arr &removed) {
        for (UPInt i = 0; i < count && i + start < ValueA.GetSize(); ++i)
            removed.PushBack(ValueA[start + i]);
        ValueA.RemoveMultipleAt(start, count);
    }

    void Insert(UPInt pos, unsigned argc, const Value *argv) {
        for (unsigned i = 0; i < argc; ++i)
            ValueA.InsertAt(pos + i, T(argv[i]));
    }

    void SetUnsafe(unsigned long ind, const Value &v) { ValueA[ind] = T(v); }
    void PushBackUnsafe(const Value &v) { ValueA.PushBack(T(v)); }
    virtual void PushBackValueUnsafe(const Value &v) { PushBackUnsafe(v); }

private:
    ArrayDH<T> ValueA;
};

template <>
inline void VectorBase<Value>::IndexOf(long &result, const Value &v, long from) {
    for (UPInt i = from; i < GetSize(); ++i) {
        if (StrictEqual(ValueA[i], v)) {
            result = static_cast<long>(i);
            return;
        }
    }
    result = -1;
}

template <>
inline void VectorBase<Value>::LastIndexOf(long &result, const Value &v, long from) {
    for (SPInt i = Alg::Min<SPInt>(SPInt(GetSize()) - 1, from); i >= 0; --i) {
        if (StrictEqual(ValueA[i], v)) {
            result = static_cast<long>(i);
            return;
        }
    }
    result = -1;
}

template <>
inline void VectorBase<Ptr<ASStringNode> >::SetUnsafe(unsigned long ind, const Value &v) {
    ValueA[ind] = v.AsStringNode();
}

template <>
inline void VectorBase<Ptr<ASStringNode> >::PushBackUnsafe(const Value &v) {
    ValueA.PushBack(v.AsStringNode());
}

template <>
inline Ptr<ASStringNode> VectorBase<Ptr<ASStringNode> >::GetDefaultValue() const {
    return GetStringManager().GetNullStringNode();
}

template <>
inline Value VectorBase<Value>::GetDefaultValue() const {
    return Value::GetNull();
}

template <>
inline bool VectorBase<Value>::CompareValuePtr::operator()(const Value *a, const Value *b) const {
    return Impl::CompareFunct(GetVM(), Func, *a, *b) < 0;
}

template <>
inline bool VectorBase<Value>::CompareValuePtr::Equal(const Value *a, const Value *b) const {
    return Impl::CompareFunct(GetVM(), Func, *a, *b) == 0;
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
