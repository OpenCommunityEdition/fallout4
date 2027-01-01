#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_types.h"

namespace Scaleform { class MemoryHeap; struct ArrayDefaultPolicy; template <class T, class U> class HashsetCachedNodeEntry; template <class T, class U> struct Pair; template <class T, int U, class V> class ArrayDH; template <class T, int U, class V> class ArrayLH; template <class T> class FixedSizeHash; template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class AbsoluteIndex; class CheckResult; class GlobalSlotIndex; class Multiname; class Object; class VM; class Value; class ValueStack; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl { class Array; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl { class ArrayFunc; class CompareAsNumber; class CompareAsString; class CompareOn; class CompareValuePtr; class SparseArray; class Value2NumberCollector; class Value2StrCollector; class ValuePtrCollector; template <class T, class U, class V> struct Triple; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Array; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class Array; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl {

extern const Scaleform::GFx::AS3::TypeInfo ArrayTI;
extern const Scaleform::GFx::AS3::ClassInfo ArrayCI;

}  // namespace fl

namespace Impl {

template <class T, class U, class V>
struct Triple : public Scaleform::Pair<T, U> {
    typedef V ThirdType;
    Triple(const T &first, const U &second, const V &third) : Pair<T, U>(first, second), Third(third) { }
    V Third;
};

class CompareAsNumber {
public:
    typedef Scaleform::GFx::AS3::Impl::Triple<double, const Scaleform::GFx::AS3::Value *, unsigned long> DataType;
    typedef double KeyType;
    CompareAsNumber(bool desc) : Desc(desc) { }
    bool operator()(const Scaleform::GFx::AS3::Impl::Triple<double, const Scaleform::GFx::AS3::Value *, unsigned long> & l, const Scaleform::GFx::AS3::Impl::Triple<double, const Scaleform::GFx::AS3::Value *, unsigned long> & r) const {
        return Desc ? l.First > r.First : r.First > l.First;
    }

    bool Equal(const Scaleform::GFx::AS3::Impl::Triple<double, const Scaleform::GFx::AS3::Value *, unsigned long> & l, const Scaleform::GFx::AS3::Impl::Triple<double, const Scaleform::GFx::AS3::Value *, unsigned long> & r) const {
        return l.First == r.First;
    }

private:
    Scaleform::GFx::AS3::Impl::CompareAsNumber & operator=(const Scaleform::GFx::AS3::Impl::CompareAsNumber &);
    const bool Desc;  // 0x0
};

class CompareAsString {
public:
    typedef Scaleform::GFx::AS3::Impl::Triple<Scaleform::GFx::ASString, const Scaleform::GFx::AS3::Value *, unsigned long> DataType;
    typedef Scaleform::GFx::ASString KeyType;
    CompareAsString(bool desc, bool caseInsensitive, bool useLocale) : Desc(desc), CaseInsensitive(caseInsensitive), UseLocale(useLocale) {
    }

    bool operator()(const Scaleform::GFx::AS3::Impl::Triple<Scaleform::GFx::ASString, const Scaleform::GFx::AS3::Value *, unsigned long> & l, const Scaleform::GFx::AS3::Impl::Triple<Scaleform::GFx::ASString, const Scaleform::GFx::AS3::Value *, unsigned long> & r) const {
        return Compare(l.First, r.First) < 0;
    }

    bool Equal(const Scaleform::GFx::AS3::Impl::Triple<Scaleform::GFx::ASString, const Scaleform::GFx::AS3::Value *, unsigned long> & l, const Scaleform::GFx::AS3::Impl::Triple<Scaleform::GFx::ASString, const Scaleform::GFx::AS3::Value *, unsigned long> & r) const {
        return Compare(l.First, r.First) == 0;
    }

private:
    Scaleform::GFx::AS3::Impl::CompareAsString & operator=(const Scaleform::GFx::AS3::Impl::CompareAsString &);
    int Compare(const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &) const;
    const bool Desc;  // 0x0
    const bool CaseInsensitive;  // 0x1
    const bool UseLocale;  // 0x2
};

class CompareValuePtr {
public:
    typedef Scaleform::Pair<const Scaleform::GFx::AS3::Value *, unsigned long> DataType;
    typedef Scaleform::Pair<const Scaleform::GFx::AS3::Value *, unsigned long> KeyType;
    CompareValuePtr(Scaleform::GFx::AS3::VM & vm, const Scaleform::GFx::AS3::Value & func, bool desc) : Desc(desc), Vm(vm), Func(func) { }
    bool operator()(const Scaleform::Pair<const Scaleform::GFx::AS3::Value *, unsigned long> & l, const Scaleform::Pair<const Scaleform::GFx::AS3::Value *, unsigned long> & r) const {
        return Desc ? Compare(*r.First, *l.First) < 0 : Compare(*l.First, *r.First) < 0;
    }

    bool Equal(const Scaleform::Pair<const Scaleform::GFx::AS3::Value *, unsigned long> & l, const Scaleform::Pair<const Scaleform::GFx::AS3::Value *, unsigned long> & r) const {
        return Compare(*l.First, *r.First) == 0;
    }

    Scaleform::GFx::AS3::VM & GetVM() const { return Vm; }
private:
    Scaleform::GFx::AS3::Impl::CompareValuePtr & operator=(const Scaleform::GFx::AS3::Impl::CompareValuePtr &);
    int Compare(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &) const;
    const bool Desc;  // 0x0
    Scaleform::GFx::AS3::VM & Vm;  // 0x8
    const Scaleform::GFx::AS3::Value & Func;  // 0x10
};

class CompareOn {
public:
    typedef Scaleform::Pair<const Scaleform::GFx::AS3::Value *, unsigned long> DataType;
    typedef Scaleform::Pair<const Scaleform::GFx::AS3::Value *, unsigned long> KeyType;
    CompareOn(Scaleform::GFx::AS3::VM & vm, const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & fields, const Scaleform::ArrayDH<unsigned long, 2, Scaleform::ArrayDefaultPolicy> & flags) : Vm(vm), Fields(fields), Flags(flags) {
    }

    bool operator()(const Scaleform::Pair<const Scaleform::GFx::AS3::Value *, unsigned long> & l, const Scaleform::Pair<const Scaleform::GFx::AS3::Value *, unsigned long> & r) const {
        return Compare(*l.First, *r.First) < 0;
    }

    bool Equal(const Scaleform::Pair<const Scaleform::GFx::AS3::Value *, unsigned long> & l, const Scaleform::Pair<const Scaleform::GFx::AS3::Value *, unsigned long> & r) const {
        return Compare(*l.First, *r.First) == 0;
    }

    Scaleform::GFx::AS3::VM & GetVM() const { return Vm; }
private:
    double Compare(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &) const;
    Scaleform::GFx::AS3::Impl::CompareOn & operator=(const Scaleform::GFx::AS3::Impl::CompareOn &);
    Scaleform::GFx::AS3::VM & Vm;  // 0x0
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & Fields;  // 0x8
    const Scaleform::ArrayDH<unsigned long, 2, Scaleform::ArrayDefaultPolicy> & Flags;  // 0x10
};

class ArrayFunc {
public:
    virtual ~ArrayFunc() {}
    virtual void operator()(unsigned long, const Scaleform::GFx::AS3::Value &) = 0;
};

class SparseArray {
public:
    enum OP {
        opCut,
        opRemove,
    };
    typedef Scaleform::GFx::AS3::RefCountCollector<328> Collector;
    typedef Scaleform::HashDH<unsigned __int64, Scaleform::GFx::AS3::Value, Scaleform::FixedSizeHash<unsigned __int64>, 2, Scaleform::HashNode<unsigned __int64, Scaleform::GFx::AS3::Value, Scaleform::FixedSizeHash<unsigned __int64> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<unsigned __int64, Scaleform::GFx::AS3::Value, Scaleform::FixedSizeHash<unsigned __int64> >, Scaleform::HashNode<unsigned __int64, Scaleform::GFx::AS3::Value, Scaleform::FixedSizeHash<unsigned __int64> >::NodeHashF> > ValueHashDH;
    SparseArray(Scaleform::MemoryHeap *);
    Scaleform::GFx::AS3::Impl::SparseArray & operator=(const Scaleform::GFx::AS3::Impl::SparseArray & other) {
        Assign(other);
        return *this;
    }

    void AppendN(unsigned __int64);
    void Append(unsigned int, const Scaleform::GFx::AS3::Value *);
    void Append(const Scaleform::GFx::AS3::Impl::SparseArray &, unsigned __int64, unsigned __int64);
    void Append(const Scaleform::ArrayLH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &, unsigned __int64, unsigned __int64);
    void Append(const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &);
    void Pick(Scaleform::GFx::AS3::ValueStack &, unsigned __int64);
    void Assign(const Scaleform::GFx::AS3::Impl::SparseArray &);
    void Resize(unsigned __int64);
    void PushBack(const Scaleform::GFx::AS3::Value &);
    void Insert(unsigned __int64, unsigned int, const Scaleform::GFx::AS3::Value *);
    void RemoveMultipleAt(unsigned __int64, unsigned __int64, Scaleform::GFx::AS3::Impl::SparseArray::OP);
    void CutMultipleAt(unsigned __int64, unsigned __int64, Scaleform::GFx::AS3::Impl::SparseArray *);
    const Scaleform::GFx::AS3::Value & At(unsigned __int64) const;
    const Scaleform::GFx::AS3::Value & Top() const { return At(Length - 1); }
    void Set(unsigned __int64, const Scaleform::GFx::AS3::Value &);
    void RemoveAt(unsigned __int64 value) { RemoveMultipleAt(value, 1, opRemove); }
    void Pop() {
        if (Length != 0)
            RemoveMultipleAt(Length - 1, 1, opCut);
    }
    void Reverse();
    void ShiftLeft() {
        if (Length != 0) {
            if (ValueA.GetSize() > 0)
                ValueA.RemoveAt(0);
            CutHash(0, 1, NULL);
            Optimize();
            --Length;
        }
    }

    unsigned __int64 GetSize() const { return Length; }
    bool IsSparse() const { return Length > ValueA.GetSize(); }
    Scaleform::GFx::AS3::AbsoluteIndex GetNextArrayIndex(Scaleform::GFx::AS3::AbsoluteIndex) const;
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetContiguousPart() const { return ValueA; }
    void ForEach(Scaleform::GFx::AS3::Impl::ArrayFunc &) const;
    void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
private:
    void MoveHashRight(unsigned __int64, unsigned __int64);
    void CutHash(unsigned __int64, unsigned __int64, Scaleform::GFx::AS3::Impl::SparseArray *);
    void RemoveHash(unsigned __int64, unsigned __int64);
    void Optimize();
    void AdjustValueHLowInd();
    unsigned __int64 GetValueHLowInd() const { return ValueHLowInd; }
    unsigned __int64 GetValueHHighInd() const { return ValueHHighInd; }
    unsigned __int64 GetLeftEqualInd(unsigned __int64) const;
    unsigned __int64 GetRightEqualInd(unsigned __int64, unsigned __int64) const;
    unsigned __int64 Length;  // 0x0
    unsigned __int64 ValueHLowInd;  // 0x8
    unsigned __int64 ValueHHighInd;  // 0x10
    const Scaleform::GFx::AS3::Value DefaultValue;  // 0x18
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> ValueA;  // 0x38
    Scaleform::HashDH<unsigned __int64, Scaleform::GFx::AS3::Value, Scaleform::FixedSizeHash<unsigned __int64>, 2, Scaleform::HashNode<unsigned __int64, Scaleform::GFx::AS3::Value, Scaleform::FixedSizeHash<unsigned __int64> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<unsigned __int64, Scaleform::GFx::AS3::Value, Scaleform::FixedSizeHash<unsigned __int64> >, Scaleform::HashNode<unsigned __int64, Scaleform::GFx::AS3::Value, Scaleform::FixedSizeHash<unsigned __int64> >::NodeHashF> > ValueH;  // 0x58
};

class ValuePtrCollector : public Scaleform::GFx::AS3::Impl::ArrayFunc {
public:
    ValuePtrCollector(Scaleform::ArrayDH<Scaleform::Pair<const Scaleform::GFx::AS3::Value *, unsigned long>, 2, Scaleform::ArrayDefaultPolicy> & pairs) : Pairs(pairs) {
    }

    virtual void operator()(unsigned long, const Scaleform::GFx::AS3::Value &);
private:
    Scaleform::GFx::AS3::Impl::ValuePtrCollector & operator=(const Scaleform::GFx::AS3::Impl::ValuePtrCollector &);
    Scaleform::ArrayDH<Scaleform::Pair<const Scaleform::GFx::AS3::Value *, unsigned long>, 2, Scaleform::ArrayDefaultPolicy> & Pairs;  // 0x8
};

class Value2StrCollector : public Scaleform::GFx::AS3::Impl::ArrayFunc {
public:
    Value2StrCollector(Scaleform::GFx::AS3::VM & vm, Scaleform::ArrayDH<Scaleform::GFx::AS3::Impl::Triple<Scaleform::GFx::ASString, const Scaleform::GFx::AS3::Value *, unsigned long>, 2, Scaleform::ArrayDefaultPolicy> & pairs) : Vm(vm), Pairs(pairs) {
    }

    virtual void operator()(unsigned long, const Scaleform::GFx::AS3::Value &);
private:
    Scaleform::GFx::AS3::Impl::Value2StrCollector & operator=(const Scaleform::GFx::AS3::Impl::Value2StrCollector &);
    Scaleform::GFx::AS3::VM & GetVM() { return Vm; }
    Scaleform::GFx::AS3::VM & Vm;  // 0x8
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Impl::Triple<Scaleform::GFx::ASString, const Scaleform::GFx::AS3::Value *, unsigned long>, 2, Scaleform::ArrayDefaultPolicy> & Pairs;  // 0x10
};

class Value2NumberCollector : public Scaleform::GFx::AS3::Impl::ArrayFunc {
public:
    Value2NumberCollector(Scaleform::ArrayDH<Scaleform::GFx::AS3::Impl::Triple<double, const Scaleform::GFx::AS3::Value *, unsigned long>, 2, Scaleform::ArrayDefaultPolicy> & pairs) : Pairs(pairs) {
    }

    virtual void operator()(unsigned long, const Scaleform::GFx::AS3::Value &);
private:
    Scaleform::GFx::AS3::Impl::Value2NumberCollector & operator=(const Scaleform::GFx::AS3::Impl::Value2NumberCollector &);
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Impl::Triple<double, const Scaleform::GFx::AS3::Value *, unsigned long>, 2, Scaleform::ArrayDefaultPolicy> & Pairs;  // 0x8
};

}  // namespace Impl

namespace Instances {

namespace fl {

class Array : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum SortFlags {
        SortFlags_CaseInsensitive = 1,
        SortFlags_Descending,
        SortFlags_UniqueSort = 4,
        SortFlags_ReturnIndexedArray = 8,
        SortFlags_Numeric = 16,
        SortFlags_Locale = 0x400,
    };
    enum MethodID {
        mid_lengthGet,
        mid_lengthSet,
        mid_AS3join,
        mid_AS3pop,
        mid_AS3push,
        mid_AS3reverse,
        mid_AS3concat,
        mid_AS3shift,
        mid_AS3slice,
        mid_AS3unshift,
        mid_AS3splice,
        mid_AS3sort,
        mid_AS3sortOn,
        mid_AS3indexOf,
        mid_AS3lastIndexOf,
        mid_AS3every,
        mid_AS3filter,
        mid_AS3forEach,
        mid_AS3map,
        mid_AS3some,
    };
    typedef Scaleform::GFx::AS3::Instances::fl::Array SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::Array ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Array TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl::Array;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::ArrayTI; }
protected:
    Array(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    Scaleform::GFx::AS3::Instances::fl::Array & operator=(const Scaleform::GFx::AS3::Instances::fl::Array &);
    void Resize(unsigned __int64 value) { SA.Resize(value); }
    void PushBack(const Scaleform::GFx::AS3::Value & value) { SA.PushBack(value); }
    void AppendN(unsigned __int64);
    void Append(unsigned int value, const Scaleform::GFx::AS3::Value * pvalue) { SA.Append(value, pvalue); }
    void Append(const Scaleform::GFx::AS3::Instances::fl::Array & other) { SA.Append(other.SA, 0, other.SA.GetSize()); }
    void Append(const Scaleform::GFx::AS3::Instances::fl::Array & array, unsigned __int64 value, unsigned __int64 value2) {
        SA.Append(array.SA, value, value2);
    }
    void Append(const Scaleform::GFx::AS3::Impl::SparseArray &, unsigned __int64, unsigned __int64);
    void Append(const Scaleform::ArrayLH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &, unsigned __int64, unsigned __int64);
    void Append(const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &);
    void Pick(Scaleform::GFx::AS3::ValueStack & valueStack, unsigned __int64 value) { SA.Pick(valueStack, value); }
    void Assign(const Scaleform::GFx::AS3::Instances::fl::Array & other) {
        if (this != &other)
            SA.Assign(other.SA);
    }

    void Insert(unsigned __int64 value, unsigned int value1, const Scaleform::GFx::AS3::Value * pvalue) {
        SA.Insert(value, value1, pvalue);
    }
    void RemoveMultipleAt(unsigned __int64, unsigned __int64);
    void CutMultipleAt(unsigned __int64 pos, unsigned __int64 num, Scaleform::GFx::AS3::Instances::fl::Array * array) {
        SA.CutMultipleAt(pos, num, array ? &array->SA : NULL);
    }

    const Scaleform::GFx::AS3::Value & At(unsigned __int64 value) const { return SA.At(value); }
    const Scaleform::GFx::AS3::Value & Top() const { return SA.At(SA.GetSize() - 1); }
    void Set(unsigned __int64 value, const Scaleform::GFx::AS3::Value & value1) { SA.Set(value, value1); }
    void RemoveAt(unsigned __int64 value) { SA.RemoveMultipleAt(value, 1, Scaleform::GFx::AS3::Impl::SparseArray::opRemove); }
    void Pop() {
        if (SA.GetSize() != 0)
            SA.RemoveMultipleAt(SA.GetSize() - 1, 1, Scaleform::GFx::AS3::Impl::SparseArray::opCut);
    }
    void Reverse() { SA.Reverse(); }
    void ShiftLeft() { SA.ShiftLeft(); }
    bool IsSparse() const { return SA.IsSparse(); }
    unsigned __int64 GetSize() const { return SA.GetSize(); }
    Scaleform::GFx::AS3::AbsoluteIndex GetNextArrayIndex(Scaleform::GFx::AS3::AbsoluteIndex ind) const { return SA.GetNextArrayIndex(ind); }
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetContiguousPart() const {
        return SA.GetContiguousPart();
    }
protected:
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::GFx::ASString ToStringInternal(const Scaleform::GFx::ASString &) const;
    Scaleform::GFx::ASString ToLocaleStringInternal() const;
    static void toLocaleStringProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void toStringProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    virtual void GetNextPropertyName(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex) const;
    virtual Scaleform::GFx::AS3::GlobalSlotIndex GetNextDynPropIndex(Scaleform::GFx::AS3::GlobalSlotIndex) const;
    virtual void GetNextPropertyValue(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex);
    virtual Scaleform::GFx::AS3::CheckResult SetProperty(const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult GetProperty(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Value &);
    virtual void GetDynamicProperty(Scaleform::GFx::AS3::AbsoluteIndex, Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult DeleteProperty(const Scaleform::GFx::AS3::Multiname &);
    virtual bool HasProperty(const Scaleform::GFx::AS3::Multiname &, bool);
    unsigned long lengthGet() {
        unsigned long ulValue;
        lengthGet(ulValue);
        return ulValue;
    }
    void lengthGet(unsigned long &);
    void lengthSet(unsigned long);
    void lengthSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    void AS3join(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    Scaleform::GFx::AS3::Value AS3pop();
    void AS3pop(Scaleform::GFx::AS3::Value &);
    void AS3push(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> AS3reverse();
    void AS3reverse(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &);
    void AS3concat(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    Scaleform::GFx::AS3::Value AS3shift();
    void AS3shift(Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> AS3slice(long, long);
    void AS3slice(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &, long, long);
    void AS3unshift(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3splice(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3sort(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> AS3sortOn(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3sortOn(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    long AS3indexOf(const Scaleform::GFx::AS3::Value &, long);
    void AS3indexOf(long &, const Scaleform::GFx::AS3::Value &, long);
    long AS3lastIndexOf(const Scaleform::GFx::AS3::Value &, long);
    void AS3lastIndexOf(long &, const Scaleform::GFx::AS3::Value &, long);
    bool AS3every(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3every(bool &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> AS3filter(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3filter(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3forEach(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3forEach(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> AS3map(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3map(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    bool AS3some(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3some(bool &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
private:
    Scaleform::GFx::AS3::Impl::SparseArray SA;  // 0x40
};

}  // namespace fl

}  // namespace Instances

namespace InstanceTraits {

namespace fl {

class Array : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::Array InstanceType;
    Array(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Array> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl::Array &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl::Array &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[20];
    static const Scaleform::GFx::AS3::TypeInfo * tit[39];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[7];
};

}  // namespace fl

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl {

class Array : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::Array ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Array InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Array InstanceType;
    Array(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[5];
};

}  // namespace fl

}  // namespace ClassTraits

namespace Classes {

namespace fl {

class Array : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::Array SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::Array ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl::Array;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::ArrayTI; }
    Array(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl::Array & GetSelf();
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::Object> MakePrototype() const;
    virtual void InitPrototype(Scaleform::GFx::AS3::Object &) const;
public:
    static const Scaleform::GFx::AS3::TypeInfo * tit[2];
    static const Scaleform::GFx::AS3::ThunkInfo ti[2];
    const unsigned long CASEINSENSITIVE;  // 0x50
    const unsigned long DESCENDING;  // 0x54
    const unsigned long UNIQUESORT;  // 0x58
    const unsigned long RETURNINDEXEDARRAY;  // 0x5c
    const unsigned long NUMERIC;  // 0x60
};

}  // namespace fl

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
