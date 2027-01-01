#include "havok/behavior/custom/modifier/bsassignvariables/bsassignvariablesmodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

BSAssignVariablesModifier::BSAssignVariablesModifier() : hkbModifier(static_cast<hkbNodeType>(125)), m_floatVariable1(0.0f),
                                                     m_floatValue1(0.0f), m_floatVariable2(0.0f), m_floatValue2(0.0f),
                                                     m_floatVariable3(0.0f), m_floatValue3(0.0f), m_floatVariable4(0.0f),
                                                     m_floatValue4(0.0f), m_floatVariable5(0.0f), m_floatValue5(0.0f),
                                                     m_floatVariable6(0.0f), m_floatValue6(0.0f), m_floatVariable7(0.0f),
                                                     m_floatValue7(0.0f), m_floatVariable8(0.0f), m_floatValue8(0.0f),
                                                     m_floatVariable9(0.0f), m_floatValue9(0.0f), m_floatVariable10(0.0f),
                                                     m_floatValue10(0.0f), m_floatVariable11(0.0f), m_floatValue11(0.0f),
                                                     m_floatVariable12(0.0f), m_floatValue12(0.0f), m_floatVariable13(0.0f),
                                                     m_floatValue13(0.0f), m_floatVariable14(0.0f), m_floatValue14(0.0f),
                                                     m_floatVariable15(0.0f), m_floatValue15(0.0f), m_floatVariable16(0.0f),
                                                     m_floatValue16(0.0f), m_floatVariable17(0.0f), m_floatValue17(0.0f),
                                                     m_floatVariable18(0.0f), m_floatValue18(0.0f), m_floatVariable19(0.0f),
                                                     m_floatValue19(0.0f), m_floatVariable20(0.0f), m_floatValue20(0.0f),
                                                     m_intVariable1(0), m_intValue1(0), m_intVariable2(0), m_intValue2(0),
                                                     m_intVariable3(0), m_intValue3(0), m_intVariable4(0), m_intValue4(0) {}

hkbNode *BSAssignVariablesModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSAssignVariablesModifier(*this);
}
