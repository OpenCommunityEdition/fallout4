#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/regions/tesregion.h"
#include "shared/regions/tesregiondata.h"
#include "shared/regions/tesregiondataweather.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/world/tesweatherlist.h"

TESRegionDataWeather::TESRegionDataWeather() {}

TESRegionDataWeather::TESRegionDataWeather(const TESRegionDataWeather &aData) : TESRegionData(aData) {
    weatherList.CopyComponent(&aData.weatherList, false);
}

void TESRegionDataWeather::LoadRegionDataWeather(TESFile *apFile, TESRegion *apRegion) {
    TESWeatherList::LoadWeatherListChunk(&weatherList, apFile, apRegion);
}

REGION_DATA_ID TESRegionDataWeather::GetID() const {
    return REGION_DATA_WEATHER_ID;
}

TESRegionData *TESRegionDataWeather::Blend(const TESRegionData *apRegionData) const {
    TESRegionData *pCopy = Copy();
    pCopy->BlendInto(apRegionData, 2);
    return pCopy;
}
