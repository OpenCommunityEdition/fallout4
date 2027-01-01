#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/memorymanager.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nicollision/nicollisiondata.h"
#include "gamebryo/corelibs/nicollision/nicollisiongroup.h"
#include "gamebryo/corelibs/nicollision/nicollisiontraversals.h"
#include "gamebryo/corelibs/nicollision/nicollisiontraversals.local.h"
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/niswitchnode.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

namespace NiCollisionUtils { bool TriToBndVolTestIntersect(float fTime, NiAVObject *pkTBG, NiAVObject *pkOther, bool &bCollision); }
namespace NiCollisionUtils { bool BoundingVolumeTestIntersect(float fTime, NiAVObject *pkObj1, NiAVObject *pkObj2); }
namespace NiCollisionTraversals { void CreateWorldVertices(NiAVObject *pkObj); }
namespace NiCollisionTraversals { bool CheckForCollisionData(NiAVObject *pkRoot, bool bRecursive); }
namespace NiCollisionTraversals { void UpdateWorldVertices(NiAVObject *pkObj); }
namespace NiCollisionTraversals { void DestroyWorldVertices(NiAVObject *pkObj); }
namespace NiCollisionTraversals { void UpdateWorldNormals(NiAVObject *pkObj); }
namespace NiCollisionTraversals { void DestroyWorldNormals(NiAVObject *pkObj); }
namespace NiCollisionTraversals { void UpdateWorldData(NiAVObject *pkRoot); }
namespace NiCollisionTraversals { int TestCollisionDataAndCollisions(float fDeltaTime, NiCollisionGroup::Record &kRecord0, NiCollisionGroup::Record &kRecord1, bool &bCollision); }
namespace NiCollisionTraversals { int TestHandleCollisions(float fDeltaTime, NiCollisionGroup::Record &kRecord0, NiCollisionGroup::Record &kRecord1, bool &bCollision); }
namespace NiCollisionTraversals { int TestPropagateCollisions(float fDeltaTime, NiCollisionGroup::Record &kRecord0, NiCollisionGroup::Record &kRecord1, bool &bCollisionSuccess); }
namespace NiCollisionTraversals { bool FindIntersections(const NiPoint3 &kOrigin, const NiPoint3 &kDir, NiPick &kPick, NiAVObject *pkRoot); }
namespace NiCollisionTraversals { void CreateWorldNormals(NiAVObject *pkObj); }
namespace NiCollisionUtils { int TriTriFindIntersect(float fTime, NiAVObject *pkGeom1, NiAVObject *pkGeom2, bool bCalcNormals, NiCollisionGroup::Intersect &kIntr, bool &bCollision); }
#undef BS_FILE
#define BS_FILE "NiCollisionTraversals.cpp"
namespace NiCollisionUtils { int TriToBndVolFindIntersect(float, NiAVObject *, NiAVObject *, bool, NiCollisionGroup::Intersect &, bool &); }

namespace NiCollisionTraversals { namespace {

InstalledIntersectionTests::FindApplicableTest::FindApplicableTest(NiNode *apNode) : pNode(apNode) {}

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

bool CheckForCollisionData(NiAVObject *pkRoot, bool bRecursive) {
    if (pkRoot->GetCollisionObject())
        return true;
    if (!bRecursive)
        return false;
    if (pkRoot->IsNode()) {
        unsigned int uiSize = static_cast<NiNode *>(pkRoot)->GetArrayCount();
        for (unsigned int uiI = 0; uiI < uiSize; ++uiI) {
            NiAVObject *pkChild = static_cast<NiNode *>(pkRoot)->GetAt(uiI);
            if (pkChild && CheckForCollisionData(pkChild, bRecursive))
                return true;
        }
    }
    return false;
}

void CreateCollisionData(NiAVObject *, NiCollisionData::CollisionMode) {
}

void CreateWorldVertices(NiAVObject *pkObj) {
    if (!pkObj)
        return;
    NiCollisionData *pkColData = static_cast<NiCollisionData *>(pkObj->GetCollisionObject());
    unsigned int uiI = 0;
    if (pkColData) {
        pkColData->CreateWorldVertices();
    } else if (pkObj->IsGeometry())
        (new NiCollisionData(pkObj))->CreateWorldVertices();
    if (pkObj->IsNode()) {
        while (uiI < static_cast<NiNode *>(pkObj)->GetArrayCount()) {
            NiAVObject *pkChild = static_cast<NiNode *>(pkObj)->GetAt(uiI);
            if (pkChild)
                CreateWorldVertices(pkChild);
            ++uiI;
        }
    }
}

void UpdateWorldVertices(NiAVObject *pkObj) {
    if (!pkObj)
        return;
    if (pkObj->GetCollisionObject())
        static_cast<NiCollisionData *>(pkObj->GetCollisionObject())->UpdateWorldVertices();
    if (pkObj->IsNode()) {
        for (unsigned int uiI = 0; uiI < static_cast<NiNode *>(pkObj)->GetArrayCount(); ++uiI) {
            NiAVObject *pkChild = static_cast<NiNode *>(pkObj)->GetAt(uiI);
            if (pkChild)
                UpdateWorldVertices(pkChild);
        }
    }
}

void DestroyWorldVertices(NiAVObject *pkObj) {
    if (!pkObj)
        return;
    if (pkObj->GetCollisionObject())
        static_cast<NiCollisionData *>(pkObj->GetCollisionObject())->DestroyWorldVertices();
    if (pkObj->IsNode()) {
        for (unsigned int uiI = 0; uiI < static_cast<NiNode *>(pkObj)->GetArrayCount(); ++uiI) {
            if (static_cast<NiNode *>(pkObj)->GetAt(uiI))
                DestroyWorldVertices(static_cast<NiNode *>(pkObj)->GetAt(uiI));
        }
    }
}

void CreateWorldNormals(NiAVObject *pkObj) {
    if (!pkObj)
        return;
    if (!pkObj->GetCollisionObject()) {
        if (pkObj->IsGeometry()) {
            NiCollisionData *pkColData = new NiCollisionData(pkObj);
            pkColData->CreateWorldNormals();
        }
    } else {
        static_cast<NiCollisionData *>(pkObj->GetCollisionObject())->CreateWorldNormals();
    }
    if (pkObj->IsNode()) {
        for (unsigned int uiI = 0; uiI < static_cast<NiNode *>(pkObj)->GetArrayCount(); ++uiI) {
            if (static_cast<NiNode *>(pkObj)->GetAt(uiI))
                CreateWorldNormals(static_cast<NiNode *>(pkObj)->GetAt(uiI));
        }
    }
}

void UpdateWorldNormals(NiAVObject *pkObj) {
    if (!pkObj)
        return;
    if (pkObj->GetCollisionObject())
        static_cast<NiCollisionData *>(pkObj->GetCollisionObject())->UpdateWorldNormals();
    if (pkObj->IsNode()) {
        for (unsigned int uiI = 0; uiI < static_cast<NiNode *>(pkObj)->GetArrayCount(); ++uiI) {
            NiAVObject *pkChild = static_cast<NiNode *>(pkObj)->GetAt(uiI);
            if (pkChild)
                UpdateWorldNormals(pkChild);
        }
    }
}

void DestroyWorldNormals(NiAVObject *pkObj) {
    if (!pkObj)
        return;
    if (pkObj->GetCollisionObject())
        static_cast<NiCollisionData *>(pkObj->GetCollisionObject())->DestroyWorldNormals();
    if (pkObj->IsNode()) {
        for (unsigned int uiI = 0; uiI < static_cast<NiNode *>(pkObj)->GetArrayCount(); ++uiI) {
            if (static_cast<NiNode *>(pkObj)->GetAt(uiI))
                DestroyWorldNormals(static_cast<NiNode *>(pkObj)->GetAt(uiI));
        }
    }
}

int BoundsTestCheck(float afValue, NiAVObject *apAVObject, NiAVObject *apAVObject2, NiCollisionData::CollisionTest aeCollisionTest) {
    BSASSERT(398, false, "unused");
    return 1;
}

int TestCollisions(float fDeltaTime, NiCollisionGroup::Record &kRecord0, NiCollisionGroup::Record &kRecord1, bool &bCollision) {
    int iValue;
    NiCollisionObject *record;
    NiCollisionObject *element;
    int count;
    record = kRecord0.GetAVObject()->GetCollisionObject();
    element = kRecord1.GetAVObject()->GetCollisionObject();
    if (!record || !element) {
        count = TestCollisionDataAndCollisions(fDeltaTime, kRecord0, kRecord1, bCollision);
    } else {
        count = static_cast<NiCollisionData *>(record)->GetCollisionMode();
        iValue = static_cast<NiCollisionData *>(element)->GetCollisionMode();
        bCollision = false;
        if (count == 3 || iValue == 3) {
            bCollision = true;
        } else {
            count = TestHandleCollisions(fDeltaTime, kRecord0, kRecord1, bCollision);
            if (count == 1)
                return 1;
        }
        count = TestPropagateCollisions(fDeltaTime, kRecord0, kRecord1, bCollision);
    }
    return count;
}

void CreateOBB(NiAVObject *apAVObject, int aiValue) {
    BSASSERT(1229, false, "unused");
}

void DestroyOBB(NiAVObject *apAVObject) {
    BSASSERT(1234, false, "unused");
}

void UpdateWorldData(NiAVObject *pkRoot) {
    if (!pkRoot)
        return;
    NiCollisionObject *hp = pkRoot->GetCollisionObject();
    unsigned int i = 0;
    if (hp) {
        NiUpdateData UpdateData(0.0f, 0);
        hp->UpdateWorldData(UpdateData);
    }
    if (pkRoot->IsNode()) {
        for (; i < static_cast<NiNode *>(pkRoot)->GetArrayCount(); ++i) {
            NiAVObject *pkChild = static_cast<NiNode *>(pkRoot)->GetAt(i);
            if (pkChild)
                UpdateWorldData(pkChild);
        }
    }
}

bool FindIntersectionsSwitchNode(const NiPoint3 &kOrigin, const NiPoint3 &kDir, NiPick &kPick, NiSwitchNode *pkSwitch) {
    bool bFound = false;
    if (pkSwitch->GetIndex() >= 0) {
        if (kPick.GetPickType() == NiPick::FIND_FIRST && kPick.GetSortType() == NiPick::NO_SORT && kPick.GetSize())
            return true;
        NiAVObject *pkChild = pkSwitch->GetActiveChild();
        if (pkChild) {
            if (FindIntersections(kOrigin, kDir, kPick, pkChild))
                bFound = true;
        }
    }
    return bFound;
}

int Find_TRIvsTRI(float fDeltaTime, NiAVObject *pkObj1, NiAVObject *pkObj2, bool bNormals, NiCollisionGroup::Intersect &kIntr,
    bool &bCollision) {
    NiCollisionObject *node;
    NiCollisionObject *item;
    int iValue;
    node = pkObj1->GetCollisionObject();
    item = pkObj2->GetCollisionObject();
    if (!static_cast<NiCollisionData *>(node)->GetWorldVertices())
        static_cast<NiCollisionData *>(node)->CreateWorldVertices();
    if (!static_cast<NiCollisionData *>(item)->GetWorldVertices())
        static_cast<NiCollisionData *>(item)->CreateWorldVertices();
    static_cast<NiCollisionData *>(node)->UpdateWorldVertices();
    static_cast<NiCollisionData *>(item)->UpdateWorldVertices();
    iValue = NiCollisionUtils::TriTriFindIntersect(fDeltaTime, pkObj1, pkObj2, true, kIntr, bCollision);
    return iValue;
}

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
