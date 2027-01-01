#pragma once
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_event.h"
#include "scaleform/gfx/gfx_input.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_constants.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_screentoworld.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { class AmpMovieObjectDesc; class AmpStats; class File; class Log; class MemoryHeap; class StatBag; class String; struct ArrayDefaultPolicy; template <class T, class U, class V, class W, class X> class HashSet; template <class T, class U> class HashsetCachedEntry; template <class T, int U, class V> class ArrayPOD; template <class T, int U> struct AllocatorGH; template <class T> class FixedSizeHash; }
namespace Scaleform { namespace GFx { class ASIntervalTimerIntf; class ASMovieRootBase; class ASStringManager; class CharacterHandle; class DisplayObjContainer; class DisplayObject; class DisplayObjectBase; class DrawingContext; class ExternalInterface; class ExternalLibPtr; class FSCommandHandler; class FontManager; class FontManagerStates; class FontResource; class IMECandidateListStyle; class ImageResource; class InteractiveObject; class LoadQueueEntry; class LoadQueueEntryMT; class LoadStates; class LoaderImpl; class MovieDef; class MovieDefImpl; class MovieDefRootNode; class MovieImpl; class MultitouchInterface; class Sprite; class StateBag; class StateBagImpl; class UserEventHandler; struct ASStringNode; struct FocusGroupDescr; struct ProcessFocusKeyInfo; struct ResourceBindData; }}
namespace Scaleform { namespace Render { class DrawableImageContext; class Font; class ThreadCommandQueue; class TreeContainer; class TreeNode; class TreeRoot; class TreeShape; template <class T> class Matrix3x4; template <class T> class Matrix4x4; }}
namespace Scaleform { namespace Render { namespace Text { class Allocator; }}}

namespace Scaleform {

namespace GFx {

class MovieDefRootNode : public Scaleform::ListNode<Scaleform::GFx::MovieDefRootNode>, public Scaleform::NewOverrideBase<327> {
public:
    virtual ~MovieDefRootNode();
    MovieDefRootNode(Scaleform::GFx::MovieDefImpl *, bool);
    unsigned int SpriteRefCount;  // 0x18
    Scaleform::GFx::MovieDefImpl * pDefImpl;  // 0x20
    unsigned int LoadingFrame;  // 0x28
    unsigned long BytesLoaded;  // 0x2c
    bool ImportFlag;  // 0x30
    Scaleform::Ptr<Scaleform::GFx::FontManager> pFontManager;  // 0x38
};

class TabIndexSortFunctor {
public:
    bool operator()(const Scaleform::GFx::InteractiveObject *, const Scaleform::GFx::InteractiveObject *) const;
};

class AutoTabSortFunctor {
public:
    bool operator()(const Scaleform::GFx::InteractiveObject *, const Scaleform::GFx::InteractiveObject *) const;
};

class ASIntervalTimerIntf : public Scaleform::RefCountBase<Scaleform::GFx::ASIntervalTimerIntf, 323> {
public:
    virtual void Start(Scaleform::GFx::MovieImpl *) = 0;
    virtual bool Invoke(Scaleform::GFx::MovieImpl *, float) = 0;
    virtual bool IsActive() const = 0;
    virtual void Clear() = 0;
    virtual bool ClearFor(Scaleform::GFx::MovieImpl *, Scaleform::GFx::MovieDefImpl *) = 0;
    virtual unsigned __int64 GetNextInvokeTime() const = 0;
    virtual void SetId(int) = 0;
    virtual int GetId() const = 0;
    virtual ~ASIntervalTimerIntf() {}
};

struct FocusGroupDescr {
    FocusGroupDescr(Scaleform::MemoryHeap *);
    bool IsFocused(const Scaleform::GFx::InteractiveObject *) const;
    void ResetFocus();
    void ResetFocusDirection() { LastFocusKeyCode = 0; }
    void ResetTabableArray();
    Scaleform::GFx::Sprite * GetModalClip(Scaleform::GFx::MovieImpl *);
private:
    Scaleform::GFx::FocusGroupDescr * GetThis() { return this; }
public:
    Scaleform::Ptr<Scaleform::Render::TreeShape> FocusRectNode;  // 0x0
    Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327, Scaleform::ArrayDefaultPolicy> TabableArray;  // 0x8
    Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject> LastFocused;  // 0x28
    Scaleform::Ptr<Scaleform::GFx::CharacterHandle> ModalClip;  // 0x30
    unsigned long LastFocusKeyCode;  // 0x38
    Scaleform::Render::Rect<float> LastFocusedRect;  // 0x40
    bool FocusRectShown;  // 0x50
    unsigned char TabableArrayStatus;  // 0x51
};

struct ProcessFocusKeyInfo : public Scaleform::NewOverrideBase<327> {
    ProcessFocusKeyInfo();
    Scaleform::GFx::FocusGroupDescr * pFocusGroup;  // 0x0
    Scaleform::Ptr<Scaleform::GFx::InteractiveObject> CurFocused;  // 0x8
    int CurFocusIdx;  // 0x10
    Scaleform::Render::Rect<float> Prev_aRect;  // 0x20
    unsigned long PrevKeyCode;  // 0x30
    unsigned long KeyCode;  // 0x34
    unsigned char KeyboardIndex;  // 0x38
    unsigned char KeysState;  // 0x39
    bool ManualFocus;  // 0x3a
    bool InclFocusEnabled;  // 0x3b
    bool Initialized;  // 0x3c
};

class MovieImpl : public Scaleform::GFx::Movie {
public:
    enum FlagsType {
        Flag_ViewportSet = 1,
        Flag_CachedLogFlag,
        Flag_VerboseAction = 4,
        Flag_LogRootFilenames = 8,
        Flag_LogChildFilenames = 16,
        Flag_LogLongFilenames = 32,
        Flag_SuppressActionErrors = 64,
        Flag_NeedMouseUpdate = 128,
        Flag_LevelClipsChanged = 256,
        Flag_AdvanceCalled = 512,
        Flag_HasChanges = 0x400,
        Flag_NoInvisibleAdvanceFlag = 0x800,
        Flag_SetCursorTypeFuncOverloaded = 0x1000,
        Flag_ContinueAnimation = 0x2000,
        Flag_StageAutoOrients = 0x4000,
        Flag_OnEventLoadProgressCalled = 0x8000,
        Flag_DisableFocusAutoRelByClick = 0x10000,
        Flag_BackgroundSetByTag = 0x20000,
        Flag_MovieIsFocused = 0x40000,
        Flag_OptimizedAdvanceListInvalid = 0x80000,
        Flag_Paused = 0x100000,
        Flag_ExitRequested = 0x200000,
        Shift_DisableFocusAutoRelease = 22,
        Shift_AlwaysEnableFocusArrowKeys = 24,
        Shift_AlwaysEnableKeyboardPress = 26,
        Shift_DisableFocusRolloverEvent = 28,
        Shift_DisableFocusKeys = 30,
    };
    enum Flags2Type {
        Flag2_AcceptAnimMovesWith3D = 1,
        Flag2_RegisteredFontsChanged,
        Flag2_Restarting = 4,
        Flag2_OptAdvListMarker = 8,
        Flag2_BidirectionalTextEnabled = 16,
    };
    enum MultitouchInputMode {
        MTI_None,
        MTI_TouchPoint,
        MTI_Gesture,
        MTI_Mixed,
    };
    enum GestureMask {
        MTG_None,
        MTG_Pan,
        MTG_Zoom,
        MTG_Rotate = 4,
        MTG_Swipe = 8,
    };
    struct WideStringStorage : public Scaleform::RefCountBase<Scaleform::GFx::MovieImpl::WideStringStorage, 327> {
    private:
        WideStringStorage(const Scaleform::GFx::MovieImpl::WideStringStorage &);
    public:
        WideStringStorage(Scaleform::GFx::ASStringNode *);
        virtual ~WideStringStorage();
        const wchar_t * ToWStr();
    private:
        const Scaleform::GFx::MovieImpl::WideStringStorage & operator=(const Scaleform::GFx::MovieImpl::WideStringStorage &);
    public:
        Scaleform::GFx::ASStringNode * pNode;  // 0x10
        unsigned char pData[1];  // 0x18
    };
    struct LevelInfo {
        int Level;  // 0x0
        Scaleform::Ptr<Scaleform::GFx::InteractiveObject> pSprite;  // 0x8
    };
    struct ReturnValueHolder : public Scaleform::NewOverrideBase<323> {
        ReturnValueHolder(Scaleform::GFx::ASStringManager *);
        ~ReturnValueHolder();
        char * PreAllocateBuffer(unsigned int);
        void ResetPos() { StringArrayPos = 0; }
        void ResizeStringArray(unsigned int);
        char * CharBuffer;  // 0x0
        unsigned int CharBufferSize;  // 0x8
        Scaleform::ArrayCC<Scaleform::GFx::ASString, 323, Scaleform::ArrayDefaultPolicy> StringArray;  // 0x10
        unsigned int StringArrayPos;  // 0x30
    };
    class DragState {
    public:
        DragState();
        void InitCenterDelta(bool, unsigned int);
        Scaleform::GFx::InteractiveObject * pCharacter;  // 0x0
        Scaleform::GFx::InteractiveObject * pTopmostEntity;  // 0x8
        bool LockCenter;  // 0x10
        bool Bound;  // 0x11
        Scaleform::Render::Point<float> BoundLT;  // 0x14
        Scaleform::Render::Point<float> BoundRB;  // 0x1c
        Scaleform::Render::Point<float> CenterDelta;  // 0x24
        unsigned int MouseIndex;  // 0x2c
    };
    struct StickyVarNode : public Scaleform::NewOverrideBase<323> {
        virtual ~StickyVarNode();
        virtual void Assign(const Scaleform::GFx::MovieImpl::StickyVarNode &);
        StickyVarNode(const Scaleform::GFx::MovieImpl::StickyVarNode &);
        StickyVarNode(const Scaleform::GFx::ASString &, bool);
    private:
        const Scaleform::GFx::MovieImpl::StickyVarNode & operator=(const Scaleform::GFx::MovieImpl::StickyVarNode &);
    public:
        Scaleform::GFx::ASString Name;  // 0x8
        Scaleform::GFx::MovieImpl::StickyVarNode * pNext;  // 0x10
        bool Permanent;  // 0x18
    };
    struct IndirectTransPair {
        IndirectTransPair();
        void Clear();
        Scaleform::Ptr<Scaleform::Render::TreeNode> TransformParent;  // 0x0
        Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase> Obj;  // 0x8
        Scaleform::Ptr<Scaleform::GFx::DisplayObjContainer> OriginalParent;  // 0x10
        int OrigParentDepth;  // 0x18
    };
    struct FontDesc {
        Scaleform::Ptr<Scaleform::GFx::MovieDef> pMovieDef;  // 0x0
        Scaleform::Ptr<Scaleform::GFx::FontResource> pFont;  // 0x8
    };
    struct MDKillListEntry {
        unsigned __int64 KillFrameId;  // 0x0
        Scaleform::Ptr<Scaleform::GFx::MovieDefImpl> pMovieDef;  // 0x8
    };
    typedef Scaleform::Render::Matrix2x4<float> Matrix;
    typedef Scaleform::GFx::Value::ObjectInterface ValueObjectInterface;
    virtual void SetVerboseAction(bool);
    virtual void SetActionErrorsSuppress(bool);
    virtual bool AcceptAnimMovesWith3D() const;
    Scaleform::Log * GetCachedLog() const;
    Scaleform::GFx::KeyboardState * GetKeyboardState(unsigned int);
    const Scaleform::GFx::KeyboardState * GetKeyboardState(unsigned int) const;
    void SetKeyboardListener(Scaleform::GFx::KeyboardState::IListener *);
    MovieImpl(Scaleform::MemoryHeap *);
    virtual ~MovieImpl();
    void SetASMovieRoot(Scaleform::GFx::ASMovieRootBase *);
    bool Init(Scaleform::GFx::MovieDefImpl *);
    Scaleform::GFx::ASStringManager * GetStringManager();
    Scaleform::GFx::InteractiveObject * GetMainContainer() const { return pMainMovie; }
    void SetMainContainer(Scaleform::GFx::InteractiveObject * pmainMovie) { pMainMovie = pmainMovie; }
    Scaleform::GFx::DisplayObjContainer * GetRootMovie(Scaleform::GFx::DisplayObject *) const;
    void RegisterAuxASClasses();
    bool SetLevelMovie(int, Scaleform::GFx::DisplayObjContainer *);
    bool ReleaseLevelMovie(int);
    void ClearDisplayList();
    void ClearPlayList();
    Scaleform::MemoryHeap * GetMovieHeap() const { return pHeap; }
    Scaleform::GFx::InteractiveObject * FindTarget(const Scaleform::GFx::ASString &) const;
    void SetDragState(const Scaleform::GFx::MovieImpl::DragState &);
    void GetDragState(unsigned int, Scaleform::GFx::MovieImpl::DragState *);
    void StopAllDrags();
    void StopDrag(unsigned int);
    bool IsDragging(unsigned int) const;
    Scaleform::GFx::InteractiveObject * GetDraggingCharacter(unsigned int);
    const Scaleform::GFx::InteractiveObject * GetDraggingCharacter(unsigned int) const;
    void StopDragCharacter(const Scaleform::GFx::InteractiveObject *);
    bool IsDraggingMouseIndex(unsigned int) const;
    void SetDragStateTopmostEntity(unsigned int, Scaleform::GFx::InteractiveObject *);
    void UpdateAllRenderNodes();
    Scaleform::GFx::MouseState *GetMouseState(unsigned int auiValue) {
        if (auiValue >= 1)
            return 0;
        return &mMouseState[auiValue];
    }
    const Scaleform::GFx::MouseState * GetMouseState(unsigned int) const;
    virtual void GetMouseState(unsigned int, float *, float *, unsigned int *);
    virtual void SetMouseCursorCount(unsigned int);
    virtual unsigned int GetMouseCursorCount() const { return MouseCursorCount; }
    virtual void SetControllerCount(unsigned int);
    virtual unsigned int GetControllerCount() const { return ControllerCount; }
    bool IsMouseSupportEnabled() const { return MouseCursorCount > 0; }
    float GetPixelScale() const;
    double GetTimeElapsed() const;
    double GetTimeElapsedMs() const;
    unsigned __int64 GetTimeElapsedMks() const { return TimeElapsed; }
    float GetFrameTime() const;
    unsigned __int64 GetStartTickMs() const;
    virtual unsigned __int64 GetASTimerMs() const;
    virtual bool IsValid();
    Scaleform::GFx::ASString CreateNewInstanceName();
    void AddLoadQueueEntry(Scaleform::GFx::LoadQueueEntry *);
    void AddLoadQueueEntryMT(Scaleform::GFx::LoadQueueEntryMT *);
    void ProcessLoadQueue();
    Scaleform::GFx::MovieDefImpl * CreateImageMovieDef(Scaleform::GFx::ImageResource *, bool, const char *, Scaleform::GFx::LoadStates *);
    Scaleform::Ptr<Scaleform::GFx::ImageResource> GetImageResourceByLinkageId(Scaleform::GFx::MovieDefImpl *, const char *);
    bool GetMainMoviePath(Scaleform::String *) const;
    virtual void SetViewport(const Scaleform::GFx::Viewport &);
    virtual void GetViewport(Scaleform::GFx::Viewport *) const;
    virtual void SetViewScaleMode(Scaleform::GFx::Movie::ScaleModeType);
    virtual Scaleform::GFx::Movie::ScaleModeType GetViewScaleMode() const { return ViewScaleMode; }
    virtual void SetViewAlignment(Scaleform::GFx::Movie::AlignType);
    virtual Scaleform::GFx::Movie::AlignType GetViewAlignment() const { return ViewAlignment; }
    virtual Scaleform::Render::Rect<float> GetVisibleFrameRect() const;
    const Scaleform::Render::Rect<float> & GetVisibleFrameRectInTwips() const { return VisibleFrameRect; }
    virtual Scaleform::Render::Rect<float> GetSafeRect() const;
    virtual void SetSafeRect(const Scaleform::Render::Rect<float> &);
    virtual void SetEdgeAAMode(Scaleform::Render::EdgeAAMode);
    virtual Scaleform::Render::EdgeAAMode GetEdgeAAMode() const;
    void UpdateViewport();
    virtual void SetBackgroundColor(const Scaleform::Render::Color);
    virtual void SetBackgroundAlpha(float);
    virtual float GetBackgroundAlpha() const;
    bool IsBackgroundSetByTag() const;
    void SetBackgroundColorByTag(const Scaleform::Render::Color);
    virtual float Advance(float, unsigned int, bool);
    virtual void Capture(bool);
    virtual const Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot> & GetDisplayHandle() const {
        return hDisplayRoot;
    }
    virtual void SetCaptureThread(void *);
    virtual void ShutdownRendering(bool);
    virtual bool IsShutdownRenderingComplete() const;
    void AdvanceFrame(bool, float);
    void InvalidateOptAdvanceList();
    bool IsOptAdvanceListInvalid() const;
    bool GetOptAdvListMarker() const;
    void CheckOptPlaylistConsistency(Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *, bool) { }
    void CheckPlaylistConsistency(bool) { }
    void ProcessUnloadQueue();
    void ReleaseUnloadList();
    virtual unsigned int HandleEvent(const Scaleform::GFx::Event &);
    virtual void NotifyMouseState(float, float, unsigned int, unsigned int);
    virtual bool HitTest(float, float, Scaleform::GFx::Movie::HitTestType, unsigned int);
    virtual void * GetUserData() const { return UserData; }
    virtual void SetUserData(void * userData) { UserData = userData; }
    int AddIntervalTimer(Scaleform::GFx::ASIntervalTimerIntf *);
    void ClearIntervalTimer(int);
    void ShutdownTimers();
    void ShutdownTimersForMovieDef(Scaleform::GFx::MovieDefImpl *);
    bool IsShutdowning() const;
    virtual Scaleform::GFx::MovieDef * GetMovieDef() const;
    Scaleform::GFx::LoaderImpl * GetLoaderImpl() const;
    Scaleform::GFx::MovieDefImpl * GetMovieDefImpl() const { return pMainMovieDef; }
    void SetMovieDefImpl(Scaleform::GFx::MovieDefImpl *);
    virtual unsigned int GetCurrentFrame() const;
    virtual bool HasLooped() const;
    virtual void Restart(bool);
    virtual void GotoFrame(unsigned int);
    virtual bool GotoLabeledFrame(const char *, int);
    virtual void SetPause(bool);
    virtual bool IsPaused() const;
    virtual void SetPlayState(Scaleform::GFx::PlayState);
    virtual Scaleform::GFx::PlayState GetPlayState() const;
    virtual void SetVisible(bool);
    virtual bool GetVisible() const;
    void AddStickyVariableNode(const Scaleform::GFx::ASString &, Scaleform::GFx::MovieImpl::StickyVarNode *);
    void ClearStickyVariables();
    Scaleform::GFx::InteractiveObject * GetTopMostEntity(const Scaleform::Render::Point<float> &, unsigned int, bool, const Scaleform::GFx::InteractiveObject *);
    virtual void GetStats(Scaleform::StatBag *, bool);
    virtual Scaleform::MemoryHeap * GetHeap() const { return pHeap; }
    virtual void ForceCollectGarbage(unsigned int);
    virtual void SuspendGC(bool);
    virtual void ScheduleGC(unsigned int);
    virtual void PrintObjectsReport(unsigned long, Scaleform::Log *, const char *, Scaleform::Ptr<Scaleform::AmpMovieObjectDesc> *, Scaleform::MemoryHeap *);
    virtual Scaleform::GFx::StateBag * GetStateBagImpl() const;
    void OnMovieFocus(bool);
    virtual bool IsMovieFocused() const;
    virtual bool GetDirtyFlag(bool);
    virtual void ForceUpdateImages();
    virtual void MakeAreaVisible(const Scaleform::Render::Rect<float> &, const Scaleform::Render::Rect<float> &, unsigned long);
    virtual void RestoreViewport();
    void ResetViewportMatrix();
    void SetNoInvisibleAdvanceFlag(bool);
    void ClearNoInvisibleAdvanceFlag();
    bool IsNoInvisibleAdvanceFlagSet() const;
    void SetContinueAnimationFlag(bool);
    void ClearContinueAnimationFlag();
    bool IsContinueAnimationFlagSet() const;
    void SetBidirectionalTextEnabledFlag(bool);
    void ClearBidirectionalTextEnabledFlag();
    bool IsBidirectionalTextEnabled() const;
    bool IsVerboseAction() const;
    bool IsSuppressActionErrors() const;
    bool IsLogRootFilenames() const;
    bool IsLogChildFilenames() const;
    bool IsLogLongFilenames() const;
    bool IsAlwaysEnableKeyboardPress() const;
    bool IsAlwaysEnableKeyboardPressSet() const;
    void SetAlwaysEnableKeyboardPress(bool);
    bool IsDisableFocusRolloverEvent() const;
    bool IsDisableFocusRolloverEventSet() const;
    void SetDisableFocusRolloverEvent(bool);
    bool IsDisableFocusAutoRelease() const;
    bool IsDisableFocusAutoReleaseSet() const;
    void SetDisableFocusAutoRelease(bool);
    bool IsDisableFocusAutoReleaseByMouseClick() const;
    void SetDisableFocusAutoReleaseByMouseClick(bool);
    bool IsAlwaysEnableFocusArrowKeys() const;
    bool IsAlwaysEnableFocusArrowKeysSet() const;
    void SetAlwaysEnableFocusArrowKeys(bool);
    bool IsDisableFocusKeys() const;
    bool IsDisableFocusKeysSet() const;
    void SetDisableFocusKeys(bool);
    void InitFocusKeyInfo(Scaleform::GFx::ProcessFocusKeyInfo *, const Scaleform::GFx::InputEventsQueueEntry::KeyEntry &, bool, Scaleform::GFx::FocusGroupDescr *);
    void ProcessFocusKey(Scaleform::GFx::Event::EventType, const Scaleform::GFx::InputEventsQueueEntry::KeyEntry &, Scaleform::GFx::ProcessFocusKeyInfo *);
    void FinalizeProcessFocusKey(Scaleform::GFx::ProcessFocusKeyInfo *);
    void ProcessInput();
    void ProcessKeyboard(const Scaleform::GFx::InputEventsQueueEntry *, Scaleform::GFx::ProcessFocusKeyInfo *);
    void ProcessMouse(const Scaleform::GFx::InputEventsQueueEntry *, unsigned long *, bool);
    void ProcessGamePadAnalog(const Scaleform::GFx::InputEventsQueueEntry *);
    void ProcessStatus(const Scaleform::GFx::InputEventsQueueEntry *);
    void ProcessAccelerometer(const Scaleform::GFx::InputEventsQueueEntry *);
    void ProcessGeolocation(const Scaleform::GFx::InputEventsQueueEntry *);
protected:
    void FillTabableArray(const Scaleform::GFx::ProcessFocusKeyInfo *);
    const Scaleform::GFx::FocusGroupDescr & GetFocusGroup(unsigned int) const;
    Scaleform::GFx::FocusGroupDescr & GetFocusGroup(unsigned int);
    void ResetMouseState();
    void ResetKeyboardState();
    void UpdateFocusRectRenderNodes();
public:
    unsigned int GetFocusGroupIndex(unsigned int) const;
    unsigned long GetControllerMaskByFocusGroup(unsigned int);
    void HideFocusRect(unsigned int);
    Scaleform::Ptr<Scaleform::GFx::InteractiveObject> GetFocusedCharacter(unsigned int);
    bool IsFocused(const Scaleform::GFx::InteractiveObject *) const;
    bool IsFocused(const Scaleform::GFx::InteractiveObject *, unsigned int) const;
    bool IsKeyboardFocused(const Scaleform::GFx::InteractiveObject *, unsigned int) const;
    bool SetFocusTo(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    virtual void ResetInputFocus(unsigned int);
    void ResetFocus(unsigned int);
    void ResetFocusForChar(Scaleform::GFx::InteractiveObject *);
    bool QueueSetFocusTo(Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType, Scaleform::GFx::ProcessFocusKeyInfo *);
    void TransferFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    void SetKeyboardFocusTo(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    bool IsFocusRectShown(unsigned int) const;
    void ResetTabableArrays();
    void ResetFocusStates();
    void ActivateFocusCapture(unsigned int);
    void SetModalClip(Scaleform::GFx::Sprite *, unsigned int);
    Scaleform::GFx::Sprite * GetModalClip(unsigned int);
    virtual bool SetControllerFocusGroup(unsigned int, unsigned int);
    virtual unsigned int GetControllerFocusGroup(unsigned int) const;
    unsigned int GetFocusGroupCount() const;
    void AddTopmostLevelCharacter(Scaleform::GFx::InteractiveObject *);
    void RemoveTopmostLevelCharacter(Scaleform::GFx::DisplayObjectBase *);
    void SetIMECandidateListStyle(const Scaleform::GFx::IMECandidateListStyle &);
    void GetIMECandidateListStyle(Scaleform::GFx::IMECandidateListStyle *) const;
    Scaleform::Render::Text::Allocator * GetTextAllocator();
    virtual Scaleform::Render::Rect<float> TranslateToScreen(const Scaleform::Render::Rect<float> &, Scaleform::Render::Matrix2x4<float> *);
    virtual Scaleform::Render::Point<float> TranslateToScreen(const Scaleform::Render::Point<float> &, Scaleform::Render::Matrix2x4<float> *);
    virtual bool TranslateLocalToScreen(const char *, const Scaleform::Render::Point<float> &, Scaleform::Render::Point<float> *, Scaleform::Render::Matrix2x4<float> *);
    void ChangeMouseCursorType(unsigned int, unsigned int);
    Scaleform::GFx::FontManager * FindFontManager(Scaleform::GFx::MovieDefImpl *);
    static bool ReadTextData(Scaleform::String *, Scaleform::File *, int *, bool);
    static bool ReadBinaryData(Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> *, Scaleform::File *, int *);
    virtual bool IsExitRequested() const;
    void RequestExit();
    void SetAcceptAnimMovesWith3D(bool);
    bool FindExportedResource(Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::ResourceBindData *, const Scaleform::String &);
    Scaleform::Render::ContextImpl::Context & GetRenderContext();
    Scaleform::Render::DrawableImageContext * GetDrawableImageContext();
    void SetThreadCommandQueue(Scaleform::Render::ThreadCommandQueue *);
    Scaleform::Render::TreeRoot * GetRenderRoot();
    Scaleform::GFx::DrawingContext * CreateDrawingContext();
    void AddMovieDefToKillList(Scaleform::GFx::MovieDefImpl *);
    void ProcessMovieDefToKillList();
    bool DoesStageAutoOrients() const;
    virtual void SetStageAutoOrients(bool);
    Scaleform::GFx::OrientationEvent::OrientationType GetDeviceOrientation() const;
    void SetDeviceOrientation(Scaleform::GFx::OrientationEvent::OrientationType);
    Scaleform::GFx::MovieImpl::ReturnValueHolder * GetRetValHolder();
private:
    void CheckMouseCursorType(unsigned int, Scaleform::GFx::InteractiveObject *);
    void UpdateAllDrawingContexts();
    void ClearDrawingContextList();
    void UpdateViewAndPerspective();
public:
    Scaleform::GFx::MovieImpl::MultitouchInputMode GetMultitouchInputMode() const;
    void SetMultitouchInputMode(Scaleform::GFx::MovieImpl::MultitouchInputMode);
    unsigned int GetMaxTouchPoints() const;
    unsigned long GetSupportedGesturesMask() const;
    bool RegisterAccelerometer(int);
    bool UnregisterAccelerometer(int);
    bool IsAccelerometerMuted() const;
    bool IsAccelerometerSupported() const;
    void SetAccelerometerInterval(int, int);
    bool RegisterGeolocation(int);
    bool UnregisterGeolocation(int);
    bool IsGeolocationMuted() const;
    bool IsGeolocationSupported() const;
    void SetGeolocationInterval(int, int);
    static void MakeViewAndPersp3D(Scaleform::Render::Matrix3x4<float> *, Scaleform::Render::Matrix4x4<float> *, const Scaleform::Render::Rect<float> &, const Scaleform::Render::Point<float> &, float, float, bool);
    virtual void GetViewMatrix3D(Scaleform::Render::Matrix3x4<float> *);
    virtual void SetViewMatrix3D(const Scaleform::Render::Matrix3x4<float> &);
    virtual void GetProjectionMatrix3D(Scaleform::Render::Matrix4x4<float> *);
    virtual void SetProjectionMatrix3D(const Scaleform::Render::Matrix4x4<float> &);
    void SetNormalizedScreenCoords(const Scaleform::Render::Point<float> &);
    bool Is3D() const;
    void AddIndirectTransformPair(Scaleform::GFx::DisplayObjContainer *, Scaleform::Render::TreeNode *, Scaleform::GFx::DisplayObjectBase *);
    Scaleform::GFx::MovieImpl::IndirectTransPair RemoveIndirectTransformPair(Scaleform::GFx::DisplayObjectBase *);
    void ClearIndirectTransformPairs();
    void UpdateTransformParent(Scaleform::GFx::DisplayObjectBase *, Scaleform::GFx::DisplayObjectBase *);
    bool AreRegisteredFontsChanged() const;
    void SetRegisteredFontsChanged(bool);
    bool RegisterFont(Scaleform::GFx::MovieDef *, Scaleform::GFx::FontResource *);
    Scaleform::GFx::FontResource * FindRegisteredFont(const char *, unsigned int, Scaleform::GFx::MovieDef **) const;
    void UnregisterFonts(Scaleform::GFx::MovieDefImpl *);
    void LoadRegisteredFonts(Scaleform::HashSet<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font> >, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font> >, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Font>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font> > > > &);
    Scaleform::GFx::LoadQueueEntry * pLoadQueueHead;  // 0x20
    unsigned long LastLoadQueueEntryCnt;  // 0x28
    Scaleform::Ptr<Scaleform::AmpStats> AdvanceStats;  // 0x30
    Scaleform::GFx::Value::ObjectInterface * pObjectInterface;  // 0x38
    Scaleform::MemoryHeap * pHeap;  // 0x40
    Scaleform::Ptr<Scaleform::GFx::MovieDefImpl> pMainMovieDef;  // 0x48
    Scaleform::GFx::InteractiveObject * pMainMovie;  // 0x50
    Scaleform::ArrayLH<Scaleform::GFx::MovieImpl::LevelInfo, 327, Scaleform::ArrayDefaultPolicy> MovieLevels;  // 0x58
    Scaleform::List<Scaleform::GFx::MovieDefRootNode, Scaleform::GFx::MovieDefRootNode> RootMovieDefNodes;  // 0x70
    Scaleform::Ptr<Scaleform::GFx::StateBagImpl> pStateBag;  // 0x80
    Scaleform::Ptr<Scaleform::Render::TreeRoot> pRenderRoot;  // 0x88
    Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot> hDisplayRoot;  // 0x90
    Scaleform::Ptr<Scaleform::Render::TreeContainer> pTopMostRoot;  // 0x98
    Scaleform::GFx::Viewport mViewport;  // 0xa0
    float PixelScale;  // 0xd4
    float ViewScaleX;  // 0xd8
    float ViewScaleY;  // 0xdc
    float ViewOffsetX;  // 0xe0
    float ViewOffsetY;  // 0xe4
    Scaleform::GFx::Movie::ScaleModeType ViewScaleMode;  // 0xe8
    Scaleform::GFx::Movie::AlignType ViewAlignment;  // 0xec
    Scaleform::Render::Rect<float> VisibleFrameRect;  // 0xf0
    Scaleform::Render::Rect<float> SafeRect;  // 0x100
    Scaleform::Render::Matrix2x4<float> ViewportMatrix;  // 0x110
    Scaleform::Render::ScreenToWorld ScreenToWorld;  // 0x130
    Scaleform::Ptr<Scaleform::Log> pCachedLog;  // 0x220
    Scaleform::Ptr<Scaleform::GFx::UserEventHandler> pUserEventHandler;  // 0x228
    Scaleform::Ptr<Scaleform::GFx::FSCommandHandler> pFSCommandHandler;  // 0x230
    Scaleform::Ptr<Scaleform::GFx::ExternalInterface> pExtIntfHandler;  // 0x238
    Scaleform::Ptr<Scaleform::GFx::FontManagerStates> pFontManagerStates;  // 0x240
    Scaleform::GFx::ExternalLibPtr * pXMLObjectManager;  // 0x248
    unsigned __int64 TimeElapsed;  // 0x250
    float TimeRemainder;  // 0x258
    float FrameTime;  // 0x25c
    unsigned int ForceFrameCatchUp;  // 0x260
    Scaleform::GFx::InputEventsQueue InputEventsQueue;  // 0x268
    Scaleform::Render::Color BackgroundColor;  // 0x21c8
    Scaleform::GFx::MouseState mMouseState[1];  // 0x21d0
    unsigned int MouseCursorCount;  // 0x2220
    unsigned int ControllerCount;  // 0x2224
    void * UserData;  // 0x2228
    Scaleform::GFx::KeyboardState KeyboardStates[1];  // 0x2230
protected:
    Scaleform::GFx::MovieImpl::ReturnValueHolder * pRetValHolder;  // 0x28b8
public:
    unsigned long InstanceNameCount;  // 0x28c0
    Scaleform::GFx::MovieImpl::DragState CurrentDragStates[1];  // 0x28c8
    Scaleform::GFx::ASStringHash<Scaleform::GFx::MovieImpl::StickyVarNode *> StickyVariables;  // 0x28f8
    Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327, Scaleform::ArrayDefaultPolicy> TopmostLevelCharacters;  // 0x2900
    unsigned __int64 StartTickMs;  // 0x2918
    unsigned __int64 PauseTickMs;  // 0x2920
    Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327, Scaleform::ArrayDefaultPolicy> IntervalTimers;  // 0x2928
    int LastIntervalTimerId;  // 0x2940
    Scaleform::Ptr<Scaleform::Render::TreeContainer> FocusRectContainerNode;  // 0x2948
    Scaleform::GFx::FocusGroupDescr FocusGroups[16];  // 0x2950
    unsigned int FocusGroupsCnt;  // 0x2f50
    unsigned char FocusGroupIndexes[16];  // 0x2f54
    bool FocusRectChanged;  // 0x2f64
    Scaleform::GFx::InteractiveObject * pPlayListHead;  // 0x2f68
    Scaleform::GFx::InteractiveObject * pPlayListOptHead;  // 0x2f70
    Scaleform::GFx::InteractiveObject * pUnloadListHead;  // 0x2f78
    unsigned long Flags;  // 0x2f80
    unsigned long Flags2;  // 0x2f84
    Scaleform::GFx::IMECandidateListStyle * pIMECandidateListStyle;  // 0x2f88
    Scaleform::GFx::LoadQueueEntryMT * pLoadQueueMTHead;  // 0x2f90
    Scaleform::ArrayLH<Scaleform::GFx::MovieImpl::FontDesc, 2, Scaleform::ArrayDefaultPolicy> RegisteredFonts;  // 0x2f98
private:
    Scaleform::List<Scaleform::GFx::DrawingContext, Scaleform::GFx::DrawingContext> DrawingContextList;  // 0x2fb0
    Scaleform::Array<Scaleform::GFx::MovieImpl::MDKillListEntry, 327, Scaleform::ArrayDefaultPolicy> MovieDefKillList;  // 0x2fc0
    Scaleform::Ptr<Scaleform::GFx::ASMovieRootBase> pSavedASMovieRoot;  // 0x2fd8
    Scaleform::Render::ContextImpl::Context RenderContext;  // 0x2fe0
    char PreviouslyCaptured;  // 0x30f0
    Scaleform::Ptr<Scaleform::Render::DrawableImageContext> DIContext;  // 0x30f8
    Scaleform::Render::ThreadCommandQueue * pRTCommandQueue;  // 0x3100
    Scaleform::Ptr<Scaleform::GFx::MultitouchInterface> MultitouchHAL;  // 0x3108
    Scaleform::GFx::MovieImpl::MultitouchInputMode MultitouchMode;  // 0x3110
    Scaleform::Ptr<Scaleform::GFx::InteractiveObject> GestureTopMostChar;  // 0x3118
    Scaleform::GFx::OrientationEvent::OrientationType DeviceOrientation;  // 0x3120
    Scaleform::ArrayLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2, Scaleform::ArrayDefaultPolicy> IndirectTransformPairs;  // 0x3128
};

class DoublePrecisionGuard {
public:
    DoublePrecisionGuard() {}
    ~DoublePrecisionGuard() {}
};

}  // namespace GFx

}  // namespace Scaleform
