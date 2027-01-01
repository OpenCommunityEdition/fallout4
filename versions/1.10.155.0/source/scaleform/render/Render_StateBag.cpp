#include "scaleform/render/render_statebag.h"
#include "scaleform/render/render_statebag.local.h"

extern Scaleform::Render::StateData::Interface *StateType_Interfaces[11];

namespace Scaleform { namespace Render {

Render_States_ForceLinkClass::Render_States_ForceLinkClass() {
    StateData::InitDefaultStates_ForceLink();
}

StateData::Interface *StateData::Interface::FromStateType(StateType aeStateType) {
    return StateType_Interfaces[aeStateType];
}

StateData::Interface::Interface(StateType aeStateType) : Type(aeStateType) {
    StateType_Interfaces[aeStateType] = this;
}

}}  // namespace Scaleform::Render
