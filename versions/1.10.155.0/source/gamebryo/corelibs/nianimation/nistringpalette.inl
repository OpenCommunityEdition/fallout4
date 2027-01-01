inline NiStringPalette::~NiStringPalette() {
    NiFree(m_pcBuffer);
}
