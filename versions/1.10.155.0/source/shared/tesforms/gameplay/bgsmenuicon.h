#pragma once
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesicon.h"

class TESFile;

class BGSMenuIcon : public TESForm, public TESIcon {
public:
    BGSMenuIcon();
    virtual ~BGSMenuIcon();
    virtual bool Load(TESFile * apFile);
};
