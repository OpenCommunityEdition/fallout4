#include "f4_common.h"


// @f4 0x14226f210
// Scaleform::Render::Text::TextFormat::HashFunctor::CalcHash   text_core.cpp:389
namespace f4m_14226f220 {
namespace Scaleform {

class String {
public:
    struct DataDesc {
        size_t Size;
        volatile int RefCount;
        char Data[1];
    };

    uintptr_t HeapTypeBits;

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }

    const char* ToCStr() const {
        return GetData()->Data;
    }

    size_t GetSize() const {
        return GetData()->Size & static_cast<size_t>(0x7FFFFFFFFFFFFFFFULL);
    }

    size_t GetLength() const;
    static size_t BernsteinHashFunctionCIS(const void* pdataIn, size_t size, size_t seed = 5381);
};

namespace Render {
namespace Text {

class HTMLImageTagDesc {
public:
    size_t GetHash() const;
};

class TextFormat {
public:
    uint8_t pad00[0x10];
    String FontList;
    uint8_t pad18[0x08];
    String Url;
    uint8_t pad28[0x08];
    HTMLImageTagDesc* pImageDesc;
    void* pFontHandle;
    uint32_t ColorV;
    int16_t LetterSpacing;
    uint16_t FontSize;
    uint8_t FormatFlags;
    uint8_t pad49;
    uint16_t PresentMask;

    bool IsColorSet() const { return (PresentMask & 0x0001) != 0; }
    bool IsLetterSpacingSet() const { return (PresentMask & 0x0002) != 0; }
    bool IsFontListSet() const { return (PresentMask & 0x0004) != 0; }
    bool IsFontSizeSet() const { return (PresentMask & 0x0008) != 0; }
    bool IsImageDescSet() const { return (PresentMask & 0x0200) != 0; }
    bool IsAlphaSet() const { return (PresentMask & 0x0400) != 0; }

    struct HashFunctor {
        static size_t CalcHash(const TextFormat& data);
    };
};

// src: PC_PDB_2019 0x14226f220
size_t TextFormat::HashFunctor::CalcHash(const TextFormat& data) {
    uint64_t v[4];
    v[0] = 0;
    v[1] = 0;
    v[2] = 0;
    v[3] = 0;

    if (data.IsColorSet() || data.IsAlphaSet()) {
        v[0] = data.ColorV;
    }
    if (data.IsLetterSpacingSet()) {
        v[1] = static_cast<int64_t>(data.LetterSpacing);
    }
    if (data.IsFontSizeSet()) {
        v[1] |= static_cast<uint64_t>(data.FontSize) << 16;
    }
    v[0] |= static_cast<uint64_t>(data.FormatFlags) << 24;
    v[1] |= static_cast<uint64_t>(data.PresentMask) << 24;
    if (data.pFontHandle != NULL) {
        v[2] = 1;
    }
    if (data.IsImageDescSet() && data.pImageDesc != NULL) {
        v[3] = data.pImageDesc->GetHash();
    }

    size_t i = sizeof(v);
    size_t hash = 5381;
    const uint8_t* p = reinterpret_cast<const uint8_t*>(v);
    while (i) {
        --i;
        hash = hash * 65599 + p[i];
    }

    if (data.IsFontListSet()) {
        hash ^= String::BernsteinHashFunctionCIS(data.FontList.ToCStr(), data.FontList.GetSize(), 5381);
    }
    if ((data.PresentMask & 0x0100) && data.Url.GetLength() != 0) {
        hash ^= String::BernsteinHashFunctionCIS(data.Url.ToCStr(), data.Url.GetSize(), 5381);
    }

    return hash;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14226f220

