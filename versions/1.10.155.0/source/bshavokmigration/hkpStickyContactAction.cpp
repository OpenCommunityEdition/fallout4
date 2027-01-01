#include "bshavokmigration/hkpstickycontactaction.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/dynamics/action/hkpaction.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/physics2012/dynamics/phantom/hkpphantom.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkpStickContactParam::hkpStickContactParam() :
    fStickTime(1.0f),
    fPostBreakGravityFactor(4.0f),
    fStretchLen(0.75f),
    fStretchSpdMin(0.3f),
    fStretchSpdMax(0.6f),
    bStayInPlace(false),
    bStretch(true),
    bUseAnchorBody(false) {
}

void hkpStickyContactAction::entityActivatedCallback(hkpEntity *apEntity) {}

void hkpStickyContactAction::GetConstructionParam(hkpStickContactParam &arParam) const {
    arParam.bStayInPlace = bStayInPlace;
    arParam.bStretch = bStretch;
    arParam.bUseAnchorBody = bUseAnchorBody;
    arParam.fPostBreakGravityFactor = fPostBreakGravityFactor;
    arParam.fStickTime = fStickTime;
    arParam.fStretchLen = fStretchLen;
    arParam.fStretchSpdMin = fStretchSpdMin;
    arParam.fStretchSpdMax = fStretchSpdDelta + fStretchSpdMin;
}

hkpAction *hkpStickyContactAction::clone(const hkArray<hkpEntity *, hkContainerHeapAllocator> &arArray,
                                         const hkArray<hkpPhantom *, hkContainerHeapAllocator> &arArray2) const {
    return 0;
}
