#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_avminteractiveobj.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_stylesheet.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_textfield.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/gfx/text/text_stylesheet.h"

namespace Scaleform { class String; }
namespace Scaleform { namespace GFx { class AvmButtonBase; class AvmDisplayObjContainerBase; class AvmInteractiveObjBase; class AvmSpriteBase; class EventId; struct TextFieldDef; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text { class StyleSheet; }}}}}
namespace Scaleform { namespace GFx { namespace Text { class StyleManager; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class AvmTextField : public Scaleform::GFx::AS3::AvmInteractiveObj, public Scaleform::GFx::AvmTextFieldBase {
public:
    struct CSSHolder : public Scaleform::GFx::TextField::CSSHolderBase {
        virtual bool HasASStyleSheet() const { return pASStyleSheet != 0; }
        virtual const Scaleform::GFx::Text::StyleManager * GetTextStyleManager() const {
            return pASStyleSheet ? pASStyleSheet->GetTextStyleManager() : NULL;
        }

        Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> pASStyleSheet;  // 0x28
    };
    Scaleform::GFx::AS3::AvmTextField::CSSHolder * GetCSSData() const {
        return static_cast<Scaleform::GFx::AS3::AvmTextField::CSSHolder *>(static_cast<Scaleform::GFx::TextField *>(pDispObj)->GetCSSData());
    }
    AvmTextField(Scaleform::GFx::TextField *);
    virtual const char * GetDefaultASClassName() const { return "flash.text.TextField"; }
    virtual Scaleform::GFx::AvmInteractiveObjBase * ToAvmInteractiveObjBase() { return static_cast<AvmInteractiveObj *>(this); }
    virtual Scaleform::GFx::AvmSpriteBase * ToAvmSpriteBase() { return 0; }
    virtual Scaleform::GFx::AvmButtonBase * ToAvmButttonBase() { return 0; }
    virtual Scaleform::GFx::AvmTextFieldBase * ToAvmTextFieldBase() {
        if (this)
            return this;
        return 0;
    }
    virtual Scaleform::GFx::AvmDisplayObjContainerBase * ToAvmDispContainerBase() { return 0; }
    virtual bool OnEvent(const Scaleform::GFx::EventId &arEventId) { return Scaleform::GFx::AS3::AvmDisplayObj::OnEvent(arEventId); }
    virtual void OnEventLoad();
    virtual void OnEventUnload() { Scaleform::GFx::AS3::AvmDisplayObj::OnEventUnload(); }
    virtual bool OnUnloading(bool) { return true; }
    virtual bool HasEventHandler(const Scaleform::GFx::EventId &) const { return false; }
    virtual bool ActsAsButton() const { return false; }
    virtual void CloneInternalData(const Scaleform::GFx::InteractiveObject *) { }
    virtual void CopyPhysicalProperties(const Scaleform::GFx::InteractiveObject *) { }
    virtual const char *GetAbsolutePath(Scaleform::String *apString) const {
        return Scaleform::GFx::AS3::AvmDisplayObj::GetAbsolutePath(apString);
    }
    virtual unsigned int GetCursorType() const { return 0; }
    virtual void OnFocus(Scaleform::GFx::InteractiveObject::FocusEventType event, Scaleform::GFx::InteractiveObject * oldOrNewFocusCh, unsigned int controllerIdx, Scaleform::GFx::FocusMovedType fmt) {
        AvmInteractiveObj::OnFocus(event, oldOrNewFocusCh, controllerIdx, fmt);
    }

    virtual void OnGettingKeyboardFocus(unsigned int, Scaleform::GFx::FocusMovedType) { }
    virtual bool OnKeyEvent(const Scaleform::GFx::EventId & id, int * pkeyMask) {
        if (HasAS3Obj())
            GetAS3Obj()->Dispatch(id, pDispObj);
        return false;
    }

    virtual bool OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType) { return true; }
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType aeFocusMovedType) const {
        if (aeFocusMovedType == Scaleform::GFx::GFx_FocusMovedByKeyboard)
            return !static_cast<Scaleform::GFx::TextField *>(pDispObj)->IsReadOnly();
        return true;
    }
    virtual bool IsTabable() const;
    virtual bool HasStyleSheet() const;
    virtual void NotifyChanged();
    virtual void OnLinkEventEx(Scaleform::GFx::TextField::LinkEvent, unsigned int, unsigned int);
    virtual bool OnMouseEvent(const Scaleform::GFx::EventId &);
    virtual bool OnCharEvent(wchar_t, unsigned int);
    virtual void OnScroll();
    virtual bool OnEditorInsertingText(unsigned __int64, unsigned __int64, const wchar_t *, unsigned int);
    virtual bool OnEditorRemovingText(unsigned __int64, unsigned __int64, unsigned int);
    virtual bool UpdateTextFromVariable() { return false; }
    virtual void UpdateVariable() { }
    virtual const Scaleform::GFx::Text::StyleManager * GetStyleSheet() const;
    Scaleform::GFx::TextField * GetTextField() const { return static_cast<Scaleform::GFx::TextField *>(pDispObj); }
    Scaleform::GFx::TextFieldDef * GetTextFieldDef() const;
    void SetDirtyFlag() { static_cast<Scaleform::GFx::TextField *>(pDispObj)->SetDirtyFlag(); }
    void UpdateAutosizeSettings();
    void ProceedImageSubstitution(Scaleform::GFx::AS3::VM &, int, const Scaleform::GFx::AS3::Value &);
};

inline AvmTextField *ToAvmTextField(InteractiveObject *obj) {
    return static_cast<AvmTextField *>(static_cast<AvmInteractiveObj *>(obj->GetAvmObjImpl()->ToAvmInteractiveObjBase()));
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
