#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_listalloc.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_events.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_matrix4x4.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_profiler.h"
#include "scaleform/render/render_queue.h"
#include "scaleform/render/render_states.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/render_viewport.h"
#include "scaleform/render/renderer2d.h"

namespace Scaleform { class MemoryHeap; template <int T, int U, int V> struct ArrayConstPolicy; }
namespace Scaleform { namespace Render { class BeginDisplayData; class BlendPrimitive; class BundleIterator; class CacheablePrimitive; class Color; class ComplexMesh; class Cxform; class FilterPrimitive; class HAL; class HALNotify; class MaskPrimitive; class MatrixState; class MemoryManager; class MeshCache; class Primitive; class PrimitiveBatch; class PrimitiveFill; class RQCacheInterface; class RenderBufferManager; class RenderEvent; class RenderSync; class RenderTarget; class Renderer2DImpl; class StereoImplBase; class Texture; class TextureManager; class ThreadCommandQueue; class Viewport; struct DICommand; struct HALInitParams; struct PrimitiveFillData; struct StereoParams; struct VertexFormat; template <class T> class Matrix2x4; template <class T> class Matrix3x4; template <class T> class Matrix4x4; template <class T> class Size; template <class T> class StrideArray; }}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { class HMatrix; }}}

namespace Scaleform {

namespace Render {

enum StereoDisplay {
    StereoCenter,
    StereoLeft,
    StereoRight,
};

struct StereoParams {
    StereoParams() :
        DisplayWidthCm(0.0f),
        Distortion(0.75f),
        DisplayDiagInches(52.0f),
        DisplayAspectRatio(0.5625f),
        EyeSeparationCm(6.4f) {
    }
    float DisplayWidthCm;  // 0x0
    float Distortion;  // 0x4
    float DisplayDiagInches;  // 0x8
    float DisplayAspectRatio;  // 0xc
    float EyeSeparationCm;  // 0x10
};

class StereoImplBase : public Scaleform::RefCountBase<Scaleform::Render::StereoImplBase, 2> {
public:
    virtual void SetParams(const Scaleform::Render::StereoParams &arStereoParams) {
        S3DParams.DisplayWidthCm = arStereoParams.DisplayWidthCm;
        S3DParams.Distortion = arStereoParams.Distortion;
        S3DParams.DisplayDiagInches = arStereoParams.DisplayDiagInches;
        S3DParams.DisplayAspectRatio = arStereoParams.DisplayAspectRatio;
        S3DParams.EyeSeparationCm = arStereoParams.EyeSeparationCm;
    }
    virtual const StereoParams &GetParams() { return S3DParams; }
    virtual void GetStereoProj(const Scaleform::Render::Matrix4x4<float> &, float, Scaleform::Render::Matrix4x4<float> *, Scaleform::Render::Matrix4x4<float> *, float) const;
protected:
    Scaleform::Render::StereoParams S3DParams;  // 0x10
};

class MatrixState : public Scaleform::RefCountBase<Scaleform::Render::MatrixState, 65> {
public:
    virtual Scaleform::Render::Matrix2x4<float> & GetFullViewportMatrix(const Scaleform::Render::Size<int> &);
    virtual void SetUserMatrix(const Scaleform::Render::Matrix2x4<float> &);
    virtual void SetUserMatrix(const Scaleform::Render::Matrix2x4<float> &, const Scaleform::Render::Matrix2x4<float> &);
    virtual void SetViewportMatrix(const Scaleform::Render::Matrix2x4<float> &);
    virtual Scaleform::Render::Viewport SetOrientation(const Scaleform::Render::Viewport &);
    virtual void CopyFrom(Scaleform::Render::MatrixState *);
    virtual void CopyTo(Scaleform::Render::MatrixState *);
    virtual void Copy(Scaleform::Render::MatrixState *, Scaleform::Render::MatrixState *);
protected:
    virtual void recalculateUVPOC() const;
public:
    MatrixState();
    MatrixState(Scaleform::Render::HAL *);
    const Scaleform::Render::Matrix4x4<float> & GetUVP(const Scaleform::Render::Rect<int> &) const;
    const Scaleform::Render::Matrix4x4<float> & GetUVP() const;
protected:
    const Scaleform::Render::Matrix4x4<float> & updateStereoProjection(float) const;
public:
    Scaleform::Render::Matrix2x4<float> View2D;  // 0x10
    Scaleform::Render::Matrix3x4<float> View3D;  // 0x30
    Scaleform::Render::Matrix4x4<float> Proj3D;  // 0x60
    Scaleform::Render::Matrix4x4<float> Proj3DLeft;  // 0xa0
    Scaleform::Render::Matrix4x4<float> Proj3DRight;  // 0xe0
    Scaleform::Render::Matrix2x4<float> User;  // 0x120
    Scaleform::Render::Matrix2x4<float> User3D;  // 0x140
    Scaleform::Render::Matrix2x4<float> Orient2D;  // 0x160
    Scaleform::Render::Matrix4x4<float> Orient3D;  // 0x180
    Scaleform::Render::Rect<int> ViewRectOriginal;  // 0x1c0
    Scaleform::Render::Rect<int> ViewRect;  // 0x1d0
    Scaleform::Render::Matrix2x4<float> UserView;  // 0x1e0
    Scaleform::Render::Matrix4x4<float> UVPO;  // 0x200
    Scaleform::Render::Matrix4x4<float> ViewRectCompensated3D;  // 0x240
    bool UVPOChanged;  // 0x280
    bool OrientationSet;  // 0x281
    Scaleform::Render::StereoDisplay S3DDisplay;  // 0x284
    Scaleform::Ptr<Scaleform::Render::StereoImplBase> S3DImpl;  // 0x288
    Scaleform::Render::HAL * pHAL;  // 0x290
protected:
    Scaleform::Render::Matrix2x4<float> FullViewportMVP;  // 0x2a0
};

enum HALNotifyType {
    HAL_Initialize,
    HAL_Shutdown,
    HAL_PrepareForReset,
    HAL_RestoreAfterReset,
    HAL_FinalPassBegin,
};

class HALNotify : public Scaleform::ListNode<Scaleform::Render::HALNotify> {
public:
    virtual ~HALNotify() {}
    virtual void OnHALEvent(Scaleform::Render::HALNotifyType) = 0;
    HALNotify() {
        pNext = 0;
        pPrev = 0;
    }
};

struct HALInitParams {
    HALInitParams(Scaleform::Render::MemoryManager * mmanager, unsigned long halConfigFlags, void * renderThreadId) :
        pMemoryManager(mmanager),
        ConfigFlags(halConfigFlags),
        RenderThreadId(renderThreadId),
        RenderQueueSize(256) {
    }
    Scaleform::Render::MemoryManager * pMemoryManager;  // 0x0
    unsigned int ConfigFlags;  // 0x8
    void * RenderThreadId;  // 0x10
    Scaleform::Ptr<Scaleform::Render::TextureManager> pTextureManager;  // 0x18
    Scaleform::Ptr<Scaleform::Render::RenderBufferManager> pRenderBufferManager;  // 0x20
    unsigned int RenderQueueSize;  // 0x28
};

class BeginDisplayData : public Scaleform::ListNode<Scaleform::Render::BeginDisplayData> {
public:
    BeginDisplayData(const Color &backgroundColor, const Viewport &vp) : BackgroundColor(backgroundColor), VP(vp) { }
    BeginDisplayData();
    Scaleform::Render::Color BackgroundColor;  // 0x10
    Scaleform::Render::Viewport VP;  // 0x14
};

class HAL : public Scaleform::RefCountBase<Scaleform::Render::HAL, 65> {
public:
    enum PushRenderTargetFlags {
        PRT_NoClear = 1,
        PRT_Resolve,
        PRT_NoSet = 4,
    };
    enum EnableIgnoreValue {
        EnableIgnore_Off,
        EnableIgnore_On,
        EnableIgnore_Ignore,
    };
    enum BlendOp {
        BlendOp_ADD,
        BlendOp_MAX,
        BlendOp_MIN,
        BlendOp_REVSUBTRACT,
        BlendOp_Count,
    };
    enum BlendFactor {
        BlendFactor_ZERO,
        BlendFactor_ONE,
        BlendFactor_SRCALPHA,
        BlendFactor_INVSRCALPHA,
        BlendFactor_DESTCOLOR,
        BlendFactor_INVDESTCOLOR,
        BlendFactor_Count,
    };
    enum DepthStencilFunction {
        DepthStencilFunction_Ignore,
        DepthStencilFunction_Never,
        DepthStencilFunction_Less,
        DepthStencilFunction_Equal,
        DepthStencilFunction_LessEqual,
        DepthStencilFunction_Greater,
        DepthStencilFunction_NotEqual,
        DepthStencilFunction_GreaterEqual,
        DepthStencilFunction_Always,
        DepthStencilFunction_Count,
    };
    enum StencilOp {
        StencilOp_Ignore,
        StencilOp_Keep,
        StencilOp_Replace,
        StencilOp_Increment,
        StencilOp_Count,
    };
    struct Stats {
        Stats() : Primitives(0), Meshes(0), Triangles(0), Masks(0), RTChanges(0), Filters(0) { }
        void Clear() { Primitives = Meshes = Triangles = Masks = RTChanges = Filters = 0; }
        unsigned int Primitives;  // 0x0
        unsigned int Meshes;  // 0x4
        unsigned int Triangles;  // 0x8
        unsigned int Masks;  // 0xc
        unsigned int RTChanges;  // 0x10
        unsigned int Filters;  // 0x14
    };
    struct BlendModeDescriptor {
        Scaleform::Render::HAL::BlendOp Operator;  // 0x0
        Scaleform::Render::HAL::BlendFactor SourceColor;  // 0x4
        Scaleform::Render::HAL::BlendFactor DestColor;  // 0x8
        Scaleform::Render::HAL::BlendOp AlphaOperator;  // 0xc
        Scaleform::Render::HAL::BlendFactor SourceAlpha;  // 0x10
        Scaleform::Render::HAL::BlendFactor DestAlpha;  // 0x14
    };
    struct HALBlendState {
        HALBlendState() : Mode(Blend_None), SourceAc(false), ForceAc(false), BlendEnable(false) { }
        Scaleform::Render::BlendMode Mode;  // 0x0
        bool SourceAc;  // 0x4
        bool ForceAc;  // 0x5
        bool BlendEnable;  // 0x6
    };
    enum DepthStencilMode {
        DepthStencil_Invalid,
        DepthStencil_Disabled,
        DepthStencil_StencilClear,
        DepthStencil_StencilClearHigher,
        DepthStencil_StencilIncrementEqual,
        DepthStencil_StencilTestLessEqual,
        DepthStencil_DepthWrite,
        DepthStencil_DepthTestEqual,
        DepthStencil_Count,
    };
    struct HALDepthStencilDescriptor {
        Scaleform::Render::HAL::EnableIgnoreValue DepthTestEnable;  // 0x0
        Scaleform::Render::HAL::EnableIgnoreValue DepthWriteEnable;  // 0x4
        Scaleform::Render::HAL::EnableIgnoreValue StencilEnable;  // 0x8
        Scaleform::Render::HAL::EnableIgnoreValue ColorWriteEnable;  // 0xc
        Scaleform::Render::HAL::DepthStencilFunction DepthFunction;  // 0x10
        Scaleform::Render::HAL::DepthStencilFunction StencilFunction;  // 0x14
        Scaleform::Render::HAL::StencilOp StencilPassOp;  // 0x18
        Scaleform::Render::HAL::StencilOp StencilFailOp;  // 0x1c
        Scaleform::Render::HAL::StencilOp StencilZFailOp;  // 0x20
    };
    enum RasterModeType {
        RasterMode_Solid,
        RasterMode_Wireframe,
        RasterMode_Point,
        RasterMode_Count,
        RasterMode_Default = 0,
    };
    enum HALStateFlags {
        HS_ModeSet = 1,
        HS_InFrame,
        HS_InScene = 4,
        HS_InDisplay = 8,
        HS_InRenderTarget = 16,
        HS_ViewValid = 32,
        HS_DrawingMask = 64,
        HS_DrawingFilter = 128,
        HS_InCachedFilter = 256,
        HS_InCachedBlend = 512,
        HS_SceneInDisplay = 0x400,
        HS_InCachedTarget = 768,
        HS_DeviceValid = 0x1000,
        HS_ReadyForReset = 0x2000,
        HS_InGxmScene = 0x10000,
        HS_SceneChanged = 0x20000,
    };
    struct BlendStackEntry {
        Scaleform::Ptr<Scaleform::Render::BlendPrimitive> pPrimitive;  // 0x0
        Scaleform::Ptr<Scaleform::Render::RenderTarget> pRenderTarget;  // 0x8
        Scaleform::Ptr<Scaleform::Render::RenderTarget> pLayerAlpha;  // 0x10
        bool LayerAlphaCleared;  // 0x18
        bool NoLayerParent;  // 0x19
    };
    struct MaskStackEntry {
        Scaleform::Ptr<Scaleform::Render::MaskPrimitive> pPrimitive;  // 0x0
        bool OldViewportValid;  // 0x8
        Scaleform::Render::Rect<int> OldViewRect;  // 0xc
    };
    struct RenderTargetEntry {
        Scaleform::Ptr<Scaleform::Render::RenderTarget> pRenderTarget;  // 0x0
        Scaleform::Render::MatrixState OldMatrixState;  // 0x10
        Scaleform::Render::Rect<int> OldViewRect;  // 0x2d0
        Scaleform::Render::Viewport OldViewport;  // 0x2e0
    };
    struct FilterStackEntry {
        Scaleform::Ptr<Scaleform::Render::FilterPrimitive> pPrimitive;  // 0x0
        Scaleform::Ptr<Scaleform::Render::RenderTarget> pRenderTarget;  // 0x8
    };
    typedef Scaleform::ArrayConstPolicy<0, 8, 1> NeverShrinkPolicy;
    typedef Scaleform::ArrayLH<Scaleform::Render::Matrix3x4<float>, 2, Scaleform::ArrayConstPolicy<0, 8, 1> > ViewMatrix3DStackType;
    typedef Scaleform::ArrayLH<Scaleform::Render::Matrix4x4<float>, 2, Scaleform::ArrayConstPolicy<0, 8, 1> > ProjectionMatrix3DStackType;
    typedef Scaleform::ArrayLH<Scaleform::Render::HAL::BlendStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1> > BlendStackType;
    typedef Scaleform::ArrayLH<Scaleform::Render::HAL::MaskStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1> > MaskStackType;
    typedef Scaleform::ArrayLH<Scaleform::Render::HAL::RenderTargetEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1> > RenderTargetStackType;
    typedef Scaleform::ArrayLH<Scaleform::Render::HAL::FilterStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1> > FilterStackType;
    typedef Scaleform::ListAllocLH_POD<Scaleform::Render::BeginDisplayData, 127, 2> BeginDisplayDataType;
    typedef Scaleform::ArrayLH<const Scaleform::Render::UserDataState::Data *, 2, Scaleform::ArrayConstPolicy<0, 8, 1> > UserDataStackType;
protected:
    virtual bool initHAL(const Scaleform::Render::HALInitParams &);
    virtual void initMatrices();
    virtual bool shutdownHAL();
public:
    virtual bool IsInitialized() const { return (HALState & HS_ModeSet) != 0; }
    virtual bool BeginFrame();
    virtual void EndFrame();
    virtual void FinishFrame();
    virtual void Flush();
    virtual bool BeginScene();
    virtual bool EndScene();
    virtual void beginDisplay(Scaleform::Render::BeginDisplayData *);
    virtual void endDisplay();
    virtual void SetUserMatrix(const Matrix2x4<float> &user) { Matrices->SetUserMatrix(user); }
    virtual void SetUserMatrix(const Matrix2x4<float> &user, const Matrix2x4<float> &user3D) { Matrices->SetUserMatrix(user, user3D); }
    virtual void CalcHWViewMatrix(unsigned int, Scaleform::Render::Matrix2x4<float> *, const Scaleform::Render::Rect<int> &, int, int);
    virtual Matrix2x4<float> GetOrientationMatrix() const { return Matrices->Orient2D; }
    virtual void updateViewport() = 0;
    virtual void clearSolidRectangle(const Scaleform::Render::Rect<int> &, Scaleform::Render::Color, bool) = 0;
    virtual RenderBufferManager *GetRenderBufferManager() const { return pRenderBufferManager; }
    virtual Scaleform::Render::RenderTarget * GetDefaultRenderTarget();
    virtual Scaleform::Render::RenderTarget * CreateRenderTarget(Scaleform::Render::Texture *, bool) = 0;
    virtual Scaleform::Render::RenderTarget * CreateTempRenderTarget(const Scaleform::Render::Size<unsigned long> &, bool) = 0;
    virtual bool SetRenderTarget(Scaleform::Render::RenderTarget *, bool) = 0;
    virtual void PushRenderTarget(const Scaleform::Render::Rect<float> &, Scaleform::Render::RenderTarget *, unsigned int, Scaleform::Render::Color) = 0;
    virtual void PopRenderTarget(unsigned int) = 0;
    virtual bool createDefaultRenderBuffer() = 0;
    virtual void destroyRenderBuffers();
    virtual Scaleform::Render::PrimitiveFill * CreatePrimitiveFill(const Scaleform::Render::PrimitiveFillData &);
    virtual bool IsPrepassRequired() const { return false; }
    virtual void SetDisplayPass(DisplayPass pass) { CurrentPass = pass; }
    virtual DisplayPass GetDisplayPass() const { return CurrentPass; }
    virtual void DrawBundleEntries(Scaleform::Render::BundleIterator, Scaleform::Render::Renderer2DImpl *);
    virtual void Draw(const Scaleform::Render::RenderQueueItem &);
    virtual void DrawProcessedPrimitive(Scaleform::Render::Primitive *, Scaleform::Render::PrimitiveBatch *, Scaleform::Render::PrimitiveBatch *) = 0;
    virtual void DrawProcessedComplexMeshes(Scaleform::Render::ComplexMesh *, const Scaleform::Render::StrideArray<Scaleform::Render::MatrixPoolImpl::HMatrix> &) = 0;
    virtual void PushMask_BeginSubmit(Scaleform::Render::MaskPrimitive *);
    virtual void EndMaskSubmit();
    virtual void PopMask();
    virtual void PushBlendMode(Scaleform::Render::BlendPrimitive *);
    virtual void PopBlendMode();
    virtual void applyBlendModeEnable(bool);
protected:
    virtual void applyBlendModeImpl(Scaleform::Render::BlendMode, bool, bool) = 0;
    virtual void applyBlendModeEnableImpl(bool) { }
    virtual bool shouldRenderTargetBlend(const BlendPrimitive *) const { return true; }
public:
    virtual bool IsRasterModeSupported(RasterModeType) const { return true; }
    virtual void PrepareCacheable(Scaleform::Render::CacheablePrimitive *, bool);
    virtual void PushFilters(Scaleform::Render::FilterPrimitive *);
    virtual void PopFilters();
    virtual void drawUncachedFilter(const FilterStackEntry &) { }
    virtual void drawCachedFilter(FilterPrimitive *) { }
    virtual unsigned int DrawableCommandGetFlags(const Scaleform::Render::DICommand *) const;
    virtual void DrawableCxform(Texture **, const Matrix2x4<float> *, const Cxform *) { }
    virtual void DrawableCompare(Texture **, const Matrix2x4<float> *) { }
    virtual void DrawableCopyChannel(Texture **, const Matrix2x4<float> *, const Matrix4x4<float> *) { }
    virtual void DrawableMerge(Texture **, const Matrix2x4<float> *, const Matrix4x4<float> *) { }
    virtual void DrawableCopyPixels(Texture **, const Matrix2x4<float> *, const Matrix2x4<float> &, bool, bool) { }
    virtual void DrawablePaletteMap(Texture **, const Matrix2x4<float> *, const Matrix2x4<float> &, unsigned, const UInt32 *) { }
    virtual void DrawableCopyback(Texture *, const Matrix2x4<float> &, const Matrix2x4<float> &, unsigned) { }
    virtual void GetStats(Scaleform::Render::HAL::Stats *, bool);
    virtual Scaleform::Render::RenderEvent & GetEvent(Scaleform::Render::EventType);
    virtual Scaleform::Render::TextureManager * GetTextureManager() const = 0;
    virtual Scaleform::Render::MeshCache & GetMeshCache() = 0;
    virtual RQCacheInterface &GetRQCacheInterface() { return QueueProcessor.GetQueueCachesRef(); }
    virtual RenderQueueProcessor &GetRQProcessor() { return QueueProcessor; }
    virtual RenderSync *GetRenderSync() { return 0; }
    virtual void MapVertexFormat(Scaleform::Render::PrimitiveFillType, const Scaleform::Render::VertexFormat *, const Scaleform::Render::VertexFormat **, const Scaleform::Render::VertexFormat **, const Scaleform::Render::VertexFormat **, unsigned int) = 0;
    virtual unsigned int GetMaximumBatchCount(Scaleform::Render::Primitive *) = 0;
    virtual void SetStereoImpl(StereoImplBase *pstereoImpl) { Matrices->S3DImpl = pstereoImpl; }
    virtual void SetStereoParams(StereoParams params) {
        if (params.DisplayWidthCm == 0) {
            // the width of a screen of this diagonal, in inches, to centimeters
            float diag = sqrtf(1.0f / params.DisplayAspectRatio / params.DisplayAspectRatio + 1.0f);
            params.DisplayWidthCm = params.DisplayDiagInches / diag * 2.54f;
        }
        if (Matrices->S3DImpl)
            Matrices->S3DImpl->SetParams(params);
    }
    virtual void SetStereoDisplay(StereoDisplay display, bool) {
        Matrices->S3DDisplay = display;
        Matrices->UVPOChanged = true;
    }
    virtual float GetViewportScaling() const { return -1.0f; }
    virtual void PushUserData(const Scaleform::Render::UserDataState::Data *);
    virtual void PopUserData();
    virtual bool shouldRenderFilters(const FilterPrimitive *) const { return true; }
protected:
    virtual void drawScreenQuad() = 0;
    virtual void profilerApplyUniform(ProfilerUniform, unsigned, float *) { }
    virtual void profilerDrawCacheablePrimArea(const CacheablePrimitive *) { }
    virtual void applyDepthStencilMode(Scaleform::Render::HAL::DepthStencilMode, unsigned int) = 0;
    virtual bool checkDepthStencilBufferCaps() = 0;
    virtual void drawMaskClearRectangles(const Scaleform::Render::MatrixPoolImpl::HMatrix *, unsigned __int64);
    virtual void drawMaskClearRectangles(const Scaleform::Render::Matrix2x4<float> *, unsigned __int64) = 0;
    virtual void beginMaskDisplay();
    virtual void endMaskDisplay();
    virtual void applyRasterModeImpl(Scaleform::Render::HAL::RasterModeType) = 0;
public:
    HAL(Scaleform::Render::ThreadCommandQueue *);
    void BeginDisplay(Scaleform::Render::Color, const Scaleform::Render::Viewport &);
    void EndDisplay();
    void Draw(RenderQueueItem::Interface *pinterface, void *pdata) { Draw(RenderQueueItem(pinterface, pdata)); }
    void applyBlendMode(const Scaleform::Render::HAL::HALBlendState &);
    void applyBlendMode(Scaleform::Render::BlendMode, bool, bool);
protected:
    Scaleform::Render::BlendMode getLastBlendModeOrDefault() const;
public:
    void SetRasterMode(Scaleform::Render::HAL::RasterModeType);
    ProfileViews &GetProfiler() { return Profiler; }
    void AddNotify(HALNotify *pnotify) { NotifyList.PushBack(pnotify); }
    void RemoveNotify(HALNotify *pnotify) { pnotify->RemoveNode(); }
    void PushView3D(const Scaleform::Render::Matrix3x4<float> &);
    void PushProj3D(const Scaleform::Render::Matrix4x4<float> &);
    void PopView3D();
    void PopProj3D();
    void SetFullViewRect(const Rect<int> &rect) {
        Matrices->ViewRectOriginal = rect;
        Matrices->UVPOChanged = true;
    }
    const Scaleform::Render::Matrix3x4<float> & GetView3D() const;
    const Scaleform::Render::Matrix4x4<float> & GetProj3D() const;
    MatrixState *GetMatrices() const { return Matrices; }
    unsigned GetHALState() const { return HALState; }
    unsigned long GetConfigFlags() const;
    void * GetRenderThreadId() const;
    ThreadCommandQueue *GetThreadCommandQueue() const { return pRTCommandQueue; }
protected:
    void notifyHandlers(HALNotifyType type) {
        HALNotify *pnotify = NotifyList.GetFirst();
        while (!NotifyList.IsNull(pnotify)) {
            HALNotify *pnext = NotifyList.GetNext(pnotify);
            pnotify->OnHALEvent(type);
            pnotify = pnext;
        }
    }
    void checkState_EmitWarnings(unsigned int, const char *);
    bool checkState(unsigned requiredState, const char *pfunctionName) {
        if ((HALState & requiredState) != requiredState) {
            checkState_EmitWarnings(requiredState, pfunctionName);
            return false;
        }
        return true;
    }
    HAL *getThis() { return this; }
    void applyRasterMode(Scaleform::Render::HAL::RasterModeType);
public:
    static Scaleform::Render::HAL::BlendModeDescriptor BlendModeTable[20];
protected:
    static Scaleform::Render::HAL::HALDepthStencilDescriptor DepthStencilModeTable[8];
    unsigned int HALState;  // 0x10
    Scaleform::Render::DisplayPass CurrentPass;  // 0x14
    Scaleform::List<Scaleform::Render::HALNotify, Scaleform::Render::HALNotify> NotifyList;  // 0x18
    Scaleform::Ptr<Scaleform::Render::MatrixState> Matrices;  // 0x28
    Scaleform::Render::ProfileViews Profiler;  // 0x30
    Scaleform::Render::HAL::Stats AccumulatedStats;  // 0x48
    unsigned long VMCFlags;  // 0x60
    unsigned long FillFlags;  // 0x64
    void * RenderThreadID;  // 0x68
    Scaleform::MemoryHeap * pHeap;  // 0x70
    Scaleform::Render::ThreadCommandQueue * pRTCommandQueue;  // 0x78
    Scaleform::Render::RenderQueue Queue;  // 0x80
    Scaleform::Ptr<Scaleform::Render::RenderBufferManager> pRenderBufferManager;  // 0xa0
    Scaleform::Render::RenderQueueProcessor QueueProcessor;  // 0xa8
    Scaleform::ArrayLH<Scaleform::Render::Matrix3x4<float>, 2, Scaleform::ArrayConstPolicy<0, 8, 1> > ViewMatrix3DStack;  // 0x1f0
    Scaleform::ArrayLH<Scaleform::Render::Matrix4x4<float>, 2, Scaleform::ArrayConstPolicy<0, 8, 1> > ProjectionMatrix3DStack;  // 0x208
    Scaleform::Render::HAL::HALBlendState CurrentBlendState;  // 0x220
    Scaleform::Render::HAL::DepthStencilMode CurrentDepthStencilState;  // 0x228
    unsigned int CurrentStencilRef;  // 0x22c
    bool StencilChecked;  // 0x230
    bool StencilAvailable;  // 0x231
    bool MultiBitStencil;  // 0x232
    bool DepthBufferAvailable;  // 0x233
    Scaleform::Render::HAL::RasterModeType NextSceneRasterMode;  // 0x234
    Scaleform::Render::HAL::RasterModeType CurrentSceneRasterMode;  // 0x238
    Scaleform::Render::HAL::RasterModeType AppliedSceneRasterMode;  // 0x23c
public:
    Scaleform::ArrayLH<Scaleform::Render::HAL::BlendStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1> > BlendModeStack;  // 0x240
    Scaleform::ArrayLH<Scaleform::Render::HAL::MaskStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1> > MaskStack;  // 0x258
    unsigned int MaskStackTop;  // 0x270
    Scaleform::ArrayLH<Scaleform::Render::HAL::RenderTargetEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1> > RenderTargetStack;  // 0x278
    Scaleform::ArrayLH<Scaleform::Render::HAL::FilterStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1> > FilterStack;  // 0x290
    int CacheableIndex;  // 0x2a8
    int CacheablePrepIndex;  // 0x2ac
    Scaleform::ListAllocLH_POD<Scaleform::Render::BeginDisplayData, 127, 2> BeginDisplayDataList;  // 0x2b0
    Scaleform::ArrayLH<const Scaleform::Render::UserDataState::Data *, 2, Scaleform::ArrayConstPolicy<0, 8, 1> > UserDataStack;  // 0x2d8
    Scaleform::Render::Viewport VP;  // 0x2f0
    Scaleform::Render::Rect<int> ViewRect;  // 0x31c
};

}  // namespace Render

}  // namespace Scaleform
