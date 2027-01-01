#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1409fad30
// SortInventoryCommand::Init   sortinventorycommand.cpp:36
namespace f4m_1409fad40 {
uint64_t Json_Value_size(uint64_t);
uint64_t Json_Value_op_at(uint64_t, uint32_t);
uint64_t Json_Value_isInt(uint64_t);
uint64_t Json_Value_asInt(uint64_t);

uint64_t SortInventoryCommand_Init(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = Json_Value_size(arg2);
    if (static_cast<uint32_t>(callResult1) != 1) {
        return callResult1;
    }
    const uint64_t callResult2 = Json_Value_op_at(arg2, 0);
    const uint64_t callResult3 = Json_Value_isInt(callResult2);
    if (static_cast<uint8_t>(callResult3) == 0) {
        return callResult3;
    }
    const uint64_t callResult4 = Json_Value_op_at(arg2, 0);
    const uint64_t callResult5 = Json_Value_asInt(callResult4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = static_cast<uint32_t>(callResult5);
    return callResult5;
}
}   // namespace f4m_1409fad40

// @f4 0x1409fad90
// SortInventoryCommand::DoValidate   sortinventorycommand.cpp:50
namespace f4m_1409fada0 {
extern uint8_t DAT_1438cc980[];
extern int32_t DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* __restrict manager, int32_t* __restrict state);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint64_t alignment, bool aligned);

class PipboyCommandResult {
public:
    PipboyCommandResult(uint32_t commandId, bool succeeded, bool shouldReply);
};

class PipboyCommand {
public:
    virtual ~PipboyCommand();
    virtual void Unk08();
    uint32_t CommandId;
    uint32_t field0c;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
};

class SortInventoryCommand : public PipboyCommand {
public:
    virtual PipboyCommandResult const* DoValidate() const;
    int32_t CurrentFilterIndex;
};

extern "C" PipboyCommandResult* PipboyCommandResult_ctor(PipboyCommandResult* __restrict result, uint32_t commandId, bool succeeded, bool shouldReply);

// src: PC_PDB_2019 0x1409fada0
PipboyCommandResult const* SortInventoryCommand::DoValidate() const
{
    if (2 != DAT_1438cce00)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    PipboyCommandResult* result = static_cast<PipboyCommandResult*>(MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, false));
    if (result) {
        return 0 <= CurrentFilterIndex && static_cast<unsigned int>(CurrentFilterIndex) < 7 ? PipboyCommandResult_ctor(result, CommandId, true, 0) : PipboyCommandResult_ctor(result, CommandId, false, 0);
    }
    return nullptr;
}
}   // namespace f4m_1409fada0

// @f4 0x142a76a60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a76a70 {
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
}   // namespace f4m_142a76a70

// @f4 0x142a76a90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a76aa0 {
extern char BSPointerHandleManager_HandleManagerLock;
extern void BSReadWriteLock_ctor(void* object);

void init_HandleManagerLock() {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a76aa0

// @f4 0x142a76aa0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a76ab0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a76ab0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a76ab0

// @f4 0x142bc76c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc76d0 {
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
void DestroyNiPtrArray_142bc76d0() {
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
}   // namespace f4m_142bc76d0
