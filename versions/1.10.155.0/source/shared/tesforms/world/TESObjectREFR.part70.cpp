#include "f4_common.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <stdint.h>
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include <string.h>
#include <stdlib.h>
#include <new>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "ENUM_FORM_ID.h"
#include "BSScrapArray.h"
#include "NiObject.h"
#include "Setting.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include "BSExtraData.h"
#include <float.h>
#include "TESObjectREFR.h"
#include <type_traits>
#include <utility>

// @f4 0x14041d990
// BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::SetUnlockedBoneConstraintsEnabledFunctor>   bsanimationgraphmanager.h:157
namespace f4m_14041d9a0 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor_op_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS; etMemContextS = value; }
    ~TagScope() { etMemContextS = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager_ForEachAnimationGraph(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor_op_call(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_14041d9a0
