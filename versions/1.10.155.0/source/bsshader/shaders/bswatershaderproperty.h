#pragma once
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshaderpropertylightdata.h"
#include "gamebryo/corelibs/nimain/niplane.h"

class BSGeometry;
class BSShaderAccumulator;
class BSWaterShaderMaterial;
class BSWaterShaderProperty;
class INISettingCollection;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiRTTI;
class NiStream;
template <class T> class SettingT;

class BSWaterShaderProperty : public BSShaderProperty {
public:
    enum EWaterShaderPropertyFlag {
        BSWSP_DISPLACEMENT,
        BSWSP_LOD,
        BSWSP_DEPTH,
        BSWSP_ACTOR_IN_WATER,
        BSWSP_ACTOR_IN_WATER_IS_MOVING,
        BSWSP_UNDERWATER,
        BSWSP_REFLECTIONS,
        BSWSP_REFRACTIONS,
        BSWSP_VERTEX_UV,
        BSWSP_VERTEX_ALPHA_DEPTH,
        BSWSP_PROCEDURAL,
        BSWSP_FOG,
        BSWSP_UPDATE_CONSTANTS,
        BSWSP_CUBEMAP,
    };
    typedef BSShaderProperty BaseClass;
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSWaterShaderProperty * pDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject *);
    static NiObject * CreateObject();
    virtual void PostLinkObject(NiStream & kStream);
    BSWaterShaderProperty();
    virtual ~BSWaterShaderProperty();
    virtual int QShader() const;
    virtual BSShaderProperty::RenderPassArray * GetRenderPasses(BSGeometry * apGeom, unsigned int auiRenderMode, BSShaderAccumulator * apAccumulator);
    virtual BSShaderProperty::RenderPassArray * GetRenderPasses_ShadowMapOrMask(BSGeometry * apGeom, unsigned int auiRenderMode, BSShaderAccumulator * apAccumulator);
    virtual BSShaderProperty::RenderPassArray * GetRenderPasses_LocalMap(BSGeometry *, unsigned int, BSShaderAccumulator *);
    BSShaderProperty::RenderPassArray * GetDebugRenderPasses(BSGeometry * apGeom);
    unsigned __int64 GetMemoryUse();
    virtual int ForEachTexture(BSShaderProperty::ForEachVisitor & arVisitor);
    BSShaderProperty::RenderPassArray * GetSimpleRenderPassArray(BSGeometry * apGeometry);
    virtual void ClearUnusedMaterialValues();
    bool GetWaterFlag(unsigned int aiFlag) const { return (uiWaterFlags & (1 << aiFlag)) > 0; }
    void SetWaterFlag(unsigned int aiFlag, bool abSetFlag) {
        if (abSetFlag)
            uiWaterFlags |= 1 << aiFlag;
        else
            uiWaterFlags &= ~(1 << aiFlag);
    }
    BSWaterShaderMaterial * QWaterShaderMaterial();
    const BSWaterShaderMaterial * QWaterShaderMaterial() const;
    bool QSSREnabled() const;
protected:
    bool HasVertexColorsUtil(BSGeometry * apGeometry);
    virtual unsigned int GetMaterialType() const { return 3; }
private:
    virtual void DoClearRenderPasses();
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
private:
#endif
public:
    static const NiRTTI ms_RTTI;
    static bool bEnabled;
    static NiColorA WaterColorMult;
    static SettingT<INISettingCollection> bForceLowDetailWater;
    unsigned int uiWaterFlags;  // 0x70
    unsigned int iStencilMask;  // 0x74
    NiPlane kWaterPlane;  // 0x78
protected:
    BSShaderProperty::RenderPassArray kSimpleRenderPassArray;  // 0x88
    BSShaderProperty::RenderPassArray kRainOcclusionMapRenderPassList;  // 0x90
    BSShaderPropertyLightData kLightData;  // 0x98
};
