#pragma once
#include "shared/formcomponents/tesform.h"

class TESFile;

class BGSPackIn : public TESForm {
public:
    BGSPackIn();
    virtual ~BGSPackIn();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
};
