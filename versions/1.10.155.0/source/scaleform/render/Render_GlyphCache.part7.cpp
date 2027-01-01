#include "f4_common.h"
#include <string.h>
#include <math.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdarg.h>
#include <windows.h>

// @f4 0x14242ff90
// Scaleform::Render::RecursiveBlur<Scaleform::Render::ImgBlurWrapperX,Scaleform::ArrayLH_POD<float,2,Scaleform::ArrayDefaultPolicy>,Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy>    render_glyphcache.cpp:1306
namespace f4m_14242ffa0 {
// src: PC_PDB_2019 0x14242ffa0 (function name, class names, template arguments)
// src: PDB 1.10.155 (members, method and parameter names, layouts, base classes)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        typedef T Element;

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize); the shared symbol map names Resize for both instances used here
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void Resize(unsigned __int64 newSize);
    };

    // src: PDB 1.10.155 (member, Resize, operator[])
    template <class Storage>
    class ArrayBase
    {
    public:
        void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }
        typename Storage::Element& operator[](unsigned __int64 index) { return Data.Data[index]; }

        Storage Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, GetWidth, GetHeight, GetPixel, CopySpanTo): a rectangle of an 8-bit image, read
        // and written row by row
        class ImgBlurWrapperX
        {
        public:
            unsigned GetWidth() const { return W; }
            unsigned GetHeight() const { return H; }
            unsigned char GetPixel(unsigned column, unsigned row) const { return Img[Pitch * (Sy + row) + Sx + column]; }

            void CopySpanTo(unsigned column, unsigned row, unsigned count, const unsigned char* source)
            {
                memcpy(Img + Pitch * (Sy + row) + Sx + column, source, count);
            }

        private:
            unsigned char* Img;
            unsigned Pitch;
            unsigned Sx;
            unsigned Sy;
            unsigned W;
            unsigned H;
        };

        template <class Image, class SumArray, class ByteArray>
        void RecursiveBlur(Image& img, float radius, SumArray& sum, ByteArray& buf);

        // A recursive Gaussian blur of the image along its rows: each row runs forward through the third-order filter
        // into the sum buffer, padded on both sides, then backward into the byte buffer, which is copied back.
        template <>
        void RecursiveBlur<ImgBlurWrapperX, ArrayLH_POD<float, 2, ArrayDefaultPolicy>,
                           ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >(
            ImgBlurWrapperX& img, float radius, ArrayLH_POD<float, 2, ArrayDefaultPolicy>& sum,
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>& buf)
        {
            if (radius < 0.62f)
                radius = 0.62f;

            int width = img.GetWidth();
            int height = img.GetHeight();
            int margin = int(ceilf(radius)) + 3;
            int column, row;

            // the filter's coefficients for this radius
            float sigma = radius * 0.5f;
            float scale = (sigma < 2.5f) ?
                          3.97156f - 4.14554f * sqrtf(1 - 0.26891f * sigma) :
                          0.98711f * sigma - 0.96330f;

            float scale2 = scale * scale;
            float scale3 = scale2 * scale;

            float norm = 1.0f / (1.578250f + 2.444130f * scale + 1.428100f * scale2 + 0.422205f * scale3);
            float back1 = 2.44413f * scale + 2.85619f * scale2 + 1.26661f * scale3;
            float back2 = -1.42810f * scale2 + -1.26661f * scale3;
            float back3 = 0.422205f * scale3;

            float gain = 1.0f - (back1 + back2 + back3) * norm;

            back1 *= norm;
            back2 *= norm;
            back3 *= norm;

            sum.Resize(width + 2 * margin);
            buf.Resize(width + 2 * margin);

            for (row = 0; row < height; row++)
            {
                float out0 = 0, out1 = 0, out2 = 0, out3 = 0;

                for (column = 0; column < margin; ++column)
                    sum[column] = 0;

                // forward
                for (column = 0; column < width; ++column)
                {
                    out0 = sum[column + margin] = gain * img.GetPixel(column, row) + back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                }

                for (column = 0; column < margin; ++column)
                {
                    out0 = sum[column + width + margin] = back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                }

                out0 = out1 = out2 = out3 = 0;

                // backward, rounded into the byte buffer
                for (column = width + margin + margin - 1; column >= margin; --column)
                {
                    out0 = gain * sum[column] + back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                    buf[column] = (unsigned char)(out0 + 0.5f);
                }
                img.CopySpanTo(0, row, width, &buf[margin]);
            }
        }
    }
}
}   // namespace f4m_14242ffa0

// @f4 0x1424306c0
// Scaleform::Render::RecursiveBlur<Scaleform::Render::ImgBlurWrapperY,Scaleform::ArrayLH_POD<float,2,Scaleform::ArrayDefaultPolicy>,Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy>    render_glyphcache.cpp:1306
namespace f4m_1424306d0 {
// src: PC_PDB_2019 0x1424306d0 (function name, class names, template arguments)
// src: PDB 1.10.155 (members, method and parameter names, layouts, base classes)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        typedef T Element;

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize); the shared symbol map names Resize for both instances used here
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void Resize(unsigned __int64 newSize);
    };

    // src: PDB 1.10.155 (member, Resize, operator[])
    template <class Storage>
    class ArrayBase
    {
    public:
        void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }
        typename Storage::Element& operator[](unsigned __int64 index) { return Data.Data[index]; }

        Storage Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, GetWidth, GetHeight, GetPixel, CopySpanTo): a rectangle of an 8-bit image, read
        // and written column by column (its columns are the blur's rows)
        class ImgBlurWrapperY
        {
        public:
            unsigned GetWidth() const { return H; }
            unsigned GetHeight() const { return W; }
            unsigned char GetPixel(unsigned column, unsigned row) const { return Img[Pitch * (Sy + column) + Sx + row]; }

            void CopySpanTo(unsigned column, unsigned row, unsigned count, const unsigned char* source)
            {
                unsigned char* pixel = Img + Pitch * (Sy + column) + Sx + row;
                do
                {
                    *pixel = *source++;
                    pixel += Pitch;
                } while (--count);
            }

        private:
            unsigned char* Img;
            unsigned Pitch;
            unsigned Sx;
            unsigned Sy;
            unsigned W;
            unsigned H;
        };

        template <class Image, class SumArray, class ByteArray>
        void RecursiveBlur(Image& img, float radius, SumArray& sum, ByteArray& buf);

        // A recursive Gaussian blur of the image along its columns: each row runs forward through the third-order filter
        // into the sum buffer, padded on both sides, then backward into the byte buffer, which is copied back.
        template <>
        void RecursiveBlur<ImgBlurWrapperY, ArrayLH_POD<float, 2, ArrayDefaultPolicy>,
                           ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >(
            ImgBlurWrapperY& img, float radius, ArrayLH_POD<float, 2, ArrayDefaultPolicy>& sum,
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>& buf)
        {
            if (radius < 0.62f)
                radius = 0.62f;

            int width = img.GetWidth();
            int height = img.GetHeight();
            int margin = int(ceilf(radius)) + 3;
            int column, row;

            // the filter's coefficients for this radius
            float sigma = radius * 0.5f;
            float scale = (sigma < 2.5f) ?
                          3.97156f - 4.14554f * sqrtf(1 - 0.26891f * sigma) :
                          0.98711f * sigma - 0.96330f;

            float scale2 = scale * scale;
            float scale3 = scale2 * scale;

            float norm = 1.0f / (1.578250f + 2.444130f * scale + 1.428100f * scale2 + 0.422205f * scale3);
            float back1 = 2.44413f * scale + 2.85619f * scale2 + 1.26661f * scale3;
            float back2 = -1.42810f * scale2 + -1.26661f * scale3;
            float back3 = 0.422205f * scale3;

            float gain = 1.0f - (back1 + back2 + back3) * norm;

            back1 *= norm;
            back2 *= norm;
            back3 *= norm;

            sum.Resize(width + 2 * margin);
            buf.Resize(width + 2 * margin);

            for (row = 0; row < height; row++)
            {
                float out0 = 0, out1 = 0, out2 = 0, out3 = 0;

                for (column = 0; column < margin; ++column)
                    sum[column] = 0;

                // forward
                for (column = 0; column < width; ++column)
                {
                    out0 = sum[column + margin] = gain * img.GetPixel(column, row) + back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                }

                for (column = 0; column < margin; ++column)
                {
                    out0 = sum[column + width + margin] = back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                }

                out0 = out1 = out2 = out3 = 0;

                // backward, rounded into the byte buffer
                for (column = width + margin + margin - 1; column >= margin; --column)
                {
                    out0 = gain * sum[column] + back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                    buf[column] = (unsigned char)(out0 + 0.5f);
                }
                img.CopySpanTo(0, row, width, &buf[margin]);
            }
        }
    }
}
}   // namespace f4m_1424306d0

// @f4 0x142431490
// Scaleform::ArrayPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect,6,16,2>::ArrayPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect,6,16,2>
namespace f4m_1424314a0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" TargetStruct* Scaleform_ArrayPagedLH_POD_ctor(TargetStruct* self)
{
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;

    return self;
}
}   // namespace f4m_1424314a0

// @f4 0x142431d40
// Scaleform::Render::GlyphScanlineFilter::GlyphScanlineFilter   render_glyphcache.h:157
namespace f4m_142431d50 {
namespace Scaleform {
namespace Render {
class GlyphScanlineFilter {
public:
    GlyphScanlineFilter(float centerWeight, float innerWeight, float outerWeight);

private:
    unsigned char Center[256];
    unsigned char Inner[256];
    unsigned char Outer[256];
};

// src: PC_PDB_2019 0x142431d50
GlyphScanlineFilter::GlyphScanlineFilter(float centerWeight, float innerWeight, float outerWeight)
{
    const float normalization = 1.0f / (2.0f * innerWeight + centerWeight + 2.0f * outerWeight);
    centerWeight *= normalization;
    innerWeight *= normalization;
    outerWeight *= normalization;
    for (unsigned intensity = 0; intensity < 256; ++intensity) {
        Center[intensity] = static_cast<unsigned char>(floorf(intensity * centerWeight));
        Inner[intensity] = static_cast<unsigned char>(floorf(intensity * innerWeight));
        Outer[intensity] = static_cast<unsigned char>(floorf(intensity * outerWeight));
    }
}
}
}
}   // namespace f4m_142431d50

// @f4 0x1424325c0
// Scaleform::ListAllocLH_POD<Scaleform::Render::GlyphNode,127,75>::~ListAllocLH_POD<Scaleform::Render::GlyphNode,127,75>
namespace f4m_1424325d0 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_ListAllocLH_POD_dtor(void* self)
{
    void* node = *static_cast<void**>(self);
    if (node != nullptr) {
        do {
            void* obj = Scaleform_Memory_pGlobalHeap;
            void* next = *reinterpret_cast<void**>(static_cast<uint8_t*>(node) + 0x1fc0);
            void** vtable = *static_cast<void***>(obj);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtable[0x60 / 8]);
            fn(obj, node);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_1424325d0

// @f4 0x142432600
// Scaleform::ListAllocLH_POD<Scaleform::Render::GlyphSlot,127,75>::~ListAllocLH_POD<Scaleform::Render::GlyphSlot,127,75>
namespace f4m_142432610 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_ListAllocLH_POD_dtor_2(void* self)
{
    void* node = *static_cast<void**>(self);
    if (node != nullptr) {
        do {
            void* obj = Scaleform_Memory_pGlobalHeap;
            void* next = *reinterpret_cast<void**>(static_cast<uint8_t*>(node) + 0x3398);
            void** vtable = *static_cast<void***>(obj);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtable[0x60 / 8]);
            fn(obj, node);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_142432610

// @f4 0x142432640
// Scaleform::ListAllocLH_POD<Scaleform::Render::TextNotifier,127,75>::~ListAllocLH_POD<Scaleform::Render::TextNotifier,127,75>
namespace f4m_142432650 {
struct Node
{
    uint8_t unknown000[0xfe0];
    Node* next;
};

struct Interface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Node* node) = 0;
};

extern Interface* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocLH_POD_dtor_3(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    Node* next;
    do
    {
        Interface* iface = Scaleform_Memory_pGlobalHeap;
        next = current->next;
        iface->unknown060(current);
        current = next;
    } while (next != NULL);
}
}   // namespace f4m_142432650

// @f4 0x1424327b0
// Scaleform::Render::GlyphCache::~GlyphCache   render_glyphcache.cpp:267
namespace f4m_1424327c0 {
extern unsigned char DAT_142eeade0[];
void Render_LinearHeap_ClearAndRelease(void* heap);

struct RefCount_1424327c0 {
    long refCount;
};

struct ReleaseObject_1424327c0 {
    virtual void reserved0();
    virtual void reserved1();
    virtual void Release();
};

struct Heap_1424327c0 {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void reserved10();
    virtual void reserved11();
    virtual void Free(void* data);
};

struct DataArray_1424327c0 {
    void* data;
    unsigned char reserved[0x10];
};

struct ImageWord_1424327c0 {
    union {
        void* ptr;
        RefCount_1424327c0* counted;
        ReleaseObject_1424327c0* released;
    };
};

struct ImageData_1424327c0 {
    union {
        struct {
            unsigned char reserved00[0x18];
            RefCount_1424327c0* count;
            unsigned char reserved20[0x20];
            ReleaseObject_1424327c0* fillA;
            ReleaseObject_1424327c0* fillB;
            void* reserved50;
            unsigned char reserved58[0x08];
            unsigned char queue[0x20];
        };
        ImageWord_1424327c0 words[16];
    };
};

struct Fitter_1424327c0 {
    void* vftable;
    unsigned char reserved[0x08];
    unsigned char heap[0x110];
    ~Fitter_1424327c0()
    {
        Render_LinearHeap_ClearAndRelease(heap);
        vftable = DAT_142eeade0;
    }
};

struct Rasterizer_1424327c0 {
    void* vftable;
    unsigned char heap[0x5c8];
    ~Rasterizer_1424327c0()
    {
        Render_LinearHeap_ClearAndRelease(heap);
        vftable = DAT_142eeade0;
    }
};

struct GlyphCache_1424327c0 {
    void* refCountVftable;
    unsigned char reserved08[0x08];
    void* cacheBaseVftable;
    void* configVftable;
    unsigned char fields20[0x78];
    ImageData_1424327c0 textures[32];
    unsigned char queue1098[0x70];
    ImageWord_1424327c0 loopAnchor;
    unsigned char fields1110[0xe8];
    ReleaseObject_1424327c0* updateBuffer;
    unsigned char glyphsToUpdate[0x28];
    DataArray_1424327c0 rectsToUpdate;
    unsigned char textLists[0x20];
    void* notifierVftable;
    unsigned char reserved1268[0x08];
    void* fontHandleManager;
    unsigned char fields1278[0x20];
    unsigned char vectorGlyphCache[0x08];
    void* solidFill;
    void* maskFill;
    unsigned char fields12b0[0x108];
    Fitter_1424327c0 fitter;
    Rasterizer_1424327c0 rasterizer;
    DataArray_1424327c0 rasterData;
    DataArray_1424327c0 rasterDataSrc;
    DataArray_1424327c0 knockOutCopy;
    unsigned char reserved1af0[0x08];
    DataArray_1424327c0 blurStack;
    DataArray_1424327c0 blurSum;
    unsigned char heap1[0x28];
    unsigned char heap2[0x28];
    void* strokerVftable;
    unsigned char strokerRest[0x50];
    void* tmpPath1Vftable;
    unsigned char tmpPath1Rest[0x58];
    void* tmpPath2Vftable;
};

extern unsigned char DAT_142f1b1b8[];
extern unsigned char DAT_142f1b1c0[];
extern unsigned char DAT_142f1b1d0[];
extern unsigned char DAT_142eeade0[];
extern unsigned char DAT_142f1b000[];
extern unsigned char DAT_142f1b020[];
extern unsigned char DAT_142f1ae90[];
extern Heap_1424327c0* Scaleform_Memory_pGlobalHeap;

void Render_GlyphCache_Destroy(GlyphCache_1424327c0* cache);
void Render_LinearHeap_ClearAndRelease(void* heap);
void Scaleform_RefCountNTSImpl_Release(void* object);
void Scaleform_RefCountImpl_Release(void* object);
void Scaleform_HashSetBase_dtor_2(void* hashSet);
void Scaleform_ArrayPagedBase_ClearAndRelease(void* array);
void Render_GlyphQueue_dtor(void* queue);
void Render_ImageData_freePlanes(ImageData_1424327c0* image);
void Scaleform_RefCountImplCore_dtor(GlyphCache_1424327c0* cache);

void Render_GlyphCache_dtor(GlyphCache_1424327c0* cache)
{
    cache->refCountVftable = DAT_142f1b1b8;
    cache->cacheBaseVftable = DAT_142f1b1c0;
    cache->configVftable = DAT_142f1b1d0;
    Render_GlyphCache_Destroy(cache);

    cache->tmpPath2Vftable = DAT_142eeade0;
    cache->tmpPath1Vftable = DAT_142eeade0;
    cache->strokerVftable = DAT_142eeade0;
    Render_LinearHeap_ClearAndRelease(&cache->heap2);
    Render_LinearHeap_ClearAndRelease(&cache->heap1);

    Scaleform_Memory_pGlobalHeap->Free(cache->blurSum.data);
    Scaleform_Memory_pGlobalHeap->Free(cache->blurStack.data);
    Scaleform_Memory_pGlobalHeap->Free(cache->knockOutCopy.data);
    Scaleform_Memory_pGlobalHeap->Free(cache->rasterDataSrc.data);
    Scaleform_Memory_pGlobalHeap->Free(cache->rasterData.data);

    cache->rasterizer.~Rasterizer_1424327c0();
    cache->fitter.~Fitter_1424327c0();

    if (cache->maskFill)
        Scaleform_RefCountNTSImpl_Release(cache->maskFill);
    if (cache->solidFill)
        Scaleform_RefCountNTSImpl_Release(cache->solidFill);

    Scaleform_HashSetBase_dtor_2(&cache->vectorGlyphCache);

    if (cache->fontHandleManager)
        Scaleform_RefCountImpl_Release(cache->fontHandleManager);

    void* updateData = cache->rectsToUpdate.data;
    cache->notifierVftable = DAT_142f1b000;
    Scaleform_Memory_pGlobalHeap->Free(updateData);

    Scaleform_ArrayPagedBase_ClearAndRelease(&cache->glyphsToUpdate);

    if (cache->updateBuffer)
        cache->updateBuffer->Release();

    Render_GlyphQueue_dtor(&cache->queue1098);

    int index = 31;
    ImageWord_1424327c0* slot = &cache->loopAnchor;
    for (; index >= 0; --index) {
        slot -= 16;
        if (slot[0].counted)
            Scaleform_RefCountNTSImpl_Release(slot[0].counted);
        if (slot[-1].released)
            slot[-1].released->Release();
        if (slot[-2].released)
            slot[-2].released->Release();
        Render_ImageData_freePlanes(reinterpret_cast<ImageData_1424327c0*>(slot - 10));
        RefCount_1424327c0* count = slot[-7].counted;
        if (count && _InterlockedDecrement(&count->refCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(count);
    }

    cache->configVftable = DAT_142f1b020;
    cache->cacheBaseVftable = DAT_142f1ae90;
    Scaleform_RefCountImplCore_dtor(cache);
}
}   // namespace f4m_1424327c0

// @f4 0x142432a20
// Scaleform::Render::GlyphQueue::~GlyphQueue
namespace f4m_142432a30 {
class HandleManager_1424339b0;

class MemoryManager_142432a30 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

class HandleManager_142432a30;
extern HandleManager_1424339b0* Scaleform_Memory_pGlobalHeap;

void Render_Fence_Release(void* object);

struct NodeFE0_142432a30 {
    uint8_t unk00[0xfe0];       
    NodeFE0_142432a30* next;    
};

struct Node1FC0_142432a30 {
    uint8_t unk00[0x1fc0];      
    Node1FC0_142432a30* next;   
};

struct Node3398_142432a30 {
    uint8_t unk00[0x3398];      
    Node3398_142432a30* next;   
};

struct Slot_142432a30 {
    int64_t key;                
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
};

struct Table_142432a30 {
    uint64_t unk00;             
    uint64_t lastIndex;         
    Slot_142432a30 slots[1];    
};

struct Object_142432a30 {
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    Node3398_142432a30* unk20;     
    uint64_t unk28;                
    uint64_t unk30;                
    uint64_t unk38;                
    uint64_t unk40;                
    uint64_t unk48;                
    uint64_t unk50;                
    uint64_t unk58;                
    uint64_t unk60;                
    uint64_t unk68;                
    uint64_t unk70;                
    uint64_t unk78;                
    uint64_t unk80;                
    uint64_t unk88;                
    uint64_t unk90;                
    uint64_t unk98;                
    uint64_t unkA0;                
    uint64_t unkA8;                
    uint64_t unkB0;                
    uint64_t unkB8;                
    void* unkC0;                   
    Node1FC0_142432a30* unkC8;     
    uint64_t unkD0;                
    uint64_t unkD8;                
    uint64_t unkE0;                
    uint64_t unkE8;                
    void* unkF0;                   
    uint64_t unkF8;                
    uint64_t unk100;               
    Table_142432a30* table108;     
    uint64_t unk110;               
    NodeFE0_142432a30* unk118;     
};

void Render_GlyphQueue_dtor(Object_142432a30* object)
{
    NodeFE0_142432a30* node = object->unk118;
    while (node) {
        NodeFE0_142432a30* next = node->next;
        ((MemoryManager_142432a30*)(*reinterpret_cast<HandleManager_142432a30**>(&Scaleform_Memory_pGlobalHeap)))->unk60(node);
        node = next;
    }

    if (object->table108) {
        uint64_t last = object->table108->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            if (object->table108->slots[index].key != -2)
                object->table108->slots[index].key = -2;
        }
        ((MemoryManager_142432a30*)(*reinterpret_cast<HandleManager_142432a30**>(&Scaleform_Memory_pGlobalHeap)))->unk60(object->table108);
        object->table108 = 0;
    }

    ((MemoryManager_142432a30*)(*reinterpret_cast<HandleManager_142432a30**>(&Scaleform_Memory_pGlobalHeap)))->unk60(object->unkF0);

    Node1FC0_142432a30* other = object->unkC8;
    while (other) {
        Node1FC0_142432a30* next = other->next;
        ((MemoryManager_142432a30*)(*reinterpret_cast<HandleManager_142432a30**>(&Scaleform_Memory_pGlobalHeap)))->unk60(other);
        other = next;
    }

    if (object->unkC0)
        Render_Fence_Release(object->unkC0);

    Node3398_142432a30* tail = object->unk20;
    while (tail) {
        Node3398_142432a30* next = tail->next;
        ((MemoryManager_142432a30*)(*reinterpret_cast<HandleManager_142432a30**>(&Scaleform_Memory_pGlobalHeap)))->unk60(tail);
        tail = next;
    }
}
}   // namespace f4m_142432a30

// @f4 0x142432c50
// Scaleform::Render::VectorGlyphShape::~VectorGlyphShape   render_textmeshprovider.h:126
namespace f4m_142432c60 {
struct Object;

struct Member18_Object
{
	char data[0x30];
};

struct Object
{
	char* p0;
	char pad08[0x8];
	char* p10;
	Member18_Object k18;
	unsigned __int64 u48;
	unsigned __int64 u50;
};

extern char DAT_142f1af88[];
extern char DAT_142f1af90[];
extern char DAT_142ec96e0[];
extern char DAT_142ec96f0[];
extern char DAT_142ec95f0[];
void Scaleform_RefCountNTSImpl_Release(unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Render_MeshKeySetHandle_releaseCache(void*);
void Scaleform_RefCountImplCore_dtor(Object*);

void Render_VectorGlyphShape_dtor(Object* apThis)
{
	apThis->p0 = DAT_142f1af88;
	apThis->p10 = DAT_142f1af90;
	unsigned __int64 v0 = apThis->u50;
	if (v0)
	{
	Scaleform_RefCountNTSImpl_Release(v0);
	}
	unsigned __int64 v1 = apThis->u48;
	if (v1)
	{
	Scaleform_RefCountImpl_Release(v1);
	}
	apThis->p0 = DAT_142ec96e0;
	apThis->p10 = DAT_142ec96f0;
	Render_MeshKeySetHandle_releaseCache(&apThis->k18);
	apThis->p10 = DAT_142ec95f0;
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace f4m_142432c60

// @f4 0x1424333f0
// Scaleform::Render::GlyphCache::EvictNotifier::`scalar deleting destructor'
namespace f4m_142433400 {
extern void* DAT_142f1b000[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** GlyphCache_EvictNotifier_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1b000;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142433400

// @f4 0x142433480
// Scaleform::Render::GlyphCache::`scalar deleting destructor'
namespace f4m_142433490 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Render_GlyphCache_dtor(void* apThis);

void* Render_GlyphCache_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_GlyphCache_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142433490

// @f4 0x1424335d0
// Scaleform::Render::GlyphTextureImage::`scalar deleting destructor'
namespace f4m_1424335e0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Render_Image_dtor(void* apThis);

void* Render_GlyphTextureImage_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_Image_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424335e0

// @f4 0x142433640
// Scaleform::Render::VectorGlyphShape::`scalar deleting destructor'
namespace f4m_142433650 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Render_VectorGlyphShape_dtor(void* apThis);

void* Render_VectorGlyphShape_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_VectorGlyphShape_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142433650

// @f4 0x142433b90
// Scaleform::Render::GlyphCache::ClearCache   render_glyphcache.cpp:300
namespace f4m_142433ba0 {
extern "C" void Render_GlyphCache_UnpinAllSlots(void* self);
extern "C" void Render_GlyphQueue_Clear(void* self);
extern "C" void Scaleform_HashSetBase_Clear(void* self);

struct Cls_142433ba0 {
    uint8_t unk00[0x11d4];
    uint32_t unk11d4;
    uint32_t unk11d8;
    uint32_t unk11dc;
    uint8_t unk11e0[0x10];
    uint32_t unk11f0;
    uint32_t unk11f4;
    uint8_t unk11f8[0x20];
    uint32_t unk1218;
    uint32_t unk121c;
    uint8_t unk1220[0x50];
    void* unk1270;
    void* unk1278;
    uint8_t unk1280[0x8];
};

extern "C" void Render_GlyphCache_ClearCache(Cls_142433ba0* self)
{
    Render_GlyphCache_UnpinAllSlots(reinterpret_cast<uint8_t*>(self) - 0x18);
    Render_GlyphQueue_Clear(reinterpret_cast<uint8_t*>(self) + 0x1080);
    self->unk11d4 = 0;
    self->unk11d8 = 0;
    self->unk11dc = 0;
    self->unk11f0 = 0;
    self->unk11f4 = 0;
    self->unk1218 = 0;
    self->unk121c = 0;
    void* rcx = reinterpret_cast<uint8_t*>(self) + 0x1270;
    void* rax = nullptr;
    if (rcx != nullptr) {
        rax = reinterpret_cast<uint8_t*>(rcx) - 0x28;
    }
    *reinterpret_cast<void**>(rcx) = rax;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 8) = rax;
    Scaleform_HashSetBase_Clear(reinterpret_cast<uint8_t*>(self) + 0x1280);
}
}   // namespace f4m_142433ba0

// @f4 0x142433c80
// Scaleform::Render::ImgBlurWrapperX::CopySpanTo   render_glyphcache.cpp:1259
namespace f4m_142433c90 {
struct PixelCopyRegion { unsigned char* data; unsigned int pitch; unsigned int x; unsigned int y; };
// src: reasoned name; copies bytes into a pitched region at a relative pixel offset.
void CopyPitchedRegionBytes(PixelCopyRegion* region, unsigned int x, unsigned int y,
    unsigned int count, const void* source)
{
    unsigned __int64 offset = (region->y + y) * region->pitch;
    offset += region->x;
    offset += x;
    memcpy(region->data + offset, source, count);
}
}   // namespace f4m_142433c90

// @f4 0x142433cb0
// Scaleform::Render::ImgBlurWrapperY::CopySpanTo   render_glyphcache.cpp:1284
namespace f4m_142433cc0 {
struct FUN_142433cc0_Struct {
    uint8_t* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void Render_ImgBlurWrapperY_CopySpanTo(FUN_142433cc0_Struct* self, uint32_t x, uint32_t y, uint32_t count, uint8_t* src)
{
    uint32_t a = self->unk10 + x;
    uint32_t b = self->unk0c;
    uint32_t c = a * self->unk08;
    uint64_t offset = (uint64_t)c + b + y;
    uint8_t* dst = self->unk00 + offset;
    do {
        *dst = *src;
        src++;
        dst += self->unk08;
    } while (--count);
}
}   // namespace f4m_142433cc0

// @f4 0x142433cf0
// Scaleform::Render::GlyphTextureImage::Create   render_glyphcache.cpp:58
namespace f4m_142433d00 {
// Scaleform::Render::GlyphTextureImage vftable
extern const void* const DAT_142f1b0c0[];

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
        virtual void* Alloc(UPInt size, unsigned flags);
    };

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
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

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        ArrayData() : Data(0), Size(0) {}

        void Resize(UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        void Resize(UPInt newSize) { Data.Resize(newSize); }
        T& operator[](UPInt index) { return Data.Data[index]; }

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    namespace Render
    {
        class Texture;
        template <class T>
        class Matrix2x4;

        class ImageUpdateSync
        {
        public:
            virtual ~ImageUpdateSync();
        };

        enum ImageFormat
        {
            Image_None,
            Image_A8 = 9
        };

        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(const Size& sz) { SetSize(sz.Width, sz.Height); }
            void SetSize(T w, T h) { Width = w; Height = h; }

            T Width, Height;
        };

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class Texture;

        class Image : public ImageBase
        {
        public:
            Image(ImageUpdateSync* sync = 0) : pUpdateSync(sync), pInverseMatrix(0) {}
            virtual ~Image();

        protected:
            void initTexture_NoAddRef(Texture* ptexture);

        public:

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };

        struct TextureFormat
        {
            struct Mapping;
        };

        class TextureManager
        {
        public:
            virtual ~TextureManager();
            virtual Texture* CreateTexture(ImageFormat format, unsigned mipLevels, const Size<unsigned long>& size, unsigned use, ImageBase* pimage, TextureFormat::Mapping* pmapping = 0);
        };

        class GlyphCache;

        class TextureImage : public Image
        {
        public:
            TextureImage(ImageFormat format, const Size<unsigned long>& size, unsigned use, ImageUpdateSync* sync = 0)
                : Image(sync), Format(format), ISize(size), Use(use) {}
            virtual ~TextureImage();

            ImageFormat Format;
            Size<unsigned long> ISize;
            unsigned Use;
        };

        // The game's GlyphTextureImage vftable (DAT_142f1b0c0) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) GlyphTextureImage : public TextureImage
        {
        public:
            GlyphTextureImage(GlyphCache* cache, unsigned textureId, const Size<unsigned long>& size, unsigned use)
                : TextureImage(Image_A8, size, use), pCache(cache), TextureId(textureId)
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142f1b0c0;
            }

            void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
            void operator delete(void* p, MemoryHeap* heap);

            static GlyphTextureImage* Create(MemoryHeap* heap, TextureManager* texMan, GlyphCache* cache, unsigned textureId, const Size<unsigned long>& size, unsigned use);

            GlyphCache* pCache;
            unsigned TextureId;
        };

        // src: PC_PDB_2019 0x142433d00
        GlyphTextureImage* GlyphTextureImage::Create(MemoryHeap* heap, TextureManager* texMan, GlyphCache* cache, unsigned textureId, const Size<unsigned long>& size, unsigned use)
        {
            GlyphTextureImage* pimage = new (heap) GlyphTextureImage(cache, textureId, size, use);
            Texture* ptexture = texMan->CreateTexture(Image_A8, 1, size, use, pimage, 0);
            if (!ptexture)
            {
                pimage->Release();
                return 0;
            }
            pimage->initTexture_NoAddRef(ptexture);
            return pimage;
        }    }
}
}   // namespace f4m_142433d00

// @f4 0x142434930
// Scaleform::Render::GlyphCache::Destroy   render_glyphcache.cpp:273
namespace f4m_142434940 {
namespace Scaleform {

template <class T, int N> struct AllocatorLH {};

struct RefCountVImpl_Base
{
    virtual ~RefCountVImpl_Base();
    int RefCount;
};

void Scaleform_RefCountImpl_Release(void* obj);      // RefCountVImpl::Release

template <class T>
class Ptr
{
public:
    Ptr& operator=(int)
    {
        T* old = pObject;
        if (old)
            Scaleform_RefCountImpl_Release(old);
        pObject = 0;
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template <class T>
class List
{
public:
    void Clear() { Root.pNext = Root.pPrev = static_cast<T*>(&Root); }
    ListNode<T> Root;
};

namespace Render {

struct VectorGlyphShapeFields : public RefCountVImpl_Base
{
    char pad[0x28 - 0x10];
};

struct VectorGlyphShape : public VectorGlyphShapeFields, public ListNode<VectorGlyphShape>
{
    struct PtrHashFunctor {};
};

}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();
    void* pTable;
};

template <class C, class HashF>
class HashsetCachedEntry {};

namespace Render {

class FontCacheHandleManager : public RefCountVImpl_Base
{
public:
    void DestroyAllFonts();
};

struct RQCacheInterface
{
    void* pad0;
    void* pOwner;
};

struct GlyphQueue
{
    void Clear();
    char data[0x148];
};

struct GlyphTextureMapper
{
    bool bValid;
    char pad01[0x7b];
    uint32_t Value;
};

struct TextureUpdatePacker
{
    char pad00[8];
    uint32_t CurX;                          // 0x08
    uint32_t CurY;                          // 0x0c
    uint32_t Count;                         // 0x10
};

struct PagedArray
{
    char pad00[8];
    void* pPages;                           // 0x08
    char pad10[0x28 - 0x10];
};

struct UnsafeArray
{
    char pad00[8];
    void* pData;                            // 0x08
    char pad10[0x18 - 0x10];
};

class GlyphCache
{
public:
    void Destroy();
    void UnpinAllSlots();

    char pad00[0x80];
    uint32_t MaxNumTextures;                // 0x80
    char pad84[0x98 - 0x84];
    GlyphTextureMapper Textures[32];        // 0x98
    GlyphQueue Queue;                       // 0x1098
    uint32_t Method;                        // 0x11e0
    TextureUpdatePacker UpdatePacker;       // 0x11e4
    char pad11f8[0x1200 - 0x11f8];
    PagedArray GlyphsToUpdate;              // 0x1200
    UnsafeArray RectsToUpdate;              // 0x1228
    char pad1240[0x1270 - 0x1240];
    Ptr<FontCacheHandleManager> pFontHandleManager;     // 0x1270
    RQCacheInterface* pRQCaches;            // 0x1278
    char pad1280[0x1288 - 0x1280];
    List<VectorGlyphShape> VectorGlyphShapeList;        // 0x1288
    HashSetBase<Ptr<VectorGlyphShape>, VectorGlyphShape::PtrHashFunctor, VectorGlyphShape::PtrHashFunctor,
                AllocatorLH<Ptr<VectorGlyphShape>, 2>,
                HashsetCachedEntry<Ptr<VectorGlyphShape>, VectorGlyphShape::PtrHashFunctor> > VectorGlyphCache;  // 0x1298
};

// src: PC_PDB_2019 0x142434940
void GlyphCache::Destroy()
{
    UnpinAllSlots();
    Queue.Clear();
    for (unsigned int i = 0; i < MaxNumTextures; ++i)
    {
        Textures[i].bValid = false;
        Textures[i].Value = 0;
    }
    UpdatePacker.CurX = 0;
    UpdatePacker.CurY = 0;
    UpdatePacker.Count = 0;
    GlyphsToUpdate.pPages = 0;
    RectsToUpdate.pData = 0;
    VectorGlyphShapeList.Clear();
    VectorGlyphCache.Clear();
    if (pFontHandleManager)
    {
        pFontHandleManager->DestroyAllFonts();
        pFontHandleManager = 0;
    }
    if (pRQCaches)
    {
        pRQCaches->pOwner = 0;
        pRQCaches = 0;
    }
}

} }
}   // namespace f4m_142434940

// @f4 0x142434b10
// Scaleform::Render::GlyphCache::FindGlyph   render_glyphcache.cpp:732
namespace f4m_142434b20 {
struct Object;

struct Member1098_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x1098];
	Member1098_Object k1098;
};

unsigned __int64 Render_GlyphQueue_FindGlyph(void*, unsigned __int64);
unsigned __int64 Render_GlyphQueue_CreateNotifier(void*, unsigned __int64, unsigned __int64);
void Render_TextMeshProvider_AddNotifier(unsigned __int64, unsigned __int64);

unsigned __int64 Render_GlyphCache_FindGlyph(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = Render_GlyphQueue_FindGlyph(&apThis->k1098, auiArg2);
	if (r0)
	{
	unsigned __int64 r1 = Render_GlyphQueue_CreateNotifier(&apThis->k1098, r0, auiArg1);
	Render_TextMeshProvider_AddNotifier(auiArg1, r1);
	}
	return r0;
}
}   // namespace f4m_142434b20

// @f4 0x142434c30
// Scaleform::Render::GlyphCache::GetCachedFontSize   render_glyphcache.cpp:1604
namespace f4m_142434c40 {
// src: PC_PDB_2019 0x142434c40
// Scaleform::Render::GlyphCache::GetCachedFontSize: snaps a screen font size to a cached raster size (quarter steps
// for optimized-readability glyphs, the size ramp otherwise) unless an exact fit is asked for, then clamps sizes a
// little over the largest slot down to the slot.

extern const unsigned int DAT_1438a2e34[];  // the font size ramp

namespace Scaleform
{
namespace Render
{
struct GlyphParam
{
    enum
    {
        OptRead = 1
    };

    bool IsOptRead() const { return (Flags & OptRead) != 0; }

    void* pFont;
    unsigned short GlyphIndex;
    unsigned short FontSize;
    unsigned short Flags;
    unsigned short BlurX;
    unsigned short BlurY;
    unsigned short BlurStrength;
};

struct GlyphCacheParams
{
    char pad00[0x1c];
    float MaxRasterScale;
    char pad20[0x18];
};

class GlyphCache
{
public:
    float GetCachedFontSize(const GlyphParam& gp, float screenSize, bool exactFit) const;

    char pad000[0x20];
    GlyphCacheParams Param;
    char pad058[0x84 - 0x58];
    unsigned int MaxSlotHeight;
    unsigned int SlotPadding;
    char pad08c[0x12b0 - 0x8c];
    unsigned char SizeIndex[256];
};

float GlyphCache::GetCachedFontSize(const GlyphParam& gp, float screenSize, bool exactFit) const
{
    if (!exactFit)
    {
        if (!gp.IsOptRead())
        {
            unsigned int size = unsigned(floorf(screenSize));
            size += (size + 3) / 4;
            screenSize = float((size > 255) ? 255 : DAT_1438a2e34[SizeIndex[size]]);
        }
        else
        {
            screenSize = floorf(screenSize * 4.0f + 0.5f) * 0.25f;
        }
    }
    float maxSize = float(MaxSlotHeight - 2 * SlotPadding);
    if (maxSize * Param.MaxRasterScale >= screenSize)
    {
        if (maxSize >= screenSize)
            return screenSize;
        screenSize = maxSize;
    }
    return screenSize;
}
}
}
}   // namespace f4m_142434c40

// @f4 0x142434cf0
// Scaleform::Render::GlyphCache::GetCachedShadowSize   render_glyphcache.cpp:1631
namespace f4m_142434d00 {
extern unsigned int DAT_1438a2e34[256];

namespace Scaleform {
namespace Render {

class GlyphRaster {
    char reserved[0x38];
public:
    unsigned int HintedSize; // +0x38
};

class GlyphCache {
    char reserved0[0x84];
public:
    unsigned int MaxSlotHeight; // +0x84
    unsigned int SlotPadding;   // +0x88
private:
    char reserved1[0x12b0 - 0x8c];
public:
    unsigned char FontSizeMap[256]; // +0x12b0

    float GetCachedShadowSize(float screenSize, const GlyphRaster* ras) const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x142434d00
float Scaleform::Render::GlyphCache::GetCachedShadowSize(float screenSize, const Scaleform::Render::GlyphRaster* ras) const
{
    if (ras)
        return float(ras->HintedSize);

    unsigned int index = (unsigned int)floorf(screenSize);
    unsigned int shadowSize = 255u;
    if (index <= 255u)
        shadowSize = DAT_1438a2e34[FontSizeMap[index]];

    unsigned int maxSize = MaxSlotHeight - 2u * SlotPadding;
    float fshadow = float(shadowSize);
    float fmax = float(maxSize);
    return (fmax >= fshadow) ? fshadow : fmax;
}
}   // namespace f4m_142434d00

// @f4 0x142434da0
// Scaleform::Render::GlyphCache::GetFill   render_glyphcache.cpp:475
namespace f4m_142434db0 {
struct Element_142434db0
{
    void* unk00;                  
    uint8_t unk08[0x78];          
};

struct Object_142434db0
{
    uint8_t unk00[0x108];         
    Element_142434db0 items[35];  
    uint8_t unk1288[0x18];        
    void* unk12a0;                
    void* unk12a8;                
};

void* Render_GlyphCache_GetFill(Object_142434db0* object, int selector, uint32_t index)
{
    switch (selector)
    {
    case 0: return object->unk12a0;
    case 1: return object->unk12a0;
    case 2: return object->items[index].unk00;
    case 3: return object->items[index].unk00;
    case 4: return object->items[index].unk00;
    case 5: return 0;
    case 6: return 0;
    case 7: return 0;
    case 8: return object->unk12a0;
    case 9: return object->unk12a0;
    case 10: return object->unk12a0;
    case 11: return object->unk12a8;
    case 12: return object->unk12a0;
    case 13: return object->unk12a0;
    default: return 0;
    }
}
}   // namespace f4m_142434db0

// @f4 0x142434f60
// Scaleform::Render::GlyphCache::GetImage   render_glyphcache.cpp:510
namespace f4m_142434f70 {
struct InputContainer
{
    uint8_t unk00[0xf8];
    uint64_t data_ptr;
};

extern "C" void* Render_GlyphCache_GetImage(InputContainer* self, uint32_t index)
{
    uint64_t base = static_cast<uint64_t>(index) << 7;
    InputContainer* target = reinterpret_cast<InputContainer*>(reinterpret_cast<uint8_t*>(self) + base);
    void* ptr = reinterpret_cast<void*>(target->data_ptr);

    if (ptr != nullptr)
    {
        return ptr;
    }

    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(target) + 0x100);
}
}   // namespace f4m_142434f70

// @f4 0x142434fc0
// Scaleform::Render::Font::GetLowerCaseTop   render_font.h:349
namespace f4m_142434fd0 {
// Render_Font_GetLowerCaseTop: 45 bytes.
// Lazy cached count getter: a signed short cached at offset 0x20
// starts out zero, in which case Render_Font_calcLowerUpperTop is called to fill it
// in. A zero or negative cache reads as zero; a positive cached
// value is returned as-is. Only the cached field is modelled; the
// shared headers do not define the enclosing class yet.

struct CachedShortObject
{
    char reserved[0x20];
    short cachedValue;
};

void Render_Font_calcLowerUpperTop(CachedShortObject* object);

int Render_Font_GetLowerCaseTop(CachedShortObject* object)
{
    if (object->cachedValue == 0)
        Render_Font_calcLowerUpperTop(object);
    if (object->cachedValue <= 0)
        return 0;
    return object->cachedValue;
}
}   // namespace f4m_142434fd0

// @f4 0x1424351b0
// Scaleform::Render::GlyphCache::GetTextureId   render_glyphcache.h:342
namespace f4m_1424351c0 {
// An object with a 16-bit word at +0x40 whose top bit is a flag.
struct FlaggedWord_1424351c0
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	unsigned short m_word;  // 40
};

// An object holding a pointer to such an object at +0x18.
struct FlaggedWordRef_1424351c0
{
	void* unk00;
	void* unk08;
	void* unk10;
	FlaggedWord_1424351c0* m_target;  // 18
};

// Returns the target's word without its top bit; the first argument is not read.
unsigned int Render_GlyphCache_GetTextureId(void* a_unused, const FlaggedWordRef_1424351c0& a_ref)
{
	return a_ref.m_target->m_word & ~0x8000;
}
}   // namespace f4m_1424351c0

// @f4 0x1424351e0
// Scaleform::Render::Font::GetUpperCaseTop   render_font.h:355
namespace f4m_1424351f0 {
struct Counter_1424351f0
{
    char pad00[0x22];
    short count;                // 0x22

    int Render_Font_GetUpperCaseTop();
};

void Render_Font_calcLowerUpperTop(Counter_1424351f0* self);

int Counter_1424351f0::Render_Font_GetUpperCaseTop()
{
    if (count == 0)
        Render_Font_calcLowerUpperTop(this);
    short value = count;
    if (value <= 0)
        return 0;
    return value;
}
}   // namespace f4m_1424351f0

// @f4 0x142435380
// Scaleform::Render::MeshKeySetHandle::IsEmpty   render_meshkey.h:233
namespace f4m_142435390 {
// Scaleform intrusive list root: empty when it points at itself.
struct ListRoot_142435390
{
    bool IsEmpty() const { return pNext == (const void*)this; }

    void* pPrev;    // 0x00
    void* pNext;    // 0x08
};

struct Data_142435390
{
    char pad00[0x28];
    ListRoot_142435390 items;       // 0x28
};

class Owner_142435390
{
public:
    bool Render_MeshKeySetHandle_IsEmpty() const;

    void* vtable;                   // 0x00
    Data_142435390* volatile data;  // 0x08: replaced by other threads
};

// True when there is no data or its item list is empty.
bool Owner_142435390::Render_MeshKeySetHandle_IsEmpty() const
{
    return !data || data->items.IsEmpty();
}
}   // namespace f4m_142435390

// @f4 0x1424353a0
// Scaleform::Render::MeshProvider_KeySupport::IsEmpty   render_meshkey.h:150
namespace f4m_1424353b0 {
struct FUN_1424353b0_Link
{
    FUN_1424353b0_Link* prev; // 0x00
    FUN_1424353b0_Link* next; // 0x08
    bool IsEmpty() const { return next == this; }
};

struct FUN_1424353b0_Data
{
    uint8_t            unk00[0x28];
    FUN_1424353b0_Link list; // 0x28
};

// Reasoned: whether there is no data (0x20) or its list is empty.
struct FUN_1424353b0_Object
{
    bool Render_MeshProvider_KeySupport_IsEmpty() const;

    uint8_t             unk00[0x20];
    FUN_1424353b0_Data* volatile data; // 0x20
};

bool FUN_1424353b0_Object::Render_MeshProvider_KeySupport_IsEmpty() const
{
    return !data || data->list.IsEmpty();
}
}   // namespace f4m_1424353b0

// @f4 0x142435470
// Scaleform::Render::GlyphCache::LogError   render_glyphcache.cpp:2117
namespace f4m_142435480 {
// A log message header: its level and flags.
struct Header_142435480
{
    uint32_t flags;
};

struct Log_142435480
{
    virtual void unk00();
    virtual void Write(const Header_142435480* header, const char* format, va_list args); // slot 1
};

struct Object_142435480
{
    void Render_GlyphCache_LogError(const char* format, ...);

    uint8_t     unk0000[0x1280];
    Log_142435480* log; // 0x1280
};

void Object_142435480::Render_GlyphCache_LogError(const char* format, ...)
{
    if (log)
    {
        va_list args;
        va_start(args, format);
        Header_142435480 header;
        header.flags = 0x33000;
        log->Write(&header, format, args);
    }
}
}   // namespace f4m_142435480

// @f4 0x1424354b0
// Scaleform::Render::GlyphCache::LogWarning   render_glyphcache.cpp:2107
namespace f4m_1424354c0 {
// A log message header: its level and flags.
struct Header_1424354c0
{
    uint32_t flags;
};

struct Log_1424354c0
{
    virtual void unk00();
    virtual void Write(const Header_1424354c0* header, const char* format, va_list args); // slot 1
};

struct Object_1424354c0
{
    void Render_GlyphCache_LogWarning(const char* format, ...);

    uint8_t     unk0000[0x1280];
    Log_1424354c0* log; // 0x1280
};

void Object_1424354c0::Render_GlyphCache_LogWarning(const char* format, ...)
{
    if (log)
    {
        va_list args;
        va_start(args, format);
        Header_1424354c0 header;
        header.flags = 0x23000;
        log->Write(&header, format, args);
    }
}
}   // namespace f4m_1424354c0

// @f4 0x1424354f0
// Scaleform::Render::GlyphTextureMapper::Map   render_glyphcache.cpp:126
namespace f4m_142435500 {
struct Cls_142435500 {
    uint8_t unk00[0x4];
    uint32_t state;
    uint8_t unk08[0x18];
    void* ptr20;
    uint8_t unk28[0x8];
    void* result30;
    uint8_t unk38[0x28];
    void* obj60;
    void* obj68;
    uint8_t unk70[0x8];
    uint8_t flag78;
};

extern "C" void* Render_GlyphTextureMapper_Map(Cls_142435500* self)
{
    uint32_t state = self->state;
    if (state != 0) {
        if (state == 2) {
            if (self->flag78 == 0) {
                void* obj = self->obj60;
                void** vtable = *reinterpret_cast<void***>(obj);
                typedef bool (*Fn)(void*, void*, uint32_t, uint32_t);
                bool ok = reinterpret_cast<Fn>(vtable[0x88 / 8])(obj, &self->ptr20, 0, 0);
                if (!ok) {
                    return nullptr;
                }
                self->flag78 = 1;
            }
            return self->result30;
        }
        return nullptr;
    }
    if (self->flag78 == 0) {
        void* obj = self->obj68;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef bool (*Fn)(void*, void*, uint32_t, uint32_t);
        bool ok = reinterpret_cast<Fn>(vtable[0x88 / 8])(obj, &self->ptr20, 0, 1);
        if (!ok) {
            return nullptr;
        }
        self->flag78 = 1;
    }
    return self->result30;
}
}   // namespace f4m_142435500

// @f4 0x142435560
// Scaleform::Render::GlyphCache::OnBeginFrame   render_glyphcache.cpp:436
namespace f4m_142435570 {
namespace Scaleform
{
// Scaleform's smart pointer: tests through the "safe bool" member-pointer conversion.
template <class C>
class Ptr
{
public:
    typedef C* (Ptr<C>::*bool_type)() const;

    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator bool_type() const { return pObject ? &Ptr<C>::GetPtr : 0; }

protected:
    C* pObject;
};

namespace Render
{
class HAL
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual bool IsInitialized() const;   // reasoned name: the cache is set up only once the renderer is ready
};

class FontCacheHandleManager
{
public:
    void ProcessKillList();
};

// src: PC_PDB_2019 (pRenderer at +0x60, pFontHandleManager at +0x1270)
class GlyphCache
{
public:
    void OnBeginFrame();

private:
    void initialize();

    // reasoned name: sets the cache up once the renderer is ready; true when it is set up
    bool EnsureInitialized()
    {
        if (!GetFontHandleManager())
        {
            HAL* pRenderer = GetRenderer();
            if (!pRenderer || !pRenderer->IsInitialized())
                return false;
            initialize();
        }
        return GetFontHandleManager() ? true : false;
    }
    HAL* GetRenderer() const { return *(HAL* const*)((const char*)this + 0x60); }
    const Ptr<FontCacheHandleManager>& GetFontHandleManager() const
    {
        return *(const Ptr<FontCacheHandleManager>*)((const char*)this + 0x1270);
    }
};

// src: PC_PDB_2019 0x142435570
void GlyphCache::OnBeginFrame()
{
    if (EnsureInitialized())
        GetFontHandleManager()->ProcessKillList();
}
}
}
}   // namespace f4m_142435570

// @f4 0x142436670
// Scaleform::Render::ShapeDataPackedDecoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadEdge   render_shapedatapacked.h:114
namespace f4m_142436680 {
// src: PC_PDB_2019 0x142436680 (Scaleform::Render::ShapeDataPackedDecoder<ArrayLH_POD<UByte> >::ReadEdge,
// Scaleform/Render/Render_GlyphCache.cpp): decodes the next packed edge, advances the pen and returns the
// edge's end (and control) point scaled back to float coordinates.

namespace Scaleform
{
    // src: PC_PDB_2019 (Scaleform::ArrayDefaultPolicy)
    struct ArrayDefaultPolicy
    {
    };

    // src: PC_PDB_2019 (Scaleform::ArrayLH_POD)
    template <class T, int SID, class SizePolicy>
    class ArrayLH_POD
    {
    };

    namespace Render
    {
        // src: Scaleform SDK (Render_Path.h)
        enum PathEdgeType
        {
            Edge_EndPath = 0,
            Edge_LineTo = 1,
            Edge_QuadTo = 2
        };

        // src: Scaleform SDK (Render_PathDataPacker.h)
        enum
        {
            Edge_HLine = 0,
            Edge_VLine = 1,
            Edge_Line = 2,
            Edge_Quad = 3,
            Edge_MaxCoord = 5
        };

        // src: PC_PDB_2019 (Scaleform::Render::ShapePosInfo)
        struct ShapePosInfo
        {
            unsigned int Pos;            // 00
            int StartX;                  // 04
            int StartY;                  // 08
            int LastX;                   // 0c
            int LastY;                   // 10
            unsigned int FillBase;       // 14
            unsigned int StrokeBase;     // 18
            unsigned int NumFillBits;    // 1c
            unsigned int NumStrokeBits;  // 20
            unsigned int Fill0;          // 24
            unsigned int Fill1;          // 28
            unsigned int Stroke;         // 2c
            float Sfactor;               // 30
            bool Initialized;            // 34
        };

        // src: PC_PDB_2019 (Scaleform::Render::PathDataDecoder)
        template <class ContainerType>
        class PathDataDecoder
        {
        public:
            unsigned ReadEdge(unsigned pos, int* data) const;

            const ContainerType* pData;   // 00
        };

        // src: PC_PDB_2019 (Scaleform::Render::ShapeDataPackedDecoder)
        template <class ContainerType>
        class ShapeDataPackedDecoder
        {
        public:
            PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const;

            PathDataDecoder<ContainerType> Decoder;   // 00
            float OneOverMultiplier;                  // 08
        };

        template <>
        PathEdgeType ShapeDataPackedDecoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::ReadEdge(ShapePosInfo* pos, float* coord) const
        {
            int tmp[Edge_MaxCoord];
            pos->Pos += Decoder.ReadEdge(pos->Pos, tmp);
            switch (tmp[0])
            {
            case Edge_HLine:
                pos->LastX += tmp[1];
                coord[0] = pos->LastX * OneOverMultiplier;
                coord[1] = pos->LastY * OneOverMultiplier;
                return Edge_LineTo;

            case Edge_VLine:
                pos->LastY += tmp[1];
                coord[0] = pos->LastX * OneOverMultiplier;
                coord[1] = pos->LastY * OneOverMultiplier;
                return Edge_LineTo;

            case Edge_Line:
                pos->LastX += tmp[1];
                pos->LastY += tmp[2];
                coord[0] = pos->LastX * OneOverMultiplier;
                coord[1] = pos->LastY * OneOverMultiplier;
                return Edge_LineTo;

            case Edge_Quad:
                tmp[1] += pos->LastX;
                tmp[2] += pos->LastY;
                tmp[3] += pos->LastX;
                tmp[4] += pos->LastY;
                coord[0] = tmp[1] * OneOverMultiplier;
                coord[1] = tmp[2] * OneOverMultiplier;
                coord[2] = tmp[3] * OneOverMultiplier;
                coord[3] = tmp[4] * OneOverMultiplier;
                pos->LastX = tmp[3];
                pos->LastY = tmp[4];
                return Edge_QuadTo;
            }
            return Edge_EndPath;
        }
    }
}
}   // namespace f4m_142436680

// @f4 0x142436be0
// Scaleform::Render::GlyphCache::RegisterFont   render_glyphcache.cpp:722
namespace f4m_142436bf0 {
namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }
        C* pObject;
    };

    namespace Render
    {
        class Font;
        class FontCacheHandle;

        class FontCacheHandleManager
        {
        public:
            FontCacheHandle* RegisterFont(Font* font);
        };

        class HAL
        {
        public:
            virtual void v0();
            virtual void v1();
            virtual void v2();
            virtual void v3();
            virtual bool IsInitialized() const;
        };

        class GlyphCache
        {
        public:
            FontCacheHandle* RegisterFont(Font* font);
            bool ensureInitialized()
            {
                if (!pFontHandleManager)
                {
                    if (!pRenderer || !pRenderer->IsInitialized())
                        return false;
                    initialize();
                }
                return pFontHandleManager != 0;
            }
        private:
            void initialize();
        public:
            char pad00[0x60];
            HAL* pRenderer;                                 // 0x60
            char pad68[0x1270 - 0x68];
            Ptr<FontCacheHandleManager> pFontHandleManager; // 0x1270
        };
    }
}

// src: PC_PDB_2019 0x142436bf0
Scaleform::Render::FontCacheHandle* Scaleform::Render::GlyphCache::RegisterFont(Font* font)
{
    if (ensureInitialized())
        return pFontHandleManager->RegisterFont(font);
    return 0;
}
}   // namespace f4m_142436bf0

// @f4 0x142436d40
// Scaleform::ArrayUnsafeBase<Scaleform::Render::Texture::UpdateDesc,Scaleform::AllocatorLH_POD<Scaleform::Render::Texture::UpdateDesc,2> >::Reserve   sf_arrayunsafe.h:98
namespace f4m_142436d50 {
// The two head fields of a record block: its storage and its live count.
struct BlockSpan {
    void *data;
    size_t count;
};

// A growable block of fixed-size records.
struct RecordBlock {
    BlockSpan span;
    size_t capacity;

    // src: reasoned name (replaces the storage when the requested count grows)
    void SetCapacity(size_t minCount, size_t extraCount);
};

// The block heap behind the shared global allocator.
class IBlockHeap {
public:
    virtual void vt00() = 0;
    virtual void vt01() = 0;
    virtual void vt02() = 0;
    virtual void vt03() = 0;
    virtual void vt04() = 0;
    virtual void vt05() = 0;
    virtual void vt06() = 0;
    virtual void vt07() = 0;
    virtual void vt08() = 0;
    virtual void vt09() = 0;
    virtual void vt10() = 0;
    virtual void vt11() = 0;
    virtual void Release(void *block) = 0;
    virtual void vt13() = 0;
    virtual void *Allocate(RecordBlock *owner, size_t bytes, int *type) = 0;
};

extern IBlockHeap *Scaleform_Memory_pGlobalHeap;

// Scaleform_ArrayUnsafeBase_Reserve: replaces the block when minCount exceeds the capacity, then
// clears the live count.
void RecordBlock::SetCapacity(size_t minCount, size_t extraCount)
{
    if (minCount > this->capacity) {
        Scaleform_Memory_pGlobalHeap->Release(this->span.data);
        size_t total = minCount + extraCount;
        this->capacity = total;
        if (total != 0) {
            int type = 2;
            void *block = Scaleform_Memory_pGlobalHeap->Allocate(this, total * 0x38, &type);
            this->span.count = 0;
            this->span.data = block;
        } else {
            memset(&this->span, 0, sizeof(this->span));
        }
        return;
    }
    this->span.count = 0;
}
}   // namespace f4m_142436d50

// @f4 0x1424370e0
// Scaleform::Render::GlyphCache::SnapFontSizeToRamp   render_glyphcache.cpp:1581
namespace f4m_1424370f0 {
extern const unsigned DAT_1438a2e34[];

namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x1424370f0
class GlyphCache {
public:
    float SnapFontSizeToRamp(float screenSize) const;

    char pad[4784];
    unsigned char FontSizeMap[256];
};

float GlyphCache::SnapFontSizeToRamp(float screenSize) const
{
    unsigned size = (unsigned)floorf(screenSize);
    size += (size + 3) >> 2;
    return (float)((size <= 255) ? DAT_1438a2e34[FontSizeMap[size]] : 255u);
}

}
}
}   // namespace f4m_1424370f0

// @f4 0x142437130
// Scaleform::Render::GlyphCache::SnapShadowSizeToRamp   render_glyphcache.cpp:1590
namespace f4m_142437140 {
extern uint32_t DAT_1438a2e34[];

struct Curve_142437140
{
    char pad00[0x12b0];
    uint8_t indices[256];       // 0x12b0

    float Render_GlyphCache_SnapShadowSizeToRamp(float position);
};

float Curve_142437140::Render_GlyphCache_SnapShadowSizeToRamp(float position)
{
    uint32_t index = (uint32_t)floorf(position);
    uint32_t value = 0xff;
    if (index <= 0xff)
        value = DAT_1438a2e34[indices[index]];
    return (float)value;
}
}   // namespace f4m_142437140

// @f4 0x142437210
// Scaleform::Render::GlyphCache::TextureLost   render_glyphcache.cpp:705
namespace f4m_142437220 {
// src: PC_PDB_2019 0x142437220
namespace Scaleform {
typedef unsigned __int64 UPInt;
namespace Render {

class GlyphQueue
{
public:
    void CleanUpTexture(unsigned int textureId);
    char data[0x148];
};


template <class T, int PageSh> class ArrayPagedLH_POD
{
public:
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) { return Pages[i >> PageSh][i & ((1 << PageSh) - 1)]; }
    void CutAt(UPInt newSize)
    {
        if (newSize < Size)
            Size = newSize;
    }
    char pad00[0x8];
    UPInt Size;          // +0x08
    UPInt NumPages;      // +0x10
    UPInt MaxPages;      // +0x18
    T** Pages;           // +0x20
};

class GlyphCache
{
public:
    struct UpdateRect
    {
        unsigned int Data[6];
        unsigned int TextureId; // +0x18
    };
    struct TextureSlot
    {
        bool Dirty;               // +0x00 (+0x98)
        char pad01[0x7b];
        unsigned int NumGlyphs;   // +0x7c (+0x114)
    };

    void TextureLost(unsigned int textureId, unsigned int reason);

    char pad0000[0x98];
    TextureSlot Textures[32];                          // +0x98
    GlyphQueue Queue;                                  // +0x1098
    char pad11e0[0x1200 - 0x11e0];
    ArrayPagedLH_POD<UpdateRect, 6> GlyphsToUpdate;    // +0x1200
};

void GlyphCache::TextureLost(unsigned int textureId, unsigned int reason)
{
    Queue.CleanUpTexture(textureId);
    UPInt j = 0;
    for (UPInt i = 0; i < GlyphsToUpdate.GetSize(); ++i)
    {
        if (GlyphsToUpdate[i].TextureId != textureId)
            GlyphsToUpdate[j++] = GlyphsToUpdate[i];
    }
    GlyphsToUpdate.CutAt(j);
    Textures[textureId].Dirty = false;
    Textures[textureId].NumGlyphs = 0;
}

} }
}   // namespace f4m_142437220

// @f4 0x142437340
// Scaleform::Render::GlyphCache::UnlockBuffers   render_glyphcache.cpp:682
namespace f4m_142437350 {
namespace Scaleform {
namespace Render {
class TextureManager;
class Texture {
    struct VTable {
        void (*beforeUpdate[17])();
        bool (*Update)(Texture*);
    };
    const VTable* Methods;

public:
    bool Update() { return Methods->Update(this); }
};

class Image {
    struct VTable {
        void (*beforeUnmap[18])();
        bool (*Unmap)(Image*);
        void (*beforeGetTexture[2])();
        Texture* (*GetTexture)(Image*, TextureManager*);
    };
    const VTable* Methods;

public:
    bool Unmap() { return Methods->Unmap(this); }
    Texture* GetTexture(TextureManager* manager) { return Methods->GetTexture(this, manager); }
};

struct GlyphTextureMapper {
    enum UpdateMethod { MapTexture, PartialUpdate, WholeImage };

    bool Valid;
    UpdateMethod Method;
    TextureManager* pTextureManager;
    unsigned char mappingState[0x50];
    Image* pRawImage;
    Image* pTextureImage;
    void* pFill;
    bool Mapped;

    void Unmap()
    {
        switch (Method) {
        case MapTexture:
            if (!Mapped)
                return;
            pTextureImage->Unmap();
            break;
        case WholeImage:
            if (!Mapped)
                return;
            pRawImage->Unmap();
            pRawImage->GetTexture(pTextureManager)->Update();
            break;
        default:
            return;
        }
        Mapped = false;
    }
};

class GlyphCacheOwner {
    unsigned char referenceState[8];
public:
    virtual ~GlyphCacheOwner();
};
class GlyphBufferCache {
public:
    virtual void UnlockBuffers() = 0;
};

class GlyphCache : public GlyphCacheOwner, public GlyphBufferCache {
    unsigned char cacheParams[0x68];
    unsigned TextureCount;
    unsigned char textureState[0x14];
    GlyphTextureMapper Textures[32];
    unsigned char updateState[0x148];
    GlyphTextureMapper::UpdateMethod Method;
    unsigned char packingState[0x94];
    struct CacheLock {
        unsigned char queueState[0x10];
        unsigned Flags;
        enum { GlyphCacheLocked = 2 };
    }* pCacheLock;

    void partialUpdateTextures();

public:
    virtual void UnlockBuffers();
};

// src: PC_PDB_2019 0x142437350
void GlyphCache::UnlockBuffers()
{
    if (Method == GlyphTextureMapper::PartialUpdate)
        partialUpdateTextures();
    for (unsigned index = 0; index < TextureCount; ++index)
        Textures[index].Unmap();
    pCacheLock->Flags &= ~CacheLock::GlyphCacheLocked;
}
}
}
}   // namespace f4m_142437350

// @f4 0x1424374b0
// Scaleform::Render::GlyphCache::UnpinAllSlots   render_glyphcache.cpp:762
namespace f4m_1424374c0 {
extern "C" void __fastcall Render_GlyphQueue_UnpinAllSlots(void* p);

struct Slot_1424374c0 {
    uint64_t pad0;
    Slot_1424374c0* pPrev;
    Slot_1424374c0* pNext;
    uint64_t pad18;
    uint32_t flags;
};

struct List_1424374c0 {
    Slot_1424374c0* pPrev;
    Slot_1424374c0* pNext;
    Slot_1424374c0* GetNull() {
        return this ? reinterpret_cast<Slot_1424374c0*>(reinterpret_cast<uint8_t*>(this) - 8) : 0;
    }
    void Clear() {
        Slot_1424374c0* n = GetNull();
        pPrev = n;
        pNext = n;
    }
};

struct GlyphCache_1424374c0 {
    uint8_t pad0[0x1098];
    uint8_t f1098[0x1a8];
    List_1424374c0 list1;
    List_1424374c0 list2;
    void UnpinAllSlots();
};

// Unpins all cached glyph slots and clears both pinned slot lists.
// src: PC_PDB_2019 0x1424374c0
void GlyphCache_1424374c0::UnpinAllSlots() {
    for (Slot_1424374c0* s = list1.pNext; s != list1.GetNull(); s = s->pNext) {
        s->flags &= ~6u;
    }
    for (Slot_1424374c0* s = list2.pNext; s != list2.GetNull(); s = s->pNext) {
        s->flags &= ~6u;
    }
    list1.Clear();
    list2.Clear();
    Render_GlyphQueue_UnpinAllSlots(f1098);
}
}   // namespace f4m_1424374c0

// @f4 0x142437540
// Scaleform::Render::GlyphTextureMapper::Update   render_glyphcache.cpp:197
namespace f4m_142437550 {
struct TargetObject_142437550
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual bool unk90(void* data, uint32_t index, uint32_t flags);
};

struct ServiceObject_142437550
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual TargetObject_142437550* unka8(void* key);
};

struct Owner_142437550
{
    uint8_t unk00[4];                       
    uint32_t type;                          
    void* key;                              
    uint8_t unk10[0x58];                    
    ServiceObject_142437550* service;       
};

bool Render_GlyphTextureMapper_Update(Owner_142437550* owner, void* data, uint32_t index)
{
    if (owner->type == 1)
    {
        TargetObject_142437550* target = owner->service->unka8(owner->key);
        if (!target)
            return false;
        return target->unk90(data, index, 0);
    }
    return false;
}
}   // namespace f4m_142437550

// @f4 0x1424375b0
// Scaleform::Render::GlyphCache::UpdatePinList   render_glyphcache.cpp:813
namespace f4m_1424375c0 {
namespace Scaleform
{
	template <class T>
	struct ListNode
	{
		T* pPrev;  // 00
		T* pNext;  // 08

		void RemoveNode()
		{
			pPrev->pNext = pNext;
			pNext->pPrev = pPrev;
		}
	};

	template <class T>
	class List
	{
	public:
		T* GetFirst() const { return root.pNext; }
		bool IsNull(const T* a_node) const { return a_node == static_cast<const T*>(&root); }

		static void Remove(T* a_node)
		{
			a_node->RemoveNode();
			a_node->pPrev = reinterpret_cast<T*>(-1);
			a_node->pNext = reinterpret_cast<T*>(-1);
		}

		ListNode<T> root;
	};

	class CachedEntryBase
	{
	public:
		virtual ~CachedEntryBase();
	};

	class CachedEntry : public CachedEntryBase, public ListNode<CachedEntry>
	{
	public:
		int32_t Render_TextMeshProvider_GetMeshUseStatus();  // use state
		void Render_TextMeshProvider_UnpinSlots();      // release resources

		uint64_t unk18;  // 18
		uint32_t flags;  // 20
	};

	// src: reasoned - drops every cached entry whose state is below 4; true when any was removed.
	class EntryCache
	{
	public:
		bool Render_GlyphCache_UpdatePinList();

		uint8_t           unk0000[0x1250];
		List<CachedEntry> entries;  // 1250
	};

	bool EntryCache::Render_GlyphCache_UpdatePinList()
	{
		bool removed = false;
		CachedEntry* entry = entries.GetFirst();
		while (!entries.IsNull(entry)) {
			CachedEntry* next = entry->pNext;
			if (entry->Render_TextMeshProvider_GetMeshUseStatus() < 4) {
				entry->flags &= ~4u;
				entry->Render_TextMeshProvider_UnpinSlots();
				List<CachedEntry>::Remove(entry);
				removed = true;
			}
			entry = next;
		}
		return removed;
	}
}
}   // namespace f4m_1424375c0

// @f4 0x142437e60
// Scaleform::Render::GlyphCache::allocateGlyph   render_glyphcache.cpp:743
namespace f4m_142437e70 {
struct Object;

struct Member1098_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x1098];
	Member1098_Object k1098;
};

unsigned __int64 Render_GlyphQueue_AllocateGlyph(void*, unsigned __int64, unsigned int, unsigned int);
unsigned __int64 Render_GlyphQueue_CreateNotifier(void*, unsigned __int64, unsigned __int64);
void Render_TextMeshProvider_AddNotifier(unsigned __int64, unsigned __int64);

unsigned __int64 Render_GlyphCache_allocateGlyph(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	unsigned __int64 r0 = Render_GlyphQueue_AllocateGlyph(&apThis->k1098, auiArg2, (unsigned int)auiArg3, (unsigned int)auiArg4);
	if (r0)
	{
	unsigned __int64 r1 = Render_GlyphQueue_CreateNotifier(&apThis->k1098, r0, auiArg1);
	Render_TextMeshProvider_AddNotifier(auiArg1, r1);
	}
	return r0;
}
}   // namespace f4m_142437e70

// @f4 0x142437fa0
// Scaleform::Render::GlyphCache::checkInitialization   render_glyphcache.cpp:2146
namespace f4m_142437fb0 {
class ReadyCheck {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual bool IsReady();
};

struct LazyResource;
void Render_GlyphCache_initialize(LazyResource* resource);

struct LazyResource {
    bool Render_GlyphCache_checkInitialization();

    uint8_t unk00[0x60];
    ReadyCheck* check;
    uint8_t unk68[0x1270 - 0x68];
    void* resource;
};

// Creates the resource once its source is ready; true when it exists.
bool LazyResource::Render_GlyphCache_checkInitialization() {
    if (!resource) {
        if (!check || !check->IsReady()) {
            return false;
        }
        Render_GlyphCache_initialize(this);
    }
    return resource != 0;
}
}   // namespace f4m_142437fb0

// @f4 0x142438de0
// Scaleform::Render::GlyphCache::copyImageData   render_glyphcache.cpp:565
namespace f4m_142438df0 {
void memcpy_f(uint64_t, uint64_t, uint64_t);

void Render_GlyphCache_copyImageData(uint64_t argument1,int64_t argument2,int64_t argument3,uint32_t argument4,uint32_t argument5,
                  int argument6,uint32_t argument7,uint32_t argument8)

{
  uint32_t value1;
  
  value1 = 0;
  if (argument8 != 0) {
    do {
      memcpy_f((uint64_t)((uint64_t)(value1 + argument6) * *(int64_t *)(argument2 + 8) +
                          (uint64_t)argument5 + *(int64_t *)(argument2 + 0x18)),(uint64_t)(argument3),(uint64_t)(argument7));
      value1 = value1 + 1;
      argument3 = argument3 + (uint64_t)argument4;
    } while (value1 < argument8);
  }
  return;
}
}   // namespace f4m_142438df0

// @f4 0x142439840
// Scaleform::Render::GlyphCache::getPrerasterizedGlyph   render_glyphcache.cpp:1641
namespace f4m_142439850 {
namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef short SInt16;
typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template<class T, int SID>
struct AllocatorLH_POD
{
};

template<class T, class Allocator, class SizePolicy>
class ArrayData
{
public:
    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Render {

class FontCacheHandle;
struct GlyphSlot;
struct TextNotifier;

struct GlyphParam
{
    FontCacheHandle* pFont;
    UInt16 GlyphIndex;
    UInt16 FontSize;
    UInt16 Flags;
    UInt16 BlurX;
    UInt16 BlurY;
    UInt16 BlurStrength;
};

struct GlyphRect
{
    SInt16 x, y, w, h;
};

template<class T>
struct Point
{
    T x, y;
};

struct GlyphNode
{
    GlyphParam Param;
    GlyphSlot* pSlot;
    GlyphNode* pNext;
    GlyphNode* pNex2;
    GlyphRect mRect;
    Point<SInt16> Origin;
    float Scale;
};

class ShapeDataInterface
{
public:
    virtual ~ShapeDataInterface();
    virtual bool IsEmpty() const;
};

struct GlyphRaster
{
    void* pVTable;
    int RefCount;
    ArrayData<UByte, AllocatorLH_POD<UByte, 2>, ArrayDefaultPolicy> Raster;
    unsigned Width;
    unsigned Height;
    int OriginX;
    int OriginY;
};

struct GlyphRunData
{
    char Pad0[0xe8];
    const ShapeDataInterface* pShape;
    const GlyphRaster* pRaster;
    char Pad1[0x08];
};

class TextMeshProvider
{
public:
    void AddNotifier(TextNotifier* notifier);
};

class GlyphQueue
{
public:
    GlyphNode* AllocateGlyph(const GlyphParam& gp, unsigned w, unsigned h);
    TextNotifier* CreateNotifier(GlyphNode* node, TextMeshProvider* tm);

    char Pad[0x148];
};

class GlyphCache
{
public:
    enum RasResult
    {
        Res_Success,
        Res_NoTextures,
        Res_ShapeIsEmpty,
        Res_ShapeIsTooBig,
        Res_ShapeTooComplex,
        Res_CacheFull
    };

    void Render_GlyphCache_LogWarning(const char* fmt, ...);

private:
    bool updateTextureGlyph(const GlyphNode* node);
    GlyphNode* getPrerasterizedGlyph(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp);

public:

    char Pad0[0x84];
    unsigned MaxSlotHeight;
    unsigned SlotPadding;
    char Pad1[0x1098 - 0x8c];
    GlyphQueue Queue;
    char Pad2[0x13b0 - 0x11e0];
    RasResult Result;
    char Pad3[0x1aa8 - 0x13b4];
    ArrayData<UByte, AllocatorLH_POD<UByte, 2>, ArrayDefaultPolicy> RasterData;
    char Pad4[0x1af0 - 0x1ac0];
    unsigned RasterPitch;
    char Pad5[0x1c90 - 0x1af4];
    unsigned RasterizationCount;
    bool RasterCacheWarning;
    bool RasterTooBigWarning;
};

// src: PC_PDB_2019 0x142439850
GlyphNode* GlyphCache::getPrerasterizedGlyph(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp)
{
    const GlyphRaster* ras = data.pRaster;
    if (ras->Height + SlotPadding * 2 >= MaxSlotHeight && !data.pShape->IsEmpty())
    {
        Result = Res_ShapeIsTooBig;
        return 0;
    }

    unsigned pad = SlotPadding;
    int x0 = -int(ras->OriginX + pad);
    int y0 = -int(ras->OriginY + pad);
    int x1 = int(ras->Width) - ras->OriginX + pad;
    int y1 = int(ras->Height) - ras->OriginY + pad;
    unsigned w = x1 - x0 + 1;
    unsigned h = y1 - y0 + 1;

    if (h > MaxSlotHeight)
    {
        h = MaxSlotHeight;
        if (RasterTooBigWarning)
        {
            Render_GlyphCache_LogWarning("Warning: Raster glyph is too big - increase GlyphCacheParams.MaxSlotHeight");
            RasterTooBigWarning = false;
        }
    }

    GlyphNode* node = Queue.AllocateGlyph(gp, w, h);
    if (node)
    {
        tm->AddNotifier(Queue.CreateNotifier(node, tm));
        node->Origin.x = SInt16(x0 << 4);
        node->Origin.y = SInt16(y0 << 4);
        node->Scale = 1.0f;

        RasterData.Resize(w * h);
        RasterPitch = w;
        memset(&RasterData.Data[0], 0, w * h);

        unsigned i;
        for (i = 0; i < ras->Height && i + pad < h; ++i)
        {
            memcpy(&RasterData.Data[(i + pad) * RasterPitch + pad],
                   &ras->Raster.Data[ras->Width * i], ras->Width);
        }
        updateTextureGlyph(node);
        ++RasterizationCount;
        return node;
    }

    Result = Res_CacheFull;
    if (RasterCacheWarning)
    {
        Render_GlyphCache_LogWarning("Warning: Increase raster glyph cache capacity - see GlyphCacheParams");
        RasterCacheWarning = false;
    }
    return 0;
}

}
}
}   // namespace f4m_142439850

// @f4 0x14243a4e0
// Scaleform::Render::GlyphCache::recursiveBlur   render_glyphcache.cpp:1383
namespace f4m_14243a4f0 {
struct Surface;
struct FilterBuffer
{
    void* data;
    size_t capacity;
    size_t size;
};

struct FilterContext
{
    uint8_t filterState[0x1af8];
    FilterBuffer scratch;
    FilterBuffer coefficients;
};

struct FilterRegion
{
    Surface* surface;
    int32_t rowStride;
    int32_t pixelStride;
    int32_t channelCount;
    int32_t width;
    int32_t height;
};

void Scaleform_Render_RecursiveBlur(const FilterRegion& region, float radius, FilterBuffer* coefficients, FilterBuffer* scratch);
void Scaleform_Render_RecursiveBlur_2(const FilterRegion& region, float radius, FilterBuffer* coefficients, FilterBuffer* scratch);

void Render_GlyphCache_recursiveBlur(FilterContext* context, Surface* surface, int32_t rowStride, int32_t pixelStride,
                  int32_t channelCount, int32_t width, int32_t height, float firstRadius, float secondRadius)
{
    {
        const FilterRegion firstRegion = {surface, rowStride, pixelStride, channelCount, width, height};
        Scaleform_Render_RecursiveBlur(firstRegion, firstRadius, &context->coefficients, &context->scratch);

    }
    {
        const FilterRegion secondRegion = {surface, rowStride, pixelStride, channelCount, width, height};
        Scaleform_Render_RecursiveBlur_2(secondRegion, secondRadius, &context->coefficients, &context->scratch);
    }
}
}   // namespace f4m_14243a4f0

// @f4 0x14243a780
// Scaleform::Render::GlyphCache::strengthenImage   render_glyphcache.cpp:1397
namespace f4m_14243a790 {
// src: PC_PDB_2019 0x14243a790
namespace Scaleform { namespace Render {
class GlyphCache {
public:
    void strengthenImage(unsigned char* img, unsigned int pitch, unsigned int sx, unsigned int sy,
                       unsigned int w, unsigned int h, float ratio, int bias);
};

void GlyphCache::strengthenImage(unsigned char* img, unsigned int pitch, unsigned int sx, unsigned int sy,
                               unsigned int w, unsigned int h, float ratio, int bias)
{
    if (ratio == 1.0f)
        return;
    for (unsigned int y = 0; y < h; y++) {
        unsigned char* p = img + (sy + y) * pitch + sx;
        for (unsigned int x = 0; x < w; x++, p++) {
            int v = (int)((float)(*p - bias) * ratio + 0.5f) + bias;
            if (v < 0) v = 0;
            else if (v > 255) v = 255;
            *p = (unsigned char)v;
        }
    }
}
}}
}   // namespace f4m_14243a790

// @f4 0x142b37e80
// `dynamic initializer for 'Scaleform::Render::RasterGlyphVertex::Format''   render_glyphcache.cpp:44
namespace f4m_142b37e90 {
void destroy_Format();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Format()
{
    atexit_f(destroy_Format);
}
}   // namespace f4m_142b37e90

// @f4 0x142b37e90
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1244
namespace f4m_142b37ea0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b37ea0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b37ea0

// @f4 0x142c01bd0
// `dynamic atexit destructor for 'Scaleform::Render::RasterGlyphVertex::Format''
namespace f4m_142c01be0 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_1438a2ef0;

void Scaleform_RefCountImpl_Release(void* instance);

void destroy_Format()
{
    if (DAT_1438a2ef0) {
        Scaleform_RefCountImpl_Release(DAT_1438a2ef0);
    }
}
}   // namespace f4m_142c01be0
