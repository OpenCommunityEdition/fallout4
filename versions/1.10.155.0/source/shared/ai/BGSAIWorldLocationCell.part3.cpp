#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <float.h>

// @f4 0x140007810
// BGSLoadGameBuffer::LoadFormID<TESObjectCELL>   bgsloadgamebuffer.h:123
namespace f4m_140007810 {
// Reads a form ID, looks the form up and hands it back as a cell (null when it is not one); returns whether the
// read succeeded.

typedef unsigned int uint32_t;

class TESObjectCELL : public TESForm  // src: RTTI
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);  // looks a form up by its form ID

class FormReader
{
public:
    bool BGSLoadGameBuffer_LoadFormID(uint32_t& formID);  // reads a form ID
    bool BGSLoadGameBuffer_LoadFormID_2(TESObjectCELL*& cell);
};

bool FormReader::BGSLoadGameBuffer_LoadFormID_2(TESObjectCELL*& cell)
{
    uint32_t formID = 0;
    bool read = BGSLoadGameBuffer_LoadFormID(formID);
    cell = dynamic_cast<TESObjectCELL*>(TESForm_GetFormByNumericID(formID));
    return read;
}
}   // namespace f4m_140007810
