#include "havok/behavior/utilities/variables/hkvariabletweakinghelper.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkVariableTweakingHelper::hkVariableTweakingHelper() {}

hkVariableTweakingHelper::~hkVariableTweakingHelper() {
    m_behavior->removeReference();
}
