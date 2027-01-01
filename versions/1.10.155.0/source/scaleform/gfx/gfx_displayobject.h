#pragma once
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_asutils.h"
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_states.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { class Log; class MemoryHeap; class String; struct MemAddressStub; }
namespace Scaleform { namespace GFx { class ASMovieRootBase; class ASString; class ASStringManager; class AvmButtonBase; class AvmDisplayObjBase; class AvmDisplayObjContainerBase; class AvmInteractiveObjBase; class AvmSpriteBase; class AvmTextFieldBase; class CharacterHandle; class DisplayObjContainer; class DisplayObject; class DisplayObjectBase; class DrawingContext; class EventId; class FontManager; class InteractiveObject; class MovieDefImpl; class MovieImpl; class ResourceBinding; class ResourceId; class Sprite; }}
namespace Scaleform { namespace Render { class Cxform; class FilterSet; class TreeContainer; class TreeNode; struct Scale9GridInfo; template <class T> class Matrix4x4; template <class T> class Point3; template <class T> class Point; template <class T> class Rect; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; }}}

namespace Scaleform {

namespace GFx {

class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual Scaleform::GFx::AvmInteractiveObjBase * ToAvmInteractiveObjBase() = 0;
    virtual Scaleform::GFx::AvmSpriteBase * ToAvmSpriteBase() = 0;
    virtual Scaleform::GFx::AvmButtonBase * ToAvmButttonBase() = 0;
    virtual Scaleform::GFx::AvmTextFieldBase * ToAvmTextFieldBase() = 0;
    virtual Scaleform::GFx::AvmDisplayObjContainerBase * ToAvmDispContainerBase() = 0;
    virtual const char * GetAbsolutePath(Scaleform::String *) const = 0;
    virtual bool HasEventHandler(const Scaleform::GFx::EventId &) const = 0;
    virtual bool OnEvent(const Scaleform::GFx::EventId &) = 0;
    virtual void OnEventLoad() = 0;
    virtual void OnEventUnload() = 0;
    virtual bool OnUnloading(bool) = 0;
    const Scaleform::GFx::AvmInteractiveObjBase * ToAvmInteractiveObjBase() const;
    const Scaleform::GFx::AvmSpriteBase * ToAvmSpriteBase() const;
    const Scaleform::GFx::AvmButtonBase * ToAvmButttonBase() const;
    const Scaleform::GFx::AvmTextFieldBase * ToAvmTextFieldBase() const;
};

class DisplayObjectBase : public Scaleform::RefCountBaseWeakSupport<Scaleform::GFx::DisplayObjectBase, 322>, public Scaleform::GFx::LogBase<Scaleform::GFx::DisplayObjectBase> {
public:
    enum HitTestMask {
        HitTest_TestShape = 1,
        HitTest_IgnoreInvisible,
    };
    enum StateChangedFlags {
        StateChanged_FontLib = 1,
        StateChanged_FontMap,
        StateChanged_FontProvider = 4,
        StateChanged_Translator = 8,
    };
    struct GeomDataType : public Scaleform::NewOverrideBase<322> {
        GeomDataType();
        int X;  // 0x0
        int Y;  // 0x4
        double XScale;  // 0x8
        double YScale;  // 0x10
        double Rotation;  // 0x18
        Scaleform::Render::Matrix2x4<float> OrigMatrix;  // 0x20
        double Z;  // 0x40
        double ZScale;  // 0x48
        double XRotation;  // 0x50
        double YRotation;  // 0x58
    };
    struct IndirectTransformDataType : public Scaleform::NewOverrideBase<322> {
        Scaleform::Render::Matrix3x4<float> OrigTransformMatrix;  // 0x0
        bool IsOrig3D;  // 0x30
    };
    struct PerspectiveDataType : public Scaleform::NewOverrideBase<322> {
        PerspectiveDataType();
        bool UpdateViewAndPerspectiveFromData() const;
        double FieldOfView;  // 0x0
        double FocalLength;  // 0x8
        Scaleform::Render::Point<float> ProjectionCenter;  // 0x10
        Scaleform::Render::Matrix3x4<float> ViewMatrix3D;  // 0x20
    };
    enum FlagMasks {
        Mask_Scale9GridExists = 1,
        Mask_TopmostLevel,
        Mask_HitTestNegative = 4,
        Mask_HitTestPositive = 8,
        Mask_HitTest = 12,
        Mask_Unloaded = 16,
        Mask_JustLoaded = 32,
        Mask_MarkedForRemove = 64,
        Mask_InteractiveObject = 128,
        Mask_ScriptableObject = 256,
        Mask_DisplayObjContainer = 512,
        Mask_Sprite = 0x400,
        Mask_MovieClip = 0x800,
        Mask_Unloading = 0x1000,
        Mask_Loaded = 0x2000,
        Mask_Visible = 0x4000,
        Mask_IndirectTransform = 0x8000,
    };
    struct TopMostDescr {
        TopMostDescr();
        Scaleform::GFx::InteractiveObject * pResult;  // 0x0
        Scaleform::Render::Point<float> LocalPt;  // 0x8
        const Scaleform::GFx::InteractiveObject * pIgnoreMC;  // 0x10
        const Scaleform::GFx::DisplayObject * pHitArea;  // 0x18
        unsigned int ControllerIdx;  // 0x20
        bool TestAll;  // 0x24
    };
    enum TopMostResult {
        TopMost_Found = 1,
        TopMost_FoundNothing,
        TopMost_Continue,
    };
    typedef Scaleform::Render::Matrix2x4<float> Matrix;
    typedef Scaleform::Render::BlendMode BlendType;
protected:
    virtual Scaleform::Ptr<Scaleform::Render::TreeNode> CreateRenderNode(Scaleform::Render::ContextImpl::Context &) const = 0;
public:
    virtual const Scaleform::Render::Matrix2x4<float> & GetMatrix() const;
    virtual void SetMatrix(const Scaleform::Render::Matrix2x4<float> &);
    virtual const Scaleform::Render::Matrix3x4<float> & GetMatrix3D() const;
    virtual void SetMatrix3D(const Scaleform::Render::Matrix3x4<float> &);
    virtual bool GetProjectionMatrix3D(Scaleform::Render::Matrix4x4<float> *, bool) const;
    virtual void SetProjectionMatrix3D(const Scaleform::Render::Matrix4x4<float> &);
    virtual void ClearProjectionMatrix3D();
    virtual bool GetViewMatrix3D(Scaleform::Render::Matrix3x4<float> *, bool) const;
    virtual void SetViewMatrix3D(const Scaleform::Render::Matrix3x4<float> &);
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual bool Has3D();
    virtual Scaleform::Render::BlendMode GetBlendMode() const;
    virtual void SetBlendMode(Scaleform::Render::BlendMode);
    virtual float GetRatio() const;
    virtual void SetRatio(float);
    virtual void SetScale9Grid(const Scaleform::Render::Rect<float> &);
    virtual void PropagateScale9GridExists();
    virtual void SetX(double);
    virtual double GetX() const;
    virtual void SetY(double);
    virtual double GetY() const;
    virtual void SetZ(double);
    virtual double GetZ() const;
    virtual void SetXScale(double);
    virtual double GetXScale() const;
    virtual void SetYScale(double);
    virtual double GetYScale() const;
    virtual void SetZScale(double);
    virtual double GetZScale() const;
    virtual void SetRotation(double);
    virtual double GetRotation() const;
    virtual void SetXRotation(double);
    virtual double GetXRotation() const;
    virtual void SetYRotation(double);
    virtual double GetYRotation() const;
    virtual void SetFOV(double);
    virtual double GetFOV() const;
    virtual void SetFocalLength(double);
    virtual double GetFocalLength() const;
    virtual void SetProjectionCenter(Scaleform::Render::Point<float>);
    virtual Scaleform::Render::Point<float> GetProjectionCenter() const;
    virtual void SetWidth(double);
    virtual double GetWidth() const;
    virtual void SetHeight(double);
    virtual double GetHeight() const;
    virtual double GetMouseX() const;
    virtual double GetMouseY() const;
    virtual bool GetAcceptAnimMoves() const;
    virtual bool GetContinueAnimationFlag() const;
    virtual void SetAcceptAnimMoves(bool);
    virtual bool GetCacheAsBitmap() const;
    virtual void SetCacheAsBitmap(bool);
    virtual void SetFilters(const Scaleform::Render::FilterSet *);
    virtual const Scaleform::Render::FilterSet * GetFilters() const;
    virtual void SetVisible(bool);
    virtual bool GetVisible() const;
    virtual void ForceShutdown();
    virtual Scaleform::Render::Rect<float> GetBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    virtual Scaleform::Render::Rect<float> GetRectBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    virtual bool PointTestLocal(const Scaleform::Render::Point<float> &, unsigned char) const;
    virtual Scaleform::GFx::DisplayObjectBase::TopMostResult GetTopMostMouseEntity(const Scaleform::Render::Point<float> &, Scaleform::GFx::DisplayObjectBase::TopMostDescr *);
    virtual Scaleform::GFx::CharacterDef * GetCharacterDef() const = 0;
    virtual Scaleform::GFx::MovieDefImpl * GetResourceMovieDef() const;
    virtual Scaleform::GFx::FontManager * GetFontManager() const;
    virtual Scaleform::GFx::InteractiveObject * GetTopParent(bool) const;
    virtual Scaleform::Render::TreeContainer * GetRenderContainer();
    virtual void Restart();
    virtual void AdvanceFrame(bool, float);
    virtual bool OnEvent(const Scaleform::GFx::EventId &);
    virtual void OnEventLoad();
    virtual bool OnUnloading();
protected:
    virtual void OnEventUnload();
public:
    virtual Scaleform::Log * GetLog() const;
    virtual bool IsVerboseAction() const;
    virtual bool IsUsedAsMask() const;
    virtual void SetStateChangeFlags(unsigned char);
    virtual unsigned char GetStateChangeFlags() const;
    virtual Scaleform::GFx::CharacterDef::CharacterDefType GetType() const;
protected:
    void SetInteractiveObjectFlag();
    void SetScriptableObjectFlag();
    void SetDisplayObjContainerFlag();
    void SetSpriteFlag();
    void SetVisibleFlag(bool);
    void ClearVisibleFlag();
    bool IsVisibleFlagSet() const;
    Scaleform::Render::TreeContainer * ConvertToTreeContainer();
    Scaleform::Ptr<Scaleform::Render::TreeNode> SetIndirectTransform(Scaleform::Render::TreeNode *);
    void RemoveIndirectTransform();
public:
    DisplayObjectBase(Scaleform::GFx::ASMovieRootBase *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId);
    virtual ~DisplayObjectBase();
    void BindAvmObj(Scaleform::GFx::AvmDisplayObjBase *);
    bool HasAvmObject() const;
    const Scaleform::GFx::AvmDisplayObjBase * GetAvmObjImpl() const;
    Scaleform::GFx::AvmDisplayObjBase * GetAvmObjImpl();
    void SetTopmostLevelFlag(bool);
    void ClearTopmostLevelFlag();
    Scaleform::GFx::ResourceId GetId() const;
    Scaleform::GFx::InteractiveObject * GetParent() const;
    void SetParent(Scaleform::GFx::InteractiveObject *);
    int GetDepth() const;
    void SetDepth(int);
    unsigned int GetCreateFrame() const;
    void SetCreateFrame(unsigned int);
    bool Is3D() const;
    bool Is3D(bool) const;
    void Clear3D(bool);
    const Scaleform::Render::Cxform & GetCxform() const;
    void SetCxform(const Scaleform::Render::Cxform &);
    void ConcatenateCxform(const Scaleform::Render::Cxform &);
    void ConcatenateMatrix(const Scaleform::Render::Matrix2x4<float> &);
    unsigned short GetClipDepth() const;
    void SetClipDepth(unsigned short);
    bool IsAncestor(Scaleform::GFx::DisplayObjectBase *) const;
    void SetScale9GridExists(bool);
    bool DoesScale9GridExist() const;
    Scaleform::Render::Rect<float> GetScale9Grid() const;
    bool HasScale9Grid() const;
    Scaleform::Render::Scale9GridInfo * CreateScale9Grid() const;
    bool IsTopmostLevelFlagSet() const;
    void SetAlpha(double);
    double GetAlpha() const;
    bool CheckLastHitResult(float, float) const;
    bool WasLastHitPositive() const;
    void SetLastHitResult(float, float, bool) const;
    void InvalidateHitResult() const;
    void SetLoaded(bool);
    void SetUnloaded(bool);
    void SetJustLoaded(bool);
    bool IsLoaded() const;
    bool IsUnloaded() const;
    bool IsJustLoaded() const;
    void SetUnloading(bool);
    bool IsUnloading() const;
    bool IsUnloadQueuedUp() const;
    Scaleform::Render::Matrix2x4<float> GetWorldMatrix() const;
    void GetWorldMatrix(Scaleform::Render::Matrix2x4<float> *) const;
    Scaleform::Render::Matrix3x4<float> GetWorldMatrix3D() const;
    void GetWorldMatrix3D(Scaleform::Render::Matrix3x4<float> *) const;
    Scaleform::Render::Cxform GetWorldCxform() const;
    void GetWorldCxform(Scaleform::Render::Cxform *) const;
    Scaleform::Render::Matrix2x4<float> GetLevelMatrix() const;
    void GetLevelMatrix(Scaleform::Render::Matrix2x4<float> *) const;
    Scaleform::Render::Matrix3x4<float> GetLocalMatrix3D() const;
    void GetLocalMatrix3D(Scaleform::Render::Matrix3x4<float> *) const;
    Scaleform::Render::Point<float> Local3DToGlobal(const Scaleform::Render::Point3<float> &) const;
    Scaleform::Render::Point<float> LocalToGlobal(const Scaleform::Render::Point<float> &) const;
    Scaleform::Render::Point<float> GlobalToLocal(const Scaleform::Render::Point<float> &) const;
    Scaleform::Render::Point3<float> GlobalToLocal3D(const Scaleform::Render::Point<float> &) const;
    Scaleform::Render::BlendMode GetActiveBlendMode() const;
    Scaleform::Render::Rect<float> GetBoundsIn3D() const;
    Scaleform::Render::Rect<float> GetWorldBounds() const;
    Scaleform::Render::Rect<float> GetLevelBounds() const;
    void TransformPointToLocal(Scaleform::Render::Point<float> *, const Scaleform::Render::Point<float> &, bool, const Scaleform::Render::Matrix2x4<float> *) const;
    Scaleform::GFx::MovieImpl * FindMovieImpl() const;
    unsigned int GetVersion() const;
    bool IsCaseSensitive() const;
    Scaleform::Render::TreeNode * GetRenderNode() const;
    Scaleform::Render::ContextImpl::Context & GetRenderContext() const;
    void EnsureGeomDataCreated();
    void OnUnload();
    virtual bool IsVerboseActionErrors() const;
    bool IsInteractiveObject() const;
    const Scaleform::GFx::InteractiveObject * CharToInteractiveObject() const;
    Scaleform::GFx::InteractiveObject * CharToInteractiveObject();
    const Scaleform::GFx::InteractiveObject * CharToInteractiveObject_Unsafe() const;
    Scaleform::GFx::InteractiveObject * CharToInteractiveObject_Unsafe();
    bool IsScriptableObject() const;
    const Scaleform::GFx::DisplayObject * CharToScriptableObject() const;
    Scaleform::GFx::DisplayObject * CharToScriptableObject();
    const Scaleform::GFx::DisplayObject * CharToScriptableObject_Unsafe() const;
    Scaleform::GFx::DisplayObject * CharToScriptableObject_Unsafe();
    bool IsDisplayObjContainer() const;
    const Scaleform::GFx::DisplayObjContainer * CharToDisplayObjContainer() const;
    Scaleform::GFx::DisplayObjContainer * CharToDisplayObjContainer();
    const Scaleform::GFx::DisplayObjContainer * CharToDisplayObjContainer_Unsafe() const;
    Scaleform::GFx::DisplayObjContainer * CharToDisplayObjContainer_Unsafe();
    bool IsSprite() const;
    const Scaleform::GFx::Sprite * CharToSprite() const;
    Scaleform::GFx::Sprite * CharToSprite();
    const Scaleform::GFx::Sprite * CharToSprite_Unsafe() const;
    Scaleform::GFx::Sprite * CharToSprite_Unsafe();
    void SetMovieClipFlag();
    bool IsMovieClip() const;
    const Scaleform::GFx::DisplayObjectBase::IndirectTransformDataType * GetIndirectTransformData() const;
    bool HasIndirectTransform() const;
    bool IsMarkedForRemove() const;
    bool CanAdvanceChar() const;
    void MarkForRemove(bool);
    void ClearMarkForRemove();
    Scaleform::GFx::DisplayObjectBase::GeomDataType & GetGeomData(Scaleform::GFx::DisplayObjectBase::GeomDataType &) const;
    void SetGeomData(const Scaleform::GFx::DisplayObjectBase::GeomDataType &);
    Scaleform::GFx::DisplayObjectBase::GeomDataType * GetGeomDataPtr();
    const Scaleform::GFx::DisplayObjectBase::PerspectiveDataType * GetPerspectiveDataPtr() const;
    Scaleform::GFx::InteractiveObject * GetTopMostMouseEntityDef(Scaleform::GFx::CharacterDef *, const Scaleform::Render::Point<float> &, bool, const Scaleform::GFx::InteractiveObject *);
    Scaleform::GFx::MovieImpl * GetMovieImpl() const;
    Scaleform::GFx::ASMovieRootBase * GetASMovieRoot() const;
    int GetAVMVersion() const;
    bool IsAVM1() const;
    bool IsAVM2() const;
    void SetDirtyFlag();
    void SetRendererString(const char *);
    const char * GetRendererString();
    void SetRendererFloat(float);
    float GetRendererFloat();
    void DisableBatching(bool);
    bool IsBatchingDisabled();
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int, const char *, int);
    static void * operator new(unsigned __int64, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, const char *, int);
    static void * operator new(unsigned __int64, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *);
    static void * operator new(unsigned __int64);
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, Scaleform::MemAddressStub *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *);
    static void operator delete(void *, Scaleform::MemoryHeap *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *);
    static void operator delete(void *, int, const char *, int);
    static void operator delete(void *, const char *, int);
    static void operator delete(void *);
    static void operator delete(void *, void *);
protected:
    Scaleform::GFx::ASMovieRootBase * pASRoot;  // 0x20
    Scaleform::GFx::ResourceId Id;  // 0x28
    int Depth;  // 0x2c
    unsigned int CreateFrame;  // 0x30
    union {
        Scaleform::GFx::InteractiveObject * pParent;  // 0x38
        Scaleform::GFx::DisplayObjectBase * pParentChar;  // 0x38
    };
    float LastHitTestX;  // 0x40
    float LastHitTestY;  // 0x44
    Scaleform::Ptr<Scaleform::Render::TreeNode> pRenNode;  // 0x48
    Scaleform::GFx::DisplayObjectBase::GeomDataType * pGeomData;  // 0x50
    Scaleform::GFx::DisplayObjectBase::PerspectiveDataType * pPerspectiveData;  // 0x58
    Scaleform::GFx::DisplayObjectBase::IndirectTransformDataType * pIndXFormData;  // 0x60
    unsigned short ClipDepth;  // 0x68
    unsigned short Flags;  // 0x6a
    unsigned char BlendMode;  // 0x6c
    unsigned char AvmObjOffset;  // 0x6d
};

class CharacterHandle : public Scaleform::NewOverrideBase<322> {
    void ReleaseCharacter();
public:
    CharacterHandle(const Scaleform::GFx::ASString &, Scaleform::GFx::DisplayObject *, Scaleform::GFx::DisplayObject *);
    ~CharacterHandle();
    const Scaleform::GFx::ASString & GetName() const;
    const Scaleform::GFx::ASString & GetNamePath() const;
    Scaleform::GFx::DisplayObject * GetCharacter() const;
    const Scaleform::GFx::ASString & GetOriginalName() const;
    void SetOriginalName(const Scaleform::GFx::ASString &);
    Scaleform::GFx::DisplayObject * ResolveCharacter(Scaleform::GFx::MovieImpl *) const;
    Scaleform::GFx::DisplayObject * ForceResolveCharacter(Scaleform::GFx::MovieImpl *) const;
    void AddRef();
    void Release(unsigned int refCount = 1);
    void ChangeName(const Scaleform::GFx::ASString &, Scaleform::GFx::DisplayObject *);
    void ResetName(Scaleform::GFx::ASStringManager *);
private:
    int RefCount;  // 0x0
    Scaleform::GFx::DisplayObject * pCharacter;  // 0x8
    Scaleform::GFx::ASString Name;  // 0x10
    Scaleform::GFx::ASString NamePath;  // 0x18
    Scaleform::GFx::ASString OriginalName;  // 0x20
};

class DisplayObject : public Scaleform::GFx::DisplayObjectBase {
public:
    struct DisplayContextStates {
        Scaleform::Render::Matrix2x4<float> * pParentMatrix;  // 0x0
        Scaleform::Render::Cxform * pParentCxform;  // 0x8
        Scaleform::GFx::ResourceBinding * pResourceBinding;  // 0x10
        Scaleform::Render::Matrix2x4<float> CurMatrix;  // 0x20
        Scaleform::Render::Cxform CurCxform;  // 0x40
        bool Masked;  // 0x60
    };
    struct ScrollRectInfo : public Scaleform::NewOverrideBase<322> {
        Scaleform::Render::Rect<double> Rectangle;  // 0x0
        Scaleform::Ptr<Scaleform::GFx::DrawingContext> Mask;  // 0x20
        Scaleform::Render::Matrix3x4<float> OrigTransformMatrix;  // 0x30
        bool IsOrig3D;  // 0x60
    };
    enum FlagMasks {
        Mask_TimelineObject = 1,
        Mask_InstanceBasedName,
        Mask_UsedAsMask = 4,
        Mask_AcceptAnimMoves = 8,
        Mask_ContinueAnimation = 16,
        Mask_ExecutionAborted = 32,
    };
protected:
    virtual Scaleform::GFx::ASString CreateNewInstanceName() const;
public:
    virtual Scaleform::GFx::DrawingContext * GetDrawingContext();
    virtual void DoDisplayCallback();
protected:
    Scaleform::GFx::CharacterHandle * CreateCharacterHandle() const;
    void ResetClipDepth();
public:
    DisplayObject(Scaleform::GFx::ASMovieRootBase *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId);
    virtual ~DisplayObject();
    virtual const Scaleform::Render::Matrix2x4<float> & GetMatrix() const;
    virtual void SetMatrix(const Scaleform::Render::Matrix2x4<float> &);
    virtual const Scaleform::Render::Matrix3x4<float> & GetMatrix3D() const;
    virtual void SetMatrix3D(const Scaleform::Render::Matrix3x4<float> &);
    const char * GetAbsolutePath(Scaleform::String *) const;
    void SetAcceptAnimMovesFlag(bool);
    void ClearAcceptAnimMovesFlag();
    bool IsAcceptAnimMovesFlagSet() const;
    void SetContinueAnimationFlag(bool);
    void ClearContinueAnimationFlag();
    bool IsContinueAnimationFlagSet() const;
    virtual bool GetContinueAnimationFlag() const;
    void SetInstanceBasedNameFlag(bool);
    void ClearInstanceBasedNameFlag();
    bool IsInstanceBasedNameFlagSet() const;
    void SetUsedAsMask(bool);
    void ClearUsedAsMask();
    virtual bool IsUsedAsMask() const;
    void SetExecutionAborted();
    bool IsExecutionAborted() const;
    Scaleform::GFx::MovieImpl * GetMovieImpl() const;
    Scaleform::GFx::ASMovieRootBase * GetASMovieRoot() const;
    int GetAVMVersion() const;
    bool IsAVM1() const;
    bool IsAVM2() const;
    Scaleform::GFx::CharacterHandle * GetCharacterHandle() const;
    bool HasEventHandler(const Scaleform::GFx::EventId &) const;
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual bool OnEvent(const Scaleform::GFx::EventId &);
    Scaleform::GFx::DisplayObject * GetMask() const;
    Scaleform::GFx::DisplayObject * GetMaskOwner() const;
    void SetMask(Scaleform::GFx::DisplayObject *);
    void SetMaskOwner(Scaleform::GFx::DisplayObject *);
    void SetScrollRect(const Scaleform::Render::Rect<double> *);
    const Scaleform::Render::Rect<double> * GetScrollRect() const;
    const Scaleform::GFx::DisplayObject::ScrollRectInfo * GetScrollRectInfo() const;
    bool HasScrollRect() const;
    virtual double GetMouseX() const;
    virtual double GetMouseY() const;
    void SetName(const Scaleform::GFx::ASString &);
    void SetOriginalName(const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString GetName() const;
    Scaleform::GFx::ASString GetOriginalName() const;
    bool HasInstanceBasedName() const;
    virtual bool GetAcceptAnimMoves() const;
    virtual void SetAcceptAnimMoves(bool);
    void SetTimelineObjectFlag(bool);
    bool IsTimelineObjectFlagSet() const;
    bool TransformPointToLocalAndCheckBounds(Scaleform::Render::Point<float> *, const Scaleform::Render::Point<float> &, bool, const Scaleform::Render::Matrix2x4<float> *) const;
protected:
    Scaleform::Ptr<Scaleform::GFx::CharacterHandle> pNameHandle;  // 0x70
    union {
        Scaleform::GFx::DisplayObject * pMaskCharacter;  // 0x78
        Scaleform::GFx::DisplayObject * pMaskOwner;  // 0x78
    };
    Scaleform::GFx::DisplayObject::ScrollRectInfo * pScrollRect;  // 0x80
    unsigned short Flags;  // 0x88
};

}  // namespace GFx

}  // namespace Scaleform
