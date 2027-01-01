#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "Setting.h"
#include <math.h>
#include <string.h>
#include <atomic>
#include "TESForm.h"
#include "BSSpinLock.h"

// @f4 0x1406569b0
// BSTArray<TESObjectSTAT *,BSTArrayHeapAllocator>::ForEach<TESWeather::SkyStaticFunctor>   bstarray.h:688
namespace f4m_1406569c0 {
class Item;

class Visitor
{
public:
    virtual uint32_t unknown000(Item* item);
};

class ItemArray
{
public:
    uint32_t BSTArray_ForEach(Visitor* visitor);

    Item** data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach(Visitor* visitor)
{
    uint32_t result = 1;
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        result = visitor->unknown000(*element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1406569c0

// @f4 0x140656b50
// BGSLoadGameBuffer::LoadFormID<TESWeather>   bgsloadgamebuffer.h:123
namespace f4m_140656b60 {
// src: RTTI
class TESWeather : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESWeather; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_4(Reader* reader, TESWeather** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESWeather*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140656b60
