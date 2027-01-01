#pragma once
#include "bsshader/bsshader.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSDFLightShader;
class BSGeometry;
class BSLight;
class BSRenderPass;
class BSShaderMaterial;
namespace BSGraphics { class ConstantGroup; }

class BSDFLightShader : public BSShader {
public:
    BSDFLightShader();
    virtual ~BSDFLightShader();
    virtual void RestoreTechnique(unsigned int auiCurrentPass);
    virtual bool SetupTechnique(unsigned int auiCurrentPass);
    virtual void SetupMaterial(const BSShaderMaterial * apMaterial);
    virtual void RestoreMaterial(const BSShaderMaterial *);
    virtual void SetupGeometry(BSRenderPass * apCurrentPass);
    bool SetupPointLightGeometryStencil(BSLight * apLight);
    void SetupPointLightTransforms(BSLight * apLight, BSGraphics::ConstantGroup * apVertexGroup);
    bool SetupPointLightGeometry(BSLight * apLight, unsigned int auiTechnique, bool abSetupState);
    virtual void RestoreGeometry(BSRenderPass * apCurrentPass);
    unsigned int GetShaderDeclFromID(unsigned int auiID);
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
#ifdef BETAVERSION
    virtual void CreateVertexShader(unsigned int);
    virtual void CreatePixelShader(unsigned int);
#endif
    static unsigned int GetTechniqueCount();
    BSGeometry * QScreenShape() const { return spScreenShape; }
    BSGeometry * QSphereShape() const;
    BSGeometry * QHemisphereShape() const;
    BSGeometry * QBoxShape() const;
    static unsigned int QOrthoFilter() { return uiOrthoFilter; }
    static unsigned int QNonOrthoFilter();
    static void SetFilter(unsigned int auiOrtho, unsigned int auiNonOrtho) {
        uiOrthoFilter = BSMIN(auiOrtho, 5u);
        uiNonOrthoFilter = BSMIN(auiNonOrtho, 3u);
    }
    static BSDFLightShader * pInstance;
protected:
    static const unsigned int TECHNIQUE_COUNT;
    static const unsigned int VERTEX_DECL_COUNT;
    static const int X;
    static const int Y;
    static const int Z;
    static const int W;
    static unsigned int uiOrthoFilter;
    static unsigned int uiNonOrthoFilter;
    unsigned int uiCurrentTechniqueID;  // 0x118
    unsigned int uiCurrentDecl;  // 0x11c
    NiPointer<BSGeometry> spScreenShape;  // 0x120
    NiPointer<BSGeometry> spSphereShape;  // 0x128
    NiPointer<BSGeometry> spHemisphereShape;  // 0x130
    NiPointer<BSGeometry> spBoxShape;  // 0x138
};
