#include "f4_common.h"
#include <math.h>
#include <new>

// @f4 0x14242a6a0
// Scaleform::GFx::LoadFilters<Scaleform::GFx::StreamContext>   gfx_filterdesc.cpp:179
namespace f4m_14242a6b0 {
// src: PC_PDB_2019 0x14242a6b0

namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void pad08();
    virtual void pad10();
    virtual void pad18();
    virtual void pad20();
    virtual void pad28();
    virtual void pad30();
    virtual void pad38();
    virtual void pad40();
    virtual void pad48();
    virtual void* Alloc(size_t size, const void* debugInfo = 0);
    virtual void pad58();
    virtual void pad60();
    virtual void pad68();
    virtual void pad70();
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

class Memory {
public:
    static MemoryHeap* pGlobalHeap;
};

class RefCountImplCore {
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

    // SF_RefCount.h:72
    volatile int RefCount;
};

class __declspec(novtable) RefCountImpl : public RefCountImplCore {
public:
    void AddRef();
    void Release();
};

template <class Base, int Stat>
class __declspec(novtable) RefCountBaseStatImpl : public Base {
public:
    RefCountBaseStatImpl() {}
    void* operator new(size_t n, MemoryHeap* pheap) {
        return pheap->Alloc(n, 0);
    }
    void operator delete(void*, MemoryHeap*) {}
    void operator delete(void*) {}
};

template <class T, int Stat>
class __declspec(novtable) RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> {
public:
    RefCountBase() {}
};

template <class C>
class Ptr {
public:
    C* pObject;

    Ptr() : pObject(0) {}
    Ptr(C* p) : pObject(p) {
        if (p) p->AddRef();
    }
    ~Ptr() {
        if (pObject) pObject->Release();
    }

    Ptr<C>& operator=(C* p) {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }

    template <class R>
    Ptr<C>& operator=(const Ptr<R>& src) {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    void SetRaw(C* p) {
        if (pObject) pObject->Release();
        pObject = p;
    }

    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

namespace Render {

enum FilterType {
    Filter_Blur = 0,
    Filter_Shadow = 1,
    Filter_Glow = 2,
    Filter_Bevel = 3,
    Filter_ColorMatrix = 4
};

struct Color {
    struct Channels {
        unsigned char Blue;
        unsigned char Green;
        unsigned char Red;
        unsigned char Alpha;
    };
    Channels c;

    Color() {}
    Color(const Color& o) : c(o.c) {}
    Color(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
        SetRGBA(r, g, b, a);
    }
    void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
        c.Red = r;
        c.Green = g;
        c.Blue = b;
        c.Alpha = a;
    }
};

template <class T>
struct Point {
    T x;
    T y;
    Point() : x(0), y(0) {}
    Point(T px, T py) : x(px), y(py) {}
    Point(const Point<T>& p) : x(p.x), y(p.y) {}
};

struct BlurFilterParams {
    unsigned int Mode;
    unsigned int Passes;
    float BlurX;
    float BlurY;
    Point<float> Offset;
    float Strength;
    Color Colors[2];

    BlurFilterParams()
        : Mode(0)
        , Passes(1)
        , BlurX(100.0f)
        , BlurY(100.0f)
        , Offset(0.0f, 0.0f)
        , Strength(1.0f)
    {
        Colors[0].SetRGBA(0, 0, 0, 255);
        Colors[1].SetRGBA(0, 0, 0, 0);
    }
};

class __declspec(novtable) Filter : public RefCountBase<Filter, 2> {
public:
    Filter(FilterType type) : Type(type), Frozen(false) {}
    virtual Filter* Clone(MemoryHeap* pheap = 0) const = 0;

    FilterType Type;
    bool Frozen;
};

class __declspec(novtable) BlurFilterImpl : public Filter {
public:
    BlurFilterImpl(FilterType type, const BlurFilterParams& params)
        : Filter(type)
        , Params(params)
        , Distance(0.0f)
        , Angle(0.0f)
    {}

    BlurFilterParams Params;
    float Distance;
    float Angle;
};

class BlurFilter : public BlurFilterImpl {
public:
    BlurFilter(const BlurFilterParams& params)
        : BlurFilterImpl(Filter_Blur, params)
    {}
    virtual ~BlurFilter();
    virtual Filter* Clone(MemoryHeap* pheap = 0) const;
};

class ShadowFilter : public BlurFilterImpl {
public:
    ShadowFilter(const BlurFilterParams& params, float angle, float dist);
    virtual Filter* Clone(MemoryHeap* pheap = 0) const;
};

class GlowFilter : public BlurFilterImpl {
public:
    GlowFilter(const BlurFilterParams& params)
        : BlurFilterImpl(Filter_Glow, params)
    {}
    virtual ~GlowFilter();
    virtual Filter* Clone(MemoryHeap* pheap = 0) const;
};

class BevelFilter : public BlurFilterImpl {
public:
    BevelFilter(const BlurFilterParams& params, float angle, float dist);
    virtual Filter* Clone(MemoryHeap* pheap = 0) const;
};

class ColorMatrixFilter : public Filter {
public:
    ColorMatrixFilter();
    virtual Filter* Clone(MemoryHeap* pheap = 0) const;
    float& operator[](unsigned int i) { return MatrixData[i]; }
    float MatrixData[20];
};

class FilterSet {
public:
    void AddFilter(Filter* filter);
};

// @f4-second-body
// Q14: non-escaping constructor body so BlurFilterParams copy interleaves in BlurFilter/GlowFilter
ShadowFilter::ShadowFilter(const BlurFilterParams& params, float angle, float dist)
    : BlurFilterImpl(Filter_Shadow, params) {
    Angle = angle;
    Distance = dist * 20.0f;
    for (int i = 0; i < 4; i++) {
        Params.Offset.x = cosf(Angle) * Distance;
        Params.Offset.y = sinf(Angle) * Distance;
    }
}

// @f4-second-body
// Q14: non-escaping constructor body so BlurFilterParams copy interleaves in BlurFilter/GlowFilter
BevelFilter::BevelFilter(const BlurFilterParams& params, float angle, float dist)
    : BlurFilterImpl(Filter_Bevel, params) {
    Angle = angle;
    Distance = dist * 20.0f;
    for (int i = 0; i < 4; i++) {
        Params.Offset.x = cosf(Angle) * Distance;
        Params.Offset.y = sinf(Angle) * Distance;
    }
}

} // namespace Render

namespace GFx {

struct StreamContext {
    const unsigned char* pData;
    size_t DataSize;
    size_t CurByteIndex;
    unsigned int CurBitIndex;

    void Align() {
        if (CurBitIndex != 0)
            ++CurByteIndex;
        CurBitIndex = 0;
    }

    unsigned char ReadU8() {
        Align();
        return pData[CurByteIndex++];
    }

    float ReadFloat() {
        Align();
        const unsigned char* p = pData + CurByteIndex;
        unsigned int v = p[3];
        v = (v << 8) | p[2];
        v = (v << 8) | p[1];
        v = (v << 8) | p[0];
        CurByteIndex += 4;
        union {
            unsigned int i;
            float f;
        } u;
        u.i = v;
        return u.f;
    }
};

template <class T>
void ReadBlurFilter(T* ps, Render::BlurFilterParams* params, float* dist, float* angle,
                    unsigned int readFlags, Render::FilterType type, unsigned int passMask);

// @f4-second-body
// Q14: same-TU non-escaping body matching GFx_FilterDesc.obj mod-ref IPA
template <>
void ReadBlurFilter<StreamContext>(StreamContext* ps, Render::BlurFilterParams* params, float* dist, float* angle,
                                   unsigned int readFlags, Render::FilterType type, unsigned int passMask) {
    params->Mode = type;
    params->Passes = passMask;
    params->BlurX = ps->ReadFloat();
    params->BlurY = ps->ReadFloat();
    if (dist) *dist = ps->ReadFloat();
    if (angle) *angle = ps->ReadFloat();
    for (unsigned int i = 0; i < readFlags; i++) {
        params->Offset.x += ps->ReadFloat();
        params->Offset.y += ps->ReadFloat();
        params->Strength += ps->ReadFloat();
        params->Colors[0].c.Red = ps->ReadU8();
        params->Colors[1].c.Alpha = ps->ReadU8();
    }
}

template <class T>
unsigned int LoadFilters(T* ps, Render::FilterSet* filters) {
    // Q14: reference local to match operand-sort index order in Convolution filter case
    StreamContext& s = *ps;
    unsigned char numFilters = s.ReadU8();
    unsigned int count = 0;
    float distance = 0.0f;
    float angle = 0.0f;
    MemoryHeap* pheap = filters ? Memory::pGlobalHeap->GetAllocHeap(filters) : Memory::pGlobalHeap;

    while (numFilters--) {
        unsigned char filterType = s.ReadU8();
        unsigned int skipBytes = 0;
        Ptr<Render::Filter> filter;
        Render::BlurFilterParams params;

        switch (filterType) {
        case 0:
            ReadBlurFilter(ps, &params, &distance, &angle, 0xD, Render::Filter_Shadow, 0x1F);
            filter.SetRaw(new (pheap) Render::ShadowFilter(params, distance, angle));
            break;
        case 1:
            ReadBlurFilter(ps, &params, 0, 0, 0, Render::Filter_Blur, 0xF8);
            filter.SetRaw(new (pheap) Render::BlurFilter(params));
            break;
        case 2:
            ReadBlurFilter(ps, &params, 0, 0, 9, Render::Filter_Glow, 0x1F);
            filter.SetRaw(new (pheap) Render::GlowFilter(params));
            break;
        case 3:
            ReadBlurFilter(ps, &params, &distance, &angle, 0xF, Render::Filter_Bevel, 0xF);
            filter.SetRaw(new (pheap) Render::BevelFilter(params, distance, angle));
            break;
        case 5:
            {
                unsigned int cols = s.ReadU8();
                unsigned int rows = s.ReadU8();
                skipBytes = rows * cols * 4 + 13;
            }
            break;
        case 6:
            {
                static const unsigned char ColorMatrixIndex[20] = {
                    0, 1, 2, 3, 16,
                    4, 5, 6, 7, 17,
                    8, 9, 10, 11, 18,
                    12, 13, 14, 15, 19
                };
                Ptr<Render::ColorMatrixFilter> cmf;
                cmf.SetRaw(new (pheap) Render::ColorMatrixFilter());
                filter = cmf;
                for (unsigned int i = 0; i < 20; i++) {
                    (*cmf)[ColorMatrixIndex[i]] = s.ReadFloat();
                }
                for (unsigned int i = 16; i < 20; i++) {
                    (*cmf)[i] *= 1.0f / 255.0f;
                }
                count++;
            }
            break;
        case 4:
        case 7:
            {
                unsigned char numColors = s.ReadU8();
                skipBytes = numColors * 4 + numColors + 19;
            }
            break;
        }

        if (filters && filter) {
            filters->AddFilter(filter);
            count++;
        }

        while (skipBytes--) {
            s.ReadU8();
        }
    }

    return count;
}

template unsigned int LoadFilters<StreamContext>(StreamContext* ps, Render::FilterSet* filters);

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14242a6b0

// @f4 0x14242af20
// Scaleform::GFx::LoadFilters<Scaleform::GFx::Stream>   gfx_filterdesc.cpp:179
namespace f4m_14242af30 {
namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr) = 0;
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

// Render filter vftables without symbol-map names.
extern const void* const DAT_142ee01c8[];   // RefCountVImpl
extern const void* const DAT_142ee01e8[];   // BlurFilter
extern const void* const DAT_142ee0228[];   // GlowFilter
// SWF colour-matrix order -> ColorMatrixFilter element index.
extern const Scaleform::UByte DAT_142f1ae60[20];
extern const float DAT_142c5b73c;   // 1.0f / 255.0f

namespace Scaleform
{
namespace Memory
{
    inline MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    inline MemoryHeap* GetHeapByAddress(const void* p) { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(p); }
}
}

inline void* operator new(size_t sz, Scaleform::MemoryHeap* pheap) { return pheap->Alloc(sz, (const Scaleform::AllocInfo*)0); }
inline void operator delete(void*, Scaleform::MemoryHeap*) {}

namespace Scaleform
{
class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

class __declspec(novtable) RefCountVImpl : public RefCountImplCore
{
public:
    RefCountVImpl() { *reinterpret_cast<const void* const**>(this) = DAT_142ee01c8; }

    void AddRef();
    void Release();
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(C* p)
    {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
    Ptr& operator=(C& obj)
    {
        if (pObject)
            pObject->Release();
        pObject = &obj;
        return *this;
    }

    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }

    C* pObject;
};

namespace Render
{
    template <class T>
    class Point
    {
    public:
        Point(T x_, T y_) : x(x_), y(y_) {}
        Point(const Point& pt) { SetPoint(pt.x, pt.y); }
        void SetPoint(T x_, T y_)
        {
            x = x_;
            y = y_;
        }

        T x;
        T y;
    };

    class Color
    {
    public:
        struct Rgb32
        {
            UByte Blue;
            UByte Green;
            UByte Red;
            UByte Alpha;
        };

        Color() {}
        void SetRGBA(UByte r, UByte g, UByte b, UByte a)
        {
            Channels.Red = r;
            Channels.Green = g;
            Channels.Blue = b;
            Channels.Alpha = a;
        }
        Color(const Color& c) { Raw = c.Raw; }
        void SetAlpha(UByte a) { Channels.Alpha = a; }

        union
        {
            Rgb32 Channels;
            unsigned int Raw;
        };
    };

    enum FilterType
    {
        Filter_Blur = 0,
        Filter_Shadow = 1,
        Filter_Glow = 2,
        Filter_Bevel = 3
    };

    struct BlurFilterParams
    {
        BlurFilterParams() : Mode(Filter_Blur), Passes(1), BlurX(100.0f), BlurY(100.0f), Offset(0, 0), Strength(1.0f)
        {
            Colors[0].SetRGBA(0, 0, 0, 255);
            Colors[1].SetRGBA(0, 0, 0, 0);
        }

        unsigned int Mode;
        unsigned int Passes;
        float BlurX;
        float BlurY;
        Point<float> Offset;
        float Strength;
        Color Colors[2];
    };

    class __declspec(novtable) Filter : public RefCountVImpl
    {
    public:
        Filter(FilterType type) : Type(type), Frozen(false) {}

        FilterType Type;
        bool Frozen;
    };

    class __declspec(novtable) BlurFilterImpl : public Filter
    {
    public:
        BlurFilterImpl(FilterType type, const BlurFilterParams& params) : Filter(type), Params(params), Distance(0), Angle(0) {}

        BlurFilterParams Params;
        float Distance;
        float Angle;
    };

    class __declspec(novtable) BlurFilter : public BlurFilterImpl
    {
    public:
        BlurFilter(const BlurFilterParams& params) : BlurFilterImpl(Filter_Blur, params)
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142ee01e8;
        }
    };

    class __declspec(novtable) GlowFilter : public BlurFilterImpl
    {
    public:
        GlowFilter(const BlurFilterParams& params) : BlurFilterImpl(Filter_Glow, params)
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142ee0228;
        }
    };

    class ShadowFilter : public BlurFilterImpl
    {
    public:
        ShadowFilter(const BlurFilterParams& params, float angle, float distance);
    };

    class BevelFilter : public BlurFilterImpl
    {
    public:
        BevelFilter(const BlurFilterParams& params, float angle, float distance);
    };

    class ColorMatrixFilter : public Filter
    {
    public:
        ColorMatrixFilter();

        float& operator[](unsigned index) { return Matrix[index]; }

        float Matrix[20];
    };

    class FilterSet
    {
    public:
        void AddFilter(Filter* filter);
    };
}

namespace GFx
{
    class Stream
    {
    public:
        void Align() { UnusedBits = 0; }
        UByte ReadU8()
        {
            Align();
            if ((int)(DataSize - Pos) < 1)
                PopulateBuffer1();
            return pBuffer[Pos++];
        }
        unsigned int ReadU32()
        {
            Align();
            if ((int)(DataSize - Pos) < 4)
                PopulateBuffer(4);
            unsigned int val = (unsigned int)pBuffer[Pos] | ((unsigned int)pBuffer[Pos + 1] << 8) | ((unsigned int)pBuffer[Pos + 2] << 16) |
                               ((unsigned int)pBuffer[Pos + 3] << 24);
            Pos += 4;
            return val;
        }
        float ReadFloat()
        {
            union
            {
                unsigned int u;
                float f;
            } v;
            v.u = ReadU32();
            return v.f;
        }

    private:
        bool PopulateBuffer(int size);
        bool PopulateBuffer1();

    public:
        void* vfptr;
        void* pLog;
        void* pParseControl;
        unsigned int ParseFlags;
        void* pInput;
        UByte CurrentByte;
        UByte UnusedBits;
        char FileName[0x10];
        void* TagStack;
        unsigned int TagStackEntryCount;
        unsigned int Pos;
        unsigned int DataSize;
        unsigned int FilePos;
        bool ResyncFile;
        UByte* pBuffer;
        unsigned int BufferSize;
    };

    enum FilterTypeSwf
    {
        Filter_DropShadow = 0,
        Filter_BlurSwf = 1,
        Filter_GlowSwf = 2,
        Filter_BevelSwf = 3,
        Filter_GradientGlow = 4,
        Filter_Convolution = 5,
        Filter_AdjustColor = 6,
        Filter_GradientBevel = 7
    };

    template <class T>
    void ReadBlurFilter(T* ps, Render::BlurFilterParams* params, float* angle, float* distance, unsigned flags, Render::FilterType type,
                        unsigned modeMask);

    // src: PC_PDB_2019 0x14242af30
    template <class T>
    unsigned LoadFilters(T* ps, Render::FilterSet* filters)
    {
        UByte filterCount = ps->ReadU8();
        unsigned numFilters = 0;
        float angle = 0, distance = 0;
        MemoryHeap* pheap = filters ? Memory::GetHeapByAddress(filters) : Memory::GetGlobalHeap();

        while (filterCount--)
        {
            FilterTypeSwf filterType = (FilterTypeSwf)ps->ReadU8();
            unsigned len = 0;
            Ptr<Render::Filter> filter;
            Render::BlurFilterParams params;

            switch (filterType)
            {
            case Filter_DropShadow:
                ReadBlurFilter(ps, &params, &angle, &distance, 0xd, Render::Filter_Shadow, 0x1f);
                filter = *new (pheap) Render::ShadowFilter(params, angle, distance);
                break;

            case Filter_BlurSwf:
                ReadBlurFilter(ps, &params, (float*)0, (float*)0, 0, Render::Filter_Blur, 0xf8);
                filter = *new (pheap) Render::BlurFilter(params);
                break;

            case Filter_GlowSwf:
                ReadBlurFilter(ps, &params, (float*)0, (float*)0, 9, Render::Filter_Glow, 0x1f);
                filter = *new (pheap) Render::GlowFilter(params);
                break;

            case Filter_BevelSwf:
                ReadBlurFilter(ps, &params, &angle, &distance, 0xf, Render::Filter_Bevel, 0xf);
                filter = *new (pheap) Render::BevelFilter(params, angle, distance);
                break;

            case Filter_Convolution:
            {
                unsigned matrixX = ps->ReadU8();
                unsigned matrixY = ps->ReadU8();
                len = 4 * matrixX * matrixY + 13;
                break;
            }

            case Filter_AdjustColor:
            {
                Render::ColorMatrixFilter* cmf = new (pheap) Render::ColorMatrixFilter();
                filter = cmf;
                for (unsigned i = 0; i < 20; i++)
                    (*cmf)[DAT_142f1ae60[i]] = ps->ReadFloat();
                (*cmf)[16] *= 1.0f / 255.0f;
                (*cmf)[17] *= 1.0f / 255.0f;
                (*cmf)[18] *= 1.0f / 255.0f;
                (*cmf)[19] *= 1.0f / 255.0f;
                numFilters++;
                cmf->Release();
                break;
            }

            case Filter_GradientGlow:
            case Filter_GradientBevel:
            {
                UByte numColors = ps->ReadU8();
                len = numColors * 5 + 19;
                break;
            }
            }

            if (filters && filter)
            {
                filters->AddFilter(filter);
                numFilters++;
            }
            while (len--)
                ps->ReadU8();
        }
        return numFilters;
    }

    template unsigned LoadFilters<Stream>(Stream* ps, Render::FilterSet* filters);

}
}
}   // namespace f4m_14242af30
