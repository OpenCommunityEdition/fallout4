#pragma once

namespace Scaleform { class Range; struct ArrayDefaultPolicy; template <class T, class U> class RangeDataArray; template <class T, int U, class V> class ArrayLH; template <class T> class Ptr; template <class T> class RangeData; }
namespace Scaleform { namespace Render { namespace Text { class TextFormat; }}}

namespace Scaleform {

class Range {
public:
    enum BoundsType {
        Min,
        Max,
    };
    Range(Scaleform::Range::BoundsType);
    Range(const Scaleform::Range &);
    Range(__int64, unsigned __int64);
    Range(unsigned __int64);
    Range();
    void SetRange(Scaleform::Range::BoundsType);
    void SetRange(const Scaleform::Range &);
    void SetRange(__int64, unsigned __int64);
    void SetRange(unsigned __int64);
    __int64 MoveIndex(__int64);
    __int64 MoveRange(__int64);
    unsigned __int64 ShrinkRange(unsigned __int64);
    unsigned __int64 ExpandRange(unsigned __int64);
    __int64 NextIndex() const;
    __int64 LastIndex() const;
    __int64 FirstIndex() const;
    bool IsEmpty() const;
    void Clear();
    bool Contains(const Scaleform::Range &) const;
    bool Contains(__int64) const;
    bool Intersects(const Scaleform::Range &) const;
    int CompareTo(__int64) const;
    __int64 Index;  // 0x0
    unsigned __int64 Length;  // 0x8
};

template <class T>
class RangeData : public Scaleform::Range {
public:
    RangeData(__int64, unsigned __int64, const T &);
    RangeData();
    const T & GetData() const;
    T & GetData();
    const T & operator->() const;
    T & operator->();
    const T & operator*() const;
    T & operator*();
    void SetData(const T &);
    bool IsDataEqual(const T &) const;
private:
    T Data;
};

template <class T, class U>
class RangeDataArray {
public:
    class Iterator {
    public:
        Iterator();
        Iterator(const typename Scaleform::RangeDataArray<T, U>::Iterator &);
    private:
        Iterator(Scaleform::RangeDataArray<T, U> &, bool);
        Iterator(Scaleform::RangeDataArray<T, U> &);
        void InsertBefore(const Scaleform::RangeData<T> &);
        void InsertAfter(const Scaleform::RangeData<T> &);
        void Remove();
    public:
        typename Scaleform::RangeDataArray<T, U>::Iterator operator++(int);
        typename Scaleform::RangeDataArray<T, U>::Iterator & operator++();
        typename Scaleform::RangeDataArray<T, U>::Iterator operator--(int);
        typename Scaleform::RangeDataArray<T, U>::Iterator & operator--();
        Scaleform::RangeData<T> & operator*();
        Scaleform::RangeData<T> * operator->();
        Scaleform::RangeData<T> * GetPtr();
        bool operator==(const typename Scaleform::RangeDataArray<T, U>::Iterator &) const;
        typename Scaleform::RangeDataArray<T, U>::Iterator operator+(__int64) const;
        bool IsFinished() const;
    private:
        Scaleform::RangeDataArray<T, U> * pArray;
        __int64 Index;
    };
    class ConstIterator {
        // TODO ConstIterator: DEPENDENT ConstIterator()
        // TODO ConstIterator: DEPENDENT ConstIterator(const Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>, Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2, Scaleform::ArrayDefaultPolicy> >::ConstIterator &)
        // TODO ConstIterator: DEPENDENT ConstIterator(const Scaleform::RangeDataArray<T, U> &, DEPENDENT)
        // TODO ConstIterator: DEPENDENT ConstIterator(const Scaleform::RangeDataArray<T, U> &)
        // TODO operator++: Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>, Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2, Scaleform::ArrayDefaultPolicy> >::ConstIterator operator++(DEPENDENT)
    public:
        Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>, Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2, Scaleform::ArrayDefaultPolicy> >::ConstIterator & operator++();
        // TODO operator--: Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>, Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2, Scaleform::ArrayDefaultPolicy> >::ConstIterator operator--(DEPENDENT)
        Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>, Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2, Scaleform::ArrayDefaultPolicy> >::ConstIterator & operator--();
        const Scaleform::RangeData<T> & operator*() const;
        const Scaleform::RangeData<T> * operator->() const;
        const Scaleform::RangeData<T> * GetPtr() const;
        // TODO operator==: DEPENDENT operator==(const Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>, Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2, Scaleform::ArrayDefaultPolicy> >::ConstIterator &)
        // TODO operator+: Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>, Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2, Scaleform::ArrayDefaultPolicy> >::ConstIterator operator+(DEPENDENT)
        // TODO IsFinished: DEPENDENT IsFinished()
        // TODO Index: its type differs between instantiations, such as __int64
    private:
        const Scaleform::RangeDataArray<T, U> * pArray;
    };
    typedef Scaleform::RangeData<T> TypedRangeData;
    typedef U RangeArrayType;
private:
    unsigned __int64 FindRangeIndex(__int64) const;
    unsigned __int64 FindNearestRangeIndex(__int64) const;
public:
    const Scaleform::RangeData<T> & operator[](unsigned __int64) const;
    Scaleform::RangeData<T> & operator[](unsigned __int64);
    unsigned __int64 Count() const;
    void SetRange(const Scaleform::RangeData<T> &);
    void SetRange(__int64, unsigned __int64, const T &);
    void ClearRange(__int64, unsigned __int64);
    Scaleform::RangeData<T> & Append(unsigned __int64, const T &);
    void InsertRange(__int64, unsigned __int64, const T &);
    void ExpandRange(__int64, unsigned __int64);
    void RemoveRange(__int64, unsigned __int64);
    void RemoveAll();
    typename Scaleform::RangeDataArray<T, U>::ConstIterator Begin() const;
    typename Scaleform::RangeDataArray<T, U>::Iterator Begin();
    typename Scaleform::RangeDataArray<T, U>::ConstIterator Last() const;
    typename Scaleform::RangeDataArray<T, U>::Iterator Last();
    typename Scaleform::RangeDataArray<T, U>::ConstIterator GetIteratorAt(__int64) const;
    typename Scaleform::RangeDataArray<T, U>::Iterator GetIteratorAt(__int64);
    typename Scaleform::RangeDataArray<T, U>::ConstIterator GetIteratorByNearestIndex(__int64) const;
    typename Scaleform::RangeDataArray<T, U>::Iterator GetIteratorByNearestIndex(__int64);
    void CheckIntegrity();
    U Ranges;
};

}  // namespace Scaleform
