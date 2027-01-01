#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include <malloc.h>
#include "hkPlanarPrelude.h"

// @f4 0x141894b80
// hknpSolverUtil::initSolverJacGrids   hknpsolverutil.cpp:38
namespace f4m_141894b90 {
struct hknpCsAbstractJacGrid;
struct hknpSolverData;
struct hknpCsJacGridSchedulerInfo;

struct hknpCsAbstractJacGrid
{
    int m0;
    int m4;
    void* m8;
    int m10;
    int m14;
    void* m18;
    int m20;
    int m24;
    void* m28;
};

struct hknpSolverData
{
    uint8_t pad0[0x10];
    void* m10;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    int m28;
    uint8_t pad2c[0x4];
    void* m30;
    int m38;
};

struct hknpCsJacGridSchedulerInfo
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    int m8;
    unsigned char mc;
    uint8_t padd[0x3];
    int m10;
    unsigned char m14;
};

void hknpSolverUtil_initSolverJacGrids(hknpSolverData* solverData, hknpCsAbstractJacGrid* grids, hknpCsJacGridSchedulerInfo* infos)
{
    grids->m0 = 0x40;
    grids->m4 = solverData->m38;
    (&grids->m8)[0] = solverData->m30;
    grids->m10 = 0x50;
    grids->m14 = solverData->m18;
    grids->m18 = solverData->m10;
    (&grids->m20)[0] = 0x50;
    grids->m24 = solverData->m28;
    grids->m28 = solverData->m20;
    infos->m0 = (infos->m0 & ~1) | 2;
    (&infos->m4)[0] = 0xa;
    infos->m8 = (infos->m8 & ~1) | 2;
    (&infos->mc)[0] = 0x14;
    infos->m10 = (infos->m10 & ~3) | 1;
    infos->m14 = 0x1e;
}
}   // namespace f4m_141894b90

// @f4 0x141895190
// hknpSolverUtil::allocateSolverTemps   hknpsolverutil.cpp:57
namespace f4m_1418951a0 {
class hkThreadLocalBlockStreamAllocator;
class hknpSolverStepInfo;

class hkBlockStreamBase
{
public:
    class Block;
    class Stream;

    class Range
    {
    public:
        bool isEmpty() const { return m_numElements == 0; }

        Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
        uint8_t m_pad18[0x8];
    };

    class Writer
    {
    public:
        Writer() : m_blockStream(0) {}

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);
        void finalize();

        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        bool m_finalized;
        int m_accessSize;
    };
};

class hkBlockStreamBase::Stream
{
};

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };
};

class hknpCsUint8Writer : public hkBlockStream<unsigned char>::Writer
{
};

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    unsigned char m_solverId;
    uint8_t m_pad21[0xf];
};

class hknpConstraintSolver : public hkReferencedObject
{
public:
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* range, hknpCsUint8Writer** tempsWriters);
};

class hknpThreadSafetyCheck
{
public:
    template <int WRITE_ACCESS>
    class Accessor
    {
    public:
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
        ~Accessor() { m_owner.releaseWriteAccess(); }

        hknpThreadSafetyCheck& m_owner;
    };

    void acquireWriteAccess();
    void releaseWriteAccess();
};

class hknpModifierManager
{
public:
    uint8_t m_pad000[0x568];
    hknpConstraintSolver* m_constraintSolvers[8];
};

class hknpWorld
{
public:
    hknpModifierManager* getModifierManager()
    {
        hknpThreadSafetyCheck::Accessor<1> accessor(m_threadSafetyCheck);
        return m_modifierManager;
    }

    uint8_t m_pad000[0x150];
    hknpModifierManager* m_modifierManager;
    uint8_t m_pad158[0x538];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld*> m_world;
    uint8_t m_pad008[0x268];
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tempAllocator;
};

class hknpCsJacGridSchedulerInfo
{
public:
    int m_flags;
    unsigned char m_priority;
};

class hknpCsAbstractJacGrid
{
public:
    hknpCsJacRange* getEntry(int index) { return reinterpret_cast<hknpCsJacRange*>(m_ranges + m_stride * index); }

    int m_stride;
    int m_size;
    unsigned char* m_ranges;
};

class hknpSolverUtil
{
public:
    static void allocateSolverTemps(const hknpSimulationThreadContext& tl, const hknpCsJacGridSchedulerInfo* jacGridInfos,
        hknpCsAbstractJacGrid* jacGrids, int jacGridCount, hkBlockStream<unsigned char>* __restrict solverTempsStream,
        hkBlockStream<unsigned char>* __restrict contactSolverTempsStream);
};

// src: PC_PDB_2019 0x1418951a0
void hknpSolverUtil::allocateSolverTemps(const hknpSimulationThreadContext& tl, const hknpCsJacGridSchedulerInfo* jacGridInfos,
    hknpCsAbstractJacGrid* jacGrids, int jacGridCount, hkBlockStream<unsigned char>* __restrict solverTempsStream,
    hkBlockStream<unsigned char>* __restrict contactSolverTempsStream)
{
    hknpModifierManager* modifierManager = tl.m_world->getModifierManager();

    hknpCsUint8Writer sharedTempsWriter;
    sharedTempsWriter.setToEndOfStream(tl.m_tempAllocator, solverTempsStream);
    hknpCsUint8Writer contactTempsWriter;
    contactTempsWriter.setToEndOfStream(tl.m_tempAllocator, contactSolverTempsStream);

    hknpCsUint8Writer* tempsWriters[8];
    tempsWriters[0] = &contactTempsWriter;
    tempsWriters[1] = &sharedTempsWriter;
    for (int i = 2; i < 8; i++)
    {
        tempsWriters[i] = 0;
    }

    for (int gridIndex = 0; gridIndex < jacGridCount; gridIndex++)
    {
        hknpCsAbstractJacGrid& grid = jacGrids[gridIndex];
        for (int entryIndex = 0; entryIndex < grid.m_size; entryIndex++)
        {
            hknpCsJacRange* range = grid.getEntry(entryIndex);
            if (!range->isEmpty())
            {
                do
                {
                    range = modifierManager->m_constraintSolvers[range->m_solverId]->allocateTemps(range, tempsWriters);
                } while (range);
            }
        }
    }

    contactTempsWriter.finalize();
    sharedTempsWriter.finalize();
}
}   // namespace f4m_1418951a0

// @f4 0x141895a70
// hkAlgorithm::quickSort<unsigned char,`anonymous namespace'::JacGridPrioritySorter>   hksort.inl:143
namespace f4m_141895a80 {
// The priority comparator the Jacobian grid sorter orders its entries with.
struct JacGridPrioritySorter {
    const void* m_pOwner;   // +0x00
};

void hkAlgorithm_quickSortRecursive(unsigned char* pArr, int lb, int ub, JacGridPrioritySorter cmpLess);

// src: PC_PDB_2019 0x141895a80
void hkAlgorithm_quickSort(unsigned char* pArr, int iSize, JacGridPrioritySorter cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_141895a80

// @f4 0x141895a90
// hkAlgorithm::quickSortRecursive<unsigned char,`anonymous namespace'::JacGridPrioritySorter>   hksort.inl:92
namespace f4m_141895aa0 {
// src: PDB 1.10.155 (hkAlgorithm::quickSortRecursive<unsigned char, JacGridPrioritySorter>, sort/hksort.inl)

struct JacGridEntry
{
    unsigned int unk00;
    unsigned char priority;
    unsigned char unk05[3];
};

struct JacGridPrioritySorter
{
    const JacGridEntry* entries;

    bool operator()(unsigned char a, unsigned char b) const
    {
        return entries[a].priority < entries[b].priority;
    }
};

void hkAlgorithm_quickSortRecursive(unsigned char* pArr, int d, int h, JacGridPrioritySorter cmpLess)
{
    int i;
    int j;

begin:
    i = h;
    j = d;

    unsigned char cmpValue = pArr[(i + j) >> 1];

    do
    {
        while (cmpLess(pArr[j], cmpValue))
        {
            j++;
        }
        while (cmpLess(cmpValue, pArr[i]))
        {
            i--;
        }

        if (i >= j)
        {
            if (i != j)
            {
                unsigned char tmp = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = tmp;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i)
    {
        hkAlgorithm_quickSortRecursive(pArr, d, i, cmpLess);
    }

    if (j < h)
    {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141895aa0
