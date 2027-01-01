#include "havok/behavior/custom/modifier/bsdirectatcapturepose/bsdirectatcaptureposemodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

BSDirectAtCapturePoseModifier::BSDirectAtCapturePoseModifier(const BSDirectAtCapturePoseModifier &arDirectAtCapturePoseModifier) :
                                                             hkbModifier(arDirectAtCapturePoseModifier),
                                                             m_capturePoseEventId(arDirectAtCapturePoseModifier.m_capturePoseEventId),
                                                             m_capturePoseOnActivate(arDirectAtCapturePoseModifier.m_capturePoseOnActivate), m_capturePose(arDirectAtCapturePoseModifier.m_capturePose) {}

hkbNode *BSDirectAtCapturePoseModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSDirectAtCapturePoseModifier(*this);
}

void BSDirectAtCapturePoseModifier::activate(const hkbContext &arHkbContext) {
    m_capturePose = m_capturePoseOnActivate;
}
