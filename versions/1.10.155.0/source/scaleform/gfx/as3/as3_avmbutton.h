#pragma once
#include "scaleform/gfx/as3/as3_avminteractiveobj.h"
#include "scaleform/gfx/gfx_button.h"
#include "scaleform/gfx/gfx_buttondef.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_types.h"

namespace Scaleform { class String; }
namespace Scaleform { namespace GFx { class AvmDisplayObjContainerBase; class AvmInteractiveObjBase; class AvmSpriteBase; class AvmTextFieldBase; class ButtonDef; class DisplayObject; class DisplayObjectBase; class EventId; }}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class AvmButton : public Scaleform::GFx::AS3::AvmInteractiveObj, public Scaleform::GFx::AvmButtonBase {
public:
    AvmButton(Scaleform::GFx::Button *);
    virtual Scaleform::GFx::AvmInteractiveObjBase * ToAvmInteractiveObjBase() { return static_cast<AvmInteractiveObj *>(this); }
    virtual Scaleform::GFx::AvmSpriteBase * ToAvmSpriteBase() { return 0; }
    virtual Scaleform::GFx::AvmButtonBase * ToAvmButttonBase() {
        if (this)
            return this;
        return 0;
    }
    virtual Scaleform::GFx::AvmTextFieldBase * ToAvmTextFieldBase() { return 0; }
    virtual Scaleform::GFx::AvmDisplayObjContainerBase * ToAvmDispContainerBase() { return 0; }
    virtual bool OnEvent(const Scaleform::GFx::EventId &arEventId) { return Scaleform::GFx::AS3::AvmInteractiveObj::OnEvent(arEventId); }
    virtual void OnEventLoad() { AvmDisplayObj::OnEventLoad(); }
    virtual void OnEventUnload() { Scaleform::GFx::AS3::AvmDisplayObj::OnEventUnload(); }
    virtual bool OnUnloading(bool) { return true; }
    virtual bool HasEventHandler(const Scaleform::GFx::EventId &) const { return false; }
    virtual bool ActsAsButton() const { return true; }
    virtual const char *GetAbsolutePath(Scaleform::String *apString) const {
        return Scaleform::GFx::AS3::AvmDisplayObj::GetAbsolutePath(apString);
    }
    virtual unsigned int GetCursorType() const;
    virtual void CloneInternalData(const Scaleform::GFx::InteractiveObject *) { }
    virtual void CopyPhysicalProperties(const Scaleform::GFx::InteractiveObject *) { }
    virtual void OnFocus(Scaleform::GFx::InteractiveObject::FocusEventType event, Scaleform::GFx::InteractiveObject * oldOrNewFocusCh, unsigned int controllerIdx, Scaleform::GFx::FocusMovedType fmt) {
        AvmInteractiveObj::OnFocus(event, oldOrNewFocusCh, controllerIdx, fmt);
    }

    virtual void OnGettingKeyboardFocus(unsigned int, Scaleform::GFx::FocusMovedType) { }
    virtual bool OnKeyEvent(const Scaleform::GFx::EventId &, int *) { return false; }
    virtual bool OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType) { return true; }
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType) const { return true; }
    virtual bool IsTabable() const {
        if (!GetIntObj()->GetVisible())
            return false;
        if (GetIntObj()->IsTabEnabledFlagDefined())
            return GetIntObj()->IsTabEnabledFlagTrue();
        return GetIntObj()->GetTabIndex() > 0;
    }

    virtual void CreateCharacters();
    virtual bool OnMouseEvent(const Scaleform::GFx::EventId &);
    virtual bool OnButtonKeyEvent(const Scaleform::GFx::EventId &, int *);
    virtual void SwitchState(Scaleform::GFx::ButtonRecord::MouseState);
    virtual const char * GetDefaultASClassName() const { return "flash.display.SimpleButton"; }
    Scaleform::GFx::DisplayObject * GetUpStateObject() const;
    void SetUpStateObject(Scaleform::GFx::DisplayObject *);
    Scaleform::GFx::DisplayObject * GetOverStateObject() const;
    void SetOverStateObject(Scaleform::GFx::DisplayObject *);
    Scaleform::GFx::DisplayObject * GetDownStateObject() const;
    void SetDownStateObject(Scaleform::GFx::DisplayObject *);
    Scaleform::GFx::DisplayObject * GetHitStateObject() const;
    void SetHitStateObject(Scaleform::GFx::DisplayObject *);
    virtual bool DetachChild(Scaleform::GFx::DisplayObjectBase *);
private:
    Scaleform::GFx::ButtonDef * GetButtonDef() const;
    Scaleform::GFx::Button * GetButton() const { return static_cast<Scaleform::GFx::Button *>(pDispObj); }
    void SetStateObject(Scaleform::GFx::Button::ButtonState, Scaleform::GFx::DisplayObject *);
    void SwitchStateIntl(Scaleform::GFx::Button::ButtonState);
};

inline AvmButton *ToAvmButton(DisplayObject *obj) {
    return static_cast<AvmButton *>(ToAvmDisplayObj(obj));
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
