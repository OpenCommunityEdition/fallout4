inline NiPosKey::~NiPosKey() {}

inline NiPosKey::NiPosKey() {}

inline void NiPosKey::Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *pResult) {
    *(NiPoint3 *)pResult = NiPoint3::ZERO;
}

inline void NiPosKey::InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *pResult) {
    *(NiPoint3 *)pResult = NiPoint3::ZERO;
}

inline void NiPosKey::InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *pResult) {
    *(NiPoint3 *)pResult = NiPoint3::ZERO;
}

inline NiPosKey *NiPosKey::GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) {
    return (NiPosKey *)((char *)this + uiIndex * ucKeySize);
}

inline unsigned char NiPosKey::GetKeySize(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetKeySize(POSKEY, eType);
}

inline NiAnimationKey::CreateFunction NiPosKey::GetCreateFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetCreateFunction(POSKEY, eType);
}

inline NiAnimationKey::CurvatureFunction NiPosKey::GetCurvatureFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetCurvatureFunction(POSKEY, eType);
}

inline NiAnimationKey::InterpFunction NiPosKey::GetInterpFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetInterpFunction(POSKEY, eType);
}

inline NiAnimationKey::InterpFunction NiPosKey::GetInterpD1Function(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetInterpD1Function(POSKEY, eType);
}

inline NiAnimationKey::InterpFunction NiPosKey::GetInterpD2Function(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetInterpD2Function(POSKEY, eType);
}

inline NiAnimationKey::EqualFunction NiPosKey::GetEqualFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetEqualFunction(POSKEY, eType);
}

inline NiAnimationKey::SaveFunction NiPosKey::GetSaveFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetSaveFunction(POSKEY, eType);
}

inline NiAnimationKey::CopyFunction NiPosKey::GetCopyFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetCopyFunction(POSKEY, eType);
}

inline NiAnimationKey::ArrayFunction NiPosKey::GetArrayFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetArrayFunction(POSKEY, eType);
}

inline NiAnimationKey::DeleteFunction NiPosKey::GetDeleteFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetDeleteFunction(POSKEY, eType);
}

inline NiAnimationKey::InsertFunction NiPosKey::GetInsertFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetInsertFunction(POSKEY, eType);
}

inline NiAnimationKey::FillDerivedValsFunction NiPosKey::GetFillDerivedFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetFillDerivedFunction(POSKEY, eType);
}
