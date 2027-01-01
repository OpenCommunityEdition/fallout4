#include "bscore/bstobjectarena.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkutilfunctions.h"
#include "bshavok/bhkutilfunctions.local.h"
#include "bshavok/bhkworld.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/common/base/config/hkproductfeatures.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

namespace { template <class T> hknpCompressedMeshShape *TGenerateCombinedShape(const T &, hkVector4f &); }
extern bool (*pfGetMaterialStairCallback)(unsigned int);

void hkProductFeatures::initialize() {}

namespace bhkUtilFunctions { namespace RagdollSkeletonData {

const BSFixedString sBonePrefixSC("NPC");

}}  // namespace bhkUtilFunctions::RagdollSkeletonData

namespace bhkUtilFunctions {

void SetCallbackIsStairs(bool (*apfFunction)(unsigned int)) {
    pfGetMaterialStairCallback = apfFunction;
}

bool GetMaterialIsStairs(unsigned int aeMat) {
    if (pfGetMaterialStairCallback)
        return pfGetMaterialStairCallback(aeMat);
    return false;
}

NiAVObject *GetAVObjectFromBodyID(const hknpBSWorld &arWorld, hknpBodyId aBodyId) {
    bhkNPCollisionObject *pGetbhk = bhkNPCollisionObject::Getbhk(&arWorld, aBodyId);
    if (pGetbhk)
        return pGetbhk->GetSceneGraphObject();
    return 0;
}

NiAVObject *FindRootCollisionObject(NiAVObject *apPickObj, NiAVObject *apRefRoot) {
    NiAVObject *pret = apRefRoot;
    if (apPickObj && apRefRoot) {
        do {
            if (apPickObj->GetCollisionObject())
                pret = apPickObj;
            if (apPickObj == apRefRoot)
                break;
            apPickObj = apPickObj->GetParent();
        } while (apPickObj);
    }
    return pret;
}

}  // namespace bhkUtilFunctions

namespace {

ScaleDynamicMassFunctor::ScaleDynamicMassFunctor(float afScale) : fScale(afScale) {}

BSVisit::BSVisitControl ScaleDynamicMassFunctor::operator()(NiAVObject *apObject) {
    bhkNPCollisionObject *pGetbhkNPCollisionObject = bhkNPCollisionObject::GetbhkNPCollisionObject(apObject);
    float fMass = pGetbhkNPCollisionObject->GetMass();
    if (!pGetbhkNPCollisionObject->IsBodyStaticOrKeyframed() && fMass > 0.0f)
        pGetbhkNPCollisionObject->SetMass(fMass * fScale);
    return BSVisit::Continue;
}

MaterialData::MaterialData(const hknpBodyCinfo &arBodyCInfo) : FilterInfo(arBodyCInfo.m_collisionFilterInfo),
                           MaterialCRC(static_cast<unsigned int>(arBodyCInfo.m_shape->m_userData)) {}

bool operator==(const MaterialData &arMaterialA, const MaterialData &arMaterialB) {
    return arMaterialA.FilterInfo == arMaterialB.FilterInfo && arMaterialA.MaterialCRC == arMaterialB.MaterialCRC;
}

}  // namespace

namespace bhkUtilFunctions {

hknpCompressedMeshShape *GenerateCombinedShape(const hkLocalArray<hknpBodyCinfo> &arCombinedBodies, hkVector4f &arCombinedBodyPosOUT) {
    return TGenerateCombinedShape(arCombinedBodies, arCombinedBodyPosOUT);
}

hknpCompressedMeshShape *GenerateCombinedShape(const BSTObjectArena<hknpBodyCinfo, BSTObjectArenaScrapAlignAlloc<16>,
    32> &arCombinedBodies, hkVector4f &arCombinedBodyPosOUT) {
    return TGenerateCombinedShape(arCombinedBodies, arCombinedBodyPosOUT);
}

}  // namespace bhkUtilFunctions
