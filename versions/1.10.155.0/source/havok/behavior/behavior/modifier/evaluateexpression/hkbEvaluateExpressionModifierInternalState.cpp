#include "havok/behavior/behavior/modifier/evaluateexpression/hkbevaluateexpressionmodifierinternalstate.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/modifier/evaluateexpression/hkbevaluateexpressionmodifier.h"

hkReferencedObject *hkbEvaluateExpressionModifier::createInternalState() {
    return new hkbEvaluateExpressionModifierInternalState;
}
