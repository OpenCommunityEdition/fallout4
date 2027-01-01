#pragma once
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

class BSGeometry;

class NiVisibleArray {
public:
    NiVisibleArray(unsigned int, unsigned int);
    NiVisibleArray();
    ~NiVisibleArray();
    void Add(BSGeometry &);
    void RemoveAll();
    void SetAt(unsigned int, BSGeometry &);
    BSGeometry &RemoveAtAndFill(unsigned int);
    const BSGeometry &GetAt(unsigned int uiIndex) const;
    BSGeometry &GetAt(unsigned int uiIndex);
    unsigned int GetCount() const { return m_uiCurrentSize; }
    unsigned int GetAllocatedSize() const;
    void SetAllocatedSize(unsigned int);
    unsigned int GetGrowBy() const;
    void SetGrowBy(unsigned int);
protected:
    BSGeometry **m_ppkArray;
    unsigned int m_uiCurrentSize;
    unsigned int m_uiAllocatedSize;
    unsigned int m_uiGrowBy;
};

#include "gamebryo/corelibs/nimain/nivisiblearray.inl"
