#pragma once
#include "bsshader/bsshader.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFaceCustomizationShader;
class BSRenderPass;
class BSShaderMaterial;
class BSTriShape;
class NiColorA;
namespace BSGraphics { class Texture; }

class BSFaceCustomizationShader : public BSShader {
public:
    BSFaceCustomizationShader();
    virtual ~BSFaceCustomizationShader();
    virtual bool SetupTechnique(unsigned int auiCurrentPass);
    virtual void RestoreTechnique(unsigned int auiCurrentPass);
    virtual void SetupMaterial(const BSShaderMaterial * apMaterial);
    virtual void RestoreMaterial(const BSShaderMaterial *);
    virtual void SetupGeometry(BSRenderPass * apCurrentPass);
    virtual void RestoreGeometry(BSRenderPass * apCurrentPass);
    unsigned int GetShaderDeclFromID(unsigned int auiID);
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
#ifdef BETAVERSION
    virtual void CreateVertexShader(unsigned int);
    virtual void CreatePixelShader(unsigned int);
#endif
    static unsigned int GetTechniqueCount();
    BSTriShape * QScreenTriShape() const { return spScreenTriShape; }
    static BSFaceCustomizationShader * pInstance;
    static BSGraphics::Texture * pmaskTexA;
    static BSGraphics::Texture * pdiffuseTexA;
    static BSGraphics::Texture * pnormalTexA;
    static BSGraphics::Texture * psmoothspecTexA;
    static BSGraphics::Texture * pColorLookupTex;
    static unsigned int uiTextureCount;
    static unsigned int * uiTextureFlags;
    static NiColorA * fTintColors;
    static float * fBlendMult;
    static unsigned int * uiMapIndices;
protected:
    static const unsigned int TECHNIQUE_COUNT;
    static const unsigned int VERTEX_DECL_COUNT;
    static const int X;
    static const int Y;
    static const int Z;
    static const int W;
    unsigned int uiCurrentTechniqueID;  // 0x118
    unsigned int uiCurrentDecl;  // 0x11c
    NiPointer<BSTriShape> spScreenTriShape;  // 0x120
};
