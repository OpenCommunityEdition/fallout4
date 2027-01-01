#pragma once
#include "bsshader/bsshader.h"

class BSRenderPass;
class BSSkyShader;
class BSTriShape;
class NiColorA;
class NiPoint2;
template <class T> class NiPointer;

class BSSkyShader : public BSShader {
public:
    enum SKYSHADER_BLENDVALUE {
        SS_BLENDVALUE_MAIN,
        SS_BLENDVALUE_BLEND,
        SS_BLENDVALUE_COUNT,
    };
    BSSkyShader();
    virtual ~BSSkyShader();
    virtual void RestoreTechnique(unsigned int auiCurrentPass);
    virtual bool SetupTechnique(unsigned int auiCurrentPass);
    virtual void SetupGeometry(BSRenderPass * apCurrentPass);
    virtual void RestoreGeometry(BSRenderPass * apCurrentPass);
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
#ifdef BETAVERSION
    virtual void CreateVertexShader(unsigned int);
    virtual void CreatePixelShader(unsigned int);
#endif
    static void CreateSkyQuad(NiPointer<BSTriShape> &);
    static void SetCloudTexCoordOffset(unsigned short ausCloudLayer, NiPoint2 * apOffset) {
        if (ausCloudLayer < 32)
            pCloudTexCoordOffset[ausCloudLayer] += *apOffset;
    }
    static void ResetCloudTexcoordOffsets();
    static void SetSunBrightness(float);
    static void SetSkyBrightness(float);
    static unsigned int GetTechniqueID(unsigned int auiPass);
protected:
    static unsigned int GetTechniqueCount();
public:
    static BSSkyShader * pInstance;
    static float pLUMRamp[2];
    static NiColorA pSkyColor[3];
    static float fPlayerDepth;
    static float fSunBrightness;
    static float fSkyBrightness;
protected:
    static const unsigned int TECHNIQUE_COUNT;
    static float fBlendConstantValue;
    static const unsigned short NUMCLOUDLAYERS;
    static NiPoint2 pCloudTexCoordOffset[32];
    unsigned int uiCurrentTechnique;  // 0x118
};
