inline bool NiInterpController::GetManagerControlled() const {
    return m_uFlags.GetBit(MANAGER_CONTROLLED_MASK);
}

inline void NiInterpController::SetManagerControlled(bool bManagerControlled) {
    m_uFlags.SetBit(bManagerControlled, MANAGER_CONTROLLED_MASK);
}
