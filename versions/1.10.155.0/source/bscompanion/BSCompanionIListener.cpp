#include "bscompanion/bscompaniondirectlistener.h"
#include "bscompanion/bscompanionilistener.h"
#include "bscore/memorymanager.h"

BSCompanionIListener::~BSCompanionIListener() {}

BSCompanionIListener *BSCompanionIListener::Create() {
    return new BSCompanionDirectListener;
}
