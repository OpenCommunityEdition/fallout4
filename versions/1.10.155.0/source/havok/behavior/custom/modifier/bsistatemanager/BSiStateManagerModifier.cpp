#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/source/behavior/custom/modifier/bsistatemanager/bsistatemanagermodifier.h"

hkbStateListener *BSIStateManagerModifier::BSIStateManagerStateListener::clone() {
    return this;
}
