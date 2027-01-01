#include "shared/events/bgsmiscevents.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/bgslocation.h"

BGSClearLocationEvent::BGSClearLocationEvent(BGSLocation *apLocation) {
    pLocation = apLocation;
}

BGSCureEvent::BGSCureEvent(TESForm *apInfection) {
    pInfection = apInfection;
}

BGSIncreaseLevelEvent::BGSIncreaseLevelEvent(unsigned int aiLevel) {
    iLevel = aiLevel;
}

BGSServedTime::BGSServedTime(unsigned int aiCrimegold, TESForm *apCrimeGroup, BGSLocation *apLocation, unsigned int aiDaysinJail) {
    iCrimeGold = aiCrimegold;
    pCrimeGroup = apCrimeGroup;
    iDaysInJail = aiDaysinJail;
    pLocation = apLocation;
}

BGSEscapeJailEvent::BGSEscapeJailEvent(BGSLocation *apLocation, TESForm *apCrimeGroup) {
    pLocation = apLocation;
    pCrimeGroup = apCrimeGroup;
}

BGSLocationLoadedStoryEvent::BGSLocationLoadedStoryEvent(BGSLocation *apLocation) {
    pLocation = apLocation;
}

BGSStartQuestEvent::BGSStartQuestEvent(TESForm *apQuest) {
    pQuest = apQuest;
}
