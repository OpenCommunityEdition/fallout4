#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_button.h"
#include "scaleform/gfx/gfx_buttondef.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_input.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_keycodes.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace GFx {

Button::~Button() {}

void Button::SetDirtyFlag() {}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::Button::PropagateNoAdvanceGlobalFlag() {
    unsigned char bNoAdvance = IsNoAdvanceGlobalFlagSet();
    if (pASRoot->GetMovieImpl()) {
        for (int stateIdx = 0; stateIdx < 4; ++stateIdx) {
            StateCharacters *state = &States[stateIdx];
            for (unsigned __int64 i = 0; i < state->Characters.GetSize(); ++i) {
                DisplayObjectBase *ch = state->Characters.GetDataPtr()[i].Char;
                if (ch) {
                    InteractiveObject *pchar = static_cast<InteractiveObject *>(ch->IsInteractiveObject() ? ch : 0);
                    if (pchar) {
                        pchar->SetNoAdvanceGlobalFlag(IsNoAdvanceGlobalFlagSet() || bNoAdvance);
                        pchar->PropagateNoAdvanceGlobalFlag();
                        int res = pchar->CheckAdvanceStatus(pchar->IsOptAdvListFlagSet()
                            && !pchar->IsMarkedToRemoveFromOptimizedPlayList());
                        switch (res) {
                        case 1:
                            pchar->AddToOptimizedPlayList();
                            break;
                        case -1:
                            pchar->MarkToRemoveFromOptimizedPlayList();
                            break;
                        }
                    }
                }
            }
        }
    }
}

void Scaleform::GFx::Button::PropagateNoAdvanceLocalFlag() {
    bool localValue = IsNoAdvanceLocalFlagSet();
    if (!pASRoot->GetMovieImpl())
        return;
    for (unsigned __int64 state = 0; state < 4; ++state) {
        for (unsigned __int64 i = 0; i < States[state].Characters.GetSize(); ++i) {
            DisplayObjectBase *object = States[state].Characters.GetDataPtr()[i].Char;
            if (!object)
                continue;
            InteractiveObject *child = static_cast<InteractiveObject *>(object->IsInteractiveObject() ? object : 0);
            if (child) {
                child->SetNoAdvanceLocalFlag(IsNoAdvanceLocalFlagSet() || localValue);
                child->PropagateNoAdvanceLocalFlag();
                switch (child->CheckAdvanceStatus(child->IsOptAdvListFlagSet() && !child->IsMarkedToRemoveFromOptimizedPlayList())) {
                case 1:
                    child->AddToOptimizedPlayList();
                    break;
                case -1:
                    child->MarkToRemoveFromOptimizedPlayList();
                    break;
                }
            }
        }
    }
}

void Scaleform::GFx::Button::OnGettingKeyboardFocus(unsigned int type, Scaleform::GFx::FocusMovedType movedType) {
    if (movedType != GFx_FocusMovedByKeyboard)
        return;
    EventId kEventId;
    kEventId.Id = 8192;
    kEventId.WcharCode = 0;
    kEventId.KeyCode = 9;
    kEventId.AsciiCode = 0;
    kEventId.RollOverCnt = 0;
    kEventId.ControllerIndex = type;
    kEventId.KeysState.States = 0;
    kEventId.MouseWheelDelta = '\0';
    OnMouseEvent(kEventId);
}

namespace Scaleform { namespace GFx {

void Button::PropagateMouseEvent(const EventId &arEventId) {
    if (arEventId.Id == 8)
        DoMouseDrag(arEventId.ControllerIndex);
    OnEvent(arEventId);
}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::Button::SetStateChangeFlags(unsigned char flag) {
    Flags = Flags & 0xFFF0FFFF | (flag & 0xF) << 16;
    for (int g = 0; g < 4; ++g) {
        Scaleform::ArrayLH<CharToRec, 2, ArrayDefaultPolicy> *group = &States[g].Characters;
        for (unsigned __int64 i = 0; i < group->GetSize(); ++i) {
            DisplayObjectBase *entry = group->GetDataPtr()[i].Char;
            if (entry)
                entry->SetStateChangeFlags(flag);
        }
    }
}

namespace Scaleform { namespace GFx {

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
