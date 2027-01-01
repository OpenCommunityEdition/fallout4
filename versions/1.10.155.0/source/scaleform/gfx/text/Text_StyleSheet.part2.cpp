#include "f4_common.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x142453890
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNode<Sca   sf_hash.h:291
namespace f4m_1424538a0 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};
template <class T, int SID> struct AllocatorDH {};

class String {
public:
    struct DataDesc {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
    };
    uintptr_t HeapTypeBits;

    __forceinline DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const {
        return GetData()->Size & 0x7fffffffffffffffULL;
    }
    __forceinline const char* ToCStr() const {
        return GetData()->Data;
    }
    static uint64_t BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    HashsetNodeEntry(const HashsetNodeEntry& e);
    void Clear();

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    template <class K>
    __forceinline bool operator==(const K& src) const { return First == src; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {
        template <class K>
        __forceinline uint64_t operator()(const K& data) const {
            return HashF()(data);
        }
    };
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    __forceinline Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    void RemoveAlt(const K& key);

    struct Iterator {
        HashSetBase* pHash;
        int64_t Index;

        template <class K>
        void RemoveAlt(const K& key);
    };
};

namespace Render { namespace Text { struct Style; } }
namespace GFx { namespace Text {
struct StyleKey {
    uint32_t Type;
    uint32_t unk04;
    String Value;
    uint64_t HashValue;
    __forceinline bool operator==(const StyleKey& o) const {
        return Type == o.Type && strcmp(Value.ToCStr(), o.Value.ToCStr()) == 0;
    }
};
template <class T>
class StyleHashFunc {
public:
    __forceinline uint64_t operator()(const StyleKey& k) const {
        return k.HashValue;
    }
};
} }
}

typedef Scaleform::HashNode<Scaleform::GFx::Text::StyleKey, Scaleform::Render::Text::Style*, Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> > NodeT;
typedef Scaleform::HashsetNodeEntry<NodeT, NodeT::NodeHashF> EntryT;
typedef NodeT::NodeAltHashF AltHashF_T;
typedef Scaleform::HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::Text::StyleKey, 325>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1424538a0
template <>
template <>
void TargetHashSet::RemoveAlt<Scaleform::GFx::Text::StyleKey >(const Scaleform::GFx::Text::StyleKey& key)
{
    if (pTable == 0)
        return;

    uint64_t hashValue = AltHashF_T()(key);
    int64_t index = hashValue & pTable->SizeMask;

    EntryT* e = &E(index);

    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != static_cast<uint64_t>(index)))
        return;

    int64_t naturalIndex = index;
    int64_t prevIndex = -1;

    while ((e->GetCachedHash(pTable->SizeMask) != static_cast<uint64_t>(naturalIndex)) || !(e->Value == key)) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1)
            return;
        e = &E(index);
    }

    if (naturalIndex == index) {
        if (!e->IsEndOfChain()) {
            EntryT* nextEntry = &E(e->NextInChain);
            e->Clear();
            new (e) EntryT(*nextEntry);
            e = nextEntry;
        }
    } else {
        E(prevIndex).NextInChain = e->NextInChain;
    }

    e->Clear();
    pTable->EntryCount--;
}
}   // namespace f4m_1424538a0

// @f4 0x142454980
// Scaleform::GFx::Text::StyleManager::ClearStyle   text_stylesheet.cpp:1514
namespace f4m_142454990 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot0a(); virtual void Slot0b();
    virtual void Free(void* p);   // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
public:
    struct DataDesc
    {
        uint64_t Size;
        volatile long RefCount;
    };

    String(const char* pdata, uint64_t len);
    ~String()
    {
        DataDesc* d = (DataDesc*)(HeapTypeBits & ~(uintptr_t)3);
        long old = _InterlockedExchangeAdd(&d->RefCount, -1);
        if (old - 1 == 0)
            Scaleform_Memory_pGlobalHeap->Free(d);
    }

    uintptr_t HeapTypeBits;
};

namespace Render { namespace Text {
class StyleManagerBase
{
public:
    enum KeyType { Key_CodeKey };
};
} }

namespace GFx { namespace Text {

class StyleManager : public Render::Text::StyleManagerBase
{
public:
    void ClearStyle(KeyType type, const String& name);
    void ClearStyle(KeyType type, const char* name, uint64_t len);
};

// src: PC_PDB_2019 0x142454990
void StyleManager::ClearStyle(KeyType type, const char* name, uint64_t len)
{
    String str(name, len == (uint64_t)-1 ? strlen(name) : len);
    ClearStyle(type, str);
}

} }
}
}   // namespace f4m_142454990

// @f4 0x142455710
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleFontFamily   text_stylesheet.cpp:895
namespace f4m_142455720 {
// src: PC_PDB_2019 0x142455720 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    class MemoryHeap;

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (members, constructor, destructor, GetSize, AppendChar, AppendString, ToCStr)
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* = Scaleform_Memory_pGlobalHeap);
        ~StringBuffer();

        unsigned __int64 GetSize() const { return Size; }
        const char* ToCStr() const { return pData ? pData : ""; }

        void AppendChar(unsigned long);
        void AppendString(const wchar_t*, __int64);

        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Item, int Id, class Growth>
    class Array
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const Item& operator[](unsigned __int64 index) const { return Data[index]; }

        Item* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (SetFontList)
            class TextFormat
            {
            public:
                void SetFontList(const char*, unsigned __int64);

                uint8_t unknown000[0x50];
            };

            // src: PDB 1.10.155 (member, size)
            struct Style
            {
                TextFormat mTextFormat;
                uint8_t unknown050[0x28];
            };
        }
    }

    namespace GFx
    {
        namespace Text
        {
            // src: PDB 1.10.155 (members, TokenType)
            template <class Ch>
            struct CSSToken
            {
                enum TokenType
                {
                    TT_Name = 0,
                    TT_QString = 1,
                    TT_WhiteSpace = 2,
                    TT_Comma = 5
                };

                TokenType Type;
                const Ch* pBase;
                unsigned __int64 Length;
            };

            template <class Ch> class TextStyleParserHandler;

            // src: PDB 1.10.155 (HandleFontFamily; size)
            template <>
            class TextStyleParserHandler<wchar_t>
            {
            private:
                void HandleFontFamily(const Array<Render::Text::Style*, 2, ArrayDefaultPolicy>& styles,
                                      const Array<CSSToken<wchar_t>, 2, ArrayDefaultPolicy>& value);

                uint8_t unknown000[0x10];
            };

            // the comma-separated font names of a font-family value become every style's font list
            void TextStyleParserHandler<wchar_t>::HandleFontFamily(
                const Array<Render::Text::Style*, 2, ArrayDefaultPolicy>& styles,
                const Array<CSSToken<wchar_t>, 2, ArrayDefaultPolicy>& value)
            {
                typedef CSSToken<wchar_t> Token;

                unsigned __int64 pos = 0;
                unsigned __int64 count = value.GetSize();
                StringBuffer fontstr;
                while (pos < count)
                {
                    if (fontstr.GetSize() > 0)
                    {
                        fontstr.AppendChar(',');
                    }
                    // one blank before a name is skipped
                    if (value[pos].Type == Token::TT_WhiteSpace)
                    {
                        pos++;
                        if (count < pos + 1)
                        {
                            return;
                        }
                    }
                    // a plain name, or a quoted one that holds more than its quotes
                    if (value[pos].Type != Token::TT_Name &&
                        !(value[pos].Type == Token::TT_QString && value[pos].Length > 2))
                    {
                        return;
                    }
                    const wchar_t* name = value[pos].pBase;
                    unsigned __int64 length = value[pos].Length;
                    if (value[pos].Type == Token::TT_QString)
                    {
                        name++;
                        length -= 2;
                    }
                    fontstr.AppendString(name, length);
                    // on to the token after the next comma
                    while (pos < count && value[pos++].Type != Token::TT_Comma)
                    {
                    }
                }
                for (unsigned __int64 i = 0; i < styles.GetSize(); i++)
                {
                    styles[i]->mTextFormat.SetFontList(fontstr.ToCStr(), ~0ull);
                }
            }
        }
    }
}
}   // namespace f4m_142455720

