inline NiStringPalette::~NiStringPalette() {
    NiFree(m_pcBuffer);
}

inline NiStringPalette::NiStringPalette() : m_pcBuffer(0), m_uiAllocatedSize(0), m_uiEndOfBuffer(0) {}
