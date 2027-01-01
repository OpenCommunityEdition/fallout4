#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1409f7900
// CheckFastTravelCommand::DoExecute   checkfasttravelcommand.cpp:36
namespace f4m_1409f7910 {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
    void Deallocate(void* p, bool aligned) throw();
};
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct ScopedBlock_1409f7910
{
    ScopedBlock_1409f7910() throw() : data(0), size(0) {}
    ~ScopedBlock_1409f7910() throw()
    {
        void* p = data;
        if (p)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(p, false);
        }
    }

    void* data;
    uint32_t size;
};

struct Created_1409f7910
{
    char data[0x28];
};

bool PlayerCharacter_CanFastTravel(void* owner, int id, ScopedBlock_1409f7910* block) throw();
Created_1409f7910* FastTravelCommandResult_ctor(Created_1409f7910* self, uint32_t id, bool a, bool b, ScopedBlock_1409f7910* block) throw();
extern void* pPlayer;

struct CheckFastTravelCommand
{
    char pad00[8];
    uint32_t id;

    Created_1409f7910* CheckFastTravelCommand_DoExecute();
};

Created_1409f7910* CheckFastTravelCommand::CheckFastTravelCommand_DoExecute()
{
    Created_1409f7910* result = 0;
    ScopedBlock_1409f7910 block;
    bool flag = PlayerCharacter_CanFastTravel(pPlayer, -1, &block);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* mem = DAT_1438cc980.Allocate(sizeof(Created_1409f7910), 0, false);
    if (mem)
        result = FastTravelCommandResult_ctor((Created_1409f7910*)mem, id, true, flag, &block);
    return result;
}
}   // namespace f4m_1409f7910

// @f4 0x1409f7c30
// CheckFastTravelCommand::`scalar deleting destructor'
namespace f4m_1409f7c40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CheckFastTravelCommand_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PipboyCommand_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1409f7c40

// @f4 0x142a75be0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a75bf0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a75bf0

// @f4 0x142a75c10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a75c20 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a75c20

// @f4 0x142bc71e0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc71f0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc71f0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc71f0
