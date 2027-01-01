#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSScrapArray.h"
#include <stddef.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416ee430
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixed   bstscattertable.h:1133
namespace f4m_1416ee440 {
// Real name: BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,
// BSTSmartPointer<AnimationSpeedContour>, ...>, 8>::GetAtImpl  // src: PDB 1.10.155

struct AnimationSpeedContour;

struct SmartPtr {
	void* object;
};

struct ScatterTableBase {
	char pad[0x20];
	void* pTable;
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t data, uint32_t seed);

// BSTScatterTableKernel<...>::GetAt<BSTSmartPointer<AnimationSpeedContour> >  // src: PDB 1.10.155
bool BSTScatterTableKernel_GetAt(ScatterTableBase* table, void* pTable, uint32_t hash,
	const BSFixedString* key, SmartPtr* value);

bool BSTScatterTableBase_GetAtImpl(ScatterTableBase* self, const BSFixedString* aKey, SmartPtr* aValue) {
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, (uint64_t)aKey->pData, 0);
	return BSTScatterTableKernel_GetAt(self, self->pTable, hash, aKey, aValue);
}
}   // namespace f4m_1416ee440
