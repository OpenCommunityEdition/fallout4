#pragma once
#include "shared/misc/bgslocalizedstring.h"
#include "shared/regions/tesregiondata.h"
#include "shared/sharedenums.h"

class TESFile;
class TESRegionDataMap;

class TESRegionDataMap : public TESRegionData {
public:
    TESRegionDataMap(const TESRegionData & aData);
    TESRegionDataMap(const TESRegionDataMap & aData);
    TESRegionDataMap();
    virtual ~TESRegionDataMap();
    bool LoadRegionDataMap(TESFile * apFile);
    virtual REGION_DATA_ID GetID() const;
    const BGSLocalizedString & QMapName() const { return MapName; }
    void SetMapName(const BGSLocalizedString &arName) { MapName = arName; }
    virtual TESRegionData * Copy() const;
    virtual TESRegionData * Blend(const TESRegionData * apRegionData) const;
    virtual void BlendInto(const TESRegionData * apRegionData, unsigned int aiTotalBlending);
    virtual bool Validate() const;
protected:
    BGSLocalizedString MapName;  // 0x10
};
