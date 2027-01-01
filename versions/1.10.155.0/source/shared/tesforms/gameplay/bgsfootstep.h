#pragma once
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"

class BGSImpactDataSet;
class TESFile;

class BGSFootstep : public TESForm {
public:
    BGSFootstep();
    void SetTag(const BSFixedString &arTag) { TagString = arTag; }
    const BSFixedString &QTag() const { return TagString; }
    void SetImpactSet(BGSImpactDataSet *apImpactSet) { pImpactSet = apImpactSet; }
    BGSImpactDataSet *QImpactSet() const { return pImpactSet; }
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
private:
    BSFixedString TagString;
    BGSImpactDataSet *pImpactSet;
};
