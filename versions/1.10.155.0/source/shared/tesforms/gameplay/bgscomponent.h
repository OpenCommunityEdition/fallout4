#pragma once
#include "shared/formcomponents/bgscraftingusesound.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/tesforms/objects/tesobject.h"

class TESFile;
class TESGlobal;
class TESObjectMISC;

class BGSComponent : public TESBoundObject, public TESFullName, public TESValueForm, public BGSCraftingUseSound {
public:
    BGSComponent();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    TESObjectMISC *QScrapItem() const { return pScrapItem; }
    float GetModScrapItemScalar() const;
    static const unsigned int uiTypeID = CMPO_ID;
protected:
    TESObjectMISC *pScrapItem;
    TESGlobal *pModScrapScalar;
};
