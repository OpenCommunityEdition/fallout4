#include "f4_common.h"
#include "BSTArray.h"
#include "BSExtraData.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include <atomic>
#include "NiObject.h"
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
#include <memory>

// @f4 0x140042640
// BSScrapArray<BSTTuple<BGSKeyword *,unsigned int> >::~BSScrapArray<BSTTuple<BGSKeyword *,unsigned int> >
namespace f4m_140042640 {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_4();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBGSKeywordUintArrayScrap::BSScrapArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140042640
