#pragma once
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"

class BGSImpactDataSet;
class TESFile;

class BGSFootstep : public TESForm {
public:
    BGSFootstep();
    void SetTag(const BSFixedString & arTag);
    const BSFixedString & QTag() const;
    void SetImpactSet(BGSImpactDataSet * apImpactSet);
    BGSImpactDataSet * QImpactSet() const;
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
private:
    BSFixedString TagString;  // 0x20
    BGSImpactDataSet * pImpactSet;  // 0x28
};
