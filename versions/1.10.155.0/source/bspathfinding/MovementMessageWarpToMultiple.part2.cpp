#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x142536570
// BSTDerivedCreator<MovementMessageWarpToMultiple,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_142536580 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// A message to a moving actor.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MovementMessage {
public:
    MovementMessage() : type(0) {}
    virtual ~MovementMessage();

    uint32_t type;
};

// Tells a moving actor to warp along several points.  src: RTTI (vtable name); layout src: reasoned
class MovementMessageWarpToMultiple : public MovementMessage {
public:
    MovementMessageWarpToMultiple()
    {
    }
    ~MovementMessageWarpToMultiple();

    BSTArray points;
};

// Allocates and constructs a new MovementMessageWarpToMultiple.  src: modding community (Buffout 4 PDB)
template <>
MovementMessage* BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x28, 0, false);  // sizeof(MovementMessageWarpToMultiple)
    return memory ? new (memory) MovementMessageWarpToMultiple : 0;
}
}   // namespace f4m_142536580
