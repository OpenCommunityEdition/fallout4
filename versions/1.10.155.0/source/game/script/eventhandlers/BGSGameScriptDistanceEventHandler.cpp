#include "bsscript/bsscriptobject.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescriptdistanceeventhandler.local.h"

namespace GameScript { namespace Internal {

void DistanceEventData::ChangeDistance(float afNewDistance) {
    fDistanceSq = afNewDistance * afNewDistance;
}

bool DistanceEventData::Matches(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apOtherObj) const {
    return pObject == apOtherObj;
}

bool DistanceEventData::UsesObject(unsigned __int64 aObject) const {
    return hObj1 == aObject || hObj2 == aObject;
}

DistanceEventData::DistanceEventData() {
    pObject = 0;
    hObj1 = 0;
    hObj2 = 0;
    fDistanceSq = 0.0f;
    eEventType = TYPE_LESS_THAN;
}

void DistanceEventData::HandleChanged(unsigned __int64 aOldObject, unsigned __int64 aNewObject) {
    if (hObj1 == aOldObject)
        hObj1 = aNewObject;
    if (hObj2 == aOldObject)
        hObj2 = aNewObject;
}

}}  // namespace GameScript::Internal
