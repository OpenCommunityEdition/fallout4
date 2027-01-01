inline NiNode *NiAVObject::GetParent() {
    return m_pkParent;
}

inline const NiNode *NiAVObject::GetParent() const {
    return m_pkParent;
}

inline bool NiAVObject::GetAppCulled() const {
    return GetBit(APP_CULLED_MASK);
}

inline bool NiAVObject::GetSelectiveUpdate() const {
    return GetBit(SELECTIVE_UPDATE_MASK);
}

inline void NiAVObject::SetSelectiveUpdate(bool bUpdate) {
    SetBit(bUpdate, SELECTIVE_UPDATE_MASK);
}

inline bool NiAVObject::GetSelectiveUpdateTransforms() const {
    return GetBit(SELECTIVE_XFORMS_MASK);
}

inline void NiAVObject::SetSelectiveUpdateTransforms(bool bUpdate) {
    SetBit(bUpdate, SELECTIVE_XFORMS_MASK);
}

inline bool NiAVObject::GetSelectiveUpdateControllers() const {
    return GetBit(SELECTIVE_CONTROLLER_MASK);
}

inline void NiAVObject::SetSelectiveUpdateControllers(bool bUpdate) {
    SetBit(bUpdate, SELECTIVE_CONTROLLER_MASK);
}

inline bool NiAVObject::GetSelectiveUpdateRigid() const {
    return GetBit(SELECTIVE_RIGID_MASK);
}

inline void NiAVObject::SetSelectiveUpdateRigid(bool bRigid) {
    SetBit(bRigid, SELECTIVE_RIGID_MASK);
}

inline bool NiAVObject::GetSelectiveUpdateTransformsOverride() const {
    return GetBit(SELECTIVE_XFORMS_OVERRIDE_MASK);
}

inline void NiAVObject::SetSelectiveUpdateTransformsOverride(bool bOverride) {
    SetBit(bOverride, SELECTIVE_XFORMS_OVERRIDE_MASK);
}

inline bool NiAVObject::GetTransIsIdentity() const {
    return GetBit(TRANS_IS_IDENTITY);
}

inline void NiAVObject::SetTransIsIdentity(bool bIdentity) {
    SetBit(bIdentity, TRANS_IS_IDENTITY);
}

inline bool NiAVObject::GetNoDecals() const {
    return GetBit(NO_DECALS);
}

inline void NiAVObject::SetNoDecals(bool bNoDecals) {
    SetBit(bNoDecals, NO_DECALS);
}

inline bool NiAVObject::QFadedIn() const {
    return GetBit(FADED_IN);
}

inline void NiAVObject::SetFadedIn(bool abFaded) {
    SetBit(abFaded, FADED_IN);
}

inline bool NiAVObject::QAlreadyTraversed() const {
    return GetBit(ALREADY_TRAVERSED);
}

inline void NiAVObject::SetAlreadyTraversed(bool abTraversed) {
    SetBit(abTraversed, ALREADY_TRAVERSED);
}

inline bool NiAVObject::QAccumulated() const {
    return GetBit(ACCUMULATED);
}

inline void NiAVObject::SetAccumulated(bool abAccumulated) {
    SetBit(abAccumulated, ACCUMULATED);
}

inline bool NiAVObject::QIgnoreFade() const {
    return GetBit(IGNORE_FADE);
}

inline void NiAVObject::SetIgnoreFade(bool abIgnore) {
    SetBit(abIgnore, IGNORE_FADE);
}

inline bool NiAVObject::QHasMovingSound() const {
    return GetBit(HAS_MOVING_SOUND);
}

inline void NiAVObject::SetHasMovingSound(bool abSound) {
    SetBit(abSound, HAS_MOVING_SOUND);
}

inline bool NiAVObject::QShadowCaster() const {
    return !GetBit(NOT_SHADOW_CASTER);
}

inline void NiAVObject::SetShadowCaster(bool abCaster) {
    SetBit(!abCaster, NOT_SHADOW_CASTER);
}

inline bool NiAVObject::QHasPropController() const {
    return GetBit(HAS_PROPERTY_CONTROLLER);
}

inline void NiAVObject::SetHasPropController(bool abCtrlr) {
    SetBit(abCtrlr, HAS_PROPERTY_CONTROLLER);
}

inline void NiAVObject::SetRotate(const NiMatrix3 &kRot) {
    m_kLocal.m_Rotate = kRot;
}

inline const NiPoint3 &NiAVObject::GetTranslate() const {
    return m_kLocal.m_Translate;
}

inline void NiAVObject::SetTranslate(const NiPoint3 &kTrn) {
    m_kLocal.m_Translate = kTrn;
}

inline void NiAVObject::SetTranslate(float x, float y, float z) {
    m_kLocal.m_Translate.x = x;
    m_kLocal.m_Translate.y = y;
    m_kLocal.m_Translate.z = z;
}

inline const NiMatrix3 &NiAVObject::GetRotate() const {
    return m_kLocal.m_Rotate;
}

inline void NiAVObject::SetRotate(float fAngle, float x, float y, float z) {
    m_kLocal.m_Rotate.MakeRotation(fAngle, x, y, z);
}

inline void NiAVObject::GetRotate(NiQuaternion &kQuat) const {
    kQuat.FromRotation(m_kLocal.m_Rotate);
}

inline void NiAVObject::SetRotate(const NiQuaternion &kQuat) {
    kQuat.ToRotation(m_kLocal.m_Rotate);
}

inline void NiAVObject::SetScale(float fScale) {
    m_kLocal.m_fScale = fabsf(fScale);
}

inline void NiAVObject::SetWorldTranslate(const NiPoint3 &kTrn) {
    m_kWorld.m_Translate = kTrn;
}

inline void NiAVObject::SetWorldRotate(const NiMatrix3 &kRot) {
    m_kWorld.m_Rotate = kRot;
}

inline void NiAVObject::SetWorldScale(float fScale) {
    m_kWorld.m_fScale = fScale;
}

inline void NiAVObject::SetWorldBound(const NiBound &kBound) {
    m_kWorldBound = kBound;
}

inline float NiAVObject::GetScale() const {
    return m_kLocal.m_fScale;
}

inline const NiPoint3 &NiAVObject::GetWorldTranslate() const {
    return m_kWorld.m_Translate;
}

inline const NiMatrix3 &NiAVObject::GetWorldRotate() const {
    return m_kWorld.m_Rotate;
}

inline float NiAVObject::GetWorldScale() const {
    return m_kWorld.m_fScale;
}

inline const NiTransform &NiAVObject::GetWorldTransform() const {
    return m_kWorld;
}

inline const NiTransform &NiAVObject::GetPreviousWorldTransform() const {
    return m_kPreviousWorld;
}

inline const NiTransform &NiAVObject::GetLocalTransform() const {
    return m_kLocal;
}

inline const NiBound &NiAVObject::GetWorldBound() const {
    return m_kWorldBound;
}

inline void NiAVObject::UpdateWorldBound() {}

inline int NiAVObject::IsVisualObject() const {
    return m_kWorldBound.GetRadius() != 0.0f ? 1 : 0;
}

inline int NiAVObject::IsVisualObjectI() const {
    return m_kWorldBound.m_iRadiusAsInt;
}

inline int NiAVObject::IsUnCulledVisualObject() const {
    return (QAlwaysDraw() || (m_kWorldBound.GetRadius() != 0.0f && !GetAppCulled())) ? 1 : 0;
}

inline void NiAVObject::DoSelectedUpdate(NiUpdateData &UpdateData, unsigned int uFlags) {
    if (GetSelectiveUpdate()) {
        if (GetSelectiveUpdateRigid())
            UpdateRigidDownwardPass(UpdateData, uFlags);
        else
            UpdateSelectedDownwardPass(UpdateData, uFlags);
    }
}

inline void NiAVObject::SetDisplayObject(bool bDisplay) {
    SetBit(bDisplay, DISPLAY_OBJECT_MASK);
}

inline bool NiAVObject::GetDisplayObject() const {
    return GetBit(DISPLAY_OBJECT_MASK);
}

inline NiCollisionObject *NiAVObject::GetCollisionObject() const {
    return m_spCollisionObject;
}

inline void NiAVObject::UpdateObjectControllers(NiUpdateData &UpdateData) {
    if (UpdateData.GetFlag(UF_UPDATE_CONTROLLERS)) {
        for (NiTimeController *pkControl = GetControllers(); pkControl; pkControl = pkControl->GetNext()) {
            pkControl->Update(UpdateData);
        }
    }
}

inline void NiAVObject::SetCollisionObject(NiCollisionObject *pkCollisionObject) {
    m_spCollisionObject = pkCollisionObject;

    if (m_spCollisionObject && m_spCollisionObject->GetSceneGraphObject() != this) {
        m_spCollisionObject->SetSceneGraphObject(this);
    }
}
