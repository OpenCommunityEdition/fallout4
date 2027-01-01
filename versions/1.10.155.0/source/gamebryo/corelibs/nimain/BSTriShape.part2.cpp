#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include "NiObject.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x141bb6510
// BSTriShape::CreateObject   bstrishape.cpp:82
namespace f4m_141bb6520 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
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

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
// src: RTTI
class BSGeometry : public NiObject {
public:
    // BSGeometry::BSGeometry  // src: PC_PDB_2019 0x141bb0bc0
    BSGeometry();
    uint8_t pad010[0x148];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSTriShape : public BSGeometry {
public:
    BSTriShape() : field158(3), field160(0), field164(0) {}
    static NiObject* CreateObject();

    uint8_t field158;  // src: reasoned (+0x158)
    uint8_t unk159;  // src: reasoned (not set by the constructor)
    uint8_t unk15a;  // src: reasoned (not set by the constructor)
    uint8_t unk15b;  // src: reasoned (not set by the constructor)
    uint32_t unk15c;  // src: reasoned (not set by the constructor)
    uint32_t field160;  // src: reasoned (+0x160)
    uint16_t field164;  // src: reasoned (+0x164)
    uint8_t unk166;  // src: reasoned (not set by the constructor)
    uint8_t unk167;  // src: reasoned (not set by the constructor)
    uint64_t unk168;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bb6520
NiObject* BSTriShape::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(BSTriShape), 0x10, true);
    if (memory) {
        return new (memory) BSTriShape;
    }
    return 0;
}
}   // namespace f4m_141bb6520
