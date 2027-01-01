// The inline functions and templates of headers that the original's compiler wrote out for CombatSharedPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatPathingRequest;

#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combattacticalutilities.h"

template CombatTacticalUtilities::FIND_PARTNER_FLAGS CombatFlagsT<__int64>::ConvertFlag<CombatTacticalUtilities::FIND_PARTNER_FLAGS>(__int64, CombatTacticalUtilities::FIND_PARTNER_FLAGS) const;
template bool CombatFlagsT<__int64>::CheckAll(__int64) const;
template __int64 CombatFlagsT<__int64>::GetValue(unsigned int, __int64) const;
