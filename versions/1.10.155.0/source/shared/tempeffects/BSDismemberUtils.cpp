#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bssubindextrishape.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/misc/globalfunc.h"
#include "shared/tempeffects/bsdismemberutils.local.h"

namespace BSDismember { unsigned __int64 GenerateTriID(unsigned short aui0, unsigned short aui1, unsigned short aui2); }
namespace FixedStrings { extern const BSFixedString strSkinnedDecalNode; }
namespace BSDismember { void CalculateBoneOriginOffset(Actor *apActor); }
namespace BSDismember { void CalculateBoneOriginOffset(Actor *apActor, BSGeometry *apGeometry); }
namespace BSDismember { void CalculateBoneOriginOffset(TESRace *apRace, BSGeometry *apGeometry, SEX aeGender); }
namespace BSDismember { void CalculateValidDismembermentLocations(Actor *apActor, BSGeometry *apGeometry); }
namespace BSDismember { void CalculateValidDismembermentLocations(Actor *apActor, NiAVObject *apScene); }
namespace BSDismember { void CalculateValidDismembermentLocations(Actor *apActor, bool abRecalculate); }
namespace BSDismember { unsigned int FindSkinnedBoneIndex(BSSkin::Instance *apSkinInstance, const BSFixedString &arDismemberBoneName); }

namespace BSDismember {

unsigned __int64 GenerateTriID(unsigned short aui0, unsigned short aui1, unsigned short aui2) {
    return ((static_cast<unsigned __int64>(aui2) << 16 | aui1) << 16) | aui0;
}

ConnectedTRI::ConnectedTRI(unsigned __int64 auiTriID) : uiMyTriID(auiTriID), bVisited(false) {}

ConnectedTRI::~ConnectedTRI() {}

FindLoopFunctor::FindLoopFunctor(BSScrapArray<ConnectedTRI> &arConnectivityA, MeatCapData *apMeatCapData) :
                                 rConnectivityA(arConnectivityA), pMeatCapData(apMeatCapData), LastTri(0xFFFFFFFF), Connected(0),
                                 bLoopFound(false) {}

unsigned int FindLoopFunctor::QConnected() const {
    return Connected;
}

void CalculateValidDismembermentLocations(Actor *apActor, bool abRecalculate) {
    BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16> > shapeA;
    BSVisit::TraverseScenegraphGeometries(apActor->GetFullyLoaded3D(), [&](BSGeometry *apGeometry) -> BSVisit::BSVisitControl {
        BSSubIndexTriShape *psitri = apGeometry->IsSubIndexTriShape();
        if (psitri && psitri->GetParent()->GetName() != FixedStrings::strSkinnedDecalNode)
            shapeA.Add(psitri);
        return BSVisit::Continue;
    });

    shapeA.ForEach([&](const NiPointer<BSSubIndexTriShape> &arShape) -> BSContainer::ForEachResult {
        if (abRecalculate && arShape->GetSegmentData()) {
            arShape->GetSegmentData()->ClearAllValidCutOffsets();
            arShape->GetSegmentData()->SetProcessedCutOffsets(false);
        }
        CalculateBoneOriginOffset(apActor);
        CalculateValidDismembermentLocations(apActor, arShape);
        return BSContainer::Continue;
    });
}

void CalculateValidDismembermentLocations(Actor *apActor, NiAVObject *apScene) {
    BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16> > shapeA;
    BSVisit::TraverseScenegraphGeometries(apScene, [&](BSGeometry *apGeometry) -> BSVisit::BSVisitControl {
        BSSubIndexTriShape *psitri = apGeometry->IsSubIndexTriShape();
        if (psitri)
            shapeA.Add(psitri);
        return BSVisit::Continue;
    });

    shapeA.ForEach([&](const NiPointer<BSSubIndexTriShape> &arShape) -> BSContainer::ForEachResult {
        CalculateValidDismembermentLocations(apActor, arShape);
        return BSContainer::Continue;
    });
}

unsigned int FindSkinnedBoneIndex(BSSkin::Instance *apSkinInstance, const BSFixedString &arDismemberBoneName) {
    const BSFlattenedBoneTree *pbonetree = BSFlattenedBoneTree::Find(apSkinInstance->QRootParent(), 1);
    auto findboneid = [&](const BSFixedString &arBoneName) -> unsigned int {
        unsigned int uiboneindex = 0;
        if (pbonetree) {
            apSkinInstance->ForEachBoneTransform([&](const NiTransform *const &arTrans) -> BSContainer::ForEachResult {
                BSFlattenedBoneRef foundBone;
                BSContainer::ForEachResult eresult = BSContainer::Stop;
                BSFlattenedBoneTree::GetBoneByTransform(pbonetree, arTrans, foundBone);
                if (!foundBone.QValid() || foundBone.GetName() != arBoneName) {
                    ++uiboneindex;
                    eresult = BSContainer::Continue;
                }
                return eresult;
            });
        } else {
            apSkinInstance->ForEachBone([&](const NiAVObject *const &apBone) -> BSContainer::ForEachResult {
                if (apBone && apBone->GetName() == arBoneName)
                    return BSContainer::Stop;
                ++uiboneindex;
                return BSContainer::Continue;
            });
        }
        return uiboneindex != apSkinInstance->QNumBones() ? uiboneindex : 0xFFFFFFFF;
    };

    unsigned int uiret = findboneid(arDismemberBoneName);
    if (uiret == 0xFFFFFFFF) {
        BSStaticStringT<4096> strSkinBone;
        strSkinBone.SPrintF("%s_skin", arDismemberBoneName.QString());
        uiret = findboneid(BSFixedString(strSkinBone));
    }
    return uiret;
}

}  // namespace BSDismember
