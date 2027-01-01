inline void NiPointLight::SetConstantAttenuation(float fC) {
    m_fAtten0 = fC;
}

inline float NiPointLight::GetConstantAttenuation() const {
    return m_fAtten0;
}

inline void NiPointLight::SetLinearAttenuation(float fL) {
    m_fAtten1 = fL;
}

inline float NiPointLight::GetLinearAttenuation() const {
    return m_fAtten1;
}

inline void NiPointLight::SetQuadraticAttenuation(float fQ) {
    m_fAtten2 = fQ;
}

inline float NiPointLight::GetQuadraticAttenuation() const {
    return m_fAtten2;
}
