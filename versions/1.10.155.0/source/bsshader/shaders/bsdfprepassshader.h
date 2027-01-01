#pragma once
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bsshader.h"

class BSDFPrePassShader;
class BSRenderPass;
class BSShaderMaterial;

class BSDFPrePassShader : public BSShader {
public:
    static void KillSDM();
    static void InitChargenBoneTintTextures();
    static void FreeChargenBoneTintTextures();
    BSDFPrePassShader();
    virtual ~BSDFPrePassShader();
    virtual void RestoreTechnique(unsigned int auiCurrentPass);
    virtual bool SetupTechnique(unsigned int auiCurrentPass);
    virtual void SetupMaterial(const BSShaderMaterial * apMaterial);
    virtual void RestoreMaterial(const BSShaderMaterial *);
    virtual void SetupMaterialSecondary(const BSShaderMaterial * apMaterial);
    virtual void SetupGeometry(BSRenderPass * apCurrentPass);
    void * CreateCommandBuffer(BSRenderPass * apCurrentPass);
    virtual void RestoreGeometry(BSRenderPass * apCurrentPass);
    unsigned int GetShaderDeclFromID(unsigned int auiID);
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
    static void SetForceZWrites(bool aEnable);
    static void SetDefaultZMode(BSGraphics::DepthStencilDepthMode aMode);
protected:
    virtual unsigned int GetBonesVertexConstant() const;
#ifdef BETAVERSION
public:
    virtual void CreateVertexShader(unsigned int);
    virtual void CreateHullShader(unsigned int);
    virtual void CreateDomainShader(unsigned int);
    virtual void CreatePixelShader(unsigned int);
protected:
#endif
public:
    static BSDFPrePassShader * pInstance;
protected:
    static const unsigned int VERTEX_DECL_COUNT;
    static const int X;
    static const int Y;
    static const int Z;
    static const int W;
    unsigned int uiCurrentTechniqueID;  // 0x118
    unsigned int uiCurrentDecl;  // 0x11c
#ifdef BETAVERSION
public:
    static void ToggleAlphaTestGeometryEnabled();
#endif
};
