#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/sky/skyobject.h"

class BSShaderAccumulator;
class BSTriShape;
class GameSettingCollection;
class INISettingCollection;
class NiBillboardNode;
class NiCamera;
class NiColor;
class NiDirectionalLight;
class NiNode;
class Sky;
template <class T> class SettingT;

class Sun : public SkyObject {
protected:
    float GetSunOcclusionPercent();
    static void CalcDirectionalAmbient(NiColor & arOutColor, const NiColor & arBaseColor, const SettingT<GameSettingCollection> & arScaleSetting);
public:
    Sun();
    virtual ~Sun();
    const NiPointer<NiBillboardNode> &GetSunBaseNode() const { return spSunBaseNode; }
    const NiPointer<NiBillboardNode> &GetSunGlareNode() const { return spSunGlareNode; }
    const NiPointer<NiDirectionalLight> &GetSunLight() const { return spLight; }
    const NiPointer<NiDirectionalLight> &GetCloudSunLight() const { return spCloudLight; }
    float GetSunGlare() const;
    const NiPointer<BSTriShape> &GetSunBaseGeo() const { return spSunBase; }
    const NiPointer<BSTriShape> &GetSunGlareGeo() const { return spSunGlare; }
    const NiPointer<BSTriShape> &GetSunQueryGeo() const { return spSunQuery; }
    float GetIntensity();
    static float QSunAlphaTransTime() { return 2.0f; }
    static float QSunXExtreme() { return 4e+02f; }
    static float QSunYExtreme() { return 25.0f; }
    static float QSunShadowMinAngle();
    static float QSunShadowScale();
    void Init(NiNode * apSkyRoot);
    virtual void Update(Sky * apSky, float afSecondsPassed);
    void CalculateSunGlare(unsigned int aiTestNumber, BSShaderAccumulator * apAccumulator, NiCamera * apCamera);
    void StopSunOcclusion();
    void StartSunOcclusion();
    void RemoveTextures();
    void SetAccumulator(BSShaderAccumulator * apAccum);
protected:
    static SettingT<INISettingCollection> fSunBaseSize;
    static SettingT<INISettingCollection> fSunGlareSize;
    static SettingT<GameSettingCollection> fSunMinimumGlareScale;
    static SettingT<GameSettingCollection> fSunReduceGlareSpeed;
    static SettingT<GameSettingCollection> fSunAlphaTransTime;
    static SettingT<GameSettingCollection> fSunXExtreme;
    static SettingT<GameSettingCollection> fSunYExtreme;
    static SettingT<GameSettingCollection> fSunZExtreme;
    static SettingT<GameSettingCollection> fSunShadowMinAngle;
    static SettingT<GameSettingCollection> fSunShadowScale;
    static SettingT<GameSettingCollection> bDirectionalAmbient;
    NiPointer<NiBillboardNode> spSunBaseNode;  // 0x10
    NiPointer<NiBillboardNode> spSunGlareNode;  // 0x18
    NiPointer<BSTriShape> spSunBase;  // 0x20
    NiPointer<BSTriShape> spSunQuery;  // 0x28
    NiPointer<BSTriShape> spSunGlare;  // 0x30
    NiPointer<NiDirectionalLight> spLight;  // 0x38
    NiPointer<NiDirectionalLight> spCloudLight;  // 0x40
    float fGlareScale;  // 0x48
    bool bDoOcclusionTests;  // 0x4c
    NiPointer<BSShaderAccumulator> spSunAccumulator;  // 0x50
};
