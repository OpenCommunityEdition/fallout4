#pragma once
#include "shared/regions/tesregiondata.h"
#include "shared/sharedenums.h"

class TESFile;
class TESRegionDataGrass;
class TESRegionGrassObjectList;

class TESRegionDataGrass : public TESRegionData {
public:
    virtual bool LoadRegionDataGrass(TESFile * apFile);
    virtual TESRegionGrassObjectList * GetObjectList();
    TESRegionDataGrass(const TESRegionData & aData);
    TESRegionDataGrass(const TESRegionDataGrass & aData);
    TESRegionDataGrass();
    virtual ~TESRegionDataGrass();
    virtual REGION_DATA_ID GetID() const;
    virtual TESRegionData * Copy() const;
    virtual TESRegionData * Blend(const TESRegionData * apRegionData) const;
    virtual void BlendInto(const TESRegionData * apRegionData, unsigned int aiTotalBlending);
    virtual bool Validate() const;
protected:
    TESRegionGrassObjectList * pObjects;  // 0x10
};
