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
protected:
    void SetChildrenCreatedFlag(bool);
public:
    AvmSprite(Scaleform::GFx::Sprite *);
    virtual ~AvmSprite();
    virtual Scaleform::GFx::AvmInteractiveObjBase * ToAvmInteractiveObjBase();
    virtual Scaleform::GFx::AvmSpriteBase * ToAvmSpriteBase();
    virtual Scaleform::GFx::AvmButtonBase * ToAvmButttonBase() { return 0; }
    virtual Scaleform::GFx::AvmTextFieldBase * ToAvmTextFieldBase() { return 0; }
    virtual Scaleform::GFx::AvmDisplayObjContainerBase * ToAvmDispContainerBase();
    virtual bool OnEvent(const Scaleform::GFx::EventId &);
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual bool OnUnloading(bool);
    virtual bool HasEventHandler(const Scaleform::GFx::EventId &) const { return false; }
    virtual void CopyPhysicalProperties(const Scaleform::GFx::InteractiveObject *) { }
    virtual const char * GetAbsolutePath(Scaleform::String *) const;
    virtual bool IsTabable() const;
    virtual void OnFocus(Scaleform::GFx::InteractiveObject::FocusEventType, Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    virtual void OnGettingKeyboardFocus(unsigned int, Scaleform::GFx::FocusMovedType) { }
    virtual bool OnKeyEvent(const Scaleform::GFx::EventId &, int *) { return false; }
    virtual bool OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType) { return true; }
    Scaleform::GFx::Sprite * GetSprite() const;
    Scaleform::GFx::SpriteDef * GetSpriteDef() const;
    Scaleform::GFx::TimelineDef * GetDef() const;
    Scaleform::GFx::MovieDefImpl * GetDefImpl() const;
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
    virtual void FillTabableArray(Scaleform::GFx::InteractiveObject::FillTabableParams *);
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType) const;
    virtual bool MustBeInPlaylist() const;
    void QueueFrameScript(unsigned int);
    bool GetFrameScript(unsigned int, Scaleform::GFx::AS3::Value *);
    bool HasFrameScript() const;
    unsigned int GetCurrentSprite() const;
    void SetButtonMode(bool);
    bool IsButtonMode() const { return Flags & 1; }
    void SetNeedExecuteFrameFlag(bool);
    bool IsNeedExecuteFrameFlagSet() const { return (Flags >> 1) & 1; }
    void CreateChildren();
    bool IsChildrenCreatedFlagSet() const { return (Flags >> 2) & 1; }
    virtual bool GetObjectsUnderPoint(Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>, 2, Scaleform::ArrayDefaultPolicy> *, const Scaleform::Render::Point<float> &) const;
    Scaleform::GFx::DrawingContext * GetDrawingContext() const;
    bool HasDrawingContext() const;
    Scaleform::FixedBitSetLH<323> InitActionsExecuted;  // 0x58
    unsigned char Flags;  // 0x68
};

class AvmMovieClip : public Scaleform::GFx::AS3::AvmSprite {
public:
    AvmMovieClip(Scaleform::GFx::Sprite *);
    virtual ~AvmMovieClip();
    virtual const char * GetDefaultASClassName() const { return "flash.display.MovieClip"; }
};

inline AvmSprite *ToAvmSprite(InteractiveObject *obj) {
    return static_cast<AvmSprite *>(static_cast<AvmDisplayObj *>(obj->GetAvmObjImpl()));
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
