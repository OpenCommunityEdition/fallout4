#include "havok/behavior/custom/modifier/bsdirectatcapturepose/bsdirectatcaptureposemodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"

void BSDirectAtCapturePoseModifier::activate(const hkbContext &arHkbContext) {
    m_capturePose = m_capturePoseOnActivate;
}
