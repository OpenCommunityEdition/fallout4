#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "shared/formcomponents/tesform.h"

class TESFile;
class TESRegionDataList;
class TESRegionPointList;
class TESWeather;
class TESWorldSpace;
template <class T> class BSSimpleList;

class TESRegion : public TESForm {
public:
    virtual bool Validate();
    TESRegion();
    virtual ~TESRegion();
    virtual bool Load(TESFile * apFile);
    virtual void ClearData();
    virtual void InitItemImpl();
    TESRegionDataList * GetRegionDataList();
    BSSimpleList<TESRegionPointList *> * GetRegionPointLists() const;
    TESWorldSpace * GetWorldSpace() const;
    void SetWorldSpace(TESWorldSpace * apWorldSpace);
    TESWeather * GetWeatherOfType(unsigned int auiFlagNum) const;
    TESWeather * GetCurrentWeather() const;
    void SetCurrentWeather(TESWeather * apWeather);
    TESWeather * SelectWeather() const;
    bool UsesWeather(TESWeather * apWeather) const;
    float GetRegionMinX();
    float GetRegionMaxX();
    float GetRegionMinY();
    float GetRegionMaxY();
    NiColor * GetEmittanceColor();
    float QLODDistanceModifier() const;
    void SetLODDistanceModifier(float);
    float QOcclusionAccuracy() const;
    void SetOcclusionAccuracy(float);
protected:
    TESRegionDataList * pDataList;  // 0x20
    BSSimpleList<TESRegionPointList *> * pPointLists;  // 0x28
    TESWorldSpace * pWorldSpace;  // 0x30
    TESWeather * pCurrentWeather;  // 0x38
    NiColor EmittanceColor;  // 0x40
    float LODDistanceModifier;  // 0x4c
    float OcclusionAccuracy;  // 0x50
};
