#include "bscore/memorymanager.h"
#include "bsmain/bsmaterialobject.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsmultiindextrishape.h"
#include "bsshader/bsmultiindextrishapeutils.local.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/gamebryoenums.h"

namespace BSMultiIndexTriShapeUtils { extern bool bUseInverseWorldTransform; }

void BSMaterialObject::EnsureLoaded() {}

namespace BSMultiIndexTriShapeUtils {

void SetUseInverseWorldTransform(bool abUse) {
    bUseInverseWorldTransform = abUse;
}

DoProcessMultiIndexGeometry::DoProcessMultiIndexGeometry(const NiPoint3 &avWorldDirection, float afThreshold, bool &abProcessed) :
                                                         vWorldDirection(avWorldDirection), fThreshold(afThreshold),
                                                         bProcessed(abProcessed) {}

void HashToVector(unsigned int auiHash, NiPoint3 &arVector, float &afThreshold) {
    afThreshold = static_cast<float>(auiHash >> 18);
    arVector.x = static_cast<float>(auiHash & 0x3F) * 0.015873017f * 2.0f - 1.0f;
    arVector.y = static_cast<float>((auiHash >> 6) & 0x3F) * 0.015873017f * 2.0f - 1.0f;
    arVector.z = static_cast<float>((auiHash >> 12) & 0x3F) * 0.015873017f * 2.0f - 1.0f;
    arVector.Unitize();
}

}  // namespace BSMultiIndexTriShapeUtils

BSMultiIndexTriShapeUtils::DoProcessMultiIndexProjection::DoProcessMultiIndexProjection(const NiPoint3 &avWorldDirection, const NiTransform &akReferenceWorldTransform, NiAVObject *apRoot)
    : vWorldDirection(avWorldDirection), kReferenceWorldTransform(akReferenceWorldTransform), pRoot(apRoot) {}

namespace BSMultiIndexTriShapeUtils {

DoSetShaderProperty::DoSetShaderProperty(BSMultiIndexTriShape *apMITriShape, BSFadeNode *apFadeNode) : pMITriShape(apMITriShape),
                                         pFadeNode(apFadeNode) {}

DoProcessShaderProperty::DoProcessShaderProperty(BSMaterialObject *apMaterial, BSFadeNode *apFadeNode) : pMaterial(apMaterial),
                                                 pFadeNode(apFadeNode) {}

DoClearMultiIndexData::DoClearMultiIndexData() {}

BSVisit::BSVisitControl DoClearMultiIndexData::operator()(BSGeometry *apGeom) {
    BSMultiIndexTriShape *pMultiIndexTriShape = apGeom->IsMultiIndexTriShape();
    if (pMultiIndexTriShape)
        pMultiIndexTriShape->RemoveAdditionalTriList();
    return BSVisit::Continue;
}

}  // namespace BSMultiIndexTriShapeUtils
