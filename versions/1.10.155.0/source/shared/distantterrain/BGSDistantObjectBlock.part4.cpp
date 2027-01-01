#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <Windows.h>
#include "BSFixedString.h"
#include <utility>
#include "MemoryManager.h"
#include "TESForm.h"

// @f4 0x1407a6db0
// BGSBtoDB::DBTraits::ArgsType::ArgsType   bgsdistantobjectblock.cpp:550
namespace f4m_1407a6dc0 {

class NiTexture;
template <class T> class NiPointer;

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
    enum ErrorCode { kErrorNone = 0 };

    template <class T> class EntryDB;
    template <class TTraits, class TDB> struct EntryDBTraits {
        struct CArgs {};
    };
    template <class TData, class TArgs> class Entry {};

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        TEntry* pEntry;
        RHandleType() : pEntry(0) {}
    };
}

namespace BSTextureDB {
    typedef BSResource::Entry<NiPointer<NiTexture>,
        BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs> TexEntry;
    typedef BSResource::RHandleType<TexEntry, BSResource::EntryDB<DBTraits> > TexHandle;

    BSResource::ErrorCode Request(const char* apName, TexHandle& arHandle, bool abA, bool abB,
        uint32_t auiA, uint32_t auiB, bool abC, bool abD, bool abE);
}

class TESWorldSpace {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual const char* GetEditorID();
};

class BGSTerrainManager {
public:
    uint64_t unk00;
    TESWorldSpace* pWorldSpace;
};

class BGSTerrainNode {
public:
    BGSTerrainManager* pManager;
};

extern "C" void BGSTerrainUtils_BuildObjectDiffuseTextureAtlasFileName(char* apBuf, uint32_t auiBufLen, const char* apWorldName);
extern "C" void BGSTerrainUtils_BuildObjectNormalTextureAtlasFileName(char* apBuf, uint32_t auiBufLen, const char* apWorldName);

class BGSTerrainUtils {
public:
    static void BuildObjectSpecTextureAtlasFileName(char* apBuf, uint32_t auiBufLen, const char* apWorldName);
};

namespace BGSBtoDB {
    struct DBTraits {
        struct ArgsType {
            BGSTerrainNode* pNode;
            int32_t iCellX;
            int32_t iCellY;
            BSTextureDB::TexHandle Diffuse;
            BSTextureDB::TexHandle Normal;
            BSTextureDB::TexHandle Specular;

            ArgsType(BGSTerrainNode* apNode, short asCellX, short asCellY);
        };
    };
}

// src: PC_PDB_2019 0x1407a6dc0
BGSBtoDB::DBTraits::ArgsType::ArgsType(BGSTerrainNode* apNode, short asCellX, short asCellY)
    : pNode(apNode), iCellX(asCellX), iCellY(asCellY)
{
    TESWorldSpace* pWorld = apNode->pManager->pWorldSpace;
    char name[260];

    BGSTerrainUtils_BuildObjectDiffuseTextureAtlasFileName(name, 260, pWorld->GetEditorID());
    BSTextureDB::Request(name, Diffuse, true, false, 3, 0, false, true, false);
    BGSTerrainUtils_BuildObjectNormalTextureAtlasFileName(name, 260, pWorld->GetEditorID());
    BSTextureDB::Request(name, Normal, true, false, 3, 0, false, false, false);
    BGSTerrainUtils::BuildObjectSpecTextureAtlasFileName(name, 260, pWorld->GetEditorID());
    BSTextureDB::Request(name, Specular, true, false, 3, 0, false, false, false);
}
}   // namespace f4m_1407a6dc0

// @f4 0x1407a6f60
// BGSBtoDB::DBTraits::ArgsType::operator=   bgsdistantobjectblock.cpp:571
namespace f4m_1407a6f70 {
// Pointer-owning member whose move assignment releases any previous target.
struct OwnedHandle {
    void* object;
};

// Move assignment: the array descriptor is copied field by field, then the
// three owned handles are moved into place.
struct MoveTarget {
    void* data;
    uint32_t capacity;
    uint32_t size;
    OwnedHandle first;
    OwnedHandle second;
    OwnedHandle third;
};

void BSResource_RHandleType_op_assign(OwnedHandle* destination, OwnedHandle* source);

MoveTarget* DBTraits_ArgsType_op_assign(MoveTarget* self, MoveTarget* other)
{
    self->data = other->data;
    self->capacity = other->capacity;
    self->size = other->size;
    BSResource_RHandleType_op_assign(&self->first, &other->first);
    BSResource_RHandleType_op_assign(&self->second, &other->second);
    BSResource_RHandleType_op_assign(&self->third, &other->third);
    return self;
}
}   // namespace f4m_1407a6f70

// @f4 0x1407a6fc0
// BGSBtoDB::DBTraits::ArgsType::WaitForTextures   bgsdistantobjectblock.cpp:564
namespace f4m_1407a6fd0 {
uint64_t BSTextureDB_WaitFor(uint64_t, uint8_t);

uint64_t DBTraits_ArgsType_WaitForTextures(uint64_t arg1)
{
    BSTextureDB_WaitFor((arg1 + 16), 1);
    BSTextureDB_WaitFor(arg1 + 0x18, 1);
    return BSTextureDB_WaitFor(arg1 + 0x20, 1);
}
}   // namespace f4m_1407a6fd0

// @f4 0x1407a7200
// BGSBtoDB::DBTraits::Destroy   bgsdistantobjectblock.cpp:611
namespace f4m_1407a7210 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BGSDistantObjectBlock_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BGSBtoDB_DBTraits_Destroy(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[0]);
    if (ptr != nullptr) {
        BGSDistantObjectBlock_dtor(ptr);
        HeapFree(ptr);
        self[0] = nullptr;
        return;
    }
    self[0] = nullptr;
}
}   // namespace f4m_1407a7210

// @f4 0x1407a7280
// BGSBtoDB::DBTraits::IsReleasable   bgsdistantobjectblock.cpp:618
namespace f4m_1407a7290 {
// Always true (a trivial override).
bool BGSBtoDB_DBTraits_IsReleasable()
{
    return true;
}
}   // namespace f4m_1407a7290

// @f4 0x1407a73d0
// BGSBtoDB::OutputCache   bgsdistantobjectblock.cpp:747
namespace f4m_1407a73e0 {
extern unsigned char DAT_145a077c8[];
void BSResource_EntryQueue_Push(__int64, __int64);
void BSResource_REntryCache_ForEach(__int64, __int64);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(__int64);

void BGSBtoDB_OutputCache(__int64 a0, int a1)
{
    struct { __int64 q[52]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v_lh0;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1029;
    unsigned int v1038;
    __int64 v1039;
    unsigned int v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 t6;
    __int64 t7;
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)((__int64)(a0));
    v1004 = (__int64)((__int64)(*(__int64*)DAT_145a077c8));
    v1005 = (__int64)((__int64)&lframe + (__int64)16);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
    *(int*)((char*)((__int64)&lframe) + 412) = (int)((unsigned int)(a1));
    v1006 = (__int64)((__int64)&v_lh0);
    v1007 = (__int64)((__int64)&lframe);
    v1008 = (__int64)(v1004 + (__int64)384);
    v_lh0 = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1006);
    {
        __int64& v1008_in1 = v1008;
        __int64& v1007_in1 = v1007;
        __int64& v1022_in1 = v1022;
        __int64& v_lh0_in1 = v_lh0;
        __int64& v1023_in1 = v1023;
        __int64& v1024_in1 = v1024;
        unsigned char& v1029_in1 = v1029;
        unsigned int& v1038_in1 = v1038;
        __int64& v1039_in1 = v1039;
        unsigned int& v1040_in1 = v1040;
        __int64& v1041_in1 = v1041;
        __int64& t6_in1 = t6;
        __int64& v1042_in1 = v1042;
        __int64& v1043_in1 = v1043;
        __int64& t7_in1 = t7;
        __int64& v1044_in1 = v1044;
        BSResource_REntryCache_ForEach((__int64)(v1008_in1), (__int64)(v1007_in1));
        v1022_in1 = (__int64)(v_lh0_in1);
        if (v1022_in1 != (__int64)0) {
            v1023_in1 = (__int64)(v1022_in1);
            v1024_in1 = (__int64)((__int64)(*(__int64*)DAT_145a077c8));
            v1029_in1 = (unsigned char)BSResource_EntryDBBaseUtil_ReleaseEntryAction((__int64)(v1023_in1));
            if (v1029_in1 != (unsigned char)0) {
                v1038_in1 = (unsigned int)(*(int*)((char*)(v1024_in1) + 86784));
                v1039_in1 = (__int64)(v1022_in1);
                v1040_in1 = (int)(v1038_in1 + (unsigned int)127);
                v1041_in1 = (unsigned int)(v1040_in1 & (unsigned int)127);
                t6_in1 = (__int64)(v1041_in1 << (int)1);
                v1042_in1 = (__int64)(v1041_in1 + t6_in1);
                v1043_in1 = (__int64)(v1042_in1 + (__int64)10464);
                t7_in1 = (__int64)(v1043_in1 << (int)3);
                v1044_in1 = (__int64)(v1024_in1 + t7_in1);
                BSResource_EntryQueue_Push((__int64)(v1044_in1), (__int64)(v1039_in1));
            }
        }
    }
    return;
}
}   // namespace f4m_1407a73e0

// @f4 0x1407a7480
// BGSBtoDB::Request   bgsdistantobjectblock.cpp:657
namespace f4m_1407a7490 {
// The named object a request is for: slot 58 (vtable offset 0x1D0) gives its file name.
class A7490Named {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFileName();  // 58
};

// What the request's source points at: the named object at +0x08.
struct A7490SourceData {
    void* unk00;          // 00
    A7490Named* named;    // 08
};

// The request's source.
struct A7490Source {
    A7490SourceData* data;  // 00
};

// The request built for the loader (0x30 bytes).
struct A7490Request {
    char unk00[0x30];  // 00
};

// The loader manager: its queue at +0x100.
struct A7490Manager {
    char unk000[0x100];  // 000
    char queue[0x08];    // 100
};

// The key made from a path (0x10 bytes).
struct A7490Key {
    char unk00[0x10];  // 00
};

class A7490Owner;

extern A7490Manager* DAT_145a077c8;  // the loader manager
extern void (*DAT_1436d8c38)();      // what runs when the loader reports a failure

void BGSTerrainUtils_BuildObjectMeshFileName(char* buffer, uint32_t size, const char* name, uint16_t unk1, uint16_t unk2, uint32_t unk3);  // builds the path
void* DBTraits_ArgsType_ctor(A7490Request* request, A7490Source* source, uint16_t unk1, uint16_t unk2);  // builds the request
A7490Key* BSResource_ID_ctor(A7490Key* key, const char* path);                                                // the path's key
uint32_t BSResource_EntryDBBase_Request(void* queue, const char* path, A7490Key* key, A7490Owner* owner, bool unk1, uint32_t unk2,
                       void* request);                                                         // queues the load
void DBTraits_ArgsType_dtor(A7490Request* request);                                                     // destroys the request
void BSResource_RHandleType_op_assign_2(A7490Owner* owner, uint32_t unk);                                           // resets the owner

// src: reasoned name (queues a file load; the real name is not known yet).
// Builds the file's path from the source's name, queues the load for the owner and returns the queue's result; a
// result of 6 runs the failure hook, and any result other than 0 or 6 resets the owner.
uint32_t BGSBtoDB_Request(A7490Owner* owner, A7490Source* source, uint32_t unk3, uint16_t unk1, uint16_t unk2)
{
    char path[0x104];
    BGSTerrainUtils_BuildObjectMeshFileName(path, sizeof(path), source->data->named->GetFileName(), unk1, unk2, unk3);
    A7490Manager* manager = DAT_145a077c8;
    A7490Request request;
    void* built = DBTraits_ArgsType_ctor(&request, source, unk1, unk2);
    A7490Key keyStorage;
    A7490Key* key = BSResource_ID_ctor(&keyStorage, path + 5);
    const uint32_t result = BSResource_EntryDBBase_Request(manager->queue, path + 5, key, owner, false, 0, built);
    if (result == 6) {
        DAT_1436d8c38();
    }
    DBTraits_ArgsType_dtor(&request);
    if (result != 0 && result != 6) {
        BSResource_RHandleType_op_assign_2(owner, 0);
    }
    return result;
}
}   // namespace f4m_1407a7490

// @f4 0x1407a75a0
// BGSBtoDB::Demand   bgsdistantobjectblock.cpp:677
namespace f4m_1407a75b0 {
struct Manager_1407a75b0 {
    char unk000[0x100];                  
    char area;                           
};

extern Manager_1407a75b0* DAT_145a077c8;

struct VirtualTarget_1407a75b0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unf0() = 0;
    virtual void unf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void* unk1d0() = 0;
};

struct InnerHolder_1407a75b0 {
    uint64_t unk00;                      
    VirtualTarget_1407a75b0* unk08;      
};

struct Source_1407a75b0 {
    InnerHolder_1407a75b0* unk00;        
};

struct Local30_1407a75b0 {
    uint64_t unk00;                      
    uint64_t unk08;                      
};

struct WorkArea_1407a75b0 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
};

struct Buffer_1407a75b0 {
    uint32_t unk00;                      
    uint8_t unk04;                       
    uint8_t state;                       
    char rest[0xFE];                     
};

bool BSResource_IEntryDB_QCanRequestWait(void* arg1, void* arg2, uint32_t arg3, uint16_t arg4);
int BGSBtoDB_Request(void* arg1, void* arg2, uint32_t arg3, uint16_t arg4, uint16_t arg5);
int BSResource_EntryDB_WaitFor(Manager_1407a75b0* manager, void* arg1, int mode, int code);
void BGSTerrainUtils_BuildObjectMeshFileName(Buffer_1407a75b0* buffer, uint32_t size, void* info, uint16_t arg4, uint16_t arg5, uint32_t arg3);
void* DBTraits_ArgsType_ctor(WorkArea_1407a75b0* area, void* arg2, uint16_t arg4, uint16_t arg5);
void* BSResource_ID_ctor(Local30_1407a75b0* local, uint8_t* state);
int BSResource_EntryDBBase_Demand(void* manager, uint8_t* state, void* value, void* arg1, bool flag, void* data);
void DBTraits_ArgsType_dtor(WorkArea_1407a75b0* area);
void BSResource_RHandleType_op_assign_2(void* arg1, int mode);

int BGSBtoDB_Demand(void* arg1, Source_1407a75b0* arg2, uint32_t arg3, uint16_t arg4, uint16_t arg5)
{
    int result = (int)arg3;
    if (BSResource_IEntryDB_QCanRequestWait(arg1, arg2, arg3, arg4))
    {
        int status = BGSBtoDB_Request(arg1, arg2, arg3, arg4, arg5);
        if (status == 6)
            return BSResource_EntryDB_WaitFor(DAT_145a077c8, arg1, 0, status + 1);
        return status;
    }

    VirtualTarget_1407a75b0* target = arg2->unk00->unk08;
    void* info = target->unk1d0();

    Local30_1407a75b0 local;
    WorkArea_1407a75b0 area;
    Buffer_1407a75b0 buffer;

    BGSTerrainUtils_BuildObjectMeshFileName(&buffer, 0x104, info, arg4, arg5, arg3);

    Manager_1407a75b0* manager = DAT_145a077c8;
    void* data = DBTraits_ArgsType_ctor(&area, arg2, arg4, arg5);

    void* value = BSResource_ID_ctor(&local, &buffer.state);
    result = BSResource_EntryDBBase_Demand(&manager->area, &buffer.state, value, arg1, false, data);
    DBTraits_ArgsType_dtor(&area);

    if (result != 0 && result != 6)
        BSResource_RHandleType_op_assign_2(arg1, 0);
    return result;
}
}   // namespace f4m_1407a75b0

// @f4 0x1407a78f0
// BGSDistantObjectBlock::~BGSDistantObjectBlock   bgsdistantobjectblock.cpp:118
namespace f4m_1407a7900 {
struct NiNode {
    void* __vftable;
    unsigned int m_uiRefCount;
};
struct BGSDistantObjectBlock;

struct NiPointer_NiNode {
    NiNode* m_pObject;
};

struct BSTArray_uint {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct __declspec(align(8)) BGSDistantObjectBlock {
    void* pNode;                        // offset 0
    NiPointer_NiNode spNode;           // offset 8
    BSTArray_uint pInstanceGroups;     // offset 0x10 (24 bytes, aligned to 8)
    bool bDoneLoading;                 // offset 0x28
    bool bAttached;                     // offset 0x29
    bool bPrepared;                     // offset 0x2a
};

void __fastcall BGSDistantObjectBlock_Detach(BGSDistantObjectBlock* thisPtr);  // Detach
void __fastcall BGSDistantObjectBlock_RemoveInstanceGroups(BGSDistantObjectBlock* thisPtr);  // RemoveInstanceGroups
void __fastcall BSTArrayBase_dtor(BSTArrayBase* base);             // BSTArrayBase dtor
void __fastcall BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* alloc);   // BSTArrayHeapAllocator::Deallocate
void __fastcall BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);   // BSTArrayHeapAllocator dtor

extern unsigned DAT_145a077a4;  // uiTotalBlocksCreated

void __fastcall BGSDistantObjectBlock_dtor(BGSDistantObjectBlock* thisPtr)  // src: PDB 1.10.155
{
    if (thisPtr->bAttached)
        BGSDistantObjectBlock_Detach(thisPtr);
    else
        BGSDistantObjectBlock_RemoveInstanceGroups(thisPtr);

    --DAT_145a077a4;

    NiNode* pObject = thisPtr->spNode.m_pObject;
    if (pObject != nullptr)
    {
        thisPtr->spNode.m_pObject = nullptr;
        long result = _InterlockedDecrement((long*)&pObject->m_uiRefCount);
        if (result == 0)
        {
            void** vftable = *(void***)pObject;
            ((void(__fastcall *)(NiNode*))vftable[1])(pObject);
        }
    }

    if (thisPtr->pInstanceGroups.allocator.data != nullptr)
    {
        BSTArrayHeapAllocator_Deallocate(&thisPtr->pInstanceGroups.allocator);
        thisPtr->pInstanceGroups.base.size = 0;
    }

    BSTArrayBase_dtor(&thisPtr->pInstanceGroups.base);
    BSTArrayHeapAllocator_dtor(&thisPtr->pInstanceGroups.allocator);

    NiNode* pObject2 = thisPtr->spNode.m_pObject;
    if (pObject2 != nullptr)
    {
        long result2 = _InterlockedDecrement((long*)&pObject2->m_uiRefCount);
        if (result2 == 0)
        {
            void** vftable2 = *(void***)pObject2;
            ((void(__fastcall *)(NiNode*))vftable2[1])(pObject2);
        }
    }
}
}   // namespace f4m_1407a7900

// @f4 0x1407a7a50
// BGSDistantObjectBlock::GetMesh   bgsdistantobjectblock.cpp:755
namespace f4m_1407a7a60 {
class DispatchInterface1407a7a60_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};
class DispatchInterface1407a7a60_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BGSDistantObjectBlock_GetMesh(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint16_t value3 = *reinterpret_cast<const uint16_t*>(value1 + 0x134);
    if (!(value2 >= static_cast<uint32_t>(value3))) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x128);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + (static_cast<uint64_t>(value2) * 8));
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface1407a7a60_24*>(value5)->Invoke(arg2, value1);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x128);
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8);
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value9);
        return reinterpret_cast<DispatchInterface1407a7a60_38*>(value9)->Invoke();
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1407a7a60

// @f4 0x1407a7bf0
// BGSDistantObjectBlock::UpdateMultiBoundVisibility   bgsdistantobjectblock.cpp:284
namespace f4m_1407a7c00 {
class NiCamera
{
public:
    uint8_t pad00[0xa0];
    float fWorldX;
    float fWorldY;
    float fWorldZ;
};

class BSCullingProcess;
class BGSDistantObjectBlock;

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread

// Switches the thread's allocation context and restores the previous one afterwards.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

namespace BSResource
{
    struct EntryBase
    {
    };

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    struct DistantObjectEntry : public EntryBase
    {
    };

    struct EntryQueue
    {
        uint64_t pHead;
        uint64_t pTail;
        uint64_t uiCount;

        void BSResource_EntryQueue_Push(DistantObjectEntry* apEntry);
    };

    struct EntryBucketQueue
    {
        EntryQueue kBuckets[128];
        uint32_t uiWriteBucket;

        void BSResource_EntryBucketQueue_Process(struct ReleaseBucketFunctor& arFunctor);

        // Queues the entry in the bucket processed last.
        void PushDeferred(DistantObjectEntry* apEntry)
        {
            uint32_t uiBucket = uiWriteBucket + 0x7f;
            const uint32_t* pBucket = &uiBucket;
            kBuckets[*pBucket & 0x7f].BSResource_EntryQueue_Push(apEntry);
        }
    };

    struct EntryCache
    {
        void BSResource_REntryCache_ForEach_2(void* apFunctor);
    };

    struct EntryDBCore;

    // Finishes the entries waiting in one release bucket.
    struct ReleaseBucketFunctor
    {
        EntryDBCore* pDB;
    };

    struct EntryDBCore
    {
        uint8_t pad000[0x80];
        EntryCache kCache;
        uint8_t pad081[0x14600 - 0x81];
        EntryBucketQueue kReleaseQueue;

        void ProcessReleaseQueue()
        {
            ReleaseBucketFunctor kFunctor = { this };
            for (uint32_t i = 0; i < 128; ++i)
            {
                kReleaseQueue.BSResource_EntryBucketQueue_Process(kFunctor);
            }
        }
    };

    struct EntryDBHeader
    {
        uint8_t pad000[0x100];
    };

    struct EntryDB : public EntryDBHeader, public EntryDBCore
    {
    };
}

extern BSResource::EntryDB* DAT_145a077c8;

// Marks the visible multi-bounds of every loaded block.
struct UpdateMultiBoundFunctor
{
    BSCullingProcess* pCullProc;
    float fCameraX;
    float fCameraY;
    float fCameraZ;
};

// Visits every cached block, keeping the last released entry.
struct VisitCachedBlocks
{
    UpdateMultiBoundFunctor* pFunctor;
    BSResource::DistantObjectEntry** ppEntry;
};


class BGSDistantObjectBlock
{
public:
    static void UpdateMultiBoundVisibility(const NiCamera* apCamera, BSCullingProcess& aCullProc);
};

// src: PC_PDB_2019 0x1407a7c00
void BGSDistantObjectBlock::UpdateMultiBoundVisibility(const NiCamera* apCamera, BSCullingProcess& aCullProc)
{
    AllocationContextScope kContext;
    kContext.Enter(0x54);

    UpdateMultiBoundFunctor functor;
    functor.pCullProc = &aCullProc;
    functor.fCameraX = apCamera->fWorldX;
    functor.fCameraY = apCamera->fWorldY;
    functor.fCameraZ = apCamera->fWorldZ;

    DAT_145a077c8->ProcessReleaseQueue();

    BSResource::DistantObjectEntry* pEntry = 0;
    VisitCachedBlocks kVisitor = { &functor, &pEntry };
    DAT_145a077c8->kCache.BSResource_REntryCache_ForEach_2(&kVisitor);

    BSResource::DistantObjectEntry* pReleased = pEntry;
    if (pReleased)
    {
        BSResource::EntryDB* pDB = DAT_145a077c8;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pReleased))
        {
            pDB->kReleaseQueue.PushDeferred(pReleased);
        }
    }

    kContext.Leave();
}
}   // namespace f4m_1407a7c00

// @f4 0x1407a7d30
// BGSDistantObjectBlock::UpdateInstanceVisibility   bgsdistantobjectblock.cpp:780
namespace f4m_1407a7d40 {
struct Context_1407a7d40 {
    void* deferred;
};

extern __declspec(thread) Context_1407a7d40* BSGraphics_pCurContext;

namespace BSGraphics {
struct Renderer_1461e0900 {
    void BSGraphics_Renderer_Lock() throw();
    void BSGraphics_Renderer_Unlock() throw();
};
}
extern BSGraphics::Renderer_1461e0900 BSGraphics_gRenderer;

namespace BSPreCulledObjects {
bool QEnabled() throw();
}

class BSDistantObjectInstanceRenderer {
public:
    static BSDistantObjectInstanceRenderer& QInstance() throw();
    void ShowAllForBlock(unsigned int id) throw();
    void UpdateBlockVisibility(unsigned int id, bool (*filter)(unsigned int)) throw();
};

bool lambda_dcc94a80(unsigned int id);

struct RendererLock_1407a7d40 {
    RendererLock_1407a7d40() throw() { if (BSGraphics_pCurContext->deferred == 0) BSGraphics_gRenderer.BSGraphics_Renderer_Lock(); }
    ~RendererLock_1407a7d40() throw() { if (BSGraphics_pCurContext->deferred == 0) BSGraphics_gRenderer.BSGraphics_Renderer_Unlock(); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    T* QBuffer() { return (T*)data; }
};

class BGSDistantObjectBlock {
public:
    void UpdateInstanceVisibility(bool abShowAll);

    void* pNode;                                        // 0x00
    void* spNode;                                       // 0x08
    BSTArray<unsigned int, BSTArrayHeapAllocator> pInstanceGroups;  // 0x10
    bool bDoneLoading;                                  // 0x28
    bool bAttached;                                     // 0x29
    bool bPrepared;                                     // 0x2a
};

// src: PC_PDB_2019 0x1407a7d40
void BGSDistantObjectBlock::UpdateInstanceVisibility(bool abShowAll)
{
    if (!BSPreCulledObjects::QEnabled()) {
        RendererLock_1407a7d40 lock;
        for (uint32_t i = 0; i < pInstanceGroups.QSize(); ++i) {
            if (abShowAll)
                BSDistantObjectInstanceRenderer::QInstance().ShowAllForBlock(pInstanceGroups.QBuffer()[i]);
            else
                BSDistantObjectInstanceRenderer::QInstance().UpdateBlockVisibility(pInstanceGroups.QBuffer()[i], lambda_dcc94a80);
        }
    }
}
}   // namespace f4m_1407a7d40

// @f4 0x1407a7f10
// BGSDistantObjectBlock::UpdateLODFade   bgsdistantobjectblock.cpp:503
namespace f4m_1407a7f20 {
extern "C" void BSShaderProperty_SetFlag(void* self, uint32_t flag, bool value);

struct Cls_1407a7f20 {
    uint8_t unk00[8];
    void* unk08;
};

struct Sub_1407a7f20 {
    uint8_t unk00[0x128];
    void** unk128;
    uint8_t unk130[4];
    uint16_t unk134;
};

struct Prop_1407a7f20 {
    uint8_t unk00[0x64];
    float unk64;
};

extern "C" void BGSDistantObjectBlock_UpdateLODFade(Cls_1407a7f20* self, float value, bool flag)
{
    Sub_1407a7f20* sub = static_cast<Sub_1407a7f20*>(self->unk08);
    uint32_t count = sub->unk134;
    uint32_t i = 0;
    if (count != 0) {
        do {
            if (i >= count) {
                goto next;
            }
            void* obj = sub->unk128[i];
            void** vtbl = *reinterpret_cast<void***>(obj);
            void* r = reinterpret_cast<void*(*)(void*)>(vtbl[4])(obj);
            void* r2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x128);
            void* r3 = *reinterpret_cast<void**>(r2);
            void** vtbl2 = *reinterpret_cast<void***>(r3);
            void* r4 = reinterpret_cast<void*(*)(void*)>(vtbl2[0xd])(r3);
            if (r4 != nullptr) {
                Prop_1407a7f20* prop = static_cast<Prop_1407a7f20*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r4) + 0x138));
                prop->unk64 = value;
                BSShaderProperty_SetFlag(prop, 0x3a, flag);
            }
        next:
            sub = static_cast<Sub_1407a7f20*>(self->unk08);
            ++i;
            count = sub->unk134;
        } while (i < count);
    }
}
}   // namespace f4m_1407a7f20

// @f4 0x1407a7fb0
// BGSDistantObjectBlock::DisableBlockVisibility   bgsdistantobjectblock.cpp:305
namespace f4m_1407a7fc0 {
// addr: 0x1407a7fc0
// src: PC_PDB_2019 0x1407a7fc0

// src: reasoned name
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *entry);
extern void *DAT_145a077c8;

struct EntryQueue1407a7fc0
{
    void BSResource_EntryQueue_Push(void *entry);
    void *head;
    void *tail;
    void *lock;
};

// A ring of 128 release queues of 24 bytes each, followed by the current ring index.
struct DB1407a7fc0
{
    char pad[0x14700];
    EntryQueue1407a7fc0 queues[128];
    volatile uint32_t current;
};

struct FindEntry1407a7fc0
{
    char *key;
    void **result;
};

struct EntryLock1407a7fc0
{
    void BSResource_REntryCache_ForEach_3(FindEntry1407a7fc0 *functor);
};

// BGSDistantObjectBlock::DisableBlockVisibility
void BGSDistantObjectBlock_DisableBlockVisibility()
{
    void *entry = 0;
    char key;
    FindEntry1407a7fc0 functor;
    functor.key = &key;
    functor.result = &entry;
    ((EntryLock1407a7fc0 *)((char *)DAT_145a077c8 + 0x180))->BSResource_REntryCache_ForEach_3(&functor);
    void *found = entry;
    if (found) {
        void *owner = DAT_145a077c8;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(found)) {
            // The released entry goes to the previous slot of the ring.
            DB1407a7fc0 *db = (DB1407a7fc0 *)owner;
            uint32_t prev = db->current + 127;
            uint64_t idx = prev & 127;
            ((EntryQueue1407a7fc0 *)&((uint64_t *)owner)[(idx << 1) + idx + 0x28e0])->BSResource_EntryQueue_Push(found);
        }
    }
}
}   // namespace f4m_1407a7fc0

// @f4 0x1407a8050
// BGSDistantObjectBlock::EnableBlockVisibility   bgsdistantobjectblock.cpp:310
namespace f4m_1407a8060 {
// addr: 0x1407a7fc0
// src: PC_PDB_2019 0x1407a7fc0

// src: reasoned name
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *entry);
extern void *DAT_145a077c8;

struct EntryQueue1407a7fc0
{
    void BSResource_EntryQueue_Push(void *entry);
    void *head;
    void *tail;
    void *lock;
};

// A ring of 128 release queues of 24 bytes each, followed by the current ring index.
struct DB1407a7fc0
{
    char pad[0x14700];
    EntryQueue1407a7fc0 queues[128];
    volatile uint32_t current;
};

struct FindEntry1407a7fc0
{
    char *key;
    void **result;
};

struct EntryLock1407a7fc0
{
    void BSResource_REntryCache_ForEach_4(FindEntry1407a7fc0 *functor);
};

// BGSDistantObjectBlock::DisableBlockVisibility
void BGSDistantObjectBlock_EnableBlockVisibility()
{
    void *entry = 0;
    char key;
    FindEntry1407a7fc0 functor;
    functor.key = &key;
    functor.result = &entry;
    ((EntryLock1407a7fc0 *)((char *)DAT_145a077c8 + 0x180))->BSResource_REntryCache_ForEach_4(&functor);
    void *found = entry;
    if (found) {
        void *owner = DAT_145a077c8;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(found)) {
            // The released entry goes to the previous slot of the ring.
            DB1407a7fc0 *db = (DB1407a7fc0 *)owner;
            uint32_t prev = db->current + 127;
            uint64_t idx = prev & 127;
            ((EntryQueue1407a7fc0 *)&((uint64_t *)owner)[(idx << 1) + idx + 0x28e0])->BSResource_EntryQueue_Push(found);
        }
    }
}
}   // namespace f4m_1407a8060

// @f4 0x1407a80f0
// BGSDistantObjectBlock::SetMapMode   bgsdistantobjectblock.cpp:296
namespace f4m_1407a8100 {
extern unsigned char DAT_145a077c8[];
void BSResource_EntryQueue_Push(__int64, __int64);
void BSResource_REntryCache_ForEach_5(__int64, __int64);
void BSResource_EntryBucketQueue_Process(__int64, __int64);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(__int64);

struct EntryQueue_1407a8100
{
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct EntryQueueRing_1407a8100
{
    EntryQueue_1407a8100 maQueues[128];   // +0x000
    uint32_t uiHead;                      // +0xc00

    EntryQueue_1407a8100* GetPrevQueue()
    {
        // Q14: the slot is written as x ^ (x & ~0x7f) rather than x & 0x7f, which keeps the game's add 0x7f instead of a decrement
        unsigned int uiNext = uiHead + 0x7f;
        return &maQueues[uiNext ^ (uiNext & ~0x7fu)];
    }
};

struct DB_145a40070
{
    uint8_t pad0[0x14700];
    EntryQueueRing_1407a8100 kRing;       // +0x14700
};

class BGSDistantObjectBlock
{
public:
    static void SetMapMode(bool abSet);
};

// src: PC_PDB_2019 0x1407a8100
void BGSDistantObjectBlock::SetMapMode(bool abSet)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v_lh2;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v_lh1;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned char v1047;
    __int64 v1057;
    __int64 v1062;

    v1003 = (__int64)((__int64)(*(__int64*)DAT_145a077c8));
    bool flag = abSet;
    v1004 = (__int64)128;
    v1005 = (__int64)(v1003 + (__int64)256);
    v_lh2 = (__int64)(v1005);
    v1006 = (__int64)(v1005 + (__int64)83456);
    do {
        v1007 = (__int64)((__int64)&v_lh2);
        v1008 = (__int64)(v1006);
        BSResource_EntryBucketQueue_Process((__int64)(v1008), (__int64)(v1007));
        v1004 = (__int64)(v1004 - (__int64)1);
    } while (v1004 != (__int64)0);

    v1022 = (__int64)((__int64)(*(__int64*)DAT_145a077c8));
    v1023 = (__int64)((__int64)&flag);
    v1024 = (__int64)((__int64)&lframe);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1023);
    v1025 = (__int64)((__int64)&v_lh1);
    v1026 = (__int64)(v1022 + (__int64)384);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1025);
    v_lh1 = (__int64)(v1004);
    BSResource_REntryCache_ForEach_5((__int64)(v1026), (__int64)(v1024));

    v1040 = (__int64)(v_lh1);
    if (v1040 != (__int64)0) {
        v1041 = (__int64)((__int64)(*(__int64*)DAT_145a077c8));
        v1042 = (__int64)(v1040);
        v1047 = (unsigned char)BSResource_EntryDBBaseUtil_ReleaseEntryAction((__int64)(v1042));
        if (v1047 != (unsigned char)0) {
            DB_145a40070* pDB = (DB_145a40070*)v1041;
            v1057 = (__int64)(v1040);
            v1062 = (__int64)((__int64)pDB->kRing.GetPrevQueue());
            BSResource_EntryQueue_Push((__int64)(v1062), (__int64)(v1057));
        }
    }
    return;
}
}   // namespace f4m_1407a8100

// @f4 0x1407a81e0
// BGSDistantObjectBlock::UpdateInstanceBlockVisibility   bgsdistantobjectblock.cpp:60
namespace f4m_1407a81f0 {
struct Owner_1407a81f0
{
    char pad[0x40];
    uint32_t flags;             // 0x40
};

struct Manager_1407a81f0;

Manager_1407a81f0* BSDistantObjectInstanceRenderer_QInstance();
void BSDistantObjectInstanceRenderer_UnCullBlock(Manager_1407a81f0* manager, uint32_t id);
void BSDistantObjectInstanceRenderer_CullBlock(Manager_1407a81f0* manager, uint32_t id);

struct Object_1407a81f0
{
    Owner_1407a81f0* owner;     // 0x00
    char pad08[8];
    uint32_t* ids;              // 0x10
    char pad18[8];
    uint32_t count;             // 0x20

    void BGSDistantObjectBlock_UpdateInstanceVisibility(bool flag);
};

void BGSDistantObjectBlock_UpdateInstanceBlockVisibility(Object_1407a81f0* object, bool enable)
{
    if (object)
    {
        if (enable)
        {
            for (uint32_t i = 0; i < object->count; ++i)
            {
                uint32_t* ids = object->ids;
                BSDistantObjectInstanceRenderer_UnCullBlock(BSDistantObjectInstanceRenderer_QInstance(), ids[i]);
                object->BGSDistantObjectBlock_UpdateInstanceVisibility((~(object->owner->flags >> 14)) & 1);
            }
        }
        else
        {
            for (uint32_t i = 0; i < object->count; ++i)
            {
                uint32_t* ids = object->ids;
                BSDistantObjectInstanceRenderer_CullBlock(BSDistantObjectInstanceRenderer_QInstance(), ids[i]);
            }
        }
    }
}
}   // namespace f4m_1407a81f0

// @f4 0x1407a8290
// BGSDistantObjectBlock::RemoveInstanceGroups   bgsdistantobjectblock.cpp:343
namespace f4m_1407a82a0 {
void BSDistantObjectInstanceRenderer_RemoveBlock(void* a, uint32_t b);
void* BSDistantObjectInstanceRenderer_QInstance();
extern uint32_t DAT_145a077ac;

struct BlockIter {
    uint32_t* cur;
};

struct BlockArray {
    uint8_t pad0[16];
    uint32_t* data;
    uint8_t gap1[0x8];
    uint32_t count;
};

static __forceinline void Help_1(BlockIter it)
{
    BSDistantObjectInstanceRenderer_RemoveBlock(BSDistantObjectInstanceRenderer_QInstance(), *it.cur);
    ++DAT_145a077ac;
}

void BGSDistantObjectBlock_RemoveInstanceGroups(BlockArray* arr)
{
    BlockIter it;
    BlockIter last;
    it.cur = arr->count == 0 ? 0 : arr->data;
    
    last.cur = arr->count == 0 ? 0 : arr->data + arr->count;
    while (it.cur != last.cur) {
        Help_1(it);
        ++it.cur;
    }
    if (arr->data) {
        arr->count = 0;
    }
}
}   // namespace f4m_1407a82a0

// @f4 0x1407a8520
// <lambda_dcc94a805e2c21cad6b63c6298a7e9e8>::operator()   bgsdistantobjectblock.cpp:792
namespace f4m_1407a8530 {
// src: PC_PDB_2019 0x1407a8530

class TESObjectREFR;
class TESObjectCELL;

class TESForm {
public:
    void** vtbl;
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TESObjectCELL {
public:
    void** vtbl;
    char pad0[0x3c];
    unsigned char ucType;
    bool IsCombinedObjectRef(TESObjectREFR const& arRefr) const;
    bool HasAttachedCombinedObjects() const;
};

struct ExtraData {
    char pad0[0x10];
    unsigned int uiFlags;
};

struct AttachData {
    char pad0[0x108];
    unsigned char ucFlag;
};

class TESObjectREFR {
public:
    void** vtbl;
    char pad0[8];
    unsigned int uiFlags;
    char pad1[0xa4];
    TESObjectCELL* pCell;
    char pad2[0x20];
    ExtraData* pExtra;
};

struct TESDataHandler {
    char pad0[0xfd0];
    unsigned int uiCount;
};

extern "C" TESDataHandler* DAT_1458cf080;

typedef void* (*PFN_Object)(void*);

bool lambda_dcc94a80_op_call(void* pClosure, unsigned int auiRefID)
{
    TESObjectREFR* pRefr = 0;
    for (unsigned int i = 0; i < DAT_1458cf080->uiCount; ++i) {
        if (pRefr)
            break;
        TESForm* pForm = TESForm::GetFormByNumericID((auiRefID & 0xffffff) | (i << 24));
        if (pForm) {
            pRefr = (TESObjectREFR*)((PFN_Object)pForm->vtbl[0x198 / 8])(pForm);
            if (pRefr) {
                ExtraData* pExtra = pRefr->pExtra;
                unsigned int uiHi = pExtra->uiFlags >> 0xf;
                bool bSet = (uiHi & 1) != 0;
                if (!pExtra || !bSet)
                    pRefr = 0;
            }
        } else {
            pRefr = 0;
        }
    }

    if (!pRefr)
        return true;

    TESObjectCELL* pCell = pRefr->pCell;
    if (pCell && pCell->IsCombinedObjectRef(*pRefr))
        return !pCell->HasAttachedCombinedObjects();

    if (((PFN_Object)pRefr->vtbl[0x460 / 8])(pRefr)) {
        AttachData* pAttach = (AttachData*)((PFN_Object)pRefr->vtbl[0x460 / 8])(pRefr);
        if ((pAttach->ucFlag & 1) == 0 && pRefr->pCell->ucType == 8)
            return false;
    }

    unsigned int uiFlags = pRefr->uiFlags;
    unsigned int uiA = uiFlags >> 0xb;
    bool bA = (uiA & 1) != 0;
    unsigned int uiB = uiFlags >> 5;
    bool bB = (uiB & 1) != 0;
    if (bA || bB)
        return false;
    return true;
}
}   // namespace f4m_1407a8530

// @f4 0x1407a8650
// <lambda_dcc94a805e2c21cad6b63c6298a7e9e8>::<helper_func_cdecl>   bgsdistantobjectblock.cpp:826
namespace f4m_1407a8660 {
void lambda_dcc94a80_op_call(unsigned, unsigned);

void lambda_dcc94a80(unsigned value)
{
    lambda_dcc94a80_op_call(0, value);
}
}   // namespace f4m_1407a8660

// @f4 0x1407a8680
// <lambda_0d6075fadfc80b2755b834511e81b0a2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407a8690 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_0d6075fa_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407a8690

// @f4 0x1407a8700
// <lambda_2d7a6b170a48b4b09bff2a36b006cab7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407a8710 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2d7a6b17_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407a8710

// @f4 0x1407a8790
// <lambda_42ca633e7e472d54486635c50de40f4d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407a87a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_42ca633e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407a87a0

// @f4 0x1407a87b0
// <lambda_42ca633e7e472d54486635c50de40f4d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407a87c0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_42ca633e(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407a87c0

// @f4 0x1407a8840
// <lambda_dedb0f89ba14148c0a91f2246c47f6fe>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407a8850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dedb0f89_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407a8850

// @f4 0x1407a8890
// <lambda_dedb0f89ba14148c0a91f2246c47f6fe>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407a88a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dedb0f89(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407a88a0

// @f4 0x1407a89a0
// <lambda_149f6884078fda6c018cb8fb8faf3b00>::operator()   bsresourceentrydb.h:1160
namespace f4m_1407a89b0 {
void BSResource_RHandleType_op_assign_2(void* apA, void* apB);
void BGSBtoDB_UpdateMultiBoundVisibilityFunctor_op_call(void* apA, void* apB, void* apC);

void lambda_149f6884_op_call(void** apThis, void* apA, void* apB)
{
	BSResource_RHandleType_op_assign_2(apThis[1], apB);
	BGSBtoDB_UpdateMultiBoundVisibilityFunctor_op_call(apThis[0], apA, apThis[1]);
}
}   // namespace f4m_1407a89b0

// @f4 0x1407a8a00
// <lambda_bd2eb0f34160a7e8738356bf8be12e6b>::operator()   bsresourceentrydb.h:1160
namespace f4m_1407a8a10 {
void BSResource_RHandleType_op_assign_2(void* first, void* second);

uint32_t lambda_bd2eb0f3_op_call(void* self, void* arg1, void* arg2)
{
    BSResource_RHandleType_op_assign_2(*(void**)((uint8_t*)self + 8), arg2);
    return 1;
}
}   // namespace f4m_1407a8a10

// @f4 0x1407a8a40
// <lambda_361d599887f2dc1d38c8f08c148b6b94>::operator()   bsresourceentrydb.h:1147
namespace f4m_1407a8a50 {
void BSResource_RHandleType_op_assign_2(void* apA, void* apB);
void BGSBtoDB_DisableBlockVisibilityFunctor_op_call(void* apA, void* apB, void* apC);

void lambda_361d5998_op_call(void** apThis, void* apA, void* apB)
{
	BSResource_RHandleType_op_assign_2(apThis[1], apB);
	BGSBtoDB_DisableBlockVisibilityFunctor_op_call(apThis[0], apA, apThis[1]);
}
}   // namespace f4m_1407a8a50

// @f4 0x1407a8aa0
// <lambda_56806a34cfa9d140f99e3f52265eb434>::operator()   bsresourceentrydb.h:1147
namespace f4m_1407a8ab0 {
void BSResource_RHandleType_op_assign_2(void* apA, void* apB);
void BGSBtoDB_EnableBlockVisibilityFunctor_op_call(void* apA, void* apB, void* apC);

void lambda_56806a34_op_call(void** apThis, void* apA, void* apB)
{
	BSResource_RHandleType_op_assign_2(apThis[1], apB);
	BGSBtoDB_EnableBlockVisibilityFunctor_op_call(apThis[0], apA, apThis[1]);
}
}   // namespace f4m_1407a8ab0

// @f4 0x1407a8b00
// <lambda_3ad60681b1b68c7a714e7f86d740ba75>::operator()   bsresourceentrydb.h:1160
namespace f4m_1407a8b10 {
void BSResource_RHandleType_op_assign_2(void* apA, void* apB);
void BGSBtoDB_OutputModelInfoFunctor_op_call(void* apA, void* apB, void* apC);

void lambda_3ad60681_op_call(void** apThis, void* apA, void* apB)
{
	BSResource_RHandleType_op_assign_2(apThis[1], apB);
	BGSBtoDB_OutputModelInfoFunctor_op_call(apThis[0], apA, apThis[1]);
}
}   // namespace f4m_1407a8b10

// @f4 0x1407a8b40
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquir   bsresourceentrycache.h:415
namespace f4m_1407a8b50 {
namespace BSResource {

struct FileID_1407a8b50 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_1407a8b50 : public FileID_1407a8b50 {
    uint32_t uiDir;
};

struct Entry_1407a8b50 {
    ID_1407a8b50 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_1407a8b50 {
    volatile long v;
    explicit VolInt_1407a8b50(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1436d4fc8;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_1407a8b50* BSResource_REntryCache_Create(void* self, const BSResource::ID_1407a8b50& arID);
extern void BSResource_REntryCache_RemoveTombstones(void* self);
extern BSResource::Entry_1407a8b50** BSResource_REntryCache_Search(void* self, const BSResource::ID_1407a8b50& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor(void* entry, const BSResource::ID_1407a8b50& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache_1407a8b50 {
    volatile long lock;
    uint32_t pad04;
    Entry_1407a8b50** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_1407a8b50 expected(cur);
        VolInt_1407a8b50 desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt_1407a8b50 exp2(cur);
            VolInt_1407a8b50 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_1407a8b50 desired((long)0x80000000);
        VolInt_1407a8b50 expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt_1407a8b50 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_1407a8b50** table, uint32_t cap, Entry_1407a8b50* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry_1407a8b50* Acquire(const ID_1407a8b50& arID, void (&arFunctor)(const Entry_1407a8b50&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x1407a8b50
Entry_1407a8b50* REntryCache_1407a8b50::Acquire(const ID_1407a8b50& arID, void (&arFunctor)(const Entry_1407a8b50&)) {
    Entry_1407a8b50* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_1407a8b50** ppSlot = BSResource_REntryCache_Search(this, arID, &DAT_1436d4fc8);
        if (ppSlot) {
            Entry_1407a8b50* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_1407a8b50*)&DAT_1436d4fc8);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry_1407a8b50** newTable = (Entry_1407a8b50**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_1407a8b50* e = pTable[i];
                if (e && e != (Entry_1407a8b50*)&DAT_1436d4fc8) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_1407a8b50* e = (Entry_1407a8b50*)MemoryManager_Allocate(DAT_1438cc980, sizeof(Entry_1407a8b50), 0, false);
            if (e) {
                BSResource_EntryBase_ctor(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace f4m_1407a8b50

// @f4 0x1407a8ed0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquir   bsresourceentrycache.h:415
namespace f4m_1407a8ee0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apInitState);

public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAligned);

    static __forceinline MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager&>(DAT_1438cc980);
    }
};

template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Increment()
    {
        return static_cast<uint32_t>(_InterlockedIncrement(&lValue));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t DecrementRelease()
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t ExchangeRelease(T aDesired)
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedExchange(&lValue, static_cast<long>(aDesired)));
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
};

class BGSDistantObjectBlock;
namespace BGSBtoDB { struct DBTraits {}; }

namespace anon_1407a8ee0 {
class CacheWrapper;
}

namespace BSResource {

class Stream;

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {
    static void* Allocate(uint32_t auiBytes);
    static void Deallocate(void* apPtr);
};

namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream>& aspStream);
}

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

struct EntryBase {
    ID NameID;
    BSTAtomicValue<volatile uint32_t> Ctrl;
    BSTSmartPointer<Stream> pStream;
};

} // namespace BSResource

extern "C" void* BSResource_EntryBase_ctor(BSResource::EntryBase* apThis, const BSResource::ID& arID);
extern "C" void BSResource_REntryCache_RemoveTombstones(void* apThis);

namespace BSResource {

template <class TType, class TCArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    TType Data;
    uint32_t UserFlags;

    __forceinline static Entry* AllocEntry(const ID& arID)
    {
        Entry* p = static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry), 0, false));
        if (p) {
            BSResource_EntryBase_ctor(p, arID);
            p->pNext = 0;
            p->Data = 0;
            p->UserFlags = 0;
            return p;
        }
        return 0;
    }
};

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

private:
    friend class anon_1407a8ee0::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    BGSDistantObjectBlock*,
    BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits_1407a8ee0;

extern "C" CacheTraits_1407a8ee0::TEntry DAT_1436d4fc8;

namespace anon_1407a8ee0 {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits_1407a8ee0::TEntry* apEntry) const
    {
        BSResource::SDirectory2::Retrieve(**ppCursor, apEntry->pStream);
    }
};

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

static __forceinline void InsertFresh(CacheTraits_1407a8ee0::TEntry** appTable, uint32_t auiTableSize, CacheTraits_1407a8ee0::TEntry* apEntry)
{
    uint32_t mask = auiTableSize - 1;
    uint32_t idx = mask;
    idx &= (&apEntry->NameID.uiFile)[0];
    uint32_t rem = mask;
    do {
        if (appTable[idx] == 0) {
            appTable[idx] = apEntry;
            rem = 1;
        } else {
            idx = (idx * 5 + 1) & mask;
        }
    } while (--rem != 0);
}

class CacheWrapper : public BSResource::REntryCache<CacheTraits_1407a8ee0> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x1407a8ee0
CacheWrapper::TEntry* CacheWrapper::AcquireImpl(
    const BSResource::ID& arID,
    const RetrieveLambda& arFunctor)
{
    TEntry* pResult = 0;
    SpinBackoff spinCount;
    do {
        uint32_t expected = Ctrl.Value & 0x7fffffffU;
        uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
        while (prev != expected) {
            if (static_cast<int32_t>(prev) < 0) {
                spinCount.Wait();
                expected = Ctrl.Value;
            } else {
                expected = prev;
            }
            expected &= 0x7fffffffU;
            prev = Ctrl.CompareExchange(expected, expected + 1);
        }

        TEntry** ppSlot = Search(arID, &DAT_1436d4fc8);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &DAT_1436d4fc8);
            if (!isTombstone && pFound) {
                pFound->Ctrl.Increment();
                pResult = pFound;
                Ctrl.DecrementRelease();
                continue;
            }
            if (Active + 1 < MaxActive) {
                bool bUpgraded = CompareUpgrade();
                if (!bUpgraded) {
                    Ctrl.Decrement();
                    spinCount.Wait();
                } else {
                    _mm_mfence();
                    pResult = Create(arID);
                    arFunctor(pResult);
                    if (TableSize > 0x20 && TombstoneCount > (TableSize >> 1)) {
                        BSResource_REntryCache_RemoveTombstones(this);
                        InsertFresh(ppTable, TableSize, pResult);
                        ++Active;
                        ++Misses;
                    } else {
                        *ppSlot = pResult;
                        TombstoneCount -= isTombstone;
                        ++Active;
                        ++Misses;
                    }
                    Ctrl.ExchangeRelease(0);
                }
                continue;
            }
        }

        bool bUpgraded = CompareUpgrade();
        if (!bUpgraded) {
            Ctrl.Decrement();
            spinCount.Wait();
        } else {
            _mm_mfence();
            uint32_t newSize = TableSize << 1;
            TEntry** ppNewTable = static_cast<TEntry**>(BSResource::DAP::Allocate(newSize * 8));
            memset(ppNewTable, 0, static_cast<size_t>(newSize) * 8);
            for (uint32_t i = 0; i < TableSize; ++i) {
                TEntry* pOld = ppTable[i];
                if (pOld && pOld != &DAT_1436d4fc8) {
                    InsertFresh(ppNewTable, newSize, pOld);
                }
            }
            pResult = TEntry::AllocEntry(arID);
            arFunctor(pResult);
            InsertFresh(ppNewTable, newSize, pResult);
            BSResource::DAP::Deallocate(ppTable);
            TableSize = newSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            uint32_t newMax = (newSize * 2) / 3;
            if (newMax < 16) {
                newMax = 16;
            }
            ++Active;
            ++Misses;
            MaxActive = newMax;
            Ctrl.ExchangeRelease(0);
        }
    } while (!pResult);

    return pResult;
}

} // namespace anon_1407a8ee0
}   // namespace f4m_1407a8ee0

// @f4 0x1407a9290
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::CachedForEach<BGSBtoDB::`anonymous namespace'::DisableBlockVisibilityFunctor>   bsresourceentrydb.h:1143
namespace f4m_1407a92a0 {
struct EntryNode_1407a92a0 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_1407a92a0* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1407a92a0* apEntry);

struct QueueSlot_1407a92a0 {
    EntryNode_1407a92a0* pHead;
    EntryNode_1407a92a0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407a92a0* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1407a92a0 {
    QueueSlot_1407a92a0 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407a92a0* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407a92a0 {
    uint64_t aHeader[10464];
    BucketQueue_1407a92a0 ReleaseQueue;

    void Release(EntryNode_1407a92a0* apEntry) {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_1407a92a0* DAT_145a077c8;

struct LockCtx_1407a92a0 {
    void* pArg;
    EntryNode_1407a92a0** ppOutEntry;
};

extern "C" void BSResource_REntryCache_ForEach_3(void* apLock, LockCtx_1407a92a0* apCtx);

struct CacheOwner_1407a92a0 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x1407a92a0
void CacheOwner_1407a92a0::CachedForEach(void* apArg) {
    EntryNode_1407a92a0* pEntry = 0;
    LockCtx_1407a92a0 ctx;
    ctx.pArg = apArg;
    ctx.ppOutEntry = &pEntry;
    BSResource_REntryCache_ForEach_3(&uiLock, &ctx);
    if (pEntry) {
        DAT_145a077c8->Release(pEntry);
    }
}
}   // namespace f4m_1407a92a0

// @f4 0x1407a9310
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::CachedForEach<BGSBtoDB::`anonymous namespace'::EnableBlockVisibilityFunctor>   bsresourceentrydb.h:1143
namespace f4m_1407a9320 {
struct EntryNode_1407a9320 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_1407a9320* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1407a9320* apEntry);

struct QueueSlot_1407a9320 {
    EntryNode_1407a9320* pHead;
    EntryNode_1407a9320** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407a9320* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1407a9320 {
    QueueSlot_1407a9320 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407a9320* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407a9320 {
    uint64_t aHeader[10464];
    BucketQueue_1407a9320 ReleaseQueue;

    void Release(EntryNode_1407a9320* apEntry) {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_1407a9320* DAT_145a077c8;

struct LockCtx_1407a9320 {
    void* pArg;
    EntryNode_1407a9320** ppOutEntry;
};

extern "C" void BSResource_REntryCache_ForEach_4(void* apLock, LockCtx_1407a9320* apCtx);

struct CacheOwner_1407a9320 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x1407a9320
void CacheOwner_1407a9320::CachedForEach(void* apArg) {
    EntryNode_1407a9320* pEntry = 0;
    LockCtx_1407a9320 ctx;
    ctx.pArg = apArg;
    ctx.ppOutEntry = &pEntry;
    BSResource_REntryCache_ForEach_4(&uiLock, &ctx);
    if (pEntry) {
        DAT_145a077c8->Release(pEntry);
    }
}
}   // namespace f4m_1407a9320

// @f4 0x1407a9390
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::CachedForEach<BGSBtoDB::OutputModelInfoFunctor>   bsresourceentrydb.h:1156
namespace f4m_1407a93a0 {
struct EntryNode_1407a93a0 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_1407a93a0* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1407a93a0* apEntry);

struct QueueSlot_1407a93a0 {
    EntryNode_1407a93a0* pHead;
    EntryNode_1407a93a0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407a93a0* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1407a93a0 {
    QueueSlot_1407a93a0 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407a93a0* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407a93a0 {
    uint64_t aHeader[10464];
    BucketQueue_1407a93a0 ReleaseQueue;

    void Release(EntryNode_1407a93a0* apEntry) {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_1407a93a0* DAT_145a077c8;

struct LockCtx_1407a93a0 {
    void* pArg;
    EntryNode_1407a93a0** ppOutEntry;
};

extern "C" void BSResource_REntryCache_ForEach(void* apLock, LockCtx_1407a93a0* apCtx);

struct CacheOwner_1407a93a0 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x1407a93a0
void CacheOwner_1407a93a0::CachedForEach(void* apArg) {
    EntryNode_1407a93a0* pEntry = 0;
    LockCtx_1407a93a0 ctx;
    ctx.pArg = apArg;
    ctx.ppOutEntry = &pEntry;
    BSResource_REntryCache_ForEach(&uiLock, &ctx);
    if (pEntry) {
        DAT_145a077c8->Release(pEntry);
    }
}
}   // namespace f4m_1407a93a0

// @f4 0x1407a9410
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::CachedForEach<BGSBtoDB::`anonymous namespace'::SetMapModeFunctor>   bsresourceentrydb.h:1156
namespace f4m_1407a9420 {
struct EntryNode_1407a9420 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_1407a9420* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1407a9420* apEntry);

struct QueueSlot_1407a9420 {
    EntryNode_1407a9420* pHead;
    EntryNode_1407a9420** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407a9420* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1407a9420 {
    QueueSlot_1407a9420 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407a9420* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407a9420 {
    uint64_t aHeader[10464];
    BucketQueue_1407a9420 ReleaseQueue;

    void Release(EntryNode_1407a9420* apEntry) {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_1407a9420* DAT_145a077c8;

struct LockCtx_1407a9420 {
    void* pArg;
    EntryNode_1407a9420** ppOutEntry;
};

extern "C" void BSResource_REntryCache_ForEach_5(void* apLock, LockCtx_1407a9420* apCtx);

struct CacheOwner_1407a9420 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x1407a9420
void CacheOwner_1407a9420::CachedForEach(void* apArg) {
    EntryNode_1407a9420* pEntry = 0;
    LockCtx_1407a9420 ctx;
    ctx.pArg = apArg;
    ctx.ppOutEntry = &pEntry;
    BSResource_REntryCache_ForEach_5(&uiLock, &ctx);
    if (pEntry) {
        DAT_145a077c8->Release(pEntry);
    }
}
}   // namespace f4m_1407a9420

// @f4 0x1407a9490
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::CachedForEach<BGSBtoDB::`anonymous namespace'::UpdateMultiBoundVisibilityFunctor>   bsresourceentrydb.h:1156
namespace f4m_1407a94a0 {
struct EntryNode_1407a94a0 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_1407a94a0* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1407a94a0* apEntry);

struct QueueSlot_1407a94a0 {
    EntryNode_1407a94a0* pHead;
    EntryNode_1407a94a0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407a94a0* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1407a94a0 {
    QueueSlot_1407a94a0 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407a94a0* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407a94a0 {
    uint64_t aHeader[10464];
    BucketQueue_1407a94a0 ReleaseQueue;

    void Release(EntryNode_1407a94a0* apEntry) {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_1407a94a0* DAT_145a077c8;

struct LockCtx_1407a94a0 {
    void* pArg;
    EntryNode_1407a94a0** ppOutEntry;
};

extern "C" void BSResource_REntryCache_ForEach_2(void* apLock, LockCtx_1407a94a0* apCtx);

struct CacheOwner_1407a94a0 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x1407a94a0
void CacheOwner_1407a94a0::CachedForEach(void* apArg) {
    EntryNode_1407a94a0* pEntry = 0;
    LockCtx_1407a94a0 ctx;
    ctx.pArg = apArg;
    ctx.ppOutEntry = &pEntry;
    BSResource_REntryCache_ForEach_2(&uiLock, &ctx);
    if (pEntry) {
        DAT_145a077c8->Release(pEntry);
    }
}
}   // namespace f4m_1407a94a0

// @f4 0x1407a9510
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEac   bsresourceentrycache.h:388
namespace f4m_1407a9520 {
struct _1407a9520_VolInt {
    volatile long v;
    _1407a9520_VolInt() {}
    explicit _1407a9520_VolInt(long x) : v(x) {}
};

static __forceinline long _1407a9520_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407a9520_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl(_1407a9520_Lock* self, void* arg);
}


struct _1407a9520_Lock {
    _1407a9520_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407a9520_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1407a9520_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407a9520(void* arg);
};


void _1407a9520_Lock::WithReadLock_1407a9520(void* arg) {
    LockRead();
    BSResource_REntryCache_ForEachImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407a9520

// @f4 0x1407a95c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEac   bsresourceentrycache.h:388
namespace f4m_1407a95d0 {
struct _1407a95d0_VolInt {
    volatile long v;
    _1407a95d0_VolInt() {}
    explicit _1407a95d0_VolInt(long x) : v(x) {}
};

static __forceinline long _1407a95d0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407a95d0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_2(_1407a95d0_Lock* self, void* arg);
}


struct _1407a95d0_Lock {
    _1407a95d0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407a95d0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1407a95d0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407a95d0(void* arg);
};


void _1407a95d0_Lock::WithReadLock_1407a95d0(void* arg) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_2(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407a95d0

// @f4 0x1407a9670
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEac   bsresourceentrycache.h:388
namespace f4m_1407a9680 {
struct _1407a9680_VolInt {
    volatile long v;
    _1407a9680_VolInt() {}
    explicit _1407a9680_VolInt(long x) : v(x) {}
};

static __forceinline long _1407a9680_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407a9680_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_3(_1407a9680_Lock* self, void* arg);
}


struct _1407a9680_Lock {
    _1407a9680_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407a9680_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1407a9680_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407a9680(void* arg);
};


void _1407a9680_Lock::WithReadLock_1407a9680(void* arg) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_3(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407a9680

// @f4 0x1407a9720
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEac   bsresourceentrycache.h:388
namespace f4m_1407a9730 {
struct _1407a9730_VolInt {
    volatile long v;
    _1407a9730_VolInt() {}
    explicit _1407a9730_VolInt(long x) : v(x) {}
};

static __forceinline long _1407a9730_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407a9730_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_4(_1407a9730_Lock* self, void* arg);
}


struct _1407a9730_Lock {
    _1407a9730_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407a9730_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1407a9730_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407a9730(void* arg);
};


void _1407a9730_Lock::WithReadLock_1407a9730(void* arg) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_4(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407a9730

// @f4 0x1407a97d0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEac   bsresourceentrycache.h:388
namespace f4m_1407a97e0 {
struct _1407a97e0_VolInt {
    volatile long v;
    _1407a97e0_VolInt() {}
    explicit _1407a97e0_VolInt(long x) : v(x) {}
};

static __forceinline long _1407a97e0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407a97e0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_5(_1407a97e0_Lock* self, void* arg);
}


struct _1407a97e0_Lock {
    _1407a97e0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407a97e0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1407a97e0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407a97e0(void* arg);
};


void _1407a97e0_Lock::WithReadLock_1407a97e0(void* arg) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_5(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407a97e0

// @f4 0x1407a9880
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEac   bsresourceentrycache.h:218
namespace f4m_1407a9890 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange_1407a9890(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1407a9890(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1407a9890(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_op_assign_2(void* extra, StatefulObject* object);
uint32_t BGSBtoDB_DisableBlockVisibilityFunctor_op_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4fc8;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_1407a9890(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4fc8 && TryAcquire_1407a9890(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_op_assign_2(context->extra, current);
            result = BGSBtoDB_DisableBlockVisibilityFunctor_op_call(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_1407a9890

// @f4 0x1407a9970
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEac   bsresourceentrycache.h:218
namespace f4m_1407a9980 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange_1407a9980(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1407a9980(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1407a9980(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_op_assign_2(void* extra, StatefulObject* object);
uint32_t BGSBtoDB_OutputModelInfoFunctor_op_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4fc8;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_1407a9980(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4fc8 && TryAcquire_1407a9980(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_op_assign_2(context->extra, current);
            result = BGSBtoDB_OutputModelInfoFunctor_op_call(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_1407a9980

// @f4 0x1407a9a60
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEac   bsresourceentrycache.h:218
namespace f4m_1407a9a70 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange_1407a9a70(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1407a9a70(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1407a9a70(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_op_assign_2(void* extra, StatefulObject* object);
uint32_t BGSBtoDB_UpdateMultiBoundVisibilityFunctor_op_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4fc8;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_1407a9a70(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4fc8 && TryAcquire_1407a9a70(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_op_assign_2(context->extra, current);
            result = BGSBtoDB_UpdateMultiBoundVisibilityFunctor_op_call(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_1407a9a70

// @f4 0x1407a9b50
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEac   bsresourceentrycache.h:218
namespace f4m_1407a9c30 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange_1407a9c30(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1407a9c30(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1407a9c30(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_op_assign_2(void* extra, StatefulObject* object);
uint32_t BGSBtoDB_EnableBlockVisibilityFunctor_op_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4fc8;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_1407a9c30(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4fc8 && TryAcquire_1407a9c30(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_op_assign_2(context->extra, current);
            result = BGSBtoDB_EnableBlockVisibilityFunctor_op_call(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_1407a9c30

// @f4 0x1407a9c40
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEac   bsresourceentrycache.h:218
namespace f4m_1407a9b60 {
struct StreamedResource1407a9b60 {
    char pad00[0xc];
    volatile uint32_t stateFlags;
};

struct ResourceSlotTable1407a9b60 {
    void* unk00;
    StreamedResource1407a9b60** slots;
    uint32_t slotCount;

    void CopyLoadedResources_1407a9b60(ResourceSlotTable1407a9b60* target);
};

inline uint32_t AtomicCompareExchange1407a9b60(volatile uint32_t* dest, volatile uint32_t exchange, volatile uint32_t comparand)
{
    return _InterlockedCompareExchange((long*)dest, exchange, comparand);
}

extern StreamedResource1407a9b60 DAT_1436d4fc8;
extern void BSResource_RHandleType_op_assign_2(StreamedResource1407a9b60** dest, StreamedResource1407a9b60* resource);

// src: reasoned name
void ResourceSlotTable1407a9b60::CopyLoadedResources_1407a9b60(ResourceSlotTable1407a9b60* target)
{
    for (uint32_t i = 0; i < slotCount; ++i) {
        StreamedResource1407a9b60* resource = slots[i];
        if (resource && resource != &DAT_1436d4fc8) {
            StreamedResource1407a9b60* acquired = 0;
            uint32_t flags = resource->stateFlags;
            uint32_t state = flags & 0x70000000;
            while (state == 0x30000000 || state == 0x40000000) {
                uint32_t prev = AtomicCompareExchange1407a9b60(&resource->stateFlags, flags + 1, flags);
                if (prev == flags)
                    acquired = resource;
                flags = prev;
                state = prev & 0x70000000;
                if (acquired)
                    break;
            }
            if (acquired)
                BSResource_RHandleType_op_assign_2(target->slots, slots[i]);
        }
    }
}
}   // namespace f4m_1407a9b60

// @f4 0x1407a9d10
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::   bstintrusiverbtree.h:45
namespace f4m_1407a9d20 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28_1407a9d20(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[3]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[2]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[2]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[5] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[2] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[5] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_1407a9d20

// @f4 0x1407a9d80
// BSResource::EntryBucketQueue<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,128>::Process<<lambda_102c47dd39e4   bsresourceentryqueue.h:275
namespace f4m_1407a9d90 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry(owner->context, node, index);
    }
}
}   // namespace f4m_1407a9d90

// @f4 0x1407a9e90
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::   bstintrusiverbtree.h:547
namespace f4m_1407a9ea0 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_2(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1407a9ea0

// @f4 0x1407a9fd0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::   bstintrusiverbtree.h:547
namespace f4m_1407a9fe0 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_2(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1407a9fe0

// @f4 0x1407aa110
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::   bstintrusiverbtree.h:491
namespace f4m_1407aa120 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1407aa120

// @f4 0x1407aa260
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::   bstintrusiverbtree.h:491
namespace f4m_1407aa270 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_2(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1407aa270

// @f4 0x1407aa3b0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::   bstintrusiverbtree.h:436
namespace f4m_1407aa3c0 {
struct TaggedTreeNode1407aa3c0 {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode1407aa3c0* left;
    TaggedTreeNode1407aa3c0* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft_1407aa3c0(TaggedTreeNode1407aa3c0*& root, TaggedTreeNode1407aa3c0* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode1407aa3c0* pivot = node->right;
    TaggedTreeNode1407aa3c0* parent = reinterpret_cast<TaggedTreeNode1407aa3c0*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode1407aa3c0* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace f4m_1407aa3c0

// @f4 0x1407aa420
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::   bstintrusiverbtree.h:436
namespace f4m_1407aa430 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28_1407aa430(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[5];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[5] = (node[5] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[5] = (child[5] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[3] == original) {
        parent[3] = replacement;
    } else {
        parent[2] = replacement;
    }
    pivot[5] = (pivot[5] & 1) | oldParent;
}
}   // namespace f4m_1407aa430

// @f4 0x1407aa490
// BSResource::StreamRequestGetStreamKey<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs> >   bsresourcestreamer.h:24
namespace f4m_1407aa4a0 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void* Get() = 0;  // vtable +0x18
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* BSResource_StreamRequestGetStreamKey();
};

// The part's value, or null when there is no part.
void* Owner::BSResource_StreamRequestGetStreamKey()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_1407aa4a0

// @f4 0x1407aa4b0
// std::move<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,BS   type_traits:1790
namespace f4m_1407aa4c0 {
// Returns the object it was given.
void* std_move(void* self)
{
    return self;
}
}   // namespace f4m_1407aa4c0

// @f4 0x1407aa4c0
// BSTObjectArena<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::BSTObjectArena<   bstobjectarena.h:145
namespace f4m_1407aa4d0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1407aa4d0

// @f4 0x1407aa570
// BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBto   bsresourceentry.h:140
namespace f4m_1407aa580 {
void BSResource_EntryBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor(void* apArg1)
{
    BSResource_EntryBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_1407aa580

// @f4 0x1407aa5d0
// BSResource::EntryDB<BGSBtoDB::DBTraits>::EntryDB<BGSBtoDB::DBTraits>   bsresourceentrydb.h:1385
namespace f4m_1407aa5e0 {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor(void* p);
extern "C" uint8_t DAT_142d01888[];

struct _1407aa5e0_Derived;
extern "C" _1407aa5e0_Derived* DAT_145a077c8;

struct _1407aa5e0_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _1407aa5e0_Base0() { BSResource_IEntryDB_ctor(this); }
};

struct _1407aa5e0_Base1 {
    uint8_t pad[0x15280];
    _1407aa5e0_Base1() { BSResource_EntryDBBase_ctor(this); }
};

struct _1407aa5e0_Base2 {
    uint64_t val;
};

struct _1407aa5e0_Derived : public _1407aa5e0_Base0, public _1407aa5e0_Base1, public _1407aa5e0_Base2 {
    // src: reasoned name
    _1407aa5e0_Derived();
};

_1407aa5e0_Derived::_1407aa5e0_Derived() {
    _1407aa5e0_Base2* b = (_1407aa5e0_Base2*)((char*)this + 0x15380);
    DAT_145a077c8 = b ? (_1407aa5e0_Derived*)((char*)b - 0x15380) : 0;
    vtbl = DAT_142d01888;
}
}   // namespace f4m_1407aa5e0

// @f4 0x1407aa640
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB:   bsresourceentrydb.h:486
namespace f4m_1407aa650 {
// src: PC_PDB_2019 0x1407aa650
// BSResource::EntryDBBase<...BGSBtoDB...>::EntryDBBase(): builds the entry cache, the streamer and the release queue.

class BGSDistantObjectBlock;

// The cache lock: one volatile 4-byte word, zero when free (reasoned name).
class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock(volatile uint32_t init = 0) : lock(init) {}
    volatile uint32_t lock;
};

namespace BGSBtoDB {
struct DBTraits {
};
}

namespace BSResource {

struct DAP {
    static void* Allocate(uint32_t size);
};

struct EntryDBBaseUtil {
    EntryDBBaseUtil() : head(0), maxQueued(8), stopped(false) {}
    void* head;           // +0x00
    uint32_t maxQueued;   // +0x08
    bool stopped;         // +0x0c
};

template <class Traits> class EntryDB;

template <class DBT, class DB>
struct EntryDBTraits {
    struct CArgs {
    };
};

template <class T, class CArgs>
class Entry {
};

template <class EntryT, class DB>
class RHandleType {
};

template <class HandleT, uint32_t SIZE>
class Streamer {
public:
    Streamer();
    char storage[0x14500];
};

template <class T, class CArgs, class Allocator, uint32_t SIZE>
struct EntryCacheTraits {
};

template <class Traits>
class REntryCache;

template <class T, class CArgs, class Allocator, uint32_t SIZE>
class REntryCache<EntryCacheTraits<T, CArgs, Allocator, SIZE> > {
public:
    REntryCache() : table(static_cast<void**>(Allocator::Allocate(SIZE * sizeof(void*)))), capacity(SIZE), mask(0), count(0), loadFactor(16), used(0)
    {
        memset(table, 0, SIZE * sizeof(void*));
    }
    BSNonReentrantSpinLock lock;   // +0x00
    void** table;                  // +0x08
    uint32_t capacity;             // +0x10
    uint32_t mask;                 // +0x14
    uint32_t count;                // +0x18
    uint32_t loadFactor;           // +0x1c
    uint32_t used;                 // +0x20
};

template <class EntryT, uint32_t SIZE>
class EntryBucketQueue {
public:
    struct Bucket {
        Bucket() : count(0), head(0), tail(&head) {}
        uint32_t count;
        EntryT* head;
        EntryT** tail;
    };
    EntryBucketQueue() : current(0) {}
    Bucket buckets[SIZE];
    uint32_t current;
};

template <class Traits>
class EntryDBBase : public EntryDBBaseUtil, public BGSBtoDB::DBTraits {
public:
    typedef typename Traits::CArgs CArgs;
    typedef Entry<BGSDistantObjectBlock*, CArgs> EntryType;
protected:
    EntryDBBase();
public:
    __declspec(align(128)) REntryCache<EntryCacheTraits<BGSDistantObjectBlock*, CArgs, DAP, 64> > ECache;
    __declspec(align(128)) Streamer<RHandleType<EntryType, EntryDB<BGSBtoDB::DBTraits> >, 512> EStreamer;
    __declspec(align(128)) EntryBucketQueue<EntryType, 128> ReleaseQueue;
};

template <class Traits>
EntryDBBase<Traits>::EntryDBBase()
{
}

template class EntryDBBase<EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> > >;

}
}   // namespace f4m_1407aa650

// @f4 0x1407aa760
// BSTLocklessQueue::ObjMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoD
namespace f4m_1407aa770 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1407aa770

// @f4 0x1407aa780
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTra   bstlocklessqueue.h:386
namespace f4m_1407aa790 {
struct _1407aa790_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _1407aa790_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _1407aa790_Ring {
    void* buf[1024];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _1407aa790_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(_1407aa790_Ring* r, _1407aa790_Entry* e);

struct LockFreeEntryMap_1407aa790 {
    _1407aa790_Entry entries[512];
    _1407aa790_Ring ring1;
    _1407aa790_Ring ring2;

    LockFreeEntryMap_1407aa790();
};

// Initializes the lock-free entry map and enqueues all 512 free entries.
// src: reasoned name
LockFreeEntryMap_1407aa790::LockFreeEntryMap_1407aa790() {
    for (int i = 0; i < 512; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add(&ring2, &entries[i]);
    }
}
}   // namespace f4m_1407aa790

// @f4 0x1407aa960
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoD   bstlocklessqueue.h:193
namespace f4m_1407aa970 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x2000];
    uint32_t count2000;
    char unknown2004[0x7c];
    uint32_t count2080;
    char unknown2084[0x7c];
    uint32_t count2100;
    char unknown2104[0x7c];
    uint32_t count2180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count2000 = 0;
    count2100 = 0;
    count2080 = 0;
    count2180 = 0;
    return this;
}
}   // namespace f4m_1407aa970

// @f4 0x1407aa9a0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::REntry   bsresourceentrycache.h:341
namespace f4m_1407aa9b0 {
void* BSResource_DAP_Allocate(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable1407aa9b0 {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable1407aa9b0();
};

SlotTable1407aa9b0::SlotTable1407aa9b0()
    : counter(CounterInit(0))
{
    slots = (void**)BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace f4m_1407aa9b0

// @f4 0x1407aaa40
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:441
namespace f4m_1407aaa50 {
class BGSDistantObjectBlock;class BGSTerrainNode;
template<class T> class NiPointer;
class BSFixedString {public: BSFixedString();const char* data;};
namespace BSResource {
template<class Traits> class EntryDB;
template<class Traits,class DB> struct EntryDBTraits {struct CArgs {typename Traits::ArgsType UserArgs;BSFixedString NameText;};};
template<class Data,class Args> class Entry;
template<class EntryType,class DB> class RHandleType {public: RHandleType():pEntry(0){} EntryType* pEntry;};
}
namespace BGSBtoDB {
struct DBTraits {
    struct ArgsType {
        ArgsType():pNode(0),iCellX(0),iCellY(0),pUnk10(0){}
        BGSTerrainNode* pNode;
        int iCellX,iCellY;
        void* pUnk10;
        BSResource::RHandleType<void,void> hUnk18,hUnk20;
    };
};
}
class LockFreeEntryMap_1407aa790 {public: LockFreeEntryMap_1407aa790();unsigned char queueState[0xc400];};
class BSNonReentrantSpinLock {public: BSNonReentrantSpinLock():uiLock(0){} unsigned int uiLock;};
extern unsigned int DAT_143748d94;
namespace BSResource {
template<class Handle,int Capacity> struct StreamerTraits {
    struct __declspec(align(64)) StreamRequest {
        StreamRequest():KeyHigh(~0ULL),KeyLow(~0ULL),pLeft(0),pRight(0),ppRoot(0),ParentAndFlags(0),ppTable(0),pEntry(0){}
        uint64_t KeyHigh,KeyLow;
        StreamRequest* pLeft;StreamRequest* pRight;StreamRequest** ppRoot;
        uint64_t ParentAndFlags;
        StreamRequest** ppTable;
        void* pEntry;
    };
};
template<class T> class BSTAtomicValue {public: BSTAtomicValue(T a_value = 0):value(a_value){} T value;};
template<class Handle,int Capacity> class Streamer {
public:
    typedef typename StreamerTraits<Handle,Capacity>::StreamRequest StreamRequest;
    typedef EntryDBTraits<BGSBtoDB::DBTraits,EntryDB<BGSBtoDB::DBTraits> >::CArgs Args;
    Streamer();
    StreamRequest* pTableA[1024];
    LockFreeEntryMap_1407aa790 Queue;
    Args CArgsA[Capacity];
    BSNonReentrantSpinLock SchedProtect;
    StreamRequest RescheduleSearchRequest;
    BSTAtomicValue<unsigned int> IDGen;
    StreamRequest* pRoot;StreamRequest* pLowest;StreamRequest* pTombstone;
    unsigned int TableActive;
};
// src: PC_PDB_2019 0x1407aaa50
template<> Streamer<RHandleType<Entry<BGSDistantObjectBlock*,EntryDBTraits<BGSBtoDB::DBTraits,EntryDB<BGSBtoDB::DBTraits> >::CArgs>,EntryDB<BGSBtoDB::DBTraits> >,512>::Streamer() {
    pRoot=0;
    pTombstone=reinterpret_cast<StreamRequest*>(&DAT_143748d94);
    pLowest=0;
    TableActive=0;
    RescheduleSearchRequest.KeyHigh=0;
    RescheduleSearchRequest.KeyLow=0;
    memset(pTableA,0,sizeof(pTableA));
}
}
}   // namespace f4m_1407aaa50

// @f4 0x1407aab50
// BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:436
namespace f4m_1407aab60 {
extern "C" void BSFixedString_ctor(void* self);

struct Cls_1407aab60 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    void* unk20;
    uint8_t unk28[0x10];
};

extern "C" Cls_1407aab60* EntryDBTraits_CArgs_ctor(Cls_1407aab60* self, void* unused, Cls_1407aab60* src)
{
    self->unk00 = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(src) + 0x00);
    self->unk08 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 0x08);
    self->unk0c = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 0x0c);
    uint64_t zero = 0;
    void* p10 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(src) + 0x10);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(src) + 0x10) = zero;
    self->unk10 = p10;
    void* p18 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(src) + 0x18);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(src) + 0x18) = zero;
    self->unk18 = p18;
    void* p20 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(src) + 0x20);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(src) + 0x20) = zero;
    self->unk20 = p20;
    BSFixedString_ctor(&self->unk28);
    return self;
}
}   // namespace f4m_1407aab60

// @f4 0x1407aabb0
// BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:440
namespace f4m_1407aabc0 {
uint64_t BSFixedString_ctor(uint64_t, uint64_t);

uint64_t EntryDBTraits_CArgs_ctor_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>((arg2 + 0x28) - 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>((arg2 + 0x28) - 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>((arg2 + 0x28) - 0x18);
    *reinterpret_cast<uint64_t*>((arg2 + 0x28) - 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value7;
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>((arg2 + 0x28) - 0x10);
    *reinterpret_cast<uint64_t*>((arg2 + 0x28) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value10;
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>((arg2 + 0x28) - 0x8);
    *reinterpret_cast<uint64_t*>((arg2 + 0x28) - 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value13;
    BSFixedString_ctor(arg1 + 0x28, (arg2 + 0x28));
    return arg1;
}
}   // namespace f4m_1407aabc0

// @f4 0x1407aac10
// BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_1407aac20 {
// src: reasoned name - a reference-counted pointer to a process-wide object.
// The callee stores the object (after taking a reference) into the slot it is given.
struct RefCountedPointer;

RefCountedPointer* BSFixedString_ctor_2(RefCountedPointer** destination);

// src: reasoned name - a record whose first five pointer-sized fields are cleared
// and whose trailing field holds a reference-counted pointer.
struct RefCountedRecord {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    RefCountedPointer* pointer;
};

RefCountedRecord* EntryDBTraits_CArgs_ctor_3(RefCountedRecord* self)
{
    self->field_00 = nullptr;
    self->field_08 = nullptr;
    self->field_10 = nullptr;
    self->field_18 = nullptr;
    self->field_20 = nullptr;
    BSFixedString_ctor_2(&self->pointer);
    return self;
}
}   // namespace f4m_1407aac20

// @f4 0x1407aad30
// BSTObjectArena<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::~BSTObjectArena   bstobjectarena.h:149
namespace f4m_1407aad40 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_1407aad40

// @f4 0x1407aae90
// BSResource::EntryDB<BGSBtoDB::DBTraits>::~EntryDB<BGSBtoDB::DBTraits>   bsresourceentrydb.h:1388
namespace f4m_1407aaea0 {
struct Object;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x14470];
    unsigned char m14500;
    uint8_t pad14501[0xff];
    unsigned char m14600;
};

struct Object4
{
    uint8_t pad0[0x28];
    void* m28;
};

extern __int64 DAT_145a077c8;
extern unsigned char DAT_142d01888[];
void BSResource_EntryBucketQueue_Process(void*, void*);
void DBTraits_ArgsType_dtor(Object4*);
void BSResource_REntryCache_Clear(void*);
void BSResource_EntryDBBase_EmptyLoadQueue(void*);
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_dtor(Object*);
void BSResource_DAP_Deallocate(void*);

void BSResource_EntryDB_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142d01888;
    Object3* sub2 = (Object3*)&apArg1->m100;
    BSResource_EntryDBBase_EmptyLoadQueue(sub2);
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 0x80;
        do
        {
            BSResource_EntryBucketQueue_Process(&sub2->m14600, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    DAT_145a077c8 = cur;
    Object4* cur2 = (Object4*)&sub2->m14500;
    int cur3 = 0x1ff;
    do
    {
        cur2--;
        BSFixedString_dtor(&cur2->m28);
        DBTraits_ArgsType_dtor(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    BSResource_REntryCache_Clear(&sub2->m80);
    BSResource_DAP_Deallocate(sub2->m88);
    BSResource_IEntryDB_dtor(apArg1);
}
}   // namespace f4m_1407aaea0

// @f4 0x1407aaf50
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::~EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB   bsresourceentrydb.h:488
namespace f4m_1407aaf60 {
struct NameHolder
{
    void* data;
};

void BSFixedString_dtor(NameHolder* name);

struct Slot;
void DBTraits_ArgsType_dtor(Slot* slot);

// One 0x30-byte slot of the table: its name at 0x28 is released before the slot itself.
struct Slot
{
    ~Slot()
    {
        BSFixedString_dtor(&name);
        DBTraits_ArgsType_dtor(this);
    }

    uint8_t data[0x28];
    NameHolder name;  // 0x28
};

// The fixed table of 512 slots.
struct SlotTable
{
    Slot slots[512];
};

struct Lookup
{
    void* data;
};

void BSResource_REntryCache_Clear(Lookup* lookup);
void BSResource_DAP_Deallocate(void* memory);

struct SlotOwner
{
    void BSResource_EntryDBBase_dtor();

    uint8_t unk00[0x80];
    Lookup lookup;      // 0x80
    void* buffer;       // 0x88
    uint8_t unk90[0xe500 - 0x90];
    SlotTable table;    // 0xe500
};

// Tears down the slot table, the lookup, and releases the buffer.
void SlotOwner::BSResource_EntryDBBase_dtor()
{
    Slot* slot = table.slots + 512;
    for (int i = 511; i >= 0; --i)
    {
        --slot;
        slot->~Slot();
    }
    BSResource_REntryCache_Clear(&lookup);
    BSResource_DAP_Deallocate(buffer);
}
}   // namespace f4m_1407aaf60

// @f4 0x1407ab000
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::~REntr   bsresourceentrycache.h:346
namespace f4m_1407ab010 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor(NiAVObject* object)
{
    BSResource_REntryCache_Clear(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace f4m_1407ab010

// @f4 0x1407ab020
// BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSBtoDB::DBTraits>   bsresourceentrydb.h:351
namespace f4m_1407ab030 {
struct EntryNode_1407ab030 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_1407ab030* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1407ab030* apEntry);

struct QueueSlot_1407ab030 {
    EntryNode_1407ab030* pHead;
    EntryNode_1407ab030** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407ab030* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1407ab030 {
    QueueSlot_1407ab030 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407ab030* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407ab030 {
    uint64_t aHeader[10464];
    BucketQueue_1407ab030 ReleaseQueue;
};

extern "C" EntryDBMgr_1407ab030* DAT_145a077c8;

struct RHandle_1407ab030 {
    EntryNode_1407ab030* pEntry;
    ~RHandle_1407ab030();
};

// src: PC_PDB_2019 0x1407ab030
RHandle_1407ab030::~RHandle_1407ab030() {
    EntryNode_1407ab030* entry = pEntry;
    if (entry) {
        EntryDBMgr_1407ab030* db = DAT_145a077c8;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_1407ab030

// @f4 0x1407ab080
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:449
namespace f4m_1407ab090 {
// The engine's immutable string.  src: modding community
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

// One cached entry: three released pointers and a name.  src: reasoned name
struct CacheEntry {
    char pad00[0x10];
    void* first;          // +0x10
    void* second;         // +0x18
    void* third;          // +0x20
    BSFixedString name;   // +0x28
};

// The owner of the entry cache.  src: reasoned name
struct CacheOwner {
    char pad00[0xe400];
    CacheEntry entries[0x200];   // +0xe400
};

extern "C" void DBTraits_ArgsType_dtor(CacheEntry* entry);

// Releases the cached entries, newest first.
void BSResource_Streamer_dtor(CacheOwner* self)
{
    CacheEntry* entry = self->entries + 0x200;
    int32_t index = 0x1ff;
    do {
        --entry;
        entry->name.~BSFixedString();
        DBTraits_ArgsType_dtor(entry);
    } while (--index >= 0);
}
}   // namespace f4m_1407ab090

// @f4 0x1407ab1b0
// BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs::~CArgs   bsresourceentrydb.h:442
namespace f4m_1407ab1c0 {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void DBTraits_ArgsType_dtor(Object* obj);

void EntryDBTraits_CArgs_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    DBTraits_ArgsType_dtor(obj);
}
}   // namespace f4m_1407ab1c0

// @f4 0x1407ab220
// BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSBtoDB::DBTraits>   bsresourceentrydb.h:353
namespace f4m_1407ab230 {
// src: PC_PDB_2019 0x1407ab230

class BGSDistantObjectBlock;
namespace BGSBtoDB { struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BGSDistantObjectBlock*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[5216];
    EntryBucketQueue<EntryType, 128> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BGSBtoDB::DBTraits>* DAT_145a077c8;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtoDB::DBTraits>
>& RHandleType<
    Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtoDB::DBTraits>
>::operator=(Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BGSBtoDB::DBTraits>* db = DAT_145a077c8;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_1407ab230

// @f4 0x1407ab2a0
// BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSTextureDB::DBT   bsresourceentrydb.h:363
namespace f4m_1407ab2b0 {
extern unsigned __int64 DAT_1458d0800;

extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);               // ReleaseEntryAction
extern void BSResource_EntryQueue_Push_2(void* bucket, void* entry); // EntryQueue::Push

// A handle holds one pointer to its resource entry.
struct TextureHandle {
    void* pEntry;
};

// A 24-byte release-queue bucket.
struct ReleaseBucket {
    char data[24];
};

// The texture entry database singleton.  // src: PDB 1.10.155
struct EntryDbSingleton {
    char pad[0x22700];
    ReleaseBucket buckets[64];
    volatile unsigned int uiStep;
};

// BSResource::RHandleType<...>::operator=  // src: PDB 1.10.155
TextureHandle* BSResource_RHandleType_op_assign(TextureHandle* self, TextureHandle* rhs)
{
    void* pEntry = rhs->pEntry;
    void* oldEntry = self->pEntry;
    if (pEntry != oldEntry)
    {
        rhs->pEntry = nullptr;
        self->pEntry = pEntry;
        if (oldEntry != nullptr)
        {
            EntryDbSingleton* db = (EntryDbSingleton*)DAT_1458d0800;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(oldEntry))
            {
                unsigned int uiIndex = db->uiStep + 63;
                uiIndex &= 0x3F;
                ReleaseBucket* bucket = &db->buckets[uiIndex];
                BSResource_EntryQueue_Push_2(bucket, oldEntry);
            }
        }
    }
    return self;
}
}   // namespace f4m_1407ab2b0

// @f4 0x1407ab330
// BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs::operator=   bsresourceentrydb.h:444
namespace f4m_1407ab340 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Member18_Arg1
{
	char data[0x8];
};

struct Member20_Arg1
{
	char data[0x8];
};

struct Member28_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Arg1 k10;
	Member18_Arg1 k18;
	Member20_Arg1 k20;
	Member28_Arg1 k28;
};

struct Member10_Object
{
	char data[0x8];
};

struct Member18_Object
{
	char data[0x8];
};

struct Member20_Object
{
	char data[0x8];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
	Member18_Object k18;
	Member20_Object k20;
	Member28_Object k28;
};

void BSResource_RHandleType_op_assign(void*, void*);
void BSFixedString_op_assign(void*, void*);

Object* EntryDBTraits_CArgs_op_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	BSResource_RHandleType_op_assign(&apThis->k10, &apArg1->k10);
	BSResource_RHandleType_op_assign(&apThis->k18, &apArg1->k18);
	BSResource_RHandleType_op_assign(&apThis->k20, &apArg1->k20);
	BSFixedString_op_assign(&apThis->k28, &apArg1->k28);
	return apThis;
}
}   // namespace f4m_1407ab340

// @f4 0x1407ab520
// BGSBtoDB::`anonymous namespace'::DisableBlockVisibilityFunctor::operator()   bgsdistantobjectblock.cpp:182
namespace f4m_1407ab530 {
class Thing_1407ab530;

struct Node_1407ab530
{
    char pad000[0x128];
    Thing_1407ab530** children;     // 0x128
    char pad130[4];
    uint16_t count;                 // 0x134
};

class Thing_1407ab530
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual Node_1407ab530* GetNode();                  // 0x20
    virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c();
    virtual Thing_1407ab530* Next();                    // 0x68
    virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1a(); virtual void V1b();
    virtual void V1c(); virtual void V1d(); virtual void V1e(); virtual void V1f();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2a(); virtual void V2b();
    virtual void V2c(); virtual void V2d(); virtual void V2e(); virtual void V2f();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V3a();
    virtual Thing_1407ab530* Resolve();                 // 0x1d8

    char pad08[0x3d - 8];
    uint8_t flag;                   // 0x3d
};

struct Holder_1407ab530
{
    char pad00[8];
    Node_1407ab530* node;           // 0x08
};

struct Owner_1407ab530
{
    char pad00[0x20];
    Holder_1407ab530* holder;       // 0x20
};

int BGSBtoDB_DisableBlockVisibilityFunctor_op_call(void* a, void* b, Owner_1407ab530** ctx)
{
    for (uint32_t i = 0; i < (*ctx)->holder->node->count; ++i)
    {
        Holder_1407ab530* holder = (*ctx)->holder;
        Thing_1407ab530* w = i < holder->node->count ? holder->node->children[i]->GetNode()->children[0]->Next() : 0;
        Thing_1407ab530* v = w->Next();
        if (v)
            v->Resolve()->flag = 0;
    }
    return 1;
}
}   // namespace f4m_1407ab530

// @f4 0x1407ab5e0
// BGSBtoDB::`anonymous namespace'::EnableBlockVisibilityFunctor::operator()   bgsdistantobjectblock.cpp:204
namespace f4m_1407ab5f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;

struct Object
{
    Object2* m0;
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20;
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x128];
    void* m128;
    uint8_t pad130[0x4];
    uint16_t m134;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object6* vf4(Object3*, void*);
};

struct Object6
{
    uint8_t pad0[0x128];
    Object7* m128;
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual Object9* vf13();
};

struct Object9
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual Object10* vf13();
};

struct Object10
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual Object11* vf59();
};

struct Object11
{
    uint8_t pad0[0x3d];
    uint8_t m3d;
};

unsigned int BGSBtoDB_EnableBlockVisibilityFunctor_op_call(void* apArg1, void* apArg2, Object* apArg3)
{
    uint32_t cur = 0;
    if (0 < apArg3->m0->m20->m8->m134)
    {
        Object3* cur2 = apArg3->m0->m20;
        do
        {
            Object9* value9;
            if (cur < cur2->m8->m134)
            {
                Object5* sub = (Object5*)(((void**)cur2->m8->m128)[cur]);
                Object6* result = sub->vf4(cur2, cur2->m8);
                value9 = (Object9*)result->m128->m0->vf13();
            }
            else
            {
                value9 = 0;
            }
            Object10* result3 = value9->vf13();
            if (result3 != 0)
            {
                Object11* result4 = result3->vf59();
                result4->m3d = 1;
            }
            ++cur;
            cur2 = apArg3->m0->m20;
        } while (cur < cur2->m8->m134);
    }
    return 1;
}
}   // namespace f4m_1407ab5f0

// @f4 0x1407ab6a0
// BGSBtoDB::OutputModelInfoFunctor::operator()   bgsdistantobjectblock.cpp:716
namespace f4m_1407ab6b0 {
struct NodeObj {
    virtual ~NodeObj() {}
    virtual void DeleteThis() {}
    uint32_t refCount;      // +8
    uint32_t pad0c;
    uint8_t nameData[0x5c]; // +0x10
    float weight;           // +0x6c
};

struct NodeSlot {
    uint8_t pad[8];
    NodeObj* node;
};

struct SlotOwner {
    uint8_t pad[0x20];
    NodeSlot* slot;
};

struct Reporter {
    void* sink;             // +0
    char text[0x184];       // +8
    uint32_t limit;         // +0x18c
};

extern "C" const char DAT_142d01958[];
extern "C" const char DAT_142d01948[];
extern const char* BSFixedString_QString(void* nameData);
extern void NiBinaryStream_PutS(void* sink, void* text);
extern int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);

int BGSBtoDB_OutputModelInfoFunctor_op_call(Reporter* self, void* unused, SlotOwner** src)
{
    NodeObj* node = (*src)->slot->node;
    if (node) _InterlockedIncrement((long*)&node->refCount);
    if (node->refCount > self->limit) {
        const char* name = BSFixedString_QString(node->nameData);
        FormatTextBuffer(self->text, 0x184, DAT_142d01958, node->refCount, name ? name : DAT_142d01948, (double)node->weight);
        if (self->sink) NiBinaryStream_PutS(self->sink, self->text);
    }
    uint32_t n = _InterlockedDecrement((long*)&node->refCount);
    if (n == 0) node->DeleteThis();
    return 1;
}
}   // namespace f4m_1407ab6b0

// @f4 0x1407ab760
// BGSBtoDB::`anonymous namespace'::UpdateMultiBoundVisibilityFunctor::operator()   bgsdistantobjectblock.cpp:143
namespace f4m_1407ab770 {
struct Geometry;
struct GeometryData {
    uint8_t unk00[0x10];
    uint32_t flags;
};
struct GeometryRuntime {
    uint8_t unk00[0x18];
    GeometryData* data;
};

class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual Geometry* GetAsGeometry();
};

struct GeometryObject {
    uint8_t unk000[0x140];
    GeometryRuntime* runtime;
};

struct ChildNode {
    uint8_t unk000[0x128];
    NiAVObject** children;
    uint8_t unk130[4];
    uint16_t childCount;
};

struct ModelEntry {
    void* model;
    ChildNode* node;
};

struct ModelRef {
    uint8_t unk00[0x20];
    ModelEntry* entry;
};

struct Renderer;
extern Renderer* BSShaderManager_St;
bool BGSTerrainNode_CheckNodeIntersectsViewFrustum2D(void* model);
void ShadowSceneNode_UpdateMultiboundVisibility(Renderer* renderer, Geometry* geometry, void* params, void* context);

struct ModelVisitor {
    uint32_t BGSBtoDB_UpdateMultiBoundVisibilityFunctor_op_call(void* unused, ModelRef** ref);

    void* context;
    uint8_t params[8];
};

// Resets and submits every geometry child of the referenced model.
uint32_t ModelVisitor::BGSBtoDB_UpdateMultiBoundVisibilityFunctor_op_call(void* unused, ModelRef** ref) {
    ModelEntry* entry = (*ref)->entry;
    if (entry) {
        ChildNode* node = entry->node;
        if (BGSTerrainNode_CheckNodeIntersectsViewFrustum2D(entry->model) && node) {
            for (uint32_t i = 0; i < node->childCount; ++i) {
                Geometry* geometry = node->children[i]->GetAsGeometry();
                if (geometry) {
                    reinterpret_cast<GeometryObject*>(geometry)->runtime->data->flags = 0;
                    ShadowSceneNode_UpdateMultiboundVisibility(BSShaderManager_St, geometry, params, context);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_1407ab770

// @f4 0x1407ab840
// BSResource::EntryDB<BGSBtoDB::DBTraits>::`scalar deleting destructor'
namespace f4m_1407ab850 {
struct MemoryManager;
struct BtoResourceDatabase;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSResource_EntryDB_dtor(BtoResourceDatabase* function);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BtoResourceDatabase
{
    BtoResourceDatabase* BSResource_EntryDB_scalar_deleting_destructor(uint32_t deleteFlags);
};

BtoResourceDatabase* BtoResourceDatabase::BSResource_EntryDB_scalar_deleting_destructor(uint32_t deleteFlags)
{
    BSResource_EntryDB_dtor(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1407ab850

// @f4 0x1407ab8a0
// BGSDistantObjectBlock::`scalar deleting destructor'
namespace f4m_1407ab8b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSDistantObjectBlock_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDistantObjectBlock_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSDistantObjectBlock_dtor(apArg1, apArg2);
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
}   // namespace f4m_1407ab8b0

// @f4 0x1407ab900
// BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs::`scalar deleting destructor'
namespace f4m_1407ab910 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void DBTraits_ArgsType_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* EntryDBTraits_CArgs_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 40);
    DBTraits_ArgsType_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1407ab910

// @f4 0x1407ab9a0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:365
namespace f4m_1407ab9b0 {
struct HandlePointer {
    void* object;
    HandlePointer& BSResource_RHandleType_op_assign(HandlePointer& other);
};

struct BSFixedString {
    const char* data;
    BSFixedString& BSFixedString_op_assign(const BSFixedString& other);
};

struct PoolEntry {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
    HandlePointer unk10;
    HandlePointer unk18;
    HandlePointer unk20;
    BSFixedString unk28;
};

struct PoolNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    PoolNode* next;
};

struct Pool {
    PoolNode* Nodes() { return reinterpret_cast<PoolNode*>(reinterpret_cast<uint8_t*>(this) + 0x2000); }
    PoolEntry* Entries() { return reinterpret_cast<PoolEntry*>(reinterpret_cast<uint8_t*>(this) + 0xE400); }
    PoolNode* BSResource_Streamer_AcquireEntry(PoolNode* node, PoolEntry& out);
};

PoolNode* Pool::BSResource_Streamer_AcquireEntry(PoolNode* node, PoolEntry& out)
{
    PoolNode* next = node->next;
    uint32_t index = static_cast<uint32_t>(node - Nodes());
    PoolEntry& entry = Entries()[index];
    out.unk00 = entry.unk00;
    out.unk08 = entry.unk08;
    out.unk0C = entry.unk0C;
    out.unk10.BSResource_RHandleType_op_assign(entry.unk10);
    out.unk18.BSResource_RHandleType_op_assign(entry.unk18);
    out.unk20.BSResource_RHandleType_op_assign(entry.unk20);
    out.unk28.BSFixedString_op_assign(entry.unk28);
    node->next = 0;
    return next;
}
}   // namespace f4m_1407ab9b0

// @f4 0x1407aba50
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquir   bsresourceentrycache.h:562
namespace f4m_1407aba60 {
struct _1407aba60_VolInt {
    volatile long v;
    _1407aba60_VolInt() {}
    explicit _1407aba60_VolInt(long x) : v(x) {}
};

static __forceinline long _1407aba60_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407aba60_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl(_1407aba60_Lock* self, void* arg);
}


struct _1407aba60_Lock {
    _1407aba60_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407aba60_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1407aba60_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407aba60(void* arg);
};


void _1407aba60_Lock::WithReadLock_1407aba60(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407aba60

// @f4 0x1407abb00
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquir   bsresourceentrycache.h:296
namespace f4m_1407abb10 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry DAT_1436d4fc8;

Entry** BSResource_REntryCache_Search(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search(a_map, a_key, &DAT_1436d4fc8);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436d4fc8 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1407abb10

// @f4 0x1407abb80
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquir   bsresourceentrycache.h:92
namespace f4m_1407abb90 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireReadCtrl(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleep.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace f4m_1407abb90

// @f4 0x1407abc10
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquir   bsresourceentrycache.h:167
namespace f4m_1407abc20 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_1407abc20

// @f4 0x1407abc90
// BSTObjectArena<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Add   bstobjectarena.h:176
namespace f4m_1407abca0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1407abca0

// @f4 0x1407abcc0
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoD   bstlocklessqueue.h:218
namespace f4m_1407abcd0 {
struct LockFreeQueue_1407abcd0 {
    void* items[0x400];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_1407abcd0::BSTLocklessQueue_PtrMultiProdCons_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3ff] = item;
    long tail = writeTail;
    if (items[tail & 0x3ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3ff]);
    }
}
}   // namespace f4m_1407abcd0

// @f4 0x1407abde0
// BSTObjectArena<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Begin   bstobjectarena.h:554
namespace f4m_1407abdf0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1407abdf0

// @f4 0x1407abe50
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::CallFactoryCreate   bsresourceentrydb.h:615
namespace f4m_1407abe60 {
// The record whose member at +0x20 is handed on.
struct Recordabe60
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Contextabe60
{
	void* m_value;  // 00

	~Contextabe60() {}
};

void BGSBtoDB_DBTraits_Create(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void BSResource_EntryDBBase_CallFactoryCreate(Contextabe60 a_context, void* a_first, void* a_second, void* a_third, Recordabe60* a_record)
{
	BGSBtoDB_DBTraits_Create(a_first, a_second, a_third, &a_record->m_member);
}
}   // namespace f4m_1407abe60

// @f4 0x1407abe90
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::CallWaitForEntry   bsresourceentrydb.h:635
namespace f4m_1407abea0 {
// An 8-byte record passed by value.
struct Extra_1407abea0
{
	void* m_ptr;  // 00
};

void BSResource_EntryDBBaseUtil_WaitForEntry(void* a_target, bool a_flag, unsigned int a_value, Extra_1407abea0 a_extra);

// A handler that forwards to BSResource_EntryDBBaseUtil_WaitForEntry; it keeps no state used here.
struct Handler_1407abea0
{
	void BSResource_EntryDBBase_CallWaitForEntry(void* a_target, bool a_flag, unsigned int a_value, Extra_1407abea0 a_extra);
};

// Forwards the target, flag, value and the by-value record to BSResource_EntryDBBaseUtil_WaitForEntry.
void Handler_1407abea0::BSResource_EntryDBBase_CallWaitForEntry(void* a_target, bool a_flag, unsigned int a_value, Extra_1407abea0 a_extra)
{
	BSResource_EntryDBBaseUtil_WaitForEntry(a_target, a_flag, a_value, a_extra);
}
}   // namespace f4m_1407abea0

// @f4 0x1407abec0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::CancelEntry   bsresourceentrydb.h:1227
namespace f4m_1407abed0 {
namespace BSResource
{
    struct EntryBase
    {
        char pad00[0x10];
    };

    class EntryDBBaseUtil
    {
    public:
        enum TryFailAction
        {
            TFA_NONE = 0,
            TFA_RELEASE = 1
        };

        static TryFailAction TryFailEntryAction(EntryBase* apEntry);

        char pad00[0x10];
    };

    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class E>
    class EntryQueue
    {
    public:
        void Push(E* apEntry);

        E* pHead;
        E* pTail;
        uint32_t uiCount;
    };

    template <class E, int N>
    class EntryBucketQueue
    {
    public:
        void PushPrevious(E* apEntry)
        {
            uint32_t uiBucket = uiCurrentBucket + N - 1;
            uiBucket %= N;
            Buckets[uiBucket].Push(apEntry);
        }

        EntryQueue<E> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };
}

class BGSDistantObjectBlock;

struct BGSBtoDB
{
    struct DBTraits
    {
        char pad00[0x70];
    };
};

namespace BSResource
{
    template <class Traits>
    struct EntryDBBase;
}

namespace BSResource
{
    typedef EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> > BtoTraits;
    typedef Entry<BGSDistantObjectBlock*, BtoTraits::CArgs> BtoEntry;

    template <>
    struct EntryDBBase<BtoTraits> : public EntryDBBaseUtil, public BGSBtoDB::DBTraits
    {
        void CancelEntry(BtoEntry* apEntry);

        char pad80[0x14580];                            // 0x080 ECache, EStreamer
        EntryBucketQueue<BtoEntry, 128> ReleaseQueue;   // 0x14600
    };
}

// src: PC_PDB_2019 0x1407abed0
void BSResource::EntryDBBase<BSResource::BtoTraits>::CancelEntry(BtoEntry* apEntry)
{
    if (TryFailEntryAction(apEntry) == TFA_RELEASE)
        ReleaseQueue.PushPrevious(apEntry);
}
}   // namespace f4m_1407abed0

// @f4 0x1407abf10
// BSResource::EntryDB<BGSBtoDB::DBTraits>::CancelLoads   bsresourceentrydb.h:1688
namespace f4m_1407abf20 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue(void*);

void BSResource_EntryDB_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue(&apArg1->m100);
}
}   // namespace f4m_1407abf20

// @f4 0x1407abf20
// BSTObjectArena<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Clear   bstobjectarena.h:367
namespace f4m_1407abf30 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_1407abf30

// @f4 0x1407ac070
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoD   bstlocklessqueue.h:202
namespace f4m_1407ac080 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 0x2000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_1407ac080 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_1407ac080 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t       table[0x400];  // 0
    Bucket_1407ac080 buckets[4];    // 2000
};

void Object_1407ac080::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_1407ac080

// @f4 0x1407ac0b0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Clear   bsresourceentrycache.h:756
namespace f4m_1407ac0c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_1407ac0c0

// @f4 0x1407ac170
// BSTObjectArena<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::ClearFront   bstobjectarena.h:346
namespace f4m_1407ac180 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1407ac180

// @f4 0x1407ac3a0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Create   bsresourceentrycache.h:770
namespace f4m_1407ac3b0 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_1407ac3b0

// @f4 0x1407ac420
// BSResource::EntryDB<BGSBtoDB::DBTraits>::Demand   bsresourceentrydb.h:1624
namespace f4m_1407ac430 {
extern "C" void* BSResource_ID_ctor(void* p0);
extern "C" void* BSResource_EntryDBBase_Demand(void* a0, void* a1, void* a2, void* a3, unsigned char a4, void* a5);

// src: reasoned name
// Forwards to the sub-object at offset 0x100, after a helper call
// resolves an extra operand; byte and stack arguments pass through.
void* forward_to_member_1407ac430(void* a0, void* a1, void* a2, unsigned char a3, void* a4)
{
    void* resolved_1407ac430[2];
    return BSResource_EntryDBBase_Demand(static_cast<char*>(a0) + 0x100, a1,
                 BSResource_ID_ctor(&resolved_1407ac430[0]), a2, a3, a4);
}
}   // namespace f4m_1407ac430

// @f4 0x1407ac490
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::Demand   bsresourceentrydb.h:914
namespace f4m_1407ac4a0 {
struct FUN_1407ac4a0_Owner
{
    char  pad00[0x80];
    void* table;
};

void* BSResource_REntryCache_Acquire(void* table, void* key, void* create);
void* BSResource_REntryCache_AcquireIfExist(void* table, void* key);
void* BSResource_REntryCache_Acquire_2(void* table, void* key, void* args);
void  BSResource_REntryCache_NoOpFunctor();
void  BSResource_SDirectory2_GetReader(void** name);
bool  BSResource_SDirectory2_Exists(void* name, void* key);
void  SDirectory2_HandlePolicy_ReleaseReader(void* name);
void  BSResource_RHandleType_op_assign_2(void** slot, void* value);
int   BSResource_EntryDBBase_DemandEntry(FUN_1407ac4a0_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int BSResource_EntryDBBase_Demand(FUN_1407ac4a0_Owner* owner, void* context, void* key, void** slot, bool create, void* extra)
{
    void* entry;
    if (create)
    {
        entry = BSResource_REntryCache_Acquire(&owner->table, key, (void*)&BSResource_REntryCache_NoOpFunctor);
    }
    else
    {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (entry)
            goto found;
        void* name;
        BSResource_SDirectory2_GetReader(&name);
        if (BSResource_SDirectory2_Exists(name, key))
        {
            void* args = &name;
            entry = BSResource_REntryCache_Acquire_2(&owner->table, key, &args);
        }
        SDirectory2_HandlePolicy_ReleaseReader(name);
    }
    if (!entry)
        return 1;
found:
    if (*slot == entry)
        BSResource_RHandleType_op_assign_2(slot, 0);
    return BSResource_EntryDBBase_DemandEntry(owner, context, entry, slot, extra, create);
}
}   // namespace f4m_1407ac4a0

// @f4 0x1407ac5a0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::Demand   bsresourceentrydb.h:1099
namespace f4m_1407ac5b0 {
struct TempBuffer {
    uint8_t data[0x10];
};

void* BSResource_ID_ctor(TempBuffer* buffer);
void BSResource_EntryDBBase_Demand(void* target, void* a, void* b, void* c, bool flag, void* extra);

void BSResource_EntryDBBase_Demand_2(void* target, void* arg2, void* arg3, bool arg4, void* arg5)
{
    TempBuffer buffer;
    BSResource_EntryDBBase_Demand(target, arg2, BSResource_ID_ctor(&buffer), arg3, arg4, arg5);
}
}   // namespace f4m_1407ac5b0

// @f4 0x1407ac600
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::DemandEntry   bsresourceentrydb.h:723
namespace f4m_1407ac610 {
// Reference-counted object (count word at +0xc, release through slot 0).
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual bool Matches(BSFixedString* name);

    uint32_t field_08;
    uint32_t refCount;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int BSResource_EntryDBBaseUtil_DemandEntryAction(void* first, const char* name, Context* second, RefCountedObject** found, int* state, uint8_t flag);
int BSResource_RHandleType_op_assign_2(void* owner, Context* second);
void BSFixedString_ctor_2(BSFixedString* text);
void BSFixedString_dtor(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
void BGSBtoDB_DBTraits_Create(RefCountedObject** slot, const char* name, void* extra, void* target);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(Context* object);

int BSResource_EntryDBBase_DemandEntry(void* first, const char* name, Context* second, void* owner, void* extra, uint8_t flag)
{
    RefCountedObject* found = nullptr;
    int state = 0;
    int result = BSResource_EntryDBBaseUtil_DemandEntryAction(first, name, second, &found, &state, flag);
    BSResource_RHandleType_op_assign_2(owner, second);
    if (state == 1) {
        BSFixedString text;
        BSFixedString_ctor_2(&text);
        if (name == nullptr || *name == 0) {
            if (found->Matches(&text)) {
                name = BSFixedString_QString(&text);
            }
        }
        BGSBtoDB_DBTraits_Create(&found, name, extra, &second->field_20);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(second);
        BSFixedString_dtor(&text);
    }
    RefCountedObject* owned = found;
    if (owned) {
        uint32_t current = owned->refCount;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&owned->refCount), desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace f4m_1407ac610

// @f4 0x1407ac720
// BSResource::EntryDB<BGSBtoDB::DBTraits>::DoLoadIfSameOrBetter   bsresourceentrydb.h:1371
namespace f4m_1407ac730 {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter(char*, int, unsigned char);
void BSResource_EntryDB_DoLoadIfSameOrBetter(char* self, int a) { BSResource_EntryDBBase_PopIfSameOrBetter(self + 0x100, a, 1); }
}   // namespace f4m_1407ac730

// @f4 0x1407ac730
// BSResource::EntryDB<BGSBtoDB::DBTraits>::DoMergeLoadsFromTo   bsresourceentrydb.h:1369
namespace f4m_1407ac740 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule(void*);

void BSResource_EntryDB_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule(&apArg1->m200);
}
}   // namespace f4m_1407ac740

// @f4 0x1407ac860
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::FlushReleaseQueue   bsresourceentrydb.h:966
namespace f4m_1407ac870 {
extern "C" void BSResource_EntryBucketQueue_Process(void* arg1, void* arg2);

extern "C" void BSResource_EntryDBBase_FlushReleaseQueue(void* self)
{
    void* ptr = self;
    BSResource_EntryBucketQueue_Process((uint8_t*)self + 0x14600, &ptr);
}
}   // namespace f4m_1407ac870

// @f4 0x1407ac880
// BSResource::EntryDB<BGSBtoDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1700
namespace f4m_1407ac890 {
extern "C" void BSResource_EntryBucketQueue_Process(void* target, void** pptr);

struct _1407ac890_Inner {
    uint8_t arr[0x14600];
    uint64_t target;
};

struct _1407ac890_Obj {
    uint8_t pad00[0x100];
    _1407ac890_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_1407ac890(_1407ac890_Obj* self, bool all) {
    if (all) {
        _1407ac890_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x80; ++i) {
            BSResource_EntryBucketQueue_Process(&p->target, &ptr);
        }
    } else {
        _1407ac890_Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process(&p->target, &ptr);
    }
}
}   // namespace f4m_1407ac890

// @f4 0x1407ac900
// BSResource::EntryDB<BGSBtoDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1691
namespace f4m_1407ac910 {
// A visitor that carries one pointer.
struct Visitor {
    char* target;
};

void BSResource_EntryBucketQueue_Process(char* container, Visitor* visitor);

// BSResource_EntryDB_FlushReleases: visits the container at offset 0x14700 with a visitor pointing at offset 0x100.  src: reasoned name (placeholder kept)
void BSResource_EntryDB_FlushReleases(char* self)
{
    Visitor visitor;
    visitor.target = self + 0x100;
    BSResource_EntryBucketQueue_Process(visitor.target + 0x14600, &visitor);
}
}   // namespace f4m_1407ac910

// @f4 0x1407aca00
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::GetEntry   bsresourceentrydb.h:795
namespace f4m_1407aca10 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor();
extern void* BSResource_REntryCache_AcquireIfExist(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_2(char* table, void* key, Handle** handle);
extern void SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = BSResource_REntryCache_Acquire(&owner->table, key, BSResource_REntryCache_NoOpFunctor);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, key)) {
                Handle* pointer = &handle;
                entry = BSResource_REntryCache_Acquire_2(&owner->table, key, &pointer);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_1407aca10

// @f4 0x1407acb50
// BSTSingletonSDM<BSResource::EntryDB<BGSBtoDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1407acb60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a077c8;
extern SingletonSource DAT_145a077d0;
Singleton* BSResource_EntryDB_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_145a077c8)
        DAT_145a077c8 = BSResource_EntryDB_ctor(&DAT_145a077d0);
}
}   // namespace f4m_1407acb60

// @f4 0x1407acb80
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSBtoDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSBtoDB::DBTraits> > > >::InitSDM   bstsingleton.h:101
namespace f4m_1407acb90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a077c8;
extern SingletonSource DAT_145a077d0;
Singleton* BSResource_EntryDB_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_145a077c8)
        DAT_145a077c8 = BSResource_EntryDB_ctor(&DAT_145a077d0);
}
}   // namespace f4m_1407acb90

// @f4 0x1407acbb0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::   bstintrusiverbtree.h:94
namespace f4m_1407acbc0 {
class BGSDistantObjectBlock;
namespace BGSBtoDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BGSDistantObjectBlock*,
            BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSBtoDB::DBTraits> >,
    512> Traits_1407acbc0;

extern "C" const Traits_1407acbc0::StreamRequest BSResource_StreamerTraits_MaxKeyValue;

template <>
inline Traits_1407acbc0::StreamRequestKey Traits_1407acbc0::RBTNodeAccess::GetKey(const Traits_1407acbc0::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1407acbc0
template <>
void BSTIntrusiveRBTree<
    Traits_1407acbc0::StreamRequest,
    Traits_1407acbc0::StreamRequestKey,
    Traits_1407acbc0::RBTNodeAccess>::Insert(
    Traits_1407acbc0::StreamRequest*& arpTreeRoot,
    Traits_1407acbc0::StreamRequest* apInsertNode,
    Traits_1407acbc0::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1407acbc0::StreamRequest* pparent;
    Traits_1407acbc0::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1407acbc0::StreamRequestKey& insertKey = Traits_1407acbc0::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1407acbc0::StreamRequestKey& curKey = Traits_1407acbc0::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_1407acbc0::StreamRequest* cur = apInsertNode;
        Traits_1407acbc0::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1407acbc0::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1407acbc0::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1407acbc0::StreamRequest* grandParent = Traits_1407acbc0::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1407acbc0

// @f4 0x1407acdc0
// BSTSingletonSDM<BSResource::EntryDB<BGSBtoDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1407acdd0 {
// BSResource::EntryDB<BGSBtoDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSBtoDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSBtoDB_DBTraits();
};

extern BSResource_EntryDBBGSBtoDB_DBTraits* g_145a077c8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSBtoDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSBtoDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSBtoDB_DBTraitsSingleton::KillSDM()
{
    if (g_145a077c8) {
        g_145a077c8->~BSResource_EntryDBBGSBtoDB_DBTraits();
        g_145a077c8 = nullptr;
    }
}
}   // namespace f4m_1407acdd0

// @f4 0x1407acdf0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSBtoDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSBtoDB::DBTraits> > > >::KillSDM   bstsingleton.h:128
namespace f4m_1407ace00 {
// BSResource::EntryDB<BGSBtoDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSBtoDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSBtoDB_DBTraits();
};

extern BSResource_EntryDBBGSBtoDB_DBTraits* g_145a077c8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSBtoDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSBtoDB::DBTraits>>>>
struct BSResource_EntryDBBGSBtoDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSBtoDB_DBTraitsSDMBase::KillSDM()
{
    if (g_145a077c8) {
        g_145a077c8->~BSResource_EntryDBBGSBtoDB_DBTraits();
        g_145a077c8 = nullptr;
    }
}
}   // namespace f4m_1407ace00

// @f4 0x1407acff0
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoD   bstlocklessqueue.h:289
namespace f4m_1407ad000 {
struct LockFreeQueue_1407ad000 {
    void* items[0x400];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_Next();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue_1407ad000::BSTLocklessQueue_PtrMultiProdCons_Next() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0x3ff];
            items[head & 0x3ff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0x3ff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0x3ff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_1407ad000

// @f4 0x1407ad0b0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::NoOpFu   bsresourceentrycache.h:69
namespace f4m_1407ad0c0 {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor()
{
}
}   // namespace f4m_1407ad0c0

// @f4 0x1407ad0c0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::OnWaitForEntry   bsresourceentrydb.h:845
namespace f4m_1407ad0d0 {
bool BSResource_EntryDBBaseUtil_WaitForEntry(void* a1, bool a2, uint32_t a3, void* a4);
void BSResource_EntryDBBase_ForceLoadEntry_2(void* a1, void* a2, void* a3);

void BSResource_EntryDBBase_OnWaitForEntry(void* a1, void* a2, bool a3, uint32_t a4, void* a5) {
    if (!BSResource_EntryDBBaseUtil_WaitForEntry(a2, a3, a4, a5))
        BSResource_EntryDBBase_ForceLoadEntry_2(a1, a2, a5);
}
}   // namespace f4m_1407ad0d0

// @f4 0x1407ad130
// BSResource::EntryQueue<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs> >::Pop   bsresourceentryqueue.h:71
namespace f4m_1407ad140 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_1407ad140

// @f4 0x1407ad460
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:653
namespace f4m_1407ad470 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1407ad470 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1407ad470 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_1407ad470* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1407ad470** ppSlot;
    Entry_1407ad470* pEntry;
};

struct LightLock_1407ad470 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1407ad470 {
    LightLock_1407ad470* pLock;
    explicit AutoLightLock_1407ad470(LightLock_1407ad470& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1407ad470() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs_1407ad470 {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_1407ad470** appDeadHead);
BSResource::StreamRequest_1407ad470* __fastcall BSResource_Streamer_TableFind(void* streamer, const BSResource::Entry_1407ad470* entry);
BSResource::Entry_1407ad470* __fastcall BSResource_Streamer_AcquireEntry(void* streamer, BSResource::StreamRequest_1407ad470* req, BSResource::CArgs_1407ad470* dst);
BSResource::StreamRequest_1407ad470* __fastcall BSTIntrusiveRBTree_Iterate(BSResource::StreamRequest_1407ad470* node);
void __fastcall BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_1407ad470* node);
void __fastcall BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_1407ad470*& arpDeadHead);
}



namespace BSResource {

struct Streamer_1407ad470 {
    uint8_t pad00[0x14400];
    LightLock_1407ad470 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1407ad470* pBestNode;
    StreamRequest_1407ad470* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1407ad470* PopMatchingEntry(const Entry_1407ad470* apEntry, CArgs_1407ad470& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1407ad470
Entry_1407ad470* Streamer_1407ad470::PopMatchingEntry(const Entry_1407ad470* apEntry, CArgs_1407ad470& arArgs) {
    Entry_1407ad470* pResult = 0;
    StreamRequest_1407ad470* pDeadHead = 0;
    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    {
        AutoLightLock_1407ad470 guard(kLock);
        StreamRequest_1407ad470* pReq = BSResource_Streamer_TableFind(this, apEntry);
        if (pReq) {
            pResult = BSResource_Streamer_AcquireEntry(this, pReq, &arArgs);
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate(pReq);
            }
            BSTIntrusiveRBTree_Remove(pReq);
            StreamRequest_1407ad470** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest_1407ad470* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1407ad470

// @f4 0x1407ad740
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:273
namespace f4m_1407ad750 {
struct TrackedTreeObj_1407ad750 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_1407ad750 {
    uint64_t fields0[2];
    TaggedRBNode_1407ad750* left;
    TaggedRBNode_1407ad750* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_1407ad750* obj;

    TaggedRBNode_1407ad750* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1407ad750*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_1407ad750 {
    uint8_t headerData[0x14490];
    TaggedRBNode_1407ad750* minNode;
    void* sentinel;
    uint32_t count;
};

extern void BSTIntrusiveRBTree_Remove(TaggedRBNode_1407ad750* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_1407ad750* PruneExpiredTreeNodes_1407ad750(RBTreeOwner_1407ad750* owner, TaggedRBNode_1407ad750** freeList) {
    TaggedRBNode_1407ad750* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_1407ad750* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_1407ad750* child = cur;
        TaggedRBNode_1407ad750* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_1407ad750* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        BSTIntrusiveRBTree_Remove(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_1407ad750

// @f4 0x1407adcb0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::QueueToStreamer   bsresourceentrydb.h:549
namespace f4m_1407adcc0 {
namespace BSResource {

struct Entry_1407adcc0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString_1407adcc0 {
    const char* pData;
};

struct MovePtr_1407adcc0 {
    void* p;
    MovePtr_1407adcc0() {}
    MovePtr_1407adcc0(MovePtr_1407adcc0& o) { void* t = o.p; o.p = 0; p = t; }
};

struct CArgs_1407adcc0 {
    uint64_t f0;
    uint32_t f8;
    uint32_t fC;
    MovePtr_1407adcc0 p10;
    MovePtr_1407adcc0 p18;
    MovePtr_1407adcc0 p20;
    BSFixedString_1407adcc0 str;
    CArgs_1407adcc0(CArgs_1407adcc0& o)
        : f0(o.f0), f8(o.f8), fC(o.fC), p10(o.p10), p18(o.p18), p20(o.p20)
    {
    }
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString_1407adcc0* BSFixedString_ctor_3(BSResource::BSFixedString_1407adcc0* dst, const char* src);
BSResource::BSFixedString_1407adcc0* BSFixedString_ctor(BSResource::BSFixedString_1407adcc0* dst, const BSResource::BSFixedString_1407adcc0* src);
void BSFixedString_dtor(BSResource::BSFixedString_1407adcc0* str);
bool BSResource_Streamer_Request(void* streamer, BSResource::Entry_1407adcc0* entry, uint32_t prio, const BSResource::CArgs_1407adcc0* args);
bool BSResource_EntryDBBase_PopIfSameOrBetter(void* db, uint32_t prio, bool flag);
void BSResource_EntryDBBase_LoadEntryFromQueue(void* db, BSResource::Entry_1407adcc0* entry, const BSResource::CArgs_1407adcc0* args, uint32_t flag);
void DBTraits_ArgsType_dtor(BSResource::CArgs_1407adcc0* args);
}

namespace BSResource {

struct EntryDBBase_1407adcc0 {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry_1407adcc0* apEntry, uint32_t auiPriority, CArgs_1407adcc0& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x1407adcc0
uint32_t EntryDBBase_1407adcc0::QueueToStreamer(const char* apPath, Entry_1407adcc0* apEntry, uint32_t auiPriority, CArgs_1407adcc0& arArgs) {
    BSFixedString_1407adcc0 tmp;
    BSFixedString_1407adcc0* pTmp = BSFixedString_ctor_3(&tmp, apPath);

    CArgs_1407adcc0 local(arArgs);
    BSFixedString_ctor(&local.str, pTmp);
    BSFixedString_dtor(&tmp);

    uint32_t minPrio = auiPriority ? (auiPriority - 1) : 0;
    uint32_t res = 6;
    while (!BSResource_Streamer_Request(kStreamer, apEntry, auiPriority, &local)) {
        if (!BSResource_EntryDBBase_PopIfSameOrBetter(this, minPrio, true)) {
            BSResource_EntryDBBase_LoadEntryFromQueue(this, apEntry, &local, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    BSFixedString_dtor(&local.str);
    DBTraits_ArgsType_dtor(&local);
    return res;
}

} // namespace BSResource
}   // namespace f4m_1407adcc0

// @f4 0x1407ade10
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::Release   bsresourceentrydb.h:534
namespace f4m_1407ade20 {
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits, ...> >::BSResource_EntryDBBase_Release
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];         // +0x0000
    unsigned int m_uiCount;             // +0x0c00
};

struct EntryDBBase
{
    char             m_pad00[0x14600];
    EntryBucketQueue ReleaseQueue;      // +0x14600

    void BSResource_EntryDBBase_Release(Entry *apEntry);
};

void EntryDBBase::BSResource_EntryDBBase_Release(Entry *apEntry)
{
    if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 127;

    Bucket *bucket = &queue.m_Buckets[a[0] & 127];
    BSResource_EntryQueue_Push(bucket, apEntry);
}
}   // namespace f4m_1407ade20

// @f4 0x1407ade80
// BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSBtoDB::DBTraits>   bsresourceentrydb.h:315
namespace f4m_1407ade90 {
struct EntryNode_1407ade90 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_1407ade90* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1407ade90* apEntry);

struct QueueSlot_1407ade90 {
    EntryNode_1407ade90* pHead;
    EntryNode_1407ade90** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407ade90* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1407ade90 {
    QueueSlot_1407ade90 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407ade90* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407ade90 {
    uint64_t aHeader[10464];
    BucketQueue_1407ade90 ReleaseQueue;
};

extern "C" EntryDBMgr_1407ade90* DAT_145a077c8;

// src: PC_PDB_2019 0x1407ade90
void ReleaseHandle_1407ade90(EntryNode_1407ade90* apEntry) {
    if (apEntry) {
        EntryDBMgr_1407ade90* db = DAT_145a077c8;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace f4m_1407ade90

// @f4 0x1407ae0c0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::   bstintrusiverbtree.h:204
namespace f4m_1407ae0d0 {
struct TaggedRBNode_1407ae0d0 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_1407ae0d0* left;
    TaggedRBNode_1407ae0d0* right;
    TaggedRBNode_1407ae0d0** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_1407ae0d0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1407ae0d0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_1407ae0d0* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove(TaggedRBNode_1407ae0d0** rootPtr, TaggedRBNode_1407ae0d0*& x, TaggedRBNode_1407ae0d0*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TaggedRBNode_1407ae0d0** rootPtr, TaggedRBNode_1407ae0d0*& x, TaggedRBNode_1407ae0d0*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_1407ae0d0(TaggedRBNode_1407ae0d0* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_1407ae0d0** rootPtr = node->rootPtr;
    TaggedRBNode_1407ae0d0* x;
    TaggedRBNode_1407ae0d0* xParent;
    TaggedRBNode_1407ae0d0* y = node;
    TaggedRBNode_1407ae0d0* cx;
    TaggedRBNode_1407ae0d0* cp;

    TaggedRBNode_1407ae0d0* left = node->left;
    TaggedRBNode_1407ae0d0* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_1407ae0d0* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_2(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_1407ae0d0

// @f4 0x1407ae260
// BSTObjectArena<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1407ae270 {
struct QueueBlock
{
    uint8_t payload[0x400];
    QueueBlock* next;
};

struct QueueBlockPool;

struct BlockQueue
{
    QueueBlockPool* pool;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* recycled;
    QueueBlock* writeBlock;
    QueueBlock* readBlock;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);

void BSTObjectArena_RemoveHeadPage(BlockQueue* queue, bool releaseBlock)
{
    QueueBlock*& head = queue->head;
    QueueBlock* block = head;
    QueueBlock* next = block->next;

    if (block == queue->tail)
    {
        queue->tailLink = &head;
        queue->writeBlock = 0;
        queue->readBlock = 0;
        queue->tail = 0;
    }
    else
    {
        queue->readBlock = next;
    }

    if (releaseBlock)
    {
        BSTObjectArenaScrapAlloc_Deallocate(queue, block);
        head = next;
    }
    else
    {
        block->next = queue->recycled;
        QueueBlock* removed = next;
        std::swap(head, removed);
        queue->recycled = removed;
    }
}
}   // namespace f4m_1407ae270

// @f4 0x1407ae2e0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Remove   bsresourceentrycache.h:881
namespace f4m_1407ae2f0 {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor(void* q);
extern "C" uint8_t DAT_1436d4fc8;

struct _1407ae2f0_Entry {
    uint32_t hash;
};

struct BSTScatterTable_1407ae2f0 {
    uint64_t f00;
    _1407ae2f0_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _1407ae2f0_Page {
    _1407ae2f0_Entry* items[128];
    _1407ae2f0_Page* next;
};

struct _1407ae2f0_Iter {
    _1407ae2f0_Entry** cur;
    _1407ae2f0_Page* page;

    _1407ae2f0_Iter(_1407ae2f0_Entry** c, _1407ae2f0_Page* p) : cur(c), page(p) {}
    bool operator!=(const _1407ae2f0_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _1407ae2f0_Alloc {
    uint64_t unk00;
    _1407ae2f0_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _1407ae2f0_ChunkQueue {
    _1407ae2f0_Alloc alloc;
    _1407ae2f0_Page* head;
    _1407ae2f0_Page** tailNext;
    _1407ae2f0_Page* tail;
    _1407ae2f0_Page* freeList;
    _1407ae2f0_Entry** tailEnd;
    _1407ae2f0_Entry** headPtr;
    uint32_t count;

    _1407ae2f0_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_1407ae2f0_ChunkQueue() {
        BSTObjectArena_dtor(this);
    }

    _1407ae2f0_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _1407ae2f0_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_1407ae2f0_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_1407ae2f0_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_1407ae2f0_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _1407ae2f0_Entry** EndPtr() const {
        _1407ae2f0_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _1407ae2f0_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _1407ae2f0_Iter(EndPtr(), NULL)
            : _1407ae2f0_Iter(head ? headPtr : NULL, head);
    }

    _1407ae2f0_Iter End() const {
        return _1407ae2f0_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_1407ae2f0::RehashClearTombstones() {
    if (count != 0) {
        _1407ae2f0_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _1407ae2f0_Entry* const* slot = &buckets[i];
            _1407ae2f0_Entry* e = *slot;
            if (e && e != (_1407ae2f0_Entry*)&DAT_1436d4fc8) {
                _1407ae2f0_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _1407ae2f0_Iter it = queue.Begin();
        _1407ae2f0_Iter end = queue.End();
        while (it != end) {
            _1407ae2f0_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _1407ae2f0_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_1407ae2f0

// @f4 0x1407ae5b0
// BSResource::EntryDB<BGSBtoDB::DBTraits>::Request   bsresourceentrydb.h:1457
namespace f4m_1407ae5c0 {
struct Token_1407ae5c0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner_1407ae5c0 {
    uint8_t unk00[0x100];
    uint8_t inner[8];
};

extern void (*DAT_1436d8c38)();

Token_1407ae5c0* BSResource_ID_ctor(Token_1407ae5c0* output);
int BSResource_EntryDBBase_Request(void* inner, void* first, Token_1407ae5c0* token, void* second, uint8_t flag, uint32_t count, uint64_t value);

int BSResource_EntryDB_Request(Owner_1407ae5c0* owner, void* first, void* second, uint8_t flag, uint32_t count, uint64_t value)
{
    Token_1407ae5c0 token;
    int result = BSResource_EntryDBBase_Request(owner->inner, first, BSResource_ID_ctor(&token), second, flag, count, value);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_1407ae5c0

// @f4 0x1407ae640
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::Request   bsresourceentrydb.h:877
namespace f4m_1407ae650 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_2(void* table, void* key, void*** ref);
void BSResource_RHandleType_op_assign_2(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = BSResource_REntryCache_Acquire(container->sub_80, key, &BSResource_REntryCache_NoOpFunctor);
    } else {
        item = BSResource_REntryCache_AcquireIfExist(container->sub_80, key);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, key)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_2(container->sub_80, key, &handleRef);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        BSResource_RHandleType_op_assign_2(slot, 0);
    return BSResource_EntryDBBase_RequestEntry(container, arg, item, slot, number, extra);
}
}   // namespace f4m_1407ae650

// @f4 0x1407ae740
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::Request   bsresourceentrydb.h:1020
namespace f4m_1407ae750 {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* BSResource_ID_ctor(Local* local);

void BSResource_EntryDBBase_Request(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void BSResource_EntryDBBase_Request_2(Object* object, void* source, void* context, bool flag, uint32_t value, uint64_t extra)
{
    Local local;
    BSResource_EntryDBBase_Request(object, source, BSResource_ID_ctor(&local), context, flag, value, extra);
}
}   // namespace f4m_1407ae750

// @f4 0x1407ae8a0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::RequestEntry   bsresourceentrydb.h:696
namespace f4m_1407ae8b0 {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_op_assign_2(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, key, &status, value);
    BSResource_RHandleType_op_assign_2(other, key);
    if (status == 1) {
        return BSResource_EntryDBBase_QueueToStreamer(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_1407ae8b0

// @f4 0x1407ae930
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:478
namespace f4m_1407ae940 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BtoStreaming {

enum { RequestCapacity = 512, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue;
extern StreamRequest* BSTIntrusiveRBTree_Search(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][48];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BGSBtoDB entry database forwards its load-priority merge to
// this streamer.
void BSResource_Streamer_Reschedule(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove(item);
            if (item->active()) {
                item->setPriority(toPriority);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > toPriority && priority <= fromPriority) {
                    entry->setPriority(toPriority);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList(queue, &discard.head);
}

} // namespace BtoStreaming
}   // namespace f4m_1407ae940

// @f4 0x1407aed20
// BSTObjectArena<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Reserve   bstobjectarena.h:72
namespace f4m_1407aed30 {
struct PointerPoolBlock {
    void* items[128];
    PointerPoolBlock* next;
};

struct PointerBlockPool {
    void* heap[2];
    PointerPoolBlock** tailLink;
    PointerPoolBlock* currentBlock;
    PointerPoolBlock* freeBlocks;
    void** cursor;
    PointerPoolBlock* firstBlock;
    int count;
};

extern void* BSTObjectArenaScrapAlloc_Allocate(PointerBlockPool* pool, unsigned long long size);

// src: reasoned name (hands out the next pointer slot, chaining a new 0x400-byte block when full)
void** PointerBlockPool_AllocateSlot(PointerBlockPool* pool)
{
    if (!pool->currentBlock || pool->cursor == pool->currentBlock->items + 128) {
        PointerPoolBlock* block = pool->freeBlocks;
        if (block)
            pool->freeBlocks = block->next;
        else
            block = static_cast<PointerPoolBlock*>(BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PointerPoolBlock)));
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->currentBlock = block;
        pool->cursor = block->items;
        if (!pool->firstBlock)
            pool->firstBlock = block;
    }
    ++pool->count;
    return pool->cursor++;
}
}   // namespace f4m_1407aed30

// @f4 0x1407aedb0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:325
namespace f4m_1407aedc0 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 BSResource_StreamerTraits_MaxKeyValue;

// key wrapper built from a request pointer
struct StreamRequestKey_1400f31f0
{
    StreamRequest_1400f31f0* pReq;

    StreamRequestKey_1400f31f0(StreamRequest_1400f31f0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1400f31f0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x14488];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&BSResource_StreamerTraits_MaxKeyValue);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::BSResource_Streamer_ScheduleRequest(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert(pRoot, apReq, pcurr);
}
}   // namespace f4m_1407aedc0

// @f4 0x1407aee40
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:311
namespace f4m_1407aee50 {
struct TreeNode_1407aee50 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_1407aee50* next;
};

struct NodePtr_1407aee50 {
    TreeNode_1407aee50* p;
    NodePtr_1407aee50(TreeNode_1407aee50* x) : p(x) {}
    NodePtr_1407aee50(const NodePtr_1407aee50& o) : p(o.p) {}
};

extern TreeNode_1407aee50 BSResource_StreamerTraits_MaxKeyValue;
extern "C" void BSTIntrusiveRBTree_Insert(void* tree, TreeNode_1407aee50* node, TreeNode_1407aee50** outInserted);

struct Owner_1407aee50 {
    uint8_t headerBlock[0x14488];
    void* treeRoot;
    TreeNode_1407aee50* minNode;
};

static inline bool KeyLess_1407aee50(const TreeNode_1407aee50* a, const TreeNode_1407aee50* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x14488)
void SpliceListToTree_1407aee50(Owner_1407aee50* owner, TreeNode_1407aee50** listHead) {
    TreeNode_1407aee50* node = *listHead;
    while (node != 0) {
        TreeNode_1407aee50* next = node->next;
        NodePtr_1407aee50 curMin = owner->minNode ? NodePtr_1407aee50(owner->minNode) : NodePtr_1407aee50(&BSResource_StreamerTraits_MaxKeyValue);
        if (KeyLess_1407aee50(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_1407aee50* inserted;
        BSTIntrusiveRBTree_Insert(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_1407aee50

// @f4 0x1407aef00
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::   bstintrusiverbtree.h:349
namespace f4m_1407aef10 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_1407aef10

// @f4 0x1407af030
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Search   bsresourceentrycache.h:814
namespace f4m_1407af040 {
struct HashKey_1407af040
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_1407af040** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_1407af040* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_1407af040** BSResource_REntryCache_Search(HashTable* table, const HashKey_1407af040* key, HashKey_1407af040* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_1407af040** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_1407af040** slot = &table->entries[index];
        HashKey_1407af040* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_1407af040

// @f4 0x1407af210
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:222
namespace f4m_1407af220 {
struct HashEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t key;
};

struct HashTable2048 {
    HashEntry* buckets[0x400];

    HashEntry* BSResource_Streamer_TableFind(uint64_t key);
};

HashEntry* HashTable2048::BSResource_Streamer_TableFind(uint64_t key) {
    const uint8_t* raw = reinterpret_cast<const uint8_t*>(this);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(raw + 0x144a0);
    uint32_t idx = static_cast<uint32_t>((key >> 4) & 0x3ff);
    HashEntry* result = 0;
    for (uint32_t probes = 0x400; remaining != 0 && probes != 0; --probes) {
        HashEntry* entry = buckets[idx];
        if (!entry) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<HashEntry* const*>(raw + 0x14498)) {
            if (entry->key == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }
        idx = (idx * 5 + 1) & 0x3ff;
    }
    return result;
}
}   // namespace f4m_1407af220

// @f4 0x1407af320
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,BSResource::DAP,64> >::TryAcq   bsresourceentrycache.h:156
namespace f4m_1407af330 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_1407af330 {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl(LockVal_1407af330* lockVal, uint32_t* spinCount) {
    LockVal_1407af330 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_1407af330 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_1407af330

// @f4 0x1407af410
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:352
namespace f4m_1407af420 {
struct StreamRequest;

// Streamer: storage layout of the streamer object; only the lowest scheduled
// request is referenced here.
struct Streamer {
    unsigned char pad[0x14490];
    StreamRequest* pLowest;  // src: PDB 1.10.155
};

StreamRequest* BSTIntrusiveRBTree_Iterate(StreamRequest* apReq);
void BSTIntrusiveRBTree_Remove(StreamRequest* apReq);

// BSResource::Streamer::UnscheduleRequest  src: PDB 1.10.155
// Drops a request from the scheduler, re-pointing the lowest entry to the
// next node when the removed one was it, then removes it from the tree.
void BSResource_Streamer_UnscheduleRequest(Streamer* this_, StreamRequest* apReq)
{
    if (apReq == this_->pLowest)
        this_->pLowest = BSTIntrusiveRBTree_Iterate(apReq);
    BSTIntrusiveRBTree_Remove(apReq);
}
}   // namespace f4m_1407af420

// @f4 0x1407af480
// BSResource::EntryDB<BGSBtoDB::DBTraits>::UserFlush   bsresourceentrydb.h:1377
namespace f4m_1407af490 {
// src: RTTI ?$EntryDB@UDBTraits@BGSBtoDB@@@BSResource, virtual function slot 5.
int BSResource_EntryDB_UserFlush() {
    return 0;
}
}   // namespace f4m_1407af490

// @f4 0x1407af490
// BSResource::EntryDB<BGSBtoDB::DBTraits>::WaitFor   bsresourceentrydb.h:1551
namespace f4m_1407af4a0 {
struct RefOwner;

bool BSResource_EntryDBBaseUtil_WaitForEntry(void* ref, bool flag, uint32_t type, void* owner);
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, void* ref, void* owner);

struct RefHolder
{
    void* ref;
};

struct Owner
{
    char pad[0x100];
    void* list;
};

int BSResource_EntryDB_WaitFor(Owner* owner, RefHolder* holder, bool flag, uint32_t type)
{
    int result = 1;
    void* ref = holder->ref;
    if (ref)
    {
        if (!BSResource_EntryDBBaseUtil_WaitForEntry(ref, flag, type, owner))
        {
            BSResource_EntryDBBase_ForceLoadEntry_2(&owner->list, ref, owner);
        }
        uint32_t v = *(uint32_t*)((uint8_t*)ref + 0xc) & 0x70000000;
        if (v == 0x30000000 || v == 0x40000000)
            result = 0;
    }
    return result;
}
}   // namespace f4m_1407af4a0

// @f4 0x142a67080
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a67090 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a67090

// @f4 0x142a67090
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a670a0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a670a0

// @f4 0x142a670a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits   bsresourcestreamer.h:162
namespace f4m_142a670b0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a670b0

// @f4 0x142a670b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >:   bsresourcestreamer.h:162
namespace f4m_142a670c0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a670c0

// @f4 0x142a670c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a670d0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a670d0

// @f4 0x142a670d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a670e0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a670e0

// @f4 0x142a670e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a670f0 {
void destroy_MaxKeyValue_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_142a670f0

// @f4 0x142a670f0
// BGSBtoDB::`dynamic initializer for 'BtoID''   bgsdistantobjectblock.cpp:520
namespace f4m_142a67100 {
extern unsigned char BtoID_f[];
void BSResource_ID_ctor(void*, const char*);

void BGSBtoDB_init_BtoID()
{
    BSResource_ID_ctor(BtoID_f, ".bto");
}
}   // namespace f4m_142a67100

// @f4 0x142a67110
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a67120 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a67120

// @f4 0x142bbe810
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbe820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbe820

// @f4 0x142bbe820
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::
namespace f4m_142bbe830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbe830

// @f4 0x142bbe830
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DB
namespace f4m_142bbe840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbe840

// @f4 0x142bbe840
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTrai
namespace f4m_142bbe850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbe850

// @f4 0x142bbe850
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbe860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbe860

// @f4 0x142bbe860
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbe870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbe870

// @f4 0x142bbe870
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbe880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bbe880
