#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <new>
#include <type_traits>

// @f4 0x1423e5d20
// Scaleform::Render::TextLayout::Builder::Builder   render_textlayout.cpp:145
namespace f4m_1423e5d30 {
struct Allocator_1423e5d30;

template <class T, int N>
struct InlineBuffer_1423e5d30
{
    void Init(Allocator_1423e5d30* a) throw()
    {
        allocator = a;
        count = 0;
        capacity = N;
        data = storage;
    }

    Allocator_1423e5d30* allocator;     // +0x00
    uint64_t count;                     // +0x08
    uint64_t capacity;                  // +0x10
    T storage[N];                       // +0x18
    T* data;
};

struct Header_1423e5d30
{
    void Init() throw() { a = 0; b = 0; flags = 0x100000; }
    uint64_t a;
    uint64_t b;
    uint32_t flags;
    uint32_t pad;
};

struct Object_1423e5d30
{
    Header_1423e5d30 h0;
    Header_1423e5d30 h1;
    uint64_t f30;
    uint32_t f38;
    uint32_t pad3c;
    uint64_t f40;
    uint64_t f48;
    uint64_t f50;
    uint64_t f58;
    InlineBuffer_1423e5d30<uint8_t, 0x400> bytes;      // 0x60
    InlineBuffer_1423e5d30<uint64_t, 0x20> a;          // 0x480
    InlineBuffer_1423e5d30<uint64_t, 0x20> b;          // 0x5a0
    InlineBuffer_1423e5d30<uint64_t, 0x20> c;          // 0x6c0
    uint64_t f7e0;
    float f7e8;
};

Object_1423e5d30* TextLayout_Builder_ctor(Object_1423e5d30* self, Allocator_1423e5d30* allocator)
{
    self->h0.Init();
    self->h1.Init();
    self->f30 = 0;
    self->f38 = 0;
    self->f40 = 0;
    self->f48 = 0;
    self->f50 = 0;
    self->f58 = 0;
    self->bytes.Init(allocator);
    self->a.Init(allocator);
    self->b.Init(allocator);
    self->c.Init(allocator);
    self->f7e0 = 0;
    self->f7e8 = 1.0f;
    return self;
}
}   // namespace f4m_1423e5d30

// @f4 0x1423e5fe0
// Scaleform::Render::TextLayout::~TextLayout   render_textlayout.cpp:53
namespace f4m_1423e5ff0 {
struct Object;
class Type_146577eb0;

struct Object
{
	char* p0;
	char pad08[0x68];
	unsigned __int64 u70;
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
	virtual void V12(unsigned __int64);
};

extern char DAT_142f0f728[];
extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
void Render_TextLayout_Clear();
void Scaleform_RefCountImplCore_dtor(Object*);

void Render_TextLayout_dtor(Object* apThis)
{
	apThis->p0 = DAT_142f0f728;
	Render_TextLayout_Clear();
	unsigned __int64 v0 = apThis->u70;
	Scaleform_Memory_pGlobalHeap->V12(v0);
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace f4m_1423e5ff0

// @f4 0x1423e60f0
// Scaleform::Render::TextLayout::`scalar deleting destructor'
namespace f4m_1423e6100 {
extern "C" void* DAT_142f0f728;
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void Render_TextLayout_Clear(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);

struct Cls_1423e6100 {
    void* vtable;
    uint8_t unk08[0x68];
    void* ptr70;
};

extern "C" Cls_1423e6100* Render_TextLayout_scalar_deleting_destructor(Cls_1423e6100* self, uint32_t flags)
{
    self->vtable = &DAT_142f0f728;
    Render_TextLayout_Clear(self);
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    typedef void (*Fn)(void*, void*);
    reinterpret_cast<Fn>(vtbl[0xC])(mgr, self->ptr70);
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        void** vtbl2 = *reinterpret_cast<void***>(mgr2);
        reinterpret_cast<Fn>(vtbl2[0xC])(mgr2, self);
    }
    return self;
}
}   // namespace f4m_1423e6100

// @f4 0x1423e6150
// Scaleform::Render::TextLayout::Builder::AddChar   render_textlayout.cpp:160
namespace f4m_1423e6160 {
extern "C" void Scaleform_ArrayStaticBuffPOD_PushBack(void* array, const uint8_t* value);

namespace Scaleform
{
    namespace Render
    {
        namespace TextLayout
        {
            class Builder
            {
            public:
                void AddChar(unsigned int glyphIndex, float advance, bool invisible, bool fauxBold, bool fauxItalic);

            private:
                uint8_t param[0x40];
                uint8_t bounds[0x10];
                uint8_t clipBox[0x10];
                uint8_t data[0x420];
                uint8_t rest[0x790];
            };
        }
    }
}

// src: PC_PDB_2019 0x1423e6160
void Scaleform::Render::TextLayout::Builder::AddChar(unsigned int glyphIndex, float advance, bool invisible, bool fauxBold, bool fauxItalic)
{
    uint8_t rec[8];
    uint8_t style = 0;
    if (invisible)
        style = 1;
    if (fauxBold)
        style = static_cast<uint8_t>(style | 2);
    if (fauxItalic)
        style = static_cast<uint8_t>(style | 4);
    rec[0] = 0;
    rec[1] = style;
    *reinterpret_cast<uint16_t*>(&rec[2]) = static_cast<uint16_t>(glyphIndex);
    *reinterpret_cast<float*>(&rec[4]) = advance;

    uint8_t* current = rec;
    for (int count = 8; count != 0; --count)
    {
        Scaleform_ArrayStaticBuffPOD_PushBack(reinterpret_cast<uint8_t*>(this) + 0x60, current);
        ++current;
    }
}
}   // namespace f4m_1423e6160

// @f4 0x1423e6270
// Scaleform::Render::TextLayout::Builder::AddImage   render_textlayout.cpp:262
namespace f4m_1423e6280 {
namespace Scaleform {
class MemoryHeap;
class RefCountImpl;

// src: reasoned layout for the array's heap and inline storage
template <class T, size_t StaticCapacity, int Stat>
class ArrayStaticBuffPOD {
public:
    void PushBack(const T& value);

    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    T StaticBuffer[StaticCapacity];
    T* pData;
};

namespace Render {
class Font;
class Image;

template <class T>
class Rect {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

class TextLayout {
public:
    class Builder {
    public:
        void AddImage(Image* img, float scaleX, float scaleY, float baseLine, float advance);

    private:
        std::aligned_storage<64, 8>::type Param;
        Rect<float> Bounds;
        Rect<float> ClipBox;
        ArrayStaticBuffPOD<unsigned char, 1024, 2> Data;
        ArrayStaticBuffPOD<Font*, 32, 2> Fonts;
        ArrayStaticBuffPOD<Image*, 32, 2> Images;
        ArrayStaticBuffPOD<RefCountImpl*, 32, 2> RefCntData;
        Font* LastFont;
        float LastScale;
    };
};

// src: reasoned name for the image record in the text layout
struct ImageRecord {
    enum { ImageType = 8 };

    unsigned Type;
    Image* pImage;
    float ScaleX;
    float ScaleY;
    float BaseLine;
    float Advance;
};

// src: PC_PDB_2019 0x1423e6280
void TextLayout::Builder::AddImage(Image* const img, float scaleX, float scaleY, float baseLine,
                                   float advance)
{
    Image* const image = img;
    ImageRecord rec;
    rec.Type = ImageRecord::ImageType;
    rec.pImage = img;
    rec.BaseLine = baseLine;
    rec.Advance = advance;
    rec.ScaleX = scaleX;
    rec.ScaleY = scaleY;

    size_t i = 0;
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&rec);
    for (unsigned remaining = sizeof(rec); remaining != 0; --remaining) {
        Data.PushBack(*bytes++);
    }

    for (; i < Images.Size; ++i) {
        if (image == Images.pData[i]) {
            return;
        }
    }
    Images.PushBack(img);
}
}
}
}   // namespace f4m_1423e6280

// @f4 0x1423e6480
// Scaleform::Render::TextLayout::Builder::AddText   render_textlayout.cpp:179
namespace f4m_1423e6490 {
namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char**);
inline unsigned long DecodeNextChar(const char** cursor) {
    const unsigned long code = DecodeNextChar_Advance0(cursor);
    if (!code)
        --*cursor;
    return code;
}
}
class MemoryHeap;
class RefCountImpl;
template<class T, int N, int Stat> class ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size, Reserved;
    T Static[N];
    T* Data;
public:
    void PushBack(const T& value);
};
namespace Render {
class Image;
class Font {
public:
    virtual ~Font();
    virtual const char* GetName() const;
    virtual int GetGlyphIndex(unsigned short code);
    virtual float GetAdvance(unsigned glyphIndex) const;
};
struct TextFieldParam { unsigned char storage[64]; };
template<class T> struct Rect { T x1, y1, x2, y2; };
class TextLayout {
    struct RecordChar {
        unsigned char Type, Flags;
        unsigned short GlyphIndex;
        float Advance;
    };
public:
    class Builder {
        TextFieldParam Param;
        Rect<float> Bounds, ClipBox;
        ArrayStaticBuffPOD<unsigned char, 1024, 2> Data;
        ArrayStaticBuffPOD<Font*, 32, 2> Fonts;
        ArrayStaticBuffPOD<Image*, 32, 2> Images;
        ArrayStaticBuffPOD<RefCountImpl*, 32, 2> RefCntData;
        Font* LastFont;
        float LastScale;
    public:
        void AddChar(unsigned glyph, float advance, bool invisible = false,
                     bool fauxBold = false, bool fauxItalic = false) {
            RecordChar record = {
                0, static_cast<unsigned char>((invisible ? 1 : 0) | (fauxBold ? 2 : 0) | (fauxItalic ? 4 : 0)),
                static_cast<unsigned short>(glyph), advance
            };
            const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&record);
            for (unsigned n = sizeof(record); n; --n)
                Data.PushBack(*bytes++);
        }
        void AddText(const char* utfStr);
    };
};

// src: PC_PDB_2019 0x1423e6490
void TextLayout::Builder::AddText(const char* utfStr) {
    while (unsigned long code = UTF8Util::DecodeNextChar(&utfStr)) {
        int glyph = LastFont->GetGlyphIndex(static_cast<unsigned short>(code));
        // Q14: Keep the font's advance before scaling it for the layout.
        float advance = LastFont->GetAdvance(glyph);
        AddChar(glyph, advance * LastScale);
    }
}
}
}
}   // namespace f4m_1423e6490

// @f4 0x1423e65b0
// Scaleform::Render::TextLayout::Builder::ChangeColor   render_textlayout.cpp:192
namespace f4m_1423e65c0 {
// src: PC_PDB_2019 0x1423e65c0
// Scaleform::Render::TextLayout::Builder::ChangeColor: appends an 8-byte
// color record (type 1 followed by the color) to the builder's byte buffer.

void Scaleform_ArrayStaticBuffPOD_PushBack(void *buffer, const unsigned char *value);

struct TextLayoutBuilderDataView
{
    unsigned char pad[0x60];
    unsigned char Data[1024 + 16];
};

void Scaleform_Render_TextLayout_Builder_ChangeColor(TextLayoutBuilderDataView *self, unsigned int color)
{
    unsigned int rec[2];
    rec[0] = 1;
    rec[1] = color;
    const unsigned char *p = reinterpret_cast<const unsigned char *>(rec);
    for (unsigned int n = 8; n != 0; --n, ++p)
    {
        Scaleform_ArrayStaticBuffPOD_PushBack(self->Data, p);
    }
}
}   // namespace f4m_1423e65c0

// @f4 0x1423e6730
// Scaleform::Render::TextLayout::Clear   render_textlayout.cpp:58
namespace f4m_1423e6740 {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls_1423e6740 {
    uint8_t unk00[0x70];
    void* unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint8_t unk88[8];
    void** unk90;
    uint64_t unk98;
    void** unk_a0;
    uint64_t unk_a8;
    void** unk_b0;
    uint64_t unk_b8;
};

extern "C" void Render_TextLayout_Clear(Cls_1423e6740* self)
{
    uint64_t i = 0;
    if (self->unk98 > 0) {
        do {
            Scaleform_RefCountImpl_Release(self->unk90[i]);
            ++i;
        } while (i < self->unk98);
    }

    i = 0;
    if (self->unk_a8 > 0) {
        do {
            void* p = self->unk_a0[i];
            void** vtbl = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtbl[2])(p);
            ++i;
        } while (i < self->unk_a8);
    }

    i = 0;
    if (self->unk_b8 > 0) {
        do {
            Scaleform_RefCountImpl_Release(self->unk_b0[i]);
            ++i;
        } while (i < self->unk_b8);
    }

    if (self->unk78 > 0 && (self->unk80 & ~1ULL) > 0) {
        void* p = self->unk70;
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(Scaleform_Memory_pGlobalHeap, p);
            self->unk70 = nullptr;
        }
        self->unk80 = 0;
    }
    self->unk78 = 0;
}
}   // namespace f4m_1423e6740

// @f4 0x1423e6b20
// Scaleform::ArrayStaticBuffPOD<unsigned char,1024,2>::PushBack   sf_arraystaticbuff.h:51
namespace f4m_1423e6b30 {
struct MemoryHeap_1423e6b30 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1423e6b30*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_1423e6b30*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1423e6b30*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_1423e6b30* Scaleform_Memory_pGlobalHeap;


struct ArrayStaticBuffPOD_1423e6b30 {
    MemoryHeap_1423e6b30* pHeap;
    size_t Size;
    size_t Reserved;
    uint8_t StaticBuff[1024];
    uint8_t* Data;

    void PushBack(const uint8_t& val);
};

// src: PC_PDB_2019 0x1423e6b30
void ArrayStaticBuffPOD_1423e6b30::PushBack(const uint8_t& val) {
    if (Size < 1024) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 1024) {
        Reserved *= 2;
        uint8_t* newData;
        if (pHeap) {
            newData = static_cast<uint8_t*>(pHeap->Alloc(Reserved * sizeof(uint8_t), 0));
        } else {
            newData = static_cast<uint8_t*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(uint8_t), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<uint8_t*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(uint8_t)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_1423e6b30

// @f4 0x1423e6c60
// Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Font *,32,2>::PushBack   sf_arraystaticbuff.h:51
namespace f4m_1423e6c70 {
struct MemoryHeap_1423e6c70 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1423e6c70*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_1423e6c70*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1423e6c70*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_1423e6c70* Scaleform_Memory_pGlobalHeap;


typedef void* ElemT_1423e6c70;
struct ArrayStaticBuffPOD_1423e6c70 {
    MemoryHeap_1423e6c70* pHeap;
    size_t Size;
    size_t Reserved;
    ElemT_1423e6c70 StaticBuff[32];
    ElemT_1423e6c70* Data;

    void PushBack(const ElemT_1423e6c70& val);
};

// src: PC_PDB_2019 0x1423e6c70
void ArrayStaticBuffPOD_1423e6c70::PushBack(const ElemT_1423e6c70& val) {
    if (Size < 32) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 32) {
        Reserved *= 2;
        ElemT_1423e6c70* newData;
        if (pHeap) {
            newData = static_cast<ElemT_1423e6c70*>(pHeap->Alloc(Reserved * sizeof(ElemT_1423e6c70), 0));
        } else {
            newData = static_cast<ElemT_1423e6c70*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(ElemT_1423e6c70), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<ElemT_1423e6c70*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(ElemT_1423e6c70)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_1423e6c70

// @f4 0x1423e6db0
// Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Image *,32,2>::PushBack   sf_arraystaticbuff.h:51
namespace f4m_1423e6dc0 {
struct MemoryHeap_1423e6dc0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1423e6dc0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_1423e6dc0*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1423e6dc0*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_1423e6dc0* Scaleform_Memory_pGlobalHeap;


typedef void* ElemT_1423e6dc0;
struct ArrayStaticBuffPOD_1423e6dc0 {
    MemoryHeap_1423e6dc0* pHeap;
    size_t Size;
    size_t Reserved;
    ElemT_1423e6dc0 StaticBuff[32];
    ElemT_1423e6dc0* Data;

    void PushBack(const ElemT_1423e6dc0& val);
};

// src: PC_PDB_2019 0x1423e6dc0
void ArrayStaticBuffPOD_1423e6dc0::PushBack(const ElemT_1423e6dc0& val) {
    if (Size < 32) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 32) {
        Reserved *= 2;
        ElemT_1423e6dc0* newData;
        if (pHeap) {
            newData = static_cast<ElemT_1423e6dc0*>(pHeap->Alloc(Reserved * sizeof(ElemT_1423e6dc0), 0));
        } else {
            newData = static_cast<ElemT_1423e6dc0*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(ElemT_1423e6dc0), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<ElemT_1423e6dc0*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(ElemT_1423e6dc0)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_1423e6dc0

// @f4 0x1423e6f00
// Scaleform::ArrayStaticBuffPOD<Scaleform::RefCountImpl *,32,2>::PushBack   sf_arraystaticbuff.h:51
namespace f4m_1423e6f10 {
struct MemoryHeap_1423e6f10 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1423e6f10*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_1423e6f10*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1423e6f10*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_1423e6f10* Scaleform_Memory_pGlobalHeap;


typedef void* ElemT_1423e6f10;
struct ArrayStaticBuffPOD_1423e6f10 {
    MemoryHeap_1423e6f10* pHeap;
    size_t Size;
    size_t Reserved;
    ElemT_1423e6f10 StaticBuff[32];
    ElemT_1423e6f10* Data;

    void PushBack(const ElemT_1423e6f10& val);
};

// src: PC_PDB_2019 0x1423e6f10
void ArrayStaticBuffPOD_1423e6f10::PushBack(const ElemT_1423e6f10& val) {
    if (Size < 32) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 32) {
        Reserved *= 2;
        ElemT_1423e6f10* newData;
        if (pHeap) {
            newData = static_cast<ElemT_1423e6f10*>(pHeap->Alloc(Reserved * sizeof(ElemT_1423e6f10), 0));
        } else {
            newData = static_cast<ElemT_1423e6f10*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(ElemT_1423e6f10), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<ElemT_1423e6f10*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(ElemT_1423e6f10)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_1423e6f10

// @f4 0x1423e7050
// Scaleform::Render::TextLayout::ReadNext   render_textlayout.cpp:129
namespace f4m_1423e7060 {
extern "C" uint32_t TextLayout_RecordSizes_f[];

struct Cls_1423e7060 {
    uint8_t unk00[0x70];
    uint8_t* data;
    uint8_t unk78[0x10];
    uint64_t size;
};

extern "C" uint64_t Render_TextLayout_ReadNext(Cls_1423e7060* self, uint64_t index, uint8_t* dest)
{
    if (index >= self->size) {
        return 0;
    }
    uint8_t* src = self->data;
    uint8_t c = src[index];
    *dest = c;
    ++dest;
    ++index;
    uint32_t count = TextLayout_RecordSizes_f[c] - 1;
    if (count != 0) {
        do {
            src = self->data;
            c = src[index];
            *dest = c;
            ++index;
            ++dest;
            --count;
        } while (count != 0);
    }
    return index;
}
}   // namespace f4m_1423e7060

// @f4 0x1423e7340
// Scaleform::Render::TextLayout::Builder::recordData   render_textlayout.cpp:152
namespace f4m_1423e7350 {
namespace Scaleform
{
struct AllocInfo;

// src: reasoned from the heap allocation interface
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* AllocSysDirect(size_t size);
    virtual void FreeSysDirect(void* ptr, size_t size);
    virtual MemoryHeap* GetAllocHeap(const void* ptr);
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* ptr, size_t size);
    virtual void Free(void* ptr);
    virtual size_t GetUsableSize(const void* ptr);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
};
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" const unsigned TextLayout_RecordSizes_f[];

namespace Scaleform
{
class RefCountImpl;

// src: PC_PDB_2019 0x1423e7350 (array type)
// src: reasoned member names from inline and heap buffer growth
template <class T, size_t StaticSize, size_t GrowFactor>
class ArrayStaticBuffPOD
{
public:
    void PushBack(const T& value)
    {
        if (Size < StaticSize)
        {
            StaticData[Size] = value;
        }
        else
        {
            if (Size == StaticSize)
            {
                Capacity *= GrowFactor;
                T* newData = static_cast<T*>(
                    Heap ? Heap->Alloc(Capacity * sizeof(T), nullptr)
                         : Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Capacity * sizeof(T), nullptr));
                DynamicData = newData;
                memcpy(newData, StaticData, sizeof(StaticData));
            }
            else if (Size >= Capacity)
            {
                Capacity *= GrowFactor;
                DynamicData = static_cast<T*>(
                    Scaleform_Memory_pGlobalHeap->Realloc(DynamicData, Capacity * sizeof(T)));
            }
            DynamicData[Size] = value;
        }
        ++Size;
    }

private:
    MemoryHeap* Heap;
    size_t Size;
    size_t Capacity;
    T StaticData[StaticSize];
    T* DynamicData;
};

namespace Render
{
class Font;
class Image;
class FontCacheHandle;

// src: reasoned from the glyph and shadow parameters
struct GlyphParam
{
    FontCacheHandle* Font;
    unsigned short GlyphIndex;
    unsigned short FontSize;
    unsigned short Flags;
    unsigned short BlurX;
    unsigned short BlurY;
    unsigned short BlurStrength;
};

struct TextFieldParam
{
    GlyphParam TextParam;
    GlyphParam ShadowParam;
    unsigned ShadowColor;
    float ShadowOffsetX;
    float ShadowOffsetY;
};

// src: reasoned coordinate names for the layout rectangle
template <class T>
struct Rect
{
    T x1;
    T y1;
    T x2;
    T y2;
};

// src: PC_PDB_2019 0x1423e7350
class TextLayout
{
public:
    class Builder
    {
        TextFieldParam Param;
        Rect<float> Bounds;
        Rect<float> ClipBox;
        ArrayStaticBuffPOD<unsigned char, 1024, 2> Data;
        ArrayStaticBuffPOD<Font*, 32, 2> Fonts;
        ArrayStaticBuffPOD<Image*, 32, 2> Images;
        ArrayStaticBuffPOD<RefCountImpl*, 32, 2> RefCntData;
        Font* LastFont;
        float LastScale;

        void recordData(const unsigned char* data);
    };
};

// src: PC_PDB_2019 0x1423e7350
void TextLayout::Builder::recordData(const unsigned char* data)
{
    unsigned size = TextLayout_RecordSizes_f[*data];
    while (size--)
        Data.PushBack(*data++);
}
}
}
}   // namespace f4m_1423e7350
