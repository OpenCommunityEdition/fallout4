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
    virtual Scaleform::GFx::AvmInteractiveObjBase * ToAvmInteractiveObjBase();
    virtual Scaleform::GFx::AvmSpriteBase * ToAvmSpriteBase();
    virtual Scaleform::GFx::AvmButtonBase * ToAvmButttonBase();
    virtual Scaleform::GFx::AvmTextFieldBase * ToAvmTextFieldBase();
    virtual Scaleform::GFx::AvmDisplayObjContainerBase * ToAvmDispContainerBase();
    virtual bool OnEvent(const Scaleform::GFx::EventId &);
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual bool OnUnloading(bool);
    virtual bool HasEventHandler(const Scaleform::GFx::EventId &) const;
    virtual bool ActsAsButton() const;
    virtual const char * GetAbsolutePath(Scaleform::String *) const;
    virtual unsigned int GetCursorType() const;
    virtual void CloneInternalData(const Scaleform::GFx::InteractiveObject *);
    virtual void CopyPhysicalProperties(const Scaleform::GFx::InteractiveObject *);
    virtual void OnFocus(Scaleform::GFx::InteractiveObject::FocusEventType, Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    virtual void OnGettingKeyboardFocus(unsigned int, Scaleform::GFx::FocusMovedType);
    virtual bool OnKeyEvent(const Scaleform::GFx::EventId &, int *);
    virtual bool OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType) const;
    virtual bool IsTabable() const;
    virtual void CreateCharacters();
    virtual bool OnMouseEvent(const Scaleform::GFx::EventId &);
    virtual bool OnButtonKeyEvent(const Scaleform::GFx::EventId &, int *);
    virtual void SwitchState(Scaleform::GFx::ButtonRecord::MouseState);
    virtual const char * GetDefaultASClassName() const;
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
    Scaleform::GFx::Button * GetButton() const;
    void SetStateObject(Scaleform::GFx::Button::ButtonState, Scaleform::GFx::DisplayObject *);
    void SwitchStateIntl(Scaleform::GFx::Button::ButtonState);
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
