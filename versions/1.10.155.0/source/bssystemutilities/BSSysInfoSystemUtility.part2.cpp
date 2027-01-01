#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292cfb0
// BSSysInfoSystemUtility::GetLanguage   bssysinfosystemutility.cpp:62
namespace f4m_14292cfc0 {
// Returns the index of a name in the 21-entry lookup table, or 20 when not found.
extern const char* BSSysInfoSystemUtility_LanguageStringsA[21];

int BSSysInfoSystemUtility_GetLanguage(const char* name)
{
    int index = 20;
    const char* const* entry = BSSysInfoSystemUtility_LanguageStringsA;
    for (int i = 0; i < 21; ++i)
    {
        if (index != 20)
            break;
        if (_stricmp(entry[i], name) == 0)
            index = i;
    }
    return index;
}
}   // namespace f4m_14292cfc0

// @f4 0x14292d020
// BSSysInfoSystemUtility::GetEFIGSLanguage   bssysinfosystemutility.cpp:81
namespace f4m_14292d030 {
// Values up to 5 stay; 8 stays; everything else becomes 1.
int32_t BSSysInfoSystemUtility_GetEFIGSLanguage(int32_t value)
{
    if (value > 5 && value != 8) {
        value = 1;
    }
    return value;
}
}   // namespace f4m_14292d030

// @f4 0x14292d060
// BSSysInfoSystemUtility::`scalar deleting destructor'
namespace f4m_14292d070 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSSysInfoSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSSysInfoSystemUtility
{
public:
	virtual ~BSSysInfoSystemUtility() {}

	void* BSSysInfoSystemUtility_scalar_deleting_destructor(unsigned int flags);
};

void* BSSysInfoSystemUtility::BSSysInfoSystemUtility_scalar_deleting_destructor(unsigned int flags)
{
	this->BSSysInfoSystemUtility::~BSSysInfoSystemUtility();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292d070
