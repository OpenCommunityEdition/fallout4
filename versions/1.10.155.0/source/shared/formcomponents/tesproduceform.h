#pragma once
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/sharedenums.h"

class Actor;
class BGSSoundDescriptorForm;
class NiAVObject;
class TESBoundObject;
class TESForm;
class TESObjectREFR;

namespace TESHarvestEvent {

struct ItemHarvested {
    ItemHarvested(const TESBoundObject *apItem, TESObjectREFR *apReferenceHarvested, const Actor *apBy)
        : pItemHarvested(apItem), pReferenceHarvested(apReferenceHarvested), pHarvestedBy(apBy) {}
    const TESBoundObject *pItemHarvested;
    TESObjectREFR *pReferenceHarvested;
    const Actor *pHarvestedBy;
};

}  // namespace TESHarvestEvent

class TESProduceForm : public BaseFormComponent {
public:
    TESProduceForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    virtual void InitComponent(TESForm *apOwner);
    TESBoundObject *GetProduceItem() const { return pProduceItem; }
    void SetProduceItem(TESBoundObject *apObj) { pProduceItem = apObj; }
    unsigned char GetProductionChance(SEASON) const;
    void SetProductionChance(SEASON, unsigned char);
    void SetAllProductionChances(unsigned char *apiChances) {
        if (apiChances)
            *reinterpret_cast<unsigned int *>(iProduceChance) = *reinterpret_cast<unsigned int *>(apiChances);
    }
    BGSSoundDescriptorForm *QHarvestSound() const;
    void SetHarvestSound(BGSSoundDescriptorForm *apSound) { pHarvestSound = apSound; }
    bool HandleActivate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef) const;
    static void UpdateProduce3D(TESObjectREFR &arRef, NiAVObject *apRef3D, bool aDeferUpdate3D);
    static bool SetHarvested(TESObjectREFR *apReference, bool abHarvested);
    static const unsigned int uiComponentType = 'DRPC';
private:
    BGSSoundDescriptorForm *pHarvestSound;
    TESBoundObject *pProduceItem;
    unsigned char iProduceChance[4];
};
