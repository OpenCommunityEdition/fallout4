inline NiRotKey::NiRotKey() : m_quat(0.0f, 0.0f, 0.0f, 0.0f) {}

inline NiRotKey *NiRotKey::GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) {
    return (NiRotKey *)((char *)this + uiIndex * ucKeySize);
}

inline unsigned char NiRotKey::GetKeySize(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetKeySize(ROTKEY, eType);
}

inline NiAnimationKey::InterpFunction NiRotKey::GetInterpFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetInterpFunction(ROTKEY, eType);
}

inline NiAnimationKey::FillDerivedValsFunction NiRotKey::GetFillDerivedFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetFillDerivedFunction(ROTKEY, eType);
}

inline NiAnimationKey::CreateFunction NiRotKey::GetCreateFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetCreateFunction(ROTKEY, eType);
}

inline NiAnimationKey::EqualFunction NiRotKey::GetEqualFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetEqualFunction(ROTKEY, eType);
}

inline NiAnimationKey::CopyFunction NiRotKey::GetCopyFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetCopyFunction(ROTKEY, eType);
}

inline NiAnimationKey::ArrayFunction NiRotKey::GetArrayFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetArrayFunction(ROTKEY, eType);
}

inline NiAnimationKey::DeleteFunction NiRotKey::GetDeleteFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetDeleteFunction(ROTKEY, eType);
}

inline NiAnimationKey::InsertFunction NiRotKey::GetInsertFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetInsertFunction(ROTKEY, eType);
}

inline NiAnimationKey::SaveFunction NiRotKey::GetSaveFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetSaveFunction(ROTKEY, eType);
}
