#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x142b5ea40
// Workshop::`dynamic atexit destructor for 'BuildableItemsMap''
namespace f4m_142b5ea50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436dbdb0;
void BSTScatterTableBase_dtor(void *object);

void Workshop_destroy_BuildableItemsMap() { BSTScatterTableBase_dtor(&DAT_1436dbdb0); }
}   // namespace f4m_142b5ea50

// @f4 0x142b5edc0
// Workshop::`dynamic atexit destructor for 'ScrappableItemsMap''
namespace f4m_142b5edd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436dbd80;
void BSTScatterTableBase_dtor(void *object);

void Workshop_destroy_ScrappableItemsMap() { BSTScatterTableBase_dtor(&DAT_1436dbd80); }
}   // namespace f4m_142b5edd0

// @f4 0x142b5ede0
// PowerUtils::`dynamic atexit destructor for 'SendPoweredOnC''
namespace f4m_142b5edf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SendPoweredOnC_f;
void BSFixedString_dtor(void *object);

void PowerUtils_destroy_SendPoweredOnC() { BSFixedString_dtor(&SendPoweredOnC_f); }
}   // namespace f4m_142b5edf0
