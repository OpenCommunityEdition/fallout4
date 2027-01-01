#pragma once
#include "bsshader/bsshader.h"

class BSParticleShader;
class BSRenderPass;
class NiTransform;
namespace BSGraphics { class ConstantGroup; }

class BSParticleShader : public BSShader {
public:
    BSParticleShader();
    virtual ~BSParticleShader();
    virtual void RestoreTechnique(unsigned int auiCurrentPass);
    virtual bool SetupTechnique(unsigned int auiCurrentPass);
    virtual void SetupGeometry(BSRenderPass * apCurrentPass);
    virtual void RestoreGeometry(BSRenderPass * apCurrentPass);
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
#ifdef BETAVERSION
    virtual void CreateVertexShader(unsigned int);
    virtual void CreatePixelShader(unsigned int);
#endif
    static void SetFOVAdjust(float afAdjust) { fFOVAdjust = afAdjust; }
    static unsigned int GetTechniqueID(unsigned int auiPass);
protected:
    void GeometrySetupConstantWorldViewProj(unsigned int auiCurrentTechnique, BSGraphics::ConstantGroup * apPerGeomVS, const NiTransform & aWorld);
    static unsigned int GetTechniqueCount();
public:
    static BSParticleShader * pInstance;
protected:
    static float fFOVAdjust;
    unsigned int uiCurrentTechniqueID;  // 0x118
};
