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
    ItemHarvested(const TESBoundObject * apItem, TESObjectREFR * apReferenceHarvested, const Actor * apBy);
    const TESBoundObject * pItemHarvested;  // 0x0
    TESObjectREFR * pReferenceHarvested;  // 0x8
    const Actor * pHarvestedBy;  // 0x10
};

}  // namespace TESHarvestEvent

class TESProduceForm : public BaseFormComponent {
public:
    TESProduceForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    virtual void InitComponent(TESForm * apOwner);
    TESBoundObject * GetProduceItem() const;
    void SetProduceItem(TESBoundObject * apObj);
    unsigned char GetProductionChance(SEASON) const;
    void SetProductionChance(SEASON, unsigned char);
    void SetAllProductionChances(unsigned char * apiChances);
    BGSSoundDescriptorForm * QHarvestSound() const;
    void SetHarvestSound(BGSSoundDescriptorForm * apSound);
    bool HandleActivate(TESObjectREFR * apItemActivated, TESObjectREFR * apActionRef) const;
    static void UpdateProduce3D(TESObjectREFR & arRef, NiAVObject * apRef3D, bool aDeferUpdate3D);
    static bool SetHarvested(TESObjectREFR * apReference, bool abHarvested);
    static const unsigned int uiComponentType;
private:
    BGSSoundDescriptorForm * pHarvestSound;  // 0x8
    TESBoundObject * pProduceItem;  // 0x10
    unsigned char iProduceChance[4];  // 0x18
};
