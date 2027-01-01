inline NiColorKey::~NiColorKey() {}

inline NiColorKey::NiColorKey() {}

inline void NiColorKey::Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *pResult) {
    *(NiColorA *)pResult = NiColorA::BLACK;
}

inline NiColorKey *NiColorKey::GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) {
    return (NiColorKey *)((char *)this + uiIndex * ucKeySize);
}

inline unsigned char NiColorKey::GetKeySize(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetKeySize(COLORKEY, eType);
}

inline NiAnimationKey::InterpFunction NiColorKey::GetInterpFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetInterpFunction(COLORKEY, eType);
}

inline NiAnimationKey::CreateFunction NiColorKey::GetCreateFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetCreateFunction(COLORKEY, eType);
}

inline NiAnimationKey::SaveFunction NiColorKey::GetSaveFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetSaveFunction(COLORKEY, eType);
}

inline NiAnimationKey::EqualFunction NiColorKey::GetEqualFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetEqualFunction(COLORKEY, eType);
}

inline NiAnimationKey::CopyFunction NiColorKey::GetCopyFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetCopyFunction(COLORKEY, eType);
}

inline NiAnimationKey::ArrayFunction NiColorKey::GetArrayFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetArrayFunction(COLORKEY, eType);
}

inline NiAnimationKey::DeleteFunction NiColorKey::GetDeleteFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetDeleteFunction(COLORKEY, eType);
}

inline NiAnimationKey::InsertFunction NiColorKey::GetInsertFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetInsertFunction(COLORKEY, eType);
}
