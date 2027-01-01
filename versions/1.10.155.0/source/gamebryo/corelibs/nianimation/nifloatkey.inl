inline NiFloatKey::~NiFloatKey() {}

inline NiFloatKey::NiFloatKey() {}

inline NiFloatKey *NiFloatKey::GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) {
    return (NiFloatKey *)((char *)this + uiIndex * ucKeySize);
}

inline unsigned char NiFloatKey::GetKeySize(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetKeySize(FLOATKEY, eType);
}

inline NiAnimationKey::CreateFunction NiFloatKey::GetCreateFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetCreateFunction(FLOATKEY, eType);
}

inline NiAnimationKey::InterpFunction NiFloatKey::GetInterpFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetInterpFunction(FLOATKEY, eType);
}

inline NiAnimationKey::EqualFunction NiFloatKey::GetEqualFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetEqualFunction(FLOATKEY, eType);
}

inline NiAnimationKey::SaveFunction NiFloatKey::GetSaveFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetSaveFunction(FLOATKEY, eType);
}

inline NiAnimationKey::CopyFunction NiFloatKey::GetCopyFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetCopyFunction(FLOATKEY, eType);
}

inline NiAnimationKey::ArrayFunction NiFloatKey::GetArrayFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetArrayFunction(FLOATKEY, eType);
}

inline NiAnimationKey::DeleteFunction NiFloatKey::GetDeleteFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetDeleteFunction(FLOATKEY, eType);
}

inline NiAnimationKey::InsertFunction NiFloatKey::GetInsertFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetInsertFunction(FLOATKEY, eType);
}

inline NiAnimationKey::FillDerivedValsFunction NiFloatKey::GetFillDerivedFunction(NiAnimationKey::KeyType eType) {
    return NiAnimationKey::GetFillDerivedFunction(FLOATKEY, eType);
}
