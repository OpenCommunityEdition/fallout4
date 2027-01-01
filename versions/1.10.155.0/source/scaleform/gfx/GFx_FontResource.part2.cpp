#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x1423066d0
// Scaleform::GFx::FontData::FontData   gfx_fontresource.cpp:205
namespace f4m_1423066e0 {
typedef unsigned __int64 Scaleform_UPInt;

// strcpy_s (the game calls it through this unnamed CRT thunk)
extern "C" int strcpy_s_f(char* dest, Scaleform_UPInt size, const char* src);

// Scaleform::Render::Font vftable
extern const void* const DAT_142ee9950[];
// Scaleform::GFx::FontData vftable
extern const void* const DAT_142ee9a30[];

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
                : Ascent((*reinterpret_cast<const void* const**>(this) = DAT_142ee9950, 0.0f)), Descent(0), Leading(0), Flags(fontFlags), LowerCaseTop(0), UpperCaseTop(0)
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
        class TextureGlyphData;
        class ShapeDataBase;

        // The game's FontData vftable (DAT_142ee9a30) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) FontData : public Render::Font
        {
        public:
            enum
            {
                FF_NotResolved = 0x2000
            };

            struct AdvanceEntry;
            struct KerningPair;

            FontData(const char* name, unsigned fontFlags);

            char* Name;
            Ptr<TextureGlyphData> pTGData;
            ArrayLH<Ptr<ShapeDataBase>, 261> Glyphs;
            HashLH<unsigned short, unsigned short> CodeTable;
            ArrayLH<AdvanceEntry, 261> AdvanceTable;
            HashLH<KerningPair, float> KerningPairs;
        };

        // src: PC_PDB_2019 0x1423066e0
        FontData::FontData(const char* name, unsigned fontFlags)
            : Render::Font(fontFlags), Name((*reinterpret_cast<const void* const**>(this) = DAT_142ee9a30, (char*)0))
        {
            UPInt len = strlen(name) + 1;
            Name = (char*)Scaleform_Memory_pGlobalHeap->Alloc(len, 0);
            if (Name)
                strcpy_s_f(Name, strlen(name) + 1, name);
            Flags |= FF_NotResolved;
        }
    }
}
}   // namespace f4m_1423066e0

// @f4 0x142306bd0
// Scaleform::GFx::GFxSystemFontResourceKey::GFxSystemFontResourceKey   gfx_fontresource.cpp:1726
namespace f4m_142306be0 {
// Scaleform::GFx::GFxSystemFontResourceKey vftable
extern const void* const DAT_142eea170[];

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
        virtual void vf58();
        virtual void Free(void* p);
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

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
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

    template <class C>
    class Ptr
    {
    public:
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

    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            volatile long RefCount;
            char Data[1];
        };

        String();
        String(const char* data);
        ~String() { GetData()->Release(); }

        void operator=(const String& src);
        String ToLower() const;

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    namespace GFx
    {
        class FontProvider : public RefCountVImpl
        {
        };

        enum
        {
            FF_CreateFont_Mask = 0x3
        };

        // The game's GFxSystemFontResourceKey vftable (DAT_142eea170) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) GFxSystemFontResourceKey : public RefCountBase<GFxSystemFontResourceKey, 261>
        {
        public:
            GFxSystemFontResourceKey(const char* pname, unsigned fontFlags, FontProvider* pfontProvider);

            Ptr<FontProvider> pFontProvider;
            String FontName;
            unsigned CreateFontFlags;
        };

        // src: PC_PDB_2019 0x142306be0
        GFxSystemFontResourceKey::GFxSystemFontResourceKey(const char* pname, unsigned fontFlags, FontProvider* pfontProvider)
            : pFontProvider((*reinterpret_cast<const void* const**>(this) = DAT_142eea170, (FontProvider*)0))
        {
            FontName = String(pname).ToLower();
            CreateFontFlags = fontFlags & FF_CreateFont_Mask;
            pFontProvider = pfontProvider;
        }
    }
}
}   // namespace f4m_142306be0

// @f4 0x142309b10
// Scaleform::GFx::FontResource::CreateFontResource   gfx_fontresource.cpp:1802
namespace f4m_142309b20 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void ReleaseOnFree(void* ptr);
    virtual void* Alloc(size_t size, const void* info);
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Release();

    volatile int RefCount;
};

// Owning pointer: adopts a new object's reference and releases it at scope end.
template <class C>
class Ptr
{
public:
    explicit Ptr(C* object) : pObject(object) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }

    C* pObject;
};

namespace Render {
class Font : public RefCountVImpl
{
};
}  // namespace Render

namespace GFx {

class FontProvider : public RefCountVImpl
{
public:
    virtual Render::Font* CreateFont(const char* pname, unsigned fontFlags);
};

class ResourceLib;

class Resource
{
public:
    virtual ~Resource();
    void Release();

    volatile int RefCount;
    ResourceLib* pLib;
};

class ResourceKey
{
public:
    class KeyInterface
    {
    public:
        virtual ~KeyInterface();
        virtual void AddRef(void* hdata);
        virtual void Release(void* hdata);
    };

    ResourceKey(KeyInterface* pki, void* hk);
    ~ResourceKey()
    {
        if (pKeyInterface)
            pKeyInterface->Release(hKey);
    }

    KeyInterface* pKeyInterface;
    void* hKey;
};

class ResourceLib
{
public:
    enum ResolveState
    {
        RS_Unbound,
        RS_Available,
        RS_WaitingResolve,
        RS_NeedsResolve,
        RS_Error
    };

    class ResourceSlot : public RefCountVImpl
    {
    public:
        void Resolve(Resource* pres);
        void CancelResolve(const char* perrorMessage);
    };

    class BindHandle
    {
    public:
        BindHandle() : State(RS_Unbound), pResource(0) {}
        ~BindHandle()
        {
            if (State == RS_Available)
                pResource->Release();
            else if (State >= RS_WaitingResolve)
                pSlot->Release();
        }

        void ResolveResource(Resource* pres) { pSlot->Resolve(pres); }
        void CancelResolve(const char* perrorMessage) { pSlot->CancelResolve(perrorMessage); }
        Resource* WaitForResolve();

        ResolveState State;
        union
        {
            Resource* pResource;
            ResourceSlot* pSlot;
        };
    };
};

class ResourceWeakLib : public ResourceLib
{
public:
    ResolveState BindResourceKey(BindHandle* phandle, const ResourceKey& k);
};

// Key data of a system font resource: the font name, its flags and the provider that creates it.
class GFxSystemFontResourceKey : public RefCountVImpl
{
public:
    GFxSystemFontResourceKey(const char* pname, unsigned fontFlags, FontProvider* pfontProvider);

    static ResourceKey CreateKey(const char* pname, unsigned fontFlags, FontProvider* pfontProvider);

    const char* pFontName;
    unsigned FontFlags;
    FontProvider* pFontProvider;
};

class FontResource : public Resource
{
public:
    FontResource(Render::Font* pfont, const ResourceKey& key);

    static FontResource* CreateFontResource(const char* pname, unsigned fontFlags, FontProvider* pprovider,
                                            ResourceWeakLib* plib);

    Render::Font* pFont;
    void* pBinding;
    ResourceKey FontKey;
    unsigned short LowerCaseTop;
    unsigned short UpperCaseTop;
    unsigned HandlerArrayFlag;
};

}  // namespace GFx
}  // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;                          // Memory::pGlobalHeap
extern Scaleform::GFx::ResourceKey::KeyInterface GFxSystemFontResourceKeyInterface_Instance;      // system font key interface

namespace Scaleform {
namespace GFx {

inline ResourceKey GFxSystemFontResourceKey::CreateKey(const char* pname, unsigned fontFlags,
                                                       FontProvider* pfontProvider)
{
    Ptr<GFxSystemFontResourceKey> pdata(
        new (Scaleform_Memory_pGlobalHeap->Alloc(sizeof(GFxSystemFontResourceKey), 0))
            GFxSystemFontResourceKey(pname, fontFlags, pfontProvider));
    return ResourceKey(&GFxSystemFontResourceKeyInterface_Instance, pdata.GetPtr());
}

// src: PC_PDB_2019 0x142309b20
// Finds or creates the shared resource for a system font, creating the font through the provider when the
// library has no resolved entry for it yet.
FontResource* FontResource::CreateFontResource(const char* pname, unsigned fontFlags, FontProvider* pprovider,
                                               ResourceWeakLib* plib)
{
    ResourceKey fontKey = GFxSystemFontResourceKey::CreateKey(pname, fontFlags, pprovider);
    ResourceLib::BindHandle bh;
    FontResource* pfontRes = 0;

    if (plib->BindResourceKey(&bh, fontKey) == ResourceLib::RS_NeedsResolve) {
        Ptr<Render::Font> pfont(pprovider->CreateFont(pname, fontFlags));
        if (pfont)
            pfontRes = new (Scaleform_Memory_pGlobalHeap->Alloc(sizeof(FontResource), 0)) FontResource(pfont, fontKey);
        if (pfontRes)
            bh.ResolveResource(pfontRes);
        else
            bh.CancelResolve("");
    } else {
        pfontRes = static_cast<FontResource*>(bh.WaitForResolve());
    }
    return pfontRes;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142309b20

// @f4 0x14230d7d0
// Scaleform::GFx::FontDataCompactedGfx::Read   gfx_fontresource.cpp:1446
namespace f4m_14230d7e0 {
// src: PC_PDB_2019 0x14230d7e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char* fileName, unsigned int line) : StatId(statId) {}

        unsigned int StatId;
    };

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
        virtual void* AllocAutoHeap(const void* p, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* p, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Alloc, Free)
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
        static void* AllocAutoHeap(const void* p, unsigned __int64 size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
        }
    };

    // src: PDB 1.10.155 (Alloc, Free)
    template <int Stat>
    class AllocatorBaseGH
    {
    public:
        static void* Alloc(const void*, unsigned __int64 size, const char*, unsigned int)
        {
            return Memory::Alloc(size, AllocInfo(Stat, 0, 0));
        }

        static void Free(void* memory)
        {
            // an empty array has nothing to free
            if (memory)
            {
                Memory::Free(memory);
            }
        }
    };

    // src: PDB 1.10.155 (Alloc, Free)
    template <int Stat>
    class AllocatorBaseLH
    {
    public:
        static void* Alloc(const void* pheapAddr, unsigned __int64 size, const char*, unsigned int)
        {
            return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat, 0, 0));
        }

        static void Free(void* memory) { Memory::Free(memory); }
    };

    // src: PDB 1.10.155 (Construct, ConstructArray, DestructArray)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* p, const T& source)
        {
            T* target = static_cast<T*>(p);
            *target = source;
        }
        static void ConstructArray(T*, unsigned __int64) {}
        static void DestructArray(T*, unsigned __int64) {}
    };

    template <class T, int Stat>
    struct AllocatorGH_POD : AllocatorBaseGH<Stat>, ConstructorPOD<T>
    {
    };

    template <class T, int Stat>
    struct AllocatorLH_POD : AllocatorBaseLH<Stat>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, destructor, Reserve, Resize, PushBack, operator[])
    template <class T, class Allocator>
    class ArrayUnsafeBase
    {
    public:
        ArrayUnsafeBase() : Data(0), Size(0), Capacity(0) {}
        ~ArrayUnsafeBase()
        {
            Allocator::DestructArray(Data, Size);
            Allocator::Free(Data);
        }

        void Reserve(unsigned __int64 cap, unsigned __int64 extraTail = 0);

        void Resize(unsigned __int64 size, unsigned __int64 extraTail = 0)
        {
            Reserve(size, extraTail);
            Size = size;
            Allocator::ConstructArray(Data, size);
        }

        void PushBack(const T& value) { Allocator::Construct(&Data[Size++], value); }
        T& operator[](unsigned __int64 index) { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Reserve)
    template <class T, class Allocator>
    inline void ArrayUnsafeBase<T, Allocator>::Reserve(unsigned __int64 cap, unsigned __int64 extraTail)
    {
        Allocator::DestructArray(Data, Size);
        if (cap > Capacity)
        {
            Allocator::Free(Data);
            Capacity = cap + extraTail;
            Data = Capacity ? (T*)Allocator::Alloc(this, Capacity * sizeof(T), 0, 0) : 0;
        }
    }

    template <class T, int Stat>
    class ArrayUnsafePOD : public ArrayUnsafeBase<T, AllocatorGH_POD<T, Stat> >
    {
    };

    template <class T, int Stat>
    class ArrayUnsafeLH_POD : public ArrayUnsafeBase<T, AllocatorLH_POD<T, Stat> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (slots, members, SetFontMetrics)
        class Font
        {
        public:
            virtual ~Font();
            virtual const char* GetName() const = 0;

            void SetFontMetrics(float leading, float ascent, float descent)
            {
                Leading = leading;
                Ascent = ascent;
                Descent = descent;
            }

            uint8_t unknown008[0x8];
            float Ascent;
            float Descent;
            float Leading;
            unsigned int Flags;
            uint8_t unknown020[0x18];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (LogParse, LogError)
        template <class T>
        class LogBase
        {
        public:
            void LogParse(const char* fmt, ...) const;
            void LogError(const char* fmt, ...) const;
        };

        // src: PDB 1.10.155 (base, ReadToBuffer)
        class Stream : public LogBase<Stream>
        {
        public:
            int ReadToBuffer(unsigned char* pdestBuf, unsigned int sz);
        };

        // src: PDB 1.10.155 (member)
        struct SWFProcessInfo
        {
            Stream Stream;
        };

        // src: PDB 1.10.155 (members, GetStream)
        class LoadProcess
        {
        public:
            Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }

            uint8_t unknown000[0x50];
            SWFProcessInfo ProcessInfo;
            uint8_t unknown051[0x3c7];
            Stream* pAltStream;
        };

        // src: PDB 1.10.155 (member)
        struct TagInfo
        {
            uint8_t unknown000[0x8];
            int TagLength;
        };

        template <class Container> class CompactedFont;

        // src: PDB 1.10.155 (members, AcquireFont, getters)
        template <>
        class CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> >
        {
        public:
            unsigned int AcquireFont(unsigned int startPos);

            float GetAscent() const { return Ascent; }
            float GetDescent() const { return Descent; }
            float GetLeading() const { return Leading; }
            unsigned int GetFontFlags() const { return Flags; }
            unsigned int GetNominalSize() const { return NominalSize; }

            uint8_t unknown000[0x40];
            unsigned int Flags;
            unsigned int NominalSize;
            float Ascent;
            float Descent;
            float Leading;
        };

        // src: PDB 1.10.155 (base, members, Read)
        class FontDataCompactedGfx : public Render::Font
        {
        public:
            void Read(LoadProcess* p, const TagInfo& tagInfo);

            ArrayUnsafeLH_POD<unsigned char, 261> Container;
            CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> > CompactedFontValue;
        };

        void FontDataCompactedGfx::Read(LoadProcess* p, const TagInfo& tagInfo)
        {
            Stream* stream = p->GetStream();

            stream->LogParse("reading DefineCompactedFont:\n");

            // the tag holds the packed font after a 2-byte id
            int dataSize = tagInfo.TagLength - 2;
            ArrayUnsafePOD<unsigned char, 2> buffer;
            buffer.Resize(4096);
            Container.Reserve(dataSize);
            int total = 0;
            do
            {
                int wanted = (4096 < dataSize - total) ? 4096 : dataSize - total;
                int got = stream->ReadToBuffer(&buffer[0], wanted);
                total += got;
                if (got > 0)
                {
                    for (int i = 0; i < got; ++i)
                    {
                        Container.PushBack(buffer[i]);
                    }
                }
                if (got != wanted)
                {
                    stream->LogError("Could not read tag DefineCompactedFont. Broken gfx file.");
                    break;
                }
            } while (total < dataSize);

            CompactedFontValue.AcquireFont(0);
            if (CompactedFontValue.GetNominalSize() <= 0)
            {
                stream->LogError("Invalid nominal size for DefineCompactedFont, font %s. Broken gfx file.", GetName());
                SetFontMetrics(0, 960, 1024 - 960);
            }
            else
            {
                const float scale = 1024.f / CompactedFontValue.GetNominalSize();
                SetFontMetrics(CompactedFontValue.GetLeading() * scale, CompactedFontValue.GetAscent() * scale,
                               CompactedFontValue.GetDescent() * scale);
                stream->LogParse("read font \"%s\"\n", GetName());
                Flags = CompactedFontValue.GetFontFlags();
            }
        }
    }
}
}   // namespace f4m_14230d7e0

// @f4 0x1423111b0
// Scaleform::GFx::TextureGlyphBinder::Visit   gfx_fontresource.cpp:1573
namespace f4m_1423111c0 {
// Scaleform::GFx::TextureGlyphBinder::Visit  // src: PC_PDB_2019 0x1423111c0

namespace Scaleform {

template <class C>
class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }

    Ptr<C>& operator=(const Ptr<C>& aSrc) {
        if (aSrc.pObject)
            aSrc.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = aSrc.pObject;
        return *this;
    }

    __forceinline Ptr<C>& operator=(C* apObject) {
        if (apObject)
            apObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = apObject;
        return *this;
    }

    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace Render {

class Image {
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

struct TextureGlyph {
    void* pVTable;
    int RefCount;
    Ptr<Image> pImage;    // +0x10
    float UvBounds[4];    // +0x18
    float UvOrigin[2];    // +0x28
    unsigned int pad30[2];
    unsigned int BindIndex; // +0x38
};

}

namespace GFx {

class Resource {
public:
    enum ResourceType { RT_Image = 1 };

    virtual ~Resource();
    virtual void* GetKey(void* result);
    virtual unsigned int GetResourceTypeCode() const;

    void AddRef();
    void Release();

    ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & 0xFF00) >> 8); }

    int RefCount;
    void* pLib;
};

class ImageResource : public Resource {
public:
    Render::Image* GetImage() const { return pImage; }

    Render::Image* pImage; // +0x18
};

struct ResourceBindData {
    ResourceBindData() : pBinding(0) {}

    Ptr<Resource> pResource;
    struct ResourceBinding* pBinding;
};

struct ResourceBinding {
    void GetResourceData_Locked(ResourceBindData* pdata, unsigned int index) const;

    void GetResourceData(ResourceBindData* pdata, unsigned int index) const {
        if (Frozen && index < ResourceCount)
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }

    void* pHeap;
    volatile unsigned int ResourceCount;  // +0x08
    ResourceBindData* volatile pResources; // +0x10
    char ResourceLock[0x28];
    volatile bool Frozen;        // +0x40
};

class TextureGlyphVisitor {
public:
    virtual ~TextureGlyphVisitor();
    virtual void Visit(unsigned int, Render::TextureGlyph* ptextureGlyph) = 0;
};

class TextureGlyphBinder : public TextureGlyphVisitor {
public:
    virtual void Visit(unsigned int, Render::TextureGlyph* ptextureGlyph);

    ResourceBinding* ResBinding;
};

void TextureGlyphBinder::Visit(unsigned int, Render::TextureGlyph* ptextureGlyph)
{
    if (!ptextureGlyph->pImage.GetPtr() && ptextureGlyph->BindIndex != ~0u) {
        ResourceBindData rdata;
        ResBinding->GetResourceData(&rdata, ptextureGlyph->BindIndex);
        if (rdata.pResource.GetPtr()) {
            if (rdata.pResource.GetPtr()->GetResourceType() == Resource::RT_Image) {
                ImageResource* pimageRes = (ImageResource*)rdata.pResource.GetPtr();
                ptextureGlyph->pImage = pimageRes->GetImage();
                ptextureGlyph->BindIndex = ~0u;
            }
        }
    }
}

}
}
}   // namespace f4m_1423111c0
