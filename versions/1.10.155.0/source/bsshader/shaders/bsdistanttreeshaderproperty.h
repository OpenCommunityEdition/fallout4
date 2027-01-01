#pragma once
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSDistantTreeShaderProperty;
class BSGeometry;
class BSRenderPass;
class BSShaderAccumulator;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiTexture;

class BSDistantTreeShaderProperty : public BSShaderProperty {
public:
    typedef BSShaderProperty BaseClass;
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSDistantTreeShaderProperty * pDest, NiCloningProcess & arCloneData);
    BSDistantTreeShaderProperty();
    virtual ~BSDistantTreeShaderProperty();
    virtual int QShader() const;
    virtual bool SetupGeometry(BSGeometry *);
    virtual BSShaderProperty::RenderPassArray * GetRenderPasses(BSGeometry *, unsigned int, BSShaderAccumulator *);
    virtual BSRenderPass * GetRenderDepthPass(BSGeometry * apGeom);
    virtual int ForEachTexture(BSShaderProperty::ForEachVisitor & arVisitor);
    virtual NiTexture * GetBaseTexture() const { return spTexture[0]; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    NiTexture * GetTexture(unsigned int auiIndex) const { return spTexture[auiIndex]; }
    void SetTexture(unsigned int, NiTexture *);
    void LoadTexture(unsigned int, const char *);
    unsigned int GetInstanceCount();
    static const NiRTTI ms_RTTI;
    unsigned int uiInstanceCount;  // 0x70
protected:
    NiPointer<NiTexture> spTexture[1];  // 0x78
    BSRenderPass * pDepthRenderPass;  // 0x80
};
