#pragma once
#include "bscore/bstarray.h"

class BSNavmeshInfo;
class BSPathingDoor;
class BSScrapArrayAllocator;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSNavmeshInfoPathBase;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <class T>
struct BSNavmeshInfoPathBase {
    // TODO BSNavmeshInfoPathBase: DEPENDENT BSNavmeshInfoPathBase(const BSNavmeshInfoPathBase<T> &)
    // TODO BSNavmeshInfoPathBase: DEPENDENT BSNavmeshInfoPathBase()
    // TODO Clear: DEPENDENT Clear(DEPENDENT)
    // TODO Invariant: DEPENDENT Invariant()
private:
    const BSNavmeshInfoPathBase<T> & operator=(const BSNavmeshInfoPathBase<T> &);
public:
    BSTArray<const BSNavmeshInfo *, T> Infos;
    BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, T> Doors;
};

struct BSScrapNavmeshInfoPath : public BSNavmeshInfoPathBase<BSScrapArrayAllocator> {
    BSScrapNavmeshInfoPath();
    static const unsigned int uiDefaultAllocSizeSC;
};
