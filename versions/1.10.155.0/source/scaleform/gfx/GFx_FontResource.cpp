#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <Windows.h>
#include <string.h>
#include <stdlib.h>

// @f4 0x142303640
// Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>::operator=<Scaleform::GFx::ConstShapeNoStyles>   sf_refcount.h:438
namespace f4m_142303650 {
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_op_assign(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142303650

// @f4 0x142303a70
// Scaleform::MsgFormat::FormatD1<unsigned short>   sf_msgformat.h:1041
namespace f4m_142303a80 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class MsgFormat;

struct StackMemPool {
    MemoryHeap* pHeap;        // +0x000
    char Buff[512];           // +0x008
    char* BuffPtr;            // +0x208
    unsigned __int64 BuffSize; // +0x210

    void* Alloc(unsigned __int64 size) {
        if (BuffSize >= size) {
            void* ptr = BuffPtr;
            BuffPtr = reinterpret_cast<char*>(((reinterpret_cast<unsigned __int64>(BuffPtr + size - 1) & ~7ULL) + 8));
            unsigned __int64 used = static_cast<unsigned __int64>(BuffPtr - Buff);
            BuffSize = (used < 512) ? (512 - used) : 0;
            return ptr;
        }
        if (pHeap) {
            return pHeap->Alloc(size, 8, 0);
        }
        return Scaleform_Memory_pGlobalHeap->Alloc(size, 8, 0);
    }
};

class Formatter {
public:
    char pad00[0x60];
    void* operator new(unsigned __int64 size, StackMemPool& pool) {
        return pool.Alloc(size);
    }
    void operator delete(void*, StackMemPool&) {}
};

class LongFormatter : public Formatter {
public:
    LongFormatter(MsgFormat& f, int v) throw();
};

class MsgFormat {
public:
    char pad00[0x09];
    unsigned char DataSize; // +0x09
    char pad0a[0x1d6];
    StackMemPool MemPool;   // +0x1e0

private:
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);

public:
    void FormatD1_142303a80(const unsigned short& v);
};

void MsgFormat::FormatD1_142303a80(const unsigned short& v) {
    while (NextFormatter()) {
        Bind(new (MemPool) LongFormatter(*this, v), true);
    }
    ++DataSize;
}

}
}   // namespace f4m_142303a80

// @f4 0x142303b60
// Scaleform::HashSetBase<Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short> >,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned sh   sf_hash.h:374
namespace f4m_142303b70 {
// src: reasoned name — hash-table lookup returning the payload slot for a 16-bit key.
// Helper resolves a key's stored slot index, or -1 when absent.
int64_t Scaleform_HashSetBase_findIndexCore(void* owner, const uint16_t* key, uint64_t hash);

struct LookupTable {
    uint64_t unk00;
    uint64_t mask;  // offset 8: bucket-index mask
};

struct HashOwner {
    LookupTable* table;  // offset 0
};

void* Scaleform_HashSetBase_GetAlt(HashOwner* self, const uint16_t* key) {
    LookupTable* tbl = self->table;
    if (tbl) {
        uint64_t hash = tbl->mask & *key;
        int64_t index = Scaleform_HashSetBase_findIndexCore(self, key, hash);
        if (index >= 0)
            return (void*)((index << 4) + 0x18 + (uintptr_t)tbl);
    }
    return 0;
}
}   // namespace f4m_142303b70

// @f4 0x142303ba0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair,float,Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> >,Scaleform::HashNode<Scaleform::GFx::FontData::K   sf_hash.h:374
namespace f4m_142303bb0 {
struct Entry_142303bb0
{
    char pad00[0x20];
    char value[0x8];            // 0x20
};
static_assert(sizeof(Entry_142303bb0) == 0x28, "");

struct Table_142303bb0
{
    char* data;                 // 0x00 (24-byte records)
    void* Scaleform_HashSetBase_GetAlt_2();
};

int64_t Scaleform_HashSetBase_findIndexAlt(Table_142303bb0* table);

void* Table_142303bb0::Scaleform_HashSetBase_GetAlt_2()
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt(this);
    if (index >= 0)
        return data + index * 24 + 0x20;
    return 0;
}
}   // namespace f4m_142303bb0

// @f4 0x142303bd0
// Scaleform::GFx::GetCharRanges<Scaleform::GFx::FontDataCompactedGfx>   gfx_fontresource.cpp:1027
namespace f4m_142303be0 {
// Scaleform::GFx::Range  // src: PDB 1.10.155
struct Range
{
    unsigned short start;
    unsigned short end;
};

struct RangeLess
{
};

// ArrayDataBase data  // src: PDB 1.10.155
struct RangeArrayData
{
    Range* data;
    uint64_t size;
    uint64_t capacity;
};

// Scaleform::Array<Range,2,ArrayDefaultPolicy>  // src: PDB 1.10.155
struct RangeArray
{
    RangeArrayData data;
};

extern unsigned __int64 Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap  // src: PDB 1.10.155

struct Heap
{
    virtual void* slot0() = 0;
    virtual void* slot1() = 0;
    virtual void* slot2() = 0;
    virtual void* slot3() = 0;
    virtual void* slot4() = 0;
    virtual void* slot5() = 0;
    virtual void* slot6() = 0;
    virtual void* slot7() = 0;
    virtual void* slot8() = 0;
    virtual void* slot9() = 0;
    virtual void* slot10() = 0;
    virtual void* slot11() = 0;
    virtual void free(void* ptr) = 0;
};

struct CompactedDataBuffer
{
    unsigned char* data;

    unsigned char valueAt(unsigned int pos) const { return data[pos]; }
};

struct PathDataDecoder
{
    CompactedDataBuffer* Data;

    unsigned int readUInt16fixlen(unsigned int pos) const
    {
        return Data->valueAt(pos) | (Data->valueAt(pos + 1) << 8);
    }
};

struct CompactedFontValue
{
    PathDataDecoder Decoder;
    unsigned int NumGlyphs;
    unsigned int GlyphInfoTablePos;
    unsigned int KerningTableSize;
    unsigned int KerningTablePos;

    unsigned int getGlyphCode(unsigned int glyphIndex) const
    {
        unsigned int pos = GlyphInfoTablePos + glyphIndex * (2 + 2 + 4);
        return Decoder.readUInt16fixlen(pos);
    }
};

struct FontDataVtable
{
    char reserved[0x90];
    unsigned int (__fastcall *GetGlyphShapeCount)(void* self);
};

struct FontDataCompactedGfx
{
    FontDataVtable* vftable;
    char reserved[0x58];
    CompactedFontValue compactedFont;
};

extern "C" {
void Scaleform_Alg_QuickSortSliced(RangeArray* array, unsigned int start, uint64_t end, RangeLess comparator);
void Scaleform_GFx_BuildStringFromRanges(void* result, RangeArray* ranges);
void Scaleform_ArrayDataBase_Reserve(RangeArrayData* array, const void* heapAddr, uint64_t newSize);
}

// src: PC_PDB_2019 0x142303be0
void* Scaleform_GFx_GetCharRanges(void* result, FontDataCompactedGfx* font)
{
    uint64_t count = 0;
    RangeArray ranges;
    ranges.data.data = nullptr;
    ranges.data.size = 0;
    uint64_t capacity = 0;
    ranges.data.capacity = 0;
    unsigned short rangeStart = 0, prevValue = 0;
    bool rangeStarted = false;
    for (unsigned int i = 0; i < font->vftable->GetGlyphShapeCount(font); )
    {
        if (!rangeStarted)
        {
            rangeStart = (unsigned short)font->compactedFont.getGlyphCode(i);
            rangeStarted = true;
        }
        else
        {
            if (prevValue != (unsigned short)font->compactedFont.getGlyphCode(i) - 1)
            {
                uint64_t nextCount = count + 1;
                Range range;
                range.start = rangeStart;
                range.end = prevValue;
                if (nextCount < count)
                {
                    if (nextCount < (capacity >> 1))
                    {
                        Scaleform_ArrayDataBase_Reserve(&ranges.data, &ranges, nextCount);
                        capacity = ranges.data.capacity;
                    }
                }
                else
                {
                    if (nextCount > capacity)
                    {
                        uint64_t wanted = nextCount + (nextCount >> 2);
                        Scaleform_ArrayDataBase_Reserve(&ranges.data, &ranges, wanted);
                        capacity = ranges.data.capacity;
                    }
                }
                count = nextCount;
                ranges.data.size = nextCount;
                Range* slot = &ranges.data.data[nextCount - 1];
                if (slot != nullptr)
                    *slot = range;
                rangeStarted = false;
                continue;
            }
        }
        prevValue = (unsigned short)font->compactedFont.getGlyphCode(i);
        ++i;
    }
    if (rangeStarted)
    {
        uint64_t nextCount = count + 1;
        Range range;
        range.start = rangeStart;
        range.end = prevValue;
        if (nextCount < count)
        {
            if (nextCount < (capacity >> 1))
            {
                Scaleform_ArrayDataBase_Reserve(&ranges.data, &ranges, nextCount);
                capacity = ranges.data.capacity;
            }
        }
        else
        {
            if (nextCount > capacity)
            {
                uint64_t wanted = nextCount + (nextCount >> 2);
                Scaleform_ArrayDataBase_Reserve(&ranges.data, &ranges, wanted);
                capacity = ranges.data.capacity;
            }
        }
        count = nextCount;
        ranges.data.size = nextCount;
        Range* slot = &ranges.data.data[nextCount - 1];
        if (slot != nullptr)
            *slot = range;
    }
    Scaleform_Alg_QuickSortSliced(&ranges, 0, count, RangeLess());
    Scaleform_GFx_BuildStringFromRanges(result, &ranges);
    if (ranges.data.data != nullptr)
    {
        Heap* heap = (Heap*)Scaleform_Memory_pGlobalHeap;
        heap->free(ranges.data.data);
    }
    return result;
}
}   // namespace f4m_142303be0

// @f4 0x142303df0
// Scaleform::GFx::GetCharRanges<Scaleform::GFx::FontDataCompactedSwf>   gfx_fontresource.cpp:1027
namespace f4m_142303e00 {
// Scaleform::GFx::Range  // src: PDB 1.10.155
struct Range
{
    unsigned short start;
    unsigned short end;
};

struct RangeLess
{
};

// Scaleform::ArrayDataBase<Range, AllocatorGH<Range,2>, ArrayDefaultPolicy>::data  // src: PDB 1.10.155
struct RangeArrayData
{
    Range* data;
    uint64_t size;
    uint64_t capacity;
};

// Scaleform::Array<Range,2,ArrayDefaultPolicy>  // src: PDB 1.10.155
struct RangeArray
{
    RangeArrayData data;
};

extern unsigned __int64 Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap  // src: PDB 1.10.155

struct Heap
{
    virtual void* slot0() = 0;
    virtual void* slot1() = 0;
    virtual void* slot2() = 0;
    virtual void* slot3() = 0;
    virtual void* slot4() = 0;
    virtual void* slot5() = 0;
    virtual void* slot6() = 0;
    virtual void* slot7() = 0;
    virtual void* slot8() = 0;
    virtual void* slot9() = 0;
    virtual void* slot10() = 0;
    virtual void* slot11() = 0;
    virtual void free(void* ptr) = 0;
};

// Paged compacted data buffer: byte at absolute position pos lives in
// pages[pos >> 12][pos & 0xFFF].  // src: PDB 1.10.155
struct PagedFontData
{
    char reserved[0x20];
    unsigned char** pages;

    unsigned char valueAt(unsigned int pos) const
    {
        return pages[pos >> 12][pos & 0xFFF];
    }
};

struct PathDataDecoder
{
    PagedFontData* Data;

    unsigned int readUInt16fixlen(unsigned int pos) const
    {
        return Data->valueAt(pos) | (Data->valueAt(pos + 1) << 8);
    }
};

struct CompactedFontValue
{
    PathDataDecoder Decoder;
    unsigned int NumGlyphs;
    unsigned int GlyphInfoTablePos;

    unsigned int getGlyphCode(unsigned int glyphIndex) const
    {
        unsigned int pos = GlyphInfoTablePos + glyphIndex * (2 + 2 + 4);
        return Decoder.readUInt16fixlen(pos);
    }
};

struct FontDataVtable
{
    char reserved[0x90];
    unsigned int (__fastcall *GetGlyphShapeCount)(void* self);
};

struct FontDataCompactedSwf
{
    FontDataVtable* vftable;
    char reserved[0x68];
    CompactedFontValue compactedFont;
};

extern "C" {
void Scaleform_Alg_QuickSortSliced(RangeArray* array, unsigned int start, uint64_t end, RangeLess comparator);
void Scaleform_GFx_BuildStringFromRanges(void* result, RangeArray* ranges);
void Scaleform_ArrayDataBase_Reserve(RangeArrayData* array, const void* heapAddr, uint64_t newSize);
}

// Scaleform::GFx::GetCharRanges<Scaleform::GFx::FontDataCompactedSwf>  // src: PC_PDB_2019 0x142303e00
void* Scaleform_GFx_GetCharRanges_2(void* result, FontDataCompactedSwf* font)
{
    uint64_t count = 0;
    RangeArray ranges;
    ranges.data.data = nullptr;
    ranges.data.size = 0;
    uint64_t capacity = 0;
    ranges.data.capacity = 0;
    unsigned short rangeStart = 0, prevValue = 0;
    bool rangeStarted = false;
    for (unsigned int i = 0; i < font->vftable->GetGlyphShapeCount(font); )
    {
        if (!rangeStarted)
        {
            rangeStart = (unsigned short)font->compactedFont.getGlyphCode(i);
            rangeStarted = true;
        }
        else
        {
            if (prevValue != (unsigned short)font->compactedFont.getGlyphCode(i) - 1)
            {
                uint64_t nextCount = count + 1;
                Range range;
                range.start = rangeStart;
                range.end = prevValue;
                if (nextCount < count)
                {
                    if (nextCount < (capacity >> 1))
                    {
                        Scaleform_ArrayDataBase_Reserve(&ranges.data, &ranges, nextCount);
                        capacity = ranges.data.capacity;
                    }
                }
                else
                {
                    if (nextCount > capacity)
                    {
                        uint64_t wanted = nextCount + (nextCount >> 2);
                        Scaleform_ArrayDataBase_Reserve(&ranges.data, &ranges, wanted);
                        capacity = ranges.data.capacity;
                    }
                }
                count = nextCount;
                ranges.data.size = nextCount;
                Range* slot = &ranges.data.data[nextCount - 1];
                if (slot != nullptr)
                    *slot = range;
                rangeStarted = false;
                continue;
            }
        }
        prevValue = (unsigned short)font->compactedFont.getGlyphCode(i);
        ++i;
    }
    if (rangeStarted)
    {
        uint64_t nextCount = count + 1;
        Range range;
        range.start = rangeStart;
        range.end = prevValue;
        if (nextCount < count)
        {
            if (nextCount < (capacity >> 1))
            {
                Scaleform_ArrayDataBase_Reserve(&ranges.data, &ranges, nextCount);
                capacity = ranges.data.capacity;
            }
        }
        else
        {
            if (nextCount > capacity)
            {
                uint64_t wanted = nextCount + (nextCount >> 2);
                Scaleform_ArrayDataBase_Reserve(&ranges.data, &ranges, wanted);
                capacity = ranges.data.capacity;
            }
        }
        count = nextCount;
        ranges.data.size = nextCount;
        Range* slot = &ranges.data.data[nextCount - 1];
        if (slot != nullptr)
            *slot = range;
    }
    Scaleform_Alg_QuickSortSliced(&ranges, 0, count, RangeLess());
    Scaleform_GFx_BuildStringFromRanges(result, &ranges);
    if (ranges.data.data != nullptr)
    {
        Heap* heap = (Heap*)Scaleform_Memory_pGlobalHeap;
        heap->free(ranges.data.data);
    }
    return result;
}
}   // namespace f4m_142303e00

// @f4 0x142304080
// Scaleform::GFx::GetGlyphBounds<Scaleform::GFx::FontDataCompactedGfx>   gfx_fontresource.cpp:1000
namespace f4m_142304090 {
namespace Scaleform
{
    template <class T, int N>
    class ArrayUnsafeLH_POD
    {
        T* Data;
        unsigned __int64 Size;
    };

    namespace Render
    {
        template <class T>
        class Rect
        {
        public:
            T x1, y1, x2, y2;

            void SetRect(T w, T h)
            {
                x1 = 0;
                y1 = 0;
                x2 = w;
                y2 = h;
            }
        };
    }

    namespace GFx
    {
        template <class A>
        class CompactedFont
        {
        public:
            Render::Rect<float>& GetGlyphBounds(unsigned int glyphIndex, Render::Rect<float>* prect) const;

            char data[0x18];
            unsigned int NumGlyphs;
        };

        class FontDataCompactedGfx
        {
        public:
            virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
            virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
            virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
            virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
            virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
            virtual void v20();
            virtual float GetGlyphWidth() const;
            virtual float GetGlyphHeight() const;

            char pad[0x50 - 8];
            CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> > Font;
            char pad2[0x94 - 0x6c];
            unsigned int NominalSize;
        };

        template <class FontType>
        Render::Rect<float>& GetGlyphBounds(const FontType& font, unsigned int glyphIndex, Render::Rect<float>& prect);

        // src: PC_PDB_2019 0x142304090
        template <>
        Render::Rect<float>& GetGlyphBounds<FontDataCompactedGfx>(const FontDataCompactedGfx& font, unsigned int glyphIndex, Render::Rect<float>& prect)
        {
            // Q14: mask compare and the repeated fallback block are chosen for the code shape
            if ((glyphIndex & 0xFFFF) == 0xFFFF)
            {
                prect.x1 = prect.y1 = 0;
                prect.SetRect(font.GetGlyphWidth(), font.GetGlyphHeight());
            }
            else if (glyphIndex < font.Font.NumGlyphs)
            {
                font.Font.GetGlyphBounds(glyphIndex, &prect);
            }
            else
            {
                prect.x1 = prect.y1 = 0;
                prect.SetRect(font.GetGlyphWidth(), font.GetGlyphHeight());
            }

            float size = (float)font.NominalSize;
            // Q14: x1, y1, x2, y2 statement order
            prect.x1 = prect.x1 * 1024.0f / size;
            prect.y1 = prect.y1 * 1024.0f / size;
            prect.x2 = prect.x2 * 1024.0f / size;
            prect.y2 = prect.y2 * 1024.0f / size;
            return prect;
        }
    }
}
}   // namespace f4m_142304090

// @f4 0x142304150
// Scaleform::GFx::GetGlyphBounds<Scaleform::GFx::FontDataCompactedSwf>   gfx_fontresource.cpp:1000
namespace f4m_142304160 {
namespace Scaleform
{
    template <class T, int PageSh, int PtrPoolInc, int SID>
    class ArrayPagedLH_POD;

    namespace Render
    {
        template <class T>
        class Rect
        {
        public:
            T x1, y1, x2, y2;

            void SetRect(T x1_, T y1_, T x2_, T y2_)
            {
                x1 = x1_;
                y1 = y1_;
                x2 = x2_;
                y2 = y2_;
            }
        };

        typedef Rect<float> RectF;
    }

    namespace GFx
    {
        // 0x18 bytes: the game's constructor stores a vtable pointer in the first word (its base is abstract),
        // 1 in the second and the address of the owner's base at +0x38 in the third.
        template <class ContainerType>
        class CompactedFont
        {
        public:
            virtual ~CompactedFont();

            uint32_t unk08;
            uint32_t unk0C;
            void* unk10;

            Render::RectF& GetGlyphBounds(unsigned glyphIndex, Render::RectF* prect) const;
        };

        class FontDataCompactedSwf
        {
        public:
            virtual ~FontDataCompactedSwf();
            virtual void unresolved_vfunc_08();
            virtual void unresolved_vfunc_10();
            virtual float GetAdvance(unsigned glyphIndex) const;                            // 0x18
            virtual void unresolved_vfunc_20();
            virtual void unresolved_vfunc_28();
            virtual void unresolved_vfunc_30();
            virtual Render::RectF& GetGlyphBounds(unsigned glyphIndex, Render::RectF* prect) const;   // 0x38: jumps to GetGlyphBounds<FontDataCompactedSwf> below
            virtual void unresolved_vfunc_40();
            virtual void unresolved_vfunc_48();
            virtual void unresolved_vfunc_50();
            virtual void unresolved_vfunc_58();
            virtual void unresolved_vfunc_60();
            virtual void unresolved_vfunc_68();
            virtual void unresolved_vfunc_70();
            virtual void unresolved_vfunc_78();
            virtual void unresolved_vfunc_80();
            virtual unsigned GetCharValue() const;                                          // 0x88
            virtual void unresolved_vfunc_90();
            virtual void unresolved_vfunc_98();
            virtual void unresolved_vfunc_A0();
            virtual float GetNominalGlyphWidth() const;                                     // 0xA8
            virtual float GetNominalGlyphHeight() const;                                    // 0xB0

            uint32_t RefCount;                                                              // 0x08
            uint32_t unk0C;
            uint64_t unk10;
            uint64_t unk18;
            uint32_t unk20;
            uint32_t unk24;
            uint64_t unk28;
            uint32_t unk30;
            uint32_t unk34;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > CompactedFontValue;   // 0x60
            unsigned NumGlyphs;                                                             // 0x78
            uint32_t unk7C;
            uint64_t unk80;
            uint64_t unk88;
            uint64_t unk90;
            uint64_t unk98;
            uint32_t unkA0;
            unsigned UnitsPerEm;                                                            // 0xA4
        };

        template <class FontDataType>
        Render::RectF& GetGlyphBounds(const FontDataType* font, unsigned glyphIndex, Render::RectF* prect);

        // src: PC_PDB_2019 0x142304160
        template <>
        Render::RectF& GetGlyphBounds<FontDataCompactedSwf>(const FontDataCompactedSwf* font, unsigned glyphIndex, Render::RectF* prect)
        {
            // Q14: the nominal bounds stand in the first and in the last arm, not in one merged else: only with the
            // block spelled out twice does the compiler save rsi and xmm6 in the prologue, as the game's code does.
            if ((glyphIndex & 0xFFFF) == 0xFFFF)
            {
                prect->x1 = prect->y1 = 0;
                prect->SetRect(0, 0, font->GetNominalGlyphWidth(), font->GetNominalGlyphHeight());
            }
            else if (glyphIndex < font->NumGlyphs)
            {
                font->CompactedFontValue.GetGlyphBounds(glyphIndex, prect);
            }
            else
            {
                prect->x1 = prect->y1 = 0;
                prect->SetRect(0, 0, font->GetNominalGlyphWidth(), font->GetNominalGlyphHeight());
            }

            float unitsPerEm = float(font->UnitsPerEm);
            prect->x1 = prect->x1 * 1024.0f / unitsPerEm;
            prect->y1 = prect->y1 * 1024.0f / unitsPerEm;
            prect->x2 = prect->x2 * 1024.0f / unitsPerEm;
            prect->y2 = prect->y2 * 1024.0f / unitsPerEm;
            return *prect;
        }
    }
}
}   // namespace f4m_142304160

// @f4 0x142304220
// Scaleform::GFx::GetGlyphShape<Scaleform::GFx::FontDataCompactedGfx>   gfx_fontresource.cpp:944
namespace f4m_142304230 {
// src: PDB 1.10.155 (class, member, method, parameter, enumerator and local names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& source) { *static_cast<T*>(place) = source; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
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

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        // plain data: the added elements need no construction
        void Resize(unsigned __int64 newSize) { this->ResizeNoConstruct(this, newSize); }

        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, Clear, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void Clear() { Data.Resize(0); }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, ValueAt)
    template <class T, class Allocation>
    class ArrayUnsafeBase
    {
    public:
        const T& ValueAt(unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id>
    class ArrayUnsafeLH_POD : public ArrayUnsafeBase<T, AllocatorLH_POD<T, Id> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        // src: PDB 1.10.155 (members, constructor)
        struct ShapePosInfo
        {
            ShapePosInfo(unsigned int position)
                : Pos(position), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };

        struct PathDataPackerTypes
        {
        };

        // src: PDB 1.10.155 (base, member, constructor, writers): appends packed path data to a byte array
        template <class Container>
        class PathDataEncoder : public PathDataPackerTypes
        {
        public:
            PathDataEncoder(Container& data) : Data(&data) {}

            unsigned int WriteUInt15(unsigned int value);

            // 6, 14, 22 or 30 bits: the low two bits of the first byte say how many bytes follow
            unsigned int WriteUInt30(unsigned int value)
            {
                if (value < (1 << 6))
                {
                    Data->PushBack((unsigned char)(value << 2));
                    return 1;
                }
                if (value < (1 << 14))
                {
                    Data->PushBack((unsigned char)((value << 2) | 1));
                    Data->PushBack((unsigned char)(value >> 6));
                    return 2;
                }
                if (value < (1 << 22))
                {
                    Data->PushBack((unsigned char)((value << 2) | 2));
                    Data->PushBack((unsigned char)(value >> 6));
                    Data->PushBack((unsigned char)(value >> 14));
                    return 3;
                }
                Data->PushBack((unsigned char)((value << 2) | 3));
                Data->PushBack((unsigned char)(value >> 6));
                Data->PushBack((unsigned char)(value >> 14));
                Data->PushBack((unsigned char)(value >> 22));
                return 4;
            }

            unsigned int WriteSInt30(int value);
            unsigned int WriteHLine(int x);
            unsigned int WriteVLine(int y);
            unsigned int WriteLine(int x, int y);
            unsigned int WriteQuad(int cx, int cy, int ax, int ay);

            // the code that ends a path
            unsigned int WriteEndPath()
            {
                Data->PushBack(15);
                return 1;
            }

            Container* Data;
        };

        // 7 or 15 bits: the low bit of the first byte says whether a second byte follows
        template <class Container>
        inline unsigned int PathDataEncoder<Container>::WriteUInt15(unsigned int value)
        {
            if (value < (1 << 7))
            {
                Data->PushBack((unsigned char)(value << 1));
                return 1;
            }
            Data->PushBack((unsigned char)((value << 1) | 1));
            Data->PushBack((unsigned char)(value >> 7));
            return 2;
        }

        // a signed value as 6, 14, 22 or 30 bits after a 2-bit width code
        template <class Container>
        unsigned int PathDataEncoder<Container>::WriteSInt30(int value)
        {
            if (value >= -32 && value <= 31)
            {
                Data->PushBack((unsigned char)(value << 2));
                return 1;
            }
            if (value >= -8192 && value <= 8191)
            {
                Data->PushBack((unsigned char)((value << 2) | 1));
                Data->PushBack((unsigned char)(value >> 6));
                return 2;
            }
            if (value >= -2097152 && value <= 2097151)
            {
                Data->PushBack((unsigned char)((value << 2) | 2));
                Data->PushBack((unsigned char)(value >> 6));
                Data->PushBack((unsigned char)(value >> 14));
                return 3;
            }
            Data->PushBack((unsigned char)((value << 2) | 3));
            Data->PushBack((unsigned char)(value >> 6));
            Data->PushBack((unsigned char)(value >> 14));
            Data->PushBack((unsigned char)(value >> 22));
            return 4;
        }

        // src: PDB 1.10.155 (members, constructor, methods): writes path records in the shape's units, positions
        // relative to the previous point
        template <class Container>
        class ShapeDataPackedEncoder
        {
        public:
            ShapeDataPackedEncoder(Container* container, float multiplier) : Encoder(*container), Multiplier(multiplier) {}

            void StartPath(ShapePosInfo* pos, ShapePathType type, unsigned int leftStyle, unsigned int rightStyle,
                           unsigned int strokeStyle, float startX, float startY)
            {
                Encoder.WriteUInt15(type);
                Encoder.WriteUInt30(leftStyle);
                Encoder.WriteUInt30(rightStyle);
                Encoder.WriteUInt30(strokeStyle);
                Encoder.WriteSInt30(pos->StartX = pos->LastX = int(startX * Multiplier));
                Encoder.WriteSInt30(pos->StartY = pos->LastY = int(startY * Multiplier));
            }

            void LineTo(ShapePosInfo* pos, float x, float y)
            {
                int stepX = int(x * Multiplier) - pos->LastX;
                int stepY = int(y * Multiplier) - pos->LastY;
                if (stepY == 0)
                    Encoder.WriteHLine(stepX);
                else if (stepX == 0)
                    Encoder.WriteVLine(stepY);
                else
                    Encoder.WriteLine(stepX, stepY);
                pos->LastX += stepX;
                pos->LastY += stepY;
            }

            void QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay)
            {
                int controlX = int(cx * Multiplier) - pos->LastX;
                int controlY = int(cy * Multiplier) - pos->LastY;
                int anchorX = int(ax * Multiplier) - pos->LastX;
                int anchorY = int(ay * Multiplier) - pos->LastY;
                Encoder.WriteQuad(controlX, controlY, anchorX, anchorY);
                pos->LastX += anchorX;
                pos->LastY += anchorY;
            }

            // a closing line back to the start, when the path does not end there
            void ClosePath(ShapePosInfo* pos)
            {
                if (pos->LastX != pos->StartX || pos->LastY != pos->StartY)
                {
                    int stepX = pos->StartX - pos->LastX;
                    int stepY = pos->StartY - pos->LastY;
                    if (stepY == 0)
                        Encoder.WriteHLine(stepX);
                    else if (stepX == 0)
                        Encoder.WriteVLine(stepY);
                    else
                        Encoder.WriteLine(stepX, stepY);
                    pos->LastX += stepX;
                    pos->LastY += stepY;
                }
            }

            void EndPath() { Encoder.WriteEndPath(); }

            PathDataEncoder<Container> Encoder;
            float Multiplier;
        };

        // src: PDB 1.10.155 (slots 0 and 1)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;

            uint8_t unknown008[0x8];
        };

        // src: PDB 1.10.155 (base, members, methods): each edit builds an encoder over the container
        template <class Container>
        class ShapeDataPacked : public ShapeDataInterface
        {
        public:
            void StartPath(ShapePosInfo* pos, ShapePathType type, unsigned int leftStyle, unsigned int rightStyle,
                           unsigned int strokeStyle, float startX, float startY)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.StartPath(pos, type, leftStyle, rightStyle, strokeStyle, startX, startY);
            }

            void LineTo(ShapePosInfo* pos, float x, float y)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.LineTo(pos, x, y);
            }

            void QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.QuadTo(pos, cx, cy, ax, ay);
            }

            void ClosePath(ShapePosInfo* pos)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.ClosePath(pos);
            }

            void EndPath()
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.EndPath();
            }

            void EndShape();

            Container* pContainer;
            uint8_t unknown018[0x10];
            unsigned int StartingPos;
            float Multiplier;
            uint8_t unknown030[0x30];
        };

        // src: PDB 1.10.155 (base, members, Clear, IsEmpty): a glyph's outline in its own byte array
        class GlyphShape : public ShapeDataPacked<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >
        {
        public:
            void Clear() { Data.Clear(); }
            virtual bool IsEmpty() const;

            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Data;
            unsigned int HintedSize;
            uint8_t unknown07c[0x14];
        };

        // src: PDB 1.10.155 (slot 0)
        class Font
        {
        public:
            virtual ~Font();

            uint8_t unknown008[0x30];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (enumerators)
        struct PathDataTypes
        {
            enum EdgeType
            {
                Edge_HLine = 0,
                Edge_VLine = 1,
                Edge_Line = 2,
                Edge_Quad = 3
            };
        };

        // src: PDB 1.10.155 (base, members, constructor, ReadRawEdge, ReadEdge)
        template <class Container>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            PathDataDecoder(const Container& data) : Data(&data) {}

            // four bytes, low byte first
            unsigned int ReadUInt32fixlen(unsigned int pos) const
            {
                return Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8) | (Data->ValueAt(pos + 2) << 16) |
                       (Data->ValueAt(pos + 3) << 24);
            }

            unsigned int ReadSInt15(unsigned int pos, int* value) const;
            unsigned int ReadUInt15(unsigned int pos, unsigned int* value) const;
            unsigned int ReadUInt30(unsigned int pos, unsigned int* value) const;

            // the edge's bytes as stored: the low 4 bits of the first byte are its code, which gives the byte count
            unsigned int ReadRawEdge(unsigned int pos, unsigned char* raw) const
            {
                *raw = Data->ValueAt(pos++);
                unsigned int extra = Sizes[*raw & 0xF];
                unsigned int i;
                ++raw;
                for (i = 0; i < extra; i++)
                    *raw++ = Data->ValueAt(pos++);
                return extra + 1;
            }

            unsigned int ReadEdge(unsigned int pos, int* edge) const;

            const Container* Data;
            static const unsigned char Sizes[16];
        };

        // 7 or 15 bits, signed: the low bit of the first byte says whether a second byte follows
        template <class Container>
        inline unsigned int PathDataDecoder<Container>::ReadSInt15(unsigned int pos, int* value) const
        {
            int first = (signed char)Data->ValueAt(pos);
            if ((first & 1) == 0)
            {
                *value = first >> 1;
                return 1;
            }
            first = (first >> 1) & 0x7F;
            *value = first | ((signed char)Data->ValueAt(pos + 1) << 7);
            return 2;
        }

        // 7 or 15 bits, unsigned, in the same layout
        template <class Container>
        inline unsigned int PathDataDecoder<Container>::ReadUInt15(unsigned int pos, unsigned int* value) const
        {
            unsigned int first = (unsigned char)Data->ValueAt(pos);
            if ((first & 1) == 0)
            {
                *value = first >> 1;
                return 1;
            }
            first = first >> 1;
            *value = first | ((unsigned char)Data->ValueAt(pos + 1) << 7);
            return 2;
        }

        // 6, 14, 22 or 30 bits: the low two bits of the first byte say how many bytes follow
        template <class Container>
        unsigned int PathDataDecoder<Container>::ReadUInt30(unsigned int pos, unsigned int* value) const
        {
            unsigned int bits = (unsigned char)Data->ValueAt(pos);
            switch (bits & 3)
            {
            case 0:
                *value = bits >> 2;
                return 1;
            case 1:
                bits = bits >> 2;
                *value = bits | (Data->ValueAt(pos + 1) << 6);
                return 2;
            case 2:
                bits = bits >> 2;
                bits = bits | (Data->ValueAt(pos + 1) << 6);
                *value = bits | (Data->ValueAt(pos + 2) << 14);
                return 3;
            }
            bits = bits >> 2;
            bits = bits | (Data->ValueAt(pos + 1) << 6);
            bits = bits | (Data->ValueAt(pos + 2) << 14);
            *value = bits | (Data->ValueAt(pos + 3) << 22);
            return 4;
        }

        // src: PDB 1.10.155 (Sizes): the bytes that follow the first one, by edge code
        template <class Container>
        const unsigned char PathDataDecoder<Container>::Sizes[16] = {1, 2, 1, 2, 1, 2, 3, 4, 2, 3, 4, 5, 6, 7, 8, 9};

        // An edge as its kind and relative coordinates: codes 0-1 horizontal (12 or 20 bits), 2-3 vertical, 4-7 lines
        // (6, 10, 14 or 18 bits per value), 8-15 quadratic curves (5 to 19 bits per value). The value's top part is
        // read signed. Returns the bytes read.
        template <class Container>
        unsigned int PathDataDecoder<Container>::ReadEdge(unsigned int pos, int* edge) const
        {
            unsigned char raw[10];
            unsigned int length = ReadRawEdge(pos, raw);

            switch (raw[0] & 0xF)
            {
            case 0:
                edge[0] = Edge_HLine;
                edge[1] = int(raw[0] >> 4) | ((signed char)raw[1] << 4);
                break;
            case 1:
                edge[0] = Edge_HLine;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)raw[2] << 12);
                break;
            case 2:
                edge[0] = Edge_VLine;
                edge[1] = int(raw[0] >> 4) | ((signed char)raw[1] << 4);
                break;
            case 3:
                edge[0] = Edge_VLine;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)raw[2] << 12);
                break;
            case 4:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 6) >> 2);
                edge[2] = (signed char)raw[1] >> 2;
                break;
            case 5:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 2) << 2);
                edge[2] = int(raw[1] >> 6) | ((signed char)raw[2] << 2);
                break;
            case 6:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 6) << 6);
                edge[2] = int(raw[2] >> 2) | ((signed char)raw[3] << 6);
                break;
            case 7:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 2) << 10);
                edge[2] = int(raw[2] >> 6) | int(raw[3] << 2) | ((signed char)raw[4] << 10);
                break;
            case 8:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 7) >> 3);
                edge[2] = (signed char)(raw[1] << 2) >> 3;
                edge[3] = int(raw[1] >> 6) | ((signed char)(raw[2] << 5) >> 3);
                edge[4] = (signed char)raw[2] >> 3;
                break;
            case 9:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 5) >> 1);
                edge[2] = int(raw[1] >> 3) | ((signed char)(raw[2] << 6) >> 1);
                edge[3] = int(raw[2] >> 2) | ((signed char)(raw[3] << 7) >> 1);
                edge[4] = (signed char)raw[3] >> 1;
                break;
            case 10:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 3) << 1);
                edge[2] = int(raw[1] >> 5) | ((signed char)(raw[2] << 2) << 1);
                edge[3] = int(raw[2] >> 6) | ((signed char)(raw[3] << 1) << 1);
                edge[4] = int(raw[3] >> 7) | ((signed char)raw[4] << 1);
                break;
            case 11:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 1) << 3);
                edge[2] = int(raw[1] >> 7) | int(raw[2] << 1) | ((signed char)(raw[3] << 6) << 3);
                edge[3] = int(raw[3] >> 2) | ((signed char)(raw[4] << 3) << 3);
                edge[4] = int(raw[4] >> 5) | ((signed char)raw[5] << 3);
                break;
            case 12:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 7) << 5);
                edge[2] = int(raw[2] >> 1) | ((signed char)(raw[3] << 2) << 5);
                edge[3] = int(raw[3] >> 6) | int(raw[4] << 2) | ((signed char)(raw[5] << 5) << 5);
                edge[4] = int(raw[5] >> 3) | ((signed char)raw[6] << 5);
                break;
            case 13:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 5) << 7);
                edge[2] = int(raw[2] >> 3) | int(raw[3] << 5) | ((signed char)(raw[4] << 6) << 7);
                edge[3] = int(raw[4] >> 2) | int(raw[5] << 6) | ((signed char)(raw[6] << 7) << 7);
                edge[4] = int(raw[6] >> 1) | ((signed char)raw[7] << 7);
                break;
            case 14:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 3) << 9);
                edge[2] = int(raw[2] >> 5) | int(raw[3] << 3) | ((signed char)(raw[4] << 2) << 9);
                edge[3] = int(raw[4] >> 6) | int(raw[5] << 2) | ((signed char)(raw[6] << 1) << 9);
                edge[4] = int(raw[6] >> 7) | int(raw[7] << 1) | ((signed char)raw[8] << 9);
                break;
            case 15:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 1) << 11);
                edge[2] = int(raw[2] >> 7) | int(raw[3] << 1) | int(raw[4] << 9) | ((signed char)(raw[5] << 6) << 11);
                edge[3] = int(raw[5] >> 2) | int(raw[6] << 6) | ((signed char)(raw[7] << 3) << 11);
                edge[4] = int(raw[7] >> 5) | int(raw[8] << 3) | ((signed char)raw[9] << 11);
                break;
            }
            return length;
        }

        // src: PDB 1.10.155 (members, methods): walks a glyph's contours and their edges; edges come out with
        // absolute coordinates, horizontal and vertical lines as plain lines
        template <class Container>
        class GlyphPathIterator
        {
        public:
            GlyphPathIterator(const Container& data) : Data(data) {}

            // the glyph's bounds, as four signed 15-bit values
            void ReadBounds(unsigned int pos)
            {
                int value;
                Pos = pos;
                Pos += Data.ReadSInt15(Pos, &value);
                XMin = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                YMin = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                XMax = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                YMax = (short)value;
            }

            // the bounds, the contour count and the first contour's header
            void StartGlyph(unsigned int pos)
            {
                ReadBounds(pos);
                Pos += Data.ReadUInt15(Pos, &NumContours);
                readPathHeader();
            }

            bool IsFinished() const { return NumContours == 0; }
            void AdvancePath()
            {
                --NumContours;
                readPathHeader();
            }

            int GetMoveX() const { return MoveX; }
            int GetMoveY() const { return MoveY; }

            bool IsPathFinished() const { return NumEdges == 0; }

            void ReadEdge(int* edge)
            {
                EdgePos += Data.ReadEdge(EdgePos, edge);
                switch (edge[0])
                {
                case PathDataTypes::Edge_HLine:
                    MoveX += edge[1];
                    edge[0] = PathDataTypes::Edge_Line;
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_VLine:
                    MoveY += edge[1];
                    edge[0] = PathDataTypes::Edge_Line;
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_Line:
                    MoveX += edge[1];
                    MoveY += edge[2];
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_Quad:
                    MoveX += edge[1];
                    MoveY += edge[2];
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    MoveX += edge[3];
                    MoveY += edge[4];
                    edge[3] = MoveX;
                    edge[4] = MoveY;
                    break;
                }
                if (NumEdges)
                    --NumEdges;

                // a contour stored elsewhere (shared) returns to where the headers continue
                if (NumEdges == 0 && JumpToPos)
                    Pos = EdgePos;
            }

        private:
            void readPathHeader();

            PathDataDecoder<Container> Data;
            unsigned int Pos;
            short XMin;
            short YMin;
            short XMax;
            short YMax;
            int MoveX;
            int MoveY;
            unsigned int NumContours;
            unsigned int NumEdges;
            unsigned int EdgePos;
            bool JumpToPos;
        };

        // A contour's header: its start point and its edge count. An odd stored count is the position of a contour
        // stored elsewhere (shared), whose own count is read there; the edges are then read from that position.
        template <class Container>
        void GlyphPathIterator<Container>::readPathHeader()
        {
            if (NumContours)
            {
                Pos += Data.ReadSInt15(Pos, &MoveX);
                Pos += Data.ReadSInt15(Pos, &MoveY);
                Pos += Data.ReadUInt30(Pos, &NumEdges);

                EdgePos = Pos;
                JumpToPos = true;
                if (NumEdges & 1)
                {
                    EdgePos = NumEdges >> 1;
                    EdgePos += Data.ReadUInt30(EdgePos, &NumEdges);
                    JumpToPos = false;
                }
                NumEdges >>= 1;
            }
        }

        // src: PDB 1.10.155 (members, methods)
        template <class Container>
        class CompactedFont
        {
        public:
            unsigned int GetNumGlyphs() const { return NumGlyphs; }
            unsigned int GetNominalSize() const { return NominalSize; }
            void GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<Container>* glyph) const;

            uint8_t unknown000[0x10];

        private:
            // each glyph's entry in the info table is 8 bytes: code, advance, then its data position
            unsigned int getGlyphPos(unsigned int glyphIndex) const
            {
                return Decoder.ReadUInt32fixlen(GlyphInfoTablePos + glyphIndex * 8 + 4);
            }

        public:
            const PathDataDecoder<Container> Decoder;
            unsigned int NumGlyphs;
            unsigned int GlyphInfoTablePos;
            uint8_t unknown020[0x24];
            unsigned int NominalSize;
            uint8_t unknown048[0x10];
        };

        template <class Container>
        void CompactedFont<Container>::GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<Container>* glyph) const
        {
            glyph->StartGlyph(getGlyphPos(glyphIndex));
        }

        // src: PDB 1.10.155 (base, members, GetContainer, GetCompactedFont)
        class FontDataCompactedGfx : public Render::Font
        {
        public:
            const ArrayUnsafeLH_POD<unsigned char, 261>& GetContainer() const { return Container; }
            const CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> >& GetCompactedFont() const { return CompactedFontValue; }

            ArrayUnsafeLH_POD<unsigned char, 261> Container;
            CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> > CompactedFontValue;
        };

        // src: PDB 1.10.155 (member, constructor): glyph coordinates are stored for a nominal size and scaled to a
        // 1024-unit em
        struct Normalizer
        {
            Normalizer(unsigned int nominalSize) : NominalSize(nominalSize) {}

            template <class T>
            T Scale(T value) const
            {
                return value * T(1024) / T(NominalSize);
            }

            unsigned int NominalSize;
        };
    }
}

using namespace Scaleform;
using namespace Scaleform::Render;
using namespace Scaleform::GFx;

// GetGlyphShape<FontDataCompactedGfx> (src: PDB 1.10.155 function name; a file-static template, not in the shared map)
// Rebuilds a glyph's outline from the compacted font into the shape, scaled to the 1024-unit em; returns false for a
// glyph index out of range or a glyph without contours.
bool Scaleform_GFx_GetGlyphShape(const FontDataCompactedGfx& font, unsigned int glyphIndex, GlyphShape* shape)
{
    if (glyphIndex >= font.GetCompactedFont().GetNumGlyphs())
        return false;

    GlyphPathIterator<ArrayUnsafeLH_POD<unsigned char, 261> > glyph(font.GetContainer());
    font.GetCompactedFont().GetGlyphShape(glyphIndex, &glyph);
    Normalizer normalizer(font.GetCompactedFont().GetNominalSize());

    ShapePosInfo position(0);

    shape->Clear();
    while (!glyph.IsFinished())
    {
        shape->StartPath(&position, Shape_NewPath, 1, 0, 0, normalizer.Scale((float)glyph.GetMoveX()),
                         (float)normalizer.Scale(glyph.GetMoveY()));

        int edge[5];
        bool hasEdges = false;
        while (!glyph.IsPathFinished())
        {
            glyph.ReadEdge(edge);
            if (edge[0] == PathDataTypes::Edge_Line)
            {
                shape->LineTo(&position, normalizer.Scale((float)edge[1]), normalizer.Scale((float)edge[2]));
                hasEdges = true;
            }
            else
            {
                shape->QuadTo(&position, normalizer.Scale((float)edge[1]), normalizer.Scale((float)edge[2]),
                              normalizer.Scale((float)edge[3]), normalizer.Scale((float)edge[4]));
                hasEdges = true;
            }
        }

        if (hasEdges)
        {
            shape->ClosePath(&position);
            shape->EndPath();
        }
        glyph.AdvancePath();
    }

    if (!shape->IsEmpty())
    {
        shape->EndShape();
        return true;
    }
    return false;
}
}   // namespace f4m_142304230

// @f4 0x1423047e0
// Scaleform::GFx::GetGlyphShape<Scaleform::GFx::FontDataCompactedSwf>   gfx_fontresource.cpp:944
namespace f4m_1423047f0 {
// src: PDB 1.10.155 (class, member, method, parameter, enumerator and local names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& source) { *static_cast<T*>(place) = source; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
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

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        // plain data: the added elements need no construction
        void Resize(unsigned __int64 newSize) { this->ResizeNoConstruct(this, newSize); }

        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, Clear, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void Clear() { Data.Resize(0); }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, ValueAt): pages of 1 << PageShift elements
    template <class T, int PageShift, int PtrPoolIncrement, int Id>
    class ArrayPagedLH_POD
    {
    public:
        T ValueAt(unsigned __int64 index) const { return Pages[index >> PageShift][index & ((1 << PageShift) - 1)]; }

        uint8_t unknown000[0x8];
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        // src: PDB 1.10.155 (members, constructor)
        struct ShapePosInfo
        {
            ShapePosInfo(unsigned int position)
                : Pos(position), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };

        struct PathDataPackerTypes
        {
        };

        // src: PDB 1.10.155 (base, member, constructor, writers): appends packed path data to a byte array
        template <class Container>
        class PathDataEncoder : public PathDataPackerTypes
        {
        public:
            PathDataEncoder(Container& data) : Data(&data) {}

            unsigned int WriteUInt15(unsigned int value);

            // 6, 14, 22 or 30 bits: the low two bits of the first byte say how many bytes follow
            unsigned int WriteUInt30(unsigned int value)
            {
                if (value < (1 << 6))
                {
                    Data->PushBack((unsigned char)(value << 2));
                    return 1;
                }
                if (value < (1 << 14))
                {
                    Data->PushBack((unsigned char)((value << 2) | 1));
                    Data->PushBack((unsigned char)(value >> 6));
                    return 2;
                }
                if (value < (1 << 22))
                {
                    Data->PushBack((unsigned char)((value << 2) | 2));
                    Data->PushBack((unsigned char)(value >> 6));
                    Data->PushBack((unsigned char)(value >> 14));
                    return 3;
                }
                Data->PushBack((unsigned char)((value << 2) | 3));
                Data->PushBack((unsigned char)(value >> 6));
                Data->PushBack((unsigned char)(value >> 14));
                Data->PushBack((unsigned char)(value >> 22));
                return 4;
            }

            unsigned int WriteSInt30(int value);
            unsigned int WriteHLine(int x);
            unsigned int WriteVLine(int y);
            unsigned int WriteLine(int x, int y);
            unsigned int WriteQuad(int cx, int cy, int ax, int ay);

            // the code that ends a path
            unsigned int WriteEndPath()
            {
                Data->PushBack(15);
                return 1;
            }

            Container* Data;
        };

        // 7 or 15 bits: the low bit of the first byte says whether a second byte follows
        template <class Container>
        inline unsigned int PathDataEncoder<Container>::WriteUInt15(unsigned int value)
        {
            if (value < (1 << 7))
            {
                Data->PushBack((unsigned char)(value << 1));
                return 1;
            }
            Data->PushBack((unsigned char)((value << 1) | 1));
            Data->PushBack((unsigned char)(value >> 7));
            return 2;
        }

        // a signed value as 6, 14, 22 or 30 bits after a 2-bit width code
        template <class Container>
        unsigned int PathDataEncoder<Container>::WriteSInt30(int value)
        {
            if (value >= -32 && value <= 31)
            {
                Data->PushBack((unsigned char)(value << 2));
                return 1;
            }
            if (value >= -8192 && value <= 8191)
            {
                Data->PushBack((unsigned char)((value << 2) | 1));
                Data->PushBack((unsigned char)(value >> 6));
                return 2;
            }
            if (value >= -2097152 && value <= 2097151)
            {
                Data->PushBack((unsigned char)((value << 2) | 2));
                Data->PushBack((unsigned char)(value >> 6));
                Data->PushBack((unsigned char)(value >> 14));
                return 3;
            }
            Data->PushBack((unsigned char)((value << 2) | 3));
            Data->PushBack((unsigned char)(value >> 6));
            Data->PushBack((unsigned char)(value >> 14));
            Data->PushBack((unsigned char)(value >> 22));
            return 4;
        }

        // src: PDB 1.10.155 (members, constructor, methods): writes path records in the shape's units, positions
        // relative to the previous point
        template <class Container>
        class ShapeDataPackedEncoder
        {
        public:
            ShapeDataPackedEncoder(Container* container, float multiplier) : Encoder(*container), Multiplier(multiplier) {}

            void StartPath(ShapePosInfo* pos, ShapePathType type, unsigned int leftStyle, unsigned int rightStyle,
                           unsigned int strokeStyle, float startX, float startY)
            {
                Encoder.WriteUInt15(type);
                Encoder.WriteUInt30(leftStyle);
                Encoder.WriteUInt30(rightStyle);
                Encoder.WriteUInt30(strokeStyle);
                Encoder.WriteSInt30(pos->StartX = pos->LastX = int(startX * Multiplier));
                Encoder.WriteSInt30(pos->StartY = pos->LastY = int(startY * Multiplier));
            }

            void LineTo(ShapePosInfo* pos, float x, float y)
            {
                int stepX = int(x * Multiplier) - pos->LastX;
                int stepY = int(y * Multiplier) - pos->LastY;
                if (stepY == 0)
                    Encoder.WriteHLine(stepX);
                else if (stepX == 0)
                    Encoder.WriteVLine(stepY);
                else
                    Encoder.WriteLine(stepX, stepY);
                pos->LastX += stepX;
                pos->LastY += stepY;
            }

            void QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay)
            {
                int controlX = int(cx * Multiplier) - pos->LastX;
                int controlY = int(cy * Multiplier) - pos->LastY;
                int anchorX = int(ax * Multiplier) - pos->LastX;
                int anchorY = int(ay * Multiplier) - pos->LastY;
                Encoder.WriteQuad(controlX, controlY, anchorX, anchorY);
                pos->LastX += anchorX;
                pos->LastY += anchorY;
            }

            // a closing line back to the start, when the path does not end there
            void ClosePath(ShapePosInfo* pos)
            {
                if (pos->LastX != pos->StartX || pos->LastY != pos->StartY)
                {
                    int stepX = pos->StartX - pos->LastX;
                    int stepY = pos->StartY - pos->LastY;
                    if (stepY == 0)
                        Encoder.WriteHLine(stepX);
                    else if (stepX == 0)
                        Encoder.WriteVLine(stepY);
                    else
                        Encoder.WriteLine(stepX, stepY);
                    pos->LastX += stepX;
                    pos->LastY += stepY;
                }
            }

            void EndPath() { Encoder.WriteEndPath(); }

            PathDataEncoder<Container> Encoder;
            float Multiplier;
        };

        // src: PDB 1.10.155 (slots 0 and 1)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;

            uint8_t unknown008[0x8];
        };

        // src: PDB 1.10.155 (base, members, methods): each edit builds an encoder over the container
        template <class Container>
        class ShapeDataPacked : public ShapeDataInterface
        {
        public:
            void StartPath(ShapePosInfo* pos, ShapePathType type, unsigned int leftStyle, unsigned int rightStyle,
                           unsigned int strokeStyle, float startX, float startY)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.StartPath(pos, type, leftStyle, rightStyle, strokeStyle, startX, startY);
            }

            void LineTo(ShapePosInfo* pos, float x, float y)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.LineTo(pos, x, y);
            }

            void QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.QuadTo(pos, cx, cy, ax, ay);
            }

            void ClosePath(ShapePosInfo* pos)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.ClosePath(pos);
            }

            void EndPath()
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.EndPath();
            }

            void EndShape();

            Container* pContainer;
            uint8_t unknown018[0x10];
            unsigned int StartingPos;
            float Multiplier;
            uint8_t unknown030[0x30];
        };

        // src: PDB 1.10.155 (base, members, Clear, IsEmpty): a glyph's outline in its own byte array
        class GlyphShape : public ShapeDataPacked<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >
        {
        public:
            void Clear() { Data.Clear(); }
            virtual bool IsEmpty() const;

            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Data;
            unsigned int HintedSize;
            uint8_t unknown07c[0x14];
        };

        // src: PDB 1.10.155 (slot 0)
        class Font
        {
        public:
            virtual ~Font();

            uint8_t unknown008[0x30];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (enumerators)
        struct PathDataTypes
        {
            enum EdgeType
            {
                Edge_HLine = 0,
                Edge_VLine = 1,
                Edge_Line = 2,
                Edge_Quad = 3
            };
        };

        // src: PDB 1.10.155 (base, members, constructor, ReadRawEdge, ReadEdge)
        template <class Container>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            PathDataDecoder(const Container& data) : Data(&data) {}

            // four bytes, low byte first
            unsigned int ReadUInt32fixlen(unsigned int pos) const
            {
                return Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8) | (Data->ValueAt(pos + 2) << 16) |
                       (Data->ValueAt(pos + 3) << 24);
            }

            unsigned int ReadSInt15(unsigned int pos, int* value) const;
            unsigned int ReadUInt15(unsigned int pos, unsigned int* value) const;
            unsigned int ReadUInt30(unsigned int pos, unsigned int* value) const;

            // the edge's bytes as stored: the low 4 bits of the first byte are its code, which gives the byte count
            unsigned int ReadRawEdge(unsigned int pos, unsigned char* raw) const
            {
                *raw = Data->ValueAt(pos++);
                unsigned int extra = Sizes[*raw & 0xF];
                unsigned int i;
                ++raw;
                for (i = 0; i < extra; i++)
                    *raw++ = Data->ValueAt(pos++);
                return extra + 1;
            }

            unsigned int ReadEdge(unsigned int pos, int* edge) const;

            const Container* Data;
            static const unsigned char Sizes[16];
        };

        // 7 or 15 bits, signed: the low bit of the first byte says whether a second byte follows
        template <class Container>
        inline unsigned int PathDataDecoder<Container>::ReadSInt15(unsigned int pos, int* value) const
        {
            int first = (signed char)Data->ValueAt(pos);
            if ((first & 1) == 0)
            {
                *value = first >> 1;
                return 1;
            }
            first = (first >> 1) & 0x7F;
            *value = first | ((signed char)Data->ValueAt(pos + 1) << 7);
            return 2;
        }

        // 7 or 15 bits, unsigned, in the same layout
        template <class Container>
        inline unsigned int PathDataDecoder<Container>::ReadUInt15(unsigned int pos, unsigned int* value) const
        {
            unsigned int first = (unsigned char)Data->ValueAt(pos);
            if ((first & 1) == 0)
            {
                *value = first >> 1;
                return 1;
            }
            first = first >> 1;
            *value = first | ((unsigned char)Data->ValueAt(pos + 1) << 7);
            return 2;
        }

        // 6, 14, 22 or 30 bits: the low two bits of the first byte say how many bytes follow
        template <class Container>
        unsigned int PathDataDecoder<Container>::ReadUInt30(unsigned int pos, unsigned int* value) const
        {
            unsigned int bits = (unsigned char)Data->ValueAt(pos);
            switch (bits & 3)
            {
            case 0:
                *value = bits >> 2;
                return 1;
            case 1:
                bits = bits >> 2;
                *value = bits | (Data->ValueAt(pos + 1) << 6);
                return 2;
            case 2:
                bits = bits >> 2;
                bits = bits | (Data->ValueAt(pos + 1) << 6);
                *value = bits | (Data->ValueAt(pos + 2) << 14);
                return 3;
            }
            bits = bits >> 2;
            bits = bits | (Data->ValueAt(pos + 1) << 6);
            bits = bits | (Data->ValueAt(pos + 2) << 14);
            *value = bits | (Data->ValueAt(pos + 3) << 22);
            return 4;
        }

        // src: PDB 1.10.155 (Sizes): the bytes that follow the first one, by edge code
        template <class Container>
        const unsigned char PathDataDecoder<Container>::Sizes[16] = {1, 2, 1, 2, 1, 2, 3, 4, 2, 3, 4, 5, 6, 7, 8, 9};

        // An edge as its kind and relative coordinates: codes 0-1 horizontal (12 or 20 bits), 2-3 vertical, 4-7 lines
        // (6, 10, 14 or 18 bits per value), 8-15 quadratic curves (5 to 19 bits per value). The value's top part is
        // read signed. Returns the bytes read.
        template <class Container>
        unsigned int PathDataDecoder<Container>::ReadEdge(unsigned int pos, int* edge) const
        {
            unsigned char raw[10];
            unsigned int length = ReadRawEdge(pos, raw);

            switch (raw[0] & 0xF)
            {
            case 0:
                edge[0] = Edge_HLine;
                edge[1] = int(raw[0] >> 4) | ((signed char)raw[1] << 4);
                break;
            case 1:
                edge[0] = Edge_HLine;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)raw[2] << 12);
                break;
            case 2:
                edge[0] = Edge_VLine;
                edge[1] = int(raw[0] >> 4) | ((signed char)raw[1] << 4);
                break;
            case 3:
                edge[0] = Edge_VLine;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)raw[2] << 12);
                break;
            case 4:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 6) >> 2);
                edge[2] = (signed char)raw[1] >> 2;
                break;
            case 5:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 2) << 2);
                edge[2] = int(raw[1] >> 6) | ((signed char)raw[2] << 2);
                break;
            case 6:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 6) << 6);
                edge[2] = int(raw[2] >> 2) | ((signed char)raw[3] << 6);
                break;
            case 7:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 2) << 10);
                edge[2] = int(raw[2] >> 6) | int(raw[3] << 2) | ((signed char)raw[4] << 10);
                break;
            case 8:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 7) >> 3);
                edge[2] = (signed char)(raw[1] << 2) >> 3;
                edge[3] = int(raw[1] >> 6) | ((signed char)(raw[2] << 5) >> 3);
                edge[4] = (signed char)raw[2] >> 3;
                break;
            case 9:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 5) >> 1);
                edge[2] = int(raw[1] >> 3) | ((signed char)(raw[2] << 6) >> 1);
                edge[3] = int(raw[2] >> 2) | ((signed char)(raw[3] << 7) >> 1);
                edge[4] = (signed char)raw[3] >> 1;
                break;
            case 10:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 3) << 1);
                edge[2] = int(raw[1] >> 5) | ((signed char)(raw[2] << 2) << 1);
                edge[3] = int(raw[2] >> 6) | ((signed char)(raw[3] << 1) << 1);
                edge[4] = int(raw[3] >> 7) | ((signed char)raw[4] << 1);
                break;
            case 11:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 1) << 3);
                edge[2] = int(raw[1] >> 7) | int(raw[2] << 1) | ((signed char)(raw[3] << 6) << 3);
                edge[3] = int(raw[3] >> 2) | ((signed char)(raw[4] << 3) << 3);
                edge[4] = int(raw[4] >> 5) | ((signed char)raw[5] << 3);
                break;
            case 12:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 7) << 5);
                edge[2] = int(raw[2] >> 1) | ((signed char)(raw[3] << 2) << 5);
                edge[3] = int(raw[3] >> 6) | int(raw[4] << 2) | ((signed char)(raw[5] << 5) << 5);
                edge[4] = int(raw[5] >> 3) | ((signed char)raw[6] << 5);
                break;
            case 13:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 5) << 7);
                edge[2] = int(raw[2] >> 3) | int(raw[3] << 5) | ((signed char)(raw[4] << 6) << 7);
                edge[3] = int(raw[4] >> 2) | int(raw[5] << 6) | ((signed char)(raw[6] << 7) << 7);
                edge[4] = int(raw[6] >> 1) | ((signed char)raw[7] << 7);
                break;
            case 14:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 3) << 9);
                edge[2] = int(raw[2] >> 5) | int(raw[3] << 3) | ((signed char)(raw[4] << 2) << 9);
                edge[3] = int(raw[4] >> 6) | int(raw[5] << 2) | ((signed char)(raw[6] << 1) << 9);
                edge[4] = int(raw[6] >> 7) | int(raw[7] << 1) | ((signed char)raw[8] << 9);
                break;
            case 15:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 1) << 11);
                edge[2] = int(raw[2] >> 7) | int(raw[3] << 1) | int(raw[4] << 9) | ((signed char)(raw[5] << 6) << 11);
                edge[3] = int(raw[5] >> 2) | int(raw[6] << 6) | ((signed char)(raw[7] << 3) << 11);
                edge[4] = int(raw[7] >> 5) | int(raw[8] << 3) | ((signed char)raw[9] << 11);
                break;
            }
            return length;
        }

        // src: PDB 1.10.155 (members, methods): walks a glyph's contours and their edges; edges come out with
        // absolute coordinates, horizontal and vertical lines as plain lines
        template <class Container>
        class GlyphPathIterator
        {
        public:
            GlyphPathIterator(const Container& data) : Data(data) {}

            // the glyph's bounds, as four signed 15-bit values
            void ReadBounds(unsigned int pos)
            {
                int value;
                Pos = pos;
                Pos += Data.ReadSInt15(Pos, &value);
                XMin = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                YMin = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                XMax = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                YMax = (short)value;
            }

            // the bounds, the contour count and the first contour's header
            void StartGlyph(unsigned int pos)
            {
                ReadBounds(pos);
                Pos += Data.ReadUInt15(Pos, &NumContours);
                readPathHeader();
            }

            bool IsFinished() const { return NumContours == 0; }
            void AdvancePath()
            {
                --NumContours;
                readPathHeader();
            }

            int GetMoveX() const { return MoveX; }
            int GetMoveY() const { return MoveY; }

            bool IsPathFinished() const { return NumEdges == 0; }

            void ReadEdge(int* edge)
            {
                EdgePos += Data.ReadEdge(EdgePos, edge);
                switch (edge[0])
                {
                case PathDataTypes::Edge_HLine:
                    MoveX += edge[1];
                    edge[0] = PathDataTypes::Edge_Line;
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_VLine:
                    MoveY += edge[1];
                    edge[0] = PathDataTypes::Edge_Line;
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_Line:
                    MoveX += edge[1];
                    MoveY += edge[2];
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_Quad:
                    MoveX += edge[1];
                    MoveY += edge[2];
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    MoveX += edge[3];
                    MoveY += edge[4];
                    edge[3] = MoveX;
                    edge[4] = MoveY;
                    break;
                }
                if (NumEdges)
                    --NumEdges;

                // a contour stored elsewhere (shared) returns to where the headers continue
                if (NumEdges == 0 && JumpToPos)
                    Pos = EdgePos;
            }

        private:
            void readPathHeader();

            PathDataDecoder<Container> Data;
            unsigned int Pos;
            short XMin;
            short YMin;
            short XMax;
            short YMax;
            int MoveX;
            int MoveY;
            unsigned int NumContours;
            unsigned int NumEdges;
            unsigned int EdgePos;
            bool JumpToPos;
        };

        // A contour's header: its start point and its edge count. An odd stored count is the position of a contour
        // stored elsewhere (shared), whose own count is read there; the edges are then read from that position.
        template <class Container>
        void GlyphPathIterator<Container>::readPathHeader()
        {
            if (NumContours)
            {
                Pos += Data.ReadSInt15(Pos, &MoveX);
                Pos += Data.ReadSInt15(Pos, &MoveY);
                Pos += Data.ReadUInt30(Pos, &NumEdges);

                EdgePos = Pos;
                JumpToPos = true;
                if (NumEdges & 1)
                {
                    EdgePos = NumEdges >> 1;
                    EdgePos += Data.ReadUInt30(EdgePos, &NumEdges);
                    JumpToPos = false;
                }
                NumEdges >>= 1;
            }
        }

        // src: PDB 1.10.155 (members, methods)
        template <class Container>
        class CompactedFont
        {
        public:
            unsigned int GetNumGlyphs() const { return NumGlyphs; }
            unsigned int GetNominalSize() const { return NominalSize; }
            void GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<Container>* glyph) const;

            uint8_t unknown000[0x10];

        private:
            // each glyph's entry in the info table is 8 bytes: code, advance, then its data position
            unsigned int getGlyphPos(unsigned int glyphIndex) const
            {
                return Decoder.ReadUInt32fixlen(GlyphInfoTablePos + glyphIndex * 8 + 4);
            }

        public:
            const PathDataDecoder<Container> Decoder;
            unsigned int NumGlyphs;
            unsigned int GlyphInfoTablePos;
            uint8_t unknown020[0x24];
            unsigned int NominalSize;
            uint8_t unknown048[0x10];
        };

        template <class Container>
        void CompactedFont<Container>::GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<Container>* glyph) const
        {
            glyph->StartGlyph(getGlyphPos(glyphIndex));
        }

        // src: PDB 1.10.155 (base, members, GetContainer, GetCompactedFont)
        class FontDataCompactedSwf : public Render::Font
        {
        public:
            const ArrayPagedLH_POD<unsigned char, 12, 256, 261>& GetContainer() const { return Container; }
            const CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >& GetCompactedFont() const
            {
                return CompactedFontValue;
            }

            ArrayPagedLH_POD<unsigned char, 12, 256, 261> Container;
            CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > CompactedFontValue;
        };

        // src: PDB 1.10.155 (member, constructor): glyph coordinates are stored for a nominal size and scaled to a
        // 1024-unit em
        struct Normalizer
        {
            Normalizer(unsigned int nominalSize) : NominalSize(nominalSize) {}

            template <class T>
            T Scale(T value) const
            {
                return value * T(1024) / T(NominalSize);
            }

            unsigned int NominalSize;
        };
    }
}

using namespace Scaleform;
using namespace Scaleform::Render;
using namespace Scaleform::GFx;

// GetGlyphShape<FontDataCompactedSwf> (src: PDB 1.10.155 function name; a file-static template, not in the shared map)
// Rebuilds a glyph's outline from the compacted font into the shape, scaled to the 1024-unit em; returns false for a
// glyph index out of range or a glyph without contours.
bool Scaleform_GFx_GetGlyphShape_2(const FontDataCompactedSwf& font, unsigned int glyphIndex, GlyphShape* shape)
{
    if (glyphIndex >= font.GetCompactedFont().GetNumGlyphs())
        return false;

    GlyphPathIterator<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > glyph(font.GetContainer());
    font.GetCompactedFont().GetGlyphShape(glyphIndex, &glyph);
    Normalizer normalizer(font.GetCompactedFont().GetNominalSize());

    ShapePosInfo position(0);

    shape->Clear();
    while (!glyph.IsFinished())
    {
        shape->StartPath(&position, Shape_NewPath, 1, 0, 0, normalizer.Scale((float)glyph.GetMoveX()),
                         (float)normalizer.Scale(glyph.GetMoveY()));

        int edge[5];
        bool hasEdges = false;
        while (!glyph.IsPathFinished())
        {
            glyph.ReadEdge(edge);
            if (edge[0] == PathDataTypes::Edge_Line)
            {
                shape->LineTo(&position, normalizer.Scale((float)edge[1]), normalizer.Scale((float)edge[2]));
                hasEdges = true;
            }
            else
            {
                shape->QuadTo(&position, normalizer.Scale((float)edge[1]), normalizer.Scale((float)edge[2]),
                              normalizer.Scale((float)edge[3]), normalizer.Scale((float)edge[4]));
                hasEdges = true;
            }
        }

        if (hasEdges)
        {
            shape->ClosePath(&position);
            shape->EndPath();
        }
        glyph.AdvancePath();
    }

    if (!shape->IsEmpty())
    {
        shape->EndShape();
        return true;
    }
    return false;
}
}   // namespace f4m_1423047f0

// @f4 0x142304da0
// Scaleform::Alg::QuickSort<Scaleform::Array<Scaleform::GFx::`anonymous namespace'::Range,2,Scaleform::ArrayDefaultPolicy>,Scaleform::GFx::`anonymous namespace'::RangeLess>   sf_alg.h:401
namespace f4m_142304db0 {
// The caller's mode, passed as a small value type.  src: reasoned name
struct Mode {
    uint8_t m_uMode;   // +0x00
};

// Runs the operation on the object's payload.  src: traced callee
extern "C" void Scaleform_Alg_QuickSortSliced(void* self, uint32_t uFlags, void* pPayload,
                              uint32_t uMode);

// The object holding the payload.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x08];
    void* m_pPayload8;   // +0x08
};

// Runs the operation with the default flags and the caller's mode.
// src: reasoned name
void Scaleform_Alg_QuickSort(Self* self, Mode mode)
{
    Scaleform_Alg_QuickSortSliced(self, 0, self->m_pPayload8, mode.m_uMode);
}
}   // namespace f4m_142304db0

// @f4 0x142305020
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashN   sf_hash.h:263
namespace f4m_142305030 {
struct Resource;
extern void GFx_Resource_AddRef(Resource*);
extern void GFx_Resource_Release(Resource*);
struct ResourcePtr {
    int kind;
    Resource* resource;
    void Assign(const ResourcePtr& other) {
        if (!other.kind && other.resource) GFx_Resource_AddRef(other.resource);
        if (!kind && resource) GFx_Resource_Release(resource);
        kind = other.kind;
        resource = other.resource;
    }
};
struct NodeRef { const unsigned* id; const ResourcePtr* value; };
struct Entry { intptr_t next; size_t bucket; unsigned id; ResourcePtr value; };
struct Table { size_t count, mask; Entry entries[1]; };
struct HashSet {
    Table* table;
    intptr_t Find(const NodeRef& key, size_t hash) const {
        if (table) {
            size_t bucket = table->mask & hash;
            intptr_t index = bucket;
            const Entry* entry = &table->entries[index];
            if (entry->next != -2 && entry->bucket == bucket) {
                for (;;) {
                    if (entry->bucket == bucket && entry->id == *key.id) return index;
                    index = entry->next;
                    if (index == -1) break;
                    entry = &table->entries[index];
                }
            }
        }
        return -1;
    }
};
extern void Scaleform_HashSetBase_add(HashSet*, void*, const NodeRef&, size_t);
// src: PC_PDB_2019 0x142305030
void Scaleform_HashSetBase_Set(HashSet* set, void* memory, const NodeRef& key) {
    
    size_t size = sizeof(*key.id);
    size_t hash = 5381;
    do {
        hash = hash * 65599 + reinterpret_cast<const unsigned char*>(key.id)[--size];
    } while (size);
    intptr_t index = set->Find(key, hash);
    if (index >= 0) {
        Entry& entry = set->table->entries[index];
        entry.id = *key.id;
        entry.value.Assign(*key.value);
    } else {
        Scaleform_HashSetBase_add(set, memory, key, hash);
    }
}
}   // namespace f4m_142305030

// @f4 0x142305160
// Scaleform::HashSetBase<Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short> >,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned sh   sf_hash.h:741
namespace f4m_142305170 {
namespace Scaleform {

template <class T> class IdentityHash {};
template <class T, class U, class H> struct HashNode {
    T first;
    U second;
    HashNode() {}
    HashNode(const HashNode& o) : first(o.first), second(o.second) {}
    struct NodeHashF {};
    struct NodeAltHashF {};
};
template <class T, int Stat> struct AllocatorLH {};

typedef HashNode<unsigned short, unsigned short, IdentityHash<unsigned short> > FontNode;

template <class C, class HashF> class HashsetNodeEntry {
public:
    __int64 NextInChain;
    C Value;
    HashsetNodeEntry(const C& key, __int64 next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 mask) const { return Value.first & mask; }
};

template <class C, class HF, class AF, class A, class E> class HashSetBase {
public:
    struct TableType {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };
    TableType* pTable;

    E& entryAt(unsigned __int64 i) const { return reinterpret_cast<E*>(pTable + 1)[i]; }
private:
    void setRawCapacity(void* pheapAddr, unsigned __int64 newSize);
public:
    template <class CRef> void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);
};

typedef HashSetBase<FontNode, FontNode::NodeHashF, FontNode::NodeAltHashF, AllocatorLH<unsigned short, 261>,
                    HashsetNodeEntry<FontNode, FontNode::NodeHashF> >
    FontHashSet;

} // namespace Scaleform

using namespace Scaleform;

// src: PC_PDB_2019 0x142305170
template <>
template <>
void FontHashSet::add<FontNode>(void* pmemAddr, const FontNode& key, unsigned __int64 hashValue)
{
    if (pTable == 0)
        setRawCapacity(pmemAddr, 8);
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
        setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);

    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    unsigned __int64 index = hashValue;
    HashsetNodeEntry<FontNode, FontNode::NodeHashF>* natural = &entryAt(index);
    if (natural->IsEmpty()) {
        new (natural) HashsetNodeEntry<FontNode, FontNode::NodeHashF>(key, -1);
    } else {
        unsigned __int64 blank = index;
        do {
            blank = (blank + 1) & pTable->SizeMask;
        } while (!entryAt(blank).IsEmpty());
        HashsetNodeEntry<FontNode, FontNode::NodeHashF>* blankEntry = &entryAt(blank);
        if (natural->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) HashsetNodeEntry<FontNode, FontNode::NodeHashF>(*natural);
            natural->Value = key;
            natural->NextInChain = blank;
        } else {
            unsigned __int64 collided = natural->GetCachedHash(pTable->SizeMask);
            HashsetNodeEntry<FontNode, FontNode::NodeHashF>* prev = &entryAt(collided);
            while (prev->NextInChain != (__int64)index)
                prev = &entryAt(prev->NextInChain);
            new (blankEntry) HashsetNodeEntry<FontNode, FontNode::NodeHashF>(*natural);
            prev->NextInChain = blank;
            natural->Value = key;
            natural->NextInChain = -1;
        }
    }
}
}   // namespace f4m_142305170

// @f4 0x1423052c0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair,float,Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> >,Scaleform::HashNode<Scaleform::GFx::FontData::K   sf_hash.h:741
namespace f4m_1423052d0 {
// src: PC_PDB_2019 0x1423052d0
// Scaleform/GFx/GFx_FontResource.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();
    void CheckExpand(void* pheapAddr);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
    namespace GFx
    {
        class FontData
        {
        public:
            struct KerningPair
            {
                unsigned short Char1;
                unsigned short Char2;
            };
        };
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair, float, Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::FontData::KerningPair, 261>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
template <>
void HashSetType::add<NodeType>(void* pmemAddr, const NodeType& key, Scaleform::UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    Scaleform::SPInt index = hashValue;
    EntryType* naturalEntry = &(E(index));

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) EntryType(key, -1);
    }
    else
    {
        Scaleform::SPInt blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryType* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == (Scaleform::UPInt)index)
        {
            ::new (blankEntry) EntryType(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                EntryType* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) EntryType(*naturalEntry);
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
}   // namespace f4m_1423052d0

// @f4 0x1423055b0
// Scaleform::HashSetBase<Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short> >,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned sh   sf_hash.h:741
namespace f4m_1423055c0 {
// src: PC_PDB_2019 0x1423055c0
// Scaleform/GFx/GFx_FontResource.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();
    void CheckExpand(void* pheapAddr);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

typedef Scaleform::HashNode<unsigned short, unsigned short, Scaleform::IdentityHash<unsigned short> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<unsigned short, 261>,
                               Scaleform::HashsetNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;
typedef NodeType::NodeRef KeyType;

template <>
inline void HashSetType::CheckExpand(void* pmemAddr)
{
    if (pTable == 0)
    {
        setRawCapacity(pmemAddr, 8);
    }
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
    {
        setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
    }
}

template <>
template <>
void HashSetType::add<KeyType>(void* pmemAddr, const KeyType& key, Scaleform::UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    Scaleform::SPInt index = hashValue;
    EntryType* naturalEntry = &(E(index));

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) EntryType(key, -1);
    }
    else
    {
        Scaleform::SPInt blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryType* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == (Scaleform::UPInt)index)
        {
            ::new (blankEntry) EntryType(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                EntryType* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) EntryType(*naturalEntry);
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
}   // namespace f4m_1423055c0

// @f4 0x142305750
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair,float,Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> >,Scaleform::HashNode<Scaleform::GFx::FontData::K   sf_hash.h:741
namespace f4m_142305760 {
// src: PC_PDB_2019 0x142305760
// Scaleform::HashSetBase<HashNode<FontData::KerningPair, float, FixedSizeHash<KerningPair> >, ...>::add<NodeRef>

namespace Scaleform
{
namespace GFx
{
struct KerningPair
{
    uint16_t Char1;
    uint16_t Char2;
};
}

struct KerningNode
{
    GFx::KerningPair First;
    float Second;

    struct NodeRef
    {
        const GFx::KerningPair* pFirst;
        const float* pSecond;
    };

    KerningNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    KerningNode(const KerningNode& src) : First(src.First), Second(src.Second) {}
    KerningNode& operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
        return *this;
    }
};

struct KerningEntry
{
    intptr_t NextInChain;
    size_t HashValue;
    KerningNode Value;

    KerningEntry(const KerningNode::NodeRef& key, intptr_t next) : NextInChain(next), Value(key) {}
    KerningEntry(const KerningEntry& entry)
        : NextInChain(entry.NextInChain), HashValue(entry.HashValue), Value(entry.Value)
    {
    }

    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t) const { return HashValue; }
    void SetCachedHash(size_t hashValue) { HashValue = hashValue; }
};

struct KerningTable
{
    size_t EntryCount;
    size_t SizeMask;
};

struct KerningHashSet
{
    KerningTable* pTable;

    KerningEntry& E(size_t index)
    {
        return reinterpret_cast<KerningEntry*>(pTable + 1)[index];
    }

    void Scaleform_HashSetBase_setRawCapacity(void* pheapAddr, size_t newSize); // setRawCapacity

    void CheckExpand(void* pmemAddr)
    {
        if (pTable == 0)
            Scaleform_HashSetBase_setRawCapacity(pmemAddr, 8);
        else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
            Scaleform_HashSetBase_setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
    }

    void Scaleform_HashSetBase_add_2(void* pmemAddr, const KerningNode::NodeRef& key, size_t hashValue);
};

void KerningHashSet::Scaleform_HashSetBase_add_2(void* pmemAddr, const KerningNode::NodeRef& key, size_t hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    intptr_t index = hashValue;
    KerningEntry* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) KerningEntry(key, -1);
    }
    else
    {
        intptr_t blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        KerningEntry* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == static_cast<size_t>(index))
        {
            ::new (blankEntry) KerningEntry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            intptr_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                KerningEntry* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) KerningEntry(*naturalEntry);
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
}
}   // namespace f4m_142305760

// @f4 0x142305b20
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair,float,Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> >,Scaleform::HashNode<Scaleform::GFx::FontData::K   sf_hash.h:690
namespace f4m_142305b30 {
namespace Scaleform {
inline size_t SDBM_Hash(const void* data_in, size_t size, size_t seed = 5381) {
    const uint8_t* data = (const uint8_t*)data_in;
    size_t h = seed;
    while (size > 0) {
        size--;
        h = (h << 16) + (h << 6) - h + (size_t)data[size];
    }
    return h;
}
template <class C> class FixedSizeHash {
public:
    size_t operator()(const C& data) const { return SDBM_Hash(&data, sizeof(C)); }
};
template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {};
    struct NodeAltHashF {
        template <class K> size_t operator()(const K& key) const { return HashF()(key); }
    };
    template <class K> bool operator==(const K& key) const { return First == key; }
};
template <class C, int SID> struct AllocatorLH {};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t) const { return HashValue; }
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
private:
    template <class K> intptr_t findIndexAlt(const K& key) const;
    template <class K> intptr_t findIndexCore(const K& key, size_t hashValue) const {
        size_t index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != index)
            return -1;
        for (;;) {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                return index;
            index = e->NextInChain;
            if (index == (size_t)-1)
                break;
            e = &E(index);
        }
        return -1;
    }
    const Entry& E(size_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
    TableType* pTable;
};
namespace GFx {
class FontData {
public:
    struct KerningPair {
        uint16_t Char0, Char1;
        bool operator==(const KerningPair& k) const { return Char0 == k.Char0 && Char1 == k.Char1; }
    };
};
}
}

using namespace Scaleform;
typedef GFx::FontData::KerningPair KPair;
typedef HashNode<KPair, float, FixedSizeHash<KPair> > KNode;
typedef HashSetBase<KNode, KNode::NodeHashF, KNode::NodeAltHashF, AllocatorLH<KPair, 261>, HashsetCachedNodeEntry<KNode, KNode::NodeHashF> > KHash;

// src: PC_PDB_2019 0x142305b30
template <>
template <>
intptr_t KHash::findIndexAlt<KPair>(const KPair& key) const {
    if (pTable == 0)
        return -1;
    size_t hashValue = KNode::NodeAltHashF()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}   // namespace f4m_142305b30

// @f4 0x142305bc0
// Scaleform::HashSetBase<Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short> >,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned sh   sf_hash.h:700
namespace f4m_142305bd0 {
uint64_t Scaleform_HashSetBase_findIndexCore(int64_t *argument1,uint16_t *argument2,uint64_t argument3)
{
  int64_t value1;
  uint64_t *value2;
  uint64_t value3;

  value1 = *argument1;
  value3 = argument3;
  value2 = (uint64_t *)((argument3 + 1) * 0x10 + value1);
  if ((*value2 != 0xfffffffffffffffe) &&
     (((uint64_t)(uint16_t)value2[1] & *(uint64_t *)(value1 + 8)) == argument3)) {
    while( true ) {
      if ((((uint64_t)(uint16_t)value2[1] & *(uint64_t *)(value1 + 8)) == argument3) &&
         ((uint16_t)value2[1] == *argument2)) {
        return value3;
      }
      value3 = *value2;
      if (value3 == 0xffffffffffffffff) break;
      value2 = (uint64_t *)((value3 + 1) * 0x10 + value1);
    }
  }
  return 0xffffffffffffffff;
}
}   // namespace f4m_142305bd0

// @f4 0x142306180
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::HashNode<Scaleform::GFx::ResourceId,Sc   sf_hash.h:1147
namespace f4m_142306190 {
uint64_t GFx_Resource_AddRef(uint64_t);

uint64_t Scaleform_HashNode_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value5;
    if (value3 != 0) {
        return arg1;
    }
    if (value5 == 0) {
        return arg1;
    }
    GFx_Resource_AddRef(value5);
    return arg1;
}
}   // namespace f4m_142306190

// @f4 0x1423061c0
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::HashNode<Scaleform::GFx::ResourceId,Sc   sf_hash.h:1148
namespace f4m_1423061d0 {
uint64_t GFx_Resource_AddRef(uint64_t, uint32_t, uint32_t);

uint64_t Scaleform_HashNode_ctor_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1);
    *reinterpret_cast<uint32_t*>(arg1) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value7;
    if (value5 != 0) {
        return arg1;
    }
    if (value7 == 0) {
        return arg1;
    }
    GFx_Resource_AddRef(value7, value5, value2);
    return arg1;
}
}   // namespace f4m_1423061d0

// @f4 0x1423062b0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scale   sf_hash.h:1234
namespace f4m_1423062c0 {
uint64_t GFx_Resource_AddRef(uint64_t);

uint64_t Scaleform_HashsetCachedNodeEntry_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg3;
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value6;
    if (value4 != 0) {
        return arg1;
    }
    if (value6 == 0) {
        return arg1;
    }
    GFx_Resource_AddRef(value6);
    return arg1;
}
}   // namespace f4m_1423062c0

// @f4 0x1423062f0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scale   sf_hash.h:1236
namespace f4m_142306300 {
uint64_t GFx_Resource_AddRef(uint64_t, uint32_t, uint32_t);

uint64_t Scaleform_HashsetCachedNodeEntry_ctor_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg3;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value6;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value8;
    if (value6 != 0) {
        return arg1;
    }
    if (value8 == 0) {
        return arg1;
    }
    GFx_Resource_AddRef(value8, value6, value3);
    return arg1;
}
}   // namespace f4m_142306300

// @f4 0x142306330
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scale   sf_hash.h:1232
namespace f4m_142306340 {
uint64_t GFx_Resource_AddRef(uint64_t);

uint64_t Scaleform_HashsetCachedNodeEntry_ctor_3(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value7;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value9;
    if (value7 != 0) {
        return arg1;
    }
    if (value9 == 0) {
        return arg1;
    }
    GFx_Resource_AddRef(value9);
    return arg1;
}
}   // namespace f4m_142306340

// @f4 0x142306410
// Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>::Ptr<Scaleform::GFx::ShapeDataBase>   sf_refcount.h:402
namespace f4m_142306420 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142306420

// @f4 0x142306530
// Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>::ResourcePtr<Scaleform::GFx::ImageResource>   gfx_resourcehandle.h:147
namespace f4m_142306540 {
uint64_t GFx_Resource_AddRef(uint64_t);

uint64_t GFx_ResourcePtr_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    if (value1 != 0) {
        return arg1;
    }
    if (value3 == 0) {
        return arg1;
    }
    GFx_Resource_AddRef(value3);
    return arg1;
}
}   // namespace f4m_142306540

// @f4 0x142306560
// Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>::ResourcePtr<Scaleform::GFx::ImageResource>   gfx_resourcehandle.h:146
namespace f4m_142306570 {
uint64_t GFx_Resource_AddRef(uint64_t);

uint64_t GFx_ResourcePtr_ctor_2(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    if (arg2 == 0) {
        return arg1;
    }
    GFx_Resource_AddRef(arg2);
    return arg1;
}
}   // namespace f4m_142306570

// @f4 0x1423067c0
// Scaleform::GFx::FontData::FontData   gfx_fontresource.cpp:200
namespace f4m_1423067d0 {
extern void* DAT_142ee9950;
extern void* DAT_142ee9a30;

namespace Scaleform {

// src: PC_PDB_2019 Scaleform::RefCountImplCore
class RefCountImplCore {
public:
    RefCountImplCore() { WriteNoFence(&RefCount, 1); }
    virtual ~RefCountImplCore() {}

    long RefCount;
};

namespace Render {

// src: PC_PDB_2019 Scaleform::Render::Font
class Font {
public:
    Font() : Ascent(0), Descent(0), Leading(0), Flags(0), LowerCaseTop(0), UpperCaseTop(0)
    {
        *reinterpret_cast<void**>(this) = &DAT_142ee9950;
        ReadPointerNoFence(&hRef.pManager);
        WritePointerNoFence(&hRef.pManager, 0);
        ReadPointerNoFence(&hRef.pManager);
        hRef.pData = 0;
    }

    RefCountImplCore RefCountBase;
    float Ascent;
    float Descent;
    float Leading;
    unsigned Flags;
    short LowerCaseTop;
    short UpperCaseTop;
    struct {
        void* pManager;
        void* pData;
    } hRef;
};

}

// src: symbol map
template <class T>
class Ptr {
public:
    Ptr() : pObject(0) {}

    T* pObject;
};

// src: symbol map
template <class T>
class ArrayLH {
public:
    ArrayLH() : Data(0), Size(0), Capacity(0) {}

    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

// src: symbol map
template <class T>
class HashLH {
public:
    HashLH() : pTable(0) {}

    T* pTable;
};

namespace GFx {

// Installs the table of the finished font data object before its own members are built.
class FontDataTable_1423067d0 : public Render::Font {
public:
    FontDataTable_1423067d0() { *reinterpret_cast<void**>(this) = &DAT_142ee9a30; }
};

// src: PC_PDB_2019 Scaleform::GFx::FontData
class FontData : public FontDataTable_1423067d0 {
public:
    FontData();

    char* Name;
    Ptr<void> pTGData;
    ArrayLH<void*> Glyphs;
    HashLH<void> CodeTable;
    ArrayLH<int> AdvanceTable;
    HashLH<float> KerningPairs;
};

// src: PC_PDB_2019 0x1423067d0
FontData::FontData() : Name(0)
{
}

}
}
}   // namespace f4m_1423067d0

// @f4 0x142306840
// Scaleform::GFx::FontDataBound::FontDataBound   gfx_fontresource.cpp:1594
namespace f4m_142306850 {
// src: PC_PDB_2019 0x142306850
// Scaleform::GFx::FontDataBound::FontDataBound(Render::Font* pfont, ResourceBinding* pbinding)
// (Scaleform/GFx/GFx_FontResource.cpp): a font bound to a resource binding; it copies the font's metrics,
// keeps the font, and makes its own copy of the font's texture glyph data whose textures it binds.

extern const void* const DAT_142ee9950[];   // Scaleform::Render::Font vtable
extern const void* const DAT_142ee9ca0[];   // Scaleform::GFx::FontDataBound vtable
extern const void* const DAT_142eea0c8[];   // Scaleform::GFx::TextureGlyphBinder vtable

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // src: Scaleform SDK (AllocInfo)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap; the overloaded virtuals sit in reverse order in the vtable)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info);
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

    // src: Scaleform SDK (Memory)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
        }
    };

    // src: Scaleform SDK (MemAddressPtr: the address whose heap SF_HEAP_AUTO_NEW allocates from)
    struct MemAddressStub;
    typedef MemAddressStub* MemAddressPtr;

    // src: Scaleform SDK (NewOverrideBase<Stat>, reduced to its auto-heap operator new)
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void* operator new(size_t size, MemAddressPtr addr) { return Memory::AllocAutoHeap(addr, size, AllocInfo(Stat)); }
        void operator delete(void* p, MemAddressPtr addr);
    };

    // src: Scaleform SDK (AtomicPtr: a volatile pointer)
    template <class T>
    class AtomicPtr
    {
    public:
        AtomicPtr() { Store_Release(0); }

        // Reads the previous value, stores the new one, then reads it back.
        void Store_Release(T* val)
        {
            T* old = Value;
            Value = val;
        }

        T* volatile Value;
    };

    // src: Scaleform SDK (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    // src: PC_PDB_2019 (RefCountVImpl: thread-safe count)
    class __declspec(novtable) RefCountVImpl : public RefCountImplCore
    {
    public:
        // The vtable of the class being built is in place before its members are set.
        RefCountVImpl(const void* const* pvtable) { *reinterpret_cast<const void* const**>(this) = pvtable; }

        void AddRef();
        void Release();
    };

    // src: PC_PDB_2019 (RefCountNTSImpl: count without thread safety)
    class RefCountNTSImpl : public RefCountImplCore
    {
    public:
        void AddRef() const;
        void Release() const;
    };

    // src: Scaleform SDK (Ptr<C>)
    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        // Takes over a new object's reference.
        Ptr<C>& operator=(C& obj)
        {
            if (pObject)
                pObject->Release();
            pObject = &obj;
            return *this;
        }

        C* operator->() const { return pObject; }

        C* pObject;
    };

namespace Render
{
    class FontCacheHandle;

    // src: Scaleform SDK (FontCacheHandleRef)
    class FontCacheHandleRef
    {
    public:
        FontCacheHandleRef() : pCache(0) {}

        AtomicPtr<FontCacheHandle> pFontHandle;   // 00
        void* pCache;                              // 08
    };
}

namespace GFx
{
    class TextureGlyphData;
}

namespace Render
{
    // src: PC_PDB_2019 (Render::TextureGlyph, 64 bytes; its contents are not used here)
    class TextureGlyph
    {
    public:
        UPInt Data[8];
    };
}

namespace Render
{
    // src: PC_PDB_2019 (Render::Font, reduced)
    class __declspec(novtable) Font : public RefCountVImpl, public NewOverrideBase<75>
    {
    public:
        // Copies the metrics of a font; the derived class passes its own vtable.
        Font(const Font& font, const void* const* pvtable)
            : RefCountVImpl(DAT_142ee9950), Ascent(font.Ascent), Descent(font.Descent), Leading(font.Leading), Flags(font.Flags),
              LowerCaseTop(font.LowerCaseTop), UpperCaseTop(font.UpperCaseTop)
        {
            *reinterpret_cast<const void* const**>(this) = pvtable;
        }

        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual GFx::TextureGlyphData* GetTextureGlyphData() const;

        float Ascent;                 // 10
        float Descent;                // 14
        float Leading;                // 18
        unsigned Flags;               // 1c
        short LowerCaseTop;           // 20
        short UpperCaseTop;           // 22
        FontCacheHandleRef hRef;      // 28
    };
}

namespace GFx
{
    class ResourceBinding;


    // src: PC_PDB_2019 (TextureGlyphData, reduced)
    class TextureGlyphData : public RefCountNTSImpl, public NewOverrideBase<0x105>
    {
    public:
        // src: Scaleform SDK (TextureGlyphVisitor)
        class __declspec(novtable) TextureGlyphVisitor
        {
        public:
            virtual ~TextureGlyphVisitor() {}
            virtual void Visit(unsigned index, Render::TextureGlyph* pglyph) = 0;
        };

        TextureGlyphData(const TextureGlyphData& data);

        void VisitTextureGlyphs(TextureGlyphVisitor* pvisitor)
        {
            UPInt count = TextureGlyphCount;
            for (UPInt i = 0; i < count; i++)
                pvisitor->Visit((unsigned)i, &pTextureGlyphs[i]);
        }

        UPInt Unk10;                      // 10
        UPInt Unk18;                      // 18
        Render::TextureGlyph* pTextureGlyphs;   // 20
        UPInt TextureGlyphCount;                // 28
        UPInt TextureGlyphCapacity;             // 30
        void* pImageHash;                       // 38
        void* pPackTextureConfig;               // 40
    };

    // src: PC_PDB_2019 (FontDataBound)
    class __declspec(novtable) FontDataBound : public Render::Font
    {
    public:
        FontDataBound(Render::Font* pfont, ResourceBinding* pbinding) throw();

        Ptr<Render::Font> pFont;            // 38
        Ptr<TextureGlyphData> pTGData;      // 40
    };

    // src: PC_PDB_2019 (TextureGlyphBinder: binds the image resources of each texture glyph)
    class __declspec(novtable) TextureGlyphBinder : public TextureGlyphData::TextureGlyphVisitor
    {
    public:
        TextureGlyphBinder(ResourceBinding* pbinding) : pBinding(pbinding)
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142eea0c8;
        }
        virtual void Visit(unsigned index, Render::TextureGlyph* pglyph);

        ResourceBinding* pBinding;   // 08
    };

    FontDataBound::FontDataBound(Render::Font* pfont, ResourceBinding* pbinding) throw()
        : Render::Font(*pfont, DAT_142ee9ca0), pFont(pfont)
    {
        TextureGlyphData* ptgd = pfont->GetTextureGlyphData();
        pTGData = *new ((MemAddressPtr)this) TextureGlyphData(*ptgd);

        TextureGlyphBinder binder(pbinding);
        pTGData->VisitTextureGlyphs(&binder);
    }
}
}
}   // namespace f4m_142306850

// @f4 0x142306980
// Scaleform::GFx::FontDataCompactedGfx::FontDataCompactedGfx   gfx_fontresource.cpp:1439
namespace f4m_142306990 {
struct FontDataCompactedGfx
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* volatile m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    uint8_t pad5c[0x4];
    void* volatile m60; // +0x60
    uint8_t pad68[0x10];
    void* m78; // +0x78
    void* m80; // +0x80
    void* m88; // +0x88
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142ee9950[];
extern unsigned char DAT_142ee9bd0[];
extern unsigned char DAT_142ee9be0[];

FontDataCompactedGfx* GFx_FontDataCompactedGfx_ctor(FontDataCompactedGfx* apThis)
{
    apThis->m0 = DAT_142d274a0;
    void* fontData = DAT_142ee9bd0;
    (&apThis->m8)[0] = 1;
    apThis->m10 = 0;
    apThis->m18 = 0;
    apThis->m20 = 0;
    apThis->m0 = DAT_142ee9950;
    apThis->m28;
    apThis->m28 = 0;
    apThis->m28;
    apThis->m30 = 0;
    apThis->m0 = DAT_142ee9be0;
    (&apThis->m38)[0] = 0;
    (&apThis->m40)[0] = 0;
    (&apThis->m48)[0] = 0;
    apThis->m58 = 1;
    apThis->m50 = fontData;
    (&apThis->m60)[0] = &apThis->m38;
    apThis->m78 = 0;
    apThis->m80 = 0;
    apThis->m88 = 0;
    return apThis;
}
}   // namespace f4m_142306990

// @f4 0x142306a00
// Scaleform::GFx::FontDataCompactedSwf::FontDataCompactedSwf   gfx_fontresource.cpp:1070
namespace f4m_142306a10 {
typedef unsigned __int64 Scaleform_UPInt;

// strcpy_s (the game calls it through this unnamed CRT thunk)
extern "C" int strcpy_s_f(char* dest, Scaleform_UPInt size, const char* src);

// Scaleform::Render::Font vftable
extern const void* const DAT_142ee9950[];
// Scaleform::GFx::FontDataCompactedSwf vftable
extern const void* const DAT_142ee9b00[];
// Scaleform::GFx::CompactedFont<ArrayPagedLH_POD<UByte,12,256,261> > vftable
extern const void* const DAT_142ee9af0[];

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

    class RefCountNTSImplCore
    {
    public:
        RefCountNTSImplCore() : RefCount(1) {}
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        RefCountNTSImpl() {}
    };

    template <class C, int StatType>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatType>
    {
    public:
        RefCountBaseNTS() {}
    };

    template <class T, int PageSh, int PtrPoolInc, int SID>
    class ArrayPagedLH_POD
    {
    public:
        ArrayPagedLH_POD() : Size(0), NumPages(0), MaxPages(0), Pages(0) {}
        // stand-in: an empty copy, so the FontDataCompactedSwf ctor can store its vftable before Container
        ArrayPagedLH_POD(const ArrayPagedLH_POD&) : Size(0), NumPages(0), MaxPages(0), Pages(0) {}

        void* unk00;
        UPInt Size;
        UPInt NumPages;
        UPInt MaxPages;
        T** Pages;
    };

    template <class T, int SID>
    class ArrayUnsafePOD
    {
    public:
        ArrayUnsafePOD() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class K, class V>
    class HashLH
    {
    public:
        HashLH() : pTable(0) {}

        void* pTable;
    };

    namespace Render
    {
        class FontCacheHandle;

        template <class T>
        class AtomicValueBase
        {
        public:
            AtomicValueBase() {}
            volatile T Value;
        };

        template <class T>
        class AtomicPtrE : public AtomicValueBase<T*>
        {
        public:
            AtomicPtrE() { this->Value = 0; }
        };

        class FontCacheHandleRef
        {
        public:
            FontCacheHandleRef() : pFont(0) {}

            AtomicPtrE<FontCacheHandle> pFontHandle;
            void* pFont;
        };

        // The game's Render::Font vftable (DAT_142ee9950) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) Font : public RefCountBase<Font, 75>
        {
        public:
            Font(unsigned fontFlags = 0)
                : Ascent(0), Descent(0), Leading(0), Flags(fontFlags), LowerCaseTop(0), UpperCaseTop((*reinterpret_cast<const void* const**>(this) = DAT_142ee9950, (short)0))
            {
            }

            float Ascent;
            float Descent;
            float Leading;
            unsigned int Flags;
            short LowerCaseTop;
            short UpperCaseTop;
            FontCacheHandleRef hRef;
        };
    }

    namespace GFx
    {
        template <class ContainerType>
        class PathDataDecoder
        {
        public:
            PathDataDecoder(const ContainerType& data) : Data(&data) {}

            const ContainerType* Data;
        };

        // The game's CompactedFont vftable (DAT_142ee9af0) has no symbol-map name,
        // so the ctor stores it by hand.
        template <class ContainerType>
        class __declspec(novtable) CompactedFont : public RefCountBaseNTS<CompactedFont<ContainerType>, 261>
        {
        public:
            CompactedFont(const ContainerType& fontData) : Decoder((*reinterpret_cast<const void* const**>(this) = DAT_142ee9af0, fontData)) {}

            const PathDataDecoder<ContainerType> Decoder;
            unsigned NumGlyphs;
            unsigned GlyphInfoTablePos;
            unsigned KerningTableSize;
            unsigned KerningTablePos;
            ArrayUnsafePOD<char, 2> Name;
            unsigned Flags;
            unsigned NominalSize;
            float Ascent;
            float Descent;
            float Leading;
        };

        // The game's FontDataCompactedSwf vftable (DAT_142ee9b00) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) FontDataCompactedSwf : public Render::Font
        {
        public:
            typedef ArrayPagedLH_POD<unsigned char, 12, 256, 261> ContainerType;

            FontDataCompactedSwf();

            ContainerType Container;
            CompactedFont<ContainerType> CompactedFontValue;
            unsigned NumGlyphs;
        };

        // src: PC_PDB_2019 0x142306a10
        FontDataCompactedSwf::FontDataCompactedSwf()
            : Container((*reinterpret_cast<const void* const**>(this) = DAT_142ee9b00, ContainerType())), CompactedFontValue(Container), NumGlyphs(0)
        {
        }
    }
}
}   // namespace f4m_142306a10

// @f4 0x142306a90
// Scaleform::GFx::FontResource::FontResource   gfx_fontresource.cpp:1624
namespace f4m_142306aa0 {
// Scaleform::GFx::Resource vftable
extern const void* const DAT_142eafc20[];
// Scaleform::GFx::FontResource vftable
extern const void* const DAT_142ee9d58[];

namespace Scaleform
{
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

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
        AtomicInt& operator=(T v)
        {
            this->Value = v;
            return *this;
        }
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

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    namespace Render
    {
        class Font : public RefCountVImpl
        {
        };
    }

    namespace GFx
    {
        class ResourceLib;

        class ResourceKey
        {
        public:
            ResourceKey();
            ResourceKey& operator=(const ResourceKey& src);

            void* pKeyInterface;
            void* hKeyData;
        };

        // Stand-in without virtuals: the game's Resource vftable (DAT_142eafc20) has no
        // symbol-map name, so the ctor stores it by hand.
        class Resource
        {
        public:
            enum ResourceUse
            {
                Use_None = 0
            };

            Resource() : vfptr(DAT_142eafc20)
            {
                RefCount.Value = 1;
                pLib = 0;
            }

            const void* const* vfptr;
            AtomicInt<int> RefCount;
            ResourceLib* pLib;
        };

        class ResourceBinding;

        class FontResource : public Resource
        {
        public:
            FontResource(Render::Font* pfont, const ResourceKey& key);

            Ptr<Render::Font> pFont;
            ResourceBinding* pBinding;
            ResourceKey FontKey;
            short LowerCaseTop;
            short UpperCaseTop;
        };

        // src: PC_PDB_2019 0x142306aa0
        FontResource::FontResource(Render::Font* pfont, const ResourceKey& key) : pFont((vfptr = DAT_142ee9d58, (Render::Font*)0)), pBinding(0)
        {
            pFont = pfont;
            FontKey = key;
            LowerCaseTop = 0;
            UpperCaseTop = 0;
        }
    }
}
}   // namespace f4m_142306aa0

// @f4 0x142306b40
// Scaleform::GFx::FontResource::FontResource   gfx_fontresource.cpp:1616
namespace f4m_142306b50 {
// Scaleform::GFx::Resource vftable
extern const void* const DAT_142eafc20[];
// Scaleform::GFx::FontResource vftable
extern const void* const DAT_142ee9d58[];

namespace Scaleform
{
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

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
        AtomicInt& operator=(T v)
        {
            this->Value = v;
            return *this;
        }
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

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    namespace Render
    {
        class Font : public RefCountVImpl
        {
        };
    }

    namespace GFx
    {
        class ResourceLib;

        class ResourceKey
        {
        public:
            ResourceKey();
            ResourceKey& operator=(const ResourceKey& src);

            void* pKeyInterface;
            void* hKeyData;
        };

        // Stand-in without virtuals: the game's Resource vftable (DAT_142eafc20) has no
        // symbol-map name, so the ctor stores it by hand.
        class Resource
        {
        public:
            enum ResourceUse
            {
                Use_None = 0
            };

            Resource() : vfptr(DAT_142eafc20)
            {
                RefCount.Value = 1;
                pLib = 0;
            }

            const void* const* vfptr;
            AtomicInt<int> RefCount;
            ResourceLib* pLib;
        };

        class ResourceBinding;

        class FontResource : public Resource
        {
        public:
            FontResource(Render::Font* pfont, ResourceBinding* pbinding);

            Ptr<Render::Font> pFont;
            ResourceBinding* pBinding;
            ResourceKey FontKey;
            short LowerCaseTop;
            short UpperCaseTop;
        };

        // src: PC_PDB_2019 0x142306b50
        FontResource::FontResource(Render::Font* pfont, ResourceBinding* pbinding) : pFont((vfptr = DAT_142ee9d58, (Render::Font*)0)), pBinding(pbinding)
        {
            pFont = pfont;
            
            LowerCaseTop = 0;
            UpperCaseTop = 0;
        }
    }
}
}   // namespace f4m_142306b50

// @f4 0x142306fb0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,261>,Scaleform::ArrayDefaultPolicy> >::~Arr
namespace f4m_142306fc0 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray_142306fc0(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace f4m_142306fc0

// @f4 0x142307070
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,261>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::Ptr<S
namespace f4m_142307080 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray_142307080(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace f4m_142307080

// @f4 0x142307130
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,261>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scalefor   sf_array.h:94
namespace f4m_142307140 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray_142307140(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace f4m_142307140

// @f4 0x1423071b0
// Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,261,Scaleform::ArrayDefaultPolicy>::~ArrayLH<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,261,Scaleform::ArrayDefaultPolicy>
namespace f4m_1423071c0 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray_1423071c0(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace f4m_1423071c0

// @f4 0x1423072f0
// Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::~CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >
namespace f4m_142307300 {
struct Allocator_142307300
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator_142307300* Scaleform_Memory_pGlobalHeap;

struct Object_142307300;

void Scaleform_RefCountNTSImplCore_dtor(Object_142307300* object); // base class destructor

struct Object_142307300
{
    void GFx_CompactedFont_dtor();

    uint8_t unk00[0x28];
    void*   buffer; // 0x28
};

// Destructor: frees the buffer, then runs the base destructor.
void Object_142307300::GFx_CompactedFont_dtor()
{
    if (buffer)
    {
        Scaleform_Memory_pGlobalHeap->Free(buffer);
    }
    Scaleform_RefCountNTSImplCore_dtor(this);
}
}   // namespace f4m_142307300

// @f4 0x142307320
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::~CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >
namespace f4m_142307330 {
uint64_t Scaleform_RefCountNTSImplCore_dtor(uint64_t);
class DispatchInterface142307330_1c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t GFx_CompactedFont_dtor_2(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value61 == 0)) {
        const uint64_t value181 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value251 = *reinterpret_cast<const uint64_t*>(value181);
        reinterpret_cast<DispatchInterface142307330_1c*>(value181)->Invoke(value61);
    }
    return Scaleform_RefCountNTSImplCore_dtor(arg1);
}
}   // namespace f4m_142307330

// @f4 0x142307350
// Scaleform::Hash<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short>,Scaleform::AllocatorLH<unsigned short,261>,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHa   sf_hash.h:1284
namespace f4m_142307360 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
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
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_Hash_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142307360

// @f4 0x1423073b0
// Scaleform::Hash<Scaleform::GFx::FontData::KerningPair,float,Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair>,Scaleform::AllocatorLH<Scaleform::GFx::FontData::KerningPair,261>,Scaleform:   sf_hash.h:1284
namespace f4m_1423073c0 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_1423073c0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_1423073c0* data;
};

void Scaleform_Hash_dtor_2(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_1423073c0

// @f4 0x142307410
// Scaleform::HashIdentityLH<unsigned short,unsigned short,261,Scaleform::IdentityHash<unsigned short> >::~HashIdentityLH<unsigned short,unsigned short,261,Scaleform::IdentityHash<unsigned short> >   sf_hash.h:1536
namespace f4m_142307420 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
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
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashIdentityLH_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142307420

// @f4 0x142307470
// Scaleform::HashLH<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short>,261,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short> >,Scaleform::Hashs   sf_hash.h:1414
namespace f4m_142307480 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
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
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashLH_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142307480

// @f4 0x1423074d0
// Scaleform::HashLH<Scaleform::GFx::FontData::KerningPair,float,Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair>,261,Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair,float,Scalef   sf_hash.h:1414
namespace f4m_1423074e0 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_1423074e0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_1423074e0* data;
};

void Scaleform_HashLH_dtor_2(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_1423074e0

// @f4 0x142307530
// Scaleform::HashSet<Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short> >,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short>   sf_hash.h:919
namespace f4m_142307540 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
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
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSet_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142307540

// @f4 0x142307590
// Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair,float,Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> >,Scaleform::HashNode<Scaleform::GFx::FontData::Kerni   sf_hash.h:919
namespace f4m_1423075a0 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_1423075a0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_1423075a0* data;
};

void Scaleform_HashSet_dtor_2(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_1423075a0

// @f4 0x1423075f0
// Scaleform::HashSetBase<Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short> >,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned sh   sf_hash.h:202
namespace f4m_142307600 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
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
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142307600

// @f4 0x142307650
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair,float,Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> >,Scaleform::HashNode<Scaleform::GFx::FontData::K   sf_hash.h:202
namespace f4m_142307660 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142307660
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142307660* data;
};

void Scaleform_HashSetBase_dtor_2(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142307660

// @f4 0x1423076b0
// Scaleform::HashUncachedLH<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short>,261>::~HashUncachedLH<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short>,261>   sf_hash.h:1480
namespace f4m_1423076c0 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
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
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashUncachedLH_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1423076c0

// @f4 0x142307790
// Scaleform::Render::Font::~Font   render_font.h:133
namespace f4m_1423077a0 {
struct Member28
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
};
extern void* DAT_142ee9950[];
void Render_FontCacheHandleRef_releaseFont(void* apThis);
void Scaleform_RefCountImplCore_dtor(Object* apThis);

void Render_Font_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142ee9950;
	Render_FontCacheHandleRef_releaseFont(&apThis->k28);
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace f4m_1423077a0

// @f4 0x1423077d0
// Scaleform::GFx::FontData::~FontData   gfx_fontresource.cpp:215
namespace f4m_1423077e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    unsigned char m28;
    uint8_t pad29[0xf];
    void* m38;
    void* m40;
    void* m48;
    unsigned __int64 m50;
    uint8_t pad58[0x8];
    Object4* m60;
    void* m68;
    uint8_t pad70[0x10];
    Object3* m80;
};

struct Object2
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
    virtual void* vf12(void*);
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned __int64 m8;
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned __int64 m8;
};

struct Object5
{
    void* m0;
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee9950[];
extern unsigned char DAT_142ee9a30[];
void Scaleform_RefCountImplCore_dtor(Object*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_RefCountNTSImpl_Release(void*);
void* Scaleform_ArrayDataBase_ResizeNoConstruct(void*, void*, int);
void* Render_FontCacheHandleRef_releaseFont(void*);

static inline void FreeMem(void* p)
{
    Scaleform_Memory_pGlobalHeap->vf12(p);
}

void GFx_FontData_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ee9a30;
    Scaleform_ArrayDataBase_ResizeNoConstruct(&apArg1->m48, &apArg1->m48, 0);
    if (apArg1->m38 != 0)
    {
        FreeMem(apArg1->m38);
        (&apArg1->m38)[0] = 0;
    }
    if (apArg1->m80 != 0)
    {
        unsigned __int64 n = apArg1->m80->m8;
        for (unsigned __int64 i = 0; i <= n; i++)
        {
            if (*(__int64*)((uint8_t*)apArg1->m80 + i * 0x18 + 0x10) != -2)
            {
                *(__int64*)((uint8_t*)apArg1->m80 + i * 0x18 + 0x10) = -2;
            }
        }
        FreeMem(apArg1->m80);
        apArg1->m80 = 0;
    }
    FreeMem(apArg1->m68);
    if (apArg1->m60)
    {
        unsigned __int64 n = apArg1->m60->m8;
        for (unsigned __int64 i = 0; i <= n; i++)
        {
            if (*(__int64*)((uint8_t*)apArg1->m60 + i * 0x10 + 0x10) != -2)
            {
                *(__int64*)((uint8_t*)apArg1->m60 + i * 0x10 + 0x10) = -2;
            }
        }
        FreeMem(apArg1->m60);
        apArg1->m60 = 0;
    }
    void* value14 = (uint8_t*)apArg1->m48 + (apArg1->m50 - 1) * 8;
    unsigned __int64 value15 = apArg1->m50;
    unsigned __int64 cur6 = value15;
    Object5* cur5 = (Object5*)value14;
    while ((cur6) != 0)
    {
        if (cur5->m0 != 0)
        {
            Scaleform_RefCountImpl_Release(cur5->m0);
        }
        cur5 = (Object5*)((uint8_t*)cur5 - 0x8);
        cur6 = cur6 - 1;
    }
    FreeMem(apArg1->m48);
    if (apArg1->m40 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m40);
    }
    apArg1->m0 = DAT_142ee9950;
    Render_FontCacheHandleRef_releaseFont(&apArg1->m28);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_1423077e0

// @f4 0x142307950
// Scaleform::GFx::FontDataBound::~FontDataBound
namespace f4m_142307960 {
struct Object;

struct Member28_Object
{
	char data[0x10];
};

struct Object
{
	char* p0;
	char pad08[0x20];
	Member28_Object k28;
	unsigned __int64 u38;
	unsigned __int64 u40;
};

extern char DAT_142ee9950[];
void Scaleform_RefCountNTSImpl_Release(unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Render_FontCacheHandleRef_releaseFont(void*);
void Scaleform_RefCountImplCore_dtor(Object*);

void GFx_FontDataBound_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u40;
	if (v0)
	{
	Scaleform_RefCountNTSImpl_Release(v0);
	}
	unsigned __int64 v1 = apThis->u38;
	if (v1)
	{
	Scaleform_RefCountImpl_Release(v1);
	}
	apThis->p0 = DAT_142ee9950;
	Render_FontCacheHandleRef_releaseFont(&apThis->k28);
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace f4m_142307960

// @f4 0x1423079a0
// Scaleform::GFx::FontDataCompactedGfx::~FontDataCompactedGfx   gfx_fontresource.cpp:1442
namespace f4m_1423079b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    unsigned char m28; // +0x28
    uint8_t pad29[0xf];
    void* __restrict m38; // +0x38
    uint8_t pad40[0x10];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* m78; // +0x78
};

struct Object2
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

extern Object2* Scaleform_Memory_pGlobalHeap;
extern bool DAT_142ee9950[];
extern unsigned char DAT_142ee9be0[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountNTSImplCore_dtor(void*);
void Render_FontCacheHandleRef_releaseFont(void*);

void GFx_FontDataCompactedGfx_dtor(Object* apArg1)
{
    unsigned char* compacted = &apArg1->m50;
    apArg1->m0 = DAT_142ee9be0;
    if ((&apArg1->m78)[0])
    {
        Scaleform_Memory_pGlobalHeap->vf12((apArg1->m78));
    }
    Scaleform_RefCountNTSImplCore_dtor(compacted);
    Scaleform_Memory_pGlobalHeap->vf12((apArg1->m38));
    apArg1->m0 = DAT_142ee9950;
    Render_FontCacheHandleRef_releaseFont(&apArg1->m28);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_1423079b0

// @f4 0x142307a10
// Scaleform::GFx::FontDataCompactedSwf::~FontDataCompactedSwf   gfx_fontresource.cpp:1073
namespace f4m_142307a20 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    unsigned char m28; // +0x28
    uint8_t pad29[0xf];
    unsigned char m38; // +0x38
    uint8_t pad39[0x27];
    unsigned char m60; // +0x60
    uint8_t pad61[0x27];
    void* m88; // +0x88
};

struct Object2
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

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee9950[];
extern unsigned char DAT_142ee9b00[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountNTSImplCore_dtor(void*);
void Scaleform_ArrayPagedBase_ClearAndRelease(void*);
void Render_FontCacheHandleRef_releaseFont(void*);

void GFx_FontDataCompactedSwf_dtor(Object* apArg1)
{
    unsigned char* compacted = &apArg1->m60;
    apArg1->m0 = DAT_142ee9b00;
    if ((&apArg1->m88)[0] != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->m88);
    }
    Scaleform_RefCountNTSImplCore_dtor(compacted);
    Scaleform_ArrayPagedBase_ClearAndRelease(&apArg1->m38);
    apArg1->m0 = DAT_142ee9950;
    Render_FontCacheHandleRef_releaseFont(&apArg1->m28);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_142307a20

// @f4 0x142307a80
// Scaleform::GFx::FontResource::~FontResource   gfx_fontresource.cpp:1701
namespace f4m_142307a90 {
uint64_t Scaleform_RefCountImpl_Release(uint64_t);
class DispatchInterface142307a90_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_142ee9d58[];
extern unsigned char DAT_142eafc20[];

uint64_t GFx_FontResource_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142ee9d58);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value2 == 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        if (value3 == 0) {
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eafc20);
            return reinterpret_cast<uintptr_t>(DAT_142eafc20);
        }
        const uint64_t callResult1 = Scaleform_RefCountImpl_Release(value3);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eafc20);
        return reinterpret_cast<uintptr_t>(DAT_142eafc20);
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142307a90_23*>(value2)->Invoke(value4);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value6 == 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eafc20);
        return reinterpret_cast<uintptr_t>(DAT_142eafc20);
    }
    Scaleform_RefCountImpl_Release(value6);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eafc20);
    return reinterpret_cast<uintptr_t>(DAT_142eafc20);
}
}   // namespace f4m_142307a90

// @f4 0x142307ad0
// Scaleform::GFx::GFxSystemFontResourceKey::~GFxSystemFontResourceKey
namespace f4m_142307ae0 {
class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct StringData {
    uint64_t unk00;
    volatile long refCount;
};

struct RefCountBase;
void Scaleform_RefCountImpl_Release(RefCountBase* object);

struct ScaleformNode {
    void Scaleform_RefCountImplCore_dtor();
    void GFx_GFxSystemFontResourceKey_dtor();

    uint8_t unk00[0x10];
    RefCountBase* object;
    uintptr_t name;
};

// Releases the name and object, then destroys the base.
void ScaleformNode::GFx_GFxSystemFontResourceKey_dtor() {
    StringData* data = reinterpret_cast<StringData*>(name & ~static_cast<uintptr_t>(3));
    if (!_InterlockedDecrement(&data->refCount)) {
        Scaleform_Memory_pGlobalHeap->Free(data);
    }
    if (object) {
        Scaleform_RefCountImpl_Release(object);
    }
    Scaleform_RefCountImplCore_dtor();
}
}   // namespace f4m_142307ae0

// @f4 0x142307b60
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl,261>::operator new   sf_refcount.h:223
namespace f4m_142307b70 {
struct VTableObject
{
    virtual void unknown000();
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
    virtual void unknown068();
    virtual void unknown070(uint64_t source, uint64_t object, uint32_t* code);
};

extern VTableObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountBaseStatImpl_op_new(uint64_t object, uint64_t source)
{
    uint32_t code = 0x105;
    Scaleform_Memory_pGlobalHeap->unknown070(source, object, &code);
}
}   // namespace f4m_142307b70

// @f4 0x142307c10
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::operator=
namespace f4m_142307c20 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

void GFx_Resource_AddRef(unsigned __int64);
void GFx_Resource_Release(unsigned __int64);

Object* Scaleform_HashNode_op_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	if (!apArg1->u8)
	{
	unsigned __int64 v0 = apArg1->u10;
	if (v0)
	{
	GFx_Resource_AddRef(v0);
	}
	}
	if (!apThis->u8)
	{
	unsigned __int64 v1 = apThis->u10;
	if (v1)
	{
	GFx_Resource_Release(v1);
	}
	}
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	return apThis;
}
}   // namespace f4m_142307c20

// @f4 0x142307c70
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::operator=   sf_hash.h:1149
namespace f4m_142307c80 {
struct SharedResource;
extern "C" void GFx_Resource_AddRef(SharedResource*);
extern "C" void GFx_Resource_Release(SharedResource*);

struct ResourceHandle {
    uint32_t storageKind;
    SharedResource* resource;

    ResourceHandle& operator=(const ResourceHandle& source)
    {
        if (source.storageKind == 0 && source.resource)
            GFx_Resource_AddRef(source.resource);
        if (storageKind == 0 && resource)
            GFx_Resource_Release(resource);
        storageKind = source.storageKind;
        resource = source.resource;
        return *this;
    }
};

struct ResourceEntry {
    uint32_t id;
    ResourceHandle handle;
};

struct ResourceEntryView {
    const uint32_t* id;
    const ResourceHandle* handle;
};

void Scaleform_HashNode_op_assign_2(ResourceEntry* entry, const ResourceEntryView* source)
{
    entry->id = *source->id;
    entry->handle = *source->handle;
}
}   // namespace f4m_142307c80

// @f4 0x142307cd0
// Scaleform::Ptr<Scaleform::GFx::TextureGlyphData>::operator=   sf_refcount.h:455
namespace f4m_142307ce0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_op_assign_2(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_142307ce0

// @f4 0x142307d20
// Scaleform::RefCountBase<Scaleform::Render::TextureGlyph,2>::operator=
namespace f4m_142307d30 {
// Reference-count aggregate; its two words are volatile in the game object.
struct SavedWords {
    volatile unsigned long long count;
    volatile unsigned long long stats;
};

namespace Scaleform {
namespace Render {
struct TextureGlyph;
}

template <typename T, int Stat>
class RefCountBase : public SavedWords {
public:
    RefCountBase& operator=(const RefCountBase& other);
};
}  // namespace Scaleform

// src: PC_PDB_2019 0x142307d30 Scaleform::RefCountBase<Scaleform::Render::TextureGlyph,2>::operator=
Scaleform::RefCountBase<Scaleform::Render::TextureGlyph, 2>&
Scaleform::RefCountBase<Scaleform::Render::TextureGlyph, 2>::operator=(const RefCountBase& other)
{
    SavedWords saved;
    saved = *this;
    saved = *this;
    return *this;
}
}   // namespace f4m_142307d30

// @f4 0x142307d50
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,2>::operator=
namespace f4m_142307d60 {
struct RefCountImpl
{
    volatile uint64_t field0;
    volatile uint64_t field8;
};

struct RefCountBaseStatImpl
{
    RefCountImpl base;
};

RefCountBaseStatImpl& Scaleform_RefCountBaseStatImpl_op_assign(RefCountBaseStatImpl* self, const RefCountBaseStatImpl& other)
{
    RefCountImpl temp;
    temp.field0 = self->base.field0;
    temp.field8 = self->base.field8;
    return *self;
}
}   // namespace f4m_142307d60

// @f4 0x142307d70
// Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>::operator=   gfx_resourcehandle.h:150
namespace f4m_142307d80 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

void GFx_Resource_AddRef(unsigned __int64);
void GFx_Resource_Release(unsigned __int64);

Object* GFx_ResourcePtr_op_assign(Object* apThis, Arg1* apArg1)
{
	if (!apArg1->u0)
	{
	unsigned __int64 v0 = apArg1->u8;
	if (v0)
	{
	GFx_Resource_AddRef(v0);
	}
	}
	if (!apThis->u0)
	{
	unsigned __int64 v1 = apThis->u8;
	if (v1)
	{
	GFx_Resource_Release(v1);
	}
	}
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	return apThis;
}
}   // namespace f4m_142307d80

// @f4 0x142307dc0
// Scaleform::Render::TextureGlyph::operator=
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142307dd0 {
// Scaleform::Render::TextureGlyph vftable (no symbol-map name)
extern const void* const DAT_142eba348[];

#define SF_NOVTABLE __declspec(novtable)

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        void operator=(const RefCountImplCore&) {}

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        const Ptr& operator=(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }

        C* pObject;
    };

    template <class T, int SID>
    class AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        T& operator[](UPInt index) { return Data.Data[index]; }

        ArrayData<T, Allocator, SizePolicy> Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<T, AllocatorLH<T, SID>, SizePolicy>
    {
    };

    namespace Render
    {
        class Image
        {
        public:
            virtual void vf00();
            virtual void AddRef();
            virtual void Release();
        };

        template <class T>
        class __declspec(align(16)) RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T v) { SetRect(v, v, v, v); }
            void SetRect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
            const Rect& operator=(const Rect& r) { this->SetRect(r.x1, r.y1, r.x2, r.y2); return *this; }
        };

        template <class T>
        class Point
        {
        public:
            Point() {}
            const Point& operator=(const Point& p) { SetPoint(p.x, p.y); return *this; }
            void SetPoint(T x0, T y0) { x = x0; y = y0; }

            T x, y;
        };

        // The game's TextureGlyph vftable (DAT_142eba348) has no symbol-map name, so the ctor stores it by hand.
        struct SF_NOVTABLE TextureGlyph : public RefCountBase<TextureGlyph, 2>
        {
        public:
            TextureGlyph() : UvBounds(0.0f), BindIndex(~0u) { *reinterpret_cast<const void* const**>(this) = DAT_142eba348; }

            Ptr<Image> pImage;
            Rect<float> UvBounds;
            Point<float> UvOrigin;
            unsigned BindIndex;
            TextureGlyph& operator=(const TextureGlyph& __that);
        };
    }

    // src: PC_PDB_2019 0x142307dd0
    Render::TextureGlyph& Render::TextureGlyph::operator=(const TextureGlyph& __that)
    {
        RefCountBase<TextureGlyph, 2>::operator=(__that);
        pImage = __that.pImage;
        UvBounds = __that.UvBounds;
        UvOrigin = __that.UvOrigin;
        BindIndex = __that.BindIndex;
        return *this;
    }
}
}   // namespace f4m_142307dd0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1423082a0
// Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::`scalar deleting destructor'
namespace f4m_1423082b0 {
// 81 B: conditional virtual dispatch on a global object (slot 12), a side-effect
// call, then a second dispatch gated on the flag's low bit; returns self.
struct G {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12(void* arg);
};

struct T {
    unsigned char pad[0x28];
    void* field28;
};

extern G* Scaleform_Memory_pGlobalHeap;
extern void Scaleform_RefCountNTSImplCore_dtor(T* self);

// src: reasoned name (deregister/reset with optional re-dispatch)
void* GFx_CompactedFont_scalar_deleting_destructor(T* self, int flag)
{
    if (self->field28 != 0)
        Scaleform_Memory_pGlobalHeap->v12(self->field28);
    Scaleform_RefCountNTSImplCore_dtor(self);
    if ((flag & 1) != 0)
        Scaleform_Memory_pGlobalHeap->v12(self);
    return self;
}
}   // namespace f4m_1423082b0

// @f4 0x142308300
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::`scalar deleting destructor'
namespace f4m_142308310 {
// 81 B: conditional virtual dispatch on a global object (slot 12), a side-effect
// call, then a second dispatch gated on the flag's low bit; returns self.
struct G {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12(void* arg);
};

struct T {
    unsigned char pad[0x28];
    void* field28;
};

extern G* Scaleform_Memory_pGlobalHeap;
extern void Scaleform_RefCountNTSImplCore_dtor(T* self);

// src: reasoned name (deregister/reset with optional re-dispatch)
void* GFx_CompactedFont_scalar_deleting_destructor_2(T* self, int flag)
{
    if (self->field28 != 0)
        Scaleform_Memory_pGlobalHeap->v12(self->field28);
    Scaleform_RefCountNTSImplCore_dtor(self);
    if ((flag & 1) != 0)
        Scaleform_Memory_pGlobalHeap->v12(self);
    return self;
}
}   // namespace f4m_142308310

// @f4 0x142308360
// Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>::`scalar deleting destructor'
namespace f4m_142308370 {
uint64_t op_delete(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t Scaleform_Ptr_scalar_deleting_destructor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value131 == 0)) {
        Scaleform_RefCountImpl_Release(value131);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        op_delete(arg1);
    }
    return arg1;
}
}   // namespace f4m_142308370

// @f4 0x1423083a0
// Scaleform::RefCountBase<Scaleform::Render::Font,75>::`scalar deleting destructor'
namespace f4m_1423083b0 {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423083b0

// @f4 0x1423083e0
// Scaleform::RefCountBase<Scaleform::GFx::GFxSystemFontResourceKey,261>::`scalar deleting destructor'
namespace f4m_1423083f0 {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423083f0

// @f4 0x142308420
// Scaleform::RefCountBaseNTS<Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >,261>::`scalar deleting destructor'
namespace f4m_142308430 {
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
void Scaleform_RefCountNTSImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseNTS_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountNTSImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142308430

// @f4 0x142308460
// Scaleform::RefCountBaseNTS<Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >,261>::`scalar deleting destructor'
namespace f4m_142308470 {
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
void Scaleform_RefCountNTSImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseNTS_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountNTSImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142308470

// @f4 0x1423084a0
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,261>::`scalar deleting destructor'
namespace f4m_1423084b0 {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423084b0

// @f4 0x1423084e0
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,75>::`scalar deleting destructor'
namespace f4m_1423084f0 {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423084f0

// @f4 0x142308520
// Scaleform::Render::Font::`scalar deleting destructor'
namespace f4m_142308530 {
struct Object;
class Type_146577eb0;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char* p0;
	char pad08[0x20];
	Member28_Object k28;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char DAT_142ee9950[];
extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
void Render_FontCacheHandleRef_releaseFont(void*);
void Scaleform_RefCountImplCore_dtor(Object*);

Object* Render_Font_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = DAT_142ee9950;
	Render_FontCacheHandleRef_releaseFont(&apThis->k28);
	Scaleform_RefCountImplCore_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_142308530

// @f4 0x142308570
// Scaleform::GFx::FontData::`scalar deleting destructor'
namespace f4m_142308580 {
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
void GFx_FontData_dtor(void* apThis);

void* GFx_FontData_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	GFx_FontData_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142308580

// @f4 0x1423085b0
// Scaleform::GFx::FontDataBound::`scalar deleting destructor'
namespace f4m_1423085c0 {
// The class's vtable as it stands while its own members are torn down.
// src: reasoned name
extern "C" unsigned char DAT_142ee9950[];

// Refcount releases of the two handle members, the destructor of the sub-object
// at +0x28, and the base-class destructor.  src: reasoned name
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);
extern "C" void Scaleform_RefCountImpl_Release(void* p);
extern "C" void Render_FontCacheHandleRef_releaseFont(void* p);
extern "C" void Scaleform_RefCountImplCore_dtor(void* p);

// The engine heap that frees the object.  src: reasoned name
typedef struct
{
    void* slot[0x60 / 8];
    void (*Free)(void* self, void* p);
} HeapVtbl;

typedef struct
{
    HeapVtbl* vtbl;   // 0x00
} Heap;

extern "C" Heap* Scaleform_Memory_pGlobalHeap;

// The object being destroyed: a vtable, three handle members and a sub-object.
// src: reasoned name
typedef struct
{
    void* vtbl;        // 0x00
    char pad08[0x20];  // 0x08
    void* sub28;       // 0x28
    char pad30[8];     // 0x30
    void* handle38;    // 0x38
    void* handle40;    // 0x40
} DestroyedObject;

// Tears the object down, returns it and frees it through the heap when the low
// flag bit is set.  src: reasoned name
void* Destroy(DestroyedObject* self, unsigned int flags)
{
    if (self->handle40)
        Scaleform_RefCountNTSImpl_Release(self->handle40);
    if (self->handle38)
        Scaleform_RefCountImpl_Release(self->handle38);
    self->vtbl = DAT_142ee9950;
    Render_FontCacheHandleRef_releaseFont(&self->sub28);
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->vtbl->Free(Scaleform_Memory_pGlobalHeap, self);
    return self;
}
}   // namespace f4m_1423085c0

// @f4 0x142308620
// Scaleform::GFx::FontDataCompactedGfx::`scalar deleting destructor'
namespace f4m_142308630 {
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
void GFx_FontDataCompactedGfx_dtor(void* apThis);

void* GFx_FontDataCompactedGfx_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	GFx_FontDataCompactedGfx_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142308630

// @f4 0x142308660
// Scaleform::GFx::FontDataCompactedSwf::`scalar deleting destructor'
namespace f4m_142308670 {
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
void GFx_FontDataCompactedSwf_dtor(void* apThis);

void* GFx_FontDataCompactedSwf_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	GFx_FontDataCompactedSwf_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142308670

// @f4 0x1423086a0
// Scaleform::GFx::FontResource::`scalar deleting destructor'
namespace f4m_1423086b0 {
struct Object;
class Type1_28;
class Type_146577eb0;

struct Object
{
	char* p0;
	char pad08[0x10];
	unsigned __int64 u18;
	char pad20[0x8];
	Type1_28* p28;
	unsigned __int64 u30;
};

class Type1_28
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64);
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char DAT_142ee9d58[];
extern char DAT_142eafc20[];
extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(unsigned __int64);

Object* GFx_FontResource_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = DAT_142ee9d58;
	Type1_28* v0 = apThis->p28;
	if (v0)
	{
	unsigned __int64 v1 = apThis->u30;
	v0->V2(apThis->u30);
	}
	unsigned __int64 v2 = apThis->u18;
	if (v2)
	{
	Scaleform_RefCountImpl_Release(v2);
	}
	apThis->p0 = DAT_142eafc20;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_1423086b0

// @f4 0x142308710
// Scaleform::GFx::GFxSystemFontResourceKey::`scalar deleting destructor'
namespace f4m_142308720 {
struct Allocator_142308720;

struct Holder_142308720 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
};

struct RefCountedBlock_142308720 {
    void* unk00;
    long refCount;
};

struct Allocator_142308720Vtbl_142308720 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(Allocator_142308720* self, void* memory);
};

struct Allocator_142308720 {
    Allocator_142308720Vtbl_142308720* vtbl;
};

extern Allocator_142308720* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* block);
void Scaleform_RefCountImplCore_dtor(Holder_142308720* holder);

Holder_142308720* GFx_GFxSystemFontResourceKey_scalar_deleting_destructor(Holder_142308720* holder, uint32_t freeSelf)
{
    RefCountedBlock_142308720* block =
        (RefCountedBlock_142308720*)(holder->unk18 & 0xfffffffffffffffcULL);

    if (_InterlockedDecrement(&block->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);

    if (holder->unk10 != 0)
        Scaleform_RefCountImpl_Release(holder->unk10);

    Scaleform_RefCountImplCore_dtor(holder);

    if (freeSelf & 1)
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, holder);

    return holder;
}
}   // namespace f4m_142308720

// @f4 0x142308780
// Scaleform::GFx::GFxSystemFontResourceKeyInterface::`scalar deleting destructor'
namespace f4m_142308790 {
void op_delete(void *object);

extern void *DAT_142eca020;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *GFx_GFxSystemFontResourceKeyInterface_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eca020;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_142308790

// @f4 0x1423087b0
// Scaleform::GFx::TextureGlyphBinder::`scalar deleting destructor'
namespace f4m_1423087c0 {
extern void* DAT_142ee9a18[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** GFx_TextureGlyphBinder_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142ee9a18;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423087c0

// @f4 0x1423087e0
// Scaleform::GFx::TextureGlyphData::TextureGlyphVisitor::`scalar deleting destructor'
namespace f4m_1423087f0 {
extern void* DAT_142ee9a18[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** TextureGlyphData_TextureGlyphVisitor_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142ee9a18;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423087f0

// @f4 0x142308810
// Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::AcquireFont   gfx_fontcompactor.h:423
namespace f4m_142308820 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontCompactor.h, CompactedFont<ContainerType>::AcquireFont
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PathDataStorage.h (PathDataDecoder), Src/Kernel/SF_ArrayUnsafe.h, SF_ArrayPaged.h
// src: PC_PDB_2019 0x142308820

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UInt8;
typedef short SInt16;
typedef unsigned short UInt16;
typedef unsigned int UInt32;

template<class T, int SID> struct AllocatorGH_POD {};
template<int SID> struct AllocatorBaseLH {};
template<class T> struct ConstructorPagedPOD {};
template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T> {};

template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    enum PageConsts
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    UPInt GetSize() const
    {
        return Size;
    }
    T ValueAt(UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};

template<class T, int PageSh = 6, int PtrPoolInc = 64, int SID = 2>
class ArrayPagedLH_POD :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};

template<class T, class Allocator> class ArrayUnsafeBase
{
public:
    void Reserve(UPInt cap, UPInt extraTail = 0);

    void Resize(UPInt size, UPInt extraTail = 0)
    {
        Reserve(size, extraTail);
        Size = size;
    }

    UPInt GetSize() const { return Size; }
    T ValueAt(UPInt i) const { return Data[i]; }
    const T& operator [] (UPInt i) const { return Data[i]; }
          T& operator [] (UPInt i)       { return Data[i]; }

private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};

template<class T, int SID = 2>
class ArrayUnsafePOD : public ArrayUnsafeBase<T, AllocatorGH_POD<T, SID> >
{
};

class RefCountBaseNTSStand
{
public:
    virtual ~RefCountBaseNTSStand() {}
    int RefCount;
};

namespace GFx {

struct PathDataTypes {};

template<class ContainerType> class PathDataDecoder : public PathDataTypes
{
public:
    unsigned GetSize() const { return (unsigned)Data->GetSize(); }
    char     ReadChar(unsigned pos) const { return (char)Data->ValueAt(pos); }

    unsigned ReadUInt16fixlen(unsigned pos) const
    {
        return Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8);
    }
    unsigned ReadUInt32fixlen(unsigned pos) const
    {
        return Data->ValueAt(pos)|
              (Data->ValueAt(pos + 1) << 8 )|
              (Data->ValueAt(pos + 2) << 16)|
              (Data->ValueAt(pos + 3) << 24);
    }
    int ReadSInt16fixlen(unsigned pos) const
    {
        return SInt16(ReadUInt16fixlen(pos));
    }
    unsigned ReadUInt30(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(Data->ValueAt(pos));
        switch(t & 3)
        {
        case 0:
            *v = t >> 2;
            return 1;
        case 1:
            t  = t >> 2;
            *v = t | (Data->ValueAt(pos+1) << 6);
            return 2;
        case 2:
            t  = t >> 2;
            t  = t | (Data->ValueAt(pos+1) << 6);
            *v = t | (Data->ValueAt(pos+2) << 14);
            return 3;
        }
        t  = t >> 2;
        t  = t | (Data->ValueAt(pos+1) << 6);
        t  = t | (Data->ValueAt(pos+2) << 14);
        *v = t | (Data->ValueAt(pos+3) << 22);
        return 4;
    }

private:
    const ContainerType* Data;
};

template<class ContainerType>
class CompactedFont : public RefCountBaseNTSStand
{
public:
    typedef PathDataDecoder<ContainerType> PathDataDecoderType;
    unsigned AcquireFont(unsigned startPos);

private:
    const PathDataDecoderType   Decoder;
    unsigned                    NumGlyphs;
    unsigned                    GlyphInfoTablePos;
    unsigned                    KerningTableSize;
    unsigned                    KerningTablePos;

    ArrayUnsafePOD<char>        Name;
    unsigned                    Flags;
    unsigned                    NominalSize;
    float                       Ascent;
    float                       Descent;
    float                       Leading;
};

template<class ContainerType>
unsigned CompactedFont<ContainerType>::AcquireFont(unsigned startPos)
{
    enum { MinFontDataSize = 15 };

    if (Decoder.GetSize() < startPos+MinFontDataSize)
        return 0;

    unsigned pos = startPos;
    unsigned i;
    i = 0;
    while(Decoder.ReadChar(pos + i))
        ++i;

    Name.Resize(i + 1);
    for(i = 0; i < Name.GetSize(); ++i)
        Name[i] = Decoder.ReadChar(pos + i);

    pos += (unsigned)Name.GetSize();

    Flags           =        Decoder.ReadUInt16fixlen(pos); pos += 2;
    NominalSize     =        Decoder.ReadUInt16fixlen(pos); pos += 2;
    Ascent          = (float)Decoder.ReadSInt16fixlen(pos); pos += 2;
    Descent         = (float)Decoder.ReadSInt16fixlen(pos); pos += 2;
    Leading         = (float)Decoder.ReadSInt16fixlen(pos); pos += 2;
    NumGlyphs       =        Decoder.ReadUInt32fixlen(pos); pos += 4;
    unsigned glyphBytes =    Decoder.ReadUInt32fixlen(pos); pos += 4;

    pos += glyphBytes;
    GlyphInfoTablePos = pos;

    pos += NumGlyphs * (2+2+4);
    pos += Decoder.ReadUInt30(pos, &KerningTableSize);
    KerningTablePos = pos;

    pos += KerningTableSize * (2+2+2);

    return pos - startPos;
}

template unsigned CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::AcquireFont(unsigned);

}}
}   // namespace f4m_142308820

// @f4 0x142308bb0
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::AcquireFont   gfx_fontcompactor.h:423
namespace f4m_142308bc0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontCompactor.h, CompactedFont<ContainerType>::AcquireFont
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PathDataStorage.h (PathDataDecoder), Src/Kernel/SF_ArrayUnsafe.h
// src: PC_PDB_2019 0x142308bc0

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UInt8;
typedef short SInt16;
typedef unsigned short UInt16;
typedef unsigned int UInt32;

template<class T, int SID> struct AllocatorGH_POD {};
template<class T, int SID> struct AllocatorLH_POD {};

template<class T, class Allocator> class ArrayUnsafeBase
{
public:
    void Reserve(UPInt cap, UPInt extraTail = 0);

    void Resize(UPInt size, UPInt extraTail = 0)
    {
        Reserve(size, extraTail);
        Size = size;
    }

    UPInt GetSize() const { return Size; }
    T ValueAt(UPInt i) const { return Data[i]; }
    const T& operator [] (UPInt i) const { return Data[i]; }
          T& operator [] (UPInt i)       { return Data[i]; }

private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};

template<class T, int SID = 2>
class ArrayUnsafePOD : public ArrayUnsafeBase<T, AllocatorGH_POD<T, SID> >
{
};

template<class T, int SID>
class ArrayUnsafeLH_POD : public ArrayUnsafeBase<T, AllocatorLH_POD<T, SID> >
{
};

class RefCountBaseNTSStand
{
public:
    virtual ~RefCountBaseNTSStand() {}
    int RefCount;
};

namespace GFx {

struct PathDataTypes {};

template<class ContainerType> class PathDataDecoder : public PathDataTypes
{
public:
    unsigned GetSize() const { return (unsigned)Data->GetSize(); }
    char     ReadChar(unsigned pos) const { return (char)Data->ValueAt(pos); }

    unsigned ReadUInt16fixlen(unsigned pos) const
    {
        return Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8);
    }
    unsigned ReadUInt32fixlen(unsigned pos) const
    {
        return Data->ValueAt(pos)|
              (Data->ValueAt(pos + 1) << 8 )|
              (Data->ValueAt(pos + 2) << 16)|
              (Data->ValueAt(pos + 3) << 24);
    }
    int ReadSInt16fixlen(unsigned pos) const
    {
        return SInt16(ReadUInt16fixlen(pos));
    }
    unsigned ReadUInt30(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(Data->ValueAt(pos));
        switch(t & 3)
        {
        case 0:
            *v = t >> 2;
            return 1;
        case 1:
            t  = t >> 2;
            *v = t | (Data->ValueAt(pos+1) << 6);
            return 2;
        case 2:
            t  = t >> 2;
            t  = t | (Data->ValueAt(pos+1) << 6);
            *v = t | (Data->ValueAt(pos+2) << 14);
            return 3;
        }
        t  = t >> 2;
        t  = t | (Data->ValueAt(pos+1) << 6);
        t  = t | (Data->ValueAt(pos+2) << 14);
        *v = t | (Data->ValueAt(pos+3) << 22);
        return 4;
    }

private:
    const ContainerType* Data;
};

template<class ContainerType>
class CompactedFont : public RefCountBaseNTSStand
{
public:
    typedef PathDataDecoder<ContainerType> PathDataDecoderType;
    unsigned AcquireFont(unsigned startPos);

private:
    const PathDataDecoderType   Decoder;
    unsigned                    NumGlyphs;
    unsigned                    GlyphInfoTablePos;
    unsigned                    KerningTableSize;
    unsigned                    KerningTablePos;

    ArrayUnsafePOD<char>        Name;
    unsigned                    Flags;
    unsigned                    NominalSize;
    float                       Ascent;
    float                       Descent;
    float                       Leading;
};

template<class ContainerType>
unsigned CompactedFont<ContainerType>::AcquireFont(unsigned startPos)
{
    enum { MinFontDataSize = 15 };

    if (Decoder.GetSize() < startPos+MinFontDataSize)
        return 0;

    unsigned pos = startPos;
    unsigned i;
    i = 0;
    while(Decoder.ReadChar(pos + i))
        ++i;

    Name.Resize(i + 1);
    for(i = 0; i < Name.GetSize(); ++i)
        Name[i] = Decoder.ReadChar(pos + i);

    pos += (unsigned)Name.GetSize();

    Flags           =        Decoder.ReadUInt16fixlen(pos); pos += 2;
    NominalSize     =        Decoder.ReadUInt16fixlen(pos); pos += 2;
    Ascent          = (float)Decoder.ReadSInt16fixlen(pos); pos += 2;
    Descent         = (float)Decoder.ReadSInt16fixlen(pos); pos += 2;
    Leading         = (float)Decoder.ReadSInt16fixlen(pos); pos += 2;
    NumGlyphs       =        Decoder.ReadUInt32fixlen(pos); pos += 4;
    unsigned glyphBytes =    Decoder.ReadUInt32fixlen(pos); pos += 4;

    pos += glyphBytes;
    GlyphInfoTablePos = pos;

    pos += NumGlyphs * (2+2+4);
    pos += Decoder.ReadUInt30(pos, &KerningTableSize);
    KerningTablePos = pos;

    pos += KerningTableSize * (2+2+2);

    return pos - startPos;
}

template unsigned CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> >::AcquireFont(unsigned);

}}
}   // namespace f4m_142308bc0

// @f4 0x142308e90
// Scaleform::Hash<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short>,Scaleform::AllocatorLH<unsigned short,261>,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHa   sf_hash.h:1300
namespace f4m_142308ea0 {
uint64_t Scaleform_HashSetBase_add_3(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t Scaleform_Hash_Add(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg2);
    localState1.value2 = arg3;
    localState1.value1 = arg2;
    const uint64_t callResult1 = Scaleform_HashSetBase_add_3(arg1, arg1, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(value1));
    return callResult1;
}
}   // namespace f4m_142308ea0

// @f4 0x142308ec0
// Scaleform::Hash<Scaleform::GFx::FontData::KerningPair,float,Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair>,Scaleform::AllocatorLH<Scaleform::GFx::FontData::KerningPair,261>,Scaleform:   sf_hash.h:1300
namespace f4m_142308ed0 {
namespace Scaleform
{
namespace GFx
{
namespace FontData
{
struct KerningPair
{
    unsigned short Char0;
    unsigned short Char1;
};
} // namespace FontData
} // namespace GFx
} // namespace Scaleform

typedef Scaleform::GFx::FontData::KerningPair KerningPair;

struct NodeRef
{
    const KerningPair* pKey;
    const float* pValue;
};

struct HashSetType
{
    void Scaleform_HashSetBase_add_2(void* owner, const NodeRef& e, unsigned __int64 hash);
};

struct HashType
{
    HashSetType mHash;
};

void Scaleform_Hash_Add_2(HashType* self, const KerningPair& key, const float& value)
{
    NodeRef e = {&key, &value};
    unsigned __int64 hash = 0x1505;
    unsigned __int64 size = sizeof(KerningPair);
    while (size--)
        hash = hash * 0x1003F + ((const unsigned char*)&key)[size];
    self->mHash.Scaleform_HashSetBase_add_2(self, e, hash);
}
}   // namespace f4m_142308ed0

// @f4 0x142308f10
// Scaleform::GFx::GFxSystemFontResourceKeyInterface::AddRef   gfx_fontresource.cpp:1756
namespace f4m_142308f20 {
extern void Scaleform_RefCountImpl_AddRef(void* value);

void GFx_GFxSystemFontResourceKeyInterface_AddRef(void*, void* value)
{
    Scaleform_RefCountImpl_AddRef(value);
}
}   // namespace f4m_142308f20

// @f4 0x142308f20
// Scaleform::GFx::TextureGlyphData::AddTexture   gfx_fontresource.cpp:113
namespace f4m_142308f30 {
uint64_t Scaleform_HashSetBase_Set(uint64_t, uint64_t, uint64_t);
uint64_t GFx_Resource_Release(uint64_t);
uint64_t GFx_Resource_AddRef(uint64_t);

struct ObservedLayout3 {
    uint32_t field0;
    uint8_t unknown4[4];
    uint64_t field8;
};

uint64_t GFx_TextureGlyphData_AddTexture(uint64_t arg1, uint64_t arg2, const ObservedLayout3* typed3)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    localState1.value1 = 0;
    localState1.value2 = static_cast<uint64_t>(0);
    const uint32_t value351 = typed3->field0;
    if (!(value351 != 0)) {
        const uint64_t value401 = typed3->field8;
        if (!(value401 == 0)) {
            GFx_Resource_AddRef(value401);
            const uint32_t value541 = localState1.value1;
            if (!(value541 != 0)) {
                const uint64_t value611 = localState1.value2;
                if (!(value611 == 0)) {
                    GFx_Resource_Release(value611);
                }
            }
        }
    }
    const uint32_t value761 = typed3->field0;
    localState1.value1 = value761;
    const uint64_t value911 = typed3->field8;
    localState1.value2 = value911;
    localState2.value1 = arg2;
    localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
    const uint64_t callResult1181 = Scaleform_HashSetBase_Set(arg1 + 0x38, arg1 + 0x38, reinterpret_cast<uintptr_t>(&localState2));
    const uint32_t value1231 = localState1.value1;
    if (value1231 != 0) {
        return callResult1181;
    } else {
        const uint64_t value1301 = localState1.value2;
        if (value1301 == 0) {
            return callResult1181;
        } else {
            const uint64_t callResult1401 = GFx_Resource_Release(value1301);
            return callResult1401;
        }
    }
}
}   // namespace f4m_142308f30

// @f4 0x142308fd0
// Scaleform::GFx::TextureGlyphData::AddTexture   gfx_fontresource.cpp:108
namespace f4m_142308fe0 {
uint64_t Scaleform_HashSetBase_Set(uint64_t, uint64_t, uint64_t);
uint64_t GFx_Resource_Release(uint64_t);
uint64_t GFx_Resource_AddRef(uint64_t);

uint64_t GFx_TextureGlyphData_AddTexture_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    localState1.value1 = 0;
    localState1.value2 = arg3;
    if (!(arg3 == 0)) {
        GFx_Resource_AddRef(arg3);
    }
    localState2.value1 = arg2;
    localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
    const uint64_t callResult691 = Scaleform_HashSetBase_Set(arg1 + 0x38, arg1 + 0x38, reinterpret_cast<uintptr_t>(&localState2));
    const uint32_t value741 = localState1.value1;
    if (value741 != 0) {
        return callResult691;
    } else {
        const uint64_t value811 = localState1.value2;
        if (value811 == 0) {
            return callResult691;
        } else {
            const uint64_t callResult911 = GFx_Resource_Release(value811);
            return callResult911;
        }
    }
}
}   // namespace f4m_142308fe0

// @f4 0x142309040
// Scaleform::GFx::TextureGlyphData::AddTextureGlyph   gfx_fontresource.cpp:65
namespace f4m_142309050 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontResource.cpp, TextureGlyphData::AddTextureGlyph
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphParam.h, TextureGlyph
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontResource.h, TextureGlyphData
// src: PC_PDB_2019 0x142309050
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).

namespace Scaleform {

typedef size_t UPInt;

class RefCountImplCore
{
protected:
    volatile int RefCount; // SF_RefCount.h:70
public:
    virtual ~RefCountImplCore();
};

namespace Render {

class Image;

template<class T>
class Ptr
{
public:
    T* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
};

__declspec(align(16)) struct RectF
{
    float x1, y1, x2, y2;
};

struct PointF
{
    float x, y;
};

struct TextureGlyph : public RefCountImplCore
{
    Ptr<Image> pImage;
    RectF      UvBounds;
    PointF     UvOrigin;
    unsigned   BindIndex;

    TextureGlyph& operator = (const TextureGlyph& src);
};

} // Render

namespace GFx {

template<class T>
class ArrayLH
{
public:
    T*    pData;
    UPInt Size;
    UPInt Capacity;

    UPInt GetSize() const { return Size; }
    void  Scaleform_ArrayData_Resize(UPInt n);
    T&    operator [] (UPInt i) { return pData[i]; }
};

class TextureGlyphData
{
public:
    char RefBase[16];
    char PackTextureConfig[16];
    ArrayLH<Render::TextureGlyph> TextureGlyphs;
    char GlyphsTextures[24];
    bool FileCreation;

    void AddTextureGlyph(unsigned glyphIndex, const Render::TextureGlyph& glyph);
};

void TextureGlyphData::AddTextureGlyph(unsigned glyphIndex, const Render::TextureGlyph& glyph)
{
    if (TextureGlyphs.GetSize() <= glyphIndex)
    {
        TextureGlyphs.Scaleform_ArrayData_Resize(glyphIndex + 1);
        if (TextureGlyphs.GetSize() <= glyphIndex)
            return;
    }
    TextureGlyphs[glyphIndex] = glyph;
}

} // GFx
} // Scaleform
}   // namespace f4m_142309050

// @f4 0x142309660
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair,float,Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> >,Scaleform::HashNode<Scaleform::GFx::FontData::K   sf_hash.h:414
namespace f4m_142309670 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142309670

// @f4 0x1423096b0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashN   sf_hash.h:414
namespace f4m_1423096c0 {
struct HashBuckets
{
    size_t used;
    size_t mask;
};

struct HashTable
{
    HashBuckets* buckets;
};

struct BucketAllocator;
void Scaleform_HashSetBase_setRawCapacity_2(HashTable* table, BucketAllocator* allocator, size_t capacity);

void Scaleform_HashSetBase_CheckExpand_2(HashTable* table, BucketAllocator* allocator)
{
    HashBuckets* buckets = table->buckets;
    if (!buckets)
    {
        return Scaleform_HashSetBase_setRawCapacity_2(table, allocator, 8);
    }
    const size_t mask = buckets->mask;
    if (buckets->used * 5 > mask * 4 + 4)
    {
        return Scaleform_HashSetBase_setRawCapacity_2(table, allocator, mask * 2 + 2);
    }
}
}   // namespace f4m_1423096c0

// @f4 0x142309700
// Scaleform::HashSetBase<Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short> >,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned sh   sf_hash.h:236
namespace f4m_142309710 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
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
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_Clear(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142309710

// @f4 0x142309760
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair,float,Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> >,Scaleform::HashNode<Scaleform::GFx::FontData::K   sf_hash.h:236
namespace f4m_142309770 {
struct ResourceHeap;
struct ResourceHeapDispatch
{
    void* allocationMethods[12];
    void (*free)(ResourceHeap* heap, void* memory);
};

struct ResourceHeap
{
    const ResourceHeapDispatch* dispatch;
    void Free(void* memory) { dispatch->free(this, memory); }
};

extern ResourceHeap* Scaleform_Memory_pGlobalHeap;

struct ResourceHashEntry
{
    static const intptr_t Empty = -2;
    intptr_t next;
    const void* key;
    void* value;

    void Clear()
    {
        if (next != Empty)
            next = Empty;
    }
};

struct ResourceHashStorage
{
    size_t count;
    size_t bucketMask;
    ResourceHashEntry entries[1];
};

struct ResourceHash
{
    ResourceHashStorage* storage;

    void Scaleform_HashSetBase_Clear_2();
};

void ResourceHash::Scaleform_HashSetBase_Clear_2()
{
    if (storage)
    {
        const size_t mask = storage->bucketMask;
        for (size_t index = 0; index <= mask; ++index)
            storage->entries[index].Clear();

        Scaleform_Memory_pGlobalHeap->Free(storage);
        storage = 0;
    }
}
}   // namespace f4m_142309770

// @f4 0x1423097c0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashN   sf_hash.h:236
namespace f4m_1423097d0 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedNodeEntry {};

namespace GFx {

class ResourceId { public: int64_t id; };

class Resource
{
public:
    void Release();
};
class ImageResource : public Resource {};

template <class T>
class ResourcePtr
{
public:
    ~ResourcePtr() throw()
    {
        if (Type == 0 && pResource)
            pResource->Release();
    }
    int64_t pad;
    int Type;
    T* pResource;
};

}

template <class T> class FixedSizeHash {};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF {};
    C First;
    U Second;
};

typedef HashNode<GFx::ResourceId, GFx::ResourcePtr<GFx::ImageResource>, FixedSizeHash<GFx::ResourceId> > ImageNode_1423097d0;

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    ImageNode_1423097d0 value;      // 0x08
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1423097d0
template <>
void HashSetBase<ImageNode_1423097d0, ImageNode_1423097d0::NodeHashF, ImageNode_1423097d0::NodeAltHashF,
                 AllocatorLH<GFx::ResourceId, 261>, HashsetCachedNodeEntry<ImageNode_1423097d0, ImageNode_1423097d0::NodeHashF> >::Clear()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
            {
                entry.value.~HashNode();
                entry.nextInChain = -2;
            }
        }
        GlobalHeap::get().Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace f4m_1423097d0

// @f4 0x142309870
// Scaleform::Render::GlyphShape::Clear   render_font.h:71
namespace f4m_142309880 {
struct ArrayData;
void Scaleform_ArrayDataBase_Reserve_2(ArrayData* array, ArrayData* allocator, uint64_t size);

struct ArrayData {
    void* data;
    uint64_t size;
    uint64_t capacity;
};

struct ArrayOwner {
    void Render_GlyphShape_Clear();

    uint8_t unk00[0x60];
    ArrayData items;
};

// Empties the array, releasing its storage when it owns more than one slot.
void ArrayOwner::Render_GlyphShape_Clear() {
    ArrayData* array = &items;
    if (array->size > 0 && (array->capacity & ~static_cast<uint64_t>(1)) > 0) {
        Scaleform_ArrayDataBase_Reserve_2(array, array, 0);
    }
    array->size = 0;
}
}   // namespace f4m_142309880

// @f4 0x1423098b0
// Scaleform::ArrayPagedBase<unsigned char,12,256,Scaleform::AllocatorPagedLH_POD<unsigned char,261> >::ClearAndRelease   sf_arraypaged.h:155
namespace f4m_1423098c0 {
// The heap the engine allocates from.  src: reasoned name (the global heap the
// allocation helpers in this build share); its Free entry sits at vtable 0x60.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
};

extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct HeapPointerBlock {
    void* link00;
    void* link08;
    size_t count;
    void* link18;
    void** items;
};

void Scaleform_ArrayPagedBase_ClearAndRelease(HeapPointerBlock* self)
{
    if (self->count != 0) {
        void** item = self->items + self->count - 1;
        for (; self->count != 0; --item) {
            --self->count;
            Scaleform_Memory_pGlobalHeap->Free(*item);
        }
        --self->count;
        Scaleform_Memory_pGlobalHeap->Free(self->items);
    }
    self->link18 = 0;
    self->count = 0;
    self->link08 = 0;
    self->items = 0;
}
}   // namespace f4m_1423098c0

// @f4 0x142309940
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ClosePath   render_shapedatapacked.h:410
namespace f4m_142309950 {
struct ScrollTarget {
    void* view;
    float scale;
};

void Render_PathDataEncoder_WriteHLine(ScrollTarget* target, int32_t dx);
void Render_PathDataEncoder_WriteVLine(ScrollTarget* target, int32_t dy);
void Render_PathDataEncoder_WriteLine(ScrollTarget* target, int32_t dx, int32_t dy);

struct ScrollState {
    uint32_t unk00;
    int32_t x;
    int32_t y;
    int32_t currentX;
    int32_t currentY;
};

struct ScrollView {
    void Render_ShapeDataPacked_ClosePath(ScrollState* state);

    uint8_t unk00[0x10];
    void* view;
    uint8_t unk18[0x14];
    float scale;
};

// Scrolls by the difference between the wanted and current positions.
void ScrollView::Render_ShapeDataPacked_ClosePath(ScrollState* state) {
    ScrollTarget target;
    target.view = view;
    target.scale = scale;
    if (state->currentX == state->x && state->currentY == state->y) {
        return;
    }
    int32_t dx = state->x - state->currentX;
    int32_t dy = state->y - state->currentY;
    if (dy == 0) {
        Render_PathDataEncoder_WriteHLine(&target, dx);
    } else if (dx == 0) {
        Render_PathDataEncoder_WriteVLine(&target, dy);
    } else {
        Render_PathDataEncoder_WriteLine(&target, dx, dy);
    }
    state->currentX += dx;
    state->currentY += dy;
}
}   // namespace f4m_142309950

// @f4 0x1423099c0
// Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ClosePath   render_shapedatapacked.h:234
namespace f4m_1423099d0 {
void Render_PathDataEncoder_WriteHLine(uint64_t, uint32_t);
void Render_PathDataEncoder_WriteVLine(uint64_t, uint32_t);
void Render_PathDataEncoder_WriteLine(uint64_t, uint32_t, uint32_t);

void Render_ShapeDataPackedEncoder_ClosePath(uint64_t argument1,int64_t argument2)

{
  int value1;
  int value2;
  
  if ((*(int *)(argument2 + 0xc) != *(int *)(argument2 + 4)) ||
     (*(int *)(argument2 + 0x10) != *(int *)(argument2 + 8))) {
    value2 = *(int *)(argument2 + 4) - *(int *)(argument2 + 0xc);
    value1 = *(int *)(argument2 + 8) - *(int *)(argument2 + 0x10);
    if (value1 == 0) {
      Render_PathDataEncoder_WriteHLine((uint64_t)(argument1),(uint32_t)(value2));
    }
    else if (value2 == 0) {
      Render_PathDataEncoder_WriteVLine((uint64_t)(argument1),(uint32_t)(value1));
    }
    else {
      Render_PathDataEncoder_WriteLine((uint64_t)(argument1),(uint32_t)(value2),(uint32_t)(value1));
    }
    *(int *)(argument2 + 0xc) = *(int *)(argument2 + 0xc) + value2;
    *(int *)(argument2 + 0x10) = *(int *)(argument2 + 0x10) + value1;
  }
  return;
}
}   // namespace f4m_1423099d0

// @f4 0x142309a90
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase> >::Construct   sf_allocator.h:326
namespace f4m_142309aa0 {
void Scaleform_RefCountImpl_AddRef(void* value);

struct ReferenceHolder
{
    void* unknown000;
};

void Scaleform_ConstructorMov_Construct(ReferenceHolder* object, ReferenceHolder* source)
{
    if (object == NULL)
        return;
    void* value = source->unknown000;
    if (value != NULL)
        Scaleform_RefCountImpl_AddRef(value);
    object->unknown000 = source->unknown000;
}
}   // namespace f4m_142309aa0

// @f4 0x142309c90
// Scaleform::GFx::FontResource::CreateFontResourceKey   gfx_fontresource.cpp:1788
namespace f4m_142309ca0 {
// src: Scaleform's memory heap interface (Alloc is virtual 0x50)
class FUN_142309ca0_Heap
{
public:
    virtual void  Unk00();
    virtual void  Unk01();
    virtual void  Unk02();
    virtual void  Unk03();
    virtual void  Unk04();
    virtual void  Unk05();
    virtual void  Unk06();
    virtual void  Unk07();
    virtual void  Unk08();
    virtual void  Unk09();
    virtual void* Alloc(uint64_t size, uint64_t flags); // 0x50
};

extern FUN_142309ca0_Heap* Scaleform_Memory_pGlobalHeap; // the global heap
extern uint8_t             GFxSystemFontResourceKeyInterface_Instance_f[];

struct FUN_142309ca0_Object;
FUN_142309ca0_Object* GFx_GFxSystemFontResourceKey_ctor(void* memory, void* a, int32_t b, void* c); // constructor
void                  Scaleform_RefCountImpl_Release(FUN_142309ca0_Object* object);              // releases a reference

// Reasoned: builds a value holding a newly created object (the value keeps its own reference).
struct FUN_142309ca0_Value
{
    void                 GFx_ResourceKey_ctor(void* type, FUN_142309ca0_Object* object);
    FUN_142309ca0_Value* GFx_FontResource_CreateFontResourceKey(void* a, int32_t b, void* c);
};

FUN_142309ca0_Value* FUN_142309ca0_Value::GFx_FontResource_CreateFontResourceKey(void* a, int32_t b, void* c)
{
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x28, 0);
    FUN_142309ca0_Object* object = memory ? GFx_GFxSystemFontResourceKey_ctor(memory, a, b, c) : NULL;
    GFx_ResourceKey_ctor(GFxSystemFontResourceKeyInterface_Instance_f, object);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    return this;
}
}   // namespace f4m_142309ca0

// @f4 0x142309d90
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase> >::DestructArray   sf_allocator.h:365
namespace f4m_142309da0 {
struct Item_142309da0;

void Scaleform_RefCountImpl_Release(Item_142309da0* item) throw();

void Scaleform_ConstructorMov_DestructArray(Item_142309da0** items, size_t count)
{
    Item_142309da0** p = items - 1;
    p += count;
    for (size_t i = count; i != 0; --i)
    {
        Item_142309da0* item = *p;
        if (item)
            Scaleform_RefCountImpl_Release(item);
        --p;
    }
}
}   // namespace f4m_142309da0

// @f4 0x142309eb0
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::EndPath   render_shapedatapacked.h:416
namespace f4m_142309ec0 {
namespace Scaleform {

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
    uint64_t GetCapacity() const { return Capacity; }
};

template <class T, int SID> struct AllocatorLH_POD {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    uint64_t Size;          // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, uint64_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
    {
        uint64_t oldSize = Size;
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
        uint64_t newSize = Size + 1;
        ResizeNoConstruct(this, newSize);
        Data[newSize - 1] = val;
    }
};

template <class T, int SID, class SizePolicy>
struct ArrayLH_POD
{
    ArrayDataBase<T, AllocatorLH_POD<T, SID>, SizePolicy> Data;
    void PushBack(const T& val) { Data.PushBack(val); }
};

namespace Render {

class ShapeDataInterface
{
public:
    virtual ~ShapeDataInterface();
    long RefCount;      // 0x08
};

template <class ContainerType>
class ShapeDataPacked : public ShapeDataInterface
{
public:
    void EndPath();
    ContainerType* pContainer;      // 0x10
};

// src: PC_PDB_2019 0x142309ec0
template <>
void ShapeDataPacked<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::EndPath()
{
    pContainer->PushBack(0xf);
}

}
}
}   // namespace f4m_142309ec0

// @f4 0x142309f10
// Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::EndPath   render_shapedatapacked.h:249
namespace f4m_142309f20 {
// Reallocates the byte array to the requested capacity.  src: reasoned name
extern "C" void Scaleform_ArrayDataBase_Reserve_2(void* array, void* dummy, uint64_t capacity);

// A growable byte array: heap block, element count and capacity.  src: reasoned name
struct ByteArray {
    uint8_t* data;      // +0x00
    uint64_t size;      // +0x08
    uint64_t capacity;  // +0x10

    // Makes room for newSize elements, compacting or growing the heap block.
    __forceinline void Resize(uint64_t newSize)
    {
        if (newSize < size) {
            if (newSize < (capacity >> 1))
                Scaleform_ArrayDataBase_Reserve_2(this, this, newSize);
        } else if (newSize > capacity) {
            Scaleform_ArrayDataBase_Reserve_2(this, this, newSize + (newSize >> 2));
        }
        size = newSize;
    }

    // Appends one byte.
    void PushBack(uint8_t value)
    {
        Resize(size + 1);
        data[size - 1] = value;
    }
};

// Appends one 0x0f byte to the array reached through the holder.
void Render_ShapeDataPackedEncoder_EndPath(ByteArray** holder)
{
    (*holder)->PushBack(0xf);
}
}   // namespace f4m_142309f20

// @f4 0x142309f70
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::EndShape   render_shapedatapacked.h:422
namespace f4m_142309f80 {
struct ArrayData
{
    uint8_t* volatile m0; // +0x0
    uint64_t m8; // +0x8
    uint64_t m10; // +0x10
};

extern "C" void Scaleform_ArrayDataBase_Reserve_2(ArrayData*, ArrayData*, uint64_t);

void Render_ShapeDataPacked_EndShape(void* shape)
{
    uint64_t oldSize;
    
    ArrayData* __restrict data;

    data = *(ArrayData**)(((uint8_t*)shape) + 0x10);
    oldSize = data->m8;
    uint64_t newSize = oldSize + 1;
    if (newSize < oldSize) {
        if (newSize < (data->m10 >> 1))
            Scaleform_ArrayDataBase_Reserve_2(data, data, newSize);
    } else {
        if (newSize > data->m10)
            Scaleform_ArrayDataBase_Reserve_2(data, data, newSize + (newSize >> 2));
    }
    data->m8 = newSize;
    *(data->m0 + newSize - 1) = 0;
}
}   // namespace f4m_142309f80

// @f4 0x142309fd0
// Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::EndShape   render_shapedatapacked.h:255
namespace f4m_142309fe0 {
namespace Scaleform {

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
    uint64_t GetCapacity() const { return Capacity; }
};

template <class T, int SID> struct AllocatorLH_POD {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    uint64_t Size;          // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, uint64_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
    {
        uint64_t oldSize = Size;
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
        Data[Size - 1] = val;
    }
};

template <class T, int SID, class SizePolicy>
struct ArrayLH_POD
{
    ArrayDataBase<T, AllocatorLH_POD<T, SID>, SizePolicy> Data;
    void PushBack(const T& val) { Data.PushBack(val); }
};

namespace Render {

template <class ContainerType>
class PathDataEncoder
{
public:
    void WriteChar(char v) { pData->PushBack((unsigned char)v); }
    ContainerType* pData;
};

template <class ContainerType>
class ShapeDataPackedEncoder
{
public:
    void EndShape();
    PathDataEncoder<ContainerType> Encoder;
    float Multiplier;
};

// src: PC_PDB_2019 0x142309fe0
template <>
void ShapeDataPackedEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::EndShape()
{
    Encoder.WriteChar(0);
}

}
}
}   // namespace f4m_142309fe0

// @f4 0x14230a050
// Scaleform::Hash<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short>,Scaleform::AllocatorLH<unsigned short,261>,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHa   sf_hash.h:1321
namespace f4m_14230a060 {
// src: PC_PDB_2019 0x14230a060
// Scaleform Hash<UInt16, UInt16>::Get (const): looks the code up (identity hash); when found, optionally copies its
// mapped value out and returns true, otherwise returns false.

namespace Scaleform
{
template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        __int64 index = findIndexCore(key, AltHashF()(key) & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    bool Get(const C& key, U* pvalue) const;

    Container mHash;
};

typedef HashNode<unsigned short, unsigned short, IdentityHash<unsigned short> > CodeNode;
typedef HashsetNodeEntry<CodeNode, CodeNode::NodeHashF> CodeEntry;
typedef AllocatorLH<unsigned short, 261> CodeAllocator;
typedef HashSet<CodeNode, CodeNode::NodeHashF, CodeNode::NodeAltHashF, CodeAllocator, CodeEntry> CodeSet;

template <>
bool Hash<unsigned short, unsigned short, IdentityHash<unsigned short>, CodeAllocator, CodeNode, CodeEntry, CodeSet>::Get(
    const unsigned short& key, unsigned short* pvalue) const
{
    const CodeNode* p = mHash.GetAlt(key);
    if (p)
    {
        if (pvalue)
            *pvalue = p->Second;
        return true;
    }
    return false;
}
}
}   // namespace f4m_14230a060

// @f4 0x14230a0b0
// Scaleform::Hash<Scaleform::GFx::FontData::KerningPair,float,Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair>,Scaleform::AllocatorLH<Scaleform::GFx::FontData::KerningPair,261>,Scaleform:   sf_hash.h:1321
namespace f4m_14230a0c0 {
struct Arg2;
struct Object;
struct Type2_0;

struct Arg2
{
	unsigned int u0;
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	char pad00[0x4];
	unsigned int u4;
};

unsigned __int64 Scaleform_HashSetBase_findIndexAlt();

unsigned char Scaleform_Hash_Get(Object* apThis, void*, Arg2* apArg2)
{
	unsigned __int64 r0 = Scaleform_HashSetBase_findIndexAlt();
	Type2_0* v2;
	v2 = (Type2_0*)r0;
	if ((__int64)r0 >= 0)
	{
	Type2_0* v0 = (Type2_0*)&apThis->p0[(r0 * 3) + 4];
	if (v0)
	{
	if (apArg2)
	{
	unsigned int v1 = v0->u4;
	apArg2->u0 = v1;
	}
	return 1;
	}
	v2 = (Type2_0*)apThis->p0;
	}
	return 0;
}
}   // namespace f4m_14230a0c0

// @f4 0x14230a1b0
// Scaleform::GFx::FontData::GetAdvance   gfx_fontresource.cpp:693
namespace f4m_14230a1c0 {
// src: Scaleform GFx 4.3.28, GFx/GFx_FontResource.cpp, FontData::GetAdvance
namespace Scaleform
{
typedef unsigned __int64 UPInt;

template <class T>
class ArrayStub
{
public:
    T* pData;
    UPInt Size;
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return pData[i]; }
};

namespace Render
{
class Font
{
public:
    virtual ~Font();
    virtual void unk01() const;
    virtual void unk02() const;
    virtual void unk03() const;
    virtual void unk04() const;
    virtual void unk05() const;
    virtual void unk06() const;
    virtual void unk07() const;
    virtual void unk08() const;
    virtual void unk09() const;
    virtual void unk10() const;
    virtual void unk11() const;
    virtual void unk12() const;
    virtual void unk13() const;
    virtual void unk14() const;
    virtual void unk15() const;
    virtual void unk16() const;
    virtual void unk17() const;
    virtual void unk18() const;
    virtual void unk19() const;
    virtual void unk20() const;
    virtual float GetNominalGlyphWidth() const;
    unsigned char FontBase[48];
};
}

namespace GFx
{
class FontData : public Render::Font
{
public:
    struct AdvanceEntry
    {
        float Advance;
        short Left;
        short Pad;
        int Pad2;
    };

    float GetAdvance(unsigned glyphIndex) const;

    char* Name;
    void* pTGData;
    ArrayStub<void*> Glyphs;
    UPInt GlyphsCap;
    void* CodeTable;
    ArrayStub<AdvanceEntry> AdvanceTable;
};

extern bool Logged;

float FontData::GetAdvance(unsigned glyphIndex) const
{
    const FontData* __restrict self = this;

    if ((glyphIndex & 0xFFFF) == 0xFFFF)
        return self->GetNominalGlyphWidth();

    if (self->AdvanceTable.GetSize() == 0)
    {
        if (Logged == false)
        {
            Logged = true;
        }
        return self->GetNominalGlyphWidth();
    }

    if (glyphIndex < self->AdvanceTable.GetSize())
    {
        return self->AdvanceTable[glyphIndex].Advance;
    }
    return 0;
}
}
} // Scaleform
}   // namespace f4m_14230a1c0

// @f4 0x14230a210
// Scaleform::GFx::FontDataBound::GetAdvance   gfx_fontresource.h:469
namespace f4m_14230a220 {
// GFx_FontDataBound_GetAdvance: calls virtual function 3 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230a220 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();  // 18
};

struct Object_14230a220 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230a220* inner;  // 38

    void GFx_FontDataBound_GetAdvance();
};

void Object_14230a220::GFx_FontDataBound_GetAdvance()
{
    inner->Unk03();
}
}   // namespace f4m_14230a220

// @f4 0x14230a220
// Scaleform::GFx::FontDataCompactedGfx::GetAdvance   gfx_fontresource.cpp:1513
namespace f4m_14230a230 {
namespace Scaleform {

typedef unsigned char UInt8;
typedef short SInt16;
typedef unsigned int UInt32;

namespace Render {

// The font interface of the renderer.  src: RTTI
class Font {
public:
    virtual ~Font();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual float GetNominalGlyphWidth() const;
    virtual float GetAdvance(unsigned glyphIndex) const = 0;

    char FontPad[48];
};

}  // namespace Render

// A plain byte array.
template <class T, int SID>
class ArrayUnsafeLH_POD {
public:
    const T& ValueAt(unsigned i) const { return Data[i]; }

    T* Data;
    size_t Size;
    size_t Policy;
};

namespace GFx {

// A font packed into a byte array.
template <class ContainerType>
class CompactedFont {
public:
    SInt16 ReadSInt16(unsigned pos) const
    {
        return Font->ValueAt(pos) | SInt16(Font->ValueAt(pos + 1) << 8);
    }

    UInt32 GetGlyphAdvance(unsigned glyphIndex) const
    {
        return ReadSInt16(GlyphInfoTable + glyphIndex * 8 + 2);
    }

    UInt32 GetNominalSize() const { return NominalSize; }

    char Pad00[16];
    const ContainerType* Font;
    char Pad18[4];
    UInt32 GlyphInfoTable;
    char Pad20[36];
    UInt32 NominalSize;
    char Pad48[8];
};

// A font whose glyph data is stored compacted.
class FontDataCompactedGfx : public Render::Font {
public:
    virtual float GetAdvance(unsigned glyphIndex) const;

    ArrayUnsafeLH_POD<UInt8, 261> Container;
    CompactedFont<ArrayUnsafeLH_POD<UInt8, 261> > CompactedFontValue;
};

// The advance of a glyph, scaled to 1024 units.  src: PC_PDB_2019 0x14230a230
float FontDataCompactedGfx::GetAdvance(unsigned glyphIndex) const
{
    if ((glyphIndex & 0xFFFF) == 0xFFFF)
        return GetNominalGlyphWidth();
    return float(CompactedFontValue.GetGlyphAdvance(glyphIndex)) * 1024.0f / float(CompactedFontValue.GetNominalSize());
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14230a230

// @f4 0x14230a280
// Scaleform::GFx::FontDataCompactedSwf::GetAdvance   gfx_fontresource.cpp:1378
namespace f4m_14230a290 {
namespace Scaleform {
typedef unsigned char UByte;
typedef short SInt16;
typedef unsigned short UInt16;
typedef size_t UPInt;

template <class T, int PageSh>
class ArrayPagedBase {
public:
    enum PageConsts {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    const T& operator[](UPInt i) const { return Pages[i >> PageShift][PageMask & i]; }

    void* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

namespace Render {

template <class ContainerType>
class PathDataDecoder {
public:
    int ReadSInt16fixlen(unsigned pos) const
    {
        return SInt16(Data[pos + 1] << 8) | Data[pos];
    }

    const ContainerType& Data;
};

template <class ContainerType>
class CompactedFont {
public:
    unsigned GetNumGlyphs() const { return NumGlyphs; }
    unsigned GetNominalSize() const { return NominalSize; }

    const ContainerType& Data;
    PathDataDecoder<ContainerType> Decoder;
    unsigned NumGlyphs;
    unsigned GlyphInfoTable;
    unsigned KerningTable;
    unsigned NumKerningPairs;
    unsigned NumChars;
    unsigned CharTable;
    unsigned NameOffset;
    unsigned NameLength;
    unsigned Flags;
    unsigned FontOffset;
    unsigned FontLength;
    unsigned NominalSize;
};

class Font {
public:
    virtual ~Font();
    virtual void Unk01() throw();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual float GetNominalGlyphWidth() const;
    virtual float GetAdvance(unsigned glyphIndex) const;

    char unk08[0x60];
};
}

namespace GFx {

class FontDataCompactedSwf : public Render::Font {
public:
    typedef ArrayPagedBase<UByte, 12> ContainerType;
    typedef Render::CompactedFont<ContainerType> CompactedFontType;

    virtual float GetAdvance(unsigned glyphIndex) const;

    CompactedFontType CompactFont;
};
}
}

extern float DAT_142c57bbc;

float Scaleform::GFx::FontDataCompactedSwf::GetAdvance(unsigned glyphIndex) const
{
    if ((glyphIndex & 0xFFFF) == 0xFFFF || glyphIndex >= (&CompactFont.NumGlyphs)[0]) {
        return GetNominalGlyphWidth();
    }

    unsigned offset;
    auto* __restrict fieldPtr1 = &CompactFont.GlyphInfoTable;
    offset = (fieldPtr1)[0] + glyphIndex * 8 + 2;
    uint32_t high = CompactFont.Decoder.Data[offset];

    float result;
    result = (float)((SInt16)((CompactFont.Decoder.Data[offset + 1]) << 8) | high);
    result *= DAT_142c57bbc;
    result /= ((float)((&CompactFont.NominalSize)[0]));
    return result;
}
}   // namespace f4m_14230a290

// @f4 0x14230a310
// Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetAdvanceInt   gfx_fontcompactor.h:331
namespace f4m_14230a320 {
namespace Scaleform {
template<class T,unsigned Shift,unsigned PageCount,unsigned Stat> class ArrayPagedLH_POD {public:unsigned __int64 field00,field08,field10,field18;T** Pages;T operator[](size_t index)const{return Pages[index>>Shift][index&((1u<<Shift)-1)];}};
namespace GFx {
template<class A> class PathDataDecoder {public:A const* Data;unsigned ReadS16(unsigned pos)const{return unsigned((*Data)[pos])|int(static_cast<short>(unsigned((*Data)[pos+1])<<8));}};
template<class A> class CompactedFont {public:unsigned __int64 field00,field08;PathDataDecoder<A> Decoder;unsigned NumGlyphs,GlyphInfoTablePos;unsigned GetAdvanceInt(unsigned glyphIndex)const;};
// src: PC_PDB_2019 0x14230a320
template<> unsigned CompactedFont<ArrayPagedLH_POD<unsigned char,12,256,261> >::GetAdvanceInt(unsigned glyphIndex)const{return Decoder.ReadS16((GlyphInfoTablePos+glyphIndex*8)+2);}
}}
}   // namespace f4m_14230a320

// @f4 0x14230a360
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetAdvanceInt   gfx_fontcompactor.h:331
namespace f4m_14230a370 {
uint32_t GFx_CompactedFont_GetAdvanceInt(int64_t argument1,int argument2)



{

  uint32_t value1;

  

  value1 = argument2 * 8 + 2 + *(int *)(argument1 + 0x1c);

  return (int)(short)((uint16_t)*(uint8_t *)((uint64_t)(value1 + 1) + **(int64_t **)(argument1 + 0x10)) <<

                     8) | (uint32_t)*(uint8_t *)((uint64_t)value1 + **(int64_t **)(argument1 + 0x10));

}
}   // namespace f4m_14230a370

// @f4 0x14230a390
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetAscent   gfx_fontcompactor.h:262
namespace f4m_14230a3a0 {
struct Obj {
    char m_pad[0x48];
    float m_value;
};

float GFx_CompactedFont_GetAscent(Obj* self) { return self->m_value; }
}   // namespace f4m_14230a3a0

// @f4 0x14230a3a0
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetBounds   gfx_fontcompactor.h:142
namespace f4m_14230a3b0 {
// src: reasoned name. Converts four signed 16-bit fields to floats and returns the output.
struct Src
{
    uint8_t pad[0xc]; // 0x00
    int16_t a;   // 0x0c
    int16_t b;   // 0x0e
    int16_t c;   // 0x10
    int16_t d;   // 0x12
};
struct F4 { float w, x, y, z; };
float* GFx_GlyphPathIterator_GetBounds(Src* src, float* out)
{
    F4 f;
    f.w = (float)src->a;
    f.x = (float)src->b;
    f.y = (float)src->c;
    f.z = (float)src->d;
    out[0] = f.w;
    out[1] = f.x;
    out[2] = f.y;
    out[3] = f.z;
    return out;
}
}   // namespace f4m_14230a3b0

// @f4 0x14230a3f0
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetBounds   gfx_fontcompactor.h:142
namespace f4m_14230a400 {
// src: reasoned name. Converts four signed 16-bit fields to floats and returns the output.
struct Src
{
    uint8_t pad[0xc]; // 0x00
    int16_t a;   // 0x0c
    int16_t b;   // 0x0e
    int16_t c;   // 0x10
    int16_t d;   // 0x12
};
struct F4 { float w, x, y, z; };
float* GFx_GlyphPathIterator_GetBounds_2(Src* src, float* out)
{
    F4 f;
    f.w = (float)src->a;
    f.x = (float)src->b;
    f.y = (float)src->c;
    f.z = (float)src->d;
    out[0] = f.w;
    out[1] = f.x;
    out[2] = f.y;
    out[3] = f.z;
    return out;
}
}   // namespace f4m_14230a400

// @f4 0x14230a440
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair,float,Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> >,Scaleform::HashNode<Scaleform::GFx::   sf_hash.h:1240
namespace f4m_14230a450 {
// Scaleform_HashsetCachedNodeEntry_GetCachedHash: returns the pointer field at offset 0x8.
// src: reasoned name from the field access shape.
struct Unk14230a450 {
    void* f00;
    void* value08;
};

void* Scaleform_HashsetCachedNodeEntry_GetCachedHash(Unk14230a450* self) {
    return self->value08;
}
}   // namespace f4m_14230a450

// @f4 0x14230a450
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scale   sf_hash.h:1240
namespace f4m_14230a460 {
// Stand-in for the owning class; only the field this getter reads is known.
class Unk14230A460 {
public:
    void* unk00;
    void* unk08;

    void* Scaleform_HashsetCachedNodeEntry_GetCachedHash_2();
};

// Returns the pointer held at offset 8 of the object.
void* Unk14230A460::Scaleform_HashsetCachedNodeEntry_GetCachedHash_2()
{
    return unk08;
}
}   // namespace f4m_14230a460

// @f4 0x14230a460
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short> >,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsign   sf_hash.h:1205
namespace f4m_14230a470 {
// Object whose 16-bit field at +8 is read through a mask.
struct MaskedFlagsHolder {
    uint64_t unk00;
    uint16_t unk08;
};

static_assert(offsetof(MaskedFlagsHolder, unk08) == 8, "field offset");

// Returns the 16-bit field at +8, zero-extended and masked by the given bits.
uint64_t Scaleform_HashsetNodeEntry_GetCachedHash(MaskedFlagsHolder* obj, uint64_t mask) {
    return obj->unk08 & mask;
}
}   // namespace f4m_14230a470

// @f4 0x14230a470
// Scaleform::ArrayDataBase<int,Scaleform::AllocatorGH<int,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_14230a480 {
// Scaleform_ArrayDataBase_GetCapacity: 5-byte leaf getter at offset 0x10 (src: reasoned from mov rax,[rcx+0x10]; ret).
struct GetterSelf14230a480 {
    long long unk00, unk08;
    long long value;
};

long long Scaleform_ArrayDataBase_GetCapacity(GetterSelf14230a480* self)
{
    return self->value;
}
}   // namespace f4m_14230a480

// @f4 0x14230a480
// Scaleform::ArrayDataBase<Scaleform::GFx::FontData::AdvanceEntry,Scaleform::AllocatorLH<Scaleform::GFx::FontData::AdvanceEntry,261>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_14230a490 {
// Scaleform_ArrayDataBase_GetCapacity_2: returns the pointer field at offset 0x10.
// src: reasoned name from the field access shape.
struct Unk14230a490 {
    void* f00;
    void* f08;
    void* value10;
};

void* Scaleform_ArrayDataBase_GetCapacity_2(Unk14230a490* self) {
    return self->value10;
}
}   // namespace f4m_14230a490

// @f4 0x14230a490
// Scaleform::ArrayDataBase<Scaleform::GFx::`anonymous namespace'::Range,Scaleform::AllocatorGH<Scaleform::GFx::`anonymous namespace'::Range,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_14230a4a0 {
// Scaleform_ArrayDataBase_GetCapacity_3: returns the pointer field at offset 0x10.
// src: reasoned name from the field access shape.
struct Unk14230a4a0 {
    void* f00;
    void* f08;
    void* value10;
};

void* Scaleform_ArrayDataBase_GetCapacity_3(Unk14230a4a0* self) {
    return self->value10;
}
}   // namespace f4m_14230a4a0

// @f4 0x14230a4a0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,261>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_14230a4b0 {
// Scaleform_ArrayDataBase_GetCapacity_4: returns the pointer field at offset 0x10.
// src: reasoned name from the field access shape.
struct Unk14230a4b0 {
    void* f00;
    void* f08;
    void* value10;
};

void* Scaleform_ArrayDataBase_GetCapacity_4(Unk14230a4b0* self) {
    return self->value10;
}
}   // namespace f4m_14230a4b0

// @f4 0x14230a4b0
// Scaleform::Render::Font::GetCharRanges   render_font.h:288
namespace f4m_14230a4c0 {
extern unsigned char DAT_142c4bb83[];
void Scaleform_String_ctor(void*, void*);

void* Render_Font_GetCharRanges(void* apArg1, void* apArg2)
{
    Scaleform_String_ctor(apArg2, DAT_142c4bb83);
    return apArg2;
}
}   // namespace f4m_14230a4c0

// @f4 0x14230a6f0
// Scaleform::GFx::FontDataBound::GetCharRanges   gfx_fontresource.h:547
namespace f4m_14230a700 {
struct Object;
class Type1_38;

struct Object
{
	char pad00[0x38];
	Type1_38* p38;
};

class Type1_38
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
};



unsigned __int64 GFx_FontDataBound_GetCharRanges(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->p38->V20();
	return auiArg1;
}
}   // namespace f4m_14230a700

// @f4 0x14230a710
// Scaleform::GFx::FontDataCompactedGfx::GetCharRanges   gfx_fontresource.cpp:1557
namespace f4m_14230a720 {
void Scaleform_GFx_GetCharRanges(void*, void*);

void* GFx_FontDataCompactedGfx_GetCharRanges(void* apArg1, void* apArg2)
{
    Scaleform_GFx_GetCharRanges(apArg2, apArg1);
    return apArg2;
}
}   // namespace f4m_14230a720

// @f4 0x14230a730
// Scaleform::GFx::FontDataCompactedSwf::GetCharRanges   gfx_fontresource.cpp:1424
namespace f4m_14230a740 {
void Scaleform_GFx_GetCharRanges_2(void*, void*);

void* GFx_FontDataCompactedSwf_GetCharRanges(void* apArg1, void* apArg2)
{
    Scaleform_GFx_GetCharRanges_2(apArg2, apArg1);
    return apArg2;
}
}   // namespace f4m_14230a740

// @f4 0x14230a750
// Scaleform::Render::Font::GetCharValue   render_font.h:279
namespace f4m_14230a760 {
// Always returns -1.
int32_t Render_Font_GetCharValue()
{
    return -1;
}
}   // namespace f4m_14230a760

// @f4 0x14230a760
// Scaleform::GFx::FontData::GetCharValue   gfx_fontresource.cpp:674
namespace f4m_14230a770 {
// src: PC_PDB_2019 0x14230a770
// Scaleform::GFx::FontData::GetCharValue
namespace Scaleform { namespace GFx {
struct CodeTableNode { unsigned short First; unsigned short Second; };
struct CodeTableEntry { long long NextInChain; CodeTableNode Value; char pad[4]; };
struct CodeTableData { unsigned __int64 EntryCount; unsigned __int64 SizeMask; CodeTableEntry Entries[1]; };
struct CodeTable;
struct ConstIterator {
    const CodeTable* pHash; long long Index;
    inline ConstIterator(const CodeTable* h, long long i) : pHash(h), Index(i) {}

    inline bool IsEnd() const;
    inline const CodeTableNode& operator*() const;
    inline const CodeTableNode* operator->() const;
    inline void operator++();
};
struct CodeTable {
    CodeTableData* pTable;
    inline ConstIterator Begin() const {
        if (!pTable) return ConstIterator(0, 0);
        unsigned __int64 index = 0;
        while (index <= pTable->SizeMask && pTable->Entries[index].NextInChain == -2) ++index;
        return ConstIterator(this, index);
    }
};
inline bool ConstIterator::IsEnd() const { return !pHash || !pHash->pTable || Index > (long long)pHash->pTable->SizeMask; }
inline const CodeTableNode& ConstIterator::operator*() const { return pHash->pTable->Entries[Index].Value; }
inline const CodeTableNode* ConstIterator::operator->() const { return &pHash->pTable->Entries[Index].Value; }
inline void ConstIterator::operator++() {
    if (Index <= (long long)pHash->pTable->SizeMask) {
        ++Index;
        while ((unsigned long long)Index <= pHash->pTable->SizeMask && pHash->pTable->Entries[Index].NextInChain == -2) ++Index;
    }
}
class FontData {
public:
    virtual ~FontData();
    char pad[0x58];
    CodeTable mCodeTable;
    virtual int GetCharValue(unsigned int glyphIndex) const;
};
int FontData::GetCharValue(unsigned int glyphIndex) const {
    ConstIterator tmp = mCodeTable.Begin();
    ConstIterator iter = tmp;
    while (!iter.IsEnd()) {
        if (iter->Second == glyphIndex) return iter->First;
        ++iter;
    }
    return -1;
}
} } // namespaces
}   // namespace f4m_14230a770

// @f4 0x14230a820
// Scaleform::GFx::FontDataBound::GetCharValue   gfx_fontresource.h:536
namespace f4m_14230a830 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void target();
};
struct Obj {
    char m_pad[0x38];
    Base* m_obj;
};

void GFx_FontDataBound_GetCharValue(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14230a830

// @f4 0x14230a830
// Scaleform::GFx::FontDataCompactedGfx::GetCharValue   gfx_fontresource.cpp:1500
namespace f4m_14230a840 {
struct Data
{
    uint8_t unknown000[0x60];
    uint8_t** buffer;
    uint32_t count;
    uint32_t unknown06c;
};

uint32_t GFx_FontDataCompactedGfx_GetCharValue(Data* object, uint32_t index)
{
    if (index < object->count)
    {
        uint32_t offset = object->unknown06c + index * 8;
        uint8_t* base = *object->buffer;
        uint32_t high = base[offset + 1];
        uint32_t low = base[offset];
        return (high << 8) | low;
    }
    return -1;
}
}   // namespace f4m_14230a840

// @f4 0x14230a860
// Scaleform::GFx::FontDataCompactedSwf::GetCharValue   gfx_fontresource.cpp:1365
namespace f4m_14230a870 {
// src: PC_PDB_2019 0x14230a870

namespace Scaleform
{
    template <class T, int S, int P, int M>
    class ArrayPagedLH_POD
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        T** Pages;

        const T& operator[](size_t i) const
        {
            return Pages[i >> S][i & ((1 << S) - 1)];
        }
    };

    namespace Render
    {
        class Font
        {
        public:
            virtual ~Font() {}
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
        };
    }

    namespace GFx
    {
        template <class ContainerType>
        class CompactedFont
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
            const ContainerType* pContainer;
            uint32_t NumGlyphs;
            uint32_t GlyphInfoTablePos;

            unsigned int ReadUInt16(unsigned int pos) const
            {
                unsigned int lo = (*pContainer)[pos];
                unsigned int hi = (*pContainer)[pos + 1];
                return (hi << 8) | lo;
            }

            int GetGlyphCode(unsigned int glyphIndex) const
            {
                if (glyphIndex < NumGlyphs)
                {
                    return (int)ReadUInt16(GlyphInfoTablePos + glyphIndex * 8);
                }
                return -1;
            }
        };

        class FontDataCompactedSwf : public Render::Font
        {
        public:
            ArrayPagedLH_POD<unsigned char, 12, 256, 261> Container;
            CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > CompactedFontValue;

            virtual int GetCharValue(unsigned int glyphIndex) const;
        };

        int FontDataCompactedSwf::GetCharValue(unsigned int glyphIndex) const
        {
            return CompactedFontValue.GetGlyphCode(glyphIndex);
        }
    }
}
}   // namespace f4m_14230a870

// @f4 0x14230a8b0
// Scaleform::Render::Font::GetCodePage   render_font.h:310
namespace f4m_14230a8c0 {
struct Record_14230a8c0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
};
unsigned int Render_Font_GetCodePage(const Record_14230a8c0* record)
{
    return record->unk1c & 0x300u;
}
}   // namespace f4m_14230a8c0

// @f4 0x14230a8c0
// Scaleform::GFx::FontDataCompactedGfx::GetCompactedFont   gfx_fontresource.h:434
namespace f4m_14230a8d0 {
// GFx_FontDataCompactedGfx_GetCompactedFont: returns the address of the sub-object at offset 0x50.
// src: reasoned name from the field access shape.
struct Unk14230a8d0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    char  value50;
};

void* GFx_FontDataCompactedGfx_GetCompactedFont(Unk14230a8d0* self) {
    return &self->value50;
}
}   // namespace f4m_14230a8d0

// @f4 0x14230a8d0
// Scaleform::GFx::FontDataCompactedSwf::GetCompactedFont   gfx_fontresource.h:378
namespace f4m_14230a8e0 {
// GFx_FontDataCompactedSwf_GetCompactedFont: returns the address of the sub-object at offset 0x60.
// src: reasoned name from the field access shape.
struct Unk14230a8e0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    char  value60;
};

void* GFx_FontDataCompactedSwf_GetCompactedFont(Unk14230a8e0* self) {
    return &self->value60;
}
}   // namespace f4m_14230a8e0

// @f4 0x14230a8e0
// Scaleform::GFx::FontDataCompactedGfx::GetContainer   gfx_fontresource.h:433
namespace f4m_14230a8f0 {
// GFx_FontDataCompactedGfx_GetContainer: returns the address of the sub-object at offset 0x38.
// src: reasoned name from the field access shape.
struct Unk14230a8f0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    char  value38;
};

void* GFx_FontDataCompactedGfx_GetContainer(Unk14230a8f0* self) {
    return &self->value38;
}
}   // namespace f4m_14230a8f0

// @f4 0x14230a8f0
// Scaleform::GFx::FontDataCompactedSwf::GetContainer   gfx_fontresource.h:377
namespace f4m_14230a900 {
// GFx_FontDataCompactedSwf_GetContainer: returns the address of the sub-object at offset 0x38.
// src: reasoned name from the field access shape.
struct Unk14230a900 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    char  value38;
};

void* GFx_FontDataCompactedSwf_GetContainer(Unk14230a900* self) {
    return &self->value38;
}
}   // namespace f4m_14230a900

// @f4 0x14230a900
// Scaleform::GFx::PathDataDecoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetData   gfx_pathdatastorage.h:215
namespace f4m_14230a910 {
__int64 GFx_PathDataDecoder_GetData(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14230a910

// @f4 0x14230a910
// Scaleform::GFx::PathDataDecoder<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetData   gfx_pathdatastorage.h:215
namespace f4m_14230a920 {
__int64 GFx_PathDataDecoder_GetData_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14230a920

// @f4 0x14230a920
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetDescent   gfx_fontcompactor.h:263
namespace f4m_14230a930 {
struct Obj {
    char m_pad[0x4c];
    float m_value;
};

float GFx_CompactedFont_GetDescent(Obj* self) { return self->m_value; }
}   // namespace f4m_14230a930

// @f4 0x14230a930
// Scaleform::GFx::Stream::GetFileName   gfx_stream.h:150
namespace f4m_14230a940 {
// GFx_Stream_GetFileName: returns the address of the sub-object at offset 0x30.
// src: reasoned name from the field access shape.
struct Unk14230a940 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    char  value30;
};

void* GFx_Stream_GetFileName(Unk14230a940* self) {
    return &self->value30;
}
}   // namespace f4m_14230a940

// @f4 0x14230a940
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetFontFlags   gfx_fontcompactor.h:267
namespace f4m_14230a950 {
struct Record_14230a950
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
};
int GFx_CompactedFont_GetFontFlags(const Record_14230a950* record)
{
    return record->unk40;
}
}   // namespace f4m_14230a950

// @f4 0x14230a950
// Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetGlyphBounds   gfx_fontcompactor.h:396
namespace f4m_14230a960 {
// src: PC_PDB_2019 0x14230a960 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (layout)
    template <class T, int Id>
    class AllocatorPagedLH_POD
    {
        uint8_t unknown000[0x8];
    };

    // src: PDB 1.10.155 (base, members, ValueAt)
    template <class T, int Shift, int Count, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        T ValueAt(unsigned __int64 index) const { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    template <class T, int Shift, int Count, int Id>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, Shift, Count, AllocatorPagedLH_POD<T, Id> >
    {
    };

    namespace Render
    {
        template <class T> class RectData;
        template <class T> class Rect;

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, constructor, SetRect, operator=)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            Rect(float left, float top, float right, float bottom) { SetRect(left, top, right, bottom); }

            void SetRect(float left, float top, float right, float bottom)
            {
                x1 = left;
                y1 = top;
                x2 = right;
                y2 = bottom;
            }
            void SetRect(const Rect& rect) { SetRect(rect.x1, rect.y1, rect.x2, rect.y2); }

            const Rect& operator=(const Rect& rect)
            {
                SetRect(rect);
                return *this;
            }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (RangeType value)
        struct PathDataTypes
        {
            enum RangeType
            {
                MaxUInt7 = 0x7f
            };
        };

        // src: PDB 1.10.155 (base, member, constructor, GetData, ReadUInt32fixlen, ReadSInt16fixlen, ReadSInt15)
        template <class Container>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            PathDataDecoder(const Container& data) : Data(&data) {}

            const Container& GetData() const { return *Data; }

            unsigned int ReadUInt32fixlen(unsigned int pos) const
            {
                return Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8) | (Data->ValueAt(pos + 2) << 16) |
                       (Data->ValueAt(pos + 3) << 24);
            }

            int ReadSInt16fixlen(unsigned int pos) const
            {
                return short(Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8));
            }

            // a 15-bit signed value in one byte (low bit clear) or two (low bit set)
            unsigned int ReadSInt15(unsigned int pos, int* result) const
            {
                int value = (signed char)Data->ValueAt(pos);
                if ((value & 1) == 0)
                {
                    *result = value >> 1;
                    return 1;
                }
                value = int((value >> 1) & MaxUInt7);
                *result = int(value | ((signed char)Data->ValueAt(pos + 1) << 7));
                return 2;
            }

            const Container* Data;
        };

        // src: PDB 1.10.155 (members, constructor, ReadBounds, ValidBounds, SetSpaceBounds, GetBounds)
        template <class Container>
        class GlyphPathIterator
        {
        public:
            GlyphPathIterator(const Container& data) : Data(data) {}

            void ReadBounds(unsigned int pos)
            {
                int value;
                Pos = pos;
                Pos += Data.ReadSInt15(Pos, &value);
                XMin = short(value);
                Pos += Data.ReadSInt15(Pos, &value);
                YMin = short(value);
                Pos += Data.ReadSInt15(Pos, &value);
                XMax = short(value);
                Pos += Data.ReadSInt15(Pos, &value);
                YMax = short(value);
            }

            bool ValidBounds() const { return XMin < XMax && YMin < YMax; }

            void SetSpaceBounds(unsigned int advance)
            {
                XMin = YMin = YMax = 0;
                XMax = (short)advance;
            }

            Render::Rect<float>& GetBounds(Render::Rect<float>* rect) const
            {
                *rect = Render::Rect<float>(XMin, YMin, XMax, YMax);
                return *rect;
            }

            PathDataDecoder<Container> Data;
            unsigned int Pos;
            short XMin;
            short YMin;
            short XMax;
            short YMax;
            uint8_t unknown014[0x1c];
        };

        template <class Container> class CompactedFont;

        // src: PDB 1.10.155 (members, getGlyphPos, GetAdvanceInt, GetGlyphBounds)
        template <>
        class CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >
        {
        public:
            unsigned int GetAdvanceInt(unsigned int glyphIndex) const
            {
                unsigned int pos = GlyphInfoTablePos + glyphIndex * (2 + 2 + 4) + 2;
                return Decoder.ReadSInt16fixlen(pos);
            }

            Render::Rect<float>& GetGlyphBounds(unsigned int glyphIndex, Render::Rect<float>* prect) const;

            uint8_t unknown000[0x10];
            const PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Decoder;
            unsigned int NumGlyphs;
            unsigned int GlyphInfoTablePos;

        private:
            unsigned int getGlyphPos(unsigned int glyphIndex) const
            {
                // each glyph record holds its advance, a reserved word and the position of its path
                return Decoder.ReadUInt32fixlen(GlyphInfoTablePos + glyphIndex * (2 + 2 + 4) + 2 + 2);
            }
        };

        Render::Rect<float>& CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::GetGlyphBounds(
            unsigned int glyphIndex, Render::Rect<float>* prect) const
        {
            GlyphPathIterator<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > it(Decoder.GetData());
            it.ReadBounds(getGlyphPos(glyphIndex));
            if (!it.ValidBounds())
            {
                it.SetSpaceBounds(GetAdvanceInt(glyphIndex));
            }
            return it.GetBounds(prect);
        }
    }
}
}   // namespace f4m_14230a960

// @f4 0x14230aac0
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetGlyphBounds   gfx_fontcompactor.h:396
namespace f4m_14230aad0 {
namespace Scaleform {

class RefCountNTSImplCore {
public:
    virtual ~RefCountNTSImplCore();
    int RefCount;
};

class RefCountNTSImpl : public RefCountNTSImplCore {
};

template <class Base, int StatType>
class RefCountBaseStatImpl : public Base {
};

template <class Derived, int StatType>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatType> {
};

template <class T, int Stat>
class ArrayUnsafeLH_POD {
public:
    T* Data;
    size_t Size;
};

template <class T, int Stat>
class ArrayUnsafePOD {
public:
    T* Data;
    size_t Size;
    size_t SizeAllocated;
};

namespace Render {

template <class T>
class RectData {
public:
    T x1, y1, x2, y2;

    RectData() {}
    RectData(T x1_, T y1_, T x2_, T y2_) : x1(x1_), y1(y1_), x2(x2_), y2(y2_) {}
};

template <class T>
class Rect : public RectData<T> {
public:
    Rect() {}
    Rect(T x1_, T y1_, T x2_, T y2_) : RectData<T>(x1_, y1_, x2_, y2_) {}

    const Rect<T>& operator=(const Rect<T>& r)
    {
        SetRect(r);
        return *this;
    }

    void SetRect(const Rect<T>& r)
    {
        SetRect(r.x1, r.y1, r.x2, r.y2);
    }

    void SetRect(T x1_, T y1_, T x2_, T y2_)
    {
        this->x1 = x1_;
        this->y1 = y1_;
        this->x2 = x2_;
        this->y2 = y2_;
    }
};

} // namespace Render

namespace GFx {

template <class T>
class PathDataDecoder {
public:
    const T& Data;
};

template <class T>
class GlyphPathIterator {
public:
    const T& Data;
    unsigned Pos;
    short Bounds[4];
    short Ax, Ay, Cx, Cy;
    unsigned NumEdges, EdgeIdx;
    int State;

    GlyphPathIterator(const T& data) : Data(data) {}
    void ReadBounds(unsigned pos);
};

template <class T>
class CompactedFont : public RefCountBaseNTS<CompactedFont<T>, 261> {
public:
    const PathDataDecoder<T> Decoder;
    unsigned int NumGlyphs;
    unsigned int GlyphInfoTablePos;
    unsigned int KerningTableSize;
    unsigned int KerningTablePos;
    ArrayUnsafePOD<char, 2> Name;
    unsigned int Flags;
    unsigned int NominalSize;
    float Ascent;
    float Descent;
    float Leading;

    Render::Rect<float>& GetGlyphBounds(unsigned int glyphIndex, Render::Rect<float>* prect) const;
};

inline uint32_t Step(const uint8_t* data, uint32_t pos)
{
    return data[pos];
}

inline uint16_t ReadUInt16(const uint8_t* data, uint32_t pos)
{
    return static_cast<uint16_t>(Step(data, pos) | (Step(data, pos + 1) << 8));
}

inline uint32_t ReadUInt32(const uint8_t* data, uint32_t pos)
{
    return static_cast<uint32_t>(Step(data, pos) | ((Step(data, pos + 1) | ((Step(data, pos + 2) | (Step(data, pos + 3) << 8)) << 8)) << 8));
}

typedef ArrayUnsafeLH_POD<unsigned char, 261> FontBytes;

// src: PC_PDB_2019 0x14230aad0
template <>
Render::Rect<float>& CompactedFont<FontBytes>::GetGlyphBounds(unsigned int glyphIndex, Render::Rect<float>* prect) const
{
    const FontBytes& bytes = Decoder.Data;
    const unsigned char* data = bytes.Data;
    const unsigned int record = GlyphInfoTablePos + glyphIndex * 8;
    const unsigned int p = record + 4;
    GlyphPathIterator<FontBytes> it(bytes);
    const unsigned int pos = ReadUInt32(data, p);
    it.ReadBounds(pos);

    short left, top, right, bottom;
    if (it.Bounds[0] >= it.Bounds[2] || it.Bounds[1] >= it.Bounds[3]) {
        bottom = 0;
        top = 0;
        left = 0;
        right = static_cast<short>(ReadUInt16(data, record + 2));
    } else {
        left = it.Bounds[0];
        top = it.Bounds[1];
        right = it.Bounds[2];
        bottom = it.Bounds[3];
    }

    *prect = Render::Rect<float>(float(left), float(top), float(right), float(bottom));
    return *prect;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14230aad0

// @f4 0x14230ad50
// Scaleform::GFx::FontDataBound::GetGlyphBounds   gfx_fontresource.h:477
namespace f4m_14230ad60 {
// GFx_FontDataBound_GetGlyphBounds: calls virtual function 7 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230ad60 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();  // 38
};

struct Object_14230ad60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230ad60* inner;  // 38

    void GFx_FontDataBound_GetGlyphBounds();
};

void Object_14230ad60::GFx_FontDataBound_GetGlyphBounds()
{
    inner->Unk07();
}
}   // namespace f4m_14230ad60

// @f4 0x14230ad60
// Scaleform::GFx::FontDataCompactedGfx::GetGlyphBounds   gfx_fontresource.cpp:1546
namespace f4m_14230ad70 {
void Scaleform_GFx_GetGlyphBounds();

void GFx_FontDataCompactedGfx_GetGlyphBounds(void)
{
    Scaleform_GFx_GetGlyphBounds();
    return;
}
}   // namespace f4m_14230ad70

// @f4 0x14230ad70
// Scaleform::GFx::FontDataCompactedSwf::GetGlyphBounds   gfx_fontresource.cpp:1413
namespace f4m_14230ad80 {
void Scaleform_GFx_GetGlyphBounds_2();

void GFx_FontDataCompactedSwf_GetGlyphBounds(void)
{
    Scaleform_GFx_GetGlyphBounds_2();
    return;
}
}   // namespace f4m_14230ad80

// @f4 0x14230ad80
// Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetGlyphCode   gfx_fontcompactor.h:299
namespace f4m_14230ad90 {
namespace Scaleform {
template<class T,unsigned Shift,unsigned PageCount,unsigned Stat> class ArrayPagedLH_POD {public:unsigned __int64 field00,field08,field10,field18;T** Pages;T operator[](size_t index)const{return Pages[index>>Shift][index&((1u<<Shift)-1)];}};
namespace GFx {
template<class A> class PathDataDecoder {public:A const* Data;unsigned ReadU16(unsigned pos)const{return unsigned((*Data)[pos])|(unsigned((*Data)[pos+1])<<8);}};
template<class A> class CompactedFont {public:unsigned __int64 field00,field08;PathDataDecoder<A> Decoder;unsigned NumGlyphs,GlyphInfoTablePos;unsigned GetGlyphCode(unsigned glyphIndex)const;};
// src: PC_PDB_2019 0x14230ad90
template<> unsigned CompactedFont<ArrayPagedLH_POD<unsigned char,12,256,261> >::GetGlyphCode(unsigned glyphIndex)const{return Decoder.ReadU16(GlyphInfoTablePos+glyphIndex*8);}
}}
}   // namespace f4m_14230ad90

// @f4 0x14230add0
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetGlyphCode   gfx_fontcompactor.h:299
namespace f4m_14230ade0 {
struct Source
{
    uint8_t unknown000[0x10];
    uint8_t** data;
    uint8_t unknown018[0x4];
    uint32_t offset;
};

uint32_t GFx_CompactedFont_GetGlyphCode(Source* object, uint32_t index)
{
    uint32_t position = object->offset + index * 8;
    uint8_t* bytes = *object->data;
    uint32_t high = bytes[position + 1];
    uint32_t low = bytes[position];
    return (high << 8) | low;
}
}   // namespace f4m_14230ade0

// @f4 0x14230ae00
// Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetGlyphHeight   gfx_fontcompactor.h:384
namespace f4m_14230ae10 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UByte;
    typedef unsigned short UInt16;
    typedef short SInt16;
    typedef unsigned int UInt32;

    template <int SID>
    struct AllocatorBaseLH
    {
    };

    template <class T>
    struct ConstructorPagedPOD
    {
    };

    template <class T, int SID>
    struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T>
    {
    };

    template <class T, int PageSh, int PtrPoolInc, class Allocator>
    class ArrayPagedBase : public Allocator
    {
    public:
        enum
        {
            PageShift = PageSh,
            PageSize = 1 << PageShift,
            PageMask = PageSize - 1
        };

        const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }

        UPInt Size;
        UPInt NumPages;
        UPInt MaxPages;
        T** Pages;
    };

    template <class T, int PageSh = 6, int PtrPoolInc = 64, int SID = 2>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
    {
    };

    template <class T, int SID = 2>
    class ArrayUnsafeLH_POD
    {
    public:
        const T& operator[](UPInt i) const { return Data[i]; }

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayUnsafePOD
    {
    public:
        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    // stand-in for RefCountBaseNTS<C,Stat>
    class RefCountBaseNTSStandIn
    {
    public:
        virtual ~RefCountBaseNTSStandIn();

        int RefCount;
    };

    namespace Render
    {
        template <class T>
        class Rect
        {
        public:
            Rect() {}
            Rect(T l, T t, T r, T b) : x1(l), y1(t), x2(r), y2(b) {}
            bool IsEmpty() const { return x1 >= x2 || y1 >= y2; }

            T x1, y1, x2, y2;
        };
        typedef Rect<float> RectF;
    }

    namespace GFx
    {
        class PathDataTypes
        {
        };

        template <class ContainerType>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            PathDataDecoder(const ContainerType& data) : Data(&data) {}

            SInt16 ReadSInt16fixlen(unsigned pos) const
            {
                return SInt16(UInt16((*Data)[pos]) | (UInt16((*Data)[pos + 1]) << 8));
            }
            UInt32 ReadUInt32fixlen(unsigned pos) const
            {
                return UInt32((*Data)[pos]) | (UInt32((*Data)[pos + 1]) << 8) | (UInt32((*Data)[pos + 2]) << 16) | (UInt32((*Data)[pos + 3]) << 24);
            }

            const ContainerType* Data;
        };

        template <class ContainerType>
        class GlyphPathIterator
        {
        public:
            GlyphPathIterator(const PathDataDecoder<ContainerType>& data) : Data(data) {}

            __declspec(noalias) void ReadBounds(unsigned pos);

            SInt16 GetXMin() const { return XMin; }
            SInt16 GetYMin() const { return YMin; }
            SInt16 GetXMax() const { return XMax; }
            SInt16 GetYMax() const { return YMax; }

            PathDataDecoder<ContainerType> Data;
            unsigned Pos;
            SInt16 XMin;
            SInt16 YMin;
            SInt16 XMax;
            SInt16 YMax;
            int MoveX;
            int MoveY;
            unsigned NumContours;
            unsigned NumEdges;
            unsigned EdgePos;
            bool JumpToPos;
        };

        template <class ContainerType>
        class CompactedFont : public RefCountBaseNTSStandIn
        {
        public:
            typedef GlyphPathIterator<ContainerType> GlyphPathIteratorType;

            float GetGlyphHeight(unsigned glyphIndex) const;

        private:
            unsigned getGlyphPos(unsigned glyphIndex) const { return Decoder.ReadUInt32fixlen(GlyphInfoTablePos + glyphIndex * 8 + 4); }
            __forceinline void getGlyphBounds(unsigned glyphIndex, Render::Rect<SInt16>& r) const
            {
                GlyphPathIteratorType glyph(Decoder);
                glyph.ReadBounds(getGlyphPos(glyphIndex));
                r.x1 = glyph.GetXMin();
                r.y1 = glyph.GetYMin();
                r.x2 = glyph.GetXMax();
                r.y2 = glyph.GetYMax();
                if (r.x1 >= r.x2 || r.y1 >= r.y2)
                {
                    r.x1 = 0;
                    r.y1 = 0;
                    r.x2 = Decoder.ReadSInt16fixlen(GlyphInfoTablePos + glyphIndex * 8 + 2);
                    r.y2 = 0;
                }
            }

            const PathDataDecoder<ContainerType> Decoder;
            unsigned NumGlyphs;
            unsigned GlyphInfoTablePos;
            unsigned KerningTableSize;
            unsigned KerningTablePos;
            ArrayUnsafePOD<char, 2> Name;
            unsigned Flags;
            unsigned NominalSize;
            float Ascent;
            float Descent;
            float Leading;
        };

        // src: PC_PDB_2019 0x14230ae10
        template <class ContainerType>
        float CompactedFont<ContainerType>::GetGlyphHeight(unsigned glyphIndex) const
        {
            GlyphPathIteratorType glyph(Decoder);
            glyph.ReadBounds(getGlyphPos(glyphIndex));
            SInt16 y1, y2;
            if (glyph.GetXMin() < glyph.GetXMax() && glyph.GetYMin() < glyph.GetYMax())
            {
                y1 = glyph.GetYMin();
                y2 = glyph.GetYMax();
            }
            else
                y1 = y2 = 0;
            return float(y2 - y1);
        }

        template class CompactedFont<ArrayPagedLH_POD<UByte, 12, 256, 261> >;
    }
}
}   // namespace f4m_14230ae10

// @f4 0x14230aed0
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetGlyphHeight   gfx_fontcompactor.h:384
namespace f4m_14230aee0 {
namespace Scaleform {
template<class T, int Stat> class ArrayUnsafeLH_POD {
    T* Data;
    size_t Size, Capacity;
public:
    const T* GetDataPtr() const { return Data; }
};
namespace GFx {
template<class Container> class PathDataDecoder {
public:
    const Container& Data;
    static unsigned ReadUInt32(const unsigned char* bytes, unsigned pos) {
        return bytes[pos] | ((bytes[pos + 1] | ((bytes[pos + 2] | (unsigned(bytes[pos + 3]) << 8)) << 8)) << 8);
    }
};
template<class Container> class GlyphPathIterator {
public:
    PathDataDecoder<Container> Decoder;
    unsigned Pos;
    short xMin, yMin, xMax, yMax;
    unsigned pathState[7];
    explicit GlyphPathIterator(const PathDataDecoder<Container>& decoder) : Decoder(decoder) {}
    void ReadBounds(unsigned pos);
};
template<class Container> class CompactedFont {
    unsigned char refCountBase[16];
    const PathDataDecoder<Container> Decoder;
    unsigned NumGlyphs, GlyphInfoTablePos;
public:
    float GetGlyphHeight(unsigned glyphIndex) const;
};

typedef ArrayUnsafeLH_POD<unsigned char, 261> FontData;
// src: PC_PDB_2019 0x14230aee0
template<> float CompactedFont<FontData>::GetGlyphHeight(unsigned glyphIndex) const
{
    const unsigned char* bytes = Decoder.Data.GetDataPtr();
    const unsigned pos = GlyphInfoTablePos + glyphIndex * 8 + 4;
    GlyphPathIterator<FontData> it(Decoder);
    it.ReadBounds(Decoder.ReadUInt32(bytes, pos));
    if (it.xMin >= it.xMax || it.yMin >= it.yMax)
        it.yMin = it.yMax = 0;
    return float(it.yMax - it.yMin);
}
} }
}   // namespace f4m_14230aee0

// @f4 0x14230af60
// Scaleform::GFx::FontData::GetGlyphHeight   gfx_fontresource.cpp:739
namespace f4m_14230af70 {
// src: PC_PDB_2019 0x14230af70
extern "C" const float DAT_142c5b754;

// Base font interface. Its virtual slot 22 supplies the glyph-height fallback
// used when the requested glyph has no advance entry.
struct RenderFontBase {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual float GetGlyphHeightFallback(unsigned int glyphIndex) const;
    virtual float GetGlyphHeight(unsigned int glyphIndex) const;
};

// One advance record; the glyph height is the final 16-bit field.
struct AdvanceEntry {
    uint16_t advance;
    uint16_t bearingX;
    uint16_t bearingY;
    uint16_t width;
    uint16_t leading;
    uint16_t height;
};

namespace Scaleform { namespace GFx {

// src: PC_PDB_2019 0x14230af70
struct FontData : RenderFontBase {
    char pad38[0x68 - sizeof(void*)];
    AdvanceEntry* advanceData;   // +0x68
    uint64_t advanceCount;       // +0x70
    uint64_t advanceCapacity;
    char pad80[0x88 - 0x80];

    float GetGlyphHeight(unsigned int glyphIndex) const;
};

// src: PC_PDB_2019 0x14230af70
float FontData::GetGlyphHeight(unsigned int glyphIndex) const
{
    if ((glyphIndex & 0xffff) == 0xffff)
        goto fallback;
    if (advanceCount == 0)
        goto fallback;
    {
        size_t index = glyphIndex;
        if (index < advanceCount)
            return (float)advanceData[index].height / DAT_142c5b754;
    }
    return 0.0f;
fallback:
    return GetGlyphHeightFallback(glyphIndex);
}

} }
}   // namespace f4m_14230af70

// @f4 0x14230afb0
// Scaleform::GFx::FontDataBound::GetGlyphHeight   gfx_fontresource.h:475
namespace f4m_14230afc0 {
// GFx_FontDataBound_GetGlyphHeight: calls virtual function 6 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230afc0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object_14230afc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230afc0* inner;  // 38

    void GFx_FontDataBound_GetGlyphHeight();
};

void Object_14230afc0::GFx_FontDataBound_GetGlyphHeight()
{
    inner->Unk06();
}
}   // namespace f4m_14230afc0

// @f4 0x14230afc0
// Scaleform::GFx::FontDataCompactedGfx::GetGlyphHeight   gfx_fontresource.cpp:1539
namespace f4m_14230afd0 {
// Stand-in for the subobject at offset 0x50 whose lookup routine is called below.
struct ValueLookupBlock {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
};

// The data block this routine works on.  Its virtual table is laid out with the
// forwarding entry at 0xb0; the counter used as the divisor lives at 0x94.
struct ValueTable {
    virtual float virt00() = 0;
    virtual float virt01() = 0;
    virtual float virt02() = 0;
    virtual float virt03() = 0;
    virtual float virt04() = 0;
    virtual float virt05() = 0;
    virtual float virt06() = 0;
    virtual float virt07() = 0;
    virtual float virt08() = 0;
    virtual float virt09() = 0;
    virtual float virt0a() = 0;
    virtual float virt0b() = 0;
    virtual float virt0c() = 0;
    virtual float virt0d() = 0;
    virtual float virt0e() = 0;
    virtual float virt0f() = 0;
    virtual float virt10() = 0;
    virtual float virt11() = 0;
    virtual float virt12() = 0;
    virtual float virt13() = 0;
    virtual float virt14() = 0;
    virtual float virt15() = 0;
    virtual float virt16() = 0;   // vtable slot at 0xb0

    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    ValueLookupBlock lookup;                          // 0x50
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint32_t field90;
    uint32_t divisor;                                 // 0x94
};

extern "C" float DAT_142c57bbc;
float GFx_CompactedFont_GetGlyphHeight(ValueLookupBlock* lookup, unsigned short index);

// GFx_FontDataCompactedGfx_GetGlyphHeight: returns the interpolated value, or forwards the lookup to the
// vtable entry when the index is the sentinel 0xffff.
float GFx_FontDataCompactedGfx_GetGlyphHeight(ValueTable* self, int index)
{
    if ((index & 0xffff) == 0xffff)
        return self->virt16();

    uint32_t count = self->divisor;
    return GFx_CompactedFont_GetGlyphHeight(&self->lookup, index) * DAT_142c57bbc / (float)count;
}
}   // namespace f4m_14230afd0

// @f4 0x14230b010
// Scaleform::GFx::FontDataCompactedSwf::GetGlyphHeight   gfx_fontresource.cpp:1405
namespace f4m_14230b020 {
extern const float DAT_142c57bbc;  // 1024.0f

// Glyph table reader embedded in the font at +0x60.
struct GlyphTable {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t glyphCount;  // +0x18
    uint32_t unk1C;
    float GFx_CompactedFont_GetGlyphHeight_2(uint32_t glyphIndex);
};

// Font with an embedded glyph table and a units-per-em value at +0xa4.
class GlyphFont {
public:
    virtual ~GlyphFont();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual float GetDefaultAdvance(uint32_t glyphIndex);  // slot 22

    GlyphTable& GetGlyphTable() { return *reinterpret_cast<GlyphTable*>(reinterpret_cast<uint8_t*>(this) + 0x60); }
    uint32_t GetUnitsPerEm() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0xa4); }

    float GFx_FontDataCompactedSwf_GetGlyphHeight(uint32_t glyphIndex);
};

// Advance of a glyph scaled to 1024 units per em; falls back to the default for unknown glyphs.
float GlyphFont::GFx_FontDataCompactedSwf_GetGlyphHeight(uint32_t glyphIndex) {
    if ((glyphIndex & 0xFFFF) != 0xFFFF && glyphIndex < GetGlyphTable().glyphCount) {
        uint32_t unitsPerEm = GetUnitsPerEm();
        return GetGlyphTable().GFx_CompactedFont_GetGlyphHeight_2(glyphIndex) * DAT_142c57bbc / static_cast<float>(unitsPerEm);
    }
    return GetDefaultAdvance(glyphIndex);
}
}   // namespace f4m_14230b020

// @f4 0x14230b060
// Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetGlyphIndex   gfx_fontcompactor.h:307
namespace f4m_14230b070 {
namespace Scaleform { namespace GFx {
struct PagedBytes { char unk00[0x20]; unsigned char** ppPages; };
struct PathDataDecoder { PagedBytes* pData; };
struct CompactedFont
{
    char unk00[0x10];
    PathDataDecoder Decoder;
    unsigned int NumGlyphs;
    unsigned int GlyphInfoTablePos;
    int GFx_CompactedFont_GetGlyphIndex(unsigned short code) const;
};
// src: PC_PDB_2019 0x14230b070
int CompactedFont::GFx_CompactedFont_GetGlyphIndex(unsigned short code) const
{
    int hi = NumGlyphs - 1;
    int lo = 0;
    while (lo <= hi)
    {
        int mid = (lo + hi) / 2;
        unsigned char** pages = Decoder.pData->ppPages;
        unsigned int base = GlyphInfoTablePos;
        unsigned long long idx = base + mid * 8;
        unsigned long long idx1 = (unsigned int)(idx + 1);
        unsigned int c = (pages[idx1 >> 12][idx1 & 0xfff] << 8) | pages[idx >> 12][idx & 0xfff];
        if (c == code)
            return mid;
        if (code < c)
            hi = mid - 1;
        else
            lo = mid + 1;
    }
    return -1;
}
}}
}   // namespace f4m_14230b070

// @f4 0x14230b120
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetGlyphIndex   gfx_fontcompactor.h:307
namespace f4m_14230b130 {
// The bytes a table lives in.
struct ByteBlob {
    const uint8_t* bytes;
};

// A sorted table of eight-byte entries inside a blob; each entry starts with a 16-bit key.
struct SortedTable {
    uint32_t ReadKey(uint32_t position) const throw()
    {
        return blob->bytes[position] | (blob->bytes[position + 1] << 8);
    }

    int32_t GFx_CompactedFont_GetGlyphIndex_2(uint16_t key) const throw();

    uint64_t unk00;
    uint64_t unk08;
    ByteBlob* blob;
    int32_t count;
    uint32_t offset;
};

// Binary search for the entry with the given key; returns its index, or -1 when there is none.
int32_t SortedTable::GFx_CompactedFont_GetGlyphIndex_2(uint16_t key) const throw()
{
    int32_t high = count - 1;
    int32_t low = 0;
    while (low <= high) {
        int32_t middle = (high + low) / 2;
        uint32_t found = ReadKey(offset + middle * 8);
        if (found == key) {
            return middle;
        }
        if (key < found) {
            high = middle - 1;
        } else {
            low = middle + 1;
        }
    }
    return -1;
}
}   // namespace f4m_14230b130

// @f4 0x14230b1a0
// Scaleform::GFx::FontData::GetGlyphIndex   gfx_fontresource.cpp:664
namespace f4m_14230b1b0 {
// Scaleform::GFx::FontData::GetGlyphIndex: looks a character code up in the code-to-glyph table (-1 if absent).
// src: symbol map (?GetGlyphIndex@FontData@GFx@Scaleform@@UEAAHG@Z)

namespace Scaleform
{
namespace GFx
{

// Identity hash set of UInt16 -> UInt16 pairs (Scaleform HashSetBase layout).
struct CodeHashNode14230b1b0
{
    bool operator==(const unsigned short& key) const { return First == key; }
    size_t GetHash() const { return First; }

    unsigned short First;
    unsigned short Second;
};

struct CodeHashEntry14230b1b0
{
    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t maskValue) const { return Value.GetHash() & maskValue; }

    intptr_t NextInChain;
    CodeHashNode14230b1b0 Value;
    uint32_t pad0c;
};

struct CodeHashTable14230b1b0
{
    size_t EntryCount;
    size_t SizeMask;
};

struct CodeHash14230b1b0
{
    const CodeHashEntry14230b1b0& E(size_t index) const
    {
        return ((const CodeHashEntry14230b1b0*)(pTable + 1))[index];
    }

    template <class K>
    intptr_t findIndexCore(const K& key, size_t hashValue) const
    {
        size_t index = hashValue;
        const CodeHashEntry14230b1b0* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        for (;;)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                return index;

            index = e->NextInChain;
            if (index == (size_t)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    template <class K>
    intptr_t findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        size_t hashValue = (size_t)key & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    const CodeHashNode14230b1b0* Get(const K& key) const
    {
        intptr_t index = findIndex(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

    CodeHashTable14230b1b0* pTable;
};

class FontData
{
public:
    virtual int GetGlyphIndex(unsigned short code);

    uint8_t unk08[0x60 - 0x08];
    CodeHash14230b1b0 CodeTable;
};

int FontData::GetGlyphIndex(unsigned short code)
{
    const CodeHashNode14230b1b0* pnode = CodeTable.Get(code);
    if (pnode)
        return pnode->Second;
    return -1;
}

}
}
}   // namespace f4m_14230b1b0

// @f4 0x14230b230
// Scaleform::GFx::FontDataBound::GetGlyphIndex   gfx_fontresource.h:467
namespace f4m_14230b240 {
// GFx_FontDataBound_GetGlyphIndex: calls virtual function 2 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230b240 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_14230b240 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230b240* inner;  // 38

    void GFx_FontDataBound_GetGlyphIndex();
};

void Object_14230b240::GFx_FontDataBound_GetGlyphIndex()
{
    inner->Unk02();
}
}   // namespace f4m_14230b240

// @f4 0x14230b240
// Scaleform::GFx::FontDataCompactedGfx::GetGlyphIndex   gfx_fontresource.cpp:1495
namespace f4m_14230b250 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void GFx_CompactedFont_GetGlyphIndex_2(void*);

void GFx_FontDataCompactedGfx_GetGlyphIndex(Object* apArg1)
{
    GFx_CompactedFont_GetGlyphIndex_2(&apArg1->m50);
}
}   // namespace f4m_14230b250

// @f4 0x14230b250
// Scaleform::GFx::FontDataCompactedSwf::GetGlyphIndex   gfx_fontresource.cpp:1360
namespace f4m_14230b260 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

void GFx_CompactedFont_GetGlyphIndex(void*);

void GFx_FontDataCompactedSwf_GetGlyphIndex(Object* apArg1)
{
    GFx_CompactedFont_GetGlyphIndex(&apArg1->m60);
}
}   // namespace f4m_14230b260

// @f4 0x14230b260
// Scaleform::Render::Font::GetGlyphRaster   render_font.h:267
namespace f4m_14230b270 {
// Always false (a trivial override).
bool Render_Font_GetGlyphRaster()
{
    return false;
}
}   // namespace f4m_14230b270

// @f4 0x14230b270
// Scaleform::GFx::FontDataBound::GetGlyphRaster   gfx_fontresource.h:524
namespace f4m_14230b280 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void target();
};
struct Obj {
    char m_pad[0x38];
    Base* m_obj;
};

void GFx_FontDataBound_GetGlyphRaster(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14230b280

// @f4 0x14230b280
// Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetGlyphShape   gfx_fontcompactor.h:408
namespace f4m_14230b290 {
namespace Scaleform
{
    typedef unsigned long long UPInt;

    template <class T, int PageSh, int PtrPoolInc, int SID>
    class ArrayPagedLH_POD
    {
    public:
        enum { PageSize = 1 << PageSh, PageMask = PageSize - 1 };

        const T& operator[](UPInt i) const { return Pages[i >> PageSh][i & PageMask]; }

        UPInt Size;        // 0x00
        UPInt NumPages;    // 0x08
        UPInt MaxPages;    // 0x10
        UPInt Reserved;    // 0x18 (unknown)
        T** Pages;                      // 0x20
    };

    namespace GFx
    {
        template <class ArrayType>
        class PathDataDecoder
        {
        public:
            unsigned int ReadUInt32(unsigned int pos) const
            {
                return (*Data)[pos] | ((*Data)[pos + 1] << 8) | ((*Data)[pos + 2] << 16) | ((*Data)[pos + 3] << 24);
            }
            const ArrayType* Data;
        };

        template <class ArrayType>
        class GlyphPathIterator
        {
        public:
            void StartGlyph(unsigned int pos);
        };

        template <class ArrayType>
        class CompactedFont
        {
        public:
            void GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<ArrayType>* glyph) const;

            void* refcount[2];
            const PathDataDecoder<ArrayType> Decoder;   // 0x10
            unsigned int NumGlyphs;                     // 0x18
            unsigned int GlyphInfoTablePos;             // 0x1c
        };

        // src: PC_PDB_2019 0x14230b290
        template <>
        void CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >* glyph) const
        {
            glyph->StartGlyph(Decoder.ReadUInt32(GlyphInfoTablePos + glyphIndex * 8 + 4));
        }
    }
}
}   // namespace f4m_14230b290

// @f4 0x14230b330
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetGlyphShape   gfx_fontcompactor.h:408
namespace f4m_14230b340 {
namespace Scaleform
{
    template <class T, int SID>
    class ArrayUnsafeLH_POD
    {
    public:
        const T& operator[](unsigned int i) const { return Data[i]; }
        T* Data;
    };

    namespace GFx
    {
        template <class ArrayType>
        class PathDataDecoder
        {
        public:
            unsigned int ReadUInt32(unsigned int pos) const
            {
                const unsigned char* d = &(*Data)[0];
                return d[pos] | (d[pos + 1] << 8) | (d[pos + 2] << 16) | (d[pos + 3] << 24);
            }
            unsigned int ReadUInt15(unsigned int pos, unsigned int* v) const
            {
                const unsigned char* d = &(*Data)[0];
                unsigned int b = d[pos];
                if (!(b & 1))
                {
                    *v = b >> 1;
                    return 1;
                }
                *v = (b >> 1) | (d[pos + 1] << 7);
                return 2;
            }
            const ArrayType* Data;
        };

        template <class ArrayType> class CompactedFont;

        template <class ArrayType>
        class GlyphPathIterator
        {
        public:
            void ReadBounds(unsigned int pos);
            PathDataDecoder<ArrayType> Decoder;     // 0x00
            unsigned int Pos;                       // 0x08
            char pad[0x10];
            unsigned int Count;                     // 0x1c
        private:
            void readPathHeader();
            friend class CompactedFont<ArrayType>;
        };

        template <class ArrayType>
        class CompactedFont
        {
        public:
            void GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<ArrayType>* glyph) const;

            void* refcount[2];
            const PathDataDecoder<ArrayType> Decoder;   // 0x10
            unsigned int NumGlyphs;                     // 0x18
            unsigned int GlyphInfoTablePos;             // 0x1c
        };

        // src: PC_PDB_2019 0x14230b340
        template <class ArrayType>
        void CompactedFont<ArrayType>::GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<ArrayType>* glyph) const
        {
            unsigned int pos = Decoder.ReadUInt32(GlyphInfoTablePos + glyphIndex * 8 + 4);
            glyph->ReadBounds(pos);
            glyph->Pos += glyph->Decoder.ReadUInt15(glyph->Pos, &glyph->Count);
            glyph->readPathHeader();
        }
    }
}

template void Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char, 261> >::GetGlyphShape(unsigned int, Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char, 261> >*) const;
}   // namespace f4m_14230b340

// @f4 0x14230b3e0
// Scaleform::Render::Font::GetGlyphShapeCount   render_font.h:283
namespace f4m_14230b3f0 {
// Reports that no special handling is requested.
int Render_Font_GetGlyphShapeCount()
{
    return 0;
}
}   // namespace f4m_14230b3f0

// @f4 0x14230b3f0
// Scaleform::GFx::FontData::GetGlyphShapeCount   gfx_fontresource.h:261
namespace f4m_14230b400 {
struct Object_14230b400
{
    uint8_t unk00[0x50];
    uint32_t value; // 0x50
};

// Returns the 32-bit field at offset 0x50.
uint32_t GFx_FontData_GetGlyphShapeCount(const Object_14230b400* object)
{
    return object->value;
}
}   // namespace f4m_14230b400

// @f4 0x14230b400
// Scaleform::GFx::FontDataBound::GetGlyphShapeCount   gfx_fontresource.h:542
namespace f4m_14230b410 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void target();
};
struct Obj {
    char m_pad[0x38];
    Base* m_obj;
};

void GFx_FontDataBound_GetGlyphShapeCount(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14230b410

// @f4 0x14230b410
// Scaleform::GFx::FontDataCompactedGfx::GetGlyphShapeCount   gfx_fontresource.cpp:1527
namespace f4m_14230b420 {
struct Record_14230b420
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
};
int GFx_FontDataCompactedGfx_GetGlyphShapeCount(const Record_14230b420* record)
{
    return record->unk68;
}
}   // namespace f4m_14230b420

// @f4 0x14230b420
// Scaleform::GFx::FontDataCompactedSwf::GetGlyphShapeCount   gfx_fontresource.cpp:1392
namespace f4m_14230b430 {
struct Obj {
    char m_pad[0xb8];
    int m_value;
};

int GFx_FontDataCompactedSwf_GetGlyphShapeCount(Obj* self) { return self->m_value; }
}   // namespace f4m_14230b430

// @f4 0x14230b430
// Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetGlyphWidth   gfx_fontcompactor.h:373
namespace f4m_14230b440 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UByte;
    typedef unsigned short UInt16;
    typedef short SInt16;
    typedef unsigned int UInt32;

    template <int SID>
    struct AllocatorBaseLH
    {
    };

    template <class T>
    struct ConstructorPagedPOD
    {
    };

    template <class T, int SID>
    struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T>
    {
    };

    template <class T, int PageSh, int PtrPoolInc, class Allocator>
    class ArrayPagedBase : public Allocator
    {
    public:
        enum
        {
            PageShift = PageSh,
            PageSize = 1 << PageShift,
            PageMask = PageSize - 1
        };

        const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }

        UPInt Size;
        UPInt NumPages;
        UPInt MaxPages;
        T** Pages;
    };

    template <class T, int PageSh = 6, int PtrPoolInc = 64, int SID = 2>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
    {
    };

    template <class T, int SID = 2>
    class ArrayUnsafeLH_POD
    {
    public:
        const T& operator[](UPInt i) const { return Data[i]; }

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayUnsafePOD
    {
    public:
        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    // stand-in for RefCountBaseNTS<C,Stat>
    class RefCountBaseNTSStandIn
    {
    public:
        virtual ~RefCountBaseNTSStandIn();

        int RefCount;
    };

    namespace Render
    {
        template <class T>
        class Rect
        {
        public:
            T x1, y1, x2, y2;
        };
        typedef Rect<float> RectF;
    }

    namespace GFx
    {
        class PathDataTypes
        {
        };

        template <class ContainerType>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            PathDataDecoder(const ContainerType& data) : Data(&data) {}

            SInt16 ReadSInt16fixlen(unsigned pos) const
            {
                return SInt16(UInt16((*Data)[pos]) | (UInt16((*Data)[pos + 1]) << 8));
            }
            UInt32 ReadUInt32fixlen(unsigned pos) const
            {
                return UInt32((*Data)[pos]) | (UInt32((*Data)[pos + 1]) << 8) | (UInt32((*Data)[pos + 2]) << 16) | (UInt32((*Data)[pos + 3]) << 24);
            }

            const ContainerType* Data;
        };

        template <class ContainerType>
        class GlyphPathIterator
        {
        public:
            GlyphPathIterator(const PathDataDecoder<ContainerType>& data) : Data(data) {}

            __declspec(noalias) void ReadBounds(unsigned pos);

            SInt16 GetXMin() const { return XMin; }
            SInt16 GetYMin() const { return YMin; }
            SInt16 GetXMax() const { return XMax; }
            SInt16 GetYMax() const { return YMax; }

            PathDataDecoder<ContainerType> Data;
            unsigned Pos;
            SInt16 XMin;
            SInt16 YMin;
            SInt16 XMax;
            SInt16 YMax;
            int MoveX;
            int MoveY;
            unsigned NumContours;
            unsigned NumEdges;
            unsigned EdgePos;
            bool JumpToPos;
        };

        template <class ContainerType>
        class CompactedFont : public RefCountBaseNTSStandIn
        {
        public:
            typedef GlyphPathIterator<ContainerType> GlyphPathIteratorType;

            float GetGlyphWidth(unsigned glyphIndex) const;

        private:
            unsigned getGlyphPos(unsigned glyphIndex) const { return Decoder.ReadUInt32fixlen(GlyphInfoTablePos + glyphIndex * 8 + 4); }
            __forceinline void getGlyphBounds(unsigned glyphIndex, Render::Rect<SInt16>& r) const
            {
                GlyphPathIteratorType glyph(Decoder);
                glyph.ReadBounds(getGlyphPos(glyphIndex));
                r.x1 = glyph.GetXMin();
                r.y1 = glyph.GetYMin();
                r.x2 = glyph.GetXMax();
                r.y2 = glyph.GetYMax();
                if (r.x1 >= r.x2 || r.y1 >= r.y2)
                {
                    r.x1 = 0;
                    r.y1 = 0;
                    r.x2 = Decoder.ReadSInt16fixlen(GlyphInfoTablePos + glyphIndex * 8 + 2);
                    r.y2 = 0;
                }
            }

            const PathDataDecoder<ContainerType> Decoder;
            unsigned NumGlyphs;
            unsigned GlyphInfoTablePos;
            unsigned KerningTableSize;
            unsigned KerningTablePos;
            ArrayUnsafePOD<char, 2> Name;
            unsigned Flags;
            unsigned NominalSize;
            float Ascent;
            float Descent;
            float Leading;
        };

        // src: PC_PDB_2019 0x14230b440
        template <class ContainerType>
        float CompactedFont<ContainerType>::GetGlyphWidth(unsigned glyphIndex) const
        {
            Render::Rect<SInt16> r;
            getGlyphBounds(glyphIndex, r);
            return float(r.x2 - r.x1);
        }

        template class CompactedFont<ArrayPagedLH_POD<UByte, 12, 256, 261> >;
    }
}
}   // namespace f4m_14230b440

// @f4 0x14230b550
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetGlyphWidth   gfx_fontcompactor.h:373
namespace f4m_14230b560 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UByte;
    typedef unsigned short UInt16;
    typedef short SInt16;
    typedef unsigned int UInt32;

    template <int SID>
    struct AllocatorBaseLH
    {
    };

    template <class T>
    struct ConstructorPagedPOD
    {
    };

    template <class T, int SID>
    struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T>
    {
    };

    template <class T, int PageSh, int PtrPoolInc, class Allocator>
    class ArrayPagedBase : public Allocator
    {
    public:
        enum
        {
            PageShift = PageSh,
            PageSize = 1 << PageShift,
            PageMask = PageSize - 1
        };

        const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }

        UPInt Size;
        UPInt NumPages;
        UPInt MaxPages;
        T** Pages;
    };

    template <class T, int PageSh = 6, int PtrPoolInc = 64, int SID = 2>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
    {
    };

    template <class T, int SID = 2>
    class ArrayUnsafeLH_POD
    {
    public:
        const T& operator[](UPInt i) const { return Data[i]; }

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayUnsafePOD
    {
    public:
        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    // stand-in for RefCountBaseNTS<C,Stat>
    class RefCountBaseNTSStandIn
    {
    public:
        virtual ~RefCountBaseNTSStandIn();

        int RefCount;
    };

    namespace Render
    {
        template <class T>
        class Rect
        {
        public:
            T x1, y1, x2, y2;
        };
        typedef Rect<float> RectF;
    }

    namespace GFx
    {
        class PathDataTypes
        {
        };

        template <class ContainerType>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            PathDataDecoder(const ContainerType& data) : Data(&data) {}

            SInt16 ReadSInt16fixlen(unsigned pos) const
            {
                return SInt16(UInt16((*Data)[pos]) | (UInt16((*Data)[pos + 1]) << 8));
            }
            UInt32 ReadUInt32fixlen(unsigned pos) const
            {
                return UInt32((*Data)[pos]) | (UInt32((*Data)[pos + 1]) << 8) | (UInt32((*Data)[pos + 2]) << 16) | (UInt32((*Data)[pos + 3]) << 24);
            }

            const ContainerType* Data;
        };

        template <class ContainerType>
        class GlyphPathIterator
        {
        public:
            GlyphPathIterator(const PathDataDecoder<ContainerType>& data) : Data(data) {}

            __declspec(noalias) void ReadBounds(unsigned pos);

            SInt16 GetXMin() const { return XMin; }
            SInt16 GetYMin() const { return YMin; }
            SInt16 GetXMax() const { return XMax; }
            SInt16 GetYMax() const { return YMax; }

            PathDataDecoder<ContainerType> Data;
            unsigned Pos;
            SInt16 XMin;
            SInt16 YMin;
            SInt16 XMax;
            SInt16 YMax;
            int MoveX;
            int MoveY;
            unsigned NumContours;
            unsigned NumEdges;
            unsigned EdgePos;
            bool JumpToPos;
        };

        template <class ContainerType>
        class CompactedFont : public RefCountBaseNTSStandIn
        {
        public:
            typedef GlyphPathIterator<ContainerType> GlyphPathIteratorType;

            float GetGlyphWidth(unsigned glyphIndex) const;

        private:
            unsigned getGlyphPos(unsigned glyphIndex) const { return Decoder.ReadUInt32fixlen(GlyphInfoTablePos + glyphIndex * 8 + 4); }
            __forceinline void getGlyphBounds(unsigned glyphIndex, Render::Rect<SInt16>& r) const
            {
                GlyphPathIteratorType glyph(Decoder);
                glyph.ReadBounds(getGlyphPos(glyphIndex));
                r.x1 = glyph.GetXMin();
                r.y1 = glyph.GetYMin();
                r.x2 = glyph.GetXMax();
                r.y2 = glyph.GetYMax();
                if (r.x1 >= r.x2 || r.y1 >= r.y2)
                {
                    r.x1 = 0;
                    r.y1 = 0;
                    r.x2 = Decoder.ReadSInt16fixlen(GlyphInfoTablePos + glyphIndex * 8 + 2);
                    r.y2 = 0;
                }
            }

            const PathDataDecoder<ContainerType> Decoder;
            unsigned NumGlyphs;
            unsigned GlyphInfoTablePos;
            unsigned KerningTableSize;
            unsigned KerningTablePos;
            ArrayUnsafePOD<char, 2> Name;
            unsigned Flags;
            unsigned NominalSize;
            float Ascent;
            float Descent;
            float Leading;
        };

        // src: PC_PDB_2019 0x14230b560
        template <class ContainerType>
        float CompactedFont<ContainerType>::GetGlyphWidth(unsigned glyphIndex) const
        {
            Render::Rect<SInt16> r;
            getGlyphBounds(glyphIndex, r);
            return float(r.x2 - r.x1);
        }

        template class CompactedFont<ArrayUnsafeLH_POD<UByte, 261> >;
    }
}
}   // namespace f4m_14230b560

// @f4 0x14230b600
// Scaleform::GFx::FontData::GetGlyphWidth   gfx_fontresource.cpp:724
namespace f4m_14230b610 {
// One 12-byte array entry.
// src: reasoned name
struct ValueEntry
{
    int m_iField0;            // +0x00
    int m_iField4;            // +0x04
    unsigned short m_usField8; // +0x08
    char padA[0x02];
};

struct ValueObject;

// The virtual slots this function uses.
// src: reasoned name
struct ValueVtable
{
    char pad0[0x18];
    float (*m_pGetDefault)(ValueObject* aSelf);  // +0x18
    char pad20[0xa8 - 0x20];
    float (*m_pGetSpecial)(ValueObject* aSelf);  // +0xA8
};

// The object the value is read from.
// src: reasoned name
struct ValueObject
{
    ValueVtable* m_pVtable;     // +0x00
    char pad8[0x60];
    ValueEntry* m_pEntries;     // +0x68
    unsigned long long m_uiCount; // +0x70
};

// The divisor applied to the raw value.
// src: data in the executable
extern "C" float DAT_142c5b754;

// Returns the scaled value for the index, or the object's default.
// src: reasoned name
float GFx_FontData_GetGlyphWidth(ValueObject* self, unsigned int aIndex)
{
    if ((aIndex & 0xFFFF) == 0xFFFF)
        return self->m_pVtable->m_pGetSpecial(self);

    if ((unsigned long long)aIndex < self->m_uiCount)
    {
        float value = (float)self->m_pEntries[aIndex].m_usField8 / DAT_142c5b754;
        if (value != 0.0f)
            return value;
    }

    return self->m_pVtable->m_pGetDefault(self);
}
}   // namespace f4m_14230b610

// @f4 0x14230b650
// Scaleform::GFx::FontDataBound::GetGlyphWidth   gfx_fontresource.h:474
namespace f4m_14230b660 {
// GFx_FontDataBound_GetGlyphWidth: calls virtual function 5 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230b660 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct Object_14230b660 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230b660* inner;  // 38

    void GFx_FontDataBound_GetGlyphWidth();
};

void Object_14230b660::GFx_FontDataBound_GetGlyphWidth()
{
    inner->Unk05();
}
}   // namespace f4m_14230b660

// @f4 0x14230b660
// Scaleform::GFx::FontDataCompactedGfx::GetGlyphWidth   gfx_fontresource.cpp:1532
namespace f4m_14230b670 {
extern const float DAT_142c57bbc;

struct Track_14230b670
{
    float GFx_CompactedFont_GetGlyphWidth(uint16_t index);
};

class Owner_14230b670
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual float V21();

    float GFx_FontDataCompactedGfx_GetGlyphWidth(uint32_t index);

    char pad08[0x50 - 8];
    Track_14230b670 track;             // 0x50
    char pad51[0x94 - 0x51];
    uint32_t count;                    // 0x94
};

float Owner_14230b670::GFx_FontDataCompactedGfx_GetGlyphWidth(uint32_t index)
{
    if ((index & 0xffff) == 0xffff)
        return V21();
    uint32_t n = count;
    return track.GFx_CompactedFont_GetGlyphWidth(index) * DAT_142c57bbc / (float)n;
}
}   // namespace f4m_14230b670

// @f4 0x14230b6b0
// Scaleform::GFx::FontDataCompactedSwf::GetGlyphWidth   gfx_fontresource.cpp:1397
namespace f4m_14230b6c0 {
extern float DAT_142c57bbc;

struct Table_14230b6c0
{
    float GFx_CompactedFont_GetGlyphWidth_2(uint32_t index);
};

class Object_14230b6c0
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20();
    virtual float Fallback(uint32_t index);

    char pad08[0x60 - 0x8];
    Table_14230b6c0 table;          // 0x60
    char pad61[0x78 - 0x61];
    uint32_t count;                 // 0x78
    char pad7c[0xa4 - 0x7c];
    uint32_t divisor;               // 0xa4

    float GFx_FontDataCompactedSwf_GetGlyphWidth(uint32_t index);
};

float Object_14230b6c0::GFx_FontDataCompactedSwf_GetGlyphWidth(uint32_t index)
{
    if ((index & 0xffff) == 0xffff || index >= count)
        return Fallback(index);
    int64_t d = divisor;
    return table.GFx_CompactedFont_GetGlyphWidth_2(index) * DAT_142c57bbc / (float)d;
}
}   // namespace f4m_14230b6c0

// @f4 0x14230b7e0
// Scaleform::GFx::GFxSystemFontResourceKey::GetHashCode   gfx_fontresource.cpp:1742
namespace f4m_14230b7f0 {
uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint32_t);

uint64_t GFx_GFxSystemFontResourceKey_GetHashCode(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>((value1 & 0xfffffffffffffffcULL));
    const uint64_t callResult1 = Scaleform_String_BernsteinHashFunctionCIS(((value1 & 0xfffffffffffffffcULL) + 12), (value2 & 0x7fffffffffffffffULL), 0x1505);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return (((static_cast<uint64_t>(value5) ^ (value4 >> 7)) ^ value6) ^ callResult1);
}
}   // namespace f4m_14230b7f0

// @f4 0x14230b830
// Scaleform::GFx::GFxSystemFontResourceKeyInterface::GetHashCode   gfx_fontresource.cpp:1765
namespace f4m_14230b840 {
// A string reached through a tagged pointer: the low two bits of the pointer
// are flags, the leading word holds the length (its top bit is a flag), and
// the characters begin at offset 0x0c.
struct TaggedInlineString {
    uint64_t length;      // +0x00
    uint8_t  reserved[4]; // +0x08
    char     text[1];     // +0x0c
};

// The record whose fields are folded together with the string hash.
struct HashRecord {
    uint8_t             unused[0x10]; // +0x00
    uint64_t            salt;         // +0x10
    TaggedInlineString* name;         // +0x18
    uint32_t            tag;          // +0x20
};

// Case-insensitive djb2-style hash over a byte string.
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char* text, uint64_t length, uint64_t seed);

uint64_t GFx_GFxSystemFontResourceKeyInterface_GetHashCode(void* context, const HashRecord* record)
{
    TaggedInlineString* name =
        (TaggedInlineString*)((uintptr_t)record->name & ~(uintptr_t)3);
    uint64_t length = name->length & 0x7fffffffffffffffULL;
    uint64_t hash = Scaleform_String_BernsteinHashFunctionCIS(name->text, length, 0x1505ULL);
    uint64_t salt = record->salt;
    return hash ^ salt ^ (salt >> 7) ^ (uint64_t)record->tag;
}
}   // namespace f4m_14230b840

// @f4 0x14230b8b0
// Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetKerningAdjustment   gfx_fontcompactor.h:347
namespace f4m_14230b8c0 {
// src: PC_PDB_2019 0x14230b8c0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (layout)
    template <class T, int Id>
    class AllocatorPagedLH_POD
    {
        uint8_t unknown000[0x8];
    };

    // src: PDB 1.10.155 (base, members, ValueAt)
    template <class T, int Shift, int Count, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        T ValueAt(unsigned __int64 index) const { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    template <class T, int Shift, int Count, int Id>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, Shift, Count, AllocatorPagedLH_POD<T, Id> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (base)
        struct PathDataTypes
        {
        };

        // src: PDB 1.10.155 (base, member, ReadUInt16fixlen, ReadSInt16fixlen)
        template <class Container>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            unsigned int ReadUInt16fixlen(unsigned int pos) const
            {
                return Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8);
            }

            int ReadSInt16fixlen(unsigned int pos) const
            {
                return short(Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8));
            }

            const Container* Data;
        };

        template <class Container> class CompactedFont;

        // src: PDB 1.10.155 (members, GetKerningAdjustment)
        template <>
        class CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >
        {
        public:
            float GetKerningAdjustment(unsigned int lastCode, unsigned int thisCode) const;

            uint8_t unknown000[0x10];
            const PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Decoder;
            unsigned int NumGlyphs;
            unsigned int GlyphInfoTablePos;
            unsigned int KerningTableSize;
            unsigned int KerningTablePos;
            uint8_t unknown028[0x30];
        };

        float CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::GetKerningAdjustment(
            unsigned int lastCode, unsigned int thisCode) const
        {
            // the kerning table is sorted by code pair; each record is two codes and a signed adjustment
            int high = (int)KerningTableSize - 1;
            int low = 0;
            while (low <= high)
            {
                int middle = (low + high) / 2;
                unsigned int pos = KerningTablePos + middle * (2 + 2 + 2);
                unsigned int first = Decoder.ReadUInt16fixlen(pos);
                unsigned int second = Decoder.ReadUInt16fixlen(pos + 2);
                if (first == lastCode && second == thisCode)
                {
                    return float(Decoder.ReadSInt16fixlen(pos + 4));
                }

                bool before = (lastCode != first) ? (lastCode < first) : (thisCode < second);
                if (before)
                {
                    high = middle - 1;
                }
                else
                {
                    low = middle + 1;
                }
            }
            return 0;
        }
    }
}
}   // namespace f4m_14230b8c0

// @f4 0x14230ba00
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetKerningAdjustment   gfx_fontcompactor.h:347
namespace f4m_14230ba10 {
namespace Scaleform {

template <typename T, int SID>
struct ArrayUnsafeLH_POD
{
    T* Data;
    uint64_t Size;

    const T& operator[](unsigned index) const { return Data[index]; }
};

namespace GFx {

// Reads little-endian values from a compacted font byte stream.
template <class ContainerType>
class PathDataDecoder
{
public:
    unsigned ReadUInt16fixlen(unsigned pos) const
    {
        return (*Data)[pos] | ((*Data)[pos + 1] << 8);
    }

    int ReadSInt16fixlen(unsigned pos) const
    {
        return (int16_t)((uint16_t)(*Data)[pos] | (uint16_t)((uint16_t)(*Data)[pos + 1] << 8));
    }

    const ContainerType* Data;
};

template <class ContainerType>
class CompactedFont
{
public:
    float GetKerningAdjustment(unsigned int lastCode, unsigned int thisCode) const;

    void* vtable;
    int32_t refCount;
    PathDataDecoder<ContainerType> Decoder;    // 0x10
    unsigned int NumGlyphs;                    // 0x18
    unsigned int GlyphInfoTablePos;            // 0x1C
    unsigned int KerningTableSize;             // 0x20
    unsigned int KerningTablePos;              // 0x24
};

// src: PC_PDB_2019 0x14230ba10
// Binary search of the kerning table: 6-byte records of (first code, second code, adjustment).
template <>
float CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> >::GetKerningAdjustment(unsigned int lastCode, unsigned int thisCode) const
{
    int end = (int)KerningTableSize - 1;
    int start = 0;
    while (start <= end)
    {
        int mid = (start + end) / 2;
        unsigned pos = KerningTablePos + mid * 6;
        unsigned firstCode = Decoder.ReadUInt16fixlen(pos);
        unsigned secondCode = Decoder.ReadUInt16fixlen(pos + 2);
        if (lastCode == firstCode && secondCode == thisCode)
            return (float)Decoder.ReadSInt16fixlen(pos + 4);
        bool less = (lastCode != firstCode) ? lastCode < firstCode : thisCode < secondCode;
        if (less)
            end = mid - 1;
        else
            start = mid + 1;
    }
    return 0.0f;
}

}
}
}   // namespace f4m_14230ba10

// @f4 0x14230bae0
// Scaleform::GFx::FontData::GetKerningAdjustment   gfx_fontresource.cpp:822
namespace f4m_14230baf0 {
// src: PC_PDB_2019 0x14230baf0
// Looks the character pair up in the font's kerning table; pairs without an entry
// need no adjustment.

namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;
    typedef unsigned char UByte;
    typedef unsigned short UInt16;

    template <class C>
    class FixedSizeHash
    {
    public:
        static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
        {
            const UByte* data = static_cast<const UByte*>(data_in);
            UPInt h = seed;
            while (size > 0)
            {
                size--;
                h = (h << 16) + (h << 6) - h + static_cast<UPInt>(data[size]);
            }
            return h;
        }

        UPInt operator()(const C& data) const { return SDBM_Hash(&data, sizeof(C)); }
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        C First;
        U Second;
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const
        {
            (void)maskValue;
            return HashValue;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        template <class K>
        const C* Get(const K& key) const
        {
            SPInt index = findIndex(key);
            if (index >= 0)
                return &E(index).Value;
            return 0;
        }

        template <class K>
        SPInt findIndex(const K& key) const
        {
            if (pTable == 0)
                return -1;
            UPInt hashValue = HashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class K>
        SPInt findIndexCore(const K& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const Entry* e = &E(index);
            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;
            for (;;)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value.First == key)
                    return index;
                index = e->NextInChain;
                if (index == static_cast<UPInt>(-1))
                    break;
                e = &E(index);
            }
            return -1;
        }

        const Entry& E(UPInt index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

        TableType* pTable;
    };

    namespace GFx
    {
        class FontData
        {
        public:
            struct KerningPair
            {
                UInt16 Char1;
                UInt16 Char2;

                bool operator==(const KerningPair& other) const { return Char1 == other.Char1 && Char2 == other.Char2; }
            };

            typedef HashNode<KerningPair, float, FixedSizeHash<KerningPair> > KerningNode;
            typedef HashSetBase<KerningNode, FixedSizeHash<KerningPair>,
                                HashsetCachedNodeEntry<KerningNode, FixedSizeHash<KerningPair> > >
                KerningHash;

            virtual float GetKerningAdjustment(unsigned int LastCode, unsigned int code) const;

            uint8_t fontBase[0x80 - 8];
            KerningHash KerningPairs;
        };

        float FontData::GetKerningAdjustment(unsigned int LastCode, unsigned int code) const
        {
            KerningPair k;
            k.Char1 = static_cast<UInt16>(LastCode);
            k.Char2 = static_cast<UInt16>(code);
            const KerningNode* node = KerningPairs.Get(k);
            if (node)
                return node->Second;
            return 0;
        }
    }
}
}   // namespace f4m_14230baf0

// @f4 0x14230bbb0
// Scaleform::GFx::FontDataBound::GetKerningAdjustment   gfx_fontresource.h:471
namespace f4m_14230bbc0 {
// GFx_FontDataBound_GetKerningAdjustment: calls virtual function 4 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230bbc0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct Object_14230bbc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230bbc0* inner;  // 38

    void GFx_FontDataBound_GetKerningAdjustment();
};

void Object_14230bbc0::GFx_FontDataBound_GetKerningAdjustment()
{
    inner->Unk04();
}
}   // namespace f4m_14230bbc0

// @f4 0x14230bbc0
// Scaleform::GFx::FontDataCompactedGfx::GetKerningAdjustment   gfx_fontresource.cpp:1521
namespace f4m_14230bbd0 {
struct MeterOwner_14230bbd0 {
    uint8_t unk00[0x50];
    uint8_t body[0x44];
    uint32_t divisor;
};

float GFx_CompactedFont_GetKerningAdjustment(void* self, float value);

float GFx_FontDataCompactedGfx_GetKerningAdjustment(MeterOwner_14230bbd0* self, float value)
{
    float scaled = GFx_CompactedFont_GetKerningAdjustment(&self->body, value);
    int64_t divisor = self->divisor;
    return scaled * 1024.0f / (float)divisor;
}
}   // namespace f4m_14230bbd0

// @f4 0x14230bc00
// Scaleform::GFx::FontDataCompactedSwf::GetKerningAdjustment   gfx_fontresource.cpp:1386
namespace f4m_14230bc10 {
float GFx_CompactedFont_GetKerningAdjustment_2(uint64_t);

float GFx_FontDataCompactedSwf_GetKerningAdjustment(uint64_t arg1)
{
    const float callResult131 = GFx_CompactedFont_GetKerningAdjustment_2((arg1 + 0x60));
    const uint32_t value181 = *reinterpret_cast<const uint32_t*>(arg1 + 0xa4);
    const float value271 = 1024.0f;
    return ((callResult131 * value271) / static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value181))));
}
}   // namespace f4m_14230bc10

// @f4 0x14230bc40
// Scaleform::GFx::FontResource::GetKey   gfx_fontresource.h:673
namespace f4m_14230bc50 {
struct Object;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
};

void GFx_ResourceKey_ctor_2(unsigned __int64, void*);

unsigned __int64 GFx_FontResource_GetKey(Object* apThis, unsigned __int64 auiArg1)
{
	GFx_ResourceKey_ctor_2(auiArg1, &apThis->k28);
	return auiArg1;
}
}   // namespace f4m_14230bc50

// @f4 0x14230bc60
// Scaleform::GFx::GFxSystemFontResourceKeyInterface::GetKeyType   gfx_fontresource.cpp:1760
namespace f4m_14230bc70 {
// Returns zero.
int GFx_GFxSystemFontResourceKeyInterface_GetKeyType() { return 0; }
}   // namespace f4m_14230bc70

// @f4 0x14230bc70
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetLeading   gfx_fontcompactor.h:264
namespace f4m_14230bc80 {
struct Obj {
    char m_pad[0x50];
    float m_value;
};

float GFx_CompactedFont_GetLeading(Obj* self) { return self->m_value; }
}   // namespace f4m_14230bc80

// @f4 0x14230bc80
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetMoveX   gfx_fontcompactor.h:149
namespace f4m_14230bc90 {
struct Record_14230bc90
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int GFx_GlyphPathIterator_GetMoveX(const Record_14230bc90* record)
{
    return record->unk14;
}
}   // namespace f4m_14230bc90

// @f4 0x14230bc90
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetMoveX   gfx_fontcompactor.h:149
namespace f4m_14230bca0 {
struct Record_14230bca0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int GFx_GlyphPathIterator_GetMoveX_2(const Record_14230bca0* record)
{
    return record->unk14;
}
}   // namespace f4m_14230bca0

// @f4 0x14230bca0
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetMoveY   gfx_fontcompactor.h:150
namespace f4m_14230bcb0 {
struct Object_14230bcb0
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t GFx_GlyphPathIterator_GetMoveY(const Object_14230bcb0* object)
{
    return object->value;
}
}   // namespace f4m_14230bcb0

// @f4 0x14230bcb0
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetMoveY   gfx_fontcompactor.h:150
namespace f4m_14230bcc0 {
struct Record_14230bcc0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int GFx_GlyphPathIterator_GetMoveY_2(const Record_14230bcc0* record)
{
    return record->unk18;
}
}   // namespace f4m_14230bcc0

// @f4 0x14230bcc0
// Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetName   gfx_fontcompactor.h:266
namespace f4m_14230bcd0 {
// GFx_CompactedFont_GetName: returns the pointer field at offset 0x28.
// src: reasoned name from the field access shape.
struct Unk14230bcd0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* GFx_CompactedFont_GetName(Unk14230bcd0* self) {
    return self->value28;
}
}   // namespace f4m_14230bcd0

// @f4 0x14230bcd0
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetName   gfx_fontcompactor.h:266
namespace f4m_14230bce0 {
// GFx_CompactedFont_GetName_2: returns the pointer field at offset 0x28.
// src: reasoned name from the field access shape.
struct Unk14230bce0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* GFx_CompactedFont_GetName_2(Unk14230bce0* self) {
    return self->value28;
}
}   // namespace f4m_14230bce0

// @f4 0x14230bce0
// Scaleform::GFx::FontData::GetName   gfx_fontresource.h:268
namespace f4m_14230bcf0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    void* unk38;
};

void* GFx_FontData_GetName(C* self)
{
    return self->unk38;
}
}   // namespace f4m_14230bcf0

// @f4 0x14230bcf0
// Scaleform::GFx::FontDataBound::GetName   gfx_fontresource.h:461
namespace f4m_14230bd00 {
// GFx_FontDataBound_GetName: calls virtual function 1 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230bd00 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_14230bd00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230bd00* inner;  // 38

    void GFx_FontDataBound_GetName();
};

void Object_14230bd00::GFx_FontDataBound_GetName()
{
    inner->Unk01();
}
}   // namespace f4m_14230bd00

// @f4 0x14230bd00
// Scaleform::GFx::FontDataCompactedGfx::GetName   gfx_fontresource.cpp:1552
namespace f4m_14230bd10 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    void* unk78;
};

void* GFx_FontDataCompactedGfx_GetName(C* self)
{
    return self->unk78;
}
}   // namespace f4m_14230bd10

// @f4 0x14230bd10
// Scaleform::GFx::FontDataCompactedSwf::GetName   gfx_fontresource.cpp:1419
namespace f4m_14230bd20 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* GFx_FontDataCompactedSwf_GetName(Obj* self) { return self->m_value; }
}   // namespace f4m_14230bd20

// @f4 0x14230bd20
// Scaleform::Render::Font::GetNominalGlyphHeight   render_font.h:292
namespace f4m_14230bd30 {
float Render_Font_GetNominalGlyphHeight()
{
    return 1024.0f;
}
}   // namespace f4m_14230bd30

// @f4 0x14230bd30
// Scaleform::GFx::FontDataBound::GetNominalGlyphHeight   gfx_fontresource.h:551
namespace f4m_14230bd40 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void target();
};
struct Obj {
    char m_pad[0x38];
    Base* m_obj;
};

void GFx_FontDataBound_GetNominalGlyphHeight(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14230bd40

// @f4 0x14230bd40
// Scaleform::Render::Font::GetNominalGlyphWidth   render_font.h:291
namespace f4m_14230bd50 {
float Render_Font_GetNominalGlyphWidth()
{
    return 512.0f;
}
}   // namespace f4m_14230bd50

// @f4 0x14230bd50
// Scaleform::GFx::FontDataBound::GetNominalGlyphWidth   gfx_fontresource.h:550
namespace f4m_14230bd60 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void target();
};
struct Obj {
    char m_pad[0x38];
    Base* m_obj;
};

void GFx_FontDataBound_GetNominalGlyphWidth(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14230bd60

// @f4 0x14230bd60
// Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetNominalSize   gfx_fontcompactor.h:268
namespace f4m_14230bd70 {
struct Record_14230bd70
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
};
int GFx_CompactedFont_GetNominalSize(const Record_14230bd70* record)
{
    return record->unk44;
}
}   // namespace f4m_14230bd70

// @f4 0x14230bd70
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetNominalSize   gfx_fontcompactor.h:268
namespace f4m_14230bd80 {
struct Record_14230bd80
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
};
int GFx_CompactedFont_GetNominalSize_2(const Record_14230bd80* record)
{
    return record->unk44;
}
}   // namespace f4m_14230bd80

// @f4 0x14230bd80
// Scaleform::GFx::FontCompactorParams::GetNominalSize   gfx_loader.h:840
namespace f4m_14230bd90 {
struct Object_14230bd90
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t GFx_FontCompactorParams_GetNominalSize(const Object_14230bd90* object)
{
    return object->value;
}
}   // namespace f4m_14230bd90

// @f4 0x14230bd90
// Scaleform::GFx::TextureGlyphData::GetNominalSize   gfx_fontresource.h:172
namespace f4m_14230bda0 {
struct Record_14230bda0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int GFx_TextureGlyphData_GetNominalSize(const Record_14230bda0* record)
{
    return record->unk10;
}
}   // namespace f4m_14230bda0

// @f4 0x14230bda0
// Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetNumGlyphs   gfx_fontcompactor.h:251
namespace f4m_14230bdb0 {
struct Record_14230bdb0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int GFx_CompactedFont_GetNumGlyphs(const Record_14230bdb0* record)
{
    return record->unk18;
}
}   // namespace f4m_14230bdb0

// @f4 0x14230bdb0
// Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetNumGlyphs   gfx_fontcompactor.h:251
namespace f4m_14230bdc0 {
struct Record_14230bdc0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int GFx_CompactedFont_GetNumGlyphs_2(const Record_14230bdc0* record)
{
    return record->unk18;
}
}   // namespace f4m_14230bdc0

// @f4 0x14230bdc0
// Scaleform::GFx::FontData::GetPermanentGlyphShape   gfx_fontresource.cpp:685
namespace f4m_14230bdd0 {
// GFx_FontData_GetPermanentGlyphShape: returns the entry at the index, or null when the index is out of range.

struct IndexedEntries
{
    void* GFx_FontData_GetPermanentGlyphShape(unsigned int a_index) const;

    unsigned char pad00[0x48];
    void** entries;
    unsigned long long count;
};

void* IndexedEntries::GFx_FontData_GetPermanentGlyphShape(unsigned int a_index) const
{
    if (a_index < count) {
        return entries[a_index];
    }
    return 0;
}
}   // namespace f4m_14230bdd0

// @f4 0x14230bde0
// Scaleform::GFx::FontDataBound::GetPermanentGlyphShape   gfx_fontresource.h:507
namespace f4m_14230bdf0 {
// GFx_FontDataBound_GetPermanentGlyphShape: calls virtual function 14 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230bdf0 {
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
    virtual void Unk0E();  // 70
};

struct Object_14230bdf0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230bdf0* inner;  // 38

    void GFx_FontDataBound_GetPermanentGlyphShape();
};

void Object_14230bdf0::GFx_FontDataBound_GetPermanentGlyphShape()
{
    inner->Unk0E();
}
}   // namespace f4m_14230bdf0

// @f4 0x14230bdf0
// Scaleform::GFx::FontDataCompactedGfx::GetPermanentGlyphShape   gfx_fontresource.h:421
namespace f4m_14230be00 {
// Reports that no special handling is requested.
int GFx_FontDataCompactedGfx_GetPermanentGlyphShape()
{
    return 0;
}
}   // namespace f4m_14230be00

// @f4 0x14230be00
// Scaleform::GFx::FontDataCompactedSwf::GetPermanentGlyphShape   gfx_fontresource.h:365
namespace f4m_14230be10 {
// Returns zero.
int GFx_FontDataCompactedSwf_GetPermanentGlyphShape() { return 0; }
}   // namespace f4m_14230be10

// @f4 0x14230be10
// Scaleform::Ptr<Scaleform::GFx::GFxSystemFontResourceKey>::GetPtr   sf_refcount.h:530
namespace f4m_14230be20 {
struct Object_14230be20
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_Ptr_GetPtr(const Object_14230be20* object)
{
    return object->value;
}
}   // namespace f4m_14230be20

// @f4 0x14230be20
// Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>::GetPtr   sf_refcount.h:530
namespace f4m_14230be30 {
__int64 Scaleform_Ptr_GetPtr_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14230be30

// @f4 0x14230be30
// Scaleform::Ptr<Scaleform::GFx::TextureGlyphData>::GetPtr   sf_refcount.h:530
namespace f4m_14230be40 {
__int64 Scaleform_Ptr_GetPtr_3(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14230be40

// @f4 0x14230be40
// Scaleform::GFx::FontResource::GetResourceTypeCode   gfx_fontresource.h:672
namespace f4m_14230be50 {
int GFx_FontResource_GetResourceTypeCode(void* self) { return 512; }
}   // namespace f4m_14230be50

// @f4 0x14230be50
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::FontData::AdvanceEntry,Scaleform::AllocatorLH<Scaleform::GFx::FontData::AdvanceEntry,261>,Scaleform::ArrayDefaultPolicy> >::GetSize   sf_array.h:451
namespace f4m_14230be60 {
struct C {
    long long unk00;
    void* unk08;
};

void* Scaleform_ArrayBase_GetSize(C* self)
{
    return self->unk08;
}
}   // namespace f4m_14230be60

// @f4 0x14230be60
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::`anonymous namespace'::Range,Scaleform::AllocatorGH<Scaleform::GFx::`anonymous namespace'::Range,2>,Scaleform::ArrayDefaultPolicy> >::GetSize   sf_array.h:451
namespace f4m_14230be70 {
struct C {
    long long unk00;
    void* unk08;
};

void* Scaleform_ArrayBase_GetSize_2(C* self)
{
    return self->unk08;
}
}   // namespace f4m_14230be70

// @f4 0x14230be70
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureGlyph,Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph,261>,Scaleform::ArrayDefaultPolicy> >::GetSize   sf_array.h:451
namespace f4m_14230be80 {
// Scaleform_ArrayBase_GetSize_3: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct Self14230be80 {
    long long unk00;
    long long value;
};

long long Scaleform_ArrayBase_GetSize_3(Self14230be80* self)
{
    return self->value;
}
}   // namespace f4m_14230be80

// @f4 0x14230be80
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,261>,Scaleform::ArrayDefaultPolicy> >::GetS   sf_array.h:451
namespace f4m_14230be90 {
// Stand-in for a class whose member at offset 8 is a pointer.
class Class_14230be90 {
public:
    unsigned __int64 unk00;
    void *unk08;

    void *Scaleform_ArrayBase_GetSize_4();
};

// Returns the pointer member at offset 8.
void *Class_14230be90::Scaleform_ArrayBase_GetSize_4() {
    return unk08;
}
}   // namespace f4m_14230be90

// @f4 0x14230be90
// Scaleform::ArrayPagedBase<unsigned char,12,256,Scaleform::AllocatorPagedLH_POD<unsigned char,261> >::GetSize   sf_arraypaged.h:317
namespace f4m_14230bea0 {
// Owner type is not in the shared headers yet; layout taken from the field accesses.
class Unk14230bea0 {
public:
    void* unk00;
    void* unk08;

    void* Scaleform_ArrayPagedBase_GetSize();
};

// Returns the pointer stored at offset 8.
void* Unk14230bea0::Scaleform_ArrayPagedBase_GetSize() {
    return unk08;
}
}   // namespace f4m_14230bea0

// @f4 0x14230bea0
// Scaleform::ArrayUnsafeBase<char,Scaleform::AllocatorGH_POD<char,2> >::GetSize   sf_arrayunsafe.h:179
namespace f4m_14230beb0 {
// Scaleform_ArrayUnsafeBase_GetSize: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct Self14230beb0 {
    long long unk00;
    long long value;
};

long long Scaleform_ArrayUnsafeBase_GetSize(Self14230beb0* self)
{
    return self->value;
}
}   // namespace f4m_14230beb0

// @f4 0x14230beb0
// Scaleform::ArrayUnsafeBase<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,261> >::GetSize   sf_arrayunsafe.h:179
namespace f4m_14230bec0 {
// Returns the qword stored at offset 8 of the object.
int64_t Scaleform_ArrayUnsafeBase_GetSize_2(int64_t *base)
{
    return base[1];
}
}   // namespace f4m_14230bec0

// @f4 0x14230bec0
// Scaleform::Hash<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short>,Scaleform::AllocatorLH<unsigned short,261>,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHa   sf_hash.h:1373
namespace f4m_14230bed0 {
struct PointerChain_14230bed0 {
    PointerChain_14230bed0* next;
};

PointerChain_14230bed0* Scaleform_Hash_GetSize(PointerChain_14230bed0* chain)
{
    if (chain->next == 0)
        return chain->next;
    return chain->next->next;
}
}   // namespace f4m_14230bed0

// @f4 0x14230bed0
// Scaleform::HashSetBase<Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short> >,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned sh   sf_hash.h:406
namespace f4m_14230bee0 {
struct PointerChain {
    PointerChain* next;
};

PointerChain* Scaleform_HashSetBase_GetSize(PointerChain* chain)
{
    if (chain->next == 0)
        return chain->next;
    return chain->next->next;
}
}   // namespace f4m_14230bee0

// @f4 0x14230bee0
// Scaleform::GFx::PathDataDecoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetSize   gfx_pathdatastorage.h:214
namespace f4m_14230bef0 {
struct Node_14230bef0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int value;
};
struct Record_14230bef0
{
    Node_14230bef0* target;
};
unsigned int GFx_PathDataDecoder_GetSize(const Record_14230bef0* record)
{
    return record->target->value;
}
}   // namespace f4m_14230bef0

// @f4 0x14230bef0
// Scaleform::GFx::PathDataDecoder<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetSize   gfx_pathdatastorage.h:214
namespace f4m_14230bf00 {
struct Node_14230bf00
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int value;
};
struct Record_14230bf00
{
    Node_14230bf00* target;
};
unsigned int GFx_PathDataDecoder_GetSize_2(const Record_14230bf00* record)
{
    return record->target->value;
}
}   // namespace f4m_14230bf00

// @f4 0x14230bf00
// Scaleform::Render::Font::GetTemporaryGlyphShape   render_font.h:258
namespace f4m_14230bf10 {
// Always false (a trivial override).
bool Render_Font_GetTemporaryGlyphShape()
{
    return false;
}
}   // namespace f4m_14230bf10

// @f4 0x14230bf10
// Scaleform::GFx::FontDataBound::GetTemporaryGlyphShape   gfx_fontresource.h:516
namespace f4m_14230bf20 {
// GFx_FontDataBound_GetTemporaryGlyphShape: calls virtual function 15 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230bf20 {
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
    virtual void Unk0F();  // 78
};

struct Object_14230bf20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230bf20* inner;  // 38

    void GFx_FontDataBound_GetTemporaryGlyphShape();
};

void Object_14230bf20::GFx_FontDataBound_GetTemporaryGlyphShape()
{
    inner->Unk0F();
}
}   // namespace f4m_14230bf20

// @f4 0x14230bf20
// Scaleform::GFx::FontDataCompactedGfx::GetTemporaryGlyphShape   gfx_fontresource.cpp:1507
namespace f4m_14230bf30 {
void Scaleform_GFx_GetGlyphShape(void*, void*, void*, void*);

void GFx_FontDataCompactedGfx_GetTemporaryGlyphShape(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    Scaleform_GFx_GetGlyphShape(apArg1, apArg2, apArg4, apArg4);
}
}   // namespace f4m_14230bf30

// @f4 0x14230bf30
// Scaleform::GFx::FontDataCompactedSwf::GetTemporaryGlyphShape   gfx_fontresource.cpp:1372
namespace f4m_14230bf40 {
void Scaleform_GFx_GetGlyphShape_2(void*, void*, void*, void*);

void GFx_FontDataCompactedSwf_GetTemporaryGlyphShape(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    Scaleform_GFx_GetGlyphShape_2(apArg1, apArg2, apArg4, apArg4);
}
}   // namespace f4m_14230bf40

// @f4 0x14230bf40
// Scaleform::Render::Font::GetTextureGlyph   render_font.h:239
namespace f4m_14230bf50 {
// Returns zero.
int Render_Font_GetTextureGlyph() { return 0; }
}   // namespace f4m_14230bf50

// @f4 0x14230bf50
// Scaleform::GFx::FontData::GetTextureGlyph   gfx_fontresource.cpp:186
namespace f4m_14230bf60 {
class ItemContainer;

void* GFx_TextureGlyphData_GetTextureGlyph(ItemContainer* container, uint32_t index);

class ItemContainer {
public:
    uint8_t pad0[0x28];
    uint32_t count;
};

class ItemOwner {
public:
    void* GetItem(uint32_t index);

    uint8_t pad0[0x40];
    ItemContainer* container;
};

void* ItemOwner::GetItem(uint32_t index)
{
    ItemContainer* c = container;
    if (c != nullptr && index < c->count) {
        return GFx_TextureGlyphData_GetTextureGlyph(c, index);
    }
    return nullptr;
}
}   // namespace f4m_14230bf60

// @f4 0x14230bf70
// Scaleform::GFx::FontDataBound::GetTextureGlyph   gfx_fontresource.cpp:1606
namespace f4m_14230bf80 {
struct IndexedList;

extern void* GFx_TextureGlyphData_GetTextureGlyph(IndexedList* list, uint32_t index);

struct IndexedList {
    uint8_t pad0[0x28];
    uint32_t count;
};

class ListOwner {
public:
    void* GetAt(uint32_t index);

    uint8_t pad0[0x40];
    IndexedList* list;
};

void* ListOwner::GetAt(uint32_t index)
{
    if (list && index < list->count) {
        return GFx_TextureGlyphData_GetTextureGlyph(list, index);
    }
    return nullptr;
}
}   // namespace f4m_14230bf80

// @f4 0x14230bf90
// Scaleform::GFx::TextureGlyphData::GetTextureGlyph   gfx_fontresource.cpp:52
namespace f4m_14230bfa0 {
// Scaleform::Render::TextureGlyph vftable
extern const void* const DAT_142eba348[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    namespace Render
    {
        class Image
        {
        public:
            virtual ~Image();
            virtual void AddRef();
            virtual void Release();
        };

        template <class T>
        class __declspec(align(16)) Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}
            void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }

            T x1, y1, x2, y2;
        };

        template <class T>
        class Point
        {
        public:
            Point() {}
            void SetPoint(T x_, T y_) { x = x_; y = y_; }

            T x, y;
        };

        // The game's TextureGlyph vftable (DAT_142eba348) has no symbol-map name,
        // so the ctor stores it by hand.
        struct __declspec(novtable) TextureGlyph : public RefCountBase<TextureGlyph, 2>
        {
            TextureGlyph() : pImage((*reinterpret_cast<const void* const**>(this) = DAT_142eba348, Ptr<Image>())), BindIndex(~0u) {}

            Ptr<Image> pImage;
            Rect<float> UvBounds;
            Point<float> UvOrigin;
            unsigned int BindIndex;
        };

    }
}

// GetTextureGlyph's dummyTextureGlyph, its init guard ($S4) and its atexit destructor thunk
extern Scaleform::Render::TextureGlyph dummyTextureGlyph_f;
extern unsigned int DAT_146591a50;
void __cdecl GetTextureGlyph_5_destroy_dummyTextureGlyph();

namespace Scaleform
{
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }

        struct
        {
            T* Data;
            UPInt Size;
            SizePolicy Policy;
        } Data;
    };

    template <class C, int StatType>
    class RefCountBaseNTS
    {
    public:
        void* vfptr;
        int RefCount;
    };

    namespace GFx
    {
        // stand-in: only the glyph array is reached here
        class TextureGlyphData : public RefCountBaseNTS<TextureGlyphData, 261>
        {
        public:
            const Render::TextureGlyph& GetTextureGlyph(unsigned int glyphIndex) const;

            void* PackTextureConfig[2];
            ArrayLH<Render::TextureGlyph, 261, ArrayDefaultPolicy> TextureGlyphs;
        };

        // src: PC_PDB_2019 0x14230bfa0
        const Render::TextureGlyph& TextureGlyphData::GetTextureGlyph(unsigned int glyphIndex) const
        {
            if (glyphIndex >= TextureGlyphs.GetSize())
            {
                if (!(DAT_146591a50 & 1))
                {
                    DAT_146591a50 |= 1;
                    ::new (&dummyTextureGlyph_f) Render::TextureGlyph();
                    atexit(GetTextureGlyph_5_destroy_dummyTextureGlyph);
                }
                return dummyTextureGlyph_f;
            }
            return TextureGlyphs[glyphIndex];
        }
    }
}
}   // namespace f4m_14230bfa0

// @f4 0x14230c030
// Scaleform::Render::Font::GetTextureGlyphData   render_font.h:242
namespace f4m_14230c040 {
// Returns zero.
int Render_Font_GetTextureGlyphData() { return 0; }
}   // namespace f4m_14230c040

// @f4 0x14230c040
// Scaleform::GFx::FontData::GetTextureGlyphData   gfx_fontresource.h:276
namespace f4m_14230c050 {
// GFx_FontData_GetTextureGlyphData: getter at offset 0x40 (src: reasoned from mov rax,[rcx+0x40]; ret).
struct Self14230c050 {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long value;
};

long long GFx_FontData_GetTextureGlyphData(Self14230c050* self)
{
    return self->value;
}
}   // namespace f4m_14230c050

// @f4 0x14230c050
// Scaleform::GFx::FontDataBound::GetTextureGlyphData   gfx_fontresource.h:498
namespace f4m_14230c060 {
// GFx_FontDataBound_GetTextureGlyphData: getter at offset 0x40 (src: reasoned from mov rax,[rcx+0x40]; ret).
struct Self14230c060 {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long value;
};

long long GFx_FontDataBound_GetTextureGlyphData(Self14230c060* self)
{
    return self->value;
}
}   // namespace f4m_14230c060

// @f4 0x14230c060
// Scaleform::Render::Font::GetTextureGlyphHeight   render_font.h:246
namespace f4m_14230c070 {
float Render_Font_GetTextureGlyphHeight()
{
    return 0.0f;
}
}   // namespace f4m_14230c070

// @f4 0x14230c070
// Scaleform::GFx::FontData::GetTextureGlyphHeight   gfx_fontresource.cpp:193
namespace f4m_14230c080 {
extern double DAT_142d20de8;
extern double DAT_142eea1b0;

struct Target
{
    uint8_t unknown000[0x40];
    struct Value* value;
};

struct Value
{
    uint8_t unknown000[0x10];
    int unknown010;
};

float GFx_FontData_GetTextureGlyphHeight(Target* object)
{
    Value* value = object->value;
    if (value != nullptr)
    {
        double converted = (double)value->unknown010;
        converted = converted * DAT_142d20de8;
        converted = converted / DAT_142eea1b0;
        return (float)converted;
    }
    return 0.0f;
}
}   // namespace f4m_14230c080

// @f4 0x14230c0a0
// Scaleform::GFx::FontDataBound::GetTextureGlyphHeight   gfx_fontresource.h:501
namespace f4m_14230c0b0 {
// GFx_FontDataBound_GetTextureGlyphHeight: calls virtual function 13 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230c0b0 {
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
    virtual void Unk0D();  // 68
};

struct Object_14230c0b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230c0b0* inner;  // 38

    void GFx_FontDataBound_GetTextureGlyphHeight();
};

void Object_14230c0b0::GFx_FontDataBound_GetTextureGlyphHeight()
{
    inner->Unk0D();
}
}   // namespace f4m_14230c0b0

// @f4 0x14230c0b0
// Scaleform::GFx::TextureGlyphData::GetTextureGlyphScale   gfx_fontresource.cpp:103
namespace f4m_14230c0c0 {
extern float GFx_FontPackParams_GlyphBoundBox;

struct Object
{
    uint8_t unknown000[0x10];
    int32_t value010;
};

float GFx_TextureGlyphData_GetTextureGlyphScale(const Object* object)
{
    return GFx_FontPackParams_GlyphBoundBox / (float)object->value010;
}
}   // namespace f4m_14230c0c0

// @f4 0x14230c0d0
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::GetWidth   gfx_fontcompactor.h:143
namespace f4m_14230c0e0 {
struct ObjectWithWords {
  void *unk00;
  uint32_t unk08;
  int16_t value0c;
  uint16_t unk0e;
  int16_t value10;
};

int GFx_GlyphPathIterator_GetWidth(const ObjectWithWords *object) {
  return object->value10 - object->value0c;
}
}   // namespace f4m_14230c0e0

// @f4 0x14230c0e0
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::GetWidth   gfx_fontcompactor.h:143
namespace f4m_14230c0f0 {
struct F4Struct
{
    uint8_t unknown000[0xc];
    int16_t unknown00c;
    uint8_t unknown00e[2];
    int16_t unknown010;
};

int32_t GFx_GlyphPathIterator_GetWidth_2(const F4Struct* object)
{
    return object->unknown010 - object->unknown00c;
}
}   // namespace f4m_14230c0f0

// @f4 0x14230c0f0
// Scaleform::Render::Font::HasTextureGlyphs   render_font.h:295
namespace f4m_14230c100 {
class FUN_14230c100_Object
{
public:
    virtual void unknown000();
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
    virtual void* unknown058();
};

bool Render_Font_HasTextureGlyphs(FUN_14230c100_Object* object)
{
    return object->unknown058() != nullptr;
}
}   // namespace f4m_14230c100

// @f4 0x14230c110
// Scaleform::Render::Font::HasVectorOrRasterGlyphs   render_font.h:285
namespace f4m_14230c120 {
// Always true (a trivial override).
bool Render_Font_HasVectorOrRasterGlyphs()
{
    return true;
}
}   // namespace f4m_14230c120

// @f4 0x14230c120
// Scaleform::GFx::FontData::HasVectorOrRasterGlyphs   gfx_fontresource.h:289
namespace f4m_14230c130 {
namespace Scaleform
{
namespace GFx
{

struct CodeTableData
{
    size_t EntryCount;
};

struct CodeTableHash
{
    CodeTableData* pTable;

    size_t GetSize() const
    {
        return pTable == 0 ? 0 : pTable->EntryCount;
    }
};

class FontData
{
public:
    virtual ~FontData();
    virtual bool HasVectorOrRasterGlyphs() const;

    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
    uint64_t f40;
    uint64_t f48;
    uint64_t f50;
    uint64_t f58;
    CodeTableHash CodeTable;
};

bool FontData::HasVectorOrRasterGlyphs() const
{
    return CodeTable.GetSize() != 0;
}

}
}
}   // namespace f4m_14230c130

// @f4 0x14230c140
// Scaleform::GFx::FontDataBound::HasVectorOrRasterGlyphs   gfx_fontresource.h:544
namespace f4m_14230c150 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void target();
};
struct Obj {
    char m_pad[0x38];
    Base* m_obj;
};

void GFx_FontDataBound_HasVectorOrRasterGlyphs(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14230c150

// @f4 0x14230c150
// Scaleform::GFx::FontDataCompactedGfx::HasVectorOrRasterGlyphs   gfx_fontresource.cpp:1561
namespace f4m_14230c160 {
// GFx_FontDataCompactedGfx_HasVectorOrRasterGlyphs: whether the 32-bit value at +0x68 is not zero.
// src: reasoned (name unknown)
struct Object_14230c160 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint32_t value;  // 68

    bool GFx_FontDataCompactedGfx_HasVectorOrRasterGlyphs();
};

bool Object_14230c160::GFx_FontDataCompactedGfx_HasVectorOrRasterGlyphs()
{
    return value != 0;
}
}   // namespace f4m_14230c160

// @f4 0x14230c160
// Scaleform::GFx::FontDataCompactedSwf::HasVectorOrRasterGlyphs   gfx_fontresource.cpp:1428
namespace f4m_14230c170 {
// GFx_FontDataCompactedSwf_HasVectorOrRasterGlyphs: whether the 32-bit value at +0xB8 is not zero.
// src: reasoned (name unknown)
struct Object_14230c170 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint32_t value;  // B8

    bool GFx_FontDataCompactedSwf_HasVectorOrRasterGlyphs();
};

bool Object_14230c170::GFx_FontDataCompactedSwf_HasVectorOrRasterGlyphs()
{
    return value != 0;
}
}   // namespace f4m_14230c170

// @f4 0x14230c170
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair,float,Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> >,Scaleform::HashNode<Scaleform::GFx::   sf_hash.h:1238
namespace f4m_14230c180 {
// Returns whether the 8-byte value pointed to holds the sentinel -2.
char Scaleform_HashsetCachedNodeEntry_IsEmpty(__int64 *pValue)
{
    return *pValue == -2;
}
}   // namespace f4m_14230c180

// @f4 0x14230c180
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short> >,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsign   sf_hash.h:1203
namespace f4m_14230c190 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14230c190 {
public:
    int64_t f00;        // +0x00

    bool Scaleform_HashsetNodeEntry_IsEmpty();
};

bool Cls14230c190::Scaleform_HashsetNodeEntry_IsEmpty()
{
    return f00 == -2;
}
}   // namespace f4m_14230c190

// @f4 0x14230c190
// Scaleform::HashSetBase<Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short> >,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned sh   sf_hash.h:505
namespace f4m_14230c1a0 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool HashSetBase_ConstIterator_IsEnd(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_14230c1a0

// @f4 0x14230c1b0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashN   sf_hash.h:505
namespace f4m_14230c1c0 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool HashSetBase_ConstIterator_IsEnd_2(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_14230c1c0

// @f4 0x14230c1d0
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::IsFinished   gfx_fontcompactor.h:146
namespace f4m_14230c1e0 {
// GFx_GlyphPathIterator_IsFinished: whether the 32-bit value at +0x1C is zero.
// src: reasoned (name unknown)
struct Object_14230c1e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t unk18;  // 18
    uint32_t value;  // 1C

    bool GFx_GlyphPathIterator_IsFinished();
};

bool Object_14230c1e0::GFx_GlyphPathIterator_IsFinished()
{
    return value == 0;
}
}   // namespace f4m_14230c1e0

// @f4 0x14230c1e0
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::IsFinished   gfx_fontcompactor.h:146
namespace f4m_14230c1f0 {
// GFx_GlyphPathIterator_IsFinished_2: whether the 32-bit value at +0x1C is zero.
// src: reasoned (name unknown)
struct Object_14230c1f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t unk18;  // 18
    uint32_t value;  // 1C

    bool GFx_GlyphPathIterator_IsFinished_2();
};

bool Object_14230c1f0::GFx_GlyphPathIterator_IsFinished_2()
{
    return value == 0;
}
}   // namespace f4m_14230c1f0

// @f4 0x14230c1f0
// Scaleform::Render::Font::IsHintedRasterGlyph   render_font.h:232
namespace f4m_14230c200 {
// Always false (a trivial override).
bool Render_Font_IsHintedRasterGlyph()
{
    return false;
}
}   // namespace f4m_14230c200

// @f4 0x14230c200
// Scaleform::GFx::FontDataBound::IsHintedRasterGlyph   gfx_fontresource.h:489
namespace f4m_14230c210 {
// GFx_FontDataBound_IsHintedRasterGlyph: calls virtual function 9 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230c210 {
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
    virtual void Unk09();  // 48
};

struct Object_14230c210 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230c210* inner;  // 38

    void GFx_FontDataBound_IsHintedRasterGlyph();
};

void Object_14230c210::GFx_FontDataBound_IsHintedRasterGlyph()
{
    inner->Unk09();
}
}   // namespace f4m_14230c210

// @f4 0x14230c210
// Scaleform::Render::Font::IsHintedVectorGlyph   render_font.h:225
namespace f4m_14230c220 {
// Always false (a trivial override).
bool Render_Font_IsHintedVectorGlyph()
{
    return false;
}
}   // namespace f4m_14230c220

// @f4 0x14230c220
// Scaleform::GFx::FontDataBound::IsHintedVectorGlyph   gfx_fontresource.h:483
namespace f4m_14230c230 {
// GFx_FontDataBound_IsHintedVectorGlyph: calls virtual function 8 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230c230 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();  // 40
};

struct Object_14230c230 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230c230* inner;  // 38

    void GFx_FontDataBound_IsHintedVectorGlyph();
};

void Object_14230c230::GFx_FontDataBound_IsHintedVectorGlyph()
{
    inner->Unk08();
}
}   // namespace f4m_14230c230

// @f4 0x14230c230
// Scaleform::GFx::LoadProcess::IsLoadingFontShapes   gfx_loadprocess.h:254
namespace f4m_14230c240 {
// Always true (a trivial override).
bool GFx_LoadProcess_IsLoadingFontShapes()
{
    return true;
}
}   // namespace f4m_14230c240

// @f4 0x14230c240
// Scaleform::ConstructorMov<int>::IsMovable   sf_allocator.h:381
namespace f4m_14230c250 {
// Always true (a trivial override).
bool Scaleform_ConstructorMov_IsMovable()
{
    return true;
}
}   // namespace f4m_14230c250

// @f4 0x14230c250
// Scaleform::ConstructorMov<Scaleform::GFx::FontData::AdvanceEntry>::IsMovable   sf_allocator.h:381
namespace f4m_14230c260 {
// Always true (a trivial override).
bool Scaleform_ConstructorMov_IsMovable_2()
{
    return true;
}
}   // namespace f4m_14230c260

// @f4 0x14230c260
// Scaleform::ConstructorMov<Scaleform::GFx::`anonymous namespace'::Range>::IsMovable   sf_allocator.h:381
namespace f4m_14230c270 {
// Always true (a trivial override).
bool Scaleform_ConstructorMov_IsMovable_3()
{
    return true;
}
}   // namespace f4m_14230c270

// @f4 0x14230c270
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase> >::IsMovable   sf_allocator.h:381
namespace f4m_14230c280 {
// Always true (a trivial override).
bool Scaleform_ConstructorMov_IsMovable_4()
{
    return true;
}
}   // namespace f4m_14230c280

// @f4 0x14230c280
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::IsPathFinished   gfx_fontcompactor.h:152
namespace f4m_14230c290 {
// GFx_GlyphPathIterator_IsPathFinished: whether the 32-bit value at +0x20 is zero.
// src: reasoned (name unknown)
struct Object_14230c290 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20

    bool GFx_GlyphPathIterator_IsPathFinished();
};

bool Object_14230c290::GFx_GlyphPathIterator_IsPathFinished()
{
    return value == 0;
}
}   // namespace f4m_14230c290

// @f4 0x14230c290
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::IsPathFinished   gfx_fontcompactor.h:152
namespace f4m_14230c2a0 {
// GFx_GlyphPathIterator_IsPathFinished_2: whether the 32-bit value at +0x20 is zero.
// src: reasoned (name unknown)
struct Object_14230c2a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20

    bool GFx_GlyphPathIterator_IsPathFinished_2();
};

bool Object_14230c2a0::GFx_GlyphPathIterator_IsPathFinished_2()
{
    return value == 0;
}
}   // namespace f4m_14230c2a0

// @f4 0x14230c2a0
// Scaleform::GFx::GFxSystemFontResourceKeyInterface::KeyEquals   gfx_fontresource.cpp:1775
namespace f4m_14230c2b0 {
struct NamedRecord_14230c2b0
{
    char pad00[0x10];
    unsigned __int64 id;          // 0x10
    unsigned __int64 nameTagged;  // 0x18: low two bits are tags, text starts 0xC into the target
    unsigned int kind;            // 0x20
};

struct RecordKey_14230c2b0
{
    void* owner;                         // 0x00
    NamedRecord_14230c2b0* record;       // 0x08
};

// True when the key belongs to the owner and its record has the same name, id and kind.
bool GFx_GFxSystemFontResourceKeyInterface_KeyEquals(void* owner, NamedRecord_14230c2b0* record, RecordKey_14230c2b0* key)
{
    if (owner != key->owner)
        return false;
    NamedRecord_14230c2b0* other = key->record;
    const char* name = (const char*)((record->nameTagged & ~(unsigned __int64)3) + 0xC);
    const char* otherName = (const char*)((other->nameTagged & ~(unsigned __int64)3) + 0xC);
    return strcmp(name, otherName) == 0
        && record->id == other->id
        && record->kind == other->kind;
}
}   // namespace f4m_14230c2b0

// @f4 0x14230c310
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::LineTo   render_shapedatapacked.h:398
namespace f4m_14230c320 {
// src: PC_PDB_2019 0x14230c320
// Scaleform::Render::ShapeDataPacked<ArrayLH_POD<unsigned char,2,ArrayDefaultPolicy> >::LineTo
// (Scaleform/GFx/GFx_FontResource.cpp): scales the end point to integer units and encodes the edge from the
// last point as a horizontal, vertical or general line, then advances the last point.

namespace Scaleform
{
    struct ArrayDefaultPolicy
    {
    };

    template <class T, int SID, class SizePolicy>
    class ArrayLH_POD
    {
    };

    namespace Render
    {
        // src: PC_PDB_2019 (ShapePosInfo, reduced)
        struct ShapePosInfo
        {
            unsigned int Pos;   // 00
            int StartX;         // 04
            int StartY;         // 08
            int LastX;          // 0C
            int LastY;          // 10
        };

        // src: PC_PDB_2019 (PathDataEncoder<Container>); the edge writers are shared with other encoders
        // (identical code folded), so they are called by address
        template <class Container>
        class PathDataEncoder
        {
        public:
            PathDataEncoder(Container* data, float sfactor) : pData(data), Sfactor(sfactor) {}

            unsigned int Render_PathDataEncoder_WriteHLine(int dx);           // WriteHLine
            unsigned int Render_PathDataEncoder_WriteVLine(int dy);           // WriteVLine
            unsigned int Render_PathDataEncoder_WriteLine(int dx, int dy);   // WriteLine

            Container* pData;   // 00
            float Sfactor;      // 08
        };

        // src: PC_PDB_2019 (ShapeDataInterface, reduced)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();

            int RefCount;   // 08
        };

        // src: PC_PDB_2019 (ShapeDataPacked<Container>, reduced)
        template <class Container>
        class ShapeDataPacked : public ShapeDataInterface
        {
        public:
            virtual void LineTo(ShapePosInfo* pos, float x, float y);

            Container* pContainer;        // 10
            char Decoder[0x10];           // 18 ShapeDataPackedDecoder<Container>, not used here
            unsigned int StartingPos;     // 28
            float Multiplier;             // 2C
        };

        template <class Container>
        void ShapeDataPacked<Container>::LineTo(ShapePosInfo* pos, float x, float y)
        {
            PathDataEncoder<Container> encoder(pContainer, Multiplier);
            int dx = int(x * Multiplier) - pos->LastX;
            int dy = int(y * Multiplier) - pos->LastY;
            if (dy == 0)
                encoder.Render_PathDataEncoder_WriteHLine(dx);
            else if (dx == 0)
                encoder.Render_PathDataEncoder_WriteVLine(dy);
            else
                encoder.Render_PathDataEncoder_WriteLine(dx, dy);
            pos->LastX += dx;
            pos->LastY += dy;
        }

        template class ShapeDataPacked<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >;
    }
}
}   // namespace f4m_14230c320

// @f4 0x14230c390
// Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::LineTo   render_shapedatapacked.h:210
namespace f4m_14230c3a0 {
struct Object;
struct Entry;

struct Object
{
    uint8_t unknown000[0x8];
    float unknown008;
};

struct Entry
{
    uint8_t unknown000[0xc];
    int unknown00c;
    int unknown010;
};

uint32_t Render_PathDataEncoder_WriteHLine(Object*, int);  // ShapeEncoder::WriteHorizontalEdge (src: f4decomp symbol map)
uint32_t Render_PathDataEncoder_WriteLine(Object*, int, int);
uint32_t Render_PathDataEncoder_WriteVLine(Object*, int);  // ShapeEncoder::WriteVerticalEdge (src: f4decomp symbol map)

void Render_ShapeDataPackedEncoder_LineTo(Object* object, Entry* entry, float amount, float scale)
{
    int value;
    int count;

    count = (int)(object->unknown008 * amount) - entry->unknown00c;
    value = (int)(object->unknown008 * scale) - entry->unknown010;
    if (value == 0)
    {
        Render_PathDataEncoder_WriteHLine(object, count);
    }
    else if (count == 0)
    {
        Render_PathDataEncoder_WriteVLine(object, value);
    }
    else
    {
        Render_PathDataEncoder_WriteLine(object, count, value);
    }
    entry->unknown00c = entry->unknown00c + count;
    entry->unknown010 = entry->unknown010 + value;
}
}   // namespace f4m_14230c3a0

// @f4 0x14230c430
// Scaleform::ArrayData<int,Scaleform::AllocatorGH<int,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_14230c440 {
inline void* operator new(size_t, void* p) throw() { return p; }

struct Array_14230c440;
void Scaleform_ArrayDataBase_Reserve_3(Array_14230c440* a, Array_14230c440* b, uint64_t newCap);

struct Array_14230c440 {
    uint32_t* data;
    uint64_t size;
    uint64_t capacity;

    void Resize(const uint64_t& newSize)
    {
        if (newSize < size) {
            if (newSize < (capacity >> 1))
                Scaleform_ArrayDataBase_Reserve_3(this, this, newSize);
        } else if (newSize > capacity) {
            Scaleform_ArrayDataBase_Reserve_3(this, this, newSize + (newSize >> 2));
        }
        size = newSize;
    }

    void Scaleform_ArrayData_PushBack(const uint32_t* value);
};

void Array_14230c440::Scaleform_ArrayData_PushBack(const uint32_t* value)
{
    Resize(size + 1);
    new (&data[size - 1]) uint32_t(*value);
}
}   // namespace f4m_14230c440

// @f4 0x14230c4b0
// Scaleform::ArrayData<Scaleform::GFx::`anonymous namespace'::Range,Scaleform::AllocatorGH<Scaleform::GFx::`anonymous namespace'::Range,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_14230c4c0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;
    extern "C++" void Scaleform_ArrayDataBase_Reserve(void *self, void const * pheapAddr, unsigned __int64 newCapacity);
    namespace GFx { namespace { struct Range { unsigned short a; unsigned short b; }; } }


    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity) { Scaleform_ArrayDataBase_Reserve(this, pheapAddr, newCapacity); }

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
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

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x14230c4c0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::Range, AllocatorGH<GFx::Range, 2>, ArrayDefaultPolicy>::PushBack(GFx::Range const& val);
}
}   // namespace f4m_14230c4c0

// @f4 0x14230c550
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::QuadTo   render_shapedatapacked.h:404
namespace f4m_14230c560 {
// Stand-in for the object that supplies the payload and the scale factor.
struct Placement_14230c560 {
    unsigned char pad00[0x10];
    unsigned long long unk10;   // +0x10: payload qword
    unsigned char pad18[0x14];
    float unk2c;                // +0x2c: scale factor
};

// Stand-in for the block whose two accumulated offsets are updated.
struct OffsetBlock_14230c560 {
    unsigned char pad00[0x0c];
    int unk0c;                  // +0x0c
    int unk10;                  // +0x10
};

// Argument block handed to the sink: a qword payload and a float, 16 bytes wide.
struct Payload_14230c560 {
    unsigned long long unk00;
    float unk08;
};

extern void Render_PathDataEncoder_WriteQuad(Payload_14230c560* payload, int d, int r, int e, int b);

void Render_ShapeDataPacked_QuadTo(Placement_14230c560* self, OffsetBlock_14230c560* block,
                   float a3, float a4, float a5, float a6)
{
    float f = self->unk2c;
    Payload_14230c560 payload;
    payload.unk00 = self->unk10;
    payload.unk08 = f;

    int e = (int)(f * a5) - block->unk0c;
    int b = (int)(f * a6) - block->unk10;
    int r = (int)(f * a4) - block->unk10;
    int d = (int)(f * a3) - block->unk0c;

    Render_PathDataEncoder_WriteQuad(&payload, d, r, e, b);

    block->unk0c += e;
    block->unk10 += b;
}
}   // namespace f4m_14230c560

// @f4 0x14230c5e0
// Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::QuadTo   render_shapedatapacked.h:222
namespace f4m_14230c5f0 {
// Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayLH_POD<unsigned char,2,
// Scaleform::ArrayDefaultPolicy> >::QuadTo  // src: PDB 1.10.155

// Writes packed path records into its data array.  src: PDB 1.10.155
struct PathDataEncoder {
    void* Data;
};

// PathDataEncoder::WriteQuad  // src: PDB 1.10.155
void Render_PathDataEncoder_WriteQuad(PathDataEncoder* pEncoder, int x0, int y0, int x1, int y1);

// Scales incoming float coordinates into packed integer units and appends the quads.
// src: PDB 1.10.155
struct ShapeDataPackedEncoder {
    PathDataEncoder Encoder;
    float Multiplier;
};

// Cursor state of the packed path being written.  src: PDB 1.10.155
struct ShapePosInfo {
    unsigned int Pos;
    int StartX;
    int StartY;
    int LastX;
    int LastY;
};

void Render_ShapeDataPackedEncoder_QuadTo(ShapeDataPackedEncoder* pEncoder, ShapePosInfo* pos, float cx, float cy, float ax, float ay)
{
    int endX = (int)(pEncoder->Multiplier * ax) - pos->LastX;
    int endY = (int)(pEncoder->Multiplier * ay) - pos->LastY;

    Render_PathDataEncoder_WriteQuad(&pEncoder->Encoder,
                  (int)(pEncoder->Multiplier * cx) - pos->LastX,
                  (int)(pEncoder->Multiplier * cy) - pos->LastY,
                  endX,
                  endY);

    pos->LastX += endX;
    pos->LastY += endY;
}
}   // namespace f4m_14230c5f0

// @f4 0x14230e950
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::ReadBounds   gfx_fontcompactor.h:115
namespace f4m_14230e960 {
namespace Scaleform
{
class MemoryHeap;

// src: PC_PDB_2019 0x14230e960 (container type)
// src: reasoned names for the paged storage fields
template <class T, int PageShift, int PtrPoolInc, int Stat>
class ArrayPagedLH_POD
{
    MemoryHeap* Heap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;

public:
    const T& operator[](size_t index) const
    {
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }
};

namespace GFx
{
// src: PC_PDB_2019 0x14230e960 (decoder type)
// src: reasoned names for the signed coordinate reader and its byte source
template <class Container>
class PathDataDecoder
{
    const Container& Bytes;

public:
    unsigned ReadSInt15(unsigned pos, int* value) const
    {
        int decoded = static_cast<signed char>(Bytes[pos]);
        unsigned length;
        if ((decoded & 1) == 0)
        {
            decoded >>= 1;
            length = 1;
        }
        else
        {
            decoded >>= 1;
            int high = static_cast<signed char>(Bytes[pos + 1]);
            decoded = (high << 7) | (decoded & 0x7f);
            length = 2;
        }

        *value = decoded;
        return length;
    }
};

// src: PC_PDB_2019 0x14230e960
template <class Container>
class GlyphPathIterator
{
    PathDataDecoder<Container> Data;
    unsigned Pos;
    short XMin;
    short YMin;
    short XMax;
    short YMax;
    int MoveX;
    int MoveY;
    unsigned NumContours;
    unsigned NumEdges;
    unsigned EdgePos;
    bool JumpToPos;

public:
    void ReadBounds(unsigned pos);
};

// src: PC_PDB_2019 0x14230e960
template <>
void GlyphPathIterator<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::ReadBounds(unsigned pos)
{
    int coordinate;
    Pos = pos;
    Pos += Data.ReadSInt15(Pos, &coordinate);
    XMin = static_cast<short>(coordinate);
    Pos += Data.ReadSInt15(Pos, &coordinate);
    YMin = static_cast<short>(coordinate);
    Pos += Data.ReadSInt15(Pos, &coordinate);
    XMax = static_cast<short>(coordinate);
    Pos += Data.ReadSInt15(Pos, &coordinate);
    YMax = static_cast<short>(coordinate);
}
}
}
}   // namespace f4m_14230e960

// @f4 0x14230eb20
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::ReadBounds   gfx_fontcompactor.h:115
namespace f4m_14230eb30 {
namespace Scaleform {

template<typename T, unsigned int N>
class ArrayUnsafeLH_POD
{
public:
    T* Data;
    T ValueAt(unsigned pos) const { return Data[pos]; }
};

namespace GFx {

template<class ContainerType> class PathDataDecoder
{
public:
    const ContainerType* Data;
    unsigned ReadSInt15(unsigned pos, int* v) const
    {
        int t = (signed char)Data->ValueAt(pos);
        if ((t & 1) == 0)
        {
            *v = t >> 1;
            return 1;
        }
        t = int((t >> 1) & 0x7f);
        *v = int(t | ((signed char)Data->ValueAt(pos + 1) << 7));
        return 2;
    }
};

template<class ContainerType> class GlyphPathIterator
{
public:
    typedef PathDataDecoder<ContainerType> PathDataDecoderType;

    void ReadBounds(unsigned pos);

    PathDataDecoderType Data;
    unsigned   Pos;
    short      XMin, YMin, XMax, YMax;
    int        MoveX, MoveY;
    unsigned   NumContours;
    unsigned   NumEdges;
    unsigned   EdgePos;
    bool       JumpToPos;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14230eb30
void Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char, 261> >::ReadBounds(unsigned int pos)
{
    int t;
    Pos  = pos;
    Pos += Data.ReadSInt15(Pos, &t); XMin = (short)t;
    Pos += Data.ReadSInt15(Pos, &t); YMin = (short)t;
    Pos += Data.ReadSInt15(Pos, &t); XMax = (short)t;
    Pos += Data.ReadSInt15(Pos, &t); YMax = (short)t;
}
}   // namespace f4m_14230eb30

// @f4 0x14230ec50
// Scaleform::GFx::PathDataDecoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::ReadChar   gfx_pathdatastorage.h:217
namespace f4m_14230ec60 {
struct Inner
{
    uint8_t unknown000[0x20];
    uint8_t** unknown020;
};

struct Outer
{
    Inner* unknown000;
};

uint8_t GFx_PathDataDecoder_ReadChar(Outer* object, uint32_t index)
{
    return object->unknown000->unknown020[(uint64_t)index >> 12][index & 0xfff];
}
}   // namespace f4m_14230ec60

// @f4 0x14230ec80
// Scaleform::GFx::PathDataDecoder<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::ReadChar   gfx_pathdatastorage.h:217
namespace f4m_14230ec90 {
// src: reasoned - reads a byte from a doubly indirect array using an unsigned index.
unsigned char GetIndirectArrayByte(const unsigned char* const* const* values, unsigned int index)
{
    return (**values)[index];
}
}   // namespace f4m_14230ec90

// @f4 0x14230ec90
// Scaleform::GFx::FontData::ReadCodeTable   gfx_fontresource.cpp:643
namespace f4m_14230eca0 {
// "reading code table at offset %d\n"
extern const char DAT_142ee9fb8[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned char UByte;
    typedef unsigned short UInt16;

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class C>
    class IdentityHash
    {
    public:
        UPInt operator()(const C& data) const { return (UPInt)data; }
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeRef
        {
            const C* pFirst;
            const U* pSecond;

            NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}

            UPInt GetHash() const { return HashF()(*pFirst); }
        };

        struct NodeHashF
        {
            UPInt operator()(const HashNode& data) const { return HashF()(data.First); }
            UPInt operator()(const NodeRef& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
        };

        HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        C First;
        U Second;
    };

    template <class C, class HashF>
    class HashsetNodeEntry
    {
    public:
        template <class CRef>
        HashsetNodeEntry(const CRef& key, SPInt next) : NextInChain(next), Value(key) {}
        HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
        void SetCachedHash(UPInt) {}

        SPInt NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        UPInt GetSize() const { return pTable == 0 ? 0 : (UPInt)pTable->EntryCount; }

        void SetCapacity(void* pheapAddr, UPInt newSize)
        {
            UPInt newRawSize = (newSize * 5) / 4;
            if (newRawSize <= GetSize())
                return;
            setRawCapacity(pheapAddr, newRawSize);
        }

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

    private:
        Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }

        void CheckExpand(void* pheapAddr)
        {
            if (pTable == 0)
                setRawCapacity(pheapAddr, 8);
            else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
                setRawCapacity(pheapAddr, (pTable->SizeMask + 1) * 2);
        }

        template <class CRef>
        void add(void* pheapAddr, const CRef& key, UPInt hashValue)
        {
            CheckExpand(pheapAddr);
            hashValue &= pTable->SizeMask;
            pTable->EntryCount++;

            SPInt index = (SPInt)hashValue;
            Entry* naturalEntry = &E(index);
            if (naturalEntry->IsEmpty())
            {
                ::new (naturalEntry) Entry(key, -1);
            }
            else
            {
                SPInt blankIndex = index;
                do
                {
                    blankIndex = (blankIndex + 1) & pTable->SizeMask;
                } while (!E(blankIndex).IsEmpty());

                Entry* blankEntry = &E(blankIndex);
                if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index)
                {
                    ::new (blankEntry) Entry(*naturalEntry);
                    naturalEntry->Value = key;
                    naturalEntry->NextInChain = blankIndex;
                }
                else
                {
                    SPInt collidedIndex = (SPInt)naturalEntry->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        Entry* e = &E(collidedIndex);
                        if (e->NextInChain == index)
                        {
                            ::new (blankEntry) Entry(*naturalEntry);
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

        void setRawCapacity(void* pheapAddr, UPInt newSize);

    public:
        TableType* pTable;
    };

    template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry>
    class Hash
    {
    public:
        typedef HashSetBase<HashNodeT, typename HashNodeT::NodeHashF, typename HashNodeT::NodeAltHashF, Allocator, Entry> Container;

        void SetCapacity(UPInt newSize) { mHash.SetCapacity(this, newSize); }
        void Add(const C& key, const U& value)
        {
            typename HashNodeT::NodeRef e(key, value);
            mHash.Add(this, e);
        }

        Container mHash;
    };

    template <class C, class U, int SID, class HashF = IdentityHash<C> >
    class HashIdentityLH : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode<C, U, HashF>, HashsetNodeEntry<HashNode<C, U, HashF>, typename HashNode<C, U, HashF>::NodeHashF> >
    {
    };

    namespace Render
    {
        class Font : public RefCountBase<Font, 75>
        {
        public:
            float Ascent;
            float Descent;
            float Leading;
            unsigned int Flags;
            short LowerCaseTop;
            short UpperCaseTop;
            void* hRef[2];
        };
    }

    namespace GFx
    {
        class Stream;
        class TextureGlyphData;
        class ShapeDataBase;

        template <class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase();
            void LogParse(const char* pfmt, ...) const;
        };

        class Stream : public LogBase<Stream>
        {
        public:
            int Tell() const { return int(FilePos - DataSize + Pos); }
            void Align() { UnusedBits = 0; }

            UByte ReadU8()
            {
                Align();
                EnsureBufferSize1();
                return pBuffer[Pos++];
            }

            UInt16 ReadU16()
            {
                Align();
                EnsureBufferSize(2);
                UInt16 val = UInt16(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
                Pos += 2;
                return val;
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

            bool EnsureBufferSize1()
            {
                if (int(DataSize - Pos) < 1)
                    return PopulateBuffer1();
                return true;
            }

        private:
            bool PopulateBuffer(int size);
            bool PopulateBuffer1();

        public:
            void* pLog;
            void* pParseControl;
            unsigned ParseFlags;
            void* pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            void* FileName[2];
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };

        class FontData : public Render::Font
        {
        public:
            enum
            {
                FF_WideCodes = 0x4000
            };

            struct AdvanceEntry;

            void ReadCodeTable(Stream* in);
            bool AreWideCodes() const { return (Flags & FF_WideCodes) != 0; }

            char* Name;
            Ptr<TextureGlyphData> pTGData;
            ArrayLH<Ptr<ShapeDataBase>, 261> Glyphs;
            HashIdentityLH<UInt16, UInt16, 261> CodeTable;
            ArrayLH<AdvanceEntry, 261> AdvanceTable;
            void* KerningPairs;
        };

        // src: PC_PDB_2019 0x14230eca0
        void FontData::ReadCodeTable(Stream* in)
        {
            in->LogParse(DAT_142ee9fb8, in->Tell());

            CodeTable.SetCapacity(Glyphs.GetSize());

            if (AreWideCodes())
            {
                for (UPInt i = 0, n = Glyphs.GetSize(); i < n; i++)
                    CodeTable.Add(in->ReadU16(), (UInt16)i);
            }
            else
            {
                for (UPInt i = 0, n = Glyphs.GetSize(); i < n; i++)
                    CodeTable.Add(in->ReadU8(), (UInt16)i);
            }
        }
    }
}
}   // namespace f4m_14230eca0

// @f4 0x14230ee10
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::ReadEdge   gfx_fontcompactor.h:194
namespace f4m_14230ee20 {
namespace Scaleform {
template <class T, int A, int B, int C> class ArrayPagedLH_POD {};
namespace GFx {
template <class ContainerType>
class PathDataDecoder {
public:
    unsigned ReadEdge(unsigned pos, int* data) const;
    const ContainerType* pData;
};
template <class ContainerType>
class GlyphPathIterator {
public:
    enum { Edge_HLine, Edge_VLine, Edge_Line, Edge_Quad };
    void ReadEdge(int* edge);
    PathDataDecoder<ContainerType> Decoder;   // 00
    unsigned NumPathsLeft;                    // 08 (set to Pos at the end of a shape)
    unsigned unk0c, unk10;
    int LastX;                                // 14
    int LastY;                                // 18
    unsigned unk1c;
    unsigned EdgeCount;                       // 20
    unsigned Pos;                             // 24
    bool HasMorePaths;                        // 28
};
}}

using namespace Scaleform;
using namespace Scaleform::GFx;
typedef ArrayPagedLH_POD<unsigned char, 12, 256, 261> GlyphContainer;

// src: PC_PDB_2019 0x14230ee20
template <>
void GlyphPathIterator<GlyphContainer>::ReadEdge(int* edge) {
    Pos += Decoder.ReadEdge(Pos, edge);
    switch (edge[0]) {
    case Edge_HLine:
        LastX += edge[1];
        edge[0] = Edge_Line;
        edge[1] = LastX;
        edge[2] = LastY;
        break;
    case Edge_VLine:
        LastY += edge[1];
        edge[0] = Edge_Line;
        edge[1] = LastX;
        edge[2] = LastY;
        break;
    case Edge_Line:
        LastX += edge[1];
        LastY += edge[2];
        edge[1] = LastX;
        edge[2] = LastY;
        break;
    case Edge_Quad:
        LastX += edge[1];
        LastY += edge[2];
        edge[1] = LastX;
        edge[2] = LastY;
        LastX += edge[3];
        LastY += edge[4];
        edge[3] = LastX;
        edge[4] = LastY;
        break;
    }
    if (EdgeCount)
        --EdgeCount;
    if (EdgeCount == 0 && HasMorePaths)
        NumPathsLeft = Pos;
}
}   // namespace f4m_14230ee20

// @f4 0x14230eed0
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::ReadEdge   gfx_fontcompactor.h:194
namespace f4m_14230eee0 {
// Vector-path outline iterator used by the compacted font reader: reads one
// edge of the current glyph outline and moves the pen.   // src: PDB 1.10.155

// Scaleform::GFx::PathDataDecoder<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >
//   // src: PDB 1.10.155
struct PathDataDecoder
{
    const void* pData;
};

// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >
//   // src: PDB 1.10.155
struct GlyphPathIterator
{
    PathDataDecoder Data;
    unsigned int Pos;
    __int16 XMin;
    __int16 YMin;
    __int16 XMax;
    __int16 YMax;
    int MoveX;
    int MoveY;
    unsigned int NumContours;
    unsigned int NumEdges;
    unsigned int EdgePos;
    bool JumpToPos;
};

// Scaleform::GFx::PathDataDecoder<...>::ReadEdge(unsigned int, int*)  // src: PDB 1.10.155
extern unsigned int GFx_PathDataDecoder_ReadEdge(PathDataDecoder* pdecoder, unsigned int pos, int* edge);

void GFx_GlyphPathIterator_ReadEdge(GlyphPathIterator* this_, int* edge)
{
    this_->EdgePos += GFx_PathDataDecoder_ReadEdge(&this_->Data, this_->EdgePos, edge);
    switch (*edge)
    {
    case 0:
        this_->MoveX += edge[1];
        *edge = 2;
        edge[1] = this_->MoveX;
        edge[2] = this_->MoveY;
        break;
    case 1:
        this_->MoveY += edge[1];
        *edge = 2;
        edge[1] = this_->MoveX;
        edge[2] = this_->MoveY;
        break;
    case 2:
        this_->MoveX += edge[1];
        this_->MoveY += edge[2];
        edge[1] = this_->MoveX;
        edge[2] = this_->MoveY;
        break;
    case 3:
        this_->MoveX += edge[1];
        this_->MoveY += edge[2];
        edge[1] = this_->MoveX;
        edge[2] = this_->MoveY;
        this_->MoveX += edge[3];
        this_->MoveY += edge[4];
        edge[3] = this_->MoveX;
        edge[4] = this_->MoveY;
        break;
    default:
        break;
    }
    if (this_->NumEdges)
        this_->NumEdges--;
    if (!this_->NumEdges && this_->JumpToPos)
        this_->Pos = this_->EdgePos;
}
}   // namespace f4m_14230eee0

// @f4 0x14230fc10
// Scaleform::GFx::FontData::ReadFontInfo   gfx_fontresource.cpp:586
namespace f4m_14230fc20 {
// src: PC_PDB_2019 0x14230fc20 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, enum values, helpers)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (member, GetHeap)
    class StringDH
    {
    public:
        MemoryHeap* GetHeap() const { return pHeap; }

        uint8_t unknown000[0x8];
        MemoryHeap* pHeap;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, FontFlags, flag helpers)
        class Font
        {
        public:
            enum FontFlags
            {
                FF_Italic = 1,
                FF_Bold = 2,
                FF_CodePage_Mask = 0x300,
                FF_CodePage_Unicode = 0,
                FF_CodePage_Ansi = 0x100,
                FF_CodePage_ShiftJis = 0x200,
                FF_WideCodes = 0x4000
            };

            virtual ~Font();

            bool IsItalic() const { return (Flags & FF_Italic) != 0; }
            bool IsBold() const { return (Flags & FF_Bold) != 0; }
            FontFlags GetCodePage() const { return FontFlags(Flags & FF_CodePage_Mask); }

            void SetItalic(bool italic)
            {
                if (italic)
                {
                    Flags |= FF_Italic;
                }
                else
                {
                    Flags &= ~FF_Italic;
                }
            }

            void SetBold(bool bold)
            {
                if (bold)
                {
                    Flags |= FF_Bold;
                }
                else
                {
                    Flags &= ~FF_Bold;
                }
            }

            void SetCodePage(FontFlags codePage)
            {
                Flags = (Flags & ~FF_CodePage_Mask) | (codePage & FF_CodePage_Mask);
            }

            void SetWideCodes(bool wide)
            {
                if (wide)
                {
                    Flags |= FF_WideCodes;
                }
                else
                {
                    Flags &= ~FF_WideCodes;
                }
            }

            uint8_t unknown008[0x14];
            unsigned int Flags;
            uint8_t unknown020[0x18];
        };
    }

    namespace GFx
    {
        class Stream;

        // src: PDB 1.10.155 (enum values)
        enum TagType
        {
            Tag_DefineFontInfo = 13,
            Tag_DefineFontInfo2 = 0x3e
        };

        template <class T> class LogBase;

        // src: PDB 1.10.155 (slot 0, LogParse)
        template <>
        class LogBase<Stream>
        {
        public:
            virtual ~LogBase();

            void LogParse(const char* format, ...) const;
        };

        // src: PDB 1.10.155 (base, members, readers)
        class Stream : public LogBase<Stream>
        {
        public:
            void Align() { UnusedBits = 0; }

            bool EnsureBufferSize1()
            {
                Align();
                if (int(DataSize) - int(Pos) < 1)
                {
                    return PopulateBuffer1();
                }
                return true;
            }

            unsigned char ReadU8()
            {
                EnsureBufferSize1();
                return pBuffer[Pos++];
            }

            char* ReadStringWithLength(MemoryHeap* heap);
            bool IsVerboseParse() const;
            MemoryHeap* GetHeap() const { return FileName.GetHeap(); }

            uint8_t unknown008[0x21];
            unsigned char UnusedBits;
            uint8_t unknown02a[0x6];
            StringDH FileName;
            uint8_t unknown040[0xc];
            unsigned int Pos;
            unsigned int DataSize;
            uint8_t unknown054[0xc];
            unsigned char* pBuffer;

        private:
            bool PopulateBuffer1();
        };

        // src: PDB 1.10.155 (base, member)
        class FontData : public Render::Font
        {
        public:
            void ReadFontInfo(Stream* in, TagType tagType);

        private:
            void ReadCodeTable(Stream* in);

        public:
            char* Name;
        };

        void FontData::ReadFontInfo(Stream* in, TagType tagType)
        {
            if (Name)
            {
                Scaleform_Memory_pGlobalHeap->Free(Name);
                Name = 0;
            }
            Name = in->ReadStringWithLength(in->GetHeap());

            unsigned char fontFlags = in->ReadU8();
            unsigned char language = 0;
            if (tagType == Tag_DefineFontInfo2)
            {
                language = in->ReadU8();
            }

            if (fontFlags & 0x10)
            {
                SetCodePage(FF_CodePage_ShiftJis);
            }
            else if (fontFlags & 0x08)
            {
                SetCodePage(FF_CodePage_Ansi);
            }
            else
            {
                SetCodePage(FF_CodePage_Unicode);
            }
            SetItalic((fontFlags & 0x04) != 0);
            SetBold((fontFlags & 0x02) != 0);
            SetWideCodes((fontFlags & 0x01) != 0);

            if (in->IsVerboseParse())
            {
                if (tagType == Tag_DefineFontInfo)
                {
                    in->LogParse("reading DefineFontInfo\n");
                }
                else
                {
                    in->LogParse("reading DefineFontInfo2\n");
                }
                in->LogParse("  Name = %s\n", Name ? Name : "(none)");

                const char* codePageName = "Unicode";
                if (GetCodePage() == FF_CodePage_ShiftJis)
                {
                    codePageName = "ShiftJIS";
                }
                else if (GetCodePage() == FF_CodePage_Ansi)
                {
                    codePageName = "ANSI";
                }
                in->LogParse("  CodePage = %s, Italic = %d, Bold = %d\n", codePageName, IsItalic(), IsBold());
                if (tagType == Tag_DefineFontInfo2)
                {
                    in->LogParse("  LangCode = %d\n", language);
                }
            }

            ReadCodeTable(in);
        }
    }
}
}   // namespace f4m_14230fc20

// @f4 0x14230fe00
// Scaleform::GFx::PathDataDecoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::ReadRawEdge   gfx_pathdatastorage.h:683
namespace f4m_14230fe10 {
extern const uint8_t GFx_PathDataDecoder_Sizes[];   // extra byte count by low nibble of the first byte

struct PageTable_14230fe10
{
    char pad00[0x20];
    uint8_t** pages;        // 0x20
};

struct Reader_14230fe10
{
    PageTable_14230fe10* table;

    uint8_t ReadByte(uint32_t position)
    {
        return table->pages[position >> 12][position & 0xfff];
    }
};

// Copies one variable-length record starting at position into out; returns its length.
uint32_t GFx_PathDataDecoder_ReadRawEdge(Reader_14230fe10* reader, uint32_t position, uint8_t* out)
{
    uint8_t first = reader->ReadByte(position++);
    *out++ = first;
    uint32_t extra = GFx_PathDataDecoder_Sizes[first & 0xf];
    for (uint32_t i = 0; i < extra; ++i)
        *out++ = reader->ReadByte(position++);
    return extra + 1;
}
}   // namespace f4m_14230fe10

// @f4 0x14230fe90
// Scaleform::GFx::PathDataDecoder<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::ReadRawEdge   gfx_pathdatastorage.h:683
namespace f4m_14230fea0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" const unsigned char GFx_PathDataDecoder_Sizes_2[16];

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    const T& operator[](size_t index) const { return Data[index]; }
    T* Data;
    size_t Size;
};

namespace Render {
class PathDataPackerTypes {};

template <class ContainerType>
class PathDataDecoder : public PathDataPackerTypes {
public:
    unsigned ReadRawEdge_14230fea0(unsigned pos, unsigned char* data) const;
    const ContainerType* Data;
};

// src: PC_PDB_2019 0x14230fea0
template <>
unsigned PathDataDecoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::ReadRawEdge_14230fea0(unsigned pos, unsigned char* data) const
{
    unsigned i;
    data[0] = (*Data)[pos++];
    unsigned nb = GFx_PathDataDecoder_Sizes_2[data[0] & 0xF];
    ++data;
    for (i = 0; i < nb; ++i) {
        *data++ = (*Data)[pos++];
    }
    return nb + 1;
}
}
}
}   // namespace f4m_14230fea0

// @f4 0x142310100
// Scaleform::GFx::PathDataDecoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::ReadUInt30   gfx_pathdatastorage.h:698
namespace f4m_142310110 {
// src: PC_PDB_2019 0x142310110 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    template <int Id>
    class AllocatorBaseLH
    {
    };

    template <class T>
    class ConstructorPOD
    {
    };

    template <class T>
    class ConstructorPagedPOD : public ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorPagedLH_POD : AllocatorBaseLH<Id>, ConstructorPagedPOD<T>
    {
    };

    // src: PDB 1.10.155 (base, members, ValueAt)
    template <class T, int Shift, int PoolGrowth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        // the element's page is the index's high bits, its slot the low bits
        T ValueAt(unsigned __int64 index) const { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

    private:
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Shift, int PoolGrowth, int Id>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, Shift, PoolGrowth, AllocatorPagedLH_POD<T, Id> >
    {
    };

    namespace GFx
    {
        struct PathDataTypes
        {
        };

        template <class Container> class PathDataDecoder;

        // src: PDB 1.10.155 (base, member, ReadUInt30)
        template <>
        class PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > : public PathDataTypes
        {
        public:
            unsigned int ReadUInt30(unsigned int pos, unsigned int* v) const;

            const ArrayPagedLH_POD<unsigned char, 12, 256, 261>* Data;
        };

        // the first byte's low two bits give the count of extra bytes (0-3); its upper six bits are the value's
        // low bits and each extra byte adds eight more above them. Returns the bytes read.
        unsigned int PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::ReadUInt30(unsigned int pos,
                                                                                               unsigned int* v) const
        {
            unsigned int first = (unsigned char)Data->ValueAt(pos);
            switch (first & 3)
            {
            case 0:
                *v = first >> 2;
                return 1;

            case 1:
                first = first >> 2;
                *v = first | (Data->ValueAt(pos + 1) << 6);
                return 2;

            case 2:
                first = first >> 2;
                first = first | (Data->ValueAt(pos + 1) << 6);
                *v = first | (Data->ValueAt(pos + 2) << 14);
                return 3;
            }
            first = first >> 2;
            first = first | (Data->ValueAt(pos + 1) << 6);
            first = first | (Data->ValueAt(pos + 2) << 14);
            *v = first | (Data->ValueAt(pos + 3) << 22);
            return 4;
        }
    }
}
}   // namespace f4m_142310110

// @f4 0x142310260
// Scaleform::GFx::PathDataDecoder<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::ReadUInt30   gfx_pathdatastorage.h:698
namespace f4m_142310270 {
struct ByteBuffer
{
    const uint8_t* data;
};

// Reads a value packed in 1-4 bytes: the low two bits of the first byte give the extra byte count, the remaining
// bits form the low six bits of the value. Returns the number of bytes read.
struct PackedReader
{
    ByteBuffer* buffer;

    uint32_t GFx_PathDataDecoder_ReadUInt30(uint32_t position, uint32_t* value) const;
};

uint32_t PackedReader::GFx_PathDataDecoder_ReadUInt30(uint32_t position, uint32_t* value) const
{
    const uint8_t* data = buffer->data;
    uint32_t low = data[position];
    uint32_t extra = low & 3;
    low >>= 2;
    switch (extra)
    {
    case 0:
        *value = low;
        return 1;
    case 1:
        *value = (data[position + 1] << 6) | low;
        return 2;
    case 2:
        *value = (((data[position + 2] << 8) | data[position + 1]) << 6) | low;
        return 3;
    default:
        *value = (((((data[position + 3] << 8) | data[position + 2]) << 8) | data[position + 1]) << 6) | low;
        return 4;
    }
}
}   // namespace f4m_142310270

// @f4 0x142310300
// Scaleform::GFx::PathDataDecoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::ReadUInt32fixlen   gfx_pathdatastorage.h:629
namespace f4m_142310310 {
namespace Scaleform {

typedef size_t UPInt;

template <class T, int PageSh, int PtrPoolInc, int StatId>
class ArrayPagedLH_POD
{
public:
    enum
    {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    uint64_t HeapAndPad[4];
    T** Pages;

    const T& operator[](UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
};

namespace GFx {

template <class ContainerType>
class PathDataDecoder
{
public:
    const ContainerType* pData;

    unsigned int ReadUInt32fixlen(unsigned pos) const;
};

// src: PC_PDB_2019 0x142310310
template <>
unsigned int PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::ReadUInt32fixlen(unsigned pos) const
{
    return  (unsigned int)((*pData)[pos]) |
           ((unsigned int)((*pData)[pos + 1]) << 8) |
           ((unsigned int)((*pData)[pos + 2]) << 16) |
           ((unsigned int)((*pData)[pos + 3]) << 24);
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142310310

// @f4 0x1423103d0
// Scaleform::GFx::GFxSystemFontResourceKeyInterface::Release   gfx_fontresource.cpp:1757
namespace f4m_1423103e0 {
extern void Scaleform_RefCountImpl_Release(void* value);

void GFx_GFxSystemFontResourceKeyInterface_Release(void*, void* value)
{
    Scaleform_RefCountImpl_Release(value);
}
}   // namespace f4m_1423103e0

// @f4 0x1423103e0
// Scaleform::ArrayDataBase<int,Scaleform::AllocatorGH<int,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1423103f0 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1423103f0
	template <>
	void ArrayDataBase<int, AllocatorGH<int, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<int, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (int*)AllocatorGH<int, 2>::Realloc(Data, sizeof(int) * newCapacity);
			else
				Data = (int*)AllocatorGH<int, 2>::Alloc(pheapAddr, sizeof(int) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_1423103f0

// @f4 0x142310480
// Scaleform::ArrayDataBase<Scaleform::GFx::FontData::AdvanceEntry,Scaleform::AllocatorLH<Scaleform::GFx::FontData::AdvanceEntry,261>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_142310490 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace GFx { namespace FontData { struct AdvanceEntry { char data[12]; }; } }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return false; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x142310490
	template <>
	void ArrayDataBase<GFx::FontData::AdvanceEntry, AllocatorLH<GFx::FontData::AdvanceEntry, 261>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<GFx::FontData::AdvanceEntry, 261> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (GFx::FontData::AdvanceEntry*)Alloc::Realloc(Data, sizeof(GFx::FontData::AdvanceEntry) * capacity);
			else
				Data = (GFx::FontData::AdvanceEntry*)Alloc::Alloc(pheapAddr, sizeof(GFx::FontData::AdvanceEntry) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_142310490

// @f4 0x142310520
// Scaleform::ArrayDataBase<Scaleform::GFx::`anonymous namespace'::Range,Scaleform::AllocatorGH<Scaleform::GFx::`anonymous namespace'::Range,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_142310530 {
extern "C" { extern void* const Scaleform_Memory_pGlobalHeap; }

namespace Scaleform {
namespace GFx {
namespace { struct Range { unsigned int value; }; }
}}

typedef unsigned __int64 UPInt;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt c) { Capacity = c; }
};

class Heap {
public:
    virtual void v00()=0; virtual void v01()=0; virtual void v02()=0;
    virtual void v03()=0; virtual void v04()=0; virtual void v05()=0;
    virtual void v06()=0; virtual void v07()=0; virtual void v08()=0;
    virtual void v09()=0;
    virtual void* Alloc(UPInt, unsigned*)=0;
    virtual void* Realloc(void*, UPInt)=0;
    virtual void Free(void*)=0;
};

template<class T, int SID> struct AllocatorGH
{
    static void* Alloc(void const*, UPInt size)
    {
        unsigned flags = 2;
        return ((Heap*)Scaleform_Memory_pGlobalHeap)->Alloc(size, &flags);
    }
    static void* Realloc(void const*, void* p, UPInt size)
    {
        return ((Heap*)Scaleform_Memory_pGlobalHeap)->Realloc(p, size);
    }
    static void Free(void* p) { if (p) ((Heap*)Scaleform_Memory_pGlobalHeap)->Free(p); }
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    // src: PC_PDB_2019 0x142310530
    void Reserve(void const* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity()) return;
        if (newCapacity < Policy.GetMinCapacity()) newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0) {
            if (Data) { Allocator::Free(Data); Data = 0; }
            Policy.SetCapacity(0);
        } else {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data) {
                Data = (T*)Allocator::Realloc(pheapAddr, Data, sizeof(T) * newCapacity);
            } else {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    UPInt GetCapacity() const { return Policy.GetCapacity(); }
};

} // namespace Scaleform

// src: PC_PDB_2019 0x142310530
template void Scaleform::ArrayDataBase<Scaleform::GFx::Range, Scaleform::AllocatorGH<Scaleform::GFx::Range,2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const*, UPInt);
}   // namespace f4m_142310530

// @f4 0x1423105c0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,261>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1423105d0 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace GFx { class ShapeDataBase; }
	template <class T> class Ptr { T* pObject; };

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return false; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	typedef Ptr<GFx::ShapeDataBase> E;
	// src: PC_PDB_2019 0x1423105d0
	template <>
	void ArrayDataBase<E, AllocatorLH<E, 261>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<E, 261> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (E*)Alloc::Realloc(Data, sizeof(E) * capacity);
			else
				Data = (E*)Alloc::Alloc(pheapAddr, sizeof(E) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_1423105d0

// @f4 0x142310660
// Scaleform::ArrayUnsafeBase<char,Scaleform::AllocatorGH_POD<char,2> >::Reserve   sf_arrayunsafe.h:98
namespace f4m_142310670 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void* Allocate(unsigned long long size, const unsigned int& alignment);
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct Buffer_142310670
{
    void* data;
    unsigned long long used;
    unsigned long long capacity;
};

void Scaleform_ArrayUnsafeBase_Reserve(Buffer_142310670* buffer, unsigned long long size, unsigned long long extra)
{
    if (size > buffer->capacity)
    {
        if (buffer->data)
            Scaleform_Memory_pGlobalHeap->Deallocate(buffer->data);
        buffer->capacity = size + extra;
        buffer->data = buffer->capacity ? Scaleform_Memory_pGlobalHeap->Allocate(buffer->capacity, 2) : 0;
    }
    buffer->used = 0;
}
}   // namespace f4m_142310670

// @f4 0x142310710
// Scaleform::ArrayUnsafeBase<unsigned char,Scaleform::AllocatorGH_POD<unsigned char,2> >::Reserve   sf_arrayunsafe.h:98
namespace f4m_142310720 {
// The allocator singleton: a virtual interface whose Allocate and Free slots the buffer uses.  src: reasoned name
class HeapManager {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual void* Allocate(uint64_t size, int32_t* type);  // 0x50
    virtual void unknown58();
    virtual void Free(void* object);  // 0x60
};

extern "C" HeapManager* Scaleform_Memory_pGlobalHeap;

// The block and the write position inside it.  src: reasoned name
struct BufferHead {
    void* data;         // 0x00
    uint64_t length;    // 0x08
};

// A growable byte buffer: the stored block with its write position, and the bytes it can hold.  src: reasoned name
struct ByteBuffer {
    BufferHead head;    // 0x00
    uint64_t capacity;  // 0x10
};

// Empties the buffer and makes sure it can hold the requested number of bytes plus the spare room,
// releasing the old block and allocating a larger one only when the capacity falls short.
// src: reasoned name
void ByteBuffer_Reset(ByteBuffer* self, uint64_t minimum, uint64_t spare)
{
    if (minimum > self->capacity) {
        if (self->head.data)
            Scaleform_Memory_pGlobalHeap->Free(self->head.data);

        uint64_t capacity = minimum + spare;
        self->capacity = capacity;

        if (capacity != 0) {
            int32_t type = 2;
            self->head.data = Scaleform_Memory_pGlobalHeap->Allocate(capacity, &type);
            self->head.length = 0;
            return;
        }

        memset(&self->head, 0, sizeof(self->head));
        return;
    }

    self->head.length = 0;
}
}   // namespace f4m_142310720

// @f4 0x1423107c0
// Scaleform::ArrayUnsafeBase<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,261> >::Reserve   sf_arrayunsafe.h:98
namespace f4m_1423107d0 {
namespace Scaleform {

struct AllocInfo_1423107d0
{
    uint32_t heapId;
};

class MemoryHeap_1423107d0
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void Free(void* data);
    virtual void vf13();
    virtual void* Alloc(void* owner, uint64_t size, AllocInfo_1423107d0* info);
};

extern MemoryHeap_1423107d0* Scaleform_Memory_pGlobalHeap;

template <class T, unsigned N>
struct AllocatorLH_POD
{
};

template <class T, class A>
class ArrayUnsafeBase;

template <>
class ArrayUnsafeBase<unsigned char, AllocatorLH_POD<unsigned char, 261> >
{
public:
    unsigned char* Data;
    uint64_t Size;
    uint64_t Capacity;

    void Reserve(uint64_t cap, uint64_t extraTail);
};

// src: PC_PDB_2019 0x1423107d0
void ArrayUnsafeBase<unsigned char, AllocatorLH_POD<unsigned char, 261> >::Reserve(uint64_t cap, uint64_t extraTail)
{
    if (cap > Capacity)
    {
        Scaleform_Memory_pGlobalHeap->Free(Data);
        Capacity = cap + extraTail;
        if (cap + extraTail != 0)
        {
            AllocInfo_1423107d0 info;
            info.heapId = 261;
            unsigned char* newData = (unsigned char*)Scaleform_Memory_pGlobalHeap->Alloc(this, cap + extraTail, &info);
            Data = (Size = 0, newData);
        }
        else
        {
            memset(this, 0, 16);
        }
    }
    else { Size = (0, 0); }
}

}
}   // namespace f4m_1423107d0

// @f4 0x142310880
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,261>,Scaleform::ArrayDefaultPolicy> >::Resi   sf_array.h:458
namespace f4m_142310890 {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayBase_Resize(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_142310890

// @f4 0x1423108e0
// Scaleform::ArrayData<Scaleform::GFx::FontData::AdvanceEntry,Scaleform::AllocatorLH<Scaleform::GFx::FontData::AdvanceEntry,261>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_1423108f0 {
struct UnkArray
{
    void* data;            // 00
    unsigned __int64 size;     // 08
    unsigned __int64 capacity; // 10
};

void Scaleform_ArrayDataBase_Reserve_4(UnkArray* a_this, UnkArray* a_array, unsigned __int64 a_capacity);

void Scaleform_ArrayData_Resize_2(UnkArray* a_this, unsigned __int64 a_size)
{
    if (a_size < a_this->size) {
        if (a_size < a_this->capacity / 2) {
            Scaleform_ArrayDataBase_Reserve_4(a_this, a_this, a_size);
        }
    } else if (a_size > a_this->capacity) {
        Scaleform_ArrayDataBase_Reserve_4(a_this, a_this, a_size + a_size / 4);
    }
    a_this->size = a_size;
}
}   // namespace f4m_1423108f0

// @f4 0x142310960
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,261>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_142310970 {
struct Array_142310970
{
    void Scaleform_ArrayDataBase_ResizeNoConstruct(Array_142310970* array, uint64_t size); // changes the storage and the size
    void Scaleform_ArrayData_Resize_3(uint64_t size);

    void**   data; // 0x00
    uint64_t size; // 0x08
};

// Resizes the array; new elements start out null.
void Array_142310970::Scaleform_ArrayData_Resize_3(uint64_t size)
{
    uint64_t oldSize = this->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct(this, size);
    if (size > oldSize)
    {
        void** element = data + oldSize;
        for (uint64_t remaining = size - oldSize; remaining != 0; --remaining, ++element)
        {
            new (element) void*(NULL);
        }
    }
}
}   // namespace f4m_142310970

// @f4 0x1423109c0
// Scaleform::ArrayUnsafeBase<char,Scaleform::AllocatorGH_POD<char,2> >::Resize   sf_arrayunsafe.h:122
namespace f4m_1423109d0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

void Scaleform_ArrayUnsafeBase_Reserve(Object* object, uint64_t value);

void Scaleform_ArrayUnsafeBase_Resize(Object* object, uint64_t value)
{
    Scaleform_ArrayUnsafeBase_Reserve(object, value);
    object->unknown008 = value;
}
}   // namespace f4m_1423109d0

// @f4 0x1423109f0
// Scaleform::ArrayUnsafeBase<unsigned char,Scaleform::AllocatorGH_POD<unsigned char,2> >::Resize   sf_arrayunsafe.h:122
namespace f4m_142310a00 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

void Scaleform_ArrayUnsafeBase_Reserve_2(Object* object, uint64_t value);

void Scaleform_ArrayUnsafeBase_Resize_2(Object* object, uint64_t value)
{
    Scaleform_ArrayUnsafeBase_Reserve_2(object, value);
    object->unknown008 = value;
}
}   // namespace f4m_142310a00

// @f4 0x142310a20
// Scaleform::ArrayDataBase<int,Scaleform::AllocatorGH<int,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_142310a30 {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer_142310a30
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void Scaleform_ArrayDataBase_Reserve_3(GrowBuffer_142310a30* buffer, void* context, unsigned long long newCapacity);

void Scaleform_ArrayDataBase_ResizeNoConstruct_2(GrowBuffer_142310a30* buffer, void* context, unsigned long long count)
{
    if (count < buffer->size) {
        if (count < (buffer->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_3(buffer, context, count);
        }
    } else if (count > buffer->capacity) {
        Scaleform_ArrayDataBase_Reserve_3(buffer, context, count + (count >> 2));
    }
    buffer->size = count;
}
}   // namespace f4m_142310a30

// @f4 0x142310a80
// Scaleform::ArrayDataBase<Scaleform::GFx::FontData::AdvanceEntry,Scaleform::AllocatorLH<Scaleform::GFx::FontData::AdvanceEntry,261>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_142310a90 {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer_142310a90
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void Scaleform_ArrayDataBase_Reserve_4(GrowBuffer_142310a90* buffer, void* context, unsigned long long newCapacity);

void Scaleform_ArrayDataBase_ResizeNoConstruct_3(GrowBuffer_142310a90* buffer, void* context, unsigned long long count)
{
    if (count < buffer->size) {
        if (count < (buffer->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_4(buffer, context, count);
        }
    } else if (count > buffer->capacity) {
        Scaleform_ArrayDataBase_Reserve_4(buffer, context, count + (count >> 2));
    }
    buffer->size = count;
}
}   // namespace f4m_142310a90

// @f4 0x142310ae0
// Scaleform::ArrayDataBase<Scaleform::GFx::`anonymous namespace'::Range,Scaleform::AllocatorGH<Scaleform::GFx::`anonymous namespace'::Range,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_142310af0 {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer_142310af0
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void Scaleform_ArrayDataBase_Reserve(GrowBuffer_142310af0* buffer, void* context, unsigned long long newCapacity);

void Scaleform_ArrayDataBase_ResizeNoConstruct_4(GrowBuffer_142310af0* buffer, void* context, unsigned long long count)
{
    if (count < buffer->size) {
        if (count < (buffer->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve(buffer, context, count);
        }
    } else if (count > buffer->capacity) {
        Scaleform_ArrayDataBase_Reserve(buffer, context, count + (count >> 2));
    }
    buffer->size = count;
}
}   // namespace f4m_142310af0

// @f4 0x142310b40
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,261>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_142310b50 {
struct Object_142310b50;

void Scaleform_RefCountImpl_Release(Object_142310b50* object); // releases a reference

struct Allocator_142310b50;

// Releases count entries, last to first.
inline void DestroyEntries_142310b50(Object_142310b50** first, uint64_t count)
{
    Object_142310b50** entry = first + count - 1;
    if (count)
    {
        do
        {
            if (*entry)
            {
                Scaleform_RefCountImpl_Release(*entry);
            }
            --entry;
        } while (--count);
    }
}

// An array of counted pointers.
struct Array_142310b50
{
    void Scaleform_ArrayDataBase_ResizeNoConstruct(Allocator_142310b50* allocator, uint64_t newSize);
    void Scaleform_ArrayDataBase_Reserve_5(Allocator_142310b50* allocator, uint64_t capacity); // reallocates the storage

    Object_142310b50** data;     // 0x00
    uint64_t           size;     // 0x08
    uint64_t           capacity; // 0x10
};

// Resizes the array, releasing removed entries and shrinking or growing the storage as needed.
void Array_142310b50::Scaleform_ArrayDataBase_ResizeNoConstruct(Allocator_142310b50* allocator, uint64_t newSize)
{
    if (newSize < size)
    {
        DestroyEntries_142310b50(data + newSize, size - newSize);
        if (newSize < capacity >> 1)
        {
            Scaleform_ArrayDataBase_Reserve_5(allocator, newSize);
        }
    }
    else if (newSize > capacity)
    {
        Scaleform_ArrayDataBase_Reserve_5(allocator, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_142310b50

// @f4 0x142310bf0
// Scaleform::GFx::FontResource::ResolveTextureGlyphs   gfx_fontresource.cpp:1838
namespace f4m_142310c00 {
struct Object;
class Type1_18;
struct Local8;
class Type_146577eb0;

struct Object
{
	char pad00[0x18];
	Type1_18* p18;
	unsigned __int64 u20;
};

class Type1_18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual unsigned __int64 V11();
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual unsigned __int64 V14(Object*, unsigned int, void*);
};

extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
unsigned __int64 GFx_FontDataBound_ctor(unsigned __int64, Type1_18*, unsigned __int64);
void Scaleform_RefCountImpl_Release(Type1_18*);

void GFx_FontResource_ResolveTextureGlyphs(Object* apThis)
{
	Local8 kLocal8;
	unsigned __int64 r0 = apThis->p18->V11();
	if (r0)
	{
	Type_146577eb0* v0 = Scaleform_Memory_pGlobalHeap;
	kLocal8.u0 = 0x4b;
	unsigned __int64 r1 = v0->V14(apThis, 0x48, &kLocal8);
	unsigned __int64 v1;
	if (r1)
	{
	unsigned __int64 r2 = GFx_FontDataBound_ctor(r1, apThis->p18, apThis->u20);
	v1 = r2;
	}
	else
	{
	v1 = 0;
	}
	Type1_18* v2 = apThis->p18;
	if (v2)
	{
	Scaleform_RefCountImpl_Release(v2);
	}
	apThis->p18 = (Type1_18*)v1;
	}
}
}   // namespace f4m_142310c00

// @f4 0x142310ca0
// Scaleform::Hash<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>,Scaleform::AllocatorLH<Scaleform::GFx::Resour   sf_hash.h:1295
namespace f4m_142310cb0 {
void Scaleform_HashSetBase_Set(uint64_t* object, uint64_t* other, uint64_t* values);

void Scaleform_Hash_Set(uint64_t* object, uint64_t first, uint64_t second)
{
    uint64_t values[2] = { first, second };
    Scaleform_HashSetBase_Set(object, object, values);
}
}   // namespace f4m_142310cb0

// @f4 0x142310db0
// Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>::SetFromHandle   gfx_resourcehandle.h:177
namespace f4m_142310dc0 {
// Takes a reference on a shared payload.
// src: shared symbol map
extern "C" void GFx_Resource_AddRef(void* payload);

// Releases a reference and destroys the payload when the last one goes away.
// src: shared symbol map
extern "C" void GFx_Resource_Release(void* payload);

// A handle: an ownership state word and the payload pointer.
// src: reasoned name
struct Handle {
    int32_t state;  // 0x00
    int32_t pad04;  // 0x04
    void* payload;  // 0x08
};

// Copies a handle, keeping the payload alive across the assignment.
// src: reasoned name
void Handle_Assign(Handle* destination, Handle* source)
{
    if (source->state == 0 && source->payload != NULL)
        GFx_Resource_AddRef(source->payload);

    if (destination->state == 0 && destination->payload != NULL)
        GFx_Resource_Release(destination->payload);

    destination->state = source->state;
    destination->payload = source->payload;
}
}   // namespace f4m_142310dc0

// @f4 0x142310e80
// Scaleform::Render::Font::SetTextureGlyphData   render_font.h:243
namespace f4m_142310e90 {
// Does nothing (an empty override or callback).
void Render_Font_SetTextureGlyphData()
{
}
}   // namespace f4m_142310e90

// @f4 0x142310e90
// Scaleform::GFx::FontData::SetTextureGlyphData   gfx_fontresource.h:280
namespace f4m_142310ea0 {
class RefCountImpl;
void Scaleform_RefCountNTSImpl_Release(RefCountImpl* object);

class RefCountImpl {
public:
    void AddRef() { ++refCount; }
    void Release() { Scaleform_RefCountNTSImpl_Release(this); }

    uint64_t vtable;
    int32_t refCount;
};

// A counted pointer.  src: modding community (Scaleform Ptr)
template <class T>
class Ptr {
public:
    Ptr& operator=(T* incoming) {
        if (incoming) {
            incoming->AddRef();
        }
        if (object) {
            object->Release();
        }
        object = incoming;
        return *this;
    }

    T* object;
};

struct ResourceOwner {
    uint8_t unk00[0x40];
    Ptr<RefCountImpl> resource;
};

// Replaces the owner's resource.
void GFx_FontData_SetTextureGlyphData(ResourceOwner* owner, RefCountImpl* resource) {
    owner->resource = resource;
}
}   // namespace f4m_142310ea0

// @f4 0x142310f00
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::StartGlyph   gfx_fontcompactor.h:136
namespace f4m_142310f10 {
namespace Scaleform {

template <class T, int PageShift = 12, int PageSize = 256, int Stat = 261>
class ArrayPagedLH_POD {
public:
    void* pad[4];
    T* const* Pages;
};

namespace GFx {

template <class Container>
class PathDataDecoder {
public:
    const Container* pData;

    struct EdgeReader {
        const Container* pData;
        const unsigned char* const* pages;
        EdgeReader(const Container* d) : pData(d), pages(d->Pages) {}

        unsigned char getByte(unsigned int p) const { return pages[p >> 12][p & 0xFFF]; }

        unsigned int ReadUInt15(unsigned int pos, unsigned int* pval) const {
            unsigned int t = (unsigned int)getByte(pos);
            if ((t & 1) == 0) { *pval = t >> 1; return 1; }
            t = (t >> 1);
            *pval = (unsigned int)(t | (unsigned int)((unsigned int)getByte(pos + 1) << 7));
            return 2;
        }
    };
};

template<class Array>
class GlyphPathIterator {
    PathDataDecoder<Array> Data;   // 0x00
    unsigned int Pos;              // 0x08
    short XMin;                    // 0x0c
    short YMin;                    // 0x0e
    short XMax;                    // 0x10
    short YMax;                    // 0x12
    int MoveX;                     // 0x14
    int MoveY;                     // 0x18
    unsigned int NumContours;      // 0x1c
    unsigned int NumEdges;         // 0x20
    unsigned int EdgePos;          // 0x24
    bool JumpToPos;                // 0x28
public:
    void ReadBounds(unsigned int pos);
    void StartGlyph(unsigned int pos);
private:
    void readPathHeader();
};

} }

typedef Scaleform::GFx::PathDataDecoder<Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> > DecoderType;

// src: PC_PDB_2019 0x142310f10
void Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::StartGlyph(unsigned int pos)
{
    ReadBounds(pos);
    DecoderType::EdgeReader reader(Data.pData);
    Pos += reader.ReadUInt15(Pos, &NumContours);
    readPathHeader();
}
}   // namespace f4m_142310f10

// @f4 0x142310f90
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::StartGlyph   gfx_fontcompactor.h:136
namespace f4m_142310fa0 {
namespace Scaleform {

template<class T, int SID>
class ArrayUnsafeLH_POD
{
public:
    T*       Data;
    unsigned Size;
    unsigned Capacity;

    const T& operator[](unsigned index) const { return Data[index]; }
};

namespace GFx {

template<class ContainerType>
class PathDataDecoder
{
public:
    // Reads a 15-bit value stored in one or two bytes; returns the bytes used.
    unsigned ReadUInt15(unsigned pos, unsigned* value) const
    {
        unsigned first = (*Data)[pos];
        if ((first & 1) == 0)
        {
            *value = first >> 1;
            return 1;
        }
        *value = (first >> 1) | ((*Data)[pos + 1] << 7);
        return 2;
    }

    const ContainerType* Data;
};

template<class ContainerType>
class GlyphPathIterator
{
public:
    void StartGlyph(unsigned int pos);
    void ReadBounds(unsigned int pos);

private:
    void readPathHeader();

    PathDataDecoder<ContainerType> Data;
    unsigned Pos;
    short    XMin;
    short    YMin;
    short    XMax;
    short    YMax;
    int      MoveX;
    int      MoveY;
    unsigned NumContours;
    unsigned NumEdges;
    unsigned EdgePos;
    bool     JumpToPos;
};

// src: PC_PDB_2019 0x142310fa0
template<class ContainerType>
void GlyphPathIterator<ContainerType>::StartGlyph(unsigned int pos)
{
    ReadBounds(pos);
    Pos += Data.ReadUInt15(Pos, &NumContours);
    readPathHeader();
}

template void GlyphPathIterator<ArrayUnsafeLH_POD<unsigned char, 261> >::StartGlyph(unsigned int);

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142310fa0

// @f4 0x142311000
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::StartPath   render_shapedatapacked.h:392
namespace f4m_142311010 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x14];
    float m2c; // +0x2c
};

struct Object2
{
    uint8_t pad0[0x4];
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    float m8; // +0x8
};

void Render_PathDataEncoder_WriteUInt30(void*, int);
void Render_PathDataEncoder_WriteSInt30(void*, int);
void Render_PathDataEncoder_WriteUInt15(void*, int, int, int);

void Render_ShapeDataPacked_StartPath(Object* apArg1, Object2* apArg2, int apArg3, int apArg4, int apArg5, int apArg6, float apArg7, float apArg8)
{
    StackObj20 tmp;
    void* value = apArg1->m10;
    tmp.m8 = apArg1->m2c;
    float value2 = apArg1->m2c;
    tmp.m0 = value;
    Render_PathDataEncoder_WriteUInt15(&tmp, apArg3, apArg3, apArg4);
    Render_PathDataEncoder_WriteUInt30(&tmp, apArg4);
    Render_PathDataEncoder_WriteUInt30(&tmp, apArg5);
    Render_PathDataEncoder_WriteUInt30(&tmp, apArg6);
    apArg2->mc = (int)(value2 * apArg7);
    apArg2->m4 = (int)(value2 * apArg7);
    Render_PathDataEncoder_WriteSInt30(&tmp, (int)(value2 * apArg7));
    apArg2->m10 = (int)(value2 * apArg8);
    apArg2->m8 = (int)(value2 * apArg8);
    Render_PathDataEncoder_WriteSInt30(&tmp, (int)(value2 * apArg8));
}
}   // namespace f4m_142311010

// @f4 0x1423110b0
// Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::StartPath   render_shapedatapacked.h:199
namespace f4m_1423110c0 {
struct ViewportRect {
    uint32_t unk00;
    int32_t width;
    int32_t height;
    int32_t scaledWidth;
    int32_t scaledHeight;
};

struct Renderer {
    void Render_ShapeDataPackedEncoder_StartPath(ViewportRect* rect, uint32_t mode, uint32_t a, uint32_t b, uint32_t c, float width, float height);
    void Render_PathDataEncoder_WriteUInt15(uint32_t mode);
    void Render_PathDataEncoder_WriteUInt30(uint32_t value);
    void Render_PathDataEncoder_WriteSInt30(int32_t value);

    uint64_t unk00;
    float scale;
};

// Applies the settings and the scaled size.
void Renderer::Render_ShapeDataPackedEncoder_StartPath(ViewportRect* rect, uint32_t mode, uint32_t a, uint32_t b, uint32_t c, float width, float height) {
    Render_PathDataEncoder_WriteUInt15(mode);
    Render_PathDataEncoder_WriteUInt30(a);
    Render_PathDataEncoder_WriteUInt30(b);
    Render_PathDataEncoder_WriteUInt30(c);
    int32_t scaledWidth = static_cast<int32_t>(width * scale);
    rect->scaledWidth = scaledWidth;
    rect->width = scaledWidth;
    Render_PathDataEncoder_WriteSInt30(scaledWidth);
    int32_t scaledHeight = static_cast<int32_t>(height * scale);
    rect->scaledHeight = scaledHeight;
    rect->height = scaledHeight;
    Render_PathDataEncoder_WriteSInt30(scaledHeight);
}
}   // namespace f4m_1423110c0

// @f4 0x1423112b0
// Scaleform::GFx::TextureGlyphData::VisitTextureGlyphs   gfx_fontresource.cpp:95
namespace f4m_1423112c0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void GFx_TextureGlyphData_VisitTextureGlyphs(int64_t argument1,int64_t *argument2)
{
  uint64_t value1;
  uint64_t value2;
  int64_t value3;

  value1 = *(uint64_t *)(argument1 + 0x28);
  value2 = 0;
  if (value1 != 0) {
    value3 = 0;
    do {
      ((Callback3V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2), (uint64_t)(value2 & 0xffffffff), (uint64_t)(*(int64_t *)(argument1 + 0x20) + value3));
      value2 = value2 + 1;
      value3 = value3 + 0x40;
    } while (value2 < value1);
  }
  return;
}
}   // namespace f4m_1423112c0

// @f4 0x142311320
// Scaleform::GFx::TextureGlyphData::VisitTextures   gfx_fontresource.cpp:121
namespace f4m_142311330 {
struct Resource;
struct ResourceBinding;
struct TexturesVisitor {
    virtual ~TexturesVisitor() {}
    virtual void Visit(const uint32_t* id, Resource* resource) = 0;
};

struct ResourceHandle {
    uint64_t typeAndPtr;
    uint64_t data;
};

struct ResourceId {
    uint32_t id;
    uint32_t pad;
};

struct HashEntry {
    int64_t         NextInChain;    // +0, -2 marks an empty slot
    uint64_t        HashValue;      // +8
    ResourceId      First;          // +0x10
    ResourceHandle  Second;         // +0x18
};

struct Table {
    uint64_t    EntryCount;
    uint64_t    SizeMask;
    HashEntry   entries[1];         // +0x10, stride 0x28
};

struct Hash;
struct Iterator {
    const Hash* pHash;
    int64_t     Index;
    Iterator() : pHash(0), Index(0) {}
    Iterator(const Hash* h, int64_t i) : pHash(h), Index(i) {}
    bool IsEnd() const;
    bool operator != (const Iterator& it) const { return !(*this == it); }
    bool operator == (const Iterator& it) const;
    void operator ++ ();
};

struct Hash {
    Table* pTable;
    Iterator Begin() const;
    Iterator End() const;
};

inline Iterator Hash::Begin() const
{
    if (pTable == 0)
        return Iterator();
    uint64_t i0 = 0;
    while (i0 <= pTable->SizeMask && pTable->entries[i0].NextInChain == -2)
        ++i0;
    return Iterator(this, (int64_t)i0);
}

inline Iterator Hash::End() const { return Iterator(); }

inline bool Iterator::IsEnd() const
{
    return pHash == 0 || pHash->pTable == 0 || Index > (int64_t)pHash->pTable->SizeMask;
}

inline bool Iterator::operator == (const Iterator& it) const
{
    if (IsEnd() && it.IsEnd()) return true;
    return pHash == it.pHash && Index == it.Index;
}

inline void Iterator::operator ++ ()
{
    if (Index <= (int64_t)pHash->pTable->SizeMask) {
        ++Index;
        while ((uint64_t)Index <= pHash->pTable->SizeMask &&
               pHash->pTable->entries[Index].NextInChain == -2)
            ++Index;
    }
}

struct TextureGlyphData {
    uint8_t reserved[0x38];
    Hash    glyphsTextures;
};

void* GFx_ResourceHandle_GetResource(const ResourceHandle* handle, const ResourceBinding* binding);

// src: the executable's symbol map names this TextureGlyphData::VisitTextures.
void GFx_TextureGlyphData_VisitTextures(TextureGlyphData* self, TexturesVisitor* pvisitor, ResourceBinding* pbinding)
{
    Iterator iter;
    iter = self->glyphsTextures.Begin();
    for (; !iter.IsEnd(); ++iter) {
        void* pres = GFx_ResourceHandle_GetResource(&iter.pHash->pTable->entries[iter.Index].Second, pbinding);
        uint32_t id = iter.pHash->pTable->entries[iter.Index].First.id;
        pvisitor->Visit(&id, static_cast<Resource*>(pres));
    }
}
}   // namespace f4m_142311330

// @f4 0x1423115c0
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteEndPath   render_pathdatapacker.h:642
namespace f4m_1423115d0 {
struct GrowBuffer_1423115d0
{
    uint8_t* data;                    
    uint64_t count;                   
    uint64_t capacity;                
};

struct BufferOwner_1423115d0
{
    GrowBuffer_1423115d0* buffer;     
};

void Scaleform_ArrayDataBase_Reserve_2(GrowBuffer_1423115d0* buffer, GrowBuffer_1423115d0* owner, uint64_t newCapacity);

int Render_PathDataEncoder_WriteEndPath(BufferOwner_1423115d0* owner)
{
    GrowBuffer_1423115d0* buffer = owner->buffer;
    uint64_t newCount = buffer->count;
    ++newCount;

    if (newCount < owner->buffer->count)
    {
        if (newCount < buffer->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_2(buffer, buffer, newCount);
    }
    else
    {
        if (newCount > buffer->capacity)
            Scaleform_ArrayDataBase_Reserve_2(buffer, buffer, newCount + newCount / 4);
    }

    buffer->count = newCount;
    buffer->data[newCount - 1] = 0xf;
    return 1;
}
}   // namespace f4m_1423115d0

// @f4 0x142311630
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteHLine   render_pathdatapacker.h:478
namespace f4m_142311640 {
struct ByteArray;
void Scaleform_ArrayDataBase_Reserve_2(ByteArray *array, const void *heapOwner, size_t capacity);

struct ByteArray {
  uint8_t *data;
  size_t size;
  size_t capacity;
  __forceinline uint8_t &AppendSlot() {
    const size_t newSize = size + 1;
    if (newSize < size) {
      if (newSize < (capacity >> 1))
        Reserve(newSize);
    } else if (newSize > capacity) {
      Reserve(newSize + (newSize >> 2));
    }

    size = newSize;
    return data[size - 1];
  }
  void Reserve(size_t requested) { Scaleform_ArrayDataBase_Reserve_2(this, this, requested); }
};

struct ShapeEncoder {
  ByteArray *bytes;
  unsigned WriteHorizontalEdge(int delta);
};
// src: tags zero and one select horizontal edges in the shape record decoder.
unsigned ShapeEncoder::WriteHorizontalEdge(int delta) {
  if (delta >= -2048 && delta <= 2047) {
    const uint8_t byte0 =
        static_cast<uint8_t>(static_cast<unsigned>(delta) << 4);
    bytes->AppendSlot() = byte0;
    const uint8_t byte1 = static_cast<uint8_t>(delta >> 4);
    bytes->AppendSlot() = byte1;
    return 2;
  }
  const uint8_t byte0 =
      static_cast<uint8_t>((static_cast<unsigned>(delta) << 4) | 1);
  bytes->AppendSlot() = byte0;
  const uint8_t byte1 = static_cast<uint8_t>(delta >> 4);
  bytes->AppendSlot() = byte1;
  const uint8_t byte2 = static_cast<uint8_t>(delta >> 12);
  bytes->AppendSlot() = byte2;
  const uint8_t byte3 = static_cast<uint8_t>(delta >> 20);
  bytes->AppendSlot() = byte3;
  // The long form appends four bytes and reports three.
  return 3;
}
}   // namespace f4m_142311640

// @f4 0x142311860
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteLine   render_pathdatapacker.h:512
namespace f4m_142311870 {
// src: PC_PDB_2019 0x142311870 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& source) { *static_cast<T*>(place) = source; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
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

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteLine)
        template <>
        class PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteLine(int x, int y);

            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        // Appends one straight edge: a 4-bit edge code, then the two coordinates as signed values of the smallest
        // width that holds both (6, 10, 14 or 30 bits each), packed from the low bits up. Returns the number of
        // bytes written.
        unsigned int PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::WriteLine(int x, int y)
        {
            // src: PDB 1.10.155 (enumerators): masks of 2 and 6 bits
            enum
            {
                m2 = 3,
                m6 = 0x3F
            };

            // 6 bits each: edge code 4, two bytes
            if (x >= -32 && x <= 31 && y >= -32 && y <= 31)
            {
                Data->PushBack((unsigned char)((x << 4) | 4));
                Data->PushBack((unsigned char)(((x >> 4) & m2) | (y << 2)));
                return 2;
            }
            // 10 bits each: edge code 5, three bytes
            if (x >= -512 && x <= 511 && y >= -512 && y <= 511)
            {
                Data->PushBack((unsigned char)((x << 4) | 5));
                Data->PushBack((unsigned char)(((x >> 4) & m6) | (y << 6)));
                Data->PushBack((unsigned char)(y >> 2));
                return 3;
            }
            // 14 bits each: edge code 6, four bytes
            if (x >= -8192 && x <= 8191 && y >= -8192 && y <= 8191)
            {
                Data->PushBack((unsigned char)((x << 4) | 6));
                Data->PushBack((unsigned char)(x >> 4));
                Data->PushBack((unsigned char)(((x >> 12) & m2) | (y << 2)));
                Data->PushBack((unsigned char)(y >> 6));
                return 4;
            }

            // 30 bits each: edge code 7, eight bytes
            Data->PushBack((unsigned char)((x << 4) | 7));
            Data->PushBack((unsigned char)(x >> 4));
            Data->PushBack((unsigned char)(x >> 12));
            Data->PushBack((unsigned char)(x >> 20));
            Data->PushBack((unsigned char)(((x >> 28) & m2) | (y << 2)));
            Data->PushBack((unsigned char)(y >> 6));
            Data->PushBack((unsigned char)(y >> 14));
            Data->PushBack((unsigned char)(y >> 22));
            return 8;
        }
    }
}
}   // namespace f4m_142311870

// @f4 0x142311e80
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteQuad   render_pathdatapacker.h:550
namespace f4m_142311e90 {
// src: PC_PDB_2019 0x142311e90 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& source) { *static_cast<T*>(place) = source; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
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

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteQuad)
        template <>
        class PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteQuad(int cx, int cy, int ax, int ay);

            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        // Appends one quadratic curve edge: a 4-bit edge code, then the control point and the anchor point as four
        // signed values of the smallest width that holds all of them (5, 7, 9, 11, 13, 15 or 31 bits each), packed
        // from the low bits up. Returns the number of bytes written.
        unsigned int PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::WriteQuad(int cx, int cy, int ax,
                                                                                               int ay)
        {
            int lowest = cx;
            int highest = cx;
            if (cy < lowest)
                lowest = cy;
            if (cy > highest)
                highest = cy;
            if (ax < lowest)
                lowest = ax;
            if (ax > highest)
                highest = ax;
            if (ay < lowest)
                lowest = ay;
            if (ay > highest)
                highest = ay;

            // src: PDB 1.10.155 (enumerators): masks of 1, 2, 3, 5, 6 and 7 bits
            enum
            {
                m1 = 1,
                m2 = 3,
                m3 = 7,
                m5 = 0x1F,
                m6 = 0x3F,
                m7 = 0x7F
            };

            // 5 bits each: edge code 8, three bytes
            if (lowest >= -16 && highest <= 15)
            {
                Data->PushBack((unsigned char)((cx << 4) | 8));
                Data->PushBack((unsigned char)(((cx >> 4) & m1) | ((cy << 1) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(((ax >> 2) & m3) | (ay << 3)));
                return 3;
            }
            // 7 bits each: edge code 9, four bytes
            if (lowest >= -64 && highest <= 63)
            {
                Data->PushBack((unsigned char)((cx << 4) | 9));
                Data->PushBack((unsigned char)(((cx >> 4) & m3) | (cy << 3)));
                Data->PushBack((unsigned char)(((cy >> 5) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(((ax >> 6) & m1) | (ay << 1)));
                return 4;
            }
            // 9 bits each: edge code 10, five bytes
            if (lowest >= -256 && highest <= 255)
            {
                Data->PushBack((unsigned char)((cx << 4) | 10));
                Data->PushBack((unsigned char)(((cx >> 4) & m5) | (cy << 5)));
                Data->PushBack((unsigned char)(((cy >> 3) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(((ax >> 2) & m7) | (ay << 7)));
                Data->PushBack((unsigned char)(ay >> 1));
                return 5;
            }
            // 11 bits each: edge code 11, six bytes
            if (lowest >= -1024 && highest <= 1023)
            {
                Data->PushBack((unsigned char)((cx << 4) | 11));
                Data->PushBack((unsigned char)(((cx >> 4) & m7) | (cy << 7)));
                Data->PushBack((unsigned char)(cy >> 1));
                Data->PushBack((unsigned char)(((cy >> 9) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(((ax >> 6) & m5) | (ay << 5)));
                Data->PushBack((unsigned char)(ay >> 3));
                return 6;
            }
            // 13 bits each: edge code 12, seven bytes
            if (lowest >= -4096 && highest <= 4095)
            {
                Data->PushBack((unsigned char)((cx << 4) | 12));
                Data->PushBack((unsigned char)(cx >> 4));
                Data->PushBack((unsigned char)(((cx >> 12) & m1) | (cy << 1)));
                Data->PushBack((unsigned char)(((cy >> 7) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(ax >> 2));
                Data->PushBack((unsigned char)(((ax >> 10) & m3) | (ay << 3)));
                Data->PushBack((unsigned char)(ay >> 5));
                return 7;
            }
            // 15 bits each: edge code 13, eight bytes
            if (lowest >= -16384 && highest <= 16383)
            {
                Data->PushBack((unsigned char)((cx << 4) | 13));
                Data->PushBack((unsigned char)(cx >> 4));
                Data->PushBack((unsigned char)(((cx >> 12) & m3) | (cy << 3)));
                Data->PushBack((unsigned char)(cy >> 5));
                Data->PushBack((unsigned char)(((cy >> 13) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(ax >> 6));
                Data->PushBack((unsigned char)(((ax >> 14) & m1) | (ay << 1)));
                Data->PushBack((unsigned char)(ay >> 7));
                return 8;
            }

            // 31 bits each: edge code 14, sixteen bytes
            Data->PushBack((unsigned char)((cx << 4) | 14));
            Data->PushBack((unsigned char)(cx >> 4));
            Data->PushBack((unsigned char)(cx >> 12));
            Data->PushBack((unsigned char)(cx >> 20));
            Data->PushBack((unsigned char)(((cx >> 28) & m3) | (cy << 3)));
            Data->PushBack((unsigned char)(cy >> 5));
            Data->PushBack((unsigned char)(cy >> 13));
            Data->PushBack((unsigned char)(cy >> 21));
            Data->PushBack((unsigned char)(((cy >> 29) & m2) | (ax << 2)));
            Data->PushBack((unsigned char)(ax >> 6));
            Data->PushBack((unsigned char)(ax >> 14));
            Data->PushBack((unsigned char)(ax >> 22));
            Data->PushBack((unsigned char)(((ax >> 30) & m1) | (ay << 1)));
            Data->PushBack((unsigned char)(ay >> 7));
            Data->PushBack((unsigned char)(ay >> 15));
            Data->PushBack((unsigned char)(ay >> 23));
            return 16;
        }
    }
}
}   // namespace f4m_142311e90

// @f4 0x142312fa0
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteSInt30   render_pathdatapacker.h:449
namespace f4m_142312fb0 {
// src: PC_PDB_2019 0x142312fb0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& original) { *static_cast<T*>(place) = original; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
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

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteSInt30)
        template <>
        class PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteSInt30(int v);

            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        // Appends a signed value as 6, 14, 22 or 30 bits after a 2-bit width code (0 to 3), packed from the low bits
        // up. Returns the number of bytes written.
        unsigned int PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::WriteSInt30(int v)
        {
            // 6 bits: one byte
            if (v >= -32 && v <= 31)
            {
                Data->PushBack((unsigned char)(v << 2));
                return 1;
            }
            // 14 bits: two bytes
            if (v >= -8192 && v <= 8191)
            {
                Data->PushBack((unsigned char)((v << 2) | 1));
                Data->PushBack((unsigned char)(v >> 6));
                return 2;
            }
            // 22 bits: three bytes
            if (v >= -2097152 && v <= 2097151)
            {
                Data->PushBack((unsigned char)((v << 2) | 2));
                Data->PushBack((unsigned char)(v >> 6));
                Data->PushBack((unsigned char)(v >> 14));
                return 3;
            }

            // 30 bits: four bytes
            Data->PushBack((unsigned char)((v << 2) | 3));
            Data->PushBack((unsigned char)(v >> 6));
            Data->PushBack((unsigned char)(v >> 14));
            Data->PushBack((unsigned char)(v >> 22));
            return 4;
        }
    }
}
}   // namespace f4m_142312fb0

// @f4 0x142313310
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteUInt15   render_pathdatapacker.h:391
namespace f4m_142313320 {
struct ByteArray;
void Scaleform_ArrayDataBase_Reserve_2(ByteArray *array, const void *heapOwner, size_t capacity);

struct ByteArray {
  uint8_t *data;
  size_t size;
  size_t capacity;
  __forceinline uint8_t &AppendSlot() {
    const size_t newSize = size + 1;
    if (newSize < size) {
      if (newSize < (capacity >> 1))
        Reserve(newSize);
    } else if (newSize > capacity) {
      Reserve(newSize + (newSize >> 2));
    }
    uint8_t *buffer = data;
    size = newSize;
    return *(buffer + (size - 1));
  }
  void Reserve(size_t requested) { Scaleform_ArrayDataBase_Reserve_2(this, this, requested); }
};

struct ShapeEncoder {
  ByteArray *bytes;
  unsigned WriteUnsigned15(unsigned value);
};
// src: bit zero selects a one- or two-byte unsigned field with seven or fifteen
// payload bits.
unsigned ShapeEncoder::WriteUnsigned15(unsigned value) {
  const uint8_t shifted = static_cast<uint8_t>(value << 1);
  unsigned count;
  if (value <= 127) {
    uint8_t byte = shifted;
    bytes->AppendSlot() = byte;
    count = 1;
  } else {
    uint8_t first = static_cast<uint8_t>((value << 1) | 1);
    bytes->AppendSlot() = first;
    uint8_t second = static_cast<uint8_t>(value >> 7);
    bytes->AppendSlot() = second;
    count = 2;
  }
  return count;
}
}   // namespace f4m_142313320

// @f4 0x142313440
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteVLine   render_pathdatapacker.h:495
namespace f4m_142313450 {
struct ByteArray;
void Scaleform_ArrayDataBase_Reserve_2(ByteArray *array, const void *heapOwner, size_t capacity);

struct ByteArray {
  uint8_t *data;
  size_t size;
  size_t capacity;
  __forceinline uint8_t &AppendSlot() {
    const size_t newSize = size + 1;
    if (newSize < size) {
      if (newSize < (capacity >> 1))
        Reserve(newSize);
    } else if (newSize > capacity) {
      Reserve(newSize + (newSize >> 2));
    }

    size = newSize;
    return data[size - 1];
  }
  void Reserve(size_t requested) { Scaleform_ArrayDataBase_Reserve_2(this, this, requested); }
};

struct ShapeEncoder {
  ByteArray *bytes;
  unsigned WriteVerticalEdge(int delta);
};
// src: tags two and three select vertical edges in the shape record decoder.
unsigned ShapeEncoder::WriteVerticalEdge(int delta) {
  if (delta >= -2048 && delta <= 2047) {
    const uint8_t byte0 =
        static_cast<uint8_t>((static_cast<unsigned>(delta) << 4) | 2);
    bytes->AppendSlot() = byte0;
    const uint8_t byte1 = static_cast<uint8_t>(delta >> 4);
    bytes->AppendSlot() = byte1;
    return 2;
  }
  const uint8_t byte0 =
      static_cast<uint8_t>((static_cast<unsigned>(delta) << 4) | 3);
  bytes->AppendSlot() = byte0;
  const uint8_t byte1 = static_cast<uint8_t>(delta >> 4);
  bytes->AppendSlot() = byte1;
  const uint8_t byte2 = static_cast<uint8_t>(delta >> 12);
  bytes->AppendSlot() = byte2;
  const uint8_t byte3 = static_cast<uint8_t>(delta >> 20);
  bytes->AppendSlot() = byte3;
  // The long form appends four bytes and reports three.
  return 3;
}
}   // namespace f4m_142313450

// @f4 0x142313880
// Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::getGlyphPos   gfx_fontcompactor.h:277
namespace f4m_142313890 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    template <int SID>
    struct AllocatorBaseLH
    {
    };

    template <class T>
    struct ConstructorPagedPOD
    {
    };

    template <class T, int SID>
    struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T>
    {
    };

    template <class T, int PageSh, int PtrPoolInc, class Allocator>
    class ArrayPagedBase : public Allocator
    {
    public:
        enum
        {
            PageShift = PageSh,
            PageSize = 1 << PageShift,
            PageMask = PageSize - 1
        };

        const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }

        UPInt Size;
        UPInt NumPages;
        UPInt MaxPages;
        T** Pages;
    };

    template <class T, int PageSh = 6, int PtrPoolInc = 64, int SID = 2>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
    {
    };

    template <class T, int SID>
    class ArrayUnsafePOD
    {
    public:
        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    // stand-in for RefCountBaseNTS<C,Stat>
    class RefCountBaseNTSStandIn
    {
    public:
        virtual ~RefCountBaseNTSStandIn();

        int RefCount;
    };

    namespace GFx
    {
        class PathDataTypes
        {
        };

        template <class ContainerType>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            UInt32 ReadUInt32fixlen(unsigned pos) const
            {
                return UInt32((*Data)[pos]) | (UInt32((*Data)[pos + 1]) << 8) | (UInt32((*Data)[pos + 2]) << 16) | (UInt32((*Data)[pos + 3]) << 24);
            }

            const ContainerType* Data;
        };

        template <class ContainerType>
        class CompactedFont : public RefCountBaseNTSStandIn
        {
        private:
            unsigned getGlyphPos(unsigned glyphIndex) const;

            const PathDataDecoder<ContainerType> Decoder;
            unsigned NumGlyphs;
            unsigned GlyphInfoTablePos;
            unsigned KerningTableSize;
            unsigned KerningTablePos;
            ArrayUnsafePOD<char, 2> Name;
            unsigned Flags;
            unsigned NominalSize;
            float Ascent;
            float Descent;
            float Leading;
        };

        // src: PC_PDB_2019 0x142313890
        template <class ContainerType>
        unsigned CompactedFont<ContainerType>::getGlyphPos(unsigned glyphIndex) const
        {
            return Decoder.ReadUInt32fixlen(GlyphInfoTablePos + glyphIndex * 8 + 4);
        }

        template class CompactedFont<ArrayPagedLH_POD<UByte, 12, 256, 261> >;
    }
}
}   // namespace f4m_142313890

// @f4 0x142313970
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::readPathHeader   gfx_fontcompactor.h:171
namespace f4m_142313980 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontCompactor.h, GlyphPathIterator::readPathHeader
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PathDataStorage.h, PathDataDecoder::ReadSInt15 / ReadUInt30
// src: PC_PDB_2019 0x142313980

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UInt8;
typedef signed char SInt8;

struct AllocatorPagedLH_POD_E { void* pHeapPad; };

template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    enum PageConsts { PageShift = PageSh, PageSize = 1 << PageShift, PageMask = PageSize - 1 };
    T ValueAt(UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
private:
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};

template<class T, int PageSh = 6, int PtrPoolInc = 64, int SID = 0>
class ArrayPagedLH_POD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD_E>
{
};

namespace GFx {

template<class ContainerType> class PathDataDecoder
{
public:
    unsigned ReadSInt15(unsigned pos, int* v) const;
    unsigned ReadUInt30(unsigned pos, unsigned* v) const;
private:
    const ContainerType* Data;
};

template<class ContainerType>
inline unsigned PathDataDecoder<ContainerType>::ReadSInt15(unsigned pos, int* v) const
{
    int t = SInt8(Data->ValueAt(pos));
    if ((t & 1) == 0)
    {
        *v = t >> 1;
        return 1;
    }
    t  = int ((t >> 1) & 0x7F);
    *v = int   (t | (SInt8(Data->ValueAt(pos+1)) << 7));
    return 2;
}

template<class ContainerType> class GlyphPathIterator
{
public:
    typedef PathDataDecoder<ContainerType> PathDataDecoderType;
    void readPathHeader();
private:
    PathDataDecoderType Data;
    unsigned   Pos;
    short      XMin, YMin, XMax, YMax;
    int         MoveX, MoveY;
    unsigned   NumContours;
    unsigned   NumEdges;
    unsigned   EdgePos;
    bool   JumpToPos;
};

template<class ContainerType>
void GlyphPathIterator<ContainerType>::readPathHeader()
{
    if (NumContours)
    {
        Pos += Data.ReadSInt15(Pos, &MoveX);
        Pos += Data.ReadSInt15(Pos, &MoveY);
        Pos += Data.ReadUInt30(Pos, &NumEdges);

        EdgePos = Pos;
        JumpToPos = true;
        if (NumEdges & 1)
        {
            EdgePos   = NumEdges >> 1;
            EdgePos  += Data.ReadUInt30(EdgePos, &NumEdges);
            JumpToPos = false;
        }
        NumEdges >>= 1;
    }
}

template void GlyphPathIterator<ArrayPagedLH_POD<unsigned char,12,256,261> >::readPathHeader();
}}
}   // namespace f4m_142313980

// @f4 0x142313aa0
// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >::readPathHeader   gfx_fontcompactor.h:171
namespace f4m_142313ab0 {
// src: PC_PDB_2019 0x142313ab0 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    template <class T, int Id>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (members, ValueAt)
    template <class T, class Allocation>
    class ArrayUnsafeBase
    {
    public:
        T ValueAt(unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id>
    class ArrayUnsafeLH_POD : public ArrayUnsafeBase<T, AllocatorLH_POD<T, Id> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (RangeType value)
        struct PathDataTypes
        {
            enum RangeType
            {
                MaxUInt7 = 0x7f
            };
        };

        // src: PDB 1.10.155 (base, member, ReadSInt15, ReadUInt30)
        template <class Container>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            // a 15-bit signed value in one byte (low bit clear) or two (low bit set)
            unsigned int ReadSInt15(unsigned int pos, int* result) const
            {
                int value = (signed char)Data->ValueAt(pos);
                if ((value & 1) == 0)
                {
                    *result = value >> 1;
                    return 1;
                }
                value = int((value >> 1) & MaxUInt7);
                *result = int(value | ((signed char)Data->ValueAt(pos + 1) << 7));
                return 2;
            }

            // a 30-bit value in one to four bytes; the low two bits of the first byte give the extra byte count
            unsigned int ReadUInt30(unsigned int pos, unsigned int* result) const
            {
                unsigned int value = (unsigned char)Data->ValueAt(pos);
                switch (value & 3)
                {
                case 0:
                    *result = value >> 2;
                    return 1;

                case 1:
                    value = value >> 2;
                    *result = value | (Data->ValueAt(pos + 1) << 6);
                    return 2;

                case 2:
                    value = value >> 2;
                    value = value | (Data->ValueAt(pos + 1) << 6);
                    *result = value | (Data->ValueAt(pos + 2) << 14);
                    return 3;
                }
                value = value >> 2;
                value = value | (Data->ValueAt(pos + 1) << 6);
                value = value | (Data->ValueAt(pos + 2) << 14);
                *result = value | (Data->ValueAt(pos + 3) << 22);
                return 4;
            }

            const Container* Data;
        };

        template <class Container> class GlyphPathIterator;

        // src: PDB 1.10.155 (members, readPathHeader)
        template <>
        class GlyphPathIterator<ArrayUnsafeLH_POD<unsigned char, 261> >
        {
        public:
            PathDataDecoder<ArrayUnsafeLH_POD<unsigned char, 261> > Data;
            unsigned int Pos;
            short XMin;
            short YMin;
            short XMax;
            short YMax;
            int MoveX;
            int MoveY;
            unsigned int NumContours;
            unsigned int NumEdges;
            unsigned int EdgePos;
            bool JumpToPos;

        private:
            void readPathHeader();
        };

        void GlyphPathIterator<ArrayUnsafeLH_POD<unsigned char, 261> >::readPathHeader()
        {
            if (NumContours)
            {
                Pos += Data.ReadSInt15(Pos, &MoveX);
                Pos += Data.ReadSInt15(Pos, &MoveY);
                Pos += Data.ReadUInt30(Pos, &NumEdges);

                EdgePos = Pos;
                JumpToPos = true;

                // an odd count refers to an earlier contour: its edges are read from there
                if (NumEdges & 1)
                {
                    EdgePos = NumEdges >> 1;
                    EdgePos += Data.ReadUInt30(EdgePos, &NumEdges);
                    JumpToPos = false;
                }
                NumEdges >>= 1;
            }
        }
    }
}
}   // namespace f4m_142313ab0

// @f4 0x142313c10
// Scaleform::HashSetBase<Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned short> >,Scaleform::HashNode<unsigned short,unsigned short,Scaleform::IdentityHash<unsigned sh   sf_hash.h:829
namespace f4m_142313c20 {
// src: PC_PDB_2019 0x142313c20
// Scaleform/GFx/GFx_FontResource.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    UPInt operator()(const C& data) const;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


typedef Scaleform::HashNode<unsigned short, unsigned short, Scaleform::IdentityHash<unsigned short> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<unsigned short, 261>,
                               Scaleform::HashsetNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_142313c20

// @f4 0x142313d40
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair,float,Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> >,Scaleform::HashNode<Scaleform::GFx::FontData::K   sf_hash.h:829
namespace f4m_142313d50 {
// src: PC_PDB_2019 0x142313d50
// Scaleform/GFx/GFx_FontResource.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    namespace GFx
    {
        class FontData
        {
        public:
            struct KerningPair
            {
                unsigned short Char1;
                unsigned short Char2;
            };
        };
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair, float, Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::FontData::KerningPair, 261>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_142313d50

// @f4 0x142313e90
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashN   sf_hash.h:829
namespace f4m_142313ea0 {
// src: PC_PDB_2019 0x142313ea0
// Scaleform/GFx/GFx_FontResource.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement((long*)&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            volatile int RefCount;
            char Data[1];
        };

        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned int Id;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        class Resource
        {
        public:
            void Release();
        };

        class ResourceBindData;
        class ImageResource : public Resource
        {
        };

        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer,
                RH_Index
            };

            ~ResourceHandle()
            {
                if (HType == RH_Pointer && pResource)
                    pResource->Release();
            }

            HandleType HType;
            union
            {
                Resource* pResource;
                unsigned int BindIndex;
            };
        };

        template <class T>
        class ResourcePtr : public ResourceHandle
        {
        };
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 261>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_142313ea0

// @f4 0x142b244d0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_refcount.h:402
namespace f4m_142b244e0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b244e0

// @f4 0x142b24510
// Scaleform::GFx::`dynamic initializer for 'GFxSystemFontResourceKeyInterface_Instance''   gfx_fontresource.cpp:1772
namespace f4m_142b24520 {
void Scaleform_GFx_destroy_GFxSystemFontResourceKeyInterface_Instance();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void Scaleform_GFx_init_GFxSystemFontResourceKeyInterface_Instance()
{
    atexit_f(Scaleform_GFx_destroy_GFxSystemFontResourceKeyInterface_Instance);
}
}   // namespace f4m_142b24520

// @f4 0x142c01800
// Scaleform::GFx::`dynamic atexit destructor for 'GFxSystemFontResourceKeyInterface_Instance''
namespace f4m_142c01810 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eca020;
extern void* GFxSystemFontResourceKeyInterface_Instance_f;

void Scaleform_GFx_destroy_GFxSystemFontResourceKeyInterface_Instance()
{
    GFxSystemFontResourceKeyInterface_Instance_f = &DAT_142eca020;
}
}   // namespace f4m_142c01810

// @f4 0x142c01810
// `Scaleform::GFx::TextureGlyphData::GetTextureGlyph'::`5'::`dynamic atexit destructor for 'dummyTextureGlyph''
namespace f4m_142c01820 {
class Object_142c01820 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Release();  // slot 2
};
extern Object_142c01820* DAT_146591a20;
extern char dummyTextureGlyph_f[];
void Scaleform_RefCountImplCore_dtor(void* object);

// Releases the global object at 0x146591a20 (if any), then runs Scaleform_RefCountImplCore_dtor on 0x146591a10.
void GetTextureGlyph_5_destroy_dummyTextureGlyph()
{
    if (DAT_146591a20) {
        DAT_146591a20->Release();
    }
    Scaleform_RefCountImplCore_dtor(dummyTextureGlyph_f);
}
}   // namespace f4m_142c01820
