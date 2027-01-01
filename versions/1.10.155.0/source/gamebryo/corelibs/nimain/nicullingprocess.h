#pragma once
#include <windows.h>
#include "gamebryo/corelibs/nimain/nifrustum.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/niavobject.h"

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
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiNode *IsNode() { return 0; }
    virtual const NiNode *IsNode() const { return 0; }
    virtual NiSwitchNode *IsSwitchNode() { return 0; }
    virtual BSFadeNode *IsFadeNode() { return 0; }
    virtual BSMultiBoundNode *IsMultiBoundNode() { return 0; }
    virtual BSGeometry *IsGeometry() { return 0; }
    virtual NiTriStrips *IsTriStrips() { return 0; }
    virtual BSTriShape *IsTriShape() { return 0; }
    virtual BSDynamicTriShape *IsDynamicTriShape() { return 0; }
    virtual BSSegmentedTriShape *IsSegmentedTriShape() { return 0; }
    virtual BSSubIndexTriShape *IsSubIndexTriShape() { return 0; }
    virtual NiGeometry *IsNiGeometry() { return 0; }
    virtual NiTriBasedGeom *IsNiTriBasedGeom() { return 0; }
    virtual NiTriShape *IsNiTriShape() { return 0; }
    virtual NiParticles *IsParticlesGeom() { return 0; }
    virtual NiParticleSystem *IsParticleSystem() { return 0; }
    virtual BSLines *IsLinesGeom() { return 0; }
    virtual NiLight *IsLight() { return 0; }
    virtual bhkNiCollisionObject *IsBhkNiCollisionObject() { return 0; }
    virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject() { return 0; }
    virtual bhkRigidBody *IsBhkRigidBody() const { return 0; }
    virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint() { return 0; }
    virtual bhkNPCollisionObject *IsbhkNPCollisionObject() { return 0; }
    virtual ~NiCullingProcess();
    virtual void Process(const NiCamera *pkCamera, NiAVObject *pkScene, NiVisibleArray *pkVisibleSet);
protected:
    virtual void Process(NiAVObject *pkObject);
    virtual void AppendVirtual(BSGeometry &) { DebugBreak(); }
public:
    bool IsExactKindOf(const NiRTTI *pkRTTI) const { return GetRTTI() == pkRTTI; }
    static bool IsExactKindOf(const NiRTTI *pkRTTI, const NiCullingProcess *pkObject) {
        if (!pkObject)
            return false;
        return pkObject->IsExactKindOf(pkRTTI);
    }
    bool IsKindOf(const NiRTTI *pkRTTI) const {
        for (const NiRTTI *pkCurrent = GetRTTI(); pkCurrent; pkCurrent = pkCurrent->GetBaseRTTI()) {
            if (pkCurrent == pkRTTI)
                return true;
        }
        return false;
    }
    static bool IsKindOf(const NiRTTI *pkRTTI, const NiCullingProcess *pkObject) {
        if (!pkObject)
            return false;
        return pkObject->IsKindOf(pkRTTI);
    }
    bool IsFinalKindOf(const NiRTTI *) const;
    static bool IsFinalKindOf(const NiRTTI *, const NiCullingProcess *);
    NiCullingProcess *DynamicCast(const NiRTTI *) const;
    static NiCullingProcess *DynamicCast(const NiRTTI *, const NiCullingProcess *);
    NiCullingProcess *DynamicCastFinal(const NiRTTI *) const;
    static NiCullingProcess *DynamicCastFinal(const NiRTTI *, const NiCullingProcess *);
protected:
    NiCullingProcess(NiVisibleArray *pkVisibleSet, bool bUseVirtualAppend);
public:
    NiCullingProcess(NiVisibleArray *pkVisibleSet);
    void SetVisibleSet(NiVisibleArray *);
    NiVisibleArray *GetVisibleSet();
    const NiFrustum &GetFrustum() const { return m_kFrustum; }
    void SetFrustum(const NiFrustum &kFrustum);
    const NiFrustumPlanes &GetFrustumPlanes() const { return m_kPlanes; }
    void SetUpdateAccumulateFlag(bool abUpdate) { bUpdateAccumulateFlag = abUpdate; }
    const NiCamera *GetCamera() const { return m_pkCamera; }
    void SetAccumulated(NiAVObject &arObject, bool abAccumulated) {
        if (bUpdateAccumulateFlag) {
            arObject.SetAccumulated(abAccumulated);
        }
    }

    void SetIgnorePreprocess(bool abIgnore) { bIgnorePreprocess = abIgnore; }
    bool QIgnorePreprocess() const;
    const NiFrustumPlanes *GetPlanes() { return &m_kPlanes; }
    void SetCamera(const NiCamera *apCamera) { m_pkCamera = apCamera; }
    void DisableAllPlanes();
    void SetCameraRelatedUpdates(bool abCameraRelatedUpdates) { m_bCameraRelatedUpdates = abCameraRelatedUpdates; }
    bool QCameraRelatedUpdates() { return m_bCameraRelatedUpdates; }
    void SetUseCustomCullPlanes(bool abUseCustom) { bCustomCullPlanes = abUseCustom; }
    bool QUseCustomCullPlanes() const { return bCustomCullPlanes; }
    void SetCustomCullPlanes(const NiFrustumPlanes &arPlanes) { kCustomCullPlanes = arPlanes; }
    const NiFrustumPlanes &QCustomCullPlanes() const { return kCustomCullPlanes; }
    NiFrustumPlanes &QCustomCullPlanes() { return kCustomCullPlanes; }
protected:
    const NiCullingProcess &operator=(const NiCullingProcess &);
    void DoCulling(NiAVObject *apObject);
public:
    static const NiRTTI ms_RTTI;
protected:
    const bool m_bUseVirtualAppend;
    NiVisibleArray *m_pkVisibleSet;
    const NiCamera *m_pkCamera;
    NiFrustum m_kFrustum;
    NiFrustumPlanes m_kPlanes;
    NiFrustumPlanes kCustomCullPlanes;
    bool m_bCameraRelatedUpdates;
    bool bUpdateAccumulateFlag;
    bool bIgnorePreprocess;
    bool bCustomCullPlanes;
};
