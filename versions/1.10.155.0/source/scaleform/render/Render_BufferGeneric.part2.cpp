#include "f4_common.h"
#include <new>

// @f4 0x14233cd10
// Scaleform::Render::RBGenericImpl::RenderTarget::RenderTarget   render_buffergeneric.h:209
#pragma push_macro("SF_NOVTABLE")
namespace f4m_14233cd20 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// vftables of Render::RenderBuffer, Render::RenderTarget and RBGenericImpl::RenderTarget
extern const void* const DAT_142ebb990[];
extern const void* const DAT_142ebb9a8[];
extern const void* const DAT_142eeb808[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }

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
        class Texture
        {
        public:
            void AddRef();
        };

        class RenderBufferManager;
        class RenderTargetData;

        enum RenderBufferType
        {
            RBuffer_Default
        };

        enum RenderTargetStatus
        {
            RTS_Available
        };

        template <class T>
        class Size
        {
        public:
            Size(const Size& s) { SetSize(s.Width, s.Height); }
            void SetSize(T w, T h) { Width = w; Height = h; }
            T Width, Height;
        };

        template <class T>
        class Rect
        {
        public:
            Rect(T l, T t, T r, T b) : x1(l), y1(t), x2(r), y2(b) {}

            T x1, y1, x2, y2;
        };

        class SF_NOVTABLE RenderBuffer : public RefCountBase<RenderBuffer, 2>
        {
        public:
            RenderBuffer(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize)
                : Type(type), pManager(manager), pRenderTargetData(0), BufferSize((*reinterpret_cast<const void* const**>(this) = DAT_142ebb990, bufferSize))
            {
            }

            RenderBufferType Type;
            RenderBufferManager* pManager;
            RenderTargetData* pRenderTargetData;
            Size<unsigned long> BufferSize;
        };

        class SF_NOVTABLE RenderTarget : public RenderBuffer
        {
        public:
            RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize)
                : RenderBuffer(manager, type, bufferSize),
                  ViewRect((*reinterpret_cast<const void* const**>(this) = DAT_142ebb9a8, 0), 0, bufferSize.Width, bufferSize.Height)
            {
            }

            Rect<int> ViewRect;
        };

        namespace RBGenericImpl
        {
            class RenderBufferManager;

            class CacheData : public ListNode<CacheData>
            {
            public:
                CacheData(Render::RenderBuffer* buffer) : ListNode<CacheData>(), pBuffer(buffer), unk58(0), unk60(0) {}

                Render::RenderBuffer* pBuffer;
                void* unk58;
                void* unk60;
            };

            // The game's RenderTarget vftables (three levels) have no symbol-map names,
            // so each ctor stores its own by hand.
            class SF_NOVTABLE RenderTarget : public Render::RenderTarget, public CacheData
            {
            public:
                RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize);

                Ptr<Texture> pTexture;
                RenderTargetStatus RTStatus;
            };

            // src: PC_PDB_2019 0x14233cd20
            RenderTarget::RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize)
                : Render::RenderTarget((Render::RenderBufferManager*)manager, type, bufferSize), CacheData(this),
                  pTexture((*reinterpret_cast<const void* const**>(this) = DAT_142eeb808, (Texture*)0)), RTStatus(RTS_Available)
            {
            }
        }
    }
}
}   // namespace f4m_14233cd20
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14233d1a0
// Scaleform::Render::RBGenericImpl::RenderBufferManager::CreateDepthStencilBuffer   render_buffergeneric.cpp:278
namespace f4m_14233d1b0 {
namespace Scaleform {
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
    volatile int RefCount;
    RefCountImplCore() : RefCount(1) {}
};
class RefCountVImpl : public RefCountImplCore {
public:
    virtual void AddRef();
    virtual void Release();
};
struct MemoryHeap {
    struct Methods {
        void* allocationMethods[14];
        void* (*AllocAutoHeap)(MemoryHeap*, const void*, size_t, const unsigned*);
    } *methods;
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Render {
template<class T> class Size {
public:
    T Width, Height;
    Size(T w, T h) : Width(w), Height(h) {}
    Size(const Size& s) : Width(s.Width), Height(s.Height) {}
};
typedef Size<unsigned long> ImageSize;
enum RenderBufferType { TemporaryDepth = 5, PermanentDepth = 6 };
enum ImageFormat { NoFormat };
class DepthStencilSurface : public RefCountVImpl {};
// The nonvirtual release call binds to this copy of the implementation.
extern void Scaleform_RefCountImpl_Release(void* self);
struct SurfaceRef {
    DepthStencilSurface* ptr;
    SurfaceRef(DepthStencilSurface* p) : ptr(p) {}
    ~SurfaceRef() { if (ptr) Scaleform_RefCountImpl_Release(ptr); }
};
struct TextureManager {
    struct Methods {
        void* textureMethods[5];
        DepthStencilSurface* (*CreateDepthStencilSurface)(TextureManager*, const ImageSize&, void*);
    } *methods;
};
class RenderBufferManager : public RefCountVImpl {};
class RenderBuffer : public RefCountVImpl {
public:
    virtual ~RenderBuffer();
    const RenderBufferType Type;
    RenderBufferManager* pManager;
    void* pRenderTargetData;
    ImageSize BufferSize;
    RenderBuffer(RenderBufferManager* manager, RenderBufferType type, const ImageSize& size)
        : Type(type), pManager(manager), pRenderTargetData(0), BufferSize(size.Width, size.Height) {}
};
class __declspec(novtable) DepthStencilBuffer : public RenderBuffer {
public:
    DepthStencilBuffer(RenderBufferManager* manager, RenderBufferType type, const ImageSize& size)
        : RenderBuffer(manager, type, size) {}
};

namespace RBGenericImpl {
enum RBCacheListType { Unlisted, InUse };
enum DSSizeMode { Rounded, Exact };
struct ListNode {
    ListNode* pPrev;
    ListNode* pNext;
};
class CacheData : public ListNode {
public:
    RenderBuffer* pBuffer;
    RBCacheListType ListType;
    ImageFormat Format;
    size_t DataSize;
    CacheData(RenderBuffer* buffer) : ListNode(), pBuffer(buffer),
        ListType(Unlisted), Format(NoFormat), DataSize(0) {}
    void Remove() {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pNext = pPrev = reinterpret_cast<ListNode*>(-1);
    }
};
struct CacheList : ListNode {
    void PushFront(CacheData* item) {
        item->pNext = pNext;
        item->pPrev = this;
        pNext->pPrev = item;
        pNext = item;
    }
};
class DepthStencilBuffer : public Render::DepthStencilBuffer, public CacheData {
public:
    virtual ~DepthStencilBuffer();
    SurfaceRef pSurface;
    DepthStencilBuffer(Render::RenderBufferManager* manager, RenderBufferType type, const ImageSize& size)
        : Render::DepthStencilBuffer(manager, type, size), CacheData(this), pSurface(0) {}
};
// The surface initializer shares the texture initializer's entry point.
extern void RBGenericImpl_DepthStencilBuffer_initSurface(DepthStencilBuffer* self, DepthStencilSurface* surface);
class RenderBufferManager : public Render::RenderBufferManager {
public:
    TextureManager* pTextureManager;
    size_t CtorReuseLimit, ReuseLimit, AbsoluteLimit, AllocSize;
    ImageFormat DefImageFormat;
    bool RequirePow2;
    DSSizeMode DepthStencilSizeMode;
    CacheList BufferCache[7];

    enum ReserveSpaceResult { Reuse, Allocate, Failed };
protected:
    ReserveSpaceResult reserveSpace(CacheData** pdata, const ImageSize& size, RenderBufferType type,
                                    ImageFormat format, size_t requestSize);
    static unsigned long Align(unsigned long x) {
        x = (x + 31) & ~31ul;
        return x < 32 ? 32 : x;
    }
    ImageSize RoundSize(const ImageSize& size) const {
        if (RequirePow2) {
            unsigned long w = 1, h = 1;
            while (w < size.Width) w *= 2;
            while (h < size.Height) h *= 2;
            return ImageSize(w, h);
        }
        return ImageSize(Align(size.Width), Align(size.Height));
    }
public:
    virtual Render::DepthStencilBuffer* CreateDepthStencilBuffer(const ImageSize& size, bool temporary);
};

// src: PC_PDB_2019 0x14233d1b0
Render::DepthStencilBuffer* RenderBufferManager::CreateDepthStencilBuffer(const ImageSize& size, bool temporary)
{
    if (!pTextureManager)
        return 0;

    CacheData* data = 0;
    DepthStencilBuffer* buffer = 0;
    ImageSize roundedSize = DepthStencilSizeMode == Exact ? ImageSize(size) : RoundSize(size);
    size_t requestSize = roundedSize.Width * roundedSize.Height * 4;
    ReserveSpaceResult result = temporary ?
        reserveSpace(&data, roundedSize, TemporaryDepth, NoFormat, requestSize) : Allocate;
    switch (result) {
    case Reuse: {
        CacheData* entry = data;
        entry->Remove();
        entry->ListType = InUse;
        BufferCache[InUse].PushFront(entry);
        buffer = static_cast<DepthStencilBuffer*>(entry->pBuffer);
        buffer->AddRef();
        break;
    }
    case Allocate:
        SurfaceRef surface(pTextureManager->methods->CreateDepthStencilSurface(
            pTextureManager, roundedSize, 0));
        if (surface.ptr) {
            unsigned stat = 72;
            void* memory = Scaleform_Memory_pGlobalHeap->methods->AllocAutoHeap(Scaleform_Memory_pGlobalHeap, this, sizeof(DepthStencilBuffer), &stat);
            buffer = new (memory) DepthStencilBuffer(this, temporary ? TemporaryDepth : PermanentDepth, roundedSize);
            if (buffer) {
                RBGenericImpl_DepthStencilBuffer_initSurface(buffer, surface.ptr);
                if (temporary) {
                    CacheData* item = buffer;
                    item->ListType = InUse;
                    BufferCache[InUse].PushFront(item);
                    AllocSize += requestSize;
                }
                buffer->DataSize = requestSize;
            }
        }
        break;
    }
    return buffer;
}
}
}
}
}   // namespace f4m_14233d1b0

// @f4 0x14233dcc0
// Scaleform::Render::RBGenericImpl::RenderBufferManager::createRenderTarget   render_buffergeneric.cpp:193
#pragma push_macro("SF_NOVTABLE")
namespace f4m_14233dcd0 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// vftables of Render::RenderBuffer, Render::RenderTarget and RBGenericImpl::RenderTarget
extern const void* const DAT_142ebb990[];
extern const void* const DAT_142ebb9a8[];
extern const void* const DAT_142eeb808[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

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
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo& info);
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

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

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
        class Texture : public RefCountVImpl
        {
        };

        enum ImageFormat
        {
            Image_None
        };

        class RenderBufferManager;
        class RenderTargetData;

        enum RenderBufferType
        {
            RBuffer_Default
        };

        enum RenderTargetStatus
        {
            RTS_Available
        };

        template <class T>
        class Size
        {
        public:
            Size(const Size& s) { SetSize(s.Width, s.Height); }
            void SetSize(T w, T h) { Width = w; Height = h; }
            T Width, Height;
        };

        template <class T>
        class Rect
        {
        public:
            Rect(T l, T t, T r, T b) : x1(l), y1(t), x2(r), y2(b) {}
            Rect(const Size<unsigned long>& sz) { SetRect(sz); }
            void SetRect(const Size<unsigned long>& sz) { T w = (T)sz.Width; T h = (T)sz.Height; SetRect(0, 0, w, h); }
            void SetRect(T l, T t, T r, T b)
            {
                x1 = l;
                y1 = t;
                x2 = r;
                y2 = b;
            }

            T x1, y1, x2, y2;
        };

        class SF_NOVTABLE RenderBuffer : public RefCountBase<RenderBuffer, 2>
        {
        public:
            RenderBuffer(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize)
                : Type(type), pManager(manager), pRenderTargetData(0), BufferSize((*reinterpret_cast<const void* const**>(this) = DAT_142ebb990, bufferSize))
            {
            }

            RenderBufferType Type;
            RenderBufferManager* pManager;
            RenderTargetData* pRenderTargetData;
            Size<unsigned long> BufferSize;
        };

        class SF_NOVTABLE RenderTarget : public RenderBuffer
        {
        public:
            RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize)
                : RenderBuffer(manager, type, bufferSize),
                  ViewRect((*reinterpret_cast<const void* const**>(this) = DAT_142ebb9a8, 0), 0, bufferSize.Width, bufferSize.Height)
            {
            }

            Rect<int> ViewRect;
        };

        namespace RBGenericImpl
        {
            class RenderTarget;

            class RenderBufferManager
            {
            protected:
                RenderTarget* createRenderTarget(const Size<unsigned long>& size, RenderBufferType type, ImageFormat format, Texture* texture);
            };

            class CacheData : public ListNode<CacheData>
            {
            public:
                CacheData(Render::RenderBuffer* buffer) : ListNode<CacheData>(), pBuffer(buffer), unk58(0), Format(Image_None), unk60(0) {}

                Render::RenderBuffer* pBuffer;
                unsigned unk58;
                ImageFormat Format;
                void* unk60;
            };

            // The game's RenderTarget vftables (three levels) have no symbol-map names,
            // so each ctor stores its own by hand.
            class SF_NOVTABLE RenderTarget : public Render::RenderTarget, public CacheData
            {
            public:
                RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize);

                static void* operator new(UPInt size, const void* paddr) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(paddr, size, AllocInfo(72)); }
                static void operator delete(void* p, const void* paddr);

                Ptr<Texture> pTexture;
                RenderTargetStatus RTStatus;
            };

            inline RenderTarget::RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize)
                : Render::RenderTarget((Render::RenderBufferManager*)manager, type, bufferSize), CacheData(this),
                  pTexture((*reinterpret_cast<const void* const**>(this) = DAT_142eeb808, (Texture*)0)), RTStatus(RTS_Available)
            {
            }

            // src: PC_PDB_2019 0x14233dcd0
            RenderTarget* RenderBufferManager::createRenderTarget(const Size<unsigned long>& size, RenderBufferType type, ImageFormat format, Texture* texture)
            {
                RenderTarget* prt = new (this) RenderTarget(this, type, size);
                if (prt)
                {
                    prt->Format = format;
                    prt->pTexture = texture;
                    prt->ViewRect.SetRect(size);
                }
                return prt;
            }
        }
    }
}
}   // namespace f4m_14233dcd0
#pragma pop_macro("SF_NOVTABLE")
