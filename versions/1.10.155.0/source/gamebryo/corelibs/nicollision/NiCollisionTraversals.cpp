#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nicollision/nicollisiondata.h"
#include "gamebryo/corelibs/nicollision/nicollisiongroup.h"
#include "gamebryo/corelibs/nicollision/nicollisiontraversals.h"
#include "gamebryo/corelibs/nicollision/nicollisiontraversals.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

namespace NiCollisionUtils { bool TriToBndVolTestIntersect(float fTime, NiAVObject *pkTBG, NiAVObject *pkOther, bool &bCollision); }
namespace NiCollisionUtils { bool BoundingVolumeTestIntersect(float fTime, NiAVObject *pkObj1, NiAVObject *pkObj2); }
namespace NiCollisionUtils { int TriToBndVolFindIntersect(float, NiAVObject *, NiAVObject *, bool, NiCollisionGroup::Intersect &, bool &); }

namespace NiCollisionTraversals { namespace {

InstalledIntersectionTests::FindApplicableTest::FindApplicableTest(NiNode *apNode) : pNode(apNode) {
    pApplicableTest = 0;
}

BSContainer::ForEachResult InstalledIntersectionTests::FindApplicableTest::operator()(const BSTSmartPointer<IFindIntersections,
                                                                                    BSTSmartPointerIntrusiveRefCount> &arTest) {
    if (arTest->TestApplies(pNode)) {
        pApplicableTest = arTest;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

InstalledIntersectionTests::InstalledIntersectionTests() {}

InstalledIntersectionTests::~InstalledIntersectionTests() {}

}}  // namespace NiCollisionTraversals

NiCollisionTraversals::IFindIntersections::IFindIntersections() {
}

NiCollisionTraversals::IFindIntersections::~IFindIntersections() {
}

namespace NiCollisionTraversals {

void CreateCollisionData(NiAVObject *, NiCollisionData::CollisionMode) {
}

int BoundsTestCheck(float afValue, NiAVObject *apAVObject, NiAVObject *apAVObject2, NiCollisionData::CollisionTest aeCollisionTest) {
    return 1;
}

void CreateOBB(NiAVObject *apAVObject, int aiValue) {}

void DestroyOBB(NiAVObject *apAVObject) {}

int Find_TRIvsABV(float fDeltaTime, NiAVObject *pkObj1, NiAVObject *pkObj2, bool bCalcNormals, NiCollisionGroup::Intersect &kIntr,
                  bool &bCollision) {
    return NiCollisionUtils::TriToBndVolFindIntersect(fDeltaTime, pkObj1, pkObj2, true, kIntr, bCollision);
}

int Test_NIBOUNDvsNIBOUND(float fDeltaTime, NiAVObject *pkObj1, NiAVObject *pkObj2, bool &bCollision) {
    if (NiCollisionUtils::BoundingVolumeTestIntersect(fDeltaTime, pkObj1, pkObj2)) {
        bCollision = true;
        NiCollisionObject *state = pkObj1->GetCollisionObject();
        if (static_cast<NiCollisionData *>(state)->TestCollisionProcessing(static_cast<NiCollisionData *>(state)->GetPropagationMode(),
            static_cast<NiCollisionData *>(pkObj2->GetCollisionObject())->GetPropagationMode()) == 1)
            return 1;
    }
    return 0;
}

int Test_OBBvsABV(float fDeltaTime, NiAVObject *pkObj1, NiAVObject *pkObj2, NiCollisionGroup::Record &kRecord0,
    NiCollisionGroup::Record &kRecord1, bool &bCollision) {
    NiCollisionObject *objectA = pkObj1->GetCollisionObject();
    NiCollisionObject *objectB = pkObj2->GetCollisionObject();
    if (!static_cast<NiCollisionData *>(objectA)->GetWorldVertices() || !static_cast<NiCollisionData *>(objectB)->GetWorldVertices())
        return NiCollisionUtils::TriToBndVolTestIntersect(fDeltaTime, pkObj1, pkObj2, bCollision);
    static_cast<NiCollisionData *>(objectA)->UpdateWorldVertices();
    static_cast<NiCollisionData *>(objectB)->UpdateWorldVertices();
    static_cast<NiCollisionData *>(objectA)->CreateOBB(kRecord0.GetBinSize());
    static_cast<NiCollisionData *>(objectB)->CreateOBB(kRecord1.GetBinSize());
    NiAVObject *firstData = kRecord0.GetAVObject();
    NiAVObject *secondData = kRecord1.GetAVObject();
    int firstExtra = kRecord0.GetMaxDepth();
    int secondExtra = kRecord1.GetMaxDepth();
    return static_cast<NiCollisionData *>(objectA)->TestOBBCollisions(fDeltaTime, static_cast<NiCollisionData *>(objectB), firstData,
        secondData, firstExtra, secondExtra);
}

int Test_TRIvsABV(float fDeltaTime, NiAVObject *pkObj1, NiAVObject *pkObj2, bool &bCollision) {
    return NiCollisionUtils::TriToBndVolTestIntersect(fDeltaTime, pkObj1, pkObj2, bCollision);
}

}  // namespace NiCollisionTraversals
