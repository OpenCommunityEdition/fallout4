#pragma once
#include "bsshader/bsshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSGeometry;
class BSShaderAccumulator;
class BSSkyShaderProperty;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiTexture;

class BSSkyShaderProperty : public BSShaderProperty {
public:
    enum SkyObject {
        SO_SUN,
        SO_SUN_GLARE,
        SO_ATMOSPHERE,
        SO_CLOUDS,
        SO_SKYQUAD,
        SO_STARS,
        SO_MOON,
        SO_MOON_SHADOW,
        SO_OTHER,
        SO_COUNT,
    };
    typedef BSShaderProperty BaseClass;
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSSkyShaderProperty * pDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    virtual void PostLinkObject(NiStream & kStream);
    BSSkyShaderProperty();
    virtual ~BSSkyShaderProperty();
    virtual int QShader() const;
    virtual BSShaderProperty::RenderPassArray * GetRenderPasses(BSGeometry * apGeom, unsigned int auiRenderMode, BSShaderAccumulator * apAccumulator);
    void SetTextureFile(const BSFixedString & aFilename) { TextureFilename = aFilename; }
    virtual NiTexture * GetBaseTexture() const { return spTexture[0]; }
    NiTexture * GetTexture(unsigned int auiIndex) const { return spTexture[auiIndex]; }
    void SetTexture(unsigned int auiIndex, NiTexture * apTex);
    void LoadTexture(unsigned int, const char *);
    virtual int ForEachTexture(BSShaderProperty::ForEachVisitor & arVisitor);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetSkyObjectType(int type) { SkyObjectType = type; }
    int GetSkyObjectType() const { return SkyObjectType; }
    void SetBlendValue(float afBlend) { fBlendValue = afBlend; }
    float GetBlendValue() const { return fBlendValue; }
    unsigned short GetCloudLayer() const { return usCloudLayer; }
    static void ResetCurrentCloudLayer() { uiCurrentCloudLayer = 0; }
    bool GetVCOnly() const { return (SkyObjectType - 2 & 0xFFFFFFFD) == 0; }
    bool QFadeSecondTexture() const { return bFadeSecondTexture; }
    static const NiRTTI ms_RTTI;
protected:
    static unsigned int uiCurrentCloudLayer;
public:
    NiColorA VertexColor;  // 0x70
protected:
    NiPointer<NiTexture> spTexture[3];  // 0x80
    BSFixedString TextureFilename;  // 0x98
    float fBlendValue;  // 0xa0
    unsigned short usCloudLayer;  // 0xa4
    bool bFadeSecondTexture;  // 0xa6
private:
    int SkyObjectType;  // 0xa8
};
