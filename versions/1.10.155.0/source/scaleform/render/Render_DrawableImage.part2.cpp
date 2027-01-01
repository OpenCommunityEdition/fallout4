#include "f4_common.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include <Windows.h>

// @f4 0x1422d14a0
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_CopyPixels>   render_drawableimage_queue.h:307
#pragma push_macro("SF_INLINE")
namespace f4m_1422d14b0 {
extern const void* const DAT_142ee6f30;   // vtable of Scaleform::Render::DICommand_SourceRectImpl<DICommand_CopyPixels>

#define SF_INLINE __forceinline   // Scaleform SDK

namespace Scaleform {


// src: Scaleform SDK (Ptr<C>: AddRef on copy)
template <class C> class Ptr
{
public:
    SF_INLINE Ptr(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    C* pObject;
};

namespace Render {

// src: PC_PDB_2019 (Scaleform::Render::DrawableImage; AddRef is virtual slot 1)
class DrawableImage
{
public:
    virtual ~DrawableImage();
    virtual void AddRef();
};

// src: PC_PDB_2019 (Scaleform::Render::Point<long>)
template <class T> class Point
{
public:
    SF_INLINE Point(const Point& pt) { SetPoint(pt.x, pt.y); }
    SF_INLINE void SetPoint(T x0, T y0) { x = x0; y = y0; }
    T x, y;
};

// src: PC_PDB_2019 (Scaleform::Render::DICommand_SourceRect)
struct DICommand_SourceRect
{
    DICommand_SourceRect(const DICommand_SourceRect& src);

    const void* vftable;   // 00
    char Body[0x28];       // 08
};


// src: PC_PDB_2019 (Scaleform::Render::DICommand_SourceRectImpl<C>)
template <class C> struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
    DICommand_SourceRectImpl(const DICommand_SourceRectImpl& src) : DICommand_SourceRect(src)
    {
        vftable = &DAT_142ee6f30;
    }
};

// src: PC_PDB_2019 (Scaleform::Render::DICommand_CopyPixels)
struct DICommand_CopyPixels : public DICommand_SourceRectImpl<DICommand_CopyPixels>
{
    SF_INLINE DICommand_CopyPixels(const DICommand_CopyPixels& src)
        : DICommand_SourceRectImpl<DICommand_CopyPixels>(src), pAlphaSource(src.pAlphaSource),
          AlphaPoint(src.AlphaPoint), MergeAlpha(src.MergeAlpha)
    {
    }

    Ptr<DrawableImage> pAlphaSource;   // 30
    Point<long> AlphaPoint;            // 38
    bool MergeAlpha;                   // 40
};

// src: Scaleform SDK (Scaleform::Lock)
class Lock
{
public:
    void* cs[5];
};

class DICommandQueue;
void* Render_DICommandQueue_allocCommandFromPage(DICommandQueue* queue, unsigned int size, Lock* plock);   // DICommandQueue::allocCommandFromPage

// src: PC_PDB_2019 (Scaleform::Render::DICommandQueue)
class DICommandQueue
{
public:
    template <class C> bool AddCommand_NTS(const C& src);

protected:
    SF_INLINE void* allocCommandFromPage(unsigned int size, Lock* plock) { return Render_DICommandQueue_allocCommandFromPage(this, size, plock); }

public:
    void* vftable;                    // 00
    int32_t RefCount;                 // 08
    void* pPrev;                      // 10
    void* pNext;                      // 18
    void* CommandSetMutex[5];         // 20
    void* CommandSetWC;               // 48
    void* pRTCommands;                // 50
    void* pCPUModifiedImageList;      // 58
    void* pGPUModifiedImageList;      // 60
    void* pRTCommandQueue;            // 68
    Lock QueueLock;                   // 70
};

// src: PC_PDB_2019 0x1422d14b0
template <class C> bool DICommandQueue::AddCommand_NTS(const C& src)
{
    void* data = allocCommandFromPage(sizeof(C), &QueueLock);
    if (data)
    {
        new (data) C(src);
        return true;
    }
    return false;
}

template bool DICommandQueue::AddCommand_NTS<DICommand_CopyPixels>(const DICommand_CopyPixels& src);

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_1422d14b0
#pragma pop_macro("SF_INLINE")

// @f4 0x1422d15d0
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_FillRect>   render_drawableimage_queue.h:307
namespace f4m_1422d15e0 {
// src: PC_PDB_2019 0x1422d15e0


namespace Scaleform {

class Lock {
public:
    char m_pad[40];
};

namespace Render {

struct DICommand_FillRect {
    DICommand_FillRect(const DICommand_FillRect& src);
    char m_pad[40];
};

class DICommandQueue {
public:
    template <class C>
    bool AddCommand_NTS(const C& src);

protected:
    void* allocCommandFromPage(unsigned int size, Lock* lock);

    char m_pad[0x70];
    Lock QueueLock;
    char m_padTail[0x58];
};

template <>
bool DICommandQueue::AddCommand_NTS<DICommand_FillRect>(const DICommand_FillRect& src) {
    void* mem = allocCommandFromPage(static_cast<unsigned int>(sizeof(DICommand_FillRect)), &QueueLock);
    if (mem) {
        ::new (mem) DICommand_FillRect(src);
        return true;
    }
    return false;
}

}
}
}   // namespace f4m_1422d15e0

// @f4 0x1422d4300
// Scaleform::Render::DICommand_Draw::DICommand_Draw
namespace f4m_1422d4310 {
extern const unsigned char DAT_142ee6ad0[];
extern const unsigned char DAT_142ee6dc0[];

namespace Scaleform {
namespace Render {

class TreeRoot {
public:
    virtual void AddRef();
};

struct RectLong {
    int left;
    int top;
    int right;
    int bottom;
};

class DICommand_2d4310 {
public:
    virtual ~DICommand_2d4310();
};

template <class Derived, class Base>
class DICommandImpl_2d4310 : public Base {
public:
    TreeRoot* pRefCount;
};

struct DICommand_Draw : DICommandImpl_2d4310<DICommand_Draw, DICommand_2d4310> {
    TreeRoot* pRoot;
    RectLong ClipRect;
    bool HasClipRect;

    DICommand_Draw(const DICommand_Draw& other);
};

// src: PC_PDB_2019 0x1422d4310
DICommand_Draw::DICommand_Draw(const DICommand_Draw& other)
{
    *(const void**)this = DAT_142ee6ad0;
    TreeRoot* ref = other.pRefCount;
    if (ref)
        ((void(__fastcall*)(TreeRoot*))*(void**)(*(uint8_t**)ref + 8))(ref);
    pRefCount = other.pRefCount;
    *(const void**)this = DAT_142ee6dc0;
    pRoot = other.pRoot;
    int left = other.ClipRect.left;
    int bottom = other.ClipRect.bottom;
    int right = other.ClipRect.right;
    int top = other.ClipRect.top;
    ClipRect.left = left;
    ClipRect.top = top;
    ClipRect.right = right;
    ClipRect.bottom = bottom;
    HasClipRect = other.HasClipRect;
}

}
}
}   // namespace f4m_1422d4310

// @f4 0x1422d5320
// Scaleform::Render::DICommand_PixelDissolve::DICommand_PixelDissolve   render_drawableimage_queue.h:973
namespace f4m_1422d5330 {
// Render::DICommandImpl<DICommand_PixelDissolve, DICommand> vftable
extern const void* const DAT_142ee7890[];

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point(const Point& p) { SetPoint(p.x, p.y); }
            void SetPoint(T x0, T y0) { x = x0; y = y0; }

            T x, y;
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
            Rect(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
            void SetRect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
        };

        class Color
        {
        public:
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned int Raw;
        };

        // stand-in: only the reference count is reached here
        class DrawableImage
        {
        public:
            virtual ~DrawableImage();
            virtual void AddRef();
        };

        struct DICommand
        {
            DICommand(DrawableImage* image) : pImage(image) {}
            virtual ~DICommand();

            Ptr<DrawableImage> pImage;
        };

        // The game's DICommandImpl<DICommand_PixelDissolve, DICommand> vftable (DAT_142ee7890) has no
        // symbol-map name, so the derived ctor stores it by hand.
        template <class D, class B>
        struct __declspec(novtable) DICommandImpl : public B
        {
            DICommandImpl(DrawableImage* image) : B(image) {}
        };

        struct DICommand_PixelDissolve : public DICommandImpl<DICommand_PixelDissolve, DICommand>
        {
            DICommand_PixelDissolve(DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
                                    unsigned randomSeed, unsigned numPixels, Color fill, unsigned* result);

            Ptr<DrawableImage> pSource;
            Rect<long> SourceRect;
            Point<long> DestPoint;
            unsigned RandomSeed;
            unsigned NumPixels;
            Color Fill;
            unsigned* Result;
        };

        // src: PC_PDB_2019 0x1422d5330
        DICommand_PixelDissolve::DICommand_PixelDissolve(DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
                                                         unsigned randomSeed, unsigned numPixels, Color fill, unsigned* result)
            : DICommandImpl<DICommand_PixelDissolve, DICommand>(image), pSource((*reinterpret_cast<const void* const**>(this) = DAT_142ee7890, source)),
              SourceRect(sourceRect), DestPoint(destPoint), RandomSeed(randomSeed), NumPixels(numPixels), Fill(fill), Result(result)
        {
        }
    }
}
}   // namespace f4m_1422d5330

// @f4 0x1422d5420
// Scaleform::Render::DICommand_Scroll::DICommand_Scroll   render_drawableimage_queue.h:1046
namespace f4m_1422d5430 {
// Render::DICommand_SourceRect vftable
extern const void* const DAT_142ee6c60[];
// Render::DICommand_SourceRectImpl<DICommand_Scroll> vftable
extern const void* const DAT_142ee7a80[];

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Size
        {
        public:
            T Width, Height;
        };

        template <class T>
        class Point
        {
        public:
            Point(T x0, T y0) : x(x0), y(y0) {}
            Point(const Point& p) : x(p.x), y(p.y) {}

            T x, y;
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
            Rect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
            Rect(const Rect& r) { this->x1 = r.x1; this->y1 = r.y1; this->x2 = r.x2; this->y2 = r.y2; }
        };

        // stand-in: only the reference count and the size are reached here
        class DrawableImage
        {
        public:
            virtual ~DrawableImage();
            virtual void AddRef();
            virtual void Release();
            virtual void vf18();
            virtual void vf20();
            virtual Size<unsigned long> GetSize() const;
        };

        struct DICommand
        {
            DICommand(DrawableImage* image) : pImage(image) {}
            virtual ~DICommand();

            Ptr<DrawableImage> pImage;
        };

        // The game's DICommand_SourceRect vftable (DAT_142ee6c60) has no symbol-map name,
        // so the ctor stores it by hand.
        struct __declspec(novtable) DICommand_SourceRect : public DICommand
        {
            DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint)
                : DICommand(image), pSource((*reinterpret_cast<const void* const**>(this) = DAT_142ee6c60, source)), SourceRect(sourceRect), DestPoint(destPoint)
            {
            }

            Ptr<DrawableImage> pSource;
            Rect<long> SourceRect;
            Point<long> DestPoint;
        };

        // The game's DICommand_SourceRectImpl<DICommand_Scroll> vftable (DAT_142ee7a80) has no
        // symbol-map name, so the derived ctor stores it by hand.
        template <class D>
        struct __declspec(novtable) DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint)
                : DICommand_SourceRect(image, source, sourceRect, destPoint)
            {
            }
        };

        struct DICommand_Scroll : public DICommand_SourceRectImpl<DICommand_Scroll>
        {
            DICommand_Scroll(DrawableImage* image, int x, int y);

            int X;
            int Y;
        };

        // src: PC_PDB_2019 0x1422d5430
        DICommand_Scroll::DICommand_Scroll(DrawableImage* image, int x, int y)
            : DICommand_SourceRectImpl<DICommand_Scroll>(image, image, Rect<long>(0, 0, image->GetSize().Width, image->GetSize().Height), Point<long>(x, y)), X(x), Y((*reinterpret_cast<const void* const**>(this) = DAT_142ee7a80, y))
        {
        }
    }
}
}   // namespace f4m_1422d5430

// @f4 0x1422d58e0
// Scaleform::Render::DrawableImage::DrawableImage   render_drawableimage.cpp:181
namespace f4m_1422d58f0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Store_Release (Kernel/SF_Atomic.h:664), Store_Release (Kernel/SF_Atomic.h:719), Value (Kernel/SF_Atomic.h:733), RefCount (Kernel/SF_RefCount.h:70), DIChangesRequired (Render/Render_Context.h:839), DrawableImageState (Render/Render_DrawableImage.h:349).
// src: PC_PDB_2019 0x1422d58f0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(const Color &c)                                              { SetColor(c); }
    inline void            SetColor(const Color &c)                            { Raw = c.Raw; }
    inline void            SetAlpha(UByte a)       { Channels.Alpha = a; }
};
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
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
    volatile int    RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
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
    inline Ptr() : pObject(0)
    { }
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
    inline Size()                      { }
    inline Size(const Size<T> &sz)     ;
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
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
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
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
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual ~AcquireInterface() ;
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
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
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
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
};
class Palette
{
public:
    void Release()  ;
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
struct EntryListAccessor
{
};
typedef List2<Entry, EntryListAccessor> EntryList;
class EntryData
{
};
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
}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
};
class RenderTarget : public RenderBuffer
{
};
}}
namespace Scaleform { namespace Render {
enum FenceType
{
    FenceType_Vertex,
    FenceType_Fragment
};
class FenceImpl
{
};
class Fence
{
public:
    void Release();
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
    DrawableImage(ImageFormat format, ImageSize size, bool transparent,
                  Color fillColor, DrawableImageContext* drawableContext = 0);
protected:
    template<class C>
    void addCommand(const C& cmd);
    void initialize(ImageFormat format, const ImageSize &size, DrawableImageContext* dicontext);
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
        typedef char assertion_failed___FILE___298[2*!!(sizeof(C) < DIQueuePage::BufferSize)-1];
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
struct DICommand_Clear : public DICommandImpl<DICommand_Clear>
{
    Color FillColor;
    DICommand_Clear(DrawableImage* image, Color color)
        : DICommandImpl<DICommand_Clear>(image), FillColor(color)
    { }
    virtual DICommandType GetType() const ;
    virtual unsigned GetCPUCaps() const ;
};
}}
namespace Scaleform { namespace Render {
DrawableImage::DrawableImage(ImageFormat format, ImageSize size, bool transparent,
                             Color fillColor, DrawableImageContext* dicontext) :
    DrawableImageState(0),
    Transparent(transparent),
    pQueue(0),
    pCPUModifiedNext(0),
    pGPUModifiedNext(0)
{
    initialize(format, size, dicontext);
    if ( !Transparent )
        fillColor.SetAlpha(0xFF);
    addCommand(DICommand_Clear(this, fillColor));
}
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
}}
}   // namespace f4m_1422d58f0

// @f4 0x1422d5aa0
// Scaleform::Render::DrawableImage::DrawableImage   render_drawableimage.cpp:169
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1422d5ab0 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::DrawableImage vftable
extern const void* const DAT_142ee69f0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        AtomicValueBase(T v) : Value(v) {}

        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class Texture;
        class ImageUpdateSync;
        template <class T>
        class Matrix2x4;
        class DICommandQueue;
        class Palette;
        class RenderTarget;
        class Fence;

        enum ImageFormat
        {
            Image_None
        };

        template <class T>
        class Size
        {
        public:
            T Width, Height;
        };

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
            virtual void vf18();
            virtual ImageFormat GetFormat() const;
            virtual Size<unsigned long> GetSize() const;
        };

        class Image : public ImageBase
        {
        public:
            Image() : pUpdateSync(0), pInverseMatrix(0) {}
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };

        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            unsigned char* pData;
        };

        class ImageData
        {
        public:
            ImageData() : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1), pPlanes(&Plane0) {}

            ImageFormat Format;
            unsigned int Use;
            unsigned char Flags;
            unsigned char LevelCount;
            unsigned short RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };

        class DrawableImageContext : public RefCountVImpl
        {
        };

        // The game's DrawableImage vftable (DAT_142ee69f0) has no symbol-map name, so the ctor stores it by hand.
        class SF_NOVTABLE DrawableImage : public Image, public ListNode<DrawableImage>
        {
        public:
            DrawableImage(bool transparent, ImageBase* originalData, DrawableImageContext* dicontext);

        protected:
            void initialize(ImageFormat format, const Size<unsigned long>& size, DrawableImageContext* dicontext);

        public:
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

        // src: PC_PDB_2019 0x1422d5ab0
        DrawableImage::DrawableImage(bool transparent, ImageBase* originalData, DrawableImageContext* dicontext)
            : DrawableImageState((*reinterpret_cast<const void* const**>(this) = DAT_142ee69f0, 0u)), Transparent(transparent),
              pDelegateImage(originalData), pContext(dicontext)
        {
            initialize(originalData->GetFormat(), originalData->GetSize(), dicontext);
        }
    }
}
}   // namespace f4m_1422d5ab0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1422d5fe0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>::~DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>
namespace f4m_1422d5ff0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class DrawableImage
{
public:
    virtual ~DrawableImage();
    virtual void AddRef();
    virtual void Release();
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl();
};

struct DICommand_ColorTransform;

// src: PC_PDB_2019 0x1422d5ff0
template <>
DICommand_SourceRectImpl<DICommand_ColorTransform>::~DICommand_SourceRectImpl()
{
}
}
}
}   // namespace f4m_1422d5ff0

// @f4 0x1422d6020
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>::~DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>
namespace f4m_1422d6030 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ColorTransform;
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_SourceRectImpl<DICommand_ColorTransform>::~DICommand_SourceRectImpl() like another copy, so it carries its address
void DestroyDICommandSourceRectImpl_ColorTransform_1422d6030(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>* command)
{
    command->~DICommand_SourceRectImpl();
}
}   // namespace f4m_1422d6030

// @f4 0x1422d6060
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>::~DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>
namespace f4m_1422d6070 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl();
};

struct DICommand_CopyChannel;

// src: PC_PDB_2019 0x1422d6070
template <>
DICommand_SourceRectImpl<DICommand_CopyChannel>::~DICommand_SourceRectImpl()
{
}
}
}
}   // namespace f4m_1422d6070

// @f4 0x1422d60a0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>::~DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>
namespace f4m_1422d60b0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyChannel;
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_SourceRectImpl<DICommand_CopyChannel>::~DICommand_SourceRectImpl() like another copy, so it carries its address
void DestroyDICommandSourceRectImpl_CopyChannel_1422d60b0(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>* command)
{
    command->~DICommand_SourceRectImpl();
}
}   // namespace f4m_1422d60b0

// @f4 0x1422d60e0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::~DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>
namespace f4m_1422d60f0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl();
};

struct DICommand_Merge;

// src: PC_PDB_2019 0x1422d60f0
template <>
DICommand_SourceRectImpl<DICommand_Merge>::~DICommand_SourceRectImpl()
{
}
}
}
}   // namespace f4m_1422d60f0

// @f4 0x1422d6120
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>::~DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>
namespace f4m_1422d6130 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Merge;
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_SourceRectImpl<DICommand_Merge>::~DICommand_SourceRectImpl() like another copy, so it carries its address
void DestroyDICommandSourceRectImpl_Merge_1422d6130(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>* command)
{
    command->~DICommand_SourceRectImpl();
}
}   // namespace f4m_1422d6130

// @f4 0x1422d6160
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::~DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>
namespace f4m_1422d6170 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl();
};

struct DICommand_Scroll;

// src: PC_PDB_2019 0x1422d6170
template <>
DICommand_SourceRectImpl<DICommand_Scroll>::~DICommand_SourceRectImpl()
{
}
}
}
}   // namespace f4m_1422d6170

// @f4 0x1422d61a0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>::~DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>
namespace f4m_1422d61b0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Scroll;
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_SourceRectImpl<DICommand_Scroll>::~DICommand_SourceRectImpl() like another copy, so it carries its address
void DestroyDICommandSourceRectImpl_Scroll_1422d61b0(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>* command)
{
    command->~DICommand_SourceRectImpl();
}
}   // namespace f4m_1422d61b0

// @f4 0x1422d61e0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>::~DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>
namespace f4m_1422d61f0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl();
};

struct DICommand_Threshold;

// src: PC_PDB_2019 0x1422d61f0
template <>
DICommand_SourceRectImpl<DICommand_Threshold>::~DICommand_SourceRectImpl()
{
}
}
}
}   // namespace f4m_1422d61f0

// @f4 0x1422d6330
// Scaleform::Render::DICommand_ColorTransform::~DICommand_ColorTransform
namespace f4m_1422d6340 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_ColorTransform : DICommand_SourceRectImpl<DICommand_ColorTransform>
{
    ~DICommand_ColorTransform();
};

// src: PC_PDB_2019 0x1422d6340
DICommand_ColorTransform::~DICommand_ColorTransform()
{
}
}
}
}   // namespace f4m_1422d6340

// @f4 0x1422d63c0
// Scaleform::Render::DICommand_CopyChannel::~DICommand_CopyChannel
namespace f4m_1422d63d0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_CopyChannel : DICommand_SourceRectImpl<DICommand_CopyChannel>
{
    ~DICommand_CopyChannel();
};

// src: PC_PDB_2019 0x1422d63d0
DICommand_CopyChannel::~DICommand_CopyChannel()
{
}
}
}
}   // namespace f4m_1422d63d0

// @f4 0x1422d6550
// Scaleform::Render::DICommand_HitTest::~DICommand_HitTest
namespace f4m_1422d6560 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Merge : DICommand_SourceRectImpl<DICommand_Merge>
{
    ~DICommand_Merge();
};

// src: PC_PDB_2019 0x1422d6560
DICommand_Merge::~DICommand_Merge()
{
}
}
}
}   // namespace f4m_1422d6560

// @f4 0x1422d6590
// Scaleform::Render::DICommand_Merge::~DICommand_Merge
namespace f4m_1422d65a0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Merge : DICommand_SourceRectImpl<DICommand_Merge>
{
};
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_Merge::~DICommand_Merge() like another copy, so it carries its address
void DestroyDICommand_Merge_1422d65a0(Scaleform::Render::DICommand_Merge* command)
{
    command->~DICommand_Merge();
}
}   // namespace f4m_1422d65a0

// @f4 0x1422d6680
// Scaleform::Render::DICommand_PixelDissolve::~DICommand_PixelDissolve
namespace f4m_1422d6690 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Scroll : DICommand_SourceRectImpl<DICommand_Scroll>
{
    ~DICommand_Scroll();
};

// src: PC_PDB_2019 0x1422d6690
DICommand_Scroll::~DICommand_Scroll()
{
}
}
}
}   // namespace f4m_1422d6690

// @f4 0x1422d66c0
// Scaleform::Render::DICommand_Scroll::~DICommand_Scroll
namespace f4m_1422d66d0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Scroll : DICommand_SourceRectImpl<DICommand_Scroll>
{
};
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_Scroll::~DICommand_Scroll() like another copy, so it carries its address
void DestroyDICommand_Scroll_1422d66d0(Scaleform::Render::DICommand_Scroll* command)
{
    command->~DICommand_Scroll();
}
}   // namespace f4m_1422d66d0

// @f4 0x1422d6740
// Scaleform::Render::DICommand_SourceRect::~DICommand_SourceRect
namespace f4m_1422d6750 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Threshold : DICommand_SourceRectImpl<DICommand_Threshold>
{
    ~DICommand_Threshold();
};

// src: PC_PDB_2019 0x1422d6750
DICommand_Threshold::~DICommand_Threshold()
{
}
}
}
}   // namespace f4m_1422d6750

// @f4 0x1422d6780
// Scaleform::Render::DICommand_Threshold::~DICommand_Threshold
namespace f4m_1422d6790 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Threshold : DICommand_SourceRectImpl<DICommand_Threshold>
{
};
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_Threshold::~DICommand_Threshold() like another copy, so it carries its address
void DestroyDICommand_Threshold_1422d6790(Scaleform::Render::DICommand_Threshold* command)
{
    command->~DICommand_Threshold();
}
}   // namespace f4m_1422d6790

// @f4 0x1422d67d0
// Scaleform::Render::DrawableImage::~DrawableImage   render_drawableimage.cpp:237
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1422d67e0 {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::DrawableImage vftable (no symbol-map name)
extern const void* const DAT_142ee69f0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        C* operator->() const { return this->Value; }
        operator C*() const { return this->Value; }
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr() { if (pObject) pObject->Release(); }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class Lock
    {
    public:
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class ImageUpdateSync;
        template <class T>
        class Matrix2x4;
        class TextureManager;
        class HAL;
        class Renderer2D;

        enum FenceType
        {
            FenceType_Vertex,
            FenceType_Fragment
        };

        class FenceImpl
        {
        public:
            bool IsPending(FenceType waitType) const;
            void WaitFence(FenceType waitType) const;
        };

        class Fence
        {
        public:
            void Release();

            bool IsPending(FenceType waitType) const
            {
                if (!HasData)
                    return false;
                return pImpl ? pImpl->IsPending(waitType) : false;
            }
            void WaitFence(FenceType waitType) const
            {
                if (!HasData)
                    return;
                if (pImpl)
                    pImpl->WaitFence(waitType);
            }

            FenceImpl* pImpl;
            unsigned short RefCount;
            bool HasData;
        };

        class Palette
        {
        public:
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            volatile long RefCount;
        };

        class RenderTarget
        {
        public:
            virtual ~RenderTarget();
            virtual void AddRef();
            virtual void Release();
        };

        class Texture
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void vf30();
            virtual void vf38();
            virtual void vf40();
            virtual void vf48();
            virtual void vf50();
            virtual void vf58();
            virtual void vf60();
            virtual void vf68();
            virtual void ImageUpdated();
        };

        enum ImageFormat
        {
            Image_None
        };

        template <class T>
        class Size
        {
        public:
            T Width, Height;
        };

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class Image : public ImageBase
        {
        public:
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };

        struct ImagePlane
        {
            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            unsigned char* pData;
        };

        class ImageData
        {
        public:
            ~ImageData() { freePlanes(); }

        private:
            void freePlanes();

        public:
            ImageFormat Format;
            unsigned int Use;
            unsigned char Flags;
            unsigned char LevelCount;
            unsigned short RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };

        struct Interfaces
        {
            Interfaces() : pTextureManager(0), pHAL(0), pRenderer2D(0), RenderThreadID(0) {}

            void SetUnset(const Interfaces& src)
            {
                if (src.pTextureManager)
                    pTextureManager = src.pTextureManager;
                if (src.pHAL)
                    pHAL = src.pHAL;
                if (src.pRenderer2D)
                    pRenderer2D = src.pRenderer2D;
                if (src.RenderThreadID)
                    RenderThreadID = src.RenderThreadID;
            }

            TextureManager* pTextureManager;
            HAL* pHAL;
            Renderer2D* pRenderer2D;
            UPInt RenderThreadID;
        };

        class ThreadCommandQueue
        {
        public:
            virtual ~ThreadCommandQueue();
            virtual void PushThreadCommand(void* command);
            virtual void GetRenderInterfaces(Interfaces* p);
        };

        class DICommandQueue : public RefCountVImpl
        {
        public:
            char Pad10[0x60];
            Lock QueueLock;
        };

        class DrawableImageContext : public RefCountVImpl
        {
        public:
            void GetRenderInterfaces(Interfaces* rifs)
            {
                pRTCommandQueue->GetRenderInterfaces(rifs);
                rifs->SetUnset(RenderInterfaces);
            }

            char Pad10[0x140];
            ThreadCommandQueue* pRTCommandQueue;
            char Pad158[0x48];
            Interfaces RenderInterfaces;
        };

        class SF_NOVTABLE DrawableImage : public Image, public ListNode<DrawableImage>
        {
        public:
            enum DrawableImageStateFlags
            {
                DIState_CPUDirty = 0x01,
                DIState_GPUDirty = 0x02
            };

            ~DrawableImage();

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

        // src: PC_PDB_2019 0x1422d67e0
        DrawableImage::~DrawableImage()
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142ee69f0;

            Interfaces rifs;
            pContext->GetRenderInterfaces(&rifs);

            if (DrawableImageState & (DIState_CPUDirty | DIState_GPUDirty))
            {
                Lock::Locker lock(&pQueue->QueueLock);
                if ((DrawableImageState & (DIState_CPUDirty | DIState_GPUDirty)) && pTexture)
                {
                    pTexture->ImageUpdated();
                    DrawableImageState &= ~(DIState_CPUDirty | DIState_GPUDirty);
                }
            }

            if (pFence && pFence->IsPending(FenceType_Fragment))
                pFence->WaitFence(FenceType_Fragment);
        }
    }
}
}   // namespace f4m_1422d67e0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1422d7150
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>::`scalar deleting destructor'
namespace f4m_1422d7160 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ApplyFilter;
}
}

// src: PC_PDB_2019 0x1422d7160 (DICommand_SourceRectImpl<DICommand_ApplyFilter>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>* DICommand_SourceRectImpl_ApplyFilter_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7160

// @f4 0x1422d71b0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>::`scalar deleting destructor'
namespace f4m_1422d71c0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ColorTransform;
}
}

// src: PC_PDB_2019 0x1422d71c0 (DICommand_SourceRectImpl<DICommand_ColorTransform>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>* DICommand_SourceRectImpl_ColorTransform_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d71c0

// @f4 0x1422d7210
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>::`scalar deleting destructor'
namespace f4m_1422d7220 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Compare;
}
}

// src: PC_PDB_2019 0x1422d7220 (DICommand_SourceRectImpl<DICommand_Compare>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>* DICommand_SourceRectImpl_Compare_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7220

// @f4 0x1422d7270
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>::`scalar deleting destructor'
namespace f4m_1422d7280 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyChannel;
}
}

// src: PC_PDB_2019 0x1422d7280 (DICommand_SourceRectImpl<DICommand_CopyChannel>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>* DICommand_SourceRectImpl_CopyChannel_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7280

// @f4 0x1422d72d0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::`scalar deleting destructor'
namespace f4m_1422d72e0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyPixels;
}
}

// src: PC_PDB_2019 0x1422d72e0 (DICommand_SourceRectImpl<DICommand_CopyPixels>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>* DICommand_SourceRectImpl_CopyPixels_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d72e0

// @f4 0x1422d7330
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>::`scalar deleting destructor'
namespace f4m_1422d7340 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Merge;
}
}

// src: PC_PDB_2019 0x1422d7340 (DICommand_SourceRectImpl<DICommand_Merge>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>* DICommand_SourceRectImpl_Merge_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7340

// @f4 0x1422d7390
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::`scalar deleting destructor'
namespace f4m_1422d73a0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_PaletteMap;
}
}

// src: PC_PDB_2019 0x1422d73a0 (DICommand_SourceRectImpl<DICommand_PaletteMap>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>* DICommand_SourceRectImpl_PaletteMap_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d73a0

// @f4 0x1422d73f0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>::`scalar deleting destructor'
namespace f4m_1422d7400 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Scroll;
}
}

// src: PC_PDB_2019 0x1422d7400 (DICommand_SourceRectImpl<DICommand_Scroll>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>* DICommand_SourceRectImpl_Scroll_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7400

// @f4 0x1422d7450
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>::`scalar deleting destructor'
namespace f4m_1422d7460 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Threshold;
}
}

// src: PC_PDB_2019 0x1422d7460 (DICommand_SourceRectImpl<DICommand_Threshold>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>* DICommand_SourceRectImpl_Threshold_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7460

// @f4 0x1422d7630
// Scaleform::Render::DICommand_ColorTransform::`scalar deleting destructor'
namespace f4m_1422d7640 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_ColorTransform : DICommand_SourceRectImpl<DICommand_ColorTransform>
{
};
}
}

// src: PC_PDB_2019 0x1422d7640 (DICommand_ColorTransform::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_ColorTransform* DICommand_ColorTransform_ScalarDeletingDestructor(Scaleform::Render::DICommand_ColorTransform* command, unsigned int flags)
{
    command->~DICommand_ColorTransform();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7640

// @f4 0x1422d7700
// Scaleform::Render::DICommand_CopyChannel::`scalar deleting destructor'
namespace f4m_1422d7710 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_CopyChannel : DICommand_SourceRectImpl<DICommand_CopyChannel>
{
};
}
}

// src: PC_PDB_2019 0x1422d7710 (DICommand_CopyChannel::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_CopyChannel* DICommand_CopyChannel_ScalarDeletingDestructor(Scaleform::Render::DICommand_CopyChannel* command, unsigned int flags)
{
    command->~DICommand_CopyChannel();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7710

// @f4 0x1422d7a50
// Scaleform::Render::DICommand_HitTest::`scalar deleting destructor'
namespace f4m_1422d7a60 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

template <class C, class B>
struct DICommandImpl : B
{
};

// Further fields are trivially destructible.
struct DICommand_HitTest : DICommandImpl<DICommand_HitTest, DICommand>
{
    Ptr<Image> SecondImage;
};
}
}

// src: PC_PDB_2019 0x1422d7a60 (DICommand_HitTest::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_HitTest* DICommand_HitTest_ScalarDeletingDestructor(Scaleform::Render::DICommand_HitTest* command, unsigned int flags)
{
    command->~DICommand_HitTest();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7a60

// @f4 0x1422d7ab0
// Scaleform::Render::DICommand_Merge::`scalar deleting destructor'
namespace f4m_1422d7ac0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Merge : DICommand_SourceRectImpl<DICommand_Merge>
{
};
}
}

// src: PC_PDB_2019 0x1422d7ac0 (DICommand_Merge::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_Merge* DICommand_Merge_ScalarDeletingDestructor(Scaleform::Render::DICommand_Merge* command, unsigned int flags)
{
    command->~DICommand_Merge();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7ac0

// @f4 0x1422d7be0
// Scaleform::Render::DICommand_PixelDissolve::`scalar deleting destructor'
namespace f4m_1422d7bf0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

template <class C, class B>
struct DICommandImpl : B
{
};

// Further fields are trivially destructible.
struct DICommand_PixelDissolve : DICommandImpl<DICommand_PixelDissolve, DICommand>
{
    Ptr<DrawableImage> pSource;
};
}
}

// src: PC_PDB_2019 0x1422d7bf0 (DICommand_PixelDissolve::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_PixelDissolve* DICommand_PixelDissolve_ScalarDeletingDestructor(Scaleform::Render::DICommand_PixelDissolve* command, unsigned int flags)
{
    command->~DICommand_PixelDissolve();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7bf0

// @f4 0x1422d7c40
// Scaleform::Render::DICommand_Scroll::`scalar deleting destructor'
namespace f4m_1422d7c50 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Scroll : DICommand_SourceRectImpl<DICommand_Scroll>
{
};
}
}

// src: PC_PDB_2019 0x1422d7c50 (DICommand_Scroll::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_Scroll* DICommand_Scroll_ScalarDeletingDestructor(Scaleform::Render::DICommand_Scroll* command, unsigned int flags)
{
    command->~DICommand_Scroll();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7c50

// @f4 0x1422d7d40
// Scaleform::Render::DICommand_SourceRect::`scalar deleting destructor'
namespace f4m_1422d7d50 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};
}
}

// src: PC_PDB_2019 0x1422d7d50 (DICommand_SourceRect::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRect* DICommand_SourceRect_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRect* command, unsigned int flags)
{
    command->~DICommand_SourceRect();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7d50

// @f4 0x1422d7da0
// Scaleform::Render::DICommand_Threshold::`scalar deleting destructor'
namespace f4m_1422d7db0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Threshold : DICommand_SourceRectImpl<DICommand_Threshold>
{
};
}
}

// src: PC_PDB_2019 0x1422d7db0 (DICommand_Threshold::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_Threshold* DICommand_Threshold_ScalarDeletingDestructor(Scaleform::Render::DICommand_Threshold* command, unsigned int flags)
{
    command->~DICommand_Threshold();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7db0

// @f4 0x1422d7f30
// Scaleform::Render::DrawableImageContext::AddTreeRootToKillList   render_drawableimage.cpp:144
namespace f4m_1422d7f40 {
// src: PC_PDB_2019 0x1422d7f40
struct CRITICAL_SECTION_1422d7f40 { char data[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_1422d7f40* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_1422d7f40* cs);

namespace Scaleform {

class Mutex
{
public:
    CRITICAL_SECTION_1422d7f40 cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* m) : pMutex(m) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };
};

template <class T, int SID> struct AllocatorLH {};
struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
    unsigned __int64 GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        ::new (&Data[Size - 1]) T(val);
    }
};

namespace Render {

class TreeRoot;

class DrawableImageContext
{
public:
    char pad[0x158];
    Mutex KillListLock;   // +0x158
    ArrayDataBase<TreeRoot*, AllocatorLH<TreeRoot*, 2>, ArrayDefaultPolicy> TreeRootKillList; // +0x180

    void AddTreeRootToKillList(TreeRoot* proot);
};

void DrawableImageContext::AddTreeRootToKillList(TreeRoot* proot)
{
    Mutex::Locker lock(&KillListLock);
    TreeRootKillList.PushBack(proot);
}

} }
}   // namespace f4m_1422d7f40

// @f4 0x1422d9900
// Scaleform::Render::DrawableImage::FloodFill   render_drawableimage.cpp:816
namespace f4m_1422d9910 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp, DrawableImage::FloodFill (and addCommand)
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

template<class T> class Point
{
public:
    T x, y;
    inline Point(const Point<T>& pt) { SetPoint(pt); }
    inline void SetPoint(T x_, T y_) { x = x_; y = y_; }
    inline void SetPoint(const Point<T>& pt) { SetPoint(pt.x, pt.y); }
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

enum DICommandType { };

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

struct DICommand_FloodFill : public DICommandImpl<DICommand_FloodFill>
{
    Point<long> Pt;
    Color       FillColor;

    DICommand_FloodFill(DrawableImage* image, const Point<long>& pt, Color color)
        : DICommandImpl<DICommand_FloodFill>(image), Pt(pt), FillColor(color)
    { }

    virtual DICommandType GetType() const;
    virtual unsigned GetCPUCaps() const;
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src = 0) const;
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

    void FloodFill(const Point<long>& pt, Color color);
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

// src: PC_PDB_2019 0x1422d9910
void DrawableImage::FloodFill(const Point<long>& pt, Color color)
{
    addCommand(DICommand_FloodFill(this, pt, color));
}

}}
}   // namespace f4m_1422d9910

// @f4 0x1422d9bc0
// Scaleform::Render::DrawableImage::GetColorBoundsRect   render_drawableimage.cpp:821
namespace f4m_1422d9bd0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422d9bd0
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
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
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
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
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
     virtual ~AcquireInterface() ;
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
struct EntryListAccessor
{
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
    bool   DIChangesRequired;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
};
}}}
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
    bool                    IsTransparent() const  { return Transparent; }
    Rect<SInt32> GetColorBoundsRect(UInt32 mask, UInt32 color, bool findColor);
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
struct DICommand_GetColorBoundsRect : public DICommandImpl<DICommand_GetColorBoundsRect>
{
    UInt32                  Mask;
    UInt32                  SearchColor;
    bool                    FindColor;
    mutable Rect<SInt32>*   Result;
    DICommand_GetColorBoundsRect(DrawableImage* image, UInt32 mask, UInt32 color, bool findColor, Rect<SInt32>* result )
        : DICommandImpl<DICommand_GetColorBoundsRect>(image), Mask(mask), SearchColor(color), FindColor(findColor),
          Result(result)
    {
        if (!image->IsTransparent())
            Mask &= 0x00FFFFFF;
    }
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
Rect<SInt32> DrawableImage::GetColorBoundsRect(UInt32 mask, UInt32 color, bool findColor)
{
    Rect<SInt32> result;
    DICommand_GetColorBoundsRect cmd(this, mask, color, findColor, &result);
    addCommand(cmd);
    return result;
}
}}
}   // namespace f4m_1422d9bd0

// @f4 0x1422d9d70
// Scaleform::Render::DrawableImage::GetPixel32   render_drawableimage.cpp:841
namespace f4m_1422d9d80 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on Construct (Kernel/SF_Allocator.h:68).
// src: PC_PDB_2019 0x1422d9d80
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
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color()                                                            { }
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
};
}}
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
__forceinline T*  Construct(void *p, const T& source)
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
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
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
     virtual ~AcquireInterface() ;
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
struct EntryListAccessor
{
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
    bool   DIChangesRequired;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
};
}}}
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
    Color       GetPixel32(SInt32 x, SInt32 y);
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
struct DICommand_GetPixel32 : public DICommandImpl<DICommand_GetPixel32>
{
    UInt32          X;
    UInt32          Y;
    mutable Color*  Result;
    DICommand_GetPixel32(DrawableImage* image, SInt32 x, SInt32 y, Color* result )
        : DICommandImpl<DICommand_GetPixel32>(image), X(x), Y(y), Result(result)
    {
    }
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
Color DrawableImage::GetPixel32(SInt32 x, SInt32 y)
{
    if (((UInt32)x >= ISize.Width) || ((UInt32)y >= ISize.Height) || (x < 0) || (y < 0))
        return 0;
    Color result;
    DICommand_GetPixel32 cmd(this, x, y, &result);
    addCommand(cmd);
    return result;
}
}}
}   // namespace f4m_1422d9d80

// @f4 0x1422dabd0
// Scaleform::Render::DrawableImage::MapImageSource   render_drawableimage.cpp:256
namespace f4m_1422dabe0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Load_Acquire (Kernel/SF_Atomic.h:666), Load_Acquire (Kernel/SF_Atomic.h:720), Value (Kernel/SF_Atomic.h:733), DrawableImageState (Render/Render_DrawableImage.h:349).
// src: PC_PDB_2019 0x1422dabe0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct AcquireSync {  };
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::AcquireSync O_AcquireSync;
    inline static O_T   Load_Acquire(const volatile O_T* p)      { O_AcquireSync sync; (sync); return *p; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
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
    inline static C     Load_Acquire(const volatile C* p)               { C2T_union u; u.t = Ops::Load_Acquire((PT)p); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    volatile T  Value;
    inline operator T() const { return Value; }
    inline T     Load_Acquire() const               { return Ops::Load_Acquire(&Value);  }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    inline T* operator -> () const     { return this->Load_Acquire(); }
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
}
namespace Scaleform {
class SysAllocBase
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
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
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
}
namespace Scaleform { namespace Render {
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
class ThreadCommandQueue
{
};
}}
namespace Scaleform { namespace Render {
struct ImageFillMode;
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
typedef Rect<UInt32> ImageRect;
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
public:
    ImageData& operator=(const ImageData& rhs);
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
public:
    virtual bool            Initialize() = 0;
    virtual bool            IsValid() const = 0;
    virtual Image*          GetImage() const = 0;
    virtual ImageFormat     GetFormat() const = 0;
    virtual ImageFormat     GetImageFormat() const;
    virtual ImageSize       GetTextureSize(unsigned plane =0) const = 0;
    virtual void            GetUVGenMatrix(Matrix2F* mat) const;
    virtual void            ImageLost();
    virtual void            LoseManager();
    virtual void            LoseTextureData();
    virtual void            ReleaseHWTextures(bool staging = true) = 0;
    virtual void            ApplyTexture(unsigned stageIndex, const ImageFillMode& fm) = 0;
    virtual bool            Map(ImageData* pdata, unsigned mipLevel = 0, unsigned levelCount = 0);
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
    virtual ImageRect       GetRect() const ;
    virtual unsigned        GetMipmapCount() const = 0;
    typedef void (__stdcall *  CopyScanlineFunc)(UByte* pd, const UByte* ps, UPInt size,
                                                  Palette* psrcColorMap, void* arg);
    static void __stdcall  CopyScanlineDefault(UByte* pd, const UByte* ps,
                                                UPInt size, Palette*, void*);
    virtual bool    Decode(ImageData* pdest, CopyScanlineFunc copyScanline = CopyScanlineDefault,
                           void* arg = 0) const;
    virtual Image* GetAsImage() = 0;
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
class RawImage : public Image
{
public:
    bool                    GetImageData(ImageData* pdata);
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
}}}
namespace Scaleform { namespace Render {
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DICommandQueue;
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    enum DrawableImageStateFlags
    {
        DIState_Mapped      = 0x00000001,
        DIState_MappedRead  = 0x00000002,
        DIState_CPUDirty    = 0x00000008,
        DIState_GPUDirty    = 0x00000010,
    };
    static bool             MapImageSource(ImageData* data, ImageBase* i);
protected:
    bool mapTextureRT(bool readOnly);
    ImageData& getMappedData();
    bool isMapped() const;
    bool ensureRenderableRT();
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
};
}}
namespace Scaleform { namespace Render {
struct DICommand
{
    friend class DICommandSet;
};
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
protected:
    friend class DrawableImage;
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
}}
namespace Scaleform { namespace Render {
class RenderQueueItem
{
};
}}
namespace Scaleform { namespace Render {
bool DrawableImage::MapImageSource(ImageData* data, ImageBase* i)
{
    if (!data || !i)
        return false;
    if (i->GetImageType() == Image::Type_DrawableImage)
    {
        DrawableImage* pdi = (DrawableImage*)i;
        if (pdi->isMapped() || (pdi->mapTextureRT(true)))
        {
            *data = pdi->getMappedData();
            return true;
        }
    }
    else if (i->GetImageType() == Image::Type_RawImage)
    {
        RawImage* image = (RawImage*)(i->GetAsImage());
        if ((image->GetFormat() == Image_B8G8R8A8) ||
            (image->GetFormat() == Image_R8G8B8A8))
        {
            image->GetImageData(data);
            return true;
        }
    }
    return false;
}
// @f4-second-body 0x1422dcdd0
bool DrawableImage::isMapped() const
{
    return (AtomicOps<unsigned>::Load_Acquire(&DrawableImageState) & (DIState_Mapped|DIState_MappedRead)) != 0;
}
// @f4-second-body 0x1422dce50
bool DrawableImage::mapTextureRT(bool readOnly)
{
    Lock::Locker lock(&pQueue->QueueLock);
    if (readOnly && MapImageSource(&MappedData, pDelegateImage))
    {
        DrawableImageState |= DIState_MappedRead;
        return isMapped();
    }
    if (pDelegateImage)
    {
        if (!ensureRenderableRT())
            return false;
    }
    if (pTexture)
    {
        if (pTexture->Map(&MappedData))
        {
            DrawableImageState |= (DIState_Mapped|DIState_MappedRead);
        }
    }
    return isMapped();
}
}}
}   // namespace f4m_1422dabe0

// @f4 0x1422db710
// Scaleform::Render::DrawableImage::Release   render_drawableimage.cpp:208
namespace f4m_1422db720 {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::DrawableImage release command vftable (no symbol-map name)
extern const void* const DAT_142ee7ba0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, const void* info = 0);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile long RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        C* operator->() const { return this->Value; }
        operator C*() const { return this->Value; }
    };

    typedef void* ThreadId;
    ThreadId GetCurrentThreadId();

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        void Clear()
        {
            if (pObject)
                pObject->Release();
            pObject = 0;
        }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class ImageUpdateSync;
        template <class T>
        class Matrix2x4;
        class TextureManager;
        class HAL;
        class Renderer2D;

        enum FenceType
        {
            FenceType_Vertex,
            FenceType_Fragment
        };

        class FenceImpl
        {
        public:
            bool IsPending(FenceType waitType) const;
            void WaitFence(FenceType waitType) const;
        };

        class Fence
        {
        public:
            void Release();

            bool IsPending(FenceType waitType) const
            {
                if (!HasData)
                    return false;
                return pImpl ? pImpl->IsPending(waitType) : false;
            }
            void WaitFence(FenceType waitType) const
            {
                if (!HasData)
                    return;
                if (pImpl)
                    pImpl->WaitFence(waitType);
            }

            FenceImpl* pImpl;
            unsigned short RefCount;
            bool HasData;
        };

        class Palette
        {
        public:
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            volatile long RefCount;
        };

        class RenderTarget
        {
        public:
            virtual ~RenderTarget();
            virtual void AddRef();
            virtual void Release();
        };

        class Texture
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void vf30();
            virtual void vf38();
            virtual void vf40();
            virtual void vf48();
            virtual void vf50();
            virtual void vf58();
            virtual void vf60();
            virtual void vf68();
            virtual void ImageUpdated();
        };

        enum ImageFormat
        {
            Image_None
        };

        template <class T>
        class Size
        {
        public:
            T Width, Height;
        };

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class Image : public ImageBase
        {
        public:
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };

        struct ImagePlane
        {
            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            unsigned char* pData;
        };

        class ImageData
        {
        public:
            ~ImageData() { freePlanes(); }

        private:
            void freePlanes();

        public:
            ImageFormat Format;
            unsigned int Use;
            unsigned char Flags;
            unsigned char LevelCount;
            unsigned short RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };

        struct Interfaces
        {
            Interfaces() : pTextureManager(0), pHAL(0), pRenderer2D(0), RenderThreadID(0) {}

            void SetUnset(const Interfaces& src)
            {
                if (src.pTextureManager)
                    pTextureManager = src.pTextureManager;
                if (src.pHAL)
                    pHAL = src.pHAL;
                if (src.pRenderer2D)
                    pRenderer2D = src.pRenderer2D;
                if (src.RenderThreadID)
                    RenderThreadID = src.RenderThreadID;
            }

            TextureManager* pTextureManager;
            HAL* pHAL;
            Renderer2D* pRenderer2D;
            ThreadId RenderThreadID;
        };

        class SF_NOVTABLE ThreadCommand : public RefCountVImpl
        {
        public:
            ThreadCommand() {}
            virtual void Execute() = 0;

            static void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
            static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        };

        class ThreadCommandQueue
        {
        public:
            virtual ~ThreadCommandQueue();
            virtual void PushThreadCommand(ThreadCommand* command);
            virtual void GetRenderInterfaces(Interfaces* p);
        };

        class DICommandQueue : public RefCountVImpl
        {
        public:
            char Pad10[0x60];
        };

        class DrawableImageContext : public RefCountVImpl
        {
        public:
            void GetRenderInterfaces(Interfaces* rifs)
            {
                pRTCommandQueue->GetRenderInterfaces(rifs);
                rifs->SetUnset(RenderInterfaces);
            }

            char Pad10[0x140];
            ThreadCommandQueue* pRTCommandQueue;
            char Pad158[0x48];
            Interfaces RenderInterfaces;
        };

        class DrawableImage : public Image, public ListNode<DrawableImage>
        {
        public:
            class SF_NOVTABLE ReleaseCommand : public ThreadCommand
            {
            public:
                ReleaseCommand(DrawableImage* pimage) : pImage(pimage) { *reinterpret_cast<const void* const**>(this) = DAT_142ee7ba0; }
                virtual void Execute();

                DrawableImage* pImage;
            };

            virtual ~DrawableImage();
            virtual void Release();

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

        // src: PC_PDB_2019 0x1422db720
        void DrawableImage::Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
            {
                pDelegateImage.Clear();

                Interfaces rifs;
                pContext->GetRenderInterfaces(&rifs);
                if (rifs.RenderThreadID != GetCurrentThreadId() && rifs.RenderThreadID)
                {
                    Ptr<ThreadCommand> cmd = *new ReleaseCommand(this);
                    pContext->pRTCommandQueue->PushThreadCommand(cmd.pObject);
                }
                else
                {
                    delete this;
                }
            }
        }
    }
}
}   // namespace f4m_1422db720

// @f4 0x1422dbbf0
// Scaleform::Render::DrawableImage::SetPixel32   render_drawableimage.cpp:972
namespace f4m_1422dbc00 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: DIChangesRequired (Render/Render_Context.h:839).
// src: PC_PDB_2019 0x1422dbc00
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
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(const Color &c)                                              { SetColor(c); }
    inline void            SetColor(const Color &c)                            { Raw = c.Raw; }
};
}}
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
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(const Size<T> &sz)                         { SetRect(sz); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Size<T> &sz)                       { SetRect(0, 0, sz.Width, sz.Height); }
    inline bool Contains(T x, T y) const              { return ((x<=x2)&&(x>=x1)&&(y<=y2)&&(y>=y1)); }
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
    void        SetPixel32(SInt32 x, SInt32 y, Color c);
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
struct DICommand_SetPixel32 : public DICommandImpl<DICommand_SetPixel32>
{
    UInt32                  X;
    UInt32                  Y;
    Color                   Fill;
    bool                    OverwriteAlpha;
    mutable bool            Result;
    DICommand_SetPixel32(DrawableImage* image, UInt32 x, UInt32 y, Color fill, bool alpha)
        : DICommandImpl<DICommand_SetPixel32>(image), X(x), Y(y), Fill(fill), OverwriteAlpha(alpha)
    {
    }
    virtual DICommandType GetType() const ;
    virtual unsigned GetCPUCaps() const ;
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
}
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
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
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
void DrawableImage::SetPixel32(SInt32 x, SInt32 y, Color c)
{
    if (!Rect<SInt32>(Size<SInt32>(ISize.Width-1, ISize.Height-1)).Contains(x, y))
        return;
    addCommand(DICommand_SetPixel32(this, x, y, c, true));
}
}}
}   // namespace f4m_1422dbc00

// @f4 0x1422dbd50
// Scaleform::Render::DrawableImage::SetPixel   render_drawableimage.cpp:965
namespace f4m_1422dbd60 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: DIChangesRequired (Render/Render_Context.h:839).
// src: PC_PDB_2019 0x1422dbd60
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
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(const Color &c)                                              { SetColor(c); }
    inline void            SetColor(const Color &c)                            { Raw = c.Raw; }
};
}}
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
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(const Size<T> &sz)                         { SetRect(sz); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Size<T> &sz)                       { SetRect(0, 0, sz.Width, sz.Height); }
    inline bool Contains(T x, T y) const              { return ((x<=x2)&&(x>=x1)&&(y<=y2)&&(y>=y1)); }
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
    void        SetPixel(SInt32 x, SInt32 y, Color c);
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
struct DICommand_SetPixel32 : public DICommandImpl<DICommand_SetPixel32>
{
    UInt32                  X;
    UInt32                  Y;
    Color                   Fill;
    bool                    OverwriteAlpha;
    mutable bool            Result;
    DICommand_SetPixel32(DrawableImage* image, UInt32 x, UInt32 y, Color fill, bool alpha)
        : DICommandImpl<DICommand_SetPixel32>(image), X(x), Y(y), Fill(fill), OverwriteAlpha(alpha)
    {
    }
    virtual DICommandType GetType() const ;
    virtual unsigned GetCPUCaps() const ;
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
}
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
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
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
void DrawableImage::SetPixel(SInt32 x, SInt32 y, Color c)
{
    if (!Rect<SInt32>(Size<SInt32>(ISize.Width-1, ISize.Height-1)).Contains(x, y))
        return;
    addCommand(DICommand_SetPixel32(this, x, y, c, false));
}
}}
}   // namespace f4m_1422dbd60

// @f4 0x1422dc340
// Scaleform::Render::DrawableImage::addToCPUModifiedList   render_drawableimage.cpp:346
namespace f4m_1422dc350 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: DrawableImageState (Render/Render_DrawableImage.h:349).
// src: PC_PDB_2019 0x1422dc350
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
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
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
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
    typedef ContextImpl::Entry          Entry;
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
    bool   DIChangesRequired;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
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
    enum DrawableImageStateFlags
    {
        DIState_Mapped      = 0x00000001,
        DIState_MappedRead  = 0x00000002,
        DIState_CPUDirty    = 0x00000008,
        DIState_GPUDirty    = 0x00000010,
    };
protected:
    void addToCPUModifiedList();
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
};
}}
namespace Scaleform { namespace Render {
struct DICommand
{
    friend class DICommandSet;
};
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
protected:
    friend class DrawableImage;
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
}}
namespace Scaleform { namespace Render {
void DrawableImage::addToCPUModifiedList()
{
    Lock::Locker lock(&pQueue->QueueLock);
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    if (!(DrawableImageState&DIState_CPUDirty))
    {
        DrawableImageState |= DIState_CPUDirty;
        pCPUModifiedNext = pQueue->pCPUModifiedImageList;
        pQueue->pCPUModifiedImageList = this;
    }
}
}}
}   // namespace f4m_1422dc350

// @f4 0x1422dc400
// Scaleform::Render::DrawableImage::addToGPUModifiedListRT   render_drawableimage.cpp:363
namespace f4m_1422dc410 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

namespace Scaleform {

class RefCountBase
{
public:
    virtual ~RefCountBase();
    virtual void AddRef();      // 0x08
    virtual void Release();     // 0x10
};

template <class T>
class Ptr
{
public:
    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    Ptr& operator=(T* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    T* pObject;
};

class LockSafe
{
public:
    void DoLock() { EnterCriticalSection(this); }
    void Unlock() { LeaveCriticalSection(this); }
    char cs[0x28];

    struct Locker
    {
        explicit Locker(LockSafe* plock) throw() { pLock = plock; pLock->DoLock(); }
        ~Locker() throw() { pLock->Unlock(); }
        LockSafe* pLock;
    };
};

namespace Render {

class DrawableImage;

class DICommandQueue
{
public:
    char pad00[0x60];
    Ptr<DrawableImage> pGPUModifiedHead;    // 0x60
    char pad68[8];
    LockSafe QueueLock;                     // 0x70
};

struct DIContextData
{
    char pad00[0x93];
    bool bGPUModified;                      // 0x93
};

class DrawableImageContext
{
public:
    char pad00[0x148];
    DIContextData* pData;                   // 0x148
};

class Image : public RefCountBase
{
public:
    char pad08[0x38];
};

class DrawableImage : public Image
{
public:
    void addToGPUModifiedListRT();

    char pad40[4];
    volatile unsigned int DrawableImageState;   // 0x44
    char pad48[8];
    DICommandQueue* pQueue;                     // 0x50
    char pad58[0xa0 - 0x58];
    Ptr<DrawableImage> pGPUModifiedNext;        // 0xa0
    char padA8[8];
    DrawableImageContext* pContext;             // 0xb0
};

// src: PC_PDB_2019 0x1422dc410
void DrawableImage::addToGPUModifiedListRT()
{
    LockSafe::Locker lock(&pQueue->QueueLock);
    if (pContext && pContext->pData)
        pContext->pData->bGPUModified = true;
    if (!(DrawableImageState & 0x10))
    {
        DrawableImageState |= 0x10;
        pGPUModifiedNext = pQueue->pGPUModifiedHead;
        pQueue->pGPUModifiedHead = this;
    }
}
}
}
}   // namespace f4m_1422dc410

// @f4 0x1422dcb50
// Scaleform::Render::DrawableImage::initialize   render_drawableimage.cpp:292
namespace f4m_1422dcb60 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp:290 (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Store_Release (Kernel/SF_Atomic.h:664), Store_Release (Kernel/SF_Atomic.h:719), Value (Kernel/SF_Atomic.h:733), RefCount (Kernel/SF_RefCount.h:70), DIChangesRequired (Render/Render_Context.h:839), DrawableImageState (Render/Render_DrawableImage.h:349).
// src: PC_PDB_2019 0x1422dcb60
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(const Color &c)                                              { SetColor(c); }
    inline void            SetColor(const Color &c)                            { Raw = c.Raw; }
    inline void            SetAlpha(UByte a)       { Channels.Alpha = a; }
};
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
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
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
class MemoryManager;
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
    volatile int    RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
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
    inline Ptr() : pObject(0)
    { }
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
    template<class R>
    inline const Ptr<C>& operator = (const Ptr<R> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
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
    inline Size()                      { }
    inline Size(const Size<T> &sz)     { SetSize(sz.Width, sz.Height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
    inline void SetSize(const Size<T> &sz)     { SetSize(sz.Width, sz.Height); }
    inline const Size<T>& operator =  ( const Size<T> &sz )   { SetSize(sz); return *this; }
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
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
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
};
struct ArrayDefaultPolicy
{
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual ~AcquireInterface() ;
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
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
class TextureManager;
class HAL;
class Renderer2D;
struct Interfaces
{
    TextureManager* pTextureManager;
    HAL*            pHAL;
    Renderer2D*     pRenderer2D;
    ThreadId        RenderThreadID;
    Interfaces(TextureManager* pmanager = 0, HAL* hal = 0, Renderer2D* r2d = 0, ThreadId rtid = 0)
        : pTextureManager(pmanager), pHAL(hal), pRenderer2D(r2d), RenderThreadID(rtid)
    { }
    void Clear()
    {
        pTextureManager = 0;
        pHAL = 0;
        pRenderer2D = 0;
        RenderThreadID = 0;
    }
};
class ThreadCommandQueue
{
public:
    virtual ~ThreadCommandQueue();
    virtual void PushThreadCommand(ThreadCommand* command);
    virtual void GetRenderInterfaces(Interfaces* p);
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
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
};
class Palette
{
public:
    void Release()  ;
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
};
class DepthStencilSurface;
class DepthStencilBuffer;
struct TextureFormat;
class TextureManager : public RefCountBase<TextureManager, StatRender_TextureManager_Mem>,
                       public ImageUpdateSync
{
public:
    virtual ~TextureManager();
    virtual Texture*              CreateTexture(ImageFormat format, unsigned mipLevels,
                                                const ImageSize& size,
                                                unsigned use, ImageBase* pimage = 0,
                                                MemoryManager* mmanager = 0);
    virtual unsigned              GetTextureFormatSupport() const;
    virtual unsigned              GetTextureUseCaps(ImageFormat format);
    virtual bool                  IsNonPow2Supported(ImageFormat, UInt16);
    virtual DepthStencilSurface*  CreateDepthStencilSurface(const ImageSize& size,
                                                            MemoryManager* manager = 0);
    virtual DepthStencilBuffer*   CreateDSBuffer(const ImageSize& size,
                                                 MemoryManager* manager = 0);
    virtual bool                  CanCreateTextureCurrentThread() const;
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
struct EntryListAccessor
{
};
typedef List2<Entry, EntryListAccessor> EntryList;
class EntryData
{
};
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
}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
};
class RenderTarget : public RenderBuffer
{
};
}}
namespace Scaleform { namespace Render {
enum FenceType
{
    FenceType_Vertex,
    FenceType_Fragment
};
class FenceImpl
{
};
class Fence
{
public:
    void Release();
};
}}
namespace Scaleform { namespace Render {
class TreeRoot;
class DICommandQueue;
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DrawableImage;
    friend class DICommandQueue;
public:
    Context*            GetControlContext() const { return pControlContext; }
    void                GetRenderInterfacesRT(Interfaces* p)
    {
        pRTCommandQueue->GetRenderInterfaces(p);
        if (IDefaults.pTextureManager)
            p->pTextureManager = IDefaults.pTextureManager;
        if (IDefaults.pHAL)
            p->pHAL = IDefaults.pHAL;
        if (IDefaults.pRenderer2D)
            p->pRenderer2D = IDefaults.pRenderer2D;
        if (IDefaults.RenderThreadID)
            p->RenderThreadID = IDefaults.RenderThreadID;
    }
protected:
    Context*     RContext;
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                    TreeRootKillListLock;
    ArrayLH<TreeRoot*>      TreeRootKillList;
    Ptr<DICommandQueue>     Queue;
    Interfaces  IDefaults;
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
protected:
    bool        createTextureFromManager(HAL* phal, TextureManager* tmanager);
    template<class C>
    void addCommand(const C& cmd);
    void initialize(ImageFormat format, const ImageSize &size, DrawableImageContext* dicontext);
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
        typedef char assertion_failed___FILE___298[2*!!(sizeof(C) < DIQueuePage::BufferSize)-1];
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
struct DICommand_CreateTexture : public DICommandImpl<DICommand_CreateTexture>
{
    DICommand_CreateTexture(DrawableImage* image)
        : DICommandImpl<DICommand_CreateTexture>(image)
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
void DrawableImage::initialize(ImageFormat format, const ImageSize &size,
                               DrawableImageContext* dicontext)
{
    pContext = dicontext;
    pRT = 0;

    Interfaces rifs;
    pContext->GetRenderInterfacesRT(&rifs);

    Format = format;
    ISize = size;

    pCPUModifiedNext = 0;
    pGPUModifiedNext = 0;

    pQueue = dicontext->Queue;

    if (!pDelegateImage)
    {
        if (rifs.pTextureManager && rifs.pTextureManager->CanCreateTextureCurrentThread())
        {
            if (!createTextureFromManager(rifs.pHAL, rifs.pTextureManager))
                return;
        }
        else
        {
            addCommand(DICommand_CreateTexture(this));
        }
    }
}
}}
}   // namespace f4m_1422dcb60

// @f4 0x1422dcdd0
// Scaleform::Render::DrawableImage::isMappedWithEmptyQueue   render_drawableimage.cpp:338
namespace f4m_1422dcde0 {
namespace Scaleform
{
// src: reasoned from the intrusive pointer representation.
template <class T>
class Ptr
{
public:
    T* operator->() const { return pObject; }
    bool operator!() const { return pObject == nullptr; }

private:
    T* pObject;
};

// src: reasoned from the linked image list.
template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

// src: reasoned from the Scaleform reference-counted base layout.
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();

protected:
    volatile int RefCount;
};

// src: reasoned from the queue's critical section.
class Lock
{
public:
    class Locker
    {
    public:
        explicit Locker(Lock* lock) : pLock(lock)
        {
            EnterCriticalSection(&pLock->Section);
        }

        ~Locker() { LeaveCriticalSection(&pLock->Section); }

    private:
        Lock* pLock;
    };

private:
    CRITICAL_SECTION Section;
};

namespace Render
{
class ColorPalette;
class DrawableImage;
class DrawableImageContext;
class Fence;
class ImageUpdateSync;
class RenderTarget;
class Texture;
struct DIQueuePage;
template <class T>
class Matrix2x4;

// src: PC_PDB_2019 0x1422dcde0
enum ImageFormat : unsigned int;

template <class T>
struct Size
{
    T Width;
    T Height;
};

// src: reasoned from the image data layout.
struct ImagePlane
{
    unsigned int Width;
    unsigned int Height;
    size_t Pitch;
    size_t DataSize;
    unsigned char* pData;
};

class ImageData
{
    ImageFormat Format;
    unsigned char Use;
    unsigned char Flags;
    unsigned char LevelCount;
    unsigned short RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<ColorPalette> pPalette;
    ImagePlane Plane0;
};

// src: reasoned from the image base size and the texture and matrix methods.
class ImageBase : public RefCountVImpl
{
};

class Image : public ImageBase
{
    Ptr<Texture> pTexture;
    ImageUpdateSync* pUpdateSync;
    Matrix2x4<float>* pInverseMatrix;
};

// src: reasoned from the queue's page lists and capture operations.
class DICommandQueue : public RefCountVImpl
{
public:
    // src: PC_PDB_2019 0x1423f6360
    bool isQueueEmpty_NTS() const;

private:
    Ptr<DrawableImageContext> pContext;
    Ptr<DrawableImage> pCPUModifiedImage;
    Ptr<DrawableImage> pGPUModifiedImage;
    ListNode<DIQueuePage> ActivePages;
    ListNode<DIQueuePage> CapturedPages;
    ListNode<DIQueuePage> FreePages;
    ListNode<DIQueuePage> ExecutingPages;
    unsigned int PageCount;
    unsigned int FreePageCount;

public:
    Lock QueueLock;
};

// src: PC_PDB_2019 0x1422dcde0
class DrawableImage : public Image, public ListNode<DrawableImage>
{
protected:
    bool isMappedWithEmptyQueue() const;

private:
    // src: reasoned from the mapped-state mask.
    enum State
    {
        State_Mapped = 1,
        State_MappedReadOnly = 2,
    };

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

// src: PC_PDB_2019 0x1422dcde0
bool DrawableImage::isMappedWithEmptyQueue() const
{
    if ((DrawableImageState & (State_Mapped | State_MappedReadOnly)) && !pFence)
    {
        Lock::Locker lock(&pQueue->QueueLock);
        return pQueue->isQueueEmpty_NTS();
    }
    return false;
}
}
}
}   // namespace f4m_1422dcde0

// @f4 0x1422dce40
// Scaleform::Render::DrawableImage::mapTextureRT   render_drawableimage.cpp:449
namespace f4m_1422dce50 {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
}

namespace Scaleform {
namespace Render {
class ImageData {
public:
    char pad00[0x50];
};
class ImageBase {};

struct Texture_1422dce50 {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60();
    virtual bool Map(ImageData* pdata, unsigned int mipLevel, unsigned int levelCount); // +0x68
};

struct Context_1422dce50 {
    char pad00[0x70];
    char CritSec[0x28]; // +0x70
};

struct LockLocker {
    void* pCS;
    LockLocker(void* cs) : pCS(cs) { EnterCriticalSection(pCS); }
    ~LockLocker() { LeaveCriticalSection(pCS); }
};

class DrawableImage {
public:
    char pad00[0x10];
    Texture_1422dce50* volatile pTexture; // +0x10
    char pad18[0x2C];
    volatile unsigned int Flags;          // +0x44
    char pad48[0x08];
    Context_1422dce50* pContext;          // +0x50
    ImageData MappedData;                 // +0x58..+0xA8
    ImageBase* pImageSrc;                 // +0xA8

    static bool MapImageSource(ImageData* pdata, ImageBase* psrc);
protected:
    bool ensureRenderableRT();
public:
    bool Map_1422dce50(bool allowDirect);
};

bool DrawableImage::Map_1422dce50(bool allowDirect) {
    LockLocker lock(pContext->CritSec);
    if (allowDirect && MapImageSource(&MappedData, pImageSrc)) {
        Flags |= 2;
    } else {
        if (pImageSrc && !ensureRenderableRT()) {
            return false;
        }
        if (pTexture && pTexture->Map(&MappedData, 0, 0)) {
            Flags |= 3;
        }
    }
    return (Flags & 3) != 0;
}
}
}
}   // namespace f4m_1422dce50

// @f4 0x1422dcef0
// Scaleform::Render::DrawableImageContext::processTreeRootKillList   render_drawableimage.cpp:131
namespace f4m_1422dcf00 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422dcf00
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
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
template<class T>
class AtomicValueBase
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
class SysAllocPaged : public SysAllocBase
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
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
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
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
    static void*   Alloc(const void* pheapAddr, UPInt size, const char*, unsigned);
    static void*   Realloc(void* p, UPInt newSize, const char*, unsigned);
    static void Free(void *p)
    {
        Memory::Free(p);
    }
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
    static void Construct(void* p, const T& source);
    static void ConstructArray(void* p, UPInt count);
    static void Destruct(T* p);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() ;
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const ;
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    UPInt GetCapacity() const;
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "c:\\users\\chaosen3\\f4decomp\\ext\\scaleform_gfx_4328\\src\\kernel\\SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "c:\\users\\chaosen3\\f4decomp\\ext\\scaleform_gfx_4328\\src\\kernel\\SF_Array.h", 142);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "c:\\users\\chaosen3\\f4decomp\\ext\\scaleform_gfx_4328\\src\\kernel\\SF_Array.h", 161);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Clear()                     { Data.Resize(0); }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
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
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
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
    void            destroyHelper();
public:
    inline void         Release()     { if (--RefCount == 0) destroyHelper(); }
};
struct EntryListAccessor
{
};
typedef List2<Entry, EntryListAccessor> EntryList;
class EntryData
{
};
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
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
private:
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool   CaptureCalled;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
protected:
    void processTreeRootKillList();
    Context*     RContext;
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                    TreeRootKillListLock;
    ArrayLH<TreeRoot*>      TreeRootKillList;
};
}}
namespace Scaleform { namespace Render {
void DrawableImageContext::processTreeRootKillList()
{
    if (!RContext)
        return;
    Lock::Locker lock(&TreeRootKillListLock);
    for ( UPInt i = 0; i < TreeRootKillList.GetSize(); ++i )
    {
        TreeRootKillList[i]->Release();
    }
    TreeRootKillList.Clear();
}
}}
}   // namespace f4m_1422dcf00

// @f4 0x1422dd1b0
// Scaleform::Render::DrawableImage::unmapTextureRT   render_drawableimage.cpp:564
namespace f4m_1422dd1c0 {
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

namespace Scaleform {

class Mutex
{
public:
    _RTL_CRITICAL_SECTION cs;

    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* mutex) { pMutex = mutex; pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };
};

template <class C>
class Ptr
{
public:
    C* pObject;
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

namespace Render {

class Texture
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Unmap();
};

class DICommandQueue
{
public:
    char Header[0x70];
    Mutex QueueLock;
};

enum DrawableImageStateFlags
{
    DIState_Mapped = 0x3
};

class DrawableImage
{
public:
    void* vfptr;
    unsigned RefCount;
    Texture* volatile pTexture;  // shared with the render thread, read twice
    char Pad[0x2C];
    volatile unsigned DrawableImageState;
    bool Transparent;
    Ptr<DICommandQueue> pQueue;

protected:
    void unmapTextureRT();
};

// src: PC_PDB_2019 0x1422dd1c0
void DrawableImage::unmapTextureRT()
{
    Mutex::Locker lock(&pQueue->QueueLock);
    if ((DrawableImageState & DIState_Mapped) && pTexture)
    {
        pTexture->Unmap();
        DrawableImageState &= ~DIState_Mapped;
    }
}

}
}
}   // namespace f4m_1422dd1c0

// @f4 0x1422dd310
// Scaleform::Render::DrawableImage::updateStagingTargetRT   render_drawableimage.cpp:588
namespace f4m_1422dd320 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp, DrawableImage::updateStagingTargetRT
// src: PC_PDB_2019 0x1422dd320
// Note: volatile is copied from the library's own declaration: Value (Kernel/SF_Atomic.h:733), DrawableImageState (Render/Render_DrawableImage.h:349).

extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
}

namespace Scaleform {

namespace Render {

class Fence;
class RenderSync {
public:
    Fence* InsertFence();
};
class Fence {
public:
    void* Data;
    unsigned short RefCount;
    unsigned char HasData;
    void AddRef() { RefCount++; }
    void Release();
};
class HAL {
public:
    virtual void hv0();
    virtual void hv1();
    virtual void hv2();
    virtual void hv3();
    virtual void hv4();
    virtual void hv5();
    virtual void hv6();
    virtual void hv7();
    virtual void hv8();
    virtual void hv9();
    virtual void hv10();
    virtual void hv11();
    virtual void hv12();
    virtual void hv13();
    virtual void hv14();
    virtual void hv15();
    virtual void hv16();
    virtual void hv17();
    virtual void hv18();
    virtual void hv19();
    virtual void hv20();
    virtual void hv21();
    virtual void hv22();
    virtual void hv23();
    virtual void hv24();
    virtual void hv25();
    virtual void hv26();
    virtual void hv27();
    virtual void hv28();
    virtual void hv29();
    virtual void hv30();
    virtual void hv31();
    virtual void hv32();
    virtual void hv33();
    virtual void hv34();
    virtual void hv35();
    virtual void hv36();
    virtual void hv37();
    virtual void hv38();
    virtual void hv39();
    virtual void hv40();
    virtual void hv41();
    virtual void hv42();
    virtual void hv43();
    virtual void hv44();
    virtual void hv45();
    virtual void hv46();
    virtual void hv47();
    virtual void hv48();
    virtual void hv49();
    virtual void hv50();
    virtual void hv51();
    virtual void hv52();
    virtual void hv53();
    virtual void hv54();
    virtual void hv55();
    virtual void hv56();
    virtual void hv57();
    virtual void hv58();
    virtual void hv59();
    virtual void hv60();
    virtual void hv61();
    virtual void hv62();
    virtual void hv63();
    virtual void hv64();
    virtual RenderSync* GetRenderSync();
};
class Renderer2D;
class TextureManager;
typedef size_t ThreadId;
struct Interfaces {
    TextureManager* pTextureManager;
    HAL*            pHAL;
    Renderer2D*     pRenderer2D;
    ThreadId        RenderThreadID;
    Interfaces(TextureManager* pmanager = 0, HAL* hal = 0, Renderer2D* r2d = 0, ThreadId rtid = 0)
        : pTextureManager(pmanager), pHAL(hal), pRenderer2D(r2d), RenderThreadID(rtid)
    { }
};
class ThreadCommandQueue {
public:
    virtual ~ThreadCommandQueue() {}
    virtual void v1();
    virtual void GetRenderInterfaces(Interfaces* p);
};
class RenderTargetData;
class RenderTarget {
public:
    char pad[0x20];
    RenderTargetData* pRenderTargetData;
    RenderTargetData* GetRenderTargetData() const { return pRenderTargetData; }
};
class Texture {
public:
    virtual ~Texture() {}
    virtual void tv1();
    virtual void tv2();
    virtual void tv3();
    virtual void tv4();
    virtual void tv5();
    virtual void tv6();
    virtual void tv7();
    virtual void tv8();
    virtual void tv9();
    virtual void tv10();
    virtual void tv11();
    virtual void tv12();
    virtual void tv13();
    virtual void Unmap();
    virtual void tv15();
    virtual void UpdateStagingData(RenderTargetData* prtdata);
};
class DICommandQueue {
public:
    char pad[0x70];
    struct { char cs[40]; } QueueLock;
};
class DrawableImageContext {
public:
    char pad[0x150];
    ThreadCommandQueue* pRTCommandQueue;
    char pad2[0x1a0 - 0x158];
    Interfaces IDefaults;
    void GetRenderInterfacesRT(Interfaces* p)
    {
        pRTCommandQueue->GetRenderInterfaces(p);
        if (IDefaults.pTextureManager)
            p->pTextureManager = IDefaults.pTextureManager;
        if (IDefaults.pHAL)
            p->pHAL = IDefaults.pHAL;
        if (IDefaults.pRenderer2D)
            p->pRenderer2D = IDefaults.pRenderer2D;
        if (IDefaults.RenderThreadID)
            p->RenderThreadID = IDefaults.RenderThreadID;
    }
};
template<class T> class AtomicPtr {
public:
    T* volatile Value;
    inline T* operator->() const { return Value; }
    inline operator T*() const { return Value; }
};
template<class C> class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    C* operator->() const { return pObject; }
    Ptr& operator=(C* p) { if (p) p->AddRef(); if (pObject) pObject->Release(); pObject = p; return *this; }
    operator C*() const { return pObject; }
};
}

class Lock {
public:
    char cs[40];
    class Locker {
    public:
        Lock* pLock;
        Locker(Lock* plock) : pLock(plock) { EnterCriticalSection(pLock); }
        ~Locker() { LeaveCriticalSection(pLock); }
    };
};

namespace Render {

class DrawableImage {
public:
    char pad0[0x10];
    AtomicPtr<Texture> pTexture;
    char pad1[0x44 - 0x18];
    volatile unsigned DrawableImageState;
    char pad2[0x50 - 0x48];
    DICommandQueue* pQueueRaw;
    char pad3[0xb0 - 0x58];
    DrawableImageContext* pContext;
    RenderTarget* pRT;
    Ptr<Fence> pFence;

    enum { DIState_Mapped = 1, DIState_MappedRead = 2 };
    bool isMapped() const { return (DrawableImageState & (DIState_Mapped|DIState_MappedRead)) != 0; }
    void unmapTextureRT();
    void updateStagingTargetRT();
};

inline void DrawableImage::unmapTextureRT()
{
    Lock::Locker lock((Lock*)&pQueueRaw->QueueLock);
    if (isMapped() && pTexture)
    {
        pTexture->Unmap();
        DrawableImageState &= ~(DIState_Mapped|DIState_MappedRead);
    }
}

void DrawableImage::updateStagingTargetRT()
{
    if ( pTexture )
    {
        Interfaces rifs;
        pContext->GetRenderInterfacesRT(&rifs);

        unmapTextureRT();
        pTexture->UpdateStagingData((RenderTargetData*)pRT->GetRenderTargetData());

        if (rifs.pHAL->GetRenderSync())
            pFence = rifs.pHAL->GetRenderSync()->InsertFence();
    }
}

}}
}   // namespace f4m_1422dd320
