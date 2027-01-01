#pragma once
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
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
    virtual void UpdateControllers(NiUpdateData &arData);
    virtual void PerformOp(PerformOpFunc &arOperation);
    virtual void AttachProperty(NiAlphaProperty *) {}
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject *GetObjectByName(const BSFixedString &kName);
    virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool &bRigid);
    virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData *apData);
    virtual void UpdateTransformAndBounds(NiUpdateData &arData);
    virtual void UpdateTransforms(NiUpdateData &arData);
    virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess &);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiAVObject *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    NiAlignedNewDelete
    virtual ~NiAVObject();
    const NiNode *GetParent() const;
    NiNode *GetParent();
    void SetRotate(const NiQuaternion &kQuat);
    void SetRotate(float fAngle, float x, float y, float z);
    void SetRotate(const NiMatrix3 &kQuat);
    const NiPoint3 &GetTranslate() const;
    void SetLocalTransform(const NiTransform &arTrans) { m_kLocal = arTrans; }
    void Update(NiUpdateData &arData);
    void UpdateSelected(NiUpdateData &arData);
    void UpdateObjectControllers(NiUpdateData &UpdateData);
    void SetBound(const NiBound &arBound) { m_kWorldBound = arBound; }
    void SetTranslate(float x, float y, float z);
    void SetTranslate(const NiPoint3 &kTrn);
    void GetRotate(NiQuaternion &kQuat) const;
    void GetRotate(float &, float &, float &, float &) const;
    const NiMatrix3 &GetRotate() const;
    void SetRotateAboutCenter(const NiMatrix3 &, const NiPoint3 &, const NiPoint3 &);
    void SetScale(float fScale);
    float GetScale() const;
    const NiPoint3 &GetWorldTranslate() const;
    const NiMatrix3 &GetWorldRotate() const;
    float GetWorldScale() const;
    const NiBound &GetWorldBound() const;
    float GetWorldBoundRadius() { return m_kWorldBound.m_fRadius; }
    void SetWorldBoundRadius(float afRadius) { m_kWorldBound.SetRadius(afRadius); }
    bool GetAppCulled() const;
    void SetSaveExternalGeomData(bool abVal) { SetBit(abVal, SAVE_EXTERNAL_GEOMDATA); }
    bool GetSelectiveUpdate() const;
    void SetSelectiveUpdate(bool bUpdate);
    bool GetSelectiveUpdateTransforms() const;
    void SetSelectiveUpdateTransforms(bool bUpdate);
    bool GetSelectiveUpdateControllers() const;
    void SetSelectiveUpdateControllers(bool bUpdate);
    bool GetSelectiveUpdateRigid() const;
    void SetSelectiveUpdateRigid(bool bRigid);
    bool GetSelectiveUpdateTransformsOverride() const;
    bool QAlwaysDraw() const { return GetBit(ALWAYS_DRAW); }
    void SetAlwaysDrawFlag(bool abTF) { SetBit(abTF, ALWAYS_DRAW); }
    bool QFixedBound() { return GetBit(FIXED_BOUND); }
    void SetFixedBound(bool abTF) { SetBit(abTF, FIXED_BOUND); }
    bool GetTransIsIdentity() const;
    void SetTransIsIdentity(bool bIdentity);
    void SetSelectiveUpdateTransformsOverride(bool bOverride);
    bool GetNoDecals() const;
    void SetNoDecals(bool bNoDecals);
    bool QIsMeshLOD() const { return GetBit(MESH_LOD); }
    void SetIsMeshLOD(bool abMeshLod) { SetBit(abMeshLod, MESH_LOD); }
    void SetAlwaysDraw(bool abVal) {
        SetAlwaysDrawFlag(abVal);
        if (abVal)
            SetWorldBoundRadius(1.0f);
    }
    bool QFadedIn() const;
    void SetFadedIn(bool abFaded);
    bool QIgnoreFade() const;
    void SetIgnoreFade(bool abIgnore);
    bool QLODFadingOut() const { return GetBit(LOD_FADING_OUT); }
    void SetLODFadingOut(bool abTF) { SetBit(abTF, LOD_FADING_OUT); }
    bool QAlreadyTraversed() const;
    void SetAlreadyTraversed(bool abTraversed);
    bool QHasMovingSound() const;
    void SetHasMovingSound(bool abSound);
    bool QShadowCaster() const;
    void SetShadowCaster(bool abCaster);
    bool QHighDetail() const { return GetBit(HIGH_DETAIL); }
    void SetHighDetail(bool abTF) { SetBit(abTF, HIGH_DETAIL); }
    bool QPickOff() const { return GetBit(PICK_OFF); }
    void SetPickOff(bool abTF) { SetBit(abTF, PICK_OFF); }
    bool QNotVisible() const { return GetBit(NOT_VISIBLE); }
    void SetNotVisible(bool abTF) { SetBit(abTF, NOT_VISIBLE); }
    bool QPreProcessedNode() const { return GetBit(PREPROCESSED_NODE); }
    void SetPreProcessedNode(bool abTF) { SetBit(abTF, PREPROCESSED_NODE); }
    bool QForceFadeOut() const { return GetBit(FORCE_FADEOUT); }
    void SetForceFadeOut(bool abTF) { SetBit(abTF, FORCE_FADEOUT); }
    void SetFadeAmount(float afValue) { fFadeAmount = afValue; }
    float QFadeAmount() const { return fFadeAmount; }
    bool GetWorldBoundChange() { return GetBit(WORLD_BOUND_CHANGE); }
    void SetWorldBoundChange(bool abBit) { SetBit(abBit, WORLD_BOUND_CHANGE); }
    bool QForceUpdate() const { return GetBit(FORCE_UPDATE); }
    void SetForceUpdate(bool abForce) { SetBit(abForce, FORCE_UPDATE); }
    bool QInInstanceGroup() const { return GetBit(INSTANCED); }
    void SetInInstanceGroup(bool abInstance) { SetBit(abInstance, INSTANCED); }
    bool QAccumulated() const;
    void SetAccumulated(bool abAccumulated);
    bool QHasPropController() const;
    void SetHasPropController(bool abCtrlr);
    bool QNoAnimSyncX() const { return GetBit(NO_ANIMSYNC_X); }
    bool QNoAnimSyncY() const { return GetBit(NO_ANIMSYNC_Y); }
    bool QNoAnimSyncZ() const { return GetBit(NO_ANIMSYNC_Z); }
    bool QNoAnimSyncS() const { return GetBit(NO_ANIMSYNC_S); }
    void SetNoAnimSyncX(bool abTF) { SetBit(abTF, NO_ANIMSYNC_X); }
    void SetNoAnimSyncY(bool abTF) { SetBit(abTF, NO_ANIMSYNC_Y); }
    void SetNoAnimSyncZ(bool abTF) { SetBit(abTF, NO_ANIMSYNC_Z); }
    void SetNoAnimSyncS(bool abTF) { SetBit(abTF, NO_ANIMSYNC_S); }
    bool QNoDismember() const { return GetBit(NO_DISMEMBER); }
    void SetNoDismember(bool abTF) { SetBit(abTF, NO_DISMEMBER); }
    bool QNoDismemberValidity() const { return GetBit(NO_DISMEMBER_VALIDITY); }
    void SetNoDismemberValidity(bool abTF) { SetBit(abTF, NO_DISMEMBER_VALIDITY); }
    bool QNoOcclusion() const { return GetBit(NO_OCCLUSION); }
    void SetNoOcclusion(bool abTF) { SetBit(abTF, NO_OCCLUSION); }
    bool QHasLockedChildAccess() const { return GetBit(LOCKED_CHILDREN); }
    void SetHasLockedChildAccess(bool abTF) { SetBit(abTF, LOCKED_CHILDREN); }
    bool QTopFadeNode() const { return GetBit(TOP_FADENODE); }
    void SetTopFadeNode(bool abTF) { SetBit(abTF, TOP_FADENODE); }
    BSFadeNode *IsTopFadeNode() { return QTopFadeNode() ? IsFadeNode() : 0; }
    void SetDisplayObject(bool bDisplay);
    bool GetDisplayObject() const;
    void SetCollisionObject(NiCollisionObject *pkCollisionObject);
    NiCollisionObject *GetCollisionObject() const;
    void SetWorldTranslate(const NiPoint3 &kTrn);
    void SetWorldRotate(const NiMatrix3 &kRot);
    void SetWorldScale(float fScale);
    void SetWorldBound(const NiBound &kBound);
    int IsVisualObject() const;
    int IsVisualObjectI() const;
    int IsUnCulledVisualObject() const;
    void CopyTransforms(const NiAVObject *pkSrc);
    void AttachParent(NiNode *pkParent);
    void DetachFromScenegraph();
    void Cull(NiCullingProcess &kCuller);
    void DoSelectedUpdate(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    bool QScenegraphChange() const { return GetBit(SCENEGRAPH_CHANGE); }
    void SetScenegraphChange();
    void ClearScenegraphChange() { SetBit(false, SCENEGRAPH_CHANGE); }
    bool QNeedsRendererData() const { return GetBit(NEEDS_RENDERER_DATA); }
    void SetNeedsRendererData(bool abTF) { SetBit(abTF, NEEDS_RENDERER_DATA); }
    const NiTransform &GetWorldTransform() const;
    const NiTransform &GetPreviousWorldTransform() const;
    const NiTransform &GetLocalTransform() const;
    static void _SDMInit() { NullBoundS.SetCenterAndRadius(NiPoint3::ZERO, 0.0f); }
    bool ShouldMandatoryUpdate();
    void SetUserData(unsigned __int64 auiData) { uiUserData = auiData; }
    unsigned __int64 QUserData() const { return uiUserData; }
    unsigned __int64 QFlags() const { return m_uFlags; }
    void SetFlags(unsigned __int64 auiFlags) { m_uFlags = auiFlags; }
    bool QMaterialsApplied() const { return GetBit(MATERIALS_APPLIED); }
    void SetMaterialsApplied(bool abVal) { SetBit(abVal, MATERIALS_APPLIED); }
protected:
    void DetachParent();
    NiAVObject();
    void SetSortObject(bool);
    bool GetSortObject() const { return !GetBit(DISABLE_SORTING); }
    void SetField(unsigned __int64 uVal, unsigned __int64 uMask, unsigned __int64 uPos) { m_uFlags.SetField(uVal, uMask, uPos); }
    unsigned __int64 GetField(unsigned __int64 uMask, unsigned __int64 uPos) const { return m_uFlags.GetField(uMask, uPos); }
    void SetBit(bool bVal, unsigned __int64 uMask) { m_uFlags.SetBit(bVal, uMask); }
    bool GetBit(unsigned __int64 uMask) const { return m_uFlags.GetBit(uMask); }
    bool HasTransformController() const;
public:
    static const NiRTTI ms_RTTI;
protected:
    static const unsigned __int64 APP_CULLED_MASK = 0x1;
    static const unsigned __int64 SELECTIVE_UPDATE_MASK = 0x2;
    static const unsigned __int64 SELECTIVE_XFORMS_MASK = 0x4;
    static const unsigned __int64 SELECTIVE_CONTROLLER_MASK = 0x8;
    static const unsigned __int64 SELECTIVE_RIGID_MASK = 0x10;
    static const unsigned __int64 DISPLAY_OBJECT_MASK = 0x20;
    static const unsigned __int64 DISABLE_SORTING = 0x40;
    static const unsigned __int64 SELECTIVE_XFORMS_OVERRIDE_MASK = 0x80;
    static const unsigned __int64 SAVE_EXTERNAL_GEOMDATA = 0x200;
    static const unsigned __int64 NO_DECALS = 0x400;
    static const unsigned __int64 ALWAYS_DRAW = 0x800;
    static const unsigned __int64 MESH_LOD = 0x1000;
    static const unsigned __int64 FIXED_BOUND = 0x2000;
    static const unsigned __int64 TOP_FADENODE = 0x4000;
    static const unsigned __int64 IGNORE_FADE = 0x8000;
    static const unsigned __int64 NO_ANIMSYNC_X = 0x10000;
    static const unsigned __int64 NO_ANIMSYNC_Y = 0x20000;
    static const unsigned __int64 NO_ANIMSYNC_Z = 0x40000;
    static const unsigned __int64 NO_ANIMSYNC_S = 0x80000;
    static const unsigned __int64 SAVE_FLAG_MASK;
    static const unsigned __int64 NO_DISMEMBER = 0x100000;
    static const unsigned __int64 NO_DISMEMBER_VALIDITY = 0x200000;
#ifdef BETAVERSION
    static const unsigned __int64 RENDER_USE = 0x400000;
#endif
    static const unsigned __int64 MATERIALS_APPLIED = 0x800000;
    static const unsigned __int64 OLD_MESH_LOD;
    static const unsigned __int64 HIGH_DETAIL = 0x1000000;
    static const unsigned __int64 FORCE_UPDATE = 0x2000000;
    static const unsigned __int64 PREPROCESSED_NODE = 0x4000000;
    static const unsigned __int64 OBJECT_PREPARED_MASK = 0x8000000;
    static const unsigned __int64 MANDATORY_UPDATE = 0x10000000;
    static const unsigned __int64 SCENEGRAPH_CHANGE = 0x20000000;
    static const unsigned __int64 WORLD_BOUND_CHANGE = 0x40000000;
    static const unsigned __int64 MESHLOD_LEVEL_CHANGE = 0x80000000;
    static const unsigned __int64 MESHLOD_USE_BOUND_SCALE = 0x100000000;
    static const unsigned __int64 NEEDS_LIGHTING_UPDATE = 0x200000000;
    static const unsigned __int64 NEEDS_CUSTOM_RENDER = 0x400000000;
    static const unsigned __int64 INSTANCED = 0x800000000;
    static const unsigned __int64 LOD_FADING_OUT = 0x1000000000;
    static const unsigned __int64 FADED_IN = 0x2000000000;
    static const unsigned __int64 FORCE_FADEOUT = 0x4000000000;
    static const unsigned __int64 NOT_VISIBLE = 0x8000000000;
    static const unsigned __int64 NOT_SHADOW_CASTER = 0x10000000000;
    static const unsigned __int64 NEEDS_RENDERER_DATA = 0x20000000000;
    static const unsigned __int64 ACCUMULATED = 0x40000000000;
    static const unsigned __int64 ALREADY_TRAVERSED = 0x80000000000;
    static const unsigned __int64 PICK_OFF = 0x100000000000;
    static const unsigned __int64 TRANS_IS_IDENTITY = 0x200000000000;
    static const unsigned __int64 HAS_PROPERTY_CONTROLLER = 0x400000000000;
    static const unsigned __int64 LOCKED_CHILDREN = 0x800000000000;
    static const unsigned __int64 NO_OCCLUSION = 0x1000000000000;
    static const unsigned __int64 HAS_MOVING_SOUND = 0x2000000000000;
    static const unsigned __int64 FIRST_PERSON_HIRES = 0x4000000000000;
    static const unsigned __int64 DEFERRED_ATTACHES = 0x8000000000000;
    static const unsigned __int64 FORCE_NO_LIGHTING_UPDATE = 0x10000000000000;
#ifdef BETAVERSION
    static unsigned int RendererUsing;
    static void SetRendererUsing(bool abUsing) { RendererUsing = abUsing ? 1 : 0; }
    void SetRenderUse(bool abUse) { m_uFlags.SetBit(abUse, RENDER_USE); }
#endif
private:
    static NiBound NullBoundS;
protected:
    NiNode *m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
#ifdef BETAVERSION
public:
    bool QRenderUse() const;
    static bool QRendererUsing();
#endif
};

class PerformOpFunc {
public:
    virtual ~PerformOpFunc();
    virtual bool operator()(NiAVObject *) = 0;
};

#include "gamebryo/corelibs/nimain/niavobject.inl"
