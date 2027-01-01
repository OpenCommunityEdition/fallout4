#pragma once
#include <directxmath.h>
#include "bscore/bsthashmap.h"
#include "bsshader/bsshader.h"

class BSLightingShader;
class BSLightingShaderMaterialBase;
class BSLightingShaderMaterialLandscape;
class BSLightingShaderProperty;
class BSMultiIndexTriShape;
class BSRenderPass;
class BSShaderMaterial;
class BSTArrayHeapAllocator;
class NiColor;
class NiColorA;
class NiMatrix3;
class NiPoint3;
class NiTexture;
class NiTransform;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
namespace BSGraphics { class ConstantGroup; }

class BSLightingShader : public BSShader {
public:
    enum Space {
        WORLDSPACE,
        MODELSPACE,
    };
    BSLightingShader();
    virtual ~BSLightingShader();
    virtual void RestoreTechnique(unsigned int auiCurrentPass);
    virtual bool SetupTechnique(unsigned int auiCurrentPass);
    virtual void SetupMaterial(const BSShaderMaterial * apMaterial);
    virtual void RestoreMaterial(const BSShaderMaterial *);
    virtual void SetupGeometry(BSRenderPass * apCurrentPass);
    virtual void RestoreGeometry(BSRenderPass * apCurrentPass);
    unsigned int FindLoadedTechniqueID(unsigned int auiID);
    void IncrementFrameID();
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
protected:
    void CreateVertexDecls();
    void DeleteVertexDecls();
    void Shutdown();
    static void GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup * apPerGeometryVS, const NiTransform & aWorld);
    static void GeometrySetupConstantWorld(BSGraphics::ConstantGroup * apPerGeometryVS, const NiTransform & aWorld);
    static void GeometrySetupConstantDirectionalLight(BSGraphics::ConstantGroup * apPerGeometryPS, BSRenderPass * apPass, DirectX::XMMATRIX & aInvworld, BSLightingShader::Space aeSpace);
    static void GeometrySetupConstantDirectionalAmbientLight(BSGraphics::ConstantGroup * apPerGeometryPS, const NiMatrix3 & aModelToWorld, BSLightingShader::Space aeSpace);
    static void GeometrySetupConstantPointLights(BSGraphics::ConstantGroup * apPerGeometryPS, BSRenderPass * apPass, DirectX::XMMATRIX & aInvworld, int aiNumPointLights, int aiNumShadowPointLights, float afWorldScale, BSLightingShader::Space aeSpace);
    static void GeometrySetupConstantAlpha(BSGraphics::ConstantGroup * apPerGeometryPS, BSLightingShaderProperty * apShaderProperty, bool abFadingMeshLOD);
    static void GeometrySetupConstantEyePosition(BSGraphics::ConstantGroup * apPerGeometryVS, DirectX::XMMATRIX & aInvworld, BSLightingShader::Space aeSpace);
    static void MaterialSetupConstantTextureTransform(BSGraphics::ConstantGroup * apPerMaterialVS, const BSLightingShaderMaterialBase * apMat);
    static void MaterialSetupConstantSpecular(BSGraphics::ConstantGroup * apPerMaterialGroupPS, const BSLightingShaderMaterialBase * apShaderMat);
    static void MaterialSetupAmbientSpecular();
    static void MaterialSetupConstantLightingEffectParams(BSGraphics::ConstantGroup * apPerMaterialPS, const BSLightingShaderMaterialBase * apMat);
    static void GeometrySetupConstantEmit(BSGraphics::ConstantGroup * apPerGeometryPS, BSLightingShaderProperty * apProperty);
    static void GeometrySetupConstantLandBlendParams(BSGraphics::ConstantGroup * apPerGeometryVS, const NiPoint3 & aTranslate, float afOffsetX, float afOffsetY);
    static void TechniqueSetupConstantHighDetailRange(BSGraphics::ConstantGroup * apPerTechniqueVS);
    static void TechniqueSetupConstantVPOSOffset(BSGraphics::ConstantGroup *);
    static void GeometrySetupConstantTreeParams(BSGraphics::ConstantGroup * apPerGeometryVS, BSLightingShaderProperty * apProperty);
    static void GeometrySetupConstantTextureProj(BSGraphics::ConstantGroup * apPerGeometryVS, const DirectX::XMMATRIX & aProjection);
    static void GeometrySetupConstantProjectedUVData(BSGraphics::ConstantGroup * apPerGeometryPS, BSMultiIndexTriShape * apTriShape, BSLightingShaderProperty * apProperty);
    static void MaterialSetupPixelConstant(BSGraphics::ConstantGroup * apGroup, unsigned int uiConstant, const NiColorA & xyz);
    static void MaterialSetupPixelConstant(BSGraphics::ConstantGroup * apGroup, unsigned int uiConstant, const NiColor & xyz);
    static void MaterialSetupPixelConstant(BSGraphics::ConstantGroup * apGroup, unsigned int uiConstant, const NiPoint3 & xyz);
    static void MaterialSetupPixelConstant(BSGraphics::ConstantGroup * apGroup, unsigned int uiConstant, float x, float y, float z, float w);
    static void MaterialSetupPixelConstant(BSGraphics::ConstantGroup * apGroup, unsigned int uiConstant, float x, float y, float z);
    static void MaterialSetupPixelConstant(BSGraphics::ConstantGroup * apGroup, unsigned int uiConstant, float x, float y);
    static void MaterialSetupPixelConstant(BSGraphics::ConstantGroup * apGroup, unsigned int uiConstant, float xyz);
    static void MaterialSetupVertexConstant(BSGraphics::ConstantGroup * apGroup, unsigned int uiConstant, const NiColorA & xyz);
    static void MaterialSetupVertexConstant(BSGraphics::ConstantGroup * apGroup, unsigned int uiConstant, const NiColor & xyz);
    static void MaterialSetupVertexConstant(BSGraphics::ConstantGroup * apGroup, unsigned int uiConstant, const NiPoint3 & xyz);
    static void MaterialSetupVertexConstant(BSGraphics::ConstantGroup * apGroup, unsigned int uiConstant, float x, float y, float z, float w);
    static void MaterialSetupVertexConstant(BSGraphics::ConstantGroup * apGroup, unsigned int uiConstant, float x, float y, float z);
    static void MaterialSetupVertexConstant(BSGraphics::ConstantGroup * apGroup, unsigned int uiConstant, float x, float y);
    static void MaterialSetupVertexConstant(BSGraphics::ConstantGroup * apGroup, unsigned int uiConstant, float xyz);
    static void MaterialSetupTexture(unsigned int auiSampler, NiTexture * apTexture, const BSLightingShaderMaterialBase * apShaderMat, bool abForceClamp);
    static void MaterialSetupTextureFilterAniso(unsigned int auiSampler);
    static void MaterialSetupMultiTextureLandscapeTextures(const BSLightingShaderMaterialLandscape * apShaderMat);
    static void MaterialSetupEnvironmentMappingTexture(NiTexture * apTexture, const BSLightingShaderMaterialBase * apShaderMat);
    static void MaterialSetupEnvironmentMappingMaskTexture(NiTexture * apTexture, const BSLightingShaderMaterialBase * apShaderMat, bool abSpecular);
    static unsigned int GetTechniqueCount();
private:
    virtual unsigned int GetBonesVertexConstant() const;
#ifdef BETAVERSION
public:
    virtual void CreateVertexShader(unsigned int);
    virtual void CreateHullShader(unsigned int);
    virtual void CreateDomainShader(unsigned int);
    virtual void CreatePixelShader(unsigned int);
private:
#endif
public:
    static BSLightingShader * pInstance;
protected:
    static bool bQueueShaderLoads;
    static BSTArray<unsigned int, BSTArrayHeapAllocator> ShaderLoadQueue;
    static BSTArray<unsigned int, BSTArrayHeapAllocator> ExternalShaderLoadQueue;
    static const unsigned int TECHNIQUE_COUNT;
    static const int X;
    static const int Y;
    static const int Z;
    static const int W;
    unsigned int uiCurrentDecl;  // 0x118
    unsigned int uiCurrentTechniqueID;  // 0x11c
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> PixelShaderPackageMap;  // 0x120
    unsigned int uiFrameID;  // 0x150
};
