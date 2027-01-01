#pragma once
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

class BSFadeNode;
class BSFixedString;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiCollisionObject;
class NiCullingProcess;
class NiMatrix3;
class NiNode;
class NiObject;
class NiPoint3;
class NiQuaternion;
class NiRTTI;
class NiStream;
class NiUpdateData;
class PerformOpFunc;

class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData & arData);
    virtual void PerformOp(PerformOpFunc & arOperation);
    virtual void AttachProperty(NiAlphaProperty *);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject * GetObjectByName(const BSFixedString & kName);
    virtual void SetSelectiveUpdateFlags(bool & bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool & bRigid);
    virtual void UpdateDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData * apData);
    virtual void UpdateTransformAndBounds(NiUpdateData & arData);
    virtual void UpdateTransforms(NiUpdateData & arData);
    virtual void PreAttachUpdate(NiNode * pEventualParent, NiUpdateData & arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess &);
    virtual const NiRTTI * GetRTTI() const;
    void CopyMembers(NiAVObject * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    virtual ~NiAVObject();
    const NiNode * GetParent() const;
    NiNode * GetParent();
    void SetRotate(const NiQuaternion & kQuat);
    void SetRotate(float fAngle, float x, float y, float z);
    void SetRotate(const NiMatrix3 & kQuat);
    const NiPoint3 & GetTranslate() const;
    void SetLocalTransform(const NiTransform & arTrans);
    void Update(NiUpdateData & arData);
    void UpdateSelected(NiUpdateData & arData);
    void UpdateObjectControllers(NiUpdateData & UpdateData);
    void SetBound(const NiBound & arBound);
    void SetTranslate(float x, float y, float z);
    void SetTranslate(const NiPoint3 & kTrn);
    void GetRotate(NiQuaternion & kQuat) const;
    void GetRotate(float &, float &, float &, float &) const;
    const NiMatrix3 & GetRotate() const;
    void SetRotateAboutCenter(const NiMatrix3 &, const NiPoint3 &, const NiPoint3 &);
    void SetScale(float fScale);
    float GetScale() const;
    const NiPoint3 & GetWorldTranslate() const;
    const NiMatrix3 & GetWorldRotate() const;
    float GetWorldScale() const;
    const NiBound & GetWorldBound() const;
    float GetWorldBoundRadius();
    void SetWorldBoundRadius(float afRadius);
    bool GetAppCulled() const;
    void SetSaveExternalGeomData(bool abVal);
    bool GetSelectiveUpdate() const;
    void SetSelectiveUpdate(bool bUpdate);
    bool GetSelectiveUpdateTransforms() const;
    void SetSelectiveUpdateTransforms(bool bUpdate);
    bool GetSelectiveUpdateControllers() const;
    void SetSelectiveUpdateControllers(bool bUpdate);
    bool GetSelectiveUpdateRigid() const;
    void SetSelectiveUpdateRigid(bool bRigid);
    bool GetSelectiveUpdateTransformsOverride() const;
    bool QAlwaysDraw() const;
    void SetAlwaysDrawFlag(bool abTF);
    bool QFixedBound();
    void SetFixedBound(bool abTF);
    bool GetTransIsIdentity() const;
    void SetTransIsIdentity(bool bIdentity);
    void SetSelectiveUpdateTransformsOverride(bool bOverride);
    bool GetNoDecals() const;
    void SetNoDecals(bool bNoDecals);
    bool QIsMeshLOD() const;
    void SetIsMeshLOD(bool abMeshLod);
    void SetAlwaysDraw(bool abVal);
    bool QFadedIn() const;
    void SetFadedIn(bool abFaded);
    bool QIgnoreFade() const;
    void SetIgnoreFade(bool abIgnore);
    bool QLODFadingOut() const;
    void SetLODFadingOut(bool);
    bool QAlreadyTraversed() const;
    void SetAlreadyTraversed(bool abTraversed);
    bool QHasMovingSound() const;
    void SetHasMovingSound(bool abSound);
    bool QShadowCaster() const;
    void SetShadowCaster(bool abCaster);
    bool QHighDetail() const;
    void SetHighDetail(bool);
    bool QPickOff() const;
    void SetPickOff(bool abTF);
    bool QNotVisible() const;
    void SetNotVisible(bool abTF);
    bool QPreProcessedNode() const;
    void SetPreProcessedNode(bool abTF);
    bool QForceFadeOut() const;
    void SetForceFadeOut(bool);
    void SetFadeAmount(float afValue);
    float QFadeAmount() const;
    bool GetWorldBoundChange();
    void SetWorldBoundChange(bool abBit);
    bool QForceUpdate() const;
    void SetForceUpdate(bool abForce);
    bool QInInstanceGroup() const;
    void SetInInstanceGroup(bool abInstance);
    bool QAccumulated() const;
    void SetAccumulated(bool abAccumulated);
    bool QHasPropController() const;
    void SetHasPropController(bool abCtrlr);
    bool QNoAnimSyncX() const;
    bool QNoAnimSyncY() const;
    bool QNoAnimSyncZ() const;
    bool QNoAnimSyncS() const;
    void SetNoAnimSyncX(bool);
    void SetNoAnimSyncY(bool);
    void SetNoAnimSyncZ(bool);
    void SetNoAnimSyncS(bool);
    bool QNoDismember() const;
    void SetNoDismember(bool abTF);
    bool QNoDismemberValidity() const;
    void SetNoDismemberValidity(bool);
    bool QNoOcclusion() const;
    void SetNoOcclusion(bool abTF);
    bool QHasLockedChildAccess() const;
    void SetHasLockedChildAccess(bool abTF);
    bool QTopFadeNode() const;
    void SetTopFadeNode(bool abTF);
    BSFadeNode * IsTopFadeNode();
    void SetDisplayObject(bool bDisplay);
    bool GetDisplayObject() const;
    void SetCollisionObject(NiCollisionObject * pkCollisionObject);
    NiCollisionObject * GetCollisionObject() const;
    void SetWorldTranslate(const NiPoint3 & kTrn);
    void SetWorldRotate(const NiMatrix3 & kRot);
    void SetWorldScale(float fScale);
    void SetWorldBound(const NiBound & kBound);
    int IsVisualObject() const;
    int IsVisualObjectI() const;
    int IsUnCulledVisualObject() const;
    void CopyTransforms(const NiAVObject * pkSrc);
    void AttachParent(NiNode * pkParent);
    void DetachFromScenegraph();
    void Cull(NiCullingProcess & kCuller);
    void DoSelectedUpdate(NiUpdateData & UpdateData, unsigned int uFlags);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    bool QScenegraphChange() const;
    void SetScenegraphChange();
    void ClearScenegraphChange();
    bool QNeedsRendererData() const;
    void SetNeedsRendererData(bool);
    const NiTransform & GetWorldTransform() const;
    const NiTransform & GetPreviousWorldTransform() const;
    const NiTransform & GetLocalTransform() const;
    static void _SDMInit();
    bool ShouldMandatoryUpdate();
    void SetUserData(unsigned __int64 auiData);
    unsigned __int64 QUserData() const;
    unsigned __int64 QFlags() const;
    void SetFlags(unsigned __int64 auiFlags);
    bool QMaterialsApplied() const;
    void SetMaterialsApplied(bool abVal);
protected:
    void DetachParent();
    NiAVObject();
    void SetSortObject(bool);
    bool GetSortObject() const;
    void SetField(unsigned __int64, unsigned __int64, unsigned __int64);
    unsigned __int64 GetField(unsigned __int64, unsigned __int64) const;
    void SetBit(bool bVal, unsigned __int64 uMask);
    bool GetBit(unsigned __int64 uMask) const;
    bool HasTransformController() const;
public:
    static const NiRTTI ms_RTTI;
protected:
    static const unsigned __int64 APP_CULLED_MASK;
    static const unsigned __int64 SELECTIVE_UPDATE_MASK;
    static const unsigned __int64 SELECTIVE_XFORMS_MASK;
    static const unsigned __int64 SELECTIVE_CONTROLLER_MASK;
    static const unsigned __int64 SELECTIVE_RIGID_MASK;
    static const unsigned __int64 DISPLAY_OBJECT_MASK;
    static const unsigned __int64 DISABLE_SORTING;
    static const unsigned __int64 SELECTIVE_XFORMS_OVERRIDE_MASK;
    static const unsigned __int64 SAVE_EXTERNAL_GEOMDATA;
    static const unsigned __int64 NO_DECALS;
    static const unsigned __int64 ALWAYS_DRAW;
    static const unsigned __int64 MESH_LOD;
    static const unsigned __int64 FIXED_BOUND;
    static const unsigned __int64 TOP_FADENODE;
    static const unsigned __int64 IGNORE_FADE;
    static const unsigned __int64 NO_ANIMSYNC_X;
    static const unsigned __int64 NO_ANIMSYNC_Y;
    static const unsigned __int64 NO_ANIMSYNC_Z;
    static const unsigned __int64 NO_ANIMSYNC_S;
    static const unsigned __int64 SAVE_FLAG_MASK;
    static const unsigned __int64 NO_DISMEMBER;
    static const unsigned __int64 NO_DISMEMBER_VALIDITY;
    static const unsigned __int64 MATERIALS_APPLIED;
    static const unsigned __int64 OLD_MESH_LOD;
    static const unsigned __int64 HIGH_DETAIL;
    static const unsigned __int64 FORCE_UPDATE;
    static const unsigned __int64 PREPROCESSED_NODE;
    static const unsigned __int64 OBJECT_PREPARED_MASK;
    static const unsigned __int64 MANDATORY_UPDATE;
    static const unsigned __int64 SCENEGRAPH_CHANGE;
    static const unsigned __int64 WORLD_BOUND_CHANGE;
    static const unsigned __int64 MESHLOD_LEVEL_CHANGE;
    static const unsigned __int64 MESHLOD_USE_BOUND_SCALE;
    static const unsigned __int64 NEEDS_LIGHTING_UPDATE;
    static const unsigned __int64 NEEDS_CUSTOM_RENDER;
    static const unsigned __int64 INSTANCED;
    static const unsigned __int64 LOD_FADING_OUT;
    static const unsigned __int64 FADED_IN;
    static const unsigned __int64 FORCE_FADEOUT;
    static const unsigned __int64 NOT_VISIBLE;
    static const unsigned __int64 NOT_SHADOW_CASTER;
    static const unsigned __int64 NEEDS_RENDERER_DATA;
    static const unsigned __int64 ACCUMULATED;
    static const unsigned __int64 ALREADY_TRAVERSED;
    static const unsigned __int64 PICK_OFF;
    static const unsigned __int64 TRANS_IS_IDENTITY;
    static const unsigned __int64 HAS_PROPERTY_CONTROLLER;
    static const unsigned __int64 LOCKED_CHILDREN;
    static const unsigned __int64 NO_OCCLUSION;
    static const unsigned __int64 HAS_MOVING_SOUND;
    static const unsigned __int64 FIRST_PERSON_HIRES;
    static const unsigned __int64 DEFERRED_ATTACHES;
    static const unsigned __int64 FORCE_NO_LIGHTING_UPDATE;
private:
    static NiBound NullBoundS;
protected:
    NiNode * m_pkParent;  // 0x28
    NiTransform m_kLocal;  // 0x30
    NiTransform m_kWorld;  // 0x70
    NiBound m_kWorldBound;  // 0xb0
    NiTransform m_kPreviousWorld;  // 0xc0
    NiPointer<NiCollisionObject> m_spCollisionObject;  // 0x100
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;  // 0x108
    unsigned __int64 uiUserData;  // 0x110
    float fFadeAmount;  // 0x118
    unsigned char eMultType;  // 0x11c
    unsigned char cMeshLODFadingLevel;  // 0x11d
    unsigned char ucCurrentMeshLODLevel;  // 0x11e
    unsigned char ucPreviousMeshLODLevel;  // 0x11f
};

class PerformOpFunc {
public:
    virtual ~PerformOpFunc();
    virtual bool operator()(NiAVObject *) = 0;
};
