#pragma once
#include "bsshader/bsshader.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSDFCompositeShader;
class BSRenderPass;
class BSShaderMaterial;
class BSTriShape;
namespace BSDeferredDecal { class BSDFDecal; }

class BSDFCompositeShader : public BSShader {
public:
    BSDFCompositeShader();
    virtual ~BSDFCompositeShader();
    virtual void RestoreTechnique(unsigned int auiCurrentPass);
    virtual bool SetupTechnique(unsigned int auiCurrentPass);
    virtual void SetupMaterial(const BSShaderMaterial *);
    virtual void RestoreMaterial(const BSShaderMaterial *);
    virtual void SetupGeometry(BSRenderPass * apCurrentPass);
    void ClearDecalTechnique() { uiCurrentTechniqueID = 0; }
    void SetupDecalGeometry(BSDeferredDecal::BSDFDecal * apDecal, unsigned int uiInstanceStartIdx, bool abDecalTSNormal);
    virtual void RestoreGeometry(BSRenderPass * apCurrentPass);
    unsigned int GetShaderDeclFromID(unsigned int auiID);
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
    static unsigned int GetTechniqueCount();
    static void SetDirectionalFogPower(float afVal) { DirectionalFogPower = afVal; }
    BSTriShape * QScreenTriShape() const;
protected:
    virtual unsigned int GetBonesVertexConstant() const;
#ifdef BETAVERSION
public:
    virtual void CreateVertexShader(unsigned int);
    virtual void CreatePixelShader(unsigned int);
protected:
#endif
public:
    static BSDFCompositeShader * pInstance;
protected:
    static const unsigned int TECHNIQUE_COUNT;
    static const unsigned int VERTEX_DECL_COUNT;
    static const int X;
    static const int Y;
    static const int Z;
    static const int W;
    static float DirectionalFogPower;
    unsigned int uiCurrentTechniqueID;  // 0x118
    unsigned int uiCurrentDecl;  // 0x11c
    NiPointer<BSTriShape> spScreenTriShape;  // 0x120
};
