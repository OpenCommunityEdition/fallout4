#pragma once
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bspathfinding/bspathingdoor.h"

class BSNavmeshInfo;
class BSScrapArrayAllocator;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSNavmeshInfoPathBase;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <class T>
struct BSNavmeshInfoPathBase {
    BSNavmeshInfoPathBase() {}
    BSNavmeshInfoPathBase(const BSNavmeshInfoPathBase<T> &);

    template <class U>
    void CopyTo(BSNavmeshInfoPathBase<U> &arOther);
    void Clear(bool abFreeMemory);
    bool Invariant() const;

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
