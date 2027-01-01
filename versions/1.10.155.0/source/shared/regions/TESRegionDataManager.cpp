#include "shared/regions/tesregiondata.h"
#include "shared/regions/tesregiondatagrass.h"
#include "shared/regions/tesregiondatalandscape.h"
#include "shared/regions/tesregiondatamanager.h"
#include "shared/regions/tesregiondatamap.h"
#include "shared/regions/tesregiondataobjects.h"
#include "shared/regions/tesregiondatasound.h"
#include "shared/regions/tesregiondataweather.h"
#include "shared/sharedenums.h"

TESRegionDataManager::TESRegionDataManager() : pLastLoadedRegion(0) {}

TESRegionDataObjects *TESRegionDataManager::IsRegionDataObjects(TESRegionData *apData) const {
    if (apData && apData->GetID() == REGION_DATA_OBJECTS_ID)
        return static_cast<TESRegionDataObjects *>(apData);
    return 0;
}

TESRegionDataWeather *TESRegionDataManager::IsRegionDataWeather(TESRegionData *apData) const {
    if (apData && apData->GetID() == REGION_DATA_WEATHER_ID)
        return static_cast<TESRegionDataWeather *>(apData);
    return 0;
}

TESRegionDataMap *TESRegionDataManager::IsRegionDataMap(TESRegionData *apData) const {
    if (apData && apData->GetID() == REGION_DATA_MAP_ID)
        return static_cast<TESRegionDataMap *>(apData);
    return 0;
}

TESRegionDataLandscape *TESRegionDataManager::IsRegionDataLandscape(TESRegionData *apData) const {
    if (apData && apData->GetID() == REGION_DATA_LANDSCAPE_ID)
        return static_cast<TESRegionDataLandscape *>(apData);
    return 0;
}

TESRegionDataGrass *TESRegionDataManager::IsRegionDataGrass(TESRegionData *apData) const {
    if (apData && apData->GetID() == REGION_DATA_GRASS_ID)
        return static_cast<TESRegionDataGrass *>(apData);
    return 0;
}

TESRegionDataSound *TESRegionDataManager::IsRegionDataSound(TESRegionData *apData) const {
    if (apData && apData->GetID() == REGION_DATA_SOUND_ID)
        return static_cast<TESRegionDataSound *>(apData);
    return 0;
}
