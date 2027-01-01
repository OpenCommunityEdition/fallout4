#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d9b0
// BSDiscBootSystemUtility::`scalar deleting destructor'
namespace f4m_14292d9c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSDiscBootSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSDiscBootSystemUtility
{
public:
	virtual ~BSDiscBootSystemUtility() {}

	void* BSDiscBootSystemUtility_scalar_deleting_destructor(unsigned int flags);
};

void* BSDiscBootSystemUtility::BSDiscBootSystemUtility_scalar_deleting_destructor(unsigned int flags)
{
	this->BSDiscBootSystemUtility::~BSDiscBootSystemUtility();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292d9c0
