inline void NiAlphaProperty::SetAlphaBlending(bool bAlpha) {
    SetBit(bAlpha, ALPHA_BLENDING_MASK);
}

inline bool NiAlphaProperty::GetAlphaBlending() const {
    return GetBit(ALPHA_BLENDING_MASK);
}

inline void NiAlphaProperty::SetSrcBlendMode(AlphaFunction eSrcBlend) {
    SetField((unsigned short)eSrcBlend, SRC_BLEND_MODE_MASK, SRC_BLEND_MODE_POS);
}

inline NiAlphaProperty::AlphaFunction NiAlphaProperty::GetSrcBlendMode() const {
    return (AlphaFunction)GetField(SRC_BLEND_MODE_MASK, SRC_BLEND_MODE_POS);
}

inline void NiAlphaProperty::SetDestBlendMode(AlphaFunction eDestBlend) {
    SetField((unsigned short)eDestBlend, DEST_BLEND_MODE_MASK, DEST_BLEND_MODE_POS);
}

inline NiAlphaProperty::AlphaFunction NiAlphaProperty::GetDestBlendMode() const {
    return (AlphaFunction)GetField(DEST_BLEND_MODE_MASK, DEST_BLEND_MODE_POS);
}

inline bool NiAlphaProperty::GetAlphaTesting() const {
    return GetBit(ALPHA_TESTING_MASK);
}

inline void NiAlphaProperty::SetTestMode(TestFunction eTestFunc) {
    SetField((unsigned short)eTestFunc, TEST_MODE_MASK, TEST_MODE_POS);
}

inline NiAlphaProperty::TestFunction NiAlphaProperty::GetTestMode() const {
    return (TestFunction)GetField(TEST_MODE_MASK, TEST_MODE_POS);
}

inline bool NiAlphaProperty::GetNoSorter() const {
    return GetBit(NO_SORTER_MASK);
}

inline void NiAlphaProperty::SetAlphaTesting(bool bAlpha) {
    SetBit(bAlpha, ALPHA_TESTING_MASK);
}

#ifdef BETAVERSION
inline NiAlphaProperty::NiAlphaProperty() {
    m_uFlags = 0;
    SetAlphaBlending(false);
    SetSrcBlendMode(ALPHA_SRCALPHA);
    SetDestBlendMode(ALPHA_INVSRCALPHA);
    SetAlphaTesting(false);
    SetTestMode(TEST_ALWAYS);
    SetTestRef(0);
}
#else
inline NiAlphaProperty::NiAlphaProperty() :
    m_uFlags((ALPHA_SRCALPHA << SRC_BLEND_MODE_POS) | (ALPHA_INVSRCALPHA << DEST_BLEND_MODE_POS)), m_ucAlphaTestRef(0) {}
#endif

inline void NiAlphaProperty::SetNoSorter(bool bNoSort) {
    SetBit(bNoSort, NO_SORTER_MASK);
}

inline void NiAlphaProperty::SetEnableEditorAlphaRef(bool abEditorAlphaRef) {
    SetBit(abEditorAlphaRef, EDITOR_ALPHA_REF_MASK);
}

inline bool NiAlphaProperty::GetEnableEditorAlphaRef() const {
    return GetBit(EDITOR_ALPHA_REF_MASK);
}
