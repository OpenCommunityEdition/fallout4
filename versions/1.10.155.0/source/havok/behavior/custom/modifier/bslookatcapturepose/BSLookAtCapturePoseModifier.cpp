#include "havok/behavior/custom/modifier/bslookatcapturepose/bslookatcaptureposemodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"

void BSLookAtCapturePoseModifier::activate(const hkbContext &arHkbContext) {
    m_capturePose = m_capturePoseOnActivate;
}
