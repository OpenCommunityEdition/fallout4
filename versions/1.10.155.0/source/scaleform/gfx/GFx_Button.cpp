#include "scaleform/gfx/gfx_button.h"
#include "scaleform/gfx/gfx_buttondef.h"
#include "scaleform/gfx/gfx_input.h"

namespace Scaleform { namespace GFx {

Button::~Button() {}

void Button::SetDirtyFlag() {}

void Button::PropagateMouseEvent(const EventId &arEventId) {
    if (arEventId.Id == 8)
        DoMouseDrag(arEventId.ControllerIndex);
    OnEvent(arEventId);
}

Button::ButtonState Button::GetButtonState(ButtonRecord::MouseState aeMouseState) {
    switch (aeMouseState) {
    case ButtonRecord::MouseOver:
        return Over;
    case ButtonRecord::MouseDown:
        return Down;
    case ButtonRecord::MouseUp:
        return Up;
    }
    return Up;
}

}}  // namespace Scaleform::GFx
