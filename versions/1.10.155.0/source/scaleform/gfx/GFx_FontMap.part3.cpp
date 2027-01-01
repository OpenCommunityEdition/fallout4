#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x1422e3f20
// Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry,Scaleform::String::NoCaseHashFunctor>::operator==<Scaleform::String::NoCaseKey>   sf_stringhash.h:146
namespace f4m_1422e3f30 {
// src: PC_PDB_2019 0x1422e3f30

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef int              SInt32;

class String {
protected:
    struct DataDesc {
        UPInt           Size;
        volatile SInt32 RefCount;
        char            Data[1];
    };

    enum HeapType {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData        = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    const char* ToCStr() const { return GetData()->Data; }

    static int CompareNoCase(const char* a, const char* b);

    struct NoCaseHashFunctor {
    };

    // Case-insensitive key: the string the node is compared against.
    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
};

// Case-insensitive comparison of a stored string with a lookup key.
inline bool operator==(const String& str, const String::NoCaseKey& strKey)
{
    return (String::CompareNoCase(str.ToCStr(), strKey.pStr->ToCStr()) == 0);
}

// A structure-local version of String.
class StringLH : public String {
public:
    StringLH();
};

namespace GFx {

// Maps a font name to the font resource created for it.
class FontMap {
public:
    struct MapEntry {
        void* pFont;   // +0x00
        void* pExtra;  // +0x08
    };
};

}  // namespace GFx

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U        Second;

    template <class K>
    bool operator==(const K& src) const { return (First == src); }
};

template <>
template <>
bool StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor>::operator==<String::NoCaseKey>(const String::NoCaseKey& src) const
{
    return (First == src);
}

}  // namespace Scaleform
}   // namespace f4m_1422e3f30
