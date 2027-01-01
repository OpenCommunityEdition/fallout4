#pragma once

namespace Scaleform {

template <class T, class U>
class RadixTree {
public:
    RadixTree();
    void Clear();
    T * Insert(T *);
    void Remove(T *);
    void Remove(T *, T *);
    const T * FindEqual(unsigned __int64) const;
    static const T * GetLeftmost(const T *);
    static const T * GetRightmost(const T *);
    const T * FindGrEq(unsigned __int64) const;
    const T * FindLeEq(unsigned __int64) const;
    T * Root;
};

template <class T, class U>
class RadixTreeMulti {
public:
    void Insert(T *);
    void Remove(T *);
    const T * FindBestGrEq(unsigned __int64);
    const T * FindBestLeEq(unsigned __int64);
    T * PullBestGrEq(unsigned __int64);
    T * PullBestLeEq(unsigned __int64);
    Scaleform::RadixTree<T, U> Tree;
};

}  // namespace Scaleform
