#include "f4_common.h"


// @f4 0x1423e61d0
// Scaleform::Render::TextLayout::Builder::AddCursor   render_textlayout.cpp:255
namespace f4m_1423e61e0 {
extern "C" {
extern void __security_check_cookie(void* cookie);
extern void Scaleform_ArrayStaticBuffPOD_PushBack(void* array, const uint8_t& value);
}

namespace Scaleform {

namespace Render {

template <class T> struct RectData
{
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T> class Rect : public RectData<T>
{
};

class TextLayout
{
public:
    class Builder
    {
    public:
        uint8_t pad00[0x60];
        uint8_t Data[1024];

        void AddCursor(const Rect<float>& r, unsigned long color);
    };
};

// src: PC_PDB_2019 0x1423e61e0
void TextLayout::Builder::AddCursor(const Rect<float>& r, unsigned long color)
{
    uint8_t rec[0x18];

    *(unsigned int*)&rec[0] = 7;
    *(unsigned long*)&rec[4] = color;
    *(float*)&rec[8] = r.x1;
    *(float*)&rec[0xC] = r.y1;
    *(float*)&rec[0x10] = r.x2;
    *(float*)&rec[0x14] = r.y2;

    uint8_t* p = rec;
    unsigned int n = 0x18;
    while (n--)
        Scaleform_ArrayStaticBuffPOD_PushBack(Data, *p++);
}

}
}
}   // namespace f4m_1423e61e0

// @f4 0x1423e63e0
// Scaleform::Render::TextLayout::Builder::AddSelection   render_textlayout.cpp:241
namespace f4m_1423e63f0 {
// src: PC_PDB_2019 0x1423e63f0 (declaration types; members are read and written at byte offsets)

void Scaleform_ArrayStaticBuffPOD_PushBack(uint8_t*, uint8_t*);

void TextLayout_Builder_AddSelection(uint8_t* self, uint8_t* a1, uint32_t a2)
{
    uint8_t l28[24];
    uint8_t* v0;
    uint32_t v1;
    float t0;
    float t1;
    float t2;
    float t3;
    t0 = *(float*)(a1);
    t1 = *(float*)(a1 + 0x4);
    ((uint32_t*)((uint8_t*)l28))[0] = 5;
    ((uint32_t*)((uint8_t*)l28 + 0x4))[0] = a2;
    ((float*)((uint8_t*)l28 + 0x8))[0] = t0;
    t2 = *(float*)(a1 + 0x8);
    ((float*)((uint8_t*)l28 + 0xc))[0] = t1;
    t3 = *(float*)(a1 + 0xc);
    ((float*)((uint8_t*)l28 + 0x10))[0] = t2;
    ((float*)((uint8_t*)l28 + 0x14))[0] = t3;
    v0 = ((uint8_t*)l28);
    v1 = 0x18;
    do {
        Scaleform_ArrayStaticBuffPOD_PushBack((self + 0x60), v0);
        v0 = (uint8_t*)((uint64_t)v0 + (uint64_t)1);
        v1 = (v1 - 1);
    } while ((v1 != 0));
}
}   // namespace f4m_1423e63f0

// @f4 0x1423e72d0
// Scaleform::Render::TextLayout::Builder::SetNewLine   render_textlayout.cpp:234
namespace f4m_1423e72e0 {
// src: PC_PDB_2019 0x1423e72e0

namespace Scaleform {

template <class T, int Capacity, int Stat = 2>
class ArrayStaticBuffPOD {
public:
    void PushBack(const T& val);
};

namespace Render {

class TextLayout {
public:
    struct RecordNewLine {
        unsigned int Type;
        float X;
        float Y;
        char _pad[4];

        RecordNewLine(float x, float y) : Type(3), X(x), Y(y) {}
    };

    class Builder {
    public:
        char pad[96];
        Scaleform::ArrayStaticBuffPOD<unsigned char, 1024, 2> Data;

        // src: PC_PDB_2019 0x1423e72e0
        void SetNewLine(float x, float y);
    };
};

} // namespace Render
} // namespace Scaleform

void Scaleform::Render::TextLayout::Builder::SetNewLine(float x, float y)
{
    RecordNewLine rec(x, y);
    const unsigned char* p = (const unsigned char*)&rec;
    unsigned int i = 12;
    do {
        Data.PushBack(*p++);
    } while (--i);
}
}   // namespace f4m_1423e72e0
