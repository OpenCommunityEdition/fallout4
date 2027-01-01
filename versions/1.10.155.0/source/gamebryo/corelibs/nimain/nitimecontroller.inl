inline NiTimeController *NiTimeController::GetNext() const {
    return m_spNext;
}

inline NiTimeController::AnimType NiTimeController::GetAnimType() const {
    return (AnimType)GetField(ANIM_TYPE_MASK, ANIM_TYPE_POS);
}

inline void NiTimeController::SetCycleType(CycleType eType) {
    SetField((unsigned short)eType, CYCLE_TYPE_MASK, CYCLE_TYPE_POS);
}

inline NiTimeController::CycleType NiTimeController::GetCycleType() const {
    return (CycleType)GetField(CYCLE_TYPE_MASK, CYCLE_TYPE_POS);
}

inline void NiTimeController::SetPlayBackwards(bool bPlayBackwards) {
    SetBit(bPlayBackwards, PLAY_BACKWARDS_MASK);
}

inline bool NiTimeController::GetPlayBackwards() const {
    return GetBit(PLAY_BACKWARDS_MASK);
}

inline void NiTimeController::SetManagerControlledBit(bool bManagerControlled) {
    SetBit(bManagerControlled, MANAGER_CONTROLLED_BIT_MASK);
}

inline bool NiTimeController::GetManagerControlledBit() const {
    return GetBit(MANAGER_CONTROLLED_BIT_MASK);
}

inline void NiTimeController::SetActive(bool bActive) {
    SetBit(bActive, ACTIVE_MASK);
}

inline bool NiTimeController::GetActive() const {
    return GetBit(ACTIVE_MASK);
}

inline bool NiTimeController::QMandatoryUpdate() const {
    return GetBit(MANDATORY_UPDATE_MASK);
}

inline bool NiTimeController::GetForceUpdate() const {
    return GetBit(FORCE_UPDATE_MASK);
}

inline void NiTimeController::SetComputeScaledTime(bool bComputeScaledTime) {
    SetBit(bComputeScaledTime, COMPUTE_SCALED_TIME_MASK);
}

inline bool NiTimeController::GetComputeScaledTime() const {
    return GetBit(COMPUTE_SCALED_TIME_MASK);
}

inline void NiTimeController::SetAnimType(AnimType eType) {
    SetField((unsigned short)eType, ANIM_TYPE_MASK, ANIM_TYPE_POS);
    SetActive(eType == APP_TIME);
}

inline void NiTimeController::SetNext(NiTimeController *pkNext) {
    m_spNext = pkNext;
}

inline bool NiTimeController::DontDoUpdate(float fTime) {
    if (!GetActive()) {
        return true;
    }

    if (fTime == m_fLastTime && !GetForceUpdate()) {
        return true;
    }

    if (GetComputeScaledTime()) {
        float fScaledTime = ComputeScaledTime(fTime);

        if (fScaledTime == m_fScaledTime && !GetForceUpdate()) {
            return true;
        }

        m_fScaledTime = fScaledTime;
    }

    SetForceUpdate(false);
    return false;
}

inline void NiTimeController::SetMandatoryUpdate(bool abUpdate) {
    SetBit(abUpdate, MANDATORY_UPDATE_MASK);
}

inline void NiTimeController::SetForceUpdate(bool bForceUpdate) {
    SetBit(bForceUpdate, FORCE_UPDATE_MASK);
}
