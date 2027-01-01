#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include <stdlib.h>
#include "BSTArray.h"
#include <math.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x140f71af0
// BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::GetRagdollPhysicsWorldFunctor>   bsanimationgraphmanager.h:157
namespace f4m_140f71b00 {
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
uint32_t RagdollSystemUtils_GetRagdollPhysicsWorldFunctor_op_call(void* context, Element* element);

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
            result = RagdollSystemUtils_GetRagdollPhysicsWorldFunctor_op_call(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_140f71b00
