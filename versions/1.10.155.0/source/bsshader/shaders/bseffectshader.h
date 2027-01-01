#pragma once
#include <directxmath.h>
#include "bsshader/bsshader.h"

class BSEffectShader;
class BSRenderPass;
class BSShaderMaterial;
class BSShaderProperty;
class NiAlphaProperty;
class NiTransform;
namespace BSGraphics { class ConstantGroup; }

class BSEffectShader : public BSShader {
public:
    BSEffectShader();
    virtual ~BSEffectShader();
    virtual void RestoreTechnique(unsigned int auiCurrentPass);
    virtual bool SetupTechnique(unsigned int auiCurrentPass);
    virtual void SetupMaterial(const BSShaderMaterial * apMaterial);
    virtual void RestoreMaterial(const BSShaderMaterial *);
    virtual void SetupGeometry(BSRenderPass * apCurrentPass);
    virtual void RestoreGeometry(BSRenderPass * apCurrentPass);
    void SetupGeometryMembrane(BSShaderProperty * apProp, DirectX::XMMATRIX & aWorld, DirectX::XMMATRIX & aInvworld, NiAlphaProperty * apAlpha, BSGraphics::ConstantGroup * apVertexGroup, BSGraphics::ConstantGroup * apPixelGroup);
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
    static void SetBloodParams(float afFalloffThreshold, float afAlphaToRGBScale);
protected:
    void Shutdown();
    void GeometrySetupConstantModelViewProj(unsigned int, const NiTransform &);
private:
    virtual unsigned int GetBonesVertexConstant() const;
#ifdef BETAVERSION
public:
    virtual void CreateVertexShader(unsigned int);
    virtual void CreatePixelShader(unsigned int);
private:
#endif
public:
    static BSEffectShader * pInstance;
protected:
    static const int X;
    static const int Y;
    static const int Z;
    static const int W;
    static float fFalloffThreshold;
    static float fAlphaToRGBScale;
    unsigned int uiCurrentTechniqueID;  // 0x118
    unsigned int uiCurrentDecl;  // 0x11c
};
