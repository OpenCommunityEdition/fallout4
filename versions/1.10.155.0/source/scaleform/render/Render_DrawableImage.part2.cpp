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

