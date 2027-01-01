#pragma once
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_threads.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_drawableimage.h"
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
    DICommandContext(Scaleform::Render::ThreadCommandQueue *);
    DICommandContext() : pR2D(0), pHAL(0) {}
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
    virtual unsigned int GetSourceImages(Scaleform::Render::DISourceImages *) const;
    virtual void ExecuteHW(Scaleform::Render::DICommandContext &) const;
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    virtual void ExecuteDiscard() {}
    DICommand(Scaleform::Render::DrawableImage *);
    void ExecuteRT(Scaleform::Render::DICommandContext &) const;
    bool ExecuteSWOnAddCommand(Scaleform::Render::DrawableImage *) const;
protected:
    bool executeSWHelper(Scaleform::Render::DICommandContext &, Scaleform::Render::DrawableImage *, Scaleform::Render::DISourceImages &, unsigned int) const;
    bool executeHWHelper(Scaleform::Render::DICommandContext &, Scaleform::Render::DrawableImage *) const;
    Scaleform::Ptr<Scaleform::Render::DrawableImage> pImage;  // 0x8
};

template <class T, class U>
struct DICommandImpl : public Scaleform::Render::DICommand {
    DICommandImpl(Scaleform::Render::DrawableImage *);
    DICommandImpl();
    virtual unsigned int GetSize() const;
};

struct DIQueuePage : public Scaleform::ListNode<Scaleform::Render::DIQueuePage>, public Scaleform::NewOverrideBase<2> {
    DIQueuePage() : Offset(0), CaptureFrameId(0) {}
    Scaleform::Render::DICommand * getFirst();
    Scaleform::Render::DICommand * getNext(Scaleform::Render::DICommand *);
    Scaleform::Render::DICommand * destroyAndGetNext(Scaleform::Render::DICommand *);
    void * AllocSize(unsigned int);
    bool HasFreeSize(unsigned int auiValue) { return auiValue <= 496 - Offset; }
    unsigned char Buffer[496];  // 0x10
    unsigned int Offset;  // 0x200
    unsigned int CaptureFrameId;  // 0x204
};

enum DICommandSetType {
    DICommand_All,
    DICommand_Displaying,
};

class DICommandSet {
public:
    DICommandSet(Scaleform::Render::DICommandQueue *);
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
        ExecuteCommand(Scaleform::Render::DICommandQueue *);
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
    DICommand_CreateTexture(Scaleform::Render::DrawableImage *);
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_CreateTexture; }
    virtual unsigned int GetCPUCaps() const;
    virtual void ExecuteHW(Scaleform::Render::DICommandContext &) const;
};

struct DICommand_Clear : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Clear, Scaleform::Render::DICommand> {
    DICommand_Clear(Scaleform::Render::DrawableImage *, Scaleform::Render::Color);
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_Clear; }
    virtual unsigned int GetCPUCaps() const { return 1; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    virtual void ExecuteHW(Scaleform::Render::DICommandContext &) const;
    Scaleform::Render::Color FillColor;  // 0x10
};

struct DICommand_SourceRect : public Scaleform::Render::DICommand {
    DICommand_SourceRect(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Point<long> &);
    virtual unsigned int GetSourceImages(Scaleform::Render::DISourceImages *) const;
    bool CalculateDestClippedRect(const Scaleform::Render::Size<unsigned long> &, const Scaleform::Render::Size<unsigned long> &, const Scaleform::Render::Rect<long> &, Scaleform::Render::Rect<long> &, Scaleform::Render::Point<long> &) const;
    bool CalculateDestClippedRect(const Scaleform::Render::ImageData &, const Scaleform::Render::ImageData &, const Scaleform::Render::Rect<long> &, Scaleform::Render::Rect<long> &, Scaleform::Render::Point<long> &) const;
    Scaleform::Ptr<Scaleform::Render::DrawableImage> pSource;  // 0x10
    Scaleform::Render::Rect<long> SourceRect;  // 0x18
    Scaleform::Render::Point<long> DestPoint;  // 0x28
};

template <class T>
struct DICommand_SourceRectImpl : public Scaleform::Render::DICommand_SourceRect {
    virtual void ExecuteHWGetImages(Scaleform::Render::DrawableImage **, Scaleform::Render::Size<float> *) const;
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const;
    DICommand_SourceRectImpl(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Point<long> &);
    virtual unsigned int GetSize() const;
    virtual void ExecuteHW(Scaleform::Render::DICommandContext &) const;
    static const unsigned int MaximumDrawableSources;
};

struct DICommand_ApplyFilter : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter> {
    DICommand_ApplyFilter(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Point<long> &, Scaleform::Render::Filter *);
    virtual Scaleform::Render::DICommandType GetType() const;
    virtual unsigned int GetCPUCaps() const;
    virtual void ExecuteHWGetImages(Scaleform::Render::DrawableImage **, Scaleform::Render::Size<float> *) const;
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const;
    Scaleform::Ptr<Scaleform::Render::Filter> pFilter;  // 0x30
};

struct DICommand_Draw : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Draw, Scaleform::Render::DICommand> {
    DICommand_Draw(Scaleform::Render::DrawableImage *, Scaleform::Render::TreeRoot *, const Scaleform::Render::Rect<long> *);
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_Draw; }
    virtual unsigned int GetCPUCaps() const;
    virtual void ExecuteHW(Scaleform::Render::DICommandContext &) const;
    virtual void ExecuteDiscard();
    Scaleform::Render::TreeRoot * pRoot;  // 0x10
    Scaleform::Render::Rect<long> ClipRect;  // 0x18
    bool HasClipRect;  // 0x28
};

struct DICommand_CopyChannel : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel> {
    DICommand_CopyChannel(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Point<long> &, Scaleform::Render::DrawableImage::ChannelBits, Scaleform::Render::DrawableImage::ChannelBits);
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_CopyChannel; }
    virtual unsigned int GetCPUCaps() const { return 1; }
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const { return true; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Render::DrawableImage::ChannelBits SourceChannel;  // 0x30
    Scaleform::Render::DrawableImage::ChannelBits DestChannel;  // 0x34
};

struct DICommand_CopyPixels : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels> {
    virtual void Execute(Scaleform::Render::DICommandContext &arDICommandContext) const {}
    DICommand_CopyPixels(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Point<long> &, Scaleform::Render::DrawableImage *, const Scaleform::Render::Point<long> *, bool);
    virtual Scaleform::Render::DICommandType GetType() const;
    virtual unsigned int GetCPUCaps() const { return 1; }
    virtual void ExecuteHWGetImages(Scaleform::Render::DrawableImage **, Scaleform::Render::Size<float> *) const;
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const;
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    virtual unsigned int GetSourceImages(Scaleform::Render::DISourceImages *) const;
    Scaleform::Ptr<Scaleform::Render::DrawableImage> pAlphaSource;  // 0x30
    Scaleform::Render::Point<long> AlphaPoint;  // 0x38
    bool MergeAlpha;  // 0x40
};

struct DICommand_ColorTransform : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform> {
    DICommand_ColorTransform(Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Cxform &);
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_ColorTransform; }
    virtual unsigned int GetCPUCaps() const;
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const;
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Render::Cxform Cx;  // 0x30
};

struct DICommand_Compare : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare> {
    DICommand_Compare(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *);
    virtual unsigned int GetSourceImages(Scaleform::Render::DISourceImages *apDISourceImages) const {
        apDISourceImages->pImages[0] = pSource;
        apDISourceImages->pImages[1] = pImageCompare1;
        return 2;
    }
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_Compare; }
    virtual unsigned int GetCPUCaps() const;
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const { return pSource == pImage || pImageCompare1 == pImage; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Ptr<Scaleform::Render::DrawableImage> pImageCompare1;  // 0x30
};

struct DICommand_FillRect : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FillRect, Scaleform::Render::DICommand> {
    DICommand_FillRect(Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, Scaleform::Render::Color);
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_FillRect; }
    virtual unsigned int GetCPUCaps() const { return 1; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    virtual void ExecuteHW(Scaleform::Render::DICommandContext &) const;
    Scaleform::Render::Rect<long> ApplyRect;  // 0x10
    Scaleform::Render::Color FillColor;  // 0x20
};

struct DICommand_FloodFill : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FloodFill, Scaleform::Render::DICommand> {
    DICommand_FloodFill(Scaleform::Render::DrawableImage *, const Scaleform::Render::Point<long> &, Scaleform::Render::Color);
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_FloodFill; }
    virtual unsigned int GetCPUCaps() const;
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Render::Point<long> Pt;  // 0x10
    Scaleform::Render::Color FillColor;  // 0x18
};

struct DICommand_GetColorBoundsRect : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetColorBoundsRect, Scaleform::Render::DICommand> {
    DICommand_GetColorBoundsRect(Scaleform::Render::DrawableImage *, unsigned long, unsigned long, bool, Scaleform::Render::Rect<long> *);
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_GetColorBoundsRect; }
    virtual unsigned int GetCPUCaps() const;
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    unsigned long Mask;  // 0x10
    unsigned long SearchColor;  // 0x14
    bool FindColor;  // 0x18
    Scaleform::Render::Rect<long> * Result;  // 0x20
};

struct DICommand_GetPixel32 : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixel32, Scaleform::Render::DICommand> {
    DICommand_GetPixel32(Scaleform::Render::DrawableImage *, long, long, Scaleform::Render::Color *);
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_GetPixel32; }
    virtual unsigned int GetCPUCaps() const { return 49; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    unsigned long X;  // 0x10
    unsigned long Y;  // 0x14
    Scaleform::Render::Color * Result;  // 0x18
};

struct DICommand_GetPixels : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixels, Scaleform::Render::DICommand> {
    DICommand_GetPixels(Scaleform::Render::DrawableImage *, Scaleform::Render::Rect<long>, Scaleform::Render::DIPixelProvider &, bool *);
    Scaleform::Render::DICommand_GetPixels & operator=(const Scaleform::Render::DICommand_GetPixels &);
    virtual Scaleform::Render::DICommandType GetType() const;
    virtual unsigned int GetCPUCaps() const { return 49; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Render::Rect<long> SourceRect;  // 0x10
    Scaleform::Render::DIPixelProvider & Provider;  // 0x20
    bool * Result;  // 0x28
};

struct DICommand_Histogram : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Histogram, Scaleform::Render::DICommand> {
    DICommand_Histogram(Scaleform::Render::DrawableImage *, Scaleform::Render::Rect<long>, unsigned int *);
    virtual Scaleform::Render::DICommandType GetType() const;
    virtual unsigned int GetCPUCaps() const;
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Render::Rect<long> SourceRect;  // 0x10
    unsigned int * Result;  // 0x20
};

struct DICommand_HitTest : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_HitTest, Scaleform::Render::DICommand> {
    DICommand_HitTest(Scaleform::Render::DrawableImage *, Scaleform::Render::ImageBase *, const Scaleform::Render::Point<long> &, const Scaleform::Render::Point<long> &, unsigned int, unsigned int, bool *);
    DICommand_HitTest(Scaleform::Render::DrawableImage *, const Scaleform::Render::Point<long> &, Scaleform::Render::Rect<long> &, unsigned int, bool *);
    virtual unsigned int GetSourceImages(Scaleform::Render::DISourceImages *) const;
    virtual Scaleform::Render::DICommandType GetType() const;
    virtual unsigned int GetCPUCaps() const { return 49; }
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
    DICommand_Merge(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Point<long> &, unsigned int, unsigned int, unsigned int, unsigned int);
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_Merge; }
    virtual unsigned int GetCPUCaps() const { return 1; }
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const;
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    unsigned int RedMultiplier;  // 0x30
    unsigned int GreenMultiplier;  // 0x34
    unsigned int BlueMultiplier;  // 0x38
    unsigned int AlphaMultiplier;  // 0x3c
};

struct DICommand_Noise : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Noise, Scaleform::Render::DICommand> {
    DICommand_Noise(Scaleform::Render::DrawableImage *, unsigned int, unsigned int, unsigned int, unsigned int, bool);
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_Noise; }
    virtual unsigned int GetCPUCaps() const { return 1; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    unsigned int RandomSeed;  // 0x10
    unsigned int Low;  // 0x14
    unsigned int High;  // 0x18
    unsigned int ChannelMask;  // 0x1c
    bool GrayScale;  // 0x20
};

struct DICommand_PaletteMap : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap> {
    DICommand_PaletteMap(const Scaleform::Render::DICommand_PaletteMap &);
    DICommand_PaletteMap(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Point<long> &, unsigned long **);
    virtual ~DICommand_PaletteMap();
    virtual Scaleform::Render::DICommandType GetType() const;
    virtual unsigned int GetCPUCaps() const { return 1; }
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const;
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    static const unsigned int ChannelSize;
    static const unsigned int PaletteSize;
    unsigned long * Channels;  // 0x30
    unsigned int ChannelMask;  // 0x38
};

struct DICommand_PerlinNoise : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PerlinNoise, Scaleform::Render::DICommand> {
    DICommand_PerlinNoise(const Scaleform::Render::DICommand_PerlinNoise &);
    DICommand_PerlinNoise(Scaleform::Render::DrawableImage *, float, float, unsigned int, unsigned int, bool, bool, unsigned int, bool, float *, unsigned int);
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_PerlinNoise; }
    virtual unsigned int GetCPUCaps() const { return 1; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    static const unsigned int MaximumOffsetOctaves;
    float FrequencyX;  // 0x10
    float FrequencyY;  // 0x14
    unsigned int NumOctaves;  // 0x18
    unsigned int RandomSeed;  // 0x1c
    bool Stitch;  // 0x20
    bool FractalNoise;  // 0x21
    unsigned int ChannelMask;  // 0x24
    bool GrayScale;  // 0x28
    float Offsets[32];  // 0x2c
    unsigned int OffsetCount;  // 0xac
};

struct DICommand_PixelDissolve : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PixelDissolve, Scaleform::Render::DICommand> {
    DICommand_PixelDissolve(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Point<long> &, unsigned int, unsigned int, Scaleform::Render::Color, unsigned int *);
    virtual unsigned int GetSourceImages(Scaleform::Render::DISourceImages *apDISourceImages) const {
        apDISourceImages->pImages[0] = pSource;
        return 1;
    }
    virtual Scaleform::Render::DICommandType GetType() const { return Scaleform::Render::DICommandType_PixelDissolve; }
    virtual unsigned int GetCPUCaps() const;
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
    DICommand_SetPixel32(Scaleform::Render::DrawableImage *, unsigned long, unsigned long, Scaleform::Render::Color, bool);
    virtual Scaleform::Render::DICommandType GetType() const;
    virtual unsigned int GetCPUCaps() const { return 1; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    unsigned long X;  // 0x10
    unsigned long Y;  // 0x14
    Scaleform::Render::Color Fill;  // 0x18
    bool OverwriteAlpha;  // 0x1c
    bool Result;  // 0x1d
};

struct DICommand_SetPixels : public Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixels, Scaleform::Render::DICommand> {
    DICommand_SetPixels(Scaleform::Render::DrawableImage *, Scaleform::Render::Rect<long>, Scaleform::Render::DIPixelProvider &, bool *);
    Scaleform::Render::DICommand_SetPixels & operator=(const Scaleform::Render::DICommand_SetPixels &);
    virtual Scaleform::Render::DICommandType GetType() const;
    virtual unsigned int GetCPUCaps() const { return 17; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Render::Rect<long> DestRect;  // 0x10
    Scaleform::Render::DIPixelProvider & Provider;  // 0x20
    bool * Result;  // 0x28
};

struct DICommand_Scroll : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll> {
    DICommand_Scroll(Scaleform::Render::DrawableImage *, int, int);
    virtual Scaleform::Render::DICommandType GetType() const;
    virtual unsigned int GetCPUCaps() const;
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const { return true; }
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    int X;  // 0x30
    int Y;  // 0x34
};

struct DICommand_Threshold : public Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold> {
    DICommand_Threshold(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, const Scaleform::Render::Rect<long> &, const Scaleform::Render::Point<long> &, Scaleform::Render::DrawableImage::OperationType, unsigned int, unsigned int, unsigned int, bool);
    virtual Scaleform::Render::DICommandType GetType() const;
    virtual unsigned int GetCPUCaps() const { return 1; }
    virtual void ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool GetRequireSourceRead() const;
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    Scaleform::Render::DrawableImage::OperationType Operation;  // 0x30
    unsigned int Threshold;  // 0x34
    unsigned int ThresholdColor;  // 0x38
    unsigned int Mask;  // 0x3c
    bool CopySource;  // 0x40
};

}  // namespace Render

}  // namespace Scaleform
