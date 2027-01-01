#include "havok/behavior/behavior/modifier/setworldfrommodel/hkbsetworldfrommodelmodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

namespace hkString { void memCpy(void *, const void *, int); }

hkbSetWorldFromModelModifier::hkbSetWorldFromModelModifier(const hkbSetWorldFromModelModifier &arHkbSetWorldFromModelModifier) :
                                                           hkbModifier(arHkbSetWorldFromModelModifier) {
    hkString::memCpy(&m_translation, &arHkbSetWorldFromModelModifier.m_translation, 34);
}

hkbNode *hkbSetWorldFromModelModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbSetWorldFromModelModifier(*this);
}

void hkbSetWorldFromModelModifier::predictiveModify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput,
                                                    float afValue) {
    modify(arHkbContext, arHkbGeneratorOutput);
}
