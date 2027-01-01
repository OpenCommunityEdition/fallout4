#pragma once
#include "shared/formcomponents/tesform.h"

class TESFile;

class BGSReferenceGroup : public TESForm {
public:
    BGSReferenceGroup();
    virtual ~BGSReferenceGroup();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
};
