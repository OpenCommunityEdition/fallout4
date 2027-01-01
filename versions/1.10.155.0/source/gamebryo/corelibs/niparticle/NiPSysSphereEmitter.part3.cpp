#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x141c79400
// NiPSysSphereEmitter::CreateClone   nipsyssphereemitter.cpp:71
namespace f4m_141c79410 {
// src: checked FO4 clone template; target RTTI identifies NiPSysSphereEmitter. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141c7f930{virtual ~Ctor_FUN_141c7f930();void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;void* f50;void* f58;void* f60;void* f68;void* f70;Ctor_FUN_141c7f930();void NiPSysVolumeEmitter_CopyMembers(Ctor_FUN_141c7f930*,Clone*);};struct NiPSysSphereEmitter:Ctor_FUN_141c7f930{float radius;NiPSysSphereEmitter():radius(0){}virtual ~NiPSysSphereEmitter();NiPSysSphereEmitter* NiPSysSphereEmitter_CreateClone(Clone&);};NiPSysSphereEmitter* NiPSysSphereEmitter::NiPSysSphereEmitter_CreateClone(Clone& clone){Tag tag(0x3e);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiPSysSphereEmitter),0,false);NiPSysSphereEmitter* result=memory?new(memory)NiPSysSphereEmitter:0;NiPSysVolumeEmitter_CopyMembers(result,&clone);result->radius=radius;return result;}
}   // namespace f4m_141c79410

// @f4 0x141c79620
// NiPSysSphereEmitter::CreateObject   nipsyssphereemitter.cpp:91
namespace f4m_141c79630 {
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
class NiPSysVolumeEmitter : public NiObject {
protected:
    // NiPSysVolumeEmitter::NiPSysVolumeEmitter  // src: PC_PDB_2019 0x141c7f930
    NiPSysVolumeEmitter();
    uint8_t pad010[0x68];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiPSysSphereEmitter : public NiPSysVolumeEmitter {
public:
    NiPSysSphereEmitter() : field078(0.0f) {}
    static NiObject* CreateObject();

    float field078;  // src: reasoned (+0x78)
    uint32_t unk07c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c79630
NiObject* NiPSysSphereEmitter::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiPSysSphereEmitter), 0, false);
    if (memory) {
        return new (memory) NiPSysSphereEmitter;
    }
    return 0;
}
}   // namespace f4m_141c79630
