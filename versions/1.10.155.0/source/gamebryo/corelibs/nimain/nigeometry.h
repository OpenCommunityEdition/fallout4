#pragma once
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSMultiIndexTriShape;
class BSShaderProperty;
class NiAdditionalGeometryData;
class NiAlphaProperty;
class NiBound;
class NiCloningProcess;
class NiColorA;
class NiGeometry;
class NiMatrix3;
class NiObject;
class NiPoint2;
class NiPoint3;
class NiProperty;
class NiRTTI;
class NiShadeProperty;
class NiSkinInstance;
class NiStream;
class NiUpdateData;

class NiGeometry : public NiAVObject {
public:
    struct VertexDist {
        unsigned int iVertexDest;
        unsigned int iVertexDest2;
        float fDistance;
    };
    typedef NiGeometryData::TPtrAllocation<NiPoint3> VertexAllocation;
    typedef NiGeometryData::TConstPtrAllocation<NiPoint3> ConstVertexAllocation;
    typedef NiGeometryData::TPtrAllocation<NiPoint3> NormalAllocation;
    typedef NiGeometryData::TConstPtrAllocation<NiPoint3> ConstNormalAllocation;
    typedef NiGeometryData::TPtrAllocation<NiColorA> ColorAllocation;
    typedef NiGeometryData::TConstPtrAllocation<NiColorA> ConstColorAllocation;
    typedef NiGeometryData::TPtrAllocation<NiPoint2> TextureAllocation;
    typedef NiGeometryData::TConstPtrAllocation<NiPoint2> ConstTextureAllocation;
    typedef NiGeometryData::TPtrAccessor<NiPoint3> VertexAccessor;
    typedef NiGeometryData::TConstPtrAccessor<NiPoint3> ConstVertexAccessor;
    typedef NiGeometryData::TPtrAccessor<NiPoint3> NormalAccessor;
    typedef NiGeometryData::TConstPtrAccessor<NiPoint3> ConstNormalAccessor;
    typedef NiGeometryData::TPtrAccessor<NiColorA> ColorAccessor;
    typedef NiGeometryData::TConstPtrAccessor<NiColorA> ConstColorAccessor;
    typedef NiGeometryData::TPtrAccessor<NiPoint2> TextureAccessor;
    typedef NiGeometryData::TConstPtrAccessor<NiPoint2> ConstTextureAccessor;
    virtual BSMultiIndexTriShape *IsMultiIndexTriShape() { return 0; }
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode);
    virtual void SetModelData(NiGeometryData *pkModelData);
    virtual void ApplyTransform(const NiMatrix3 &kMat, const NiPoint3 &kTrn, bool bOnLeft);
    virtual void CalculateNormals();
    virtual void CalculateConsistency(bool bTool);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiGeometry *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    virtual ~NiGeometry();
    unsigned short GetVertexCount() const;
    const NiGeometryData::TPtrAllocation<NiPoint3> &GetVertices() const;
    bool HasVertices() const;
    void SetActiveVertexCount(unsigned short);
    unsigned short GetActiveVertexCount() const;
    void CreateNormals(bool);
    const NiGeometryData::TPtrAllocation<NiPoint3> &GetNormals() const { return m_spModelData->GetNormals(); }
    NiGeometryData::DataFlags GetNormalBinormalTangentMethod() const;
    void StoreNormalBinormalTangent(NiGeometryData::DataFlags);
    bool HasNormals() const;
    void SetModelBound(const NiBound &);
    NiBound &GetModelBound() const;
    void CreateColors(bool);
    const NiGeometryData::TPtrAllocation<NiColorA> &GetColors() const { return m_spModelData->GetColors(); }
    bool HasColors() const;
    void CreateTextures(bool, unsigned short);
    unsigned short GetTextureSets() const;
    const NiGeometryData::TPtrAllocation<NiPoint2> &GetTextures() const { return m_spModelData->GetTextures(); }
    const NiGeometryData::TPtrAllocation<NiPoint2> &GetTextureSet(unsigned short) const;
    void AppendTextureSet(NiPoint2 *);
    bool HasTextures() const;
    NiSkinInstance *GetSkinInstance() const;
    void SetSkinInstance(NiSkinInstance *);
    NiAdditionalGeometryData *GetAdditionalGeometryData() const;
    void SetAdditionalGeometryData(NiAdditionalGeometryData *);
    void SetSortObject(bool);
    bool GetSortObject() const;
    bool NeedsCustomRender() const;
    void SetNeedsCustomRender(bool);
    virtual void UpdateDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    void UpdatePropertyControllers(NiUpdateData &UpdateData);
    NiShadeProperty *QNiShadeProperty() const { return reinterpret_cast<NiShadeProperty *>(spProperties[1].getPtr()); }
    BSShaderProperty *QShaderProperty() const;
    NiAlphaProperty *QAlphaProperty() const { return reinterpret_cast<NiAlphaProperty *>(spProperties[0].getPtr()); }
    NiProperty *QProperty(unsigned int) const;
    virtual void AttachProperty(NiAlphaProperty *apProp) { spProperties[0] = reinterpret_cast<NiProperty *>(apProp); }
    void AttachProperty(NiShadeProperty *apProp) { spProperties[1] = reinterpret_cast<NiProperty *>(apProp); }
    virtual NiGeometry *IsNiGeometry() { return this; }
    NiGeometryData *GetModelData() const;
    NiGeometryData::Consistency GetConsistency() const;
    void SetConsistency(NiGeometryData::Consistency);
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual void PostLinkObject(NiStream &kStream);
    virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool &bRigid);
    bool FixNormals(NiGeometry *apDest, float afTolerance, bool abDisplayMatches, bool abExtrudeMatches);
    NiPoint3 *CreateWorldVertices();
    NiPoint3 *CreateWorldNormals();
protected:
    NiGeometry(NiGeometryData *pkModelData);
public:
    NiGeometry();
    virtual void UpdateWorldBound();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
#ifdef BETAVERSION
protected:
    static unsigned int uiTotalGeometryCount;
public:
#endif
protected:
    NiPointer<NiProperty> spProperties[2];
    NiPointer<NiGeometryData> m_spModelData;
    NiPointer<NiSkinInstance> m_spSkinInstance;
    void *pRendererData;
#ifdef BETAVERSION
    unsigned int uiContext;
#endif
#ifdef BETAVERSION
public:
    static unsigned int QGeometryCount();
#endif
};

#include "gamebryo/corelibs/nimain/nigeometry.inl"
