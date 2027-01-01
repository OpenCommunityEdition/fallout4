#include "f4_common.h"
#include <string.h>
#include <math.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdarg.h>
#include <windows.h>

// @f4 0x14242ff20
// Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::AllocatorL   sf_hash.h:383
namespace f4m_14242ff30 {
struct GlyphKey_14242ff30 {
    uint64_t id;        // 0x00
    uint16_t w08;       // 0x08
    uint8_t b0a;        // 0x0a
    uint8_t b0b;        // 0x0b
    uint16_t w0c;       // 0x0c
    uint16_t w0e;       // 0x0e
};

struct Entry_14242ff30 {
    char data[0x18];
};

struct Table_14242ff30 {
    uint64_t pad00;
    uint64_t sizeMask;  // 0x08
    char pad10[0x10];
    Entry_14242ff30 entries[1];     // 0x20
};

struct HashSet_14242ff30;
int64_t Scaleform_HashSetBase_findIndexCore(const HashSet_14242ff30* set, const GlyphKey_14242ff30* key, uint64_t hash) throw();

struct HashSet_14242ff30 {
    Table_14242ff30* table;

    Entry_14242ff30* Scaleform_HashSetBase_GetAlt(const GlyphKey_14242ff30* key) const;
};

Entry_14242ff30* HashSet_14242ff30::Scaleform_HashSetBase_GetAlt(const GlyphKey_14242ff30* key) const
{
    Table_14242ff30* t = table;
    if (t) {
        uint64_t hash = (uint64_t)key->w0e ^ key->w0c ^ key->b0b ^ key->b0a ^ key->w08 ^ (key->id >> 6) ^ key->id;
        hash &= t->sizeMask;
        int64_t index = Scaleform_HashSetBase_findIndexCore(this, key, hash);
        if (index >= 0)
            return &t->entries[index];
    }
    return 0;
}
}   // namespace f4m_14242ff30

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

// @f4 0x142430e00
// Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::AllocatorL   sf_hash.h:291
namespace f4m_142430e10 {
namespace Scaleform
{
namespace Render
{
struct FontCacheHandle;  // src: PDB 1.10.155

struct VectorGlyphKey  // src: PDB 1.10.155
{
    FontCacheHandle* pFont;       // 0x00
    unsigned __int16 GlyphIndex;  // 0x08
    unsigned __int8 HintedVector; // 0x0A
    unsigned __int8 HintedRaster; // 0x0B
    unsigned __int16 Flags;       // 0x0C
    unsigned __int16 Outline;     // 0x0E
};

struct VectorGlyphShape  // src: PDB 1.10.155
{
    char pad0[0x38];
    VectorGlyphKey Key;  // 0x38
};
} // namespace Render

struct VectorGlyphShapePtr  // src: PDB 1.10.155
{
    Render::VectorGlyphShape* pObject;
};

struct HashsetCachedEntry  // src: PDB 1.10.155
{
    unsigned __int64 NextInChain;  // 0x00
    unsigned __int64 HashValue;    // 0x08
    VectorGlyphShapePtr Value;     // 0x10
};

struct TableType  // src: PDB 1.10.155
{
    unsigned __int64 EntryCount;         // 0x00
    unsigned __int64 SizeMask;           // 0x08
    HashsetCachedEntry Entries[1];       // 0x10
};

struct HashSetBase  // src: PDB 1.10.155
{
    TableType* pTable;  // 0x00
};
} // namespace Scaleform

void Scaleform_HashsetCachedEntry_Clear(Scaleform::HashsetCachedEntry* entry);  // Clear
void Scaleform_HashsetCachedEntry_ctor(Scaleform::HashsetCachedEntry* entry, const Scaleform::HashsetCachedEntry* src);  // constructor

// RemoveAlt: erase the entry whose key matches, relinking its collision chain.  // src: PC_PDB_2019 0x142430e10
void Scaleform_HashSetBase_RemoveAlt(Scaleform::HashSetBase* self, Scaleform::Render::VectorGlyphShape* const& key)
{
    Scaleform::TableType* pTable = self->pTable;
    if (pTable == nullptr)
        return;

    Scaleform::Render::VectorGlyphShape* shape = key;
    const Scaleform::Render::VectorGlyphKey& glyphKey = shape->Key;
    unsigned __int64 hash = (unsigned __int64)glyphKey.pFont
        ^ ((unsigned __int64)glyphKey.pFont >> 6)
        ^ glyphKey.GlyphIndex
        ^ glyphKey.HintedVector
        ^ glyphKey.HintedRaster
        ^ glyphKey.Flags
        ^ (unsigned __int64)glyphKey.Outline;
    hash &= pTable->SizeMask;

    Scaleform::HashsetCachedEntry* entry = &pTable->Entries[hash];
    if (entry->NextInChain == (unsigned __int64)-2 || entry->HashValue != hash)
        return;

    unsigned __int64 target = hash;
    unsigned __int64 prev = (unsigned __int64)-1;
    while (entry->HashValue != target || entry->Value.pObject != shape)
    {
        prev = hash;
        hash = entry->NextInChain;
        if (hash == (unsigned __int64)-1)
            return;
        entry = &pTable->Entries[hash];
    }

    if (target == hash)
    {
        if (entry->NextInChain != (unsigned __int64)-1)
        {
            Scaleform::HashsetCachedEntry* nextEntry = &pTable->Entries[entry->NextInChain];
            Scaleform_HashsetCachedEntry_Clear(entry);
            Scaleform_HashsetCachedEntry_ctor(entry, nextEntry);
            entry = nextEntry;
        }
    }
    else
    {
        pTable->Entries[prev].NextInChain = entry->NextInChain;
    }

    Scaleform_HashsetCachedEntry_Clear(entry);
    --self->pTable->EntryCount;
}
}   // namespace f4m_142430e10

// @f4 0x1424312e0
// Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::AllocatorL   sf_hash.h:700
namespace f4m_1424312f0 {
namespace Scaleform {
template <class C> class Ptr { public: C* operator->() const { return pObject; } C* pObject; };
namespace Render {
struct VectorGlyphKey {
    bool operator==(const VectorGlyphKey& k) const {
        return pFont == k.pFont && GlyphIndex == k.GlyphIndex && HintedVector == k.HintedVector && HintedRaster == k.HintedRaster && Outline == k.Outline && Flags == k.Flags;
    }
    void* pFont;          // 00
    uint16_t GlyphIndex;  // 08
    uint8_t HintedVector; // 0a
    uint8_t HintedRaster; // 0b
    uint16_t Outline;     // 0c
    uint16_t Flags;       // 0e
};
struct VectorGlyphShape {
    struct PtrHashFunctor {};
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    VectorGlyphKey Key;   // 38
};
inline bool operator==(const Ptr<VectorGlyphShape>& p, const VectorGlyphKey& k) { return p->Key == k; }
}
template <class C, int SID> struct AllocatorLH {};
template <class C, class HashF>
class HashsetCachedEntry {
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
    template <class K> intptr_t findIndexCore(const K& key, size_t hashValue) const;
    const Entry& E(size_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
    TableType* pTable;
};
}

using namespace Scaleform;
using namespace Scaleform::Render;
typedef Ptr<VectorGlyphShape> VGPtr;
typedef HashsetCachedEntry<VGPtr, VectorGlyphShape::PtrHashFunctor> VGEntry;
typedef HashSetBase<VGPtr, VectorGlyphShape::PtrHashFunctor, VectorGlyphShape::PtrHashFunctor, AllocatorLH<VGPtr, 2>, VGEntry> VGHash;

// src: PC_PDB_2019 0x1424312f0
template <>
template <>
intptr_t VGHash::findIndexCore<VectorGlyphKey>(const VectorGlyphKey& key, size_t hashValue) const {
    size_t index = hashValue;
    const VGEntry* e = &E(index);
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
}   // namespace f4m_1424312f0

// @f4 0x142431370
// Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,75>,Scaleform::ArrayDefaultPolicy> >::ArrayBase<Scaleform::ArrayData<unsigned char,Scaleform::Allocator   sf_array.h:430
namespace f4m_142431380 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* Scaleform_ArrayBase_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_142431380

// @f4 0x142431390
// Scaleform::ArrayBase<Scaleform::ArrayData<float,Scaleform::AllocatorLH_POD<float,2>,Scaleform::ArrayDefaultPolicy> >::ArrayBase<Scaleform::ArrayData<float,Scaleform::AllocatorLH_POD<float,2>,Scaleform   sf_array.h:430
namespace f4m_1424313a0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* Scaleform_ArrayBase_ctor_2(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1424313a0

// @f4 0x1424313b0
// Scaleform::ArrayData<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,75>,Scaleform::ArrayDefaultPolicy>::ArrayData<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,75>,Scaleform::ArrayDef   sf_array.h:219
namespace f4m_1424313c0 {
// Clears a three-pointer record and returns it.

struct PointerTriple
{
	PointerTriple* Scaleform_ArrayData_ctor();

	void* first;   // 00
	void* second;  // 08
	void* third;   // 10
};

PointerTriple* PointerTriple::Scaleform_ArrayData_ctor()
{
	first = 0;
	second = 0;
	third = 0;
	return this;
}
}   // namespace f4m_1424313c0

// @f4 0x1424313d0
// Scaleform::ArrayData<float,Scaleform::AllocatorLH_POD<float,2>,Scaleform::ArrayDefaultPolicy>::ArrayData<float,Scaleform::AllocatorLH_POD<float,2>,Scaleform::ArrayDefaultPolicy>   sf_array.h:219
namespace f4m_1424313e0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* Scaleform_ArrayData_ctor_2(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1424313e0

// @f4 0x1424313f0
// Scaleform::ArrayDataBase<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,75>,Scaleform::ArrayDefaultPolicy>::ArrayDataBase<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,75>,Scaleform::   sf_array.h:88
namespace f4m_142431400 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* Scaleform_ArrayDataBase_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_142431400

// @f4 0x142431410
// Scaleform::ArrayDataBase<float,Scaleform::AllocatorLH_POD<float,2>,Scaleform::ArrayDefaultPolicy>::ArrayDataBase<float,Scaleform::AllocatorLH_POD<float,2>,Scaleform::ArrayDefaultPolicy>   sf_array.h:88
namespace f4m_142431420 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* Scaleform_ArrayDataBase_ctor_2(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_142431420

// @f4 0x142431430
// Scaleform::ArrayLH_POD<unsigned char,75,Scaleform::ArrayDefaultPolicy>::ArrayLH_POD<unsigned char,75,Scaleform::ArrayDefaultPolicy>   sf_array.h:897
namespace f4m_142431440 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* Scaleform_ArrayLH_POD_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_142431440

// @f4 0x142431450
// Scaleform::ArrayLH_POD<float,2,Scaleform::ArrayDefaultPolicy>::ArrayLH_POD<float,2,Scaleform::ArrayDefaultPolicy>   sf_array.h:897
namespace f4m_142431460 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* Scaleform_ArrayLH_POD_ctor_2(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_142431460

// @f4 0x142431470
// Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect,6,16,Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect,2> >::ArrayPagedBase<Scaleform::Render::GlyphCache::U   sf_arraypaged.h:152
namespace f4m_142431480 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" TargetStruct* Scaleform_ArrayPagedBase_ctor(TargetStruct* self)
{
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;

    return self;
}
}   // namespace f4m_142431480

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

// @f4 0x1424314b0
// Scaleform::ArrayUnsafeBase<Scaleform::Render::Texture::UpdateDesc,Scaleform::AllocatorLH_POD<Scaleform::Render::Texture::UpdateDesc,2> >::ArrayUnsafeBase<Scaleform::Render::Texture::UpdateDesc,Scalefo   sf_arrayunsafe.h:56
namespace f4m_1424314c0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* Scaleform_ArrayUnsafeBase_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1424314c0

// @f4 0x1424314d0
// Scaleform::ArrayUnsafeLH_POD<Scaleform::Render::Texture::UpdateDesc,2>::ArrayUnsafeLH_POD<Scaleform::Render::Texture::UpdateDesc,2>   sf_arrayunsafe.h:268
namespace f4m_1424314e0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* Scaleform_ArrayUnsafeLH_POD_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1424314e0

// @f4 0x1424314f0
// Scaleform::HashSet<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::AllocatorLH<Sc   sf_hash.h:914
namespace f4m_142431500 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_142431500

// @f4 0x142431500
// Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::AllocatorL   sf_hash.h:196
namespace f4m_142431510 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_142431510

// @f4 0x142431510
// Scaleform::HashSetLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,2,Scaleform::HashsetCac   sf_hash.h:973
namespace f4m_142431520 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetLH_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_142431520

// @f4 0x142431520
// Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor>::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyph   sf_hash.h:153
namespace f4m_142431530 {
struct Obj_142431530 {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" Obj_142431530* Scaleform_HashsetCachedEntry_ctor(Obj_142431530* self, Obj_142431530* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    void* p = src->unk10;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(p) + 0x10);
        typedef void (*Fn)(void*);
        Fn fn = reinterpret_cast<Fn>(vtbl[1]);
        fn(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_142431530

// @f4 0x142431570
// Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor>::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyph   sf_hash.h:155
namespace f4m_142431580 {
struct SharedReference
{
    virtual void Release();
    virtual void AddReference();
};

struct SharedValue
{
    void* dispatch;
    void* value;
    SharedReference reference;
};

struct ValueBinding
{
    void* owner;
    void* metadata;
    SharedValue* sharedValue;
};

ValueBinding* Scaleform_HashsetCachedEntry_ctor_2(ValueBinding* binding, SharedValue* const& source, void* owner)
{
    binding->owner = owner;
    if (source)
    {
        source->reference.AddReference();
    }
    binding->sharedValue = source;
    return binding;
}
}   // namespace f4m_142431580

// @f4 0x142431620
// Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>::Ptr<Scaleform::Render::VectorGlyphShape>   sf_refcount.h:402
namespace f4m_142431630 {
struct FUN_14205c920_Obj {
    void* unk00;
};

extern "C" void FUN_14205c920_Release(void* self);

extern "C" FUN_14205c920_Obj* Scaleform_Ptr_ctor(FUN_14205c920_Obj* out, FUN_14205c920_Obj** src)
{
    FUN_14205c920_Obj* p = *src;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(p) + 0x10);
        typedef void (*ReleaseFn)(void*);
        ReleaseFn fn = reinterpret_cast<ReleaseFn>(vtable[1]);
        fn(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
    out->unk00 = *src;
    return out;
}
}   // namespace f4m_142431630

// @f4 0x142431660
// Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>::Ptr<Scaleform::Render::VectorGlyphShape>   sf_refcount.h:397
namespace f4m_142431670 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectHolder
{
    uint8_t unknown000[0x10];
    Object object;
};

struct Slot
{
    ObjectHolder* object;
};

Slot* Scaleform_Ptr_ctor_2(Slot* slot, ObjectHolder* object)
{
    if (object != NULL)
        object->object.unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_142431670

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

// @f4 0x1424322c0
// Scaleform::Hash<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash,Scaleform::AllocatorLH<Scaleform::Render::GlyphParamHash,75>,Scaleform::HashNode<Scal   sf_hash.h:1284
namespace f4m_1424322d0 {
struct Element
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[8];
};

struct Object
{
    Element* buffer;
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
    virtual void unknown060(Element* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_Hash_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1424322d0

// @f4 0x142432320
// Scaleform::HashLH<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash,75,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNo   sf_hash.h:1414
namespace f4m_142432330 {
struct Allocator142432330
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* block);
};

extern Allocator142432330* Scaleform_Memory_pGlobalHeap;

struct Slot142432330
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table142432330
{
    uint64_t unk00;
    uint64_t mask;
    Slot142432330 slots[1];
};

struct Owner142432330
{
    Table142432330* table;
};

void Scaleform_HashLH_dtor(Owner142432330* owner)
{
    if (owner->table)
    {
        uint64_t mask = owner->table->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            if (owner->table->slots[i].key != -2)
                owner->table->slots[i].key = -2;
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->table);
        owner->table = 0;
    }
}
}   // namespace f4m_142432330

// @f4 0x142432380
// Scaleform::HashSet<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scalefo   sf_hash.h:919
namespace f4m_142432390 {
struct Allocator142432330_142432390
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* block);
};

extern Allocator142432330_142432390* Scaleform_Memory_pGlobalHeap;

struct Slot142432330_142432390
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table142432330_142432390
{
    uint64_t unk00;
    uint64_t mask;
    Slot142432330_142432390 slots[1];
};

struct Owner142432330_142432390
{
    Table142432330_142432390* table;
};

void Scaleform_HashSet_dtor(Owner142432330_142432390* owner)
{
    if (owner->table)
    {
        uint64_t mask = owner->table->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            if (owner->table->slots[i].key != -2)
                owner->table->slots[i].key = -2;
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->table);
        owner->table = 0;
    }
}
}   // namespace f4m_142432390

// @f4 0x1424323f0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Sca   sf_hash.h:202
namespace f4m_142432400 {
struct Allocator142432330_142432400
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* block);
};

extern Allocator142432330_142432400* Scaleform_Memory_pGlobalHeap;

struct Slot142432330_142432400
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table142432330_142432400
{
    uint64_t unk00;
    uint64_t mask;
    Slot142432330_142432400 slots[1];
};

struct Owner142432330_142432400
{
    Table142432330_142432400* table;
};

void Scaleform_HashSetBase_dtor(Owner142432330_142432400* owner)
{
    if (owner->table)
    {
        uint64_t mask = owner->table->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            if (owner->table->slots[i].key != -2)
                owner->table->slots[i].key = -2;
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->table);
        owner->table = 0;
    }
}
}   // namespace f4m_142432400

// @f4 0x142432450
// Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::AllocatorL   sf_hash.h:202
namespace f4m_142432460 {
extern "C" unsigned __int64 Scaleform_Memory_pGlobalHeap;

// Value held by a hash-set entry; the ref-counted object begins 0x10 bytes in.
struct VectorGlyphValue {
    virtual void firstVirtual() {}
    virtual void secondVirtual() {}
    virtual void releaseValue() {}
};

struct HashEntry {
    unsigned __int64 nextInChain;  // +0x00
    unsigned __int64 reserved;     // +0x08
    void*            value;       // +0x10
};  // sizeof = 0x18

struct HashSetTable {
    unsigned __int64 reserved0;    // +0x00
    unsigned __int64 sizeMask;     // +0x08
    HashEntry        entries[1];   // +0x10
};  // sizeof = 0x10 + entries

struct GlobalHeap {
    void** vtable;                 // +0x00
};

struct GlyphHashSet {
    HashSetTable* pTable;          // +0x00
    void Scaleform_HashSetBase_dtor_2();
};

void GlyphHashSet::Scaleform_HashSetBase_dtor_2()
{
    if (pTable != nullptr)
    {
        for (unsigned __int64 i = 0, n = pTable->sizeMask; i <= n; ++i)
        {
            HashEntry* entry = &pTable->entries[i];
            if (entry->nextInChain != (unsigned __int64)-2)
            {
                void* held = entry->value;
                if (held != nullptr)
                {
                    VectorGlyphValue* obj = (VectorGlyphValue*)((char*)held + 0x10);
                    obj->releaseValue();
                }
                entry->nextInChain = (unsigned __int64)-2;
            }
        }

        GlobalHeap* heap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
        ((void (__fastcall *)(GlobalHeap*, void*))heap->vtable[12])(heap, pTable);
        pTable = nullptr;
    }
}
}   // namespace f4m_142432460

// @f4 0x142432500
// Scaleform::ListAllocBase<Scaleform::Render::GlyphNode,127,Scaleform::AllocatorLH_POD<Scaleform::Render::GlyphNode,75> >::~ListAllocBase<Scaleform::Render::GlyphNode,127,Scaleform::AllocatorLH_POD<Scal   sf_listalloc.h:96
namespace f4m_142432510 {
// Scaleform::ListAllocBase<Scaleform::Render::GlyphNode, 127, ...>::~ListAllocBase
// src: PDB 1.10.155

struct MemoryHeapVtbl;

// Scaleform heap object: the first word is the vtable pointer.
struct MemoryHeap {
    const MemoryHeapVtbl* pVtbl;  // 0x00
};

// Virtual table of the heap; the release entry sits at 0x60.
struct MemoryHeapVtbl {
    void* pfn_00[12];                                  // 0x00
    void (*Free)(MemoryHeap* heap, void* pMemory);  // 0x60
};

// One page of the block allocator: the node storage, then the list link.
struct ListAllocPage {
    char Nodes[0x1fc0];
    ListAllocPage* pNext;  // 0x1fc0
};

// Allocator base: a singly linked list of pages.
struct ListAllocBase {
    ListAllocPage* FirstPage;  // 0x00
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap

void Scaleform_ListAllocBase_dtor(ListAllocBase* self)
{
    ListAllocPage* page = self->FirstPage;
    while (page != nullptr) {
        ListAllocPage* pNext = page->pNext;
        Scaleform_Memory_pGlobalHeap->pVtbl->Free(Scaleform_Memory_pGlobalHeap, page);
        page = pNext;
    }
}
}   // namespace f4m_142432510

// @f4 0x142432540
// Scaleform::ListAllocBase<Scaleform::Render::GlyphSlot,127,Scaleform::AllocatorLH_POD<Scaleform::Render::GlyphSlot,75> >::~ListAllocBase<Scaleform::Render::GlyphSlot,127,Scaleform::AllocatorLH_POD<Scal   sf_listalloc.h:96
namespace f4m_142432550 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_ListAllocBase_dtor_2(void* self)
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
}   // namespace f4m_142432550

// @f4 0x142432580
// Scaleform::ListAllocBase<Scaleform::Render::TextNotifier,127,Scaleform::AllocatorLH_POD<Scaleform::Render::TextNotifier,75> >::~ListAllocBase<Scaleform::Render::TextNotifier,127,Scaleform::AllocatorLH   sf_listalloc.h:96
namespace f4m_142432590 {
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

void Scaleform_ListAllocBase_dtor_3(Node** object)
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
}   // namespace f4m_142432590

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

// @f4 0x142432730
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::~ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >
namespace f4m_142432740 {
struct Member30
{
	char data[0x18];
};

struct Member48
{
	char data[0x8];
};

struct Object
{
	char pad00[0x30];
	Member30 k30;
	Member48 k48;
};
void Scaleform_ArrayDataBase_dtor(void* apThis);
void Scaleform_ArrayDataBase_dtor_2(void* apThis);
void Scaleform_RefCountImplCore_dtor(Object* apThis);

void Render_ShapeDataPacked_dtor(Object* apThis)
{
	Scaleform_ArrayDataBase_dtor(&apThis->k48);
	Scaleform_ArrayDataBase_dtor_2(&apThis->k30);
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace f4m_142432740

// @f4 0x142432780
// Scaleform::Render::FontCacheHandleManager::~FontCacheHandleManager   render_fontcachehandle.h:45
namespace f4m_142432790 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* DAT_142f1b1f8[];
void Render_FontCacheHandleManager_DestroyAllFonts(Object* apThis);
void Scaleform_Lock_dtor(void* apThis);
void Scaleform_RefCountImplCore_dtor(Object* apThis);

void Render_FontCacheHandleManager_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142f1b1f8;
	Render_FontCacheHandleManager_DestroyAllFonts(apThis);
	Scaleform_Lock_dtor(&apThis->k10);
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace f4m_142432790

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

// @f4 0x1424329f0
// Scaleform::Render::GlyphFitter::~GlyphFitter
namespace f4m_142432a00 {
extern void* DAT_142eeade0[];
void Render_LinearHeap_ClearAndRelease(void* apThis);

void Render_GlyphFitter_dtor(void** apThis)
{
	Render_LinearHeap_ClearAndRelease(apThis + 2);
	*apThis = DAT_142eeade0;
}
}   // namespace f4m_142432a00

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

// @f4 0x142432b40
// Scaleform::Render::GlyphRaster::~GlyphRaster
namespace f4m_142432b50 {
class Type_146577eb0;
struct Object;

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
	virtual void V12(unsigned __int64);
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(Object*);

void Render_GlyphRaster_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u10;
	Scaleform_Memory_pGlobalHeap->V12(v0);
	Scaleform_RefCountNTSImplCore_dtor(apThis);
}
}   // namespace f4m_142432b50

// @f4 0x142432b70
// Scaleform::Render::GlyphShape::~GlyphShape
namespace f4m_142432b80 {
class Type_146577eb0;
struct Object;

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
	virtual void V12(unsigned __int64);
};

struct Member30_Object
{
	char data[0x18];
};

struct Member48_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x30];
	Member30_Object k30;
	Member48_Object k48;
	unsigned __int64 u60;
};

extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor(void*);
void Scaleform_ArrayDataBase_dtor_2(void*);
void Scaleform_RefCountImplCore_dtor(Object*);

void Render_GlyphShape_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u60;
	Scaleform_Memory_pGlobalHeap->V12(v0);
	Scaleform_ArrayDataBase_dtor(&apThis->k48);
	Scaleform_ArrayDataBase_dtor_2(&apThis->k30);
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace f4m_142432b80

// @f4 0x142432bd0
// Scaleform::Render::GlyphTextureMapper::~GlyphTextureMapper
namespace f4m_142432be0 {
uint64_t Render_ImageData_freePlanes(uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};
class DispatchInterface142432be0_5b {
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
class DispatchInterface142432be0_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface142432be0_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t Scaleform_RefCountNTSImpl_Release(uint64_t);

extern uint64_t Scaleform_Memory_pGlobalHeap;

struct ObservedLayout1 {
    uint8_t unknown0[56];
    uint64_t field38;
    uint8_t unknown40[32];
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
};

uint64_t Render_GlyphTextureMapper_dtor(const ObservedLayout1* typed1)
{
    const uint64_t value91 = typed1->field70;
    if (!(value91 == 0)) {
        Scaleform_RefCountNTSImpl_Release(value91);
    }
    const uint64_t value231 = typed1->field68;
    if (!(value231 == 0)) {
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value231);
        reinterpret_cast<DispatchInterface142432be0_23*>(value231)->Invoke();
    }
    const uint64_t value381 = typed1->field60;
    if (!(value381 == 0)) {
        const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value381);
        reinterpret_cast<DispatchInterface142432be0_32*>(value381)->Invoke();
    }
    const uint64_t callResult571 = Render_ImageData_freePlanes(reinterpret_cast<uintptr_t>(typed1) + 0x20);
    const uint64_t value621 = typed1->field38;
    if (value621 == 0) {
        return callResult571;
    } else {
        const uint32_t atomicValue711 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At0*>(value621)->value));
        if (atomicValue711 != 0) {
            return callResult571;
        } else {
            const uint64_t value761 = Scaleform_Memory_pGlobalHeap;
            const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value761);
            return reinterpret_cast<DispatchInterface142432be0_5b*>(value761)->Invoke(value621);
        }
    }
}
}   // namespace f4m_142432be0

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

// @f4 0x142432d00
// Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,2>,Scaleform::ArrayDefaultPolicy> >::operator=   sf_array.h:548
namespace f4m_142432d10 {
// src: reasoned name. Resizes the destination buffer then copies the source bytes.
void Scaleform_ArrayData_Resize(void* dst, uint64_t size);

struct ByteBuf
{
    unsigned char* data;  // 0x00
    uint64_t size;        // 0x08
};
ByteBuf* Scaleform_ArrayBase_op_assign(ByteBuf* dst, ByteBuf* src)
{
    Scaleform_ArrayData_Resize(dst, src->size);
    for (uint64_t i = 0; i < dst->size; i++)
        dst->data[i] = src->data[i];
    return dst;
}
}   // namespace f4m_142432d10

// @f4 0x142432d50
// Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy>::operator=   sf_array.h:901
namespace f4m_142432d60 {
// Growable byte buffer: data pointer and byte count.
struct ByteBuffer
{
    uint8_t* data;
    size_t size;  // 0x08
};

void Scaleform_ArrayData_Resize(ByteBuffer* buffer, size_t size);

// Assignment: resizes to other's size and copies its bytes.
ByteBuffer* Scaleform_ArrayLH_POD_op_assign(ByteBuffer* buffer, const ByteBuffer* other)
{
    Scaleform_ArrayData_Resize(buffer, other->size);
    for (size_t i = 0; i < buffer->size; ++i)
        buffer->data[i] = other->data[i];
    return buffer;
}
}   // namespace f4m_142432d60

// @f4 0x142432da0
// Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>::operator=   sf_refcount.h:447
namespace f4m_142432db0 {
struct Cls_142432db0 {
    void* ptr;
};

extern "C" void* Scaleform_Ptr_op_assign(Cls_142432db0* self, Cls_142432db0* other)
{
    void* p = other->ptr;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(static_cast<uint8_t*>(p) + 0x10);
        reinterpret_cast<void(*)(void*)>(vt[1])(static_cast<uint8_t*>(p) + 0x10);
    }
    void* q = self->ptr;
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(static_cast<uint8_t*>(q) + 0x10);
        reinterpret_cast<void(*)(void*)>(vt[2])(static_cast<uint8_t*>(q) + 0x10);
    }
    self->ptr = other->ptr;
    return self;
}
}   // namespace f4m_142432db0

// @f4 0x142432df0
// Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>::operator=   sf_refcount.h:455
namespace f4m_142432e00 {
struct RefCounted_142432e00
{
    virtual void Dummy0();
    virtual void IncRef();
    virtual void DecRef();
};

struct Holder_142432e00
{
    RefCounted_142432e00* object;
};

struct Target_142432e00
{
    void* vtbl;
    void* pad;
    RefCounted_142432e00 sub;   // +0x10
};

Holder_142432e00* Scaleform_Ptr_op_assign_2(Holder_142432e00* self, Target_142432e00* newObj)
{
    if (newObj)
        newObj->sub.IncRef();
    Target_142432e00* old = (Target_142432e00*)self->object;
    if (old)
        old->sub.DecRef();
    self->object = (RefCounted_142432e00*)newObj;
    return self;
}
}   // namespace f4m_142432e00

// @f4 0x142432e40
// Scaleform::Ptr<Scaleform::Render::FontCacheHandleManager>::operator=   sf_refcount.h:462
namespace f4m_142432e50 {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign_3(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign_3(Object* other)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_142432e50

// @f4 0x142432e80
// Scaleform::Ptr<Scaleform::Render::GlyphRaster>::operator=   sf_refcount.h:462
namespace f4m_142432e90 {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign_4(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign_4(Object* other)
{
    if (object)
        Scaleform_RefCountNTSImpl_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_142432e90

// @f4 0x142432ec0
// Scaleform::Ptr<Scaleform::Render::GlyphShape>::operator=   sf_refcount.h:462
namespace f4m_142432ed0 {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign_5(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign_5(Object* other)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_142432ed0

// @f4 0x142432f00
// Scaleform::Ptr<Scaleform::Render::GlyphTextureImage>::operator=   sf_refcount.h:462
namespace f4m_142432f10 {
struct RefCounted_1420709d0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Release();
};

struct Holder_1420709d0 {
    RefCounted_1420709d0* ptr;
};

extern "C" Holder_1420709d0* Scaleform_Ptr_op_assign_6(Holder_1420709d0* self, RefCounted_1420709d0* value)
{
    RefCounted_1420709d0* old = self->ptr;
    if (old != nullptr) {
        old->Release();
    }
    self->ptr = value;
    return self;
}
}   // namespace f4m_142432f10

// @f4 0x142432f40
// Scaleform::Ptr<Scaleform::Render::GlyphTextureImage>::operator=   sf_refcount.h:455
namespace f4m_142432f50 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_op_assign_7(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_142432f50

// @f4 0x142432f80
// Scaleform::Ptr<Scaleform::Render::RawImage>::operator=   sf_refcount.h:455
namespace f4m_142432f90 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_op_assign_8(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_142432f90

// @f4 0x142433230
// Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>::`scalar deleting destructor'
namespace f4m_142433240 {
extern "C" void op_delete(void* ptr);

struct Cls_142433240 {
    void* ptr;
};

extern "C" Cls_142433240* Scaleform_Ptr_scalar_deleting_destructor(Cls_142433240* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(static_cast<uint8_t*>(p) + 0x10);
        void (*fn)(void*) = reinterpret_cast<void (*)(void*)>(vtbl[2]);
        fn(static_cast<uint8_t*>(p) + 0x10);
    }
    if (flags & 1) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_142433240

// @f4 0x142433270
// Scaleform::RefCountBase<Scaleform::Render::FontCacheHandleManager,75>::`scalar deleting destructor'
namespace f4m_142433280 {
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
}   // namespace f4m_142433280

// @f4 0x1424332b0
// Scaleform::RefCountBase<Scaleform::Render::GlyphCache,2>::`scalar deleting destructor'
namespace f4m_1424332c0 {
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
}   // namespace f4m_1424332c0

// @f4 0x1424332f0
// Scaleform::RefCountBaseNTS<Scaleform::Render::GlyphRaster,75>::`scalar deleting destructor'
namespace f4m_142433300 {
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
}   // namespace f4m_142433300

// @f4 0x142433330
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl,75>::`scalar deleting destructor'
namespace f4m_142433340 {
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

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountNTSImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142433340

// @f4 0x142433370
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::`scalar deleting destructor'
namespace f4m_142433380 {
extern "C" void Scaleform_ArrayDataBase_dtor(void* self);
extern "C" void Scaleform_ArrayDataBase_dtor_2(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls_142433380 {
    uint8_t unk00[0x30];
    uint64_t unk30;
    uint8_t unk38[0x10];
    uint64_t unk48;
};

extern "C" Cls_142433380* Render_ShapeDataPacked_scalar_deleting_destructor(Cls_142433380* self, uint32_t flags)
{
    Scaleform_ArrayDataBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x48);
    Scaleform_ArrayDataBase_dtor_2(reinterpret_cast<uint8_t*>(self) + 0x30);
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1) {
        void* obj = Scaleform_Memory_pGlobalHeap;
        void** vtable = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(obj, self);
    }
    return self;
}
}   // namespace f4m_142433380

// @f4 0x1424333c0
// Scaleform::Render::CacheBase::`scalar deleting destructor'
namespace f4m_1424333d0 {
void op_delete(void *object);

extern void *DAT_142f1ae90;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Render_CacheBase_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142f1ae90;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1424333d0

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

// @f4 0x142433420
// Scaleform::Render::FontCacheHandleManager::`scalar deleting destructor'
namespace f4m_142433430 {
extern "C" void* DAT_142f1b1f8;
extern "C" void Render_FontCacheHandleManager_DestroyAllFonts(void* self);
extern "C" void Scaleform_Lock_dtor(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls_142433430 {
    void* vtable;
    uint64_t unk08;
    uint8_t unk10[0x10];
};

extern "C" Cls_142433430* Render_FontCacheHandleManager_scalar_deleting_destructor(Cls_142433430* self, uint32_t flags)
{
    self->vtable = &DAT_142f1b1f8;
    Render_FontCacheHandleManager_DestroyAllFonts(self);
    Scaleform_Lock_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFn)(void*, void*);
        FreeFn fn = reinterpret_cast<FreeFn>(vtbl[0x60 / 8]);
        fn(mgr, self);
    }
    return self;
}
}   // namespace f4m_142433430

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

// @f4 0x1424334c0
// Scaleform::Render::GlyphCacheConfig::`scalar deleting destructor'
namespace f4m_1424334d0 {
extern void* DAT_142f1b020[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Render_GlyphCacheConfig_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1b020;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1424334d0

// @f4 0x1424334f0
// Scaleform::Render::GlyphEvictNotifier::`scalar deleting destructor'
namespace f4m_142433500 {
extern void* DAT_142f1b000[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Render_GlyphEvictNotifier_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1b000;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142433500

// @f4 0x142433520
// Scaleform::Render::GlyphRaster::`scalar deleting destructor'
namespace f4m_142433530 {
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void* self);

struct Cls_142433530 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" Cls_142433530* Render_GlyphRaster_scalar_deleting_destructor(Cls_142433530* self, uint32_t flags)
{
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void** vt = *reinterpret_cast<void***>(mgr);
    typedef void (*Fn60)(void*, void*);
    reinterpret_cast<Fn60>(vt[0xc])(mgr, self->unk10);
    Scaleform_RefCountNTSImplCore_dtor(self);
    if (flags & 1) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        void** vt2 = *reinterpret_cast<void***>(mgr2);
        reinterpret_cast<Fn60>(vt2[0xc])(mgr2, self);
    }
    return self;
}
}   // namespace f4m_142433530

// @f4 0x142433570
// Scaleform::Render::GlyphShape::`scalar deleting destructor'
namespace f4m_142433580 {
// The engine-wide block allocator interface.
class BlockAllocator {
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
    virtual void Free(void* memory);
};

extern BlockAllocator* Scaleform_Memory_pGlobalHeap;

struct PooledNode {
    uint8_t unk00[0x30];
    uint8_t children[0x18];
    uint8_t links[0x18];
    void* buffer;
};

void Scaleform_ArrayDataBase_dtor(void* links);
void Scaleform_ArrayDataBase_dtor_2(void* children);
void Scaleform_RefCountImplCore_dtor(PooledNode* node);

// The node's deleting destructor: frees its buffer, destroys its members and base, and frees the node when asked.
PooledNode* Render_GlyphShape_scalar_deleting_destructor(PooledNode* node, uint32_t flags) {
    Scaleform_Memory_pGlobalHeap->Free(node->buffer);
    Scaleform_ArrayDataBase_dtor(node->links);
    Scaleform_ArrayDataBase_dtor_2(node->children);
    Scaleform_RefCountImplCore_dtor(node);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(node);
    }
    return node;
}
}   // namespace f4m_142433580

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

// @f4 0x142433610
// Scaleform::Render::StrokeScaler::`scalar deleting destructor'
namespace f4m_142433620 {
extern void* DAT_142eeade0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Render_StrokeScaler_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeade0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142433620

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

// @f4 0x142433680
// Scaleform::Render::StrokeScaler::AddVertex   render_stroker.h:277
namespace f4m_142433690 {
class FUN_142433690_Child
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();    virtual void SetSize(float x, float y); // 0x20
};

// Reasoned: stores the size (0x18) and passes it, scaled (0x10), to the child (0x08).
struct FUN_142433690_Object
{
    void Render_StrokeScaler_AddVertex(float x, float y);

    uint64_t             unk00;
    FUN_142433690_Child* child;  // 0x08
    float                scaleX; // 0x10
    float                scaleY; // 0x14
    float                x;      // 0x18
    float                y;      // 0x1c
};

void FUN_142433690_Object::Render_StrokeScaler_AddVertex(float newX, float newY)
{
    x = newX;
    y = newY;
    child->SetSize(newX * scaleX, newY * scaleY);
}
}   // namespace f4m_142433690

// @f4 0x1424336b0
// Scaleform::Render::TextureUpdatePacker::Allocate   render_glyphcache.h:208
namespace f4m_1424336c0 {
struct Cls_1424336c0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" bool Render_TextureUpdatePacker_Allocate(Cls_1424336c0* self, uint32_t a2, uint32_t a3, uint32_t* a4, uint32_t* a5)
{
    uint32_t ecx = self->unk08;
    if (ecx + a2 <= self->unk00) {
        uint32_t r10d = self->unk0c + a3;
        if (r10d <= self->unk04) {
            *a4 = ecx;
            *a5 = self->unk0c;
            self->unk08 += a2;
            if (a3 > self->unk10) {
                self->unk10 = a3;
            }
            return true;
        }
    }
    self->unk0c += self->unk10;
    uint32_t eax = self->unk0c;
    if (eax + a3 <= self->unk04) {
        *a4 = 0;
        *a5 = self->unk0c;
        self->unk08 = a2;
        self->unk10 = a3;
        return true;
    }
    return false;
}
}   // namespace f4m_1424336c0

// @f4 0x1424337b0
// Scaleform::Render::GlyphCache::EvictNotifier::ApplyInUseList   render_glyphcache.h:258
namespace f4m_1424337c0 {
class PinnedArrayAllocator;
void Render_GlyphCache_ApplyInUseList(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void GlyphCache_EvictNotifier_ApplyInUseList();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::GlyphCache_EvictNotifier_ApplyInUseList()
{
    Render_GlyphCache_ApplyInUseList(allocator);
}
}   // namespace f4m_1424337c0

// @f4 0x1424337c0
// Scaleform::Render::GlyphCache::ApplyInUseList   render_glyphcache.cpp:792
namespace f4m_1424337d0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp, GlyphCache::ApplyInUseList (line 791)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_List.h (ListNode, List), Src/Render/Render_TextMeshProvider.h (flags)
// src: PC_PDB_2019 0x1424337d0
namespace Scaleform {

typedef size_t UPInt;

template <class T>
class ListNode
{
public:
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
    void InsertNodeBefore(T* p)
    {
        p->pNext          = pNext->pPrev; // this
        p->pPrev          = pPrev;
        pPrev->pNext      = p;
        pPrev             = p;
    }
};

template <class T, class B = T>
class List
{
public:
    typedef T ValueType;
    List()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
    void Clear()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
    ValueType* GetFirst() { return (ValueType*)Root.pNext; }
    bool IsNull(const ValueType* p) const { return p == (const T*)(const B*)&Root; }
    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
    }

    ListNode<B> Root;
};

namespace Render {

class MeshProvider
{
public:
    virtual ~MeshProvider();
};

class TextMeshProvider : public MeshProvider, public ListNode<TextMeshProvider>
{
public:
    enum BatchFlags
    {
        BF_InUseList = 0x0002,
        BF_InPinList = 0x0004
    };

    void SetInUseList(bool f) { if (f) Flags |= BF_InUseList; else Flags &= ~BF_InUseList; }
    void SetInPinList(bool f) { if (f) Flags |= BF_InPinList; else Flags &= ~BF_InPinList; }
    bool IsInUseList() const  { return (Flags & (BF_InUseList | BF_InPinList)) == BF_InUseList; }
    bool IsInUse() const;
    void PinSlots();

    unsigned char pad18[8];
    unsigned      Flags;
};

class GlyphCache
{
public:
    void ApplyInUseList();

    unsigned char                         pad00[0x1240];
    List<TextMeshProvider>                TextInUse;
    List<TextMeshProvider>                TextInPin;
};

void GlyphCache::ApplyInUseList()
{
    TextMeshProvider* tm = TextInUse.GetFirst();
    while (!TextInUse.IsNull(tm))
    {
        TextMeshProvider* next = tm->pNext;
        tm->SetInUseList(false);
        tm->PinSlots();
        TextInPin.PushBack(tm);
        tm->SetInPinList(true);
        tm = next;
    }
    TextInUse.Clear();
}

}
}
}   // namespace f4m_1424337d0

// @f4 0x142433880
// Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::AllocatorL   sf_hash.h:414
namespace f4m_142433890 {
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
}   // namespace f4m_142433890

// @f4 0x1424339a0
// Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::AllocatorL   sf_hash.h:236
namespace f4m_1424339b0 {
class ObjectBase_1424339b0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Object_1424339b0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    ObjectBase_1424339b0 unk10;      
};

struct Slot_1424339b0
{
    int64_t key;                     
    uint64_t unk08;                  
    Object_1424339b0* obj;           
};

struct Table_1424339b0
{
    uint64_t unk00;                  
    uint64_t lastIndex;              
    Slot_1424339b0 slots[1];         
};

class MemoryManager_1424339b0
{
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

class HandleManager_1424339b0;

extern HandleManager_1424339b0* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_Clear(Table_1424339b0** self)
{
    Table_1424339b0* table = *self;
    if (table)
    {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index)
        {
            Slot_1424339b0& slot = (*self)->slots[index];
            if (slot.key != -2)
            {
                Object_1424339b0* obj = slot.obj;
                if (obj)
                    obj->unk10.unk10();
                slot.key = -2;
            }
        }
        ((MemoryManager_1424339b0*)Scaleform_Memory_pGlobalHeap)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_1424339b0

// @f4 0x142433a30
// Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor>::Clear   sf_hash.h:166
namespace f4m_142433a40 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ChildObject
{
    uint8_t unknown000[0x10];
    VirtualObject virtualObject;
};

struct ObjectHolder
{
    VirtualObject* object;
    uint8_t unknown008[0x8];
    ChildObject* child;
};

void Scaleform_HashsetCachedEntry_Clear(ObjectHolder* holder)
{
    ChildObject* child = holder->child;
    if (child != NULL)
        child->virtualObject.unknown010();
    holder->object = (VirtualObject*)-2;
}
}   // namespace f4m_142433a40

// @f4 0x142433ab0
// Scaleform::Ptr<Scaleform::Render::FontCacheHandleManager>::Clear   sf_refcount.h:521
namespace f4m_142433ac0 {
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
}

void Scaleform_Ptr_Clear(void** param) {
    void* sub_ptr = *param;
    if (sub_ptr != nullptr) {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    *param = nullptr;
}
}   // namespace f4m_142433ac0

// @f4 0x142433ae0
// Scaleform::Render::StrokeScaler::Clear   render_stroker.h:273
namespace f4m_142433af0 {
// Does nothing (an empty override or callback).
void Render_StrokeScaler_Clear()
{
}
}   // namespace f4m_142433af0

// @f4 0x142433af0
// Scaleform::Render::TextureUpdatePacker::Clear   render_glyphcache.h:201
namespace f4m_142433b00 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields8And10(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
}
}   // namespace f4m_142433b00

// @f4 0x142433b00
// Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect,6,16,Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect,2> >::ClearAndRelease   sf_arraypaged.h:155
namespace f4m_142433b10 {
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
}   // namespace f4m_142433b10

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

// @f4 0x142433c10
// Scaleform::Render::StrokeScaler::ClosePath   render_stroker.h:282
namespace f4m_142433c20 {
// Does nothing (an empty override or callback).
void Render_StrokeScaler_ClosePath()
{
}
}   // namespace f4m_142433c20

// @f4 0x142433c20
// Scaleform::ConstructorPOD<float>::Construct   sf_allocator.h:270
namespace f4m_142433c30 {
// Pair of same-shaped records this copy moves between.
struct WordRecord {
    uint32_t value;  // 0x00
};

void Scaleform_ConstructorPOD_Construct(WordRecord* target, const WordRecord* source)
{
    target->value = source->value;
}
}   // namespace f4m_142433c30

// @f4 0x142433c30
// Scaleform::ConstructorPOD<Scaleform::Render::GlyphCache::UpdateRect>::Construct   sf_allocator.h:270
namespace f4m_142433c40 {
struct DataBlock7
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
};

extern "C" void Scaleform_ConstructorPOD_Construct_2(DataBlock7* dest, DataBlock7* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;
    dest->field18 = src->field18;
}
}   // namespace f4m_142433c40

// @f4 0x142433c60
// Scaleform::ConstructorPOD<float>::ConstructArray   sf_allocator.h:281
namespace f4m_142433c70 {
// Does nothing (an empty override or callback).
void Scaleform_ConstructorPOD_ConstructArray()
{
}
}   // namespace f4m_142433c70

// @f4 0x142433c70
// Scaleform::ConstructorPOD<Scaleform::Render::Texture::UpdateDesc>::ConstructArray   sf_allocator.h:281
namespace f4m_142433c80 {
// Does nothing (an empty override or callback).
void Scaleform_ConstructorPOD_ConstructArray_2()
{
}
}   // namespace f4m_142433c80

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

// @f4 0x142434aa0
// Scaleform::Render::GlyphCache::EvictNotifier::Evict   render_glyphcache.h:257
namespace f4m_142434ab0 {
extern void Render_TextMeshProvider_OnEvictSlots(void* value);

void GlyphCache_EvictNotifier_Evict(void*, void* value)
{
    Render_TextMeshProvider_OnEvictSlots(value);
}
}   // namespace f4m_142434ab0

// @f4 0x142434ab0
// Scaleform::Render::GlyphCache::EvictText   render_glyphcache.cpp:784
namespace f4m_142434ac0 {
extern void Render_TextMeshProvider_OnEvictSlots(void* value);

void Render_GlyphCache_EvictText(void*, void* value)
{
    Render_TextMeshProvider_OnEvictSlots(value);
}
}   // namespace f4m_142434ac0

// @f4 0x142434ac0
// Scaleform::Render::GlyphScanlineFilter::Filter   render_glyphcache.h:172
namespace f4m_142434ad0 {
uint32_t Render_GlyphScanlineFilter_Filter(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + arg1) + 0x200);
    *reinterpret_cast<uint8_t*>(arg3) = (*reinterpret_cast<const uint8_t*>(arg3) + static_cast<uint8_t>(static_cast<uint32_t>(value2)));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + arg1) + 0x100);
    *reinterpret_cast<uint8_t*>(arg3 + 0x1) = (*reinterpret_cast<const uint8_t*>(arg3 + 0x1) + static_cast<uint8_t>(static_cast<uint32_t>(value4)));
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + arg1));
    *reinterpret_cast<uint8_t*>(arg3 + 0x2) = (*reinterpret_cast<const uint8_t*>(arg3 + 0x2) + static_cast<uint8_t>(static_cast<uint32_t>(value6)));
    const uint8_t value8 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + arg1) + 0x100);
    *reinterpret_cast<uint8_t*>(arg3 + 0x3) = (*reinterpret_cast<const uint8_t*>(arg3 + 0x3) + static_cast<uint8_t>(static_cast<uint32_t>(value8)));
    const uint8_t value10 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + arg1) + 0x200);
    *reinterpret_cast<uint8_t*>(arg3 + 0x4) = (*reinterpret_cast<const uint8_t*>(arg3 + 0x4) + static_cast<uint8_t>(static_cast<uint32_t>(value10)));
    return static_cast<uint32_t>(value10);
}
}   // namespace f4m_142434ad0

// @f4 0x142434b00
// Scaleform::Render::StrokeScaler::FinalizePath   render_stroker.h:286
namespace f4m_142434b10 {
// Does nothing (an empty override or callback).
void Render_StrokeScaler_FinalizePath()
{
}
}   // namespace f4m_142434b10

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

// @f4 0x142434b90
// Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor>::Free   sf_hash.h:172
namespace f4m_142434ba0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ChildObject
{
    uint8_t unknown000[0x10];
    VirtualObject virtualObject;
};

struct ObjectHolder
{
    VirtualObject* object;
    uint8_t unknown008[0x8];
    ChildObject* child;
};

void Scaleform_HashsetCachedEntry_Free(ObjectHolder* holder)
{
    ChildObject* child = holder->child;
    if (child != NULL)
        child->virtualObject.unknown010();
    holder->object = (VirtualObject*)-2;
}
}   // namespace f4m_142434ba0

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

// @f4 0x142434e20
// Scaleform::Render::GlyphTextureMapper::GetFill   render_glyphcache.h:127
namespace f4m_142434e30 {
struct UnkObject {
    uint64_t unk00;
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
    void* unk70;
};

void* Render_GlyphTextureMapper_GetFill(UnkObject* self) {
    return self->unk70;
}
}   // namespace f4m_142434e30

// @f4 0x142434e30
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::GetFillStyle   render_shapedatapacked.h:443
namespace f4m_142434e40 {
// The two helpers operate on the handle stored in a Slot.  They are bound
// by address in the shared symbol map.
void Scaleform_RefCountImpl_AddRef(void* handle);
void Scaleform_RefCountImpl_Release(void* handle);

// A slot: a 4-byte id followed by an 8-byte handle (16 bytes overall).
struct Slot {
    uint32_t id;
    void* handle;
};

// Container with its slot array pointer at offset 0x30.
struct SlotContainer {
    char reserved[0x30];
    Slot* slots;
};

// Render_ShapeDataPacked_GetFillStyle: copy the 1-based slot `index` of `self` into `out`,
// transferring ownership of the handle.
void Render_ShapeDataPacked_GetFillStyle(SlotContainer* self, uint32_t index, Slot* out) {
    Slot* src = &self->slots[index - 1];
    out->id = src->id;
    if (src->handle)
        Scaleform_RefCountImpl_AddRef(src->handle);
    if (out->handle)
        Scaleform_RefCountImpl_Release(out->handle);
    out->handle = src->handle;
}
}   // namespace f4m_142434e40

// @f4 0x142434e80
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::GetFillStyleCount   render_shapedatapacked.h:432
namespace f4m_142434e90 {
struct Object_142434e90
{
    uint8_t unk00[0x38];
    uint32_t value; // 0x38
};

// Returns the 32-bit field at offset 0x38.
uint32_t Render_ShapeDataPacked_GetFillStyleCount(const Object_142434e90* object)
{
    return object->value;
}
}   // namespace f4m_142434e90

// @f4 0x142434e90
// Scaleform::List<Scaleform::Render::VectorGlyphShape,Scaleform::Render::VectorGlyphShape>::GetFirst   sf_list.h:145
namespace f4m_142434ea0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_List_GetFirst(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142434ea0

// @f4 0x142434ea0
// Scaleform::List<Scaleform::Render::TextMeshProvider,Scaleform::Render::TextMeshProvider>::GetFirst   sf_list.h:145
namespace f4m_142434eb0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_List_GetFirst_2(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142434eb0

// @f4 0x142434eb0
// Scaleform::Render::GlyphParam::GetFontSize   render_glyphparam.h:114
namespace f4m_142434ec0 {
extern "C" float DAT_142c6a45c;

float Render_GlyphParam_GetFontSize(uint8_t* obj)
{
    struct Target {
        uint8_t unk00[0xA];
        uint16_t val;
    };
    Target* target = (Target*)obj;
    float factor = DAT_142c6a45c;
    float fval = (float)target->val;
    return fval * factor;
}
}   // namespace f4m_142434ec0

// @f4 0x142434ed0
// Scaleform::Render::Rasterizer::GetGamma1   render_rasterizer.h:81
namespace f4m_142434ee0 {
// Scaleform::Render::Rasterizer::GetGamma1 // src: PDB 1.10.155
// Returns the rasterizer's Gamma1 correction factor, stored at offset 0x34.
struct Rasterizer {
    unsigned char pad00[0x34]; // fields before Gamma1 are unused here
    float Gamma1;              // src: PDB 1.10.155
};

float Render_Rasterizer_GetGamma1(Rasterizer* rasterizer)
{
    return rasterizer->Gamma1;
}
}   // namespace f4m_142434ee0

// @f4 0x142434ee0
// Scaleform::Render::Rasterizer::GetGamma2   render_rasterizer.h:84
namespace f4m_142434ef0 {
struct Obj {
    char m_pad[0x38];
    float m_value;
};

float Render_Rasterizer_GetGamma2(Obj* self) { return self->m_value; }
}   // namespace f4m_142434ef0

// @f4 0x142434ef0
// Scaleform::Render::VectorGlyphKey::GetHashValue   render_textmeshprovider.h:94
namespace f4m_142434f00 {
struct HashKey_142434f00
{
    uint64_t value;      
    uint16_t unk08;      
    uint8_t unk0a;       
    uint8_t unk0b;       
    uint16_t unk0c;      
    uint16_t unk0e;      
};

uint64_t Render_VectorGlyphKey_GetHashValue(const HashKey_142434f00* key)
{
    uint64_t value = key->value;
    uint64_t hash = key->unk0b;
    hash ^= key->unk0e;
    hash ^= key->unk0c;
    hash ^= key->unk0a;
    hash ^= key->unk08;
    hash ^= value >> 6;
    hash ^= value;
    return hash;
}
}   // namespace f4m_142434f00

// @f4 0x142434f30
// Scaleform::Render::ImgBlurWrapperX::GetHeight   render_glyphcache.cpp:1255
namespace f4m_142434f40 {
struct Record_142434f40
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int Render_ImgBlurWrapperX_GetHeight(const Record_142434f40* record)
{
    return record->unk18;
}
}   // namespace f4m_142434f40

// @f4 0x142434f40
// Scaleform::Render::ImgBlurWrapperY::GetHeight   render_glyphcache.cpp:1280
namespace f4m_142434f50 {
struct Record_142434f50
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int Render_ImgBlurWrapperY_GetHeight(const Record_142434f50* record)
{
    return record->unk14;
}
}   // namespace f4m_142434f50

// @f4 0x142434f50
// Scaleform::Render::GlyphShape::GetHintedSize   render_font.h:75
namespace f4m_142434f60 {
struct Record_142434f60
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
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
};
int Render_GlyphShape_GetHintedSize(const Record_142434f60* record)
{
    return record->unk78;
}
}   // namespace f4m_142434f60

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

// @f4 0x142434f90
// Scaleform::Render::GlyphTextureMapper::GetImage   render_glyphcache.cpp:213
namespace f4m_142434fa0 {
// Reasoned: the object at 0x60, or the fallback at 0x68.
struct FUN_142434fa0_Object
{
    void* Render_GlyphTextureMapper_GetImage() const;

    uint8_t unk00[0x60];
    void*   primary;  // 0x60
    void*   fallback; // 0x68
};

void* FUN_142434fa0_Object::Render_GlyphTextureMapper_GetImage() const
{
    return primary ? primary : fallback;
}
}   // namespace f4m_142434fa0

// @f4 0x142434fa0
// Scaleform::Render::StrokeScaler::GetLastX   render_stroker.h:274
namespace f4m_142434fb0 {
struct Obj {
    char m_pad[0x18];
    float m_value;
};

float Render_StrokeScaler_GetLastX(Obj* self) { return self->m_value; }
}   // namespace f4m_142434fb0

// @f4 0x142434fb0
// Scaleform::Render::StrokeScaler::GetLastY   render_stroker.h:275
namespace f4m_142434fc0 {
struct Obj {
    char m_pad[0x1c];
    float m_value;
};

float Render_StrokeScaler_GetLastY(Obj* self) { return self->m_value; }
}   // namespace f4m_142434fc0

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

// @f4 0x142435000
// Scaleform::Render::StrokeScaler::GetMesh   render_stroker.h:293
namespace f4m_142435010 {
// Does nothing (an empty override or callback).
void Render_StrokeScaler_GetMesh()
{
}
}   // namespace f4m_142435010

// @f4 0x142435010
// Scaleform::Render::StrokeScaler::GetMeshCount   render_stroker.h:290
namespace f4m_142435020 {
// Returns zero.
int Render_StrokeScaler_GetMeshCount() { return 0; }
}   // namespace f4m_142435020

// @f4 0x142435020
// Scaleform::Render::StrokeScaler::GetMeshTriangleCount   render_stroker.h:292
namespace f4m_142435030 {
// Returns zero.
int Render_StrokeScaler_GetMeshTriangleCount() { return 0; }
}   // namespace f4m_142435030

// @f4 0x142435030
// Scaleform::Render::StrokeScaler::GetMeshVertexCount   render_stroker.h:291
namespace f4m_142435040 {
// Stub that always reports zero.
int Render_StrokeScaler_GetMeshVertexCount()
{
    return 0;
}
}   // namespace f4m_142435040

// @f4 0x142435040
// Scaleform::Render::Rasterizer::GetMinX   render_rasterizer.h:113
namespace f4m_142435050 {
struct Obj {
    char m_pad[0x2a8];
    int m_value;
};

int Render_Rasterizer_GetMinX(Obj* self) { return self->m_value; }
}   // namespace f4m_142435050

// @f4 0x142435050
// Scaleform::Render::GlyphFitter::GetNumContours   render_glyphfitter.h:92
namespace f4m_142435060 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* Render_GlyphFitter_GetNumContours(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_142435060

// @f4 0x142435060
// Scaleform::Render::Rasterizer::GetNumScanlines   render_rasterizer.h:117
namespace f4m_142435070 {
struct Value_142435070;

struct Object_142435070
{
    Value_142435070* Render_Rasterizer_GetNumScanlines() const;

    uint8_t          unk000[0x288];
    Value_142435070* value; // 0x288
};

// Returns the value at 0x288.
Value_142435070* Object_142435070::Render_Rasterizer_GetNumScanlines() const
{
    return value;
}
}   // namespace f4m_142435070

// @f4 0x142435070
// Scaleform::Render::GlyphCache::GetNumTextures   render_glyphcache.cpp:327
namespace f4m_142435080 {
struct FUN_142435080_Slot
{
    uint8_t unk00[8];
    bool    used; // +0x08
    uint8_t unk09[0x77];
};

// Reasoned: the number of used slots.
struct FUN_142435080_Pool
{
    uint32_t Render_GlyphCache_GetNumTextures() const;

    uint8_t            unk00[0x80];
    uint32_t           count; // 0x80
    uint8_t            unk84[0xc];
    FUN_142435080_Slot slots[1]; // 0x90
};

uint32_t FUN_142435080_Pool::Render_GlyphCache_GetNumTextures() const
{
    uint32_t used = 0;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slots[i].used)
            ++used;
    }
    return used;
}
}   // namespace f4m_142435080

// @f4 0x1424350a0
// Scaleform::Render::GlyphCache::GetParams   render_glyphcache.h:294
namespace f4m_1424350b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* Render_GlyphCache_GetParams(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1424350b0

// @f4 0x1424350b0
// Scaleform::Render::ImgBlurWrapperX::GetPixel   render_glyphcache.cpp:1256
namespace f4m_1424350c0 {
struct FUN_1424350c0_Context
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" uint8_t Render_ImgBlurWrapperX_GetPixel(FUN_1424350c0_Context* self, uint32_t edx, uint32_t r8d)
{
    uint32_t val10 = self->unk10;
    uint32_t val08 = self->unk08;
    uint32_t val0c = self->unk0c;
    uint64_t base = self->unk00;

    uint32_t eax = val10 + r8d;
    eax = (eax * val08) + val0c;
    eax = eax + edx;

    return static_cast<uint8_t>(*(uint8_t*)(static_cast<uintptr_t>(base) + eax));
}
}   // namespace f4m_1424350c0

// @f4 0x1424350d0
// Scaleform::Render::ImgBlurWrapperY::GetPixel   render_glyphcache.cpp:1281
namespace f4m_1424350e0 {
// A window onto a grid of bytes stored row after row.
struct ByteGrid {
    uint8_t Render_ImgBlurWrapperY_GetPixel(uint32_t row, uint32_t column) const;

    uint8_t* cells;
    uint32_t rowSize;
    uint32_t firstColumn;
    uint32_t firstRow;
};

// Returns the byte at a row and column of the window.
uint8_t ByteGrid::Render_ImgBlurWrapperY_GetPixel(uint32_t row, uint32_t column) const
{
    return cells[(row + firstRow) * rowSize + firstColumn + column];
}
}   // namespace f4m_1424350e0

// @f4 0x1424350f0
// Scaleform::Ptr<Scaleform::Render::GlyphTextureImage>::GetPtr   sf_refcount.h:530
namespace f4m_142435100 {
struct Object_142435100
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_Ptr_GetPtr(const Object_142435100* object)
{
    return object->value;
}
}   // namespace f4m_142435100

// @f4 0x142435100
// Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::ContourType,2,4>::GetSize   render_containers.h:220
namespace f4m_142435110 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_ArrayPaged_GetSize(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142435110

// @f4 0x142435110
// Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect,6,16,Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect,2> >::GetSize   sf_arraypaged.h:317
namespace f4m_142435120 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_ArrayPagedBase_GetSize(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142435120

// @f4 0x142435120
// Scaleform::Render::ArrayUnsafe<short>::GetSize   render_containers.h:531
namespace f4m_142435130 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_ArrayUnsafe_GetSize(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142435130

// @f4 0x142435130
// Scaleform::Render::ArrayUnsafe<Scaleform::Render::Rasterizer::SortedY>::GetSize   render_containers.h:531
namespace f4m_142435140 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_ArrayUnsafe_GetSize_2(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142435140

// @f4 0x142435140
// Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::AllocatorL   sf_hash.h:406
namespace f4m_142435150 {
struct PointerChain {
    PointerChain* next;
};

PointerChain* Scaleform_HashSetBase_GetSize(PointerChain* chain)
{
    if (chain->next == 0)
        return chain->next;
    return chain->next->next;
}
}   // namespace f4m_142435150

// @f4 0x142435150
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::GetStartingPos   render_shapedatapacked.h:457
namespace f4m_142435160 {
struct Record_142435160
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
};
int Render_ShapeDataPacked_GetStartingPos(const Record_142435160* record)
{
    return record->unk28;
}
}   // namespace f4m_142435160

// @f4 0x142435160
// Scaleform::Render::GlyphParam::GetStretch   render_glyphparam.h:118
namespace f4m_142435170 {
extern "C" float DAT_142c57a74;
extern "C" float DAT_142c48d60;

struct Obj_142435170 {
    uint8_t unk00[0xc];
    uint8_t flags;
};

extern "C" float Render_GlyphParam_GetStretch(Obj_142435170* self)
{
    if (self->flags & 0x4) {
        return DAT_142c57a74;
    }
    return DAT_142c48d60;
}
}   // namespace f4m_142435170

// @f4 0x142435180
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::GetStrokeStyle   render_shapedatapacked.h:449
namespace f4m_142435190 {
struct FUN_142435190_Entry
{
    uint8_t data[0x28];
};

void Render_StrokeStyleType_op_assign(void* target, FUN_142435190_Entry* entry);

// Reasoned: hands entry i (1-based; 40-byte entries at 0x48) to the target.
struct FUN_142435190_Table
{
    void Render_ShapeDataPacked_GetStrokeStyle(uint32_t number, void* target);

    uint8_t              unk00[0x48];
    FUN_142435190_Entry* entries; // 0x48
};

void FUN_142435190_Table::Render_ShapeDataPacked_GetStrokeStyle(uint32_t number, void* target)
{
    Render_StrokeStyleType_op_assign(target, &entries[number - 1]);
}
}   // namespace f4m_142435190

// @f4 0x1424351a0
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::GetStrokeStyleCount   render_shapedatapacked.h:437
namespace f4m_1424351b0 {
struct Record_1424351b0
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
};
int Render_ShapeDataPacked_GetStrokeStyleCount(const Record_1424351b0* record)
{
    return record->unk50;
}
}   // namespace f4m_1424351b0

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

// @f4 0x1424351c0
// Scaleform::Render::StrokeScaler::GetTrianglesI16   render_stroker.h:295
namespace f4m_1424351d0 {
// Does nothing (an empty override or callback).
void Render_StrokeScaler_GetTrianglesI16()
{
}
}   // namespace f4m_1424351d0

// @f4 0x1424351d0
// Scaleform::Render::GlyphFitter::GetUnitsPerPixelY   render_glyphfitter.h:90
namespace f4m_1424351e0 {
struct Obj {
    char m_pad_0x0[0x108];
    int m_value;
};

int Render_GlyphFitter_GetUnitsPerPixelY(Obj* self) { return self->m_value; }
}   // namespace f4m_1424351e0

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

// @f4 0x142435240
// Scaleform::Render::StrokeScaler::GetVertexCount   render_stroker.h:289
namespace f4m_142435250 {
// Reports that no special handling is requested.
int Render_StrokeScaler_GetVertexCount()
{
    return 0;
}
}   // namespace f4m_142435250

// @f4 0x142435250
// Scaleform::Render::StrokeScaler::GetVertices   render_stroker.h:294
namespace f4m_142435260 {
int Render_StrokeScaler_GetVertices()
{
    return 0;
}
}   // namespace f4m_142435260

// @f4 0x142435260
// Scaleform::Render::ImgBlurWrapperX::GetWidth   render_glyphcache.cpp:1254
namespace f4m_142435270 {
struct Record_142435270
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int Render_ImgBlurWrapperX_GetWidth(const Record_142435270* record)
{
    return record->unk14;
}
}   // namespace f4m_142435270

// @f4 0x142435270
// Scaleform::Render::ImgBlurWrapperY::GetWidth   render_glyphcache.cpp:1279
namespace f4m_142435280 {
struct Object_142435280
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t Render_ImgBlurWrapperY_GetWidth(const Object_142435280* object)
{
    return object->value;
}
}   // namespace f4m_142435280

// @f4 0x142435280
// Scaleform::Render::GlyphCache::GlyphFits   render_glyphcache.cpp:1598
namespace f4m_142435290 {
struct Obj_FUN_142435290
{
    char pad0[0x3c];
    float scale;        // 0x3c
    char pad40[0x84 - 0x40];
    uint32_t count;     // 0x84

    bool Render_GlyphCache_GlyphFits(uint32_t value);
};

bool Obj_FUN_142435290::Render_GlyphCache_GlyphFits(uint32_t value)
{
    return (float)value < (float)count * scale;
}
}   // namespace f4m_142435290

// @f4 0x1424352b0
// Scaleform::Render::Font::HasNativeHinting   render_font.h:307
namespace f4m_1424352c0 {
struct Object_1424352c0
{
    uint32_t Render_Font_HasNativeHinting() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 5; // 0x1C
    uint32_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t Object_1424352c0::Render_Font_HasNativeHinting() const
{
    return flag;
}
}   // namespace f4m_1424352c0

// @f4 0x1424352c0
// Scaleform::Render::GlyphCache::Initialize   render_glyphcache.cpp:424
namespace f4m_1424352d0 {
class DispatchInterface1424352d0_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t Render_GlyphCache_initialize(uint64_t);

uint64_t Render_GlyphCache_Initialize(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = arg3;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1424352d0_17*>(arg2)->Invoke();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    return Render_GlyphCache_initialize(arg1);
}
}   // namespace f4m_1424352d0

// @f4 0x142435340
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::IsEmpty   render_shapedatapacked.h:426
namespace f4m_142435350 {
struct FUN_142435350_Buffer
{
    uint64_t unk00;
    uint64_t size; // 0x08
};

// Reasoned: whether there is no buffer (0x10) or it holds no more than the position (0x28).
struct FUN_142435350_Reader
{
    bool Render_ShapeDataPacked_IsEmpty() const;

    uint8_t               unk00[0x10];
    FUN_142435350_Buffer* buffer; // 0x10
    uint8_t               unk18[0x10];
    uint32_t              position; // 0x28
};

bool FUN_142435350_Reader::Render_ShapeDataPacked_IsEmpty() const
{
    if (!buffer || buffer->size <= position)
        return true;
    return false;
}
}   // namespace f4m_142435350

// @f4 0x142435360
// Scaleform::Render::GlyphShape::IsEmpty   render_font.h:72
namespace f4m_142435370 {
struct Object_142435370
{
    bool Render_GlyphShape_IsEmpty() const;

    uint8_t unk00[0x68];
    void* value; // 0x68
};

// Compares the field with zero.
bool Object_142435370::Render_GlyphShape_IsEmpty() const
{
    return value == NULL;
}
}   // namespace f4m_142435370

// @f4 0x142435370
// Scaleform::Render::MeshKeySet::IsEmpty   render_meshkey.h:219
namespace f4m_142435380 {
// Head of a doubly linked list of meshes.
struct ListLink
{
    ListLink* prev;
    ListLink* next;
};

// The meshes belonging to one glyph key set.
struct MeshKeySet
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    ListLink meshes;
};

// True when no mesh is attached to the list.
bool Render_MeshKeySet_IsEmpty(MeshKeySet* keySet)
{
    ListLink* root = &keySet->meshes;
    return root->next == root;
}
}   // namespace f4m_142435380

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

// @f4 0x1424353c0
// Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor>::IsEndOfChain   sf_hash.h:158
namespace f4m_1424353d0 {
bool Scaleform_HashsetCachedEntry_IsEndOfChain(const uint64_t* self)
{
    return *self == 0xffffffffffffffffULL;
}
}   // namespace f4m_1424353d0

// @f4 0x1424353d0
// Scaleform::Render::TextMeshProvider::IsInUse   render_textmeshprovider.h:387
namespace f4m_1424353e0 {
extern "C" {
    int32_t Render_TextMeshProvider_GetMeshUseStatus(void* param_rcx);
}

bool Render_TextMeshProvider_IsInUse(void* param_rcx)
{
    int32_t result = Render_TextMeshProvider_GetMeshUseStatus(param_rcx);

    return (result >= 4);
}
}   // namespace f4m_1424353e0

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

// @f4 0x142435550
// Scaleform::Render::GlyphCache::MergeCacheSlots   render_glyphcache.cpp:443
namespace f4m_142435560 {
struct Object;

struct Object
{
    uint8_t pad0[0x1098];
    unsigned char m1098; // +0x1098
};

void Render_GlyphQueue_MergeEmptySlots(void*);

void Render_GlyphCache_MergeCacheSlots(Object* apArg1)
{
    Render_GlyphQueue_MergeEmptySlots(&apArg1->m1098);
}
}   // namespace f4m_142435560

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

// @f4 0x1424355b0
// Scaleform::Render::GlyphCache::OnEndFrame   render_glyphcache.cpp:449
namespace f4m_1424355c0 {
// Does nothing (an empty override or callback).
void Render_GlyphCache_OnEndFrame()
{
}
}   // namespace f4m_1424355c0

// @f4 0x1424355c0
// Scaleform::Render::GlyphCache::PrintMemStats   render_glyphcache.cpp:322
namespace f4m_1424355d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1098];
    unsigned char m1098; // +0x1098
};

void Render_GlyphQueue_PrintMemStats(void*);

void Render_GlyphCache_PrintMemStats(Object* apArg1)
{
    Render_GlyphQueue_PrintMemStats(&apArg1->m1098);
}
}   // namespace f4m_1424355d0

// @f4 0x1424355d0
// Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect,6,16,Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect,2> >::PushBack   sf_arraypaged.h:181
namespace f4m_1424355e0 {
struct RecordEntry_1424355e0 {
    uint32_t unk00;  
    uint32_t unk04;  
    uint32_t unk08;  
    uint32_t unk0c;  
    uint32_t unk10;  
    uint32_t unk14;  
    uint32_t unk18;  
};

struct RecordBlock_1424355e0 {
    RecordEntry_1424355e0 entries[64];  
};

struct RecordBuffer_1424355e0 {
    uint64_t unk00;                      
    uint64_t count;                      
    uint64_t blockCapacity;              
    uint64_t unk18;                      
    RecordBlock_1424355e0** blocks;      
};

extern "C" void Scaleform_ArrayPagedBase_allocatePage(RecordBuffer_1424355e0* buffer, uint64_t blockIndex);

void Scaleform_ArrayPagedBase_PushBack(RecordBuffer_1424355e0* buffer, const RecordEntry_1424355e0* value)
{
    uint64_t blockIndex = buffer->count >> 6;
    if (blockIndex >= buffer->blockCapacity)
        Scaleform_ArrayPagedBase_allocatePage(buffer, blockIndex);

    RecordBlock_1424355e0* block = buffer->blocks[blockIndex];
    RecordEntry_1424355e0* slot = &block->entries[buffer->count & 0x3f];
    *slot = *value;
    buffer->count++;
}
}   // namespace f4m_1424355e0

// @f4 0x142435690
// Scaleform::Render::GlyphCache::RasterizeGlyph   render_glyphcache.cpp:1726
namespace f4m_1424356a0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1424356a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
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
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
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
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    void Resize(UPInt newSize);
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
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
class LinearHeap
{
    struct PageType
    {
    };
private:
    MemoryHeap*     pHeap;
    UPInt           Granularity;
    PageType*       pPagePool;
    PageType*       pLastPage;
    UPInt           MaxPages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T> class ArrayUnsafe
{
public:
    UPInt GetSize() const
    {
        return Size;
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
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
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
    enum FlagsType
    {
        OptRead    = 0x0001,
        AutoFit    = 0x0002,
        Stretch    = 0x0004,
        FauxBold   = 0x0008,
        FauxItalic = 0x0010,
        KnockOut   = 0x0020,
        HideObject = 0x0040,
        FineBlur   = 0x0080,
        BitmapFont = 0x0100,
        UseRaster  = 0x0200,
        ForceVector = 0x0400,
        OutlineMask= 0xF000
    };
    float    GetFontSize()     const { return float(FontSize) / 16.0f; }
    bool     IsAutoFit()       const { return (Flags & AutoFit) != 0; }
    float    GetStretch()      const { return (Flags & Stretch) ? 2.5f : 1.0f; }
};
struct TextFieldParam
{
    GlyphParam  TextParam;
    GlyphParam  ShadowParam;
    UInt32      ShadowColor;
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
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
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform { namespace Render {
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
class GlyphCache;
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
    friend class FontCacheHandleManager;
public:
    inline UInt16 GetLowerCaseTop(GlyphCache* log)
    {
        if (LowerCaseTop == 0)
            calcLowerUpperTop(log);
        return (LowerCaseTop <= 0) ? 0 : LowerCaseTop;
    }
    inline UInt16 GetUpperCaseTop(GlyphCache* log)
    {
        if (UpperCaseTop == 0)
            calcLowerUpperTop(log);
        return (UpperCaseTop <= 0) ? 0 : UpperCaseTop;
    }
protected:
    void   calcLowerUpperTop(GlyphCache* log);
    float    Ascent;
    float    Descent;
    float    Leading;
    unsigned Flags;
    SInt16   LowerCaseTop, UpperCaseTop;
};
}}
namespace Scaleform { namespace Render {
struct VertexBasic
{
};
struct PathBasic
{
};
class TessBase
{
public:
    virtual ~TessBase() ;
};
class VertexPath : public TessBase
{
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphNode;
struct VectorGlyphShape : public MeshProvider_KeySupport, public ListNode<VectorGlyphShape>
{
    struct PtrHashFunctor
    {
    };
};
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
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphRect
{
    UInt16 x,y,w,h;
};
struct GlyphBand;
class GlyphEvictNotifier
{
public:
    virtual ~GlyphEvictNotifier() ;
};
struct TextNotifier : public ListNode<TextNotifier>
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
struct GlyphNode
{
    GlyphParam     Param;
    GlyphSlot*     pSlot;
    GlyphNode*     pNext;
    GlyphNode*     pNex2;
    GlyphRect      mRect;
    Point<SInt16>  Origin;
    float          Scale;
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
    unsigned                                    MinSlotSpace;
    unsigned                                    FirstTexture;
    unsigned                                    NumTextures;
    unsigned                                    TextureWidth;
    unsigned                                    TextureHeight;
    unsigned                                    MaxSlotHeight;
    unsigned                                    NumBandsInTexture;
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
    bool     UseAutoFit;
};
class GlyphCacheConfig
{
public:
    virtual ~GlyphCacheConfig() ;
};
}}
namespace Scaleform { namespace Render {
    class GlyphFitter : public TessBase
{
    enum DirType
    {
        DirCW  = 1,
        DirCCW = 2
    };
public:
    struct VertexType
    {
    };
    struct ContourType
    {
    };
private:
    int                             NominalFontHeight;
    LinearHeap                      LHeap;
    ArrayPaged<ContourType, 2, 4>   Contours;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayUnsafe<UByte>              Events;
    ArrayPaged<VertexType, 4, 16>   LerpPairs;
    ArrayUnsafe<SInt16>             LerpRampX;
    ArrayUnsafe<SInt16>             LerpRampY;
    SInt16                          MinX;
    SInt16                          MinY;
    SInt16                          MaxX;
    DirType                         Direction;
    int                             UnitsPerPixelX;
    int                             UnitsPerPixelY;
    int                             SnappedHeight;
    float                           StartX;
    float                           LastXf;
    float                           LastYf;
};
}}
namespace Scaleform { namespace Render {
class Rasterizer : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd
    };
    void            SetGamma1(float g);
    float           GetGamma1() const            { return Gamma1; }
    virtual void        Clear();
    int         GetMinX() const { return MinX; }
    int         GetMinY() const { return MinY; }
    int         GetMaxX() const { return MaxX; }
    int         GetMaxY() const { return MaxY; }
    UPInt       GetNumScanlines() const { return SortedYs.GetSize(); }
    bool SortCells();
    void SweepScanline(unsigned scanline, unsigned char* raster,
                       unsigned numChannels = 1, int gammaIdx = 0) const;
private:
    struct Cell
    {
        int x, y, Cover, Area;
    };
    struct SortedY
    {
    };
    LinearHeap                  LHeap;
    FillRuleType                FillRule;
    float                       Gamma1;
    float                       Gamma2;
    UByte                       GammaLut[2][256];
    ArrayPaged<Cell, 4, 16>     Cells;
    ArrayUnsafe<Cell*>          SortedCells;
    ArrayUnsafe<SortedY>        SortedYs;
    Cell                        CurrCell;
    int                         MinX;
    int                         MinY;
    int                         MaxX;
    int                         MaxY;
    int                         StartX;
    int                         StartY;
    int                         LastX;
    float                       LastXf;
    float                       LastYf;
};
}}
namespace Scaleform { namespace Render {
struct StrokeVertex
{
};
class StrokePath
{
public:
    typedef ArrayPaged<StrokeVertex, 4, 16> ContainerType;
private:
    ContainerType Path;
};
class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };
    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };
};
class Stroker : public StrokerTypes, public TessBase
{
private:
    LinearHeap*     pHeap;
    StrokePath      Path;
    CoordType       Width;
    LineJoinType    LineJoin;
    LineCapType     StartLineCap;
    LineCapType     EndLineCap;
    CoordType       MiterLimit;
    CoordType       CurveTolerance;
    CoordType       IntersectionEpsilon;
};
}}
namespace Scaleform { namespace Render {
class GlyphTextureImage : public TextureImage
{
};
class GlyphTextureMapper
{
private:
    unsigned                Method;
    TextureManager*         pTexMan;
    GlyphCache*             pCache;
    unsigned                TextureId;
    ImageData               Data;
    Ptr<RawImage>           pRawImg;
    Ptr<GlyphTextureImage>  pTexImg;
    Ptr<PrimitiveFill>      pFill;
    bool                    Mapped;
};
class GlyphScanlineFilter
{
private:
    UByte Primary[256];
    UByte Secondary[256];
    UByte Tertiary[256];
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
    };
public:
    enum RasResult
    {
        Res_Success,
        Res_ShapeIsEmpty,
        Res_ShapeNotFound,
        Res_ShapeIsTooBig,
        Res_NoRasterCache,
        Res_CacheFull
    };
    GlyphNode*  RasterizeGlyph(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp);
private:
    struct UpdateRect
    {
    };
    typedef Texture::UpdateDesc UpdateDesc;
    GlyphNode* allocateGlyph(TextMeshProvider* tm, const GlyphParam& gp, unsigned w, unsigned h);
    GlyphNode* getPrerasterizedGlyph(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp);
    void addShapeToRasterizer(const ShapeDataInterface* shape, float scaleX, float scaleY);
    void addShapeAutoFit(const ShapeDataInterface* shape, unsigned nomHeight,
                         int lowerCaseTop, int upperCaseTop,
                         float screenSize, float stretch);
    void filterScanline(UByte* sl, unsigned w) const;
    void cacheFullWarning();
    bool updateTextureGlyph(const GlyphNode* node);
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
    Ptr<PrimitiveFill>      pSolidFill;
    Ptr<PrimitiveFill>      pMaskFill;
    UByte                   FontSizeMap[256];
    RasResult               Result;
    GlyphFitter             Fitter;
    Rasterizer              Ras;
    GlyphScanlineFilter     ScanlineFilter;
    ArrayLH_POD<UByte, SID> RasterData;
    ArrayLH_POD<UByte, SID> RasterDataSrc;
    ArrayLH_POD<UByte, SID> KnockOutCopy;
    unsigned                RasterPitch;
    ArrayLH_POD<UByte, SID> BlurStack;
    ArrayLH_POD<float, SID> BlurSum;
    LinearHeap              LHeap1;
    LinearHeap              LHeap2;
    Stroker                 mStroker;
    VertexPath              TmpPath1;
    VertexPath              TmpPath2;
    unsigned                RasterizationCount;
};
}}
namespace Scaleform { namespace Render {
class FontCacheHandle : public ListNode<FontCacheHandle>, public NewOverrideBase<StatRender_Font_Mem>
{
public:
    FontCacheHandleManager*  pManager;
    Font*                    pFont;
};
}}
namespace Scaleform { namespace Render {
GlyphNode* GlyphCache::RasterizeGlyph(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp)
{
    if (MaxNumTextures == 0)
    {
        Result = Res_NoRasterCache;
        return 0;
    }
    if (data.RasterSize)
    {
        return getPrerasterizedGlyph(data, tm, gp);
    }
    if (data.pShape == 0)
    {
        Result = Res_ShapeNotFound;
        return 0;
    }
    int   lowerCaseTop = 0;
    int   upperCaseTop = 0;
    bool  autoFit = Param.UseAutoFit && gp.IsAutoFit();
    float stretch = gp.GetStretch();
    if (autoFit)
    {
        lowerCaseTop = gp.pFont->pFont->GetLowerCaseTop(this);
        upperCaseTop = gp.pFont->pFont->GetUpperCaseTop(this);
        if (lowerCaseTop == 0 || upperCaseTop == 0)
            autoFit = false;
    }
    float nomHeight = data.NomHeight;
    if (data.HintedNomHeight)
    {
        nomHeight = (float)data.HintedNomHeight;
        autoFit = false;
    }
    float scale = gp.GetFontSize() / nomHeight;
    float y1 = floor(data.GlyphBounds.y1 * scale);
    float y2 =  ceil(data.GlyphBounds.y2 * scale);
    if (y1 >= y2)
        y1 = y2 = 0;
    unsigned h = unsigned(y2 - y1) + 2*SlotPadding;
    if (h >= MaxSlotHeight)
    {
        Result = Res_ShapeIsTooBig;
        return 0;
    }
    GlyphNode* node = 0;
    Ras.Clear();
    if (autoFit)
        addShapeAutoFit(data.pShape, (unsigned)data.NomHeight, lowerCaseTop, upperCaseTop, gp.GetFontSize(), stretch);
    else
        addShapeToRasterizer(data.pShape, scale*stretch, scale);
    int padX = SlotPadding;
    int padY = SlotPadding;
    int imgX1 = 0;
    int imgX2 = 0;
    int imgY1 = 0;
    int imgY2 = 0;
    if (Ras.SortCells())
    {
        imgX1 = Ras.GetMinX() - padX;
        imgX2 = Ras.GetMaxX() + padX;
        imgY1 = Ras.GetMinY() - padY;
        imgY2 = Ras.GetMaxY() + padY;
    }
    unsigned imgW  = imgX2 - imgX1 + 1;
    unsigned imgH  = imgY2 - imgY1 + 1;
    if (imgH > MaxSlotHeight)
        imgH = MaxSlotHeight;
    node = allocateGlyph(tm, gp, imgW, imgH);
    if (node == 0)
    {
        Result = Res_CacheFull;
        cacheFullWarning();
        return 0;
    }
    node->Origin.x = SInt16(imgX1 * 16);
    node->Origin.y = SInt16(imgY1 * 16);
    node->Scale = 1;
    RasterData.Resize(imgW * imgH);
    RasterPitch = imgW;
    memset(&RasterData[0], 0, imgW * imgH);
    if (Ras.GetGamma1() != 1.0f)
        Ras.SetGamma1(1.0f);
    bool filter = imgW >= 5 && stretch > 1;
    unsigned i;
    unsigned numSl = 0;
    for(i = 0; i < Ras.GetNumScanlines() && (padY+i) < imgH; ++i)
    {
        UByte* sl = &RasterData[(padY+i)*RasterPitch];
        Ras.SweepScanline(i, sl+padX, 1, 0);
        if (filter)
            filterScanline(sl, imgW);
        ++numSl;
    }
    updateTextureGlyph(node);
    ++RasterizationCount;
    Ras.Clear();
    return node;
}
}}
}   // namespace f4m_1424356a0

// @f4 0x142435ac0
// Scaleform::Render::GlyphCache::RasterizeShadow   render_glyphcache.cpp:1966
namespace f4m_142435ad0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp, GlyphCache::RasterizeShadow (with knockOut inlined)
// src: PC_PDB_2019 0x142435ad0

extern "C" float ceilf(float);

namespace Scaleform { namespace Render {

typedef unsigned char  UByte;
typedef unsigned char  UInt8;
typedef short          SInt16;
typedef unsigned short UInt16;
typedef size_t         UPInt;

template<class T> struct ArrayLH_POD
{
    T*    Data;
    UPInt Size;
    UPInt Policy;
    void Scaleform_ArrayData_Resize(UPInt newSize);
    ArrayLH_POD& Scaleform_ArrayLH_POD_op_assign(const ArrayLH_POD& a);
    inline UPInt GetSize() const { return Size; }
    inline T& operator[](UPInt i) { return Data[i]; }
    inline const T& operator[](UPInt i) const { return Data[i]; }
    inline void Resize(UPInt newSize) { Scaleform_ArrayData_Resize(newSize); }
    inline void operator=(const ArrayLH_POD& a) { Scaleform_ArrayLH_POD_op_assign(a); }
};

struct ShapeDataInterface;
struct TextMeshProvider;
struct GlyphRaster;

struct GlyphParam
{
    void*  pFont;
    UInt16 GlyphIndex;
    UInt16 FontSize;
    UInt16 Flags;
    UInt16 BlurX;
    UInt16 BlurY;
    UInt16 BlurStrength;
    enum { KnockOut = 0x20 };
    inline float GetFontSize() const { return float(FontSize) / 16.0f; }
    inline bool  IsKnockOut() const { return (Flags & KnockOut) != 0; }
    inline float GetBlurX() const { return float(BlurX) / 16.0f; }
    inline float GetBlurY() const { return float(BlurY) / 16.0f; }
    inline float GetBlurStrength() const { return float(BlurStrength) / 16.0f; }
};

struct GlyphNode
{
    char   pad0[0x38];
    SInt16 OriginX, OriginY;
    float  Scale;
};

struct GlyphRunData
{
    char  pad0[0x70];
    float NomHeight;
    char  pad1[0x90 - 0x74];
    float GlyphBoundsX1, GlyphBoundsY1, GlyphBoundsX2, GlyphBoundsY2;
    char  pad2[0xe0 - 0xa0];
    float    HeightRatio;
    unsigned HintedNomHeight;
    const ShapeDataInterface* pShape;
};

class Rasterizer
{
public:
    virtual ~Rasterizer();
    virtual void Clear();
    char  pad0[0x38 - 8];
    float Gamma2;
    char  pad1[0x288 - 0x3c];
    UPInt NumScanlines;
    char  pad2[0x2a8 - 0x290];
    int   MinX, MinY, MaxX, MaxY;
    bool Render_Rasterizer_SetGamma2(float g);
    void FUN_142452680_unused();
    inline float GetGamma2() const { return Gamma2; }
    int  GetMinX() const { return MinX; }
    int  GetMinY() const { return MinY; }
    int  GetMaxX() const { return MaxX; }
    int  GetMaxY() const { return MaxY; }
    UPInt GetNumScanlines() const { return NumScanlines; }
    bool Render_Rasterizer_SortCells();
    void Render_Rasterizer_SweepScanline(unsigned scanline, unsigned char* raster, unsigned numChannels, int gammaIdx) const;
    inline void SetGamma2(float g) { Render_Rasterizer_SetGamma2(g); }
    inline bool SortCells() { return Render_Rasterizer_SortCells(); }
    inline void SweepScanline(unsigned scanline, unsigned char* raster, unsigned numChannels = 1, int gammaIdx = 0) const
    { Render_Rasterizer_SweepScanline(scanline, raster, numChannels, gammaIdx); }
};

class GlyphCache
{
public:
    char     pad0[0x80];
    unsigned MaxNumTextures;
    unsigned MaxSlotHeight;
    unsigned SlotPadding;
    float    ScaleU, ScaleV;
    float    ShadowQuality;
    char     pad1[0x13b0 - 0x98];
    int      Result;
    char     pad2[0x14d8 - 0x13b4];
    Rasterizer Ras;
    char     pad3[0x1aa8 - 0x14d8 - sizeof(Rasterizer)];
    ArrayLH_POD<UByte> RasterData;
    ArrayLH_POD<UByte> RasterDataSrc;
    ArrayLH_POD<UByte> KnockOutCopy;
    unsigned RasterPitch;
    char     pad4[0x1c90 - 0x1af4];
    unsigned RasterizationCount;
    bool     RasterCacheWarning;

    enum { Res_NoRasterCache = 4, Res_ShapeNotFound = 2, Res_CacheFull = 5 };

    void LogWarning(const char* fmt, ...);
    GlyphNode* Render_GlyphCache_createShadowFromRaster(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp, float screenSize, const GlyphRaster* ras);
    void Render_GlyphCache_addShapeToRasterizer(const ShapeDataInterface* shape, float scaleX, float scaleY);
    GlyphNode* Render_GlyphCache_allocateGlyph(TextMeshProvider* tm, const GlyphParam& gp, unsigned w, unsigned h);
    void Render_GlyphCache_recursiveBlur(UByte* raster, unsigned pitch, unsigned x, unsigned y, unsigned w, unsigned h, float bx, float by);
    void Render_GlyphCache_strengthenImage(UByte* raster, unsigned pitch, unsigned x, unsigned y, unsigned w, unsigned h, float s, int bias);
    bool Render_GlyphCache_updateTextureGlyph(const GlyphNode* node);
    void Render_GlyphCache_LogWarning(const char* fmt);

    inline void cacheFullWarning()
    {
        if (RasterCacheWarning)
        {
            Render_GlyphCache_LogWarning("Warning: Increase raster glyph cache capacity - see GlyphCacheParams");
            RasterCacheWarning = false;
        }
    }
    inline void knockOut(UByte* raster)
    {
        const UInt8* src = &KnockOutCopy[0];
              UInt8* dst = raster;
        for (UPInt i = 0; i < KnockOutCopy.GetSize(); ++i)
        {
            unsigned s = 255 - *src++;
            unsigned d = *dst;
            *dst++ = UInt8((s * d + 255) >> 8);
        }
    }

    GlyphNode* RasterizeShadow(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp, float screenSize, const GlyphRaster* ras);
};

// src: PC_PDB_2019 0x142435ad0
GlyphNode* GlyphCache::RasterizeShadow(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp, float screenSize, const GlyphRaster* ras)
{
    if (MaxNumTextures == 0)
    {
        Result = Res_NoRasterCache;
        return 0;
    }

    GlyphNode* node = 0;
    if (ras)
    {
        node = Render_GlyphCache_createShadowFromRaster(data, tm, gp, screenSize, ras);
        if (node)
            return node;
    }

    if (data.pShape == 0)
    {
        Result = Res_ShapeNotFound;
        return 0;
    }

    float k = gp.GetFontSize() / screenSize;
    float blurX = gp.GetBlurX() * k * data.HeightRatio;
    float blurY = gp.GetBlurY() * k * data.HeightRatio;

    float maxH = float(MaxSlotHeight) * ShadowQuality - float(2*SlotPadding);
    float rasterScale = 1;
    float vectorScale = gp.GetFontSize() / (data.HintedNomHeight ? (float)data.HintedNomHeight : data.NomHeight);

    float y1 = data.GlyphBoundsY1;
    float y2 = data.GlyphBoundsY2;

    if (y1 >= y2)
        y1 = y2 = 0;

    y1 = y1 * vectorScale - blurY;
    y2 = y2 * vectorScale + blurY;
    float h = y2 - y1;

    if (h >= maxH)
    {
        k = maxH / h;
        vectorScale *= k;
        blurX *= k;
        blurY *= k;
        rasterScale = 1/k;
    }

    int intBlurX = int(ceilf(blurX));
    int intBlurY = int(ceilf(blurY));

    Ras.Clear();
    Render_GlyphCache_addShapeToRasterizer(data.pShape, vectorScale, vectorScale);

    int padX = SlotPadding + intBlurX;
    int padY = SlotPadding + intBlurY;

    int imgX1 = 0;
    int imgX2 = 0;
    int imgY1 = 0;
    int imgY2 = 0;

    if (Ras.SortCells())
    {
        imgX1 = Ras.GetMinX() - padX;
        imgX2 = Ras.GetMaxX() + padX;
        imgY1 = Ras.GetMinY() - padY;
        imgY2 = Ras.GetMaxY() + padY;
    }

    unsigned imgW  = imgX2 - imgX1 + 1;
    unsigned imgH  = imgY2 - imgY1 + 1;

    if (imgH > MaxSlotHeight)
        imgH = MaxSlotHeight;

    node = Render_GlyphCache_allocateGlyph(tm, gp, imgW, imgH);
    if (node == 0)
    {
        Result = Res_CacheFull;
        cacheFullWarning();
        return 0;
    }

    node->OriginX = SInt16(imgX1 * 16);
    node->OriginY = SInt16(imgY1 * 16);
    node->Scale = rasterScale;

    RasterData.Resize(imgW * imgH);
    RasterPitch = imgW;

    memset(&RasterData[0], 0, imgW * imgH);
    if (imgW > 1 && imgH > 1)
    {
        float gamma = 1.0f;
        if (gp.BlurX || gp.BlurY)
        {
            gamma = 0.4f;
        }
        if (gamma != Ras.GetGamma2())
            Ras.SetGamma2(gamma);

        unsigned i;
        for(i = 0; i < Ras.GetNumScanlines() && (padY+i) < imgH; ++i)
        {
            UByte* sl = &RasterData[(padY+i)*RasterPitch];
            Ras.SweepScanline(i, sl+padX, 1, 1);
        }

        int bias = 0;
        int imgX = 0;
        int imgY = 0;
        if (gp.IsKnockOut())
            KnockOutCopy = RasterData;

        if (blurX > 0 || blurY > 0)
        {
            Render_GlyphCache_recursiveBlur(&RasterData[0], RasterPitch, imgX, imgY, imgW, imgH, blurX, blurY);
            bias = 8;
        }

        Render_GlyphCache_strengthenImage(&RasterData[0], RasterPitch, imgX, imgY, imgW, imgH,
                      gp.GetBlurStrength(), (gp.GetBlurStrength() <= 1) ? 0 : bias);

        if (gp.IsKnockOut())
            knockOut(&RasterData[0]);
    }

    Render_GlyphCache_updateTextureGlyph(node);
    ++RasterizationCount;
    Ras.Clear();
    return node;
}

}}
}   // namespace f4m_142435ad0

// @f4 0x142436660
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadEdge   render_shapedatapacked.h:475
namespace f4m_142436670 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Render_ShapeDataPackedDecoder_ReadEdge(void*);

void Render_ShapeDataPacked_ReadEdge(Object* apArg1)
{
    Render_ShapeDataPackedDecoder_ReadEdge(&apArg1->m18);
}
}   // namespace f4m_142436670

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

// @f4 0x1424367b0
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadPathInfo   render_shapedatapacked.h:467
namespace f4m_1424367c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Render_ShapeDataPackedDecoder_ReadPathInfo(void*);

void Render_ShapeDataPacked_ReadPathInfo(Object* apArg1)
{
    Render_ShapeDataPackedDecoder_ReadPathInfo(&apArg1->m18);
}
}   // namespace f4m_1424367c0

// @f4 0x1424367c0
// Scaleform::Render::ShapeDataPackedDecoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadPathInfo   render_shapedatapacked.h:93
namespace f4m_1424367d0 {
// src: PC_PDB_2019 0x1424367d0
// Scaleform::Render::ShapeDataPackedDecoder<Scaleform::ArrayLH_POD<unsigned char, 2,
// Scaleform::ArrayDefaultPolicy> >::ReadPathInfo(ShapePosInfo*, float*, unsigned*)
// const, from Scaleform/Render/Render_GlyphCache.cpp.

namespace Scaleform {

typedef size_t        UPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned      UInt32;

// Resize policy of the shape arrays. Only the capacity field is stored.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// Array of plain data with a heap-allocated buffer.
template<class T, int SID = 0, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD
{
public:
    typedef T ValueType;

    UPInt GetSize() const { return Size; }
    T     ValueAt(UPInt index) const { return pData[index]; }

    T*         pData;
    UPInt      Size;
    SizePolicy Policy;
};

namespace Render {

enum ShapePathType
{
    Shape_EndShape = 0,
    Shape_NewPath  = 1,
    Shape_NewLayer = 2
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

struct FillStyleType;
struct StrokeStyleType;

struct PathDataPackerTypes
{
};

// Reads the packed path records out of the shape byte container.
template<class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data) : pData(&data) {}

    char ReadChar(unsigned pos) const
    {
        return (char)pData->ValueAt(pos);
    }

    float ReadFloat(unsigned pos) const
    {
        float v = 0;
        UInt8* p = (UInt8*)&v;
        p[0] = pData->ValueAt(pos+0);
        p[1] = pData->ValueAt(pos+1);
        p[2] = pData->ValueAt(pos+2);
        p[3] = pData->ValueAt(pos+3);
        return v;
    }

    unsigned ReadUInt15(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        if (!(t & 1))
        {
            *v = t >> 1;
            return 1;
        }
        *v = (t >> 1) | (pData->ValueAt(pos+1) << 7);
        return 2;
    }

    unsigned ReadUInt30(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        switch(t & 3)
        {
        case 0:
            *v = t >> 2;
            return 1;

        case 1:
            t  = t >> 2;
            *v = t | (pData->ValueAt(pos+1) << 6);
            return 2;

        case 2:
            t  = t >> 2;
            t  = t | (pData->ValueAt(pos+1) << 6);
            *v = t | (pData->ValueAt(pos+2) << 14);
            return 3;
        }
        t  = t >> 2;
        t  = t | (pData->ValueAt(pos+1) << 6);
        t  = t | (pData->ValueAt(pos+2) << 14);
        *v = t | (pData->ValueAt(pos+3) << 22);
        return 4;
    }

    unsigned ReadSInt30(unsigned pos, int* v) const;

private:
    const ContainerType* pData;
};

// Packed shape data: a byte container plus the multiplier that turns the
// stored integer coordinates into floats.
template<class ContainerType>
class ShapeDataPackedDecoder
{
    enum DataTags
    {
        Tag_EndShape = 0,
        Tag_NewPath  = 1,
        Tag_NewLayer = 2
    };

public:
    ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord,
                               unsigned* styles) const;

private:
    PathDataDecoder<ContainerType> Decoder;
    float                          OneOverMultiplier;
};

//------------------------------------------------------------------------
template<class ContainerType>
ShapePathType ShapeDataPackedDecoder<ContainerType>::ReadPathInfo(
    ShapePosInfo* pos, float* coord, unsigned* styles) const
{
    unsigned tag;
    pos->Pos += Decoder.ReadUInt15(pos->Pos, &tag);
    if (tag != Tag_EndShape)
    {
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[0]);
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[1]);
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[2]);
        pos->Pos += Decoder.ReadSInt30(pos->Pos, &pos->StartX);
        pos->Pos += Decoder.ReadSInt30(pos->Pos, &pos->StartY);

        pos->LastX = pos->StartX;
        pos->LastY = pos->StartY;
        coord[0] = pos->StartX * OneOverMultiplier;
        coord[1] = pos->StartY * OneOverMultiplier;
    }
    return (ShapePathType)tag;
}

template class ShapeDataPackedDecoder<
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >;

}} // Scaleform::Render
}   // namespace f4m_1424367d0

// @f4 0x142436a80
// Scaleform::Render::PathDataDecoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadRawEdge   render_pathdatapacker.h:763
namespace f4m_142436a90 {
extern "C" const unsigned char Render_PathDataDecoder_Sizes[16];

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID, class SizePolicy>
class ArrayLH_POD {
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
    unsigned ReadRawEdge(unsigned pos, unsigned char* data) const;
    const ContainerType* Data;
};

// src: PC_PDB_2019 0x142436a90
template <>
unsigned PathDataDecoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::ReadRawEdge(unsigned pos, unsigned char* data) const
{
    unsigned i;
    data[0] = (*Data)[pos++];
    unsigned nb = Render_PathDataDecoder_Sizes[data[0] & 0xF];
    ++data;
    for (i = 0; i < nb; ++i) {
        *data++ = (*Data)[pos++];
    }
    return nb + 1;
}
}
}
}   // namespace f4m_142436a90

// @f4 0x142436af0
// Scaleform::Render::PathDataDecoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadSInt30   render_pathdatapacker.h:808
namespace f4m_142436b00 {
struct Buf_142436b00 { const signed char* data; };
struct Reader_142436b00 { Buf_142436b00* buf; };

int Render_PathDataDecoder_ReadSInt30(Reader_142436b00* self, uint32_t pos, int* out)
{
    const signed char* d = self->buf->data;
    int value = d[pos];
    int tag = value & 3;
    value >>= 2;
    switch (tag) {
    case 0:
        *out = value;
        return 1;
    case 1:
        *out = (d[pos + 1] << 6) | (value & 0x3f);
        return 2;
    case 2:
        *out = (((d[pos + 2] << 8) | (uint8_t)d[pos + 1]) << 6) | (value & 0x3f);
        return 3;
    default:
        *out = (((((d[pos + 3] << 8) | (uint8_t)d[pos + 2]) << 8) | (uint8_t)d[pos + 1]) << 6) | (value & 0x3f);
        return 4;
    }
}
}   // namespace f4m_142436b00

// @f4 0x142436ba0
// Scaleform::Render::PathDataDecoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadUInt15   render_pathdatapacker.h:733
namespace f4m_142436bb0 {
extern "C" uint32_t Render_PathDataDecoder_ReadUInt15(void* self, uint32_t index, uint32_t* out)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base);
    uint32_t value = data[index];
    if ((value & 1) == 0) {
        *out = value >> 1;
        return 1;
    }
    *out = (static_cast<uint32_t>(data[index + 1]) << 7) | (value >> 1);
    return 2;
}
}   // namespace f4m_142436bb0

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

// @f4 0x142436ca0
// Scaleform::ArrayDataBase<float,Scaleform::AllocatorLH_POD<float,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_142436cb0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x142436cb0
template <>
void ArrayDataBase<float, AllocatorLH_POD<float, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<float, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (float*)Allocator::Realloc(Data, sizeof(float) * newCapacity);
        } else {
            Data = (float*)Allocator::Alloc(pheapAddr, sizeof(float) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142436cb0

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

// @f4 0x142436e00
// Scaleform::ArrayData<float,Scaleform::AllocatorLH_POD<float,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_142436e10 {
extern "C" void Scaleform_ArrayDataBase_Reserve(void* self, void* param_rdx, uint64_t param_r8);

struct FUN_142334dd0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void Scaleform_ArrayData_Resize_2(FUN_142334dd0_Struct* self, uint64_t newSize)
{
    if (newSize < self->unk08)
    {
        if (newSize < (self->unk10 >> 1))
        {
            Scaleform_ArrayDataBase_Reserve(self, self, newSize);
            self->unk08 = newSize;
            return;
        }
    }
    else if (newSize > self->unk10)
    {
        Scaleform_ArrayDataBase_Reserve(self, self, newSize + (newSize >> 2));
        self->unk08 = newSize;
        return;
    }
    self->unk08 = newSize;
}
}   // namespace f4m_142436e10

// @f4 0x142436e80
// Scaleform::ArrayUnsafeBase<Scaleform::Render::Texture::UpdateDesc,Scaleform::AllocatorLH_POD<Scaleform::Render::Texture::UpdateDesc,2> >::Resize   sf_arrayunsafe.h:122
namespace f4m_142436e90 {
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
}   // namespace f4m_142436e90

// @f4 0x142436eb0
// Scaleform::ArrayDataBase<float,Scaleform::AllocatorLH_POD<float,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_142436ec0 {
// Scaleform::ArrayDataBase<float, Scaleform::AllocatorLH_POD<float, 2>,
// Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct  // src: PDB 1.10.155
// Scaleform::ArrayDataBase<...>::Reserve  // src: PDB 1.10.155

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
};

struct FloatArrayData {
    float* Data;
    unsigned __int64 Size;
    ArrayDefaultPolicy Policy;

    void Scaleform_ArrayDataBase_ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);
};

void Scaleform_ArrayDataBase_Reserve(FloatArrayData* pArray, const void* pheapAddr, unsigned __int64 newCapacity);

void FloatArrayData::Scaleform_ArrayDataBase_ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 originalSize = newSize;
    unsigned __int64 reserveSize = newSize;
    if (newSize < Size)
    {
        if (originalSize >= (Policy.Capacity >> 1))
        {
            Size = originalSize;
            return;
        }
    }
    else
    {
        if (originalSize <= Policy.Capacity)
        {
            Size = originalSize;
            return;
        }
        reserveSize += reserveSize >> 2;
    }
    Scaleform_ArrayDataBase_Reserve(this, pheapAddr, reserveSize);
    Size = originalSize;
}
}   // namespace f4m_142436ec0

// @f4 0x142437000
// Scaleform::Render::GlyphCache::SetParams   render_glyphcache.cpp:312
namespace f4m_142437010 {
class DispatchInterface142437010_68 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t Render_GlyphCache_initialize(uint64_t);

uint8_t Render_GlyphCache_SetParams(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value13;
    const uint32_t value15 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value15;
    const uint32_t value17 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value17;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value21;
    const uint32_t value23 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x34) = value23;
    const uint32_t value25 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value25;
    const uint32_t value27 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value27;
    const uint64_t value29 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (value29 == 0) {
        return 1;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142437010_68*>(value29)->Invoke();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return 1;
    }
    Render_GlyphCache_initialize(arg1 - 0x18);
    return 1;
}
}   // namespace f4m_142437010

// @f4 0x142437080
// Scaleform::Render::Matrix2x4<float>::Shearing   render_matrix2x4.h:610
namespace f4m_142437090 {
extern "C" float __cdecl tanf(float);

namespace Scaleform { namespace Render {

template<typename T> class Matrix2x4
{
public:
    T M[2][4];

    Matrix2x4(T m00, T m01, T m02, T m03, T m10, T m11, T m12, T m13)
    {
        M[0][0] = m00; M[0][1] = m01; M[0][2] = m02; M[0][3] = m03;
        M[1][0] = m10; M[1][1] = m11; M[1][2] = m12; M[1][3] = m13;
    }

    static Matrix2x4 Shearing(T sh, T sv);
};

// src: PC_PDB_2019 0x142437090
template<typename T> Matrix2x4<T> Matrix2x4<T>::Shearing(T sh, T sv)
{
    return Matrix2x4<T>(1, tanf(sv), 0, 0, tanf(sh), 1, 0, 0);
}

template Matrix2x4<float> Matrix2x4<float>::Shearing(float, float);

}}
}   // namespace f4m_142437090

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

// @f4 0x1424371f0
// Scaleform::Render::StrokeScaler::StretchTo   render_stroker.h:288
namespace f4m_142437200 {
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)



Arg1* Render_StrokeScaler_StretchTo(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}
}   // namespace f4m_142437200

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

// @f4 0x142437300
// Scaleform::Render::GlyphTextureImage::TextureLost   render_glyphcache.cpp:73
namespace f4m_142437310 {
struct Object;

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned int u40;
};

void Render_Image_releaseTexture();
void Render_GlyphCache_TextureLost(unsigned __int64, unsigned int, unsigned int);

void Render_GlyphTextureImage_TextureLost(Object* apThis, unsigned int auiArg1)
{
	Render_Image_releaseTexture();
	Render_GlyphCache_TextureLost(apThis->u38, apThis->u40, (unsigned int)auiArg1);
}
}   // namespace f4m_142437310

// @f4 0x142437330
// Scaleform::Render::StrokeScaler::Transform   render_stroker.h:287
namespace f4m_142437340 {
// Does nothing (an empty override or callback).
void Render_StrokeScaler_Transform()
{
}
}   // namespace f4m_142437340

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

// @f4 0x142437420
// Scaleform::Render::GlyphTextureMapper::Unmap   render_glyphcache.cpp:162
namespace f4m_142437430 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142437430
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
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap*  __stdcall GetGlobalHeap()                 ;
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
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
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
};
template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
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
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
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
namespace Scaleform { namespace Render {
class TextureManager;
class HAL;
}}
namespace Scaleform { namespace Render {
class RenderTargetData;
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
    virtual bool            Unmap();
    virtual bool            UpdateRenderTargetData(Render::RenderTargetData*, Render::HAL* = 0) ;
    virtual bool            UpdateStagingData(Render::RenderTargetData*) ;
    virtual bool            Update();
};
class ImageUpdate;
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
    virtual bool IsDelegate() const ;
};
class Image : public ImageBase
{
public:
    virtual Image*          CreateSubImage(const ImageRect& rect,
                                           MemoryHeap* pheap = Memory::GetGlobalHeap());
    virtual unsigned        GetUse() const = 0;
    virtual void            SetMatrix(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual void            GetMatrix(Matrix2F* mat) const;
    virtual void            SetMatrixInverse(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual bool            GetMatrixInverse(Matrix2F* mat) const;
    virtual bool            Map(ImageData* pdata, unsigned levelIndex = 0, unsigned levelCount = 0);
    virtual bool            Unmap() ;
    virtual bool    Update();
    virtual bool   Update(ImageUpdate* pupdate);
    virtual Texture*        GetTexture(TextureManager* pmanager);
};
class RawImage : public Image
{
};
class TextureImage : public Image
{
};
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform { namespace Render {
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCacheConfig
{
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
};
}}
namespace Scaleform { namespace Render {
class GlyphTextureImage : public TextureImage
{
};
class GlyphTextureMapper
{
public:
    bool        Unmap();
private:
    bool                    Valid;
    unsigned                Method;
    TextureManager*         pTexMan;
    GlyphCache*             pCache;
    unsigned                TextureId;
    ImageData               Data;
    Ptr<RawImage>           pRawImg;
    Ptr<GlyphTextureImage>  pTexImg;
    Ptr<PrimitiveFill>      pFill;
    bool                    Mapped;
};
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
public:
    enum TextureUpdateMethod
    {
        TU_DirectMap,
        TU_MultipleUpdate,
        TU_WholeImage
    };
};
}}
namespace Scaleform { namespace Render {
bool GlyphTextureMapper::Unmap()
{
    bool ret = false;
    switch(Method)
    {
    case GlyphCache::TU_DirectMap:
        ((void)0);
        if (Mapped)
        {
            ret = pTexImg->Unmap();
            Mapped = false;
        }
        break;
    case GlyphCache::TU_MultipleUpdate:
        ((void)0);
        break;
    case GlyphCache::TU_WholeImage:
        ((void)0);
        if (Mapped)
        {
            ret = pRawImg->Unmap();
            Texture* tex = pRawImg->GetTexture(pTexMan);
            tex->Update();
            Mapped = false;
        }
        break;
    }
    return ret;
}
}}
}   // namespace f4m_142437430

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

// @f4 0x1424375a0
// Scaleform::Render::GlyphCache::EvictNotifier::UpdatePinList   render_glyphcache.h:259
namespace f4m_1424375b0 {
class PinnedArrayAllocator;
void Render_GlyphCache_UpdatePinList(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void GlyphCache_EvictNotifier_UpdatePinList();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::GlyphCache_EvictNotifier_UpdatePinList()
{
    Render_GlyphCache_UpdatePinList(allocator);
}
}   // namespace f4m_1424375b0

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

// @f4 0x142437660
// Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect,6,16,Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect,2> >::acquireDataPtr   sf_arraypaged.h:394
namespace f4m_142437670 {
extern "C" void Scaleform_ArrayPagedBase_allocatePage(void* self, uint64_t index);

struct FUN_142437670_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* Scaleform_ArrayPagedBase_acquireDataPtr(FUN_142437670_Struct* self)
{
    uint64_t index = self->unk08 >> 6;
    if (index >= self->unk10) {
        Scaleform_ArrayPagedBase_allocatePage(self, index);
    }
    uint64_t offset = (self->unk08 & 0x3F) * 0x1C;
    return reinterpret_cast<uint8_t*>(self->unk20[index]) + offset;
}
}   // namespace f4m_142437670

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

// @f4 0x142437ed0
// Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect,6,16,Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect,2> >::allocatePage   sf_arraypaged.h:372
namespace f4m_142437ee0 {
namespace Scaleform {
struct AllocInfo {
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void* Realloc(void* oldPtr, size_t newSize);
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info);
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
template <class T, int SID>
class AllocatorPagedLH_POD {
public:
    static void* Alloc(const void* pheapAddr, size_t size) { AllocInfo info(SID); return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info); }
    static void* Realloc(void* p, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
};

template <class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator {
public:
    enum { PageSize = 1 << PageSh };
    void allocatePage(size_t nb);
    uint64_t pad00;
    size_t Size;       // 08
    size_t NumPages;   // 10
    size_t MaxPages;   // 18
    T** Pages;         // 20
};

namespace Render {
class GlyphCache {
public:
    struct UpdateRect {
        uint32_t m_data[7];
    };
};
}
}

// src: PC_PDB_2019 0x142437ee0
template <>
void Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect, 6, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect, 2> >::allocatePage(size_t nb) {
    typedef Scaleform::Render::GlyphCache::UpdateRect T;
    typedef Scaleform::AllocatorPagedLH_POD<T, 2> Allocator;
    if (nb >= MaxPages) {
        if (Pages)
            Pages = static_cast<T**>(Allocator::Realloc(Pages, (MaxPages + 16) * sizeof(T*)));
        else
            Pages = static_cast<T**>(Allocator::Alloc(this, 16 * sizeof(T*)));
        MaxPages += 16;
    }
    Pages[nb] = static_cast<T*>(Allocator::Alloc(this, PageSize * sizeof(T)));
    NumPages++;
}
}   // namespace f4m_142437ee0

// @f4 0x142437f70
// Scaleform::Render::GlyphCache::cacheFullWarning   render_glyphcache.cpp:2127
namespace f4m_142437f80 {
uint64_t Render_GlyphCache_LogWarning(uint64_t, uint64_t);

extern unsigned char DAT_142f1b200[];

void Render_GlyphCache_cacheFullWarning(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1c94);
    if (value1 == 0) {
        return;
    }
    Render_GlyphCache_LogWarning(arg1, reinterpret_cast<uintptr_t>(DAT_142f1b200));
    *reinterpret_cast<uint8_t*>(arg1 + 0x1c94) = 0;
    return;
}
}   // namespace f4m_142437f80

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

// @f4 0x142438e80
// Scaleform::Render::GlyphCache::createShadowFromRaster   render_glyphcache.cpp:1867
namespace f4m_142438e90 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp, GlyphCache::createShadowFromRaster
// src: PC_PDB_2019 0x142438e90

extern "C" float ceilf(float);

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;
typedef short SInt16;

template<class T> class ArrayLH_POD
{
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;

    void Scaleform_ArrayData_Resize(UPInt newSize);

    UPInt GetSize() const { return Size; }
    void Resize(UPInt newSize) { Scaleform_ArrayData_Resize(newSize); }
    T& operator[](UPInt index) { return Data[index]; }
    const T& operator[](UPInt index) const { return Data[index]; }
    const ArrayLH_POD& operator=(const ArrayLH_POD& a)
    {
        Resize(a.GetSize());
        for (UPInt i = 0; i < Size; i++)
            *(Data + i) = a[i];
        return *this;
    }
};

namespace Render {

struct GlyphParam
{
    void*          pFont;
    unsigned short GlyphIndex;
    unsigned short FontSize;
    unsigned short Flags;
    unsigned short BlurX;
    unsigned short BlurY;
    unsigned short BlurStrength;

    enum { KnockOut = 0x0020 };

    float GetFontSize()     const { return float(FontSize) / 16.0f; }
    bool  IsKnockOut()      const { return (Flags & KnockOut) != 0; }
    float GetBlurX()        const { return float(BlurX) / 16.0f; }
    float GetBlurY()        const { return float(BlurY) / 16.0f; }
    float GetBlurStrength() const { return float(BlurStrength) / 16.0f; }
};

struct Point16 { SInt16 x, y; };

struct GlyphNode
{
    GlyphParam Param;
    void*      pSlot;
    GlyphNode* pNext;
    GlyphNode* pNex2;
    unsigned short mRect[4];
    Point16    Origin;
    float      Scale;
};

struct GlyphRaster
{
    void*                 vtbl;
    int                   RefCount;
    ArrayLH_POD<UByte>    Raster;
    unsigned              Width;
    unsigned              Height;
    int                   OriginX;
    int                   OriginY;
    unsigned              HintedSize;
};

struct GlyphRunData
{
    char  Head[224];
    float HeightRatio;
};

struct TextNotifier;

class TextMeshProvider
{
public:
    void Render_TextMeshProvider_AddNotifier(TextNotifier* n);
    void AddNotifier(TextNotifier* n) { Render_TextMeshProvider_AddNotifier(n); }
};

struct GlyphQueue
{
    GlyphNode*    Render_GlyphQueue_AllocateGlyph(const GlyphParam& gp, unsigned w, unsigned h);
    TextNotifier* Render_GlyphQueue_CreateNotifier(GlyphNode* node, TextMeshProvider* tm);
    GlyphNode*    AllocateGlyph(const GlyphParam& gp, unsigned w, unsigned h) { return Render_GlyphQueue_AllocateGlyph(gp, w, h); }
    TextNotifier* CreateNotifier(GlyphNode* node, TextMeshProvider* tm) { return Render_GlyphQueue_CreateNotifier(node, tm); }
};

enum ResizeImageType { ResizeNone, ResizeRgbToRgb, ResizeRgbaToRgba, ResizeRgbToRgba, ResizeGray };
void ResizeImageBilinear(UByte* pdest, int dw, int dh, int dpitch,
                         const UByte* psrc, int sw, int sh, int spitch, ResizeImageType type);

class GlyphCache
{
public:
    enum RasResult { Res_Success, Res_CacheFull = 5 };

    char     Head0[0x84];
    unsigned MaxSlotHeight;
    unsigned SlotPadding;
    char     Head1[0x94 - 0x8c];
    float    ShadowQuality;
    char     Head2[0x1098 - 0x98];
    GlyphQueue Queue;
    char     Head3[0x13b0 - 0x1098 - sizeof(GlyphQueue)];
    int      Result;
    char     Head4[0x1aa8 - 0x13b4];
    ArrayLH_POD<UByte> RasterData;
    ArrayLH_POD<UByte> RasterDataSrc;
    ArrayLH_POD<UByte> KnockOutCopy;
    unsigned RasterPitch;
    char     Head5[0x1c90 - 0x1af4];
    unsigned RasterizationCount;
    bool     RasterCacheWarning;

    void LogWarning(const char* msg);
    void Render_GlyphCache_LogWarning(const char* msg);
    void recursiveBlur(UByte* img, unsigned imgPitch, unsigned x, unsigned y, unsigned w, unsigned h, float rx, float ry);
    void strengthenImage(UByte* img, unsigned imgPitch, unsigned x, unsigned y, unsigned w, unsigned h, float ratio, int bias);
    bool updateTextureGlyph(const GlyphNode* node);
    void Render_GlyphCache_recursiveBlur(UByte* img, unsigned imgPitch, unsigned x, unsigned y, unsigned w, unsigned h, float rx, float ry);
    void Render_GlyphCache_strengthenImage(UByte* img, unsigned imgPitch, unsigned x, unsigned y, unsigned w, unsigned h, float ratio, int bias);
    bool Render_GlyphCache_updateTextureGlyph(const GlyphNode* node);

    void cacheFullWarning()
    {
        if (RasterCacheWarning)
        {
            Render_GlyphCache_LogWarning("Warning: Increase raster glyph cache capacity - see GlyphCacheParams");
            RasterCacheWarning = false;
        }
    }
    GlyphNode* allocateGlyph(TextMeshProvider* tm, const GlyphParam& gp, unsigned w, unsigned h)
    {
        GlyphNode* node = Queue.AllocateGlyph(gp, w, h);
        if (node)
        {
            tm->AddNotifier(Queue.CreateNotifier(node, tm));
        }
        return node;
    }
    void knockOut(UByte* raster)
    {
        const UByte* src = &KnockOutCopy[0];
        UByte* dst = raster;

        for (UPInt i = 0; i < KnockOutCopy.GetSize(); ++i)
        {
            unsigned s = 255 - *src++;
            unsigned d = *dst;
            *dst++ = UByte((s * d + 255) >> 8);
        }
    }

    GlyphNode* createShadowFromRaster(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp, float screenSize, const GlyphRaster* ras);
};

GlyphNode* GlyphCache::createShadowFromRaster(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp, float screenSize, const GlyphRaster* ras)
{
    float k = gp.GetFontSize() / screenSize;
    float blurX = gp.GetBlurX() * k * data.HeightRatio;
    float blurY = gp.GetBlurY() * k * data.HeightRatio;

    float maxH = float(MaxSlotHeight) * ShadowQuality - float(2*SlotPadding);

    float rasterScale = 1;
    float h = float(ras->Height + 2*blurY);

    if (h >= maxH)
    {
        k = maxH / h;
        blurX *= k;
        blurY *= k;
        rasterScale = k;
    }

    int intBlurX = int(ceilf(blurX));
    int intBlurY = int(ceilf(blurY));

    int padX = SlotPadding + intBlurX;
    int padY = SlotPadding + intBlurY;

    unsigned imgW = ras->Width  + 2*padX + 1;
    unsigned imgH = ras->Height + 2*padY + 1;

    unsigned imgWs = unsigned(ceilf(float(imgW) * rasterScale));
    unsigned imgHs = unsigned(ceilf(float(imgH) * rasterScale));

    if (imgHs > MaxSlotHeight)
        imgHs = MaxSlotHeight;

    GlyphNode* node = allocateGlyph(tm, gp, imgWs, imgHs);
    if (node == 0)
    {
        Result = Res_CacheFull;
        cacheFullWarning();
        return 0;
    }

    node->Origin.x = SInt16(float(-ras->OriginX*16 - padX*16) * imgWs / imgW);
    node->Origin.y = SInt16(float(-ras->OriginY*16 - padY*16) * imgHs / imgH);
    node->Scale = (float(imgH) / float(imgHs) + float(imgW) / float(imgWs)) / 2;

    RasterDataSrc.Resize(imgW * imgH);

    RasterData.Resize(imgWs * imgHs);
    RasterPitch = imgWs;

    memset(&RasterDataSrc[0], 0, imgW * imgH);

    if (imgW > 1 && imgH > 1)
    {
        unsigned y;
        for (y = 0; y < ras->Height && y+padY < imgH; ++y)
        {
            memcpy(&RasterDataSrc[(y+padY)*imgW + padX], &ras->Raster[y*ras->Width], ras->Width);
        }

        int bias = 0;
        int imgX = 0;
        int imgY = 0;
        if (gp.IsKnockOut())
            KnockOutCopy = RasterDataSrc;

        if (blurX > 0 || blurY > 0)
        {
            Render_GlyphCache_recursiveBlur(&RasterDataSrc[0], imgW, imgX, imgY, imgW, imgH, blurX, blurY);
            bias = 8;
        }

        Render_GlyphCache_strengthenImage(&RasterDataSrc[0], imgW, imgX, imgY, imgW, imgH,
                      gp.GetBlurStrength(), (gp.GetBlurStrength() <= 1) ? 0 : bias);

        if (gp.IsKnockOut())
            knockOut(&RasterDataSrc[0]);
    }

    if (imgH == imgHs && imgW == imgWs)
    {
        RasterData = RasterDataSrc;
    }
    else
    {
        memset(&RasterData[0], 0, imgWs * imgHs);
        ResizeImageBilinear(&RasterData[0], imgWs, imgHs, imgWs,
                            &RasterDataSrc[0], imgW, imgH, imgW,
                            ResizeGray);
    }

    Render_GlyphCache_updateTextureGlyph(node);
    ++RasterizationCount;
    return node;
}

}}
}   // namespace f4m_142438e90

// @f4 0x142439510
// Scaleform::ListAllocBase<Scaleform::Render::GlyphNode,127,Scaleform::AllocatorLH_POD<Scaleform::Render::GlyphNode,75> >::freeMem   sf_listalloc.h:180
namespace f4m_142439520 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_ListAllocBase_freeMem(void* self)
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
}   // namespace f4m_142439520

// @f4 0x142439550
// Scaleform::ListAllocBase<Scaleform::Render::GlyphSlot,127,Scaleform::AllocatorLH_POD<Scaleform::Render::GlyphSlot,75> >::freeMem   sf_listalloc.h:180
namespace f4m_142439560 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_ListAllocBase_freeMem_2(void* self)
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
}   // namespace f4m_142439560

// @f4 0x142439590
// Scaleform::ListAllocBase<Scaleform::Render::TextNotifier,127,Scaleform::AllocatorLH_POD<Scaleform::Render::TextNotifier,75> >::freeMem   sf_listalloc.h:180
namespace f4m_1424395a0 {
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

void Scaleform_ListAllocBase_freeMem_3(Node** object)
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
}   // namespace f4m_1424395a0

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

// @f4 0x14243a4b0
// Scaleform::Render::GlyphCache::rasterTooBigWarning   render_glyphcache.cpp:2136
namespace f4m_14243a4c0 {
uint64_t Render_GlyphCache_LogWarning(uint64_t, uint64_t);

extern unsigned char DAT_142f1b250[];

void Render_GlyphCache_rasterTooBigWarning(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1c95);
    if (value1 == 0) {
        return;
    }
    Render_GlyphCache_LogWarning(arg1, reinterpret_cast<uintptr_t>(DAT_142f1b250));
    *reinterpret_cast<uint8_t*>(arg1 + 0x1c95) = 0;
    return;
}
}   // namespace f4m_14243a4c0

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

// @f4 0x14243a5f0
// Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::Render::VectorGlyphShape::PtrHashFunctor,Scaleform::AllocatorL   sf_hash.h:829
namespace f4m_14243a600 {
struct AllocInfo_14243a600 {
    uint32_t StatId;
};

struct MemoryHeap_14243a600 {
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
    virtual void* Alloc(uintptr_t size, const AllocInfo_14243a600* info);
    virtual void v11();
    virtual void Free(void* ptr);
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, uintptr_t size, const AllocInfo_14243a600* info);
};

extern MemoryHeap_14243a600* Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_Alg_UpperBit(uintptr_t v);

struct RefBase_14243a600 { virtual void v0(); virtual void AddRef(); virtual void Release(); };
struct VGS_14243a600 {
    uint8_t unk00[0x10];
    RefBase_14243a600 refBase;
    uint8_t unk18[0x20];
    uint64_t f38;
    uint16_t f40;
    uint8_t f42;
    uint8_t f43;
    uint16_t f44;
    uint16_t f46;
};
struct Val_14243a600 { VGS_14243a600* pObject; };
__forceinline uintptr_t HashVgs_14243a600(VGS_14243a600* p) {
    return p->f38 ^ (p->f38 >> 6) ^ (uintptr_t)p->f40 ^ (uintptr_t)p->f42 ^ (uintptr_t)p->f43 ^ (uintptr_t)p->f44 ^ (uintptr_t)p->f46;
}

struct Entry_14243a600 {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    Val_14243a600 Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Clear() {
        if (Value.pObject) { Value.pObject->refBase.Release(); }
        NextInChain = -2;
    }
};

struct TableType_14243a600 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_14243a600 {
    TableType_14243a600* pTable;

    __forceinline Entry_14243a600& E(uintptr_t index) {
        return *(((Entry_14243a600*)(pTable + 1)) + index);
    }
    void setRawCapacity(void* pmemAddr, uintptr_t newSize);
};

extern void Scaleform_HashSetBase_Clear(HashSetBase_14243a600* self);
extern void Scaleform_HashSetBase_add(HashSetBase_14243a600* self, void* pmemAddr, const Val_14243a600& key, uintptr_t hashValue);

// src: PC_PDB_2019 0x14243a600
void HashSetBase_14243a600::setRawCapacity(void* pmemAddr, uintptr_t newSize) {
    if (newSize == 0) {
        Scaleform_HashSetBase_Clear(this);
        return;
    }
    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = ((uintptr_t)1) << (Scaleform_Alg_UpperBit(newSize - 1) + 1);
    }

    HashSetBase_14243a600 newHash;
    newHash.pTable = 0;
    AllocInfo_14243a600 info;
    info.StatId = 2u;
    newHash.pTable = (TableType_14243a600*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pmemAddr, sizeof(TableType_14243a600) + sizeof(Entry_14243a600) * newSize, &info);
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (uintptr_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uintptr_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            Entry_14243a600* e = &E(i);
            if (!e->IsEmpty()) {
                uintptr_t hashValue = HashVgs_14243a600(e->Value.pObject);
                Scaleform_HashSetBase_add(&newHash, pmemAddr, e->Value, hashValue);
                e->Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace f4m_14243a600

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
