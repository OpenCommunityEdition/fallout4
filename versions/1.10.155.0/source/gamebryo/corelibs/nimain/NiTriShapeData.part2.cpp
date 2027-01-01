#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x141bd5e60
// NiTriShapeData::CreateObject   nitrishapedata.cpp:197
namespace f4m_141bd5e70 {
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
class NiTriBasedGeomData : public NiObject {
protected:
    // NiTriBasedGeomData::NiTriBasedGeomData  // src: PC_PDB_2019 0x141bdb180
    NiTriBasedGeomData();
    uint8_t pad010[0x70];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiTriShapeData : public NiTriBasedGeomData {
public:
    NiTriShapeData() : field080(0), field088(0) {}
    static NiObject* CreateObject();

    uint32_t field080;  // src: reasoned (+0x80)
    uint32_t unk084;  // src: reasoned (not set by the constructor)
    void* field088;  // src: reasoned (+0x88)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd5e70
NiObject* NiTriShapeData::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiTriShapeData), 0, false);
    if (memory) {
        return new (memory) NiTriShapeData;
    }
    return 0;
}
}   // namespace f4m_141bd5e70
