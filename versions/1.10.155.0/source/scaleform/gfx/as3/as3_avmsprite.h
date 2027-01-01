#pragma once
#include "scaleform/gfx/as3/as3_avmdisplayobjcontainer.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_sprite.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_bitset.h"

namespace Scaleform { class String; struct ArrayDefaultPolicy; template <class T, int U, class V> class ArrayDH; template <class T, int U, class V> class ArrayLH; template <class T> class Ptr; }
namespace Scaleform { namespace GFx { class ASString; class AvmButtonBase; class AvmDisplayObjContainerBase; class AvmInteractiveObjBase; class AvmTextFieldBase; class CharPosInfo; class DisplayObjectBase; class DrawingContext; class EventId; class MovieDefImpl; class Sprite; class SpriteDef; class SwfEvent; class TimelineDef; struct CharacterCreateInfo; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Value; }}}
namespace Scaleform { namespace Render { template <class T> class Point; }}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class AvmSprite : public Scaleform::GFx::AS3::AvmDisplayObjContainer, public Scaleform::GFx::AvmSpriteBase {
    enum {
        Flag_ButtonMode = 1,
        Flag_NeedExecuteFrame,
        Flag_ChildrenCreated = 4
    };

protected:
    void SetChildrenCreatedFlag(bool v) {
        if (v)
            Flags |= Flag_ChildrenCreated;
        else
            Flags &= ~Flag_ChildrenCreated;
    }

public:
    AvmSprite(Scaleform::GFx::Sprite *);
    virtual ~AvmSprite();
    virtual Scaleform::GFx::AvmInteractiveObjBase * ToAvmInteractiveObjBase() { return static_cast<AvmInteractiveObj *>(this); }
    virtual Scaleform::GFx::AvmSpriteBase * ToAvmSpriteBase() { return this; }
    virtual Scaleform::GFx::AvmButtonBase * ToAvmButttonBase() { return 0; }
    virtual Scaleform::GFx::AvmTextFieldBase * ToAvmTextFieldBase() { return 0; }
    virtual Scaleform::GFx::AvmDisplayObjContainerBase * ToAvmDispContainerBase() { return static_cast<AvmDisplayObjContainer *>(this); }
    virtual bool OnEvent(const Scaleform::GFx::EventId &);
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual bool OnUnloading(bool);
    virtual bool HasEventHandler(const Scaleform::GFx::EventId &) const { return false; }
    virtual void CopyPhysicalProperties(const Scaleform::GFx::InteractiveObject *) { }
    virtual const char * GetAbsolutePath(Scaleform::String * ppath) const { return AvmDisplayObj::GetAbsolutePath(ppath); }
    virtual bool IsTabable() const;
    virtual void OnFocus(Scaleform::GFx::InteractiveObject::FocusEventType event, Scaleform::GFx::InteractiveObject * oldOrNewFocusCh, unsigned int controllerIdx, Scaleform::GFx::FocusMovedType fmt) {
        AvmDisplayObjContainer::OnFocus(event, oldOrNewFocusCh, controllerIdx, fmt);
    }

    virtual void OnGettingKeyboardFocus(unsigned int, Scaleform::GFx::FocusMovedType) { }
    virtual bool OnKeyEvent(const Scaleform::GFx::EventId &, int *) { return false; }
    virtual bool OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType) { return true; }
    Scaleform::GFx::Sprite * GetSprite() const { return static_cast<Sprite *>(pDispObj); }
    Scaleform::GFx::SpriteDef * GetSpriteDef() const { return GetSprite()->GetSpriteDef(); }
    Scaleform::GFx::TimelineDef * GetDef() const { return GetSprite()->GetDef(); }
    Scaleform::GFx::MovieDefImpl * GetDefImpl() const { return GetSprite()->GetDefImpl(); }
    bool IsUnloaded() const;
    bool IsEnabledFlagSet() const;
    virtual const char * GetDefaultASClassName() const { return "flash.display.Sprite"; }
    virtual void AdvanceFrame(bool, float);
    virtual Scaleform::GFx::DisplayObjectBase * AddDisplayObject(const Scaleform::GFx::CharPosInfo &, const Scaleform::GFx::ASString &, const Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> *, const void *, unsigned int, unsigned long, Scaleform::GFx::CharacterCreateInfo *, Scaleform::GFx::InteractiveObject *);
    virtual bool ActsAsButton() const;
    virtual bool IsLevelMovie() const;
    virtual void ForceShutdown();
    virtual unsigned int GetCursorType() const;
    virtual void ExecuteInitActionFrameTags(unsigned int);
    virtual void ExecuteFrame0Events();
    virtual void ExecuteFrameTags(unsigned int);
    virtual void CloneInternalData(const Scaleform::GFx::InteractiveObject *);
    virtual void FillTabableArray(Scaleform::GFx::InteractiveObject::FillTabableParams * params) {
        AvmDisplayObjContainer::FillTabableArray(params);
    }

    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType) const;
    virtual bool MustBeInPlaylist() const;
    void QueueFrameScript(unsigned int);
    bool GetFrameScript(unsigned int, Scaleform::GFx::AS3::Value *);
    bool HasFrameScript() const;
    unsigned int GetCurrentSprite() const { return GetSprite()->GetCurrentFrame(); }
    void SetButtonMode(bool v) {
        if (v)
            Flags |= Flag_ButtonMode;
        else
            Flags &= ~Flag_ButtonMode;
    }

    bool IsButtonMode() const { return Flags & 1; }
    void SetNeedExecuteFrameFlag(bool v) {
        if (v) {
            Flags |= Flag_NeedExecuteFrame;
            if (GetSprite()->IsInPlayList())
                GetSprite()->AddToOptimizedPlayList();
        }
        else
            Flags &= ~Flag_NeedExecuteFrame;
    }

    bool IsNeedExecuteFrameFlagSet() const { return (Flags >> 1) & 1; }
    void CreateChildren();
    bool IsChildrenCreatedFlagSet() const { return (Flags >> 2) & 1; }
    virtual bool GetObjectsUnderPoint(Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>, 2, Scaleform::ArrayDefaultPolicy> *, const Scaleform::Render::Point<float> &) const;
    Scaleform::GFx::DrawingContext * GetDrawingContext() const { return GetSprite()->GetDrawingContext(); }
    bool HasDrawingContext() const { return GetSprite()->HasDrawingContext(); }
    Scaleform::FixedBitSetLH<323> InitActionsExecuted;  // 0x58
    unsigned char Flags;  // 0x68
};

class AvmMovieClip : public Scaleform::GFx::AS3::AvmSprite {
public:
    AvmMovieClip(Scaleform::GFx::Sprite * psprite) : AvmSprite(psprite) { }
    virtual ~AvmMovieClip();
    virtual const char * GetDefaultASClassName() const { return "flash.display.MovieClip"; }
};

inline AvmSprite *ToAvmSprite(InteractiveObject *obj) {
    return static_cast<AvmSprite *>(static_cast<AvmDisplayObj *>(obj->GetAvmObjImpl()));
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
