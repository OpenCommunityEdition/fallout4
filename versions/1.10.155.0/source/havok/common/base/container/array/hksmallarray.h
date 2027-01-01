#pragma once

class hkBool;

template <class T>
class hkSmallArray {
public:
    typedef T * iterator;
    typedef const T * const_iterator;
    // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
    // TODO operator new: DEPENDENT * operator new(DEPENDENT)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
    // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
    // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
    // TODO hkSmallArray: DEPENDENT hkSmallArray(hkFinishLoadedObjectFlag)
    // TODO hkSmallArray: DEPENDENT hkSmallArray(const hkSmallArray<T> &)
    // TODO hkSmallArray: DEPENDENT hkSmallArray(DEPENDENT)
    // TODO hkSmallArray: DEPENDENT hkSmallArray()
    // TODO ~hkSmallArray: DEPENDENT ~hkSmallArray()
    // TODO getSize: DEPENDENT getSize()
    // TODO getCapacity: DEPENDENT getCapacity()
    hkBool isEmpty() const;
    hkBool isLocked();
    T & expandOne();
    // TODO insertAt: DEPENDENT insertAt(DEPENDENT, const T &)
    // TODO insertAt: DEPENDENT insertAt(DEPENDENT, const T *, DEPENDENT)
    // TODO removeAt: DEPENDENT removeAt(DEPENDENT)
    // TODO removeAtAndCopy: DEPENDENT removeAtAndCopy(DEPENDENT)
    // TODO operator[]: const T & operator[](DEPENDENT)
    // TODO operator[]: T & operator[](DEPENDENT)
    // TODO indexOf: DEPENDENT indexOf(const T &)
    // TODO popBack: DEPENDENT popBack(DEPENDENT)
    // TODO pushBack: DEPENDENT pushBack(const T &)
    const T & back() const;
    T & back();
    // TODO removeAllAndCopy: DEPENDENT removeAllAndCopy(const T &)
    const T * begin() const;
    T * begin();
    const T * end() const;
    T * end();
    // TODO reserve: DEPENDENT reserve(DEPENDENT)
    // TODO copyBackwards: DEPENDENT copyBackwards(T *, const T *, DEPENDENT)
    // TODO clearAndDeallocate: DEPENDENT clearAndDeallocate()
    // TODO operator=: DEPENDENT operator=(const hkSmallArray<T> &)
    // TODO releaseMemory: DEPENDENT releaseMemory()
    // TODO m_size: its type differs between instantiations, such as unsigned short
    // TODO m_capacityAndFlags: its type differs between instantiations, such as unsigned short
protected:
    T * m_data;
};
