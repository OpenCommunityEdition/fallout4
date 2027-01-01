#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include <xmmintrin.h>
#include "NiObject.h"
#include "Setting.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "NiRefObject.h"

// @f4 0x141d78860
// bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::~ThreadLocalCharRBDeferredCmds
namespace f4m_141d78870 {
// Destroys the three deferred-command arrays of one thread: each array gives its block back to its allocator, then
// its base and its allocator are destroyed (the last of them called in tail position).

// The heap block of a BSTArray over a 16-byte aligned allocator.  src: PDB 1.10.155 (type and member layout)
class BSTAlignedHeapArrayAllocatorBase
{
public:
    void*    pBuffer;
    uint32_t iAllocSize;
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(BSTAlignedHeapArrayAllocatorBase* allocator);   // BSTAlignedHeapArrayAllocatorBase::Deallocate (src: PDB 1.10.155)
void BSTAlignedHeapArrayAllocatorBase_dtor(BSTAlignedHeapArrayAllocatorBase* allocator);   // its destructor (src: PDB 1.10.155)
void BSTArrayBase_dtor(BSTArrayBase* base);                            // BSTArrayBase's destructor (src: PDB 1.10.155)

// A BSTArray over the aligned allocator; only its teardown is modelled.
struct AlignedHeapArray
{
    ~AlignedHeapArray()
    {
        if (allocator.pBuffer)
        {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTAlignedHeapArrayAllocatorBase_dtor(&allocator);
    }

    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
};

// src: PDB 1.10.155 (class names, member names and layout)
class bhkCharRigidBodyManager
{
public:
    struct ThreadLocalCharRBDeferredCmds
    {
        ~ThreadLocalCharRBDeferredCmds();

        AlignedHeapArray SetCharRBLinVelCmdA;
        AlignedHeapArray AddConstraintImmCmdA;
        AlignedHeapArray HandleBumpedCharacterCmdA;
    };
};

// src: PDB 1.10.155 (function name)
bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::~ThreadLocalCharRBDeferredCmds()
{
}
}   // namespace f4m_141d78870
