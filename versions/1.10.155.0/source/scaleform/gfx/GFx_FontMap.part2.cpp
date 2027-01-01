#include "f4_common.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"

// @f4 0x1422e4900
// Scaleform::GFx::FontMap::FontMap   gfx_fontmap.cpp:36
namespace f4m_1422e4910 {
// src: PC_PDB_2019 0x1422e4910
// Scaleform/GFx/GFx_FontMap.cpp: the font map state owns a FontMapImpl (hash of font name mappings).

namespace Scaleform
{
    typedef size_t UPInt;

    struct AllocInfo;

    // src: Scaleform (MemoryHeap, reduced: Alloc is virtual slot 10)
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
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    };


}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap
extern const void* const DAT_142ee80f0[];      // Scaleform::GFx::FontMap vtable

namespace Scaleform
{
    // src: Scaleform (Memory::Alloc)
    struct Memory
    {
        static void* Alloc(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
    };

    // src: Scaleform (NewOverrideBase: class-level operator new on the global heap)
    struct NewOverrideBase
    {
        void* operator new(size_t size) { return Memory::Alloc(size); }
    };

    // src: PC_PDB_2019 (Scaleform::String, reduced)
    class String
    {
    public:
        String() throw();
        void operator=(const char* pstr);

        void* pData;
    };

    // src: Scaleform (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;          // 08
    };

namespace GFx
{
    class MovieDef;

    // src: Scaleform (HashLH: a single table pointer)
    template <class K, class V>
    class HashLH
    {
    public:
        HashLH() : pTable(0) {}

        void* pTable;
    };

    // src: Scaleform (FontMapImpl)
    class FontMapImpl : public NewOverrideBase
    {
    public:
        HashLH<String, void*> FontMapHash;  // 00
    };

    // src: PC_PDB_2019 (Scaleform::GFx::State, reduced)
    class State : public RefCountImplCore
    {
    public:
        enum StateType
        {
            State_FontMap = 0x17
        };

        State(StateType st) : SType(st) {}

        StateType SType;                // 10
    };

    // src: PC_PDB_2019 (Scaleform::GFx::FontMap)
    class FontMap : public State
    {
    public:
        FontMap();

        FontMapImpl* pImpl;             // 18
    };

    FontMap::FontMap() : State(State_FontMap)
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142ee80f0;   // FontMap's own vtable has no name in the map
        pImpl = new FontMapImpl;
    }
}
}
}   // namespace f4m_1422e4910

// @f4 0x1422e5300
// Scaleform::GFx::FontMap::MapFont   gfx_fontmap.cpp:63
namespace f4m_1422e5310 {
namespace Scaleform
{
// src: PC_PDB_2019
struct AllocInfo;
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(size_t limit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info) = 0;
    virtual void* Realloc(void* allocation, size_t size) = 0;
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info) = 0;
    virtual void* AllocAutoHeap(const void* owner, size_t size, size_t alignment, const AllocInfo* info) = 0;
    virtual void SetReleaseOnFree(void* allocation) = 0;
    virtual void Free(void* allocation) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019, with names for the tagged descriptor and its contents inferred from their use.
class String
{
    struct DataDesc
    {
        size_t Size;
        long RefCount;
        char Data[1];

        void Release()
        {
            if (_InterlockedExchangeAdd(&RefCount, -1) - 1 == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
    };

    uintptr_t HeapTypeBits;

    DataDesc* GetData() const
    {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

public:
    explicit String(const wchar_t* text);
    String(const String& other);

    ~String()
    {
        GetData()->Release();
    }

    const char* ToCStr() const
    {
        return GetData()->Data;
    }

    size_t GetSize() const
    {
        return GetData()->Size & (size_t(-1) >> 1);
    }

    struct NoCaseKey
    {
        const String* pString;
    };

    static size_t BernsteinHashFunctionCIS(const void* data, size_t size, size_t seed);
};

namespace GFx
{
// src: PC_PDB_2019. The reference count and state type follow the base object's layout.
class State
{
public:
    virtual ~State();

private:
    long RefCount;
    uint64_t StateType;
};

class FontMapImpl;

// src: PC_PDB_2019 0x1422e5310
class FontMap : public State
{
public:
    enum MapFontFlags : int;

    class MapEntry
    {
    public:
        MapEntry(const String& name, MapFontFlags flags, float scale)
            : Name(name), ScaleFactor(scale), Flags(flags)
        {
        }

    private:
        String Name;
        float ScaleFactor;
        MapFontFlags Flags;
    };

    bool MapFont(const wchar_t* pfontName, const wchar_t* pnewFontName,
                 MapFontFlags mff, float scaleFactor);

private:
    FontMapImpl* pImpl;
};

// src: The hash table header stores the size mask, followed by cached bucket entries.
struct FontMapNode
{
    String Key;
    FontMap::MapEntry Value;
};

struct FontMapBucket
{
    intptr_t NextInChain;
    size_t Hash;
    FontMapNode Node;
};

struct FontMapTable
{
    size_t EntryCount;
    size_t SizeMask;
    FontMapBucket Entries[1];
};

struct FontMapNodeRef
{
    const String* Key;
    const FontMap::MapEntry* Value;
};

intptr_t Scaleform_HashSetBase_findIndexCore(const FontMapImpl* map, const String::NoCaseKey& key, size_t bucket);
void Scaleform_HashSetBase_Set(FontMapImpl* map, void* heapOwner, const FontMapNodeRef& node);

class FontMapImpl
{
    FontMapTable* pTable;

    FontMapNode* GetAlt(const String::NoCaseKey& key)
    {
        if (pTable)
        {
            const size_t hash =
                String::BernsteinHashFunctionCIS(key.pString->ToCStr(), key.pString->GetSize(), 5381);
            const intptr_t index = Scaleform_HashSetBase_findIndexCore(this, key, hash & pTable->SizeMask);
            if (index >= 0)
                return &pTable->Entries[index].Node;
        }
        return nullptr;
    }

public:
    FontMap::MapEntry* GetCaseInsensitive(const String& key)
    {
        const String::NoCaseKey noCaseKey = {&key};
        FontMapNode* node = GetAlt(noCaseKey);
        return node ? &node->Value : nullptr;
    }

    void Set(const String& key, const FontMap::MapEntry& value)
    {
        const FontMapNodeRef node = {&key, &value};
        Scaleform_HashSetBase_Set(this, this, node);
    }
};

// src: PC_PDB_2019 0x1422e5310
bool FontMap::MapFont(const wchar_t* pfontName, const wchar_t* pnewFontName,
                      MapFontFlags mff, float scaleFactor)
{
    if (pImpl && pfontName)
    {
        const String fontName(pfontName);
        if (pImpl->GetCaseInsensitive(fontName))
            return false;

        const MapEntry me(String(pnewFontName), mff, scaleFactor);
        pImpl->Set(fontName, me);
        return true;
    }
    return false;
}
}
}
}   // namespace f4m_1422e5310
