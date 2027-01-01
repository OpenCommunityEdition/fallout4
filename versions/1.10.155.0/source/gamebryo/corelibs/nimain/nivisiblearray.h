#pragma once

class BSGeometry;

class NiVisibleArray {
public:
    NiVisibleArray(unsigned int, unsigned int);
    NiVisibleArray();
    ~NiVisibleArray();
    void Add(BSGeometry &);
    void RemoveAll();
    void SetAt(unsigned int, BSGeometry &);
    BSGeometry & RemoveAtAndFill(unsigned int);
    const BSGeometry & GetAt(unsigned int uiIndex) const;
    BSGeometry & GetAt(unsigned int uiIndex);
    unsigned int GetCount() const;
    unsigned int GetAllocatedSize() const;
    void SetAllocatedSize(unsigned int);
    unsigned int GetGrowBy() const;
    void SetGrowBy(unsigned int);
protected:
    BSGeometry ** m_ppkArray;  // 0x0
    unsigned int m_uiCurrentSize;  // 0x8
    unsigned int m_uiAllocatedSize;  // 0xc
    unsigned int m_uiGrowBy;  // 0x10
};
