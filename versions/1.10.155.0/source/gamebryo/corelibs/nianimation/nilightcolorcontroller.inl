inline void NiLightColorController::SetAmbient(bool bIsAmbient) {
    SetBit(bIsAmbient, AMBIENT_MASK);
}

inline bool NiLightColorController::GetAmbient() const {
    return GetBit(AMBIENT_MASK);
}
