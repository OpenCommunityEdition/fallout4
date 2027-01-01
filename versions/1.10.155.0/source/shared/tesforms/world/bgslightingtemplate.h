#pragma once
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsdirectionalambientlightingcolors.h"
#include "shared/tesforms/world/tesobjectcell.h"

class BGSGodRays;
class NiColor;
class TESFile;

class BGSLightingTemplate : public TESForm {
public:
    BGSLightingTemplate();
    virtual ~BGSLightingTemplate();
    virtual void InitializeData();
    unsigned int GetDataAmbient();
    void GetDataAmbientColor(NiColor &acolColor);
    void SetDataAmbient(unsigned int aiVal);
    unsigned int GetDataDirectional();
    void GetDataDirectionalColor(NiColor &acolColor);
    void SetDataDirectional(unsigned int aiVal);
    unsigned int GetDataDirectionalXY();
    void SetDataDirectionalXY(unsigned int aiVal);
    unsigned int GetDataDirectionalZ();
    void SetDataDirectionalZ(unsigned int aiVal);
    float GetDataDirectionalFade();
    void SetDataDirectionalFade(float afVal);
    unsigned int GetDataFogNear();
    unsigned int GetDataFogFar();
    unsigned int GetDataFogHighNear();
    unsigned int GetDataFogHighFar();
    void GetDataFogColorNear(NiColor &acolColor);
    void GetDataFogColorFar(NiColor &acolColor);
    void GetDataFogColorHighNear(NiColor &acolColor);
    void GetDataFogColorHighFar(NiColor &acolColor);
    void SetDataFogNear(unsigned int aiVal);
    void SetDataFogFar(unsigned int aiVal);
    void SetDataFogHighNear(unsigned int aiVal);
    void SetDataFogHighFar(unsigned int aiVal);
    float GetDataFogNearColorScale();
    float GetDataFogFarColorScale();
    float GetDataFogHighNearColorScale();
    float GetDataFogHighFarColorScale();
    void SetDataFogNearColorScale(float afValue);
    void SetDataFogFarColorScale(float afValue);
    void SetDataFogHighNearColorScale(float afValue);
    void SetDataFogHighFarColorScale(float afValue);
    float GetDataFogNearPlane();
    void SetDataFogNearPlane(float afVal);
    float GetDataFogFarPlane();
    void SetDataFogFarPlane(float afVal);
    float GetDataFogHeightMid();
    void SetDataFogHeightMid(float afVal);
    float GetDataFogHeightRange();
    void SetDataFogHeightRange(float afVal);
    float GetDataFogFarHeightMid();
    void SetDataFogFarHeightMid(float afVal);
    float GetDataFogFarHeightRange();
    void SetDataFogFarHeightRange(float afVal);
    float GetDataFogPower();
    void SetDataFogPower(float afVal);
    float GetDataFogClamp();
    void SetDataFogClamp(float afVal);
    float GetDataFogHighDensityScale();
    void SetDataFogHighDensityScale(float afVal);
    float GetDataClipDist();
    void SetDataClipDist(float afVal);
    float GetDataLightFadeStart();
    void SetDataLightFadeStart(float afVal);
    float GetDataLightFadeEnd();
    void SetDataLightFadeEnd(float afVal);
    unsigned int GetDataDirectionalAmbientColor(BGSDirectionalAmbientLightingColors::ColorIndex aeAxis) const;
    float GetDataAmbientFresnel() const;
    const BGSDirectionalAmbientLightingColors &GetDirectionalAmbientData() const { return DirectionalAmbientLightingColors; }
    BGSGodRays *QGodRays() const { return pGodRays; }
    void SetGodRays(BGSGodRays *);
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
protected:
    INTERIOR_DATA Data;
    BGSGodRays *pGodRays;
    BGSDirectionalAmbientLightingColors DirectionalAmbientLightingColors;
};
