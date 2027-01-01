#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x141d02f30
// BSNiTriShapeConstructor::~BSNiTriShapeConstructor   bsnitrishapeconstructor.cpp:36
namespace f4m_141d02f40 {
extern char DAT_1438cc980[];          // MemoryManager singleton storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its init state (uiinitFence)

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned);

    static void Free(void* apMemory)
    {
        GetSingleton().Deallocate(apMemory, false);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// src: Gamebryo NiRefObject
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class NiNode : public NiRefObject {
};

// src: Gamebryo NiPointer
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct NiPoint3;
struct NiColorA;

// src: PC_PDB_2019
class BSNiTriShapeConstructor {
public:
    ~BSNiTriShapeConstructor();

    NiPointer<NiNode> spParentNode;
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    unsigned short* pIndicesArray;
    unsigned int uiVertexCount;
    unsigned int uiIndicesCount;
};

// src: PC_PDB_2019 0x141d02f40
BSNiTriShapeConstructor::~BSNiTriShapeConstructor()
{
    MemoryManager::Free(pVertexArray);
    MemoryManager::Free(pColorArray);
    MemoryManager::Free(pIndicesArray);
}
}   // namespace f4m_141d02f40
