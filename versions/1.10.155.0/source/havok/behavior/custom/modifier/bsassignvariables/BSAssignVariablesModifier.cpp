#include "havok/behavior/custom/modifier/bsassignvariables/bsassignvariablesmodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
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

void BSAssignVariablesModifier::activate(const hkbContext &arHkbContext) {
    if (m_enable) {
        m_floatVariable1 = m_floatValue1;
        m_floatVariable2 = m_floatValue2;
        m_floatVariable3 = m_floatValue3;
        m_floatVariable4 = m_floatValue4;
        m_floatVariable5 = m_floatValue5;
        m_floatVariable6 = m_floatValue6;
        m_floatVariable7 = m_floatValue7;
        m_floatVariable8 = m_floatValue8;
        m_floatVariable9 = m_floatValue9;
        m_floatVariable10 = m_floatValue10;
        m_floatVariable11 = m_floatValue11;
        m_floatVariable12 = m_floatValue12;
        m_floatVariable13 = m_floatValue13;
        m_floatVariable14 = m_floatValue14;
        m_floatVariable15 = m_floatValue15;
        m_floatVariable16 = m_floatValue16;
        m_floatVariable17 = m_floatValue17;
        m_floatVariable18 = m_floatValue18;
        m_floatVariable19 = m_floatValue19;
        m_floatVariable20 = m_floatValue20;
        m_intVariable1 = m_intValue1;
        m_intVariable2 = m_intValue2;
        m_intVariable3 = m_intValue3;
        m_intVariable4 = m_intValue4;
    }
}
