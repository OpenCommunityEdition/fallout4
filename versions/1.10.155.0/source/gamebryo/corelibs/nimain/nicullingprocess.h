#pragma once
#include "gamebryo/corelibs/nimain/nifrustum.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"

class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiCamera;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiVisibleArray;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;

class NiCullingProcess {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiNode * IsNode();
    virtual const NiNode * IsNode() const;
    virtual NiSwitchNode * IsSwitchNode();
    virtual BSFadeNode * IsFadeNode();
    virtual BSMultiBoundNode * IsMultiBoundNode();
    virtual BSGeometry * IsGeometry();
    virtual NiTriStrips * IsTriStrips();
    virtual BSTriShape * IsTriShape();
    virtual BSDynamicTriShape * IsDynamicTriShape();
    virtual BSSegmentedTriShape * IsSegmentedTriShape();
    virtual BSSubIndexTriShape * IsSubIndexTriShape();
    virtual NiGeometry * IsNiGeometry();
    virtual NiTriBasedGeom * IsNiTriBasedGeom();
    virtual NiTriShape * IsNiTriShape();
    virtual NiParticles * IsParticlesGeom();
    virtual NiParticleSystem * IsParticleSystem();
    virtual BSLines * IsLinesGeom();
    virtual NiLight * IsLight();
    virtual bhkNiCollisionObject * IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject * IsBhkBlendCollisionObject();
    virtual bhkRigidBody * IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint * IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject * IsbhkNPCollisionObject();
    virtual ~NiCullingProcess();
    virtual void Process(const NiCamera * pkCamera, NiAVObject * pkScene, NiVisibleArray * pkVisibleSet);
protected:
    virtual void Process(NiAVObject * pkObject);
    virtual void AppendVirtual(BSGeometry &);
public:
    bool IsExactKindOf(const NiRTTI * pkRTTI) const;
    static bool IsExactKindOf(const NiRTTI * pkRTTI, const NiCullingProcess * pkObject);
    bool IsKindOf(const NiRTTI * pkRTTI) const;
    static bool IsKindOf(const NiRTTI * pkRTTI, const NiCullingProcess * pkObject);
    bool IsFinalKindOf(const NiRTTI *) const;
    static bool IsFinalKindOf(const NiRTTI *, const NiCullingProcess *);
    NiCullingProcess * DynamicCast(const NiRTTI *) const;
    static NiCullingProcess * DynamicCast(const NiRTTI *, const NiCullingProcess *);
    NiCullingProcess * DynamicCastFinal(const NiRTTI *) const;
    static NiCullingProcess * DynamicCastFinal(const NiRTTI *, const NiCullingProcess *);
protected:
    NiCullingProcess(NiVisibleArray * pkVisibleSet, bool bUseVirtualAppend);
public:
    NiCullingProcess(NiVisibleArray * pkVisibleSet);
    void SetVisibleSet(NiVisibleArray *);
    NiVisibleArray * GetVisibleSet();
    const NiFrustum & GetFrustum() const;
    void SetFrustum(const NiFrustum & kFrustum);
    const NiFrustumPlanes & GetFrustumPlanes() const;
    void SetUpdateAccumulateFlag(bool abUpdate);
    const NiCamera * GetCamera() const;
    void SetAccumulated(NiAVObject & arObject, bool abAccumulated);
    void SetIgnorePreprocess(bool abIgnore);
    bool QIgnorePreprocess() const;
    const NiFrustumPlanes * GetPlanes();
    void SetCamera(const NiCamera * apCamera);
    void DisableAllPlanes();
    void SetCameraRelatedUpdates(bool abCameraRelatedUpdates);
    bool QCameraRelatedUpdates();
    void SetUseCustomCullPlanes(bool abUseCustom);
    bool QUseCustomCullPlanes() const;
    void SetCustomCullPlanes(const NiFrustumPlanes & arPlanes);
    const NiFrustumPlanes & QCustomCullPlanes() const;
    NiFrustumPlanes & QCustomCullPlanes();
protected:
    const NiCullingProcess & operator=(const NiCullingProcess &);
    void DoCulling(NiAVObject * apObject);
public:
    static const NiRTTI ms_RTTI;
protected:
    const bool m_bUseVirtualAppend;  // 0x8
    NiVisibleArray * m_pkVisibleSet;  // 0x10
    const NiCamera * m_pkCamera;  // 0x18
    NiFrustum m_kFrustum;  // 0x20
    NiFrustumPlanes m_kPlanes;  // 0x3c
    NiFrustumPlanes kCustomCullPlanes;  // 0xac
    bool m_bCameraRelatedUpdates;  // 0x11c
    bool bUpdateAccumulateFlag;  // 0x11d
    bool bIgnorePreprocess;  // 0x11e
    bool bCustomCullPlanes;  // 0x11f
};
