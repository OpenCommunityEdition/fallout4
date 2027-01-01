inline NiRollController::NiRollController(NiFloatData *pData) : NiFloatController(pData) {}

inline bool NiRollController::TargetIsRequiredType() const {
    return NiIsKindOf(NiAVObject, m_pkTarget);
}
