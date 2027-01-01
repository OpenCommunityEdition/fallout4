#pragma once
#include "bscore/bscoretypes.h"

class BSNavmesh;
class BSNavmeshInfo;
class PathingCell;
struct PathingCellInfo;
template <class T, class U> class BSTArray;
template <class T, class U> class BSTScrapHashMap;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace {

template <class T>
struct FetchConnectedNavmeshinfoFunctor {
private:
    FetchConnectedNavmeshinfoFunctor(const FetchConnectedNavmeshinfoFunctor<T> &);
public:
    FetchConnectedNavmeshinfoFunctor(BSTArray<const BSNavmeshInfo *, T> &);
    BSContainer::ForEachResult operator()(const BSNavmeshInfo &);
private:
    const FetchConnectedNavmeshinfoFunctor<T> & operator=(const FetchConnectedNavmeshinfoFunctor<T> &);
    BSTArray<const BSNavmeshInfo *, T> & rArray;
};

template <class T>
struct FetchConnectedNavmeshPtrFunctor {
private:
    FetchConnectedNavmeshPtrFunctor(const FetchConnectedNavmeshPtrFunctor<T> &);
public:
    FetchConnectedNavmeshPtrFunctor(T &);
    BSContainer::ForEachResult operator()(const BSNavmeshInfo &);
private:
    const FetchConnectedNavmeshPtrFunctor<T> & operator=(const FetchConnectedNavmeshPtrFunctor<T> &);
    T & rArray;
};

template <class T>
struct FetchNavmeshPtr {
private:
    FetchNavmeshPtr(const FetchNavmeshPtr<T> &);
public:
    FetchNavmeshPtr(T &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &);
private:
    const FetchNavmeshPtr<T> & operator=(const FetchNavmeshPtr<T> &);
    T & rArray;
};

template <class T>
struct FetchNavmeshInfo {
private:
    FetchNavmeshInfo(const FetchNavmeshInfo<T> &);
public:
    FetchNavmeshInfo(BSTArray<const BSNavmeshInfo *, T> &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &);
private:
    const FetchNavmeshInfo<T> & operator=(const FetchNavmeshInfo<T> &);
    BSTArray<const BSNavmeshInfo *, T> & rArray;
};

struct FetchNavmeshPtrIntoScrapMap {
private:
    FetchNavmeshPtrIntoScrapMap(const FetchNavmeshPtrIntoScrapMap &);
public:
    FetchNavmeshPtrIntoScrapMap(BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &);
private:
    const FetchNavmeshPtrIntoScrapMap & operator=(const FetchNavmeshPtrIntoScrapMap &);
    BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > & rMap;  // 0x0
};

struct FindCellByInfoFunctor {
    bool operator()(const BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> > &, const PathingCellInfo &) const;
};

}  // namespace
