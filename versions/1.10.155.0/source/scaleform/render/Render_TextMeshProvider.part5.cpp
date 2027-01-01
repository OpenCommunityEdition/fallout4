#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include <type_traits>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <xlocale>
#include <intrin.h>

// @f4 0x142469030
// Scaleform::Render::calcMiter<Scaleform::Render::CornerVertex>   render_textmeshprovider.cpp:629
namespace f4m_142469040 {
namespace Scaleform {
namespace Render {
// Private stand-in (Q5 debt): the listing passes each vertex by value in one integer register (8 bytes, x then y).
struct CornerVertex {
    float x, y;
};
namespace Math2D {
bool Intersection(float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy, float *x, float *y,
                  float epsilon);
// point distance, inlined in the game
inline float Distance(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
template <class T> inline float Distance(const T &p1, const T &p2) { return Distance(p1.x, p1.y, p2.x, p2.y); }
} // namespace Math2D
} // namespace Render
} // namespace Scaleform
using namespace Scaleform::Render;

// src: PC_PDB_2019 0x142469040 Scaleform::Render::calcMiter<Scaleform::Render::CornerVertex> (static template; written
// as a free function of that address)
void Scaleform_Render_calcMiter(CornerVertex v0, CornerVertex v1, CornerVertex v2, float width, float *x, float *y) {
    float len1 = Math2D::Distance(v0, v1);
    float len2 = Math2D::Distance(v1, v2);
    float dx1 = width * (v1.y - v0.y) / len1;
    float dy1 = width * (v0.x - v1.x) / len1;
    float dx2 = width * (v2.y - v1.y) / len2;
    float dy2 = width * (v1.x - v2.x) / len2;
    *x = v1.x;
    *y = v1.y;
    // epsilon 0.001f is a literal-pool constant (DAT_142c4b194): bound as an extern the load is ordered after the
    // stores through x and y, the game loads it before them
    Math2D::Intersection(v0.x + dx1, v0.y + dy1, v1.x + dx1, v1.y + dy1, v1.x + dx2, v1.y + dy2, v2.x + dx2, v2.y + dy2,
                         x, y, 0.001f);
}
}   // namespace f4m_142469040

// @f4 0x142469690
// Scaleform::Render::TextMeshProvider::TextMeshProvider   render_textmeshprovider.cpp:313
namespace f4m_1424696a0 {
extern void* DAT_14302b420[];
extern uint8_t MatrixPoolImpl_HMatrix_NullHandle;

namespace Scaleform {

class MemoryHeap;

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
    ArrayDefaultPolicy() : Capacity(0) {}
};

template <class T, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    uint64_t Size;
    SizePolicy Policy;

    ArrayDataBase()
        : Data(0)
        , Size(0)
        , Policy()
    {
    }
};

template <class T, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, SizePolicy>
{
    const MemoryHeap* pHeap;

    ArrayDataDH(const MemoryHeap* pheap)
        : ArrayDataBase<T, SizePolicy>()
        , pHeap(pheap)
    {
    }
};

template <class ArrayData>
struct ArrayBase
{
    ArrayData Data;

    ArrayBase(const MemoryHeap* pheap)
        : Data(pheap)
    {
    }
};

template <class T, int SID, class SizePolicy>
struct ArrayDH : ArrayBase<ArrayDataDH<T, SizePolicy> >
{
    ArrayDH(const MemoryHeap* pheap)
        : ArrayBase<ArrayDataDH<T, SizePolicy> >(pheap)
    {
    }
};

template <class T, int SID, class SizePolicy>
struct ArrayDH_POD : ArrayDH<T, SID, SizePolicy>
{
    ArrayDH_POD(const MemoryHeap* pheap)
        : ArrayDH<T, SID, SizePolicy>(pheap)
    {
    }
};

namespace Render {

class GlyphCache
{
public:
    void* vftable;
    uint64_t RefCount;
    void* pCacheBaseVftable;
    void* pConfigVftable;
    uint64_t Param0;
    uint64_t Param1;
    uint64_t Param2;
    uint64_t Param3;
    uint64_t Param4;
    uint64_t Param5;
    uint64_t Param6;
    MemoryHeap* pHeap;
};

class TextNotifier;
struct TextMeshEntry;
struct TextMeshLayer;
class TextPrimitiveBundle;
class BundleEntry;
class Renderer2DImpl;

template <class T>
struct Rect
{
    T x1;
    T y1;
    T x2;
    T y2;

    Rect()
        : x1(0)
        , y1(0)
        , x2(0)
        , y2(0)
    {
    }
};

namespace MatrixPoolImpl {
struct HMatrix
{
    void* pHandle;

    HMatrix()
        : pHandle(&MatrixPoolImpl_HMatrix_NullHandle)
    {
    }
};
}

class MeshProvider
{
public:
    void* vftable;

    MeshProvider()
        : vftable(DAT_14302b420)
    {
    }
};

class TextMeshProvider : public MeshProvider, public ListNode<TextMeshProvider>
{
public:
    TextMeshProvider(GlyphCache* cache);

    GlyphCache* pCache;
    unsigned int Flags;
    ArrayDH_POD<TextNotifier*, 2, ArrayDefaultPolicy> Notifiers;
    ArrayDH<TextMeshEntry, 2, ArrayDefaultPolicy> Entries;
    ArrayDH<TextMeshLayer, 2, ArrayDefaultPolicy> Layers;
    uint64_t PinCount;
    TextPrimitiveBundle* pBundle;
    BundleEntry* pBundleEntry;
    float HeightRatio;
    float PadA4;
    uint64_t PadA8;
    Rect<float> ClipBox;
    Rect<float> ClearBox;
    Rect<float> Bounds;
    Renderer2DImpl* pRenderer;
    MatrixPoolImpl::HMatrix ClearBounds;
};

}
}

// src: PC_PDB_2019 0x1424696a0
Scaleform::Render::TextMeshProvider::TextMeshProvider(Scaleform::Render::GlyphCache* cache)
    : MeshProvider()
    , pCache(cache)
    , Flags(0)
    , Notifiers(cache->pHeap)
    , Entries(cache->pHeap)
    , Layers(cache->pHeap)
    , PinCount(0)
    , pBundle(0)
    , pBundleEntry(0)
    , HeightRatio(0.0f)
    , ClipBox()
    , ClearBox()
    , Bounds()
    , pRenderer(0)
    , ClearBounds()
{
}
}   // namespace f4m_1424696a0

// @f4 0x142469750
// Scaleform::Render::TmpTextStorage::TmpTextStorage   render_textmeshprovider.h:283
namespace f4m_142469760 {
class MemoryHeap;
struct BlockPool;

// One of the two lists of the pool; it knows the pool it belongs to.
struct BlockList {
    BlockList(BlockPool* pool) : unk08(0), unk10(0), unk18(0), unk20(0) { owner = pool; }

    BlockPool* owner;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

// A pool that takes memory from a heap in blocks of 8192 bytes and keeps two lists of them.
struct BlockPool {
    enum { BlockSize = 0x2000 };

    BlockPool(MemoryHeap* heap);

    MemoryHeap* heap;
    size_t blockSize;
    void* unk10;
    void* unk18;
    void* unk20;
    BlockList first;
    BlockList second;
};

// Starts out empty on the given heap.
BlockPool::BlockPool(MemoryHeap* heap)
    : heap(heap), blockSize(BlockSize), unk10(0), unk18(0), unk20(0), first(this), second(this)
{
}
}   // namespace f4m_142469760

// @f4 0x142469a70
// Scaleform::Render::TextMeshProvider::~TextMeshProvider   render_textmeshprovider.cpp:317
namespace f4m_142469a80 {
struct SharedData;

struct SharedDataHandle
{
    SharedData* data;
};

struct LoaderRecords;
struct ResourceEntries
{
    void* entries;
    size_t size;
    size_t capacity;
};

struct ScaleformHeap;
struct HeapDispatch
{
    void (*allocationMethods[12])();
    void (*free)(ScaleformHeap*, void*);
};

struct ScaleformHeap
{
    const HeapDispatch* dispatch;
};

struct LoaderState
{
    const void* dispatch;
    std::aligned_storage<0x20, 8>::type baseState;
    void* buffer;
    std::aligned_storage<0x18, 8>::type bufferState;
    ResourceEntries resources;
    void* recordAllocator;
    LoaderRecords* records;
    size_t recordCount;
    std::aligned_storage<0x70, 8>::type loaderState;
    SharedDataHandle* sharedData;
};

extern const void* const DAT_14302b420[];
extern const void* const DAT_142ec95f0[];
extern const SharedDataHandle MatrixPoolImpl_HMatrix_NullHandle;
extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

void Render_TextMeshProvider_Clear(LoaderState*);
void MatrixPoolImpl_DataHeader_Release(SharedData*);
void Scaleform_ConstructorMov_DestructArray(LoaderRecords*, size_t count);
void Scaleform_ArrayDataBase_dtor(ResourceEntries*);

void Render_TextMeshProvider_dtor(LoaderState* loader)
{
    loader->dispatch = DAT_14302b420;
    Render_TextMeshProvider_Clear(loader);

    const SharedDataHandle* sharedData = loader->sharedData;
    if (sharedData != &MatrixPoolImpl_HMatrix_NullHandle)
        MatrixPoolImpl_DataHeader_Release(sharedData->data);

    Scaleform_ConstructorMov_DestructArray(loader->records, loader->recordCount);
    Scaleform_Memory_pGlobalHeap->dispatch->free(Scaleform_Memory_pGlobalHeap, loader->records);
    Scaleform_ArrayDataBase_dtor(&loader->resources);
    Scaleform_Memory_pGlobalHeap->dispatch->free(Scaleform_Memory_pGlobalHeap, loader->buffer);
    loader->dispatch = DAT_142ec95f0;
}
}   // namespace f4m_142469a80

// @f4 0x142469d50
// Scaleform::Render::TextMeshProvider::AddNotifier   render_textmeshprovider.cpp:436
namespace f4m_142469d60 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorDH_POD {
    static void Construct(void* p, const T& source) { *static_cast<T*>(p) = source; }
};
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    const void* pHeap;   // 18
};
namespace Render {
struct GlyphSlot;
class GlyphQueue { public: static void PinSlot(GlyphSlot* slot); };
struct TextNotifier { uint64_t a, b, c; GlyphSlot* pSlot; };
class TextMeshProvider {
public:
    void AddNotifier(TextNotifier* notifier);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ArrayDataDH<TextNotifier*, AllocatorDH_POD<TextNotifier*, 2>, ArrayDefaultPolicy> Notifiers;   // 28
};
}}

// src: PC_PDB_2019 0x142469d60
void Scaleform::Render::TextMeshProvider::AddNotifier(TextNotifier* notifier) {
    if (notifier) {
        Notifiers.PushBack(notifier);
        GlyphQueue::PinSlot(notifier->pSlot);
    }
}
}   // namespace f4m_142469d60

// @f4 0x142469e00
// Scaleform::Render::TextMeshProvider::AddToInUseList   render_textmeshprovider.cpp:377
namespace f4m_142469e10 {
uint64_t Render_TextMeshProvider_AddToInUseList(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    if (!((static_cast<uint8_t>(value1) & 6) != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        *reinterpret_cast<uint32_t*>(arg1 + 0x20) = (value1 | 2);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x1240);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value4;
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value2 + 0x1238;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value2 + 0x1240);
        *reinterpret_cast<uint64_t*>(value7 + 0x10) = arg1;
        *reinterpret_cast<uint64_t*>(value2 + 0x1240) = arg1;
        return value7;
    }
    return static_cast<uint64_t>(value1);
}
}   // namespace f4m_142469e10

// @f4 0x14246a450
// Scaleform::Render::TextMeshProvider::Clear   render_textmeshprovider.cpp:345
namespace f4m_14246a460 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    Object3* m10;
    uint8_t pad18[0x8];
    int m20;
    uint8_t pad24[0x24];
    unsigned char m48;
    uint8_t pad49[0x1f];
    void* m68;
    void* m70;
    void* m78;
    uint8_t pad80[0x10];
    void* m90;
    void* m98;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object4* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_ClearAndRelease(void*);
void Render_TextMeshProvider_ClearEntries(void*);
void Scaleform_ConstructorMov_DestructArray(void*, void*);
void Render_TextMeshProvider_UnpinSlots(void*);
void Render_TextPrimitiveBundle_removeEntryFromLayers(void*, void*);

void Render_TextMeshProvider_Clear(Object* apArg1)
{
    if ((apArg1->m20 & 6) != 0)
    {
        apArg1->m20 &= ~2;
        if ((apArg1->m20 & 6) == 4)
        {
            apArg1->m20 &= ~4;
            Render_TextMeshProvider_UnpinSlots(apArg1);
        }
        apArg1->m8->m10 = apArg1->m10;
        apArg1->m10->m8 = apArg1->m8;
        (*(__int64*)&apArg1->m8) = -1;
        (*(__int64*)&apArg1->m10) = -1;
    }
    if (apArg1->m90 != 0)
    {
        Render_TextPrimitiveBundle_removeEntryFromLayers(apArg1->m90, apArg1->m98);
        apArg1->m90 = 0;
        apArg1->m98 = 0;
    }
    Render_TextMeshProvider_ClearEntries(apArg1);
    Scaleform_ArrayDataBase_ClearAndRelease(&apArg1->m48);
    Scaleform_ConstructorMov_DestructArray(apArg1->m68, apArg1->m70);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m68);
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
}
}   // namespace f4m_14246a460

// @f4 0x14246a6b0
// Scaleform::Render::TextMeshProvider::ClearEntries   render_textmeshprovider.cpp:323
namespace f4m_14246a6c0 {
// src: PC_PDB_2019 0x14246a6c0

extern "C" void* const Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
class RefCountVImpl {
public:
    void Release();
};
class RefCountNTSImpl {
public:
    void Release() const;
};
namespace Render {
struct TextNotifier;
class GlyphQueue {
public:
    void RemoveNotifier(TextNotifier*);
};
class GlyphCache {
public:
    char pad[0x1098];
    GlyphQueue queue;
};
struct TextMeshEntry {
    unsigned short flags;
    unsigned short pad0;
    RefCountNTSImpl* nts;
    RefCountVImpl* v;
    char pad1[0x10];
};
struct PointerArray {
    void* data;
    unsigned __int64 size;
    unsigned __int64 capacity;
};
struct NotifierArray {
    TextNotifier** data;
    unsigned __int64 size;
    unsigned __int64 capacity;
};
struct EntryArray {
    TextMeshEntry* data;
    unsigned __int64 size;
    unsigned __int64 capacity;
    __forceinline void clear()
    {
        size_t count = size;
        TextMeshEntry* current = data + count;
        if (count) {
            do {
                RefCountNTSImpl* nts = *(RefCountNTSImpl**)((char*)current - 0x20);
                if (nts) nts->Release();
                --current;
                --count;
            } while (count);
        }
        void* allocator = Scaleform_Memory_pGlobalHeap;
        void** vt = *(void***)allocator;
        ((void (*)(void*, void*))vt[12])(allocator, data);
        data = 0;
        size = 0;
        capacity = 0;
    }
};
class TextMeshProvider {
public:
    char pad0[0x18];
    GlyphCache* pCache;
    unsigned int Flags;
    unsigned int padFlags;
    NotifierArray Notifiers;
    char padAfter[8];
    EntryArray Entries;
    void ClearEntries();
};
}
}

extern "C" void* const Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render {
void TextMeshProvider::ClearEntries()
{
    unsigned __int64 zero = 0;
    size_t i = zero;
    if (i < Notifiers.size) {
        do {
            pCache->queue.RemoveNotifier(Notifiers.data[i]);
            ++i;
        } while (i < Notifiers.size);
    }
    void* allocator = Scaleform_Memory_pGlobalHeap;
    void** vt = *(void***)allocator;
    ((void (*)(void*, void*))vt[12])(allocator, Notifiers.data);
    Notifiers.data = 0;
    Notifiers.size = zero;
    Notifiers.capacity = zero;

    i = zero;
    unsigned short mask = 0xfffb;
    if (i < Entries.size) {
        size_t offset = zero;
        do {
            TextMeshEntry* entry = (TextMeshEntry*)((char*)Entries.data + offset);
            if (((unsigned short)(entry->flags - 8) & mask) == 0)
                entry->v->Release();
            ++i;
            offset += sizeof(TextMeshEntry);
        } while (i < Entries.size);
    }

    Entries.clear();
    Flags &= 0xfffffe1f;
}
}}
}   // namespace f4m_14246a6c0

// @f4 0x14246b790
// Scaleform::Render::TextMeshProvider::GetData   render_textmeshprovider.cpp:1205
namespace f4m_14246b7a0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    template <class T, int SID = 2>
    class ArrayDH
    {
    public:
        const T& operator[](UPInt index) const { return Data[index]; }
        T& operator[](UPInt index) { return Data[index]; }

        T* Data;
        UPInt Size;
        UPInt Policy;
        void* pHeap;
    };

    namespace Render
    {
        template <class T>
        class Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                M[0][0] = 1;
                M[0][1] = 0;
                M[0][2] = 0;
                M[0][3] = 0;
                M[1][0] = 0;
                M[1][1] = 1;
                M[1][2] = 0;
                M[1][3] = 0;
            }

            void SetScaling(T s)
            {
                M[0][0] = s;
                M[1][1] = s;
            }
            void SetScaling2(T sx, T sy)
            {
                M[0][0] = sx;
                M[1][1] = sy;
            }
            Matrix2x4(T s)
            {
                SetIdentity();
                M[0][0] = s;
                M[1][1] = s;
            }
            static Matrix2x4 Scaling(T s)
            {
                Matrix2x4 m;
                m.M[0][0] = s;
                m.M[1][1] = s;
                return m;
            }
            static Matrix2x4 Scaling(T sx, T sy)
            {
                Matrix2x4 m;
                m.M[0][0] = sx;
                m.M[1][1] = sy;
                return m;
            }
            T& Sx() { return M[0][0]; }
            T& Sy() { return M[1][1]; }

            T M[2][4];
        };

        typedef Matrix2x4<float> Matrix2F;

        class Renderer2DImpl;
        class VertexOutput;

        class MeshBase
        {
        public:
            virtual ~MeshBase();

            Renderer2DImpl* GetRenderer() const { return pRenderer2D; }
            unsigned GetLayer() const { return Layer; }

            char pad08[0x50 - 0x08];
            Renderer2DImpl* pRenderer2D;
            char pad58[0x94 - 0x58];
            unsigned Layer;
            unsigned MGFlags;
        };

        enum TextLayerType
        {
            TextLayer_Background,
            TextLayer_Selection,
            TextLayer_Shadow,
            TextLayer_ShadowText,
            TextLayer_RasterText,
            TextLayer_PackedText,
            TextLayer_PackedDFText,
            TextLayer_Images,
            TextLayer_Shapes,
            TextLayer_Underline,
            TextLayer_Cursor,
            TextLayer_Mask,
            TextLayer_Shapes_Masked,
            TextLayer_Underline_Masked
        };

        struct TextMeshLayer
        {
            TextLayerType Type;
            unsigned Start;
            char pad08[0x40 - 0x08];
        };

        struct TextMeshEntry
        {
            unsigned unk00;
            UInt32 mColor;
            void* unk08;
            float Coord[4];
            UInt32 BorderColor;
            unsigned unk24;
        };

        class TextMeshProvider
        {
        public:
            virtual ~TextMeshProvider();
            virtual bool GetData(MeshBase* mesh, VertexOutput* verOut, unsigned meshGenFlags);

        private:
            __declspec(noalias) bool generateRectangle(Renderer2DImpl* ren, VertexOutput* verOut, const Matrix2F& mtx, const float* coord, UInt32 fillColor, UInt32 borderColor, unsigned meshGenFlags);
            __declspec(noalias) bool generateSelection(Renderer2DImpl* ren, VertexOutput* verOut, const TextMeshLayer& layer, const Matrix2F& mtx, unsigned meshGenFlags);
            bool generateRasterMesh(VertexOutput* verOut, const TextMeshLayer& layer);
            bool generatePackedMesh(VertexOutput* verOut, const TextMeshLayer& layer);
            bool generateImageMesh(VertexOutput* verOut, const TextMeshLayer& layer);
            __declspec(noalias) bool generateUnderlines(Renderer2DImpl* ren, VertexOutput* verOut, const TextMeshLayer& layer, const Matrix2F& mtx, unsigned meshGenFlags);
            bool generateMask(VertexOutput* verOut, const TextMeshLayer& layer);

        public:
            void* RefCountData[2];
            void* pCache;
            unsigned Flags;
            void* Notifiers[4];
            ArrayDH<TextMeshEntry> Entries;
            ArrayDH<TextMeshLayer> Layers;
            UPInt PinCount;
            void* pBundle;
            void* pBundleEntry;
            float HeightRatio;
        };

        // src: PC_PDB_2019 0x14246b7a0
        bool TextMeshProvider::GetData(MeshBase* mesh, VertexOutput* verOut, unsigned meshGenFlags)
        {
            Renderer2DImpl* ren = mesh->GetRenderer();
            const TextMeshLayer& layer = Layers[mesh->GetLayer()];
            const TextMeshEntry& ent = Entries[layer.Start];
            Matrix2F mtx = Matrix2F::Scaling(HeightRatio);
            switch (layer.Type)
            {
            case TextLayer_Background:
                return generateRectangle(ren, verOut, mtx, ent.Coord, ent.mColor, ent.BorderColor, meshGenFlags);

            case TextLayer_Selection:
                return generateSelection(ren, verOut, layer, mtx, meshGenFlags);

            case TextLayer_Shadow:
            case TextLayer_ShadowText:
            case TextLayer_RasterText:
                return generateRasterMesh(verOut, layer);

            case TextLayer_PackedText:
            case TextLayer_PackedDFText:
                return generatePackedMesh(verOut, layer);

            case TextLayer_Images:
                return generateImageMesh(verOut, layer);

            case TextLayer_Underline:
            case TextLayer_Underline_Masked:
                return generateUnderlines(ren, verOut, layer, mtx, meshGenFlags);

            case TextLayer_Cursor:
                return generateRectangle(ren, verOut, mtx, ent.Coord, ent.mColor, 0, meshGenFlags);

            case TextLayer_Mask:
                return generateMask(verOut, layer);

            case TextLayer_Shapes:
            case TextLayer_Shapes_Masked:
                break;
            }
            return false;
        }
    }
}
}   // namespace f4m_14246b7a0

// @f4 0x14246c4c0
// Scaleform::Render::VectorGlyphShape::GetFillData   render_textmeshprovider.cpp:274
namespace f4m_14246c4d0 {
struct GFxValue {
    uint32_t type;
    uint32_t unk04;
    union {
        uint32_t intValue;
        double numberValue;
        void* objectValue;
    } data;
    uint32_t flags;
    bool managed;
    uint8_t unk15[3];
    const void* interface;
};

extern const uint8_t Render_VertexXY16iCF32_Format[];
GFxValue* Render_FillData_ctor(GFxValue* value, uint32_t kind);

void Render_VectorGlyphShape_GetFillData(void* unused, GFxValue* out) {
    GFxValue temp;
    GFxValue* source = Render_FillData_ctor(&temp, 3);
    out->type = source->type;
    out->data.intValue = source->data.intValue;
    out->data.numberValue = source->data.numberValue;
    out->data.objectValue = source->data.objectValue;
    out->flags = source->flags;
    out->managed = source->managed;
    out->flags = 3;
    out->interface = Render_VertexXY16iCF32_Format;
}
}   // namespace f4m_14246c4d0

// @f4 0x14246c6f0
// Scaleform::Render::TextMeshProvider::GetLayerCount   render_textmeshprovider.h:407
namespace f4m_14246c700 {
// Object whose 32-bit field at +0x70 is read by the getter.
struct FieldHolder {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint32_t unk70;

    uint32_t Render_TextMeshProvider_GetLayerCount() const;
};

// Returns the 32-bit value stored at +0x70.
uint32_t FieldHolder::Render_TextMeshProvider_GetLayerCount() const
{
    return unk70;
}
}   // namespace f4m_14246c700

// @f4 0x14246c710
// Scaleform::Render::TextMeshProvider::GetMaskClearBounds   render_textmeshprovider.cpp:1138
namespace f4m_14246c720 {
extern unsigned char MatrixPoolImpl_HMatrix_NullHandle[];

uint64_t Render_TextMeshProvider_GetMaskClearBounds(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe8);
    *reinterpret_cast<uint64_t*>(arg2) = value1;
    if (value1 == reinterpret_cast<uintptr_t>(MatrixPoolImpl_HMatrix_NullHandle)) {
        return arg2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint32_t*>(value3 + 0x8) = (*reinterpret_cast<const uint32_t*>(value3 + 0x8) + 1);
    return arg2;
}
}   // namespace f4m_14246c720

// @f4 0x14246c730
// Scaleform::Render::GlyphCache::GetMaxGlyphHeight   render_glyphcache.h:343
namespace f4m_14246c740 {
struct Obj {
    char m_pad_0x0[0x10ac];
    int m_value;
};

int Render_GlyphCache_GetMaxGlyphHeight(Obj* self) { return self->m_value; }
}   // namespace f4m_14246c740

// @f4 0x14246c750
// Scaleform::Render::Matrix2x4<float>::GetMaxScale   render_matrix2x4.h:956
namespace f4m_14246c760 {
// 4x4 float matrix stored by rows.
struct Matrix14246c760 {
    float m[4][4];
};

// Largest scale of the matrix's x/y axes: the longer of its first two columns,
// measured over the first two rows.
// src: reasoned (FUN_ placeholder until the owning class is known)
float Render_Matrix2x4_GetMaxScale(const Matrix14246c760* matrix)
{
    float scaleX = matrix->m[0][0] * matrix->m[0][0] + matrix->m[1][0] * matrix->m[1][0];
    float scaleY = matrix->m[0][1] * matrix->m[0][1] + matrix->m[1][1] * matrix->m[1][1];
    return sqrtf(scaleX > scaleY ? scaleX : scaleY);
}
}   // namespace f4m_14246c760

// @f4 0x14246c790
// Scaleform::Render::GlyphQueue::GetMaxSlotHeight   render_glyphqueue.h:224
namespace f4m_14246c7a0 {
struct Record_14246c7a0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int Render_GlyphQueue_GetMaxSlotHeight(const Record_14246c7a0* record)
{
    return record->unk14;
}
}   // namespace f4m_14246c7a0

// @f4 0x14246c7a0
// Scaleform::Render::TextMeshProvider::GetMeshUseStatus   render_textmeshprovider.cpp:470
namespace f4m_14246c7b0 {
struct Element_14246c7b0 {
    int kind;                       
    uint64_t unk08;                 
    void* object;                   
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
};

struct Container_14246c7b0 {
    virtual void unk00_14246c7b0();
    virtual void unk08_14246c7b0();
    virtual void unk10_14246c7b0();
    virtual void unk18_14246c7b0();
    virtual void unk20_14246c7b0();
    virtual void unk28_14246c7b0();
    virtual void unk30_14246c7b0();
    virtual void unk38_14246c7b0();
    virtual void unk40_14246c7b0();
    virtual uint32_t count_14246c7b0();

    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint64_t unk50;                 
    uint64_t unk58;                 
    uint64_t unk60;                 
    Element_14246c7b0* elements;    
    uint64_t unk70;                 
    uint64_t unk78;                 
    uint64_t unk80;                 
    uint64_t flag;                  
};

int Render_Mesh_GetUseStatus(void* object);

int Render_TextMeshProvider_GetMeshUseStatus(Container_14246c7b0* container)
{
    int result = 0;
    if (container->flag != 0)
        return 5;

    for (uint64_t i = 0; i < container->count_14246c7b0(); ++i)
    {
        Element_14246c7b0* element = &container->elements[(uint32_t)i];
        if (element->kind > 4)
            break;
        if (element->kind >= 2 && element->object != 0)
        {
            int value = Render_Mesh_GetUseStatus(element->object);
            if (value > result)
                result = value;
        }
    }
    return result;
}
}   // namespace f4m_14246c7b0

// @f4 0x14246c950
// Scaleform::Render::TextMeshProvider::IsInPinList   render_textmeshprovider.h:376
namespace f4m_14246c960 {
// An object with flag bits at +0x20.
struct Flags_14246c960
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	unsigned int m_flags;  // 20

	bool Render_TextMeshProvider_IsInPinList() const;
};

// True when, of bits 1 and 2, only bit 2 is set.
bool Flags_14246c960::Render_TextMeshProvider_IsInPinList() const
{
	return (m_flags & 6) == 4;
}
}   // namespace f4m_14246c960

// @f4 0x14246c9a0
// Scaleform::Render::TextMeshProvider::NeedsUpdate   render_textmeshprovider.cpp:1637
namespace f4m_14246c9b0 {
struct Options_14246c9b0
{
    char pad[0xc];
    uint8_t flags;      // 0x0c
};

extern float DAT_142c57bb8;
extern float DAT_142c5bf74;

float Render_TextMeshProvider_calcHeightRatio(void* a, void* b, void* c);

class Obj_14246c9b0
{
public:
    bool Render_TextMeshProvider_NeedsUpdate(void* a, void* b, void* c, Options_14246c9b0* options);

    char pad[0xa0];
    float limit;        // 0xa0
};

bool Obj_14246c9b0::Render_TextMeshProvider_NeedsUpdate(void* a, void* b, void* c, Options_14246c9b0* options)
{
    float value = Render_TextMeshProvider_calcHeightRatio(a, b, c);
    float scale = DAT_142c57bb8;
    if (options->flags & 1)
        scale = DAT_142c5bf74;
    float lim = limit;
    bool result = false;
    if (lim * scale > value || value > lim / scale)
        result = true;
    return result;
}
}   // namespace f4m_14246c9b0

// @f4 0x14246cc70
// Scaleform::ArrayStaticBuffPOD<unsigned long,16,2>::PushBack   sf_arraystaticbuff.h:51
namespace f4m_14246cc80 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct MemoryHeap_1421d8ac0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1421d8ac0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_1421d8ac0*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1421d8ac0*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_1421d8ac0* Scaleform_Memory_pGlobalHeap;


struct ArrayStaticBuffPOD_1421d8ac0 {
    MemoryHeap_1421d8ac0* pHeap;
    size_t Size;
    size_t Reserved;
    uint32_t StaticBuff[16];
    uint32_t* Data;

    void PushBack_14246cc80(const uint32_t& val);
};

// src: PC_PDB_2019 0x14246cc80
void ArrayStaticBuffPOD_1421d8ac0::PushBack_14246cc80(const uint32_t& val) {
    if (Size < 16) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 16) {
        Reserved *= 2;
        uint32_t* newData;
        if (pHeap) {
            newData = static_cast<uint32_t*>(pHeap->Alloc(Reserved * sizeof(uint32_t), 0));
        } else {
            newData = static_cast<uint32_t*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(uint32_t), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<uint32_t*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(uint32_t)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_14246cc80

// @f4 0x14246d3d0
// Scaleform::Render::TextMeshProvider::UnpinSlots   render_textmeshprovider.cpp:456
namespace f4m_14246d3e0 {
extern void Render_Fence_Release(uint64_t);
extern uint64_t Render_TextMeshProvider_GetLatestFence(void);
extern void Render_GlyphQueue_UnpinSlot(uint64_t, uint64_t);

void Render_TextMeshProvider_UnpinSlots(int64_t argument1)
{
  int64_t value1;
  uint64_t value2;

  value1 = Render_TextMeshProvider_GetLatestFence();
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
  }
  value2 = 0;
  if (*(uint64_t *)(argument1 + 0x30) > 0) {
    do {
      Render_GlyphQueue_UnpinSlot((uint64_t)(*(uint64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x28) + value2 * 8) + 0x18)), (uint64_t)(value1));
      value2 = value2 + 1;
    } while (value2 < *(uint64_t *)(argument1 + 0x30));
  }
  if (value1 != 0) {
    Render_Fence_Release((uint64_t)(value1));
  }
  return;
}
}   // namespace f4m_14246d3e0

// @f4 0x14246d780
// Scaleform::Render::TextMeshProvider::addBackground   render_textmeshprovider.cpp:1372
namespace f4m_14246d790 {
struct RenderResources;

struct RenderResource
{
    void* dispatch;
    uint32_t references;
};

struct ScreenRectangle
{
    float left;
    float top;
    float right;
    float bottom;
};

// One 48-byte entry of the queue's paged command array.
struct DrawCommand
{
    uint32_t operation;
    uint32_t sequence;
    uint32_t layer;
    RenderResource* resource;
    ScreenRectangle bounds;
    uint32_t flags;
};

// Paged array of commands: 64 commands per page.
struct DrawCommandPages
{
    void* heap;
    size_t count;
    size_t pageCount;
    size_t pageCapacity;
    DrawCommand** pages;
};

// Allocates the page with the given index.
void Render_ArrayPaged_allocPage_2(DrawCommandPages* pages, size_t page);

struct DrawQueue
{
    void* dispatch;
    void* renderer;
    void* target;
    void* context;
    void* state;
    DrawCommandPages commands;
};

RenderResource* Render_GlyphCache_GetFill(RenderResources* resources, uint32_t type, uint32_t index);

struct RenderContext
{
    void* dispatch;
    void* renderer;
    void* target;
    RenderResources* resources;

    void Render_TextMeshProvider_addBackground(DrawQueue* queue, uint32_t layer, uint32_t flags, const ScreenRectangle* bounds);
};

// Appends a command for the default resource (referenced once more) covering the given bounds.
void RenderContext::Render_TextMeshProvider_addBackground(DrawQueue* queue, uint32_t layer, uint32_t flags, const ScreenRectangle* bounds)
{
    DrawCommand command;
    memset(&command.operation, 0, sizeof(command.operation));
    command.sequence = static_cast<uint32_t>(queue->commands.count);
    command.layer = layer;
    RenderResource* resource = Render_GlyphCache_GetFill(resources, 0, 0);
    ++resource->references;
    command.resource = resource;
    command.bounds.left = bounds->left;
    command.bounds.top = bounds->top;
    command.bounds.right = bounds->right;
    command.bounds.bottom = bounds->bottom;
    command.flags = flags;

    DrawCommandPages* storage = &queue->commands;
    size_t page = storage->count >> 6;
    if (page >= storage->pageCount)
        Render_ArrayPaged_allocPage_2(storage, page);
    memcpy(&storage->pages[page][storage->count & 63], &command, sizeof(command));
    ++storage->count;
}
}   // namespace f4m_14246d790

// @f4 0x14246d870
// Scaleform::Render::TextMeshProvider::addCursor   render_textmeshprovider.cpp:1407
namespace f4m_14246d880 {
struct Heap_14246d880;

struct Manager_14246d880 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Heap_14246d880* heap;
};

struct Position_14246d880 {
    float x;
    float y;
    float z;
    float w;
};

struct TrackedObject_14246d880 {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
};

struct GrowthBuffer_14246d880 {
    uint64_t unk00;
};

struct Record_14246d880 {
    uint16_t type;
    uint16_t type_hi;
    uint32_t index;
    uint32_t value;
    uint32_t unk0c;
    TrackedObject_14246d880* object;
    float a;
    float b;
    float c;
    float d;
    uint64_t unk28;
};

struct Container_14246d880 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    GrowthBuffer_14246d880 growth;
    uint64_t counter;
    uint64_t capacity;
    uint64_t unk40;
    Record_14246d880** blocks;
    __forceinline Container_14246d880(const Container_14246d880& rhs_) { unk00 = rhs_.unk00; unk08 = rhs_.unk08; unk10 = rhs_.unk10; unk18 = rhs_.unk18; unk20 = rhs_.unk20; growth = rhs_.growth; counter = rhs_.counter; capacity = rhs_.capacity; unk40 = rhs_.unk40; blocks = rhs_.blocks; }
    Container_14246d880() {}
};

extern "C" TrackedObject_14246d880* Render_GlyphCache_GetFill(Heap_14246d880* heap, uint32_t type, uint32_t zero, Position_14246d880* position);
extern "C" void Render_ArrayPaged_allocPage_2(GrowthBuffer_14246d880* growth, uint64_t block);

static __forceinline void Help_1(Record_14246d880& record, Container_14246d880*& container, Manager_14246d880*& manager, Position_14246d880*& position)
{
    record.index = (uint32_t)((container->counter));

    TrackedObject_14246d880* object = Render_GlyphCache_GetFill((manager->heap), 10, 0, position);

    ++object->refCount;
    record.object = (object);
}

// src: PC_PDB_2019 0x14246d880
void Render_TextMeshProvider_addCursor(Manager_14246d880* manager, Container_14246d880* container, uint32_t value, Position_14246d880* position)
{
    {
      {
        Record_14246d880 record;
        record.value = value;
        record.type = 10;
        record.type_hi = 0;
        Help_1(record, container, manager, position);

        record.a = position->x;
        record.b = position->y;
        record.c = position->z;
        record.d = position->w;

        {
          uint64_t block = (&container->counter)[0] >> 6;
          if (block >= container->capacity)
              Render_ArrayPaged_allocPage_2(&container->growth, block);

          auto t1 = container->counter;
          container->blocks[block][(t1) & 0x3f] = record;
        }
      }
      ++container->counter;
    }
}
}   // namespace f4m_14246d880

// @f4 0x14246e2b0
// Scaleform::Render::TextMeshProvider::addLayer   render_textmeshprovider.cpp:1458
namespace f4m_14246e2c0 {
namespace Scaleform {
namespace Render {

enum TextLayerType
{
    TextLayer_Background
};

class LinearHeap
{
public:
    void* pPageHeap;
    void* pPages;
    uint64_t NumPages;
    uint64_t MaxPages;
    void* pLastPage;
};

template <class T, int PageSh, int PtrPoolInc>
class ArrayPaged
{
public:
    enum { PageShift = PageSh, PageSize = 1 << PageSh, PageMask = PageSize - 1 };

    T& operator[](uint64_t i) { return Pages[i >> PageShift][i & PageMask]; }

    void PushBack(const T& v)
    {
        uint64_t pageIdx = Size >> PageShift;
        if (pageIdx >= NumPages)
            allocPage(pageIdx);
        Pages[pageIdx][Size & PageMask] = v;
        ++Size;
    }

private:
    void allocPage(uint64_t pageIdx);

    LinearHeap* pHeap;
    uint64_t Size;
    uint64_t NumPages;
    uint64_t MaxPages;
    T** Pages;
};

struct TmpTextMeshEntry
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    void* pFill;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct TmpTextMeshLayer
{
    TextLayerType Type;
    unsigned Start;
    unsigned Count;
    void* pFill;
};

struct TmpTextStorage
{
    LinearHeap LHeap;
    ArrayPaged<TmpTextMeshEntry, 6, 4> Entries;
    ArrayPaged<TmpTextMeshLayer, 4, 4> Layers;
};

class TextMeshProvider
{
    void addLayer(TmpTextStorage& storage, TextLayerType type, unsigned start, unsigned count);
};

template <class T> inline T Min(T a, T b) { return (a < b) ? a : b; }

// src: PC_PDB_2019 0x14246e2c0
void TextMeshProvider::addLayer(TmpTextStorage& storage, TextLayerType type, unsigned start, unsigned count)
{
    do
    {
        unsigned layerCount = Min(count, 0x3FFEu);
        TmpTextMeshLayer layer;
        layer.Type = type;
        layer.Start = start;
        layer.Count = layerCount;
        layer.pFill = storage.Entries[start].pFill;
        storage.Layers.PushBack(layer);
        count -= layerCount;
        start += layerCount;
    } while (count);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14246e2c0

// @f4 0x14246e680
// Scaleform::Render::TextMeshProvider::addMask   render_textmeshprovider.cpp:1441
namespace f4m_14246e690 {
// Queued mask layer element, 0x30 bytes, written through the page allocator.
namespace Scaleform
{
namespace Render
{
struct Rect
{
    float x1;
    float y1;
    float x2;
    float y2;
};

struct GlyphNode;

struct PrimitiveFill
{
    char pad00[8];
    int RefCount;           // 0x08
};

struct GlyphCache;

struct TmpTextMeshEntry
{
    unsigned __int16 LayerType;     // 0x00
    unsigned __int16 TextureId;     // 0x02
    unsigned int EntryIdx;          // 0x04
    unsigned int mColor;            // 0x08
    unsigned int pad0c;             // 0x0c
    PrimitiveFill* pFill;           // 0x10
    float Coord[4];                 // 0x18
    const GlyphNode* pGlyph;        // 0x28
};

// Page container: element count, page count and the page table.
struct ArrayPagedEntries
{
    char pad00[8];
    unsigned __int64 Size;          // 0x08
    unsigned __int64 NumPages;      // 0x10
    char pad18[8];
    TmpTextMeshEntry** Pages;       // 0x20
};

struct TmpTextStorage
{
    char pad00[0x28];
    ArrayPagedEntries Entries;      // 0x28
};

enum TextLayerType
{
    TextLayer_Mask = 11
};

class TextMeshProvider
{
public:
    char pad00[0x18];
    GlyphCache* pCache;             // 0x18
    char pad20[0xb0 - 0x20];
    Rect ClipBox;                   // 0xb0

    void addMask  // src: PC_PDB_2019 0x14246e690
    (TmpTextStorage& storage);
};

PrimitiveFill* Render_GlyphCache_GetFill  // src: PDB 1.10.155 GlyphCache::GetFill
(GlyphCache* pCache, int layerType, int flags);
void Render_ArrayPaged_allocPage_2  // src: PDB 1.10.155 ArrayPaged<...>::allocPage
(ArrayPagedEntries* entries, unsigned __int64 page);

void TextMeshProvider::addMask  // src: PC_PDB_2019 0x14246e690
(TmpTextStorage& storage)
{
    TextMeshProvider* pThis = this;
    GlyphCache* cache = pThis->pCache;
    TmpTextMeshEntry element;

    element.LayerType = TextLayer_Mask;
    element.TextureId = 0;
    element.EntryIdx = (unsigned int)storage.Entries.Size;
    element.mColor = 0;
    PrimitiveFill* pFill = Render_GlyphCache_GetFill(cache, TextLayer_Mask, 0);
    ++pFill->RefCount;
    element.pFill = pFill;
    element.Coord[0] = pThis->ClipBox.x1;
    element.Coord[1] = pThis->ClipBox.y1;
    element.Coord[2] = pThis->ClipBox.x2;
    element.Coord[3] = pThis->ClipBox.y2;

    unsigned __int64 page = storage.Entries.Size >> 6;
    if (page >= storage.Entries.NumPages)
        Render_ArrayPaged_allocPage_2(&storage.Entries, page);

    storage.Entries.Pages[page][storage.Entries.Size & 0x3f] = element;
    ++storage.Entries.Size;
}
}
}
}   // namespace f4m_14246e690

// @f4 0x14246f010
// Scaleform::Render::TextMeshProvider::addVectorGlyph   render_textmeshprovider.cpp:1352
namespace f4m_14246f020 {
// src: PC_PDB_2019 0x14246f020
namespace Scaleform { namespace Render {
class Font;
class FontCacheHandle {
public:
    void* previous;
    void* next;
    void* manager;
    Font* pFont;
};
class GlyphCache;
struct PrimitiveFill { void* vtable; unsigned references; };
struct TmpTextMeshEntry {
    unsigned short type, textureId;
    unsigned index;
    unsigned long color;
    PrimitiveFill* fill;
    Font* font;
    unsigned short glyph, flags;
    float fontSize, x, y;
};
struct EntryPages { void* heap; size_t size, pageCount, capacity; TmpTextMeshEntry** pages; };
struct TmpTextStorage { void* linearHeap[5]; EntryPages entries; };
class TextMeshProvider {
public:
    void* base[3];
    GlyphCache* pCache;
    void addVectorGlyph(TmpTextStorage&,unsigned long,FontCacheHandle*,unsigned short,unsigned short,float,float,float);
};
}}
using namespace Scaleform::Render;
PrimitiveFill* Render_GlyphCache_GetFill(GlyphCache*,unsigned,unsigned);
void Scaleform_RefCountImpl_AddRef(Font*);
void Render_ArrayPaged_allocPage_2(EntryPages*,size_t);
void TextMeshProvider::addVectorGlyph(TmpTextStorage& storage,unsigned long color,FontCacheHandle* font,
    unsigned short glyphIndex,unsigned short flags,float fontSize,float x,float y) {
    GlyphCache* cache = pCache;
    TmpTextMeshEntry e;
    e.type = 8;
    e.textureId = 0;
    e.index = static_cast<unsigned>(storage.entries.size);
    e.color = color;
    e.fill = Render_GlyphCache_GetFill(cache,e.type,0);
    ++e.fill->references;
    Scaleform_RefCountImpl_AddRef(font->pFont);
    e.font = font->pFont;
    e.glyph = glyphIndex;
    e.flags = flags;
    e.fontSize = fontSize;
    e.x = x;
    e.y = y;
    EntryPages& entries = storage.entries;
    size_t page = entries.size >> 6;
    if (page >= entries.pageCount) Render_ArrayPaged_allocPage_2(&entries,page);
    memcpy(&entries.pages[page][entries.size & 63],&e,sizeof(e));
    ++entries.size;
}
}   // namespace f4m_14246f020

// @f4 0x142472200
// Scaleform::Render::TextMeshProvider::snapX   render_textmeshprovider.cpp:1939
namespace f4m_142472210 {
extern float DAT_142c4b1a0;

struct Params_142472210
{
    char pad00[0x7c];
    float x;                // 0x7c
    float y;                // 0x80
    char pad84[0x1c];
    float a0;               // 0xa0
    float a1;               // 0xa4
    char padA8[4];
    float a3;               // 0xac
    float b0;               // 0xb0
    float b1;               // 0xb4
    char padB8[4];
    float b3;               // 0xbc
    float c0;               // 0xc0
    float c1;               // 0xc4
    char padC8[4];
    float c3;               // 0xcc
};

float Render_TextMeshProvider_snapX(void* unused, Params_142472210* p)
{
    float x = p->x;
    float y = p->y;
    float f = floorf(y * p->a1 + x * p->a0 + p->a3 + DAT_142c4b1a0);
    float u = y * p->b1 + x * p->b0;
    return f * p->c0 + (u + p->b3) * p->c1 + p->c3;
}
}   // namespace f4m_142472210

// @f4 0x1424722a0
// Scaleform::Render::TextMeshProvider::snapY   render_textmeshprovider.cpp:1950
namespace f4m_1424722b0 {
// src: PC_PDB_2019 0x1424722b0
namespace Scaleform { namespace Render {

struct Matrix2F { float M[2][4]; };

struct GlyphRunData
{
    char pad[0x7c];
    float NewLineX;          // +0x7c
    float NewLineY;          // +0x80
    char pad84[0x1c];
    Matrix2F DirMtx;         // +0xa0
    Matrix2F InvMtx;         // +0xc0
};

class TextMeshProvider
{
    float snapY(const GlyphRunData& data) const;
};

float TextMeshProvider::snapY(const GlyphRunData& data) const
{
    float x = data.NewLineX;
    float y = data.NewLineY;
    float ty = floorf(data.DirMtx.M[1][1] * y + data.DirMtx.M[1][0] * x + data.DirMtx.M[1][3] + 0.5f);
    float tx = data.DirMtx.M[0][1] * y + data.DirMtx.M[0][0] * x + data.DirMtx.M[0][3];
    return data.InvMtx.M[1][1] * ty + data.InvMtx.M[1][0] * tx + data.InvMtx.M[1][3];
}

} }
}   // namespace f4m_1424722b0

// @f4 0x142b38050
// `dynamic initializer for 'Scaleform::Render::ImageGlyphVertex::Format''   render_textmeshprovider.cpp:50
namespace f4m_142b38060 {
void destroy_Format();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Format()
{
    atexit_f(destroy_Format);
}
}   // namespace f4m_142b38060

// @f4 0x142b38060
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_refcount.h:402
namespace f4m_142b38070 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b38070()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b38070

// @f4 0x142c01bf0
// `dynamic atexit destructor for 'Scaleform::Render::ImageGlyphVertex::Format''
namespace f4m_142c01c00 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_1438a3030;

void Scaleform_RefCountImpl_Release(void* instance);

void destroy_Format()
{
    if (DAT_1438a3030) {
        Scaleform_RefCountImpl_Release(DAT_1438a3030);
    }
}
}   // namespace f4m_142c01c00
