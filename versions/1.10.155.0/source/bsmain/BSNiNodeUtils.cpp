#include "bsmain/bsninodeutils.local.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/gamebryoenums.h"

namespace BSNiNodeUtils {

ReparentSkinInstanceFunctor::ReparentSkinInstanceFunctor(NiNode *apNewParent) : pNewParent(apNewParent) {}

BSVisit::BSVisitControl ReparentSkinInstanceFunctor::operator()(NiAVObject *apAVObject) {
    if (apAVObject) {
        BSGeometry *pGeometry = apAVObject->IsGeometry();
        if (pGeometry && pGeometry->QSkinInstance())
            pGeometry->QSkinInstance()->SetRootParent(pNewParent);
    }
    return BSVisit::Continue;
}

}  // namespace BSNiNodeUtils
