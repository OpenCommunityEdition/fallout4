inline NiTextKeyMatch::~NiTextKeyMatch() {}

inline NiTextKeyMatch::NiTextKeyMatch(const BSFixedString &kMatchKey) {
    m_kMatchKey = kMatchKey;
}

inline bool NiTextKeyMatch::IsKeyMatch(const BSFixedString &kTextKey) {
    if (kTextKey == m_kMatchKey) {
        SetLastMatchedKey(kTextKey);
        return true;
    }

    return false;
}

inline void NiTextKeyMatch::SetLastMatchedKey(const BSFixedString &kTextKey) {
    m_kLastKeyMatched = kTextKey;
}
