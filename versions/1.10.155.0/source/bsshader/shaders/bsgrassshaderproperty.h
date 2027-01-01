#pragma once
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshaderpropertylightdata.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bssystem/bsfixedstring.h"

class BSGeometry;
class BSGrassShaderProperty;
class BSRenderPass;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSGrassShaderProperty : public BSLightingShaderProperty {
public:
    typedef BSLightingShaderProperty BaseClass;
    virtual BSGraphics::TextureAddressMode QClampMode() const { return TextureClampMode; }
    virtual void SetClampMode(BSGraphics::TextureAddressMode aClampMode) { TextureClampMode = aClampMode; }
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSGrassShaderProperty * pDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    virtual void PostLinkObject(NiStream & kStream);
    BSGrassShaderProperty();
    virtual ~BSGrassShaderProperty();
    virtual int QShader() const;
    virtual bool SetupGeometry(BSGeometry *) { return true; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void LoadTexture(unsigned int, const char *);
    float QWavePeriod() const { return fWavePeriod; }
    void SetWavePeriod(float afWavePeriod) { fWavePeriod = afWavePeriod; }
    float QPreviousTimer() const { return fPreviousTimer; }
    void SetPreviousTimer(float afPreviousTimer) { fPreviousTimer = afPreviousTimer; }
    static float * GetAlphaData() { return &*BSGrassShaderProperty::fGrassFadeParameters; }
    static void SetFadeParameters(float afLowMinFade, float afLowMin, float afLowMax, float afLowMaxFade);
    void SetTextureFile(const BSFixedString & aFilename) { TextureFilename = aFilename; }
    static const NiRTTI ms_RTTI;
protected:
    static float fGrassFadeParameters[4];
    BSFixedString TextureFilename;  // 0xe8
    BSGraphics::TextureAddressMode TextureClampMode;  // 0xf0
    float fWavePeriod;  // 0xf4
    float fPreviousTimer;  // 0xf8
    BSRenderPass * pDepthRenderPass;  // 0x100
    BSShaderPropertyLightData kLightData;  // 0x108
    BSShaderProperty::RenderPassArray kDepthRenderPassList;  // 0x130
};
