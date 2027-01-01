#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"

class BSTArrayHeapAllocator;
class NiNode;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace NiCollisionTraversals { class IFindIntersections; }

namespace NiCollisionTraversals {

namespace {

class InstalledIntersectionTests {
public:
    struct FindApplicableTest {
        FindApplicableTest(NiNode *);
        BSContainer::ForEachResult operator()(const BSTSmartPointer<IFindIntersections, BSTSmartPointerIntrusiveRefCount> &);
        NiNode *pNode;
        BSTSmartPointer<IFindIntersections, BSTSmartPointerIntrusiveRefCount> pApplicableTest;
    };
    InstalledIntersectionTests();
    ~InstalledIntersectionTests();
    bool TestApplies(NiNode *, BSTSmartPointer<IFindIntersections, BSTSmartPointerIntrusiveRefCount> &);
    void AddIntersectionTest(BSTSmartPointer<IFindIntersections, BSTSmartPointerIntrusiveRefCount> &);
    void RemoveIntersectionTest(BSTSmartPointer<IFindIntersections, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSTArray<BSTSmartPointer<IFindIntersections, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> pTestsA;
};

}

}
