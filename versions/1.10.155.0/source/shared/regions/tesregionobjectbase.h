#pragma once
#include "shared/regions/tesregiondatadef.h"

class TESForm;

class TESRegionObjectBase {
public:
    virtual ~TESRegionObjectBase() {}
    virtual REGION_OBJECT_ID GetID() const = 0;
    virtual TESForm * GetObjectA() const = 0;
};
