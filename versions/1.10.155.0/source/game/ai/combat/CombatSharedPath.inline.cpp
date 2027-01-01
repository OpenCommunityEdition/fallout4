// The inline functions and templates of headers that the original's compiler wrote out for CombatSharedPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatPathingRequest;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/ai/combat/combatsharedpath.inl"
#include "game/ai/combat/combattacticalutilities.h"

template CombatTacticalUtilities::FIND_PARTNER_FLAGS CombatFlagsT<__int64>::ConvertFlag<CombatTacticalUtilities::FIND_PARTNER_FLAGS>(__int64, CombatTacticalUtilities::FIND_PARTNER_FLAGS) const;
template bool CombatEventSource::IsEventRegistered<CombatMovementRequestEvent const>() const;
template bool CombatEventSource::IsRegistered<CombatMovementRequestEvent const>(CombatDelegateBase const &) const;
template bool CombatEventSource::Notify<CombatMovementRequestEvent>(CombatMovementRequestEvent const &);
template bool CombatEventSource::NotifyInternal<CombatMovementRequestEvent const>(CombatMovementRequestEvent const &);
template void CombatDelegate<void (CombatMovementRequestEvent const &)>::operator()(CombatMovementRequestEvent const &) const;
template bool CombatFlagsT<__int64>::CheckAll(__int64) const;
template __int64 CombatFlagsT<__int64>::GetValue(unsigned int, __int64) const;
