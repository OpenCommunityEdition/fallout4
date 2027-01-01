#pragma once
#include "bscore/bstarray.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bsshader.h"
#include "bsshader/imagespaceeffect.h"

class BSIStream;
class BSRenderPass;
class BSTArrayHeapAllocator;
class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceShaderParam;
namespace BSGraphics { struct ShaderMacro; }

// Makes room for the names of uiCount more constants.
#define RESERVE_NAMES(aNames, uiCount) aNames.SetAllocSize(BSMAX(aNames.QAllocSize(), aNames.QSize() + uiCount))

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    virtual void SetupComputeShaderResources(bool aUpdateConstantBuffers);
    virtual void PreRender() {}
    virtual void PostRender() {}
protected:
    virtual void Initialize();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
public:
    BSImagespaceShader(const char * apFXPFilename);
    virtual ~BSImagespaceShader();
    virtual bool SetupTechnique(unsigned int);
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void ReloadShaders(bool abClear);
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
    virtual void Dispatch(ImageSpaceEffectParam * apParam, bool aUseAsyncPipe, unsigned int aEffect, ImageSpaceEffect::EffectDesc * apEffectDesc);
    int QVertexConstantGroupCount() const { return VertexConstantNamesA.QSize() - 1; }
    int QPixelConstantGroupCount() const { return PixelConstantNamesA.QSize(); }
protected:
    virtual void Shutdown();
#ifdef BETAVERSION
public:
    virtual void CreateVertexShader(unsigned int);
    virtual void CreatePixelShader(unsigned int);
    virtual void CreateComputeShader(unsigned int);
protected:
#endif
public:
    static ImageSpaceShaderParam DefaultParam;
    static BSGraphics::AlphaBlendWriteMode kAlphaBlendWriteMode;
    static BSIStream * pLoadStream;
protected:
    static BSIStream * pInStream;
    const char * pTechniqueName;  // 0x1c8
    const char * pFXFilename;  // 0x1d0
    unsigned int uiVersion;  // 0x1d8
    unsigned char ucMinTempRegisters;  // 0x1dc
    BSTArray<const char *, BSTArrayHeapAllocator> VertexConstantNamesA;  // 0x1e0
    BSTArray<const char *, BSTArrayHeapAllocator> PixelConstantNamesA;  // 0x1f8
    BSTArray<const char *, BSTArrayHeapAllocator> TextureNamesA;  // 0x210
    BSTArray<const char *, BSTArrayHeapAllocator> VSTextureNamesA;  // 0x228
};
