inline NiAnimationKey *NiBoolKey::CreateArray(unsigned int) {
    return 0;
}

inline void NiBoolKey::DeleteArray(NiAnimationKey *) {}

inline NiBoolKey::NiBoolKey() {}

inline void NiBoolKey::Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *pResult) {
    *(bool *)pResult = ms_bDefault;
}

inline void NiBoolKey::InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *pResult) {
    *(bool *)pResult = ms_bDefault;
}

inline void NiBoolKey::InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *pResult) {
    *(bool *)pResult = ms_bDefault;
}

inline float NiBoolKey::ComputeMaxCurvature(NiAnimationKey *, unsigned int) {
    return 0.0f;
}

inline NiBoolKey *NiBoolKey::GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) {
    return (NiBoolKey *)((char *)this + uiIndex * ucKeySize);
}

inline unsigned char NiBoolKey::GetKeySize(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetKeySize(BOOLKEY, eType);
}

inline NiAnimationKey::InterpFunction NiBoolKey::GetInterpFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetInterpFunction(BOOLKEY, eType);
}

inline NiAnimationKey::FillDerivedValsFunction NiBoolKey::GetFillDerivedFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetFillDerivedFunction(BOOLKEY, eType);
}

inline NiAnimationKey::CreateFunction NiBoolKey::GetCreateFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetCreateFunction(BOOLKEY, eType);
}

inline NiAnimationKey::EqualFunction NiBoolKey::GetEqualFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetEqualFunction(BOOLKEY, eType);
}

inline NiAnimationKey::CopyFunction NiBoolKey::GetCopyFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetCopyFunction(BOOLKEY, eType);
}

inline NiAnimationKey::ArrayFunction NiBoolKey::GetArrayFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetArrayFunction(BOOLKEY, eType);
}

inline NiAnimationKey::DeleteFunction NiBoolKey::GetDeleteFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetDeleteFunction(BOOLKEY, eType);
}

inline NiAnimationKey::InsertFunction NiBoolKey::GetInsertFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetInsertFunction(BOOLKEY, eType);
}

inline NiAnimationKey::SaveFunction NiBoolKey::GetSaveFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetSaveFunction(BOOLKEY, eType);
}
