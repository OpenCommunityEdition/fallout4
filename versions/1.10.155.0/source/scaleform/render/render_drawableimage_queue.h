#pragma once
#include <new>
#include <string.h>
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_threads.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_drawableimage.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_threadcommandqueue.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace Render { class Color; class DICommandQueue; class DICommandSet; class DIPixelProvider; class DrawableImage; class DrawableImageContext; class Filter; class HAL; class Image; class ImageBase; class ImageData; class Renderer2D; class Texture; class ThreadCommandQueue; class TreeRoot; struct DICommand; struct DICommandContext; struct DICommand_ApplyFilter; struct DICommand_Clear; struct DICommand_ColorTransform; struct DICommand_Compare; struct DICommand_CopyChannel; struct DICommand_CopyPixels; struct DICommand_CreateTexture; struct DICommand_Draw; struct DICommand_FillRect; struct DICommand_FloodFill; struct DICommand_GetColorBoundsRect; struct DICommand_GetPixel32; struct DICommand_GetPixels; struct DICommand_Histogram; struct DICommand_HitTest; struct DICommand_Merge; struct DICommand_Noise; struct DICommand_PaletteMap; struct DICommand_PerlinNoise; struct DICommand_PixelDissolve; struct DICommand_Scroll; struct DICommand_SetPixel32; struct DICommand_SetPixels; struct DICommand_Threshold; struct DIQueuePage; struct DISourceImages; template <class T> class Matrix2x4; template <class T> class Point; template <class T> class Rect; template <class T> class Size; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class RenderNotify; }}}

namespace Scaleform {

namespace Render {

enum DICommandType {
    DICommandType_Map,
    DICommandType_Unmap,
    DICommandType_CreateTexture,
    DICommandType_Clear,
    DICommandType_ApplyFilter,
    DICommandType_Draw,
    DICommandType_CopyChannel,
    DICommandType_CopyPixels,
    DICommandType_ColorTransform,
    DICommandType_Compare,
    DICommandType_FillRect,
    DICommandType_FloodFill,
    DICommandType_GetColorBoundsRect,
    DICommandType_GetPixel32,
    DICommandType_GetPixels,
    DICommandType_Histogram,
    DICommandType_HitTest,
    DICommandType_Merge,
    DICommandType_Noise,
    DICommandType_PaletteMap,
    DICommandType_PerlinNoise,
    DICommandType_PixelDissolve,
    DICommandType_SetPixel32,
    DICommandType_SetPixels,
    DICommandType_Scroll,
    DICommandType_Threshold,
    DICommandType_Count,
};

struct DICommandContext {
    DICommandContext() : pR2D(0), pHAL(0) { }
    DICommandContext(ThreadCommandQueue *pqueue) {
        Interfaces interfaces;
        if (pqueue) {
            pqueue->GetRenderInterfaces(&interfaces);
            pR2D = interfaces.pRenderer2D;
            pHAL = interfaces.pHAL;
        }
    }

    Scaleform::Render::Renderer2D * pR2D;  // 0x0
    Scaleform::Render::HAL * pHAL;  // 0x8
};

struct DISourceImages {
    DISourceImages() {
        pImages[0] = 0;
        pImages[1] = 0;
    }
    Scaleform::Render::Image *operator[](unsigned int auiValue) const { return pImages[auiValue]; }
    static const unsigned int MaximumSources;
    Scaleform::Render::Image * pImages[2];  // 0x0
};

struct DICommand {
    enum RenderCaps {
        RC_CPU = 1,
        RC_GPU,
        RC_GPUPreference = 4,
        RC_GPU_NoRT = 8,
        RC_CPU_Return = 16,
        RC_CPU_NoModify = 32,
    };
    virtual ~DICommand() {}
    virtual Scaleform::Render::DICommandType GetType() const = 0;
    virtual unsigned int GetCPUCaps() const = 0;
    virtual unsigned int GetRenderCaps() const;
    virtual unsigned int GetSize() const = 0;
    virtual unsigned GetSourceImages(DISourceImages *) const { return 0; }
    virtual void ExecuteHW(DICommandContext &) const { }
    virtual void ExecuteSW(DICommandContext &, ImageData &, ImageData **) const { }
    virtual void ExecuteDiscard() {}
    DICommand(DrawableImage *pimg) : pImage(pimg) { }
    void ExecuteRT(Scaleform::Render::DICommandContext &) const;
    bool ExecuteSWOnAddCommand(Scaleform::Render::DrawableImage *) const;
protected:
    bool executeSWHelper(Scaleform::Render::DICommandContext &, Scaleform::Render::DrawableImage *, Scaleform::Render::DISourceImages &, unsigned int) const;
    bool executeHWHelper(Scaleform::Render::DICommandContext &, Scaleform::Render::DrawableImage *) const;
    Scaleform::Ptr<Scaleform::Render::DrawableImage> pImage;  // 0x8
};

template <class T, class U>
struct DICommandImpl : public U {
    DICommandImpl(DrawableImage *pimg) : U(pimg) { }
    DICommandImpl();
    virtual unsigned GetSize() const { return sizeof(T); }
};

struct DIQueuePage : public Scaleform::ListNode<Scaleform::Render::DIQueuePage>, public Scaleform::NewOverrideBase<2> {
    DIQueuePage() : Offset(0), CaptureFrameId(0) {}
    DICommand *getFirst() { return Offset ? (DICommand *)Buffer : 0; }
    DICommand *getNext(DICommand *pcommand) {
        UByte *pnext = (UByte *)pcommand + pcommand->GetSize();
        if (pnext >= Buffer + Offset)
            return 0;
        return (DICommand *)pnext;
    }
    DICommand *destroyAndGetNext(DICommand *pcommand) {
        DICommand *pnext = getNext(pcommand);
        pcommand->~DICommand();
        return pnext;
    }
    void *AllocSize(unsigned size) {
        if (!HasFreeSize(size))
            return 0;
        void *pmem = Buffer + Offset;
        Offset += size;
        return pmem;
    }
    bool HasFreeSize(unsigned size) { return size <= BufferSize - Offset; }

    static const unsigned BufferSize = 496;
    unsigned char Buffer[BufferSize];  // 0x10
    unsigned int Offset;  // 0x200
    unsigned int CaptureFrameId;  // 0x204
};

enum DICommandSetType {
    DICommand_All,
    DICommand_Displaying,
};

class DICommandSet {
public:
    DICommandSet(DICommandQueue *pqueue) : pQueue(pqueue) { }
    ~DICommandSet() {}
    void ExecuteCommandsRT(Scaleform::Render::DICommandContext &);
    bool IsEmpty() const;
private:
    Scaleform::Render::DICommandQueue * pQueue;  // 0x0
    Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage> QueueList;  // 0x8
};

class DICommandQueue : public Scaleform::RefCountBase<Scaleform::Render::DICommandQueue, 2>, public Scaleform::ListNode<Scaleform::Render::DICommandQueue> {
public:
    enum DIQueueType {
        DIQueue_Active,
        DIQueue_Captured,
        DIQueue_Displaying,
        DIQueue_Free,
        DIQueue_Item_Count,
    };
    class ExecuteCommand : public Scaleform::Render::ThreadCommand {
    public:
        ExecuteCommand(DICommandQueue *pqueue) : pQueue(pqueue) { }
        virtual void Execute();
        void WaitDoneAndReset() {
            ExecuteDone.Wait(0xFFFFFFFF);
            ExecuteDone.ResetEvent();
        }
    private:
        Scaleform::Render::DICommandQueue * pQueue;  // 0x10
        Scaleform::Event ExecuteDone;  // 0x18
    };
    DICommandQueue(Scaleform::Render::DrawableImageContext *);
    virtual ~DICommandQueue();

        template <class C>
        bool AddCommand_NTS(const C &src) {
            void *pmem = allocCommandFromPage(sizeof(C), &QueueLock);
            if (!pmem)
                return false;
            new (pmem) C(src);
            return true;
        }
        template <class C>
        bool AddCommand(const C &src) { return AddCommand_NTS(src); }

    bool isQueueEmpty_NTS() const;
    void OnCapture();
    void OnNextCapture(Scaleform::Render::ContextImpl::RenderNotify *);
    void OnShutdown();
    void ExecuteNextCapture(Scaleform::Render::ContextImpl::RenderNotify *);
    void ExecuteCommandsAndWait();
    void DiscardCommands();
protected:
    void * allocCommandFromPage(unsigned int, Scaleform::Lock *);
    Scaleform::Render::DIQueuePage * allocPage();
    void freePage(Scaleform::Render::DIQueuePage *);
    void popCommandSet(Scaleform::Render::DICommandSet *, Scaleform::Render::DICommandSetType);
    Scaleform::Render::DICommandQueue * getThis() { return this; }
    void updateCPUModifiedImagesRT();
    void updateGPUModifiedImagesRT();
    void lockCommandSetAndWait(Scaleform::Render::DICommandSet **);
    void unlockCommandSet();
    void notifyCommandSetFinished(Scaleform::Render::DICommandSet **);
    Scaleform::Mutex CommandSetMutex;  // 0x20
    Scaleform::WaitCondition CommandSetWC;  // 0x48
    Scaleform::Render::DICommandSet * pRTCommands;  // 0x50
    Scaleform::Ptr<Scaleform::Render::DrawableImage> pCPUModifiedImageList;  // 0x58
    Scaleform::Ptr<Scaleform::Render::DrawableImage> pGPUModifiedImageList;  // 0x60
    Scaleform::Render::ThreadCommandQueue * pRTCommandQueue;  // 0x68
    Scaleform::Lock QueueLock;  // 0x70
    Scaleform::Ptr<Scaleform::Render::DICommandQueue::ExecuteCommand> ExecuteCmd;  // 0x98
    Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage> Queues[4];  // 0xa0
    unsigned int CaptureFrameId;  // 0xe0
    unsigned int FreePageCount;  // 0xe4
    unsigned int AllocPageCount;  // 0xe8
};

struct DICommand_CreateTexture : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_CreateTexture, Scaleform::Render::DICommand> {
    DICommand_CreateTexture(DrawableImage *pimg) : DICommandImpl<DICommand_CreateTexture, DICommand>(pimg) { }
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_CreateTexture; }
    virtual unsigned GetCPUCaps() const { return 0; }
    virtual void ExecuteHW(Scaleform::Render::DICommandContext &) const;
};

struct DICommand_Clear : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Clear, Scaleform::Render::DICommand> {
    DICommand_Clear(DrawableImage *pimg, Color fillColor) :
        DICommandImpl<DICommand_Clear, DICommand>(pimg), FillColor(fillColor) { }
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_Clear; }
    virtual unsigned GetCPUCaps() const { return RC_CPU; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    virtual void ExecuteHW(Scaleform::Render::DICommandContext &) const;
    Scaleform::Render::Color FillColor;  // 0x10
};

struct DICommand_SourceRect : public Scaleform::Render::DICommand {
    DICommand_SourceRect(DrawableImage *pimg, DrawableImage *psource, const Rect<SInt32> &sourceRect, const Point<SInt32> &destPoint) :
        DICommand(pimg), pSource(psource), SourceRect(sourceRect), DestPoint(destPoint) { }
    virtual unsigned GetSourceImages(DISourceImages *psources) const {
        psources->pImages[0] = pSource;
        return 1;
    }
    bool CalculateDestClippedRect(const Scaleform::Render::Size<unsigned long> &, const Scaleform::Render::Size<unsigned long> &, const Scaleform::Render::Rect<long> &, Scaleform::Render::Rect<long> &, Scaleform::Render::Point<long> &) const;
    bool CalculateDestClippedRect(const ImageData &dest, const ImageData &src, const Rect<SInt32> &srcRect, Rect<SInt32> &destRect,
                                  Point<SInt32> &delta) const {
        return CalculateDestClippedRect(dest.GetSize(), src.GetSize(), srcRect, destRect, delta);
    }
    Scaleform::Ptr<Scaleform::Render::DrawableImage> pSource;  // 0x10
    Scaleform::Render::Rect<long> SourceRect;  // 0x18
    Scaleform::Render::Point<long> DestPoint;  // 0x28
};

template <class T>
struct DICommand_SourceRectImpl : public Scaleform::Render::DICommand_SourceRect {
    virtual void ExecuteHWGetImages(DrawableImage **images, Size<float> *offsets) const {
        unsigned count = 0;
        if (GetRequireSourceRead()) {
            images[count] = pImage;
            offsets[count] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
            count++;
        }
        images[count] = pSource;
        offsets[count] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
    }
    virtual void ExecuteHWCopyAction(DICommandContext &, Texture **, const Matrix2x4<float> *) const { }
    virtual bool GetRequireSourceRead() const { return false; }
    DICommand_SourceRectImpl(DrawableImage *pimg, DrawableImage *psource, const Rect<SInt32> &sourceRect, const Point<SInt32> &destPoint) :
        DICommand_SourceRect(pimg, psource, sourceRect, destPoint) { }
    virtual unsigned GetSize() const { return sizeof(T); }
    virtual void ExecuteHW(Scaleform::Render::DICommandContext &) const;
    static const unsigned int MaximumDrawableSources;
};

struct DICommand_ApplyFilter : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter> {
    DICommand_ApplyFilter(DrawableImage *pimg, DrawableImage *psource, const Rect<SInt32> &sourceRect, const Point<SInt32> &destPoint,
                          Filter *pfilter) :
        DICommand_SourceRectImpl<DICommand_ApplyFilter>(pimg, psource, sourceRect, destPoint), pFilter(pfilter) { }
    virtual DICommandType GetType() const { return DICommandType_ApplyFilter; }
    virtual unsigned GetCPUCaps() const { return 0; }
    virtual void ExecuteHWGetImages(Scaleform::Render::DrawableImage **, Scaleform::Render::Size<float> *) const;
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const { return false; }
    Scaleform::Ptr<Scaleform::Render::Filter> pFilter;  // 0x30
};

struct DICommand_Draw : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Draw, Scaleform::Render::DICommand> {
    DICommand_Draw(DrawableImage *pimg, TreeRoot *proot, const Rect<SInt32> *pclipRect) :
        DICommandImpl<DICommand_Draw, DICommand>(pimg), pRoot(proot), HasClipRect(pclipRect != 0) {
        if (pclipRect)
            ClipRect = *pclipRect;
    }
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_Draw; }
    virtual unsigned GetCPUCaps() const { return 0; }
    virtual void ExecuteHW(Scaleform::Render::DICommandContext &) const;
    virtual void ExecuteDiscard();
    Scaleform::Render::TreeRoot * pRoot;  // 0x10
    Scaleform::Render::Rect<long> ClipRect;  // 0x18
    bool HasClipRect;  // 0x28
};

struct DICommand_CopyChannel : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel> {
    DICommand_CopyChannel(DrawableImage *pimg, DrawableImage *psource, const Rect<SInt32> &sourceRect, const Point<SInt32> &destPoint,
                          DrawableImage::ChannelBits sourceChannel, DrawableImage::ChannelBits destChannel) :
        DICommand_SourceRectImpl<DICommand_CopyChannel>(pimg, psource, sourceRect, destPoint),
        SourceChannel(sourceChannel), DestChannel(destChannel) { }
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_CopyChannel; }
    virtual unsigned GetCPUCaps() const { return RC_CPU; }
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const { return true; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Render::DrawableImage::ChannelBits SourceChannel;  // 0x30
    Scaleform::Render::DrawableImage::ChannelBits DestChannel;  // 0x34
};

struct DICommand_CopyPixels : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels> {
    virtual void Execute(Scaleform::Render::DICommandContext &arDICommandContext) const {}
    DICommand_CopyPixels(DrawableImage *pimg, DrawableImage *psource, const Rect<SInt32> &sourceRect, const Point<SInt32> &destPoint,
                         DrawableImage *palphaSource, const Point<SInt32> *palphaPoint, bool mergeAlpha) :
        DICommand_SourceRectImpl<DICommand_CopyPixels>(pimg, psource, sourceRect, destPoint),
        pAlphaSource(palphaSource), AlphaPoint(palphaPoint ? *palphaPoint : Point<SInt32>(0)), MergeAlpha(mergeAlpha) { }
    virtual DICommandType GetType() const { return DICommandType_CopyPixels; }
    virtual unsigned GetCPUCaps() const { return RC_CPU; }
    virtual void ExecuteHWGetImages(Scaleform::Render::DrawableImage **, Scaleform::Render::Size<float> *) const;
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const { return true; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    virtual unsigned GetSourceImages(DISourceImages *psources) const {
        psources->pImages[0] = pSource;
        if (pAlphaSource) {
            psources->pImages[1] = pAlphaSource;
            return 2;
        }
        return 1;
    }
    Scaleform::Ptr<Scaleform::Render::DrawableImage> pAlphaSource;  // 0x30
    Scaleform::Render::Point<long> AlphaPoint;  // 0x38
    bool MergeAlpha;  // 0x40
};

struct DICommand_ColorTransform : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform> {
    DICommand_ColorTransform(DrawableImage *pimg, const Rect<SInt32> &rect, const Cxform &cx) :
        DICommand_SourceRectImpl<DICommand_ColorTransform>(pimg, pimg, rect, rect.TopLeft()), Cx(cx) { }
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_ColorTransform; }
    virtual unsigned GetCPUCaps() const { return RC_CPU; }
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const { return true; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Render::Cxform Cx;  // 0x30
};

struct DICommand_Compare : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare> {
    DICommand_Compare(DrawableImage *pimg, DrawableImage *pcompare0, DrawableImage *pcompare1) :
        DICommand_SourceRectImpl<DICommand_Compare>(pimg, pcompare0, Rect<SInt32>(pimg->GetSize()), Point<SInt32>(0)),
        pImageCompare1(pcompare1) { }
    virtual unsigned int GetSourceImages(Scaleform::Render::DISourceImages *apDISourceImages) const {
        apDISourceImages->pImages[0] = pSource;
        apDISourceImages->pImages[1] = pImageCompare1;
        return 2;
    }
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_Compare; }
    virtual unsigned GetCPUCaps() const { return RC_CPU; }
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const { return pSource == pImage || pImageCompare1 == pImage; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Ptr<Scaleform::Render::DrawableImage> pImageCompare1;  // 0x30
};

struct DICommand_FillRect : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FillRect, Scaleform::Render::DICommand> {
    DICommand_FillRect(DrawableImage *pimg, const Rect<SInt32> &rect, Color fillColor) :
        DICommandImpl<DICommand_FillRect, DICommand>(pimg), ApplyRect(rect), FillColor(fillColor) { }
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_FillRect; }
    virtual unsigned GetCPUCaps() const { return RC_CPU; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    virtual void ExecuteHW(Scaleform::Render::DICommandContext &) const;
    Scaleform::Render::Rect<long> ApplyRect;  // 0x10
    Scaleform::Render::Color FillColor;  // 0x20
};

struct DICommand_FloodFill : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FloodFill, Scaleform::Render::DICommand> {
    DICommand_FloodFill(DrawableImage *pimg, const Point<SInt32> &pt, Color fillColor) :
        DICommandImpl<DICommand_FloodFill, DICommand>(pimg), Pt(pt), FillColor(fillColor) { }
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_FloodFill; }
    virtual unsigned GetCPUCaps() const { return RC_CPU; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Render::Point<long> Pt;  // 0x10
    Scaleform::Render::Color FillColor;  // 0x18
};

struct DICommand_GetColorBoundsRect : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetColorBoundsRect, Scaleform::Render::DICommand> {
    DICommand_GetColorBoundsRect(DrawableImage *pimg, UInt32 mask, UInt32 color, bool findColor, Rect<SInt32> *presult) :
        DICommandImpl<DICommand_GetColorBoundsRect, DICommand>(pimg),
        Mask(mask), SearchColor(color), FindColor(findColor), Result(presult) {
        if (!pimg->IsTransparent())
            Mask &= 0x00FFFFFF;
    }
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_GetColorBoundsRect; }
    virtual unsigned GetCPUCaps() const { return RC_CPU | RC_CPU_Return | RC_CPU_NoModify; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    unsigned long Mask;  // 0x10
    unsigned long SearchColor;  // 0x14
    bool FindColor;  // 0x18
    Scaleform::Render::Rect<long> * Result;  // 0x20
};

struct DICommand_GetPixel32 : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixel32, Scaleform::Render::DICommand> {
    DICommand_GetPixel32(DrawableImage *pimg, SInt32 x, SInt32 y, Color *presult) :
        DICommandImpl<DICommand_GetPixel32, DICommand>(pimg), X(x), Y(y), Result(presult) { }
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_GetPixel32; }
    virtual unsigned GetCPUCaps() const { return RC_CPU | RC_CPU_Return | RC_CPU_NoModify; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    unsigned long X;  // 0x10
    unsigned long Y;  // 0x14
    Scaleform::Render::Color * Result;  // 0x18
};

struct DICommand_GetPixels : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixels, Scaleform::Render::DICommand> {
    DICommand_GetPixels(DrawableImage *pimg, Rect<SInt32> sourceRect, DIPixelProvider &provider, bool *presult) :
        DICommandImpl<DICommand_GetPixels, DICommand>(pimg), SourceRect(sourceRect), Provider(provider), Result(presult) { }
    Scaleform::Render::DICommand_GetPixels & operator=(const Scaleform::Render::DICommand_GetPixels &);
    virtual DICommandType GetType() const { return DICommandType_GetPixels; }
    virtual unsigned GetCPUCaps() const { return RC_CPU | RC_CPU_Return | RC_CPU_NoModify; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Render::Rect<long> SourceRect;  // 0x10
    Scaleform::Render::DIPixelProvider & Provider;  // 0x20
    bool * Result;  // 0x28
};

struct DICommand_Histogram : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Histogram, Scaleform::Render::DICommand> {
    DICommand_Histogram(DrawableImage *pimg, Rect<SInt32> sourceRect, unsigned *presult) :
        DICommandImpl<DICommand_Histogram, DICommand>(pimg), SourceRect(sourceRect), Result(presult) { }
    virtual DICommandType GetType() const { return DICommandType_Histogram; }
    virtual unsigned GetCPUCaps() const { return RC_CPU | RC_CPU_Return | RC_CPU_NoModify; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Render::Rect<long> SourceRect;  // 0x10
    unsigned int * Result;  // 0x20
};

struct DICommand_HitTest : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_HitTest, Scaleform::Render::DICommand> {
    DICommand_HitTest(DrawableImage *pimg, ImageBase *psecondImage, const Point<SInt32> &firstPoint, const Point<SInt32> &secondPoint,
                      unsigned firstThreshold, unsigned secondThreshold, bool *presult) :
        DICommandImpl<DICommand_HitTest, DICommand>(pimg), SecondImage((Image *)psecondImage), FirstPoint(firstPoint),
        SecondPoint(secondPoint), FirstThreshold(firstThreshold), SecondThreshold(secondThreshold), Result(presult) { }
    DICommand_HitTest(DrawableImage *pimg, const Point<SInt32> &firstPoint, Rect<SInt32> &secondArea, unsigned firstThreshold, bool *presult) :
        DICommandImpl<DICommand_HitTest, DICommand>(pimg), SecondImage(0), SecondArea(secondArea), FirstPoint(firstPoint),
        FirstThreshold(firstThreshold), SecondThreshold(0), Result(presult) { }
    virtual unsigned GetSourceImages(DISourceImages *psources) const {
        if (SecondImage) {
            psources->pImages[0] = SecondImage;
            return 1;
        }
        return 0;
    }
    virtual DICommandType GetType() const { return DICommandType_HitTest; }
    virtual unsigned GetCPUCaps() const { return RC_CPU | RC_CPU_Return | RC_CPU_NoModify; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Ptr<Scaleform::Render::Image> SecondImage;  // 0x10
    Scaleform::Render::Rect<long> SecondArea;  // 0x18
    Scaleform::Render::Point<long> FirstPoint;  // 0x28
    Scaleform::Render::Point<long> SecondPoint;  // 0x30
    unsigned int FirstThreshold;  // 0x38
    unsigned int SecondThreshold;  // 0x3c
    bool * Result;  // 0x40
};

struct DICommand_Merge : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge> {
    DICommand_Merge(DrawableImage *pimg, DrawableImage *psource, const Rect<SInt32> &sourceRect, const Point<SInt32> &destPoint,
                    unsigned redMultiplier, unsigned greenMultiplier, unsigned blueMultiplier, unsigned alphaMultiplier) :
        DICommand_SourceRectImpl<DICommand_Merge>(pimg, psource, sourceRect, destPoint), RedMultiplier(redMultiplier),
        GreenMultiplier(greenMultiplier), BlueMultiplier(blueMultiplier), AlphaMultiplier(alphaMultiplier) { }
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_Merge; }
    virtual unsigned GetCPUCaps() const { return RC_CPU; }
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const { return true; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    unsigned int RedMultiplier;  // 0x30
    unsigned int GreenMultiplier;  // 0x34
    unsigned int BlueMultiplier;  // 0x38
    unsigned int AlphaMultiplier;  // 0x3c
};

struct DICommand_Noise : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Noise, Scaleform::Render::DICommand> {
    DICommand_Noise(DrawableImage *pimg, unsigned randomSeed, unsigned low, unsigned high, unsigned channelMask, bool grayScale) :
        DICommandImpl<DICommand_Noise, DICommand>(pimg),
        RandomSeed(randomSeed), Low(low), High(high), ChannelMask(channelMask), GrayScale(grayScale) { }
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_Noise; }
    virtual unsigned GetCPUCaps() const { return RC_CPU; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    unsigned int RandomSeed;  // 0x10
    unsigned int Low;  // 0x14
    unsigned int High;  // 0x18
    unsigned int ChannelMask;  // 0x1c
    bool GrayScale;  // 0x20
};

struct DICommand_PaletteMap : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap> {
    DICommand_PaletteMap(const DICommand_PaletteMap &other) :
        DICommand_SourceRectImpl<DICommand_PaletteMap>(other), ChannelMask(other.ChannelMask) {
        Channels = (UInt32 *)Memory::Alloc(PaletteSize * sizeof(UInt32));
        memcpy(Channels, other.Channels, PaletteSize * sizeof(UInt32));
    }
    DICommand_PaletteMap(DrawableImage *pimg, DrawableImage *psource, const Rect<SInt32> &sourceRect, const Point<SInt32> &destPoint,
                         UInt32 **channels) :
        DICommand_SourceRectImpl<DICommand_PaletteMap>(pimg, psource, sourceRect, destPoint), ChannelMask(0) {
        Channels = (UInt32 *)Memory::Alloc(PaletteSize * sizeof(UInt32));
        memset(Channels, 0, PaletteSize * sizeof(UInt32));
        if (channels[0]) {
            ChannelMask |= DrawableImage::Channel_Red;
            memcpy(Channels, channels[0], ChannelSize * sizeof(UInt32));
        }
        if (channels[1]) {
            ChannelMask |= DrawableImage::Channel_Green;
            memcpy(Channels + ChannelSize, channels[1], ChannelSize * sizeof(UInt32));
        }
        if (channels[2]) {
            ChannelMask |= DrawableImage::Channel_Blue;
            memcpy(Channels + ChannelSize * 2, channels[2], ChannelSize * sizeof(UInt32));
        }
        if (channels[3]) {
            ChannelMask |= DrawableImage::Channel_Alpha;
            memcpy(Channels + ChannelSize * 3, channels[3], ChannelSize * sizeof(UInt32));
        }
    }
    virtual ~DICommand_PaletteMap() {
        if (Channels)
            Memory::Free(Channels);
        Channels = 0;
    }
    virtual DICommandType GetType() const { return DICommandType_PaletteMap; }
    virtual unsigned GetCPUCaps() const { return RC_CPU; }
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const { return pImage == pSource; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    static const unsigned ChannelSize = 256;
    static const unsigned PaletteSize = ChannelSize * 4;
    unsigned long * Channels;  // 0x30
    unsigned int ChannelMask;  // 0x38
};

struct DICommand_PerlinNoise : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PerlinNoise, Scaleform::Render::DICommand> {
    DICommand_PerlinNoise(const DICommand_PerlinNoise &other) :
        DICommandImpl<DICommand_PerlinNoise, DICommand>(other), FrequencyX(other.FrequencyX), FrequencyY(other.FrequencyY),
        NumOctaves(other.NumOctaves), RandomSeed(other.RandomSeed), Stitch(other.Stitch), FractalNoise(other.FractalNoise),
        ChannelMask(other.ChannelMask), GrayScale(other.GrayScale), OffsetCount(other.OffsetCount) {
        if (other.OffsetCount)
            memcpy(Offsets, other.Offsets, Alg::PMin(sizeof(Offsets), other.OffsetCount * sizeof(float)));
    }
    DICommand_PerlinNoise(DrawableImage *pimg, float frequencyX, float frequencyY, unsigned numOctaves, unsigned randomSeed, bool stitch,
                          bool fractalNoise, unsigned channelMask, bool grayScale, float *poffsets, unsigned offsetCount) :
        DICommandImpl<DICommand_PerlinNoise, DICommand>(pimg), FrequencyX(frequencyX), FrequencyY(frequencyY),
        NumOctaves(numOctaves), RandomSeed(randomSeed), Stitch(stitch), FractalNoise(fractalNoise),
        ChannelMask(channelMask), GrayScale(grayScale), OffsetCount(Alg::PMin(offsetCount, (unsigned)MaximumOffsetOctaves)) {
        if (offsetCount)
            memcpy(Offsets, poffsets, offsetCount * sizeof(float));
    }
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_PerlinNoise; }
    virtual unsigned GetCPUCaps() const { return RC_CPU; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    static const unsigned MaximumOffsetOctaves = 16;
    float FrequencyX;  // 0x10
    float FrequencyY;  // 0x14
    unsigned int NumOctaves;  // 0x18
    unsigned int RandomSeed;  // 0x1c
    bool Stitch;  // 0x20
    bool FractalNoise;  // 0x21
    unsigned int ChannelMask;  // 0x24
    bool GrayScale;  // 0x28
    float Offsets[MaximumOffsetOctaves * 2];
    unsigned int OffsetCount;  // 0xac
};

struct DICommand_PixelDissolve : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PixelDissolve, Scaleform::Render::DICommand> {
    DICommand_PixelDissolve(DrawableImage *pimg, DrawableImage *psource, const Rect<SInt32> &sourceRect, const Point<SInt32> &destPoint,
                            unsigned randomSeed, unsigned numPixels, Color fill, unsigned *presult) :
        DICommandImpl<DICommand_PixelDissolve, DICommand>(pimg), pSource(psource), SourceRect(sourceRect), DestPoint(destPoint),
        RandomSeed(randomSeed), NumPixels(numPixels), Fill(fill), Result(presult) { }
    virtual unsigned int GetSourceImages(Scaleform::Render::DISourceImages *apDISourceImages) const {
        apDISourceImages->pImages[0] = pSource;
        return 1;
    }
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_PixelDissolve; }
    virtual unsigned GetCPUCaps() const { return RC_CPU | RC_CPU_Return; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Ptr<Scaleform::Render::DrawableImage> pSource;  // 0x10
    Scaleform::Render::Rect<long> SourceRect;  // 0x18
    Scaleform::Render::Point<long> DestPoint;  // 0x28
    unsigned int RandomSeed;  // 0x30
    unsigned int NumPixels;  // 0x34
    Scaleform::Render::Color Fill;  // 0x38
    unsigned int * Result;  // 0x40
};

struct DICommand_SetPixel32 : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixel32, Scaleform::Render::DICommand> {
    DICommand_SetPixel32(DrawableImage *pimg, UInt32 x, UInt32 y, Color fill, bool overwriteAlpha) :
        DICommandImpl<DICommand_SetPixel32, DICommand>(pimg), X(x), Y(y), Fill(fill), OverwriteAlpha(overwriteAlpha) { }
    virtual DICommandType GetType() const { return DICommandType_SetPixel32; }
    virtual unsigned GetCPUCaps() const { return RC_CPU; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    unsigned long X;  // 0x10
    unsigned long Y;  // 0x14
    Scaleform::Render::Color Fill;  // 0x18
    bool OverwriteAlpha;  // 0x1c
    bool Result;  // 0x1d
};

struct DICommand_SetPixels : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixels, Scaleform::Render::DICommand> {
    DICommand_SetPixels(DrawableImage *pimg, Rect<SInt32> destRect, DIPixelProvider &provider, bool *presult) :
        DICommandImpl<DICommand_SetPixels, DICommand>(pimg), DestRect(destRect), Provider(provider), Result(presult) { }
    Scaleform::Render::DICommand_SetPixels & operator=(const Scaleform::Render::DICommand_SetPixels &);
    virtual DICommandType GetType() const { return DICommandType_SetPixels; }
    virtual unsigned GetCPUCaps() const { return RC_CPU | RC_CPU_Return; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Render::Rect<long> DestRect;  // 0x10
    Scaleform::Render::DIPixelProvider & Provider;  // 0x20
    bool * Result;  // 0x28
};

struct DICommand_Scroll : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll> {
    DICommand_Scroll(DrawableImage *pimg, int x, int y) :
        DICommand_SourceRectImpl<DICommand_Scroll>(pimg, pimg, Rect<SInt32>(pimg->GetSize().Width, pimg->GetSize().Height), Point<SInt32>(x, y)),
        X(x), Y(y) { }
    virtual DICommandType GetType() const { return DICommandType_Scroll; }
    virtual unsigned GetCPUCaps() const { return RC_CPU; }
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const { return true; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    int X;  // 0x30
    int Y;  // 0x34
};

struct DICommand_Threshold : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold> {
    DICommand_Threshold(DrawableImage *pimg, DrawableImage *psource, const Rect<SInt32> &sourceRect, const Point<SInt32> &destPoint,
                        DrawableImage::OperationType operation, unsigned threshold, unsigned thresholdColor, unsigned mask,
                        bool copySource) :
        DICommand_SourceRectImpl<DICommand_Threshold>(pimg, psource, sourceRect, destPoint), Operation(operation),
        Threshold(threshold), ThresholdColor(thresholdColor), Mask(mask), CopySource(copySource) { }
    virtual DICommandType GetType() const { return DICommandType_Threshold; }
    virtual unsigned GetCPUCaps() const { return RC_CPU; }
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const { return CopySource; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Render::DrawableImage::OperationType Operation;  // 0x30
    unsigned int Threshold;  // 0x34
    unsigned int ThresholdColor;  // 0x38
    unsigned int Mask;  // 0x3c
    bool CopySource;  // 0x40
};

}  // namespace Render

}  // namespace Scaleform
