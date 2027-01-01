#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1406b8710
// BGSProcedureTreeRandomExecState::BGSProcedureTreeRandomExecState   bgsproceduretree.h:526
namespace f4m_1406b8720 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<unsigned int, BSTArrayHeapAllocator> with an initial reservation.
struct PermutationArray
{
    PermutationArray(uint32_t reserve)
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, reserve, sizeof(uint32_t));
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureTreeOneChildExecState : public IProcedureTreeExecState
{
public:
    BGSProcedureTreeOneChildExecState() : pChildState(0) {}
    virtual ~BGSProcedureTreeOneChildExecState();

    IProcedureTreeExecState* pChildState;  // +0x08
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

class BGSProcedureTreeRandomExecState : public BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState>
{
public:
    BGSProcedureTreeRandomExecState();
    virtual ~BGSProcedureTreeRandomExecState();

    unsigned int iPermutationArrayIndex;  // +0x10
    PermutationArray iPermutationA;       // +0x18
};

// src: PC_PDB_2019 0x1406b8720
BGSProcedureTreeRandomExecState::BGSProcedureTreeRandomExecState() : iPermutationArrayIndex(0), iPermutationA(4)
{
}
}   // namespace f4m_1406b8720
