#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x141cd7b10
// BSMergeInstancedTriShape::CreateClone   bsmergeinstancedtrishape.cpp:62
namespace f4m_141cd7b20 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kCamera = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiCloningProcess;

namespace BSGraphics
{
class StructuredBuffer;
class ByteBuffer;

class Renderer
{
public:
    void IncRef(StructuredBuffer* buffer);
    void IncRef(ByteBuffer* buffer);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSTriShape : public NiObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }

    __declspec(nothrow) BSTriShape();
    void CopyMembers(BSTriShape* clone, NiCloningProcess& kCloning);

private:
    unsigned char shapeData[368 - 16];
};

class __declspec(align(16)) BSMergeInstancedTriShape : public BSTriShape
{
public:
    BSMergeInstancedTriShape()
        : pShapeDataBuffer(nullptr), pLookupTableBuffer(nullptr)
    {
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    BSGraphics::StructuredBuffer* pShapeDataBuffer;
    BSGraphics::ByteBuffer* pLookupTableBuffer;
    unsigned int pVertexShaderConstants[8];
    unsigned int NumberOfPrimitivesInLodLevelA[3];
};

static_assert(sizeof(BSMergeInstancedTriShape) == 432, "layout");

// src: PC_PDB_2019 0x141cd7b20
NiObject* BSMergeInstancedTriShape::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    BSMergeInstancedTriShape* clone = new BSMergeInstancedTriShape;
    BSTriShape::CopyMembers(clone, kCloning);
    if (pShapeDataBuffer)
    {
        BSGraphics_gRenderer.IncRef(pShapeDataBuffer);
        clone->pShapeDataBuffer = pShapeDataBuffer;
    }
    if (pLookupTableBuffer)
    {
        BSGraphics_gRenderer.IncRef(pLookupTableBuffer);
        clone->pLookupTableBuffer = pLookupTableBuffer;
    }
    return clone;
}
}   // namespace f4m_141cd7b20

// @f4 0x141cd7d20
// BSMergeInstancedTriShape::CreateObject   bsmergeinstancedtrishape.cpp:83
namespace f4m_141cd7d30 {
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
class BSTriShape : public NiObject {
public:
    // BSTriShape::BSTriShape  // src: PC_PDB_2019 0x141bb6640
    BSTriShape();
    uint8_t pad010[0x160];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSMergeInstancedTriShape : public BSTriShape {
public:
    BSMergeInstancedTriShape() : field170(0), field178(0) {}
    static NiObject* CreateObject();

    void* field170;  // src: reasoned (+0x170)
    void* field178;  // src: reasoned (+0x178)
    uint64_t unk180;  // src: reasoned (not set by the constructor)
    uint64_t unk188;  // src: reasoned (not set by the constructor)
    uint64_t unk190;  // src: reasoned (not set by the constructor)
    uint64_t unk198;  // src: reasoned (not set by the constructor)
    uint64_t unk1a0;  // src: reasoned (not set by the constructor)
    uint64_t unk1a8;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141cd7d30
NiObject* BSMergeInstancedTriShape::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(BSMergeInstancedTriShape), 0x10, true);
    if (memory) {
        return new (memory) BSMergeInstancedTriShape;
    }
    return 0;
}
}   // namespace f4m_141cd7d30
