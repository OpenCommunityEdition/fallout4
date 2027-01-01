#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <math.h>
#include <new>
#include "Actor.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"

// @f4 0x14070e580
// BGSLoadGameBuffer::LoadFormID<MagicItem>   bgsloadgamebuffer.h:123
namespace f4m_14070e590 {
// BGSLoadGameBuffer_LoadFormID: reads a form ID from the save stream and resolves it to a MagicItem (null when
// the form is missing or not a MagicItem). Returns whether the read succeeded.

class MagicItem : public TESForm
{
};

class LoadStream;

bool BGSLoadGameBuffer_LoadFormID_2(LoadStream* a_stream, unsigned int* a_formID);
TESForm* TESForm_GetFormByNumericID(unsigned int a_formID);

bool BGSLoadGameBuffer_LoadFormID(LoadStream* a_stream, MagicItem** a_item)
{
    unsigned int formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID_2(a_stream, &formID);
    *a_item = dynamic_cast<MagicItem*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_14070e590
