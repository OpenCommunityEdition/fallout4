#pragma once
#include "shared/sharedenums.h"

class TESFile;
class TESRegion;
class TESRegionData;
class TESRegionDataGrass;
class TESRegionDataLandscape;
class TESRegionDataMap;
class TESRegionDataObjects;
class TESRegionDataSound;
class TESRegionDataWeather;

class TESRegionDataManager {
public:
    virtual ~TESRegionDataManager() {}
    virtual TESRegion * GetLastLoadedRegion() const { return pLastLoadedRegion; }
    virtual TESRegionData * ConstructRegionData(REGION_DATA_ID aType) const;
    virtual TESRegionDataObjects * IsRegionDataObjects(TESRegionData * apData) const;
    virtual TESRegionDataWeather * IsRegionDataWeather(TESRegionData * apData) const;
    virtual TESRegionDataMap * IsRegionDataMap(TESRegionData * apData) const;
    virtual TESRegionDataLandscape * IsRegionDataLandscape(TESRegionData * apData) const;
    virtual TESRegionDataGrass * IsRegionDataGrass(TESRegionData * apData) const;
    virtual TESRegionDataSound * IsRegionDataSound(TESRegionData * apData) const;
    virtual bool LoadRegionData(TESFile * apFile, TESRegion * apRegion);
    TESRegionDataManager();
protected:
    TESRegion * pLastLoadedRegion;  // 0x8
};
