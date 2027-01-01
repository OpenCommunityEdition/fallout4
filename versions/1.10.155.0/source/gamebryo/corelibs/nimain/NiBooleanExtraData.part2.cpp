#include "f4_common.h"
#include <new>

// @f4 0x141bd0240
// NiBooleanExtraData::CreateClone   nibooleanextradata.cpp:26
namespace f4m_141bd0250 {
// src: checked FO4 clone template; target RTTI identifies NiBooleanExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern unsigned char NiInterpolator_INVALID_BOOL;
struct Clone;struct Ctor_FUN_141b965e0{virtual ~Ctor_FUN_141b965e0();void* f8;void* f10;Ctor_FUN_141b965e0();void NiExtraData_CopyMembers(Ctor_FUN_141b965e0*,Clone*);};struct NiBooleanExtraData:Ctor_FUN_141b965e0{unsigned char value;NiBooleanExtraData():value(0){}virtual ~NiBooleanExtraData();NiBooleanExtraData* NiBooleanExtraData_CreateClone(Clone&);};
NiBooleanExtraData* NiBooleanExtraData::NiBooleanExtraData_CreateClone(Clone& clone){Tag tag(0x3c);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiBooleanExtraData),0,false);NiBooleanExtraData* result=memory?new(memory)NiBooleanExtraData:0;NiExtraData_CopyMembers(result,&clone);result->value=value;return result;}
}   // namespace f4m_141bd0250

// @f4 0x141bd0430
// NiBooleanExtraData::CreateObject   nibooleanextradata.cpp:40
namespace f4m_141bd0440 {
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
class NiExtraData : public NiObject {
public:
    // NiExtraData::NiExtraData  // src: PC_PDB_2019 0x141b965e0
    NiExtraData();
    uint8_t pad010[0x8];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiBooleanExtraData : public NiExtraData {
public:
    NiBooleanExtraData() : field018(0) {}
    static NiObject* CreateObject();

    uint8_t field018;  // src: reasoned (+0x18)
    uint8_t unk019;  // src: reasoned (not set by the constructor)
    uint8_t unk01a;  // src: reasoned (not set by the constructor)
    uint8_t unk01b;  // src: reasoned (not set by the constructor)
    uint32_t unk01c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd0440
NiObject* NiBooleanExtraData::CreateObject()
{
    MemoryContextScope context(0x3C);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiBooleanExtraData), 0, false);
    if (memory) {
        return new (memory) NiBooleanExtraData;
    }
    return 0;
}
}   // namespace f4m_141bd0440
