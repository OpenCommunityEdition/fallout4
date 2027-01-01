#include "f4_common.h"
#include <new>
#include <string.h>
#include <type_traits>

// @f4 0x1422d7fd0
// Scaleform::Render::DrawableImage::ApplyFilter   render_drawableimage.cpp:659
namespace f4m_1422d7fe0 {
extern "C" {
extern void* DAT_142ee6ad0[];
extern void* DAT_142ee6c60[];
extern void* DAT_142ee6d10[];
bool __fastcall Render_DICommand_ExecuteSWOnAddCommand(const void* cmd, void* img);
void* __fastcall Render_DICommandQueue_allocCommandFromPage(void* queue, size_t size, void* queueField);
void __fastcall Render_DICommandQueue_ExecuteCommandsAndWait(void* queue);
void __fastcall Scaleform_RefCountImpl_AddRef(void* filter);
void __fastcall Scaleform_RefCountImpl_Release(void* filter);
}

struct Size_1422d7fe0 {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted_1422d7fe0 {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size_1422d7fe0 GetSize() const = 0;
};

struct Rect_1422d7fe0 {
    int32_t v[4];
    __forceinline Rect_1422d7fe0() {}
    __forceinline Rect_1422d7fe0(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422d7fe0(const Size_1422d7fe0& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422d7fe0(const Rect_1422d7fe0& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
};

struct Point_1422d7fe0 {
    int32_t x;
    int32_t y;
    __forceinline Point_1422d7fe0(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point_1422d7fe0(const Point_1422d7fe0& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify_1422d7fe0 {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context_1422d7fe0 {
    uint8_t pad00[0x148];
    ContextNotify_1422d7fe0* notify;
};

struct DrawableImage_1422d7fe0 : public RefCounted_1422d7fe0 {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context_1422d7fe0* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->notify) {
            pContext->notify->flag93 = 1;
        }
        if (!Render_DICommand_ExecuteSWOnAddCommand(&cmd, this)) {
            void* mem = Render_DICommandQueue_allocCommandFromPage(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                Render_DICommandQueue_ExecuteCommandsAndWait(pCmdQueue);
            }
        }
    }

    // Queues or executes an ApplyFilter drawable image command applying a Render::Filter to a source region.
    // src: PC_PDB_2019 0x1422d7fe0
    void ApplyFilter(DrawableImage_1422d7fe0* src, const Rect_1422d7fe0& srcRect, const Point_1422d7fe0& dstPt, void* filter);
};

struct Ptr_1422d7fe0 {
    DrawableImage_1422d7fe0* p;
    __forceinline Ptr_1422d7fe0(DrawableImage_1422d7fe0* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr_1422d7fe0(const Ptr_1422d7fe0& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr_1422d7fe0() {
        if (p) p->Release();
    }
};

struct DICommand_1422d7fe0 {
    void** vtable;
    Ptr_1422d7fe0 pImage;
    __forceinline DICommand_1422d7fe0(DrawableImage_1422d7fe0* img) : vtable(DAT_142ee6ad0), pImage(img) {}
    __forceinline DICommand_1422d7fe0(const DICommand_1422d7fe0& o) : vtable(DAT_142ee6ad0), pImage(o.pImage) {}
    __forceinline ~DICommand_1422d7fe0() { vtable = DAT_142ee6ad0; }
};

struct DICommand_SourceRectBase_1422d7fe0 : public DICommand_1422d7fe0 {
    __forceinline DICommand_SourceRectBase_1422d7fe0(DrawableImage_1422d7fe0* img) : DICommand_1422d7fe0(img) {
        vtable = DAT_142ee6c60;
    }
    __forceinline DICommand_SourceRectBase_1422d7fe0(const DICommand_SourceRectBase_1422d7fe0& o) : DICommand_1422d7fe0(o) {
        vtable = DAT_142ee6c60;
    }
};

struct DICommand_SourceRect_1422d7fe0 : public DICommand_SourceRectBase_1422d7fe0 {
    Ptr_1422d7fe0 pSource;
    Rect_1422d7fe0 SourceRect;
    Point_1422d7fe0 DestPoint;
    __forceinline DICommand_SourceRect_1422d7fe0(DrawableImage_1422d7fe0* img, DrawableImage_1422d7fe0* src,
                                           const Rect_1422d7fe0& r, const Point_1422d7fe0& pt)
        : DICommand_SourceRectBase_1422d7fe0(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect_1422d7fe0(const DICommand_SourceRect_1422d7fe0& o)
        : DICommand_SourceRectBase_1422d7fe0(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase_1422d7fe0 : public DICommand_SourceRect_1422d7fe0 {
    __forceinline DICommand_DerivedBase_1422d7fe0(DrawableImage_1422d7fe0* img, DrawableImage_1422d7fe0* src,
                                            const Rect_1422d7fe0& r, const Point_1422d7fe0& pt)
        : DICommand_SourceRect_1422d7fe0(img, src, r, pt) {
        vtable = DAT_142ee6d10;
    }
    __forceinline DICommand_DerivedBase_1422d7fe0(const DICommand_DerivedBase_1422d7fe0& o)
        : DICommand_SourceRect_1422d7fe0(o) {
        vtable = DAT_142ee6d10;
    }
};

struct FilterPtr_1422d7fe0 {
    void* p;
    __forceinline FilterPtr_1422d7fe0(void* o) {
        if (o) Scaleform_RefCountImpl_AddRef(o);
        p = o;
    }
    __forceinline FilterPtr_1422d7fe0(const FilterPtr_1422d7fe0& other) {
        if (other.p) Scaleform_RefCountImpl_AddRef(other.p);
        p = other.p;
    }
    __forceinline ~FilterPtr_1422d7fe0() {
        if (p) Scaleform_RefCountImpl_Release(p);
    }
};

struct DICommand_ApplyFilter_1422d7fe0 : public DICommand_DerivedBase_1422d7fe0 {
    FilterPtr_1422d7fe0 pFilter;

    __forceinline DICommand_ApplyFilter_1422d7fe0(DrawableImage_1422d7fe0* img, DrawableImage_1422d7fe0* src,
                                            const Rect_1422d7fe0& r, const Point_1422d7fe0& pt, void* filter)
        : DICommand_DerivedBase_1422d7fe0(img, src, r, pt), pFilter(filter) {}
    __forceinline DICommand_ApplyFilter_1422d7fe0(const DICommand_ApplyFilter_1422d7fe0& o)
        : DICommand_DerivedBase_1422d7fe0(o), pFilter(o.pFilter) {}
};

void DrawableImage_1422d7fe0::ApplyFilter(DrawableImage_1422d7fe0* src, const Rect_1422d7fe0& srcRect, const Point_1422d7fe0& dstPt, void* filter) {
    addCommand(DICommand_ApplyFilter_1422d7fe0(this, src, srcRect, dstPt, filter));
}
}   // namespace f4m_1422d7fe0

// @f4 0x1422d83f0
// Scaleform::Render::DrawableImage::Compare   render_drawableimage.cpp:682
namespace f4m_1422d8400 {
extern "C" {
extern void* DAT_142ee6ad0[];
extern void* DAT_142ee6c60[];
extern void* DAT_142ee70c0[];
bool __fastcall Render_DICommand_ExecuteSWOnAddCommand(const void* cmd, void* img);
void* __fastcall Render_DICommandQueue_allocCommandFromPage(void* queue, size_t size, void* queueField);
void __fastcall Render_DICommandQueue_ExecuteCommandsAndWait(void* queue);

}

struct Size_1422d8400 {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted_1422d8400 {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size_1422d8400 GetSize() const = 0;
};

struct Rect_1422d8400 {
    int32_t v[4];
    __forceinline Rect_1422d8400() {}
    __forceinline Rect_1422d8400(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422d8400(const Size_1422d8400& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422d8400(const Rect_1422d8400& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
};

struct Point_1422d8400 {
    int32_t x;
    int32_t y;
    __forceinline Point_1422d8400(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point_1422d8400(const Point_1422d8400& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify_1422d8400 {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context_1422d8400 {
    uint8_t pad00[0x148];
    ContextNotify_1422d8400* notify;
};

struct DrawableImage_1422d8400 : public RefCounted_1422d8400 {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context_1422d8400* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->notify) {
            pContext->notify->flag93 = 1;
        }
        if (!Render_DICommand_ExecuteSWOnAddCommand(&cmd, this)) {
            void* mem = Render_DICommandQueue_allocCommandFromPage(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                Render_DICommandQueue_ExecuteCommandsAndWait(pCmdQueue);
            }
        }
    }

    // Queues or executes a Compare drawable image command comparing two source drawable images.
    // src: PC_PDB_2019 0x1422d8400
    void Compare(DrawableImage_1422d8400* src0, DrawableImage_1422d8400* src1);
};

struct Ptr_1422d8400 {
    DrawableImage_1422d8400* p;
    __forceinline Ptr_1422d8400(DrawableImage_1422d8400* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr_1422d8400(const Ptr_1422d8400& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr_1422d8400() {
        if (p) p->Release();
    }
};

struct DICommand_1422d8400 {
    void** vtable;
    Ptr_1422d8400 pImage;
    __forceinline DICommand_1422d8400(DrawableImage_1422d8400* img) : vtable(DAT_142ee6ad0), pImage(img) {}
    __forceinline DICommand_1422d8400(const DICommand_1422d8400& o) : vtable(DAT_142ee6ad0), pImage(o.pImage) {}
    __forceinline ~DICommand_1422d8400() { vtable = DAT_142ee6ad0; }
};

struct DICommand_SourceRectBase_1422d8400 : public DICommand_1422d8400 {
    __forceinline DICommand_SourceRectBase_1422d8400(DrawableImage_1422d8400* img) : DICommand_1422d8400(img) {
        vtable = DAT_142ee6c60;
    }
    __forceinline DICommand_SourceRectBase_1422d8400(const DICommand_SourceRectBase_1422d8400& o) : DICommand_1422d8400(o) {
        vtable = DAT_142ee6c60;
    }
};

struct DICommand_SourceRect_1422d8400 : public DICommand_SourceRectBase_1422d8400 {
    Ptr_1422d8400 pSource;
    Rect_1422d8400 SourceRect;
    Point_1422d8400 DestPoint;
    __forceinline DICommand_SourceRect_1422d8400(DrawableImage_1422d8400* img, DrawableImage_1422d8400* src,
                                           const Rect_1422d8400& r, const Point_1422d8400& pt)
        : DICommand_SourceRectBase_1422d8400(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect_1422d8400(const DICommand_SourceRect_1422d8400& o)
        : DICommand_SourceRectBase_1422d8400(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase_1422d8400 : public DICommand_SourceRect_1422d8400 {
    __forceinline DICommand_DerivedBase_1422d8400(DrawableImage_1422d8400* img, DrawableImage_1422d8400* src,
                                            const Rect_1422d8400& r, const Point_1422d8400& pt)
        : DICommand_SourceRect_1422d8400(img, src, r, pt) {
        vtable = DAT_142ee70c0;
    }
    __forceinline DICommand_DerivedBase_1422d8400(const DICommand_DerivedBase_1422d8400& o)
        : DICommand_SourceRect_1422d8400(o) {
        vtable = DAT_142ee70c0;
    }
};

struct DICommand_Compare_1422d8400 : public DICommand_DerivedBase_1422d8400 {
    Ptr_1422d8400 pSource1;

    __forceinline DICommand_Compare_1422d8400(DrawableImage_1422d8400* img, DrawableImage_1422d8400* src0, DrawableImage_1422d8400* src1,
                                        const Rect_1422d8400& r, const Point_1422d8400& pt)
        : DICommand_DerivedBase_1422d8400(img, src0, r, pt), pSource1(src1) {}
    __forceinline DICommand_Compare_1422d8400(const DICommand_Compare_1422d8400& o)
        : DICommand_DerivedBase_1422d8400(o), pSource1(o.pSource1) {}
};

void DrawableImage_1422d8400::Compare(DrawableImage_1422d8400* src0, DrawableImage_1422d8400* src1) {
    addCommand(DICommand_Compare_1422d8400(this, src0, src1, Rect_1422d8400(GetSize()), Point_1422d8400(0, 0)));
}
}   // namespace f4m_1422d8400

// @f4 0x1422d8650
// Scaleform::Render::DrawableImage::CopyChannel   render_drawableimage.cpp:692
namespace f4m_1422d8660 {
extern "C" {
extern void* DAT_142ee6ad0[];
extern void* DAT_142ee6c60[];
extern void* DAT_142ee6e70[];
bool __fastcall Render_DICommand_ExecuteSWOnAddCommand(const void* cmd, void* img);
void* __fastcall Render_DICommandQueue_allocCommandFromPage(void* queue, size_t size, void* queueField);
void __fastcall Render_DICommandQueue_ExecuteCommandsAndWait(void* queue);

}

struct Size_1422d8660 {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted_1422d8660 {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size_1422d8660 GetSize() const = 0;
};

struct Rect_1422d8660 {
    int32_t v[4];
    __forceinline Rect_1422d8660() {}
    __forceinline Rect_1422d8660(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422d8660(const Size_1422d8660& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422d8660(const Rect_1422d8660& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
};

struct Point_1422d8660 {
    int32_t x;
    int32_t y;
    __forceinline Point_1422d8660(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point_1422d8660(const Point_1422d8660& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify_1422d8660 {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context_1422d8660 {
    uint8_t pad00[0x148];
    ContextNotify_1422d8660* notify;
};

struct DrawableImage_1422d8660 : public RefCounted_1422d8660 {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context_1422d8660* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->notify) {
            pContext->notify->flag93 = 1;
        }
        if (!Render_DICommand_ExecuteSWOnAddCommand(&cmd, this)) {
            void* mem = Render_DICommandQueue_allocCommandFromPage(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                Render_DICommandQueue_ExecuteCommandsAndWait(pCmdQueue);
            }
        }
    }

    // Queues or executes a CopyChannel drawable image command copying one color channel from source to destination.
    // src: PC_PDB_2019 0x1422d8660
    void CopyChannel(DrawableImage_1422d8660* src, const Rect_1422d8660& srcRect, const Point_1422d8660& dstPt, uint32_t srcCh, uint32_t dstCh);
};

struct Ptr_1422d8660 {
    DrawableImage_1422d8660* p;
    __forceinline Ptr_1422d8660(DrawableImage_1422d8660* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr_1422d8660(const Ptr_1422d8660& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr_1422d8660() {
        if (p) p->Release();
    }
};

struct DICommand_1422d8660 {
    void** vtable;
    Ptr_1422d8660 pImage;
    __forceinline DICommand_1422d8660(DrawableImage_1422d8660* img) : vtable(DAT_142ee6ad0), pImage(img) {}
    __forceinline DICommand_1422d8660(const DICommand_1422d8660& o) : vtable(DAT_142ee6ad0), pImage(o.pImage) {}
    __forceinline ~DICommand_1422d8660() { vtable = DAT_142ee6ad0; }
};

struct DICommand_SourceRectBase_1422d8660 : public DICommand_1422d8660 {
    __forceinline DICommand_SourceRectBase_1422d8660(DrawableImage_1422d8660* img) : DICommand_1422d8660(img) {
        vtable = DAT_142ee6c60;
    }
    __forceinline DICommand_SourceRectBase_1422d8660(const DICommand_SourceRectBase_1422d8660& o) : DICommand_1422d8660(o) {
        vtable = DAT_142ee6c60;
    }
};

struct DICommand_SourceRect_1422d8660 : public DICommand_SourceRectBase_1422d8660 {
    Ptr_1422d8660 pSource;
    Rect_1422d8660 SourceRect;
    Point_1422d8660 DestPoint;
    __forceinline DICommand_SourceRect_1422d8660(DrawableImage_1422d8660* img, DrawableImage_1422d8660* src,
                                           const Rect_1422d8660& r, const Point_1422d8660& pt)
        : DICommand_SourceRectBase_1422d8660(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect_1422d8660(const DICommand_SourceRect_1422d8660& o)
        : DICommand_SourceRectBase_1422d8660(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase_1422d8660 : public DICommand_SourceRect_1422d8660 {
    __forceinline DICommand_DerivedBase_1422d8660(DrawableImage_1422d8660* img, DrawableImage_1422d8660* src,
                                            const Rect_1422d8660& r, const Point_1422d8660& pt)
        : DICommand_SourceRect_1422d8660(img, src, r, pt) {
        vtable = DAT_142ee6e70;
    }
    __forceinline DICommand_DerivedBase_1422d8660(const DICommand_DerivedBase_1422d8660& o)
        : DICommand_SourceRect_1422d8660(o) {
        vtable = DAT_142ee6e70;
    }
};

struct DICommand_CopyChannel_1422d8660 : public DICommand_DerivedBase_1422d8660 {
    uint32_t SourceChannel;
    uint32_t DestChannel;

    __forceinline DICommand_CopyChannel_1422d8660(DrawableImage_1422d8660* img, DrawableImage_1422d8660* src,
                                            const Rect_1422d8660& r, const Point_1422d8660& pt,
                                            uint32_t sc, uint32_t dc)
        : DICommand_DerivedBase_1422d8660(img, src, r, pt), SourceChannel(sc), DestChannel(dc) {}
    __forceinline DICommand_CopyChannel_1422d8660(const DICommand_CopyChannel_1422d8660& o)
        : DICommand_DerivedBase_1422d8660(o), SourceChannel(o.SourceChannel), DestChannel(o.DestChannel) {}
};

void DrawableImage_1422d8660::CopyChannel(DrawableImage_1422d8660* src, const Rect_1422d8660& srcRect, const Point_1422d8660& dstPt,
                                    uint32_t srcCh, uint32_t dstCh) {
    addCommand(DICommand_CopyChannel_1422d8660(this, src, srcRect, dstPt, srcCh, dstCh));
}
}   // namespace f4m_1422d8660

// @f4 0x1422d8810
// Scaleform::Render::DrawableImage::CopyPixels   render_drawableimage.cpp:701
namespace f4m_1422d8820 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: DIChangesRequired (Render/Render_Context.h:839).
// src: PC_PDB_2019 0x1422d8820
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
class Lock
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
class MemoryHeap;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline explicit Point(T value)     { SetPoint(value); }
    inline Point(const Point<T> &pt)   { SetPoint(pt); }
    inline void SetPoint(T val)                { x=y=val; }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
template <class T>
inline T*  Construct(void *p, const T& source)
{
    return ::new(p) T(source);
}
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual bool    CanAcquire();
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
protected:
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
    };
    HandlerArray*      pHandlers;
};
class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;
    MutexImpl  *pImpl;
};
class WaitCondition
{
};
class Event : public Waitable, public AcquireInterface
{
};
typedef void* ThreadId;
}
namespace Scaleform { namespace Render {
class ThreadCommandQueue
{
};
}}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
};
class Palette
{
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
};
class MappedTextureBase : public NewOverrideBase<StatRender_TextureManager_Mem>
{
    friend class Texture;
};
class Image;
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RTHandle
{
    friend class Context;
    struct HandleData : public RefCountBase<HandleData, StatRender_Context_Mem>,
                        public ListNode<HandleData>
    {
    };
};
class Entry
{
protected:
    friend struct EntryListAccessor;
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
};
typedef List2<Entry, EntryListAccessor> EntryList;
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
};
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    Context* pOwnedContext;
public:
    virtual ~ContextCaptureNotify();
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};
class Context
{
public:
    void    SetDIChangesRequired() { DIChangesRequired = true; }
private:
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool            MultiThreadedUse;
    bool            NextCaptureCalledInFrame;
    bool   CaptureCalled;
    volatile bool   DIChangesRequired;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
};
}}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DICommandQueue;
public:
    Context*            GetControlContext() const { return pControlContext; }
protected:
    Context*     RContext;
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
    friend class  DICommandSet;
public:
    void        CopyPixels(DrawableImage* source,
                           const Rect<SInt32>& sourceRect, const Point<SInt32>& destPoint,
                           DrawableImage* alphaSource = 0, const Point<SInt32>* alphaPoint = 0,
                           bool mergeAlpha = false);
protected:
    template<class C>
    void addCommand(const C& cmd);
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    unsigned           DrawableImageState;
    bool                        Transparent;
    Ptr<DICommandQueue>         pQueue;
    ImageData                   MappedData;
    Ptr<DrawableImage>          pCPUModifiedNext;
    Ptr<DrawableImage>          pGPUModifiedNext;
    Ptr<ImageBase>              pDelegateImage;
    Ptr<DrawableImageContext>   pContext;
};
}}
namespace Scaleform { namespace Render {
enum DICommandType
{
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
    DICommandType_Count
};
struct DICommand
{
    enum RenderCaps
    {
        RC_CPU           = 0x01,
        RC_GPU           = 0x02,
        RC_GPUPreference = 0x04,
        RC_GPU_NoRT      = 0x08,
        RC_CPU_Return    = 0x10,
        RC_CPU_NoModify  = 0x20,
    };
    DICommand(DrawableImage* image = 0) : pImage(image) { }
    virtual ~DICommand() { }
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    bool             ExecuteSWOnAddCommand(DrawableImage* i) const;
protected:
    Ptr<DrawableImage> pImage;
};
template <class D, class B = DICommand>
struct DICommandImpl : public B
{
};
struct DIQueuePage : public ListNode<DIQueuePage>, public NewOverrideBase<Stat_Default_Mem>
{
    enum { BufferSize = 512 - 16 };
};
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand_NTS(const C& src)
    {
        typedef char assertion_failed___FILE___298[2*!!(sizeof(C) < DIQueuePage::BufferSize)-1] ;;
        void* buffer = allocCommandFromPage(sizeof(C), &QueueLock);
        if (buffer)
        {
            Construct(buffer, src);
            return true;
        }
        return false;
    }
    template<class C>
    bool AddCommand(const C& src)
    {
        return AddCommand_NTS(src);
    }
    void ExecuteCommandsAndWait();
protected:
    void*           allocCommandFromPage(unsigned size, Lock* locked);
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
struct DICommand_SourceRect : public DICommand
{
    Ptr<DrawableImage>  pSource;
    Rect<SInt32>        SourceRect;
    Point<SInt32>       DestPoint;
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source,
                         const Rect<SInt32>& sr, const Point<SInt32>& dp)
        : DICommand(image), pSource(source), SourceRect(sr), DestPoint(dp)
    {
    }
};
template<class D>
struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source,
                             const Rect<SInt32>& sr, const Point<SInt32>& dp)
        : DICommand_SourceRect(image, source, sr, dp)
    { }
};
struct DICommand_CopyPixels : public DICommand_SourceRectImpl<DICommand_CopyPixels>
{
    Ptr<DrawableImage>  pAlphaSource;
    Point<SInt32>       AlphaPoint;
    bool                MergeAlpha;
    DICommand_CopyPixels(DrawableImage* image, DrawableImage* source,
                         const Rect<SInt32>& sourceRect, const Point<SInt32>& destPoint,
                         DrawableImage* alphaSource, const Point<SInt32>* alphaPoint,
                         bool mergeAlpha)
    : DICommand_SourceRectImpl<DICommand_CopyPixels>(image, source, sourceRect, destPoint),
      pAlphaSource(alphaSource),
      AlphaPoint(alphaPoint ? *alphaPoint : Point<SInt32>(0)),
      MergeAlpha(mergeAlpha)
    { }
    virtual DICommandType GetType() const ;
    virtual unsigned GetCPUCaps() const ;
};
}}
namespace Scaleform { namespace Render {
template<class C>
void DrawableImage::addCommand(const C& cmd)
{
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    if (cmd.ExecuteSWOnAddCommand(this))
        return;
    pQueue->AddCommand(cmd);
    if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
        pQueue->ExecuteCommandsAndWait();
}
void DrawableImage::CopyPixels(DrawableImage* source,
                               const Rect<SInt32>& sourceRect, const Point<SInt32>& destPoint,
					           DrawableImage* alphaSource, const Point<SInt32>* alphaPoint,
                               bool mergeAlpha)
{
    addCommand(
        DICommand_CopyPixels(this, source, sourceRect, destPoint, alphaSource, alphaPoint, mergeAlpha));
}
}}
}   // namespace f4m_1422d8820

// @f4 0x1422d8a80
// Scaleform::Render::DrawableImage::Draw   render_drawableimage.cpp:761
namespace f4m_1422d8a90 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp:760, DrawableImage::Draw (Image overload)
// src: PC_PDB_2019 0x1422d8a90

namespace Scaleform {
typedef size_t              UPInt;
typedef unsigned char       UInt8;
typedef unsigned char       UByte;
typedef unsigned short      UInt16;
typedef unsigned int        UInt32;
typedef unsigned __int64    UInt64;
typedef long                LONG;
typedef long                SInt32;
typedef __int64             LONG64;
typedef void*               ThreadId;
}

inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { (void)n; return ptr; }
inline void    operator delete     (void *ptr, void *ptr2)           { (void)ptr; (void)ptr2; }

namespace Scaleform {

struct AtomicOpsRawBase
{
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::ReleaseSync O_ReleaseSync;
    inline static void  Store_Release(volatile O_T* p, O_T val)  { O_ReleaseSync sync; (sync); *p = val; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<8> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_8ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static void  Store_Release(volatile C* p, C val)             { C2T_union u; u.c = val; Ops::Store_Release((PT)p, u.t); }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    volatile T  Value;  // src: Kernel/SF_Atomic.h:733
    explicit inline AtomicValueBase(T val)    { Ops::Store_Release(&Value, val); }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    explicit inline AtomicPtr(T* val) : AtomicValueBase<T*>(val)   { }
};
class Lock
{
};

enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
    Stat_DebugHUD_Mem,
    Stat_DebugTracker_Mem,
    Stat_StatBag_Mem,
};

class RefCountImplCore
{
protected:
    volatile int    RefCount;  // src: Kernel/SF_RefCount.h:70
public:
    inline RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
    inline RefCountNTSImplCore() : RefCount(1) { }
    virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
    void    AddRef();
    void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void    AddRef();
    void    Release();
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    void* operator new(UPInt sz);
    void  operator delete(void* p);
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat> { };

template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0) { }
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline Ptr(C &robj) : pObject(&robj) { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C& operator * ()  const         { return *pObject; }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};

template<int Stat>
class NewOverrideBase { };

class Waitable { };
class AcquireInterface { };
class MutexImpl;
class WaitConditionImpl;
class Mutex : public Waitable, public AcquireInterface
{
    MutexImpl*  pImpl;
public:
    Mutex(bool recursive = 1, bool multiWait = 0);
};
class WaitCondition
{
    WaitConditionImpl* pImpl;
public:
    WaitCondition() { }
};
class Event : public Waitable, public AcquireInterface
{
    Event*      pImpl;
public:
    Event(bool initiallySet = 0, bool multiWait = 0, bool manualReset = 0);
};

enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
    StatRender_MeshStaging_Mem,
    StatRender_RenderPipeline_Mem,
    StatRender_MeshCacheMgmt_Mem,
    StatRender_Context_Mem,
    StatRender_NodeData_Mem,
    StatRender_TreeCache_Mem,
    StatRender_TextureManager_Mem,
    StatRender_MatrixPool_Mem,
    StatRender_Text_Mem,
    StatRender_Font_Mem
};

template <class T>
inline T*  Construct(void *p)
{
    return ::new(p) T;
}
template <class T>
inline T*  Construct(void *p, const T& source)
{
    return ::new(p) T(source);
}

template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
public:
    List() { Root.pNext = (B*)&Root; Root.pPrev = (B*)&Root; }
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};

struct AllocInfo;
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    virtual void R0(); virtual void R1(); virtual void R2(); virtual void R3();
    virtual void R4(); virtual void R5(); virtual void R6(); virtual void R7();
    virtual void R8(); virtual void R9();
    virtual void* Alloc(UPInt size, const AllocInfo* pinfo = 0);
};
class Memory
{
public:
    static MemoryHeap* pGlobalHeap;
    static void* Alloc(UPInt size) { return pGlobalHeap->Alloc(size); }
};
template<class Base, int StatType>
void* RefCountBaseStatImpl<Base, StatType>::operator new(UPInt sz)
{
    return Memory::Alloc(sz);
}
template<class Base, int StatType>
void RefCountBaseStatImpl<Base, StatType>::operator delete(void* p)
{
    (void)p;
}
}

namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}

namespace Scaleform { namespace Render {

class Color
{
public:
    union
    {
        UInt32  Raw;
    };
    inline Color() { Raw = 0; }
};

struct __declspec(align(16)) Cxform
{
    float M[2][4];
};

enum ImageFormat
{
    Image_None          = 0,
};

template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size()                      { }
    inline Size(const Size<T> &sz)     ;
    inline Size(T w, T h)              { SetSize(w, h); }
    inline void SetSize(T w, T h)      { Width = w; Height = h; }
    template<class S>
    inline operator Size<S>() const    { return Size<S>((S)Width, (S)Height); }
};
typedef Size<UInt32> ImageSize;

template <class T>
class Point
{
public:
    T   x, y;
};

template <class T>
class RectData
{
public:
    T   x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    inline Rect()                                          { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T>& r)                          { SetRect(r); }
    inline Rect(const Size<T>& sz)                         { SetRect(sz); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T left, T top, T right, T bottom)
    { x1 = left; y1 = top; x2 = right; y2 = bottom; }
    inline void SetRect(const Size<T>& sz)                 { SetRect(0, 0, sz.Width, sz.Height); }
    inline void SetRect(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
    inline const Rect<T>& operator = (const Rect<T>& r)
    { SetRect(r); return *this; }
    template<class S>
    inline operator Rect<S>() const                          { return Rect<S>((S)x1, (S)y1, (S)x2, (S)y2); }
};

template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    using Matrix2x4Data<T>::M;
    inline Matrix2x4();
    void     SetIdentity();
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
void Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
extern const Matrix2F Render_Matrix2x4_Identity;
template <typename T>
class Matrix3x4Data
{
public:
    static const unsigned Rows = 3;
    T   M[Rows][4];
};
template <typename T>
class Matrix3x4 : public Matrix3x4Data<T>
{
};
typedef Matrix3x4<float> Matrix3F;

enum BlendMode
{
    Blend_None,
    Blend_Normal
};

class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;

    enum
    {
        View_IsRenderTexture    = 1,
    };

    Viewport()
    {
        BufferWidth = 0; BufferHeight = 0;
        Left = Top = 0; Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0; Flags = 0;
    }
    Viewport(Size<int> bufferSize, Rect<int> view, unsigned flags = 0)
    {
        BufferWidth = bufferSize.Width;
        BufferHeight = bufferSize.Height;
        Left = view.x1;
        Top = view.y1;
        Width = view.x2-view.x1;
        Height = view.y2-view.y1;
        Flags = flags;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
    }
};

struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
};
class Palette
{
public:
    void Release();
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    UByte       LevelCount;
    UInt16      RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
public:
    ImageData()
        : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
          pPlanes(&Plane0) { }
};

class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
public:
    Image(Texture* ptexture = 0, ImageUpdateSync* psync = 0)
        : pTexture(ptexture), pUpdateSync(psync), pInverseMatrix(0)
    {
        if (ptexture)
            ptexture->AddRef();
    }
    virtual ImageFormat     GetFormat() const = 0;
    virtual unsigned        GetUse() const = 0;
    virtual ImageSize       GetSize() const = 0;
};

typedef Rect<float>  RectF;
class GradientData : public RefCountBase<GradientData, StatGroup_GFxMovieData+1>
{
};
enum WrapMode
{
    Wrap_Repeat  = 0x00,
    Wrap_Clamp   = 0x01,
    Wrap_Mask    = 0x01,
    Wrap_Count   = 2
};
enum SampleMode
{
    Sample_Point = 0x00,
    Sample_Linear= 0x02,
    Sample_Mask  = 0x02,
    Sample_Count = 2,
    Sample_Shift = 1
};
struct ImageFillMode
{
    UByte Fill;
    ImageFillMode() : Fill(Wrap_Repeat|Sample_Point) { }
};
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
    Ptr<Image>          pImage;
    Ptr<GradientData>   pGradient;
    Matrix2F            ImageMatrix;
    ImageFillMode       FillMode;
    unsigned            BindIndex;
    ComplexFill():BindIndex(~0u) {}
};
struct FillStyleType
{
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
};
struct StrokeStyleType
{
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
class MeshProvider
{
public:
    virtual ~MeshProvider() ;
    virtual void    AddRef() ;
    virtual void    Release() ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
public:
    virtual void Release() ;
};
class MeshKeyManager;
class MeshKeySet;
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    friend class MeshKeySet;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
};
struct MorphShapeData : public RefCountBase<MorphShapeData, StatRender_TreeCache_Mem>
{
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    enum I9gType
    {
        I9gNone,
        I9gNormalSlice,
        I9gMergedSlice
    };
    struct DrawLayerType
    {
        unsigned StartPos;
        unsigned StartFill;
        unsigned FillCount;
        unsigned StrokeStyle;
        I9gType  Image9GridType;
    };
private:
    ArrayLH_POD<DrawLayerType>  DrawLayers;
    ArrayLH_POD<unsigned>       FillToStyleTable;
    Ptr<ShapeDataInterface>     pShapeData;
    Ptr<MorphShapeData>         pMorphData;
    UPInt                       pad_68;
    RectF                       IdentityBounds;
    bool                        GradientMorph;
    bool                        Strokes;
};
template<class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
    enum DataStatus
    {
        Status_Clean,
        Status_StartLayer,
        Status_StartPath,
        Status_MoveTo,
        Status_EdgeTo,
        Status_EndPath,
        Status_EndShape
    };
public:
    ShapeDataFloatTempl(ContainerType* c, unsigned staringPos) :
        Status(Status_Clean),
        Fills(),
        Strokes(),
        Data(c),
        StartingPos(staringPos),
        StartX(0), StartY(0),
        LastX(0), LastY(0)
    {}
    unsigned AddFillStyle(const FillStyleType& fill)
    {
        Fills.PushBack(fill);
        return (unsigned)Fills.GetSize();
    }
    void StartLayer();
    void StartPath(unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle);
private:
    DataStatus                  Status;
    ArrayLH<FillStyleType>      Fills;
    ArrayLH<StrokeStyleType>    Strokes;
    ContainerType*              Data;
    unsigned                    StartingPos;
    float                       StartX, StartY;
    float                       LastX, LastY;
};
class ShapeDataFloat : public ShapeDataFloatTempl<Array<UByte> >
{
    typedef ShapeDataFloatTempl<Array<UByte> > BaseType;
public:
    ShapeDataFloat() : BaseType(&Container, 0) {}
private:
    Array<UByte> Container;
};
class ShapeDataFloatMP : public ShapeMeshProvider
{
public:
    ShapeDataFloatMP();
    unsigned AddFillStyle(const FillStyleType& fill) { return pData->AddFillStyle(fill); }
    void StartLayer()
    {
        pData->StartLayer();
    }
    void StartPath(unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle)
    {
        pData->StartPath(leftStyle, rightStyle, strokeStyle);
    }
    void RectanglePath(float x1, float y1, float x2, float y2);
    void CountLayers();
private:
    Ptr<ShapeDataFloat> pData;
};

class TreeCacheNode;
class RenderTarget;
class Fence;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;

class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
public:
    virtual void Execute() = 0;
};
class ThreadCommandQueue;
class DICommandQueue;

namespace ContextImpl {

class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RenderNotify;
struct EntryListAccessor;
struct EntryPage;
class Entry;

class Entry
{
protected:
    friend struct EntryListAccessor;
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    void AddRef() { RefCount++; }
    void Release() { if (--RefCount == 0) destroyHelper(); }
protected:
    void destroyHelper();
    EntryData* getWritableData(unsigned changeBits);
};
struct EntryListAccessor
{
};
typedef List2<Entry, EntryListAccessor> EntryList;

class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
    virtual ~EntryData();
    UInt16      Type;
    UInt16      Flags;
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    Context* pOwnedContext;
public:
    virtual ~ContextCaptureNotify();
    virtual void OnCapture() { }
};

struct EntryPageBase : public ListNode<EntryPageBase>
{
};
struct EntryPage : public EntryPageBase
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};

class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;

    template<class T>
    T*      CreateEntry()
    {
        EntryData* pdata = (EntryData*)pHeap->Alloc(sizeof(typename T::NodeData), 0);
        if (pdata)
            new (pdata) typename T::NodeData();
        return (T*)createEntryHelper(pdata);
    }

    void    SetDIChangesRequired() { DIChangesRequired = true; }

    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*     pRenderer;
    bool              MultiThreadedUse;
    bool              NextCaptureCalledInFrame;
    volatile bool     CaptureCalled;
    volatile bool     DIChangesRequired;
    Event* volatile   pShutdownEvent;
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
    ContextNode       RenderNode;
    List<void>        RTHandleList;
    Snapshot*         pSnapshots[SS_Total_States];
    UInt64            SnapshotFrameIds[SS_Total_States];
    UInt64            FinalizedFrameId;
private:
    Entry*      createEntryHelper(EntryData* pdata);
};

template <class C, class B>
class ContextData_ImplMixin : public B
{
public:
    ContextData_ImplMixin(Context::EntryData::EntryType type = Context::EntryData::ET_Base)
        : B(type) { }
};

} // namespace Scaleform::Render::ContextImpl

class TreeNode;
class TreeContainer;

class TreeNodeArray
{
public:
    struct ArrayData
    {
        int RefCount;
        UPInt Size;
        TreeNode* pNodes[2];
    };
    union {
        TreeNode* pNodes[2];
        UPInt pData[2];
    };
    TreeNodeArray() { pNodes[0] = pNodes[1] = 0; }
    bool hasArrayData() const { return (pData[0] & 1) != 0; }
    ArrayData* getArrayData() const { return (ArrayData*)(pData[0] & ~(UPInt)1); }
    TreeNode* GetAt(UPInt index) const
    {
        TreeNode* const* nodes;
        if (hasArrayData())
        {
            ArrayData* data = getArrayData();
            nodes = data->pNodes;
        }
        else
        {
            nodes = pNodes;
        }
        return nodes[index];
    }
};

class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        Matrix3F    M34;
        char        States[0x10];
        Cxform      Cx;
        float       AproxLocalBounds[4];
        float       AproxParentBounds[4];
        NodeData(ContextImpl::EntryData::EntryType type);
        bool  HasProjectionMatrix3D() const  { return (Flags & 0x1000) != 0; }
        bool  HasViewMatrix3D() const        { return (Flags & 0x0800) != 0; }
    };
public:
    inline NodeData* GetWritableData(unsigned cb)   { return (NodeData*)ContextImpl::Entry::getWritableData(cb); }

    TreeNode* Clone(Context* context) const;

    void            SetMatrix(const Matrix2F& m);
    void            SetVisible(bool visible);
    void            SetCxform(const Cxform& cx)
    {
        NodeData* pdata = GetWritableData(2);
        pdata->Cx = cx;
    }
    void            SetBlendMode(BlendMode mode);
};

class TreeContainer : public TreeNode
{
public:
    class NodeData : public TreeNode::NodeData
    {
    public:
        NodeData();
        TreeNodeArray Children;
        virtual ~NodeData();
    };
public:
    bool        Add(TreeNode* node);
};

class TreeRoot : public TreeContainer
{
public:
    class NodeData : public TreeContainer::NodeData
    {
    public:
        NodeData();
        Viewport VP;
        Color    BGColor;
    };
public:
    void SetViewport(const Viewport& vp);
};

class TreeShape : public TreeNode
{
public:
    class NodeData : public ContextImpl::ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
        typedef ContextImpl::ContextData_ImplMixin<NodeData, TreeNode::NodeData> BaseClass;
    public:
        NodeData() : BaseClass(ET_Shape), MorphRatio(0)
        {
        }
        Ptr<ShapeMeshProvider> pMeshProvider;
        float                  MorphRatio;
    };
    void SetShape(ShapeMeshProvider* pshape);
};

class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DICommandQueue;
    friend class DrawableImage;
public:
    Context*            GetControlContext() const { return pControlContext; }
    virtual void        OnCapture();
    Context*     RContext;
protected:
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
    ThreadCommandQueue* pRTCommandQueue;
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    void Draw(TreeNode* subtree,
              const Matrix2F& matrix, const Cxform& cform,
              BlendMode blendMode, const Rect<SInt32>* clipRect);
    void Draw(Image* source,
              const Matrix2F& matrix, const Cxform& cform,
              BlendMode blendMode, const Rect<SInt32>* clipRect,
              bool smoothing);
protected:
    template<class C>
    void addCommand(const C& cmd);
    void setViewProj3DHelper( TreeNode* subtree, TreeRoot* root );
public:
    virtual ImageSize     GetSize() const;
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    volatile unsigned           DrawableImageState;
    bool                        Transparent;
    Ptr<DICommandQueue>         pQueue;
    ImageData                   MappedData;
    Ptr<DrawableImage>          pCPUModifiedNext;
    Ptr<DrawableImage>          pGPUModifiedNext;
    Ptr<ImageBase>              pDelegateImage;
    Ptr<DrawableImageContext>   pContext;
    Ptr<RenderTarget>           pRT;
    Ptr<Fence>                  pFence;
};

enum DICommandType
{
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
    DICommandType_Count
};
struct DICommand
{
    friend class DICommandSet;
    enum RenderCaps
    {
        RC_CPU           = 0x01,
        RC_GPU           = 0x02,
        RC_GPUPreference = 0x04,
        RC_GPU_NoRT      = 0x08,
        RC_CPU_Return    = 0x10,
        RC_CPU_NoModify  = 0x20,
    };
    DICommand(DrawableImage* image = 0) : pImage(image) { }
    virtual ~DICommand() { }
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    bool             ExecuteSWOnAddCommand(DrawableImage* i) const;
protected:
    Ptr<DrawableImage> pImage;
};
template <class D, class B = DICommand>
struct DICommandImpl : public B
{
    DICommandImpl(DrawableImage* image) : B(image) { }
    virtual unsigned GetSize() const { return sizeof(D); }
};
struct DIQueuePage : public ListNode<DIQueuePage>, public NewOverrideBase<Stat_Default_Mem>
{
    enum { BufferSize = 512 - 16 };
};
class DICommandSet;
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand_NTS(const C& src)
    {
        void* buffer = allocCommandFromPage(sizeof(C), &QueueLock);
        if (buffer)
        {
            Construct(buffer, src);
            return true;
        }
        return false;
    }
    template<class C>
    bool AddCommand(const C& src)
    {
        return AddCommand_NTS(src);
    }
    void ExecuteCommandsAndWait();
protected:
    void*               allocCommandFromPage(unsigned size, Lock* locked);
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
struct DICommand_Draw : public DICommandImpl<DICommand_Draw>
{
    TreeRoot*     pRoot;
    Rect<SInt32>  ClipRect;
    bool          HasClipRect;

    DICommand_Draw(DrawableImage* image, TreeRoot* root, const Rect<SInt32>* clipRect)
        : DICommandImpl<DICommand_Draw>(image),
          pRoot(root), HasClipRect(clipRect ? true : false)
    {
        if (clipRect)
            ClipRect = *clipRect;
    }

    virtual DICommandType GetType() const { return DICommandType_Draw; }
    virtual unsigned GetCPUCaps() const { return 0; }
};

template<class C>
void DrawableImage::addCommand(const C& cmd)
{
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    if (cmd.ExecuteSWOnAddCommand(this))
        return;
    pQueue->AddCommand(cmd);
    if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
        pQueue->ExecuteCommandsAndWait();
}

// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp:760
void DrawableImage::Draw(Image* source,
                         const Matrix2F& matrix, const Cxform& cform,
                         BlendMode blendMode, const Rect<SInt32>* clipRect,
                         bool smoothing)
{
    if (!pContext || !pContext->RContext)
        return;

    Ptr<TreeRoot> root = *pContext->RContext->CreateEntry<TreeRoot>();
    if (!root)
        return;
    Ptr<TreeShape> childSubtree = *pContext->RContext->CreateEntry<TreeShape>();
    root->Add(childSubtree);

    FillStyleType fill;
    fill.Color  = 0;
    fill.pFill  = *new ComplexFill;
    fill.pFill->pImage = source;
    (void)smoothing;

    Ptr<ShapeDataFloatMP> rectData = *new ShapeDataFloatMP();
    rectData->AddFillStyle(fill);
    rectData->StartLayer();
    rectData->StartPath(1, 0, 0);
    rectData->RectanglePath(0, 0, (float)source->GetSize().Width, (float)source->GetSize().Height);
    rectData->CountLayers();
    childSubtree->SetShape(rectData);

    Rect<SInt32> clip = clipRect ? *clipRect : Rect<SInt32>(GetSize());
    Viewport vp(GetSize(), clip);

    root->SetViewport(vp);
    root->SetMatrix(matrix);
    childSubtree->SetMatrix(Render_Matrix2x4_Identity);
    childSubtree->SetCxform(cform);
    childSubtree->SetBlendMode(blendMode);

    root->AddRef();

    if (pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    pContext->OnCapture();

    addCommand(DICommand_Draw(this, root, clipRect));
}

}} // namespace Scaleform::Render
}   // namespace f4m_1422d8a90

// @f4 0x1422d8ed0
// Scaleform::Render::DrawableImage::Draw   render_drawableimage.cpp:719
namespace f4m_1422d8ee0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp, DrawableImage::Draw
// src: PC_PDB_2019 0x1422d8ee0

namespace Scaleform {
typedef size_t              UPInt;
typedef unsigned char       UInt8;
typedef unsigned char       UByte;
typedef unsigned short      UInt16;
typedef unsigned int        UInt32;
typedef unsigned __int64    UInt64;
typedef long                LONG;
typedef long                SInt32;
typedef __int64             LONG64;
typedef void*               ThreadId;
}

inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { (void)n; return ptr; }
inline void    operator delete     (void *ptr, void *ptr2)           { (void)ptr; (void)ptr2; }

namespace Scaleform {

struct AtomicOpsRawBase
{
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::ReleaseSync O_ReleaseSync;
    inline static void  Store_Release(volatile O_T* p, O_T val)  { O_ReleaseSync sync; (sync); *p = val; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<8> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_8ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static void  Store_Release(volatile C* p, C val)             { C2T_union u; u.c = val; Ops::Store_Release((PT)p, u.t); }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    volatile T  Value;
    explicit inline AtomicValueBase(T val)    { Ops::Store_Release(&Value, val); }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    explicit inline AtomicPtr(T* val) : AtomicValueBase<T*>(val)   { }
};
class Lock
{
};

enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
    Stat_DebugHUD_Mem,
    Stat_DebugTracker_Mem,
    Stat_StatBag_Mem,
};

class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
    inline RefCountNTSImplCore() : RefCount(1) { }
    virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
    void    AddRef();
    void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void    AddRef();
    void    Release();
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base { };
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat> { };

template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0) { }
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline Ptr(C &robj) : pObject(&robj) { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C& operator * ()  const         { return *pObject; }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};

template<int Stat>
class NewOverrideBase { };

class Waitable { };
class AcquireInterface { };
class MutexImpl;
class WaitConditionImpl;
class Mutex : public Waitable, public AcquireInterface
{
    MutexImpl*  pImpl;
public:
    Mutex(bool recursive = 1, bool multiWait = 0);
};
class WaitCondition
{
    WaitConditionImpl* pImpl;
public:
    WaitCondition() { }
};
class Event : public Waitable, public AcquireInterface
{
    Event*      pImpl;
public:
    Event(bool initiallySet = 0, bool multiWait = 0, bool manualReset = 0);
};

enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
    StatRender_MeshStaging_Mem,
    StatRender_RenderPipeline_Mem,
    StatRender_MeshCacheMgmt_Mem,
    StatRender_Context_Mem,
    StatRender_NodeData_Mem,
    StatRender_TreeCache_Mem,
    StatRender_TextureManager_Mem,
    StatRender_MatrixPool_Mem,
    StatRender_Text_Mem,
    StatRender_Font_Mem
};

template <class T>
inline T*  Construct(void *p)
{
    return ::new(p) T;
}
template <class T>
inline T*  Construct(void *p, const T& source)
{
    return ::new(p) T(source);
}

template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
public:
    List() { Root.pNext = (B*)&Root; Root.pPrev = (B*)&Root; }
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};

struct AllocInfo;
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    virtual void R0(); virtual void R1(); virtual void R2(); virtual void R3();
    virtual void R4(); virtual void R5(); virtual void R6(); virtual void R7();
    virtual void R8(); virtual void R9();
    virtual void* Alloc(UPInt size, const AllocInfo* pinfo);
};
}

namespace Scaleform { namespace Render {

class Color
{
public:
    union
    {
        UInt32  Raw;
    };
    inline Color() { Raw = 0; }
};

struct __declspec(align(16)) Cxform
{
    float M[2][4];
};

enum ImageFormat
{
    Image_None          = 0,
};

template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size()                      { }
    inline Size(const Size<T> &sz)     ;
    inline Size(T w, T h)              { SetSize(w, h); }
    inline void SetSize(T w, T h)      { Width = w; Height = h; }
    template<class S>
    inline operator Size<S>() const    { return Size<S>((S)Width, (S)Height); }
};
typedef Size<UInt32> ImageSize;

template <class T>
class Point
{
public:
    T   x, y;
};

template <class T>
class RectData
{
public:
    T   x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    inline Rect()                                          { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T>& r)                          { SetRect(r); }
    inline Rect(const Size<T>& sz)                         { SetRect(sz); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T left, T top, T right, T bottom)
    { x1 = left; y1 = top; x2 = right; y2 = bottom; }
    inline void SetRect(const Size<T>& sz)                 { SetRect(0, 0, sz.Width, sz.Height); }
    inline void SetRect(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
    inline const Rect<T>& operator = (const Rect<T>& r)
    { SetRect(r); return *this; }
    template<class S>
    inline operator Rect<S>() const                          { return Rect<S>((S)x1, (S)y1, (S)x2, (S)y2); }
};

template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    static Matrix2x4    Identity;
};
typedef Matrix2x4<float> Matrix2F;
extern const Matrix2F Render_Matrix2x4_Identity;
template <typename T>
class Matrix3x4Data
{
public:
    static const unsigned Rows = 3;
    T   M[Rows][4];
};
template <typename T>
class Matrix3x4 : public Matrix3x4Data<T>
{
};
typedef Matrix3x4<float> Matrix3F;

enum BlendMode
{
    Blend_None,
    Blend_Normal
};

class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;

    enum
    {
        View_IsRenderTexture    = 1,
    };

    Viewport()
    {
        BufferWidth = 0; BufferHeight = 0;
        Left = Top = 0; Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0; Flags = 0;
    }
    Viewport(Size<int> bufferSize, Rect<int> view, unsigned flags = 0)
    {
        BufferWidth = bufferSize.Width;
        BufferHeight = bufferSize.Height;
        Left = view.x1;
        Top = view.y1;
        Width = view.x2-view.x1;
        Height = view.y2-view.y1;
        Flags = flags;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
    }
};

struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
};
class Palette
{
public:
    void Release();
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    UByte       LevelCount;
    UInt16      RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
public:
    ImageData()
        : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
          pPlanes(&Plane0) { }
};

class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
public:
    Image(Texture* ptexture = 0, ImageUpdateSync* psync = 0)
        : pTexture(ptexture), pUpdateSync(psync), pInverseMatrix(0)
    {
        if (ptexture)
            ptexture->AddRef();
    }
    virtual ImageFormat     GetFormat() const = 0;
    virtual unsigned        GetUse() const = 0;
    virtual ImageSize       GetSize() const = 0;
};

class TreeCacheNode;
class RenderTarget;
class Fence;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;

class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
public:
    virtual void Execute() = 0;
};
class ThreadCommandQueue;
class DICommandQueue;

namespace ContextImpl {

class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RenderNotify;
struct EntryListAccessor;
struct EntryPage;
class Entry;

class Entry
{
protected:
    friend struct EntryListAccessor;
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    void AddRef() { RefCount++; }
    void Release() { if (--RefCount == 0) destroyHelper(); }
protected:
    void destroyHelper();
    EntryData* getWritableData(unsigned changeBits);
};
struct EntryListAccessor
{
};
typedef List2<Entry, EntryListAccessor> EntryList;

class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
    virtual ~EntryData();
    UInt16      Type;
    UInt16      Flags;
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    Context* pOwnedContext;
public:
    virtual ~ContextCaptureNotify();
    virtual void OnCapture() { }
};

struct EntryPageBase : public ListNode<EntryPageBase>
{
};
struct EntryPage : public EntryPageBase
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};

class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;

    template<class T>
    T*      CreateEntry()
    {
        EntryData* pdata = (EntryData*)pHeap->Alloc(sizeof(typename T::NodeData), 0);
        if (pdata)
            new (pdata) typename T::NodeData();
        return (T*)createEntryHelper(pdata);
    }

    void    SetDIChangesRequired() { DIChangesRequired = true; }

    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*     pRenderer;
    bool              MultiThreadedUse;
    bool              NextCaptureCalledInFrame;
    volatile bool     CaptureCalled;
    volatile bool     DIChangesRequired;
    Event* volatile   pShutdownEvent;
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
    ContextNode       RenderNode;
    List<void>        RTHandleList;
    Snapshot*         pSnapshots[SS_Total_States];
    UInt64            SnapshotFrameIds[SS_Total_States];
    UInt64            FinalizedFrameId;
private:
    Entry*      createEntryHelper(EntryData* pdata);
};

template <class C, class B>
class ContextData_ImplMixin : public B
{
public:
    ContextData_ImplMixin() { }
};

} // namespace Scaleform::Render::ContextImpl

class TreeNode;
class TreeContainer;

class TreeNodeArray
{
public:
    struct ArrayData
    {
        int RefCount;
        UPInt Size;
        TreeNode* pNodes[2];
    };
    union {
        TreeNode* pNodes[2];
        UPInt pData[2];
    };
    TreeNodeArray() { pNodes[0] = pNodes[1] = 0; }
    bool hasArrayData() const { return (pData[0] & 1) != 0; }
    ArrayData* getArrayData() const { return (ArrayData*)(pData[0] & ~(UPInt)1); }
    TreeNode* GetAt(UPInt index) const
    {
        TreeNode* const* nodes;
        if (hasArrayData())
        {
            ArrayData* data = getArrayData();
            nodes = data->pNodes;
        }
        else
        {
            nodes = pNodes;
        }
        return nodes[index];
    }
};

class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        Matrix3F    M34;
        char        States[0x10];
        Cxform      Cx;
        float       AproxLocalBounds[4];
        float       AproxParentBounds[4];
        NodeData(ContextImpl::EntryData::EntryType type);
        bool  HasProjectionMatrix3D() const  { return (Flags & 0x1000) != 0; }
        bool  HasViewMatrix3D() const        { return (Flags & 0x0800) != 0; }
    };
public:
    inline NodeData* GetWritableData(unsigned cb)   { return (NodeData*)ContextImpl::Entry::getWritableData(cb); }

    TreeNode* Clone(Context* context) const;

    void            SetMatrix(const Matrix2F& m);
    void            SetVisible(bool visible);
    void            SetCxform(const Cxform& cx)
    {
        NodeData* pdata = GetWritableData(2);
        pdata->Cx = cx;
    }
    void            SetBlendMode(BlendMode mode);
};

class TreeContainer : public TreeNode
{
public:
    class NodeData : public TreeNode::NodeData
    {
    public:
        NodeData();
        TreeNodeArray Children;
        virtual ~NodeData();
    };
public:
    bool        Add(TreeNode* node);
};

class TreeRoot : public TreeContainer
{
public:
    class NodeData : public TreeContainer::NodeData
    {
    public:
        NodeData();
        Viewport VP;
        Color    BGColor;
    };
public:
    void SetViewport(const Viewport& vp);
};

class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DICommandQueue;
    friend class DrawableImage;
public:
    Context*            GetControlContext() const { return pControlContext; }
    virtual void        OnCapture();
    Context*     RContext;
protected:
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
    ThreadCommandQueue* pRTCommandQueue;
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    void Draw(TreeNode* subtree,
              const Matrix2F& matrix, const Cxform& cform,
              BlendMode blendMode, const Rect<SInt32>* clipRect);
protected:
    template<class C>
    void addCommand(const C& cmd);
    void setViewProj3DHelper( TreeNode* subtree, TreeRoot* root );
public:
    virtual ImageSize     GetSize() const;
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    volatile unsigned           DrawableImageState;
    bool                        Transparent;
    Ptr<DICommandQueue>         pQueue;
    ImageData                   MappedData;
    Ptr<DrawableImage>          pCPUModifiedNext;
    Ptr<DrawableImage>          pGPUModifiedNext;
    Ptr<ImageBase>              pDelegateImage;
    Ptr<DrawableImageContext>   pContext;
    Ptr<RenderTarget>           pRT;
    Ptr<Fence>                  pFence;
};

enum DICommandType
{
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
    DICommandType_Count
};
struct DICommand
{
    friend class DICommandSet;
    enum RenderCaps
    {
        RC_CPU           = 0x01,
        RC_GPU           = 0x02,
        RC_GPUPreference = 0x04,
        RC_GPU_NoRT      = 0x08,
        RC_CPU_Return    = 0x10,
        RC_CPU_NoModify  = 0x20,
    };
    DICommand(DrawableImage* image = 0) : pImage(image) { }
    virtual ~DICommand() { }
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    bool             ExecuteSWOnAddCommand(DrawableImage* i) const;
protected:
    Ptr<DrawableImage> pImage;
};
template <class D, class B = DICommand>
struct DICommandImpl : public B
{
    DICommandImpl(DrawableImage* image) : B(image) { }
    virtual unsigned GetSize() const { return sizeof(D); }
};
struct DIQueuePage : public ListNode<DIQueuePage>, public NewOverrideBase<Stat_Default_Mem>
{
    enum { BufferSize = 512 - 16 };
};
class DICommandSet;
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand_NTS(const C& src)
    {
        void* buffer = allocCommandFromPage(sizeof(C), &QueueLock);
        if (buffer)
        {
            Construct(buffer, src);
            return true;
        }
        return false;
    }
    template<class C>
    bool AddCommand(const C& src)
    {
        return AddCommand_NTS(src);
    }
    void ExecuteCommandsAndWait();
protected:
    void*               allocCommandFromPage(unsigned size, Lock* locked);
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
struct DICommand_Draw : public DICommandImpl<DICommand_Draw>
{
    TreeRoot*     pRoot;
    Rect<SInt32>  ClipRect;
    bool          HasClipRect;

    DICommand_Draw(DrawableImage* image, TreeRoot* root, const Rect<SInt32>* clipRect)
        : DICommandImpl<DICommand_Draw>(image),
          pRoot(root), HasClipRect(clipRect ? true : false)
    {
        if (clipRect)
            ClipRect = *clipRect;
    }

    virtual DICommandType GetType() const { return DICommandType_Draw; }
    virtual unsigned GetCPUCaps() const { return 0; }
};

template<class C>
void DrawableImage::addCommand(const C& cmd)
{
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    if (cmd.ExecuteSWOnAddCommand(this))
        return;
    pQueue->AddCommand(cmd);
    if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
        pQueue->ExecuteCommandsAndWait();
}

void DrawableImage::Draw(TreeNode* subtree,
                         const Matrix2F& matrix, const Cxform& cform,
                         BlendMode blendMode, const Rect<SInt32>* clipRect)
{
    if (!pContext || !pContext->RContext)
        return;

    Ptr<TreeRoot> root = *pContext->RContext->CreateEntry<TreeRoot>();
    if (!root)
        return;
    Ptr<TreeNode> childSubtree = *subtree->Clone(pContext->RContext);
    root->Add(childSubtree);

    Rect<SInt32> clip = clipRect ? *clipRect : Rect<SInt32>(GetSize());
    Viewport vp(GetSize(), clip, Viewport::View_IsRenderTexture);

    root->SetViewport(vp);
    root->SetMatrix(matrix);

    setViewProj3DHelper(subtree, root);

    childSubtree->SetMatrix(Render_Matrix2x4_Identity);
    childSubtree->SetVisible(true);
    childSubtree->SetCxform(cform);
    childSubtree->SetBlendMode(blendMode);

    root->AddRef();

    if (pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    pContext->OnCapture();

    addCommand(DICommand_Draw(this, root, clipRect));
}

}} // namespace Scaleform::Render
}   // namespace f4m_1422d8ee0

// @f4 0x1422d97a0
// Scaleform::Render::DrawableImage::FillRect   render_drawableimage.cpp:810
namespace f4m_1422d97b0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp, DrawableImage::FillRect (and addCommand)
// src: PC_PDB_2019 0x1422d97b0
// Note: volatile is copied from the library's own declaration: DIChangesRequired (Render/Render_Context.h:839).

namespace Scaleform {

class Lock { public: char pad[0x28]; };

template<class T> class Ptr
{
public:
    T* pObject;
    Ptr() : pObject(0) {}
    Ptr(T* p) { if (p) p->AddRef(); pObject = p; }
    Ptr(const Ptr<T>& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

namespace Render {

template<class T> class RectData
{
public:
    T x1, y1, x2, y2;
};

template<class T> class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    inline Rect() { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T>& rc) { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
};

class Color
{
public:
    unsigned long Raw;
    Color(const Color& c) : Raw(c.Raw) {}
};

class DrawableImage;
struct DICommandContext;
struct DISourceImages;
struct ImageData;

enum DICommandType { DICommandType_FillRect = 0 };

struct DICommand
{
    enum RenderCaps { RC_CPU_Return = 0x10 };

    DICommand(DrawableImage* image = 0) : pImage(image) { }
    virtual ~DICommand() { }
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const = 0;
    virtual unsigned GetSourceImages(DISourceImages*) const { return 0; }
    bool Render_DICommand_ExecuteSWOnAddCommand(DrawableImage* i) const;
    virtual void ExecuteHW(DICommandContext&) const { }
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc = 0) const { }
    virtual void ExecuteDiscard() { }

protected:
    Ptr<DrawableImage> pImage;
};

template <class D, class B = DICommand>
struct DICommandImpl : public B
{
    DICommandImpl() {}
    DICommandImpl(DrawableImage* image) : B(image) { }
    virtual unsigned GetSize() const { return sizeof(D); }
};

struct DICommand_FillRect : public DICommandImpl<DICommand_FillRect>
{
    Rect<long> ApplyRect;
    Color      FillColor;

    DICommand_FillRect(DrawableImage* image, const Rect<long>& rect, Color color)
        : DICommandImpl<DICommand_FillRect>(image), ApplyRect(rect), FillColor(color)
    { }

    virtual DICommandType GetType() const { return DICommandType_FillRect; }
    virtual unsigned GetCPUCaps() const { return 1; }
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src = 0) const;
    virtual void ExecuteHW(DICommandContext& context) const;
};

class DICommandQueue
{
public:
    char   pad0[0x70];
    Lock   QueueLock;

    template<class C>
    bool AddCommand_NTS(const C& src)
    {
        void* buffer = allocCommandFromPage(sizeof(C), &QueueLock);
        if (buffer)
        {
            ::new(buffer) C(src);
            return true;
        }
        return false;
    }
    template<class C>
    bool AddCommand(const C& src) { return AddCommand_NTS(src); }

    void ExecuteCommandsAndWait();
protected:
    void* allocCommandFromPage(unsigned size, Lock* locked);
};

class ControlContext
{
public:
    char pad[0x93];
    volatile bool DIChangesRequired;
    void SetDIChangesRequired() { DIChangesRequired = true; }
};

class DrawableImageContext
{
public:
    char pad[0x148];
    ControlContext* pControlContext;
    ControlContext* GetControlContext() const { return pControlContext; }
};

class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
    char pad[0x48];
};

class DrawableImage : public Image
{
public:
    Ptr<DICommandQueue>        pQueue;
    char                       pad2[0xb0 - 0x58];
    Ptr<DrawableImageContext>  pContext;

    void FillRect(const Rect<long>& rect, Color color);
    template<class C> void addCommand(const C& cmd);
};

template<class C>
void DrawableImage::addCommand(const C& cmd)
{
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();

    if (cmd.Render_DICommand_ExecuteSWOnAddCommand(this))
        return;

    pQueue->AddCommand(cmd);

    if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
        pQueue->ExecuteCommandsAndWait();
}

void DrawableImage::FillRect(const Rect<long>& rect, Color color)
{
    addCommand(DICommand_FillRect(this, rect, color));
}

}}
}   // namespace f4m_1422d97b0

// @f4 0x1422d9f00
// Scaleform::Render::DrawableImage::GetPixels   render_drawableimage.cpp:853
namespace f4m_1422d9f10 {
// src: PC_PDB_2019 0x1422d9f10 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps are named by offset)
// Written after the Scaleform GFx 4.3 source (DrawableImage::GetPixels, addCommand), in our own words.
namespace Scaleform
{
    // src: PDB 1.10.155 (class template, the smart pointer: the constructor from a pointer and the copy
    // constructor count a reference)
    template <class Pointee>
    class Ptr
    {
    public:
        Ptr(Pointee* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
        Ptr(const Ptr<Pointee>& other)
        {
            if (other.pObject)
                other.pObject->AddRef();
            pObject = other.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        Pointee* operator->() const { return pObject; }
        operator Pointee*() const { return pObject; }

        Pointee* pObject;
    };

    // src: PDB 1.10.155 (class, member cs, the size 0x28)
    class Lock
    {
        unsigned char unknown000[0x28];
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template Size, written after the Scaleform GFx 4.3 source)
        template <class Element>
        class Size
        {
        public:
            Size() {}
            Size(Element width, Element height) { Width = width; Height = height; }
            Size(const Size<Element>& sz) { Width = sz.Width; Height = sz.Height; }

            Element Width;
            Element Height;
        };

        // src: PDB 1.10.155 (class template Rect on its RectData base, written after the Scaleform GFx 4.3 source)
        template <class Element>
        class RectData
        {
        public:
            Element x1, y1, x2, y2;
        };

        // src: PDB 1.10.155 (class template Rect, derived from RectData)
        template <class Element>
        class Rect : public RectData<Element>
        {
        public:
            using RectData<Element>::x1;
            using RectData<Element>::y1;
            using RectData<Element>::x2;
            using RectData<Element>::y2;

            Rect() { SetRect(0, 0, 0, 0); }
            Rect(const Rect<Element>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
            Rect(const Size<Element>& sz) { SetRect(0, 0, sz.Width, sz.Height); }
            Rect(Element left, Element top, Element right, Element bottom) { SetRect(left, top, right, bottom); }

            bool Contains(const Rect<Element>& r) const { return (x2 >= r.x2) && (y2 >= r.y2) && (x1 <= r.x1) && (y1 <= r.y1); }
            void SetRect(Element l, Element t, Element r, Element b) { x1 = l; y1 = t; x2 = r; y2 = b; }
        };

        class DIPixelProvider;
        class DrawableImage;
        class DICommandQueue;
        class DrawableImageContext;
        struct DICommandContext;
        struct DISourceImages;
        enum DICommandType
        {
            DICommandType_Unknown = 0
        };
        class ImageData;

        // src: PDB 1.10.155 (class: the fields used here; the virtual slots up to Release)
        class DrawableImage
        {
        public:
            virtual ~DrawableImage();
            virtual void AddRef();
            virtual void Release();

            bool GetPixels(DIPixelProvider& provider, const Rect<long>& sourceRect);

            unsigned char unknown008[0x34];
            Size<unsigned long> ISize;              // +0x3c
            unsigned char unknown044[0xc];
            Ptr<DICommandQueue> pQueue;             // +0x50
            unsigned char unknown058[0x58];
            Ptr<DrawableImageContext> pContext;     // +0xb0
            unsigned char unknown0b8[0x10];

        protected:
            template <class Command>
            void addCommand(const Command& cmd);
        };

        // src: PDB 1.10.155 (class: the first member of the reserve of command pages; named by offset)
        class DICommandQueue
        {
        public:
            template <class Command>
            bool AddCommand(const Command& command)
            {
                void* slot = allocCommandFromPage(sizeof(Command), &QueueLock);
                if (slot)
                {
                    ::new (slot) Command(command);
                    return true;
                }
                return false;
            }

            void ExecuteCommandsAndWait();

            unsigned char unknown000[0x70];
            Lock QueueLock;                         // +0x70

        protected:
            void* allocCommandFromPage(unsigned size, Lock* locked);
        };

        // src: PDB 1.10.155 (class, the render context: the flag is volatile in the PDB)
        namespace ContextImpl
        {
            // src: PDB 1.10.155 (class, the render context)
            class Context
            {
            public:
                void SetDIChangesRequired() { DIChangesRequired = true; }

                unsigned char unknown000[0x93];
                volatile bool DIChangesRequired;    // +0x93
            };
        }

        // src: PDB 1.10.155 (class, the drawable image context: its control context)
        class DrawableImageContext
        {
        public:
            ContextImpl::Context* GetControlContext() const { return pControlContext; }

            unsigned char unknown000[0x148];
            ContextImpl::Context* pControlContext;
        };

        // src: PDB 1.10.155 (struct, the base of the queued commands)
        struct DICommand
        {
            enum RenderCaps
            {
                RC_CPU_Return = 0x10
            };

            explicit DICommand(DrawableImage* image) : pImage(image) {}
            virtual ~DICommand() {}
            virtual DICommandType GetType() const = 0;
            virtual unsigned GetCPUCaps() const = 0;
            virtual unsigned GetRenderCaps() const;
            virtual unsigned GetSize() const = 0;
            virtual unsigned GetSourceImages(DISourceImages* images) const;
            virtual void ExecuteHW(DICommandContext& context) const;
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** sources) const;
            virtual void ExecuteDiscard();

            bool ExecuteSWOnAddCommand(DrawableImage* image) const;

            Ptr<DrawableImage> pImage;
        };

        // src: PDB 1.10.155 (struct template, the size slot of each command)
        template <class Self, class Parent>
        struct DICommandImpl : public Parent
        {
            DICommandImpl(DrawableImage* image) : Parent(image) {}
            virtual unsigned GetSize() const { return sizeof(Self); }
        };

        // src: PDB 1.10.155 (struct, members SourceRect, Provider, Result)
        struct DICommand_GetPixels : public DICommandImpl<DICommand_GetPixels, DICommand>
        {
            DICommand_GetPixels(DrawableImage* image, Rect<long> srcRect, DIPixelProvider& provider, bool* result)
                : DICommandImpl<DICommand_GetPixels, DICommand>(image), SourceRect(srcRect), Provider(provider),
                  Result(result)
            {
            }
            virtual DICommandType GetType() const;
            virtual unsigned GetCPUCaps() const;
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** sources) const;

            Rect<long> SourceRect;
            DIPixelProvider& Provider;
            bool* Result;
        };

        template <class Command>
        void DrawableImage::addCommand(const Command& cmd)
        {
            if (pContext && pContext->GetControlContext())
                pContext->GetControlContext()->SetDIChangesRequired();

            if (cmd.ExecuteSWOnAddCommand(this))
                return;

            pQueue->AddCommand(cmd);

            if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
                pQueue->ExecuteCommandsAndWait();
        }

        // src: PC_PDB_2019 0x1422d9f10
        bool DrawableImage::GetPixels(DIPixelProvider& provider, const Rect<long>& sourceRect)
        {
            if (!Rect<long>(Size<long>(ISize.Width, ISize.Height)).Contains(sourceRect))
                return false;

            bool result;
            DICommand_GetPixels cmd(this, sourceRect, provider, &result);
            addCommand(cmd);

            return result;
        }
    }
}
}   // namespace f4m_1422d9f10

// @f4 0x1422da6a0
// Scaleform::Render::DrawableImage::Histogram   render_drawableimage.cpp:870
namespace f4m_1422da6b0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: DIChangesRequired (Render/Render_Context.h:839).
// src: PC_PDB_2019 0x1422da6b0
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class C>
class AtomicOps
{
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
class Lock
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
    template<class S>
    inline operator Size<S>() const            { return Size<S>((S)Width, (S)Height); }
};
template <class T>
class Point
{
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline Rect(const Size<T> &sz)                         { SetRect(sz); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Size<T> &sz)                       { SetRect(0, 0, sz.Width, sz.Height); }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
template <class T>
inline T*  Construct(void *p, const T& source)
{
    return ::new(p) T(source);
}
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual bool    CanAcquire();
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
protected:
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
    };
    HandlerArray*      pHandlers;
};
class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;
    MutexImpl  *pImpl;
};
class WaitCondition
{
};
class Event : public Waitable, public AcquireInterface
{
};
typedef void* ThreadId;
}
namespace Scaleform { namespace Render {
class ThreadCommandQueue
{
};
}}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
};
class Palette
{
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UInt16      RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
public:
    enum ImageType
    {
        Type_ImageBase,
        Type_Image,
        Type_RawImage,
        Type_GradientImage,
        Type_TextureImage,
        Type_SubImage,
        Type_DrawableImage,
        Type_Other
    };
    virtual ImageType       GetImageType() const  ;
    virtual ImageFormat     GetFormat() const   = 0;
    virtual ImageSize       GetSize() const     = 0;
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
}}
namespace Scaleform { namespace Render {
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RTHandle
{
    friend class Context;
    struct HandleData : public RefCountBase<HandleData, StatRender_Context_Mem>,
                        public ListNode<HandleData>
    {
    };
};
class Entry
{
protected:
    friend struct EntryListAccessor;
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
};
typedef List2<Entry, EntryListAccessor> EntryList;
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
};
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    Context* pOwnedContext;
public:
    virtual ~ContextCaptureNotify();
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
struct EntryPage : public EntryPageBase
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};
class Context
{
public:
    void    SetDIChangesRequired() { DIChangesRequired = true; }
private:
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool            MultiThreadedUse;
    bool            NextCaptureCalledInFrame;
    bool   CaptureCalled;
    volatile bool   DIChangesRequired;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
};
}}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DICommandQueue;
public:
    Context*            GetControlContext() const { return pControlContext; }
protected:
    Context*     RContext;
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    void        Histogram(Rect<SInt32>* rect, unsigned colors[4][256]);
protected:
    template<class C>
    void addCommand(const C& cmd);
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    unsigned           DrawableImageState;
    bool                        Transparent;
    Ptr<DICommandQueue>         pQueue;
    ImageData                   MappedData;
    Ptr<DrawableImage>          pCPUModifiedNext;
    Ptr<DrawableImage>          pGPUModifiedNext;
    Ptr<ImageBase>              pDelegateImage;
    Ptr<DrawableImageContext>   pContext;
};
}}
namespace Scaleform { namespace Render {
enum DICommandType
{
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
    DICommandType_Count
};
struct DICommand
{
    friend class DICommandSet;
    enum RenderCaps
    {
        RC_CPU           = 0x01,
        RC_GPU           = 0x02,
        RC_GPUPreference = 0x04,
        RC_GPU_NoRT      = 0x08,
        RC_CPU_Return    = 0x10,
        RC_CPU_NoModify  = 0x20,
    };
    DICommand(DrawableImage* image = 0) : pImage(image) { }
    virtual ~DICommand() { }
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    bool             ExecuteSWOnAddCommand(DrawableImage* i) const;
protected:
    Ptr<DrawableImage> pImage;
};
template <class D, class B = DICommand>
struct DICommandImpl : public B
{
    DICommandImpl(DrawableImage* image) : B(image) { }
};
struct DIQueuePage : public ListNode<DIQueuePage>, public NewOverrideBase<Stat_Default_Mem>
{
    enum { BufferSize = 512 - 16 };
};
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand_NTS(const C& src)
    {
        typedef char assertion_failed___FILE___298[2*!!(sizeof(C) < DIQueuePage::BufferSize)-1] ;;
        void* buffer = allocCommandFromPage(sizeof(C), &QueueLock);
        if (buffer)
        {
            Construct(buffer, src);
            return true;
        }
        return false;
    }
    template<class C>
    bool AddCommand(const C& src)
    {
        return AddCommand_NTS(src);
    }
    void ExecuteCommandsAndWait();
protected:
    void*           allocCommandFromPage(unsigned size, Lock* locked);
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
struct DICommand_Histogram : public DICommandImpl<DICommand_Histogram>
{
    Rect<SInt32>        SourceRect;
    mutable unsigned*   Result;
    DICommand_Histogram(DrawableImage* image, Rect<SInt32> srcRect, unsigned* result)
        : DICommandImpl<DICommand_Histogram>(image), SourceRect(srcRect), Result(result)
    {
    }
    virtual DICommandType GetType() const ;
    virtual unsigned GetCPUCaps() const ;
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
template<class C>
void DrawableImage::addCommand(const C& cmd)
{
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    if (cmd.ExecuteSWOnAddCommand(this))
        return;
    pQueue->AddCommand(cmd);
    if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
        pQueue->ExecuteCommandsAndWait();
}
void DrawableImage::Histogram(Rect<SInt32>* rect, unsigned colors[4][256])
{
    for ( unsigned i = 0; i <4; ++i )
        memset(colors[i], 0, sizeof(colors[i]));
    Rect<SInt32> hrect;
    if ( rect )
        hrect = *rect;
    else
        hrect = Rect<SInt32>(GetSize());
    DICommand_Histogram cmd(this, hrect, (unsigned*)colors);
    addCommand(cmd);
}
}}
}   // namespace f4m_1422da6b0

// @f4 0x1422da840
// Scaleform::Render::DrawableImage::HitTest   render_drawableimage.cpp:890
namespace f4m_1422da850 {
extern "C" {
extern void* DAT_142ee6ad0[];
bool __fastcall Render_DICommand_ExecuteSWOnAddCommand(const void* cmd, void* img);
void* __fastcall Render_DICommandQueue_allocCommandFromPage(void* queue, size_t size, void* queueField);
void __fastcall Render_DICommandQueue_ExecuteCommandsAndWait(void* queue);
extern void* DAT_142ee7530[];
void __fastcall Render_DICommand_HitTest_ctor(void* dst, const void* src);
}

struct Size_1422da850 {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted_1422da850 {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size_1422da850 GetSize() const = 0;
};

struct Rect_1422da850 {
    int32_t v[4];
    __forceinline Rect_1422da850() {}
    __forceinline Rect_1422da850(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422da850(const Size_1422da850& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422da850(const Rect_1422da850& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
    __forceinline Rect_1422da850& operator=(const Rect_1422da850& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); return *this; }
};

struct Point_1422da850 {
    int32_t x;
    int32_t y;
    __forceinline Point_1422da850() {}
    __forceinline Point_1422da850(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point_1422da850(const Point_1422da850& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify_1422da850 {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context_1422da850 {
    uint8_t pad00[0x148];
    ContextNotify_1422da850* notify;
};

struct DrawableImage_1422da850 : public RefCounted_1422da850 {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context_1422da850* pContext;
};

struct Ptr_1422da850 {
    RefCounted_1422da850* p;
    __forceinline Ptr_1422da850(RefCounted_1422da850* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr_1422da850(const Ptr_1422da850& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr_1422da850() {
        if (p) p->Release();
    }
};

struct DICommand_1422da850 {
    void** vtable;
    Ptr_1422da850 pImage;
    __forceinline DICommand_1422da850(DrawableImage_1422da850* img) : vtable(DAT_142ee6ad0), pImage(img) {}
    __forceinline DICommand_1422da850(const DICommand_1422da850& o) : vtable(DAT_142ee6ad0), pImage(o.pImage) {}
    __forceinline ~DICommand_1422da850() { vtable = DAT_142ee6ad0; }
};

struct DICommand_HitTestBase_1422da850 : public DICommand_1422da850 {
    __forceinline DICommand_HitTestBase_1422da850(DrawableImage_1422da850* img) : DICommand_1422da850(img) {
        vtable = DAT_142ee7530;
    }
};

struct DICommand_HitTest_1422da850 : public DICommand_HitTestBase_1422da850 {
    Ptr_1422da850 pSecondImage;
    Rect_1422da850 SecondArea;
    Point_1422da850 FirstPoint;
    Point_1422da850 SecondPoint;
    uint32_t FirstAlpha;
    uint32_t SecondAlpha;
    bool* pResult;

    __forceinline DICommand_HitTest_1422da850(DrawableImage_1422da850* img, const Point_1422da850& p1,
                                          const Rect_1422da850& secondRect, uint32_t a1, bool* pRes)
        : DICommand_HitTestBase_1422da850(img),
          pSecondImage(0),
          SecondArea(secondRect),
          FirstPoint(p1),
          SecondPoint(),
          FirstAlpha(a1),
          SecondAlpha(0),
          pResult(pRes) {}
};

// Queues or executes a HitTest drawable image command against a rectangle and alpha threshold.
// src: PC_PDB_2019 0x1422da850
bool HitTest_1422da850(DrawableImage_1422da850* self, const Point_1422da850& firstPt, Rect_1422da850& secondRect, uint32_t firstAlpha) {
    bool result;
    DICommand_HitTest_1422da850 cmd(self, firstPt, secondRect, firstAlpha, &result);
    if (self->pContext && self->pContext->notify) {
        self->pContext->notify->flag93 = 1;
    }
    if (!Render_DICommand_ExecuteSWOnAddCommand(&cmd, self)) {
        void* mem = Render_DICommandQueue_allocCommandFromPage(self->pCmdQueue, sizeof(DICommand_HitTest_1422da850), self->pCmdQueue + 0x70);
        if (mem) {
            Render_DICommand_HitTest_ctor(mem, &cmd);
        }
        typedef uint8_t (__fastcall *GetCapsFn)(const void*);
        if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
            Render_DICommandQueue_ExecuteCommandsAndWait(self->pCmdQueue);
        }
    }
    return result;
}
}   // namespace f4m_1422da850

// @f4 0x1422da9a0
// Scaleform::Render::DrawableImage::HitTest   render_drawableimage.cpp:903
namespace f4m_1422da9b0 {
extern "C" {
extern void* DAT_142ee6ad0[];
bool __fastcall Render_DICommand_ExecuteSWOnAddCommand(const void* cmd, void* img);
void* __fastcall Render_DICommandQueue_allocCommandFromPage(void* queue, size_t size, void* queueField);
void __fastcall Render_DICommandQueue_ExecuteCommandsAndWait(void* queue);
extern void* DAT_142ee7530[];
void __fastcall Render_DICommand_HitTest_ctor(void* dst, const void* src);
}

struct Size_1422da9b0 {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted_1422da9b0 {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size_1422da9b0 GetSize() const = 0;
};

struct Rect_1422da9b0 {
    int32_t v[4];
    __forceinline Rect_1422da9b0() {}
    __forceinline Rect_1422da9b0(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422da9b0(const Size_1422da9b0& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422da9b0(const Rect_1422da9b0& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
    __forceinline Rect_1422da9b0& operator=(const Rect_1422da9b0& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); return *this; }
};

struct Point_1422da9b0 {
    int32_t x;
    int32_t y;
    __forceinline Point_1422da9b0() : x(0), y(0) {}
    __forceinline Point_1422da9b0(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point_1422da9b0(const Point_1422da9b0& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify_1422da9b0 {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context_1422da9b0 {
    uint8_t pad00[0x148];
    ContextNotify_1422da9b0* notify;
};

struct DrawableImage_1422da9b0 : public RefCounted_1422da9b0 {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context_1422da9b0* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->notify) {
            pContext->notify->flag93 = 1;
        }
        if (!Render_DICommand_ExecuteSWOnAddCommand(&cmd, this)) {
            void* mem = Render_DICommandQueue_allocCommandFromPage(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                Render_DICommandQueue_ExecuteCommandsAndWait(pCmdQueue);
            }
        }
    }
};

struct Ptr_1422da9b0 {
    RefCounted_1422da9b0* p;
    __forceinline Ptr_1422da9b0(RefCounted_1422da9b0* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr_1422da9b0(const Ptr_1422da9b0& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr_1422da9b0() {
        if (p) p->Release();
    }
};

struct DICommand_1422da9b0 {
    void** vtable;
    Ptr_1422da9b0 pImage;
    __forceinline DICommand_1422da9b0(DrawableImage_1422da9b0* img) : vtable(DAT_142ee6ad0), pImage(img) {}
    __forceinline DICommand_1422da9b0(const DICommand_1422da9b0& o) : vtable(DAT_142ee6ad0), pImage(o.pImage) {}
    __forceinline ~DICommand_1422da9b0() { vtable = DAT_142ee6ad0; }
};

struct DICommand_HitTestBase_1422da9b0 : public DICommand_1422da9b0 {
    __forceinline DICommand_HitTestBase_1422da9b0(DrawableImage_1422da9b0* img) : DICommand_1422da9b0(img) {
        vtable = DAT_142ee7530;
    }
};

struct DICommand_HitTest_1422da9b0 : public DICommand_HitTestBase_1422da9b0 {
    Ptr_1422da9b0 pSecondImage;
    Rect_1422da9b0 RectPad;
    Point_1422da9b0 FirstPoint;
    Point_1422da9b0 SecondPoint;
    uint32_t FirstAlpha;
    uint32_t SecondAlpha;
    bool* pResult;

    __forceinline DICommand_HitTest_1422da9b0(DrawableImage_1422da9b0* img, RefCounted_1422da9b0* secondImg,
                                        const Point_1422da9b0& p1, const Point_1422da9b0& p2,
                                        uint32_t a1, uint32_t a2, bool* pRes)
        : DICommand_HitTestBase_1422da9b0(img),
          pSecondImage(secondImg),
          RectPad(0, 0, 0, 0),
          FirstPoint(p1), SecondPoint(p2),
          FirstAlpha(a1), SecondAlpha(a2), pResult(pRes) {}
};

// Queues or executes a HitTest drawable image command against another image and returns the hit result.
// src: PC_PDB_2019 0x1422da9b0
bool HitTest_1422da9b0(DrawableImage_1422da9b0* self, RefCounted_1422da9b0* secondImg,
                 const Point_1422da9b0& firstPt, const Point_1422da9b0& secondPt,
                 uint32_t firstAlpha, uint32_t secondAlpha) {
    bool result;
    DICommand_HitTest_1422da9b0 cmd(self, secondImg, firstPt, secondPt, firstAlpha, secondAlpha, &result);
    if (self->pContext && self->pContext->notify) {
        self->pContext->notify->flag93 = 1;
    }
    if (!Render_DICommand_ExecuteSWOnAddCommand(&cmd, self)) {
        void* mem = Render_DICommandQueue_allocCommandFromPage(self->pCmdQueue, sizeof(DICommand_HitTest_1422da9b0), self->pCmdQueue + 0x70);
        if (mem) {
            Render_DICommand_HitTest_ctor(mem, &cmd);
        }
        typedef uint8_t (__fastcall *GetCapsFn)(const void*);
        if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
            Render_DICommandQueue_ExecuteCommandsAndWait(self->pCmdQueue);
        }
    }
    return result;
}
}   // namespace f4m_1422da9b0

// @f4 0x1422dad30
// Scaleform::Render::DrawableImage::Merge   render_drawableimage.cpp:917
namespace f4m_1422dad40 {
extern "C" {
extern void* DAT_142ee6ad0[];
extern void* DAT_142ee6c60[];
extern void* DAT_142ee75e0[];
bool __fastcall Render_DICommand_ExecuteSWOnAddCommand(const void* cmd, void* img);
void* __fastcall Render_DICommandQueue_allocCommandFromPage(void* queue, size_t size, void* queueField);
void __fastcall Render_DICommandQueue_ExecuteCommandsAndWait(void* queue);

}

struct Size_1422dad40 {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted_1422dad40 {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size_1422dad40 GetSize() const = 0;
};

struct Rect_1422dad40 {
    int32_t v[4];
    __forceinline Rect_1422dad40() {}
    __forceinline Rect_1422dad40(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422dad40(const Size_1422dad40& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422dad40(const Rect_1422dad40& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
};

struct Point_1422dad40 {
    int32_t x;
    int32_t y;
    __forceinline Point_1422dad40(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point_1422dad40(const Point_1422dad40& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify_1422dad40 {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context_1422dad40 {
    uint8_t pad00[0x148];
    ContextNotify_1422dad40* notify;
};

struct DrawableImage_1422dad40 : public RefCounted_1422dad40 {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context_1422dad40* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->notify) {
            pContext->notify->flag93 = 1;
        }
        if (!Render_DICommand_ExecuteSWOnAddCommand(&cmd, this)) {
            void* mem = Render_DICommandQueue_allocCommandFromPage(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                Render_DICommandQueue_ExecuteCommandsAndWait(pCmdQueue);
            }
        }
    }

    // Queues or executes a Merge drawable image command blending channel multipliers from a source image.
    // src: PC_PDB_2019 0x1422dad40
    void Merge(DrawableImage_1422dad40* src, const Rect_1422dad40& srcRect, const Point_1422dad40& dstPt, uint32_t rmul, uint32_t gmul, uint32_t bmul, uint32_t amul);
};

struct Ptr_1422dad40 {
    DrawableImage_1422dad40* p;
    __forceinline Ptr_1422dad40(DrawableImage_1422dad40* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr_1422dad40(const Ptr_1422dad40& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr_1422dad40() {
        if (p) p->Release();
    }
};

struct DICommand_1422dad40 {
    void** vtable;
    Ptr_1422dad40 pImage;
    __forceinline DICommand_1422dad40(DrawableImage_1422dad40* img) : vtable(DAT_142ee6ad0), pImage(img) {}
    __forceinline DICommand_1422dad40(const DICommand_1422dad40& o) : vtable(DAT_142ee6ad0), pImage(o.pImage) {}
    __forceinline ~DICommand_1422dad40() { vtable = DAT_142ee6ad0; }
};

struct DICommand_SourceRectBase_1422dad40 : public DICommand_1422dad40 {
    __forceinline DICommand_SourceRectBase_1422dad40(DrawableImage_1422dad40* img) : DICommand_1422dad40(img) {
        vtable = DAT_142ee6c60;
    }
    __forceinline DICommand_SourceRectBase_1422dad40(const DICommand_SourceRectBase_1422dad40& o) : DICommand_1422dad40(o) {
        vtable = DAT_142ee6c60;
    }
};

struct DICommand_SourceRect_1422dad40 : public DICommand_SourceRectBase_1422dad40 {
    Ptr_1422dad40 pSource;
    Rect_1422dad40 SourceRect;
    Point_1422dad40 DestPoint;
    __forceinline DICommand_SourceRect_1422dad40(DrawableImage_1422dad40* img, DrawableImage_1422dad40* src,
                                           const Rect_1422dad40& r, const Point_1422dad40& pt)
        : DICommand_SourceRectBase_1422dad40(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect_1422dad40(const DICommand_SourceRect_1422dad40& o)
        : DICommand_SourceRectBase_1422dad40(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase_1422dad40 : public DICommand_SourceRect_1422dad40 {
    __forceinline DICommand_DerivedBase_1422dad40(DrawableImage_1422dad40* img, DrawableImage_1422dad40* src,
                                            const Rect_1422dad40& r, const Point_1422dad40& pt)
        : DICommand_SourceRect_1422dad40(img, src, r, pt) {
        vtable = DAT_142ee75e0;
    }
    __forceinline DICommand_DerivedBase_1422dad40(const DICommand_DerivedBase_1422dad40& o)
        : DICommand_SourceRect_1422dad40(o) {
        vtable = DAT_142ee75e0;
    }
};

struct DICommand_Merge_1422dad40 : public DICommand_DerivedBase_1422dad40 {
    uint32_t RedMultiplier;
    uint32_t GreenMultiplier;
    uint32_t BlueMultiplier;
    uint32_t AlphaMultiplier;

    __forceinline DICommand_Merge_1422dad40(DrawableImage_1422dad40* img, DrawableImage_1422dad40* src,
                                      const Rect_1422dad40& r, const Point_1422dad40& pt,
                                      uint32_t rm, uint32_t gm, uint32_t bm, uint32_t am)
        : DICommand_DerivedBase_1422dad40(img, src, r, pt),
          RedMultiplier(rm), GreenMultiplier(gm), BlueMultiplier(bm), AlphaMultiplier(am) {}
    __forceinline DICommand_Merge_1422dad40(const DICommand_Merge_1422dad40& o)
        : DICommand_DerivedBase_1422dad40(o),
          RedMultiplier(o.RedMultiplier), GreenMultiplier(o.GreenMultiplier),
          BlueMultiplier(o.BlueMultiplier), AlphaMultiplier(o.AlphaMultiplier) {}
};

void DrawableImage_1422dad40::Merge(DrawableImage_1422dad40* src, const Rect_1422dad40& srcRect, const Point_1422dad40& dstPt,
                              uint32_t rmul, uint32_t gmul, uint32_t bmul, uint32_t amul) {
    addCommand(DICommand_Merge_1422dad40(this, src, srcRect, dstPt, rmul, gmul, bmul, amul));
}
}   // namespace f4m_1422dad40

// @f4 0x1422db240
// Scaleform::Render::DrawableImage::PerlinNoise   render_drawableimage.cpp:941
namespace f4m_1422db250 {
namespace Scaleform
{
class Lock;
template <class T>
class Ptr
{
public:
    Ptr(T* ptr)
    {
        if (ptr)
            ptr->AddRef();
        pObject = ptr;
    }

    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

namespace Render
{
class DrawableImage;
class DICommandQueue;
class ImageBase;
class DrawableImageContext;
class RenderTarget;
class Fence;
class Texture;
class ImageUpdateSync;
class Palette;

enum ImageFormat { Image_None };
template <class T>
struct Size
{
    T Width;
    T Height;
};

// src: PC_PDB_2019 0x14213acf0
struct ImagePlane
{
    unsigned long Width;
    unsigned long Height;
    size_t Pitch;
    size_t DataSize;
    unsigned char* pData;
};

class ImageData
{
    ImageFormat Format;
    unsigned int Use;
    unsigned int Flags;
    unsigned int LevelCount;
    ImagePlane* pPlanes;
    Palette* pPalette;
    ImagePlane Plane0;
};

class Image
{
public:
    virtual ~Image();
    virtual void AddRef() throw();
    virtual void Release() throw();

private:
    unsigned int RefCount;
    Texture* pTexture;
    ImageUpdateSync* pUpdateSync;
    ImageBase* pImageSource;
};

namespace ContextImpl
{
class Context
{
public:
    std::aligned_storage<0x93, 1>::type CaptureState;
    bool DrawableImageChanges;
};
}

class DrawableImageContext
{
public:
    std::aligned_storage<0x148, 8>::type CaptureState;
    ContextImpl::Context* pControlContext;
};

class DICommandQueue
{
    friend class DrawableImage;

public:
    void ExecuteCommandsAndWait() throw();

protected:
    void* allocCommandFromPage(unsigned int size, Lock* lock) throw();

private:
    std::aligned_storage<0x70, 8>::type QueueState;
    Lock* QueueLockStorage;
};

class DrawableImage : public Image
{
public:
    void PerlinNoise(float frequencyX, float frequencyY, unsigned int numOctaves,
                     unsigned int randomSeed, bool stitch, bool fractal,
                     unsigned int channelMask, bool grayScale, float* offsets,
                     unsigned int offsetCount);

private:
    DrawableImage* pPrev;
    DrawableImage* pNext;
    ImageFormat Format;
    Size<unsigned long> ISize;
    volatile unsigned int DrawableImageState;
    bool Transparent;
    Ptr<DICommandQueue> pQueue;
    ImageData MappedData;
    Ptr<DrawableImage> pCPUModifiedNext;
    Ptr<DrawableImage> pGPUModifiedNext;
    Ptr<ImageBase> pDelegateImage;
    Ptr<DrawableImageContext> pContext;
    Ptr<RenderTarget> pRT;
    Ptr<Fence> pFence;
};

enum DICommandType { DICommandType_None };

struct DICommand;
struct DICommandVTable
{
    void* (*Destroy)(DICommand*, unsigned int);
    DICommandType (*GetType)(const DICommand*);
    unsigned int (*GetSize)(const DICommand*);
    unsigned int (*GetCPUCaps)(const DICommand*);
};

extern "C" const DICommandVTable DAT_142ee6ad0;
extern "C" const DICommandVTable DAT_142ee77f0;

struct DICommand
{
    DICommand(DrawableImage* image) : pVTable(&DAT_142ee6ad0), pImage(image) {}
    bool ExecuteSWOnAddCommand(DrawableImage* image) const throw();

    ~DICommand()
    {
        pVTable = &DAT_142ee6ad0;
    }

    enum { CPUCaps_Synchronous = 0x10 };
    const DICommandVTable* pVTable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_PerlinNoise : DICommand
{
    DICommand_PerlinNoise(DrawableImage* image, float frequencyX, float frequencyY,
                          unsigned int numOctaves, unsigned int randomSeed, bool stitch,
                          bool fractal, unsigned int channelMask, bool grayScale,
                          float* offsets, unsigned int offsetCount)
        : DICommand(image)
    {
        pVTable = &DAT_142ee77f0;
        FrequencyX = frequencyX;
        FrequencyY = frequencyY;
        NumOctaves = numOctaves;
        RandomSeed = randomSeed;
        Stitch = stitch;
        Fractal = fractal;
        ChannelMask = channelMask;
        GrayScale = grayScale;
        OffsetCount = offsetCount < MaxOffsets ? offsetCount : MaxOffsets;
        if (offsetCount)
            memcpy(Offsets, offsets, sizeof(*offsets) * offsetCount);
    }

    enum { MaxOffsets = 16 };
    float FrequencyX;
    float FrequencyY;
    unsigned int NumOctaves;
    unsigned int RandomSeed;
    bool Stitch;
    bool Fractal;
    unsigned int ChannelMask;
    bool GrayScale;
    float Offsets[MaxOffsets * 2];
    unsigned int OffsetCount;
};

extern "C" void Render_DICommand_PerlinNoise_ctor(void* storage, const DICommand_PerlinNoise& command);

// src: PC_PDB_2019 0x1422db250
void DrawableImage::PerlinNoise(float frequencyX, float frequencyY, unsigned int numOctaves,
                                unsigned int randomSeed, bool stitch, bool fractal,
                                unsigned int channelMask, bool grayScale, float* offsets,
                                unsigned int offsetCount)
{
    DICommand_PerlinNoise command(this, frequencyX, frequencyY, numOctaves, randomSeed, stitch,
                                  fractal, channelMask, grayScale, offsets, offsetCount);
    DrawableImageContext* context = pContext.GetPtr();
    if (context)
    {
        ContextImpl::Context* controlContext = context->pControlContext;
        if (controlContext)
            controlContext->DrawableImageChanges = true;
    }

    if (!command.ExecuteSWOnAddCommand(this))
    {
        DICommandQueue* queue = pQueue.GetPtr();
        void* storage = queue->allocCommandFromPage(sizeof(command),
                                                    reinterpret_cast<Lock*>(&queue->QueueLockStorage));
        if (storage)
            Render_DICommand_PerlinNoise_ctor(storage, command);
        const DICommand& queuedCommand = command;
        if (queuedCommand.pVTable->GetCPUCaps(&queuedCommand) & DICommand::CPUCaps_Synchronous)
            pQueue->ExecuteCommandsAndWait();
    }
}
}
}
}   // namespace f4m_1422db250

// @f4 0x1422dba00
// Scaleform::Render::DrawableImage::Scroll   render_drawableimage.cpp:960
namespace f4m_1422dba10 {
extern "C" {
extern void* DAT_142ee6ad0[];
extern void* DAT_142ee6c60[];
extern void* DAT_142ee7a80[];
bool __fastcall Render_DICommand_ExecuteSWOnAddCommand(const void* cmd, void* img);
void* __fastcall Render_DICommandQueue_allocCommandFromPage(void* queue, size_t size, void* queueField);
void __fastcall Render_DICommandQueue_ExecuteCommandsAndWait(void* queue);

}

struct Size_1422dba10 {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted_1422dba10 {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size_1422dba10 GetSize() const = 0;
};

struct Rect_1422dba10 {
    int32_t v[4];
    __forceinline Rect_1422dba10() {}
    __forceinline Rect_1422dba10(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422dba10(const Size_1422dba10& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422dba10(const Rect_1422dba10& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
};

struct Point_1422dba10 {
    int32_t x;
    int32_t y;
    __forceinline Point_1422dba10(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point_1422dba10(const Point_1422dba10& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify_1422dba10 {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context_1422dba10 {
    uint8_t pad00[0x148];
    ContextNotify_1422dba10* notify;
};

struct DrawableImage_1422dba10 : public RefCounted_1422dba10 {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context_1422dba10* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->notify) {
            pContext->notify->flag93 = 1;
        }
        if (!Render_DICommand_ExecuteSWOnAddCommand(&cmd, this)) {
            void* mem = Render_DICommandQueue_allocCommandFromPage(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                Render_DICommandQueue_ExecuteCommandsAndWait(pCmdQueue);
            }
        }
    }

    // Queues or executes a Scroll drawable image command offsetting image pixels by (x, y).
    // src: PC_PDB_2019 0x1422dba10
    void Scroll(int32_t x, int32_t y);
};

struct Ptr_1422dba10 {
    DrawableImage_1422dba10* p;
    __forceinline Ptr_1422dba10(DrawableImage_1422dba10* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr_1422dba10(const Ptr_1422dba10& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr_1422dba10() {
        if (p) p->Release();
    }
};

struct DICommand_1422dba10 {
    void** vtable;
    Ptr_1422dba10 pImage;
    __forceinline DICommand_1422dba10(DrawableImage_1422dba10* img) : vtable(DAT_142ee6ad0), pImage(img) {}
    __forceinline DICommand_1422dba10(const DICommand_1422dba10& o) : vtable(DAT_142ee6ad0), pImage(o.pImage) {}
    __forceinline ~DICommand_1422dba10() { vtable = DAT_142ee6ad0; }
};

struct DICommand_SourceRectBase_1422dba10 : public DICommand_1422dba10 {
    __forceinline DICommand_SourceRectBase_1422dba10(DrawableImage_1422dba10* img) : DICommand_1422dba10(img) {
        vtable = DAT_142ee6c60;
    }
    __forceinline DICommand_SourceRectBase_1422dba10(const DICommand_SourceRectBase_1422dba10& o) : DICommand_1422dba10(o) {
        vtable = DAT_142ee6c60;
    }
};

struct DICommand_SourceRect_1422dba10 : public DICommand_SourceRectBase_1422dba10 {
    Ptr_1422dba10 pSource;
    Rect_1422dba10 SourceRect;
    Point_1422dba10 DestPoint;
    __forceinline DICommand_SourceRect_1422dba10(DrawableImage_1422dba10* img, DrawableImage_1422dba10* src,
                                           const Rect_1422dba10& r, const Point_1422dba10& pt)
        : DICommand_SourceRectBase_1422dba10(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect_1422dba10(const DICommand_SourceRect_1422dba10& o)
        : DICommand_SourceRectBase_1422dba10(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase_1422dba10 : public DICommand_SourceRect_1422dba10 {
    __forceinline DICommand_DerivedBase_1422dba10(DrawableImage_1422dba10* img, DrawableImage_1422dba10* src,
                                            const Rect_1422dba10& r, const Point_1422dba10& pt)
        : DICommand_SourceRect_1422dba10(img, src, r, pt) {
        vtable = DAT_142ee7a80;
    }
    __forceinline DICommand_DerivedBase_1422dba10(const DICommand_DerivedBase_1422dba10& o)
        : DICommand_SourceRect_1422dba10(o) {
        vtable = DAT_142ee7a80;
    }
};

struct DICommand_Scroll_1422dba10 : public DICommand_DerivedBase_1422dba10 {
    int32_t X;
    int32_t Y;

    __forceinline DICommand_Scroll_1422dba10(DrawableImage_1422dba10* img, int32_t x, int32_t y)
        : DICommand_DerivedBase_1422dba10(img, img, Rect_1422dba10(0, 0, (int32_t)img->GetSize().Width, (int32_t)img->GetSize().Height), Point_1422dba10(x, y)),
          X(x), Y(y) {}
    __forceinline DICommand_Scroll_1422dba10(const DICommand_Scroll_1422dba10& o)
        : DICommand_DerivedBase_1422dba10(o), X(o.X), Y(o.Y) {}
};

void DrawableImage_1422dba10::Scroll(int32_t x, int32_t y) {
    addCommand(DICommand_Scroll_1422dba10(this, x, y));
}
}   // namespace f4m_1422dba10

// @f4 0x1422dbeb0
// Scaleform::Render::DrawableImage::SetPixels   render_drawableimage.cpp:980
namespace f4m_1422dbec0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: DIChangesRequired (Render/Render_Context.h:839).
// src: PC_PDB_2019 0x1422dbec0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class C>
class AtomicOps
{
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
};
template <class T>
class Point
{
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline Rect(const Size<T> &sz)                         { SetRect(sz); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Size<T> &sz)                       { SetRect(0, 0, sz.Width, sz.Height); }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline bool Intersects(const Rect<T> &r) const;
    inline bool IntersectRect(Rect<T> *pdest, const Rect<T> &r) const;
};
template <class T>
inline bool    Rect<T>::Intersects(const Rect<T> &r) const
{
    if ( (y2>=r.y1)&&(r.y2>=y1) )
        if ( (r.x2>=x1)&&(x2>=r.x1) )
            return 1;
    return 0;
}
template <class T>
inline bool    Rect<T>::IntersectRect(Rect<T> *pdest, const Rect<T> &r) const
{
    if (!Intersects(r)) return 0;
    pdest->x1 = (x1>r.x1) ? x1   : r.x1;
    pdest->x2 = (x2>r.x2) ? r.x2 : x2;
    pdest->y1 = (y1>r.y1) ? y1   : r.y1;
    pdest->y2 = (y2>r.y2) ? r.y2 : y2;
    return 1;
}
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
template <class T>
inline T*  Construct(void *p, const T& source)
{
    return ::new(p) T(source);
}
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual bool    CanAcquire();
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
protected:
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
    };
    HandlerArray*      pHandlers;
};
class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;
    MutexImpl  *pImpl;
};
class WaitCondition
{
};
class Event : public Waitable, public AcquireInterface
{
};
typedef void* ThreadId;
}
namespace Scaleform { namespace Render {
class ThreadCommandQueue
{
};
}}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
};
class Palette
{
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RTHandle
{
    friend class Context;
    struct HandleData : public RefCountBase<HandleData, StatRender_Context_Mem>,
                        public ListNode<HandleData>
    {
    };
};
class Entry
{
protected:
    friend struct EntryListAccessor;
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
};
typedef List2<Entry, EntryListAccessor> EntryList;
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
};
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    Context* pOwnedContext;
public:
    virtual ~ContextCaptureNotify();
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
struct EntryPage : public EntryPageBase
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};
class Context
{
public:
    void    SetDIChangesRequired() { DIChangesRequired = true; }
private:
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool            MultiThreadedUse;
    bool            NextCaptureCalledInFrame;
    bool   CaptureCalled;
    volatile bool   DIChangesRequired;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
};
}}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DICommandQueue;
public:
    Context*            GetControlContext() const { return pControlContext; }
protected:
    Context*     RContext;
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
};
class DIPixelProvider;
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    bool        SetPixels(const Rect<SInt32>& destRect, DIPixelProvider& provider);
protected:
    template<class C>
    void addCommand(const C& cmd);
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    unsigned           DrawableImageState;
    bool                        Transparent;
    Ptr<DICommandQueue>         pQueue;
    ImageData                   MappedData;
    Ptr<DrawableImage>          pCPUModifiedNext;
    Ptr<DrawableImage>          pGPUModifiedNext;
    Ptr<ImageBase>              pDelegateImage;
    Ptr<DrawableImageContext>   pContext;
};
}}
namespace Scaleform { namespace Render {
enum DICommandType
{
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
    DICommandType_Count
};
struct DICommand
{
    friend class DICommandSet;
    enum RenderCaps
    {
        RC_CPU           = 0x01,
        RC_GPU           = 0x02,
        RC_GPUPreference = 0x04,
        RC_GPU_NoRT      = 0x08,
        RC_CPU_Return    = 0x10,
        RC_CPU_NoModify  = 0x20,
    };
    DICommand(DrawableImage* image = 0) : pImage(image) { }
    virtual ~DICommand() { }
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    bool             ExecuteSWOnAddCommand(DrawableImage* i) const;
protected:
    Ptr<DrawableImage> pImage;
};
template <class D, class B = DICommand>
struct DICommandImpl : public B
{
    DICommandImpl(DrawableImage* image) : B(image) { }
};
struct DIQueuePage : public ListNode<DIQueuePage>, public NewOverrideBase<Stat_Default_Mem>
{
    enum { BufferSize = 512 - 16 };
};
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand_NTS(const C& src)
    {
        typedef char assertion_failed___FILE___298[2*!!(sizeof(C) < DIQueuePage::BufferSize)-1] ;;
        void* buffer = allocCommandFromPage(sizeof(C), &QueueLock);
        if (buffer)
        {
            Construct(buffer, src);
            return true;
        }
        return false;
    }
    template<class C>
    bool AddCommand(const C& src)
    {
        return AddCommand_NTS(src);
    }
    void ExecuteCommandsAndWait();
protected:
    void*           allocCommandFromPage(unsigned size, Lock* locked);
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
struct DICommand_SourceRect : public DICommand
{
};
template<class D>
struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
};
struct DICommand_SetPixels : public DICommandImpl<DICommand_SetPixels>
{
    Rect<SInt32>        DestRect;
    DIPixelProvider&    Provider;
    mutable bool*       Result;
    DICommand_SetPixels(DrawableImage* image, Rect<SInt32> destRect, DIPixelProvider& provider, bool* result)
        : DICommandImpl<DICommand_SetPixels>(image), DestRect(destRect), Provider(provider), Result(result)
    {
    }
    virtual DICommandType GetType() const ;
    virtual unsigned GetCPUCaps() const ;
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
template<class C>
void DrawableImage::addCommand(const C& cmd)
{
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    if (cmd.ExecuteSWOnAddCommand(this))
        return;
    pQueue->AddCommand(cmd);
    if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
        pQueue->ExecuteCommandsAndWait();
}
bool DrawableImage::SetPixels(const Rect<SInt32>& inputRect, DIPixelProvider& provider)
{
    Rect<SInt32> destRect;
    if (!Rect<SInt32>(Size<SInt32>(ISize.Width, ISize.Height)).IntersectRect(&destRect, inputRect))
        return false;
    bool result;
    DICommand_SetPixels cmd(this, destRect, provider, &result);
    addCommand(cmd);
    return result;
}
}}
}   // namespace f4m_1422dbec0

// @f4 0x1422dc120
// Scaleform::Render::DrawableImage::Threshold   render_drawableimage.cpp:999
namespace f4m_1422dc130 {
extern "C" {
extern void* DAT_142ee6ad0[];
extern void* DAT_142ee6c60[];
extern void* DAT_142ee7b40[];
bool __fastcall Render_DICommand_ExecuteSWOnAddCommand(const void* cmd, void* img);
void* __fastcall Render_DICommandQueue_allocCommandFromPage(void* queue, size_t size, void* queueField);
void __fastcall Render_DICommandQueue_ExecuteCommandsAndWait(void* queue);

}

struct Size_1422dc130 {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted_1422dc130 {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size_1422dc130 GetSize() const = 0;
};

struct Rect_1422dc130 {
    int32_t v[4];
    __forceinline Rect_1422dc130() {}
    __forceinline Rect_1422dc130(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422dc130(const Size_1422dc130& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422dc130(const Rect_1422dc130& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
};

struct Point_1422dc130 {
    int32_t x;
    int32_t y;
    __forceinline Point_1422dc130(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point_1422dc130(const Point_1422dc130& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify_1422dc130 {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context_1422dc130 {
    uint8_t pad00[0x148];
    ContextNotify_1422dc130* notify;
};

struct DrawableImage_1422dc130 : public RefCounted_1422dc130 {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context_1422dc130* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->notify) {
            pContext->notify->flag93 = 1;
        }
        if (!Render_DICommand_ExecuteSWOnAddCommand(&cmd, this)) {
            void* mem = Render_DICommandQueue_allocCommandFromPage(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                Render_DICommandQueue_ExecuteCommandsAndWait(pCmdQueue);
            }
        }
    }

    // Queues or executes a Threshold drawable image command with source rect, destination point, and threshold parameters.
    // src: PC_PDB_2019 0x1422dc130
    void Threshold(DrawableImage_1422dc130* src, const Rect_1422dc130& srcRect, const Point_1422dc130& dstPt, uint32_t op, uint32_t threshold, uint32_t color, uint32_t mask, bool copySource);
};

struct Ptr_1422dc130 {
    DrawableImage_1422dc130* p;
    __forceinline Ptr_1422dc130(DrawableImage_1422dc130* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr_1422dc130(const Ptr_1422dc130& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr_1422dc130() {
        if (p) p->Release();
    }
};

struct DICommand_1422dc130 {
    void** vtable;
    Ptr_1422dc130 pImage;
    __forceinline DICommand_1422dc130(DrawableImage_1422dc130* img) : vtable(DAT_142ee6ad0), pImage(img) {}
    __forceinline DICommand_1422dc130(const DICommand_1422dc130& o) : vtable(DAT_142ee6ad0), pImage(o.pImage) {}
    __forceinline ~DICommand_1422dc130() { vtable = DAT_142ee6ad0; }
};

struct DICommand_SourceRectBase_1422dc130 : public DICommand_1422dc130 {
    __forceinline DICommand_SourceRectBase_1422dc130(DrawableImage_1422dc130* img) : DICommand_1422dc130(img) {
        vtable = DAT_142ee6c60;
    }
    __forceinline DICommand_SourceRectBase_1422dc130(const DICommand_SourceRectBase_1422dc130& o) : DICommand_1422dc130(o) {
        vtable = DAT_142ee6c60;
    }
};

struct DICommand_SourceRect_1422dc130 : public DICommand_SourceRectBase_1422dc130 {
    Ptr_1422dc130 pSource;
    Rect_1422dc130 SourceRect;
    Point_1422dc130 DestPoint;
    __forceinline DICommand_SourceRect_1422dc130(DrawableImage_1422dc130* img, DrawableImage_1422dc130* src,
                                           const Rect_1422dc130& r, const Point_1422dc130& pt)
        : DICommand_SourceRectBase_1422dc130(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect_1422dc130(const DICommand_SourceRect_1422dc130& o)
        : DICommand_SourceRectBase_1422dc130(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase_1422dc130 : public DICommand_SourceRect_1422dc130 {
    __forceinline DICommand_DerivedBase_1422dc130(DrawableImage_1422dc130* img, DrawableImage_1422dc130* src,
                                            const Rect_1422dc130& r, const Point_1422dc130& pt)
        : DICommand_SourceRect_1422dc130(img, src, r, pt) {
        vtable = DAT_142ee7b40;
    }
    __forceinline DICommand_DerivedBase_1422dc130(const DICommand_DerivedBase_1422dc130& o)
        : DICommand_SourceRect_1422dc130(o) {
        vtable = DAT_142ee7b40;
    }
};

struct DICommand_Threshold_1422dc130 : public DICommand_DerivedBase_1422dc130 {
    uint32_t Op;
    uint32_t ThresholdVal;
    uint32_t Color;
    uint32_t Mask;
    bool CopySource;
    uint8_t pad41[7];

    __forceinline DICommand_Threshold_1422dc130(DrawableImage_1422dc130* img, DrawableImage_1422dc130* src,
                                          const Rect_1422dc130& r, const Point_1422dc130& pt,
                                          uint32_t op, uint32_t th, uint32_t col, uint32_t mask, bool copySrc)
        : DICommand_DerivedBase_1422dc130(img, src, r, pt),
          Op(op), ThresholdVal(th), Color(col), Mask(mask), CopySource(copySrc) {}
    __forceinline DICommand_Threshold_1422dc130(const DICommand_Threshold_1422dc130& o)
        : DICommand_DerivedBase_1422dc130(o),
          Op(o.Op), ThresholdVal(o.ThresholdVal), Color(o.Color), Mask(o.Mask), CopySource(o.CopySource) {}
};

void DrawableImage_1422dc130::Threshold(DrawableImage_1422dc130* src, const Rect_1422dc130& srcRect, const Point_1422dc130& dstPt,
                                  uint32_t op, uint32_t threshold, uint32_t color, uint32_t mask, bool copySource) {
    addCommand(DICommand_Threshold_1422dc130(this, src, srcRect, dstPt, op, threshold, color, mask, copySource));
}
}   // namespace f4m_1422dc130

// @f4 0x1422dc620
// Scaleform::Render::DrawableImage::ensureRenderableRT   render_drawableimage.cpp:484
namespace f4m_1422dc630 {
// src: PC_PDB_2019 0x1422dc630

namespace Scaleform
{

template <class T>
class Ptr
{
public:
    T* pObject;

    Ptr() : pObject(0) {}
    Ptr(T* object)
    {
        if (object)
            object->AddRef();
        pObject = object;
    }
    Ptr(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator = (const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }
    Ptr& operator = (T* object)
    {
        if (object)
            object->AddRef();
        if (pObject)
            pObject->Release();
        pObject = object;
        return *this;
    }
    Ptr& operator = (T& object)
    {
        if (pObject)
            pObject->Release();
        pObject = &object;
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator ->() const { return pObject; }
};

template <class T>
class AtomicValueBase
{
public:
    volatile T Value;

    operator T() const { return Value; }
};

namespace Render
{

class Texture;
class TextureManager;
class Renderer2D;
class RenderTarget;
class Image;
class ImageData;
class Palette;
class Fence;
class DrawableImageContext;
class ThreadCommandQueue;
class HAL;
class MatrixState;

enum ImageFormat
{
};

enum BlendMode
{
};

template <class T>
class Size
{
public:
    T Width;
    T Height;

    Size() {}
    Size(T width, T height) : Width(width), Height(height) {}
    Size(const Size& other) : Width(other.Width), Height(other.Height) {}

    template <class TConvertedType>
    operator Size<TConvertedType>() const { return Size<TConvertedType>((TConvertedType)Width, (TConvertedType)Height); }

    const Size& operator = (const Size& other)
    {
        Width = other.Width;
        Height = other.Height;
        return *this;
    }
    Size operator / (const Size& other) const
    {
        return Size(Width / other.Width, Height / other.Height);
    }
};

template <class T>
class Rect
{
public:
    T unknown000[4];

    Rect() {}
    Rect(const Size<T>& size)
    {
        unknown000[0] = 0;
        unknown000[1] = 0;
        unknown000[2] = size.Width;
        unknown000[3] = size.Height;
    }
};

template <class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T unknown000[8];

    Matrix2x4()
    {
        unknown000[0] = 1;
        unknown000[1] = 0;
        unknown000[2] = 0;
        unknown000[3] = 0;
        unknown000[4] = 0;
        unknown000[5] = 1;
        unknown000[6] = 0;
        unknown000[7] = 0;
    }
    Matrix2x4(const Matrix2x4& other)
    {
        unknown000[0] = other.unknown000[0];
        unknown000[1] = other.unknown000[1];
        unknown000[2] = other.unknown000[2];
        unknown000[3] = other.unknown000[3];
        unknown000[4] = other.unknown000[4];
        unknown000[5] = other.unknown000[5];
        unknown000[6] = other.unknown000[6];
        unknown000[7] = other.unknown000[7];
    }
    Matrix2x4& AppendScaling(T scaleX, T scaleY)
    {
        unknown000[0] *= scaleX;
        unknown000[1] *= scaleX;
        unknown000[2] *= scaleX;
        unknown000[3] *= scaleX;
        unknown000[4] *= scaleY;
        unknown000[5] *= scaleY;
        unknown000[6] *= scaleY;
        unknown000[7] *= scaleY;
        return *this;
    }
    Matrix2x4& AppendScaling(Size<T> scale)
    {
        return AppendScaling(scale.Width, scale.Height);
    }
};

class Color
{
public:
    unsigned int unknown000;

    Color() : unknown000(0) {}
    Color(const Color& other) : unknown000(other.unknown000) {}
};

struct Interfaces
{
    TextureManager* unknown000;
    HAL* unknown008;
    Renderer2D* unknown010;
    unsigned __int64 unknown018;

    Interfaces(TextureManager* pmanager, HAL* hal, Renderer2D* r2d, void* rtid)
        : unknown000(pmanager), unknown008(hal), unknown010(r2d),
          unknown018(reinterpret_cast<unsigned __int64>(rtid))
    {
    }
};

class ThreadCommandQueue
{
public:
    virtual ~ThreadCommandQueue();
    virtual void unknown008();
    virtual void GetRenderInterfaces(Interfaces* interfaces);
};

class DrawableImageContext
{
public:
    uint8_t unknown000[0x150];
    ThreadCommandQueue* unknown150;
    uint8_t unknown158[0x48];
    Interfaces unknown1a0;

    void GetRenderInterfacesRT(Interfaces* p)
    {
        unknown150->GetRenderInterfaces(p);
        if (unknown1a0.unknown000)
            p->unknown000 = unknown1a0.unknown000;
        if (unknown1a0.unknown008)
            p->unknown008 = unknown1a0.unknown008;
        if (unknown1a0.unknown010)
            p->unknown010 = unknown1a0.unknown010;
        if (unknown1a0.unknown018)
            p->unknown018 = unknown1a0.unknown018;
    }
};

class TextureManager
{
public:
    virtual ~TextureManager();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual ImageFormat GetDrawableImageFormat() const;
};

class RenderTarget
{
public:
    virtual ~RenderTarget();
    virtual void AddRef();
    virtual void Release();

    uint8_t unknown008[0x20];
    Size<unsigned long> unknown028;
    int unknown030[4];

    Size<unsigned long> GetSize() const
    {
        return Size<unsigned long>(unknown030[2] - unknown030[0], unknown030[3] - unknown030[1]);
    }
    const Size<unsigned long>& GetBufferSize() const { return unknown028; }
};

class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual Texture* GetTexture(TextureManager* manager);
};

class ImageBase
{
public:
    virtual ~ImageBase();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown018();
    virtual void unknown020();
    virtual Size<unsigned long> GetSize() const;
    virtual void unknown030();
    virtual void unknown038();
    virtual bool Decode(ImageData* data, void (*copyScanline)(unsigned char*, const unsigned char*, unsigned __int64, Palette*, void*), void* reserved) const;
    virtual Image* GetAsImage();

    static void CopyScanlineDefault(unsigned char* dest, const unsigned char* source, unsigned __int64 count, Palette* palette, void* reserved);
};

class MatrixState
{
public:
    virtual ~MatrixState();
    virtual Matrix2x4<float>& unknown008(const Size<int>& size);
};

class HAL
{
public:
    virtual ~HAL();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknown018();
    virtual void unknown020();
    virtual bool BeginFrame();
    virtual void EndFrame();
    virtual void unknown038();
    virtual void unknown040();
    virtual bool BeginScene();
    virtual bool EndScene();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil);
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void PushRenderTarget(const Rect<float>& rect, RenderTarget* target, unsigned int flags, Color clearColor = Color());
    virtual void PopRenderTarget(unsigned int flags);
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void DrawableCopyback(Texture* texture, const Matrix2x4<float>& mvp, const Matrix2x4<float>& texgen, unsigned int flagMask = 0xffffffff);

    void applyBlendMode(BlendMode mode, bool first, bool second);

    uint8_t unknown008[8];
    unsigned int unknown010;
    uint8_t unknown014[0x14];
    MatrixState* unknown028;

    unsigned int GetHALState() const { return unknown010; }
};

class DrawableImage
{
public:
    uint8_t unknown000[0x10];
    AtomicValueBase<Texture*> pTexture;
    uint8_t unknown018[0x20];
    ImageFormat Format;
    Size<unsigned long> ISize;
    uint8_t unknown044[0x64];
    Ptr<ImageBase> pDelegateImage;
    Ptr<DrawableImageContext> pContext;
    Ptr<RenderTarget> pRT;
    Ptr<Fence> pFence;

protected:
    bool ensureRenderableRT();
    void initialize(ImageFormat format, const Size<unsigned long>& size, DrawableImageContext* context);
    bool mapTextureRT(bool readOnly);
    void unmapTextureRT();
    void updateStagingTargetRT();
    ImageData& getMappedData();
};

}
}

bool Scaleform::Render::DrawableImage::ensureRenderableRT()
{
    if (pRT)
        return true;

    Interfaces rifs(0, 0, 0, 0);
    pContext->GetRenderInterfacesRT(&rifs);

    Size<unsigned long> imageSize = ISize;
    Ptr<ImageBase> oldDelegate = pDelegateImage; // the delegate copy, held across the conversion (the field is cleared below, and the copy releases the old image at the end)
    Texture* delegateTexture = 0; // the delegate texture, read again after the calls that clear the delegate field

    if (pTexture)
    {
        pRT = *rifs.unknown008->CreateRenderTarget(pTexture, false);
        if (!pRT)
            return false;
    }
    else if (pDelegateImage)
    {
        imageSize = pDelegateImage->GetSize();
        delegateTexture = pDelegateImage->GetAsImage()->GetTexture(rifs.unknown000);
        pDelegateImage = 0;
        initialize(rifs.unknown000->GetDrawableImageFormat(), imageSize, pContext);
    }

    if (!pRT)
        return false;

    if (delegateTexture)
    {
        bool needFrame = (rifs.unknown008->GetHALState() & 2) == 0; // whether a frame must be begun: read again at the end of the copy block, after several calls
        bool needScene = (rifs.unknown008->GetHALState() & 4) == 0; // whether a scene must be begun: read again at the end of the copy block, after several calls
        if (needFrame)
            rifs.unknown008->BeginFrame();
        if (!needScene)
            rifs.unknown008->EndScene();
        rifs.unknown008->BeginScene();

        rifs.unknown008->PushRenderTarget(Rect<float>(pRT->GetSize()), pRT, 2);
        Matrix2x4<float> mvp = rifs.unknown008->unknown028->unknown008(pRT->GetSize());
        Matrix2x4<float> texgen;
        texgen.AppendScaling((Size<float>)(pRT->GetSize()) / pRT->GetBufferSize());
        rifs.unknown008->applyBlendMode(static_cast<BlendMode>(16), true, true);
        rifs.unknown008->DrawableCopyback(delegateTexture, mvp, texgen);
        rifs.unknown008->PopRenderTarget(2);

        updateStagingTargetRT();

        rifs.unknown008->EndScene();
        if (!needScene)
            rifs.unknown008->BeginScene();
        if (needFrame)
            rifs.unknown008->EndFrame();
    }
    else if (oldDelegate)
    {
        if (mapTextureRT(false))
        {
            oldDelegate->Decode(&getMappedData(), ImageBase::CopyScanlineDefault, 0);
            unmapTextureRT();
        }
    }
    return true;
}
}   // namespace f4m_1422dc630
