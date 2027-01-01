#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboyobject.h"

class BGSPerk;
class BSFixedString;
class BSTArrayHeapAllocator;
class PipboyArray;
class PipboyObject;
class PipboyPerksData;
class PipboyThrottleManager;
template <class T> class BSTEventSource;
namespace PerkValueEvents { struct PerkValueChangedEvent; }

class PipboyPerksData : public PipboyDataGroup, private BSTEventSink<PerkValueEvents::PerkValueChangedEvent> {
public:
    static void GetPerkRankInfo(const BGSPerk *apPerk, const BGSPerk *&arLowestPerkInChain, unsigned int &aruiHighestEquippedRank,
                                unsigned int &aruiRankCount);
private:
    PipboyPerksData(const PipboyPerksData &);
public:
    PipboyPerksData(PipboyThrottleManager &arThrottleManager, PipboyArray &arPerkChains);

    template <class Functor>
    void ForEachPerkChain(const Functor &arFunc) const {
        for (unsigned int i = 0; i < rPerkChains.GetSize(); ++i)
            arFunc(rPerkChains.GetElement<PipboyObject>(i));
    }

    virtual void Populate(bool);
    virtual void DoClearData();
    virtual void DoClearSink();
protected:
    virtual BSEventNotifyControl ProcessEvent(const PerkValueEvents::PerkValueChangedEvent &,
                                              BSTEventSource<PerkValueEvents::PerkValueChangedEvent> *);
private:
    void UpdatePerkChainRank(PipboyObject &arPerkChain, unsigned int auiNewRank);
    static const char *GetPerkChainName(const BGSPerk *apRootPerk);
    PipboyPerksData & operator=(const PipboyPerksData &);
public:
    static const BSFixedString PerkChainNameKeySC;
    static const BSFixedString PerkChainRankKeySC;
    static const BSFixedString PerkChainMaxRankKeySC;
    static const BSFixedString PerkChainClipKeySC;
    static const BSFixedString PerkChainSWFFileKeySC;
    static const BSFixedString PerkChainPerksKeySC;
    static const BSFixedString PerkChainListVisibilityKeySC;
    static const BSFixedString PerkDescriptionKeySC;
private:
    static const bool bShowMagPerksInPerkListSC;
    PipboyArray &rPerkChains;
    BSTArray<const BGSPerk *, BSTArrayHeapAllocator> PerkChainRoots;
    BSTArray<PipboyObject *, BSTArrayHeapAllocator> PerksArray;
};
