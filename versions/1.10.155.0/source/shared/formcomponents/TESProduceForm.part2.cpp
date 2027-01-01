#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"

// @f4 0x140163e70
// NiSwitchNode::GetActiveChild   niswitchnode.inl:18
namespace f4m_140163e80 {
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPointer)
    {
        T* pObject = arPointer.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: Gamebryo (NiTArray: base pointer at 0x8, its size at 0x12)
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 (NiAVObject, 288 bytes)
class NiAVObject : public NiRefObject
{
public:
    char cData[0x120 - 0x10];
};

// src: Gamebryo (NiNode: its children at 0x120)
class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;
    char cNodeData[0x8];
};

// src: PC_PDB_2019 (NiSwitchNode, 368 bytes: m_iIndex at 0x144)
class NiSwitchNode : public NiNode
{
public:
    NiAVObject* GetActiveChild() const;

    unsigned short m_uFlags;
    int m_iIndex;
};

// The child the switch shows, or null when the index is out of range.
// src: PC_PDB_2019 0x140163e80
NiAVObject* NiSwitchNode::GetActiveChild() const
{
    return m_iIndex >= 0 && m_iIndex < m_kChildren.GetSize() ? m_kChildren.GetAt(m_iIndex) : NiPointer<NiAVObject>();
}
}   // namespace f4m_140163e80
