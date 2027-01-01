#pragma once
#include "bsgraphics/bsgraphicsrenderer.h" // the map of the techniques reads the ID of a shader
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshadertechniqueidmap.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"

class BSGeometry;
class BSIStream;
class BSRenderPass;
class BSShaderMaterial;
class BSShaderProperty;
class NiAlphaProperty;
class NiTexture;
namespace BSGraphics { class ComputeShader; class DomainShader; class HullShader; class PixelShader; class Texture; class VertexShader; }

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    struct BuildCommandBufferParam {
        BSGeometry * pGeom;  // 0x0
        unsigned int uiVRegCount;  // 0x8
        unsigned int uiPRegCount;  // 0xc
        unsigned int uiTexCount;  // 0x10
        unsigned int SRCount;  // 0x14
        unsigned int MeshLodLevels;  // 0x18
        void * pVConstantData;  // 0x20
        void * pPConstantData;  // 0x28
        void * pTexData;  // 0x30
        void * pShaderResourceData;  // 0x38
        BSGraphics::VertexShader * pVShader;  // 0x40
        BSGraphics::AlphaBlendMode eBlendMode;  // 0x48
        BSGraphics::AlphaBlendWriteMode eWriteMode;  // 0x4c
        BSGraphics::RasterStateCullMode eCullMode;  // 0x50
        unsigned int uiLandConstantOffset;  // 0x54
        unsigned int uiTreeAnimConstantOffset;  // 0x58
        unsigned int uiWindParamsConstantOffset;  // 0x5c
        BSGraphics::DepthStencilStencilMode eStencilMode;  // 0x60
        unsigned int uiStencilRef;  // 0x64
    };
    typedef BSShaderTechniqueIDMap::MapType<BSGraphics::VertexShader *> VertexShaderMapType;
    typedef BSShaderTechniqueIDMap::MapType<BSGraphics::HullShader *> HullShaderMapType;
    typedef BSShaderTechniqueIDMap::MapType<BSGraphics::DomainShader *> DomainShaderMapType;
    typedef BSShaderTechniqueIDMap::MapType<BSGraphics::PixelShader *> PixelShaderMapType;
    typedef BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader *> ComputeShaderMapType;
    virtual bool SetupTechnique(unsigned int) = 0;
    virtual void RestoreTechnique(unsigned int) = 0;
    virtual void SetupMaterial(const BSShaderMaterial *);
    virtual void RestoreMaterial(const BSShaderMaterial *);
    virtual void SetupMaterialSecondary(const BSShaderMaterial *);
    virtual void SetupGeometry(BSRenderPass *) = 0;
    virtual void RestoreGeometry(BSRenderPass *) = 0;
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
    virtual void RecreateRendererData();
#ifdef BETAVERSION
protected:
    virtual void CreateVertexShader(unsigned int) = 0;
    virtual void CreateHullShader(unsigned int) {}
    virtual void CreateDomainShader(unsigned int) {}
    virtual void CreatePixelShader(unsigned int) = 0;
    virtual void CreateComputeShader(unsigned int) {}
public:
#endif
    virtual void ReloadShaders(bool apStream);
private:
    virtual unsigned int GetBonesVertexConstant() const;
public:
    int GetShaderType() const { return iShaderType; }
    int QShaderType() const { return iShaderType; }
    const char * QFXPFilename() const { return pFXPFilename; }
private:
    BSShader();
public:
    BSShader(const char * apFXPFilename);
    virtual ~BSShader();
    BSGraphics::AlphaBlendMode GetAlphaBlendMode(const NiAlphaProperty * apAlpha, BSShaderProperty * apShaderProperty);
    void SetupGeometryAlphaBlending(const NiAlphaProperty * apAlpha, BSShaderProperty * apShaderProperty);
    void SetupBoneMatrices(const BSGeometry & arGeometry, float * apDest, float * apPreviousBonesDest, unsigned int auiDestSize);
    void FlushBoneMatrices(const BSGeometry & arGeometry);
    static void InvalidateSkinInstance();
    void * BuildCommandBuffer(BSShader::BuildCommandBufferParam & aParam);
    virtual void ReloadShaders(BSIStream * apStream);
    void Load(BSIStream * apStream);
    static BSGraphics::Texture * QBSGraphicsTexture(NiTexture * apTexture);
    static BSGraphics::Texture ** QBSGraphicsTexturePtr(NiTexture * apTexture) { return apTexture ? apTexture->QRendererTexturePtr() : 0; }
protected:
    void DeleteShaders();
    bool BeginTechnique(unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID);
    bool BeginTechniqueCS(unsigned int auiCsID);
    bool BeginTechniqueVSPS(unsigned int, unsigned int);
    void EndTechnique() const;
    static BSGraphics::VertexShader * pCurrentVertexShader;
    static BSGraphics::HullShader * pCurrentHullShader;
    static BSGraphics::DomainShader * pCurrentDomainShader;
    static BSGraphics::PixelShader * pCurrentPixelShader;
    static BSGraphics::ComputeShader * pCurrentComputeShader;
#ifdef BETAVERSION
public:
    static const int BSS_DEBUG_LIGHTSNUMCOLORS;
    static const int BSS_DEBUG_PASSESNUMCOLORS;
    static NiColorA pLightsDebugColorsA[11];
    static NiColorA pPassesDebugColorsA[17];
protected:
#endif
    int iShaderType;  // 0x18
    BSShaderTechniqueIDMap::MapType<BSGraphics::VertexShader *> VertexShaderMap;  // 0x20
    BSShaderTechniqueIDMap::MapType<BSGraphics::HullShader *> HullShaderMap;  // 0x50
    BSShaderTechniqueIDMap::MapType<BSGraphics::DomainShader *> DomainShaderMap;  // 0x80
    BSShaderTechniqueIDMap::MapType<BSGraphics::PixelShader *> PixelShaderMap;  // 0xb0
    BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader *> ComputeShaderMap;  // 0xe0
private:
    const char * pFXPFilename;  // 0x110
#ifdef BETAVERSION
public:
    static bool LoadFile(const char *apFilename, char *& apBuffer, unsigned int &auiBufferSize);
    static void FreeFileBuffer(char *apBuffer);
#endif
};
