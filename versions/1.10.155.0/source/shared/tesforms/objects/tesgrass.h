#pragma once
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
        unsigned char cDensity;  // 0x0
        unsigned char cMinSlopeDegrees;  // 0x1
        unsigned char cMaxSlopeDegrees;  // 0x2
        unsigned short sDistanceFromWaterLevel;  // 0x4
        TESGrass::GRASS_WATER_STATE eUnderwater;  // 0x8
        float fPositionRange;  // 0xc
        float fHeightRange;  // 0x10
        float fColorRange;  // 0x14
        float fWavePeriod;  // 0x18
        char cFlags;  // 0x1c
    };
    virtual unsigned char GetDensity() const;
    virtual bool SetDensity(const unsigned char acDensity);
    virtual unsigned char GetMinSlopeDegrees() const;
    virtual bool SetMinSlopeDegrees(const unsigned char acMinSlopeDegrees);
    virtual unsigned char GetMaxSlopeDegrees() const;
    virtual bool SetMaxSlopeDegrees(const unsigned char acMaxSlopeDegrees);
    virtual float GetMinSlope() const;
    virtual float GetMaxSlope() const;
    virtual unsigned short GetDistanceFromWaterLevel() const;
    virtual void SetDistanceFromWaterLevel(const unsigned short asDistanceFromWaterLevel);
    virtual TESGrass::GRASS_WATER_STATE GetUnderwaterState() const;
    virtual void SetUnderwaterState(const TESGrass::GRASS_WATER_STATE aeUnderwater);
    virtual float GetPositionRange() const;
    virtual bool SetPositionRange(const float afRange);
    virtual float GetHeightRange() const;
    virtual bool SetHeightRange(const float afRange);
    virtual float GetColorRange() const;
    virtual bool SetColorRange(const float afRange);
    virtual float GetWavePeriod() const;
    virtual bool SetWavePeriod(const float afPeriod);
    virtual bool GetVertexLighting() const;
    virtual void SetVertexLighting(bool abFlag);
    virtual bool GetUniformScaling() const;
    virtual void SetUniformScaling(bool abFlag);
    virtual bool GetFitToSlope() const;
    virtual void SetFitToSlope(bool abFlag);
protected:
    TESGrass::GRASS_DATA * GetData();
public:
    TESGrass();
    virtual ~TESGrass();
    static float GetWaveOffsetRange();
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    static void GetTextForWaterState(TESGrass::GRASS_WATER_STATE aState, BSStringT<char, -1, DynamicMemoryManagementPol> & aOutString);
protected:
    static SettingT<INISettingCollection> fWaveOffsetRange;
    TESGrass::GRASS_DATA Data;  // 0x98
};
