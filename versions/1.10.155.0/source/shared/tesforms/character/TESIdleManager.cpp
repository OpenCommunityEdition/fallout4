#include "shared/tesforms/character/tesidlemanager.h"
#include "shared/tesforms/character/tesidlemanager.local.h"

ConditionItemIsTrueForActivateObjectCheck::ConditionItemIsTrueForActivateObjectCheck(const EVENT_COLLECT_FILTER *apFilter) : pFilter(apFilter) {}

namespace {

bool ObjectEventFinder::QSuccess() const {
    return bSuccess;
}

}  // namespace
