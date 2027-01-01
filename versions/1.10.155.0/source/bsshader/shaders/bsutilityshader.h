#pragma once
#include "bsshader/bsshader.h"

class BSRenderPass;
class BSShaderMaterial;
class BSUtilityShader;
namespace BSGraphics { class ConstantGroup; }

class BSUtilityShader : public BSShader {
public:
    BSUtilityShader();
    virtual ~BSUtilityShader();
    virtual void RestoreTechnique(unsigned int auiCurrentPass);
    virtual bool SetupTechnique(unsigned int auiCurrentPass);
    virtual void SetupMaterial(const BSShaderMaterial * apMaterial);
    virtual void RestoreMaterial(const BSShaderMaterial *);
    virtual void SetupGeometry(BSRenderPass * apCurrentPass);
    void * CreateCommandBuffer(BSRenderPass * apCurrentPass);
    static void GeometrySetupShadowMapTexture(BSRenderPass * apPass, unsigned int auiLightIndex);
    static void GeometrySetupConstantShadowMap(BSRenderPass * apPass, unsigned int auiLightIndex, BSGraphics::ConstantGroup * apPixelGroup);
    static void GeometrySetupConstantShadowFade(bool abLODFade, BSGraphics::ConstantGroup * apVertexGroup, BSGraphics::ConstantGroup * apPixelGroup);
    virtual void RestoreGeometry(BSRenderPass * apCurrentPass);
    unsigned int GetShaderDeclFromID(unsigned int auiID);
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
    static unsigned int GetTechniqueCount();
    virtual unsigned int GetBonesVertexConstant() const;
#ifdef BETAVERSION
    virtual void CreateVertexShader(unsigned int);
    virtual void CreatePixelShader(unsigned int);
#endif
    static BSUtilityShader * pInstance;
protected:
    static const unsigned int TECHNIQUE_COUNT;
    static const unsigned int VERTEX_DECL_COUNT;
    static const int X;
    static const int Y;
    static const int Z;
    static const int W;
    unsigned int uiCurrentTechniqueID;  // 0x118
    unsigned int uiCurrentDecl;  // 0x11c
};
