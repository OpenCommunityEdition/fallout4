#pragma once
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

class CompareAsNumberInd {
public:
    typedef Scaleform::Pair<double, unsigned long> DataType;
    typedef double KeyType;
    CompareAsNumberInd(bool);
    bool operator()(const Scaleform::Pair<double, unsigned long> &, const Scaleform::Pair<double, unsigned long> &) const;
    bool Equal(const Scaleform::Pair<double, unsigned long> &, const Scaleform::Pair<double, unsigned long> &) const;
private:
    Scaleform::GFx::AS3::Impl::CompareAsNumberInd & operator=(const Scaleform::GFx::AS3::Impl::CompareAsNumberInd &);
    const bool Desc;  // 0x0
};

class CompareAsStringInd {
public:
    typedef Scaleform::Pair<Scaleform::GFx::ASString, unsigned long> DataType;
    typedef Scaleform::GFx::ASString KeyType;
    CompareAsStringInd(bool, bool, bool);
    bool operator()(const Scaleform::Pair<Scaleform::GFx::ASString, unsigned long> &, const Scaleform::Pair<Scaleform::GFx::ASString, unsigned long> &) const;
    bool Equal(const Scaleform::Pair<Scaleform::GFx::ASString, unsigned long> &, const Scaleform::Pair<Scaleform::GFx::ASString, unsigned long> &) const;
private:
    Scaleform::GFx::AS3::Impl::CompareAsStringInd & operator=(const Scaleform::GFx::AS3::Impl::CompareAsStringInd &);
    int Compare(const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &) const;
    const bool Desc;  // 0x0
    const bool CaseInsensitive;  // 0x1
    const bool UseLocale;  // 0x2
};

}  // namespace Impl

class ArrayBase {
public:
    virtual ~ArrayBase();
    virtual unsigned long GetArraySize() const = 0;
    virtual void GetValue(unsigned long, Scaleform::GFx::AS3::Value &) const = 0;
    virtual void GetValueUnsafe(unsigned long, Scaleform::GFx::AS3::Value &) const = 0;
protected:
    virtual void PushBackValueUnsafe(const Scaleform::GFx::AS3::Value &) = 0;
public:
    ArrayBase(Scaleform::GFx::AS3::VM &);
    Scaleform::GFx::AS3::VM & GetVM() const;
    Scaleform::GFx::AS3::StringManager & GetStringManager() const;
    bool GetFixed() const;
    void SetFixed(bool);
    Scaleform::GFx::AS3::CheckResult OfCorrectType(const Scaleform::GFx::AS3::Instances::fl::Array &, const Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    Scaleform::GFx::AS3::CheckResult OfCorrectType(unsigned int, const Scaleform::GFx::AS3::Value * const, const Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    Scaleform::GFx::AS3::CheckResult OfCorrectType(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    Scaleform::GFx::AS3::CheckResult CheckFixed() const;
    Scaleform::GFx::AS3::CheckResult CheckCorrectType(const Scaleform::GFx::AS3::Instances::fl::Array &, const Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    Scaleform::GFx::AS3::CheckResult CheckCorrectType(unsigned int, const Scaleform::GFx::AS3::Value * const, const Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    Scaleform::GFx::AS3::CheckResult CheckCallable(const Scaleform::GFx::AS3::Value &) const;
    Scaleform::GFx::AS3::CheckResult CheckCoerce(const Scaleform::GFx::AS3::ClassTraits::Traits &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &) const;
    Scaleform::GFx::ASString ToString(const Scaleform::GFx::ASString &) const;
    Scaleform::GFx::AS3::AbsoluteIndex GetNextArrayIndex(Scaleform::GFx::AS3::AbsoluteIndex) const;
    void GetNextValue(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex) const;
    void Append(const Scaleform::GFx::AS3::Instances::fl::Array &, const Scaleform::GFx::AS3::ClassTraits::Traits &);
    void Append(unsigned int, const Scaleform::GFx::AS3::Value * const, const Scaleform::GFx::AS3::ClassTraits::Traits &);
    bool AppendCoerce(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::ClassTraits::Traits &);
    void AppendCoerce(const Scaleform::GFx::AS3::ArrayBase &, const Scaleform::GFx::AS3::ClassTraits::Traits &);
    void AppendCoerce(const Scaleform::GFx::AS3::Instances::fl::Array &, const Scaleform::GFx::AS3::ClassTraits::Traits &);
    bool Every(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Object &);
    void ForEach(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Object &);
    bool Some(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Object &);
private:
    Scaleform::GFx::AS3::ArrayBase & operator=(const Scaleform::GFx::AS3::ArrayBase &);
    bool Fixed;  // 0x8
    Scaleform::GFx::AS3::VM & VMRef;  // 0x10
};

template <class T>
class VectorBase : public Scaleform::GFx::AS3::ArrayBase {
public:
    class ArrayFunc {
    public:
        virtual ~ArrayFunc();
        virtual void operator()(unsigned long, const T &) = 0;
    };
    class CompareValuePtr {
    public:
        typedef Scaleform::GFx::AS3::Value * DataType;
        typedef Scaleform::GFx::AS3::Value * KeyType;
        CompareValuePtr(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &);
        bool operator()(const T *, const T *) const;
        bool Equal(const T *, const T *) const;
        Scaleform::GFx::AS3::VM & GetVM() const;
    private:
        typename Scaleform::GFx::AS3::VectorBase<T>::CompareValuePtr & operator=(const typename Scaleform::GFx::AS3::VectorBase<T>::CompareValuePtr &);
        Scaleform::GFx::AS3::VM & Vm;
        const Scaleform::GFx::AS3::Value & Func;
    };
    class Value2NumberCollector : public Scaleform::GFx::AS3::VectorBase<T>::ArrayFunc {
    public:
        Value2NumberCollector(Scaleform::ArrayDH<Scaleform::Pair<double, unsigned long>, 2, Scaleform::ArrayDefaultPolicy> &);
        virtual void operator()(unsigned long, const T &);
    private:
        typename Scaleform::GFx::AS3::VectorBase<T>::Value2NumberCollector & operator=(const typename Scaleform::GFx::AS3::VectorBase<T>::Value2NumberCollector &);
        Scaleform::ArrayDH<Scaleform::Pair<double, unsigned long>, 2, Scaleform::ArrayDefaultPolicy> & Pairs;
    };
    class Value2StrCollector : public Scaleform::GFx::AS3::VectorBase<T>::ArrayFunc {
    public:
        Value2StrCollector(Scaleform::GFx::AS3::VM &, Scaleform::ArrayDH<Scaleform::Pair<Scaleform::GFx::ASString, unsigned long>, 2, Scaleform::ArrayDefaultPolicy> &);
        virtual void operator()(unsigned long, const T &);
    private:
        typename Scaleform::GFx::AS3::VectorBase<T>::Value2StrCollector & operator=(const typename Scaleform::GFx::AS3::VectorBase<T>::Value2StrCollector &);
        Scaleform::GFx::AS3::VM & GetVM();
        Scaleform::GFx::AS3::VM & Vm;
        Scaleform::ArrayDH<Scaleform::Pair<Scaleform::GFx::ASString, unsigned long>, 2, Scaleform::ArrayDefaultPolicy> & Pairs;
    };
    class ValuePtrCollector : public Scaleform::GFx::AS3::VectorBase<T>::ArrayFunc {
    public:
        ValuePtrCollector(Scaleform::ArrayDH<const T *, 2, Scaleform::ArrayDefaultPolicy> &);
        virtual void operator()(unsigned long, const T &);
    private:
        typename Scaleform::GFx::AS3::VectorBase<T>::ValuePtrCollector & operator=(const typename Scaleform::GFx::AS3::VectorBase<T>::ValuePtrCollector &);
        Scaleform::ArrayDH<const T *, 2, Scaleform::ArrayDefaultPolicy> & Ptrs;
    };
    typedef Scaleform::GFx::AS3::ArrayBase ParentType;
    typedef Scaleform::GFx::AS3::VectorBase<T> SelfType;
    typedef Scaleform::ArrayDH<const T *, 2, Scaleform::ArrayDefaultPolicy> ValuePtrArray;
    void ForEach(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Object &);
    void ForEach(typename Scaleform::GFx::AS3::VectorBase<T>::ArrayFunc &) const;
    VectorBase(Scaleform::MemoryHeap *, Scaleform::GFx::AS3::VM &);
    unsigned long GetSize() const;
    virtual unsigned long GetArraySize() const;
    virtual void GetValue(unsigned long, Scaleform::GFx::AS3::Value &) const;
    virtual void GetValueUnsafe(unsigned long, Scaleform::GFx::AS3::Value &) const;
    T GetDefaultValue() const;
    void Append(const Scaleform::GFx::AS3::Instances::fl::Array &, const Scaleform::GFx::AS3::ClassTraits::Traits &);
    void Append(unsigned int, const Scaleform::GFx::AS3::Value * const, const Scaleform::GFx::AS3::ClassTraits::Traits &);
    void Append(const Scaleform::ArrayDH<T, 2, Scaleform::ArrayDefaultPolicy> &);
    void Append(const Scaleform::GFx::AS3::VectorBase<T> &);
    bool AppendCoerce(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::ClassTraits::Traits &);
    void AppendCoerce(const Scaleform::GFx::AS3::ArrayBase &, const Scaleform::GFx::AS3::ClassTraits::Traits &);
    void AppendCoerce(const Scaleform::GFx::AS3::Instances::fl::Array &, const Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::CheckResult Resize(unsigned __int64);
    Scaleform::GFx::AS3::CheckResult Set(unsigned long, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::ClassTraits::Traits &);
    void Get(unsigned long, Scaleform::GFx::AS3::Value &) const;
    Scaleform::GFx::AS3::CheckResult RemoveAt(unsigned long);
    void PushBack(unsigned int, const Scaleform::GFx::AS3::Value * const, const Scaleform::GFx::AS3::ClassTraits::Traits &);
    void PushBack(const T &);
    void Unshift(unsigned int, const Scaleform::GFx::AS3::Value * const, const Scaleform::GFx::AS3::ClassTraits::Traits &);
    void Reverse();
    void IndexOf(long &, const T &, long);
    void LastIndexOf(long &, const T &, long);
    void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
protected:
    void Insert(unsigned __int64, unsigned int, const Scaleform::GFx::AS3::Value *);
    void SetUnsafe(unsigned long, const Scaleform::GFx::AS3::Value &);
    void PushBackUnsafe(const Scaleform::GFx::AS3::Value &);
    virtual void PushBackValueUnsafe(const Scaleform::GFx::AS3::Value &);
private:
    Scaleform::GFx::AS3::VectorBase<T> & operator=(const Scaleform::GFx::AS3::VectorBase<T> &);
    Scaleform::ArrayDH<T, 2, Scaleform::ArrayDefaultPolicy> ValueA;
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
