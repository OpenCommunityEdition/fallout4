#include "bshavok/bhknpcollisionobject.h"
#include "game/misc/scenegraphutils.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/gamebryoenums.h"

namespace ScenegraphUtils { namespace { bool AccumulateTransformToChildRec(const NiAVObject *, const NiAVObject *, NiTransform &); } }

namespace {

FindCollisionObjectFunctor::FindCollisionObjectFunctor() {
    pFound = 0;
}

BSVisit::BSVisitControl FindCollisionObjectFunctor::operator()(NiAVObject *apObject) {
    bhkNPCollisionObject *pGetbhkNPCollisionObject = bhkNPCollisionObject::GetbhkNPCollisionObject(apObject);
    pFound = pGetbhkNPCollisionObject;
    return static_cast<BSVisit::BSVisitControl>(pGetbhkNPCollisionObject != 0);
}

}  // namespace

namespace ScenegraphUtils {

bool AccumulateTransformToChild(const NiAVObject *apParentObject, const NiAVObject *apChildObject, NiTransform &arTransf) {
    arTransf.MakeIdentity();
    if (apParentObject)
        arTransf.m_fScale = apParentObject->GetLocalTransform().m_fScale;
    return AccumulateTransformToChildRec(apParentObject, apChildObject, arTransf);
}

}  // namespace ScenegraphUtils
