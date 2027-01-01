#include "bscore/bsassert.h"
#include "bsmain/bsninodeutils.local.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/gamebryoenums.h"

#undef BS_FILE
#define BS_FILE "BSNiNodeUtils.cpp"

namespace BSNiNodeUtils {

ReparentSkinInstanceFunctor::ReparentSkinInstanceFunctor(NiNode *apNewParent) : pNewParent(apNewParent) {
    BSASSERT(22, apNewParent != 0, "Invalid parameter");
}

BSVisit::BSVisitControl ReparentSkinInstanceFunctor::operator()(NiAVObject *apAVObject) {
    if (apAVObject) {
        BSGeometry *pGeometry = apAVObject->IsGeometry();
        if (pGeometry && pGeometry->QSkinInstance())
            pGeometry->QSkinInstance()->SetRootParent(pNewParent);
    }
    return BSVisit::Continue;
}

}  // namespace BSNiNodeUtils
