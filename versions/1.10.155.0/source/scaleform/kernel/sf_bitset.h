#pragma once

namespace Scaleform { template <class T, int U> struct AllocatorDH; template <class T, int U> struct AllocatorLH; template <class T> class FixedBitSetBase; }

namespace Scaleform {

template <class T>
class FixedBitSetBase {
public:
    FixedBitSetBase(const Scaleform::FixedBitSetBase<T> &);
    FixedBitSetBase(const void *, unsigned int);
    ~FixedBitSetBase();
    Scaleform::FixedBitSetBase<T> & operator=(const Scaleform::FixedBitSetBase<T> &);
    void Set(unsigned int, bool);
    void Set(unsigned int);
    void Clear(unsigned int);
    bool IsSet(unsigned int) const;
    bool operator[](unsigned int) const;
protected:
    unsigned char * pData;
    unsigned int BitsCount;
};

template <int T>
class FixedBitSetLH : public Scaleform::FixedBitSetBase<Scaleform::AllocatorLH<DEPENDENT, T> > {
    // TODO typedef Scaleform::FixedBitSetBase<Scaleform::AllocatorLH<DEPENDENT, T> > BaseType
    // TODO getThis: DEPENDENT * getThis()
    // TODO FixedBitSetLH: DEPENDENT FixedBitSetLH(DEPENDENT)
};

template <int T>
class FixedBitSetDH : public Scaleform::FixedBitSetBase<Scaleform::AllocatorDH<DEPENDENT, T> > {
    // TODO typedef Scaleform::FixedBitSetBase<Scaleform::AllocatorDH<DEPENDENT, T> > BaseType
    // TODO FixedBitSetDH: DEPENDENT FixedBitSetDH(Scaleform::MemoryHeap *, DEPENDENT)
};

}  // namespace Scaleform
