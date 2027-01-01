inline void NiFogProperty::SetFog(bool bFog) {
    SetBit(bFog, FOG_MASK);
}

inline bool NiFogProperty::GetFog() const {
    return GetBit(FOG_MASK);
}

inline void NiFogProperty::SetFogFunction(FogFunction eFunc) {
    SetField((unsigned short)eFunc, FOG_FUNCTION_MASK, FOG_FUNCTION_POS);
}

inline NiFogProperty::FogFunction NiFogProperty::GetFogFunction() const {
    return (FogFunction)GetField(FOG_FUNCTION_MASK, FOG_FUNCTION_POS);
}

inline NiFogProperty::NiFogProperty() {
    m_uFlags = 0;
    m_fDepth = 1.0f;
    SetFogFunction(FOG_Z_LINEAR);
    m_kNearColor = NiColor::BLACK;
    m_kFarColor = NiColor::BLACK;
}
