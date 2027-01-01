#pragma once
#include "scaleform/render/text/text_styledtext.h"

namespace Scaleform { class MemoryHeap; struct ArrayDefaultPolicy; struct MemAddressStub; template <class T, class U, class V> struct ArrayData; template <class T, class U, class V> struct ArrayDataBase; template <class T, class U, class V> struct ArrayDataCC; template <class T, class U, class V> struct ArrayDataDH; template <class T, int U, class V> class Array; template <class T, int U, class V> class ArrayCC; template <class T, int U, class V> class ArrayCPP; template <class T, int U, class V> class ArrayDH; template <class T, int U, class V> class ArrayDH_POD; template <class T, int U, class V> class ArrayLH; template <class T, int U, class V> class ArrayLH_POD; template <class T, int U, class V> class ArrayPOD; template <class T, int U> struct AllocatorDH; template <class T, int U> struct AllocatorDH_POD; template <class T, int U> struct AllocatorGH; template <class T, int U> struct AllocatorGH_CPP; template <class T, int U> struct AllocatorGH_POD; template <class T, int U> struct AllocatorLH; template <class T, int U> struct AllocatorLH_POD; template <class T> class ArrayBase; template <int T, int U, int V> struct ArrayConstPolicy; }

namespace Scaleform {

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy(const Scaleform::ArrayDefaultPolicy &);
    ArrayDefaultPolicy();
    unsigned __int64 GetMinCapacity() const;
    unsigned __int64 GetGranularity() const;
    bool NeverShrinking() const;
    unsigned __int64 GetCapacity() const;
    void SetCapacity(unsigned __int64);
private:
    unsigned __int64 Capacity;  // 0x0
};

template <int T, int U, int V>
struct ArrayConstPolicy {
    typedef Scaleform::ArrayConstPolicy<T, U, V> SelfType;
    ArrayConstPolicy(const Scaleform::ArrayConstPolicy<T, U, V> &);
    ArrayConstPolicy();
    unsigned __int64 GetMinCapacity() const;
    unsigned __int64 GetGranularity() const;
    bool NeverShrinking() const;
    unsigned __int64 GetCapacity() const;
    void SetCapacity(unsigned __int64);
private:
    unsigned __int64 Capacity;
};

template <class T, class U, class V>
struct ArrayDataBase {
    typedef T ValueType;
    typedef U AllocatorType;
    typedef V SizePolicyType;
    typedef Scaleform::ArrayDataBase<T, U, V> SelfType;
    ArrayDataBase(const V &);
    ArrayDataBase();
    ~ArrayDataBase();
    unsigned __int64 GetCapacity() const;
    void ClearAndRelease();
    void Reserve(const void *, unsigned __int64);
    void ResizeNoConstruct(const void *, unsigned __int64);
    T * Data;
    unsigned __int64 Size;
    V Policy;
};

template <class T, class U, class V>
struct ArrayData : public Scaleform::ArrayDataBase<T, U, V> {
    typedef T ValueType;
    typedef U AllocatorType;
    typedef V SizePolicyType;
    typedef Scaleform::ArrayDataBase<T, U, V> BaseType;
    typedef Scaleform::ArrayData<T, U, V> SelfType;
    ArrayData(const Scaleform::ArrayData<T, U, V> &);
    ArrayData(int);
    ArrayData();
    void Reserve(unsigned __int64);
    void Resize(unsigned __int64);
    void PushBack(const T &);
    void Append(const T *, unsigned __int64);
};

template <class T, class U, class V>
struct ArrayDataDH : public Scaleform::ArrayDataBase<T, U, Scaleform::ArrayDefaultPolicy> {
    typedef T ValueType;
    typedef U AllocatorType;
    typedef Scaleform::ArrayDefaultPolicy SizePolicyType;
    typedef Scaleform::ArrayDataBase<T, U, Scaleform::ArrayDefaultPolicy> BaseType;
    typedef Scaleform::ArrayDataDH<T, U, Scaleform::ArrayDefaultPolicy> SelfType;
    ArrayDataDH(const Scaleform::ArrayDataDH<T, U, Scaleform::ArrayDefaultPolicy> &);
    ArrayDataDH(Scaleform::MemoryHeap *, int);
    ArrayDataDH(Scaleform::MemoryHeap *);
    void Reserve(unsigned __int64);
    void Resize(unsigned __int64);
    void PushBack(const T &);
    void Append(const T *, unsigned __int64);
    const Scaleform::MemoryHeap * pHeap;
};

template <class T, class U, class V>
struct ArrayDataCC : public Scaleform::ArrayDataBase<T, U, V> {
    typedef T ValueType;
    typedef U AllocatorType;
    typedef V SizePolicyType;
    typedef Scaleform::ArrayDataBase<T, U, V> BaseType;
    typedef Scaleform::ArrayDataCC<T, U, V> SelfType;
    // TODO ArrayDataCC: DEPENDENT ArrayDataCC(const Scaleform::ArrayDataCC<T, U, V> &)
    // TODO ArrayDataCC: DEPENDENT ArrayDataCC(const T &, DEPENDENT)
    // TODO ArrayDataCC: DEPENDENT ArrayDataCC(const T &)
    // TODO Reserve: DEPENDENT Reserve(DEPENDENT)
    // TODO Resize: DEPENDENT Resize(DEPENDENT)
    // TODO PushBack: DEPENDENT PushBack(const T &)
    // TODO Append: DEPENDENT Append(const T *, DEPENDENT)
    T DefaultValue;
};

template <class T>
class ArrayBase {
public:
    class Iterator {
    public:
        Iterator(Scaleform::ArrayBase<T> *, __int64);
        Iterator();
        bool operator==(const typename Scaleform::ArrayBase<T>::Iterator &) const;
        bool operator!=(const typename Scaleform::ArrayBase<T>::Iterator &) const;
        typename Scaleform::ArrayBase<T>::Iterator operator++(int);
        typename Scaleform::ArrayBase<T>::Iterator & operator++();
        typename Scaleform::ArrayBase<T>::Iterator operator--(int);
        typename Scaleform::ArrayBase<T>::Iterator & operator--();
        typename Scaleform::ArrayBase<T>::Iterator operator+(int) const;
        __int64 operator-(const typename Scaleform::ArrayBase<T>::Iterator &) const;
        typename Scaleform::ArrayBase<T>::Iterator operator-(int) const;
        typename T::ValueType & operator*() const;
        typename T::ValueType * operator->() const;
        typename T::ValueType * GetPtr() const;
        bool IsFinished() const;
        void Remove();
        __int64 GetIndex() const;
    private:
        Scaleform::ArrayBase<T> * pArray;
        __int64 CurIndex;
    };
    class ConstIterator {
        // TODO ConstIterator: DEPENDENT ConstIterator(const Scaleform::ArrayBase<T> *, DEPENDENT)
        // TODO ConstIterator: DEPENDENT ConstIterator()
        // TODO operator==: DEPENDENT operator==(const Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy> >::ConstIterator &)
        // TODO operator!=: DEPENDENT operator!=(const Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy> >::ConstIterator &)
        // TODO operator++: Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy> >::ConstIterator operator++(DEPENDENT)
    public:
        Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy> >::ConstIterator & operator++();
        // TODO operator--: Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy> >::ConstIterator operator--(DEPENDENT)
        Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy> >::ConstIterator & operator--();
        // TODO operator+: Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy> >::ConstIterator operator+(DEPENDENT)
        // TODO operator-: DEPENDENT operator-(const Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy> >::ConstIterator &)
        // TODO operator-: Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy> >::ConstIterator operator-(DEPENDENT)
        const Scaleform::Render::Text::StyledText::ParagraphPtrWrapper & operator*() const;
        const Scaleform::Render::Text::StyledText::ParagraphPtrWrapper * operator->() const;
        const Scaleform::Render::Text::StyledText::ParagraphPtrWrapper * GetPtr() const;
        // TODO IsFinished: DEPENDENT IsFinished()
        // TODO GetIndex: DEPENDENT GetIndex()
        // TODO CurIndex: its type differs between instantiations, such as __int64
    private:
        const Scaleform::ArrayBase<T> * pArray;
    };
    typedef typename T::ValueType ValueType;
    typedef typename T::AllocatorType AllocatorType;
    typedef typename T::SizePolicyType SizePolicyType;
    typedef Scaleform::ArrayBase<T> SelfType;
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int, const char *, int);
    static void * operator new(unsigned __int64, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, const char *, int);
    static void * operator new(unsigned __int64, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, Scaleform::MemAddressStub *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *);
    static void operator delete(void *, Scaleform::MemoryHeap *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *);
    static void operator delete(void *, int, const char *, int);
    static void operator delete(void *, const char *, int);
    static void operator delete(void *);
    ArrayBase(const typename T::ValueType &, int);
    ArrayBase(const typename T::ValueType &);
    ArrayBase(Scaleform::MemoryHeap *, int);
    ArrayBase(Scaleform::MemoryHeap *);
    ArrayBase(const Scaleform::ArrayBase<T> &);
    ArrayBase(int);
    ArrayBase();
    typename T::SizePolicyType * GetSizePolicy() const;
    void SetSizePolicy(const typename T::SizePolicyType &);
    bool NeverShrinking() const;
    unsigned __int64 GetSize() const;
    bool IsEmpty() const;
    unsigned __int64 GetCapacity() const;
    unsigned __int64 GetNumBytes() const;
    void ClearAndRelease();
    void Clear();
    void Resize(unsigned __int64);
    void Reserve(unsigned __int64);
    const typename T::ValueType & At(unsigned __int64) const;
    typename T::ValueType & At(unsigned __int64);
    typename T::ValueType ValueAt(unsigned __int64) const;
    const typename T::ValueType & operator[](unsigned __int64) const;
    typename T::ValueType & operator[](unsigned __int64);
    typename T::ValueType * GetDataPtr();
    const typename T::ValueType * GetDataPtr() const;
    void PushBack(const typename T::ValueType &);
    void PopBack(unsigned __int64);
    typename T::ValueType & PushDefault();
    typename T::ValueType Pop();
    const typename T::ValueType & Front() const;
    typename T::ValueType & Front();
    const typename T::ValueType & Back() const;
    typename T::ValueType & Back();
    const Scaleform::ArrayBase<T> & operator=(const Scaleform::ArrayBase<T> &);
    void RemoveMultipleAt(unsigned __int64, unsigned __int64);
    void RemoveAt(unsigned __int64);
    void InsertAt(unsigned __int64, const typename T::ValueType &);
    void InsertMultipleAt(unsigned __int64, unsigned __int64, const typename T::ValueType &);
    void Append(const typename T::ValueType *, unsigned __int64);
    void Append(const Scaleform::ArrayBase<T> &);
    typename Scaleform::ArrayBase<T>::ConstIterator Begin() const;
    typename Scaleform::ArrayBase<T>::Iterator Begin();
    typename Scaleform::ArrayBase<T>::ConstIterator End() const;
    typename Scaleform::ArrayBase<T>::Iterator End();
    typename Scaleform::ArrayBase<T>::ConstIterator Last() const;
    typename Scaleform::ArrayBase<T>::Iterator Last();
protected:
    T Data;
};

template <class T, int U, class V>
class Array : public Scaleform::ArrayBase<Scaleform::ArrayData<T, Scaleform::AllocatorGH<T, U>, V> > {
public:
    typedef T ValueType;
    typedef Scaleform::AllocatorGH<T, U> AllocatorType;
    typedef V SizePolicyType;
    typedef Scaleform::Array<T, U, V> SelfType;
    typedef Scaleform::ArrayBase<Scaleform::ArrayData<T, Scaleform::AllocatorGH<T, U>, V> > BaseType;
    Array(const Scaleform::Array<T, U, V> &);
    Array(const V &);
    Array(int);
    Array();
    const Scaleform::Array<T, U, V> & operator=(const Scaleform::Array<T, U, V> &);
};

template <class T, int U, class V>
class ArrayPOD : public Scaleform::ArrayBase<Scaleform::ArrayData<T, Scaleform::AllocatorGH_POD<T, 2>, Scaleform::ArrayDefaultPolicy> > {
public:
    typedef T ValueType;
    typedef Scaleform::AllocatorGH<T, 2> AllocatorType;
    typedef Scaleform::ArrayDefaultPolicy SizePolicyType;
    typedef Scaleform::ArrayPOD<T, 2, Scaleform::ArrayDefaultPolicy> SelfType;
    typedef Scaleform::ArrayBase<Scaleform::ArrayData<T, Scaleform::AllocatorGH_POD<T, 2>, Scaleform::ArrayDefaultPolicy> > BaseType;
    ArrayPOD(const Scaleform::ArrayPOD<T, 2, Scaleform::ArrayDefaultPolicy> &);
    ArrayPOD(const Scaleform::ArrayDefaultPolicy &);
    ArrayPOD(int);
    ArrayPOD();
    const Scaleform::ArrayPOD<T, 2, Scaleform::ArrayDefaultPolicy> & operator=(const Scaleform::ArrayPOD<T, 2, Scaleform::ArrayDefaultPolicy> &);
};

template <class T, int U, class V>
class ArrayCPP : public Scaleform::ArrayBase<Scaleform::ArrayData<T, Scaleform::AllocatorGH_CPP<T, 2>, Scaleform::ArrayDefaultPolicy> > {
public:
    typedef T ValueType;
    typedef Scaleform::AllocatorGH<T, 2> AllocatorType;
    typedef Scaleform::ArrayDefaultPolicy SizePolicyType;
    typedef Scaleform::ArrayCPP<T, 2, Scaleform::ArrayDefaultPolicy> SelfType;
    typedef Scaleform::ArrayBase<Scaleform::ArrayData<T, Scaleform::AllocatorGH_CPP<T, 2>, Scaleform::ArrayDefaultPolicy> > BaseType;
    ArrayCPP(const Scaleform::ArrayCPP<T, 2, Scaleform::ArrayDefaultPolicy> &);
    ArrayCPP(const Scaleform::ArrayDefaultPolicy &);
    ArrayCPP(int);
    ArrayCPP();
    const Scaleform::ArrayCPP<T, 2, Scaleform::ArrayDefaultPolicy> & operator=(const Scaleform::ArrayCPP<T, 2, Scaleform::ArrayDefaultPolicy> &);
};

template <class T, int U, class V>
class ArrayLH : public Scaleform::ArrayBase<Scaleform::ArrayData<T, Scaleform::AllocatorLH<T, U>, V> > {
public:
    typedef T ValueType;
    typedef Scaleform::AllocatorLH<T, U> AllocatorType;
    typedef V SizePolicyType;
    typedef Scaleform::ArrayLH<T, U, V> SelfType;
    typedef Scaleform::ArrayBase<Scaleform::ArrayData<T, Scaleform::AllocatorLH<T, U>, V> > BaseType;
    ArrayLH(const Scaleform::ArrayLH<T, U, V> &);
    ArrayLH(const V &);
    ArrayLH(int);
    ArrayLH();
    const Scaleform::ArrayLH<T, U, V> & operator=(const Scaleform::ArrayLH<T, U, V> &);
};

template <class T, int U, class V>
class ArrayLH_POD : public Scaleform::ArrayBase<Scaleform::ArrayData<T, Scaleform::AllocatorLH_POD<T, U>, Scaleform::ArrayDefaultPolicy> > {
public:
    typedef T ValueType;
    typedef Scaleform::AllocatorLH<T, U> AllocatorType;
    typedef Scaleform::ArrayDefaultPolicy SizePolicyType;
    typedef Scaleform::ArrayLH_POD<T, U, Scaleform::ArrayDefaultPolicy> SelfType;
    typedef Scaleform::ArrayBase<Scaleform::ArrayData<T, Scaleform::AllocatorLH_POD<T, U>, Scaleform::ArrayDefaultPolicy> > BaseType;
    ArrayLH_POD(const Scaleform::ArrayLH_POD<T, U, Scaleform::ArrayDefaultPolicy> &);
    ArrayLH_POD(const Scaleform::ArrayDefaultPolicy &);
    ArrayLH_POD(int);
    ArrayLH_POD();
    const Scaleform::ArrayLH_POD<T, U, Scaleform::ArrayDefaultPolicy> & operator=(const Scaleform::ArrayLH_POD<T, U, Scaleform::ArrayDefaultPolicy> &);
};

template <class T, int U, class V>
class ArrayDH : public Scaleform::ArrayBase<Scaleform::ArrayDataDH<T, Scaleform::AllocatorDH<T, U>, Scaleform::ArrayDefaultPolicy> > {
public:
    typedef T ValueType;
    typedef Scaleform::AllocatorDH<T, U> AllocatorType;
    typedef Scaleform::ArrayDefaultPolicy SizePolicyType;
    typedef Scaleform::ArrayDH<T, U, Scaleform::ArrayDefaultPolicy> SelfType;
    typedef Scaleform::ArrayBase<Scaleform::ArrayDataDH<T, Scaleform::AllocatorDH<T, U>, Scaleform::ArrayDefaultPolicy> > BaseType;
    ArrayDH(const Scaleform::ArrayDH<T, U, Scaleform::ArrayDefaultPolicy> &);
    ArrayDH(Scaleform::MemoryHeap *, const Scaleform::ArrayDefaultPolicy &);
    ArrayDH(Scaleform::MemoryHeap *, int);
    ArrayDH(Scaleform::MemoryHeap *);
    const Scaleform::ArrayDH<T, U, Scaleform::ArrayDefaultPolicy> & operator=(const Scaleform::ArrayDH<T, U, Scaleform::ArrayDefaultPolicy> &);
};

template <class T, int U, class V>
class ArrayDH_POD : public Scaleform::ArrayBase<Scaleform::ArrayDataDH<T, Scaleform::AllocatorDH_POD<T, U>, Scaleform::ArrayDefaultPolicy> > {
public:
    typedef T ValueType;
    typedef Scaleform::AllocatorDH<T, U> AllocatorType;
    typedef Scaleform::ArrayDefaultPolicy SizePolicyType;
    typedef Scaleform::ArrayDH_POD<T, U, Scaleform::ArrayDefaultPolicy> SelfType;
    typedef Scaleform::ArrayBase<Scaleform::ArrayDataDH<T, Scaleform::AllocatorDH_POD<T, U>, Scaleform::ArrayDefaultPolicy> > BaseType;
    ArrayDH_POD(const Scaleform::ArrayDH_POD<T, U, Scaleform::ArrayDefaultPolicy> &);
    ArrayDH_POD(Scaleform::MemoryHeap *, const Scaleform::ArrayDefaultPolicy &);
    ArrayDH_POD(Scaleform::MemoryHeap *, int);
    ArrayDH_POD(Scaleform::MemoryHeap *);
    const Scaleform::ArrayDH_POD<T, U, Scaleform::ArrayDefaultPolicy> & operator=(const Scaleform::ArrayDH_POD<T, U, Scaleform::ArrayDefaultPolicy> &);
};

template <class T, int U, class V>
class ArrayCC : public Scaleform::ArrayBase<Scaleform::ArrayDataCC<T, Scaleform::AllocatorLH<T, U>, V> > {
public:
    typedef T ValueType;
    typedef Scaleform::AllocatorLH<T, U> AllocatorType;
    typedef V SizePolicyType;
    typedef Scaleform::ArrayCC<T, U, V> SelfType;
    typedef Scaleform::ArrayBase<Scaleform::ArrayDataCC<T, Scaleform::AllocatorLH<T, U>, V> > BaseType;
    // TODO ArrayCC: DEPENDENT ArrayCC(const Scaleform::ArrayCC<T, U, V> &)
    // TODO ArrayCC: DEPENDENT ArrayCC(const T &, const V &)
    // TODO ArrayCC: DEPENDENT ArrayCC(const T &, DEPENDENT)
    // TODO ArrayCC: DEPENDENT ArrayCC(const T &)
    const Scaleform::ArrayCC<T, U, V> & operator=(const Scaleform::ArrayCC<T, U, V> &);
};

}  // namespace Scaleform
