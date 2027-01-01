#pragma once
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_displayobjcontainer.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_spritedef.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class MemoryHeap; struct ArrayDefaultPolicy; template <class T, int U, class V> class ArrayLH; }
namespace Scaleform { namespace GFx { class ASMovieRootBase; class ASString; class AvmSpriteBase; class CharPosInfo; class CharacterHandle; class DisplayObject; class DisplayObjectBase; class DrawingContext; class EventId; class FontHandle; class FontResource; class InteractiveObject; class MovieDef; class MovieDefImpl; class ResourceId; class Sprite; class SpriteDef; class StaticTextSnapshotData; class SwfEvent; class TimelineDef; struct CharacterCreateInfo; }}
namespace Scaleform { namespace Render { class TreeContainer; template <class T> class Matrix2x4; template <class T> class Point; template <class T> class Rect; }}

namespace Scaleform {

namespace GFx {

class AvmSpriteBase : public Scaleform::GFx::AvmDisplayObjContainerBase {
public:
    virtual Scaleform::GFx::DisplayObjectBase * AddDisplayObject(const Scaleform::GFx::CharPosInfo &, const Scaleform::GFx::ASString &, const Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> *, const void *, unsigned int, unsigned long, Scaleform::GFx::CharacterCreateInfo *, Scaleform::GFx::InteractiveObject *) = 0;
    virtual void AdvanceFrame(bool, float) = 0;
    virtual void ExecuteFrame0Events() = 0;
    virtual void ExecuteFrameTags(unsigned int) = 0;
    virtual void ExecuteInitActionFrameTags(unsigned int) = 0;
    virtual void ForceShutdown() = 0;
    virtual int GetLevel() const { return -1; }
    virtual bool IsLevelMovie() const = 0;
    virtual bool MustBeInPlaylist() const { return false; }
    virtual void SetHitAreaNotify(Scaleform::GFx::Sprite *) { }
    virtual bool CheckCandidateListLevel(int) const { return false; }
    virtual void CloneInternalData(const Scaleform::GFx::InteractiveObject *) = 0;
};

class Sprite : public Scaleform::GFx::DisplayObjContainer {
    enum {
        Flags_UpdateFrame = 1,
        Flags_HasLoopedPriv,
        Flags_Unloaded = 4,
        Flags_OnEventLoadCalled = 8,
        Flags_LoadedSeparately = 0x10,
        Flags_LockRoot = 0x20,
        Flags_SpriteDef = 0x40,
        Flags_OnLoadReqd = 0x80
    };

public:
    enum MouseState {
        UP,
        DOWN,
        OVER,
    };
    typedef Scaleform::Render::Matrix2x4<float> Matrix;
    virtual void SetName(const Scaleform::GFx::ASString &);
    virtual void OnEventXmlsocketOnxml();
    virtual void OnEventIntervalTimer();
    virtual void OnEventLoadProgress();
    virtual void OnIntervalTimer(void *);
protected:
    void SetLoadedSeparatelyFlag(bool v) {
        if (v)
            Flags |= Flags_LoadedSeparately;
        else
            Flags &= ~Flags_LoadedSeparately;
    }

    bool MustBeInPlaylist() const;
public:
    void SetUpdateFrame(bool v) {
        if (v)
            Flags |= Flags_UpdateFrame;
        else
            Flags &= ~Flags_UpdateFrame;
    }

    void SetHasLoopedPriv(bool v) {
        if (v)
            Flags |= Flags_HasLoopedPriv;
        else
            Flags &= ~Flags_HasLoopedPriv;
    }

    void SetOnEventLoadCalled(bool v) {
        if (v)
            Flags |= Flags_OnEventLoadCalled;
        else
            Flags &= ~Flags_OnEventLoadCalled;
    }

    void SetLockRoot(bool v) {
        if (v)
            Flags |= Flags_LockRoot;
        else
            Flags &= ~Flags_LockRoot;
    }

    void SetLoadedSeparately(bool);
    void SetOnLoadReqd(bool);
    bool IsUpdateFrame() const;
    bool IsOnEventLoadCalled() const { return (Flags >> 3) & 1; }
    bool IsLockRoot() const { return (Flags >> 5) & 1; }
    bool IsLoadedSeparately() const { return (Flags >> 4) & 1; }
    bool IsOnLoadReqd() const;
    virtual void CloneInternalData(const Scaleform::GFx::InteractiveObject *);
    void SetDirtyFlag();
    const Scaleform::GFx::Bool3W GetFocusEnabledFlag() const;
    void SetFocusEnabledFlag(bool);
    void UndefineFocusEnabledFlag();
    Sprite(Scaleform::GFx::TimelineDef *, Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::ASMovieRootBase *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId, bool);
    virtual ~Sprite();
    virtual void AdvanceFrame(bool, float);
    virtual Scaleform::GFx::CharacterDef * GetCharacterDef() const { return pDef; }
    virtual Scaleform::Render::Rect<float> GetBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    bool HasDrawingContext() const { return pDrawingAPI.GetPtr() != NULL; }
    virtual Scaleform::GFx::DrawingContext * GetDrawingContext();
    virtual Scaleform::Render::Rect<float> GetRectBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    virtual Scaleform::GFx::DisplayObjectBase::TopMostResult GetTopMostMouseEntity(const Scaleform::Render::Point<float> &, Scaleform::GFx::DisplayObjectBase::TopMostDescr *);
    virtual Scaleform::GFx::InteractiveObject * GetTopParent(bool) const;
    virtual Scaleform::Render::TreeContainer * GetRenderContainer();
    virtual Scaleform::GFx::CharacterDef::CharacterDefType GetType() const { return Scaleform::GFx::CharacterDef::Sprite; }
    virtual bool PointTestLocal(const Scaleform::Render::Point<float> &, unsigned char) const;
    virtual Scaleform::Render::Rect<float> GetFocusRect() const;
    virtual void ExecuteFrame0Events();
    virtual void ForceShutdown();
    virtual bool HasLooped() const { return (Flags >> 1) & 1; }
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType) const;
    virtual bool OnMouseEvent(const Scaleform::GFx::EventId &);
    virtual bool OnEvent(const Scaleform::GFx::EventId &);
    virtual void OnEventUnload();
    virtual void OnGettingKeyboardFocus(unsigned int, Scaleform::GFx::FocusMovedType);
    virtual bool OnKeyEvent(const Scaleform::GFx::EventId &, int *);
    virtual bool OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    virtual bool OnUnloading();
    virtual Scaleform::GFx::DisplayObjectBase * AddDisplayObject(const Scaleform::GFx::CharPosInfo &, const Scaleform::GFx::ASString &, const Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> *, const void *, unsigned int, unsigned long, Scaleform::GFx::CharacterCreateInfo *, Scaleform::GFx::InteractiveObject *);
    virtual void CreateAndReplaceDisplayObject(const Scaleform::GFx::CharPosInfo &, const Scaleform::GFx::ASString &, Scaleform::GFx::DisplayObjectBase **);
    virtual int CheckAdvanceStatus(bool);
    void DefaultOnEventLoad();
    void ExecuteFrameTags(unsigned int);
    void ExecuteInitActionFrameTags(unsigned int frame) {
        if (HasAvmObject())
            GetAvmSprite()->ExecuteInitActionFrameTags(frame);
    }

    virtual void ExecuteImportedInitActions(Scaleform::GFx::MovieDef *);
    virtual unsigned int GetCurrentFrame() const { return CurrentFrame; }
    unsigned int GetFrameCount() const { return pDef->GetFrameCount(); }
    unsigned long GetBytesLoaded() const;
    virtual Scaleform::GFx::Sprite * GetHitArea() const;
    virtual Scaleform::GFx::Sprite * GetHitAreaHolder() const { return pHitAreaHolder; }
    Scaleform::GFx::CharacterHandle * GetHitAreaHandle() const;
    int GetHitAreaIndex();
    virtual unsigned int GetLoadingFrame() const;
    void GetTextSnapshot(Scaleform::GFx::StaticTextSnapshotData *) const;
    virtual bool GetLabeledFrame(const char * label, unsigned int * frameNumber, bool translateNumbers) {
        return pDef->GetLabeledFrame(label, frameNumber, translateNumbers);
    }

    virtual Scaleform::GFx::PlayState GetPlayState() const { return IsMovieClip() ? PlayStatePriv : State_Stopped; }
    Scaleform::GFx::SpriteDef * GetSpriteDef() { return (Flags & Flags_SpriteDef) ? static_cast<SpriteDef *>(pDef.GetPtr()) : NULL; }
    Scaleform::GFx::TimelineDef * GetDef() const { return pDef; }
    Scaleform::GFx::DisplayObject * GetDisplayObjectByName(const Scaleform::GFx::ASString &, bool);
    virtual void GotoFrame(unsigned int);
    bool GotoLabeledFrame(const char *, int);
    void IncrementFrameAndCheckForLoop();
    bool IsLevelMovie() const;
    int GetLevel() const;
    virtual void PropagateNoAdvanceGlobalFlag();
    virtual void PropagateNoAdvanceLocalFlag();
    virtual void Restart();
    void SetHitAreaHolder(Scaleform::GFx::Sprite * phitAreaHolder) { pHitAreaHolder = phitAreaHolder; }
    void SetHitArea(Scaleform::GFx::Sprite *);
    virtual void SetPause(bool);
    virtual void SetPlayState(Scaleform::GFx::PlayState);
    void SetRootNodeLoadingStat(unsigned int, unsigned int);
    virtual void SetVisible(bool);
    void SetIMECandidateListFont(Scaleform::GFx::FontHandle *);
    void SetIMECandidateListFont(Scaleform::GFx::FontResource *);
    bool SwapDepths(int, int, unsigned int);
    int Transition(int, int) const;
    Scaleform::MemoryHeap * GetMovieHeap() const;
private:
    const Scaleform::GFx::AvmSpriteBase * GetAvmSprite() const { return GetAvmObjImpl()->ToAvmSpriteBase(); }
    Scaleform::GFx::AvmSpriteBase * GetAvmSprite() { return GetAvmObjImpl()->ToAvmSpriteBase(); }
    Scaleform::Ptr<Scaleform::GFx::TimelineDef> pDef;  // 0x110
    Scaleform::GFx::PlayState PlayStatePriv;  // 0x118
    unsigned int CurrentFrame;  // 0x11c
    Scaleform::Ptr<Scaleform::GFx::DrawingContext> pDrawingAPI;  // 0x120
    Scaleform::Ptr<Scaleform::GFx::CharacterHandle> pHitAreaHandle;  // 0x128
    Scaleform::GFx::Sprite * pHitAreaHolder;  // 0x130
    unsigned char Flags;  // 0x138
    Scaleform::GFx::Bool3W FocusEnabled;  // 0x139
public:
    Scaleform::GFx::Sprite::MouseState MouseStatePriv;  // 0x13c
};

}  // namespace GFx

}  // namespace Scaleform
