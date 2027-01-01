#include "bspathfinding/movementmanager.h"
#include "bspathfinding/movementmanager.local.h"
#include "bssystem/bsfixedstring.h"

const BSFixedString MovementManager::CurrentMovementStateInterfaceName("CurrentMovementState");

void NullMovementSelectIdleResult::OnPlayIdleResult(unsigned int auiValue, bool abValue) {}
