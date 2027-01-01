// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorMelee.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) AITimer;
class __declspec(dllexport) CombatBehaviorAccessors;
class __declspec(dllexport) CombatMotionStateChangeEvent;
class __declspec(dllexport) BGSAttackData;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatevents.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/misc/bgsinteractionutils.h"

template unsigned int Find<InteractionUtils::InteractionCombatData, bool (InteractionUtils::InteractionCombatData const &, BSFixedString const &), BSScrapArrayAllocator, BSFixedString>(BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator> const &, BSFixedString const &, unsigned int, bool (&)(InteractionUtils::InteractionCombatData const &, BSFixedString const &));
template NiPointer<CombatMeleeAimController>::NiPointer<CombatMeleeAimController>();
template NiPointer<CombatMeleeAimController>::~NiPointer<CombatMeleeAimController>();
template NiPointer<CombatMeleeAimController> & NiPointer<CombatMeleeAimController>::operator=(CombatMeleeAimController *);
template CombatMeleeAimController * NiPointer<CombatMeleeAimController>::operator->() const;
template CombatMeleeAimController * NiPointer<CombatMeleeAimController>::Acquire(CombatMeleeAimController *);
template void NiPointer<CombatMeleeAimController>::Release(CombatMeleeAimController *);
