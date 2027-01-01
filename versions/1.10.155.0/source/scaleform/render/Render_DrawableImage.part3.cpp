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
