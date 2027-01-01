#pragma once
#include "scaleform/gfx/as3/as3_avmdisplayobj.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_types.h"

namespace Scaleform { class String; }
namespace Scaleform { namespace GFx { class AvmButtonBase; class AvmDisplayObjContainerBase; class AvmSpriteBase; class AvmTextFieldBase; class EventId; class MovieDefImpl; class MovieImpl; struct ProcessFocusKeyInfo; }}
namespace Scaleform { namespace GFx { namespace AS3 { class AvmInteractiveObj; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class InteractiveObject; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class AvmInteractiveObj : public Scaleform::GFx::AS3::AvmDisplayObj, public Scaleform::GFx::AvmInteractiveObjBase {
public:
    virtual bool IsStage() const { return false; }
    virtual Scaleform::GFx::InteractiveObject * GetTopParent(bool) const;
    virtual Scaleform::GFx::AS3::AvmInteractiveObj * GetAvmTopParent(bool) const;
    virtual Scaleform::GFx::InteractiveObject * FindInsertToPlayList(Scaleform::GFx::InteractiveObject *);
    AvmInteractiveObj(Scaleform::GFx::InteractiveObject *);
    virtual ~AvmInteractiveObj();
    Scaleform::GFx::InteractiveObject * GetIntObj() const;
    virtual Scaleform::GFx::AvmInteractiveObjBase * ToAvmInteractiveObjBase();
    virtual Scaleform::GFx::AvmSpriteBase * ToAvmSpriteBase() { return 0; }
    virtual Scaleform::GFx::AvmButtonBase * ToAvmButttonBase() { return 0; }
    virtual Scaleform::GFx::AvmTextFieldBase * ToAvmTextFieldBase() { return 0; }
    virtual Scaleform::GFx::AvmDisplayObjContainerBase * ToAvmDispContainerBase() { return 0; }
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual bool OnUnloading(bool);
    virtual const char * GetAbsolutePath(Scaleform::String *) const;
    virtual bool ActsAsButton() const;
    virtual void CopyPhysicalProperties(const Scaleform::GFx::InteractiveObject *);
    virtual void CloneInternalData(const Scaleform::GFx::InteractiveObject *);
    virtual unsigned int GetCursorType() const { return 0; }
    virtual bool OnEvent(const Scaleform::GFx::EventId &);
    virtual bool IsTabable() const;
    virtual void OnFocus(Scaleform::GFx::InteractiveObject::FocusEventType, Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    virtual void OnGettingKeyboardFocus(unsigned int, Scaleform::GFx::FocusMovedType) { }
    virtual bool OnKeyEvent(const Scaleform::GFx::EventId &, int *) { return false; }
    virtual bool OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType) { return true; }
    bool OnFocusChange(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType, Scaleform::GFx::ProcessFocusKeyInfo *);
    virtual const char * GetDefaultASClassName() const { return "flash.display.InteractiveObject"; }
    bool IsSprite() const;
    Scaleform::GFx::MovieDefImpl * GetDefImpl() const;
    Scaleform::GFx::MovieImpl * GetMovieImpl() const;
    Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject * GetAS3IntObj() const;
    void InsertChildToPlayList(Scaleform::GFx::InteractiveObject *);
    void MoveBranchInPlayList();
    virtual void ForceShutdown();
    void SetDoubleClickEnabled(bool);
    bool IsDoubleClickEnabled() const { return (Flags >> 1) & 1; }
    unsigned int IncrementMouseOverCnt();
    unsigned int DecrementMouseOverCnt();
private:
    unsigned char MouseOverCnt;  // 0x40
    unsigned char Flags;  // 0x41
};

inline AvmInteractiveObj *ToAvmInteractiveObj(InteractiveObject *obj) {
    return obj ? static_cast<AvmInteractiveObj *>(obj->GetAvmObjImpl()->ToAvmInteractiveObjBase()) : 0;
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
