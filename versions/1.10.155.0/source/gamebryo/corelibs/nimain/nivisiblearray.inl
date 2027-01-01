inline NiVisibleArray::~NiVisibleArray() {
    NiFree(m_ppkArray);
}

inline BSGeometry &NiVisibleArray::GetAt(unsigned int uiIndex) {
    return *m_ppkArray[uiIndex];
}
