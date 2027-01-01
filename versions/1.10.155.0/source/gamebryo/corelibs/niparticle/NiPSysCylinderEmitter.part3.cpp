#include "f4_common.h"
#include <new>
#include "NiRefObject.h"

// @f4 0x141c62180
// NiPSysCylinderEmitter::CreateClone   nipsyscylinderemitter.cpp:68
namespace f4m_141c62190 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


extern __declspec(thread) unsigned int etMemContextS;
class NiCloningProcess;
class MemoryContext {
public:
    explicit MemoryContext(unsigned int current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContext() { etMemContextS = previous; }
private:
    unsigned int previous;
};

class NiObject {
public:
    virtual ~NiObject();
    unsigned int refCount;
};
class NiPSysVolumeEmitter : public NiObject {
protected:
    NiPSysVolumeEmitter();
public:
    void CopyMembers(NiPSysVolumeEmitter* clone, NiCloningProcess& process);
    unsigned char volumeState[104];
};
class NiPSysCylinderEmitter : public NiPSysVolumeEmitter {
public:
    NiPSysCylinderEmitter() : m_fEmitterRadius(0), m_fEmitterHeight(0) {}
    virtual ~NiPSysCylinderEmitter();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    float m_fEmitterRadius;
    float m_fEmitterHeight;
};
static_assert(sizeof(NiPSysCylinderEmitter)==128,"emitter layout");
// src: PC_PDB_2019 0x141c62190
NiObject* NiPSysCylinderEmitter::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(0x3e);
    NiPSysCylinderEmitter* clone = new NiPSysCylinderEmitter;
    CopyMembers(clone,kCloning);
    clone->m_fEmitterRadius = m_fEmitterRadius;
    clone->m_fEmitterHeight = m_fEmitterHeight;
    return clone;
}
}   // namespace f4m_141c62190

// @f4 0x141c623f0
// NiPSysCylinderEmitter::CreateObject   nipsyscylinderemitter.cpp:89
namespace f4m_141c62400 {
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
class NiObject {
public:
    virtual ~NiObject();
protected:
    uint32_t refCount;
};

// src: RTTI
class NiPSysVolumeEmitter : public NiObject {
protected:
    // NiPSysVolumeEmitter::NiPSysVolumeEmitter  // src: PC_PDB_2019 0x141c7f930
    NiPSysVolumeEmitter();
    uint8_t pad010[0x68];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiPSysCylinderEmitter : public NiPSysVolumeEmitter {
public:
    NiPSysCylinderEmitter() : field078(0), field07c(0.0f) {}
    static NiObject* CreateObject();

    uint32_t field078;  // src: reasoned (+0x78)
    float field07c;  // src: reasoned (+0x7c)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c62400
NiObject* NiPSysCylinderEmitter::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiPSysCylinderEmitter), 0, false);
    if (memory) {
        return new (memory) NiPSysCylinderEmitter;
    }
    return 0;
}
}   // namespace f4m_141c62400
