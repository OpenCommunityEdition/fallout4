#pragma once
#include "bsshader/bsshader.h"

class BSDistantTreeShader;
class BSRenderPass;
class NiTexture;

class BSDistantTreeShader : public BSShader {
public:
    BSDistantTreeShader();
    virtual ~BSDistantTreeShader();
    virtual void RestoreTechnique(unsigned int auiCurrentPass);
    virtual bool SetupTechnique(unsigned int auiCurrentPass);
    virtual void SetupGeometry(BSRenderPass * apCurrentPass);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
#ifdef BETAVERSION
    virtual void CreateVertexShader(unsigned int);
    virtual void CreatePixelShader(unsigned int);
#endif
    static void SetTextureAtlas(NiTexture * apAtlas) { spTextureAtlas = apAtlas; }
    static NiTexture * QTextureAtlas() { return spTextureAtlas; }
    static unsigned int GetTechniqueID(unsigned int auiPass);
protected:
    void Shutdown();
public:
    static BSDistantTreeShader * pInstance;
protected:
    static NiTexture * spTextureAtlas;
    unsigned int uiCurrentTechnique;  // 0x118
    unsigned int uiNumInstances;  // 0x11c
};
