#pragma once
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSCombinedTriShape;
class BSGeometry;
class BSGeometrySegmentData;
class BSMergeInstancedTriShape;
class BSMultiIndexTriShape;
class BSShaderProperty;
class NiAlphaProperty;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiProperty;
class NiRTTI;
class NiShadeProperty;
class NiStream;
class NiUpdateData;
namespace BSGraphics { class IndexBuffer; }
namespace BSSkin { class Instance; }

class BSGeometry : public NiAVObject {
public:
    virtual void UpdatePropertyControllers(NiUpdateData & UpdateData);
    virtual BSGeometrySegmentData * GetSegmentData() const;
    virtual void SetSegmentData(BSGeometrySegmentData *);
    virtual BSGraphics::IndexBuffer * GetCustomIndexBuffer() const;
    virtual BSCombinedTriShape * IsBSCombinedTriShape();
    virtual BSMergeInstancedTriShape * IsBSMergeInstancedTriShape();
    virtual BSMultiIndexTriShape * IsMultiIndexTriShape();
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode);
    virtual const NiRTTI * GetRTTI() const;
    void CopyMembers(BSGeometry * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
protected:
    BSGeometry(void * apRendererData, unsigned __int64 auiVertexDesc);
public:
    BSGeometry();
    virtual ~BSGeometry();
    virtual void SetSelectiveUpdateFlags(bool & bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool & bRigid);
    virtual void UpdateDownwardPass(NiUpdateData & UpdateData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData & UpdateData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData & UpdateData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void OnVisible(NiCullingProcess & kCuller);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual void PostLinkObject(NiStream & kStream);
    virtual void UpdateTransforms(NiUpdateData & arData);
    virtual void UpdateWorldData(NiUpdateData * apData);
    void SetModelBound(const NiBound & kBound);
    const NiBound & GetModelBound() const;
    NiBound & GetModelBound();
    bool NeedsCustomRender() const;
    void SetNeedsCustomRender(bool abTF);
    virtual BSGeometry * IsGeometry();
    BSSkin::Instance * QSkinInstance() const;
    void SetSkinInstance(BSSkin::Instance * apSkinInstance);
    NiShadeProperty * QNiShadeProperty() const;
    BSShaderProperty * QShaderProperty() const;
    NiAlphaProperty * QAlphaProperty() const;
    NiProperty * QProperty(unsigned int auiIndex) const;
    virtual void AttachProperty(NiAlphaProperty * apProp);
    void AttachProperty(NiShadeProperty * apProp);
    void SetProperty(NiShadeProperty * apProp);
    void * QRendererData() const;
    void SetRendererData(void * apRendererData);
    void SetVertexDesc(unsigned __int64 auiVertexDesc);
    unsigned __int64 GetVertexDesc() const;
    static unsigned int CalculateVertexSize(unsigned __int64 auiVertexDesc);
    static unsigned int CalculateVertexSize1(unsigned __int64 auiVertexDesc);
    static unsigned int CalculateVertexAttributeOffset(unsigned __int64 auiVertexDesc, int aiAttrib);
    static unsigned int CalculateVertexAttributeStream(unsigned __int64 auiVertexDesc, int aiAttrib);
    static unsigned int CalculateVertexAttributeStreamExt(unsigned __int64 auiVertexDesc, int aiAttrib);
    static void SetVertexAttributeOffset(unsigned __int64 & auiVertexDesc, int aiAttrib, unsigned int auiOffset);
    static void SetVertexAttributeStream(unsigned __int64 & auiVertexDesc, int aiAttrib, unsigned int auiStream);
    static void ClearVertexAttributeStream(unsigned __int64 & auiVertexDesc, int aiAttrib, unsigned int auiStream);
    static void SetVertexSize(unsigned __int64 & auiVertexDesc, unsigned int auiSize);
    static void SetVertexSize1(unsigned __int64 & auiVertexDesc, unsigned int auiSize);
    unsigned int GetVertexAttributeOffset(int aiAttrib);
    unsigned int GetVertexSize() const;
    unsigned int GetVertexSize1() const;
    static bool HasVertexAttribute(unsigned __int64 auiVertexDesc, int aiAttrib);
    static unsigned int GetVertexDescComponents(unsigned __int64, unsigned int *);
    int QType() const;
    void SetRegistered(bool aRegistered);
    bool QRegistered() const;
    static const NiRTTI ms_RTTI;
protected:
    NiBound kModelBound;  // 0x120
    NiPointer<NiProperty> spProperties[2];  // 0x130
private:
    NiPointer<BSSkin::Instance> spSkinInstance;  // 0x140
    void * pRendererData;  // 0x148
    unsigned __int64 uiVertexDesc;  // 0x150
protected:
    unsigned char ucType;  // 0x158
    bool Registered;  // 0x159
};
