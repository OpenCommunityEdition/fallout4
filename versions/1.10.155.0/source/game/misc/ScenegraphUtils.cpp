#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bsutilities.h"
#include "bssystem/bsfixedstring.h"
#include "game/misc/scenegraphutils.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/gamebryoenums.h"
#ifdef BETAVERSION
#include <windows.h>
#endif

namespace ScenegraphUtils { namespace { bool AccumulateTransformToChildRec(const NiAVObject *, const NiAVObject *, NiTransform &); } }

#ifdef BETAVERSION
namespace { void OutputDebugRec(const NiAVObject &, unsigned int); }
#endif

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

bool ReparentChildrenByName(NiAVObject *apSceneRoot, const BSFixedString &arFrom, const BSFixedString &arTo, unsigned int auiChildIndex) {
    NiAVObject *pto = BSUtilities::GetObjectByName(apSceneRoot, arFrom);
    NiAVObject *pfrom = BSUtilities::GetObjectByName(apSceneRoot, arTo);
    NiNode *pfromNode = pto ? pto->IsNode() : 0;
    NiNode *ptoNode = pfrom ? pfrom->IsNode() : 0;
    bool bret = false;
    if (pfromNode && ptoNode) {
        if (auiChildIndex == 0xFFFFFFFF) {
            for (unsigned int ui = 0; ui < pfromNode->GetArrayCount(); ++ui) {
                NiAVObject *pchild = pfromNode->GetAt(ui);
                if (pchild) {
                    ptoNode->AttachChild(pchild, true);
                    bret = true;
                }
            }
        } else if (auiChildIndex < pfromNode->GetArrayCount()) {
            NiAVObject *pChild = pfromNode->GetAt(auiChildIndex);
            if (pChild) {
                ptoNode->AttachChild(pChild, true);
                bret = true;
            }
        }
    }
    return bret;
}

#ifdef BETAVERSION
void OutputDebug(const NiAVObject &ar3d) {
    OutputDebugStringA("Scenegraph Debug Output********************\n");
    OutputDebugRec(ar3d, 0);
    OutputDebugStringA("Scenegraph Debug Output End****************\n\n");
}
#endif

bool AccumulateTransformToChild(const NiAVObject *apParentObject, const NiAVObject *apChildObject, NiTransform &arTransf) {
    arTransf.MakeIdentity();
    if (apParentObject)
        arTransf.m_fScale = apParentObject->GetLocalTransform().m_fScale;
    return AccumulateTransformToChildRec(apParentObject, apChildObject, arTransf);
}

}  // namespace ScenegraphUtils
