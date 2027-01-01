#include "f4_common.h"
#include <emmintrin.h>
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14233e5c0
// Scaleform::Render::ConvertVertexData_XY16i_XY32f   render_vertex.cpp:35
namespace f4m_14233e5d0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Vertex.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14233e5d0

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
}
namespace Scaleform {
struct MemAddressStub { };
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
}
namespace Scaleform { namespace Render {
struct AttributeType
{
};
struct VertexElement
{
};
}}
namespace Scaleform { namespace Render {
void    ConvertVertexData_XY16i_XY32f(const VertexElement* psourceElement, const VertexElement* pdestElement,
                                      UByte* psource, unsigned sourceSize, unsigned sourceOffset,
                                      UByte* pdest, unsigned destSize, unsigned destOffset,
                                      unsigned count, const void*)
{
    (psourceElement);(pdestElement);
    UByte* psourceEnd = psource + sourceSize * count;
    while(psource < psourceEnd)
    {
        SInt16* ps = (SInt16*)(psource + sourceOffset);
        float*  pd = (float*)(pdest + destOffset);
        pd[0] = (float)ps[0];
        pd[1] = (float)ps[1];
        pdest   += destSize;
        psource += sourceSize;
    }
}
}}
}   // namespace f4m_14233e5d0

// @f4 0x14233e640
// Scaleform::Render::ConvertVertexData_XY16i_XYZ16i   render_vertex.cpp:55
namespace f4m_14233e650 {
// src: reasoned name (Scaleform vertex conversion helper shape: element descriptors, source/destination buffers with
// stride and offset, vertex count). Copies a two-component 16-bit attribute into a three-component one, third
// component zero.

void ConvertVertexU16x2ToU16x3(const void* srcFormat, const void* dstFormat, const uint8_t* src, unsigned srcStride,
                               unsigned srcOffset, uint8_t* dst, unsigned dstStride, unsigned dstOffset, unsigned count)
{
    const uint8_t* end = src + srcStride * count;
    for (; src < end; dst += dstStride, src += srcStride) {
        const uint16_t* s = (const uint16_t*)(src + srcOffset);
        uint16_t* d = (uint16_t*)(dst + dstOffset);
        d[0] = s[0];
        d[1] = s[1];
        d[2] = 0;
    }
}
}   // namespace f4m_14233e650

// @f4 0x14233e6b0
// Scaleform::Render::ConvertVertexData_ARGB_RGBA   render_vertex.cpp:76
namespace f4m_14233e6c0 {
// src: PC_PDB_2019 0x14233e6c0

struct VertexElement;

void Scaleform_Render_ConvertVertexData_ARGB_RGBA(const VertexElement* psourceElement, const VertexElement* pdestElement, unsigned char* psource,
                   unsigned int sourceSize, unsigned int sourceOffset, unsigned char* pdest, unsigned int destSize,
                   unsigned int destOffset, unsigned int count, const void*)
{
    unsigned char* psourceEnd = psource + sourceSize * count;
    for (; psource < psourceEnd; pdest += destSize, psource += sourceSize)
    {
        unsigned char* psrc = psource + sourceOffset;
        uint32_t color = *reinterpret_cast<uint32_t*>(psrc);
        *reinterpret_cast<uint32_t*>(pdest + destOffset) =
            ((*reinterpret_cast<uint32_t*>(psrc) & 0xFF) << 16) | psrc[2] | (*reinterpret_cast<uint32_t*>(psrc) & 0xFF00FF00);
    }
}
}   // namespace f4m_14233e6c0

// @f4 0x14233e730
// Scaleform::Render::InitVertexData_U8   render_vertex.cpp:100
namespace f4m_14233e740 {
// Writes one byte at offset within each of count records of the given stride.
void Scaleform_Render_InitVertexData_U8(void* a, void* b, void* c, void* d, void* e, uint8_t* base, uint32_t stride, uint32_t offset, uint32_t count, const uint8_t* value)
{
    uint8_t* end = base + stride * count;
    uint8_t v = *value;
    for (uint8_t* p = base; p < end; p += stride)
    {
        p[offset] = v;
    }
}
}   // namespace f4m_14233e740

// @f4 0x14233e770
// Scaleform::Render::SystemVertexFormat::~SystemVertexFormat   render_vertex.cpp:431
namespace f4m_14233e780 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142eeb740;
extern "C" void Scaleform_RefCountImplCore_dtor(Obj*);
void Render_SystemVertexFormat_dtor(Obj* self) { self->m_value = &DAT_142eeb740; Scaleform_RefCountImplCore_dtor(self); }
}   // namespace f4m_14233e780

// @f4 0x14233e780
// Scaleform::SIMD::SSE::InstructionSet::Add16   sf_simd_sse.h:185
namespace f4m_14233e790 {
// src: reasoned - adds corresponding packed 16-bit integer lanes.
__m128i AddPackedWords(const __m128i* left, const __m128i* right)
{
    return _mm_add_epi16(*left, *right);
}
}   // namespace f4m_14233e790

// @f4 0x14233e790
// Scaleform::Render::ConvertIndices   render_vertex.cpp:417
namespace f4m_14233e7a0 {
extern int DAT_146591b48;
extern uint8_t DAT_146591b44;

void Scaleform_Render_ConvertIndices_SIMD(unsigned short* pdest, unsigned short* psource, unsigned int count, unsigned short delta);
void Scaleform_Render_ConvertIndices_NonOpt(unsigned short* pdest, unsigned short* psource, unsigned int count, unsigned short delta);

void Scaleform_Render_ConvertIndices(unsigned short* pdest, unsigned short* psource, unsigned int count, unsigned short delta)
{
    if ((DAT_146591b48 & 1) == 0)
    {
        DAT_146591b48 = DAT_146591b48 | 1;
        DAT_146591b44 = 1;
    }

    if (DAT_146591b44 != 0)
    {
        Scaleform_Render_ConvertIndices_SIMD(pdest, psource, count, delta);
    }
    else
    {
        Scaleform_Render_ConvertIndices_NonOpt(pdest, psource, count, delta);
    }
}
}   // namespace f4m_14233e7a0

// @f4 0x14233e7d0
// Scaleform::Render::ConvertIndices_NonOpt   render_vertex.cpp:398
namespace f4m_14233e7e0 {
void Scaleform_Render_ConvertIndices_NonOpt(uint16_t* dst, const uint16_t* src, uint32_t count, uint16_t add)
{
    switch (count & 3)
    {
    case 3:
        *dst++ = *src++ + add;
    case 2:
        *dst++ = *src++ + add;
    case 1:
        *dst++ = *src++ + add;
    }
    const uint16_t* end = src + (count & ~3u);
    while (src < end)
    {
        dst[0] = src[0] + add;
        dst[1] = src[1] + add;
        dst[2] = src[2] + add;
        dst[3] = src[3] + add;
        dst += 4;
        src += 4;
    }
}
}   // namespace f4m_14233e7e0

// @f4 0x14233e890
// Scaleform::Render::ConvertIndices_SIMD   render_vertex.cpp:357
namespace f4m_14233e8a0 {
// Scaleform_Render_ConvertIndices_SIMD: adds a 16-bit value element-wise to a 16-bit buffer.
// src: reasoned name (vectorised element-wise add).
void Scaleform_Render_ConvertIndices_NonOpt(unsigned short* dst, const unsigned short* src, uint32_t count, unsigned short addend);

void Scaleform_Render_ConvertIndices_SIMD(unsigned short* dst, const unsigned short* src, uint32_t count, unsigned short addend)
{
    if ((((uintptr_t)dst ^ (uintptr_t)src) & 15) != 0)
    {
        Scaleform_Render_ConvertIndices_NonOpt(dst, src, count, addend);
        return;
    }

    const unsigned short* send = src + count;
    unsigned short* astart = (unsigned short*)(((uintptr_t)dst + 15) & ~(uintptr_t)15);
    unsigned short* aend = (unsigned short*)(((uintptr_t)(dst + count)) & ~(uintptr_t)15);

    if (astart < aend)
    {
        while (dst < astart)
            *dst++ = (unsigned short)(*src++ + addend);

        __m128i va = _mm_set1_epi16((short)addend);
        do
        {
            __m128i v = _mm_loadu_si128((const __m128i*)src);
            _mm_stream_si128((__m128i*)dst, _mm_add_epi16(v, va));
            dst += 8;
            src += 8;
        } while (dst < aend);
    }

    while (src < send)
        *dst++ = (unsigned short)(*src++ + addend);
}
}   // namespace f4m_14233e8a0

// @f4 0x14233e940
// Scaleform::Render::ConvertVertices   render_vertex.cpp:214
namespace f4m_14233e950 {
// src: PC_PDB_2019 0x14233e950 (function name, parameter names)
// src: PDB 1.10.155 (type, struct, enum and member names of the stand-in types; layouts)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enum: the packed vertex element attribute bits)
        enum VertexElementType
        {
            VET_Argument_Flag = 0x10000,
            VET_Type_Mask = 0xffff,
            VET_Components_Mask = 0xf,
            VET_CompType_Mask = 0xf0,
            VET_CompType_Shift = 4,
            VET_Usage_Mask = 0xf00,
            VET_Usage_Shift = 8,
            VET_Index_Mask = 0xf000,
            VET_U8N = 0x10,
            VET_U8 = 0x20,
            VET_S16 = 0x30,
            VET_U16 = 0x40,
            VET_U32 = 0x50,
            VET_F32 = 0x60,
            VET_I8 = 0x70,
            VET_I16 = 0x80,
            VET_None = 0,
            VET_Pos = 0x100,
            VET_Color = 0x200,
            VET_TexCoord = 0x300,
            VET_Instance = 0x400,
            VET_XY16i = VET_Pos | VET_S16 | 2,
            VET_XYZ16i = VET_Pos | VET_S16 | 3,
            VET_XY32f = VET_Pos | VET_F32 | 2,
            VET_ColorRGBA8 = VET_Color | VET_U8N | 4,
            VET_ColorARGB8 = VET_Color | VET_U32 | 1,
            VET_Instance8 = VET_Instance | VET_U8 | 1 | VET_Argument_Flag
        };

        // src: PDB 1.10.155 (the component sizes by data type; a file-static array in the library header)
        extern unsigned VertexTypeSizes[6];

        // src: PDB 1.10.155 (struct)
        struct VertexElement
        {
            unsigned Offset;
            unsigned Attribute;

            unsigned CompSize() const
            {
                return VertexTypeSizes[((Attribute & VET_CompType_Mask) >> VET_CompType_Shift) - 1];
            }

            unsigned Size() const
            {
                return (Attribute & VET_Components_Mask) * CompSize();
            }
        };

        // src: PDB 1.10.155 (class, the vertex format's shared system object; not used here)
        class SystemVertexFormat;

        // src: PDB 1.10.155 (struct)
        struct VertexFormat
        {
            unsigned Size;
            VertexElement* pElements;
            SystemVertexFormat* pSysFormat;
        };

        // src: PC_PDB_2019 (function, copies one element of each vertex)
        void CopyVertexElements(unsigned char* source, unsigned __int64 sourceFormatSize, unsigned char* dest,
                                unsigned __int64 destFormatSize, unsigned __int64 elementSize, unsigned __int64 count);

        typedef void (*ConvertVertexDataFunc)(const VertexElement* psourceElement, const VertexElement* pdestElement,
                                              unsigned char* psource, unsigned sourceSize, unsigned sourceOffset,
                                              unsigned char* pdest, unsigned destSize, unsigned destOffset,
                                              unsigned count, const void* parg);

        // src: PDB 1.10.155 (struct)
        struct ConvertTarget
        {
            VertexElementType SourceType;
            VertexElementType TargetType;
            unsigned TargetMask;
            ConvertVertexDataFunc pConvertFunc;
        };

        extern ConvertTarget* VertexConvertTable_f[6];

        void ConvertVertices(const VertexFormat& sourceFormat, void* psource, const VertexFormat& destFormat,
                             void* pdest, unsigned count, void** pargs)
        {
            for (const VertexElement* pdestElement = destFormat.pElements; pdestElement->Attribute != VET_None; pdestElement++)
            {
                unsigned destUsage = pdestElement->Attribute & (VET_Usage_Mask | VET_Index_Mask);
                unsigned destType = pdestElement->Attribute & VET_CompType_Mask;

                if (destType == VET_I8 || destType == VET_I16)
                {
                    continue;
                }

                ConvertTarget* pconvert = VertexConvertTable_f[(pdestElement->Attribute & VET_Usage_Mask) >> VET_Usage_Shift];

                const VertexElement* psourceElement;
                for (psourceElement = sourceFormat.pElements; psourceElement->Attribute != VET_None; psourceElement++)
                {
                    if ((psourceElement->Attribute & (VET_Usage_Mask | VET_Index_Mask)) == destUsage)
                    {
                        break;
                    }
                }

                bool converted = false;
                while (pconvert->TargetType != VET_None)
                {
                    VertexElementType sourceAttribute = (VertexElementType)psourceElement->Attribute;
                    if (((pdestElement->Attribute & VET_Argument_Flag) || sourceAttribute == pconvert->SourceType)
                        && (pdestElement->Attribute & pconvert->TargetMask) == (unsigned)pconvert->TargetType)
                    {
                        pconvert->pConvertFunc(psourceElement, pdestElement, (unsigned char*)psource, sourceFormat.Size,
                                               psourceElement->Offset, (unsigned char*)pdest, destFormat.Size,
                                               pdestElement->Offset, count, pargs ? *pargs : 0);
                        converted = true;
                        break;
                    }
                    pconvert++;
                }

                if (!converted)
                {
                    CopyVertexElements((unsigned char*)psource + psourceElement->Offset, sourceFormat.Size,
                                       (unsigned char*)pdest + pdestElement->Offset, destFormat.Size,
                                       psourceElement->Size(), count);
                }
            }
        }
    }
}
}   // namespace f4m_14233e950

// @f4 0x14233ed40
// Scaleform::Render::ConvertVertices_Buffered   render_vertex.cpp:308
namespace f4m_14233ed50 {
// Scaleform_Render_ConvertVertices_Buffered: 125 bytes.
extern "C" void Scaleform_Render_ConvertVertices(void* a, uint64_t b, void* c, void* d, uint32_t e, void* f);

uint32_t Scaleform_Render_ConvertVertices_Buffered(uint32_t* p1, uint64_t* p2, uint32_t* p3, void* p4, uint64_t stack1, uint32_t* p6, void* p7)
{
    uint32_t ebp = *p3;
    uint32_t quotient = (uint32_t)(stack1 / ebp);
    uint32_t esi = quotient;
    if (esi > *p6)
        esi = *p6;
    Scaleform_Render_ConvertVertices((void*)p1, *p2, (void*)p3, p4, esi, p7);
    uint32_t eax = *p1;
    eax *= esi;
    *p2 += eax;
    *p6 -= esi;
    esi *= ebp;
    return esi;
}
}   // namespace f4m_14233ed50

// @f4 0x14233edc0
// Scaleform::Render::CopyVertexElements   render_vertex.cpp:169
namespace f4m_14233edd0 {
void Scaleform_Render_CopyVertexElements(uint8_t* src, uint64_t srcStride, uint8_t* dest, uint64_t destStride, uint64_t count, uint64_t copySize)
{
    uint8_t* srcCur = src;
    uint8_t* destCur = dest;
    uint8_t* srcEnd = src + srcStride * copySize;

    switch (count) {
    case 1:
        if (src < srcEnd) {
            do {
                uint8_t value = *srcCur;
                srcCur += srcStride;
                *destCur = value;
                destCur += destStride;
            } while (srcCur < srcEnd);
        }
        break;
    case 2:
        if (src < srcEnd) {
            do {
                uint16_t value = *(uint16_t*)srcCur;
                srcCur += srcStride;
                *(uint16_t*)destCur = value;
                destCur += destStride;
            } while (srcCur < srcEnd);
        }
        break;
    case 4:
        if (src < srcEnd) {
            do {
                uint32_t value = *(uint32_t*)srcCur;
                srcCur += srcStride;
                *(uint32_t*)destCur = value;
                destCur += destStride;
            } while (srcCur < srcEnd);
        }
        break;
    default:
        if (src < srcEnd) {
            do {
                memcpy(destCur, srcCur, count);
                srcCur += srcStride;
                destCur += destStride;
            } while (srcCur < srcEnd);
        }
        break;
    }
}
}   // namespace f4m_14233edd0

// @f4 0x14233eeb0
// Scaleform::Render::InitializeVertices   render_vertex.cpp:324
namespace f4m_14233eec0 {
namespace Scaleform
{
namespace Render
{

struct VertexElement
{
    unsigned int Offset;        // 0x00
    unsigned int Attribute;     // 0x04
};

struct VertexFormat
{
    unsigned int Size;              // 0x00
    VertexElement* pElements;       // 0x08
    void* pSysFormat;               // 0x10 (Ptr<SystemVertexFormat>)
};

typedef void (*VertexConvertFunc)(void* psource, const VertexElement* pelement, int a, int b, int c, void* pvertices,
                                  unsigned int size, unsigned int offset, unsigned int count, void* parg);

struct VertexConvertEntry
{
    unsigned int Used;              // 0x00
    unsigned int Value;             // 0x04
    unsigned int Mask;              // 0x08
    VertexConvertFunc Func;         // 0x10
};

void InitializeVertices(const VertexFormat& format, void* pvertices, unsigned int count, void** pargs);

} // namespace Render
} // namespace Scaleform

// VertexConvertTable  // src: PC_PDB_2019 data name
extern Scaleform::Render::VertexConvertEntry* VertexConvertTable_f[];

// src: PC_PDB_2019 0x14233eec0
void Scaleform::Render::InitializeVertices(const VertexFormat& format, void* pvertices, unsigned int count, void** pargs)
{
    for (const VertexElement* pelement = format.pElements; pelement->Attribute != 0; ++pelement)
    {
        unsigned int attribute = pelement->Attribute;
        if (attribute & 0x10000)
        {
            for (VertexConvertEntry* pentry = VertexConvertTable_f[(pelement->Attribute & 0xf00) >> 8]; pentry->Used != 0; ++pentry)
            {
                if ((pentry->Mask & attribute) == pentry->Value)
                {
                    pentry->Func(0, pelement, 0, 0, 0, pvertices, format.Size, pelement->Offset, count, *pargs);
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_14233eec0

// @f4 0x142b24ac0
// `dynamic initializer for 'Scaleform::Render::VertexXY16f::Format''   render_vertex.cpp:453
namespace f4m_142b24ad0 {
void destroy_Format();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Format()
{
    atexit_f(destroy_Format);
}
}   // namespace f4m_142b24ad0

// @f4 0x142b24ad0
// `dynamic initializer for 'Scaleform::Render::VertexXY16fAlpha::Format''   render_vertex.cpp:463
namespace f4m_142b24ae0 {
void destroy_Format_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Format_2()
{
    atexit_f(destroy_Format_2);
}
}   // namespace f4m_142b24ae0

// @f4 0x142b24ae0
// `dynamic initializer for 'Scaleform::Render::VertexXY16i::Format''   render_vertex.cpp:442
namespace f4m_142b24af0 {
void destroy_Format_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Format_3()
{
    atexit_f(destroy_Format_3);
}
}   // namespace f4m_142b24af0

// @f4 0x142b24af0
// `dynamic initializer for 'Scaleform::Render::VertexXY16iAlpha::Format''   render_vertex.cpp:482
namespace f4m_142b24b00 {
void destroy_Format_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Format_4()
{
    atexit_f(destroy_Format_4);
}
}   // namespace f4m_142b24b00

// @f4 0x142b24b00
// `dynamic initializer for 'Scaleform::Render::VertexXY16iC32::Format''   render_vertex.cpp:472
namespace f4m_142b24b10 {
void destroy_Format_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Format_5()
{
    atexit_f(destroy_Format_5);
}
}   // namespace f4m_142b24b10

// @f4 0x142b24b10
// `dynamic initializer for 'Scaleform::Render::VertexXY16iCF32::Format''   render_vertex.cpp:494
namespace f4m_142b24b20 {
void destroy_Format_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Format_6()
{
    atexit_f(destroy_Format_6);
}
}   // namespace f4m_142b24b20

// @f4 0x142b24b20
// `dynamic initializer for 'Scaleform::Render::VertexXY16iInstance::Format''   render_vertex.cpp:504
namespace f4m_142b24b30 {
void destroy_Format_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Format_7()
{
    atexit_f(destroy_Format_7);
}
}   // namespace f4m_142b24b30

// @f4 0x142b24b30
// `dynamic initializer for 'Scaleform::Render::VertexXY16iUV::Format''   render_vertex.cpp:513
namespace f4m_142b24b40 {
void destroy_Format_8();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Format_8()
{
    atexit_f(destroy_Format_8);
}
}   // namespace f4m_142b24b40

// @f4 0x142c01920
// `dynamic atexit destructor for 'Scaleform::Render::VertexXY16f::Format''
namespace f4m_142c01930 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_143872f30;

void Scaleform_RefCountImpl_Release(void* instance);

void destroy_Format()
{
    if (DAT_143872f30) {
        Scaleform_RefCountImpl_Release(DAT_143872f30);
    }
}
}   // namespace f4m_142c01930

// @f4 0x142c01940
// `dynamic atexit destructor for 'Scaleform::Render::VertexXY16fAlpha::Format''
namespace f4m_142c01950 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_143872f48;

void Scaleform_RefCountImpl_Release(void* instance);

void destroy_Format_2()
{
    if (DAT_143872f48) {
        Scaleform_RefCountImpl_Release(DAT_143872f48);
    }
}
}   // namespace f4m_142c01950

// @f4 0x142c01960
// `dynamic atexit destructor for 'Scaleform::Render::VertexXY16i::Format''
namespace f4m_142c01970 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_143872f18;

void Scaleform_RefCountImpl_Release(void* instance);

void destroy_Format_3()
{
    if (DAT_143872f18) {
        Scaleform_RefCountImpl_Release(DAT_143872f18);
    }
}
}   // namespace f4m_142c01970

// @f4 0x142c01980
// `dynamic atexit destructor for 'Scaleform::Render::VertexXY16iAlpha::Format''
namespace f4m_142c01990 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_143872f78;

void Scaleform_RefCountImpl_Release(void* instance);

void destroy_Format_4()
{
    if (DAT_143872f78) {
        Scaleform_RefCountImpl_Release(DAT_143872f78);
    }
}
}   // namespace f4m_142c01990

// @f4 0x142c019a0
// `dynamic atexit destructor for 'Scaleform::Render::VertexXY16iC32::Format''
namespace f4m_142c019b0 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_143872f60;

void Scaleform_RefCountImpl_Release(void* instance);

void destroy_Format_5()
{
    if (DAT_143872f60) {
        Scaleform_RefCountImpl_Release(DAT_143872f60);
    }
}
}   // namespace f4m_142c019b0

// @f4 0x142c019c0
// `dynamic atexit destructor for 'Scaleform::Render::VertexXY16iCF32::Format''
namespace f4m_142c019d0 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_143872f90;

void Scaleform_RefCountImpl_Release(void* instance);

void destroy_Format_6()
{
    if (DAT_143872f90) {
        Scaleform_RefCountImpl_Release(DAT_143872f90);
    }
}
}   // namespace f4m_142c019d0

// @f4 0x142c019e0
// `dynamic atexit destructor for 'Scaleform::Render::VertexXY16iInstance::Format''
namespace f4m_142c019f0 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_143872fa8;

void Scaleform_RefCountImpl_Release(void* instance);

void destroy_Format_7()
{
    if (DAT_143872fa8) {
        Scaleform_RefCountImpl_Release(DAT_143872fa8);
    }
}
}   // namespace f4m_142c019f0

// @f4 0x142c01a00
// `dynamic atexit destructor for 'Scaleform::Render::VertexXY16iUV::Format''
namespace f4m_142c01a10 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_143872fc0;

void Scaleform_RefCountImpl_Release(void* instance);

void destroy_Format_8()
{
    if (DAT_143872fc0) {
        Scaleform_RefCountImpl_Release(DAT_143872fc0);
    }
}
}   // namespace f4m_142c01a10
