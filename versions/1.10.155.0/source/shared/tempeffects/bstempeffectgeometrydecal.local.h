#pragma once

template <class T> class BSTEAutoScrapPtr;

template <class T>
class BSTEAutoScrapPtr {
    BSTEAutoScrapPtr(const BSTEAutoScrapPtr<T> & auiCount);
    BSTEAutoScrapPtr();
public:
    BSTEAutoScrapPtr(unsigned int auiCount);
    ~BSTEAutoScrapPtr();
    const T * operator->() const;
    T * operator->();
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    const T & operator*() const;
    T & operator*();
private:
    const BSTEAutoScrapPtr<T> & operator=(const BSTEAutoScrapPtr<T> &);
    T * pBase;
};
