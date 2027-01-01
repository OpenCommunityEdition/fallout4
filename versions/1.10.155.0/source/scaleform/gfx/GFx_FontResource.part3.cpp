#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x1423092b0
// Scaleform::GFx::BuildStringFromRanges   gfx_fontresource.cpp:840
namespace f4m_1423092c0 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void* Alloc(size_t size, size_t align, void* pinfo) = 0;
};

class String
{
public:
    void* pData;
    String();
    void AppendString(const char* putf8str, __int64 utf8StrSz = -1);
    String& operator+=(const char* putf8str) { AppendString(putf8str); return *this; }
};

template <class T>
class Array
{
public:
    T* Data;
    size_t Size;
    size_t Policy;
};

class Formatter
{
public:
    virtual ~Formatter() {}
};

class MsgFormat
{
public:
    class Sink
    {
    public:
        int Type;
        char* pStr;
        size_t Size;

        Sink(char* p, size_t sz) : Type(2), pStr(p), Size(sz) {}
    };

    struct MemoryPool
    {
        MemoryHeap* pHeap;
        uint8_t Buffer[0x200];
        uint8_t* pCur;
        size_t Avail;

        void* Alloc(size_t size, size_t align)
        {
            if (Avail >= size)
            {
                void* p = pCur;
                pCur = reinterpret_cast<uint8_t*>(
                    ((reinterpret_cast<uintptr_t>(pCur) + size - 1) & ~(align - 1)) + align);
                size_t used = static_cast<size_t>(pCur - Buffer);
                Avail = (used < sizeof(Buffer)) ? (sizeof(Buffer) - used) : 0;
                return p;
            }
            if (pHeap)
                return pHeap->Alloc(size, align, 0);
            return reinterpret_cast<MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Alloc(size, align, 0);
        }
    };

    uint8_t pad08[1];
    uint8_t DataInd;
    uint8_t pad0A[0x1D6];
    MemoryPool Pool;
    uint8_t pad3F8[0x8];

    MsgFormat(const Sink& s);
    virtual ~MsgFormat();
    void Parse(const char* fmt);
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);
    void FinishFormatD();

    template <typename T>
    void FormatD1(const T& v);

    template <typename T1>
    void FormatD(const T1& v1)
    {
        FormatD1(v1);
        FinishFormatD();
    }

    template <typename T1, typename T2>
    void FormatD(const T1& v1, const T2& v2)
    {
        FormatD1(v1);
        FormatD1(v2);
        FinishFormatD();
    }
};

class LongFormatter : public Formatter
{
public:
    uint8_t pad08[0x58];
    LongFormatter(MsgFormat& f, int v);
};

template <typename T>
struct FmtData
{
    static Formatter* MakeFormatter(MsgFormat& f, const T& v)
    {
        void* p = f.Pool.Alloc(sizeof(LongFormatter), 8);
        return p ? new (p) LongFormatter(f, v) : 0;
    }
};

template <typename T>
void MsgFormat::FormatD1(const T& v)
{
    while (NextFormatter())
        Bind(FmtData<T>::MakeFormatter(*this, v), true);
    ++DataInd;
}

template <typename T1>
void Format(const MsgFormat::Sink& s, const char* fmt, const T1& v1)
{
    MsgFormat f(s);
    f.Parse(fmt);
    f.FormatD(v1);
}

template <typename T1, typename T2>
void Format(const MsgFormat::Sink& s, const char* fmt, const T1& v1, const T2& v2)
{
    MsgFormat f(s);
    f.Parse(fmt);
    f.FormatD(v1, v2);
}

namespace GFx
{
struct GlyphRange
{
    uint16_t start;
    uint16_t end;
};

// src: PC_PDB_2019 0x1423092c0
String BuildStringFromRanges(const Array<GlyphRange>& ranges)
{
    String ret;
    uint16_t start = 0;
    int count = 0;
    bool first = true;
    size_t i = 0;
    char buff[512];

    for (; i < ranges.Size; ++i)
    {
        if (i == 0)
        {
            start = ranges.Data[0].start;
            first = false;
        }
        else
        {
            if (ranges.Data[i].start > ranges.Data[i - 1].end + 1)
            {
                if (start == ranges.Data[i - 1].end)
                    Format(MsgFormat::Sink(buff, 512), "0x{0:x}", start);
                else
                    Format(MsgFormat::Sink(buff, 512), "0x{0:x}-0x{1:x}", start, ranges.Data[i - 1].end);

                if (count != 0)
                    ret += ", ";
                ret += buff;

                if (++count > 4)
                {
                    first = true;
                    break;
                }

                start = ranges.Data[i].start;
                first = false;
            }
        }
    }

    if (!first)
    {
        Format(MsgFormat::Sink(buff, 512), "0x{0:x}-0x{1:x}", start, ranges.Data[ranges.Size - 1].end);
        if (count != 0)
            ret.AppendString(", ");
        ret.AppendString(buff);
    }

    if (i < ranges.Size)
        ret.AppendString(" (truncated)");

    return ret;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423092c0

// @f4 0x142311430
// Scaleform::GFx::TextureGlyphData::WipeTextureGlyphs   gfx_fontresource.cpp:84
namespace f4m_142311440 {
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
        class SF_NOVTABLE TextureGlyph : public RefCountBase<TextureGlyph, 2>
        {
        public:
            TextureGlyph() : UvBounds(0.0f), BindIndex(~0u) { *reinterpret_cast<const void* const**>(this) = DAT_142eba348; }

            Ptr<Image> pImage;
            Rect<float> UvBounds;
            Point<float> UvOrigin;
            unsigned BindIndex;
        };
    }

    namespace GFx
    {
        class TextureGlyphData
        {
        public:
            void WipeTextureGlyphs();

            void* vptr00;
            int RefCount;
            int unk0C;
            void* PackTextureConfig[2];
            ArrayLH<Render::TextureGlyph, 261> TextureGlyphs;
        };

        // src: PC_PDB_2019 0x142311440
        void TextureGlyphData::WipeTextureGlyphs()
        {
            Render::TextureGlyph defaultTg;
            for (UPInt i = 0, n = TextureGlyphs.GetSize(); i < n; i++)
            {
                TextureGlyphs[i] = defaultTg;
            }
        }
    }
}
}   // namespace f4m_142311440
