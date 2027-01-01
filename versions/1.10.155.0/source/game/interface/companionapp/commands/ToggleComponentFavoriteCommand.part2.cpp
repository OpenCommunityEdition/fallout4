#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409fb280
// ToggleComponentFavoriteCommand::Init   togglecomponentfavoritecommand.cpp:37
namespace f4m_1409fb290 {
struct Object;

struct Object
{
	char pad00[0x28];
	unsigned int u28;
	unsigned int u2c;
};

unsigned __int64 Json_Value_op_at(unsigned __int64, unsigned int);
unsigned int Json_Value_asUInt(unsigned __int64);

void ToggleComponentFavoriteCommand_Init(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = Json_Value_op_at(auiArg1, 0);
	unsigned __int64 v0 = r0;
	unsigned int r1 = Json_Value_asUInt(v0);
	apThis->u2c = (unsigned int)r1;
	unsigned __int64 v1 = r1;
	unsigned __int64 r2 = Json_Value_op_at(auiArg1, 1);
	unsigned __int64 v2 = r2;
	unsigned int r3 = Json_Value_asUInt(v2);
	unsigned __int64 v3 = r3;
	apThis->u28 = (unsigned int)v3;
}
}   // namespace f4m_1409fb290

// @f4 0x1409fb2d0
// ToggleComponentFavoriteCommand::DoValidate   togglecomponentfavoritecommand.cpp:46
namespace f4m_1409fb2e0 {
struct MemoryManager_1409f8070;

struct MemoryManager_1409fb2e0;
extern MemoryManager_1409f8070 DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager_1409f8070*,int32_t*);
void* MemoryManager_Allocate(MemoryManager_1409f8070*,size_t,uint32_t,bool);

struct Request_1409fb2e0 {
    uint8_t unk00[8];
    uint32_t id;               
    uint8_t unk0c[0x1c];
    uint32_t expected;         
};

extern uint8_t* DAT_1458d0af0;

uint32_t PipboyInventoryData_QInventoryVersion(void* source);
void* PipboyCommandResult_ctor(void* object, uint32_t id, bool satisfied, uint32_t flags);

void* ToggleComponentFavoriteCommand_DoValidate(Request_1409fb2e0* request)
{
    bool satisfied = request->expected == PipboyInventoryData_QInventoryVersion(DAT_1458d0af0 + 0x358);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((MemoryManager_1409f8070*)&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate((MemoryManager_1409f8070*)&DAT_1438cc980, 0x10, 0, false);
    if (memory)
        return PipboyCommandResult_ctor(memory, request->id, satisfied, 0);
    return 0;
}
}   // namespace f4m_1409fb2e0

// @f4 0x142a76c50
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a76c60 {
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
}   // namespace f4m_142a76c60

// @f4 0x142a76c80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a76c90 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a76c90

// @f4 0x142a76c90
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a76ca0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a76ca0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a76ca0

// @f4 0x142bc7750
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc7760 {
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
void DestroyNiPtrArray_142bc7760() {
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
}   // namespace f4m_142bc7760
