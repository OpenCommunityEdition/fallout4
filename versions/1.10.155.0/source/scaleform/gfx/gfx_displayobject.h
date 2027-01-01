#pragma once
#include "scaleform/gfx/gfx_asmovierootbase.h"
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
#include "scaleform/render/render_point3.h"

namespace Scaleform { class Log; class MemoryHeap; class String; struct MemAddressStub; }
namespace Scaleform { namespace GFx { class ASMovieRootBase; class ASString; class ASStringManager; class AvmButtonBase; class AvmDisplayObjBase; class AvmDisplayObjContainerBase; class AvmInteractiveObjBase; class AvmSpriteBase; class AvmTextFieldBase; class CharacterHandle; class DisplayObjContainer; class DisplayObject; class DisplayObjectBase; class DrawingContext; class EventId; class FontManager; class InteractiveObject; class MovieDefImpl; class MovieImpl; class ResourceBinding; class ResourceId; class Sprite; }}
namespace Scaleform { namespace Render { class Cxform; class FilterSet; class TreeContainer; class TreeNode; struct Scale9GridInfo; template <class T> class Matrix4x4; template <class T> class Point3; template <class T> class Point; template <class T> class Rect; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; }}}

namespace Scaleform {

namespace GFx {

class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase() {}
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
    const Scaleform::GFx::AvmInteractiveObjBase * ToAvmInteractiveObjBase() const {
        return const_cast<AvmDisplayObjBase *>(this)->ToAvmInteractiveObjBase();
    }

    const Scaleform::GFx::AvmSpriteBase * ToAvmSpriteBase() const { return const_cast<AvmDisplayObjBase *>(this)->ToAvmSpriteBase(); }
    const Scaleform::GFx::AvmButtonBase * ToAvmButttonBase() const { return const_cast<AvmDisplayObjBase *>(this)->ToAvmButttonBase(); }
    const Scaleform::GFx::AvmTextFieldBase * ToAvmTextFieldBase() const {
         return const_cast<AvmDisplayObjBase *>(this)->ToAvmTextFieldBase();
    }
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
        GeomDataType() : X(0), Y(0), XScale(100), YScale(100), Rotation(0), Z(0), ZScale(100), XRotation(0), YRotation(0) { }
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
        PerspectiveDataType() : FieldOfView(0), FocalLength(0) {
            
                ProjectionCenter.x = float(NumberUtil::NaN());
                ProjectionCenter.y = float(NumberUtil::NaN());
            
        }

        bool UpdateViewAndPerspectiveFromData() const { return FieldOfView != 0 || FocalLength != 0; }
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
        TopMostDescr() : pIgnoreMC(NULL), pHitArea(NULL), ControllerIdx(0), TestAll(false) { }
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
    virtual bool Has3D() { return Is3D(); }
    virtual Scaleform::Render::BlendMode GetBlendMode() const;
    virtual void SetBlendMode(Scaleform::Render::BlendMode);
    virtual float GetRatio() const { return 0.0f; }
    virtual void SetRatio(float) { }
    virtual void SetScale9Grid(const Scaleform::Render::Rect<float> &);
    virtual void PropagateScale9GridExists() { }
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
    virtual double GetMouseX() const { return Scaleform::GFx::NumberUtil::NaN(); }
    virtual double GetMouseY() const { return Scaleform::GFx::NumberUtil::NaN(); }
    virtual bool GetAcceptAnimMoves() const { return true; }
    virtual bool GetContinueAnimationFlag() const { return false; }
    virtual void SetAcceptAnimMoves(bool) { }
    virtual bool GetCacheAsBitmap() const;
    virtual void SetCacheAsBitmap(bool);
    virtual void SetFilters(const Scaleform::Render::FilterSet *);
    virtual const Scaleform::Render::FilterSet * GetFilters() const;
    virtual void SetVisible(bool visible) {
        SetVisibleFlag(visible);
        SetDirtyFlag();
    }

    virtual bool GetVisible() const { return (Flags >> 14) & 1; }
    virtual void ForceShutdown() { }
    virtual Scaleform::Render::Rect<float> GetBounds(const Scaleform::Render::Matrix2x4<float> & transform) const {
        return Render::Rect<float>(0);
    }

    virtual Scaleform::Render::Rect<float> GetRectBounds(const Scaleform::Render::Matrix2x4<float> & transform) const {
        return Render::Rect<float>(0);
    }

    virtual bool PointTestLocal(const Scaleform::Render::Point<float> &, unsigned char) const { return false; }
    virtual Scaleform::GFx::DisplayObjectBase::TopMostResult GetTopMostMouseEntity(const Scaleform::Render::Point<float> & point, Scaleform::GFx::DisplayObjectBase::TopMostDescr * ptopMostDescr) {
        ptopMostDescr->pResult = 0;
        return TopMost_FoundNothing;
    }
    virtual Scaleform::GFx::CharacterDef * GetCharacterDef() const = 0;
    virtual Scaleform::GFx::MovieDefImpl * GetResourceMovieDef() const { return pParentChar ? pParentChar->GetResourceMovieDef() : NULL; }
    virtual Scaleform::GFx::FontManager * GetFontManager() const { return pParentChar ? pParentChar->GetFontManager() : NULL; }
    virtual Scaleform::GFx::InteractiveObject * GetTopParent(bool ignoreLockRoot) const {
        return !pParentChar ? NULL : pParentChar->GetTopParent(ignoreLockRoot);
    }

    virtual Scaleform::Render::TreeContainer * GetRenderContainer() { return 0; }
    virtual void Restart() { }
    virtual void AdvanceFrame(bool, float) { }
    virtual bool OnEvent(const Scaleform::GFx::EventId &) { return false; }
    virtual void OnEventLoad() { Flags |= 0x2000; }
    virtual bool OnUnloading();
protected:
    virtual void OnEventUnload();
public:
    virtual Scaleform::Log * GetLog() const;
    virtual bool IsVerboseAction() const;
    virtual bool IsUsedAsMask() const { return false; }
    virtual void SetStateChangeFlags(unsigned char) { }
    virtual unsigned char GetStateChangeFlags() const { return 0; }
    virtual Scaleform::GFx::CharacterDef::CharacterDefType GetType() const { return Scaleform::GFx::CharacterDef::Shape; }
protected:
    void SetInteractiveObjectFlag() { Flags |= 0x80; }
    void SetScriptableObjectFlag() { Flags |= 0x100; }
    void SetDisplayObjContainerFlag() { Flags |= 0x200; }
    void SetSpriteFlag() { Flags |= 0x400; }
    void SetVisibleFlag(bool);
    void ClearVisibleFlag();
    bool IsVisibleFlagSet() const { return (Flags >> 14) & 1; }
    Scaleform::Render::TreeContainer * ConvertToTreeContainer();
    Scaleform::Ptr<Scaleform::Render::TreeNode> SetIndirectTransform(Scaleform::Render::TreeNode *);
    void RemoveIndirectTransform();
public:
    DisplayObjectBase(Scaleform::GFx::ASMovieRootBase *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId);
    virtual ~DisplayObjectBase();
    void BindAvmObj(Scaleform::GFx::AvmDisplayObjBase *);
    bool HasAvmObject() const { return AvmObjOffset != 0; }
    // The object of ActionScript is in the same block of memory, UPInt(AvmObjOffset) * 4 bytes behind this one.
    const Scaleform::GFx::AvmDisplayObjBase * GetAvmObjImpl() const {
        return reinterpret_cast<const Scaleform::GFx::AvmDisplayObjBase *>(reinterpret_cast<const unsigned char *>(this) + UPInt(AvmObjOffset) * 4);
    }

    Scaleform::GFx::AvmDisplayObjBase * GetAvmObjImpl() {
        return reinterpret_cast<Scaleform::GFx::AvmDisplayObjBase *>(reinterpret_cast<unsigned char *>(this) + UPInt(AvmObjOffset) * 4);
    }

    void SetTopmostLevelFlag(bool v) {
        if (v)
            Flags |= Mask_TopmostLevel;
        else
            Flags &= ~Mask_TopmostLevel;
    }

    void ClearTopmostLevelFlag() { SetTopmostLevelFlag(false); }
    Scaleform::GFx::ResourceId GetId() const { return Id; }
    Scaleform::GFx::InteractiveObject * GetParent() const { return pParent; }
    void SetParent(Scaleform::GFx::InteractiveObject * pparent) { pParent = pparent; }
    int GetDepth() const { return Depth; }
    void SetDepth(int depth) { Depth = depth; }
    unsigned int GetCreateFrame() const { return CreateFrame; }
    void SetCreateFrame(unsigned int createFrame) { CreateFrame = createFrame; }
    bool Is3D() const { return pRenNode && pRenNode->Is3D(); }
    bool Is3D(bool) const;
    void Clear3D(bool);
    const Scaleform::Render::Cxform & GetCxform() const;
    void SetCxform(const Scaleform::Render::Cxform &);
    void ConcatenateCxform(const Scaleform::Render::Cxform &);
    void ConcatenateMatrix(const Scaleform::Render::Matrix2x4<float> &);
    unsigned short GetClipDepth() const { return ClipDepth; }
    void SetClipDepth(unsigned short clipDepth) { ClipDepth = clipDepth; }
    bool IsAncestor(Scaleform::GFx::DisplayObjectBase *) const;
    void SetScale9GridExists(bool v) {
        if (v)
            Flags |= Mask_Scale9GridExists;
        else
            Flags &= ~Mask_Scale9GridExists;
    }

    bool DoesScale9GridExist() const { return Flags & 1; }
    Scaleform::Render::Rect<float> GetScale9Grid() const;
    bool HasScale9Grid() const { return !GetScale9Grid().IsEmpty(); }
    Scaleform::Render::Scale9GridInfo * CreateScale9Grid() const;
    bool IsTopmostLevelFlagSet() const { return (Flags >> 1) & 1; }
    void SetAlpha(double);
    double GetAlpha() const;
    bool CheckLastHitResult(float, float) const;
    bool WasLastHitPositive() const;
    void SetLastHitResult(float, float, bool) const;
    void InvalidateHitResult() const;
    void SetLoaded(bool v) {
        if (v)
            Flags |= Mask_Loaded;
        else
            Flags &= ~Mask_Loaded;
    }

    void SetUnloaded(bool v) {
        if (v) {
            Flags |= Mask_Unloaded;
        }
        else {
            SetUnloading(false);
            Flags &= ~Mask_Unloaded;
        }
    }

    void SetJustLoaded(bool v) {
        if (v)
            Flags |= Mask_JustLoaded;
        else
            Flags &= ~Mask_JustLoaded;
    }

    bool IsLoaded() const { return (Flags & Mask_Loaded) != 0; }
    bool IsUnloaded() const { return (Flags >> 4) & 1; }
    bool IsJustLoaded() const { return (Flags & Mask_JustLoaded) != 0; }
    void SetUnloading(bool v) {
        if (v)
            Flags |= Mask_Unloading;
        else
            Flags &= ~Mask_Unloading;
    }

    bool IsUnloading() const { return (Flags & Mask_Unloading) != 0 || Depth < -1; }
    bool IsUnloadQueuedUp() const { return Depth < -1; }
    Scaleform::Render::Matrix2x4<float> GetWorldMatrix() const {
        Render::Matrix2x4<float> m;
        GetWorldMatrix(&m);
        return m;
    }

    void GetWorldMatrix(Scaleform::Render::Matrix2x4<float> *) const;
    Scaleform::Render::Matrix3x4<float> GetWorldMatrix3D() const {
        Render::Matrix3x4<float> m;
        GetWorldMatrix3D(&m);
        return m;
    }

    void GetWorldMatrix3D(Scaleform::Render::Matrix3x4<float> *) const;
    Scaleform::Render::Cxform GetWorldCxform() const;
    void GetWorldCxform(Scaleform::Render::Cxform *) const;
    Scaleform::Render::Matrix2x4<float> GetLevelMatrix() const {
        Render::Matrix2x4<float> m;
        GetLevelMatrix(&m);
        return m;
    }

    void GetLevelMatrix(Scaleform::Render::Matrix2x4<float> *) const;
    Scaleform::Render::Matrix3x4<float> GetLocalMatrix3D() const;
    void GetLocalMatrix3D(Scaleform::Render::Matrix3x4<float> *) const;
    Scaleform::Render::Point<float> Local3DToGlobal(const Scaleform::Render::Point3<float> &) const;
    Scaleform::Render::Point<float> LocalToGlobal(const Scaleform::Render::Point<float> & pt) const {
        return Local3DToGlobal(Render::Point3<float>(pt.x, pt.y, 0));
    }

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
    void OnUnload() { OnEventUnload(); }
    virtual bool IsVerboseActionErrors() const;
    bool IsInteractiveObject() const { return (Flags >> 7) & 1; }
    const Scaleform::GFx::InteractiveObject * CharToInteractiveObject() const {
        return IsInteractiveObject() ? CharToInteractiveObject_Unsafe() : NULL;
    }

    Scaleform::GFx::InteractiveObject * CharToInteractiveObject() {
        return IsInteractiveObject() ? CharToInteractiveObject_Unsafe() : NULL;
    }

    const Scaleform::GFx::InteractiveObject * CharToInteractiveObject_Unsafe() const {
        return reinterpret_cast<const InteractiveObject *>(this);
    }

    Scaleform::GFx::InteractiveObject * CharToInteractiveObject_Unsafe() { return reinterpret_cast<InteractiveObject *>(this); }
    bool IsScriptableObject() const { return (Flags >> 8) & 1; }
    const Scaleform::GFx::DisplayObject * CharToScriptableObject() const {
        return IsScriptableObject() ? CharToScriptableObject_Unsafe() : NULL;
    }

    Scaleform::GFx::DisplayObject * CharToScriptableObject() { return IsScriptableObject() ? CharToScriptableObject_Unsafe() : NULL; }
    const Scaleform::GFx::DisplayObject * CharToScriptableObject_Unsafe() const { return reinterpret_cast<const DisplayObject *>(this); }
    Scaleform::GFx::DisplayObject * CharToScriptableObject_Unsafe() { return reinterpret_cast<DisplayObject *>(this); }
    bool IsDisplayObjContainer() const { return (Flags >> 9) & 1; }
    const Scaleform::GFx::DisplayObjContainer * CharToDisplayObjContainer() const {
        return IsDisplayObjContainer() ? CharToDisplayObjContainer_Unsafe() : NULL;
    }

    Scaleform::GFx::DisplayObjContainer * CharToDisplayObjContainer() {
        return IsDisplayObjContainer() ? CharToDisplayObjContainer_Unsafe() : NULL;
    }

    const Scaleform::GFx::DisplayObjContainer * CharToDisplayObjContainer_Unsafe() const {
        return reinterpret_cast<const DisplayObjContainer *>(this);
    }

    Scaleform::GFx::DisplayObjContainer * CharToDisplayObjContainer_Unsafe() { return reinterpret_cast<DisplayObjContainer *>(this); }
    bool IsSprite() const { return (Flags >> 10) & 1; }
    const Scaleform::GFx::Sprite * CharToSprite() const { return IsSprite() ? CharToSprite_Unsafe() : NULL; }
    Scaleform::GFx::Sprite * CharToSprite() { return IsSprite() ? CharToSprite_Unsafe() : NULL; }
    const Scaleform::GFx::Sprite * CharToSprite_Unsafe() const { return reinterpret_cast<const Sprite *>(this); }
    Scaleform::GFx::Sprite * CharToSprite_Unsafe() { return reinterpret_cast<Sprite *>(this); }
    void SetMovieClipFlag() { Flags |= 0x800; }
    bool IsMovieClip() const { return (Flags >> 11) & 1; }
    const Scaleform::GFx::DisplayObjectBase::IndirectTransformDataType * GetIndirectTransformData() const { return pIndXFormData; }
    bool HasIndirectTransform() const { return Flags >> 15 != 0; }
    bool IsMarkedForRemove() const { return (Flags >> 6) & 1; }
    bool CanAdvanceChar() const { return (~(Flags >> 6) & 1) != 0; }
    void MarkForRemove(bool v) {
        if (v)
            Flags |= Mask_MarkedForRemove;
        else
            Flags &= ~Mask_MarkedForRemove;
    }

    void ClearMarkForRemove() { MarkForRemove(false); }
    Scaleform::GFx::DisplayObjectBase::GeomDataType & GetGeomData(Scaleform::GFx::DisplayObjectBase::GeomDataType &) const;
    void SetGeomData(const Scaleform::GFx::DisplayObjectBase::GeomDataType &);
    Scaleform::GFx::DisplayObjectBase::GeomDataType * GetGeomDataPtr() { return pGeomData; }
    const Scaleform::GFx::DisplayObjectBase::PerspectiveDataType * GetPerspectiveDataPtr() const { return pPerspectiveData; }
    Scaleform::GFx::InteractiveObject * GetTopMostMouseEntityDef(Scaleform::GFx::CharacterDef *, const Scaleform::Render::Point<float> &, bool, const Scaleform::GFx::InteractiveObject *);
    Scaleform::GFx::MovieImpl * GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
    Scaleform::GFx::ASMovieRootBase * GetASMovieRoot() const { return pASRoot; }
    int GetAVMVersion() const { return pASRoot->GetAVMVersion(); }
    bool IsAVM1() const { return GetAVMVersion() == 1; }
    bool IsAVM2() const { return GetAVMVersion() == 2; }
    void SetDirtyFlag();
    void SetRendererString(const char *);
    const char * GetRendererString();
    void SetRendererFloat(float);
    float GetRendererFloat();
    void DisableBatching(bool);
    bool IsBatchingDisabled();
    SF_MEMORY_REDEFINE_NEW(DisplayObjectBase, 322)
    static void *operator new(Scaleform::UPInt, void *ptr) { return ptr; }
    static void operator delete(void *, void *) { }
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
    const Scaleform::GFx::ASString & GetName() const { return Name; }
    const Scaleform::GFx::ASString & GetNamePath() const { return NamePath; }
    Scaleform::GFx::DisplayObject * GetCharacter() const { return pCharacter; }
    const Scaleform::GFx::ASString & GetOriginalName() const { return OriginalName; }
    void SetOriginalName(const Scaleform::GFx::ASString & name) { OriginalName = name; }
    Scaleform::GFx::DisplayObject * ResolveCharacter(Scaleform::GFx::MovieImpl *) const;
    Scaleform::GFx::DisplayObject * ForceResolveCharacter(Scaleform::GFx::MovieImpl *) const;
    void AddRef() { ++RefCount; }
    void Release(unsigned int refCount = 1) {
        --RefCount;
        if (RefCount <= 0)
            delete this;
    }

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
    virtual Scaleform::GFx::DrawingContext * GetDrawingContext() { return 0; }
    virtual void DoDisplayCallback() { }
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
    void SetAcceptAnimMovesFlag(bool v) {
        if (v)
            Flags |= Mask_AcceptAnimMoves;
        else
            Flags &= ~Mask_AcceptAnimMoves;
    }

    void ClearAcceptAnimMovesFlag() { SetAcceptAnimMovesFlag(false); }
    bool IsAcceptAnimMovesFlagSet() const { return (Flags >> 3) & 1; }
    void SetContinueAnimationFlag(bool v) {
        if (v)
            Flags |= Mask_ContinueAnimation;
        else
            Flags &= ~Mask_ContinueAnimation;
    }

    void ClearContinueAnimationFlag() { SetContinueAnimationFlag(false); }
    bool IsContinueAnimationFlagSet() const { return (Flags >> 4) & 1; }
    virtual bool GetContinueAnimationFlag() const { return (Flags >> 4) & 1; }
    void SetInstanceBasedNameFlag(bool v) {
        if (v)
            Flags |= Mask_InstanceBasedName;
        else
            Flags &= ~Mask_InstanceBasedName;
    }

    void ClearInstanceBasedNameFlag() { Flags &= ~0x2; }
    bool IsInstanceBasedNameFlagSet() const { return (Flags >> 1) & 1; }
    void SetUsedAsMask(bool v) {
        if (v)
            Flags |= Mask_UsedAsMask;
        else
            Flags &= ~Mask_UsedAsMask;
    }

    void ClearUsedAsMask() { SetUsedAsMask(false); }
    virtual bool IsUsedAsMask() const { return (Flags >> 2) & 1; }
    void SetExecutionAborted() { Flags |= 0x20; }
    bool IsExecutionAborted() const { return (Flags >> 5) & 1; }
    Scaleform::GFx::MovieImpl * GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
    Scaleform::GFx::ASMovieRootBase * GetASMovieRoot() const { return pASRoot; }
    int GetAVMVersion() const { return pASRoot->GetAVMVersion(); }
    bool IsAVM1() const { return GetAVMVersion() == 1; }
    bool IsAVM2() const { return GetAVMVersion() == 2; }
    Scaleform::GFx::CharacterHandle * GetCharacterHandle() const { return pNameHandle ? pNameHandle.GetPtr() : CreateCharacterHandle(); }
    bool HasEventHandler(const Scaleform::GFx::EventId &) const;
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual bool OnEvent(const Scaleform::GFx::EventId &);
    Scaleform::GFx::DisplayObject * GetMask() const;
    Scaleform::GFx::DisplayObject * GetMaskOwner() const;
    void SetMask(Scaleform::GFx::DisplayObject *);
    void SetMaskOwner(Scaleform::GFx::DisplayObject *);
    void SetScrollRect(const Scaleform::Render::Rect<double> *);
    const Scaleform::Render::Rect<double> * GetScrollRect() const {
        return reinterpret_cast<const Scaleform::Render::Rect<double> *>(pScrollRect);
    }
    const Scaleform::GFx::DisplayObject::ScrollRectInfo * GetScrollRectInfo() const { return pScrollRect; }
    bool HasScrollRect() const { return pScrollRect != 0; }
    virtual double GetMouseX() const;
    virtual double GetMouseY() const;
    void SetName(const Scaleform::GFx::ASString &);
    void SetOriginalName(const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString GetName() const;
    Scaleform::GFx::ASString GetOriginalName() const;
    bool HasInstanceBasedName() const { return (Flags >> 1) & 1; }
    virtual bool GetAcceptAnimMoves() const { return (Flags >> 3) & 1; }
    virtual void SetAcceptAnimMoves(bool);
    void SetTimelineObjectFlag(bool v) {
        if (v)
            Flags |= Mask_TimelineObject;
        else
            Flags &= ~Mask_TimelineObject;
    }

    bool IsTimelineObjectFlagSet() const { return Flags & 1; }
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
