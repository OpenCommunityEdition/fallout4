#include "f4_common.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141bd94c0
// NiAdditionalGeometryData::SetDataStreamCount   niadditionalgeometrydata.cpp:833
namespace f4m_141bd94d0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
void MemoryManager_UpdateInitState(char* buffer, unsigned int* initFence);

inline MemoryManager& GeometryMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class NiRefObject
{
public:
    virtual ~NiRefObject();

private:
    unsigned int m_uiRefCount;
};

class NiObject : public NiRefObject
{
};

class NiAdditionalGeometryData : public NiObject
{
public:
    void SetDataStreamCount(unsigned int uiCount);

private:
    class NiAGDDataStream
    {
    public:
        NiAGDDataStream()
        {
            // Q14: Clear the descriptor before setting its default access value.
            m_ucStreamType = 0;
            memset(&m_ucAccess, 0, sizeof(m_ucAccess));
            m_ucComponentCount = 0;
            m_ucDataBlock = 0;
            m_uiStride = m_uiOffset = 0;
            m_ucAccess = 2;
        }

        static void* operator new[](size_t size)
        {
            return GeometryMemoryManager().Allocate(size, 0, false);
        }

        static void operator delete[](void* memory)
        {
            GeometryMemoryManager().Deallocate(memory, false);
        }

    private:
        unsigned char m_ucAccess;
        unsigned char m_ucStreamType;
        unsigned char m_ucComponentCount;
        unsigned char m_ucDataBlock;
        unsigned int m_uiStride;
        unsigned int m_uiOffset;
    };

    unsigned int m_uiRevID;
    unsigned short m_usVertexCount;
    unsigned char m_uiDataStreamCount;
    bool bIsBSPackedAGD;
    NiAGDDataStream* m_pkDataStreamEntries;
};

// src: PC_PDB_2019 0x141bd94d0
void NiAdditionalGeometryData::SetDataStreamCount(unsigned int uiCount)
{
    NiAGDDataStream* oldEntries = m_pkDataStreamEntries;
    m_pkDataStreamEntries = new NiAGDDataStream[uiCount];
    if (oldEntries)
    {
        memcpy(m_pkDataStreamEntries, oldEntries, m_uiDataStreamCount * sizeof(NiAGDDataStream));
        delete[] oldEntries;
    }
    m_uiDataStreamCount = static_cast<unsigned char>(uiCount);
}
}   // namespace f4m_141bd94d0
