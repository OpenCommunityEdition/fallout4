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

namespace `anonymous-namespace' {

template <class T>
struct FetchConnectedNavmeshinfoFunctor {
private:
    FetchConnectedNavmeshinfoFunctor(const `anonymous-namespace'::FetchConnectedNavmeshinfoFunctor<T> &);
public:
    FetchConnectedNavmeshinfoFunctor(BSTArray<const BSNavmeshInfo *, T> &);
    BSContainer::ForEachResult operator()(const BSNavmeshInfo &);
private:
    const `anonymous-namespace'::FetchConnectedNavmeshinfoFunctor<T> & operator=(const `anonymous-namespace'::FetchConnectedNavmeshinfoFunctor<T> &);
    BSTArray<const BSNavmeshInfo *, T> & rArray;
};

template <class T>
struct FetchConnectedNavmeshPtrFunctor {
private:
    FetchConnectedNavmeshPtrFunctor(const `anonymous-namespace'::FetchConnectedNavmeshPtrFunctor<T> &);
public:
    FetchConnectedNavmeshPtrFunctor(T &);
    BSContainer::ForEachResult operator()(const BSNavmeshInfo &);
private:
    const `anonymous-namespace'::FetchConnectedNavmeshPtrFunctor<T> & operator=(const `anonymous-namespace'::FetchConnectedNavmeshPtrFunctor<T> &);
    T & rArray;
};

template <class T>
struct FetchNavmeshPtr {
private:
    FetchNavmeshPtr(const `anonymous-namespace'::FetchNavmeshPtr<T> &);
public:
    FetchNavmeshPtr(T &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &);
private:
    const `anonymous-namespace'::FetchNavmeshPtr<T> & operator=(const `anonymous-namespace'::FetchNavmeshPtr<T> &);
    T & rArray;
};

template <class T>
struct FetchNavmeshInfo {
private:
    FetchNavmeshInfo(const `anonymous-namespace'::FetchNavmeshInfo<T> &);
public:
    FetchNavmeshInfo(BSTArray<const BSNavmeshInfo *, T> &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &);
private:
    const `anonymous-namespace'::FetchNavmeshInfo<T> & operator=(const `anonymous-namespace'::FetchNavmeshInfo<T> &);
    BSTArray<const BSNavmeshInfo *, T> & rArray;
};

struct FetchNavmeshPtrIntoScrapMap {
private:
    FetchNavmeshPtrIntoScrapMap(const `anonymous-namespace'::FetchNavmeshPtrIntoScrapMap &);
public:
    FetchNavmeshPtrIntoScrapMap(BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &);
private:
    const `anonymous-namespace'::FetchNavmeshPtrIntoScrapMap & operator=(const `anonymous-namespace'::FetchNavmeshPtrIntoScrapMap &);
    BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > & rMap;  // 0x0
};

struct FindCellByInfoFunctor {
    bool operator()(const BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> > &, const PathingCellInfo &) const;
};

}  // namespace `anonymous-namespace'
