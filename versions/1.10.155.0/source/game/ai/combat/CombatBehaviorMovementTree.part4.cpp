#include "f4_common.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x141184b10
// IsEquippingItem   combatbehaviormovementtree.cpp:95
namespace f4m_141184b20 {
struct AIProcess;
struct Actor;
bool AIProcess_IsItemQueued(AIProcess *);
bool AIProcess_CurrentlyLoadingWeaponSet(AIProcess *);
bool Actor_CanDrawWeapon(Actor *);

// src: CommonLibF4 Actor::currentProcess and ActorState::weaponState.
struct EquipActorView {
  uint8_t referenceAndActorInterfaces[0x128];
  const void *stateVtable;
  uint32_t movementFlags;
  uint32_t equipmentFlags;
  uint8_t eventInterfacesAndActorData[0x300 - 0x138];
  AIProcess *currentProcess;
  bool WantsToDraw() const { return (equipmentFlags & 0x0eu) == 2; }
};
static_assert(offsetof(EquipActorView, currentProcess) == 0x300,
              "Actor process");

// src: callback negated by the combat movement tree's Wait for Equip node.
bool ShouldWaitForEquip(Actor *actor) {
  const EquipActorView *state = reinterpret_cast<const EquipActorView *>(actor);
  return AIProcess_IsItemQueued(state->currentProcess) ||
         AIProcess_CurrentlyLoadingWeaponSet(state->currentProcess) ||
         (state->WantsToDraw() && Actor_CanDrawWeapon(actor));
}
}   // namespace f4m_141184b20

// @f4 0x142bece00
// `HasInvalidLocation'::`7'::`dynamic atexit destructor for 'findValidLocationLinkName''
namespace f4m_142bece10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char findValidLocationLinkName_f;
void BSFixedString_dtor(void *object);

void HasInvalidLocation_7_destroy_findValidLocationLinkName() { BSFixedString_dtor(&findValidLocationLinkName_f); }
}   // namespace f4m_142bece10

// @f4 0x142bece10
// `CheckShouldSearch'::`5'::`dynamic atexit destructor for 'searchLinkName''
namespace f4m_142bece20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char searchLinkName_f;
void BSFixedString_dtor(void *object);

void CheckShouldSearch_5_destroy_searchLinkName() { BSFixedString_dtor(&searchLinkName_f); }
}   // namespace f4m_142bece20
