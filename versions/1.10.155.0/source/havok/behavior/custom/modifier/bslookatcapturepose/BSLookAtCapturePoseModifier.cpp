#include "havok/behavior/custom/modifier/bslookatcapturepose/bslookatcaptureposemodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

BSLookAtCapturePoseModifier::BSLookAtCapturePoseModifier(const BSLookAtCapturePoseModifier &arLookAtCapturePoseModifier) :
                                                         hkbModifier(arLookAtCapturePoseModifier),
                                                         m_capturePoseEventId(arLookAtCapturePoseModifier.m_capturePoseEventId),
                                                         m_capturePoseOnActivate(arLookAtCapturePoseModifier.m_capturePoseOnActivate),
                                                         m_capturePose(arLookAtCapturePoseModifier.m_capturePose) {}

hkbNode *BSLookAtCapturePoseModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSLookAtCapturePoseModifier(*this);
}

void BSLookAtCapturePoseModifier::activate(const hkbContext &arHkbContext) {
    m_capturePose = m_capturePoseOnActivate;
}
