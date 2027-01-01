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
    virtual void UpdatePropertyControllers(NiUpdateData &UpdateData);
    virtual BSGeometrySegmentData *GetSegmentData() const { return 0; }
    virtual void SetSegmentData(BSGeometrySegmentData *) {}
    virtual BSGraphics::IndexBuffer *GetCustomIndexBuffer() const { return 0; }
    virtual BSCombinedTriShape *IsBSCombinedTriShape();
    virtual BSMergeInstancedTriShape *IsBSMergeInstancedTriShape();
    virtual BSMultiIndexTriShape *IsMultiIndexTriShape() { return 0; }
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode) { return 0; }
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(BSGeometry *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
protected:
    BSGeometry(void *apRendererData, unsigned __int64 auiVertexDesc);
public:
    BSGeometry();
    virtual ~BSGeometry();
    virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool &bRigid);
    virtual void UpdateDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void OnVisible(NiCullingProcess &kCuller);
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual void PostLinkObject(NiStream &kStream);
    virtual void UpdateTransforms(NiUpdateData &arData);
    virtual void UpdateWorldData(NiUpdateData *apData);
    void SetModelBound(const NiBound &kBound);
    const NiBound &GetModelBound() const;
    NiBound &GetModelBound() { return kModelBound; }
    bool NeedsCustomRender() const { return m_uFlags.GetBit(NEEDS_CUSTOM_RENDER_MASK); }
    void SetNeedsCustomRender(bool abTF);
    virtual BSGeometry *IsGeometry();
    BSSkin::Instance *QSkinInstance() const { return spSkinInstance; }
    void SetSkinInstance(BSSkin::Instance *apSkinInstance);
    NiShadeProperty *QNiShadeProperty() const { return reinterpret_cast<NiShadeProperty *>(spProperties[1].getPtr()); }
    BSShaderProperty *QShaderProperty() const { return reinterpret_cast<BSShaderProperty *>(spProperties[1].getPtr()); }
    NiAlphaProperty *QAlphaProperty() const { return reinterpret_cast<NiAlphaProperty *>(spProperties[0].getPtr()); }
    NiProperty *QProperty(unsigned int auiIndex) const { return spProperties[auiIndex]; }
    virtual void AttachProperty(NiAlphaProperty *apProp);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void AttachProperty(NiShadeProperty *apProp);
    void SetProperty(NiShadeProperty *apProp) { spProperties[1] = reinterpret_cast<NiProperty *>(apProp); }
    void *QRendererData() const { return pRendererData; }
    void SetRendererData(void *apRendererData);
    void SetVertexDesc(unsigned __int64 auiVertexDesc);
    unsigned __int64 GetVertexDesc() const;
    static unsigned int CalculateVertexSize(unsigned __int64 auiVertexDesc) { return (auiVertexDesc & 0xF) << 2; }
    static unsigned int CalculateVertexSize1(unsigned __int64 auiVertexDesc) { return (auiVertexDesc >> 2) & 0x3C; }
    static unsigned int CalculateVertexAttributeOffset(unsigned __int64 auiVertexDesc, int aiAttrib) {
        return auiVertexDesc >> aiAttrib * 4 + 2 & 0x3C;
    }
    static unsigned int CalculateVertexAttributeStream(unsigned __int64 auiVertexDesc, int aiAttrib);
    static unsigned int CalculateVertexAttributeStreamExt(unsigned __int64 auiVertexDesc, int aiAttrib);
    static void SetVertexAttributeOffset(unsigned __int64 &auiVertexDesc, int aiAttrib, unsigned int auiOffset);
    static void SetVertexAttributeStream(unsigned __int64 &auiVertexDesc, int aiAttrib, unsigned int auiStream);
    static void ClearVertexAttributeStream(unsigned __int64 &auiVertexDesc, int aiAttrib, unsigned int auiStream);
    static void SetVertexSize(unsigned __int64 &auiVertexDesc, unsigned int auiSize) {
        auiVertexDesc &= ~0xF;
        auiVertexDesc |= auiSize >> 2;
    }
    static void SetVertexSize1(unsigned __int64 &auiVertexDesc, unsigned int auiSize);
    unsigned int GetVertexAttributeOffset(int aiAttrib) { return uiVertexDesc >> aiAttrib * 4 + 2 & 0x3C; }
    unsigned int GetVertexSize() const;
    unsigned int GetVertexSize1() const;
    static bool HasVertexAttribute(unsigned __int64 auiVertexDesc, int aiAttrib);
    static unsigned int GetVertexDescComponents(unsigned __int64, unsigned int *);
    int QType() const { return ucType; }
    void SetRegistered(bool aRegistered) { Registered = aRegistered; }
    bool QRegistered() const { return Registered; }
    static const NiRTTI ms_RTTI;
#ifdef BETAVERSION
    static unsigned int uiTotalGeometryCount;
#endif
protected:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
private:
    NiPointer<BSSkin::Instance> spSkinInstance;
    void *pRendererData;
    unsigned __int64 uiVertexDesc;
#ifdef BETAVERSION
protected:
    unsigned int uiContext;
private:
#endif
protected:
    unsigned char ucType;
    bool Registered;

protected:
    static const unsigned __int64 NEEDS_CUSTOM_RENDER_MASK = 0x400000000;
};
