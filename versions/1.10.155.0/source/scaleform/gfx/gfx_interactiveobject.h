#pragma once
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_states.h"

namespace Scaleform { class String; struct ArrayDefaultPolicy; template <class T, int U, class V> class ArrayDH; }
namespace Scaleform { namespace GFx { class ASMovieRootBase; class ASStringManager; class AvmInteractiveObjBase; class DisplayObjectBase; class EventId; class InteractiveObject; class MovieDefImpl; class MovieImpl; class ResourceId; }}
namespace Scaleform { namespace Render { class TreeContainer; class TreeNode; template <class T> class Rect; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; }}}

namespace Scaleform {

namespace GFx {

class InteractiveObject : public Scaleform::GFx::DisplayObject {
public:
    enum FocusEventType {
        KillFocus,
        SetFocus,
    };
    enum KeyMask {
        KeyMask_KeyPress = 0x10000,
        KeyMask_onKeyDown = 0x20000,
        KeyMask_onKeyUp = 0x40000,
        KeyMask_onClipEvent_keyDown = 0x80000,
        KeyMask_onClipEvent_keyUp = 0x100000,
        KeyMask_FocusedItemHandledMask = 0xffff,
    };
    enum FlagMasks {
        Mask_NoAdvanceLocal = 4,
        Mask_NoAdvanceGlobal = 8,
        Mask_Enabled = 16,
        Mask_TabEnabled = 96,
        Mask_FocusRect = 384,
        Mask_UseHandCursor = 0x600,
        Mask_HitTestDisable = 0x800,
        Mask_MouseDisabled = 0x1000,
        Mask_MouseChildrenDisabled = 0x2000,
        Mask_TrackAsMenu = 0x4000,
        Mask_TabChildrenDisabled = 0x8000,
        Mask_ChangedFlags = 0xf0000,
        Mask_ReqPartialAdvance = 0x100000,
        Mask_OptAdvList = 0x200000,
        Mask_MarkedToRemoveFromOptAdvList = 0x400000,
        Mask_OptAdvListMarker = 0x800000,
        Shift_ChangedFlags = 16,
    };
    struct FillTabableParams {
        FillTabableParams() : TabIndexed(false), InclFocusEnabled(false), TabChildrenInProto() { }
        Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327, Scaleform::ArrayDefaultPolicy> * Array;  // 0x0
        bool TabIndexed;  // 0x8
        bool InclFocusEnabled;  // 0x9
        Scaleform::GFx::Bool3W TabChildrenInProto;  // 0xa
        unsigned short FocusGroupMask;  // 0xc
        unsigned int ControllerIdx;  // 0x10
    };
    virtual bool IsFocusAllowed(Scaleform::GFx::MovieImpl *, unsigned int) const;
    virtual bool IsFocusAllowed(Scaleform::GFx::MovieImpl *, unsigned int);
    virtual bool IsTabable() const;
    virtual bool IsFocusRectEnabled() const;
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType) const;
    virtual void OnFocus(Scaleform::GFx::InteractiveObject::FocusEventType, Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    virtual void OnGettingKeyboardFocus(unsigned int, Scaleform::GFx::FocusMovedType) { }
    virtual bool OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType) { return true; }
    virtual Scaleform::Render::Rect<float> GetFocusRect() const { return GetBounds(Render::Matrix2x4<float>()); }
    virtual void CloneInternalData(const Scaleform::GFx::InteractiveObject *);
    virtual void SetPause(bool) { }
    virtual bool OnKeyEvent(const Scaleform::GFx::EventId & id, int * pkeyMask) { return OnEvent(id); }
    virtual bool OnCharEvent(unsigned long, unsigned int) { return false; }
    virtual bool OnMouseWheelEvent(int) { return false; }
    virtual void PropagateMouseEvent(const Scaleform::GFx::EventId & id) { OnEvent(id); }
    virtual bool OnMouseEvent(const Scaleform::GFx::EventId & id) { return OnEvent(id); }
    virtual void PropagateKeyEvent(const Scaleform::GFx::EventId & id, int * pkeyMask) { OnKeyEvent(id, pkeyMask); }
    virtual void SetDisplayCallback(void (*pdisplayCallback)(void *), void * displayCallbackUserPtr) {
        pDisplayCallback = pdisplayCallback;
        DisplayCallbackUserPtr = displayCallbackUserPtr;
    }
    virtual int CheckAdvanceStatus(bool) { return 0; }
    virtual void PropagateNoAdvanceGlobalFlag() { }
    virtual void PropagateNoAdvanceLocalFlag() { }
    virtual void PropagateFocusGroupMask(unsigned int focusGroupMask) { FocusGroupMask = focusGroupMask; }
    virtual unsigned int GetCurrentFrame() const { return 0; }
    virtual bool GetLabeledFrame(const char *, unsigned int *, bool) { return false; }
    virtual const Scaleform::String * GetFrameLabel(unsigned int, unsigned int *) { return 0; }
    virtual void GotoFrame(unsigned int) { }
    virtual unsigned int GetLoadingFrame() const { return 0; }
    virtual void ExecuteFrame0Events() { }
    virtual bool HasLooped() const { return false; }
    virtual void SetPlayState(Scaleform::GFx::PlayState) { }
    virtual Scaleform::GFx::PlayState GetPlayState() const { return Scaleform::GFx::State_Stopped; }
    virtual unsigned int GetCursorType() const;
    virtual void RemoveDisplayObject(Scaleform::GFx::DisplayObjectBase *) { }
protected:
    virtual Scaleform::Ptr<Scaleform::Render::TreeNode> CreateRenderNode(Scaleform::Render::ContextImpl::Context &) const;
public:
    void SetNoAdvanceLocalFlag(bool v) {
        if (v)
            Flags |= Mask_NoAdvanceLocal;
        else
            Flags &= ~Mask_NoAdvanceLocal;
    }

    void ClearNoAdvanceLocalFlag() { SetNoAdvanceLocalFlag(false); }
    bool IsNoAdvanceLocalFlagSet() const { return (Flags >> 2) & 1; }
    void SetOptAdvListFlag(bool v) {
        if (v)
            Flags |= Mask_OptAdvList;
        else
            Flags &= ~Mask_OptAdvList;
    }

    void ClearOptAdvListFlag() { Flags &= ~0x200000; }
    bool IsOptAdvListFlagSet() const { return (Flags >> 21) & 1; }
    void SetReqPartialAdvanceFlag(bool v) {
        if (v)
            Flags |= Mask_ReqPartialAdvance;
        else
            Flags &= ~Mask_ReqPartialAdvance;
    }

    void ClearReqPartialAdvanceFlag() { Flags &= ~0x100000; }
    bool IsReqPartialAdvanceFlagSet() const { return (Flags >> 20) & 1; }
    unsigned short GetFocusGroupMask();
    unsigned short GetFocusGroupMask() const;
    bool IsAdvanceDisabled() const { return (Flags & (Mask_NoAdvanceLocal | Mask_NoAdvanceGlobal)) != 0; }
    void SetNoAdvanceGlobalFlag(bool v) {
        if (v)
            Flags |= Mask_NoAdvanceGlobal;
        else
            Flags &= ~Mask_NoAdvanceGlobal;
    }

    void ClearNoAdvanceGlobalFlag() { SetNoAdvanceGlobalFlag(false); }
    bool IsNoAdvanceGlobalFlagSet() const { return (Flags >> 3) & 1; }
    void SetTrackAsMenuFlag(bool v) {
        if (v)
            Flags |= Mask_TrackAsMenu;
        else
            Flags &= ~Mask_TrackAsMenu;
    }

    void ClearTrackAsMenuFlag() { SetTrackAsMenuFlag(false); }
    bool IsTrackAsMenuFlagSet() const { return (Flags >> 14) & 1; }
    void SetEnabledFlag(bool v) {
        if (v)
            Flags |= Mask_Enabled;
        else
            Flags &= ~Mask_Enabled;
    }

    void ClearEnabledFlag() { SetEnabledFlag(false); }
    bool IsEnabledFlagSet() const { return (Flags >> 4) & 1; }
    void SetMouseDisabledFlag(bool v) {
        if (v)
            Flags |= Mask_MouseDisabled;
        else
            Flags &= ~Mask_MouseDisabled;
    }

    void ClearMouseDisabledFlag() { SetMouseDisabledFlag(false); }
    bool IsMouseDisabledFlagSet() const { return (Flags >> 12) & 1; }
    void SetMouseChildrenDisabledFlag(bool v) {
        if (v)
            Flags |= Mask_MouseChildrenDisabled;
        else
            Flags &= ~Mask_MouseChildrenDisabled;
    }

    void ClearMouseChildrenDisabledFlag() { SetMouseChildrenDisabledFlag(false); }
    bool IsMouseChildrenDisabledFlagSet() const { return (Flags >> 13) & 1; }
    void SetTabChildrenDisabledFlag(bool v) {
        if (v)
            Flags |= Mask_TabChildrenDisabled;
        else
            Flags &= ~Mask_TabChildrenDisabled;
    }

    void ClearTabChildrenDisabledFlag() { SetTabChildrenDisabledFlag(false); }
    bool IsTabChildrenDisabledFlagSet() const { return (Flags >> 15) & 1; }
    void SetTabEnabledFlag(bool v) {
        if (v)
            Flags |= Mask_TabEnabled;
        else {
            Flags &= ~0x20;
            Flags |= 0x40;
        }
    }

    void ClearTabEnabledFlag() { SetTabEnabledFlag(false); }
    void UndefineTabEnabledFlag() { Flags &= ~0x60; }
    bool IsTabEnabledFlagDefined() const { return (Flags & Mask_TabEnabled) != 0; }
    bool IsTabEnabledFlagTrue() const { return (Flags & Mask_TabEnabled) == Mask_TabEnabled; }
    bool IsTabEnabledFlagFalse() const { return IsTabEnabledFlagDefined() && !IsTabEnabledFlagTrue(); }
    void SetFocusRectFlag(bool v) {
        if (v)
            Flags |= Mask_FocusRect;
        else {
            Flags &= ~0x80;
            Flags |= 0x100;
        }
    }

    void ClearFocusRectFlag() { SetFocusRectFlag(false); }
    void UndefineFocusRectFlag() { Flags &= ~Mask_FocusRect; }
    bool IsFocusRectFlagDefined() const { return (Flags & 0x180) != 0; }
    bool IsFocusRectFlagTrue() const { return (Flags & Mask_FocusRect) == Mask_FocusRect; }
    bool IsFocusRectFlagFalse() const { return IsFocusRectFlagDefined() && !IsFocusRectFlagTrue(); }
    void SetUseHandCursorFlag(bool v) {
        if (v)
            Flags |= Mask_UseHandCursor;
        else {
            Flags &= ~0x200;
            Flags |= 0x400;
        }
    }

    void ClearUseHandCursorFlag() { SetUseHandCursorFlag(false); }
    void UndefineUseHandCursorFlag() { Flags &= ~Mask_UseHandCursor; }
    bool IsUseHandCursorFlagDefined() const { return (Flags & Mask_UseHandCursor) != 0; }
    bool IsUseHandCursorFlagTrue() const { return (Flags & Mask_UseHandCursor) == Mask_UseHandCursor; }
    bool IsUseHandCursorFlagFalse() const { return IsUseHandCursorFlagDefined() && !IsUseHandCursorFlagTrue(); }
    void SetHitTestDisableFlag(bool v) {
        if (v)
            Flags |= Mask_HitTestDisable;
        else
            Flags &= ~Mask_HitTestDisable;
    }

    void ClearHitTestDisableFlag() { SetHitTestDisableFlag(false); }
    bool IsHitTestDisableFlagSet() const { return (Flags >> 11) & 1; }
    void MarkToRemoveFromOptimizedPlayList() { Flags |= 0x400000; }
    void ClearMarkToRemoveFromOptimizedPlayListFlag() { Flags &= ~0x400000; }
    bool IsMarkedToRemoveFromOptimizedPlayList() const { return (Flags >> 22) & 1; }
    bool GetOptAdvListMarker() const { return (Flags >> 23) & 1; }
    void SetOptAdvListMarker(bool v) {
        if (v)
            Flags |= Mask_OptAdvListMarker;
        else
            Flags &= ~Mask_OptAdvListMarker;
    }

    bool IsValidOptAdvListMember(Scaleform::GFx::MovieImpl *) const;
    InteractiveObject(Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::ASMovieRootBase *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId);
    virtual ~InteractiveObject();
    virtual Scaleform::GFx::MovieDefImpl * GetResourceMovieDef() const;
    virtual void SetBlendMode(Scaleform::Render::BlendMode blend) {
        DisplayObjectBase::SetBlendMode(blend);
        SetDirtyFlag();
    }

    virtual Scaleform::Render::TreeContainer * GetRenderContainer();
    bool GetTrackAsMenu() const { return (Flags >> 14) & 1; }
    bool GetEnabled() const;
    bool IsTabIndexed() const { return TabIndex > 0; }
    int GetTabIndex() const { return TabIndex; }
    void SetTabIndex(int tabIndex) { TabIndex = tabIndex; }
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual bool OnUnloading();
    virtual void DoDisplayCallback() {
        if (pDisplayCallback)
            (*pDisplayCallback)(DisplayCallbackUserPtr);
    }

    void DoMouseDrag(unsigned int);
    void ModifyOptimizedPlayList() {
        switch (CheckAdvanceStatus(IsOptAdvListFlagSet() && !IsMarkedToRemoveFromOptimizedPlayList())) {
        case 1:
            AddToOptimizedPlayList();
            break;
        case -1:
            MarkToRemoveFromOptimizedPlayList();
            break;
        }
    }

    void AddToPlayList();
    void InsertToPlayListAfter(Scaleform::GFx::InteractiveObject *);
    bool IsInPlayList() const { return pPlayPrev || pPlayNext; }
    void AddToOptimizedPlayList();
    void RemoveFromPlayList();
    void RemoveFromOptimizedPlayList();
    void CopyPhysicalProperties(const Scaleform::GFx::InteractiveObject *);
    void MoveNameHandle(Scaleform::GFx::InteractiveObject *);
    virtual void SetStateChangeFlags(unsigned char ch) {
        Flags &= ~0xF0000;
        Flags |= (ch & 0xF) << 16;
    }
    virtual unsigned char GetStateChangeFlags() const {
        return static_cast<unsigned char>((Flags & Mask_ChangedFlags) >> Shift_ChangedFlags);
    }

    unsigned int IncrementRollOverCnt() { return RollOverCnt++; }
    unsigned int DecrementRollOverCnt() { return RollOverCnt > 0 ? --RollOverCnt : ~0u; }
    Scaleform::GFx::ASStringManager * GetStringManager() const;
    void RemoveDisplayObject();
    Scaleform::GFx::MovieDefImpl * GetDefImpl() const { return pDefImpl; }
    Scaleform::GFx::MovieImpl * GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
    int GetAVMVersion() const { return pASRoot->GetAVMVersion(); }
    bool IsAVM1() const { return GetAVMVersion() == 1; }
    bool IsAVM2() const { return GetAVMVersion() == 2; }
    bool ActsAsButton() const;
    void SetNextUnloaded(Scaleform::GFx::InteractiveObject * pnext) { pNextUnloaded = pnext; }
    const Scaleform::GFx::AvmInteractiveObjBase * GetAvmIntObj() const;
    Scaleform::GFx::AvmInteractiveObjBase * GetAvmIntObj();
    Scaleform::GFx::InteractiveObject * pPlayNext;  // 0x90
    Scaleform::GFx::InteractiveObject * pPlayPrev;  // 0x98
    union {
        Scaleform::GFx::InteractiveObject * pPlayNextOpt;  // 0xa0
        Scaleform::GFx::InteractiveObject * pNextUnloaded;  // 0xa0
    };
    Scaleform::GFx::InteractiveObject * pPlayPrevOpt;  // 0xa8
protected:
    Scaleform::Ptr<Scaleform::GFx::MovieDefImpl> pDefImpl;  // 0xb0
    unsigned long Flags;  // 0xb8
    short TabIndex;  // 0xbc
    unsigned short FocusGroupMask;  // 0xbe
    unsigned char RollOverCnt;  // 0xc0
public:
    void (*pDisplayCallback)(void *);  // 0xc8
    void * DisplayCallbackUserPtr;  // 0xd0
};

class AvmInteractiveObjBase : public Scaleform::GFx::AvmDisplayObjBase {
public:
    virtual bool ActsAsButton() const = 0;
    virtual unsigned int GetCursorType() const = 0;
    virtual void CloneInternalData(const Scaleform::GFx::InteractiveObject *) = 0;
    virtual void CopyPhysicalProperties(const Scaleform::GFx::InteractiveObject *) = 0;
    virtual void OnFocus(Scaleform::GFx::InteractiveObject::FocusEventType, Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType) = 0;
    virtual void OnGettingKeyboardFocus(unsigned int, Scaleform::GFx::FocusMovedType) = 0;
    virtual bool OnKeyEvent(const Scaleform::GFx::EventId &, int *) = 0;
    virtual bool OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType) = 0;
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType) const = 0;
    virtual bool IsTabable() const = 0;
};

inline bool InteractiveObject::ActsAsButton() const {
    return HasAvmObject() ? GetAvmIntObj()->ActsAsButton() : false;
}

inline const Scaleform::GFx::AvmInteractiveObjBase * InteractiveObject::GetAvmIntObj() const {
    return GetAvmObjImpl()->ToAvmInteractiveObjBase();
}

inline Scaleform::GFx::AvmInteractiveObjBase * InteractiveObject::GetAvmIntObj() {
    return GetAvmObjImpl()->ToAvmInteractiveObjBase();
}

}  // namespace GFx

}  // namespace Scaleform
