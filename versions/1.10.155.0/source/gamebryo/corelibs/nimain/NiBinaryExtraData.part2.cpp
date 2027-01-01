#include "f4_common.h"
#include <new>
#include <stddef.h>

// @f4 0x141bcfd70
// NiBinaryExtraData::CreateClone   nibinaryextradata.cpp:25
namespace f4m_141bcfd80 {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern void* DAT_142e19808[];
struct Base_FUN_141b965e0 {void** vtable;char fields[0x10];Base_FUN_141b965e0();};
extern void* NiMalloc(size_t);extern int (*imp_memcpy_s)(void*,size_t,const void*,size_t);
struct Object:Base_FUN_141b965e0 {void* data;unsigned count;Object(){count=0;vtable=DAT_142e19808;data=0;}static void* operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(n,0,false);}void NiExtraData_CopyMembers(Object*,void*);Object* NiBinaryExtraData_CreateClone(void*);};
Object* Object::NiBinaryExtraData_CreateClone(void* args){Context context(0x3c);Object* result=new Object;NiExtraData_CopyMembers(result,args);if(count){result->data=NiMalloc(count);imp_memcpy_s(result->data,count,data,count);result->count=count;}else{result->count=0;result->data=0;}return result;}
}   // namespace f4m_141bcfd80

// @f4 0x141bd0070
// NiBinaryExtraData::CreateObject   nibinaryextradata.cpp:50
namespace f4m_141bd0080 {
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
class NiBinaryExtraData : public NiExtraData {
public:
    NiBinaryExtraData() : field020(0) { field018 = 0; }
    static NiObject* CreateObject();

    void* field018;  // src: reasoned (+0x18)
    uint32_t field020;  // src: reasoned (+0x20)
    uint32_t unk024;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd0080
NiObject* NiBinaryExtraData::CreateObject()
{
    MemoryContextScope context(0x3C);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiBinaryExtraData), 0, false);
    if (memory) {
        return new (memory) NiBinaryExtraData;
    }
    return 0;
}
}   // namespace f4m_141bd0080
