#include "scaleform/render/render_statebag.h"

extern Scaleform::Render::StateData::Interface *StateType_Interfaces[11];

namespace Scaleform { namespace Render {

StateData::Interface *StateData::Interface::FromStateType(StateType aeStateType) {
    return StateType_Interfaces[aeStateType];
}

}}  // namespace Scaleform::Render
