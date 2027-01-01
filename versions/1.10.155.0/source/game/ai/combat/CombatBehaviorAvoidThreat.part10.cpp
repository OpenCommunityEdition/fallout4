#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <float.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include <type_traits>
#include <atomic>
#include <string.h>
#include "MemoryManager.h"
#include <cstdint>

// @f4 0x1410e88c0
// CombatBehaviorTreeAvoidThreat::CombatBehaviorTreeAvoidThreat   combatbehavioravoidthreat.cpp:104
namespace f4m_1410e88d0 {
extern const char DAT_142cbd698[];          // "AvoidThreat"
extern const unsigned char DAT_142d67fd0[]; // CombatBehaviorTreeAvoidThreat vftable  // src: PDB 1.10.155

extern void CombatBehaviorTree_ctor(void *thisPtr, const char *apName); // CombatBehaviorTree::CombatBehaviorTree  // src: PDB 1.10.155

// CombatBehaviorTreeAvoidThreat::CombatBehaviorTreeAvoidThreat  // src: PDB 1.10.155
void *CombatBehaviorTreeAvoidThreat_ctor(void *thisPtr)
{
    CombatBehaviorTree_ctor(thisPtr, DAT_142cbd698);
    *reinterpret_cast<const void **>(thisPtr) = DAT_142d67fd0;
    return thisPtr;
}
}   // namespace f4m_1410e88d0

// @f4 0x142abcad0
// `dynamic initializer for 'AvoidThreatTree''   combatbehavioravoidthreat.cpp:147
namespace f4m_142abcae0 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeAvoidThreat {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeAvoidThreat AvoidThreatTree_f;
// vtable of CombatBehaviorTreeAvoidThreat (src: RTTI)
extern const void* const DAT_142d67fd0[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_AvoidThreatTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "AvoidThreat": dynamic initializer of the global CombatBehaviorTreeAvoidThreat
void InitCombatBehaviorTreeAvoidThreat()
{
    CombatBehaviorTree_ctor(&AvoidThreatTree_f, "AvoidThreat");
    AvoidThreatTree_f.vtable = DAT_142d67fd0;
    atexit_f(destroy_AvoidThreatTree);
}
}   // namespace f4m_142abcae0
