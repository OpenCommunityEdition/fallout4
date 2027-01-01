#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphstringdata.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"

hkbBehaviorGraphData::hkbBehaviorGraphData() {
    m_variableInitialValues = new hkbVariableValueSet;
}

void hkbBehaviorGraphData::setStringData(hkbBehaviorGraphStringData *apHkbBehaviorGraphStringData) {
    m_stringData = apHkbBehaviorGraphStringData;
}
