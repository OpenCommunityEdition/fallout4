#pragma once
#include "shared/sharedenums.h"

class TESRegion;
class TESRegionData;
struct REGION_DATA_BASE;

struct REGION_DATA_BASE {
    REGION_DATA_ID iDataTypeID;  // 0x0
    bool bOverride;  // 0x4
    unsigned char cPriority;  // 0x5
};

class TESRegionData {
public:
    virtual ~TESRegionData();
    virtual bool LoadRegionData(REGION_DATA_BASE * apData);
    virtual void Initialize(TESRegion *) {}
    virtual REGION_DATA_ID GetID() const = 0;
    virtual TESRegionData * Copy() const = 0;
    virtual TESRegionData * Blend(const TESRegionData *) const = 0;
    virtual void BlendInto(const TESRegionData *, unsigned int) = 0;
    virtual bool Validate() const = 0;
    TESRegionData(const TESRegionData & aData);
    TESRegionData();
    bool GetOverride() const { return bOverride; }
    void SetOverride(const bool abNewOverride) { bOverride = abNewOverride; }
    bool GetIgnore() const { return bIgnore; }
    void SetIgnore(const bool);
    unsigned char GetPriority() const { return cPriority; }
    bool SetPriority(unsigned char acPriority);
protected:
    bool bOverride;  // 0x8
    bool bIgnore;  // 0x9
    unsigned char cPriority;  // 0xa
};
