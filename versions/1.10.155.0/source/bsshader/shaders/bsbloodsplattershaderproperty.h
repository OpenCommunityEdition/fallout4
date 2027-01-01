#pragma once
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

class BSBloodSplatterShaderProperty;
class BSGeometry;
class BSShaderAccumulator;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSBloodSplatterShaderProperty : public BSShaderProperty {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSBloodSplatterShaderProperty * pDest, NiCloningProcess & arCloneData);
    BSBloodSplatterShaderProperty();
    virtual ~BSBloodSplatterShaderProperty();
    virtual int QShader() const;
    virtual BSShaderProperty::RenderPassArray * GetRenderPasses(BSGeometry * apGeom, unsigned int auiRenderMode, BSShaderAccumulator * apAccumulator);
    virtual int ForEachTexture(BSShaderProperty::ForEachVisitor & arVisitor);
    virtual NiTexture * GetBaseTexture() const { return spTexture[0]; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void LoadTexture(unsigned int auiIndex, const char * apFilename);
    BSGraphics::TextureAddressMode QClampMode() const;
    void SetClampNI(BSGraphics::TextureAddressMode);
    NiTexture * QTexture(unsigned int auiIndex) const { return spTexture[auiIndex]; }
    void SetTexture(unsigned int auiIndex, NiTexture * apTex) { spTexture[auiIndex] = apTex; }
    float GetAlpha() const { return *pfFadeAlpha * fAlpha; }
    void SetAlphaSource(float * pfAlphaSource) { pfFadeAlpha = pfAlphaSource; }
    static void SetFadeSourceRecurse(NiAVObject * apObject, float * apfAlphaSource);
    static const NiRTTI ms_RTTI;
protected:
    NiPointer<NiTexture> spTexture[3];  // 0x70
    BSGraphics::TextureAddressMode eTextureClampMode;  // 0x88
    float * pfFadeAlpha;  // 0x90
};
