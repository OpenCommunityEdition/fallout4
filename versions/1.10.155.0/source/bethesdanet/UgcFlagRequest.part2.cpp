#include "f4_common.h"
#include <vector>

// @f4 0x14262df70
// ??$AddKeyValue@H@JsonBuilder@_impl@bnet@@QEAAXPEBDH@Z
namespace f4m_14262df80 {
// The library's free hook (the unit frees through this pointer).
extern void (*DAT_1465a34c0)(void* pMem);

// Reasoned layout: a string with an in-place buffer; the heap block is used when it has grown past the buffer.
struct FormatBuffer {
    ~FormatBuffer()
    {
        if (pData)
            DAT_1465a34c0(pData);
    }

    const char* c_str() const { return pCapacityEnd == pData ? kInline : pData; }

    char* pData;          // 00
    char* pEnd;           // 08
    char* pCapacityEnd;   // 10
    void* pad18;          // 18
    char kInline[0x710];  // 20
};

// Formats the given value into a new buffer.
FormatBuffer detail_ToValue_ctor(int aiValue);
void impl_JsonBuilder_AddSeparator(void* apSelf, void* apArg, int aiValue);
void impl_JsonBuilder_AddKey(void* apSelf, void* apArg);
void detail_FixedString_Append(void* apSelf, const char* apText);

// src: inferred 0x14262df80 (bnet region, no symbol)
void impl_JsonBuilder_AddKeyValue(void* apSelf, void* apArg, int aiValue)
{
    impl_JsonBuilder_AddSeparator(apSelf, apArg, aiValue);
    impl_JsonBuilder_AddKey(apSelf, apArg);
    detail_FixedString_Append(apSelf, detail_ToValue_ctor(aiValue).c_str());
}
}   // namespace f4m_14262df80
