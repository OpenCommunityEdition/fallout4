#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_states.h"
#include "scaleform/render/render_threadcommandqueue.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { class Color; class Cxform; class DICommandQueue; class DIPixelProvider; class DrawableImage; class DrawableImageContext; class Fence; class Filter; class HAL; class Palette; class RenderTarget; class Texture; class TextureManager; class ThreadCommandQueue; class TreeNode; class TreeRoot; template <class T> class Matrix2x4; template <class T> class Point; template <class T> class Rect; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; class RenderNotify; }}}

namespace Scaleform {

namespace Render {

class DrawableImageContext : public Scaleform::RefCountBase<Scaleform::Render::DrawableImageContext, 2>, public Scaleform::Render::ContextImpl::ContextCaptureNotify {
public:
    virtual void ExecuteNextCapture(Scaleform::Render::ContextImpl::RenderNotify *);
private:
    DrawableImageContext *getThis() { return this; }
public:
    DrawableImageContext(Scaleform::Render::ContextImpl::Context *, Scaleform::Render::ThreadCommandQueue *, const Scaleform::Render::Interfaces &);
    virtual ~DrawableImageContext();
    void SetQueue(Scaleform::Render::ThreadCommandQueue *);
    ThreadCommandQueue *GetQueue() const { return pRTCommandQueue; }
    ContextImpl::Context *GetControlContext() const { return pControlContext; }
    void GetRenderInterfacesRT(Scaleform::Render::Interfaces *);
    virtual void OnCapture();
    virtual void OnNextCapture(Scaleform::Render::ContextImpl::RenderNotify *);
    virtual void OnShutdown(bool);
    void AddTreeRootToKillList(Scaleform::Render::TreeRoot *);
    bool IsShutdownComplete() const { return !RContext || RContext->IsShutdownComplete(); }
protected:
    void processTreeRootKillList();
    Scaleform::Lock * getLock();
    Scaleform::Render::ContextImpl::Context * RContext;  // 0x30
    char RContextBacking[272];  // 0x38
    Scaleform::Render::ContextImpl::Context * pControlContext;  // 0x148
    Scaleform::Render::ThreadCommandQueue * pRTCommandQueue;  // 0x150
    Scaleform::Lock TreeRootKillListLock;  // 0x158
    Scaleform::ArrayLH<Scaleform::Render::TreeRoot *, 2, Scaleform::ArrayDefaultPolicy> TreeRootKillList;  // 0x180
    Scaleform::Ptr<Scaleform::Render::DICommandQueue> Queue;  // 0x198
private:
    Scaleform::Render::Interfaces IDefaults;  // 0x1a0
};

class DrawableImage : public Scaleform::Render::Image, public Scaleform::ListNode<Scaleform::Render::DrawableImage> {
public:
    enum DrawableImageStateFlags {
        DIState_Mapped = 1,
        DIState_MappedRead,
        DIState_CPUDirty = 8,
        DIState_GPUDirty = 16,
    };
    enum OperationType {
        Operator_LT,
        Operator_LE,
        Operator_GT,
        Operator_GE,
        Operator_EQ,
        Operator_NE,
    };
    enum ChannelBits {
        Channel_Red = 1,
        Channel_Green,
        Channel_Blue = 4,
        Channel_Alpha = 8,
        Channel_RGB = 7,
    };
    virtual RenderTarget *GetRenderTarget() const { return pRT; }
    DrawableImage(Scaleform::Render::ImageFormat, Scaleform::Render::Size<unsigned long>, bool, Scaleform::Render::Color, Scaleform::Render::DrawableImageContext *);
    DrawableImage(bool, Scaleform::Render::ImageBase *, Scaleform::Render::DrawableImageContext *);
    virtual void Release();
    virtual ~DrawableImage();
    bool IsTransparent() const { return Transparent; }
    DrawableImageContext *GetContext() const { return pContext; }
    static bool MapImageSource(Scaleform::Render::ImageData *, Scaleform::Render::ImageBase *);
    void ApplyFilter(Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Point<long> &, Scaleform::Render::Filter *);
    static void CalcFilterRect(Scaleform::Render::Rect<float> *, const Scaleform::Render::Rect<long> &, Scaleform::Render::Filter *);
    void ColorTransform(const Scaleform::Render::Rect<long> &, const Scaleform::Render::Cxform &);
    void Compare(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *);
    void CopyChannel(Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Point<long> &, Scaleform::Render::DrawableImage::ChannelBits, Scaleform::Render::DrawableImage::ChannelBits);
    void CopyPixels(Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Point<long> &, Scaleform::Render::DrawableImage *, const Scaleform::Render::Point<long> *, bool);
    void Draw(Scaleform::Render::Image *, const Scaleform::Render::Matrix2x4<float> &, const Scaleform::Render::Cxform &, Scaleform::Render::BlendMode, const Scaleform::Render::Rect<long> *, bool);
    void Draw(Scaleform::Render::TreeNode *, const Scaleform::Render::Matrix2x4<float> &, const Scaleform::Render::Cxform &, Scaleform::Render::BlendMode, const Scaleform::Render::Rect<long> *);
    void FillRect(const Scaleform::Render::Rect<long> &, Scaleform::Render::Color);
    void FloodFill(const Scaleform::Render::Point<long> &, Scaleform::Render::Color);
    Scaleform::Render::Rect<long> GetColorBoundsRect(unsigned long, unsigned long, bool);
    Scaleform::Render::Color GetPixel(long, long);
    Scaleform::Render::Color GetPixel32(long, long);
    bool GetPixels(Scaleform::Render::DIPixelProvider &, const Scaleform::Render::Rect<long> &);
    void Histogram(Scaleform::Render::Rect<long> *, unsigned int (*)[256]);
    bool HitTest(Scaleform::Render::ImageBase *, const Scaleform::Render::Point<long> &, const Scaleform::Render::Point<long> &, unsigned int, unsigned int);
    bool HitTest(const Scaleform::Render::Point<long> &, Scaleform::Render::Rect<long> &, unsigned int);
    void Merge(Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Point<long> &, unsigned int, unsigned int, unsigned int, unsigned int);
    void Noise(unsigned int, unsigned int, unsigned int, unsigned int, bool);
    void PaletteMap(Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Point<long> &, unsigned long **);
    void PerlinNoise(float, float, unsigned int, unsigned int, bool, bool, unsigned int, bool, float *, unsigned int);
    unsigned int PixelDissolve(Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Point<long> &, unsigned int, unsigned int, Scaleform::Render::Color);
    void Scroll(int, int);
    void SetPixel(long, long, Scaleform::Render::Color);
    void SetPixel32(long, long, Scaleform::Render::Color);
    bool SetPixels(const Scaleform::Render::Rect<long> &, Scaleform::Render::DIPixelProvider &);
    void Threshold(Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Point<long> &, Scaleform::Render::DrawableImage::OperationType, unsigned long, unsigned long, unsigned long, bool);
    virtual ImageBase::ImageType GetImageType() const { return Type_DrawableImage; }
    virtual ImageFormat GetFormat() const { return Format; }
    virtual unsigned GetUse() const { return 0; }
    virtual Size<UInt32> GetSize() const { return ISize; }
    virtual unsigned GetMipmapCount() const { return 1; }
    virtual Scaleform::Render::Texture * GetTexture(Scaleform::Render::TextureManager *);
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const;
    virtual Image *GetAsImage() { return this; }
    virtual void TextureLost(Scaleform::Render::Image::TextureLossReason);
protected:
    bool createTextureFromManager(Scaleform::Render::HAL *, Scaleform::Render::TextureManager *);
    bool mapTextureRT(bool);
    bool ensureGPURenderable();
    void unmapTextureRT();
    void updateRenderTargetRT();
    void updateStagingTargetRT();
    Scaleform::Render::ImageData & getMappedData();
    bool isMapped() const;
    bool isMappedWithEmptyQueue() const;
    void addToCPUModifiedList();
    void addToGPUModifiedListRT();
    bool isRenderableRT() const { return pRT != 0; }
    bool ensureRenderableRT();
    void initialize(Scaleform::Render::ImageFormat, const Scaleform::Render::Size<unsigned long> &, Scaleform::Render::DrawableImageContext *);
    void setViewProj3DHelper(Scaleform::Render::TreeNode *, Scaleform::Render::TreeRoot *);
private:
    Scaleform::Render::ImageFormat Format;  // 0x38
    Scaleform::Render::Size<unsigned long> ISize;  // 0x3c
    volatile unsigned int DrawableImageState;  // 0x44
    bool Transparent;  // 0x48
    Scaleform::Ptr<Scaleform::Render::DICommandQueue> pQueue;  // 0x50
    Scaleform::Render::ImageData MappedData;  // 0x58
    Scaleform::Ptr<Scaleform::Render::DrawableImage> pCPUModifiedNext;  // 0x98
    Scaleform::Ptr<Scaleform::Render::DrawableImage> pGPUModifiedNext;  // 0xa0
    Scaleform::Ptr<Scaleform::Render::ImageBase> pDelegateImage;  // 0xa8
    Scaleform::Ptr<Scaleform::Render::DrawableImageContext> pContext;  // 0xb0
    Scaleform::Ptr<Scaleform::Render::RenderTarget> pRT;  // 0xb8
    Scaleform::Ptr<Scaleform::Render::Fence> pFence;  // 0xc0
};

class DIPixelProvider {
public:
    virtual ~DIPixelProvider() {}
    virtual unsigned __int64 GetLength() const = 0;
    virtual unsigned long ReadNextPixel() = 0;
    virtual void WriteNextPixel(unsigned long) = 0;
};

}  // namespace Render

}  // namespace Scaleform
