#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x142431820
// Scaleform::Render::FontCacheHandleManager::FontCacheHandleManager   render_fontcachehandle.h:43
namespace f4m_142431830 {
// Scaleform::Render::FontCacheHandleManager vftable
extern const void* const DAT_142f1b1f8[];

namespace Scaleform
{
    class MemoryHeap;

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

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);

        char cs[40];
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    namespace Render
    {
        class FontCacheHandle;
        class GlyphCache;

        // The game's FontCacheHandleManager vftable (DAT_142f1b1f8) has no symbol-map name,
        // so the ctor stores it by hand (before FontLock is constructed, like the real one).
        class __declspec(novtable) FontCacheHandleManager : public RefCountBase<FontCacheHandleManager, 75>
        {
        public:
            FontCacheHandleManager(MemoryHeap* renderHeap, GlyphCache* q);

            Lock FontLock;
            List<FontCacheHandle, FontCacheHandle> Fonts[2];
            MemoryHeap* pRenderHeap;
            GlyphCache* pCache;
        };

        // src: PC_PDB_2019 0x142431830
        FontCacheHandleManager::FontCacheHandleManager(MemoryHeap* renderHeap, GlyphCache* q)
            : FontLock((*reinterpret_cast<const void* const**>(this) = DAT_142f1b1f8, 0u)), pRenderHeap(renderHeap), pCache(q)
        {
        }
    }
}
}   // namespace f4m_142431830

// @f4 0x142431890
// Scaleform::Render::GlyphCache::GlyphCache   render_glyphcache.cpp:248
namespace f4m_1424318a0 {
// Q14: the virtual tables of GlyphCache, of its notifier and of its vertex paths have no names in the shared symbol
// map yet, so the constructors below are given them by address. GlyphCache's primary table is stored over
// RefCountImplCore's by RefCountBase (the derived classes are novtable, so the compiler stores no other); the
// interface bases, the notifier and the paths hold their table as a plain member.
extern const void* const DAT_142f1b1b8[];   // GlyphCache (primary)
extern const void* const DAT_142f1b1c0[];   // GlyphCache in CacheBase
extern const void* const DAT_142f1b1d0[];   // GlyphCache in GlyphCacheConfig
extern const void* const DAT_142f1b198[];   // GlyphCache::EvictNotifier
extern const void* const DAT_142eeae60[];   // VertexPath

namespace Scaleform {

class MemoryHeap;

class Log {
public:
    static Log* Scaleform_Log_GetGlobalLog();   // GetGlobalLog
    static Log* GetDefaultLog();
};

class RefCountImplCore {
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;   // SF_RefCount.h:70
};

template <class T, int Stat>
class __declspec(novtable) RefCountBase : public RefCountImplCore {
public:
    // Q14: stores the derived class's table where the compiler would (see the tables above).
    explicit RefCountBase(const void* apVTable) { *reinterpret_cast<const void**>(this) = apVTable; }
};

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

template <class T>
struct List {
    List()
    {
        Root.pNext = Root.pPrev = static_cast<T*>(&Root);
    }

    ListNode<T> Root;
};

}

extern const unsigned int FontSizeRamp_f[];   // FontSizeRamp: the font size where each map step starts

namespace Scaleform {
namespace Render {

class HAL;
class PrimitiveFillManager;
class TextureManager;
class RQCacheInterface;
class GlyphCache;

struct TextMeshProviderBase {
    void* link;
};

class TextMeshProvider : public TextMeshProviderBase, public ListNode<TextMeshProvider> {
};

struct VectorGlyphShapeBase {
    char data[0x28];
};

class VectorGlyphShape : public VectorGlyphShapeBase, public ListNode<VectorGlyphShape> {
};

class CacheBase {
public:
    explicit CacheBase(const void* apVTable) : pVTable(apVTable) {}   // Q14 (see the tables above)

    const void* pVTable;
};

class GlyphCacheConfig {
public:
    explicit GlyphCacheConfig(const void* apVTable) : pVTable(apVTable) {}   // Q14 (see the tables above)

    const void* pVTable;
};

struct GlyphCacheParams {
    GlyphCacheParams()
        : TextureWidth(1024), TextureHeight(1024), MaxNumTextures(1), MaxSlotHeight(48), SlotPadding(2),
          TexUpdWidth(256), TexUpdHeight(512), MaxRasterScale(1.0f), MaxVectorCacheSize(500),
          FauxItalicAngle(0.25f), FauxBoldRatio(0.045f), OutlineRatio(0.01f), ShadowQuality(1.0f),
          UseAutoFit(true), UseVectorOnFullCache(true), FenceWaitOnFullCache(true)
    {
    }

    uint32_t TextureWidth;
    uint32_t TextureHeight;
    uint32_t MaxNumTextures;
    uint32_t MaxSlotHeight;
    uint32_t SlotPadding;
    uint32_t TexUpdWidth;
    uint32_t TexUpdHeight;
    float MaxRasterScale;
    uint32_t MaxVectorCacheSize;
    float FauxItalicAngle;
    float FauxBoldRatio;
    float OutlineRatio;
    float ShadowQuality;
    bool UseAutoFit;
    bool UseVectorOnFullCache;
    bool FenceWaitOnFullCache;
};

struct ImagePlane {
    ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

    uint32_t Width;
    uint32_t Height;
    uint64_t Pitch;
    uint64_t DataSize;
    uint8_t* pData;
};

class Palette;

struct PalettePtr {
    PalettePtr() : pObject(0) {}

    Palette* pObject;
};

struct ImageData {
    ImageData() : Format(0), Flags(0), LevelCount(1), RawPlaneCount(0), pPlanes(&Plane0) {}

    uint8_t Format;
    uint8_t Flags;
    uint8_t LevelCount;
    uint8_t RawPlaneCount;
    ImagePlane* pPlanes;
    PalettePtr pPalette;
    ImagePlane Plane0;
};

struct GlyphTextureMapper {
    GlyphTextureMapper()
        : Method(0), TextureId(0), pTexture(0), pRawImage(0), NumGlyphs(0), pMapped(0), pFirst(0), pLast(0),
          pNext(0), Mapped(false), Pending(0)
    {
    }

    uint8_t Method;
    uint32_t TextureId;
    void* pTexture;
    void* pRawImage;
    uint32_t NumGlyphs;
    void* pMapped;
    ImageData Data;
    void* pFirst;
    void* pLast;
    void* pNext;
    bool Mapped;
    uint32_t Pending;
};

class GlyphQueue {
public:
    GlyphQueue();

    char data[0x148];
};

struct TextureUpdatePacker {
    TextureUpdatePacker() : Width(0), Height(0), LastX(0), LastY(0), LastMaxHeight(0) {}

    uint32_t Width;
    uint32_t Height;
    uint32_t LastX;
    uint32_t LastY;
    uint32_t LastMaxHeight;
};

struct PagedRectArray {
    PagedRectArray() : Size(0), NumPages(0), MaxPages(0), Pages(0) {}

    uint8_t allocator;
    uint64_t Size;
    uint64_t NumPages;
    uint64_t MaxPages;
    void** Pages;
};

struct PodArray {
    PodArray() : Data(0), Size(0), Capacity(0) {}

    void* Data;
    uint64_t Size;
    uint64_t Capacity;
};

class FontCacheHandleManager;
class PrimitiveFill;

struct FontCacheHandleManagerPtr {
    FontCacheHandleManagerPtr() : pObject(0) {}

    FontCacheHandleManager* pObject;
};

struct PrimitiveFillPtr {
    PrimitiveFillPtr() : pObject(0) {}

    PrimitiveFill* pObject;
};

struct VectorGlyphShapeSet {
    VectorGlyphShapeSet() : pTable(0) {}

    void* pTable;
};

class EvictNotifier {
public:
    explicit EvictNotifier(const void* apVTable) : pVTable(apVTable) {}   // Q14 (see the tables above)

    const void* pVTable;
    GlyphCache* pCache;
};

class GlyphFitter {
public:
    GlyphFitter(MemoryHeap* heap, int nominalHeight);

    char data[0x120];
};

class Rasterizer {
public:
    Rasterizer(MemoryHeap* heap);

    char data[0x2D0];
};

class GlyphScanlineFilter {
public:
    GlyphScanlineFilter(float prim, float second, float tert);

    char data[0x300];
};

class LinearHeap {
public:
    LinearHeap(MemoryHeap* heap) : pHeap(heap), Granularity(0x2000), pPagePool(0), pLastPage(0), MaxPages(0) {}

    MemoryHeap* pHeap;
    uint64_t Granularity;
    void* pPagePool;
    void* pLastPage;
    uint64_t MaxPages;
};

class Stroker {
public:
    Stroker(LinearHeap* heap);

    char data[0x58];
};

struct HeapPagedArray {
    HeapPagedArray(LinearHeap* heap) : pHeap(heap), Size(0), NumPages(0), MaxPages(0), Pages(0) {}

    LinearHeap* pHeap;
    uint64_t Size;
    uint64_t NumPages;
    uint64_t MaxPages;
    void** Pages;
};

class VertexPath {
public:
    // Q14 (see the tables above)
    VertexPath(const void* apVTable, LinearHeap* heap) : pVTable(apVTable), Vertices(heap), Paths(heap) {}

    const void* pVTable;
    HeapPagedArray Vertices;
    HeapPagedArray Paths;
    uint64_t LastVertex;
};

class __declspec(novtable) GlyphCache : public RefCountBase<GlyphCache, 2>, public CacheBase, public GlyphCacheConfig {
public:
    GlyphCache(MemoryHeap* heap);

    GlyphCacheParams Param;
    MemoryHeap* pHeap;
    HAL* pRenderer;
    PrimitiveFillManager* pFillMan;
    TextureManager* pTexMan;
    uint32_t TextureWidth;
    uint32_t TextureHeight;
    uint32_t MaxNumTextures;
    uint32_t MaxSlotHeight;
    uint32_t SlotPadding;
    float ScaleU;
    float ScaleV;
    float ShadowQuality;
    GlyphTextureMapper Textures[32];
    GlyphQueue Queue;
    uint32_t Method;
    TextureUpdatePacker UpdatePacker;
    void* UpdateBuffer;
    PagedRectArray GlyphsToUpdate;
    PodArray RectsToUpdate;
    List<TextMeshProvider> TextInUse;
    List<TextMeshProvider> TextInPin;
    EvictNotifier Notifier;
    FontCacheHandleManagerPtr pFontHandleManager;
    RQCacheInterface* pRQCaches;
    Log* pLog;
    List<VectorGlyphShape> VectorGlyphShapeList;
    VectorGlyphShapeSet VectorGlyphCache;
    PrimitiveFillPtr pSolidFill;
    PrimitiveFillPtr pMaskFill;
    uint8_t FontSizeMap[256];
    uint64_t Result;
    GlyphFitter Fitter;
    Rasterizer Ras;
    GlyphScanlineFilter ScanlineFilter;
    PodArray RasterData;
    PodArray RasterDataSrc;
    PodArray KnockOutCopy;
    uint32_t RasterPitch;
    PodArray BlurStack;
    PodArray BlurSum;
    LinearHeap LHeap1;
    LinearHeap LHeap2;
    Stroker mStroker;
    VertexPath TmpPath1;
    VertexPath TmpPath2;
    uint32_t RasterizationCount;
    bool RasterCacheWarning;
    bool RasterTooBigWarning;
};

// src: PC_PDB_2019 0x1424318a0
GlyphCache::GlyphCache(MemoryHeap* heap)
    : RefCountBase<GlyphCache, 2>(DAT_142f1b1b8), CacheBase(DAT_142f1b1c0), GlyphCacheConfig(DAT_142f1b1d0),
      pHeap(heap), pRenderer(0), pFillMan(0), pTexMan(0), TextureWidth(0), TextureHeight(0), MaxNumTextures(0),
      MaxSlotHeight(0), SlotPadding(0), ScaleU(0.0f), ScaleV(0.0f), ShadowQuality(1.0f), Method(0),
      UpdateBuffer(0), Notifier(DAT_142f1b198), pRQCaches(0),
      Fitter(heap, 1024), Ras(heap), ScanlineFilter(8.0f / 9.0f, 2.0f / 9.0f, 1.0f / 45.0f), RasterPitch(0),
      LHeap1(heap), LHeap2(heap), mStroker(&LHeap2), TmpPath1(DAT_142eeae60, &LHeap1),
      TmpPath2(DAT_142eeae60, &LHeap2), RasterizationCount(0),
      RasterCacheWarning(true), RasterTooBigWarning(true)
{
    Notifier.pCache = this;

    uint32_t ramp = 0;
    for (uint32_t i = 0; i < 256; ++i) {
        if (i > FontSizeRamp_f[ramp + 1]) {
            ++ramp;
        }
        FontSizeMap[i] = static_cast<uint8_t>(ramp);
    }

    pLog = Log::Scaleform_Log_GetGlobalLog();
    if (!pLog) {
        pLog = Log::GetDefaultLog();
    }
}

}
}
}   // namespace f4m_1424318a0

// @f4 0x14243a1e0
// Scaleform::Render::GlyphCache::partialUpdateTextures   render_glyphcache.cpp:518
namespace f4m_14243a1f0 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef uint8_t UByte;
    typedef uint16_t UInt16;
    typedef uint32_t UInt32;
    typedef int32_t SInt32;

    class MemoryHeap
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Free(void* mem);  // 60
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    struct AtomicOpsRaw_4ByteImpl
    {
        typedef long T;
        typedef volatile T* InterlockTPtr;

        inline static T ExchangeAdd_NoSync(volatile T* p, T val) { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
    };

    template <class O>
    struct AtomicOpsRaw_DefImpl : public O
    {
    };

    template <int size>
    struct AtomicOpsRaw;

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class C>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(C)> Ops;
        typedef typename Ops::T T;
        typedef volatile typename Ops::T* PT;
        union C2T_union
        {
            C c;
            T t;
        };

    public:
        inline static C ExchangeAdd_NoSync(volatile C* p, C val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    template <class T>
    class AtomicValueBase
    {
    protected:
        typedef AtomicOps<T> Ops;

    public:
        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
        typedef typename AtomicValueBase<T>::Ops Ops;

    public:
        inline T ExchangeAdd_NoSync(T val) { return Ops::ExchangeAdd_NoSync(&this->Value, val); }
    };

    template <int SID>
    class AllocatorBaseLH
    {
    };

    template <class T>
    class ConstructorPOD
    {
    public:
        static void ConstructArray(void*, UPInt) {}
    };

    template <class T>
    class ConstructorPagedPOD : public ConstructorPOD<T>
    {
    public:
        static void DestructArrayPaged(T**, UPInt, UPInt, UPInt, UPInt) {}
    };

    template <class T, int SID>
    struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T>
    {
    };

    template <class T, int SID>
    struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T>
    {
    };

    template <class T, class Allocator>
    class ArrayUnsafeBase
    {
    public:
        void Reserve(UPInt cap, UPInt extraTail = 0);

        void Resize(UPInt size, UPInt extraTail = 0)
        {
            Reserve(size, extraTail);
            Size = size;
            Allocator::ConstructArray(Data, size);
        }

        UPInt GetSize() const { return Size; }
        const T& operator[](UPInt i) const { return Data[i]; }
        T& operator[](UPInt i) { return Data[i]; }

    private:
        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayUnsafeLH_POD : public ArrayUnsafeBase<T, AllocatorLH_POD<T, SID> >
    {
    };

    template <class T, int PageSh, int PtrPoolInc, class Allocator>
    class ArrayPagedBase : public Allocator
    {
    public:
        enum PageConsts
        {
            PageShift = PageSh,
            PageSize = 1 << PageShift,
            PageMask = PageSize - 1
        };

        void Clear()
        {
            Allocator::DestructArrayPaged(Pages, 0, Size, PageShift, PageMask);
            Size = 0;
        }

        UPInt GetSize() const { return Size; }
        const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
        T& operator[](UPInt i) { return Pages[i >> PageShift][i & PageMask]; }

    private:
        UPInt Size;
        UPInt NumPages;
        UPInt MaxPages;
        T** Pages;
    };

    template <class T, int PageSh, int PtrPoolInc, int SID>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
    {
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject) {
                pObject->Release();
            }
        }
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

    protected:
        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Rect
        {
        public:
            T x1, y1, x2, y2;
        };

        typedef Rect<SInt32> ImageRect;

        enum ImageFormat
        {
            Image_None = 0
        };

        class Palette
        {
            mutable AtomicInt<int> RefCount;

        public:
            void Release()
            {
                if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0) {
                    Memory::Free(this);
                }
            }
        };

        struct ImagePlane
        {
            UInt32 Width, Height;
            UPInt Pitch;
            UPInt DataSize;
            UByte* pData;

            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

            void operator=(const ImagePlane& src)
            {
                Width = src.Width;
                Height = src.Height;
                Pitch = src.Pitch;
                DataSize = src.DataSize;
                pData = src.pData;
            }

            UByte* GetScanline(unsigned y) { return pData + Pitch * y; }
            const UByte* GetScanline(unsigned y) const { return pData + Pitch * y; }
        };

        class ImageData
        {
        public:
            ImageFormat Format;
            unsigned Use;
            UByte Flags;
            UByte LevelCount;
            UInt16 RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;

        private:
            ImagePlane Plane0;

            void freePlanes();

        public:
            ImageData() : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1), pPlanes(&Plane0) {}
            ~ImageData() { freePlanes(); }
        };

        class RawImage
        {
        public:
            bool GetImageData(ImageData* pdata);
        };

        class TextureManager;

        class Texture
        {
        public:
            struct UpdateDesc
            {
                ImagePlane SourcePlane;
                ImageRect DestRect;
                unsigned PlaneIndex;
            };

            virtual void Unk00();
            virtual void Unk01();
            virtual void Unk02();
            virtual void Unk03();
            virtual void Unk04();
            virtual void Unk05();
            virtual void Unk06();
            virtual void Unk07();
            virtual void Unk08();
            virtual void Unk09();
            virtual void Unk0A();
            virtual void Unk0B();
            virtual void Unk0C();
            virtual void Unk0D();
            virtual void Unk0E();
            virtual void Unk0F();
            virtual void Unk10();
            virtual void Unk11();
            virtual bool Update(const UpdateDesc* updates, unsigned count = 1, unsigned mipLevel = 0) = 0;  // 90
        };

        class Image
        {
        public:
            virtual void Unk00();
            virtual void Unk01();
            virtual void Unk02();
            virtual void Unk03();
            virtual void Unk04();
            virtual void Unk05();
            virtual void Unk06();
            virtual void Unk07();
            virtual void Unk08();
            virtual void Unk09();
            virtual void Unk0A();
            virtual void Unk0B();
            virtual void Unk0C();
            virtual void Unk0D();
            virtual void Unk0E();
            virtual void Unk0F();
            virtual void Unk10();
            virtual void Unk11();
            virtual void Unk12();
            virtual void Unk13();
            virtual void Unk14();
            virtual Texture* GetTexture(TextureManager* pmanager);  // A8

            void Release();
        };

        class GlyphTextureImage : public Image
        {
        };

        class GlyphCache;

        class GlyphTextureMapper
        {
        public:
            bool Update(const Texture::UpdateDesc* updates, unsigned count);

        private:
            bool Valid;
            unsigned Method;
            TextureManager* pTexMan;
            GlyphCache* pCache;
            unsigned TextureId;
            ImageData Data;
            Ptr<RawImage> pRawImg;
            Ptr<GlyphTextureImage> pTexImg;
            void* pFill;
            bool Mapped;

        public:
            unsigned NumGlyphsToUpdate;
        };

        class TextureUpdatePacker
        {
        public:
            void Clear()
            {
                LastX = 0;
                LastY = 0;
                LastMaxHeight = 0;
            }

        private:
            unsigned Width, Height, LastX, LastY, LastMaxHeight;
        };

        class GlyphCache
        {
            enum
            {
                SID = 2
            };

            enum
            {
                TexturePoolSize = 32
            };

        public:
            enum TextureUpdateMethod
            {
                TU_DirectMap,
                TU_MultipleUpdate,
                TU_WholeImage
            };

        private:
            struct UpdateRect
            {
                unsigned SrcX, SrcY;
                unsigned DstX, DstY;
                unsigned w, h;
                unsigned TextureId;
            };

            typedef Texture::UpdateDesc UpdateDesc;

            void partialUpdateTextures();

            char pad0000[0x80];
            unsigned MaxNumTextures;                          // 80
            char pad0084[0x98 - 0x84];
            GlyphTextureMapper Textures[TexturePoolSize];     // 98
            char pad1098[0x11E0 - 0x1098];
            TextureUpdateMethod Method;                       // 11E0
            TextureUpdatePacker UpdatePacker;                 // 11E4
            Ptr<RawImage> UpdateBuffer;                       // 11F8
            ArrayPagedLH_POD<UpdateRect, 6, 16, SID> GlyphsToUpdate;  // 1200
            ArrayUnsafeLH_POD<UpdateDesc, SID> RectsToUpdate;         // 1228
        };

        inline bool GlyphTextureMapper::Update(const Texture::UpdateDesc* updates, unsigned count)
        {
            bool ret = false;
            if (Method == GlyphCache::TU_MultipleUpdate) {
                Texture* tex = pTexImg->GetTexture(pTexMan);
                if (tex) {
                    ret = tex->Update(updates, count);
                }
            }
            return ret;
        }

        // src: PC_PDB_2019 0x14243a1f0
        void GlyphCache::partialUpdateTextures()
        {
            ImageData d;
            UpdateBuffer->GetImageData(&d);

            unsigned i, j;
            for (i = 0; i < MaxNumTextures; ++i) {
                GlyphTextureMapper& tex = Textures[i];
                if (tex.NumGlyphsToUpdate) {
                    RectsToUpdate.Resize(tex.NumGlyphsToUpdate, 32);
                    unsigned numRects = 0;
                    for (j = 0; j < (unsigned)GlyphsToUpdate.GetSize(); j++) {
                        if (GlyphsToUpdate[j].TextureId == i) {
                            const UpdateRect& r = GlyphsToUpdate[j];
                            UpdateDesc& desc = RectsToUpdate[numRects++];
                            ImageData data;
                            UpdateBuffer->GetImageData(&data);
                            desc.DestRect.x1 = r.DstX;
                            desc.DestRect.y1 = r.DstY;
                            desc.DestRect.x2 = r.DstX + r.w;
                            desc.DestRect.y2 = r.DstY + r.h;
                            desc.SourcePlane = d.pPlanes[0];
                            desc.SourcePlane.pData = data.pPlanes[0].GetScanline(r.SrcY) + r.SrcX;
                            desc.PlaneIndex = 0;
                        }
                    }
                    tex.Update(&RectsToUpdate[0], numRects);
                    tex.NumGlyphsToUpdate = 0;
                }
            }
            GlyphsToUpdate.Clear();
            UpdatePacker.Clear();
        }
    }
}
}   // namespace f4m_14243a1f0

