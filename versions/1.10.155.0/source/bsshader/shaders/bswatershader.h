#pragma once
#include "bsshader/bsshader.h"

class BSRenderPass;
class BSShaderMaterial;
class BSWaterShader;
class NiColorA;
class NiTransform;
namespace BSGraphics { class ConstantGroup; }

class BSWaterShader : public BSShader {
public:
    BSWaterShader();
    virtual ~BSWaterShader();
    virtual void RestoreTechnique(unsigned int auiCurrentPass);
    virtual bool SetupTechnique(unsigned int auiCurrentPass);
    virtual void SetupMaterial(const BSShaderMaterial * apMaterial);
    virtual void RestoreMaterial(const BSShaderMaterial *);
    virtual void SetupGeometry(BSRenderPass * apCurrentPass);
    virtual void RestoreGeometry(BSRenderPass * apCurrentPass);
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
#ifdef BETAVERSION
    virtual void CreateVertexShader(unsigned int);
    virtual void CreatePixelShader(unsigned int);
#endif
    static void SetDirectionalFogPower(float afVal) { DirectionalFogPower = afVal; }
protected:
    void Shutdown();
    void GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup * apPerGeometryVS, const NiTransform & aWorld);
    void GeometrySetupConstantTextureProj(BSGraphics::ConstantGroup * apPerGeometryPS, const NiTransform & aWorld);
    void GeometrySetupConstantWorld(BSGraphics::ConstantGroup * apPerGeometryVS, const NiTransform & aWorld);
    static unsigned int GetTechniqueCount();
public:
    static BSWaterShader * pInstance;
    static NiColorA HorizonSkyColor;
    static NiColorA LowerSkyColor;
    static NiColorA UpperSkyColor;
    static NiColorA WorldSpaceDeepWaterColor;
    static NiColorA kUnderwaterFogColor;
    static NiColorA kUnderwaterFogParams;
    static bool bUnderWater;
protected:
    static const unsigned int TECHNIQUE_COUNT;
    static const int X;
    static const int Y;
    static const int Z;
    static const int W;
    static float DirectionalFogPower;
    unsigned int uiCurrentDecl;  // 0x118
    unsigned int uiCurrentTechniqueID;  // 0x11c
};
