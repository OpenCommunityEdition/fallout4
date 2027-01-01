#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/scopedhudinventorychangemessagehelper.h"
#include "shared/tesforms/objects/tesobject.h"

HUDInventoryChangeMessageEvent::HUDInventoryChangeMessageEvent(TESBoundObject *apBoundObject, const char *apFullDisplayName,
                                                               unsigned int aCount,
                                                               HUDInventoryChangeMessageEvent::ItemChangeType aeChangeType) :
                                                               pBoundObject(apBoundObject), FullDisplayName(apFullDisplayName),
                                                               Count(aCount), eChangeType(aeChangeType) {}

bool HUDInventoryChangeMessageEvent::MatchesDisplayName(const HUDInventoryChangeMessageEvent &arLHS,
                                                        const HUDInventoryChangeMessageEvent &arRHS) {
    return arLHS.FullDisplayName == arRHS.FullDisplayName;
}

ScopedHUDInventoryChangeMessageHelper::ScopedHUDInventoryChangeMessageHelper(TESBoundObject *apBoundObject) : pBoundObject(apBoundObject) {}
