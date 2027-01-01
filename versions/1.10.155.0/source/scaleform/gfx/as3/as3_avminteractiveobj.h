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
    virtual bool IsStage() const;
    virtual Scaleform::GFx::InteractiveObject * GetTopParent(bool) const;
    virtual Scaleform::GFx::AS3::AvmInteractiveObj * GetAvmTopParent(bool) const;
    virtual Scaleform::GFx::InteractiveObject * FindInsertToPlayList(Scaleform::GFx::InteractiveObject *);
    AvmInteractiveObj(Scaleform::GFx::InteractiveObject *);
    virtual ~AvmInteractiveObj();
    Scaleform::GFx::InteractiveObject * GetIntObj() const;
    virtual Scaleform::GFx::AvmInteractiveObjBase * ToAvmInteractiveObjBase();
    virtual Scaleform::GFx::AvmSpriteBase * ToAvmSpriteBase();
    virtual Scaleform::GFx::AvmButtonBase * ToAvmButttonBase();
    virtual Scaleform::GFx::AvmTextFieldBase * ToAvmTextFieldBase();
    virtual Scaleform::GFx::AvmDisplayObjContainerBase * ToAvmDispContainerBase();
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual bool OnUnloading(bool);
    virtual const char * GetAbsolutePath(Scaleform::String *) const;
    virtual bool ActsAsButton() const;
    virtual void CopyPhysicalProperties(const Scaleform::GFx::InteractiveObject *);
    virtual void CloneInternalData(const Scaleform::GFx::InteractiveObject *);
    virtual unsigned int GetCursorType() const;
    virtual bool OnEvent(const Scaleform::GFx::EventId &);
    virtual bool IsTabable() const;
    virtual void OnFocus(Scaleform::GFx::InteractiveObject::FocusEventType, Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    virtual void OnGettingKeyboardFocus(unsigned int, Scaleform::GFx::FocusMovedType);
    virtual bool OnKeyEvent(const Scaleform::GFx::EventId &, int *);
    virtual bool OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    bool OnFocusChange(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType, Scaleform::GFx::ProcessFocusKeyInfo *);
    virtual const char * GetDefaultASClassName() const;
    bool IsSprite() const;
    Scaleform::GFx::MovieDefImpl * GetDefImpl() const;
    Scaleform::GFx::MovieImpl * GetMovieImpl() const;
    Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject * GetAS3IntObj() const;
    void InsertChildToPlayList(Scaleform::GFx::InteractiveObject *);
    void MoveBranchInPlayList();
    virtual void ForceShutdown();
    void SetDoubleClickEnabled(bool);
    bool IsDoubleClickEnabled() const;
    unsigned int IncrementMouseOverCnt();
    unsigned int DecrementMouseOverCnt();
private:
    unsigned char MouseOverCnt;  // 0x40
    unsigned char Flags;  // 0x41
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
