#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x142430f10
// Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::AllocatorL   sf_hash.h:741
namespace f4m_142430f20 {
struct RefBase_142430f20 {
    virtual void v0();
    virtual void AddRef();
    virtual void Release();
};

struct VGS_142430f20 {
    uint8_t unk00[0x10];
    RefBase_142430f20 refBase;
    __forceinline void AddRef() { refBase.AddRef(); }
    __forceinline void Release() { refBase.Release(); }
};

struct Ptr_142430f20 {
    VGS_142430f20* pObject;
    __forceinline Ptr_142430f20() {}
    __forceinline Ptr_142430f20(VGS_142430f20* p) {
        if (p) { p->AddRef(); }
        pObject = p;
    }
    __forceinline Ptr_142430f20(const Ptr_142430f20& o) {
        if (o.pObject) { o.pObject->AddRef(); }
        pObject = o.pObject;
    }
    __forceinline ~Ptr_142430f20() {
        if (pObject) { pObject->Release(); }
    }
    __forceinline Ptr_142430f20& operator=(const Ptr_142430f20& o) {
        if (o.pObject) { o.pObject->AddRef(); }
        if (pObject) { pObject->Release(); }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr_142430f20& operator=(VGS_142430f20* p) {
        if (p) { p->AddRef(); }
        if (pObject) { pObject->Release(); }
        pObject = p;
        return *this;
    }
};

struct Entry_142430f20;
extern void Scaleform_HashsetCachedEntry_ctor(Entry_142430f20* dst, const Entry_142430f20& src);

struct Entry_142430f20 {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    Ptr_142430f20 Value;

    __forceinline Entry_142430f20(const Entry_142430f20& e) {
        Scaleform_HashsetCachedEntry_ctor(this, e);
    }
    __forceinline Entry_142430f20(const Ptr_142430f20& v, intptr_t next) : NextInChain(next), Value(v) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void SetCachedHash(uintptr_t h) { CachedHash = h; }
};

struct TableType_142430f20 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_142430f20 {
    TableType_142430f20* pTable;

    __forceinline Entry_142430f20& E(uintptr_t index) {
        return *(((Entry_142430f20*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, VGS_142430f20* const& key, uintptr_t hashValue);
};

extern void Scaleform_HashSetBase_setRawCapacity(HashSetBase_142430f20* self, void* pmemAddr, uintptr_t newSize);

// src: PC_PDB_2019 0x142430f20
void HashSetBase_142430f20::add(void* pmemAddr, VGS_142430f20* const& key, uintptr_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry_142430f20* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Entry_142430f20(Ptr_142430f20(key), -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry_142430f20* blankEntry = &E((uintptr_t)blankIndex);
        if (naturalEntry->CachedHash == (uintptr_t)index) {
            new (blankEntry) Entry_142430f20(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)naturalEntry->CachedHash;
            for (;;) {
                Entry_142430f20* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry_142430f20(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace f4m_142430f20

// @f4 0x142431110
// Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::AllocatorL   sf_hash.h:741
namespace f4m_142431120 {
struct RefBase_142431120 {
    virtual void v0();
    virtual void AddRef();
    virtual void Release();
};

struct VGS_142431120 {
    uint8_t unk00[0x10];
    RefBase_142431120 refBase;
    __forceinline void AddRef() { refBase.AddRef(); }
    __forceinline void Release() { refBase.Release(); }
};

struct Ptr_142431120 {
    VGS_142431120* pObject;
    __forceinline Ptr_142431120() {}
    __forceinline Ptr_142431120(VGS_142431120* p) {
        if (p) { p->AddRef(); }
        pObject = p;
    }
    __forceinline Ptr_142431120(const Ptr_142431120& o) {
        if (o.pObject) { o.pObject->AddRef(); }
        pObject = o.pObject;
    }
    __forceinline ~Ptr_142431120() {
        if (pObject) { pObject->Release(); }
    }
    __forceinline Ptr_142431120& operator=(const Ptr_142431120& o) {
        if (o.pObject) { o.pObject->AddRef(); }
        if (pObject) { pObject->Release(); }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr_142431120& operator=(VGS_142431120* p) {
        if (p) { p->AddRef(); }
        if (pObject) { pObject->Release(); }
        pObject = p;
        return *this;
    }
};

struct Entry_142431120;
extern void Scaleform_HashsetCachedEntry_ctor(Entry_142431120* dst, const Entry_142431120& src);

struct Entry_142431120 {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    Ptr_142431120 Value;

    __forceinline Entry_142431120(const Entry_142431120& e) {
        Scaleform_HashsetCachedEntry_ctor(this, e);
    }
    __forceinline Entry_142431120(const Ptr_142431120& v, intptr_t next) : NextInChain(next), Value(v) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void SetCachedHash(uintptr_t h) { CachedHash = h; }
};

struct TableType_142431120 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_142431120 {
    TableType_142431120* pTable;

    __forceinline Entry_142431120& E(uintptr_t index) {
        return *(((Entry_142431120*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, const Ptr_142431120& key, uintptr_t hashValue);
};

extern void Scaleform_HashSetBase_CheckExpand(HashSetBase_142431120* self, void* pmemAddr);

// src: PC_PDB_2019 0x142431120
void HashSetBase_142431120::add(void* pmemAddr, const Ptr_142431120& key, uintptr_t hashValue) {
    Scaleform_HashSetBase_CheckExpand(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry_142431120* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Entry_142431120(key, -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry_142431120* blankEntry = &E((uintptr_t)blankIndex);
        if (naturalEntry->CachedHash == (uintptr_t)index) {
            new (blankEntry) Entry_142431120(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)naturalEntry->CachedHash;
            for (;;) {
                Entry_142431120* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry_142431120(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace f4m_142431120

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

// @f4 0x1424340a0
// Scaleform::Render::GlyphCache::CreateGlyphShape   render_glyphcache.cpp:1107
namespace f4m_1424340b0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Value (Kernel/SF_Atomic.h:733), RefCount (Kernel/SF_RefCount.h:70), pKeySet (Render/Render_MeshKey.h:122).
// src: PC_PDB_2019 0x1424340b0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   ;
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
public:
    volatile T  Value;
    inline AtomicValueBase()                  { }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    inline AtomicPtr() : AtomicValueBase<T*>()                     { this->Value = 0; }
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
public:
    typedef T ValueType;
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
    bool IsEmpty()                   const { return Root.pVoidNext == (const T*)(const B*)&Root; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
    }
    static void Remove(ValueType* p)
    {
        p->pPrev->pNext = p->pNext;
        p->pNext->pPrev = p->pPrev;
    }
    void SendToBack(ValueType* p)
    {
        Remove(p);
        PushBack(p);
    }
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
};
}
namespace Scaleform {
class Memory
{
public:
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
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
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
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
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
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
namespace Scaleform {
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
};
template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
private:
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};
template<class T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedLH_POD :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};
}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};
template<class T, int SID=Stat_Default_Mem>
class ArrayUnsafeLH_POD :
    public ArrayUnsafeBase<T, AllocatorLH_POD<T, SID> >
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
protected:
    mutable int    RefCount;
public:
    inline RefCountNTSImplCore() : RefCount(1) { }
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
     void    Release() const;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*) ;
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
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
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline Ptr(C *pobj);
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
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
namespace Scaleform { namespace Render {
class TextureManager;
class HAL;
}}
namespace Scaleform {
class String
{
};
}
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
public:
    struct UpdateDesc
    {
    };
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
class RawImage : public Image
{
};
class TextureImage : public Image
{
};
}}
namespace Scaleform { namespace Render {
class FontCacheHandle;
struct TextureGlyph : public RefCountBase<TextureGlyph, Stat_Default_Mem>
{
};
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
};
struct TextFieldParam
{
    GlyphParam  TextParam;
    GlyphParam  ShadowParam;
    UInt32      ShadowColor;
};
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
public:
    SPInt       NextInChain;
    UPInt       HashValue;
    C           Value;
    HashsetCachedEntry(const C& key, SPInt next);
    bool    IsEmpty() const          { return NextInChain == -2;  }
    bool    IsEndOfChain() const     ;
    UPInt   GetCachedHash(UPInt maskValue) const  { (maskValue); return HashValue; }
    void    SetCachedHash(UPInt hashValue)        ;
    void    Clear();
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class CRef>
    inline void Add(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }
    template<class K>
    void RemoveAlt(const K& key)
    {
        if (pTable == 0)
            return;
        UPInt   hashValue = AltHashF()(key);
        SPInt   index     = hashValue & pTable->SizeMask;
        Entry*  e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != (UPInt)index))
            return;
        SPInt   naturalIndex = index;
        SPInt   prevIndex    = -1;
        while ((e->GetCachedHash(pTable->SizeMask) != (UPInt)naturalIndex) || !(e->Value == key))
        {
            prevIndex   = index;
            index       = e->NextInChain;
            if (index == -1)
                return;
            e = &E(index);
        }
        if (naturalIndex == index)
        {
            if (!e->IsEndOfChain())
            {
                Entry*  enext = &E(e->NextInChain);
                e->Clear();
                new (e) Entry(*enext);
                e = enext;
            }
        }
        else
        {
            E(prevIndex).NextInChain = e->NextInChain;
        }
        e->Clear();
        pTable->EntryCount --;
    }
    template<class CRef>
    void Remove(const CRef& key)
    {
        RemoveAlt(key);
    }
    template<class K>
    C* GetAlt(const K& key)
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
    UPInt GetSize() const
    {
        return pTable == 0 ? 0 : (UPInt)pTable->EntryCount;
    }
    void CheckExpand(void* pmemAddr);
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt           index = hashValue;
        const Entry*    e     = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        while(1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }
            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }
    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue)
    {
        CheckExpand(pmemAddr);
        hashValue &= pTable->SizeMask;
        pTable->EntryCount++;
        SPInt   index        = hashValue;
        Entry*  naturalEntry = &(E(index));
        if (naturalEntry->IsEmpty())
        {
            new (naturalEntry) Entry(key, -1);
        }
        else
        {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while(!E(blankIndex).IsEmpty());
            Entry*  blankEntry = &E(blankIndex);
            if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index)
            {
                new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = blankIndex;
            }
            else
            {
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;)
                {
                    Entry*  e = &E(collidedIndex);
                    if (e->NextInChain == index)
                    {
                        new (blankEntry) Entry(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = -1;
            }
        }
        naturalEntry->SetCachedHash(hashValue);
    }
    Entry& E(UPInt index)
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform { namespace Render {
class PrimitiveFillManager;
}}
namespace Scaleform { namespace Render {
struct FillStyleType
{
};
struct StrokeStyleType
{
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform {
template<class T, int PageSize, class Allocator> class ListAllocBase
{
private:
    struct PageType
    {
    };
    struct NodeType
    {
    };
private:
    PageType*   FirstPage;
    PageType*   LastPage;
    unsigned    NumElementsInPage;
    NodeType*   FirstEmptySlot;
    void*       pHeapOrPtr;
};
template<class T, int PageSize=127, int SID=Stat_Default_Mem>
class ListAllocLH_POD :
    public ListAllocBase<T, PageSize, AllocatorLH_POD<T, SID> >
{
};
}
namespace Scaleform { namespace Render {
class Fence
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
public:
    virtual ~MeshProvider() ;
    virtual void    AddRef() ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
public:
    virtual ~CacheBase() ;
};
class RQCacheInterface
{
};
}}
namespace Scaleform { namespace Render {
struct PathDataPackerTypes
{
};
template<class ContainerType> class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data);
private:
    const ContainerType*    Data;
};
template<class ContainerType>
PathDataDecoder<ContainerType>::PathDataDecoder(const ContainerType& data) :
    Data(&data)
{
}
}}
namespace Scaleform { namespace Render {
template<class ContainerType> class ShapeDataPackedDecoder
{
public:
    ShapeDataPackedDecoder(const ContainerType* c, float multiplier) :
        Decoder(*c), OneOverMultiplier(1.0f / multiplier) {}
private:
    PathDataDecoder<ContainerType> Decoder;
    float OneOverMultiplier;
};
template<class ContainerType> class ShapeDataPacked : public ShapeDataInterface
{
public:
    ShapeDataPacked(ContainerType* c, unsigned startingPos, float multiplier) :
        pContainer(c), Decoder(c, multiplier), StartingPos(startingPos), Multiplier(multiplier)
    {}
private:
    ContainerType*                          pContainer;
    ShapeDataPackedDecoder<ContainerType>   Decoder;
    unsigned                                StartingPos;
    float                                   Multiplier;
    ArrayLH<FillStyleType>                  FillStyles;
    ArrayLH<StrokeStyleType>                StrokeStyles;
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
class GlyphRaster : public RefCountBaseNTS<GlyphRaster, StatRender_Font_Mem>
{
public:
    GlyphRaster() : Width(0), Height(0), OriginX(0), OriginY(0), HintedSize(0) {}
    ArrayLH_POD<UByte, StatRender_Font_Mem> Raster;
    unsigned    Width, Height;
    int         OriginX, OriginY;
    unsigned    HintedSize;
};
class GlyphShape : public ShapeDataPacked<ArrayLH_POD<UByte> >
{
    typedef ArrayLH_POD<UByte> ContainerType;
public:
    GlyphShape() : ShapeDataPacked<ArrayLH_POD<UByte> > (&Data, 0, 1.0f), HintedSize(0) {}
    void         Clear()         ;
    unsigned GetHintedSize() const { return HintedSize; }
private:
    ContainerType   Data;
    unsigned        HintedSize;
    RectF           Bounds;
};
class FontCacheHandleRef
{
    friend class FontCacheHandleManager;
};
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
public:
    enum FontFlags
    {
        FF_Italic               = 0x0001,
        FF_Bold                 = 0x0002,
        FF_BoldItalic           = FF_Bold | FF_Italic,
        FF_Style_Mask           = FF_BoldItalic,
        FF_DeviceFont           = 0x0010,
        FF_NativeHinting        = 0x0020,
        FF_NotResolved          = 0x0040,
        FF_RasterOnly           = 0x0080,
        FF_CodePage_Mask        = 0x0300,
        FF_CodePage_Unicode     = 0x0000,
        FF_CodePage_Ansi        = 0x0100,
        FF_CodePage_ShiftJis    = 0x0200,
        FF_CreateFont_Mask     = FF_Style_Mask | FF_CodePage_Mask,
        FF_GlyphShapesStripped  = 0x1000,
        FF_HasLayout            = 0x2000,
        FF_WideCodes            = 0x4000,
        FF_PixelAligned         = 0x8000,
        FF_DistanceFieldAlpha   = 0x10000
    };
    static bool IsMissingGlyph(unsigned glyphIndex) { return (glyphIndex & 0xFFFF) == 0xFFFF; }
    virtual const char* GetName() const = 0;
    virtual int    GetGlyphIndex(UInt16 code) = 0;
    virtual float  GetAdvance(unsigned glyphIndex) const = 0;
    virtual float  GetKerningAdjustment(unsigned lastCode, unsigned thisCode) const = 0;
    virtual float  GetGlyphWidth(unsigned glyphIndex) const = 0;
    virtual float  GetGlyphHeight(unsigned glyphIndex) const = 0;
    virtual RectF& GetGlyphBounds(unsigned glyphIndex, RectF* prect) const = 0;
    virtual bool IsHintedVectorGlyph(unsigned glyphIndex, unsigned hintedSize) const;
    virtual bool IsHintedRasterGlyph(unsigned glyphIndex, unsigned hintedSize) const;
    virtual const TextureGlyph* GetTextureGlyph(unsigned glyphIndex) const ;
    virtual void*       GetTextureGlyphData() const ;
    virtual void        SetTextureGlyphData(void*) ;
    virtual float GetTextureGlyphHeight() const ;
    virtual const ShapeDataInterface* GetPermanentGlyphShape(unsigned glyphIndex) const = 0;
    virtual bool GetTemporaryGlyphShape(unsigned glyphIndex, unsigned hintedSize, GlyphShape* shape);
    virtual bool GetGlyphRaster(unsigned glyphIndex, unsigned hintedSize, GlyphRaster* raster);
    virtual int         GetCharValue(unsigned glyphIndex) const ;
    virtual unsigned    GetGlyphShapeCount() const ;
    virtual bool        HasVectorOrRasterGlyphs() const ;
    virtual String      GetCharRanges() const ;
    virtual float       GetNominalGlyphWidth() const  ;
    virtual float       GetNominalGlyphHeight() const ;
    float       GetDescent() const  { return Descent; }
    bool        HasNativeHinting() const    { return (Flags & FF_NativeHinting) != 0; }
protected:
    float    Ascent;
    float    Descent;
    float    Leading;
    unsigned Flags;
};
}}
namespace Scaleform { namespace Render {
class MeshKey;
class MeshKeySet;
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* volatile      pKeySet;
public:
    MeshKeySetHandle() : pKeySet(0)
    { }
    ~MeshKeySetHandle();
    inline bool IsEmpty() const;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
public:
    bool IsEmpty() const { return hKeySet.IsEmpty(); }
};
class MeshKeySet : public ListNode<MeshKeySet>, public MeshProvider,
                   public NewOverrideBase<StatRender_Mem>
{
public:
    bool IsEmpty() const { return Meshes.IsEmpty(); }
private:
    Ptr<MeshKeyManager>       pManager;
    MeshProvider_KeySupport*  pDelegate;
    List<MeshKey>             Meshes;
};
inline bool MeshKeySetHandle::IsEmpty() const { return pKeySet == 0 || pKeySet->IsEmpty(); }
}}
namespace Scaleform { namespace Render {
struct GlyphNode;
struct TextNotifier;
struct VectorGlyphKey
{
    FontCacheHandle* pFont;
    UInt16           GlyphIndex;
    UInt8            HintedVector;
    UInt8            HintedRaster;
    UInt16           Flags;
    UInt16           Outline;
    VectorGlyphKey() :
        pFont(0), GlyphIndex(0), HintedVector(0), HintedRaster(0), Flags(0), Outline(0)
    {}
    VectorGlyphKey(FontCacheHandle* font, unsigned glyphIndex,
                   unsigned hintedVector, unsigned hintedRaster,
                   unsigned flags, unsigned outline) :
        pFont(font), GlyphIndex((UInt16)glyphIndex),
        HintedVector((UInt8)hintedVector), HintedRaster((UInt8)hintedRaster),
        Flags((UInt16)flags & (Font::FF_Bold | Font::FF_Italic)),
        Outline((UInt16)outline){}
    UPInt GetHashValue() const
    {
        return (((UPInt)pFont) >> 6) ^ (UPInt)pFont ^
                 (UPInt)GlyphIndex ^
                 (UPInt)HintedVector ^
                 (UPInt)HintedRaster ^
                 (UPInt)Flags ^
                 (UPInt)Outline;
    }
    bool operator == (const VectorGlyphKey& other) const
    {
        return  pFont       == other.pFont &&
                GlyphIndex  == other.GlyphIndex &&
                HintedVector== other.HintedVector &&
                HintedRaster== other.HintedRaster &&
                Flags       == other.Flags &&
                Outline     == other.Outline;
    }
};
struct VectorGlyphShape : public MeshProvider_KeySupport, public ListNode<VectorGlyphShape>
{
    VectorGlyphKey      Key;
    Ptr<GlyphShape>     pShape;
    Ptr<GlyphRaster>    pRaster;
    RectF               Bounds;
    GlyphCache*         pCache;
    VectorGlyphShape(GlyphCache* cache) : pCache(cache) {}
    struct PtrHashFunctor
    {
        UPInt  operator()(const VectorGlyphShape* shape) const
        { return shape->Key.GetHashValue(); }
        UPInt  operator()(const VectorGlyphKey& key) const
        { return key.GetHashValue(); }
    };
};
inline bool operator == (const VectorGlyphShape* shape, const VectorGlyphKey& key)
{
    return  shape->Key == key;
}
struct GlyphRunData
{
    TextFieldParam      Param;
    RectF               Bounds;
    Font*               pFont;
    FontCacheHandle*    pFontHandle;
    float               FontSize;
    unsigned            VectorSize;
    unsigned            RasterSize;
    float               NomWidth;
    float               NomHeight;
    float               TexHeight;
    UInt32              mColor;
    float               NewLineX;
    float               NewLineY;
    RectF               GlyphBounds;
    Matrix2F            DirMtx;
    Matrix2F            InvMtx;
    float               HeightRatio;
    unsigned            HintedNomHeight;
    const ShapeDataInterface* pShape;
    const GlyphRaster*        pRaster;
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphBand;
class GlyphEvictNotifier
{
};
struct GlyphSlot : ListNode<GlyphSlot>
{
    GlyphNode*          pRoot;
    GlyphSlot*          pPrevInBand;
    GlyphSlot*          pNextInBand;
    GlyphSlot*          pPrevActive;
    GlyphSlot*          pNextActive;
    GlyphBand*          pBand;
    UInt16              TextureId;
    UInt16              x,w;
    unsigned            PinCount;
    List<TextNotifier>  TextFields;
    Ptr<Fence>          SlotFence;
};
struct GlyphSlot_Active
{
};
struct GlyphParamHash
{
};
class GlyphQueue
{
public:
    enum { SID = StatRender_Font_Mem };
private:
    typedef HashLH<GlyphParamHash, GlyphNode*, GlyphParamHash, SID> CachedGlyphsType;
    typedef List2<GlyphSlot, GlyphSlot_Active>                      ActiveSlotsType;
    unsigned                                    FirstTexture;
    unsigned                                    NumTextures;
    unsigned                                    TextureWidth;
    unsigned                                    TextureHeight;
    unsigned                                    MaxSlotHeight;
    unsigned                                    NumBandsInTexture;
    bool                                        FenceWaitOnFullCache;
    ListAllocLH_POD<GlyphSlot, 127, SID>        Slots;
    List<GlyphSlot>                             SlotQueue;
    unsigned                                    SlotQueueSize;
    ActiveSlotsType                             ActiveSlots;
    ListAllocLH_POD<GlyphNode, 127, SID>        Glyphs;
    ArrayUnsafeLH_POD<GlyphBand, SID>           Bands;
    CachedGlyphsType                            GlyphHTable;
    unsigned                                    NumUsedBands;
    ListAllocLH_POD<TextNotifier, 127, SID>     Notifiers;
    GlyphEvictNotifier*                         pEvictNotifier;
};
}}
namespace Scaleform { namespace Render {
struct GlyphCacheParams
{
    unsigned TextureWidth;
    unsigned TextureHeight;
    unsigned NumTextures;
    unsigned MaxSlotHeight;
    unsigned SlotPadding;
    unsigned TexUpdWidth;
    unsigned TexUpdHeight;
    float    MaxRasterScale;
    unsigned MaxVectorCacheSize;
    float    FauxItalicAngle;
    float    FauxBoldRatio;
    float    OutlineRatio;
    float    ShadowQuality;
};
class GlyphCacheConfig
{
public:
    virtual const GlyphCacheParams& GetParams() const = 0;
};
}}
namespace Scaleform { namespace Render {
class GlyphTextureImage : public TextureImage
{
};
class GlyphTextureMapper
{
private:
    bool                    Valid;
    TextureManager*         pTexMan;
    GlyphCache*             pCache;
    unsigned                TextureId;
    ImageData               Data;
    Ptr<RawImage>           pRawImg;
    Ptr<GlyphTextureImage>  pTexImg;
    Ptr<PrimitiveFill>      pFill;
    bool                    Mapped;
};
class TextureUpdatePacker
{
private:
    unsigned Width, Height, LastX, LastY, LastMaxHeight;
};
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
    enum
    {
        SID = Stat_Default_Mem
    };
    enum
    {
        TexturePoolSize = 32
    };
    class EvictNotifier : public GlyphEvictNotifier
    {
    public:
        GlyphCache* pCache;
        virtual void Evict(TextMeshProvider* p) ;
    };
public:
    VectorGlyphShape* CreateGlyphShape(GlyphRunData& data, unsigned glyphIndex, float screenSize,
                                       bool fauxBold, bool fauxItalic, unsigned outline,
                                       bool needsVectorShape=false);
private:
    struct UpdateRect
    {
    };
    typedef Texture::UpdateDesc UpdateDesc;
    void getGlyphBounds(VectorGlyphShape* glyphShape, const ShapeDataInterface* shapeData) const;
    void copyAndTransformShape(VectorGlyphShape* glyphShape, const ShapeDataInterface* srcShape,
                               bool fauxBold, bool fauxItalic, unsigned outline,
                               float italicOffset, float nominalSize);
private:
    typedef HashSetLH<Ptr<VectorGlyphShape>, VectorGlyphShape::PtrHashFunctor> VectorGlyphHashSet;
    GlyphCacheParams        Param;
    MemoryHeap*             pHeap;
    HAL*                    pRenderer;
    PrimitiveFillManager*   pFillMan;
    TextureManager*         pTexMan;
    unsigned                TextureWidth;
    unsigned                TextureHeight;
    unsigned                MaxNumTextures;
    unsigned                MaxSlotHeight;
    unsigned                SlotPadding;
    float                   ScaleU;
    float                   ScaleV;
    GlyphTextureMapper      Textures[TexturePoolSize];
    GlyphQueue              Queue;
    TextureUpdatePacker     UpdatePacker;
    Ptr<RawImage>           UpdateBuffer;
    ArrayPagedLH_POD<UpdateRect, 6, 16, SID>    GlyphsToUpdate;
    ArrayUnsafeLH_POD<UpdateDesc, SID>          RectsToUpdate;
    List<TextMeshProvider>                      TextInUse;
    List<TextMeshProvider>                      TextInPin;
    EvictNotifier                               Notifier;
    Ptr<FontCacheHandleManager>                 pFontHandleManager;
    RQCacheInterface*                           pRQCaches;
    Log*                                        pLog;
    List<VectorGlyphShape>  VectorGlyphShapeList;
    VectorGlyphHashSet      VectorGlyphCache;
};
}}
namespace Scaleform { namespace Render {
VectorGlyphShape* GlyphCache::CreateGlyphShape(GlyphRunData& data, unsigned glyphIndex, float screenSize,
                                               bool fauxBold, bool fauxItalic, unsigned outline,
                                               bool needsVectorShape)
{
    Font* font = data.pFont;
    data.VectorSize = 0;
    data.RasterSize = 0;
    data.pShape     = 0;
    data.pRaster    = 0;
    data.GlyphBounds= RectF(0,0,0,0);
    data.NomHeight  = font->GetNominalGlyphHeight();
    data.NomWidth   = font->GetNominalGlyphWidth();
    if (Font::IsMissingGlyph(glyphIndex))
        return 0;
    if (!font->HasNativeHinting())
        screenSize = 0;
    unsigned hintedVector = 0;
    unsigned hintedRaster = 0;
    if (screenSize)
    {
        if (font->IsHintedRasterGlyph(glyphIndex, unsigned(screenSize)))
            hintedRaster = unsigned(screenSize);
        if (font->IsHintedVectorGlyph(glyphIndex, unsigned(screenSize)))
            hintedVector = unsigned(screenSize);
    }
    unsigned flags = (fauxBold   ? Font::FF_Bold : 0) |
                     (fauxItalic ? Font::FF_Italic : 0);
    if (flags == 0 && hintedVector == 0 && hintedRaster == 0 && outline == 0 && !needsVectorShape)
    {
        data.pShape = font->GetPermanentGlyphShape(glyphIndex);
        if (data.pShape)
        {
            font->GetGlyphBounds(glyphIndex, &data.GlyphBounds);
            return 0;
        }
    }
    Ptr<VectorGlyphShape>* shapePtr =
        VectorGlyphCache.GetAlt(VectorGlyphKey(data.pFontHandle, glyphIndex,
                                               hintedVector, hintedRaster,
                                               flags, outline));
    if (shapePtr)
    {
        VectorGlyphShapeList.SendToBack(*shapePtr);
        data.VectorSize = (*shapePtr)->Key.HintedVector;
        data.RasterSize = (*shapePtr)->Key.HintedRaster;
        data.pShape     = (*shapePtr)->pShape;
        data.pRaster    = (*shapePtr)->pRaster;
        data.GlyphBounds= (*shapePtr)->Bounds;
        (*shapePtr)->AddRef();
        return *shapePtr;
    }
    VectorGlyphShape* shape = 0;
    if (VectorGlyphCache.GetSize() > Param.MaxVectorCacheSize)
    {
        shape = VectorGlyphShapeList.GetFirst();
        unsigned n = (unsigned)VectorGlyphCache.GetSize() - Param.MaxVectorCacheSize;
        if (n > Param.MaxVectorCacheSize)
            n = Param.MaxVectorCacheSize;
        for(unsigned i = 0; i < n && !VectorGlyphShapeList.IsNull(shape); ++i)
        {
            VectorGlyphShape* next = shape->pNext;
            if (shape->IsEmpty())
            {
                VectorGlyphShapeList.Remove(shape);
                VectorGlyphCache.Remove(shape);
            }
            shape = next;
        }
    }
    shape = new(pHeap) VectorGlyphShape(this);
    shape->Key.pFont        = data.pFontHandle;
    shape->Key.GlyphIndex   = (UInt16)glyphIndex;
    shape->Key.HintedVector = (UInt8)hintedVector;
    shape->Key.HintedRaster = (UInt8)hintedRaster;
    shape->Key.Flags        = (UInt8)flags;
    shape->Key.Outline      = (UInt8)outline;
    shape->pShape           = *new(pHeap) GlyphShape;
    if (hintedRaster)
        shape->pRaster      = *new(pHeap) GlyphRaster;
    const ShapeDataInterface* srcShape = 0;
    if (hintedVector == 0)
        srcShape = font->GetPermanentGlyphShape(glyphIndex);
    float italicOffset = font->GetDescent();
    if (srcShape)
    {
        font->GetGlyphBounds(glyphIndex, &shape->Bounds);
        copyAndTransformShape(shape, srcShape, fauxBold, fauxItalic, outline, italicOffset, data.NomHeight);
    }
    else
    {
        if (fauxBold == 0 && fauxItalic == 0 && outline == 0)
        {
            shape->pShape->Clear();
            font->GetTemporaryGlyphShape(glyphIndex, hintedVector, shape->pShape);
            getGlyphBounds(shape, shape->pShape);
        }
        else
        {
            Ptr<GlyphShape> tmpShape = *new(pHeap) GlyphShape;
            font->GetTemporaryGlyphShape(glyphIndex, hintedVector, tmpShape);
            getGlyphBounds(shape, tmpShape);
            copyAndTransformShape(shape, tmpShape, fauxBold, fauxItalic, outline, italicOffset, data.NomHeight);
        }
    }
    if (hintedRaster)
    {
        font->GetGlyphRaster(glyphIndex, hintedRaster, shape->pRaster);
        shape->pRaster->HintedSize = hintedRaster;
    }
    data.GlyphBounds= shape->Bounds;
    data.VectorSize = hintedVector;
    data.RasterSize = hintedRaster;
    data.pShape     = shape->pShape;
    data.pRaster    = shape->pRaster;
    data.HintedNomHeight = shape->pShape->GetHintedSize();
    VectorGlyphShapeList.PushBack(shape);
    VectorGlyphCache.Add(shape);
    return shape;
}
}}
}   // namespace f4m_1424340b0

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

// @f4 0x14243a940
// Scaleform::Render::GlyphCache::updateTextureGlyph   render_glyphcache.cpp:577
namespace f4m_14243a950 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp, GlyphCache::updateTextureGlyph
// src: PC_PDB_2019 0x14243a950

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* v01(); virtual void* v02(); virtual void* v03();
    virtual void* v04(); virtual void* v05(); virtual void* v06(); virtual void* v07();
    virtual void* v08(); virtual void* v09(); virtual void* v0a(); virtual void* v0b();
    virtual void Free(void* memory);
};
extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef unsigned long UInt32;
typedef size_t UPInt;

class MemoryHeap;

template<class T> class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator -> () const { return pObject; }
    T* pObject;
};

template<class T, int Stat> struct AllocatorPagedLH_POD {};

template<class T, unsigned PageSh, unsigned PtrPoolInc, class Allocator> class ArrayPagedBase
{
public:
public:
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
private:
    void allocatePage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageSh;
        if (nb >= NumPages)
            allocatePage(nb);
        return Pages[nb] + (Size & ((1 << PageSh) - 1));
    }
    void*         pAlloc;
    UPInt         Size;
    UPInt         NumPages;
    UPInt         MaxPages;
    T**           Pages;
};

namespace Render {

typedef int ImageFormat;
template<class T> class Size { public: T Width, Height; };
typedef Size<UInt32> ImageSize;

class Palette
{
public:
    void Release()
    {
        if ((_InterlockedExchangeAdd((long*)&RefCount, -1) - 1) == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }
    int RefCount;
};

struct ImagePlane
{
    UInt32 Width, Height;
    UPInt Pitch;
    UPInt DataSize;
    UByte* pData;

    ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}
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
    ImagePlane Plane0;

    ImageData()
        : Format(0), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
          pPlanes(&Plane0) {}
    ~ImageData() { freePlanes(); }
private:
    void freePlanes();
};

class RawImage
{
public:
    bool GetImageData(ImageData* pdata);
};

class TextureManager;
class PrimitiveFillManager;
class GlyphCache;
class PrimitiveFill;
class RawImageX;
class GlyphTextureImage;

class GlyphTextureMapper
{
public:
    bool Create(unsigned method, MemoryHeap* heap,
                TextureManager* texMan, PrimitiveFillManager* fillMan, GlyphCache* cache,
                unsigned textureId, const ImageSize& size);
    ImagePlane* Map();
    bool IsValid() const { return Valid; }

    bool                Valid;
    unsigned            Method;
    TextureManager*     pTexMan;
    GlyphCache*         pCache;
    unsigned            TextureId;
    ImageData           Data;
    void*               pRawImg;
    void*               pTexImg;
    void*               pFill;
    bool                Mapped;
    unsigned            NumGlyphsToUpdate;
};

struct GlyphRect { UInt16 x, y, w, h; };
struct GlyphSlot
{
    char pad[0x40];
    unsigned TextureId;
    enum { Mask = 0x8000 };
};
struct GlyphNode
{
    char pad0[24];
    GlyphSlot* pSlot;
    char pad1[16];
    GlyphRect mRect;
};

class TextureUpdatePacker
{
public:
    bool Allocate(unsigned w, unsigned h, unsigned* x, unsigned* y)
    {
        if (LastX + w <= Width && LastY + h <= Height)
        {
            *x = LastX;
            *y = LastY;
            LastX += w;
            if (h > LastMaxHeight)
                LastMaxHeight = h;
            return true;
        }

        LastY += LastMaxHeight;
        if (LastY + h <= Height)
        {
            *x = 0;
            *y = LastY;
            LastX = w;
            LastMaxHeight = h;
            return true;
        }
        return false;
    }

    unsigned Width, Height, LastX, LastY, LastMaxHeight;
};

class RQCacheInterface
{
public:
    void SetCacheLocked(int type) { LockFlags |= (1 << type); }
    void* pCaches[2];
    unsigned LockFlags;
};

class GlyphCache
{
public:
    struct UpdateRect
    {
        unsigned SrcX, SrcY;
        unsigned DstX, DstY;
        unsigned w, h;
        unsigned TextureId;
    };
    bool updateTextureGlyph(const GlyphNode* node);
private:
    void partialUpdateTextures();
    void copyImageData(ImagePlane* pl, const UByte* data, unsigned pitch,
                       unsigned dstX, unsigned dstY, unsigned w, unsigned h);
public:

    unsigned GetTextureId(const GlyphNode* node) const { return UInt16(node->pSlot->TextureId & ~GlyphSlot::Mask); }

    char                pad0[88];
    MemoryHeap*         pHeap;
    void*               pRenderer;
    PrimitiveFillManager* pFillMan;
    TextureManager*     pTexMan;
    unsigned            TextureWidth;
    unsigned            TextureHeight;
    char                pad1[24];
    GlyphTextureMapper  Textures[32];
    char                pad2[4576 - 152 - 128 * 32];
    unsigned            Method;
    TextureUpdatePacker UpdatePacker;
    Ptr<RawImage>       UpdateBuffer;
    ArrayPagedBase<UpdateRect, 6, 16, AllocatorPagedLH_POD<UpdateRect, 2> > GlyphsToUpdate;
    char                pad3[4728 - 4648];
    RQCacheInterface*   pRQCaches;
    char                pad4[6824 - 4736];
    const UByte*        RasterData;
    char                pad5[6896 - 6832];
    unsigned            RasterPitch;
};

bool GlyphCache::updateTextureGlyph(const GlyphNode* node)
{
    unsigned textureId = GetTextureId(node);
    const UByte* data  = RasterData;
    unsigned     pitch = RasterPitch;
    unsigned     dstX  = node->mRect.x;
    unsigned     dstY  = node->mRect.y;
    unsigned     w     = node->mRect.w;
    unsigned     h     = node->mRect.h;

    if (!Textures[textureId].IsValid())
    {
        ImageSize sz;
        sz.Width = TextureWidth;
        sz.Height = TextureHeight;
        Textures[textureId].Create(Method, pHeap, pTexMan, pFillMan, this, textureId, sz);
    }

    pRQCaches->SetCacheLocked(1);
    if (Method == 1)
    {
        unsigned updX, updY;
        if (!UpdatePacker.Allocate(w, h, &updX, &updY))
        {
            partialUpdateTextures();
            if (!UpdatePacker.Allocate(w, h, &updX, &updY))
            {
                return false;
            }
        }
        ImageData d;
        UpdateBuffer->GetImageData(&d);
        copyImageData(d.pPlanes, data, pitch, updX, updY, w, h);
        Textures[textureId].NumGlyphsToUpdate++;
        UpdateRect r;
        r.SrcX = updX;
        r.SrcY = updY;
        r.DstX = dstX;
        r.DstY = dstY;
        r.w = w;
        r.h = h;
        r.TextureId = textureId;
        GlyphsToUpdate.PushBack(r);
        return true;
    }
    else
    {
        ImagePlane* p = Textures[textureId].Map();
        if (p)
        {
            copyImageData(p, data, pitch, dstX, dstY, w, h);
            return true;
        }
    }
    return false;
}

}}
}   // namespace f4m_14243a950
