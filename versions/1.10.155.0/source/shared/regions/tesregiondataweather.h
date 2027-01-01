#pragma once
#include "shared/regions/tesregiondata.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/world/tesweatherlist.h"

class TESFile;
class TESRegion;
class TESRegionDataWeather;
class TESWeather;

class TESRegionDataWeather : public TESRegionData {
public:
    virtual void LoadRegionDataWeather(TESFile * apFile, TESRegion * apRegion);
    TESRegionDataWeather(const TESRegionData & aData);
    TESRegionDataWeather(const TESRegionDataWeather & aData);
    TESRegionDataWeather();
    virtual ~TESRegionDataWeather() {}
    virtual REGION_DATA_ID GetID() const;
    TESWeather * GetRandomWeather() { return weatherList.GetRandomWeather(); }
    bool UsesWeather(TESWeather * apWeather) const { return weatherList.UsesWeather(apWeather); }
    unsigned int ListSize();
    TESWeather * GetWeatherOfType(unsigned int auiFlagNum) const { return weatherList.GetWeatherOfType(auiFlagNum); }
    virtual TESRegionData * Copy() const;
    virtual TESRegionData * Blend(const TESRegionData * apRegionData) const;
    virtual void BlendInto(const TESRegionData * apRegionData, unsigned int aiTotalBlending);
    virtual bool Validate() const;
protected:
    TESWeatherList weatherList;  // 0x10
};
