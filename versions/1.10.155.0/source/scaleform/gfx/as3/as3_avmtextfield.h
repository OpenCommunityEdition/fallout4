#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_avminteractiveobj.h"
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
        virtual bool HasASStyleSheet() const;
        virtual const Scaleform::GFx::Text::StyleManager * GetTextStyleManager() const;
        Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> pASStyleSheet;  // 0x28
    };
    Scaleform::GFx::AS3::AvmTextField::CSSHolder * GetCSSData() const;
    AvmTextField(Scaleform::GFx::TextField *);
    virtual const char * GetDefaultASClassName() const;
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
    virtual void CloneInternalData(const Scaleform::GFx::InteractiveObject *);
    virtual void CopyPhysicalProperties(const Scaleform::GFx::InteractiveObject *);
    virtual const char * GetAbsolutePath(Scaleform::String *) const;
    virtual unsigned int GetCursorType() const;
    virtual void OnFocus(Scaleform::GFx::InteractiveObject::FocusEventType, Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    virtual void OnGettingKeyboardFocus(unsigned int, Scaleform::GFx::FocusMovedType);
    virtual bool OnKeyEvent(const Scaleform::GFx::EventId &, int *);
    virtual bool OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType) const;
    virtual bool IsTabable() const;
    virtual bool HasStyleSheet() const;
    virtual void NotifyChanged();
    virtual void OnLinkEventEx(Scaleform::GFx::TextField::LinkEvent, unsigned int, unsigned int);
    virtual bool OnMouseEvent(const Scaleform::GFx::EventId &);
    virtual bool OnCharEvent(wchar_t, unsigned int);
    virtual void OnScroll();
    virtual bool OnEditorInsertingText(unsigned __int64, unsigned __int64, const wchar_t *, unsigned int);
    virtual bool OnEditorRemovingText(unsigned __int64, unsigned __int64, unsigned int);
    virtual bool UpdateTextFromVariable();
    virtual void UpdateVariable();
    virtual const Scaleform::GFx::Text::StyleManager * GetStyleSheet() const;
    Scaleform::GFx::TextField * GetTextField() const;
    Scaleform::GFx::TextFieldDef * GetTextFieldDef() const;
    void SetDirtyFlag();
    void UpdateAutosizeSettings();
    void ProceedImageSubstitution(Scaleform::GFx::AS3::VM &, int, const Scaleform::GFx::AS3::Value &);
};

inline AvmTextField *ToAvmTextField(InteractiveObject *obj) {
    return static_cast<AvmTextField *>(static_cast<AvmInteractiveObj *>(obj->GetAvmObjImpl()->ToAvmInteractiveObjBase()));
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
