#pragma once

template <class T, int U> class BSTPointerAndFlags;

template <class T, int U>
class BSTPointerAndFlags {
public:
    typedef typename T::ObjectType ObjectType;
    ~BSTPointerAndFlags();
    typename T::ObjectType * QPtr() const;
    void SetPtr(const T &);
    void SetPtr(typename T::ObjectType *);
    BSTPointerAndFlags<T, 1> & operator=(const BSTPointerAndFlags<T, 1> & arOther);
    typename T::ObjectType & operator*() const;
    typename T::ObjectType * operator->() const;
    operator typename T::ObjectType *() const;
protected:
    BSTPointerAndFlags(const BSTPointerAndFlags<T, 1> & arOther);
    BSTPointerAndFlags(const T & arOther);
    BSTPointerAndFlags(typename T::ObjectType * arOther);
    BSTPointerAndFlags();
    void SetFlag(unsigned int auiFlagIndex, bool abValue);
    bool QFlag(unsigned int auiFlagIndex) const;
private:
    static const unsigned __int64 uiFlagMaskC;
    static const unsigned __int64 uiPtrMaskC;
    unsigned __int64 uiPtrAndFlagsStorage;
};
