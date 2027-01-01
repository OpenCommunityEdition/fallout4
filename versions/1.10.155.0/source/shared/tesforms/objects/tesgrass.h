#pragma once
#include "bsmain/xinisetting.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/objects/tesobject.h"

class INISettingCollection;
class TESFile;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class SettingT;

class TESGrass : public TESBoundObject, public TESModel {
public:
    enum GRASS_WATER_STATE {
        GWS_ABOVE_ONLY_ATLEAST,
        GWS_ABOVE_ONLY_ATMOST,
        GWS_BELOW_ONLY_ATLEAST,
        GWS_BELOW_ONLY_ATMOST,
        GWS_BOTH_ATLEAST,
        GWS_BOTH_ATMOST,
        GWS_BOTH_ATMOST_ABOVE,
        GWS_BOTH_ATMOST_BELOW,
        GWS_COUNT,
    };
    struct GRASS_DATA {
        unsigned char cDensity;
        unsigned char cMinSlopeDegrees;
        unsigned char cMaxSlopeDegrees;
        unsigned short sDistanceFromWaterLevel;
        TESGrass::GRASS_WATER_STATE eUnderwater;
        float fPositionRange;
        float fHeightRange;
        float fColorRange;
        float fWavePeriod;
        char cFlags;
    };
    virtual unsigned char GetDensity() const { return Data.cDensity; }
    virtual bool SetDensity(const unsigned char acDensity);
    virtual unsigned char GetMinSlopeDegrees() const { return Data.cMinSlopeDegrees; }
    virtual bool SetMinSlopeDegrees(const unsigned char acMinSlopeDegrees);
    virtual unsigned char GetMaxSlopeDegrees() const { return Data.cMaxSlopeDegrees; }
    virtual bool SetMaxSlopeDegrees(const unsigned char acMaxSlopeDegrees);
    virtual float GetMinSlope() const { return static_cast<float>(Data.cMinSlopeDegrees) * 0.017453292f; }
    virtual float GetMaxSlope() const { return static_cast<float>(Data.cMaxSlopeDegrees) * 0.017453292f; }
    virtual unsigned short GetDistanceFromWaterLevel() const { return Data.sDistanceFromWaterLevel; }
    virtual void SetDistanceFromWaterLevel(const unsigned short asDistanceFromWaterLevel) {
        Data.sDistanceFromWaterLevel = asDistanceFromWaterLevel;
    }
    virtual TESGrass::GRASS_WATER_STATE GetUnderwaterState() const { return Data.eUnderwater; }
    virtual void SetUnderwaterState(const TESGrass::GRASS_WATER_STATE aeUnderwater) { Data.eUnderwater = aeUnderwater; }
    virtual float GetPositionRange() const { return Data.fPositionRange; }
    virtual bool SetPositionRange(const float afRange);
    virtual float GetHeightRange() const { return Data.fHeightRange; }
    virtual bool SetHeightRange(const float afRange);
    virtual float GetColorRange() const { return Data.fColorRange; }
    virtual bool SetColorRange(const float afRange);
    virtual float GetWavePeriod() const { return Data.fWavePeriod; }
    virtual bool SetWavePeriod(const float afPeriod);
    virtual bool GetVertexLighting() const { return (Data.cFlags & 1) ? true : false; }
    virtual void SetVertexLighting(bool abFlag) {
        if (abFlag)
            Data.cFlags |= 0x1;
        else
            Data.cFlags &= ~0x1;
    }
    virtual bool GetUniformScaling() const { return (Data.cFlags & 0x2) ? true : false; }
    virtual void SetUniformScaling(bool abFlag) {
        if (abFlag)
            Data.cFlags |= 0x2;
        else
            Data.cFlags &= ~0x2;
    }
    virtual bool GetFitToSlope() const { return (Data.cFlags & 0x4) ? true : false; }
    virtual void SetFitToSlope(bool abFlag) {
        if (abFlag)
            Data.cFlags |= 0x4;
        else
            Data.cFlags &= ~0x4;
    }
protected:
    TESGrass::GRASS_DATA *GetData();
public:
    TESGrass();
    virtual ~TESGrass();
    static float GetWaveOffsetRange() { return 1.75f; }
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    static void GetTextForWaterState(TESGrass::GRASS_WATER_STATE aState, BSStringT<char, -1, DynamicMemoryManagementPol> &aOutString);
protected:
    static SettingT<INISettingCollection> fWaveOffsetRange;
    TESGrass::GRASS_DATA Data;
};
