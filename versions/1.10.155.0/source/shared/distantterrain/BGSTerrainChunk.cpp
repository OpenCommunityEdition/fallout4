#include "f4_common.h"
#include <intrin.h>
#include "BSNonReentrantSpinLock.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <Windows.h>
#include <emmintrin.h>
#include <limits.h>

// @f4 0x1407b86a0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1407b86b0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1407b86b0

// @f4 0x1407b86c0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1407b86d0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1407b86d0

// @f4 0x1407b8700
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1407b8710 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1407b8710

// @f4 0x1407b8710
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407b8720 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407b8720

// @f4 0x1407b8760
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407b8770 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407b8770

// @f4 0x1407b87d0
// BGSBtrDB::DBTraits::ArgsType::ArgsType   bgsterrainchunk.cpp:579
namespace f4m_1407b87e0 {
// The named object a source is for: slot 58 (vtable offset 0x1D0) gives its file name.
class B87E0Named {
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

// What the source points at: the named object at +0x08.
struct B87E0SourceData {
    void* unk00;          // 00
    B87E0Named* named;    // 08
};

// The source.
struct B87E0Source {
    B87E0SourceData* data;  // 00
};

// A pair of streams opened for a source: the source, two indices and the two streams.
struct B87E0Streams {
    B87E0Source* source;   // 00
    int32_t index1;        // 08
    int32_t index2;        // 0C
    void* first;           // 10
    void* second;          // 18
};

void BGSTerrainUtils_BuildDiffuseTextureFileName(char* buffer, uint32_t size, const char* name, uint16_t index1, int16_t index2, uint32_t unk);  // the first path
void BGSTerrainUtils_BuildNormalTextureFileName(char* buffer, uint32_t size, const char* name, uint16_t index1, int16_t index2, uint32_t unk);  // the second path
void BSTextureDB_Request(const char* path, void** stream, bool read, void* unk1, uint32_t mode, uint32_t unk2, bool unk3,
                   bool unk4, bool unk5);  // opens a stream

// src: reasoned name (opens a source's two streams; the real name is not known yet).
// Records the source and indices, then opens the stream for each of the source's two paths.
B87E0Streams* DBTraits_ArgsType_ctor(B87E0Streams* streams, B87E0Source* source, uint32_t unk, int16_t index1, int16_t index2)
{
    streams->source = source;
    streams->index1 = index1;
    streams->index2 = index2;
    streams->first = NULL;
    streams->second = NULL;
    B87E0Named* named = source->data->named;
    char path[0x104];
    BGSTerrainUtils_BuildDiffuseTextureFileName(path, sizeof(path), named->GetFileName(), index1, index2, unk);
    BSTextureDB_Request(path, &streams->first, true, NULL, 3, 0, false, true, false);
    BGSTerrainUtils_BuildNormalTextureFileName(path, sizeof(path), named->GetFileName(), index1, index2, unk);
    BSTextureDB_Request(path, &streams->second, true, NULL, 3, 0, false, false, false);
    return streams;
}
}   // namespace f4m_1407b87e0

// @f4 0x1407b8940
// BGSBtrDB::DBTraits::ArgsType::operator=   bgsterrainchunk.cpp:598
namespace f4m_1407b8950 {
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

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Arg1 k10;
	Member18_Arg1 k18;
};

struct Member10_Object
{
	char data[0x8];
};

struct Member18_Object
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
};

void BSResource_RHandleType_op_assign(void*, void*);

Object* DBTraits_ArgsType_op_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	BSResource_RHandleType_op_assign(&apThis->k10, &apArg1->k10);
	BSResource_RHandleType_op_assign(&apThis->k18, &apArg1->k18);
	return apThis;
}
}   // namespace f4m_1407b8950

// @f4 0x1407b8990
// BGSBtrDB::DBTraits::ArgsType::WaitForTextures   bgsterrainchunk.cpp:591
namespace f4m_1407b89a0 {
extern "C" void BSTextureDB_WaitFor(void* self, bool flag);
extern "C" char DAT_145a40030;

extern "C" void DBTraits_ArgsType_WaitForTextures(void* self)
{
    BSTextureDB_WaitFor(reinterpret_cast<uint8_t*>(self) + 0x10, true);
    BSTextureDB_WaitFor(reinterpret_cast<uint8_t*>(self) + 0x18, true);
    BSTextureDB_WaitFor(&DAT_145a40030, true);
}
}   // namespace f4m_1407b89a0

// @f4 0x1407b89d0
// BGSBtrDB::DBTraits::Create   bgsterrainchunk.cpp:695
namespace f4m_1407b89e0 {
// The module TLS index and the per-thread tag slot at .tls + 0x9c0.
extern unsigned tls_index;                    // _tls_index
extern "C" __declspec(thread) int etMemContextS;   // per-thread tag  // src: PDB 1.10.155

extern const unsigned char DAT_142c9bf88[];       // BSStream vftable
extern unsigned char DAT_1438cc980[];             // cbuffer
extern unsigned DAT_1438cce00;                    // uiinitFence
extern unsigned char DAT_145a40030[];             // NoiseTextureHandle  // src: PDB 1.10.155

// BSResourceNiBinaryStream::BSResourceNiBinaryStream  // src: PDB 1.10.155
void BSResourceNiBinaryStream_ctor(void* stream, void* arpStream, bool a3, bool a4);
// NiStream::NiStream  // src: PDB 1.10.155
void NiStream_ctor(void* obj);
// BSTextureDB::WaitFor  // src: PDB 1.10.155
void BSTextureDB_WaitFor(const void* handle, bool wait);
// BSStream::Load  // src: PDB 1.10.155
bool BSStream_Load(void* stream, const char* name, void* source);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* buffer, void* fence);
// MemoryManager::Allocate  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* pool, unsigned size, unsigned align, bool clear);
// BGSTerrainChunk::BGSTerrainChunk  // src: PDB 1.10.155
void* BGSTerrainChunk_ctor(void* chunk, void* node, void* stream, int cellX, int cellY);
// BGSTerrainManager::SetNeedsImmediateUpdate  // src: PDB 1.10.155
void BGSTerrainManager_SetNeedsImmediateUpdate(void* manager, const int* cellX, const int* cellY);
// BSTScatterTableBase::~BSTScatterTableBase  // src: PDB 1.10.155
void BSTScatterTableBase_dtor(void* map);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* pool, void* block, bool aligned);
// NiStream::~NiStream  // src: PDB 1.10.155
void NiStream_dtor(void* obj);
// BSResourceNiBinaryStream::~BSResourceNiBinaryStream  // src: PDB 1.10.155
void BSResourceNiBinaryStream_dtor(void* obj);

struct BGSTerrainNode;
struct BGSTerrainChunk;

namespace BSResource { struct Stream; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class U>
struct BSTSmartPointer
{
    T* pPtr;
};

// BGSBtrDB::DBTraits  // src: PC_PDB_2019 0x1407b89e0
struct BGSBtrDB
{
    struct DBTraits
    {
        // BGSBtrDB::DBTraits::ArgsType  // src: PDB 1.10.155
        struct ArgsType
        {
            BGSTerrainNode* pNode;   // 0x00
            int iCellX;              // 0x08
            int iCellY;              // 0x0C
            char Diffuse[8];         // 0x10
            char Normal[8];          // 0x18
        };                           // 0x20

        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream,
                           const char* apNameText,
                           const ArgsType& arArgs,
                           BGSTerrainChunk*& arResult);
    };
};

// BGSTerrainNode  // src: PDB 1.10.155
struct BGSTerrainNode
{
    void* pManager;          // 0x00
    char pad[0x40];
    short sBaseCellX;        // 0x48
    short sBaseCellY;        // 0x4A
};

// BGSTerrainChunk  // src: PDB 1.10.155
struct BGSTerrainChunk
{
    BGSTerrainNode* pNode;   // 0x00
    char pad[0x18];
    bool bDoneLoading;       // 0x20
    char pad2[7];
};                           // 0x28

// NiStream with its BSStream base subobject  // src: PDB 1.10.155
struct StreamObject
{
    const unsigned char* vftable;  // 0x000
    char pad[0x6F0];
    void* pObjectRefMap;           // 0x6F8
    void* spNodeRefObject;         // 0x700
};                                 // 0x708

// BSResourceNiBinaryStream  // src: PDB 1.10.155
struct BinaryStreamObject
{
    char data[0x38];
};

// BSStreamObjectRefMap  // src: PDB 1.10.155
struct ObjectRefMap
{
    char pad[8];
    char mPol;
};

// Reference-counted stream node; the second vtable slot is DeleteThis.  // src: PDB 1.10.155
struct NiRefObject
{
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;  // 0x08
};

// Saves the thread-local tag on entry; the caller restores it when done.
struct TagGuard
{
    int saved;
    TagGuard() : saved(etMemContextS) { etMemContextS = 0x52; }
};

// BGSBtrDB::DBTraits::Create  // src: PC_PDB_2019 0x1407b89e0
void BGSBtrDB::DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream,
                                const char* apNameText,
                                const ArgsType& arArgs,
                                BGSTerrainChunk*& arResult)
{
    TagGuard guard;

    BinaryStreamObject nibinaryStream;
    StreamObject kstream;
    BSResourceNiBinaryStream_ctor(&nibinaryStream, &arpStream, true, false);
    NiStream_ctor(&kstream);

    kstream.vftable = DAT_142c9bf88;
    kstream.spNodeRefObject = nullptr;
    kstream.pObjectRefMap = nullptr;

    BSTextureDB_WaitFor(&arArgs.Diffuse, true);
    BSTextureDB_WaitFor(&arArgs.Normal, true);
    BSTextureDB_WaitFor(DAT_145a40030, true);

    if (BSStream_Load(&kstream, apNameText, &nibinaryStream))
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x28, 0, false);
        BGSTerrainChunk* chunk = (BGSTerrainChunk*)mem;
        if (chunk != nullptr)
            chunk = (BGSTerrainChunk*)BGSTerrainChunk_ctor(chunk, arArgs.pNode, &kstream, arArgs.iCellX, arArgs.iCellY);
        arResult = chunk;

        BGSTerrainNode* node = chunk->pNode;
        chunk->bDoneLoading = true;

        int cellY = node->sBaseCellY;
        int cellX = node->sBaseCellX;
        BGSTerrainManager_SetNeedsImmediateUpdate(node->pManager, &cellX, &cellY);
    }

    void* pObjectRefMap = kstream.pObjectRefMap;
    kstream.vftable = DAT_142c9bf88;
    if (pObjectRefMap != nullptr)
    {
        BSTScatterTableBase_dtor(&((ObjectRefMap*)pObjectRefMap)->mPol);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pObjectRefMap, false);
    }
    NiRefObject* refObject = (NiRefObject*)kstream.spNodeRefObject;
    kstream.pObjectRefMap = nullptr;
    if (refObject != nullptr && _InterlockedDecrement(&refObject->m_uiRefCount) == 0)
        refObject->DeleteThis();

    NiStream_dtor(&kstream);
    BSResourceNiBinaryStream_dtor(&nibinaryStream);

    etMemContextS = guard.saved;
}
}   // namespace f4m_1407b89e0

// @f4 0x1407b8bd0
// BGSBtrDB::DBTraits::Destroy   bgsterrainchunk.cpp:716
namespace f4m_1407b8be0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BGSTerrainChunk_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BGSBtrDB_DBTraits_Destroy(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[0]);
    if (ptr != nullptr) {
        BGSTerrainChunk_dtor(ptr);
        HeapFree(ptr);
        self[0] = nullptr;
        return;
    }
    self[0] = nullptr;
}
}   // namespace f4m_1407b8be0

// @f4 0x1407b8c50
// BGSBtrDB::DBTraits::IsReleasable   bgsterrainchunk.cpp:723
namespace f4m_1407b8c60 {
// Always reports success.
bool BGSBtrDB_DBTraits_IsReleasable()
{
    return true;
}
}   // namespace f4m_1407b8c60

// @f4 0x1407b8c60
// BGSBtrDB::OutputCache   bgsterrainchunk.cpp:766
namespace f4m_1407b8c70 {
extern unsigned char DAT_145a40070[];
void BSResource_EntryQueue_Push(__int64, __int64);
void BSResource_REntryCache_ForEach(__int64, __int64);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(__int64);

void BGSBtrDB_OutputCache(__int64 a0, int a1)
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
    v1004 = (__int64)((__int64)(*(__int64*)DAT_145a40070));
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
            v1024_in1 = (__int64)((__int64)(*(__int64*)DAT_145a40070));
            v1029_in1 = (unsigned char)BSResource_EntryDBBaseUtil_ReleaseEntryAction((__int64)(v1023_in1));
            if (v1029_in1 != (unsigned char)0) {
                v1038_in1 = (unsigned int)(*(int*)((char*)(v1024_in1) + 82688));
                v1039_in1 = (__int64)(v1022_in1);
                v1040_in1 = (int)(v1038_in1 + (unsigned int)127);
                v1041_in1 = (unsigned int)(v1040_in1 & (unsigned int)127);
                t6_in1 = (__int64)(v1041_in1 << (int)1);
                v1042_in1 = (__int64)(v1041_in1 + t6_in1);
                v1043_in1 = (__int64)(v1042_in1 + (__int64)9952);
                t7_in1 = (__int64)(v1043_in1 << (int)3);
                v1044_in1 = (__int64)(v1024_in1 + t7_in1);
                BSResource_EntryQueue_Push((__int64)(v1044_in1), (__int64)(v1039_in1));
            }
        }
    }
    return;
}
}   // namespace f4m_1407b8c70

// @f4 0x1407b8d10
// BGSBtrDB::InitSDM   bgsterrainchunk.cpp:611
namespace f4m_1407b8d20 {
extern "C" void BSResource_GetLocationRoot(void* self, int32_t value);
extern "C" void* BSResource_EntryDB_ctor(void* self);
extern "C" void BSResource_RegisterDBForExtension(uint32_t value, void* ptr);

extern "C" void* DAT_145a40070;
extern "C" uint8_t DAT_145a40080;
extern "C" uint32_t DAT_145a40044;

extern "C" void BGSBtrDB_InitSDM()
{
    uint64_t local;
    BSResource_GetLocationRoot(&local, 0);
    void* ptr = DAT_145a40070;
    if (ptr == nullptr) {
        ptr = BSResource_EntryDB_ctor(&DAT_145a40080);
        DAT_145a40070 = ptr;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x100) = local;
    BSResource_RegisterDBForExtension(DAT_145a40044, DAT_145a40070);
}
}   // namespace f4m_1407b8d20

// @f4 0x1407b8d70
// BGSBtrDB::KillSDM   bgsterrainchunk.cpp:621
namespace f4m_1407b8d80 {
extern "C" void BSResource_UnregisterDBExtension(uint32_t a, void* b);
extern "C" void BSResource_EntryBucketQueue_Process(void* self, void* p);
extern "C" uint32_t DAT_145a40044;
extern "C" void* DAT_145a40070;

extern "C" void BGSBtrDB_KillSDM()
{
    uint8_t local[8];
    BSResource_UnregisterDBExtension(DAT_145a40044, local);
    void* obj = DAT_145a40070;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*)>(vtbl[1])(obj);
    void* base = DAT_145a40070;
    uint64_t count = 0x80;
    void* cur = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(base) + 0x100);
    void* end = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(cur) + 0x13600);
    do {
        BSResource_EntryBucketQueue_Process(end, &cur);
        --count;
    } while (count != 0);
    void* p = DAT_145a40070;
    if (p != nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vtbl2[0])(p, 0);
        DAT_145a40070 = nullptr;
    }
}
}   // namespace f4m_1407b8d80

// @f4 0x1407b8f80
// BGSBtrDB::Demand   bgsterrainchunk.cpp:660
namespace f4m_1407b8f90 {
// src: PC_PDB_2019 0x1407b8f90

struct Context_1407b8f90;

struct VTableObject_1407b8f90
{
    virtual void unk00() = 0;
    virtual void unk01() = 0;
    virtual void unk02() = 0;
    virtual void unk03() = 0;
    virtual void unk04() = 0;
    virtual void unk05() = 0;
    virtual void unk06() = 0;
    virtual void unk07() = 0;
    virtual void unk08() = 0;
    virtual void unk09() = 0;
    virtual void unk0a() = 0;
    virtual void unk0b() = 0;
    virtual void unk0c() = 0;
    virtual void unk0d() = 0;
    virtual void unk0e() = 0;
    virtual void unk0f() = 0;
    virtual void unk10() = 0;
    virtual void unk11() = 0;
    virtual void unk12() = 0;
    virtual void unk13() = 0;
    virtual void unk14() = 0;
    virtual void unk15() = 0;
    virtual void unk16() = 0;
    virtual void unk17() = 0;
    virtual void unk18() = 0;
    virtual void unk19() = 0;
    virtual void unk1a() = 0;
    virtual void unk1b() = 0;
    virtual void unk1c() = 0;
    virtual void unk1d() = 0;
    virtual void unk1e() = 0;
    virtual void unk1f() = 0;
    virtual void unk20() = 0;
    virtual void unk21() = 0;
    virtual void unk22() = 0;
    virtual void unk23() = 0;
    virtual void unk24() = 0;
    virtual void unk25() = 0;
    virtual void unk26() = 0;
    virtual void unk27() = 0;
    virtual void unk28() = 0;
    virtual void unk29() = 0;
    virtual void unk2a() = 0;
    virtual void unk2b() = 0;
    virtual void unk2c() = 0;
    virtual void unk2d() = 0;
    virtual void unk2e() = 0;
    virtual void unk2f() = 0;
    virtual void unk30() = 0;
    virtual void unk31() = 0;
    virtual void unk32() = 0;
    virtual void unk33() = 0;
    virtual void unk34() = 0;
    virtual void unk35() = 0;
    virtual void unk36() = 0;
    virtual void unk37() = 0;
    virtual void unk38() = 0;
    virtual void unk39() = 0;
    virtual void* obtain() = 0;
};

struct Holder_1407b8f90
{
    void* unk00;                         
    VTableObject_1407b8f90* target;      
};

struct Request_1407b8f90
{
    Holder_1407b8f90* holder;            
};

struct Global_1407b8f90
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
    uint64_t unk50;                      
    uint64_t unk58;                      
    uint64_t unk60;                      
    uint64_t unk68;                      
    uint64_t unk70;                      
    uint64_t unk78;                      
    uint64_t unk80;                      
    uint64_t unk88;                      
    uint64_t unk90;                      
    uint64_t unk98;                      
    uint64_t unka0;                      
    uint64_t unka8;                      
    uint64_t unkb0;                      
    uint64_t unkb8;                      
    uint64_t unkc0;                      
    uint64_t unkc8;                      
    uint64_t unkd0;                      
    uint64_t unkd8;                      
    uint64_t unke0;                      
    uint64_t unke8;                      
    uint64_t unkf0;                      
    uint64_t unkf8;                      
    void* table;                         
};

struct ParseState_1407b8f90
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    char buffer[0x104];                  
};

extern Global_1407b8f90* DAT_145a40070;

bool BSResource_IEntryDB_QCanRequestWait();
int32_t BGSBtrDB_Request(Context_1407b8f90* context, Request_1407b8f90* request, uint32_t flags, uint16_t arg4, uint16_t arg5);
int32_t BSResource_EntryDB_WaitFor(Global_1407b8f90* global, Context_1407b8f90* context, uint32_t zero, int32_t code);
void BGSTerrainUtils_BuildMeshFileName(char* buffer, uint32_t size, void* resource, uint16_t arg4, uint16_t arg5, uint32_t flags);
void* DBTraits_ArgsType_ctor(void* output, Request_1407b8f90* request, uint32_t flags, uint16_t arg4, uint16_t arg5);
void* BSResource_ID_ctor(void* output, const char* text);
int32_t BSResource_EntryDBBase_Demand(void* table, const char* text, void* parsed, Context_1407b8f90* context, bool flag, void* value);
void DBTraits_ArgsType_dtor(void* output);
void BSResource_RHandleType_op_assign_2(Context_1407b8f90* context, uint32_t zero);

struct BGSBtrDB
{
    static int32_t Demand(Context_1407b8f90* context, Request_1407b8f90* request,
                          uint32_t flags, uint16_t arg4, uint16_t arg5);
};

int32_t BGSBtrDB::Demand(Context_1407b8f90* context, Request_1407b8f90* request,
                        uint32_t flags, uint16_t arg4, uint16_t arg5)
{
    uint16_t a4 = arg4;
    uint32_t fl = flags;
    Request_1407b8f90* req = request;
    Context_1407b8f90* ctx = context;

    if (BSResource_IEntryDB_QCanRequestWait())
    {
        int32_t code = BGSBtrDB_Request(ctx, req, fl, a4, arg5);
        if (code == 6)
            return BSResource_EntryDB_WaitFor(DAT_145a40070, ctx, 0, code + 1);
        return code;
    }

    Holder_1407b8f90* holder = req->holder;
    VTableObject_1407b8f90* target = holder->target;
    void* resource = target->obtain();

    ParseState_1407b8f90 state;
    BGSTerrainUtils_BuildMeshFileName(state.buffer, 0x104, resource, a4, arg5, fl);
    Global_1407b8f90* global = DAT_145a40070;
    void* parsed = DBTraits_ArgsType_ctor(&state.unk10, req, fl, a4, arg5);
    void* key = BSResource_ID_ctor(&state, state.buffer + 5);
    int32_t result = BSResource_EntryDBBase_Demand(&global->table, state.buffer + 5, key, ctx, false, parsed);
    DBTraits_ArgsType_dtor(&state.unk10);
    if (result != 0)
        BSResource_RHandleType_op_assign_2(ctx, 0);
    return result;
}
}   // namespace f4m_1407b8f90

// @f4 0x1407b9360
// BGSTerrainChunk::~BGSTerrainChunk   bgsterrainchunk.cpp:122
namespace f4m_1407b9370 {
class BGSTerrainNode;     // src: PDB 1.10.155
class BSGeometry;         // src: PDB 1.10.155
class BSMultiBoundNode;   // src: PDB 1.10.155
class NiTexture;          // src: PDB 1.10.155

// src: PDB 1.10.155 (NiPointer<T>: the engine's reference-counting pointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;   // 0
};

class BSGeometry : public NiRefObject {};        // src: PDB 1.10.155
class BSMultiBoundNode : public NiRefObject {};  // src: PDB 1.10.155

namespace BSTextureDB
{
    struct DBTraits;   // src: PDB 1.10.155
}

namespace BSResource
{
    struct EntryBase   // src: PDB 1.10.155
    {
        unsigned char pad_0000[0x20];
    };

    class EntryDBBaseUtil   // src: PDB 1.10.155
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);   // 0x141b6e100
    };

    template <class Traits, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs;
    };

    template <class T, class Args>
    class Entry : public EntryBase
    {
    };

    template <class T>
    class EntryQueue   // src: PDB 1.10.155
    {
    public:
        void Push(T* apEntry);         // 0x1400f06c0

        BSNonReentrantSpinLock Lock;   // 0
        T* pHead;                      // 8
        T** ppTail;                    // 0x10
    };

    template <class T, unsigned int N>
    class EntryBucketQueue   // src: PDB 1.10.155
    {
    public:
        EntryQueue<T> Buckets[N];      // 0
        volatile unsigned int uiStep;  // 0x600
    };

    template <class Traits>
    class EntryDB   // src: PDB 1.10.155
    {
    public:
        typedef Entry<NiPointer<NiTexture>, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;

        unsigned char pad_00000[0x22700];
        EntryBucketQueue<EntryType, 64> ReleaseQueue;   // 0x22700
    };

    template <class T, class DB>
    class RHandleType   // src: PDB 1.10.155
    {
    public:
        T* pEntry;   // 0
    };
}

extern unsigned BGSTerrainChunk_iChunkCount;   // BGSTerrainChunk::iChunkCount (1.10.155 name)
extern BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;                        // texture database singleton
extern BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > DAT_145a40030;   // NoiseTextureHandle
extern BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > DAT_145a40038;   // DetailNormalTextureHandle

// src: PDB 1.10.155 (layout of BGSTerrainChunk)
class BGSTerrainChunk
{
public:
    ~BGSTerrainChunk();   // src: PC_PDB_2019 0x1407b9370

    BGSTerrainNode* pNode;                             // 0
    NiPointer<BSGeometry> spLandMesh;                  // 8
    NiPointer<BSMultiBoundNode> spWaterNode;           // 0x10
    NiPointer<BSMultiBoundNode> spNode;                // 0x18
    bool bDoneLoading;                                 // 0x20
    bool bAttached;                                    // 0x21
    bool bWaterAttached;                               // 0x22
    bool bPrepared;                                    // 0x23
};

// src: PDB 1.10.155 (BSResource::Entry<NiPointer<NiTexture>, ...>: one entry of the texture database)
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;

// Drops one reference on a scene object; the object deletes itself when the count reaches zero.
// src: reasoned
static void ReleaseObject(NiRefObject* apObject)
{
    if (apObject)
        apObject->DecRefCount();
}

BGSTerrainChunk::~BGSTerrainChunk()
{
    spNode = 0;
    spLandMesh = 0;
    spWaterNode = 0;

    if (--BGSTerrainChunk_iChunkCount == 0)
    {
        if (DAT_145a40030.pEntry)
        {
            TextureEntry* pEntry = DAT_145a40030.pEntry;
            BSResource::EntryDB<BSTextureDB::DBTraits>* pDB = DAT_1458d0800;
            DAT_145a40030.pEntry = 0;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
            {
                unsigned int uiIndex = pDB->ReleaseQueue.uiStep + 63;
                uiIndex &= 0x3F;
                pDB->ReleaseQueue.Buckets[uiIndex].Push(pEntry);
            }
        }
        if (DAT_145a40038.pEntry)
        {
            TextureEntry* pEntry = DAT_145a40038.pEntry;
            BSResource::EntryDB<BSTextureDB::DBTraits>* pDB = DAT_1458d0800;
            DAT_145a40038.pEntry = 0;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
            {
                unsigned int uiIndex = pDB->ReleaseQueue.uiStep + 63;
                uiIndex &= 0x3F;
                pDB->ReleaseQueue.Buckets[uiIndex].Push(pEntry);
            }
        }
    }

    bAttached = false;

    ReleaseObject(spNode.m_pObject);
    ReleaseObject(spWaterNode.m_pObject);
    ReleaseObject(spLandMesh.m_pObject);
}
}   // namespace f4m_1407b9370

// @f4 0x1407b9500
// BGSTerrainChunk::Attach   bgsterrainchunk.cpp:406
namespace f4m_1407b9510 {
extern __declspec(thread) uint32_t etMemContextS;
extern void* DAT_1458d0ab0;
extern void* BGSTerrainManager_spWaterNode;

struct AllocationContextScope_1407b9510
{
    uint32_t previous;

    void Enter(uint32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct Request_1407b9510
{
    float unk00;                       
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint32_t unk18;                    
};

struct Trans_1407b9510
{
    Trans_1407b9510& operator=(const Trans_1407b9510& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
    float x, y, z;
};

struct WaterNode_1407b9510;
struct BoundNode_1407b9510;
struct SegmentData_1407b9510;
struct SegmentSource_1407b9510;
struct WaterElement_1407b9510;

struct NodeInner_1407b9510
{
    uint64_t unk00;                    
    void* unk08;                       
};

struct TerrainNode_1407b9510
{
    NodeInner_1407b9510* unk00;        
    uint8_t unk08[0x38];               
    uint32_t unk40;                    
};

struct ManagerObject_1407b9510
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0(BoundNode_1407b9510* node, bool attach);
};

struct LandMesh_1407b9510
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0(void* node);
};

struct BoundNode_1407b9510
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8(WaterNode_1407b9510* node);

    uint8_t data08[0x58];
    Trans_1407b9510 kTrans;
};


struct SegmentSource_1407b9510
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual SegmentData_1407b9510* unk1d8();
};

struct WaterElement_1407b9510
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50();
    virtual void unk58();
    virtual void unk60();
    virtual SegmentSource_1407b9510* unk68();
};

struct WaterNode_1407b9510
{
    uint8_t unk00[0x60];               
    Trans_1407b9510 kTrans;
    uint8_t unk6c[0xbc];               
    WaterElement_1407b9510** unk128;   
    uint8_t unk130[4];                 
    uint16_t unk134;                   
};

inline void CopyTranslate(WaterNode_1407b9510* apDest, const BoundNode_1407b9510* apSource)
{
    apDest->kTrans = apSource->kTrans;
}


class BGSTerrainChunk
{
public:
    void Attach();

private:
    void Prepare();

public:
    TerrainNode_1407b9510* pNode;
    LandMesh_1407b9510* spLandMesh;
    WaterNode_1407b9510* spWaterNode;
    BoundNode_1407b9510* spNode;
    bool bDoneLoading;
    bool bAttached;
    bool bWaterAttached;
    bool bPrepared;
};

ManagerObject_1407b9510* BGSTerrainManager_GetLODLandRootForLevel(uint32_t index);
void NiAVObject_Update(void* object, Request_1407b9510* request);
void BSGeometrySegmentData_EnableAllSegments(SegmentData_1407b9510* data);
void TESWaterSystem_AddLODWater(void* waterSystem, void* object, void* worldSpace, void* node,
                   void* boundNode, bool flag);

// src: PC_PDB_2019 0x1407b9510
void BGSTerrainChunk::Attach()
{
    AllocationContextScope_1407b9510 scope;
    scope.Enter(0x52);

    if (bDoneLoading && !bAttached)
    {
        if (spNode)
        {
            ManagerObject_1407b9510* manager = BGSTerrainManager_GetLODLandRootForLevel((pNode->unk40 >> 21) & 0x3fc);
            manager->unk1d0(spNode, true);

            Prepare();

            Request_1407b9510 request;
            request.unk08 = 0;
            request.unk10 = 0;
            request.unk18 = 0;
            request.unk00 = 0.0f;
            if (spLandMesh)
                NiAVObject_Update(spLandMesh, &request);

            if (spWaterNode)
            {
                spNode->unk1e8(spWaterNode);
                CopyTranslate(spWaterNode, spNode);
                NiAVObject_Update(spWaterNode, &request);

                for (uint32_t slot = 0; slot < spWaterNode->unk134; ++slot)
                {
                    void* waterObject = spWaterNode->unk128[slot]->unk50();
                    SegmentSource_1407b9510* source = spWaterNode->unk128[slot]->unk68();
                    if (source)
                        BSGeometrySegmentData_EnableAllSegments(source->unk1d8());
                    TESWaterSystem_AddLODWater(DAT_1458d0ab0, waterObject, pNode->unk00->unk08,
                                  BGSTerrainManager_spWaterNode, spWaterNode, true);
                    NiAVObject_Update(BGSTerrainManager_spWaterNode, &request);
                }
                bWaterAttached = true;
            }

            ManagerObject_1407b9510* manager2 = BGSTerrainManager_GetLODLandRootForLevel(
                (pNode->unk40 >> 21) & 0x3fc);
            NiAVObject_Update(manager2, &request);
            bAttached = true;
        }
        spLandMesh->unk1a0(nullptr);
    }

    scope.Leave();
}
}   // namespace f4m_1407b9510

// @f4 0x1407b9730
// BGSTerrainChunk::OnLoadFinished   bgsterrainchunk.cpp:322
namespace f4m_1407b9740 {
extern "C" void BGSTerrainManager_SetNeedsImmediateUpdate(void* self, int* a, int* b);

struct FUN_1407b9740_Struct {
    void* unk00;
    uint8_t unk08[0x18];
    uint8_t unk20;
};

extern "C" void BGSTerrainChunk_OnLoadFinished(FUN_1407b9740_Struct* self)
{
    self->unk20 = 1;
    uint8_t* p = reinterpret_cast<uint8_t*>(self->unk00);
    int v30 = static_cast<int>(*reinterpret_cast<int16_t*>(p + 0x4A));
    int v38 = static_cast<int>(*reinterpret_cast<int16_t*>(p + 0x48));
    void* inner = *reinterpret_cast<void**>(p);
    BGSTerrainManager_SetNeedsImmediateUpdate(inner, &v38, &v30);
}
}   // namespace f4m_1407b9740

// @f4 0x1407b9770
// BGSTerrainChunk::Detach   bgsterrainchunk.cpp:352
namespace f4m_1407b9780 {
class BSGeometry;
class BSMultiBoundNode;
class NiAVObject;
class NiNode;

// src: RTTI. Only the slots this unit calls are named; the rest keep their vtable index.
class NiObject {
public:
    virtual ~NiObject();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual NiAVObject* VirtualFunction08();   // returns the object as the type water LOD removal takes
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void VirtualFunction58();
    virtual void VirtualFunction59();
    virtual void VirtualFunction60();
};

class NiAVObject : public NiObject {
};

// src: RTTI; DetachChild slot src: modding community
class NiNode : public NiAVObject {
public:
    virtual void DetachChild(NiAVObject* child);

    uint8_t unk08[0x128 - 0x08];
    NiAVObject** children;      // NiTObjectArray<NiPointer<NiAVObject>> data
    uint16_t childCapacity;
    uint16_t childFreeIndex;
    uint16_t childCount;
};

class BSMultiBoundNode : public NiNode {
};

// src: RTTI
class TESWaterSystem {
public:
    void RemoveLODWater(NiAVObject* water, NiNode* lodRoot, BSMultiBoundNode* waterNode);
};

// src: PC_PDB_2019 (class name)
class BGSTerrainNode {
public:
    // LOD level (bits 23-30) times 4: the cell size of this node's level (4, 8, 16 or 32).
    uint32_t GetLODCellSize() const { return (flags >> 21) & 0x3fc; }

    void* pManager;
    uint8_t unk08[0x40 - 0x08];
    uint32_t flags;
};

extern TESWaterSystem* DAT_1458d0ab0;   // TESWaterSystem::pinstanceS
extern NiNode* BGSTerrainManager_spWaterNode;
extern NiNode* BGSTerrainManager_spLODLandRoot;

NiNode* BGSTerrainManager_GetLODLandRootForLevel(uint32_t level);   // BGSTerrainManager::GetLODObjectRootForLevel

// Switches the thread's memory context; Restore puts the previous one back.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019
class BGSTerrainChunk {
public:
    void Detach();

    BGSTerrainNode* pNode;
    BSGeometry* spLandMesh;
    BSMultiBoundNode* spWaterNode;
    NiAVObject* spNode;
    bool bDoneLoading;
    bool bAttached;
    bool bWaterAttached;
    bool bPrepared;
};

// src: PC_PDB_2019 0x1407b9780
void BGSTerrainChunk::Detach()
{
    MemoryContextScope context(82);
    if ((spNode || spLandMesh) && pNode && pNode->pManager && BGSTerrainManager_spLODLandRoot) {
        BGSTerrainManager_GetLODLandRootForLevel(pNode->GetLODCellSize())->DetachChild(spNode);
    }
    if (spWaterNode && bWaterAttached) {
        for (uint32_t i = 0; i < spWaterNode->childCount; ++i) {
            NiAVObject* water = spWaterNode->children[i]->VirtualFunction08();
            DAT_1458d0ab0->RemoveLODWater(water, BGSTerrainManager_spWaterNode, spWaterNode);
        }
        bAttached = false;
        bWaterAttached = false;
    } else {
        bAttached = false;
    }
    context.Restore();
}
}   // namespace f4m_1407b9780

// @f4 0x1407b9890
// BGSTerrainChunk::GetTexture   bgsterrainchunk.cpp:376
namespace f4m_1407b98a0 {
struct TypeInfo;
extern TypeInfo BSLightingShaderProperty_ms_RTTI;
struct EntryData {
    void* field00; void* field08; void* field10; void* field18;
    void* field20; void* field28; void* field30; void* field38;
    void* field40; void* first; void* second;
};
struct Entry {
    virtual void Method0();
    virtual void Method1();
    virtual TypeInfo* GetType();
    void* field08; void* field10; void* field18; void* field20;
    void* field28; void* field30; void* field38; void* field40;
    void* field48; void* field50; EntryData* data;
};
struct Owner {
    void* field000;
    void* field008;
    void* field010;
    void* field018;
    void* field020;
    void* field028;
    void* field030;
    void* field038;
    void* field040;
    void* field048;
    void* field050;
    void* field058;
    void* field060;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0A0;
    void* field0A8;
    void* field0B0;
    void* field0B8;
    void* field0C0;
    void* field0C8;
    void* field0D0;
    void* field0D8;
    void* field0E0;
    void* field0E8;
    void* field0F0;
    void* field0F8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    Entry* entry;
};
struct Holder { void* field00; Owner* owner; };
void* BGSTerrainChunk_GetTexture(Holder* holder, int index)
{
    Owner* owner = holder->owner;
    if (owner) {
        Entry* entry = owner->entry;
        if (entry && entry->GetType() == &BSLightingShaderProperty_ms_RTTI) {
            if (index == 0)
                return entry->data->first;
            return entry->data->second;
        }
    }
    return 0;
}
}   // namespace f4m_1407b98a0

// @f4 0x1407b9900
// BGSTerrainChunk::UpdateMultiBoundVisibility   bgsterrainchunk.cpp:298
namespace f4m_1407b9910 {
// addr: 0x1407b9910
// src: PC_PDB_2019 0x1407b9910
// src: reasoned name

struct Entry_1407b9910;
struct Key_1407b9910
{
    void* pCull;
    void* pCamera;
};

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry_1407b9910* apEntry) throw();

struct Sub_1407b9910;

struct Item_1407b9910
{
    Sub_1407b9910* pSub;
};

struct ItemArray_1407b9910
{
    void BSResource_EntryBucketQueue_Process(Item_1407b9910* apItem) throw();
};

struct Find_1407b9910
{
    Key_1407b9910* pKey;
    Entry_1407b9910** ppResult;
};

struct Lock_1407b9910
{
    void BSResource_REntryCache_ForEach_2(Find_1407b9910* apFunctor) throw();
};


struct Queue_1407b9910
{
    void* pItems[3];
    void BSResource_EntryQueue_Push(Entry_1407b9910* apEntry) throw();
};

struct Sub_1407b9910
{
    uint8_t pad00[0x80];
    Lock_1407b9910 kLock;
    uint8_t pad01[0x13600 - 0x80 - sizeof(Lock_1407b9910)];
    ItemArray_1407b9910 kItems;
};

struct Db_1407b9910
{
    uint8_t pad00[0x13700];
    Queue_1407b9910 kQueues[128];
    volatile uint32_t uiIndex;
};

extern Db_1407b9910* DAT_145a40070;

void BGSTerrainChunk_UpdateMultiBoundVisibility(void* apFirst, void* apSecond)
{
    Key_1407b9910 kKey;
    kKey.pCull = apSecond;
    kKey.pCamera = apFirst;
    Item_1407b9910 kItem;
    Sub_1407b9910* pSub = (Sub_1407b9910*)(DAT_145a40070->pad00 + 0x100);
    kItem.pSub = pSub;
    for (uint32_t i = 0; i < 128; i++)
    {
        pSub->kItems.BSResource_EntryBucketQueue_Process(&kItem);
    }
    Entry_1407b9910* pEntry = 0;
    Find_1407b9910 kFind;
    kFind.pKey = &kKey;
    kFind.ppResult = &pEntry;
    ((Lock_1407b9910*)(DAT_145a40070->pad00 + 0x180))->BSResource_REntryCache_ForEach_2(&kFind);
    Entry_1407b9910* pFound = pEntry;
    if (pFound)
    {
        Db_1407b9910* pDB = DAT_145a40070;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pFound))
        {
            uint32_t uiPrev = pDB->uiIndex + 127;
            uint64_t uiSlot = uiPrev & 127;
            ((Queue_1407b9910*)&((void**)pDB)[uiSlot * 3 + 0x26e0])->BSResource_EntryQueue_Push(pFound);
        }
    }
}
}   // namespace f4m_1407b9910

// @f4 0x1407b99d0
// BGSTerrainChunk::AttachWater   bgsterrainchunk.cpp:312
namespace f4m_1407b99e0 {
extern unsigned char DAT_145a40070[];
void BSResource_EntryQueue_Push(__int64, __int64);
void BSResource_REntryCache_ForEach_3(__int64, __int64);
void BSResource_EntryBucketQueue_Process(__int64, __int64);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(__int64);

struct EntryQueue_1407b9ab0
{
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct DB_145a40070
{
    uint8_t pad0[0x13700];
    EntryQueue_1407b9ab0 maQueues[128];
    uint32_t field_14300;
};

void BGSTerrainChunk_AttachWater(bool abSet)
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

    v1003 = (__int64)((__int64)(*(__int64*)DAT_145a40070));
    bool flag = abSet;
    v1004 = (__int64)128;
    v1005 = (__int64)(v1003 + (__int64)256);
    v_lh2 = (__int64)(v1005);
    v1006 = (__int64)(v1005 + (__int64)79360);
    do {
        v1007 = (__int64)((__int64)&v_lh2);
        v1008 = (__int64)(v1006);
        BSResource_EntryBucketQueue_Process((__int64)(v1008), (__int64)(v1007));
        v1004 = (__int64)(v1004 - (__int64)1);
    } while (v1004 != (__int64)0);

    v1022 = (__int64)((__int64)(*(__int64*)DAT_145a40070));
    v1023 = (__int64)((__int64)&flag);
    v1024 = (__int64)((__int64)&lframe);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1023);
    v1025 = (__int64)((__int64)&v_lh1);
    v1026 = (__int64)(v1022 + (__int64)384);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1025);
    v_lh1 = (__int64)(v1004);
    BSResource_REntryCache_ForEach_3((__int64)(v1026), (__int64)(v1024));

    v1040 = (__int64)(v_lh1);
    if (v1040 != (__int64)0) {
        v1041 = (__int64)((__int64)(*(__int64*)DAT_145a40070));
        v1042 = (__int64)(v1040);
        v1047 = (unsigned char)BSResource_EntryDBBaseUtil_ReleaseEntryAction((__int64)(v1042));
        if (v1047 != (unsigned char)0) {
            DB_145a40070* pDB = (DB_145a40070*)v1041;
            v1057 = (__int64)(v1040);
            uint32_t uNext = pDB->field_14300 + 0x7f;
            uint32_t uSlot = uNext ^ (uNext & ~0x7fu);
            v1062 = (__int64)((__int64)&pDB->maQueues[uSlot]);
            BSResource_EntryQueue_Push((__int64)(v1062), (__int64)(v1057));
        }
    }
    return;
}
}   // namespace f4m_1407b99e0

// @f4 0x1407b9aa0
// BGSTerrainChunk::SetMapMode   bgsterrainchunk.cpp:535
namespace f4m_1407b9ab0 {
extern unsigned char DAT_145a40070[];
void BSResource_EntryQueue_Push(__int64, __int64);
void BSResource_REntryCache_ForEach_4(__int64, __int64);
void BSResource_EntryBucketQueue_Process(__int64, __int64);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(__int64);

struct EntryQueue_1407b9ab0
{
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct DB_145a40070
{
    uint8_t pad0[0x13700];
    EntryQueue_1407b9ab0 maQueues[128];
    uint32_t field_14300;
};

void BGSTerrainChunk_SetMapMode(bool abSet)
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

    v1003 = (__int64)((__int64)(*(__int64*)DAT_145a40070));
    bool flag = abSet;
    v1004 = (__int64)128;
    v1005 = (__int64)(v1003 + (__int64)256);
    v_lh2 = (__int64)(v1005);
    v1006 = (__int64)(v1005 + (__int64)79360);
    do {
        v1007 = (__int64)((__int64)&v_lh2);
        v1008 = (__int64)(v1006);
        BSResource_EntryBucketQueue_Process((__int64)(v1008), (__int64)(v1007));
        v1004 = (__int64)(v1004 - (__int64)1);
    } while (v1004 != (__int64)0);

    v1022 = (__int64)((__int64)(*(__int64*)DAT_145a40070));
    v1023 = (__int64)((__int64)&flag);
    v1024 = (__int64)((__int64)&lframe);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1023);
    v1025 = (__int64)((__int64)&v_lh1);
    v1026 = (__int64)(v1022 + (__int64)384);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1025);
    v_lh1 = (__int64)(v1004);
    BSResource_REntryCache_ForEach_4((__int64)(v1026), (__int64)(v1024));

    v1040 = (__int64)(v_lh1);
    if (v1040 != (__int64)0) {
        v1041 = (__int64)((__int64)(*(__int64*)DAT_145a40070));
        v1042 = (__int64)(v1040);
        v1047 = (unsigned char)BSResource_EntryDBBaseUtil_ReleaseEntryAction((__int64)(v1042));
        if (v1047 != (unsigned char)0) {
            DB_145a40070* pDB = (DB_145a40070*)v1041;
            v1057 = (__int64)(v1040);
            uint32_t uNext = pDB->field_14300 + 0x7f;
            uint32_t uSlot = uNext ^ (uNext & ~0x7fu);
            v1062 = (__int64)((__int64)&pDB->maQueues[uSlot]);
            BSResource_EntryQueue_Push((__int64)(v1062), (__int64)(v1057));
        }
    }
    return;
}
}   // namespace f4m_1407b9ab0

// @f4 0x1407b9b70
// BGSTerrainChunk::GetManagerChunkCount   bgsterrainchunk.cpp:775
namespace f4m_1407b9b80 {
struct BGSTerrainManager;
class BGSTerrainChunk;
struct EntryBase_1407b9b80;

struct TerrainCountResult_1407b9b80
{
    BGSTerrainManager* manager;
    uint32_t count;
};

struct TerrainCountContext_1407b9b80
{
    TerrainCountResult_1407b9b80* result;
    EntryBase_1407b9b80** entry;
};

struct QueueBucket
{
    void* slots[3];
};

struct TerrainManagerCache_1407b9b80
{
    uint8_t pad00[0x180];
    uint8_t lock[0x13580];
    QueueBucket Buckets[128];
    volatile unsigned int uiStep;
};

extern "C" void BSResource_EntryQueue_Push(void* bucket, void* entry);

extern TerrainManagerCache_1407b9b80* DAT_145a40070;

void BSResource_REntryCache_ForEach_5(void* lock, void* params);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase_1407b9b80* entry);

class BGSTerrainChunk
{
public:
    static unsigned int GetManagerChunkCount(BGSTerrainManager* apManager);
};

// src: PC_PDB_2019 0x1407b9b80
unsigned int BGSTerrainChunk::GetManagerChunkCount(BGSTerrainManager* apManager)
{
    TerrainCountResult_1407b9b80 result;
    result.manager = apManager;
    result.count = 0;

    EntryBase_1407b9b80* entry = 0;

    TerrainCountContext_1407b9b80 context;
    context.result = &result;
    context.entry = &entry;

    BSResource_REntryCache_ForEach_5(DAT_145a40070->lock, &context);

    EntryBase_1407b9b80* foundEntry = entry;
    if (foundEntry != 0)
    {
        TerrainManagerCache_1407b9b80* cache = DAT_145a40070;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(foundEntry))
        {
            unsigned int step = cache->uiStep + 127U;
            BSResource_EntryQueue_Push(&cache->Buckets[static_cast<size_t>(step) & 127U], foundEntry);
        }
    }

    return result.count;
}
}   // namespace f4m_1407b9b80

// @f4 0x1407b9c20
// BGSTerrainChunk::Hide   bgsterrainchunk.cpp:462
namespace f4m_1407b9c30 {
struct Obj_1407b9c30 {
    void* vtable;
    void* unk08;
    void* unk10;
};

extern "C" void BGSTerrainChunk_Hide(Obj_1407b9c30* self)
{
    void* p = self->unk08;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        reinterpret_cast<Fn>(vt[0x168 / 8])(p, true);
    }
    void* q = self->unk10;
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        reinterpret_cast<Fn>(vt[0x168 / 8])(q, true);
    }
}
}   // namespace f4m_1407b9c30

// @f4 0x1407b9c70
// BGSTerrainChunk::Show   bgsterrainchunk.cpp:468
namespace f4m_1407b9c80 {
struct Obj_1407b9c80 {
    void* vtable;
};

struct Self_1407b9c80 {
    uint64_t unk00;
    Obj_1407b9c80* ptr08;
    Obj_1407b9c80* ptr10;
};

extern "C" void BGSTerrainChunk_Show(Self_1407b9c80* self)
{
    Obj_1407b9c80* a = self->ptr08;
    if (a != nullptr) {
        void** vt = *reinterpret_cast<void***>(a);
        typedef void (*Fn)(Obj_1407b9c80*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[0x168 / 8]);
        fn(a, 0);
    }
    Obj_1407b9c80* b = self->ptr10;
    if (b != nullptr) {
        void** vt = *reinterpret_cast<void***>(b);
        typedef void (*Fn)(Obj_1407b9c80*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[0x168 / 8]);
        fn(b, 0);
    }
}
}   // namespace f4m_1407b9c80

// @f4 0x1407b9cc0
// BGSTerrainChunk::AllocateStaticData   bgsterrainchunk.cpp:147
namespace f4m_1407b9cd0 {
extern void* DAT_145a40030;
extern void* DAT_145a40038;

void* BGSTerrainUtils_GetLandNoiseTextureFileName();
void* BGSTerrainUtils_GetLandDetailNormalTextureFileName();
void BSTextureDB_Request(void*, void*, bool, int, int, int, uint8_t, uint8_t, bool);

void BGSTerrainChunk_AllocateStaticData()
{
    if (DAT_145a40030 == 0) {
        BSTextureDB_Request(BGSTerrainUtils_GetLandNoiseTextureFileName(), &DAT_145a40030, true, 0, 0, 0, 0, 0, true);
    }
    if (DAT_145a40038 == 0) {
        BSTextureDB_Request(BGSTerrainUtils_GetLandDetailNormalTextureFileName(), &DAT_145a40038, true, 0, 0, 0, 0, 0, true);
    }
}
}   // namespace f4m_1407b9cd0

// @f4 0x1407b9d50
// BGSTerrainChunk::DeallocateStaticData   bgsterrainchunk.cpp:168
namespace f4m_1407b9d60 {
class NiTexture;
template <class T> class NiPointer;
namespace BSTextureDB { struct DBTraits; }

namespace BSResource {
struct EntryBase;
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* entry);
};

template <class T, class Args> class Entry;
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };

template <class E> class EntryQueue {
public:
    void Push(E* entry);

private:
    long lock;
    E* head;
    E** tail;
};

typedef EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;

template <> class EntryDB<BSTextureDB::DBTraits> {
public:
    unsigned int GetReadQueue() const
    {
        return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x22d00);
    }

    EntryQueue<TextureEntry>* GetReleaseQueues()
    {
        return reinterpret_cast<EntryQueue<TextureEntry>*>(reinterpret_cast<char*>(this) + 0x22700);
    }
};
}

extern BSResource::TextureDB* DAT_1458d0800;

namespace BSResource {
template <class E, class DB> class RHandleType {
public:
    void Reset()
    {
        E* oldEntry = entry;
        if (oldEntry) {
            DB* database = DAT_1458d0800;
            entry = nullptr;
            if (EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<EntryBase*>(oldEntry))) {
                const unsigned int& previous = database->GetReadQueue() + 63;
                database->GetReleaseQueues()[previous % 64].Push(oldEntry);
            }
        }
    }

private:
    E* entry;
};
}

extern BSResource::RHandleType<BSResource::TextureEntry, BSResource::TextureDB> DAT_145a40030;
extern BSResource::RHandleType<BSResource::TextureEntry, BSResource::TextureDB> DAT_145a40038;

class BGSTerrainChunk {
public:
    static void DeallocateStaticData(bool abShutdown);
};

// src: PC_PDB_2019 0x1407b9d60
void BGSTerrainChunk::DeallocateStaticData(bool abShutdown)
{
    if (abShutdown) {
        DAT_145a40030.Reset();
        DAT_145a40038.Reset();
    }
}
}   // namespace f4m_1407b9d60

// @f4 0x1407ba290
// <lambda_b4b86094c34ffc7ea85f02a89f4a662f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407ba2a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_b4b86094_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ba2a0

// @f4 0x1407ba310
// <lambda_32e8b5a099af30ebaf62d7e6c580cc57>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407ba320 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_32e8b5a0_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ba320

// @f4 0x1407ba3a0
// <lambda_be9071b3c0b5e0e467447c252e883f35>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407ba3b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407ba3b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407ba3b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407ba3b0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1407ba3b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_be9071b3_op_call(void* context, Entry1407ba3b0** item)
{
    EntryManager1407ba3b0* manager = DAT_1438ccfd0;
    Entry1407ba3b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407ba3b0

// @f4 0x1407ba3f0
// <lambda_be9071b3c0b5e0e467447c252e883f35>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407ba400 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_be9071b3(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407ba400

// @f4 0x1407ba470
// <lambda_6b1579d79c33051e68349f59b65e9e94>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407ba480 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_6b1579d7_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407ba480

// @f4 0x1407ba490
// <lambda_6b1579d79c33051e68349f59b65e9e94>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407ba4a0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_6b1579d7(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407ba4a0

// @f4 0x1407ba5b0
// <lambda_b783657248920ec34e6d703dcd3e0bcc>::operator()   bsresourceentrydb.h:1160
namespace f4m_1407ba5c0 {
void BSResource_RHandleType_op_assign_2(void* apA, void* apB);
void BGSBtrDB_UpdateMultiBoundVisibilityFunctor_op_call(void* apA, void* apB, void* apC);

void lambda_b7836572_op_call(void** apThis, void* apA, void* apB)
{
	BSResource_RHandleType_op_assign_2(apThis[1], apB);
	BGSBtrDB_UpdateMultiBoundVisibilityFunctor_op_call(apThis[0], apA, apThis[1]);
}
}   // namespace f4m_1407ba5c0

// @f4 0x1407ba610
// <lambda_2c828c22acb49cb78ae1d3fa8efc2acd>::operator()   bsresourceentrydb.h:1160
namespace f4m_1407ba620 {
struct ObjectPair {
    void* field_0;
    void* field_8;
};

extern void BSResource_RHandleType_op_assign_2(void* object, void* value);
extern void* BGSBtrDB_AttachWaterFunctor_op_call(void* first, void* key, void* second);

void* lambda_2c828c22_op_call(ObjectPair* object, void* key, void* value) {
    BSResource_RHandleType_op_assign_2(object->field_8, value);
    return BGSBtrDB_AttachWaterFunctor_op_call(object->field_0, key, object->field_8);
}
}   // namespace f4m_1407ba620

// @f4 0x1407ba670
// <lambda_c5b4623bdff77d63c209f347b882f36c>::operator()   bsresourceentrydb.h:1160
namespace f4m_1407ba680 {
void BSResource_RHandleType_op_assign_2(void* first, void* second);

uint32_t lambda_c5b4623b_op_call(void* self, void* arg1, void* arg2)
{
    BSResource_RHandleType_op_assign_2(*(void**)((uint8_t*)self + 8), arg2);
    return 1;
}
}   // namespace f4m_1407ba680

// @f4 0x1407ba6b0
// <lambda_5daafa0c269cf1dee1c85033a2d45db1>::operator()   bsresourceentrydb.h:1160
namespace f4m_1407ba6c0 {
struct Database;
struct RecordSet;
struct RecordQuery;
struct RecordData;

// Pair of the database and the record set it fills.
struct RecordWriter
{
    Database* database;
    RecordSet* records;  // 0x08

    void lambda_5daafa0c_op_call(RecordQuery* query, RecordData* data);
};

void BSResource_RHandleType_op_assign_2(RecordSet* records, RecordData* data);
void BGSBtrDB_OutputModelInfoFunctor_op_call(Database* database, RecordQuery* query, RecordSet* records);

// Adds the data to the record set, then stores the set in the database for the query.
void RecordWriter::lambda_5daafa0c_op_call(RecordQuery* query, RecordData* data)
{
    BSResource_RHandleType_op_assign_2(records, data);
    BGSBtrDB_OutputModelInfoFunctor_op_call(database, query, records);
}
}   // namespace f4m_1407ba6c0

// @f4 0x1407ba710
// <lambda_e88427045c5b6017b460bd46447da1ff>::operator()   bsresourceentrydb.h:1160
namespace f4m_1407ba720 {
uint64_t BSResource_RHandleType_op_assign_2(uint64_t, uint64_t);

uint32_t lambda_e8842704_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    BSResource_RHandleType_op_assign_2(value1, arg3);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x20);
    if (!(value6 == 0)) {
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
        if (!(value7 == 0)) {
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value7);
            if (!(value9 != value8)) {
                *reinterpret_cast<uint32_t*>(value4 + 0x8) = (*reinterpret_cast<const uint32_t*>(value4 + 0x8) + 1);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1407ba720

// @f4 0x1407ba770
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire<void   bsresourceentrycache.h:415
namespace f4m_1407ba780 {
namespace BSResource {

struct FileID_1407ba780 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_1407ba780 : public FileID_1407ba780 {
    uint32_t uiDir;
};

struct Entry_1407ba780 {
    ID_1407ba780 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_1407ba780 {
    volatile long v;
    explicit VolInt_1407ba780(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1436d4fc4;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_1407ba780* BSResource_REntryCache_Create(void* self, const BSResource::ID_1407ba780& arID);
extern void BSResource_REntryCache_RemoveTombstones(void* self);
extern BSResource::Entry_1407ba780** BSResource_REntryCache_Search(void* self, const BSResource::ID_1407ba780& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor(void* entry, const BSResource::ID_1407ba780& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache_1407ba780 {
    volatile long lock;
    uint32_t pad04;
    Entry_1407ba780** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_1407ba780 expected(cur);
        VolInt_1407ba780 desired(cur + 1);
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
            VolInt_1407ba780 exp2(cur);
            VolInt_1407ba780 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_1407ba780 desired((long)0x80000000);
        VolInt_1407ba780 expected(1);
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
        VolInt_1407ba780 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_1407ba780** table, uint32_t cap, Entry_1407ba780* entry) {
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

    Entry_1407ba780* Acquire(const ID_1407ba780& arID, void (&arFunctor)(const Entry_1407ba780&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x1407ba780
Entry_1407ba780* REntryCache_1407ba780::Acquire(const ID_1407ba780& arID, void (&arFunctor)(const Entry_1407ba780&)) {
    Entry_1407ba780* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_1407ba780** ppSlot = BSResource_REntryCache_Search(this, arID, &DAT_1436d4fc4);
        if (ppSlot) {
            Entry_1407ba780* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_1407ba780*)&DAT_1436d4fc4);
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
            Entry_1407ba780** newTable = (Entry_1407ba780**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_1407ba780* e = pTable[i];
                if (e && e != (Entry_1407ba780*)&DAT_1436d4fc4) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_1407ba780* e = (Entry_1407ba780*)MemoryManager_Allocate(DAT_1438cc980, sizeof(Entry_1407ba780), 0, false);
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
}   // namespace f4m_1407ba780

// @f4 0x1407bab00
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire<<lam   bsresourceentrycache.h:415
namespace f4m_1407bab10 {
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

class BGSTerrainChunk;
namespace BGSBtrDB { struct DBTraits {}; }

namespace anon_1407bab10 {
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
    friend class anon_1407bab10::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    BGSTerrainChunk*,
    BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits_1407bab10;

extern "C" CacheTraits_1407bab10::TEntry DAT_1436d4fc4;

namespace anon_1407bab10 {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits_1407bab10::TEntry* apEntry) const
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

static __forceinline void InsertFresh(CacheTraits_1407bab10::TEntry** appTable, uint32_t auiTableSize, CacheTraits_1407bab10::TEntry* apEntry)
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

class CacheWrapper : public BSResource::REntryCache<CacheTraits_1407bab10> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x1407bab10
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

        TEntry** ppSlot = Search(arID, &DAT_1436d4fc4);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &DAT_1436d4fc4);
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
                if (pOld && pOld != &DAT_1436d4fc4) {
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

} // namespace anon_1407bab10
}   // namespace f4m_1407bab10

// @f4 0x1407baec0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::CachedForEach<BGSBtrDB::`anonymous namespace'::AttachWaterFunctor>   bsresourceentrydb.h:1156
namespace f4m_1407baed0 {
struct Resource;
struct ResourceKey;
struct ResourceIndex;
struct ResourceDatabase
{
    ResourceIndex* Index()
    {
        return reinterpret_cast<ResourceIndex*>(reinterpret_cast<char*>(this) + 0x80);
    }
};

struct ReleaseQueue
{
    uint32_t lock;
    Resource* head;
    Resource** tail;
};

struct ReleaseBuckets
{
    ReleaseQueue buckets[128];
    volatile uint32_t step;
};

struct ResourceManager
{
    ReleaseBuckets& Releases()
    {
        return *reinterpret_cast<ReleaseBuckets*>(reinterpret_cast<char*>(this) + 0x13700);
    }
};

struct Lookup
{
    const ResourceKey* key;
    Resource** result;
};

extern ResourceManager* DAT_145a40070;
void BSResource_REntryCache_ForEach_3(ResourceIndex* index, const Lookup* lookup);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Resource* resource);
void BSResource_EntryQueue_Push(ReleaseQueue* queue, Resource* resource);

void BSResource_EntryDBBase_CachedForEach(ResourceDatabase* database, const ResourceKey* key)
{
    Resource* result = 0;
    Lookup lookup = { key, &result };
    BSResource_REntryCache_ForEach_3(database->Index(), &lookup);
    Resource* resource = result;
    if (resource)
    {
        ResourceManager* manager = DAT_145a40070;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(resource))
        {
            ReleaseBuckets& releases = manager->Releases();
            uint32_t previousBucket = releases.step + 127;
            previousBucket &= 127;
            BSResource_EntryQueue_Push(&releases.buckets[previousBucket], resource);
        }
    }
}
}   // namespace f4m_1407baed0

// @f4 0x1407baf40
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::CachedForEach<`anonymous namespace'::CountTerrainChunkFunc>   bsresourceentrydb.h:1156
namespace f4m_1407baf50 {
// src: PC_PDB_2019 0x1407bb0d0

struct Resource;
struct ResourceKey;
struct ResourceIndex { uint32_t readerState; };
struct LookupRequest { const ResourceKey& key; Resource*& found; };
struct DeferredQueue { uint32_t lock; Resource* first; Resource** tail; };
struct ResourceManager {
    uint8_t managerData[0x13700];
    DeferredQueue deferred[128];
    volatile uint32_t currentQueue;
};
extern ResourceManager* DAT_145a40070;
void BSResource_REntryCache_ForEach_5(ResourceIndex* index, LookupRequest* request);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Resource* resource);
void BSResource_EntryQueue_Push(DeferredQueue* queue, Resource* resource);

struct ResourceCollection {
    uint8_t collectionData[0x80];
    ResourceIndex index;
    void BSResource_EntryDBBase_CachedForEach_2(const ResourceKey& key);
};

void ResourceCollection::BSResource_EntryDBBase_CachedForEach_2(const ResourceKey& key) {
    Resource* resource = 0;
    LookupRequest request = {key, resource};
    BSResource_REntryCache_ForEach_5(&index, &request);
    Resource* found = resource;
    if (found) {
        ResourceManager* manager = DAT_145a40070;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(found)) {
            uint32_t previousQueue = manager->currentQueue + 0x7f;
            previousQueue &= 0x7f;
            BSResource_EntryQueue_Push(&manager->deferred[previousQueue], found);
        }
    }
}
}   // namespace f4m_1407baf50

// @f4 0x1407bafc0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::CachedForEach<BGSBtrDB::OutputModelInfoFunctor>   bsresourceentrydb.h:1156
namespace f4m_1407bafd0 {
// src: PC_PDB_2019 0x1407bb0d0

struct Resource;
struct ResourceKey;
struct ResourceIndex { uint32_t readerState; };
struct LookupRequest { const ResourceKey& key; Resource*& found; };
struct DeferredQueue { uint32_t lock; Resource* first; Resource** tail; };
struct ResourceManager {
    uint8_t managerData[0x13700];
    DeferredQueue deferred[128];
    volatile uint32_t currentQueue;
};
extern ResourceManager* DAT_145a40070;
void BSResource_REntryCache_ForEach(ResourceIndex* index, LookupRequest* request);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Resource* resource);
void BSResource_EntryQueue_Push(DeferredQueue* queue, Resource* resource);

struct ResourceCollection {
    uint8_t collectionData[0x80];
    ResourceIndex index;
    void BSResource_EntryDBBase_CachedForEach_2(const ResourceKey& key);
};

void ResourceCollection::BSResource_EntryDBBase_CachedForEach_2(const ResourceKey& key) {
    Resource* resource = 0;
    LookupRequest request = {key, resource};
    BSResource_REntryCache_ForEach(&index, &request);
    Resource* found = resource;
    if (found) {
        ResourceManager* manager = DAT_145a40070;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(found)) {
            uint32_t previousQueue = manager->currentQueue + 0x7f;
            previousQueue &= 0x7f;
            BSResource_EntryQueue_Push(&manager->deferred[previousQueue], found);
        }
    }
}
}   // namespace f4m_1407bafd0

// @f4 0x1407bb040
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::CachedForEach<BGSBtrDB::`anonymous namespace'::SetMapModeFunctor>   bsresourceentrydb.h:1156
namespace f4m_1407bb050 {
// src: PC_PDB_2019 0x1407bb0d0

struct Resource;
struct ResourceKey;
struct ResourceIndex { uint32_t readerState; };
struct LookupRequest { const ResourceKey& key; Resource*& found; };
struct DeferredQueue { uint32_t lock; Resource* first; Resource** tail; };
struct ResourceManager {
    uint8_t managerData[0x13700];
    DeferredQueue deferred[128];
    volatile uint32_t currentQueue;
};
extern ResourceManager* DAT_145a40070;
void BSResource_REntryCache_ForEach_4(ResourceIndex* index, LookupRequest* request);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Resource* resource);
void BSResource_EntryQueue_Push(DeferredQueue* queue, Resource* resource);

struct ResourceCollection {
    uint8_t collectionData[0x80];
    ResourceIndex index;
    void BSResource_EntryDBBase_CachedForEach_3(const ResourceKey& key);
};

void ResourceCollection::BSResource_EntryDBBase_CachedForEach_3(const ResourceKey& key) {
    Resource* resource = 0;
    LookupRequest request = {key, resource};
    BSResource_REntryCache_ForEach_4(&index, &request);
    Resource* found = resource;
    if (found) {
        ResourceManager* manager = DAT_145a40070;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(found)) {
            uint32_t previousQueue = manager->currentQueue + 0x7f;
            previousQueue &= 0x7f;
            BSResource_EntryQueue_Push(&manager->deferred[previousQueue], found);
        }
    }
}
}   // namespace f4m_1407bb050

// @f4 0x1407bb0c0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::CachedForEach<BGSBtrDB::`anonymous namespace'::UpdateMultiBoundVisibilityFunctor>   bsresourceentrydb.h:1156
namespace f4m_1407bb0d0 {
// src: PC_PDB_2019 0x1407bb0d0

struct Resource;
struct ResourceKey;
struct ResourceIndex { uint32_t readerState; };
struct LookupRequest { const ResourceKey& key; Resource*& found; };
struct DeferredQueue { uint32_t lock; Resource* first; Resource** tail; };
struct ResourceManager {
    uint8_t managerData[0x13700];
    DeferredQueue deferred[128];
    volatile uint32_t currentQueue;
};
extern ResourceManager* DAT_145a40070;
void BSResource_REntryCache_ForEach_2(ResourceIndex* index, LookupRequest* request);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Resource* resource);
void BSResource_EntryQueue_Push(DeferredQueue* queue, Resource* resource);

struct ResourceCollection {
    uint8_t collectionData[0x80];
    ResourceIndex index;
    void BSResource_EntryDBBase_CachedForEach_2(const ResourceKey& key);
};

void ResourceCollection::BSResource_EntryDBBase_CachedForEach_2(const ResourceKey& key) {
    Resource* resource = 0;
    LookupRequest request = {key, resource};
    BSResource_REntryCache_ForEach_2(&index, &request);
    Resource* found = resource;
    if (found) {
        ResourceManager* manager = DAT_145a40070;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(found)) {
            uint32_t previousQueue = manager->currentQueue + 0x7f;
            previousQueue &= 0x7f;
            BSResource_EntryQueue_Push(&manager->deferred[previousQueue], found);
        }
    }
}
}   // namespace f4m_1407bb0d0

// @f4 0x1407bb140
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEach<<lam   bsresourceentrycache.h:388
namespace f4m_1407bb150 {
struct _1407bb150_VolInt {
    volatile long v;
    _1407bb150_VolInt() {}
    explicit _1407bb150_VolInt(long x) : v(x) {}
};

static __forceinline long _1407bb150_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407bb150_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl(_1407bb150_Lock* self, void* arg);
}


struct _1407bb150_Lock {
    _1407bb150_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407bb150_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407bb150_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407bb150(void* arg);
};


void _1407bb150_Lock::WithReadLock_1407bb150(void* arg) {
    LockRead();
    BSResource_REntryCache_ForEachImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407bb150

// @f4 0x1407bb1f0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEach<<lam   bsresourceentrycache.h:388
namespace f4m_1407bb200 {
struct _1407bb200_VolInt {
    volatile long v;
    _1407bb200_VolInt() {}
    explicit _1407bb200_VolInt(long x) : v(x) {}
};

static __forceinline long _1407bb200_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407bb200_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_2(_1407bb200_Lock* self, void* arg);
}


struct _1407bb200_Lock {
    _1407bb200_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407bb200_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407bb200_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407bb200(void* arg);
};


void _1407bb200_Lock::WithReadLock_1407bb200(void* arg) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_2(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407bb200

// @f4 0x1407bb2a0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEach<<lam   bsresourceentrycache.h:388
namespace f4m_1407bb2b0 {
struct _1407bb2b0_VolInt {
    volatile long v;
    _1407bb2b0_VolInt() {}
    explicit _1407bb2b0_VolInt(long x) : v(x) {}
};

static __forceinline long _1407bb2b0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407bb2b0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_3(_1407bb2b0_Lock* self, void* arg);
}


struct _1407bb2b0_Lock {
    _1407bb2b0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407bb2b0_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407bb2b0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407bb2b0(void* arg);
};


void _1407bb2b0_Lock::WithReadLock_1407bb2b0(void* arg) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_3(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407bb2b0

// @f4 0x1407bb350
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEach<<lam   bsresourceentrycache.h:388
namespace f4m_1407bb360 {
struct _1407bb360_VolInt {
    volatile long v;
    _1407bb360_VolInt() {}
    explicit _1407bb360_VolInt(long x) : v(x) {}
};

static __forceinline long _1407bb360_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407bb360_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_4(_1407bb360_Lock* self, void* arg);
}


struct _1407bb360_Lock {
    _1407bb360_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407bb360_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407bb360_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407bb360(void* arg);
};


void _1407bb360_Lock::WithReadLock_1407bb360(void* arg) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_4(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407bb360

// @f4 0x1407bb400
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEach<<lam   bsresourceentrycache.h:388
namespace f4m_1407bb410 {
struct _1407bb410_VolInt {
    volatile long v;
    _1407bb410_VolInt() {}
    explicit _1407bb410_VolInt(long x) : v(x) {}
};

static __forceinline long _1407bb410_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407bb410_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_5(_1407bb410_Lock* self, void* arg);
}


struct _1407bb410_Lock {
    _1407bb410_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407bb410_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407bb410_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407bb410(void* arg);
};


void _1407bb410_Lock::WithReadLock_1407bb410(void* arg) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_5(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407bb410

// @f4 0x1407bb4b0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEachImpl<   bsresourceentrycache.h:218
namespace f4m_1407bb7a0 {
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

inline long AtomicCompareExchange_1407bb7a0(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1407bb7a0(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1407bb7a0(&object->flags, flags + 1, flags);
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
uint32_t BGSBtrDB_UpdateMultiBoundVisibilityFunctor_op_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4fc4;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_1407bb7a0(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4fc4 && TryAcquire_1407bb7a0(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_op_assign_2(context->extra, current);
            result = BGSBtrDB_UpdateMultiBoundVisibilityFunctor_op_call(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_1407bb7a0

// @f4 0x1407bb5a0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEachImpl<   bsresourceentrycache.h:218
namespace f4m_1407bb5c0 {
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

inline long AtomicCompareExchange_1407bb5c0(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1407bb5c0(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1407bb5c0(&object->flags, flags + 1, flags);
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
uint32_t BGSBtrDB_AttachWaterFunctor_op_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4fc4;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_1407bb5c0(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4fc4 && TryAcquire_1407bb5c0(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_op_assign_2(context->extra, current);
            result = BGSBtrDB_AttachWaterFunctor_op_call(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_1407bb5c0

// @f4 0x1407bb690
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEachImpl<   bsresourceentrycache.h:218
namespace f4m_1407bb6b0 {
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

inline long AtomicCompareExchange_1407bb6b0(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1407bb6b0(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1407bb6b0(&object->flags, flags + 1, flags);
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
uint32_t BGSBtrDB_OutputModelInfoFunctor_op_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4fc4;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_1407bb6b0(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4fc4 && TryAcquire_1407bb6b0(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_op_assign_2(context->extra, current);
            result = BGSBtrDB_OutputModelInfoFunctor_op_call(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_1407bb6b0

// @f4 0x1407bb780
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEachImpl<   bsresourceentrycache.h:218
namespace f4m_1407bb890 {
struct StreamedResource1407bb890 {
    char pad00[0xc];
    volatile uint32_t stateFlags;
};

struct ResourceSlotTable1407bb890 {
    void* unk00;
    StreamedResource1407bb890** slots;
    uint32_t slotCount;

    void CopyLoadedResources_1407bb890(ResourceSlotTable1407bb890* target);
};

inline uint32_t AtomicCompareExchange1407bb890(volatile uint32_t* dest, volatile uint32_t exchange, volatile uint32_t comparand)
{
    return _InterlockedCompareExchange((long*)dest, exchange, comparand);
}

extern StreamedResource1407bb890 DAT_1436d4fc4;
extern void BSResource_RHandleType_op_assign_2(StreamedResource1407bb890** dest, StreamedResource1407bb890* resource);

// src: reasoned name
void ResourceSlotTable1407bb890::CopyLoadedResources_1407bb890(ResourceSlotTable1407bb890* target)
{
    for (uint32_t i = 0; i < slotCount; ++i) {
        StreamedResource1407bb890* resource = slots[i];
        if (resource && resource != &DAT_1436d4fc4) {
            StreamedResource1407bb890* acquired = 0;
            uint32_t flags = resource->stateFlags;
            uint32_t state = flags & 0x70000000;
            while (state == 0x30000000 || state == 0x40000000) {
                uint32_t prev = AtomicCompareExchange1407bb890(&resource->stateFlags, flags + 1, flags);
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
}   // namespace f4m_1407bb890

// @f4 0x1407bb850
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEachImpl<   bsresourceentrycache.h:218
namespace f4m_1407bb4c0 {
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

struct KeyedObject {
    void* key;
};

struct KeyedObjectHolder {
    KeyedObject* object;
};

struct VisitSource {
    uint8_t unknown00[0x20];
    KeyedObjectHolder* holder;
};

struct VisitExtra {
    VisitSource* source;
};

struct KeyCounter {
    void* key;
    uint32_t count;
};

struct CountingVisitContext {
    KeyCounter* counter;
    VisitExtra* extra;
};

inline long AtomicCompareExchange_1407bb4c0(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1407bb4c0(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1407bb4c0(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_op_assign_2(VisitExtra* extra, StatefulObject* object);
extern StatefulObject DAT_1436d4fc4;

// src: reasoned name (acquires each loaded element, visits it, and counts the visits whose source object has the counter's key)
void CountAcquiredStatefulObjects_1407bb4c0(StatefulObjectArray* objects, CountingVisitContext* context)
{
    for (uint32_t i = 0; i < objects->size; ++i) {
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4fc4 && TryAcquire_1407bb4c0(object)) {
            BSResource_RHandleType_op_assign_2(context->extra, objects->data[i]);
            KeyCounter* counter = context->counter;
            KeyedObjectHolder* holder = context->extra->source->holder;
            if (holder && holder->object && holder->object->key == counter->key)
                ++counter->count;
        }
    }
}
}   // namespace f4m_1407bb4c0

// @f4 0x1407bb950
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>   bstintrusiverbtree.h:45
namespace f4m_1407bb960 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28_1407bb960(const uintptr_t* node) {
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
}   // namespace f4m_1407bb960

// @f4 0x1407bb9c0
// BSResource::EntryBucketQueue<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,128>::Process<<lambda_ae42f537d18032ddcb   bsresourceentryqueue.h:275
namespace f4m_1407bb9d0 {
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
}   // namespace f4m_1407bb9d0

// @f4 0x1407bbab0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>   bstintrusiverbtree.h:547
namespace f4m_1407bbac0 {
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
}   // namespace f4m_1407bbac0

// @f4 0x1407bbbf0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>   bstintrusiverbtree.h:547
namespace f4m_1407bbc00 {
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
}   // namespace f4m_1407bbc00

// @f4 0x1407bbd30
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>   bstintrusiverbtree.h:491
namespace f4m_1407bbd40 {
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
}   // namespace f4m_1407bbd40

// @f4 0x1407bbe80
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>   bstintrusiverbtree.h:491
namespace f4m_1407bbe90 {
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
}   // namespace f4m_1407bbe90

// @f4 0x1407bbfd0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>   bstintrusiverbtree.h:436
namespace f4m_1407bbfe0 {
struct TaggedTreeNode1407bbfe0 {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode1407bbfe0* left;
    TaggedTreeNode1407bbfe0* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft_1407bbfe0(TaggedTreeNode1407bbfe0*& root, TaggedTreeNode1407bbfe0* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode1407bbfe0* pivot = node->right;
    TaggedTreeNode1407bbfe0* parent = reinterpret_cast<TaggedTreeNode1407bbfe0*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode1407bbfe0* middle = pivot->left;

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
}   // namespace f4m_1407bbfe0

// @f4 0x1407bc040
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>   bstintrusiverbtree.h:436
namespace f4m_1407bc050 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28_1407bc050(uintptr_t* root, uintptr_t* node) {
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
}   // namespace f4m_1407bc050

// @f4 0x1407bc0b0
// BSResource::StreamRequestGetStreamKey<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs> >   bsresourcestreamer.h:24
namespace f4m_1407bc0c0 {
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
}   // namespace f4m_1407bc0c0

// @f4 0x1407bc0d0
// std::move<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,BSResour   type_traits:1790
namespace f4m_1407bc0e0 {
// Returns the object it was handed unchanged.
void* std_move(void* object)
{
    return object;
}
}   // namespace f4m_1407bc0e0

// @f4 0x1407bc0e0
// BSTObjectArena<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::BSTObjectArena<BSReso   bstobjectarena.h:145
namespace f4m_1407bc0f0 {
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
}   // namespace f4m_1407bc0f0

// @f4 0x1407bc190
// BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits   bsresourceentry.h:140
namespace f4m_1407bc1a0 {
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
}   // namespace f4m_1407bc1a0

// @f4 0x1407bc1f0
// BSResource::EntryDB<BGSBtrDB::DBTraits>::EntryDB<BGSBtrDB::DBTraits>   bsresourceentrydb.h:1385
namespace f4m_1407bc200 {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor(void* p);
extern "C" uint8_t DAT_142d019f8[];

struct _1407bc200_Derived;
extern "C" _1407bc200_Derived* DAT_145a40070;

struct _1407bc200_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _1407bc200_Base0() { BSResource_IEntryDB_ctor(this); }
};

struct _1407bc200_Base1 {
    uint8_t pad[0x14280];
    _1407bc200_Base1() { BSResource_EntryDBBase_ctor(this); }
};

struct _1407bc200_Base2 {
    uint64_t val;
};

struct _1407bc200_Derived : public _1407bc200_Base0, public _1407bc200_Base1, public _1407bc200_Base2 {
    // src: reasoned name
    _1407bc200_Derived();
};

_1407bc200_Derived::_1407bc200_Derived() {
    _1407bc200_Base2* b = (_1407bc200_Base2*)((char*)this + 0x14380);
    DAT_145a40070 = b ? (_1407bc200_Derived*)((char*)b - 0x14380) : 0;
    vtbl = DAT_142d019f8;
}
}   // namespace f4m_1407bc200

// @f4 0x1407bc260
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB:   bsresourceentrydb.h:486
namespace f4m_1407bc270 {
extern "C" {
void* BSResource_DAP_Allocate(uint64_t size);
void* memset_f(void* dst, int val, uint64_t size);
void BSResource_Streamer_ctor(void* streamer);
}

namespace BSResource {

struct VolInt_1407bc270 {
    volatile uint32_t v;
    explicit VolInt_1407bc270(uint32_t x) : v(x) {}
};

struct Queue_1407bc270 {
    uint32_t uiLock;
    uint32_t pad04;
    void* pHead;
    void** ppTail;
    Queue_1407bc270() : uiLock(0), pHead(0), ppTail(&pHead) {}
};

struct REntryCache_1407bc270 {
    VolInt_1407bc270 kLock;
    uint32_t pad04;
    void* ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiMinCap;
    uint32_t uiMaxLoad;

    REntryCache_1407bc270() : kLock(VolInt_1407bc270(0).v) {
        void* tbl = BSResource_DAP_Allocate(0x200);
        ppTable = tbl;
        uiCapacity = 0x40;
        uiTombstones = 0;
        uiCount = 0;
        uiMinCap = 0x10;
        uiMaxLoad = 0;
        memset_f(tbl, 0, 0x200);
    }
};

struct Streamer_1407bc270 {
    uint8_t raw[0x13500];
    Streamer_1407bc270() { BSResource_Streamer_ctor(this); }
};

struct EntryDBBase_1407bc270 {
    void* p0;
    uint32_t ui8;
    uint8_t bC;
    uint8_t pad0d[0x73];
    REntryCache_1407bc270 kCache;
    uint8_t padA8[0x58];
    Streamer_1407bc270 kStreamer;
    Queue_1407bc270 aQueues[128];
    uint32_t uiCur;

    EntryDBBase_1407bc270();
};

// Initializes the resource entry database, hash table, streamer, and release queues.
// src: PC_PDB_2019 0x1407bc270
EntryDBBase_1407bc270::EntryDBBase_1407bc270()
    : p0(0), ui8(8), bC(0), uiCur(0)
{
}

} // namespace BSResource
}   // namespace f4m_1407bc270

// @f4 0x1407bc360
// BSTLocklessQueue::ObjMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBT
namespace f4m_1407bc370 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1407bc370

// @f4 0x1407bc380
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BS   bstlocklessqueue.h:386
namespace f4m_1407bc390 {
struct _1407bc390_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _1407bc390_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _1407bc390_Ring {
    void* buf[1024];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _1407bc390_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(_1407bc390_Ring* r, _1407bc390_Entry* e);

struct LockFreeEntryMap_1407bc390 {
    _1407bc390_Entry entries[512];
    _1407bc390_Ring ring1;
    _1407bc390_Ring ring2;

    LockFreeEntryMap_1407bc390();
};

// Initializes the lock-free entry map and enqueues all 512 free entries.
// src: reasoned name
LockFreeEntryMap_1407bc390::LockFreeEntryMap_1407bc390() {
    for (int i = 0; i < 512; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add(&ring2, &entries[i]);
    }
}
}   // namespace f4m_1407bc390

// @f4 0x1407bc560
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBT   bstlocklessqueue.h:193
namespace f4m_1407bc570 {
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
}   // namespace f4m_1407bc570

// @f4 0x1407bc5a0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::REntryCache<   bsresourceentrycache.h:341
namespace f4m_1407bc5b0 {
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
struct SlotTable1407bc5b0 {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable1407bc5b0();
};

SlotTable1407bc5b0::SlotTable1407bc5b0()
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
}   // namespace f4m_1407bc5b0

// @f4 0x1407bc620
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSB   bsresourcestreamer.h:441
namespace f4m_1407bc630 {
class BGSTerrainChunk;class BGSTerrainNode;class NiTexture;
template<class T> class NiPointer;
class BSFixedString {public: BSFixedString();const char* data;};
namespace BSResource {
template<class Traits> class EntryDB;
template<class Traits,class DB> struct EntryDBTraits {struct CArgs {typename Traits::ArgsType UserArgs;BSFixedString NameText;};};
template<class Data,class Args> class Entry;
template<class EntryType,class DB> class RHandleType {public: RHandleType():pEntry(0){} EntryType* pEntry;};
}
namespace BSTextureDB {struct DBTraits;}
namespace BGSBtrDB {
struct DBTraits {
    struct ArgsType {
        ArgsType():pNode(0),iCellX(0),iCellY(0){}
        BGSTerrainNode* pNode;
        int iCellX,iCellY;
        BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits> > Diffuse,Normal;
    };
};
}
class LockFreeEntryMap_1407bc390 {public: LockFreeEntryMap_1407bc390();unsigned char queueState[0xc400];};
class BSNonReentrantSpinLock {public: BSNonReentrantSpinLock():uiLock(0){} unsigned int uiLock;};
extern unsigned int DAT_143749474;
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
    typedef EntryDBTraits<BGSBtrDB::DBTraits,EntryDB<BGSBtrDB::DBTraits> >::CArgs Args;
    Streamer();
    StreamRequest* pTableA[1024];
    LockFreeEntryMap_1407bc390 Queue;
    Args CArgsA[Capacity];
    BSNonReentrantSpinLock SchedProtect;
    StreamRequest RescheduleSearchRequest;
    BSTAtomicValue<unsigned int> IDGen;
    StreamRequest* pRoot;StreamRequest* pLowest;StreamRequest* pTombstone;
    unsigned int TableActive;
};
// src: PC_PDB_2019 0x1407bc630
template<> Streamer<RHandleType<Entry<BGSTerrainChunk*,EntryDBTraits<BGSBtrDB::DBTraits,EntryDB<BGSBtrDB::DBTraits> >::CArgs>,EntryDB<BGSBtrDB::DBTraits> >,512>::Streamer() {
    pRoot=0;
    pTombstone=reinterpret_cast<StreamRequest*>(&DAT_143749474);
    pLowest=0;
    TableActive=0;
    RescheduleSearchRequest.KeyHigh=0;
    RescheduleSearchRequest.KeyLow=0;
    memset(pTableA,0,sizeof(pTableA));
}
}
}   // namespace f4m_1407bc630

// @f4 0x1407bc740
// BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:436
namespace f4m_1407bc750 {
// Copies a record from the source into the destination, detaching the source's
// two owned pointers as it goes.

extern "C" void* BSFixedString_ctor(void* destination, const void* source);

struct SourceRecord {
    void* first;         // +0x00
    uint32_t field08;    // +0x08
    uint32_t field0C;    // +0x0c
    void* ownedA;        // +0x10  transferred and cleared in the source
    void* ownedB;        // +0x18  transferred and cleared in the source
};

struct TargetRecord {
    void* first;         // +0x00
    uint32_t field08;    // +0x08
    uint32_t field0C;    // +0x0c
    void* ownedA;        // +0x10
    void* ownedB;        // +0x18
    void* handle;        // +0x20  filled by the handle-copy call
};

TargetRecord* EntryDBTraits_CArgs_ctor(TargetRecord* self, const void* sourceHandle, SourceRecord* src)
{
    self->first = src->first;
    self->field08 = src->field08;
    self->field0C = src->field0C;

    void* a = src->ownedA;
    src->ownedA = nullptr;
    self->ownedA = a;

    void* b = src->ownedB;
    src->ownedB = nullptr;
    self->ownedB = b;

    BSFixedString_ctor(&self->handle, sourceHandle);
    return self;
}
}   // namespace f4m_1407bc750

// @f4 0x1407bc790
// BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:440
namespace f4m_1407bc7a0 {
// BSFixedString copy construction.  // src: PDB 1.10.155
void BSFixedString_ctor(BSFixedString* dst, const BSFixedString* src);

// Query arguments for a terrain chunk entry.
struct CArgs
{
    void* pNode;        // BGSTerrainNode*
    int iCellX;
    int iCellY;
    void* Diffuse;      // texture entry handle
    void* Normal;       // texture entry handle
    BSFixedString NameText;
};

// BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs copy constructor  // src: PDB 1.10.155
CArgs* EntryDBTraits_CArgs_ctor_2(CArgs* self, CArgs* rhs)
{
    self->pNode = rhs->pNode;
    self->iCellX = rhs->iCellX;
    self->iCellY = rhs->iCellY;
    void* diffuse = rhs->Diffuse;
    rhs->Diffuse = nullptr;
    self->Diffuse = diffuse;
    void* normal = rhs->Normal;
    rhs->Normal = nullptr;
    self->Normal = normal;
    BSFixedString_ctor(&self->NameText, &rhs->NameText);
    return self;
}
}   // namespace f4m_1407bc7a0

// @f4 0x1407bc7e0
// BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_1407bc7f0 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	Member20_Object k20;
};

void BSFixedString_ctor_2(void*);

Object* EntryDBTraits_CArgs_ctor_3(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	BSFixedString_ctor_2(&apThis->k20);
	return apThis;
}
}   // namespace f4m_1407bc7f0

// @f4 0x1407bc8c0
// BSTObjectArena<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::~BSTObjectArena<BSRes   bstobjectarena.h:149
namespace f4m_1407bc8d0 {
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
}   // namespace f4m_1407bc8d0

// @f4 0x1407bca20
// BSResource::EntryDB<BGSBtrDB::DBTraits>::~EntryDB<BGSBtrDB::DBTraits>   bsresourceentrydb.h:1388
namespace f4m_1407bca30 {
extern const void* DAT_142d019f8[];
extern void* DAT_145a40070;
extern void BSResource_EntryDBBase_EmptyLoadQueue(void* database);
extern void BSResource_EntryBucketQueue_Process(void* queue, void** database);
extern void BSFixedString_dtor(void* string);
extern void DBTraits_ArgsType_dtor(void* entry);
extern void BSResource_REntryCache_Clear(void* entries);
extern void BSResource_DAP_Deallocate(void* allocation);
extern void BSResource_IEntryDB_dtor(void* database);
struct BtrDatabaseEntry { void* key; void* resource; void* owner; void* state; void* name; };
// src: RTTI BSResource::EntryDB<BGSBtrDB::DBTraits>; reasoned destructor name.
void DestroyBtrResourceEntryDatabase(void* database)
{
    char* state = static_cast<char*>(database) + 0x100;
    *static_cast<const void**>(database) = DAT_142d019f8;
    BSResource_EntryDBBase_EmptyLoadQueue(state);
    {
    void* context = state;
    unsigned __int64 remaining = 128;
    do {
        BSResource_EntryBucketQueue_Process(state + 0x13600, &context);
    } while (--remaining);
    }
    DAT_145a40070 = 0;
    BtrDatabaseEntry* entry = reinterpret_cast<BtrDatabaseEntry*>(state + 0x13500);
    for (int index = 511; index >= 0; --index) {
        --entry;
        BSFixedString_dtor(&entry->name);
        DBTraits_ArgsType_dtor(entry);
    }
    BSResource_REntryCache_Clear(state + 0x80);
    BSResource_DAP_Deallocate(*reinterpret_cast<void**>(state + 0x88));
    BSResource_IEntryDB_dtor(database);
}
}   // namespace f4m_1407bca30

// @f4 0x1407bcae0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::~EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB   bsresourceentrydb.h:488
namespace f4m_1407bcaf0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void DBTraits_ArgsType_dtor(void* self);
extern "C" void BSResource_REntryCache_Clear(void* self);
extern "C" void BSResource_DAP_Deallocate(void* self);

struct Cls_1407bcaf0 {
    uint8_t unk00[0x80];
    uint8_t unk80[8];
    void* unk88;
};

extern "C" void BSResource_EntryDBBase_dtor(Cls_1407bcaf0* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x13500;
    int edi = 0x1ff;
    do {
        rbx -= 0x28;
        BSFixedString_dtor(rbx + 0x20);
        DBTraits_ArgsType_dtor(rbx);
        --edi;
    } while (edi >= 0);
    BSResource_REntryCache_Clear(reinterpret_cast<uint8_t*>(self) + 0x80);
    void* rcx = self->unk88;
    BSResource_DAP_Deallocate(rcx);
}
}   // namespace f4m_1407bcaf0

// @f4 0x1407bcb90
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::~REntryCache   bsresourceentrycache.h:346
namespace f4m_1407bcba0 {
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
}   // namespace f4m_1407bcba0

// @f4 0x1407bcbb0
// BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSBtrDB::DBTraits> >::~R   bsresourceentrydb.h:351
namespace f4m_1407bcbc0 {
struct EntryNode_1407bcbc0 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_1407bcbc0* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1407bcbc0* apEntry);

struct QueueSlot_1407bcbc0 {
    EntryNode_1407bcbc0* pHead;
    EntryNode_1407bcbc0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407bcbc0* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1407bcbc0 {
    QueueSlot_1407bcbc0 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407bcbc0* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407bcbc0 {
    uint64_t aHeader[9952];
    BucketQueue_1407bcbc0 ReleaseQueue;
};

extern "C" EntryDBMgr_1407bcbc0* DAT_145a40070;

struct RHandle_1407bcbc0 {
    EntryNode_1407bcbc0* pEntry;
    ~RHandle_1407bcbc0();
};

// src: PC_PDB_2019 0x1407bcbc0
RHandle_1407bcbc0::~RHandle_1407bcbc0() {
    EntryNode_1407bcbc0* entry = pEntry;
    if (entry) {
        EntryDBMgr_1407bcbc0* db = DAT_145a40070;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_1407bcbc0

// @f4 0x1407bcc10
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSB   bsresourcestreamer.h:449
namespace f4m_1407bcc20 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void DBTraits_ArgsType_dtor(void* self);

extern "C" void BSResource_Streamer_dtor(uint8_t* self)
{
    uint8_t* p = self + 0x13400;
    int count = 0x1ff;
    do {
        p -= 0x28;
        BSFixedString_dtor(p + 0x20);
        DBTraits_ArgsType_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_1407bcc20

// @f4 0x1407bcd10
// BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs::~CArgs   bsresourceentrydb.h:442
namespace f4m_1407bcd20 {
struct Object {
    uint8_t pad0[0x20];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void DBTraits_ArgsType_dtor(Object* obj);

void EntryDBTraits_CArgs_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x20));
    DBTraits_ArgsType_dtor(obj);
}
}   // namespace f4m_1407bcd20

// @f4 0x1407bcd60
// NiPointer<BSLightingShaderProperty>::operator=   nismartpointer.h:155
namespace f4m_1407bcd70 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1407bcd70

// @f4 0x1407bcda0
// BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSBtrDB::DBTraits> >::op   bsresourceentrydb.h:353
namespace f4m_1407bcdb0 {
// src: PC_PDB_2019 0x1407bcdb0

class BGSTerrainChunk;
namespace BGSBtrDB { struct DBTraits {}; }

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
    typedef Entry<BGSTerrainChunk*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[4960];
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

extern "C" BSResource::EntryDB<BGSBtrDB::DBTraits>* DAT_145a40070;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtrDB::DBTraits>
>& RHandleType<
    Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtrDB::DBTraits>
>::operator=(Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BGSBtrDB::DBTraits>* db = DAT_145a40070;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_1407bcdb0

// @f4 0x1407bce20
// BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs::operator=   bsresourceentrydb.h:444
namespace f4m_1407bce30 {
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

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Arg1 k10;
	Member18_Arg1 k18;
	Member20_Arg1 k20;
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

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
	Member18_Object k18;
	Member20_Object k20;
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
	BSFixedString_op_assign(&apThis->k20, &apArg1->k20);
	return apThis;
}
}   // namespace f4m_1407bce30

// @f4 0x1407bd000
// BGSBtrDB::`anonymous namespace'::AttachWaterFunctor::operator()   bgsterrainchunk.cpp:235
namespace f4m_1407bd010 {
struct Object;
struct Object2;
struct Object3;
struct AttachWaterFunctor;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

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
    Object7* m0;
    uint8_t pad8[0x8];
    Object5* m10;
    uint8_t pad18[0x9];
    unsigned char m21;
    unsigned char m22;
};

struct AttachWaterFunctor
{
    unsigned char m0;
};

struct Object5
{
    uint8_t pad0[0x128];
    void* m128;
    uint8_t pad130[0x4];
    unsigned short m134;
};

struct Object6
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
    virtual void* vf10();
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    uint8_t pad0[0x8];
    void* m8;
};

struct StackObj30
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    int m18;
};

extern void* DAT_1458d0ab0;
extern void* BGSTerrainManager_spWaterNode;
void* TESWaterSystem_AddLODWater(void*, void*, void*, void*, void*, unsigned char);
void* TESWaterSystem_RemoveLODWater(void*, void*, void*, void*);
void* NiAVObject_Update(void*, void*);

int BGSBtrDB_AttachWaterFunctor_op_call(AttachWaterFunctor* apThis, void* __formal, Object* aHandle)
{
    Object3* value11 = aHandle->m0->m20;
    if (value11 != 0)
    {
        Object5* value3 = value11->m10;
        if (((value3 != 0 && value11->m22 != apThis->m0) && value11->m21 != 0) && value3->m134 != 0)
        {
            StackObj30 upd;
            for (unsigned int cur = 0; cur < (unsigned int)value3->m134; cur++)
            {
                Object6* sub = (Object6*)(((void**)value3->m128)[cur]);
                void* result = sub->vf10();
                if (apThis->m0 != 0)
                {
                    TESWaterSystem_AddLODWater(DAT_1458d0ab0, result, value11->m0->m0->m8, BGSTerrainManager_spWaterNode, value3, 1);
                    upd.m0 = 0;
                    upd.m8 = 0;
                    upd.m10 = 0;
                    upd.m18 = 0;
                    NiAVObject_Update(BGSTerrainManager_spWaterNode, &upd);
                }
                else
                {
                    TESWaterSystem_RemoveLODWater(DAT_1458d0ab0, result, BGSTerrainManager_spWaterNode, value3);
                }
            }
            (&value11->m22)[0] = apThis->m0;
        }
    }
    return 1;
}
}   // namespace f4m_1407bd010

// @f4 0x1407bd180
// BGSBtrDB::OutputModelInfoFunctor::operator()   bgsterrainchunk.cpp:735
namespace f4m_1407bd190 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);

extern const char DAT_142d01958[];

struct Node_1407bd190
{
    virtual void Dummy00();
    virtual void Release();             // slot 1
    uint32_t refCount;                      // 0x08
    char pad0c[4];
    char name[0x5c];                    // 0x10
    float value;                        // 0x6c
};

struct Inner_1407bd190
{
    char pad00[0x18];
    Node_1407bd190* node;               // 0x18
};

struct Outer_1407bd190
{
    char pad00[0x20];
    Inner_1407bd190* inner;             // 0x20
};

struct Sink_1407bd190
{
    char pad00[0x20];
};

const char* BSFixedString_QString(const void* name);
void NiBinaryStream_PutS(void* target, void* text);


struct Logger2_1407bd190
{
    void* target;                       // 0x00
    char text[0x184];                   // 0x08
    uint32_t threshold;                 // 0x18c

    int BGSBtrDB_OutputModelInfoFunctor_op_call(void* unused, Outer_1407bd190** pOuter);
};

int Logger2_1407bd190::BGSBtrDB_OutputModelInfoFunctor_op_call(void* unused, Outer_1407bd190** pOuter)
{
    Node_1407bd190* node = (*pOuter)->inner->node;
    if (node)
        _InterlockedIncrement((long*)&node->refCount);
    if ((uint32_t)node->refCount > threshold)
    {
        const char* name = BSFixedString_QString(node->name);
        FormatTextBuffer(text, 0x184, DAT_142d01958, node->refCount, name ? name : "unnamed node", (double)node->value);
        if (target)
            NiBinaryStream_PutS(target, text);
    }
    if (AtomicDecrement((long*)&node->refCount) == 0)
        node->Release();
    return 1;
}
}   // namespace f4m_1407bd190

// @f4 0x1407bd240
// BGSBtrDB::`anonymous namespace'::UpdateMultiBoundVisibilityFunctor::operator()   bgsterrainchunk.cpp:192
namespace f4m_1407bd250 {
// A position in the world.
struct GeometryRefreshPoint {
    GeometryRefreshPoint(const GeometryRefreshPoint& other) : x(other.x), y(other.y), z(other.z) {}

    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// What the refresh visitor captures: the shader data and the object whose position (+0xA0) is used.
struct GeometryRefreshCapture {
    void* shader;    // 00
    char* object;    // 08
};

// A node with two geometry pieces (+0x10 and +0x18) and the object that decides whether they show (+0x00).
struct GeometryRefreshNode {
    void* owner;      // 00
    char unk08[0x08]; // 08
    char* second;     // 10
    char* first;      // 18
};

// The item being visited: its node at +0x20.
struct GeometryRefreshItem {
    char unk00[0x20];             // 00
    GeometryRefreshNode* node;    // 20
};

extern void* BSShaderManager_St;  // the shader manager

bool BGSTerrainNode_CheckNodeIntersectsViewFrustum2D(void* owner);                                                       // whether the pieces show
void ShadowSceneNode_UpdateMultiboundVisibility(void* manager, char* geometry, GeometryRefreshPoint* position, void* shader);  // refreshes a piece

// Sets the draw state of a geometry piece (+0x140 -> +0x18 -> +0x10).
inline void GeometryRefreshSetState(char* geometry, uint32_t state)
{
    char* properties = *reinterpret_cast<char**>(geometry + 0x140);
    *reinterpret_cast<uint32_t*>(*reinterpret_cast<char**>(properties + 0x18) + 0x10) = state;
}

// src: reasoned name (a capturing visitor; the real name is not known yet).
// For an item's node: when its owner says the pieces show, resets each piece's draw state and refreshes it at the
// captured object's position; otherwise marks each piece hidden (state 2). Keeps visiting.
uint32_t BGSBtrDB_UpdateMultiBoundVisibilityFunctor_op_call(GeometryRefreshCapture* capture, void* unused, GeometryRefreshItem** item)
{
    GeometryRefreshPoint position(*reinterpret_cast<GeometryRefreshPoint*>(capture->object + 0xA0));
    GeometryRefreshNode* node = (*item)->node;
    if (node) {
        char* first = node->first;
        char* second = node->second;
        if (BGSTerrainNode_CheckNodeIntersectsViewFrustum2D(node->owner)) {
            if (first) {
                GeometryRefreshSetState(first, 0);
                ShadowSceneNode_UpdateMultiboundVisibility(BSShaderManager_St, first, &position, capture->shader);
            }
            if (second) {
                GeometryRefreshSetState(second, 0);
                ShadowSceneNode_UpdateMultiboundVisibility(BSShaderManager_St, second, &position, capture->shader);
            }
        } else {
            if (first) {
                GeometryRefreshSetState(first, 2);
            }
            if (second) {
                GeometryRefreshSetState(second, 2);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1407bd250

// @f4 0x1407bd350
// BSResource::EntryDB<BGSBtrDB::DBTraits>::`scalar deleting destructor'
namespace f4m_1407bd360 {
struct MemoryManager;
struct BtrResourceEntryDatabase
{
    BtrResourceEntryDatabase* BSResource_EntryDB_scalar_deleting_destructor(uint32_t deleteFlags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void BSResource_EntryDB_dtor(BtrResourceEntryDatabase* database);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline void FreeEntryDatabase(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}

BtrResourceEntryDatabase* BtrResourceEntryDatabase::BSResource_EntryDB_scalar_deleting_destructor(uint32_t deleteFlags)
{
    BSResource_EntryDB_dtor(this);
    if (deleteFlags & 1)
        FreeEntryDatabase(this);
    return this;
}
}   // namespace f4m_1407bd360

// @f4 0x1407bd3b0
// BGSTerrainChunk::`scalar deleting destructor'
namespace f4m_1407bd3c0 {
// Deleting destructor: runs the destructor, then returns the block to the heap when bit 0 of the flags is set.
class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* block, bool aligned);

struct Object
{
    void BGSTerrainChunk_dtor();
    Object* BGSTerrainChunk_scalar_deleting_destructor(uint32_t flags);
};

Object* Object::BGSTerrainChunk_scalar_deleting_destructor(uint32_t flags)
{
    BGSTerrainChunk_dtor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1407bd3c0

// @f4 0x1407bd410
// BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs::`scalar deleting destructor'
namespace f4m_1407bd420 {
// Releases a tracked allocation after tearing down its two owned references.
// BSFixedString_dtor releases the tracked form at offset 0x20; DBTraits_ArgsType_dtor drops
// the two remaining references held by the object.  // src: reasoned name
void BSFixedString_dtor(void* form);
void DBTraits_ArgsType_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

extern char DAT_1438cc980[];
extern BSSpinLock DAT_1438cce00;

void* ReleaseTrackedAllocation(void* object, uint32_t flags)
{
    char* base = static_cast<char*>(object);
    BSFixedString_dtor(base + 0x20);
    DBTraits_ArgsType_dtor(base);
    if (flags & 1) {
        if (DAT_1438cce00.owningThread != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, base, false);
    }
    return object;
}
}   // namespace f4m_1407bd420

// @f4 0x1407bd4b0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSB   bsresourcestreamer.h:365
namespace f4m_1407bd4c0 {
struct Resource;
struct Owner;
struct Request;
struct ResourceHandle { Resource* resource; };
struct OwnerHandle { Owner* owner; };

struct RequestSlot
{
    uint64_t sequence;
    uint64_t state;
    void* source;
    void* destination;
    ResourceHandle primary;
    ResourceHandle secondary;
    OwnerHandle owner;
    Request* request;
};

struct RequestDetails
{
    uint64_t key;
    uint32_t offset;
    uint32_t length;
    ResourceHandle primary;
    ResourceHandle secondary;
    OwnerHandle owner;
};

struct RequestPool
{
    const RequestSlot* Slots() const
    {
        const size_t slotOffset = 0x2000;
        return reinterpret_cast<const RequestSlot*>(reinterpret_cast<const char*>(this) + slotOffset);
    }

    RequestDetails* Details()
    {
        const size_t detailOffset = 0xe400;
        return reinterpret_cast<RequestDetails*>(reinterpret_cast<char*>(this) + detailOffset);
    }
};
ResourceHandle& BSResource_RHandleType_op_assign(ResourceHandle& destination, ResourceHandle& source);
OwnerHandle& BSFixedString_op_assign(OwnerHandle& destination, const OwnerHandle& source);

Request* BSResource_Streamer_AcquireEntry(RequestPool* pool, RequestSlot* slot, RequestDetails* details)
{
    Request* request = slot->request;
    const uint32_t index = static_cast<uint32_t>(slot - pool->Slots());
    RequestDetails& record = pool->Details()[index];
    details->key = record.key;
    details->offset = record.offset;
    details->length = record.length;
    BSResource_RHandleType_op_assign(details->primary, record.primary);
    BSResource_RHandleType_op_assign(details->secondary, record.secondary);
    BSFixedString_op_assign(details->owner, record.owner);
    slot->request = 0;
    return request;
}
}   // namespace f4m_1407bd4c0

// @f4 0x1407bd550
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::AcquireIfExi   bsresourceentrycache.h:562
namespace f4m_1407bd560 {
struct _1407bd560_VolInt {
    volatile long v;
    _1407bd560_VolInt() {}
    explicit _1407bd560_VolInt(long x) : v(x) {}
};

static __forceinline long _1407bd560_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407bd560_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl(_1407bd560_Lock* self, void* arg);
}


struct _1407bd560_Lock {
    _1407bd560_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407bd560_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407bd560_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407bd560(void* arg);
};


void _1407bd560_Lock::WithReadLock_1407bd560(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407bd560

// @f4 0x1407bd600
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::AcquireIfExi   bsresourceentrycache.h:296
namespace f4m_1407bd610 {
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

extern Entry DAT_1436d4fc4;

Entry** BSResource_REntryCache_Search(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search(a_map, a_key, &DAT_1436d4fc4);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436d4fc4 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1407bd610

// @f4 0x1407bd680
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::AcquireReadC   bsresourceentrycache.h:92
namespace f4m_1407bd690 {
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
}   // namespace f4m_1407bd690

// @f4 0x1407bd710
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::AcquireWrite   bsresourceentrycache.h:167
namespace f4m_1407bd720 {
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
}   // namespace f4m_1407bd720

// @f4 0x1407bd790
// BSTObjectArena<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Add   bstobjectarena.h:176
namespace f4m_1407bd7a0 {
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
}   // namespace f4m_1407bd7a0

// @f4 0x1407bd7c0
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBT   bstlocklessqueue.h:218
namespace f4m_1407bd7d0 {
struct LockFreeQueue_1407bd7d0 {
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
void LockFreeQueue_1407bd7d0::BSTLocklessQueue_PtrMultiProdCons_Add(void* item) {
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
}   // namespace f4m_1407bd7d0

// @f4 0x1407bd8e0
// BSTObjectArena<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Begin   bstobjectarena.h:554
namespace f4m_1407bd8f0 {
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
}   // namespace f4m_1407bd8f0

// @f4 0x1407bd950
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::CallFactoryCreate   bsresourceentrydb.h:615
namespace f4m_1407bd960 {
// The record whose member at +0x20 is handed on.
struct Recordbd960
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Contextbd960
{
	void* m_value;  // 00

	~Contextbd960() {}
};

void BGSBtrDB_DBTraits_Create(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void BSResource_EntryDBBase_CallFactoryCreate(Contextbd960 a_context, void* a_first, void* a_second, void* a_third, Recordbd960* a_record)
{
	BGSBtrDB_DBTraits_Create(a_first, a_second, a_third, &a_record->m_member);
}
}   // namespace f4m_1407bd960

// @f4 0x1407bd990
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::CallWaitForEntry   bsresourceentrydb.h:635
namespace f4m_1407bd9a0 {
// An 8-byte record passed by value.
struct Extra_1407bd9a0
{
	void* m_ptr;  // 00
};

void BSResource_EntryDBBaseUtil_WaitForEntry(void* a_target, bool a_flag, unsigned int a_value, Extra_1407bd9a0 a_extra);

// A handler that forwards to BSResource_EntryDBBaseUtil_WaitForEntry; it keeps no state used here.
struct Handler_1407bd9a0
{
	void BSResource_EntryDBBase_CallWaitForEntry(void* a_target, bool a_flag, unsigned int a_value, Extra_1407bd9a0 a_extra);
};

// Forwards the target, flag, value and the by-value record to BSResource_EntryDBBaseUtil_WaitForEntry.
void Handler_1407bd9a0::BSResource_EntryDBBase_CallWaitForEntry(void* a_target, bool a_flag, unsigned int a_value, Extra_1407bd9a0 a_extra)
{
	BSResource_EntryDBBaseUtil_WaitForEntry(a_target, a_flag, a_value, a_extra);
}
}   // namespace f4m_1407bd9a0

// @f4 0x1407bd9c0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::CancelEntry   bsresourceentrydb.h:1227
namespace f4m_1407bd9d0 {
struct EntryNode_1407bd9d0 {
    uint64_t fields[4];
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode_1407bd9d0* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1407bd9d0* apEntry);

struct QueueSlot_1407bd9d0 {
    EntryNode_1407bd9d0* pHead;
    EntryNode_1407bd9d0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407bd9d0* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1407bd9d0 {
    QueueSlot_1407bd9d0 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407bd9d0* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_1407bd9d0 {
    uint64_t aHeader[9920];
    BucketQueue_1407bd9d0 CancelQueue;

    void CancelEntry(EntryNode_1407bd9d0* apEntry);
};

// src: PC_PDB_2019 0x1407bd9d0
void EntryDBBase_1407bd9d0::CancelEntry(EntryNode_1407bd9d0* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace f4m_1407bd9d0

// @f4 0x1407bda10
// BSResource::EntryDB<BGSBtrDB::DBTraits>::CancelLoads   bsresourceentrydb.h:1688
namespace f4m_1407bda20 {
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
}   // namespace f4m_1407bda20

// @f4 0x1407bda20
// BSTObjectArena<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Clear   bstobjectarena.h:367
namespace f4m_1407bda30 {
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
}   // namespace f4m_1407bda30

// @f4 0x1407bdb70
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBT   bstlocklessqueue.h:202
namespace f4m_1407bdb80 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 0x2000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_1407bdb80 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_1407bdb80 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t       table[0x400];  // 0
    Bucket_1407bdb80 buckets[4];    // 2000
};

void Object_1407bdb80::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_1407bdb80

// @f4 0x1407bdbb0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Clear   bsresourceentrycache.h:756
namespace f4m_1407bdbc0 {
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
}   // namespace f4m_1407bdbc0

// @f4 0x1407bdc70
// BSTObjectArena<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::ClearFront   bstobjectarena.h:346
namespace f4m_1407bdc80 {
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
}   // namespace f4m_1407bdc80

// @f4 0x1407bde90
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Create   bsresourceentrycache.h:770
namespace f4m_1407bdea0 {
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
}   // namespace f4m_1407bdea0

// @f4 0x1407bdf10
// BSResource::EntryDB<BGSBtrDB::DBTraits>::Demand   bsresourceentrydb.h:1624
namespace f4m_1407bdf20 {
extern "C" void* BSResource_ID_ctor(void* p0);
extern "C" void* BSResource_EntryDBBase_Demand(void* a0, void* a1, void* a2, void* a3, unsigned char a4, void* a5);

// src: reasoned name
// Forwards to the sub-object at offset 0x100, after a helper call
// resolves an extra operand; byte and stack arguments pass through.
void* forward_to_member_1407bdf20(void* a0, void* a1, void* a2, unsigned char a3, void* a4)
{
    void* resolved_1407bdf20[2];
    return BSResource_EntryDBBase_Demand(static_cast<char*>(a0) + 0x100, a1,
                 BSResource_ID_ctor(&resolved_1407bdf20[0]), a2, a3, a4);
}
}   // namespace f4m_1407bdf20

// @f4 0x1407bdf80
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::Demand   bsresourceentrydb.h:914
namespace f4m_1407bdf90 {
struct Entry;
struct EntryKey;

void BSResource_REntryCache_NoOpFunctor(Entry* entry);

// The per-thread context a lookup holds while it may create an entry.
struct ThreadContext {
    bool BSResource_SDirectory2_Exists(const EntryKey* key);
    void SDirectory2_HandlePolicy_ReleaseReader();
};

// Holds the calling thread's context for the duration of a lookup.
struct ThreadContextScope {
    ThreadContextScope* BSResource_SDirectory2_GetReader();
    void Release() { context->SDirectory2_HandlePolicy_ReleaseReader(); }

    ThreadContext* context;
};

// Creates a missing entry inside the scope of a held thread context.
struct CreateEntryFunctor {
    ThreadContextScope* scope;
};

// The keyed entry table.
struct EntryTable {
    Entry* BSResource_REntryCache_Acquire(const EntryKey* key, void (*created)(Entry*));
    Entry* BSResource_REntryCache_AcquireIfExist(const EntryKey* key);
    Entry* BSResource_REntryCache_Acquire_2(const EntryKey* key, const CreateEntryFunctor& create);
};

// A counted reference to an entry.
struct EntryPointer {
    EntryPointer& BSResource_RHandleType_op_assign_2(Entry* entry);

    Entry* entry;
};

struct EntryManager {
    uint32_t BSResource_EntryDBBase_DemandEntry(const char* name, Entry* entry, EntryPointer& result, void* context, bool create);
    uint32_t BSResource_EntryDBBase_Demand(const char* name, const EntryKey* key, EntryPointer& result, bool create, void* context);

    uint8_t unk00[0x80];
    EntryTable table;
};

// Looks up (or creates) the entry for a key and hands it to the request.
uint32_t EntryManager::BSResource_EntryDBBase_Demand(const char* name, const EntryKey* key, EntryPointer& result, bool create, void* context)
{
    Entry* entry;
    if (create) {
        entry = table.BSResource_REntryCache_Acquire(key, BSResource_REntryCache_NoOpFunctor);
    } else {
        entry = table.BSResource_REntryCache_AcquireIfExist(key);
        if (!entry) {
            ThreadContextScope scope;
            scope.BSResource_SDirectory2_GetReader();
            if (scope.context->BSResource_SDirectory2_Exists(key)) {
                CreateEntryFunctor functor = { &scope };
                entry = table.BSResource_REntryCache_Acquire_2(key, functor);
            }
            scope.Release();
        }
    }
    if (!entry)
        return 1;
    if (result.entry == entry)
        result.BSResource_RHandleType_op_assign_2(0);
    return BSResource_EntryDBBase_DemandEntry(name, entry, result, context, create);
}
}   // namespace f4m_1407bdf90

// @f4 0x1407be090
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::Demand   bsresourceentrydb.h:1099
namespace f4m_1407be0a0 {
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
}   // namespace f4m_1407be0a0

// @f4 0x1407be0f0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::DemandEntry   bsresourceentrydb.h:723
namespace f4m_1407be100 {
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
void BGSBtrDB_DBTraits_Create(RefCountedObject** slot, const char* name, void* extra, void* target);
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
        BGSBtrDB_DBTraits_Create(&found, name, extra, &second->field_20);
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
}   // namespace f4m_1407be100

// @f4 0x1407be210
// BSResource::EntryDB<BGSBtrDB::DBTraits>::DoLoadIfSameOrBetter   bsresourceentrydb.h:1371
namespace f4m_1407be220 {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter(char*, int, unsigned char);
void BSResource_EntryDB_DoLoadIfSameOrBetter(char* self, int a) { BSResource_EntryDBBase_PopIfSameOrBetter(self + 0x100, a, 1); }
}   // namespace f4m_1407be220

// @f4 0x1407be220
// BSResource::EntryDB<BGSBtrDB::DBTraits>::DoMergeLoadsFromTo   bsresourceentrydb.h:1369
namespace f4m_1407be230 {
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
}   // namespace f4m_1407be230

// @f4 0x1407be340
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::FlushReleaseQueue   bsresourceentrydb.h:966
namespace f4m_1407be350 {
struct WorkQueueOwner;
struct WorkItem;

struct WorkQueue
{
    long lockWord;
    WorkItem* head;
    WorkItem** tailLink;
};

struct WorkQueues
{
    WorkQueue queues[128];
    long nextQueue;
};

struct QueueWorkVisitor
{
    WorkQueueOwner* owner;
};

extern void BSResource_EntryBucketQueue_Process(WorkQueues* queues, QueueWorkVisitor& visitor);

struct WorkQueueOwner
{
    unsigned char stateBeforeQueues[0x13600];
    WorkQueues workQueues;

    void BSResource_EntryDBBase_FlushReleaseQueue();
};

void WorkQueueOwner::BSResource_EntryDBBase_FlushReleaseQueue()
{
    QueueWorkVisitor visitor = { this };
    BSResource_EntryBucketQueue_Process(&workQueues, visitor);
}
}   // namespace f4m_1407be350

// @f4 0x1407be360
// BSResource::EntryDB<BGSBtrDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1700
namespace f4m_1407be370 {
extern "C" void BSResource_EntryBucketQueue_Process(void* target, void** pptr);

struct _1407be370_Inner {
    uint8_t arr[0x13600];
    uint64_t target;
};

struct _1407be370_Obj {
    uint8_t pad00[0x100];
    _1407be370_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_1407be370(_1407be370_Obj* self, bool all) {
    if (all) {
        _1407be370_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x80; ++i) {
            BSResource_EntryBucketQueue_Process(&p->target, &ptr);
        }
    } else {
        _1407be370_Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process(&p->target, &ptr);
    }
}
}   // namespace f4m_1407be370

// @f4 0x1407be3e0
// BSResource::EntryDB<BGSBtrDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1691
namespace f4m_1407be3f0 {
// A visitor that carries one pointer.
struct Visitor {
    char* target;
};

void BSResource_EntryBucketQueue_Process(char* container, Visitor* visitor);

// BSResource_EntryDB_FlushReleases: visits the container at offset 0x13700 with a visitor pointing at offset 0x100.  src: reasoned name (placeholder kept)
void BSResource_EntryDB_FlushReleases(char* self)
{
    Visitor visitor;
    visitor.target = self + 0x100;
    BSResource_EntryBucketQueue_Process(visitor.target + 0x13600, &visitor);
}
}   // namespace f4m_1407be3f0

// @f4 0x1407be4f0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::GetEntry   bsresourceentrydb.h:795
namespace f4m_1407be500 {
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
}   // namespace f4m_1407be500

// @f4 0x1407be5e0
// BSTSingletonSDM<BSResource::EntryDB<BGSBtrDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1407be5f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a40070;
extern SingletonSource DAT_145a40080;
Singleton* BSResource_EntryDB_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_145a40070)
        DAT_145a40070 = BSResource_EntryDB_ctor(&DAT_145a40080);
}
}   // namespace f4m_1407be5f0

// @f4 0x1407be610
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSBtrDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSBtrDB::DBTraits> > > >::InitSDM   bstsingleton.h:101
namespace f4m_1407be620 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a40070;
extern SingletonSource DAT_145a40080;
Singleton* BSResource_EntryDB_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_145a40070)
        DAT_145a40070 = BSResource_EntryDB_ctor(&DAT_145a40080);
}
}   // namespace f4m_1407be620

// @f4 0x1407be640
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>   bstintrusiverbtree.h:94
namespace f4m_1407be650 {
class BGSTerrainChunk;
namespace BGSBtrDB { struct DBTraits {}; }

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
            BGSTerrainChunk*,
            BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSBtrDB::DBTraits> >,
    512> Traits_1407be650;

extern "C" const Traits_1407be650::StreamRequest BSResource_StreamerTraits_MaxKeyValue;

template <>
inline Traits_1407be650::StreamRequestKey Traits_1407be650::RBTNodeAccess::GetKey(const Traits_1407be650::StreamRequest* n) {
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

// src: PC_PDB_2019 0x1407be650
template <>
void BSTIntrusiveRBTree<
    Traits_1407be650::StreamRequest,
    Traits_1407be650::StreamRequestKey,
    Traits_1407be650::RBTNodeAccess>::Insert(
    Traits_1407be650::StreamRequest*& arpTreeRoot,
    Traits_1407be650::StreamRequest* apInsertNode,
    Traits_1407be650::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1407be650::StreamRequest* pparent;
    Traits_1407be650::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1407be650::StreamRequestKey& insertKey = Traits_1407be650::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1407be650::StreamRequestKey& curKey = Traits_1407be650::RBTNodeAccess::GetKey(pcurrent);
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
        Traits_1407be650::StreamRequest* cur = apInsertNode;
        Traits_1407be650::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1407be650::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1407be650::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1407be650::StreamRequest* grandParent = Traits_1407be650::RBTNodeAccess::GetParent(par);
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
}   // namespace f4m_1407be650

// @f4 0x1407be850
// BSTSingletonSDM<BSResource::EntryDB<BGSBtrDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1407be860 {
// BSResource::EntryDB<BGSBtrDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSBtrDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSBtrDB_DBTraits();
};

extern BSResource_EntryDBBGSBtrDB_DBTraits* g_145a40070;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSBtrDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSBtrDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSBtrDB_DBTraitsSingleton::KillSDM()
{
    if (g_145a40070) {
        g_145a40070->~BSResource_EntryDBBGSBtrDB_DBTraits();
        g_145a40070 = nullptr;
    }
}
}   // namespace f4m_1407be860

// @f4 0x1407be880
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSBtrDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSBtrDB::DBTraits> > > >::KillSDM   bstsingleton.h:128
namespace f4m_1407be890 {
// BSResource::EntryDB<BGSBtrDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSBtrDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSBtrDB_DBTraits();
};

extern BSResource_EntryDBBGSBtrDB_DBTraits* g_145a40070;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSBtrDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSBtrDB::DBTraits>>>>
struct BSResource_EntryDBBGSBtrDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSBtrDB_DBTraitsSDMBase::KillSDM()
{
    if (g_145a40070) {
        g_145a40070->~BSResource_EntryDBBGSBtrDB_DBTraits();
        g_145a40070 = nullptr;
    }
}
}   // namespace f4m_1407be890

// @f4 0x1407bea50
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBT   bstlocklessqueue.h:289
namespace f4m_1407bea60 {
struct LockFreeQueue_1407bea60 {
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
void* LockFreeQueue_1407bea60::BSTLocklessQueue_PtrMultiProdCons_Next() {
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
}   // namespace f4m_1407bea60

// @f4 0x1407beb10
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::NoOpFunctor   bsresourceentrycache.h:69
namespace f4m_1407beb20 {
// Empty stub: performs no work and returns to the caller.
void __stdcall BSResource_REntryCache_NoOpFunctor() {}
}   // namespace f4m_1407beb20

// @f4 0x1407beb20
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::OnWaitForEntry   bsresourceentrydb.h:845
namespace f4m_1407beb30 {
extern "C" bool BSResource_EntryDBBaseUtil_WaitForEntry(void* self, uint8_t arg2, uint32_t arg3, void* arg4);
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_3(void* self, void* arg2, void* arg3);

extern "C" void BSResource_EntryDBBase_OnWaitForEntry(void* self, void* arg2, uint8_t arg3, uint32_t arg4, void* arg5)
{
    if (!BSResource_EntryDBBaseUtil_WaitForEntry(arg2, arg3, arg4, arg5)) {
        BSResource_EntryDBBase_ForceLoadEntry_3(self, arg2, arg5);
    }
}
}   // namespace f4m_1407beb30

// @f4 0x1407beb90
// BSResource::EntryQueue<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs> >::Pop   bsresourceentryqueue.h:71
namespace f4m_1407beba0 {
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
}   // namespace f4m_1407beba0

// @f4 0x1407bedc0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::PopIfSameOrBetter   bsresourceentrydb.h:947
namespace f4m_1407bedd0 {
struct BSFixedString;
void BSFixedString_ctor_2(BSFixedString* string) throw();
void BSFixedString_dtor(BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString() throw() { BSFixedString_ctor_2(this); }
    ~BSFixedString() throw() { BSFixedString_dtor(this); }

    void* data;
};

struct SearchCursor;
void DBTraits_ArgsType_dtor(SearchCursor* cursor) throw();

// The position part of a search, released by DBTraits_ArgsType_dtor.
struct SearchCursor {
    SearchCursor() throw() : unk00(0), unk08(0), unk10(0), unk18(0) {}
    ~SearchCursor() throw() { DBTraits_ArgsType_dtor(this); }

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Where a search through the entries has got to.
struct SearchState {
    SearchCursor cursor;
    BSFixedString name;
};

struct Entry;

struct EntryMap {
    Entry* BSResource_Streamer_PopRequestIfSameOrBetter(uint32_t id, SearchState* state) throw();
};

struct Owner {
    bool BSResource_EntryDBBase_PopIfSameOrBetter(uint32_t id, bool flag);
    bool BSResource_EntryDBBase_LoadEntryFromQueue(Entry* entry, SearchState* state, bool flag) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    EntryMap entries;
};

// Goes through the entries with the given id until one of them is accepted. Returns whether there was any entry
// with that id.
bool Owner::BSResource_EntryDBBase_PopIfSameOrBetter(uint32_t id, bool flag)
{
    SearchState state;
    Entry* entry = entries.BSResource_Streamer_PopRequestIfSameOrBetter(id, &state);
    bool found = entry != 0;
    if (found && !BSResource_EntryDBBase_LoadEntryFromQueue(entry, &state, flag)) {
        for (entry = entries.BSResource_Streamer_PopRequestIfSameOrBetter(id, &state); entry; entry = entries.BSResource_Streamer_PopRequestIfSameOrBetter(id, &state)) {
            if (BSResource_EntryDBBase_LoadEntryFromQueue(entry, &state, flag)) {
                break;
            }
        }
    }
    return found;
}
}   // namespace f4m_1407bedd0

// @f4 0x1407beec0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSB   bsresourcestreamer.h:653
namespace f4m_1407beed0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1407beed0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1407beed0 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_1407beed0* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1407beed0** ppSlot;
    Entry_1407beed0* pEntry;
};

struct LightLock_1407beed0 {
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

struct AutoLightLock_1407beed0 {
    LightLock_1407beed0* pLock;
    explicit AutoLightLock_1407beed0(LightLock_1407beed0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1407beed0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs_1407beed0 {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_1407beed0** appDeadHead);
BSResource::StreamRequest_1407beed0* __fastcall BSResource_Streamer_TableFind(void* streamer, const BSResource::Entry_1407beed0* entry);
BSResource::Entry_1407beed0* __fastcall BSResource_Streamer_AcquireEntry(void* streamer, BSResource::StreamRequest_1407beed0* req, BSResource::CArgs_1407beed0* dst);
BSResource::StreamRequest_1407beed0* __fastcall BSTIntrusiveRBTree_Iterate(BSResource::StreamRequest_1407beed0* node);
void __fastcall BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_1407beed0* node);
void __fastcall BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_1407beed0*& arpDeadHead);
}



namespace BSResource {

struct Streamer_1407beed0 {
    uint8_t pad00[0x13400];
    LightLock_1407beed0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1407beed0* pBestNode;
    StreamRequest_1407beed0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1407beed0* PopMatchingEntry(const Entry_1407beed0* apEntry, CArgs_1407beed0& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1407beed0
Entry_1407beed0* Streamer_1407beed0::PopMatchingEntry(const Entry_1407beed0* apEntry, CArgs_1407beed0& arArgs) {
    Entry_1407beed0* pResult = 0;
    StreamRequest_1407beed0* pDeadHead = 0;
    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    {
        AutoLightLock_1407beed0 guard(kLock);
        StreamRequest_1407beed0* pReq = BSResource_Streamer_TableFind(this, apEntry);
        if (pReq) {
            pResult = BSResource_Streamer_AcquireEntry(this, pReq, &arArgs);
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate(pReq);
            }
            BSTIntrusiveRBTree_Remove(pReq);
            StreamRequest_1407beed0** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest_1407beed0* pOld = pDeadHead;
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
}   // namespace f4m_1407beed0

// @f4 0x1407bf1a0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSB   bsresourcestreamer.h:273
namespace f4m_1407bf1b0 {
// The data a node refers to; the class is not identified yet.
struct Unknown1407bf1b0Data {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t flags;
};

// A node of a tree whose parent link keeps a flag in its low bit; the class is not identified yet.
struct Unknown1407bf1b0Node {
    uint64_t unk00;
    uint64_t unk08;
    Unknown1407bf1b0Node* left;
    Unknown1407bf1b0Node* right;
    uint64_t unk20;
    uintptr_t parentAndFlag;
    void** slot;
    Unknown1407bf1b0Data* data;

    Unknown1407bf1b0Node* GetParent() const { return reinterpret_cast<Unknown1407bf1b0Node*>(parentAndFlag & ~static_cast<uintptr_t>(1)); }

    bool InUse() const
    {
        if (data) {
            switch (data->flags & 0x70000000) {
            case 0x30000000:
            case 0x40000000:
            case 0x50000000:
                break;
            default:
                return true;
            }
        }
        return false;
    }

    Unknown1407bf1b0Node* GetNext() const
    {
        const Unknown1407bf1b0Node* child = this;
        Unknown1407bf1b0Node* next = nullptr;
        if (right) {
            next = right;
            while (next->left) {
                next = next->left;
            }
        } else {
            Unknown1407bf1b0Node* parent = GetParent();
            while (parent) {
                if (next) {
                    break;
                }
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        return next;
    }
};

void BSTIntrusiveRBTree_Remove(Unknown1407bf1b0Node* node);

// 0x100 bytes of fields not identified yet.
struct Unknown1407bf1b0Block100 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
};

// 0x1000 bytes of fields not identified yet.
struct Unknown1407bf1b0Block1000 {
    Unknown1407bf1b0Block100 unk000;
    Unknown1407bf1b0Block100 unk100;
    Unknown1407bf1b0Block100 unk200;
    Unknown1407bf1b0Block100 unk300;
    Unknown1407bf1b0Block100 unk400;
    Unknown1407bf1b0Block100 unk500;
    Unknown1407bf1b0Block100 unk600;
    Unknown1407bf1b0Block100 unk700;
    Unknown1407bf1b0Block100 unk800;
    Unknown1407bf1b0Block100 unk900;
    Unknown1407bf1b0Block100 unka00;
    Unknown1407bf1b0Block100 unkb00;
    Unknown1407bf1b0Block100 unkc00;
    Unknown1407bf1b0Block100 unkd00;
    Unknown1407bf1b0Block100 unke00;
    Unknown1407bf1b0Block100 unkf00;
};

// The owner of the tree; the class is not identified yet.
class Unknown1407bf1b0 {
public:
    Unknown1407bf1b0Node* BSResource_Streamer_PruneHeadProcessed(Unknown1407bf1b0Node** freeList);

    Unknown1407bf1b0Block1000 unk00000;
    Unknown1407bf1b0Block1000 unk01000;
    Unknown1407bf1b0Block1000 unk02000;
    Unknown1407bf1b0Block1000 unk03000;
    Unknown1407bf1b0Block1000 unk04000;
    Unknown1407bf1b0Block1000 unk05000;
    Unknown1407bf1b0Block1000 unk06000;
    Unknown1407bf1b0Block1000 unk07000;
    Unknown1407bf1b0Block1000 unk08000;
    Unknown1407bf1b0Block1000 unk09000;
    Unknown1407bf1b0Block1000 unk0a000;
    Unknown1407bf1b0Block1000 unk0b000;
    Unknown1407bf1b0Block1000 unk0c000;
    Unknown1407bf1b0Block1000 unk0d000;
    Unknown1407bf1b0Block1000 unk0e000;
    Unknown1407bf1b0Block1000 unk0f000;
    Unknown1407bf1b0Block1000 unk10000;
    Unknown1407bf1b0Block1000 unk11000;
    Unknown1407bf1b0Block1000 unk12000;
    Unknown1407bf1b0Block100 unk13000;
    Unknown1407bf1b0Block100 unk13100;
    Unknown1407bf1b0Block100 unk13200;
    Unknown1407bf1b0Block100 unk13300;
    uint64_t unk13400;
    uint64_t unk13408;
    uint64_t unk13410;
    uint64_t unk13418;
    uint64_t unk13420;
    uint64_t unk13428;
    uint64_t unk13430;
    uint64_t unk13438;
    uint64_t unk13440;
    uint64_t unk13448;
    uint64_t unk13450;
    uint64_t unk13458;
    uint64_t unk13460;
    uint64_t unk13468;
    uint64_t unk13470;
    uint64_t unk13478;
    uint64_t unk13480;
    uint64_t unk13488;
    Unknown1407bf1b0Node* first;
    void* freeSlot;
    uint32_t count;
};

// Releases nodes from the front of the tree until one whose data is still in use; returns that node.
Unknown1407bf1b0Node* Unknown1407bf1b0::BSResource_Streamer_PruneHeadProcessed(Unknown1407bf1b0Node** freeList)
{
    Unknown1407bf1b0Node* node = first;
    if (node) {
        do {
            if (node->InUse()) {
                break;
            }
            Unknown1407bf1b0Node* next = node->GetNext();
            if (node == first) {
                first = next;
            }
            BSTIntrusiveRBTree_Remove(node);
            *node->slot = freeSlot;
            node->slot = nullptr;
            --count;
            node->right = *freeList;
            *freeList = node;
            node = next;
        } while (node);
    }
    return node;
}
}   // namespace f4m_1407bf1b0

// @f4 0x1407bf520
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::QueueToStreamer   bsresourceentrydb.h:549
namespace f4m_1407bf530 {
namespace BSResource {

struct Entry_1407bf530 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString_1407bf530 {
    const char* pData;
};

struct MovePtr_1407bf530 {
    void* p;
    MovePtr_1407bf530() {}
    MovePtr_1407bf530(MovePtr_1407bf530& o) : p(o.p) { o.p = 0; }
};

struct CArgs_1407bf530 {
    uint64_t f0;
    uint32_t f8;
    uint32_t fC;
    MovePtr_1407bf530 p10;
    MovePtr_1407bf530 p18;
    BSFixedString_1407bf530 str;
    CArgs_1407bf530(CArgs_1407bf530& o)
        : f0(o.f0), f8(o.f8), fC(o.fC), p10(o.p10), p18(o.p18)
    {
    }
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString_1407bf530* BSFixedString_ctor_3(BSResource::BSFixedString_1407bf530* dst, const char* src);
BSResource::BSFixedString_1407bf530* BSFixedString_ctor(BSResource::BSFixedString_1407bf530* dst, const BSResource::BSFixedString_1407bf530* src);
void BSFixedString_dtor(BSResource::BSFixedString_1407bf530* str);
bool BSResource_Streamer_Request(void* streamer, BSResource::Entry_1407bf530* entry, uint32_t prio, const BSResource::CArgs_1407bf530* args);
bool BSResource_EntryDBBase_PopIfSameOrBetter(void* db, uint32_t prio, bool flag);
void BSResource_EntryDBBase_LoadEntryFromQueue(void* db, BSResource::Entry_1407bf530* entry, const BSResource::CArgs_1407bf530* args, uint32_t flag);
void DBTraits_ArgsType_dtor(BSResource::CArgs_1407bf530* args);
}

namespace BSResource {

struct EntryDBBase_1407bf530 {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry_1407bf530* apEntry, uint32_t auiPriority, CArgs_1407bf530& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x1407bf530
uint32_t EntryDBBase_1407bf530::QueueToStreamer(const char* apPath, Entry_1407bf530* apEntry, uint32_t auiPriority, CArgs_1407bf530& arArgs) {
    BSFixedString_1407bf530 tmp;
    BSFixedString_1407bf530* pTmp = BSFixedString_ctor_3(&tmp, apPath);

    CArgs_1407bf530 local(arArgs);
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
}   // namespace f4m_1407bf530

// @f4 0x1407bf660
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::Release   bsresourceentrydb.h:534
namespace f4m_1407bf670 {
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
    char             m_pad00[0x13600];
    EntryBucketQueue ReleaseQueue;      // +0x13600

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
}   // namespace f4m_1407bf670

// @f4 0x1407bf6d0
// BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSBtrDB::DBTraits> >::Re   bsresourceentrydb.h:315
namespace f4m_1407bf6e0 {
struct Entry; // src: PDB 1.10.155

struct EntryQueue { // src: PDB 1.10.155
    BSSpinLock Lock;
    unsigned int uiPad08;
    unsigned int uiPad0C;
    Entry* pWrite;
};

struct ReleaseQueue { // src: PDB 1.10.155
    EntryQueue Buckets[128];
    volatile unsigned int uiStep;
};

struct EntryDB { // src: PDB 1.10.155
    char pad[0x13700];
    ReleaseQueue ReleaseQueue;
};

extern EntryDB* DAT_145a40070;

extern "C" char BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry* apEntry); // src: PDB 1.10.155 (ReleaseEntryAction)
extern "C" void BSResource_EntryQueue_Push(EntryQueue* apBucket, Entry* apEntry); // src: PDB 1.10.155 (Push)

void BSResource_RHandleType_Release(Entry* apEntry) // src: PDB 1.10.155 (RHandleType::Release)
{
    if (apEntry != nullptr)
    {
        EntryDB* pEntryDB = DAT_145a40070;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        {
            unsigned int uiIndex = pEntryDB->ReleaseQueue.uiStep + 127;
            uiIndex &= 0x7F;
            BSResource_EntryQueue_Push(&pEntryDB->ReleaseQueue.Buckets[uiIndex], apEntry);
        }
    }
}
}   // namespace f4m_1407bf6e0

// @f4 0x1407bf740
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSB   bsresourcestreamer.h:289
namespace f4m_1407bf750 {
class BGSTerrainChunk;

class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

namespace BGSBtrDB {
    struct DBTraits {
        struct ArgsType {
            ~ArgsType();
            uint64_t unk00, unk08, unk10, unk18;
        };
    };
}

namespace BSResource {
    struct EntryBase {};

    template <class T>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits {
        struct CArgs {};
    };

    template <class Data, class Args>
    class Entry : public EntryBase {};

    template <class EntryT>
    class EntryQueue {
    public:
        uint64_t unk00, unk08, unk10;
        void Push(EntryT* apEntry);
    };

    class EntryDBBaseUtil {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    typedef Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs> MyEntry;

    template <>
    class EntryDB<BGSBtrDB::DBTraits> {
    public:
        uint64_t pad00[0x13700 / 8];
        EntryQueue<MyEntry> buckets[128];
        uint32_t uiWriteBucket;
    };

    template <class EntryT, class DB>
    class RHandleType;
}

extern BSResource::EntryDB<BGSBtrDB::DBTraits>* DAT_145a40070;

namespace BSResource {
    template <class EntryT, class DB>
    class RHandleType {
    public:
        EntryT* pEntry;
        void Release() {
            if (pEntry) {
                DB* db = DAT_145a40070;
                if (EntryDBBaseUtil::ReleaseEntryAction(pEntry)) {
                    uint32_t idx = db->uiWriteBucket + 0x7fu;
                    const uint32_t* pIdx = &idx;
                    db->buckets[*pIdx & 0x7fu].Push(pEntry);
                }
            }
        }
    };

    template <class HandleT, unsigned int COUNT>
    struct StreamerTraits {
        struct StreamRequest {
            uint64_t pad00[0x38 / 8];
            HandleT kHandle;
        };
    };
}

namespace BSTLocklessQueue {
    template <class T, unsigned int SIZE, unsigned int ALIGN>
    class PtrMultiProdCons {
    public:
        void Add(T* apItem);
    };
}

namespace BSResource {
    struct SlotInfo {
        BGSBtrDB::DBTraits::ArgsType kArgs;
        BSFixedString kName;
    };

    template <class HandleT, unsigned int COUNT>
    class Streamer {
    public:
        uint64_t pad00[0x2000 / 8];
        typename StreamerTraits<HandleT, COUNT>::StreamRequest kRequests[648];
        BSTLocklessQueue::PtrMultiProdCons<typename StreamerTraits<HandleT, COUNT>::StreamRequest, 1024, 0> kFreeRequests;
        uint8_t padC208[0x21F8];
        SlotInfo kInfos[648];

    private:
        void ReleaseRequest(typename StreamerTraits<HandleT, COUNT>::StreamRequest* apReq);
    };
}

typedef BSResource::RHandleType<BSResource::MyEntry, BSResource::EntryDB<BGSBtrDB::DBTraits> > MyHandle;

// src: PC_PDB_2019 0x1407bf750
template <>
void BSResource::Streamer<MyHandle, 512>::ReleaseRequest(BSResource::StreamerTraits<MyHandle, 512>::StreamRequest* apReq) {
    MyHandle kHandle = apReq->kHandle;
    apReq->kHandle.pEntry = 0;
    uint32_t uiIndex = static_cast<uint32_t>(apReq - kRequests);
    SlotInfo& rInfo = kInfos[uiIndex];
    rInfo.kName.~BSFixedString();
    rInfo.kArgs.~ArgsType();
    kFreeRequests.Add(apReq);
    kHandle.Release();
}
}   // namespace f4m_1407bf750

// @f4 0x1407bf910
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>   bstintrusiverbtree.h:204
namespace f4m_1407bf920 {
struct TaggedRBNode_1407bf920 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_1407bf920* left;
    TaggedRBNode_1407bf920* right;
    TaggedRBNode_1407bf920** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_1407bf920* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1407bf920*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_1407bf920* p) {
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

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove(TaggedRBNode_1407bf920** rootPtr, TaggedRBNode_1407bf920*& x, TaggedRBNode_1407bf920*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TaggedRBNode_1407bf920** rootPtr, TaggedRBNode_1407bf920*& x, TaggedRBNode_1407bf920*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_1407bf920(TaggedRBNode_1407bf920* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_1407bf920** rootPtr = node->rootPtr;
    TaggedRBNode_1407bf920* x;
    TaggedRBNode_1407bf920* xParent;
    TaggedRBNode_1407bf920* y = node;
    TaggedRBNode_1407bf920* cx;
    TaggedRBNode_1407bf920* cp;

    TaggedRBNode_1407bf920* left = node->left;
    TaggedRBNode_1407bf920* right = 0;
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
        TaggedRBNode_1407bf920* nodeParent = node->GetParent();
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
}   // namespace f4m_1407bf920

// @f4 0x1407bfab0
// BSTObjectArena<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1407bfac0 {
// One 1 KB block of the list; the link follows the payload.
struct ListBlock
{
    uint8_t payload[0x400];
    ListBlock* next;  // 0x400
};

// Singly linked list of blocks with a free list for reuse.
struct BlockList
{
    void* vtable;
    ListBlock* head;        // 0x08
    ListBlock** tailLink;   // 0x10
    ListBlock* tail;        // 0x18
    ListBlock* freeBlocks;  // 0x20
    ListBlock* readBlock;   // 0x28
    ListBlock* writeBlock;  // 0x30
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, ListBlock* block);

// Removes the first block; it is either released or kept on the free list.
void BSTObjectArena_RemoveHeadPage(BlockList* list, bool release)
{
    ListBlock* block = list->head;
    ListBlock* next = block->next;
    if (block == list->tail)
    {
        list->tailLink = &list->head;
        list->readBlock = 0;
        list->writeBlock = 0;
        list->tail = 0;
    }
    else
    {
        list->writeBlock = next;
    }

    if (release)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    }
    else
    {
        block->next = list->freeBlocks;
        list->freeBlocks = list->head;
    }
    list->head = next;
}
}   // namespace f4m_1407bfac0

// @f4 0x1407bfb30
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::RemoveTombst   bsresourceentrycache.h:881
namespace f4m_1407bfb40 {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor(void* q);
extern "C" uint8_t DAT_1436d4fc4;

struct _1407bfb40_Entry {
    uint32_t hash;
};

struct BSTScatterTable_1407bfb40 {
    uint64_t f00;
    _1407bfb40_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _1407bfb40_Page {
    _1407bfb40_Entry* items[128];
    _1407bfb40_Page* next;
};

struct _1407bfb40_Iter {
    _1407bfb40_Entry** cur;
    _1407bfb40_Page* page;

    _1407bfb40_Iter(_1407bfb40_Entry** c, _1407bfb40_Page* p) : cur(c), page(p) {}
    bool operator!=(const _1407bfb40_Iter& o) const { return cur != o.cur; }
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

struct _1407bfb40_Alloc {
    uint64_t unk00;
    _1407bfb40_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _1407bfb40_ChunkQueue {
    _1407bfb40_Alloc alloc;
    _1407bfb40_Page* head;
    _1407bfb40_Page** tailNext;
    _1407bfb40_Page* tail;
    _1407bfb40_Page* freeList;
    _1407bfb40_Entry** tailEnd;
    _1407bfb40_Entry** headPtr;
    uint32_t count;

    _1407bfb40_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_1407bfb40_ChunkQueue() {
        BSTObjectArena_dtor(this);
    }

    _1407bfb40_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _1407bfb40_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_1407bfb40_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_1407bfb40_Page));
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
                headPtr = (_1407bfb40_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _1407bfb40_Entry** EndPtr() const {
        _1407bfb40_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _1407bfb40_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _1407bfb40_Iter(EndPtr(), NULL)
            : _1407bfb40_Iter(head ? headPtr : NULL, head);
    }

    _1407bfb40_Iter End() const {
        return _1407bfb40_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_1407bfb40::RehashClearTombstones() {
    if (count != 0) {
        _1407bfb40_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _1407bfb40_Entry* const* slot = &buckets[i];
            _1407bfb40_Entry* e = *slot;
            if (e && e != (_1407bfb40_Entry*)&DAT_1436d4fc4) {
                _1407bfb40_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _1407bfb40_Iter it = queue.Begin();
        _1407bfb40_Iter end = queue.End();
        while (it != end) {
            _1407bfb40_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _1407bfb40_Entry** b = buckets;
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
}   // namespace f4m_1407bfb40

// @f4 0x1407bfe00
// BSResource::EntryDB<BGSBtrDB::DBTraits>::Request   bsresourceentrydb.h:1457
namespace f4m_1407bfe10 {
// BSResource_EntryDB_Request: forwards a request to BSResource_EntryDBBase_Request on the owner's member, adding a value that BSResource_ID_ctor builds in
// a local buffer; when the answer is 6, also calls the function the global DAT_1436d8c38 points to. Returns the answer.
// The owner, its member and the buffer are private stand-ins in own words.

struct Buffer
{
    uint8_t unknown000[0x10];
};

class Value;

struct Member
{
    uint8_t unknown000[0x8];
};

struct Owner
{
    uint8_t unknown000[0x100];
    Member member;
};

Value* BSResource_ID_ctor(Buffer* buffer);
uint32_t BSResource_EntryDBBase_Request(Member* member, void* first, Value* value, void* second, bool flag, uint32_t number, void* third);
extern void (*DAT_1436d8c38)();

uint32_t BSResource_EntryDB_Request(Owner* owner, void* first, void* second, bool flag, uint32_t number, void* third)
{
    Buffer buffer;
    uint32_t result = BSResource_EntryDBBase_Request(&owner->member, first, BSResource_ID_ctor(&buffer), second, flag, number, third);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_1407bfe10

// @f4 0x1407bfe90
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::Request   bsresourceentrydb.h:877
namespace f4m_1407bfea0 {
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
}   // namespace f4m_1407bfea0

// @f4 0x1407bff90
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::Request   bsresourceentrydb.h:1020
namespace f4m_1407bffa0 {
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
}   // namespace f4m_1407bffa0

// @f4 0x1407c0130
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::RequestEntry   bsresourceentrydb.h:696
namespace f4m_1407c0140 {
struct ResourceStream;
struct StreamBinding;
struct StreamRegistration;

enum StreamOpenStatus
{
    NoDeferredRegistration,
    OpenedSeparately
};

struct StreamRegistry
{
    int32_t BSResource_EntryDBBase_RequestEntry(const char* path, ResourceStream* stream,
        StreamBinding* binding, uint32_t priority, StreamRegistration& registration);
};

int32_t BSResource_EntryDBBaseUtil_RequestEntryAction(StreamRegistry* registry, ResourceStream* stream,
    StreamOpenStatus& openStatus, uint32_t priority);
StreamBinding* BSResource_RHandleType_op_assign_2(StreamBinding* binding, ResourceStream* stream);
int32_t BSResource_EntryDBBase_QueueToStreamer(StreamRegistry* registry, const char* path,
    ResourceStream* stream, uint32_t priority, StreamRegistration& registration);

int32_t StreamRegistry::BSResource_EntryDBBase_RequestEntry(const char* path, ResourceStream* stream,
    StreamBinding* binding, uint32_t priority, StreamRegistration& registration)
{
    StreamOpenStatus openStatus = NoDeferredRegistration;
    const int32_t result = BSResource_EntryDBBaseUtil_RequestEntryAction(this, stream, openStatus, priority);
    BSResource_RHandleType_op_assign_2(binding, stream);
    if (openStatus == OpenedSeparately)
        return BSResource_EntryDBBase_QueueToStreamer(this, path, stream, priority, registration);
    return result;
}
}   // namespace f4m_1407c0140

// @f4 0x1407c01c0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSB   bsresourcestreamer.h:478
namespace f4m_1407c01d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BtrStreaming {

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
    unsigned char arguments[RequestCapacity][40];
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

// src: RTTI and modding community. The BGSBtrDB entry database forwards its load-priority merge to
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

} // namespace BtrStreaming
}   // namespace f4m_1407c01d0

// @f4 0x1407c05b0
// BSTObjectArena<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Reserve   bstobjectarena.h:72
namespace f4m_1407c05c0 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1407c05c0

// @f4 0x1407c0640
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSB   bsresourcestreamer.h:325
namespace f4m_1407c0650 {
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
    uint8_t pad00000[0x13488];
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
}   // namespace f4m_1407c0650

// @f4 0x1407c06d0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSB   bsresourcestreamer.h:311
namespace f4m_1407c06e0 {
// addr: 0x1407c06e0
// src: PC_PDB_2019 0x1407c06e0
// src: public symbol name, PC_PDB_2019 0x1407c06e0

struct StreamRequest_1407c06e0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    StreamRequest_1407c06e0* pPad;
    StreamRequest_1407c06e0* pNext;
};

extern StreamRequest_1407c06e0 BSResource_StreamerTraits_MaxKeyValue;

struct StreamRequestKey_1407c06e0
{
    StreamRequest_1407c06e0* pReq;

    StreamRequestKey_1407c06e0(StreamRequest_1407c06e0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1407c06e0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

void BSTIntrusiveRBTree_Insert(StreamRequest_1407c06e0*& aprRoot, StreamRequest_1407c06e0* apNode, StreamRequest_1407c06e0*& aprCurr);

struct Streamer_1407c06e0
{
    uint8_t pad00000[0x13488];
    StreamRequest_1407c06e0* pRoot;
    StreamRequest_1407c06e0* pFirst;

    static const StreamRequestKey_1407c06e0& GetKey(StreamRequest_1407c06e0* apReq)
    {
        const StreamRequestKey_1407c06e0& kKey = apReq ? StreamRequestKey_1407c06e0(apReq) : StreamRequestKey_1407c06e0(&BSResource_StreamerTraits_MaxKeyValue);
        const StreamRequestKey_1407c06e0* pKey = &kKey;
        return *pKey;
    }

    void BSResource_Streamer_ScheduleRequestList(StreamRequest_1407c06e0*& apHead);
};

void Streamer_1407c06e0::BSResource_Streamer_ScheduleRequestList(StreamRequest_1407c06e0*& apHead)
{
    StreamRequest_1407c06e0* pReq = apHead;
    while (pReq)
    {
        StreamRequest_1407c06e0* pNext = pReq->pNext;
        StreamRequest_1407c06e0* pcurr;
        if (GetKey(pReq) < GetKey(pFirst))
            pFirst = pReq;
        BSTIntrusiveRBTree_Insert(pRoot, pReq, pcurr);
        pReq = pNext;
    }
    apHead = 0;
}
}   // namespace f4m_1407c06e0

// @f4 0x1407c0790
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>   bstintrusiverbtree.h:349
namespace f4m_1407c07a0 {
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
}   // namespace f4m_1407c07a0

// @f4 0x1407c08c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Search   bsresourceentrycache.h:814
namespace f4m_1407c08d0 {
struct HashKey_1407c08d0
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_1407c08d0** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_1407c08d0* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_1407c08d0** BSResource_REntryCache_Search(HashTable* table, const HashKey_1407c08d0* key, HashKey_1407c08d0* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_1407c08d0** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_1407c08d0** slot = &table->entries[index];
        HashKey_1407c08d0* entry = *slot;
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
}   // namespace f4m_1407c08d0

// @f4 0x1407c0ad0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSB   bsresourcestreamer.h:222
namespace f4m_1407c0ae0 {
struct Entry_1407c0ae0 { char pad[0x38]; uint64_t key; };

struct Table_1407c0ae0 {
    Entry_1407c0ae0* buckets[0x400];
    char pad[0x13498 - 0x2000];
    Entry_1407c0ae0* sentinel;
    uint32_t count;
};

Entry_1407c0ae0* BSResource_Streamer_TableFind(Table_1407c0ae0* self, uint64_t key)
{
    Entry_1407c0ae0* result = 0;
    uint32_t remaining = self->count;
    uint32_t idx = (key >> 4) & 0x3ff;
    uint32_t tries = 0x400;
    while (remaining != 0 && tries != 0) {
        Entry_1407c0ae0* e = self->buckets[idx];
        if (!e) {
            remaining = 0;
        } else if (e == self->sentinel) {
        } else if (e->key == key) {
            result = e;
            remaining = 0;
        } else {
            --remaining;
        }
        idx = (idx * 5 + 1) & 0x3ff;
        --tries;
    }
    return result;
}
}   // namespace f4m_1407c0ae0

// @f4 0x1407c0be0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,BSResource::DAP,64> >::TryAcquireWr   bsresourceentrycache.h:156
namespace f4m_1407c0bf0 {
// addr: 0x1414ae500
// src: reasoned

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSSafeSleep_1414ae500
{
    uint32_t retryCount;
};

struct CtrlValue_1414ae500
{
    volatile long raw;
};

struct REntryCache_1414ae500
{
    CtrlValue_1414ae500 ctrl;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl(REntryCache_1414ae500* cache, BSSafeSleep_1414ae500& sleep)
{
    CtrlValue_1414ae500 writeCtrl = { LONG_MIN };
    CtrlValue_1414ae500 soleReaderCtrl = { 1 };
    const bool acquired =
        _InterlockedCompareExchange(&cache->ctrl.raw, writeCtrl.raw, soleReaderCtrl.raw) == 1;
    if (!acquired)
    {
        _InterlockedDecrement(&cache->ctrl.raw);
        if (sleep.retryCount < 10000)
        {
            ++sleep.retryCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    else
    {
        _mm_mfence();
    }
    return acquired;
}
}   // namespace f4m_1407c0bf0

// @f4 0x1407c0ca0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSB   bsresourcestreamer.h:352
namespace f4m_1407c0cb0 {
struct Object;

struct Object
{
	char pad00[0x13490];
	unsigned __int64 u13490;
};

unsigned __int64 BSTIntrusiveRBTree_Iterate(unsigned __int64);
void BSTIntrusiveRBTree_Remove(unsigned __int64);

void BSResource_Streamer_UnscheduleRequest(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1 == apThis->u13490)
	{
	unsigned __int64 r0 = BSTIntrusiveRBTree_Iterate(auiArg1);
	apThis->u13490 = r0;
	}
	BSTIntrusiveRBTree_Remove(auiArg1);
}
}   // namespace f4m_1407c0cb0

// @f4 0x1407c0d10
// BSResource::EntryDB<BGSBtrDB::DBTraits>::UserFlush   bsresourceentrydb.h:1377
namespace f4m_1407c0d20 {
// Virtual slot 5 of BSResource::EntryDB<BGSBtrDB::DBTraits>: a stub that returns zero.
int BSResource_EntryDB_UserFlush()
{
	return 0;
}
}   // namespace f4m_1407c0d20

// @f4 0x1407c0d20
// BSResource::EntryDB<BGSBtrDB::DBTraits>::WaitFor   bsresourceentrydb.h:1551
namespace f4m_1407c0d30 {
struct RefOwner;

bool BSResource_EntryDBBaseUtil_WaitForEntry(void* ref, bool flag, uint32_t type, void* owner);
void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, void* ref, void* owner);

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
            BSResource_EntryDBBase_ForceLoadEntry_3(&owner->list, ref, owner);
        }
        uint32_t v = *(uint32_t*)((uint8_t*)ref + 0xc) & 0x70000000;
        if (v == 0x30000000 || v == 0x40000000)
            result = 0;
    }
    return result;
}
}   // namespace f4m_1407c0d30

// @f4 0x142a672f0
// BGSBtrDB::`dynamic initializer for 'BtrID''   bgsterrainchunk.cpp:552
namespace f4m_142a67300 {
extern unsigned char BtrID_f[];
void BSResource_ID_ctor(void*, const char*);

void BGSBtrDB_init_BtrID()
{
    BSResource_ID_ctor(BtrID_f, ".btr");
}
}   // namespace f4m_142a67300

// @f4 0x142a67310
// `anonymous namespace'::`dynamic initializer for 'DetailNormalTextureHandle''   bgsterrainchunk.cpp:43
namespace f4m_142a67320 {
void destroy_DetailNormalTextureHandle();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_DetailNormalTextureHandle()
{
    atexit_f(destroy_DetailNormalTextureHandle);
}
}   // namespace f4m_142a67320

// @f4 0x142a67320
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a67330 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a67330

// @f4 0x142a67330
// `anonymous namespace'::`dynamic initializer for 'NoiseTextureHandle''   bgsterrainchunk.cpp:42
namespace f4m_142a67340 {
void destroy_NoiseTextureHandle();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_NoiseTextureHandle()
{
    atexit_f(destroy_NoiseTextureHandle);
}
}   // namespace f4m_142a67340

// @f4 0x142bbea70
// `anonymous namespace'::`dynamic atexit destructor for 'DetailNormalTextureHandle''
namespace f4m_142bbea80 {
struct EntryQueue_142bfc610 {
    void BSResource_EntryQueue_Push_2(void* apEntry);
};

struct EntryDB_142bfc610 {
    uint8_t pad0[0x22d00];
    uint32_t uiQueueIndex;
};

extern EntryDB_142bfc610* DAT_1458d0800;
extern void* DAT_145a40038;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);

void destroy_DetailNormalTextureHandle()
{
    void* pEntry = DAT_145a40038;
    if (pEntry) {
        EntryDB_142bfc610* pDB = DAT_1458d0800;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 63;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~63u);
            ((EntryQueue_142bfc610*)&((void**)pDB)[uiSlot + uiSlot * 2 + 17632])[0].BSResource_EntryQueue_Push_2(pEntry);
        }
    }
}
}   // namespace f4m_142bbea80

// @f4 0x142bbead0
// `anonymous namespace'::`dynamic atexit destructor for 'NoiseTextureHandle''
namespace f4m_142bbeae0 {
struct EntryQueue_142bfc610 {
    void BSResource_EntryQueue_Push_2(void* apEntry);
};

struct EntryDB_142bfc610 {
    uint8_t pad0[0x22d00];
    uint32_t uiQueueIndex;
};

extern EntryDB_142bfc610* DAT_1458d0800;
extern void* DAT_145a40030;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);

void destroy_NoiseTextureHandle()
{
    void* pEntry = DAT_145a40030;
    if (pEntry) {
        EntryDB_142bfc610* pDB = DAT_1458d0800;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 63;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~63u);
            ((EntryQueue_142bfc610*)&((void**)pDB)[uiSlot + uiSlot * 2 + 17632])[0].BSResource_EntryQueue_Push_2(pEntry);
        }
    }
}
}   // namespace f4m_142bbeae0

// @f4 0x142bbeb30
// `BGSTerrainChunk::BGSTerrainChunk'::`2'::`dynamic atexit destructor for 'chunkname''
namespace f4m_142bbeb40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char chunkname_f;
void BSFixedString_dtor(void *object);

void BGSTerrainChunk_2_destroy_chunkname() { BSFixedString_dtor(&chunkname_f); }
}   // namespace f4m_142bbeb40

// @f4 0x142bbeb40
// `BGSTerrainChunk::BGSTerrainChunk'::`2'::`dynamic atexit destructor for 'landname''
namespace f4m_142bbeb50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char landname_f;
void BSFixedString_dtor(void *object);

void BGSTerrainChunk_2_destroy_landname() { BSFixedString_dtor(&landname_f); }
}   // namespace f4m_142bbeb50

// @f4 0x142bbeb50
// `BGSTerrainChunk::BGSTerrainChunk'::`2'::`dynamic atexit destructor for 'watername''
namespace f4m_142bbeb60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char watername_f;
void BSFixedString_dtor(void *object);

void BGSTerrainChunk_2_destroy_watername() { BSFixedString_dtor(&watername_f); }
}   // namespace f4m_142bbeb60
