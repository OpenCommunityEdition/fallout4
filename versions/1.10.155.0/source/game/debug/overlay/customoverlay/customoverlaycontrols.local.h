#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlaycontrols.h"

namespace CustomOverlay { namespace {

class FactoryMap : public BSTSingletonImplicit<FactoryMap> {
public:
    FactoryMap();
    void Register(const BSFixedString &asName, IControlFactory *apFactory);
    void Unregister(const BSFixedString &asName);
    IControlFactory *GetFactory(const BSFixedString &asName);
private:
    BSTHashMap<BSFixedString, IControlFactory *> Factories;
};

}}  // namespace CustomOverlay
