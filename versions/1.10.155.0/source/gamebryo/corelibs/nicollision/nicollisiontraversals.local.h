#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"

class BSTArrayHeapAllocator;
class NiNode;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace NiCollisionTraversals { class IFindIntersections; }

namespace NiCollisionTraversals {

namespace `anonymous-namespace' {

class InstalledIntersectionTests {
public:
    struct FindApplicableTest {
        FindApplicableTest(NiNode *);
        BSContainer::ForEachResult operator()(const BSTSmartPointer<NiCollisionTraversals::IFindIntersections, BSTSmartPointerIntrusiveRefCount> &);
        NiNode * pNode;  // 0x0
        BSTSmartPointer<NiCollisionTraversals::IFindIntersections, BSTSmartPointerIntrusiveRefCount> pApplicableTest;  // 0x8
    };
    InstalledIntersectionTests();
    ~InstalledIntersectionTests();
    bool TestApplies(NiNode *, BSTSmartPointer<NiCollisionTraversals::IFindIntersections, BSTSmartPointerIntrusiveRefCount> &);
    void AddIntersectionTest(BSTSmartPointer<NiCollisionTraversals::IFindIntersections, BSTSmartPointerIntrusiveRefCount> &);
    void RemoveIntersectionTest(BSTSmartPointer<NiCollisionTraversals::IFindIntersections, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> pTestsA;  // 0x0
};

}  // namespace `anonymous-namespace'

}  // namespace NiCollisionTraversals
