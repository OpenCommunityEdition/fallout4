#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <new>

// @f4 0x141c67530
// NiPSysUpdateCtlr::CreateClone   nipsysupdatectlr.cpp:109
namespace f4m_141c67540 {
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

class NiTimeController : public NiObject {
public:
    NiTimeController();
public:
    void CopyMembers(NiTimeController* clone, NiCloningProcess& process);
    unsigned char beforeTime[12];
    float lowKeyTime, highKeyTime;
    unsigned char rest[36];
};
class NiPSysUpdateCtlr : public NiTimeController {
public:
    NiPSysUpdateCtlr() { lowKeyTime = 0.0f; highKeyTime = 0.0f; }
    virtual ~NiPSysUpdateCtlr();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    
};
static_assert(sizeof(NiPSysUpdateCtlr) == 72, "class layout");
// src: PC_PDB_2019 0x141c67540
NiObject* NiPSysUpdateCtlr::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(62);
    NiPSysUpdateCtlr* clone = new NiPSysUpdateCtlr;
    CopyMembers(clone,kCloning);
    return clone;
}
}   // namespace f4m_141c67540

// @f4 0x141c67660
// NiPSysUpdateCtlr::CreateObject   nipsysupdatectlr.cpp:121
namespace f4m_141c67670 {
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
class NiTimeController : public NiObject {
public:
    // NiTimeController::NiTimeController  // src: PC_PDB_2019 0x141ba68d0
    NiTimeController();
    uint8_t pad010[0x8];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiPSysUpdateCtlr : public NiTimeController {
public:
    NiPSysUpdateCtlr() : field01c(0), field020(0.0f) {}
    static NiObject* CreateObject();

    uint32_t unk018;  // src: reasoned (not set by the constructor)
    uint32_t field01c;  // src: reasoned (+0x1c)
    float field020;  // src: reasoned (+0x20)
    uint32_t unk024;  // src: reasoned (not set by the constructor)
    uint64_t unk028;  // src: reasoned (not set by the constructor)
    uint64_t unk030;  // src: reasoned (not set by the constructor)
    uint64_t unk038;  // src: reasoned (not set by the constructor)
    uint64_t unk040;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c67670
NiObject* NiPSysUpdateCtlr::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiPSysUpdateCtlr), 0, false);
    if (memory) {
        return new (memory) NiPSysUpdateCtlr;
    }
    return 0;
}
}   // namespace f4m_141c67670
