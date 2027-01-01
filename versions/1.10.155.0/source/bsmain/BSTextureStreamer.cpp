#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <string.h>
#include <stdlib.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSFixedString.h"
#include <atomic>
#include <windows.h>
#include "BSTEventSink.h"
#include <Windows.h>
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "NiPointer_NiTexture.h"
#include <memory>
#include <math.h>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141caeb20
// BSTextureStreamer::ChunkDesc::ChunkDesc   bstexturestreamer.cpp:90
namespace f4m_141caeb30 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" TargetStruct* BSTextureStreamer_ChunkDesc_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_141caeb30

// @f4 0x141caeb40
// BSTextureStreamer::ChunkDesc::ChunkDesc   bstexturestreamer.cpp:98
namespace f4m_141caeb50 {
struct DataBlock
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint16_t unk10;
    uint16_t unk12;
};

extern "C" DataBlock* BSTextureStreamer_ChunkDesc_ctor_2(DataBlock* self, DataBlock* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;
    self->unk0c = source->unk0c;
    self->unk10 = source->unk10;
    self->unk12 = source->unk12;

    return self;
}
}   // namespace f4m_141caeb50

// @f4 0x141caeb70
// BSTextureStreamer::ChunkDesc::~ChunkDesc   bstexturestreamer.cpp:101
namespace f4m_141caeb80 {
// Does nothing (an empty override or callback).
void BSTextureStreamer_ChunkDesc_dtor()
{
}
}   // namespace f4m_141caeb80

// @f4 0x141caeb80
// BSTextureStreamer::ChunkDesc::operator=   bstexturestreamer.cpp:104
namespace f4m_141caeb90 {
struct DataBlock
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint16_t unk10;
    uint16_t unk12;
};

extern "C" DataBlock* BSTextureStreamer_ChunkDesc_op_assign(DataBlock* self, DataBlock* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;
    self->unk0c = source->unk0c;
    self->unk10 = source->unk10;
    self->unk12 = source->unk12;

    return self;
}
}   // namespace f4m_141caeb90

// @f4 0x141caebb0
// BSTextureStreamer::TextureDescHeader::TextureDescHeader   bstexturestreamer.cpp:117
namespace f4m_141caebc0 {
// The four fields this routine writes, back to back with nothing between them: eight bytes, four bytes,
// and two two-byte fields.
struct Block
{
    unsigned long long at0;
    unsigned int at8;
    unsigned short atC;
    unsigned short atE;
};

// BSTextureStreamer_TextureDescHeader_ctor  // src: unknown
//
// Starts the block over: the eight-byte field at the front, the four-byte field below it and the first
// of the two two-byte fields are all set to zero - one zero value, each field written at its own width -
// and the last two bytes take the incoming value instead. Then the block is handed back to the caller,
// the same block it came in as: nothing here copies or reallocates it, and nothing reads it before
// overwriting it, so this fills the block out rather than amending what it already held. The eight
// bytes at the front go as one value, the four below them as one value, and the last four as two
// two-byte writes, which is the widest way each of these fields can be written.
Block* BSTextureStreamer_TextureDescHeader_ctor(Block* block, unsigned short value)
{
    unsigned long long& head = block->at0;
    head = 0;
    block->at8 = 0;
    block->atC = 0;
    block->atE = value;
    return block;
}
}   // namespace f4m_141caebc0

// @f4 0x141caebd0
// BSTextureStreamer::TextureDescHeader::TextureDescHeader   bstexturestreamer.cpp:125
namespace f4m_141caebe0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
	unsigned short ue;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
	unsigned short ue;
};



Object* BSTextureStreamer_TextureDescHeader_ctor_2(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = (unsigned char)apArg1->uc;
	apThis->ud = (unsigned char)apArg1->ud;
	apThis->ue = (unsigned short)apArg1->ue;
	return apThis;
}
}   // namespace f4m_141caebe0

// @f4 0x141caec00
// BSTextureStreamer::TextureDescHeader::~TextureDescHeader   bstexturestreamer.cpp:129
namespace f4m_141caec10 {
// Does nothing (an empty override or callback).
void BSTextureStreamer_TextureDescHeader_dtor()
{
}
}   // namespace f4m_141caec10

// @f4 0x141caec10
// BSTextureStreamer::TextureDescHeader::operator=   bstexturestreamer.cpp:141
namespace f4m_141caec20 {
struct FUN_141caec20_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint16_t unk0e;
};

extern "C" FUN_141caec20_Struct* BSTextureStreamer_TextureDescHeader_op_assign(FUN_141caec20_Struct* self, FUN_141caec20_Struct* src)
{
    self->unk08 = src->unk08;
    uint64_t packed = (static_cast<uint64_t>(src->unk04) << 32) | src->unk00;
    self->unk00 = static_cast<uint32_t>(packed);
    self->unk04 = static_cast<uint32_t>(packed >> 32);
    self->unk0c = src->unk0c;
    self->unk0d = src->unk0d;
    self->unk0e = src->unk0e;
    return self;
}
}   // namespace f4m_141caec20

// @f4 0x141caec50
// BSTextureStreamer::TextureDescHeader::QChunkA   bstexturestreamer.cpp:133
namespace f4m_141caec60 {
// Returns a pointer to data embedded in the object: the 16-bit relative
// offset stored at +0xE is added to the object's base address.
void* BSTextureStreamer_TextureDescHeader_QChunkA(void* obj)
{
    return (char*)obj + *(uint16_t*)((char*)obj + 0xE);
}
}   // namespace f4m_141caec60

// @f4 0x141caec60
// BSTextureStreamer::TextureDescHeader::QChunkA   bstexturestreamer.cpp:137
namespace f4m_141caec70 {
// An entry of a small record holder: the 16-bit field offsets from the
// entry's base to its record buffer.
struct RecordEntry
{
    void*          unk00;
    int            unk08;
    unsigned short unk0C;
    unsigned short unk0E;
};

static_assert(offsetof(RecordEntry, unk0E) == 0xE, "");

// Returns the entry's record buffer.
unsigned char* BSTextureStreamer_TextureDescHeader_QChunkA_2(RecordEntry* entry)
{
    return (unsigned char*)entry + entry->unk0E;
}
}   // namespace f4m_141caec70

// @f4 0x141caec70
// BSTextureStreamer::CopyChunkData   bstexturestreamer.cpp:149
namespace f4m_141caec80 {
struct Entry_141caec80
{
    uint64_t a;         // 0x00
    uint32_t b;         // 0x08
    uint32_t c;         // 0x0c
    uint16_t d;         // 0x10
    uint16_t e;         // 0x12
    char pad14[4];
};

struct Block_141caec80
{
    char pad00[0xd];
    uint8_t count;              // 0x0d
    uint16_t offset;            // 0x0e

    Entry_141caec80* entries() { return (Entry_141caec80*)((char*)this + offset); }
};

void BSTextureStreamer_CopyChunkData(Block_141caec80* dst, Block_141caec80* src)
{
    Entry_141caec80* d = dst->entries();
    Entry_141caec80* s = src->entries();
    uint32_t count = src->count;
    if (count)
    {
        uint64_t n = count;
        do
        {
            Entry_141caec80* p = d++;
            p->a = s->a;
            p->b = s->b;
            p->c = s->c;
            p->d = s->d;
            p->e = s->e;
            ++s;
        } while (--n);
    }
}
}   // namespace f4m_141caec80

// @f4 0x141caecd0
// BSTextureStreamer::TextureModifyBatch::TextureModifyBatch   bstexturestreamer.cpp:2533
namespace f4m_141caece0 {
// name: vtable ??_7TextureModifyBatch@BSTextureStreamer@@6B@

extern const void* const DAT_142e2ef68[];

// src: RTTI BSTextureStreamer::TextureModifyBatch (constructor)
namespace BSTextureStreamer {
class TextureModifyBatch {
public:
    TextureModifyBatch();

    const void* const* vtable;
    void* listHead;
    void* listTail;
};
}

BSTextureStreamer::TextureModifyBatch::TextureModifyBatch()
{
    vtable = DAT_142e2ef68;
    listHead = 0;
    listTail = &listHead;
}
}   // namespace f4m_141caece0

// @f4 0x141caed00
// BSTextureStreamer::TextureModifyBatch::~TextureModifyBatch   bstexturestreamer.cpp:2535
namespace f4m_141caed10 {
// The destructor of BSTextureStreamer::TextureModifyBatch: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSTextureStreamer {
// src: RTTI
class TextureModifyBatch {
public:
    virtual ~TextureModifyBatch();
};
}

BSTextureStreamer::TextureModifyBatch::~TextureModifyBatch()
{
}
}   // namespace f4m_141caed10

// @f4 0x141caed20
// BSTextureStreamer::TextureModifyBatch::AllocRequest   bstexturestreamer.cpp:3414
namespace f4m_141caed30 {
extern unsigned __int64 DAT_145fff158;
void BSTLocklessQueue_PtrMultiProdCons_Next(unsigned __int64);

void BSTextureStreamer_TextureModifyBatch_AllocRequest()
{
	BSTLocklessQueue_PtrMultiProdCons_Next(DAT_145fff158 + 0x90280);
}
}   // namespace f4m_141caed30

// @f4 0x141caed40
// BSTextureStreamer::CreateTextureModifyBatchNoLimit   bstexturestreamer.cpp:3421
namespace f4m_141caed50 {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// A list with a few counters, as the batch keeps it.
struct BSTextureStreamer_Queue
{
    BSTextureStreamer_Queue() : head(NULL), tail(&head), unk10(NULL), unk18(NULL), unk20(NULL), unk28(NULL), unk30(0) {}
    void*    head; // 0x00
    void**   tail; // 0x08
    void*    unk10;
    void*    unk18;
    void*    unk20;
    void*    unk28;
    uint32_t unk30;
};

extern void* DAT_142e2f0f0[]; // ??_7TextureModifyBatchNoLimit@BSTextureStreamer@@6B@

namespace BSTextureStreamer
{
    // src: RTTI
    // The part set up before the members: the list head and the vtable.
    struct TextureModifyBatchNoLimit_Head
    {
        TextureModifyBatchNoLimit_Head() throw()
        {
            head = NULL;
            tail = &head;
            vtable = DAT_142e2f0f0;
        }
        void** vtable; // 0x00
        void*  head;   // 0x08
        void** tail;   // 0x10
    };

    class TextureModifyBatchNoLimit : public TextureModifyBatchNoLimit_Head
    {
    public:
        TextureModifyBatchNoLimit() throw() : unk50(NULL), unk58(NULL), unk60(false) {}

        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void  operator delete(void*) {}

        static void BSTextureStreamer_CreateTextureModifyBatchNoLimit(TextureModifyBatchNoLimit** out);

        BSTextureStreamer_Queue queue;  // 0x18
        void* unk50;
        void* unk58;
        bool  unk60;
    };

    // Creates a batch.
    void TextureModifyBatchNoLimit::BSTextureStreamer_CreateTextureModifyBatchNoLimit(TextureModifyBatchNoLimit** out)
    {
        *out = new TextureModifyBatchNoLimit;
    }
}
}   // namespace f4m_141caed50

// @f4 0x141caede0
// BSTextureStreamer::InitSDM   bstexturestreamer.cpp:2538
namespace f4m_141caedf0 {
extern unsigned char DAT_145fff160[];
extern void* DAT_145fff158;
void* BSTextureStreamer_Manager_ctor(void*);

void BSTextureStreamer_InitSDM()
{
    if (DAT_145fff158 == 0)
    {
        DAT_145fff158 = BSTextureStreamer_Manager_ctor(DAT_145fff160);
    }
}
}   // namespace f4m_141caedf0

// @f4 0x141caee10
// BSTextureStreamer::KillSDM   bstexturestreamer.cpp:2543
namespace f4m_141caee20 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145fff158;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTextureStreamer_KillSDM() {
    if (DAT_145fff158) {
        DAT_145fff158->Destroy(false);
        DAT_145fff158 = nullptr;
    }
}
}   // namespace f4m_141caee20

// @f4 0x141caee40
// BSTextureStreamer::RefreshFromSources   bstexturestreamer.cpp:2548
namespace f4m_141caee50 {
extern void* DAT_145fff158;
void BSTextureStreamer_Manager_Refresh(void*);

void BSTextureStreamer_RefreshFromSources()
{
    BSTextureStreamer_Manager_Refresh(DAT_145fff158);
}
}   // namespace f4m_141caee50

// @f4 0x141caee60
// BSTextureStreamer::GetDesc   bstexturestreamer.cpp:2556
namespace f4m_141caee70 {
extern void* DAT_145fff158;
void BSTextureStreamer_Manager_GetDesc(void*, void*, void*);

void BSTextureStreamer_GetDesc(void* apArg1, void* apArg2)
{
    BSTextureStreamer_Manager_GetDesc(DAT_145fff158, apArg1, apArg2);
}
}   // namespace f4m_141caee70

// @f4 0x141caee80
// BSTextureStreamer::ExistsIn   bstexturestreamer.cpp:2563
namespace f4m_141caee90 {
extern void* DAT_145fff158;
void BSTextureStreamer_Manager_ExistsIn(void*, void*);

void BSTextureStreamer_ExistsIn(void* apArg1)
{
    BSTextureStreamer_Manager_ExistsIn(DAT_145fff158, apArg1);
}
}   // namespace f4m_141caee90

// @f4 0x141caeea0
// BSTextureStreamer::DemandLoadForHandle   bstexturestreamer.cpp:2586
namespace f4m_141caeeb0 {
// Forwards the call to the manager singleton.

struct Manager
{
	void* BSTextureStreamer_Manager_Demand(void* a_first, void* a_second, void* a_third, bool a_flag, int32_t a_value, bool a_option);
};

extern Manager* DAT_145fff158;

void* BSTextureStreamer_DemandLoadForHandle(void* a_first, void* a_second, void* a_third, bool a_flag, int32_t a_value, bool a_option)
{
	return DAT_145fff158->BSTextureStreamer_Manager_Demand(a_first, a_second, a_third, a_flag, a_value, a_option);
}
}   // namespace f4m_141caeeb0

// @f4 0x141caeee0
// BSTextureStreamer::RequestLoadForHandle   bstexturestreamer.cpp:2575
namespace f4m_141caeef0 {
extern unsigned __int64 DAT_145fff158;
void BSTextureStreamer_Manager_Request(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned int, unsigned char);

void BSTextureStreamer_RequestLoadForHandle(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned int auiArg4, unsigned int auiArg5, unsigned char auiArg6)
{
	BSTextureStreamer_Manager_Request(DAT_145fff158, auiArg0, auiArg1, auiArg2, (unsigned char)auiArg3, (unsigned int)auiArg4, (unsigned int)auiArg5, (unsigned char)((unsigned char)auiArg6));
}
}   // namespace f4m_141caeef0

// @f4 0x141caef30
// BSTextureStreamer::WaitForStreamedHandle   bstexturestreamer.cpp:2599
namespace f4m_141caef40 {
extern void* DAT_145fff158;
void BSTextureStreamer_Manager_WaitForStreamedHandle(void*, void*);

void BSTextureStreamer_WaitForStreamedHandle(void* apArg1)
{
    BSTextureStreamer_Manager_WaitForStreamedHandle(DAT_145fff158, apArg1);
}
}   // namespace f4m_141caef40

// @f4 0x141caef50
// BSTextureStreamer::EscalateHandle   bstexturestreamer.cpp:2592
namespace f4m_141caef60 {
extern void *DAT_145fff158;
void BSTextureStreamer_Manager_EscalateHandle(void *global, void *object);

void BSTextureStreamer_EscalateHandle(void *object) {
  void *global = DAT_145fff158;
  BSTextureStreamer_Manager_EscalateHandle(global, object);
}
}   // namespace f4m_141caef60

// @f4 0x141caef70
// BSTextureStreamer::BeginBatch   bstexturestreamer.cpp:2605
namespace f4m_141caef80 {
struct Node_141caef80 {
    void* next;  // 00
};

struct List_141caef80 {
    void* vtable;           // 00
    Node_141caef80 head;    // 08
    Node_141caef80* tail;   // 10
};

// src: reasoned; empties the list (tail points at the head, head next null). Name unknown.
void BSTextureStreamer_BeginBatch(List_141caef80* list)
{
    list->tail = &list->head;
    list->head.next = 0;
}
}   // namespace f4m_141caef80

// @f4 0x141caef90
// BSTextureStreamer::TryAddToBatch   bstexturestreamer.cpp:2614
namespace f4m_141caefa0 {
extern void* DAT_145fff158;  // the global manager

bool BSTextureStreamer_Manager_TryAddToBatch(void* manager, void* a, void* b, void* c, int d);

// src: reasoned; asks the global manager through BSTextureStreamer_Manager_TryAddToBatch and adds 1 to *count when it succeeds. Name unknown.
void BSTextureStreamer_TryAddToBatch(void* a, void* b, void* c, int* count, int d)
{
    bool found = BSTextureStreamer_Manager_TryAddToBatch(DAT_145fff158, a, b, c, d);
    *count += found;
}
}   // namespace f4m_141caefa0

// @f4 0x141caefd0
// BSTextureStreamer::SubmitBatch   bstexturestreamer.cpp:2623
namespace f4m_141caefe0 {
extern "C" void* DAT_145fff158;
extern "C" void* imp_SetEvent;
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(void* self, void* ptr);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct Cls_141caefe0 {
    uint8_t unk00[8];
    void* field08;
    void* field10;
};

extern "C" bool BSTextureStreamer_SubmitBatch(Cls_141caefe0* self)
{
    void* ptr = self->field08;
    uint8_t* base = static_cast<uint8_t*>(DAT_145fff158);
    void** slot = &self->field08;
    if (ptr != nullptr) {
        BSTLocklessQueue_PtrMultiProdCons_Add(base + 0x88080, ptr);
        self->field10 = slot;
        *slot = nullptr;
        SetEvent(*reinterpret_cast<void**>(base + 0x98da0));
    }
    return true;
}
}   // namespace f4m_141caefe0

// @f4 0x141caf040
// BSTextureStreamer::ReleaseBatch   bstexturestreamer.cpp:2629
namespace f4m_141caf050 {
extern void* DAT_145fff158;
void BSTextureStreamer_Manager_ReleaseBatch(void*, void*);

void BSTextureStreamer_ReleaseBatch(void* apArg1)
{
    BSTextureStreamer_Manager_ReleaseBatch(DAT_145fff158, apArg1);
}
}   // namespace f4m_141caf050

// @f4 0x141caf060
// BSTextureStreamer::RequestLoadForArraySlice   bstexturestreamer.cpp:2640
namespace f4m_141caf070 {
extern unsigned __int64 DAT_145fff158;
void BSTextureStreamer_Manager_RequestLoadForArraySlice(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned __int64);

void BSTextureStreamer_RequestLoadForArraySlice(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned __int64 auiArg4)
{
	BSTextureStreamer_Manager_RequestLoadForArraySlice(DAT_145fff158, auiArg0, auiArg1, (unsigned int)auiArg2, (unsigned int)auiArg3, auiArg4);
}
}   // namespace f4m_141caf070

// @f4 0x141caf0c0
// BSTextureStreamer::RequestPrefetch   bstexturestreamer.cpp:2658
namespace f4m_141caf0d0 {
extern void* DAT_145fff158;
void BSTextureStreamer_Manager_RequestPrefetch(void*, void*, int, int);

void BSTextureStreamer_RequestPrefetch(void* apArg1, int apArg2, int apArg3)
{
    BSTextureStreamer_Manager_RequestPrefetch(DAT_145fff158, apArg1, apArg2, apArg3);
}
}   // namespace f4m_141caf0d0

// @f4 0x141caf0e0
// BSTextureStreamer::GetChunkUncompressedSizesFromStream   bstexturestreamer.cpp:3219
namespace f4m_141caf0f0 {
struct Object;
struct Arg2;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x28];
	unsigned int u40;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg1
{
	unsigned __int64 u0;
};



void BSTextureStreamer_GetChunkUncompressedSizesFromStream(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg2->u0 = apThis->u40;
	unsigned __int64 v0 = apThis->u10;
	apArg1->u0 = v0;
}
}   // namespace f4m_141caf0f0

// @f4 0x141caf100
// BSTextureStreamer::GetAvailableMipsFromStream   bstexturestreamer.cpp:3228
namespace f4m_141caf110 {
struct Entry_141caf110 {
    char unk00[0x10];
    unsigned short first;   // 10
    unsigned short second;  // 12
    char unk14[4];
};

struct Object_141caf110 {
    char unk00[8];
    Entry_141caf110* entries;  // 08
    char unk10[0x3c];
    unsigned int indexA;       // 4c
    unsigned int indexB;       // 50
};

// src: reasoned; reads the first value of entry indexA and the second value of entry indexB. Name unknown.
void BSTextureStreamer_GetAvailableMipsFromStream(Object_141caf110* object, unsigned int* first, unsigned int* second)
{
    *first = object->entries[object->indexA].first;
    *second = object->entries[object->indexB].second;
}
}   // namespace f4m_141caf110

// @f4 0x141caf130
// BSTextureStreamer::ReadMipsToTexture   bstexturestreamer.cpp:3237
namespace f4m_141caf140 {
struct Owner_FUN_141caf140;

void BSTextureStreamer_PreloadState_ReadMipsToTexture(void* a, Owner_FUN_141caf140* self, void* arg);
void BSTextureStreamer_ReadState_ReadMipsToTexture(void* a, Owner_FUN_141caf140* self, void* arg);

struct Owner_FUN_141caf140
{
    char pad0[0x18];
    void* first;    // 0x18
    void* second;   // 0x20

    void BSTextureStreamer_ReadMipsToTexture(void* arg);
};

void Owner_FUN_141caf140::BSTextureStreamer_ReadMipsToTexture(void* arg)
{
    if (first)
        BSTextureStreamer_PreloadState_ReadMipsToTexture(first, this, arg);
    else if (second)
        BSTextureStreamer_ReadState_ReadMipsToTexture(second, this, arg);
}
}   // namespace f4m_141caf140

// @f4 0x141caf170
// BSTextureStreamer::BeginMipIteration   bstexturestreamer.cpp:3255
namespace f4m_141caf180 {
// One 0x18-byte entry of the animation table.  src: reasoned name
struct Entry {
    char pad00[0x10];
    uint16_t field10;   // +0x10
    uint16_t field12;   // +0x12
    char pad14[4];
};

// The animation state.  src: reasoned name
struct State {
    char pad00[8];
    Entry* entries;     // +0x08
    char pad10[8];
    void* field18;      // +0x18
    void* field20;      // +0x20
    char pad28[0x1c];
    uint32_t field44;   // +0x44
    uint32_t field48;   // +0x48
    uint32_t field4c;   // +0x4c
    uint32_t field50;   // +0x50
};

extern "C" bool BSTextureStreamer_PreloadState_BeginMipIteration(void* owner, State* self);
extern "C" bool BSTextureStreamer_ReadState_BeginMipIteration(void* owner, State* self);

// Reports the current frame's two 16-bit values and the frame advance result.
// src: reasoned name
bool BSTextureStreamer_BeginMipIteration(State* self, uint32_t* frame, uint32_t* value)
{
    Entry* entries = self->entries;
    bool advanced = false;

    uint32_t index = self->field4c;
    uint16_t current = entries[index].field10;
    self->field44 = 0;
    self->field48 = current;

    uint32_t nextIndex = self->field50;
    *value = entries[nextIndex].field12;

    if (self->field18 != NULL)
        advanced = BSTextureStreamer_PreloadState_BeginMipIteration(self->field18, self);
    else if (self->field20 != NULL)
        advanced = BSTextureStreamer_ReadState_BeginMipIteration(self->field20, self);

    *frame = self->field48;

    return advanced;
}
}   // namespace f4m_141caf180

// @f4 0x141caf290
// BSTextureStreamer::SetThreadAffinityEnabled   bstexturestreamer.cpp:3311
namespace f4m_141caf2a0 {
// Does nothing (an empty override or callback).
void BSTextureStreamer_SetThreadAffinityEnabled()
{
}
}   // namespace f4m_141caf2a0

// @f4 0x141caf2a0
// BSTextureStreamer::CanUseHardwareDecompression   bstexturestreamer.cpp:56
namespace f4m_141caf2b0 {
// Always false (a trivial override).
bool BSTextureStreamer_CanUseHardwareDecompression()
{
    return false;
}
}   // namespace f4m_141caf2b0

// @f4 0x141caf2b0
// BSTextureStreamer::PreloadState::ReadMipsToTexture   bstexturestreamer.cpp:2666
namespace f4m_141caf2c0 {
namespace BSTextureStreamer {

class StreamDetailI {
public:
    virtual ~StreamDetailI();
    virtual void Reserved01() = 0;
    virtual void SetOutputSize(unsigned size) = 0;
    virtual void SetInputSize(unsigned size) = 0;
    virtual void Reserved04() = 0;
    virtual bool HasInput() = 0;
    virtual void SetInput(const char* data) = 0;
    virtual void Reserved07() = 0;
    virtual void Uninitialize() = 0;
    virtual bool Reset() = 0;
    virtual size_t GetOutputPosition() = 0;
    virtual void SetOutput(char* data) = 0;
    virtual bool Read() = 0;

    bool needsShadowBuffer;
};

struct MipChunk {
    uint64_t fileOffset;
    unsigned packedSize;
    unsigned unpackedSize;
    unsigned short firstMip;
    unsigned short lastMip;
};

struct Stream {
    StreamDetailI* detail;
    const MipChunk* chunks;
    const unsigned* outputSizes;
    char unknownStreamState[0x2c];
    unsigned currentChunk;
    unsigned currentMip;
    unsigned firstRequestedChunk;
    unsigned lastRequestedChunk;
};

bool DecompressThroughShadowBuffer(Stream& stream, char*& destination);

class PreloadState {
public:
    bool ReadMipsToTexture(Stream& stream, char* destination);

private:
    const char* input;
    const char* currentInput;
};

// src: PC_PDB_2019 0x141caf2c0
bool PreloadState::ReadMipsToTexture(Stream& stream, char* destination)
{
    char* output = destination;
    stream.currentChunk = 0;
    currentInput = input;
    bool success = true;
    if (stream.currentChunk < stream.firstRequestedChunk) {
        do {
            output += stream.outputSizes[stream.currentChunk++];
        } while (stream.currentChunk < stream.firstRequestedChunk);
        destination = output;
    }

    const unsigned lastChunk = stream.lastRequestedChunk;
    while (stream.currentChunk <= lastChunk && success) {
        stream.detail->SetInputSize(stream.chunks[stream.currentChunk].packedSize);
        stream.detail->SetInput(currentInput);
        if (!stream.detail->needsShadowBuffer) {
            stream.detail->SetOutput(output);
            success = stream.detail->Read();
            output += stream.outputSizes[stream.currentChunk];
            destination = output;
        } else {
            success = DecompressThroughShadowBuffer(stream, destination);
            output = destination;
        }

        currentInput += stream.chunks[stream.currentChunk].packedSize;
        ++stream.currentChunk;
        stream.detail->Reset();
        stream.detail->SetOutputSize(0);
    }
    return success;
}

}
}   // namespace f4m_141caf2c0

// @f4 0x141caf3e0
// BSTextureStreamer::PreloadState::BeginMipIteration   bstexturestreamer.cpp:2721
namespace f4m_141caf3f0 {
struct Entry_141caf3f0
{
    uint64_t unk00;
    uint32_t size;  // 0x08
    uint32_t unk0C;
    uint64_t unk10;
};

struct Sink_141caf3f0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void Begin(uint32_t size); // slot 3
    virtual void unk04();
    virtual void unk05();
    virtual void Write(void* data);    // slot 6

    bool direct; // 0x08
};

struct Context_141caf3f0
{
    Sink_141caf3f0*  sink;    // 0x00
    Entry_141caf3f0* entries; // 0x08
    uint8_t          unk10[0x34];
    uint32_t         index;   // 0x44
    uint32_t         unk48;
    uint32_t         count;   // 0x4C
};

struct Buffer_141caf3f0
{
    bool BSTextureStreamer_PreloadState_BeginMipIteration(Context_141caf3f0* context);

    void*    start;   // 0x00
    void*    current; // 0x08
    uint64_t unk10;
    void*    copy;    // 0x18
};

// Rewinds the buffer and writes it to the context's sink, through a copy when the sink is not direct.
bool Buffer_141caf3f0::BSTextureStreamer_PreloadState_BeginMipIteration(Context_141caf3f0* context)
{
    context->index = 0;
    current = start;
    while (context->index < context->count)
    {
        ++context->index;
    }
    context->sink->Begin(context->entries[context->index].size);
    context->sink->Write(current);
    if (!context->sink->direct)
    {
        uint32_t size = context->entries[context->index].size;
        memcpy_s(copy, size, current, size);
        context->sink->Write(copy);
    }
    return true;
}
}   // namespace f4m_141caf3f0

// @f4 0x141caf480
// BSTextureStreamer::PreloadState::ReadNextMip   bstexturestreamer.cpp:2751
namespace f4m_141caf490 {
namespace BSTextureStreamer {

struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};

class StreamDetailI {
public:
    virtual ~StreamDetailI();
    virtual void vfn1();
    virtual void ResetInput(uint32_t);
    virtual void SetAvailIn(uint32_t);
    virtual void SetAvailOut(uint32_t);
    virtual bool HasAvailIn() const;
    virtual void SetNextIn(void*);
    virtual void vfn7();
    virtual void vfn8();
    virtual void ResetStream();
    virtual size_t GetTotalOut() const;
    virtual void SetNextOut(void*);
    virtual bool Decompress();

    bool isSoftware;
};

struct PreloadState;
struct ReadState;
class BSEventFlag;

struct Stream {
    StreamDetailI* pStreamDetail;
    const ChunkDesc* pChunkA;
    const uint32_t* puiUncompressedSizesA;
    PreloadState* pPreload;
    ReadState* pRead;
    BSEventFlag* pEventFlag;
    void* pShadowBuffer;
    uint32_t uiShadowBufferSize;
    uint32_t uiShadowAvail;
    uint32_t uiChunkCount;
    uint32_t uiCurrentChunk;
    uint32_t uiCurrentMip;
    uint32_t uiFirstAvailChunk;
    uint32_t uiLastAvailChunk;
};

struct PreloadState {
    void* pInputBuffer;
    char* pInputPos;
    char* pShadowPos;
    void* pShadowBuffer;

    bool ReadNextMip(Stream& arStream, void* apDest, size_t auiDestSize);
};

// src: PC_PDB_2019 0x141caf490
bool PreloadState::ReadNextMip(Stream& arStream, void* apDest, size_t auiDestSize) {
    bool bOk = true;
    while (auiDestSize != 0 && bOk) {
        if (arStream.uiShadowAvail == 0) {
            pShadowPos = static_cast<char*>(arStream.pShadowBuffer);
            if (!arStream.pStreamDetail->isSoftware) {
                if (!arStream.pStreamDetail->HasAvailIn()) {
                    pInputPos += arStream.pChunkA[arStream.uiCurrentChunk].uiSize;
                    ++arStream.uiCurrentChunk;
                    uint32_t sz = arStream.pChunkA[arStream.uiCurrentChunk].uiSize;
                    memcpy_s(pShadowBuffer, sz, pInputPos, sz);
                    arStream.pStreamDetail->SetNextIn(pShadowBuffer);
                    arStream.pStreamDetail->SetAvailIn(sz);
                }
                arStream.uiShadowAvail = arStream.pChunkA[arStream.uiCurrentChunk].uiUncompressedSize;
                arStream.pStreamDetail->SetNextOut(arStream.pShadowBuffer);
                bOk = arStream.pStreamDetail->Decompress();
                arStream.pStreamDetail->SetAvailIn(0);
            } else {
                if (!arStream.pStreamDetail->HasAvailIn()) {
                    pInputPos += arStream.pChunkA[arStream.uiCurrentChunk].uiSize;
                    ++arStream.uiCurrentChunk;
                    arStream.pStreamDetail->ResetStream();
                    arStream.pStreamDetail->ResetInput(0);
                    arStream.pStreamDetail->SetAvailIn(arStream.pChunkA[arStream.uiCurrentChunk].uiSize);
                    arStream.pStreamDetail->SetNextIn(pInputPos);
                }
                size_t prevOut = arStream.pStreamDetail->GetTotalOut();
                arStream.pStreamDetail->SetAvailOut(arStream.uiShadowBufferSize);
                arStream.pStreamDetail->SetNextOut(arStream.pShadowBuffer);
                bOk = arStream.pStreamDetail->Decompress();
                if (bOk) {
                    arStream.uiShadowAvail = static_cast<uint32_t>(arStream.pStreamDetail->GetTotalOut() - prevOut);
                }
            }
        }
        if (arStream.uiShadowAvail != 0) {
            size_t toCopy = arStream.uiShadowAvail;
            if (auiDestSize < toCopy) {
                toCopy = auiDestSize;
            }
            if (apDest) {
                memcpy_s(apDest, toCopy, pShadowPos, toCopy);
                apDest = static_cast<char*>(apDest) + toCopy;
            }
            pShadowPos += toCopy;
            auiDestSize -= toCopy;
            arStream.uiShadowAvail -= static_cast<uint32_t>(toCopy);
        }
    }
    ++arStream.uiCurrentMip;
    if (!bOk || arStream.uiCurrentMip > arStream.pChunkA[arStream.uiLastAvailChunk].usMipLast) {
        arStream.pStreamDetail->ResetStream();
        arStream.pStreamDetail->ResetInput(0);
    }
    return bOk;
}

}  // namespace BSTextureStreamer
}   // namespace f4m_141caf490

// @f4 0x141caf6b0
// BSTextureStreamer::PreloadState::SkipBytes   bstexturestreamer.cpp:2833
namespace f4m_141caf6c0 {
class BSEventFlag;

namespace BSTextureStreamer
{
    struct PreloadState;
    struct ReadState;

    // One compressed chunk of a streamed texture.  src: modding community (the BA2 texture chunk record)
    struct ChunkDesc
    {
        unsigned __int64 uiOffset;       // 0x00
        unsigned int uiPackedSize;       // 0x08
        unsigned int uiUnpackedSize;     // 0x0c
        unsigned short usMipFirst;       // 0x10
        unsigned short usMipLast;        // 0x12
        unsigned int uiPad14;            // 0x14
    };

    // The decompressor behind a stream (zlibStreamDetail in the game).  src: PC_PDB_2019 (StreamDetailI, vtable
    // 0x142e2ef88); the slot names are reasoned from the zlib stream fields they set, except Uninitialize
    class StreamDetailI
    {
    public:
        virtual ~StreamDetailI();                                   // 0x00
        virtual void Initialize();                                  // 0x08
        virtual void SetTotalOut(int aiTotalOut);                   // 0x10
        virtual void SetAvailableIn(unsigned int auiAvailableIn);   // 0x18
        virtual void SetAvailableOut(unsigned int auiAvailableOut); // 0x20
        virtual bool InputAvailable();                              // 0x28
        virtual void SetInputBuffer(void* apBuffer);                // 0x30
        virtual void Virtual38();                                   // 0x38
        virtual void Uninitialize();                                // 0x40
        virtual void Reset();                                       // 0x48
        virtual unsigned __int64 GetTotalOut();                     // 0x50
        virtual void SetOutputBuffer(void* apBuffer);               // 0x58
        virtual bool Inflate();                                     // 0x60
    };

    // src: PC_PDB_2019 (Stream, 0x58 bytes)
    struct Stream
    {
        StreamDetailI* pStreamDetail;               // 0x00
        const ChunkDesc* pChunkA;                   // 0x08
        const unsigned int* puiUncompressedSizesA;  // 0x10
        PreloadState* pPreload;                     // 0x18
        ReadState* pRead;                           // 0x20
        BSEventFlag* pEventFlag;                    // 0x28
        void* pShadowBuffer;                        // 0x30
        unsigned int uiShadowBufferSize;            // 0x38
        unsigned int uiShadowAvail;                 // 0x3c
        unsigned int uiChunkCount;                  // 0x40
        unsigned int uiCurrentChunk;                // 0x44
        unsigned int uiCurrentMip;                  // 0x48
        unsigned int uiFirstAvailChunk;             // 0x4c
        unsigned int uiLastAvailChunk;              // 0x50
    };

    // src: PC_PDB_2019 (PreloadState, 0x20 bytes)
    struct PreloadState
    {
        bool SkipBytes(Stream& arStream, unsigned __int64 aSkipCount);

        void* pInputBuffer;   // 0x00
        char* pInputPos;      // 0x08
        char* pShadowPos;     // 0x10
        void* pShadowBuffer;  // 0x18
    };
}

// src: PC_PDB_2019 0x141caf6c0
// Moves the shadow position on by aSkipCount bytes of decompressed data, inflating more chunks as needed; on a failed
// inflate the decompressor is reset.
bool BSTextureStreamer::PreloadState::SkipBytes(Stream& arStream, unsigned __int64 aSkipCount)
{
    bool bStreamOk = true;
    if (aSkipCount)
    {
        while (aSkipCount && bStreamOk)
        {
            if (arStream.uiShadowAvail == 0)
            {
                pShadowPos = static_cast<char*>(arStream.pShadowBuffer);
                if (!arStream.pStreamDetail->InputAvailable())
                {
                    pInputPos += arStream.pChunkA[arStream.uiCurrentChunk].uiPackedSize;
                    ++arStream.uiCurrentChunk;
                    arStream.pStreamDetail->Reset();
                    arStream.pStreamDetail->SetTotalOut(0);
                    arStream.pStreamDetail->SetAvailableIn(arStream.pChunkA[arStream.uiCurrentChunk].uiPackedSize);
                    arStream.pStreamDetail->SetInputBuffer(pInputPos);
                }
                const unsigned __int64 uiStartOut = arStream.pStreamDetail->GetTotalOut();
                arStream.pStreamDetail->SetAvailableOut(arStream.uiShadowBufferSize);
                arStream.pStreamDetail->SetOutputBuffer(arStream.pShadowBuffer);
                const bool bInflated = arStream.pStreamDetail->Inflate();
                if (bInflated)
                    arStream.uiShadowAvail = static_cast<unsigned int>(arStream.pStreamDetail->GetTotalOut() - uiStartOut);
                bStreamOk = bInflated;
            }

            if (arStream.uiShadowAvail)
            {
                const unsigned __int64 uiSkip = aSkipCount < arStream.uiShadowAvail ? aSkipCount : arStream.uiShadowAvail;
                pShadowPos += uiSkip;
                aSkipCount -= uiSkip;
                arStream.uiShadowAvail -= static_cast<unsigned int>(uiSkip);
            }
        }
        if (!bStreamOk)
        {
            arStream.pStreamDetail->Reset();
            arStream.pStreamDetail->SetTotalOut(0);
        }
    }
    return bStreamOk;
}
}   // namespace f4m_141caf6c0

// @f4 0x141caf810
// BSTextureStreamer::ReadState::ReadMipsToTexture   bstexturestreamer.cpp:2924
namespace f4m_141caf820 {
struct Reader;
struct ReaderMethods {
  void *beforeSelect[2];
  void (*select)(Reader *, unsigned);
  void (*setLength)(Reader *, unsigned);
  void *beforeSource[2];
  void (*setSource)(Reader *, void *);
  void *beforeReset[2];
  void (*reset)(Reader *);
  void *beforeOffset;
  void (*setOffset)(Reader *, unsigned __int64);
  bool (*process)(Reader *);
};
struct Reader {
  ReaderMethods *methods;
  bool chunked;
};
struct AsyncIO;
struct AsyncMethods {
  void *beforeStart[12];
  void (*start)(AsyncIO *, void *, unsigned __int64, unsigned __int64, unsigned,
                unsigned *, unsigned *, void *);
  void (*complete)(AsyncIO *, unsigned *, unsigned, void *);
};
struct AsyncIO {
  AsyncMethods *methods;
  unsigned state, flags;
};
struct Range {
  unsigned __int64 offset;
  unsigned packed, unpacked;
  void *context;
};
struct Request {
  Reader *reader;
  Range *ranges;
  unsigned *sizes;
  char rangeState[0x10];
  void *context;
  char taskState[0x14];
  unsigned current, count, first, last;
  bool BSTextureStreamer_DecompressThroughShadowBuffer(unsigned __int64 *);
  void advance(unsigned &pending) {
    ++current;
    pending = ranges[current].packed;
    reader->methods->reset(reader);
    reader->methods->select(reader, 0);
  }
};
struct StreamTransfer {
  void *buffers[2];
  AsyncIO *stream;
  unsigned __int64 outputOffset, fileOffset;
  unsigned tickets[2], amounts[2];
  unsigned chunkSize, unread, pending, transferState, readBuffer, writeBuffer,
      requested;
  unsigned remaining, rangesLeft, nextRange, priority;
  void BSTextureStreamer_ReadState_StartNextFetch(Request *);
  void start(Request &req, unsigned amount) {
    if (!(stream->flags & 1))
      stream->methods->start(stream, buffers[0], amount, fileOffset, priority,
                             tickets, amounts, req.context);
  }
  void complete(Request &req) {
    BSTextureStreamer_ReadState_StartNextFetch(&req);
    stream->methods->complete(stream, &tickets[writeBuffer],
                              amounts[writeBuffer], req.context);
    amounts[writeBuffer] = 0;
    tickets[writeBuffer] = 0;
  }
  bool BSTextureStreamer_ReadState_ReadMipsToTexture(Request &, unsigned __int64);
};
bool StreamTransfer::BSTextureStreamer_ReadState_ReadMipsToTexture(Request &req, unsigned __int64 offset) {
  for (req.current = 0; req.current < req.first; ++req.current)
    offset += req.sizes[req.current];
  unsigned last = req.last;
  unsigned &firstTicket = tickets[0];
  unsigned &firstAmount = amounts[0];
  firstTicket = tickets[1] = 0;
  firstAmount = 0;
  amounts[1] = 0;
  readBuffer = writeBuffer = 0;
  outputOffset = offset;
  pending = unread = req.ranges[req.current].packed;
  fileOffset = req.ranges[req.current].offset;
  nextRange = req.current;
  rangesLeft = remaining = last - req.current + 1;
  bool success;
  if (!req.reader->chunked) {
    start(req, pending);
    unread -= pending;
    fileOffset += pending;
    do {
      complete(req);
      req.reader->methods->setLength(req.reader, pending);
      req.reader->methods->setSource(req.reader, buffers[writeBuffer]);
      req.reader->methods->setOffset(req.reader, outputOffset);
      success = req.reader->methods->process(req.reader);
      pending = 0;
      outputOffset += req.ranges[req.current].unpacked;
      writeBuffer ^= 1;
      if (--remaining)
        req.advance(pending);
    } while (remaining && success);
  } else {
    requested = pending < chunkSize ? pending : chunkSize;
    start(req, requested);
    unread -= requested;
    fileOffset += requested;
    do {
      complete(req);
      unsigned amount = chunkSize;
      if (pending < amount)
        amount = pending;
      if (amount) {
        pending -= amount;
        req.reader->methods->setLength(req.reader, amount);
        req.reader->methods->setSource(req.reader, buffers[writeBuffer]);
        success = req.BSTextureStreamer_DecompressThroughShadowBuffer(&outputOffset);
        writeBuffer ^= 1;
        if (!pending && --remaining)
          req.advance(pending);
      } else
        success = false;
    } while (remaining && success);
  }
  return success;
}
}   // namespace f4m_141caf820

// @f4 0x141cafb00
// BSTextureStreamer::ReadState::BeginMipIteration   bstexturestreamer.cpp:3039
namespace f4m_141cafb10 {
// src: PC_PDB_2019 0x141cafb10

class BSEventFlag;

// The read stream the texture streamer reads from.
class BSResourceStream {
public:
    virtual void FUN_00();
    virtual void FUN_01();
    virtual void FUN_02();
    virtual void FUN_03(void* apArg);
    virtual void FUN_04();
    virtual void FUN_05();
    virtual void FUN_06();
    virtual void FUN_07();
    virtual void FUN_08();
    virtual void FUN_09();
    virtual void FUN_0a();
    virtual void FUN_0b();
    virtual void DoBeginRead(void* apDest, unsigned int auiSize, unsigned __int64 auiOffset,
                             unsigned int auiPriority, volatile unsigned int* apuiTags,
                             unsigned int* apuiTagVals, BSEventFlag* apEventFlag);

    int unk08;
    unsigned int unk0c;
};

// The stream's private detail object.
class BSStreamDetail {
public:
    virtual void FUN_00();
    virtual void FUN_01();
    virtual void FUN_02();
    virtual void FUN_03(void* apArg);
};

struct BSTextureStreamer {
    struct ChunkDesc;
    struct Stream;
    struct ReadState;
};

struct BSTextureStreamer::ChunkDesc {
    unsigned __int64 uiOffset;
    unsigned int uiUncompressedSize;
    unsigned int uiCompressedSize;
    unsigned int uiChunkIndex;
    unsigned int uiFlags;
};

struct BSTextureStreamer::Stream {
    BSStreamDetail* pStreamDetail;
    const ChunkDesc* pChunkA;
    const unsigned int* puiUncompressedSizesA;
    void* pPreload;
    ReadState* pRead;
    BSEventFlag* pEventFlag;
    void* pShadowBuffer;
    unsigned int uiShadowBufferSize;
    unsigned int uiShadowAvail;
    unsigned int uiChunkCount;
    unsigned int uiCurrentChunk;
    unsigned int uiCurrentMip;
    unsigned int uiFirstAvailChunk;
    unsigned int uiLastAvailChunk;
};

struct BSTextureStreamer::ReadState {
    void* pBuffers[2];
    BSResourceStream* spStream;
    char* pCurrentOut;
    unsigned __int64 uiPos;
    volatile unsigned int uiTags[2];
    unsigned int uiTagVals[2];
    unsigned int uiBufferSize;
    unsigned int uiRemainFetch;
    unsigned int uiRemainIn;
    unsigned int uiUncompSize;
    unsigned int uiWhichFetch;
    unsigned int uiWhichWait;
    unsigned int uiToFetch;
    unsigned int uiChunkRemain;
    unsigned int uiChunkToFetch;
    unsigned int uiFetchingChunk;
    unsigned int uiPriority;

    bool BeginMipIteration(BSTextureStreamer::Stream& arStream);
};

bool BSTextureStreamer::ReadState::BeginMipIteration(BSTextureStreamer::Stream& arStream)
{
    while (arStream.uiCurrentChunk < arStream.uiFirstAvailChunk)
        arStream.uiCurrentChunk++;

    pCurrentOut = static_cast<char*>(arStream.pShadowBuffer);
    uiTags[0] = uiTags[1] = 0;
    uiTagVals[0] = uiTagVals[1] = 0;

    unsigned __int64 uiOffset = arStream.pChunkA[arStream.uiCurrentChunk].uiOffset;
    uiPos = uiOffset;

    unsigned int uiChunkSize = arStream.pChunkA[arStream.uiCurrentChunk].uiUncompressedSize;
    uiWhichFetch = 0;
    uiWhichWait = 0;
    uiRemainFetch = uiChunkSize;
    uiRemainIn = uiChunkSize;
    uiToFetch = uiChunkSize < uiBufferSize ? uiChunkSize : uiBufferSize;

    unsigned int uiChunksAvail = arStream.uiLastAvailChunk - arStream.uiCurrentChunk + 1;
    uiChunkRemain = uiChunksAvail;
    uiChunkToFetch = uiChunksAvail;
    uiFetchingChunk = arStream.uiCurrentChunk;

    BSResourceStream* pStream = spStream;
    if ((pStream->unk0c & 1) == 0)
        pStream->DoBeginRead(pBuffers[0], uiToFetch, uiOffset, uiPriority, uiTags, uiTagVals, arStream.pEventFlag);

    static_cast<BSStreamDetail*>(arStream.pStreamDetail)->FUN_03(0);

    uiRemainFetch -= uiToFetch;
    uiPos += uiToFetch;
    return true;
}
}   // namespace f4m_141cafb10

// @f4 0x141cafc00
// BSTextureStreamer::ReadState::ReadNextMip   bstexturestreamer.cpp:3070
namespace f4m_141cafc10 {
// src: reasoned
struct BSEventFlag;
struct BSResourceStream
{
    virtual void reserved00() = 0;
    virtual void reserved08() = 0;
    virtual void reserved10() = 0;
    virtual void reserved18() = 0;
    virtual void reserved20() = 0;
    virtual void reserved28() = 0;
    virtual void reserved30() = 0;
    virtual void reserved38() = 0;
    virtual void reserved40() = 0;
    virtual void reserved48() = 0;
    virtual void reserved50() = 0;
    virtual void reserved58() = 0;
    virtual void DoStartTaggedPrioritizedRead(void* buffer, unsigned __int64 toFetch, unsigned __int64 pos, unsigned int priority, volatile unsigned int* tags, unsigned int* tagVals, void* eventFlag) = 0;

    virtual void DoWaitTags(unsigned int* tags, unsigned int tagValue, void* eventFlag) = 0;

    unsigned char reservedPad[4];
    unsigned int uiFlags;
};

// src: PDB 1.10.155
struct BSTextureStreamer
{
    struct StreamDetailI
    {
        virtual void reserved00() = 0;
        virtual void reserved08() = 0;
        virtual void SetTotalOut(unsigned int totalOut) = 0;
        virtual void SetAvailableIn(unsigned int available) = 0;
        virtual void SetAvailableOut(unsigned int available) = 0;
        virtual bool InputAvailable() = 0;
        virtual void SetInputBuffer(void* buffer) = 0;
        virtual void reserved38() = 0;
        virtual void reserved40() = 0;
        virtual bool Reset() = 0;
        virtual unsigned __int64 GetTotalOut() = 0;
        virtual void SetOutputBuffer(void* buffer) = 0;
        virtual bool Inflate() = 0;
    };

    struct ChunkDesc
    {
        unsigned __int64 uiDataFileOffset;
        unsigned int uiSize;
        unsigned int uiUncompressedSize;
        unsigned int uiCrc;
        unsigned int uiPad;
    };

    struct Stream
    {
        StreamDetailI* pStreamDetail;
        const ChunkDesc* pChunkA;
        const unsigned int* puiUncompressedSizesA;
        void* pPreload;
        void* pRead;
        void* pEventFlag;
        void* pShadowBuffer;
        unsigned int uiShadowBufferSize;
        unsigned int uiShadowAvail;
        unsigned int uiChunkCount;
        unsigned int uiCurrentChunk;
        unsigned int uiCurrentMip;
        unsigned int uiFirstAvailChunk;
        unsigned int uiLastAvailChunk;
    };

    struct ReadState
    {
        void* pBuffers[2];
        BSResourceStream* spStream;
        char* pCurrentOut;
        unsigned __int64 uiPos;
        volatile unsigned int uiTags[2];
        unsigned int uiTagVals[2];
        unsigned int uiBufferSize;
        unsigned int uiRemainFetch;
        unsigned int uiRemainIn;
        unsigned int uiUncompSize;
        unsigned int uiWhichFetch;
        unsigned int uiWhichWait;
        unsigned int uiToFetch;
        unsigned int uiChunkRemain;
        unsigned int uiChunkToFetch;
        unsigned int uiFetchingChunk;
        unsigned int uiPriority;

        void StartNextFetch(Stream& arStream);
        bool ReadNextMip(Stream& arStream, void* apDest, unsigned __int64 auiDestSize);
    };
};

bool BSTextureStreamer::ReadState::ReadNextMip(Stream& arStream, void* apDest, unsigned __int64 auiDestSize) // src: PC_PDB_2019 0x141cafc10
{
    bool succeeded = true;
    char* pDest = (char*)apDest;

    for (unsigned __int64 remain = auiDestSize; remain != 0; )
    {
        if (!succeeded)
            break;

        if (arStream.uiShadowAvail == 0)
        {
            pCurrentOut = (char*)arStream.pShadowBuffer;
            if (!arStream.pStreamDetail->InputAvailable())
            {
                StartNextFetch(arStream);

                spStream->DoWaitTags((unsigned int*)&uiTags[uiWhichWait], uiTagVals[uiWhichWait], arStream.pEventFlag);
                uiTagVals[uiWhichWait] = 0;
                uiTags[uiWhichWait] = 0;

                unsigned int bufferSize = uiBufferSize;
                unsigned int remainIn = uiRemainIn;
                if (remainIn < bufferSize)
                    bufferSize = remainIn;
                uiRemainIn = remainIn - bufferSize;
                arStream.pStreamDetail->SetAvailableIn(bufferSize);
                arStream.pStreamDetail->SetInputBuffer(pBuffers[uiWhichWait]);
            }

            unsigned __int64 totalOut = arStream.pStreamDetail->GetTotalOut();
            arStream.pStreamDetail->SetAvailableOut(arStream.uiShadowBufferSize);
            arStream.pStreamDetail->SetOutputBuffer(arStream.pShadowBuffer);
            bool inflated = arStream.pStreamDetail->Inflate();
            succeeded = inflated;
            if (inflated)
                arStream.uiShadowAvail = (unsigned int)(arStream.pStreamDetail->GetTotalOut() - totalOut);

            if (!arStream.pStreamDetail->InputAvailable())
            {
                uiWhichWait ^= 1u;
                if (uiRemainIn == 0 && --uiChunkRemain != 0)
                {
                    uiRemainIn = arStream.pChunkA[++arStream.uiCurrentChunk].uiSize;
                    succeeded = arStream.pStreamDetail->Reset();
                    if (succeeded)
                        arStream.pStreamDetail->SetTotalOut(0);
                }
            }
        }

        unsigned int avail = arStream.uiShadowAvail;
        if (avail != 0)
        {
            unsigned __int64 n = remain < avail ? remain : avail;
            if (pDest)
            {
                memcpy_s(pDest, n, pCurrentOut, n);
                pDest += n;
            }
            pCurrentOut += n;
            remain -= n;
            arStream.uiShadowAvail -= (unsigned int)n;
        }
    }

    ++arStream.uiCurrentMip;
    return succeeded;
}
}   // namespace f4m_141cafc10

// @f4 0x141cafdd0
// BSTextureStreamer::ReadState::SkipBytes   bstexturestreamer.cpp:3141
namespace f4m_141cafde0 {
// src: reasoned
struct BSEventFlag;
struct BSResourceStream
{
    virtual void reserved00() = 0;
    virtual void reserved08() = 0;
    virtual void reserved10() = 0;
    virtual void reserved18() = 0;
    virtual void reserved20() = 0;
    virtual void reserved28() = 0;
    virtual void reserved30() = 0;
    virtual void reserved38() = 0;
    virtual void reserved40() = 0;
    virtual void reserved48() = 0;
    virtual void reserved50() = 0;
    virtual void reserved58() = 0;
    virtual void DoStartTaggedPrioritizedRead(void* buffer, unsigned __int64 toFetch, unsigned __int64 pos, unsigned int priority, volatile unsigned int* tags, unsigned int* tagVals, void* eventFlag) = 0;

    virtual void DoWaitTags(unsigned int* tags, unsigned int tagValue, void* eventFlag) = 0;

    unsigned char reservedPad[4];
    unsigned int uiFlags;
};

// src: PDB 1.10.155
struct BSTextureStreamer
{
    struct StreamDetailI
    {
        virtual void reserved00() = 0;
        virtual void reserved08() = 0;
        virtual void SetTotalOut(unsigned int totalOut) = 0;
        virtual void SetAvailableIn(unsigned int available) = 0;
        virtual void SetAvailableOut(unsigned int available) = 0;
        virtual bool InputAvailable() = 0;
        virtual void SetInputBuffer(void* buffer) = 0;
        virtual void reserved38() = 0;
        virtual void reserved40() = 0;
        virtual bool Reset() = 0;
        virtual unsigned __int64 GetTotalOut() = 0;
        virtual void SetOutputBuffer(void* buffer) = 0;
        virtual bool Inflate() = 0;
    };

    struct ChunkDesc
    {
        unsigned __int64 uiDataFileOffset;
        unsigned int uiSize;
        unsigned int uiUncompressedSize;
        unsigned int uiCrc;
        unsigned int uiPad;
    };

    struct Stream
    {
        StreamDetailI* pStreamDetail;
        const ChunkDesc* pChunkA;
        const unsigned int* puiUncompressedSizesA;
        void* pPreload;
        void* pRead;
        void* pEventFlag;
        void* pShadowBuffer;
        unsigned int uiShadowBufferSize;
        unsigned int uiShadowAvail;
        unsigned int uiChunkCount;
        unsigned int uiCurrentChunk;
        unsigned int uiCurrentMip;
        unsigned int uiFirstAvailChunk;
        unsigned int uiLastAvailChunk;
    };

    struct ReadState
    {
        void* pBuffers[2];
        BSResourceStream* spStream;
        char* pCurrentOut;
        unsigned __int64 uiPos;
        volatile unsigned int uiTags[2];
        unsigned int uiTagVals[2];
        unsigned int uiBufferSize;
        unsigned int uiRemainFetch;
        unsigned int uiRemainIn;
        unsigned int uiUncompSize;
        unsigned int uiWhichFetch;
        unsigned int uiWhichWait;
        unsigned int uiToFetch;
        unsigned int uiChunkRemain;
        unsigned int uiChunkToFetch;
        unsigned int uiFetchingChunk;
        unsigned int uiPriority;

        bool SkipBytes(Stream& arStream, unsigned __int64 aSkipCount);
    };
};

bool BSTextureStreamer::ReadState::SkipBytes(Stream& arStream, unsigned __int64 aSkipCount) // src: PC_PDB_2019 0x141cafde0
{
    bool succeeded = true;

    for (unsigned __int64 remain = aSkipCount; remain != 0; )
    {
        if (!succeeded)
            break;

        if (arStream.uiShadowAvail == 0)
        {
            pCurrentOut = (char*)arStream.pShadowBuffer;
            if (!arStream.pStreamDetail->InputAvailable())
            {
                if (uiRemainFetch == 0)
                {
                    ++uiFetchingChunk;
                    uiRemainFetch = arStream.pChunkA[uiFetchingChunk].uiSize;
                    uiPos = arStream.pChunkA[uiFetchingChunk].uiDataFileOffset;

                }

                if (uiRemainFetch)
                {
                    uiToFetch = uiRemainFetch < uiBufferSize ? uiRemainFetch : uiBufferSize;
                    uiWhichFetch ^= 1u;
                    uiTagVals[uiWhichFetch] = 0;
                    uiTags[uiWhichFetch] = 0;
                    BSResourceStream* pStream = spStream;
                    if ((pStream->uiFlags & 1) == 0)
                        pStream->DoStartTaggedPrioritizedRead(pBuffers[uiWhichFetch], uiToFetch, uiPos, uiPriority, (unsigned int*)&uiTags[uiWhichFetch], &uiTagVals[uiWhichFetch], arStream.pEventFlag);

                    uiRemainFetch -= uiToFetch;
                    uiPos += uiToFetch;
                }

                spStream->DoWaitTags((unsigned int*)&uiTags[uiWhichWait], uiTagVals[uiWhichWait], arStream.pEventFlag);
                uiTagVals[uiWhichWait] = 0;
                uiTags[uiWhichWait] = 0;

                unsigned int bufferSize = uiBufferSize;
                unsigned int remainIn = uiRemainIn;
                if (remainIn < bufferSize)
                    bufferSize = remainIn;
                uiRemainIn = remainIn - bufferSize;
                arStream.pStreamDetail->SetAvailableIn(bufferSize);
                arStream.pStreamDetail->SetInputBuffer(pBuffers[uiWhichWait]);
            }

            unsigned __int64 totalOut = arStream.pStreamDetail->GetTotalOut();
            arStream.pStreamDetail->SetAvailableOut(arStream.uiShadowBufferSize);
            arStream.pStreamDetail->SetOutputBuffer(arStream.pShadowBuffer);
            bool inflated = arStream.pStreamDetail->Inflate();
            succeeded = inflated;
            if (inflated)
                arStream.uiShadowAvail = (unsigned int)(arStream.pStreamDetail->GetTotalOut() - totalOut);

            if (!arStream.pStreamDetail->InputAvailable())
            {
                uiWhichWait ^= 1u;
                if (uiRemainIn == 0 && --uiChunkRemain != 0)
                {
                    uiRemainIn = arStream.pChunkA[++arStream.uiCurrentChunk].uiSize;
                    succeeded = arStream.pStreamDetail->Reset();
                    if (succeeded)
                        arStream.pStreamDetail->SetTotalOut(0);
                }
            }
        }

        unsigned int avail = arStream.uiShadowAvail;
        if (avail != 0)
        {
            unsigned __int64 n = remain < avail ? remain : avail;
            pCurrentOut += n;
            remain -= n;
            arStream.uiShadowAvail -= (unsigned int)n;
        }
    }

    return succeeded;
}
}   // namespace f4m_141cafde0

// @f4 0x141cb0020
// BSTextureStreamer::ReadState::StartNextFetch   bstexturestreamer.cpp:2880
namespace f4m_141cb0030 {
class BSEventFlag;

namespace BSResource
{
    class Stream
    {
    public:
        virtual ~Stream();
        virtual void DoOpen();
        virtual void DoClose();
        virtual void DoGetKey();
        virtual void DoGetInfo();
        virtual void DoClone();
        virtual void DoRead();
        virtual void DoReadAt();
        virtual void DoWrite();
        virtual void DoSeek();
        virtual void DoSetEndOfStream();
        virtual void DoPrefetchAt();
        virtual void DoStartBufferedRead(void* apBuffer, uint64_t auiSize, uint64_t auiPos, uint32_t auiPriority,
                                         volatile uint32_t* apuiTag, uint32_t* apuiTagVal, BSEventFlag* apEventFlag);

        uint32_t uiRefCount;
        uint32_t uiFlags;
    };
}

namespace BSTextureStreamer
{
    struct StreamDetailI
    {
        void* pVtable;
        bool bCompressed;
    };

    struct ChunkDesc
    {
        uint64_t uiOffset;
        uint32_t uiSize;
        uint32_t uiUncompSize;
        uint32_t uiFirstMip;
        uint32_t uiLastMip;
    };

    struct PreloadState;
    struct ReadState;

    struct Stream
    {
        StreamDetailI* pStreamDetail;
        const ChunkDesc* pChunkA;
        const uint32_t* puiUncompressedSizesA;
        PreloadState* pPreload;
        ReadState* pRead;
        BSEventFlag* pEventFlag;
        void* pShadowBuffer;
        uint32_t uiShadowBufferSize;
        uint32_t uiShadowAvail;
        uint32_t uiChunkCount;
        uint32_t uiCurrentChunk;
        uint32_t uiCurrentMip;
        uint32_t uiFirstAvailChunk;
        uint32_t uiLastAvailChunk;
    };

    struct ReadState
    {
        void* pBuffers[2];
        BSResource::Stream* spStream;
        char* pCurrentOut;
        uint64_t uiPos;
        volatile uint32_t uiTags[2];
        uint32_t uiTagVals[2];
        uint32_t uiBufferSize;
        uint32_t uiRemainFetch;
        uint32_t uiRemainIn;
        uint32_t uiUncompSize;
        uint32_t uiWhichFetch;
        uint32_t uiWhichWait;
        uint32_t uiToFetch;
        uint32_t uiChunkRemain;
        uint32_t uiChunkToFetch;
        uint32_t uiFetchingChunk;
        uint32_t uiPriority;

        void StartNextFetch(Stream& arStream);
    };
}

// src: PC_PDB_2019 0x141cb0030
void BSTextureStreamer::ReadState::StartNextFetch(BSTextureStreamer::Stream& arStream)
{
    if (uiRemainFetch == 0)
    {
        if (--uiChunkToFetch != 0)
        {
            ++uiFetchingChunk;
            uiRemainFetch = arStream.pChunkA[uiFetchingChunk].uiSize;
            uiPos = arStream.pChunkA[uiFetchingChunk].uiOffset;
        }
    }

    if (uiRemainFetch != 0)
    {
        uiToFetch = arStream.pStreamDetail->bCompressed
            ? ((uiRemainFetch < uiBufferSize) ? uiRemainFetch : uiBufferSize)
            : uiRemainFetch;
        uiWhichFetch ^= 1;
        uiTagVals[uiWhichFetch] = 0;
        uiTags[uiWhichFetch] = 0;

        if ((spStream->uiFlags & 1) == 0)
        {
            spStream->DoStartBufferedRead(
                pBuffers[uiWhichFetch],
                uiToFetch,
                uiPos,
                uiPriority,
                &uiTags[uiWhichFetch],
                &uiTagVals[uiWhichFetch],
                arStream.pEventFlag);
        }

        uiRemainFetch -= uiToFetch;
        uiPos += uiToFetch;
    }
}
}   // namespace f4m_141cb0030

// @f4 0x141cb0130
// BSTextureStreamer::DecompressIntoShadowBuffer   bstexturestreamer.cpp:601
namespace f4m_141cb0140 {
struct Cls_141cb0140 {
    void* unk00;
    uint8_t unk08[0x28];
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" bool BSTextureStreamer_DecompressIntoShadowBuffer(Cls_141cb0140* self)
{
    void* obj = self->unk00;
    void** vtbl = *reinterpret_cast<void***>(obj);
    uint64_t r = reinterpret_cast<uint64_t(*)(void*)>(vtbl[0x0a])(obj);

    void* obj2 = self->unk00;
    void** vtbl2 = *reinterpret_cast<void***>(obj2);
    reinterpret_cast<void(*)(void*, uint32_t)>(vtbl2[0x04])(obj2, self->unk38);

    void* obj3 = self->unk00;
    void** vtbl3 = *reinterpret_cast<void***>(obj3);
    reinterpret_cast<void(*)(void*, void*)>(vtbl3[0x0b])(obj3, self->unk30);

    void* obj4 = self->unk00;
    void** vtbl4 = *reinterpret_cast<void***>(obj4);
    bool b = reinterpret_cast<bool(*)(void*)>(vtbl4[0x0c])(obj4);

    if (b) {
        void* obj5 = self->unk00;
        void** vtbl5 = *reinterpret_cast<void***>(obj5);
        uint32_t r2 = reinterpret_cast<uint32_t(*)(void*)>(vtbl5[0x0a])(obj5);
        self->unk3c = r2 - static_cast<uint32_t>(r);
    }
    return b;
}
}   // namespace f4m_141cb0140

// @f4 0x141cb01b0
// BSTextureStreamer::DecompressThroughShadowBuffer   bstexturestreamer.cpp:633
namespace f4m_141cb01c0 {
// src: PC_PDB_2019 0x141cb01c0

extern __declspec(thread) uint32_t etMemContextS;
struct Ctx { uint32_t old; };

namespace BSTextureStreamer {

// Stand-in for the stream detail interface: only the virtual slots used here are given signatures.
struct StreamDetailI {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4(uint32_t size) = 0;
    virtual bool v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual char* v10() = 0;
    virtual void v11(void* buffer) = 0;
    virtual bool v12() = 0;
};

struct Stream {
    StreamDetailI* pStreamDetail;        // 0x00
    const void* pChunkA;                 // 0x08
    const uint32_t* puiUncompressedSizesA; // 0x10
    void* pPreload;                      // 0x18
    void* pRead;                         // 0x20
    void* pEventFlag;                    // 0x28
    void* pShadowBuffer;                 // 0x30
    uint32_t uiShadowBufferSize;         // 0x38
    uint32_t uiShadowAvail;              // 0x3c
    uint32_t uiChunkCount;               // 0x40
    uint32_t uiCurrentChunk;             // 0x44
    uint32_t uiCurrentMip;               // 0x48
    uint32_t uiFirstAvailChunk;          // 0x4c
    uint32_t uiLastAvailChunk;           // 0x50
};

bool DecompressThroughShadowBuffer(Stream& aStream, char*& arpRealOut)
{
    Ctx ctx;
    ctx.old = etMemContextS;
    etMemContextS = 42;

    char* previous = aStream.pStreamDetail->v10();
    char* out = arpRealOut;
    aStream.pStreamDetail->v4(aStream.uiShadowBufferSize);
    aStream.pStreamDetail->v11(aStream.pShadowBuffer);
    bool result = aStream.pStreamDetail->v12();
    while (result) {
        char* current = aStream.pStreamDetail->v10();
        size_t count = static_cast<size_t>(current - previous);
        previous = aStream.pStreamDetail->v10();
        memcpy_s(out, count, aStream.pShadowBuffer, count);
        out += count;
        aStream.pStreamDetail->v4(aStream.uiShadowBufferSize);
        aStream.pStreamDetail->v11(aStream.pShadowBuffer);
        if (!aStream.pStreamDetail->v5())
            break;
        result = aStream.pStreamDetail->v12();
        if (result != true)
            break;
    }
    arpRealOut = out;
    etMemContextS = ctx.old;
    return result;
}

} // namespace BSTextureStreamer
}   // namespace f4m_141cb01c0

// @f4 0x141cb02f0
// <lambda_b4ccce7bfc1f0eaf25b9bd0b5299d209>::operator()   bstexturestreamer.cpp:1577
namespace f4m_141cb0300 {
struct BPTree;
struct PagerCursor;
struct NativeDesc;
struct BSResourceID;

extern "C" bool BSBTreeFile_BPTree_CursorGoto(BPTree* tree, PagerCursor* cursor, const BSResourceID* id);
extern "C" void BSBTreeFile_BPTree_CursorRemoveAt(BPTree* tree, PagerCursor* cursor, NativeDesc* desc);

// State captured by the pager's remove-through-cursor callback.  // src: PDB 1.10.155
struct PagerRemoveContext
{
    void* pager;          // +0   owner whose B+ tree starts 0x999f8 bytes in
    NativeDesc* desc;     // +8   descriptor mapped to the resource
    PagerCursor* cursor;  // +10  position of the resource in the tree
};

// Removes the given resource id from the pager's B+ tree.  // src: PDB 1.10.155
__int64 lambda_b4ccce7b_op_call(PagerRemoveContext* self, const BSResourceID* id)
{
    if (BSBTreeFile_BPTree_CursorGoto((BPTree*)((char*)self->pager + 0x999f8), self->cursor, id))
        BSBTreeFile_BPTree_CursorRemoveAt((BPTree*)((char*)self->pager + 0x999f8), self->cursor, self->desc);
    return 1;
}
}   // namespace f4m_141cb0300

// @f4 0x141cb0580
// <lambda_7107e743bd8e18d621ab147ff8343e8c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141cb0590 {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    std::aligned_storage<0x200, 8>::type managerState;

    ResourcePriorityQueue& GetPriorityQueue()
    {
        return *reinterpret_cast<ResourcePriorityQueue*>(&managerState + 1);
    }
};

extern ResourceManager* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;
    bool lambda_7107e743_op_call(Resource* const& entry) const;
};

bool SetResourcePriority::lambda_7107e743_op_call(Resource* const& entry) const
{
    Resource* resource = entry;
    if (resource)
        BSResource_Streamer_RescheduleEntry(&DAT_1458d0800->GetPriorityQueue(), resource, priority);
    return false;
}
}   // namespace f4m_141cb0590

// @f4 0x141cb0610
// <lambda_ef818c5b941584a4d06a41e0bc6cf7be>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141cb0620 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ef818c5b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141cb0620

// @f4 0x141cb0630
// <lambda_ef818c5b941584a4d06a41e0bc6cf7be>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141cb0640 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458d0800;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_ef818c5b(void* item)
{
    BSResource_EntryDB_Force(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_141cb0640

// @f4 0x141cb0660
// BSTObjectArena<BSTextureStreamer::TextureRequest,BSTObjectArenaHeapAlloc,512>::Allocate<bool>   bstobjectarena.h:169
namespace f4m_141cb0670 {
void* BSTObjectArena_Reserve(void* object, const unsigned char* key);
void BSTextureStreamer_TextureRequest_ctor(void* entry, unsigned char key);

// src: reasoned; looks the key up and, when found, passes the key byte on to BSTextureStreamer_TextureRequest_ctor. Name unknown.
void BSTObjectArena_Allocate(void* object, const unsigned char* key)
{
    void* entry = BSTObjectArena_Reserve(object, key);
    if (entry) {
        BSTextureStreamer_TextureRequest_ctor(entry, *key);
    }
}
}   // namespace f4m_141cb0670

// @f4 0x141cb06c0
// BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>::ClearEach<BSBTreeFile::BPTree<BSTextureStreamer::Pager,BSBTreeFile::PGFSEDL<BSTextureStreamer::Nativ   bstbtreefile.h:2070
namespace f4m_141cb06d0 {
// src: PC_PDB_2019 0x141cb06d0
class BSFixedString
{
public:
    ~BSFixedString();
    void* pData;
};

namespace BSGraphics { struct TextureHeader; }
namespace BSResource { struct ID { unsigned int iFile; unsigned int iExt; unsigned int iDir; }; }

namespace BSTextureStreamer {
class Pager;
template <class H> struct NativeDesc
{
    char data[0x78];
    BSFixedString kName; // 0x78
};
}

namespace BSBTreeFile {

template <class T, class K, unsigned int N> struct PGFSEDL
{
    struct LeafNode
    {
        T EntryA[30];
        char pad[0xffc - sizeof(T) * 30];
        unsigned int uiCount; // 0xffc, high bit = leaf flag
    };
    template <class F> static void ClearEach(LeafNode* apNode, F& arFunctor);
};

template <class P, class S, unsigned int M> struct BPTree
{
    struct NOOPFunctor {};
};

template <class T, class K, unsigned int N>
template <class F>
void PGFSEDL<T, K, N>::ClearEach(LeafNode* apNode, F& arFunctor)
{
    unsigned int n = apNode->uiCount & 0x7fffffff;
    for (unsigned int i = 0; i < n; ++i)
        apNode->EntryA[i].~T();
    apNode->uiCount = 0x80000000;
}

typedef PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096> TexturePGFSEDL;
template void TexturePGFSEDL::ClearEach<BPTree<BSTextureStreamer::Pager, TexturePGFSEDL, 16>::NOOPFunctor>(TexturePGFSEDL::LeafNode*, BPTree<BSTextureStreamer::Pager, TexturePGFSEDL, 16>::NOOPFunctor&);

}
}   // namespace f4m_141cb06d0

// @f4 0x141cb09c0
// BSResource::EntryDB<BSTextureDB::DBTraits>::DemandUserCreate<<lambda_629cb2bbc17c2d52bf02bcd1ef815512> >   bsresourceentrydb.h:1641
namespace f4m_141cb09d0 {
// src: PC_PDB_2019 0x141cb09d0 (BSResource::EntryDB<BSTextureDB::DBTraits>::DemandUserCreate)

struct NiTextureStub : NiRefObject {
    void ReleaseVia(NiTextureStub*& slot) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            slot->DeleteThis();
    }
};

template <class T>
struct NiPointerNoDtor {
    NiPointerNoDtor& operator=(const NiPointerNoDtor& rkPointer) {
        T* pOld = m_pObject;
        if (pOld != rkPointer.m_pObject) {
            if (rkPointer.m_pObject)
                rkPointer.m_pObject->IncRefCount();
            m_pObject = rkPointer.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

struct EntryStub {
    uint8_t m_unk00[0x20];
    NiPointerNoDtor<NiTextureStub> m_spTexture;  // +0x20
};

struct HandleStub {
    EntryStub* m_pEntry;
};

struct CreateLambdaStub {
    uint8_t m_unk[1];
};

extern int BSResource_EntryDBBaseUtil_DemandUserCreateAction(EntryStub* entry);
extern void BSResource_EntryDBBaseUtil_PostDemandEntryAction(EntryStub* entry);
extern void lambda_629cb2bb_op_call(const CreateLambdaStub* create, NiPointerNoDtor<NiTextureStub>* out);

bool BSResource_EntryDB_DemandUserCreate(void* self, HandleStub* arHandle, const CreateLambdaStub* arCreate)
{
    bool result = false;
    if (arHandle->m_pEntry && BSResource_EntryDBBaseUtil_DemandUserCreateAction(arHandle->m_pEntry) == 1) {
        NiPointerNoDtor<NiTextureStub> created = { nullptr };
        lambda_629cb2bb_op_call(arCreate, &created);

        NiPointerNoDtor<NiTextureStub>* __restrict dst = &arHandle->m_pEntry->m_spTexture;
        *dst = created;

        NiTextureStub* toRelease = created.m_pObject;
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(arHandle->m_pEntry);

        result = true;
        if (toRelease)
            toRelease->ReleaseVia(created.m_pObject);
    }
    return result;
}
}   // namespace f4m_141cb09d0

// @f4 0x141cb0c60
// BSTSetBase<BSTSetTraits<BSResource::ID,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_b4ccce7bfc1f0eaf25b9bd0b5299d209> >   bstset.h:102
namespace f4m_141cb0c70 {
void BSTScatterTableBase_ForEachImpl(void* self, void** value);

void BSTSetBase_ForEach(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_141cb0c70

// @f4 0x141cb0c80
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResour   bstscattertable.h:1505
namespace f4m_141cb0c90 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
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

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSResource {
// The id of a resource file.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (12 bytes)
struct ID {
    uint32_t file;
    uint32_t extension;
    uint32_t directory;
};
}

namespace BSGraphics {
// The header of a texture.  src: modding community (Buffout 4 PDB, name)
struct TextureHeader;
}

namespace BSTextureStreamer {
// The description of a texture in the streamer's file.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct NativeDesc;

// The tree of textures in the streamer's file.  src: modding community (Buffout 4 PDB, name:
// BSBTreeFile::BPTree<BSTextureStreamer::Pager,...,16>)
class TextureTree {
public:
    // A place in the tree.  src: modding community (Buffout 4 PDB, name)
    struct Cursor;

    // BSBTreeFile::BPTree<...>::CursorGoto  // src: modding community (Buffout 4 PDB)
    bool BSBTreeFile_BPTree_CursorGoto(Cursor& cursor, const BSResource::ID& id);
    // BSBTreeFile::BPTree<...>::CursorRemoveAt  // src: modding community (Buffout 4 PDB)
    void BSBTreeFile_BPTree_CursorRemoveAt(Cursor& cursor, NativeDesc<BSGraphics::TextureHeader>& desc);
};

// The texture streamer.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (its tree at +0x999f8)
class Manager {
public:
    uint8_t pad00000[0x999f8];
    TextureTree tree;
};
}

// A hash table: a set of resource ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ResourceIDSet {
public:
    struct Entry {
        BSResource::ID key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BSResource::ID,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_b4ccce7bfc1f0eaf25b9bd0b5299d209_: removes each texture id from the tree (its type has no name in C++).
struct RemoveTextures {
    void operator()(const BSResource::ID& id) const
    {
        if (manager->tree.BSBTreeFile_BPTree_CursorGoto(cursor, id)) {
            manager->tree.BSBTreeFile_BPTree_CursorRemoveAt(cursor, desc);
        }
    }

    BSTextureStreamer::Manager* manager;
    BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& desc;
    BSTextureStreamer::TextureTree::Cursor& cursor;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BSResource::ID const& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ResourceIDSet::BSTScatterTableBase_ForEachImpl<SetForEachConstShimFunctor<RemoveTextures>>(SetForEachConstShimFunctor<RemoveTextures>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_141cb0c90

// @f4 0x141cb0d50
// BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int64,BSTextureStreamer::TextureRequestAccess>::Iterate<BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int64,BSTextureS   bstintrusiverbtree.h:45
namespace f4m_141cb0d60 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt90(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[20]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[19]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[19]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[18] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[19] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[18] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_141cb0d60

// @f4 0x141cb0dc0
// BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned __int64,BSTextureStreamer::LocalHeap::FreeBlockAccess>::RebalanceAfterRemove<BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBl   bstintrusiverbtree.h:547
namespace f4m_141cb0dd0 {
struct TaggedRBNode_141cb0dd0 {
    TaggedRBNode_141cb0dd0** rootPtr;
    uint64_t entryField0;
    TaggedRBNode_141cb0dd0* left;
    TaggedRBNode_141cb0dd0* right;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode_141cb0dd0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141cb0dd0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141cb0dd0* p) {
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

extern void BSTIntrusiveRBTree_Rotate(TaggedRBNode_141cb0dd0*& root, TaggedRBNode_141cb0dd0* node);
extern void BSTIntrusiveRBTree_Rotate_2(TaggedRBNode_141cb0dd0*& root, TaggedRBNode_141cb0dd0* node);

static inline void RotateInline(TaggedRBNode_141cb0dd0*& root, TaggedRBNode_141cb0dd0* node) {
    TaggedRBNode_141cb0dd0* y = node->right;
    TaggedRBNode_141cb0dd0* p = node->GetParent();
    TaggedRBNode_141cb0dd0* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft_141cb0dd0(TaggedRBNode_141cb0dd0*& root, TaggedRBNode_141cb0dd0*& x, TaggedRBNode_141cb0dd0*& xParent) {
    TaggedRBNode_141cb0dd0* w = xParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->right;
    }
    TaggedRBNode_141cb0dd0* wl = w->left;
    TaggedRBNode_141cb0dd0* wr = w->right;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate(root, w);
            w = xParent->right;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        BSTIntrusiveRBTree_Rotate_2(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141cb0dd0

// @f4 0x141cb0f00
// BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int64,BSTextureStreamer::TextureRequestAccess>::RebalanceAfterRemove<BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int   bstintrusiverbtree.h:547
namespace f4m_141cb0f10 {
class RBNodeLocal;

extern "C" {
void __fastcall BSTIntrusiveRBTree_Rotate_3(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
void __fastcall BSTIntrusiveRBTree_Rotate_4(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
}

class RBNodeLocal {
public:
    uint8_t pad00[0x90];
    uint64_t uiParentPtrAndBlackBit;
    RBNodeLocal* pLeftChild;
    RBNodeLocal* pRightChild;

    __forceinline bool IsBlack() const { return (uiParentPtrAndBlackBit & 1ULL) != 0; }
    __forceinline bool IsRed() const { return !(uiParentPtrAndBlackBit & 1ULL); }
    __forceinline void SetBlack() { uiParentPtrAndBlackBit |= 1ULL; }
    __forceinline void SetRed() { uiParentPtrAndBlackBit &= ~1ULL; }
    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack ? (uiParentPtrAndBlackBit | 1ULL) : (uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline RBNodeLocal* GetParent() const {
        return reinterpret_cast<RBNodeLocal*>(uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline void SetParent(RBNodeLocal* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct DirLR {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pLeftChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pRightChild; }
};

struct DirRL {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pRightChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pLeftChild; }
};

template <typename Dir>
static __forceinline void RotateInline(RBNodeLocal*& arpTreeRoot, RBNodeLocal* apNode) {
    RBNodeLocal* pPivot = Dir::Right(apNode);
    RBNodeLocal* pParent = apNode->GetParent();
    RBNodeLocal* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// src: PC_PDB_2019 0x141cb0f10
bool BSTIntrusiveRBTree_RebalanceAfterRemove(RBNodeLocal*& arpTreeRoot, RBNodeLocal*& arpChild, RBNodeLocal*& arpParent) {
    RBNodeLocal* pSibling = DirLR::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        BSTIntrusiveRBTree_Rotate_3(&arpTreeRoot, arpParent);
        pSibling = DirLR::Right(arpParent);
    }
    RBNodeLocal* pNear = DirLR::Left(pSibling);
    RBNodeLocal* pFar = DirLR::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            BSTIntrusiveRBTree_Rotate_4(&arpTreeRoot, pSibling);
            pSibling = DirLR::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (DirLR::Right(pSibling)) {
            DirLR::Right(pSibling)->SetBlack();
        }
        BSTIntrusiveRBTree_Rotate_3(&arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}
}   // namespace f4m_141cb0f10

// @f4 0x141cb1050
// BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned __int64,BSTextureStreamer::LocalHeap::FreeBlockAccess>::RebalanceAfterRemove<BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBl   bstintrusiverbtree.h:547
namespace f4m_141cb1060 {
struct TaggedRBNode_141cb1060 {
    TaggedRBNode_141cb1060** rootPtr;
    uint64_t entryField0;
    TaggedRBNode_141cb1060* left;
    TaggedRBNode_141cb1060* right;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode_141cb1060* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141cb1060*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141cb1060* p) {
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

extern void BSTIntrusiveRBTree_Rotate_2(TaggedRBNode_141cb1060*& root, TaggedRBNode_141cb1060* node);
extern void BSTIntrusiveRBTree_Rotate(TaggedRBNode_141cb1060*& root, TaggedRBNode_141cb1060* node);

static inline void RotateInline(TaggedRBNode_141cb1060*& root, TaggedRBNode_141cb1060* node) {
    TaggedRBNode_141cb1060* y = node->left;
    TaggedRBNode_141cb1060* p = node->GetParent();
    TaggedRBNode_141cb1060* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight_141cb1060(TaggedRBNode_141cb1060*& root, TaggedRBNode_141cb1060*& x, TaggedRBNode_141cb1060*& xParent) {
    TaggedRBNode_141cb1060* w = xParent->left;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->left;
    }
    TaggedRBNode_141cb1060* wl = w->right;
    TaggedRBNode_141cb1060* wr = w->left;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_2(root, w);
            w = xParent->left;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->left != 0) {
            w->left->parentAndColor |= 1;
        }
        BSTIntrusiveRBTree_Rotate(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141cb1060

// @f4 0x141cb1190
// BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int64,BSTextureStreamer::TextureRequestAccess>::RebalanceAfterRemove<BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int   bstintrusiverbtree.h:547
namespace f4m_141cb11a0 {
class RBNodeLocal;

extern "C" {
void __fastcall BSTIntrusiveRBTree_Rotate_4(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
void __fastcall BSTIntrusiveRBTree_Rotate_3(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
}

class RBNodeLocal {
public:
    uint8_t pad00[0x90];
    uint64_t uiParentPtrAndBlackBit;
    RBNodeLocal* pLeftChild;
    RBNodeLocal* pRightChild;

    __forceinline bool IsBlack() const { return (uiParentPtrAndBlackBit & 1ULL) != 0; }
    __forceinline bool IsRed() const { return !(uiParentPtrAndBlackBit & 1ULL); }
    __forceinline void SetBlack() { uiParentPtrAndBlackBit |= 1ULL; }
    __forceinline void SetRed() { uiParentPtrAndBlackBit &= ~1ULL; }
    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack ? (uiParentPtrAndBlackBit | 1ULL) : (uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline RBNodeLocal* GetParent() const {
        return reinterpret_cast<RBNodeLocal*>(uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline void SetParent(RBNodeLocal* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct DirLR {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pLeftChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pRightChild; }
};

struct DirRL {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pRightChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pLeftChild; }
};

template <typename Dir>
static __forceinline void RotateInline(RBNodeLocal*& arpTreeRoot, RBNodeLocal* apNode) {
    RBNodeLocal* pPivot = Dir::Right(apNode);
    RBNodeLocal* pParent = apNode->GetParent();
    RBNodeLocal* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// src: PC_PDB_2019 0x141cb11a0
bool RebalanceAfterRemove(RBNodeLocal*& arpTreeRoot, RBNodeLocal*& arpChild, RBNodeLocal*& arpParent) {
    RBNodeLocal* pSibling = DirRL::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        BSTIntrusiveRBTree_Rotate_4(&arpTreeRoot, arpParent);
        pSibling = DirRL::Right(arpParent);
    }
    RBNodeLocal* pNear = DirRL::Left(pSibling);
    RBNodeLocal* pFar = DirRL::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            BSTIntrusiveRBTree_Rotate_3(&arpTreeRoot, pSibling);
            pSibling = DirRL::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (DirRL::Right(pSibling)) {
            DirRL::Right(pSibling)->SetBlack();
        }
        BSTIntrusiveRBTree_Rotate_4(&arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}
}   // namespace f4m_141cb11a0

// @f4 0x141cb13d0
// BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned __int64,BSTextureStreamer::LocalHeap::FreeBlockAccess>::ResolveInsertUpwards<BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBl   bstintrusiverbtree.h:491
namespace f4m_141cb13e0 {
struct TaggedRBNode_141cb13e0 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_141cb13e0* left;
    TaggedRBNode_141cb13e0* right;
    uint64_t entryField2;
    uint64_t entryField3;
    uint64_t entryField4;
    uintptr_t parentAndColor;

    TaggedRBNode_141cb13e0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141cb13e0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141cb13e0* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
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

static inline void RotateInner(TaggedRBNode_141cb13e0*& root, TaggedRBNode_141cb13e0* node) {
    TaggedRBNode_141cb13e0* y = node->right;
    TaggedRBNode_141cb13e0* p = node->GetParent();
    TaggedRBNode_141cb13e0* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(TaggedRBNode_141cb13e0*& root, TaggedRBNode_141cb13e0* node) {
    TaggedRBNode_141cb13e0* y = node->left;
    TaggedRBNode_141cb13e0* p = node->GetParent();
    TaggedRBNode_141cb13e0* yr = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, left case)
bool FixupTaggedRBInsertLeft_141cb13e0(TaggedRBNode_141cb13e0*& root, TaggedRBNode_141cb13e0*& x, TaggedRBNode_141cb13e0*& xParent, TaggedRBNode_141cb13e0* grandParent) {
    TaggedRBNode_141cb13e0* uncle = grandParent->right;
    if (uncle != 0 && uncle->IsRed()) {
        xParent->parentAndColor |= 1;
        uncle->parentAndColor |= 1;
        xParent = grandParent->GetParent();
        if (xParent == 0) {
            return true;
        }
        x = grandParent;
        grandParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        return (xParent->parentAndColor & 1) ? true : false;
    } else {
        if (x == xParent->right) {
            RotateInner(root, xParent);
            TaggedRBNode_141cb13e0* tmp = xParent;
            xParent = x;
            x = tmp;
        }
        xParent->parentAndColor |= 1;
        grandParent->SetBlackMasked(false);
        RotateOuter(root, grandParent);
        return true;
    }
}
}   // namespace f4m_141cb13e0

// @f4 0x141cb1520
// BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int64,BSTextureStreamer::TextureRequestAccess>::ResolveInsertUpwards<BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int   bstintrusiverbtree.h:491
namespace f4m_141cb1530 {
// src: PC_PDB_2019 0x141cb1530

namespace BSTextureStreamer {
struct TextureRequest {
    uint8_t unk00[0x90];
    union {
        uint64_t parentAndColor;
        uint8_t colorBit : 1;
    };
    TextureRequest* left;
    TextureRequest* right;

    inline TextureRequest* parent() const {
        return (TextureRequest*)(parentAndColor & ~1ULL);
    }
    inline void setParent(TextureRequest* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
    inline bool isBlack() const {
        return colorBit;
    }
    inline bool isRed() const {
        return ((~(uint8_t)parentAndColor) & 1) != 0;
    }
    inline void setBlack() {
        parentAndColor |= 1ULL;
    }
    inline void setRed() {
        parentAndColor &= ~1ULL;
    }
};
struct TextureRequestAccess {};
}

template <class T, class K, class A>
class BSTIntrusiveRBTree {
public:
    struct RightLeft {};
    struct LeftRight {};
private:
    template <class Dir>
    static void Rotate(T*& root, T* node);
    friend bool target_141cb1530(T** root, T** curPtr, T** parentPtr, T* gp);
};

typedef BSTextureStreamer::TextureRequest RBNode;
typedef BSTIntrusiveRBTree<RBNode, uint64_t, BSTextureStreamer::TextureRequestAccess> TreeType;

bool target_141cb1530(RBNode** root, RBNode** curPtr, RBNode** parentPtr, RBNode* gp) {
    RBNode* uncle = gp->right;
    if (uncle && uncle->isRed()) {
        (*parentPtr)->setBlack();
        uncle->setBlack();
        RBNode* ggp = gp->parent();
        *parentPtr = ggp;
        if (!ggp) {
            return true;
        }
        *curPtr = gp;
        gp->setRed();
        return (*parentPtr)->isBlack();
    }

    RBNode* p = *parentPtr;
    RBNode* r = p->right;
    if (*curPtr == r) {
        RBNode* rl = r->left;
        RBNode* pParent = p->parent();
        r->left = p;
        p->setParent(r);
        p->right = rl;
        if (rl) {
            rl->setParent(p);
        }
        if (!pParent) {
            *root = r;
        } else if (pParent->left == p) {
            pParent->left = r;
        } else {
            pParent->right = r;
        }
        r->setParent(pParent);
        RBNode* oldCur = *curPtr;
        RBNode* oldPar = *parentPtr;
        *parentPtr = oldCur;
        *curPtr = oldPar;
    }

    (*parentPtr)->setBlack();
    gp->setRed();
    TreeType::Rotate<TreeType::RightLeft>(*root, gp);
    return true;
}
}   // namespace f4m_141cb1530

// @f4 0x141cb1650
// BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned __int64,BSTextureStreamer::LocalHeap::FreeBlockAccess>::ResolveInsertUpwards<BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBl   bstintrusiverbtree.h:491
namespace f4m_141cb1660 {
struct TaggedRBNode_141cb1660 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_141cb1660* left;
    TaggedRBNode_141cb1660* right;
    uint64_t entryField2;
    uint64_t entryField3;
    uint64_t entryField4;
    uintptr_t parentAndColor;

    TaggedRBNode_141cb1660* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141cb1660*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141cb1660* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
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

static inline void RotateInner(TaggedRBNode_141cb1660*& root, TaggedRBNode_141cb1660* node) {
    TaggedRBNode_141cb1660* y = node->left;
    TaggedRBNode_141cb1660* p = node->GetParent();
    TaggedRBNode_141cb1660* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(TaggedRBNode_141cb1660*& root, TaggedRBNode_141cb1660* node) {
    TaggedRBNode_141cb1660* y = node->right;
    TaggedRBNode_141cb1660* p = node->GetParent();
    TaggedRBNode_141cb1660* yr = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, right case)
bool FixupTaggedRBInsertRight_141cb1660(TaggedRBNode_141cb1660*& root, TaggedRBNode_141cb1660*& x, TaggedRBNode_141cb1660*& xParent, TaggedRBNode_141cb1660* grandParent) {
    TaggedRBNode_141cb1660* uncle = grandParent->left;
    if (uncle != 0 && uncle->IsRed()) {
        xParent->parentAndColor |= 1;
        uncle->parentAndColor |= 1;
        xParent = grandParent->GetParent();
        if (xParent == 0) {
            return true;
        }
        x = grandParent;
        grandParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        return (xParent->parentAndColor & 1) ? true : false;
    } else {
        if (x == xParent->left) {
            RotateInner(root, xParent);
            TaggedRBNode_141cb1660* tmp = xParent;
            xParent = x;
            x = tmp;
        }
        xParent->parentAndColor |= 1;
        grandParent->SetBlackMasked(false);
        RotateOuter(root, grandParent);
        return true;
    }
}
}   // namespace f4m_141cb1660

// @f4 0x141cb17a0
// BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int64,BSTextureStreamer::TextureRequestAccess>::ResolveInsertUpwards<BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int   bstintrusiverbtree.h:491
namespace f4m_141cb17b0 {
// src: PC_PDB_2019 0x141cb17b0

namespace BSTextureStreamer {
struct TextureRequest {
    uint8_t unk00[0x90];
    union {
        uint64_t parentAndColor;
        uint8_t colorBit : 1;
    };
    TextureRequest* left;
    TextureRequest* right;

    inline TextureRequest* parent() const {
        return (TextureRequest*)(parentAndColor & ~1ULL);
    }
    inline void setParent(TextureRequest* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
    inline bool isBlack() const {
        return colorBit;
    }
    inline bool isRed() const {
        return ((~(uint8_t)parentAndColor) & 1) != 0;
    }
    inline void setBlack() {
        parentAndColor |= 1ULL;
    }
    inline void setRed() {
        parentAndColor &= ~1ULL;
    }
};
struct TextureRequestAccess {};
}

template <class T, class K, class A>
class BSTIntrusiveRBTree {
public:
    struct RightLeft {};
    struct LeftRight {};
private:
    template <class Dir>
    static void Rotate(T*& root, T* node);
    friend bool target_141cb17b0(T** root, T** curPtr, T** parentPtr, T* gp);
};

typedef BSTextureStreamer::TextureRequest RBNode;
typedef BSTIntrusiveRBTree<RBNode, uint64_t, BSTextureStreamer::TextureRequestAccess> TreeType;

bool target_141cb17b0(RBNode** root, RBNode** curPtr, RBNode** parentPtr, RBNode* gp) {
    RBNode* uncle = gp->left;
    if (uncle && uncle->isRed()) {
        (*parentPtr)->setBlack();
        uncle->setBlack();
        RBNode* ggp = gp->parent();
        *parentPtr = ggp;
        if (!ggp) {
            return true;
        }
        *curPtr = gp;
        gp->setRed();
        return (*parentPtr)->isBlack();
    }

    RBNode* p = *parentPtr;
    RBNode* l = p->left;
    if (*curPtr == l) {
        RBNode* lr = l->right;
        RBNode* pParent = p->parent();
        l->right = p;
        p->setParent(l);
        p->left = lr;
        if (lr) {
            lr->setParent(p);
        }
        if (!pParent) {
            *root = l;
        } else if (pParent->right == p) {
            pParent->right = l;
        } else {
            pParent->left = l;
        }
        l->setParent(pParent);
        RBNode* oldCur = *curPtr;
        RBNode* oldPar = *parentPtr;
        *parentPtr = oldCur;
        *curPtr = oldPar;
    }

    (*parentPtr)->setBlack();
    gp->setRed();
    TreeType::Rotate<TreeType::LeftRight>(*root, gp);
    return true;
}
}   // namespace f4m_141cb17b0

// @f4 0x141cb18d0
// BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned __int64,BSTextureStreamer::LocalHeap::FreeBlockAccess>::Rotate<BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned _   bstintrusiverbtree.h:436
namespace f4m_141cb18e0 {
struct TreeNode
{
    void* key;
    void* value;
    TreeNode* left;
    TreeNode* right;
    std::aligned_storage<0x18, 8>::type subtreeState;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }

    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct Tree
{
    TreeNode* root;
    void BSTIntrusiveRBTree_Rotate_2(TreeNode* node);
};

void Tree::BSTIntrusiveRBTree_Rotate_2(TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* parent = node->Parent();
    TreeNode* moved = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = moved;
    if (moved)
        moved->SetParent(node);

    if (!parent)
        root = pivot;
    else if (parent->left == node)
        parent->left = pivot;
    else
        parent->right = pivot;

    pivot->SetParent(parent);
}
}   // namespace f4m_141cb18e0

// @f4 0x141cb1940
// BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int64,BSTextureStreamer::TextureRequestAccess>::Rotate<BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int64,BSTextureSt   bstintrusiverbtree.h:436
namespace f4m_141cb1950 {
// Node of BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest, unsigned __int64,
// BSTextureStreamer::TextureRequestAccess>.  // src: PDB 1.10.155
struct TextureRequest
{
    char pad0[0x90];
    uint64_t uiParentAndBlack;  // parent pointer with the black flag in bit 0
    TextureRequest* pLeft;
    TextureRequest* pRight;
};

// Rotate a left-right step of an intrusive red-black tree.  // src: PDB 1.10.155
void BSTIntrusiveRBTree_Rotate_3(TextureRequest** arpTreeRoot, uint64_t apNode)
{
    TextureRequest* node = (TextureRequest*)apNode;
    TextureRequest* pivot = node->pRight;
    uint64_t oldParentAndBlack = node->uiParentAndBlack;
    TextureRequest* innerLeft = pivot->pLeft;
    pivot->pLeft = node;
    node->uiParentAndBlack = (node->uiParentAndBlack & 1) | (uint64_t)pivot;
    uint64_t parent = oldParentAndBlack & 0xFFFFFFFFFFFFFFFEull;
    node->pRight = innerLeft;

    if (innerLeft != nullptr)
    {
        innerLeft->uiParentAndBlack = (innerLeft->uiParentAndBlack & 1) | apNode;
    }

    if (parent == 0)
    {
        *arpTreeRoot = pivot;
        pivot->uiParentAndBlack = (pivot->uiParentAndBlack & 1) | (oldParentAndBlack & 0xFFFFFFFFFFFFFFFEull);
    }
    else
    {
        TextureRequest* parentNode = (TextureRequest*)parent;
        if (parentNode->pLeft == node)
            parentNode->pLeft = pivot;
        else
            parentNode->pRight = pivot;
        pivot->uiParentAndBlack = (pivot->uiParentAndBlack & 1) | parent;
    }
}
}   // namespace f4m_141cb1950

// @f4 0x141cb19e0
// BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned __int64,BSTextureStreamer::LocalHeap::FreeBlockAccess>::Rotate<BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned _   bstintrusiverbtree.h:436
namespace f4m_141cb19f0 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt38_141cb19f0(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[7];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[7] = (node[7] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[7] = (child[7] & 1) | reinterpret_cast<uintptr_t>(node);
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
    pivot[7] = (pivot[7] & 1) | oldParent;
}
}   // namespace f4m_141cb19f0

// @f4 0x141cb1a50
// BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int64,BSTextureStreamer::TextureRequestAccess>::Rotate<BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int64,BSTextureSt   bstintrusiverbtree.h:436
namespace f4m_141cb1a60 {
struct RBNode {
    char unk0[0x90];
    unsigned long long parentColor;
    RBNode* right;
    RBNode* left;
};

void __fastcall fn_141cb1a60(RBNode** root, RBNode* x) {
    RBNode* y = x->right;
    unsigned long long pRaw = x->parentColor;
    RBNode* r = y->left;
    y->left = x;
    x->parentColor = (x->parentColor & 1ULL) | (unsigned long long)y;
    RBNode* p = (RBNode*)(pRaw & ~1ULL);
    x->right = r;
    if (r) {
        r->parentColor = (r->parentColor & 1ULL) | (unsigned long long)x;
    }
    if (!p) {
        *root = y;
    } else if (p->left == x) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->parentColor = (y->parentColor & 1ULL) | (unsigned long long)p;
}
}   // namespace f4m_141cb1a60

// @f4 0x141cb1af0
// BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSReso   bstscattertable.h:527
namespace f4m_141cb1b00 {
struct ResID_141cb1b00 {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;

    ResID_141cb1b00(const ResID_141cb1b00& o) : file(o.file), ext(o.ext), dir(o.dir) {}

    bool operator==(const ResID_141cb1b00& o) const {
        uint64_t a = (static_cast<uint64_t>(ext) << 32) | file;
        uint64_t b = (static_cast<uint64_t>(o.ext) << 32) | o.file;
        return (a == b) & (dir == o.dir);
    }
};

struct ScatterEntry_141cb1b00 {
    ResID_141cb1b00 key;
    uint32_t unk0c;
    ScatterEntry_141cb1b00* next;

    ScatterEntry_141cb1b00(const ResID_141cb1b00& newKey, ScatterEntry_141cb1b00* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_141cb1b00;
extern "C" ScatterEntry_141cb1b00* BSTScatterTableKernel_GetNewEntry(ScatterTable_141cb1b00* table, ScatterEntry_141cb1b00* entries);
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable_141cb1b00 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141cb1b00* sentinel;

    int32_t SetAtIfNotPresent(ScatterEntry_141cb1b00* entries, uint32_t hash, const ResID_141cb1b00* key, const ResID_141cb1b00* unusedVal);
};

// src: PC_PDB_2019 0x141cb1b00
int32_t ScatterTable_141cb1b00::SetAtIfNotPresent(ScatterEntry_141cb1b00* entries, uint32_t hash, const ResID_141cb1b00* key, const ResID_141cb1b00* unusedVal) {
    int32_t result = 0;
    if (entries) {
        ScatterEntry_141cb1b00* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141cb1b00(*key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_141cb1b00* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141cb1b00* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, &entry->key, sizeof(ResID_141cb1b00), 0);
                    ScatterEntry_141cb1b00* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141cb1b00(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141cb1b00), entry, sizeof(ScatterEntry_141cb1b00));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141cb1b00(*key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141cb1b00

// @f4 0x141cb1c90
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResour   bstscattertable.h:1098
namespace f4m_141cb1ca0 {
struct Table_141cb1ca0
{
    char pad[0x20];
    void* entries;          // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed, uint32_t size);
void BSTScatterTableBase_Rehash(Table_141cb1ca0* self);
int BSTScatterTableKernel_SetAtIfNotPresent(Table_141cb1ca0* self, void* entries, uint32_t hash, const void* key, void* a, void* b);

bool BSTScatterTableBase_SetAtIfNotPresentImpl(Table_141cb1ca0* self, const void* key, void* a, void* b)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 12, 0);
    uint32_t h = hash;
    int result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->entries, h, key, a, b);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash(self);
        result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->entries, h, key, a, b);
    }
    return result == 1;
}
}   // namespace f4m_141cb1ca0

// @f4 0x141cb1d70
// BSBTreeFile::BPTree<BSTextureStreamer::Pager,BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>,16>::BPTree<BSTextureStreamer::Pager,BSBTreeFile::PGFSED   bstbtreefile.h:784
namespace f4m_141cb1d80 {
// src: reasoned name
struct Owner;

// A 0x1000-byte block whose last dword holds flags.  src: reasoned name
struct Block {
    char unknown000[0xffc];
    uint32_t flags;
};

bool BSBTreeFile_MemoryPager_AcquireRoot(Owner* owner, Block** block, void** cursor, uint32_t* isNew);

// The walk position.  src: reasoned name
struct WalkState141cb1d80 {
    Block* block;
    void* cursor;
    WalkState141cb1d80() : block(0) {}
};

// Walks an owner's blocks.  src: reasoned name
struct BlockWalker141cb1d80 {
    Owner* owner;
    WalkState141cb1d80 state;
    uint32_t index;
    uint32_t count;

    BlockWalker141cb1d80(Owner* owner);
};

BlockWalker141cb1d80::BlockWalker141cb1d80(Owner* owner)
    : owner(owner), index(0), count(0)
{
    state.cursor = 0;
    Block* first = 0;
    uint32_t isNew = 0;
    bool found = BSBTreeFile_MemoryPager_AcquireRoot(this->owner, &first, &state.cursor, &isNew);
    state.block = first;
    if (isNew)
        first->flags = 0x80000000;
    count += found;
}
}   // namespace f4m_141cb1d80

// @f4 0x141cb1de0
// BSTArray<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocato   bstarray.inl:43
namespace f4m_141cb1df0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141cb1df0

// @f4 0x141cb1ec0
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>   bstextureindex.h:140
namespace f4m_141cb1ed0 {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
class ArrayAllocatorConstructor:public BSTArrayHeapAllocator {public:ArrayAllocatorConstructor(){BSTArrayHeapAllocator_ctor(this);}};
class ArrayBaseConstructor:public BSTArrayBase {public:ArrayBaseConstructor(){BSTArrayBase_ctor(this);}};
template<class T,class Allocator>class BSTArray:public ArrayAllocatorConstructor,public ArrayBaseConstructor {};
class BSTSmartPointerIntrusiveRefCount;
template<class T,class RefPolicy>class BSTSmartPointer {public:T* pPtr;};
namespace BSResource {
 class Stream;
 struct FileID {unsigned int uiFile,uiExt;FileID():uiFile(0),uiExt(0){}};
 struct ID:FileID {unsigned int uiDir;ID():uiDir(0){}};
}
class BSReadWriteLock {
public:unsigned int uiWriterThread;
 // bscore/bsreadwritelock.h:33 PC_PDB_2019 measured volatile lock word.
 volatile unsigned int uiLock;
 BSReadWriteLock();
};
struct BSTSmallIndexScatterTableUtil {};
extern unsigned int BSTSmallIndexScatterTableUtil_uiInvalidTableA[2];
template<class T,class Access>struct BSTSmallIndexScatterTableTraits {typedef Access AccessType;};
template<class Traits>class BSTSmallIndexScatterTable:public BSTSmallIndexScatterTableUtil,public Traits::AccessType {
public:unsigned int* pTableA;unsigned int uiSize,uiMask,uiAvail,uiLastFree;
 BSTSmallIndexScatterTable():pTableA(BSTSmallIndexScatterTableUtil_uiInvalidTableA),uiSize(2),uiMask(1),uiAvail(0),uiLastFree(0){}
};
namespace BSBTreeFile {
 class MemoryPager {public:unsigned int uiPageSize;bool AcquireRoot(void*&,unsigned __int64&,unsigned int&);};
 template<class Key,unsigned int PageSize>struct PageBasics {
  static unsigned int& Header(void* page){return static_cast<unsigned int*>(page)[PageSize/sizeof(unsigned int)-1];}
 };
 template<class Desc,class Key,unsigned int PageSize>struct PGFSEDL:PageBasics<Key,PageSize> {};
 template<class Pager,class Policy,unsigned int CacheSize>class BPTree:public Policy {
 public:
  class PagePtr {public:union{void* pV;};PagePtr():pV(0){}};
  Pager* pFPol;PagePtr pRoot;unsigned __int64 uiRootPageIndex;unsigned int uiActive,uiDepth;
  BPTree(Pager* pager):pFPol(pager),uiRootPageIndex(0),uiActive(0),uiDepth(0){
   void* root=0;unsigned int created=0;
   bool acquired=pFPol->AcquireRoot(root,uiRootPageIndex,created);
   pRoot.pV=root;
   if(created)Policy::Header(root)=0x80000000u;
   uiDepth+=acquired;
  }
 };
}
namespace BSTextureStreamer {class Pager:public BSBTreeFile::MemoryPager {};template<class T>struct NativeDesc;}
namespace BSGraphics {struct TextureHeader;}
namespace BSTextureIndex {
 template<class Pager,class Header>class Index {
 public:
  struct NameIDAccess {};
  BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID*,NameIDAccess> > NameTable;
  BSTArray<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> DataFileA;
  BSResource::ID DataFileNameIDA[256];
  BSBTreeFile::BPTree<Pager,BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<Header>,BSResource::ID,4096>,16> Tr;
  BSReadWriteLock RWLock;
  Index(Pager* apPager);
 };
}
// src: PC_PDB_2019 0x141cb1ed0
template<>BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::Index(BSTextureStreamer::Pager* apPager):Tr(apPager){}
static_assert(sizeof(BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>)==3168,"Index layout");
}   // namespace f4m_141cb1ed0

// @f4 0x141cb1fa0
// BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>::NativeDesc<BSGraphics::TextureHeader>   bstexturestreamertypes.h:135
namespace f4m_141cb1fb0 {
// BSFixedString copy constructor.  // src: PDB 1.10.155
void BSFixedString_ctor(BSFixedString* dst, const BSFixedString* src);

namespace BSResource
{
    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : FileID
    {
        uint32_t uiDir;
    };
}

namespace BSGraphics
{
    struct TextureHeader
    {
        uint64_t ui64;
    };
}

namespace BSTextureStreamer
{
    struct TextureDescHeader
    {
        BSResource::ID ID;
        uint8_t ucDataFileIndex;
        uint8_t ucChunkCount;
        uint16_t usChunkOffset;
    };

    struct ChunkDesc
    {
        uint64_t uiDataFileOffset;
        uint32_t uiSize;
        uint32_t uiUncompressedSize;
        uint16_t usMipFirst;
        uint16_t usMipLast;
        uint32_t uiPadding;

        ChunkDesc()
            : uiDataFileOffset(0),
              uiSize(0),
              uiUncompressedSize(0),
              usMipFirst(0),
              usMipLast(0)
        {
        }

        ChunkDesc& operator=(const ChunkDesc& rhs)
        {
            uiDataFileOffset = rhs.uiDataFileOffset;
            uiSize = rhs.uiSize;
            uiUncompressedSize = rhs.uiUncompressedSize;
            usMipFirst = rhs.usMipFirst;
            usMipLast = rhs.usMipLast;
            return *this;
        }
    };

    template <class T>
    struct NativeDesc : TextureDescHeader
    {
        T Info;
        ChunkDesc ChunkA[4];
        BSFixedString StreamName;
    };
}

// BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>::NativeDesc<BSGraphics::TextureHeader>  // src: PDB 1.10.155
BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>* BSTextureStreamer_NativeDesc_ctor(
    BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>* self,
    const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>* arRhs)
{
    self->ID.uiFile = arRhs->ID.uiFile;
    self->ID.uiExt = arRhs->ID.uiExt;
    self->ID.uiDir = arRhs->ID.uiDir;
    self->ucDataFileIndex = arRhs->ucDataFileIndex;
    self->ucChunkCount = arRhs->ucChunkCount;
    self->usChunkOffset = arRhs->usChunkOffset;
    self->Info = arRhs->Info;
    for (int i = 0; i < 4; ++i)
    {
        self->ChunkA[i].uiDataFileOffset = 0;
        self->ChunkA[i].uiSize = 0;
        self->ChunkA[i].uiUncompressedSize = 0;
        self->ChunkA[i].usMipFirst = 0;
        self->ChunkA[i].usMipLast = 0;
    }
    BSFixedString_ctor(&self->StreamName, &arRhs->StreamName);

    BSTextureStreamer::ChunkDesc* dstChunks =
        (BSTextureStreamer::ChunkDesc*)((char*)self + self->usChunkOffset);
    const BSTextureStreamer::ChunkDesc* srcChunks =
        (const BSTextureStreamer::ChunkDesc*)((const char*)arRhs + arRhs->usChunkOffset);

    uint32_t chunkCount = arRhs->ucChunkCount;
    if (chunkCount != 0)
    {
        size_t count = chunkCount;
        do
        {
            *dstChunks++ = *srcChunks++;
        } while (--count);
    }

    return self;
}
}   // namespace f4m_141cb1fb0

// @f4 0x141cb2080
// BSTLocklessQueue::ObjMultiProdCons<BSTextureStreamer::TextureEscalateRequest,32,0>::ObjMultiProdCons<BSTextureStreamer::TextureEscalateRequest,32,0>
namespace f4m_141cb2090 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141cb2090

// @f4 0x141cb20a0
// BSTLocklessQueue::ObjMultiProdCons<BSTextureStreamer::TextureRequest,2048,0>::ObjMultiProdCons<BSTextureStreamer::TextureRequest,2048,0>
namespace f4m_141cb20b0 {
void BSTLocklessQueue_ObjQueueBase_ctor_2(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_2(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_141cb20b0

// @f4 0x141cb20c0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest,64,0>,BSTextureStreamer::TextureEscalateRequest,32,0>::ObjQueueBase<BSTLocklessQueue::PtrMul   bstlocklessqueue.h:386
namespace f4m_141cb20d0 {
namespace TextureStreaming {

struct TextureEntry {
    void* texture;
    TextureEntry() : texture(0) {}
};

struct PointerQueue {
    TextureEntry* entries[64];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;

    PointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_2(PointerQueue*, TextureEntry*);

struct TextureEntryQueue {
    TextureEntry storage[32];
    PointerQueue queued;
    PointerQueue free;

    TextureEntryQueue();
};

// src: INFERRED fixed storage and paired producer-consumer queues
TextureEntryQueue::TextureEntryQueue() {
    for (unsigned i = 0; i < 32; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_2(&free, &storage[i]);
}

}
}   // namespace f4m_141cb20d0

// @f4 0x141cb22d0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureRequest,4096,0>,BSTextureStreamer::TextureRequest,2048,0>::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<B   bstlocklessqueue.h:386
namespace f4m_141cb22e0 {
namespace BSTextureStreamer {
struct TextureHeaderDesc {
    uint64_t uiHeaderWords[16];
};
struct TextureRequest {
    TextureRequest(uint32_t auiDefault = 0);

    TextureHeaderDesc Desc;
    uint32_t uiUncompressedSizesA[4];
    uint64_t uiParentAndBlack;
    TextureRequest* pLeft;
    TextureRequest* pRight;
    TextureRequest** ppRoot;
    TextureRequest* pNext;
    TextureRequest* pAuxBatchLink;
    void* Handle;
    void* spTexture;
    void* Name;
    volatile uint32_t* puiUserTag;
    void* pInputBuffer;
    uint32_t uiMinLODOrSlice;
    uint32_t uiPriority;
    uint32_t uiReqID;
    uint32_t uiTotalLoadSize;
    volatile uint32_t uiIoTag;
    uint32_t uiIoTagValue;
    uint16_t usFirstDesiredChunk;
    uint16_t usLastDesiredChunk;
    int32_t eType;
    bool bForceSRGB;
    bool bAllowDegrade;
    bool bEscalated;
    bool bQueueAllocated;
    bool bNeedTagSignal;
    bool bDegradeInProgress;
};
}  // namespace BSTextureStreamer
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x141cb22e0
template <>
ObjQueueBase<
    PtrMultiProdCons<BSTextureStreamer::TextureRequest, 4096, 0>,
    BSTextureStreamer::TextureRequest,
    2048,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 2048; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_141cb22e0

// @f4 0x141cb24a0
// BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest,64,0>::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest,64,0>   bstlocklessqueue.h:193
namespace f4m_141cb24b0 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x200];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;
    char unknown284[0x7c];
    uint32_t count300;
    char unknown304[0x7c];
    uint32_t count380;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count200 = 0;
    count300 = 0;
    count280 = 0;
    count380 = 0;
    return this;
}
}   // namespace f4m_141cb24b0

// @f4 0x141cb24e0
// BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureRequest,4096,0>::PtrMultiProdCons<BSTextureStreamer::TextureRequest,4096,0>   bstlocklessqueue.h:193
namespace f4m_141cb24f0 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x8000];
    uint32_t count8000;
    char unknown8004[0x7c];
    uint32_t count8080;
    char unknown8084[0x7c];
    uint32_t count8100;
    char unknown8104[0x7c];
    uint32_t count8180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_2();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_2()
{
    memset(data, 0, sizeof(data));
    count8000 = 0;
    count8100 = 0;
    count8080 = 0;
    count8180 = 0;
    return this;
}
}   // namespace f4m_141cb24f0

// @f4 0x141cb2570
// BSBTreeFile::BPTree<BSTextureStreamer::Pager,BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>,16>::Cursor::Cursor   bstbtreefile.h:1244
namespace f4m_141cb2580 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Pair10 {
    uint64_t a;
    uint64_t b;
    Pair10() : a(0), b(0) {}
};

struct Cursor16_141cb2580 {
    Pair10 slots[16];
    uint64_t vals[8];
    uint32_t depth140;
    Cursor16_141cb2580();
};

// src: PC_PDB_2019 0x141cb2580
Cursor16_141cb2580::Cursor16_141cb2580() : depth140(0) {
    memset(vals, 0, sizeof(vals));
}
}   // namespace f4m_141cb2580

// @f4 0x141cb25e0
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::CursorWithEntry::CursorWithEntry   bstextureindex.h:85
namespace f4m_141cb25f0 {
extern "C" void BPTree_Cursor_ctor(void* self);
extern "C" void BSFixedString_ctor_2(void* self);

struct Cls_141cb25f0 {
    uint8_t unk000[0x148];
    uint64_t unk148;
    uint64_t unk150;
    uint16_t unk158;
    uint8_t unk15a[6];
    uint64_t unk160;
    uint64_t unk168;
    uint32_t unk170;
    uint32_t unk174;
    uint64_t unk178;
    uint64_t unk180;
    uint32_t unk188;
    uint32_t unk18c;
    uint64_t unk190;
    uint64_t unk198;
    uint32_t unk1a0;
    uint32_t unk1a4;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint32_t unk1b8;
    uint32_t unk1bc;
    uint8_t unk1c0[8];
};

extern "C" Cls_141cb25f0* Index_CursorWithEntry_ctor(Cls_141cb25f0* self)
{
    BPTree_Cursor_ctor(self);
    uint8_t* rcx = reinterpret_cast<uint8_t*>(self) + 0x1c0;
    self->unk148 = 0;
    self->unk150 = 0;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x158) = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk160 = 0;
    self->unk168 = 0;
    self->unk170 = 0;
    self->unk178 = 0;
    self->unk180 = 0;
    self->unk188 = 0;
    self->unk190 = 0;
    self->unk198 = 0;
    self->unk1a0 = 0;
    self->unk1a8 = 0;
    self->unk1b0 = 0;
    self->unk1b8 = 0;
    BSFixedString_ctor_2(rcx);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(self) + 0x156) = 0x18;
    return self;
}
}   // namespace f4m_141cb25f0

// @f4 0x141cb26b0
// BSTextureStreamer::LocalHeap::LocalHeap   bstexturestreamer.cpp:834
namespace f4m_141cb26c0 {
namespace BSTextureStreamer
{
class LocalHeap
{
public:
    struct FreeBlock
    {
        uint64_t Size;
        FreeBlock* pNext;
    };

    LocalHeap();

private:
    char* pMemoryBase;
    FreeBlock* pFreeList;
    unsigned int uiFreeBlocks;
    unsigned int uiAllocatedBlocks;

    void InsertFreeBlock(FreeBlock* block);
};
}

void BSTextureStreamer_LocalHeap_InsertFreeBlock(BSTextureStreamer::LocalHeap* heap, BSTextureStreamer::LocalHeap::FreeBlock* block);

namespace BSTextureStreamer
{
// src: PC_PDB_2019 0x141cb26c0
LocalHeap::LocalHeap()
{
    char* base = (char*)VirtualAlloc(0, 0x2000000, MEM_RESERVE, PAGE_READWRITE);
    uint64_t zero = 0;
    pMemoryBase = base;
    pFreeList = 0;
    uiFreeBlocks = 0;
    uiAllocatedBlocks = 0;
    if (VirtualAlloc(base, 0x2000000, MEM_COMMIT, PAGE_READWRITE) != 0)
    {
        FreeBlock* block = (FreeBlock*)pMemoryBase;
        block->Size = 0x1fffff0;
        block->pNext = 0;
        InsertFreeBlock(block);
    }
}
}
}   // namespace f4m_141cb26c0

// @f4 0x141cb2a50
// BSTextureStreamer::Pager::Pager   bstexturestreamer.cpp:672
namespace f4m_141cb2a60 {
void BSBTreeFile_MemoryPager_ctor(void*, void*, int);

void* BSTextureStreamer_Pager_ctor(void* apArg1, void* apArg2)
{
    BSBTreeFile_MemoryPager_ctor(apArg1, apArg2, 0x1000);
    return apArg1;
}
}   // namespace f4m_141cb2a60

// @f4 0x141cb2a80
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::Reader::Reader   bstextureindex.h:125
namespace f4m_141cb2a90 {
struct Arg1;
struct Object;

struct Memberc58_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xc58];
	Memberc58_Arg1 kc58;
};

struct Object
{
	char pad00[0x1c8];
	void* p1c8;
	Arg1* p1d0;
};

void Index_CursorWithEntry_ctor();
void BSReadWriteLock_LockForRead(void*);

Object* Index_Reader_ctor(Object* apThis, Arg1* apArg1)
{
	Index_CursorWithEntry_ctor();
	apThis->p1c8 = &apArg1->kc58;
	BSReadWriteLock_LockForRead(&apArg1->kc58);
	apThis->p1d0 = apArg1;
	return apThis;
}
}   // namespace f4m_141cb2a90

// @f4 0x141cb2b70
// BSTextureStreamer::TextureRequest::TextureRequest   bstexturestreamer.cpp:988
namespace f4m_141cb2b80 {
// src: PC_PDB_2019 0x141cb2b80
class BSFixedString { public: BSFixedString(); const char* data; };
extern long BSTextureStreamer_GlobalReqID;
namespace BSTextureStreamer {
struct Chunk {
    void* data;
    void* stream;
    unsigned size;
    Chunk() : data(0),stream(0),size(0) {}
};
struct NativeDesc {
    void* texture;
    unsigned format;
    unsigned short width, headerSize;
    void* stream;
    Chunk chunks[4];
    BSFixedString name;
    NativeDesc() : texture(0),format(0),width(0),headerSize(0),stream(0) { headerSize=24; }
};
template<class T> struct ResourceHandle { T* ptr; ResourceHandle() : ptr(0) {} };
template<class T> struct NiPointer { T* ptr; NiPointer() : ptr(0) {} };
class NiTexture;
struct TextureRequest {
    NativeDesc desc;
    unsigned uncompressedSizes[4];
    uintptr_t parentAndBlack;
    TextureRequest* left;
    TextureRequest* right;
    TextureRequest** root;
    TextureRequest* next;
    TextureRequest* auxBatchLink;
    ResourceHandle<NiTexture> handle;
    NiPointer<NiTexture> texture;
    BSFixedString name;
    volatile unsigned* userTag;
    void* inputBuffer;
    unsigned minLOD, priority, reqID, totalLoadSize;
    volatile unsigned ioTag;
    unsigned ioTagValue;
    unsigned short firstChunk, lastChunk;
    unsigned type;
    bool forceSRGB, allowDegrade, escalated, queueAllocated, needTagSignal, degradeInProgress;
    TextureRequest(bool abQueueAllocated);
};
TextureRequest::TextureRequest(bool abQueueAllocated)
    : parentAndBlack(0),left(0),right(0),root(0),next(0),auxBatchLink(0),handle(),texture(),
    inputBuffer(0),minLOD(0),priority(0),reqID(_InterlockedExchangeAdd(&BSTextureStreamer_GlobalReqID,1)),
    totalLoadSize(0),ioTag(0),ioTagValue(0),forceSRGB(false),allowDegrade(true),escalated(false),
    queueAllocated(abQueueAllocated),needTagSignal(true),degradeInProgress(false) {}
}
}   // namespace f4m_141cb2b80

// @f4 0x141cb2c80
// BSTextureStreamer::Manager::UpdateContext::UpdateContext   bstexturestreamer.cpp:1097
namespace f4m_141cb2c90 {
extern "C" void BSTextureStreamer_LocalHeap_ctor(void* self);
extern "C" void* DAT_142e2ef68;

struct TextureModifyBatch_141cb2c90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* vtable18;
    uint64_t unk20;
    void* ptr28;
    void* vtable30;
    uint64_t unk38;
    void* ptr40;
};

extern "C" TextureModifyBatch_141cb2c90* Manager_UpdateContext_ctor(TextureModifyBatch_141cb2c90* self)
{
    BSTextureStreamer_LocalHeap_ctor(self);
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    void* p20 = base + 0x20;
    self->ptr28 = p20;
    *reinterpret_cast<void**>(p20) = nullptr;
    void* p38 = base + 0x38;
    self->vtable18 = &DAT_142e2ef68;
    *reinterpret_cast<void**>(p38) = nullptr;
    self->ptr40 = p38;
    self->vtable30 = &DAT_142e2ef68;
    return self;
}
}   // namespace f4m_141cb2c90

// @f4 0x141cb2cc0
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::Writer::Writer   bstextureindex.h:105
namespace f4m_141cb2cd0 {
struct Arg1;
struct Object;

struct Memberc58_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xc58];
	Memberc58_Arg1 kc58;
};

struct Object
{
	char pad00[0x1c8];
	void* p1c8;
	Arg1* p1d0;
};

void Index_CursorWithEntry_ctor();
void BSReadWriteLock_LockForWrite(void*);

Object* Index_Writer_ctor(Object* apThis, Arg1* apArg1)
{
	Index_CursorWithEntry_ctor();
	apThis->p1c8 = &apArg1->kc58;
	BSReadWriteLock_LockForWrite(&apArg1->kc58);
	apThis->p1d0 = apArg1;
	return apThis;
}
}   // namespace f4m_141cb2cd0

// @f4 0x141cb2d30
// BSTArray<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocat   bstarray.inl:155
namespace f4m_141cb2d40 {
struct RefCountedNode_141cb2d40
{
    void* dispatch;                    
    uint32_t unk08;                    
    uint32_t refState;                 
};

struct ReferenceArrayOwner_141cb2d40
{
    BSTArrayHeapAllocator allocator;   
    uint32_t count;                    
};

void BSTArrayBase_dtor(void* obj);
void BSTArrayHeapAllocator_dtor(void* obj);

void BSTArray_dtor(ReferenceArrayOwner_141cb2d40* owner)
{
    RefCountedNode_141cb2d40** slot = (RefCountedNode_141cb2d40**)owner->allocator.data;
    if (slot != 0)
    {
        uint32_t n = owner->count;
        for (uint32_t i = 0; i < n; ++i)
        {
            RefCountedNode_141cb2d40* node = *slot;
            if (node != 0)
            {
                uint32_t observed = node->refState;
                uint32_t desired;
                uint32_t previous;
                do
                {
                    previous = observed;
                    desired = previous - 0x1000;
                    observed = _InterlockedCompareExchange((long*)&node->refState, desired, previous);
                } while (observed != previous);

                if ((desired & 0xfffff000) == 0)
                {
                    void** vtable = (void**)node->dispatch;
                    ((void (*)(RefCountedNode_141cb2d40*, int))vtable[0])(node, 1);
                }
            }
            ++slot;
        }
        owner->allocator.Deallocate();
        owner->count = 0;
    }
    BSTArrayBase_dtor(&owner->count);
    BSTArrayHeapAllocator_dtor(owner);
}
}   // namespace f4m_141cb2d40

// @f4 0x141cb2dc0
// BSTObjectArena<BSTextureStreamer::TextureRequest,BSTObjectArenaHeapAlloc,512>::~BSTObjectArena<BSTextureStreamer::TextureRequest,BSTObjectArenaHeapAlloc,512>   bstobjectarena.h:149
namespace f4m_141cb2dd0 {
struct QueueElem_141cb2dd0;
extern void BSTextureStreamer_TextureRequest_dtor(QueueElem_141cb2dd0* elem);
struct QueueElem_141cb2dd0 {
    uint64_t payload[34];
    ~QueueElem_141cb2dd0() {
        BSTextureStreamer_TextureRequest_dtor(this);
    }
};

struct QueuePage_141cb2dd0 {
    QueueElem_141cb2dd0 items[512];
    QueuePage_141cb2dd0* next;
};

struct PagedQueue_141cb2dd0 {
    QueuePage_141cb2dd0* headPage;
    QueuePage_141cb2dd0** tailNextPtr;
    QueuePage_141cb2dd0* tailPage;
    QueuePage_141cb2dd0* freePages;
    QueueElem_141cb2dd0* writePtr;
    QueueElem_141cb2dd0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_141cb2dd0* queue, QueuePage_141cb2dd0* page);

inline void PagedQueue_141cb2dd0::ReleaseHeadPage(bool freeMem) {
    QueuePage_141cb2dd0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy object-destructed paged queue entries and release all pages)
void DestroyPagedQueue_141cb2dd0(PagedQueue_141cb2dd0* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_141cb2dd0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 512) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_141cb2dd0* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_141cb2dd0

// @f4 0x141cb2f10
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::~Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>   bstextureindex.h:215
namespace f4m_141cb2f20 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x10];
	Member20_Object k20;
};

void BSTArray_dtor(void*);
void BSTSmallIndexScatterTableUtil_DeleteTable(unsigned __int64);

void BSTextureIndex_Index_dtor(Object* apThis)
{
	BSTArray_dtor(&apThis->k20);
	BSTSmallIndexScatterTableUtil_DeleteTable(apThis->u8);
}
}   // namespace f4m_141cb2f20

// @f4 0x141cb2f40
// BSTLocklessQueue::ObjMultiProdCons<BSTextureStreamer::TextureRequest,2048,0>::~ObjMultiProdCons<BSTextureStreamer::TextureRequest,2048,0>
namespace f4m_141cb2f50 {
extern "C" void BSTextureStreamer_TextureRequest_dtor(void* self);

extern "C" void BSTLocklessQueue_ObjMultiProdCons_dtor(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self) + 0x88000;
    int count = 0x7FF;
    do {
        p -= 0x110;
        BSTextureStreamer_TextureRequest_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_141cb2f50

// @f4 0x141cb2f80
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest,64,0>,BSTextureStreamer::TextureEscalateRequest,32,0>::~ObjQueueBase<BSTLocklessQueue::PtrMu
namespace f4m_141cb2f90 {
extern unsigned __int64 DAT_1458d0800;

extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);               // ReleaseEntryAction
extern void BSResource_EntryQueue_Push(void* bucket, void* entry); // EntryQueue::Push

struct QueueSlot {
    void* entry;
};

struct ObjQueueBase {
    QueueSlot queued[32];
};

struct ReleaseBucket {
    char data[24];
};

struct EntryDbSingleton {
    char pad[0x22700];
    ReleaseBucket buckets[64];
    volatile unsigned int uiStep;
};

// Destroys the escalation-request queue, returning pending entries to the
// texture database's release queue.
// Real name: BSTLocklessQueue::ObjQueueBase<...>::~ObjQueueBase  // src: PDB 1.10.155
void BSTLocklessQueue_ObjQueueBase_dtor(ObjQueueBase* self)
{
    QueueSlot* cursor = self->queued + 32;
    for (int i = 31; i >= 0; --i) {
        QueueSlot* slot = --cursor;
        void* entry = slot->entry;
        if (entry != nullptr) {
            EntryDbSingleton* db = (EntryDbSingleton*)DAT_1458d0800;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
                unsigned int uiIndex = db->uiStep + 63;
                uiIndex &= 0x3F;
                ReleaseBucket* bucket = &db->buckets[uiIndex];
                BSResource_EntryQueue_Push(bucket, entry);
            }
        }
    }
}
}   // namespace f4m_141cb2f90

// @f4 0x141cb3000
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureRequest,4096,0>,BSTextureStreamer::TextureRequest,2048,0>::~ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<
namespace f4m_141cb3010 {
extern "C" void BSTextureStreamer_TextureRequest_dtor(void* self);

extern "C" void BSTLocklessQueue_ObjQueueBase_dtor_2(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self) + 0x88000;
    int count = 0x7FF;
    do {
        p -= 0x110;
        BSTextureStreamer_TextureRequest_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_141cb3010

// @f4 0x141cb3510
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::Reader::~Reader   bstextureindex.h:127
namespace f4m_141cb3520 {
struct BSFixedString
{
    ~BSFixedString();
};

void BSReadWriteLock_UnlockRead(void* object);

struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Object
{
    Element unknown000[16];
    uint32_t unknown100[16];
    uint32_t count;
    uint8_t unknown144[0x7c];
    BSFixedString string;
    void* unknown1c8;
};

void Index_Reader_dtor(Object* object)
{
    uint32_t count = object->count;
    if (count != 0)
    {
        uint32_t index = count - 1;
        do
        {
            object->unknown000[index].unknown008 = 0;
            object->unknown100[index] = 0;
        } while (index-- != 0);
        object->count = 0;
    }
    void* link = object->unknown1c8;
    if (link != NULL)
        BSReadWriteLock_UnlockRead(link);
    object->string.~BSFixedString();
}
}   // namespace f4m_141cb3520

// @f4 0x141cb3590
// BSTextureStreamer::TextureEscalateRequest::~TextureEscalateRequest
namespace f4m_141cb35a0 {
struct EntryNode_141cb35a0 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_141cb35a0* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_141cb35a0* apEntry);

struct QueueSlot_141cb35a0 {
    EntryNode_141cb35a0* pHead;
    EntryNode_141cb35a0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_141cb35a0* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_141cb35a0 {
    QueueSlot_141cb35a0 Buckets[64];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_141cb35a0* apEntry) {
        uint32_t s = uiStep + (64U - 1U);
        Buckets[s & (64U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_141cb35a0 {
    uint64_t aHeader[17632];
    BucketQueue_141cb35a0 ReleaseQueue;
};

extern "C" EntryDBMgr_141cb35a0* DAT_1458d0800;

struct RHandle_141cb35a0 {
    EntryNode_141cb35a0* pEntry;
    ~RHandle_141cb35a0();
};

// src: PC_PDB_2019 0x141cb35a0
RHandle_141cb35a0::~RHandle_141cb35a0() {
    EntryNode_141cb35a0* entry = pEntry;
    if (entry) {
        EntryDBMgr_141cb35a0* db = DAT_1458d0800;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_141cb35a0

// @f4 0x141cb35f0
// BSTextureStreamer::TextureModifyBatchNoLimit::~TextureModifyBatchNoLimit
namespace f4m_141cb3600 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void BSTObjectArena_dtor(void* apThis);
extern void* DAT_142e2ef68[];

void BSTextureStreamer_TextureModifyBatchNoLimit_dtor(Object* apThis)
{
	BSTObjectArena_dtor(&apThis->k18);
	apThis->pVtable = DAT_142e2ef68;
}
}   // namespace f4m_141cb3600

// @f4 0x141cb36e0
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::Writer::~Writer   bstextureindex.h:107
namespace f4m_141cb36f0 {
struct BSFixedString
{
    ~BSFixedString();
};

void BSReadWriteLock_UnlockWrite(void* object);

struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Object
{
    Element unknown000[16];
    uint32_t unknown100[16];
    uint32_t count;
    uint8_t unknown144[0x7c];
    BSFixedString string;
    void* unknown1c8;
};

void Index_Writer_dtor(Object* object)
{
    uint32_t count = object->count;
    if (count != 0)
    {
        uint32_t index = count - 1;
        do
        {
            object->unknown000[index].unknown008 = 0;
            object->unknown100[index] = 0;
        } while (index-- != 0);
        object->count = 0;
    }
    void* link = object->unknown1c8;
    if (link != NULL)
        BSReadWriteLock_UnlockWrite(link);
    object->string.~BSFixedString();
}
}   // namespace f4m_141cb36f0

// @f4 0x141cb3760
// BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>::operator=   bstexturestreamertypes.h:139
namespace f4m_141cb3770 {
// One 0x18-byte inline element of the record.  src: reasoned name
struct Entry
{
    uint64_t field0;    // +0x00
    uint32_t field8;    // +0x08
    uint32_t fieldc;    // +0x0c
    uint16_t field10;   // +0x10
    uint16_t field12;   // +0x12
    uint32_t pad14;     // +0x14

    Entry& operator=(const Entry& other)
    {
        field0 = other.field0;
        field8 = other.field8;
        fieldc = other.fieldc;
        field10 = other.field10;
        field12 = other.field12;
        return *this;
    }
};

// The 0x80-byte record copied here.  src: reasoned name
struct Record
{
    uint32_t field0;        // +0x00
    uint32_t field4;        // +0x04
    uint32_t field8;        // +0x08
    uint8_t  fieldc;        // +0x0c
    uint8_t  count;         // +0x0d
    uint16_t offset;        // +0x0e
    uint8_t  field10[8];    // +0x10
    uint8_t  inlineData[0x60];   // +0x18
    void*    ref;           // +0x78
};

extern "C" void* BSFixedString_op_assign(void* dest, const void* source);

// Copies one record, including its inline element array.  src: reasoned name
Record* BSTextureStreamer_NativeDesc_op_assign(Record* self, const Record* source)
{
    self->field8 = source->field8;

    uint64_t packed = ((uint64_t)source->field4 << 32) | source->field0;
    self->field0 = (uint32_t)packed;
    self->field4 = (uint32_t)(packed >> 32);

    self->fieldc = source->fieldc;
    self->count = source->count;
    self->offset = source->offset;
    *(uint64_t*)self->field10 = *(const uint64_t*)source->field10;
    self->field10[7] = 0;

    BSFixedString_op_assign(&self->ref, &source->ref);

    Entry* destEntry = (Entry*)((char*)self + self->offset);
    const Entry* srcEntry = (const Entry*)((const char*)source + source->offset);
    uint32_t count = source->count;
    for (uint32_t i = 0; i < count; ++i)
    {
        *destEntry++ = *srcEntry++;
    }

    return self;
}
}   // namespace f4m_141cb3770

// @f4 0x141cb39e0
// BSTSetBase<BSTSetTraits<BSResource::ID,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_b4ccce7bfc1f0eaf25b9bd0b5299d209> >::operator()   bstset.h:155
namespace f4m_141cb39f0 {
uint64_t BSBTreeFile_BPTree_CursorGoto(uint64_t, uint64_t, uint64_t);
uint64_t BSBTreeFile_BPTree_CursorRemoveAt(uint64_t, uint64_t, uint64_t);

uint32_t BSTSetBase_SetForEachConstShimFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    const uint64_t callResult1 = BSBTreeFile_BPTree_CursorGoto((value2 + 0x999f8), value3, arg2);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    BSBTreeFile_BPTree_CursorRemoveAt((value5 + 0x999f8), value7, value6);
    return 1;
}
}   // namespace f4m_141cb39f0

// @f4 0x141cb3a80
// BSTextureStreamer::TextureRequest::`default constructor closure'
namespace f4m_141cb3a90 {
namespace BSTextureStreamer
{
	struct NativeDesc
	{
		uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
		uint64_t q8, q9, q10, q11, q12, q13, q14, q15;
	};

	struct TextureRequest
	{
		TextureRequest(bool abForceSRGB = true);

		NativeDesc Desc;
		uint32_t uiUncompressedSizes0;
		uint32_t uiUncompressedSizes1;
		uint32_t uiUncompressedSizes2;
		uint32_t uiUncompressedSizes3;
		uint64_t uiParentAndBlack;
		TextureRequest* pLeft;
		TextureRequest* pRight;
		TextureRequest** ppRoot;
		TextureRequest* pNext;
		TextureRequest* pAuxBatchLink;
		uint64_t Handle;
		void* spTexture;
		const char* Name;
		volatile uint32_t* puiUserTag;
		void* pInputBuffer;
		uint32_t uiMinLODOrSlice;
		uint32_t uiPriority;
		uint32_t uiReqID;
		uint32_t uiTotalLoadSize;
		volatile uint32_t uiIoTag;
		uint32_t uiIoTagValue;
		uint16_t usFirstDesiredChunk;
		uint16_t usLastDesiredChunk;
		uint32_t eType;
		bool bForceSRGB;
		bool bAllowDegrade;
		bool bEscalated;
		bool bQueueAllocated;
		bool bNeedTagSignal;
		bool bDegradeInProgress;
	};
}

// src: PC_PDB_2019 0x141cb3a90
BSTextureStreamer::TextureRequest g_textureRequests[2];
}   // namespace f4m_141cb3a90

// @f4 0x141cb3b30
// BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_141cb3b40 {
// src: PC_PDB_2019 0x141cb3b40
// BSMain/BSTextureStreamer.cpp: BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();

    // The reference count lives in the upper 20 bits of m_uiFlags; returns the remaining count bits.
    unsigned int DecRef()
    {
        unsigned int uiCurrent = m_uiFlags;
        unsigned int uiExpected;
        unsigned int uiNew;
        do
        {
            uiExpected = uiCurrent;
            uiNew = uiExpected - 0x1000;
            uiCurrent = (unsigned int)_InterlockedCompareExchange(reinterpret_cast<long*>(&m_uiFlags), (long)uiNew, (long)uiExpected);
        } while (uiCurrent != uiExpected);
        return uiNew & 0xFFFFF000;
    }

    unsigned int m_uiTotalSize;
    unsigned int m_uiFlags;
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* pPtr)
    {
        if (pPtr->DecRef() == 0)
            delete pPtr;
    }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }

    T* pPtr;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPointer;

void* BSTSmartPointer_scalar_deleting_destructor(StreamPointer* pPointer, unsigned int uiFlags)
{
    pPointer->~StreamPointer();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pPointer, false);
    return pPointer;
}
}   // namespace f4m_141cb3b40

// @f4 0x141cb3bc0
// BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>::`scalar deleting destructor'
namespace f4m_141cb3bd0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_141cb3bd0 {
    uint8_t unk00[0x78];
};

extern "C" Cls_141cb3bd0* BSTextureStreamer_NativeDesc_scalar_deleting_destructor(Cls_141cb3bd0* self, uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x78);
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141cb3bd0

// @f4 0x141cb3c20
// BSTextureStreamer::Manager::`scalar deleting destructor'
namespace f4m_141cb3c30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTextureStreamer_Manager_dtor(void*, int);

void* BSTextureStreamer_Manager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTextureStreamer_Manager_dtor(apArg1, apArg2);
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
}   // namespace f4m_141cb3c30

// @f4 0x141cb3c80
// BSTextureStreamer::StreamDetailI::`scalar deleting destructor'
namespace f4m_141cb3c90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e2ef88[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTextureStreamer_StreamDetailI_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142e2ef88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141cb3c90

// @f4 0x141cb3cd0
// BSTextureStreamer::TextureModifyBatch::`scalar deleting destructor'
namespace f4m_141cb3ce0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e2ef68[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTextureStreamer_TextureModifyBatch_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142e2ef68;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141cb3ce0

// @f4 0x141cb3d20
// BSTextureStreamer::TextureModifyBatchNoLimit::`scalar deleting destructor'
namespace f4m_141cb3d30 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void BSTObjectArena_dtor(void* apThis);
extern void* DAT_142e2ef68[];

Object* BSTextureStreamer_TextureModifyBatchNoLimit_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSTObjectArena_dtor(&apThis->k18);
	apThis->pVtable = DAT_142e2ef68;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141cb3d30

// @f4 0x141cb3d90
// BSTextureStreamer::TextureRequest::`scalar deleting destructor'
namespace f4m_141cb3da0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTextureStreamer_TextureRequest_dtor(void*, int);

void* BSTextureStreamer_TextureRequest_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTextureStreamer_TextureRequest_dtor(apArg1, apArg2);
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
}   // namespace f4m_141cb3da0

// @f4 0x141cb3df0
// BSTextureStreamer::zlibStreamDetail::`scalar deleting destructor'
namespace f4m_141cb3e00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e2ef88[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTextureStreamer_zlibStreamDetail_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142e2ef88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141cb3e00

// @f4 0x141cb3e40
// BSTArray<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141cb3e50 {
struct RefObject {
    char pad[0xc];
    volatile long refs;

    void AddRef() {
        long seen = refs;
        long expected;
        do {
            expected = seen;
            seen = _InterlockedCompareExchange(&refs, expected + 0x1000, expected);
        } while (seen != expected);
    }
};

struct RefArray : BSTArrayHeapAllocator {
    BSTArrayBase base;
    RefObject** items() { return (RefObject**)data; }
};

uint32_t BSTArray_Add(RefArray* self, RefObject** item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    uint32_t index = self->base.AddUninitialized(functor, self->capacity, 8);
    if (index != 0xFFFFFFFF) {
        RefObject** slot = self->items() + index;
        if (slot) {
            *slot = *item;
            RefObject* obj = *item;
            if (obj)
                obj->AddRef();
        }
    }
    return index;
}
}   // namespace f4m_141cb3e50

// @f4 0x141cb3ec0
// BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest,64,0>::Add   bstlocklessqueue.h:218
namespace f4m_141cb3ed0 {
struct QueueItem;

struct RingCursor
{
    __declspec(align(128)) volatile long index;
};

struct ConcurrentRing
{
    QueueItem* slots[64];
    uint8_t counterSeparation[128];
    RingCursor consumed;
    RingCursor published;
    RingCursor reserved;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);

void BSTLocklessQueue_PtrMultiProdCons_Add_2(ConcurrentRing* queue, QueueItem* item)
{
    long position = queue->reserved.index;
    for (;;)
    {
        const long next = position + 1;
        if (((queue->consumed.index ^ next) & 0x3f) == 0)
        {
            Sleep(0);
        }
        else if (_InterlockedCompareExchange(&queue->reserved.index, next, position) == position)
        {
            break;
        }
        position = queue->reserved.index;
    }

    position &= 0x3f;
    queue->slots[position] = item;
    long published = queue->published.index;
    uint32_t slot = published & 0x3f;
    while (queue->slots[slot] && queue->published.index != queue->reserved.index &&
           _InterlockedCompareExchange(&queue->published.index, published + 1, published) == published)
    {
        published = queue->published.index;
        slot = published & 0x3f;
    }
}
}   // namespace f4m_141cb3ed0

// @f4 0x141cb3f80
// BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureRequest,4096,0>::Add   bstlocklessqueue.h:218
namespace f4m_141cb3f90 {
struct LockFreeQueue_141cb3f90 {
    void* items[0x1000];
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
void LockFreeQueue_141cb3f90::BSTLocklessQueue_PtrMultiProdCons_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xfff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xfff] = item;
    long tail = writeTail;
    if (items[tail & 0xfff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xfff]);
    }
}
}   // namespace f4m_141cb3f90

// @f4 0x141cb4050
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::AddDataFile   bstextureindex.h:194
namespace f4m_141cb4060 {
struct Stream_141cb4060 { void* vtable; };
struct SmartPtr_141cb4060 { Stream_141cb4060* pPtr; };
struct FileID_141cb4060
{
	unsigned int unk00;
	unsigned int unk04;
};
struct ID_141cb4060 : FileID_141cb4060
{
	unsigned int uiDir;
};
struct ArrayBase_141cb4060
{
	void* pData;
	unsigned int unk08;
	unsigned int unk0C;
};
struct StreamArray_141cb4060 : ArrayBase_141cb4060
{
};
struct Index_141cb4060
{
	unsigned char NameTable[32];
	StreamArray_141cb4060 DataFileA;
	unsigned int uiNumDataFiles;
	unsigned char pad34[4];
	ID_141cb4060 DataFileNameIDA[256];
};

void BSTArray_Add(StreamArray_141cb4060* a_array, const SmartPtr_141cb4060* a_stream);
SmartPtr_141cb4060* BSTSmartPointer_op_assign(SmartPtr_141cb4060* a_this, const SmartPtr_141cb4060* a_other);

// src: PC_PDB_2019 0x141cb4060
void BSTextureIndex_Index_AddDataFile(Index_141cb4060* a_this, const SmartPtr_141cb4060* arspStream,
	const ID_141cb4060* aNameID, unsigned int aDataFileIndex)
{
	if (aDataFileIndex == a_this->uiNumDataFiles)
	{
		BSTArray_Add(&a_this->DataFileA, arspStream);
		ID_141cb4060& dst = a_this->DataFileNameIDA[aDataFileIndex];
		dst.uiDir = aNameID->uiDir;
		unsigned long long packed = ((unsigned long long)aNameID->unk04 << 32) | aNameID->unk00;
		*(unsigned int*)&dst.unk00 = (unsigned int)packed;
		*(unsigned int*)&dst.unk04 = (unsigned int)(packed >> 32);
	}
	else
	{
		SmartPtr_141cb4060* dataFiles = (SmartPtr_141cb4060*)a_this->DataFileA.pData;
		BSTSmartPointer_op_assign(dataFiles + aDataFileIndex, arspStream);
	}
}
}   // namespace f4m_141cb4060

// @f4 0x141cb40e0
// BSTArray<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141cb40f0 {
struct BSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_141cb40f0

// @f4 0x141cb4370
// BSTextureStreamer::LocalHeap::Allocate   bstexturestreamer.cpp:875
namespace f4m_141cb4380 {
class BSTextureStreamer
{
public:
    // src: PC_PDB_2019 (BSTextureStreamer::LocalHeap, 24 bytes: a 32 MB block carved into 64-byte-aligned blocks)
    class LocalHeap
    {
    public:
        // A block header; free blocks are also nodes of the size tree and of a ring of blocks of the same size.
        // src: reasoned layout (the size keeps two flag bits on top: allocated and first of its size)
        struct FreeBlock
        {
            unsigned __int64 uiSize;   // 0x00
            FreeBlock* pPrevious;      // 0x08 the block before this one in memory
            FreeBlock* pLeft;          // 0x10
            FreeBlock* pRight;         // 0x18
            FreeBlock* pParent;        // 0x20
            FreeBlock* pNext;          // 0x28 ring of free blocks of the same size
            FreeBlock* pPrev;          // 0x30
        };

        void* Allocate(unsigned int auiSize);

    private:
        void RemoveFreeBlock(FreeBlock* apBlock);   // private in the map

    public:
        char* pMemoryBase;              // 0x00
        FreeBlock* pFreeList;           // 0x08 the root of the size tree
        unsigned int uiFreeBlocks;      // 0x10
        unsigned int uiAllocatedBlocks; // 0x14
    };
};

typedef BSTextureStreamer::LocalHeap::FreeBlock FreeBlock;

// BSTIntrusiveRBTree<FreeBlock,unsigned __int64,FreeBlockAccess>::Insert (no bound name in the symbol map): inserts the
// block, and returns in arpExisting the block of the same size already in the tree (or the block itself)
void BSTIntrusiveRBTree_Insert(FreeBlock*& arpRoot, FreeBlock* apBlock, FreeBlock*& arpExisting);

// src: reasoned name (the best-fit search of the size tree: the smallest free block that is large enough)
// Q14: an inline helper (probably the tree's own lookup, name unknown); written in the body, the walk takes other registers
inline FreeBlock* FindBestFit(FreeBlock* apRoot, unsigned __int64 auiSize)
{
    const unsigned __int64 uiSizeMask = 0x3fffffffffffffffULL;
    // Q14: best, bestSize, then the walk pointer (another declaration order swaps rcx and rdx in the walk)
    FreeBlock* pBest = 0;
    unsigned __int64 uiBestSize = (unsigned __int64)-1;
    FreeBlock* pNode = apRoot;
    while (pNode)
    {
        if (uiBestSize == auiSize)
            break;
        unsigned __int64 uiNodeSize = pNode->uiSize & uiSizeMask;
        if (uiNodeSize >= auiSize && uiNodeSize < uiBestSize)
        {
            pBest = pNode;
            uiBestSize = uiNodeSize;
        }
        if (auiSize < uiNodeSize)
            pNode = pNode->pLeft;
        else if (auiSize > uiNodeSize)
            pNode = pNode->pRight;
    }
    return pBest;
}

// src: PC_PDB_2019 0x141cb4380
void* BSTextureStreamer::LocalHeap::Allocate(unsigned int auiSize)
{
    void* pResult = 0;
    auiSize += 0x3f;
    auiSize &= ~0x3fu;
    if (uiFreeBlocks != 0)
    {
        FreeBlock* pBlock = FindBestFit(pFreeList, auiSize);
        if (pBlock)
        {
            const unsigned __int64 uiSizeMask = 0x3fffffffffffffffULL;
            unsigned __int64 uiBlockSize = pBlock->uiSize & uiSizeMask;
            unsigned __int64 uiRemaining = uiBlockSize - auiSize;
            char* pMemory = reinterpret_cast<char*>(pBlock) + 0x10;
            RemoveFreeBlock(pBlock);

            if (uiRemaining >= 0x40)
            {
                FreeBlock* pRemainder = reinterpret_cast<FreeBlock*>(pMemory + auiSize);
                FreeBlock* pFollowing = 0;
                pRemainder->uiSize = uiRemaining - 0x10;
                pRemainder->pPrevious = pBlock;
                pBlock->uiSize = auiSize | 0x8000000000000000ULL;

                char* pRemainderEnd = reinterpret_cast<char*>(pRemainder) + (pRemainder->uiSize & uiSizeMask) + 0x10;
                char* pHeapEnd = pMemoryBase + 0x2000000;
                pFollowing = (pRemainderEnd < pHeapEnd) ? reinterpret_cast<FreeBlock*>(pRemainderEnd) : 0;
                if (pFollowing)
                    pFollowing->pPrevious = pRemainder;

                FreeBlock* pExisting = 0;
                BSTIntrusiveRBTree_Insert(pFreeList, pRemainder, pExisting);
                FreeBlock* pInsertionPoint = pExisting;
                if (pInsertionPoint == pRemainder)
                {
                    pRemainder->pPrev = pRemainder;
                    pRemainder->pNext = pRemainder;
                    pRemainder->uiSize |= 0x4000000000000000ULL;
                }
                else
                {
                    pRemainder->pPrev = pInsertionPoint;
                    pRemainder->pNext = pInsertionPoint->pNext;
                    pInsertionPoint->pNext->pPrev = pRemainder;
                    pInsertionPoint->pNext = pRemainder;
                }
                ++uiFreeBlocks;
            }
            else
            {
                pBlock->uiSize = uiBlockSize | 0x8000000000000000ULL;
            }

            ++uiAllocatedBlocks;
            pResult = pMemory;
        }
    }
    return pResult;
}
}   // namespace f4m_141cb4380

// @f4 0x141cb48f0
// BSTObjectArena<BSTextureStreamer::TextureRequest,BSTObjectArenaHeapAlloc,512>::Begin   bstobjectarena.h:554
namespace f4m_141cb4900 {
// Position in a chunked buffer, paired with the buffer that owns it.
struct ChunkCursor
{
    ChunkCursor(char* position, void* owner) : position(position), owner(owner) {}

    char* position;
    void* owner;
};

// Reader over a chunked buffer; each pool block ends with a link to the next block.
struct ChunkReader
{
    void* owner;        // 0x00
    uint64_t pad08;
    char* pool;         // 0x10
    uint64_t pad18;
    char* start;        // 0x20
    char* current;      // 0x28

    char* StartPosition() const
    {
        char* position = start;
        if (pool)
        {
            char** link = (char**)(pool + 0x22000);
            if (position >= (char*)link && *link)
                position = *link;
        }
        return position;
    }

    ChunkCursor BSTObjectArena_Begin() const;
};

// Returns the cursor for the current position; at the start it follows the block link when the start is past the end.
ChunkCursor ChunkReader::BSTObjectArena_Begin() const
{
    return current == start ? ChunkCursor(StartPosition(), 0) : ChunkCursor(owner ? current : 0, owner);
}
}   // namespace f4m_141cb4900

// @f4 0x141cb49a0
// BSTextureStreamer::Manager::CalculateTotalSrcSize   bstexturestreamer.cpp:1341
namespace f4m_141cb49b0 {
namespace BSTextureStreamer
{
    struct ChunkInfo
    {
        uint32_t uiSrcSize;
        uint32_t unk04;
        uint32_t unk08;
        uint32_t unk0C;
        uint32_t unk10;
        uint32_t unk14;
    };

    struct NativeDesc
    {
        uint64_t unk00;
        uint8_t storage[6];
        uint16_t usChunkOffset;
        uint8_t unk10[0x70];

        const ChunkInfo* GetChunks() const
        {
            return reinterpret_cast<const ChunkInfo*>(storage + usChunkOffset);
        }
    };

    struct TextureRequest
    {
        NativeDesc Desc;
        uint32_t uiUncompressedSizesA[4];
        uint64_t uiParentAndBlack;
        TextureRequest* pLeft;
        TextureRequest* pRight;
        TextureRequest** ppRoot;
        TextureRequest* pNext;
        TextureRequest* pAuxBatchLink;
        uint64_t Handle;
        void* spTexture;
        const char* Name;
        volatile uint32_t* puiUserTag;
        void* pInputBuffer;
        uint32_t uiMinLODOrSlice;
        uint32_t uiPriority;
        uint32_t uiReqID;
        uint32_t uiTotalLoadSize;
        volatile uint32_t uiIoTag;
        uint32_t uiIoTagValue;
        uint16_t usFirstDesiredChunk;
        uint16_t usLastDesiredChunk;
        uint32_t eType;
        bool bForceSRGB;
        bool bAllowDegrade;
        bool bEscalated;
        bool bQueueAllocated;
        bool bNeedTagSignal;
        bool bDegradeInProgress;
    };

    class Manager
    {
    public:
        static unsigned int CalculateTotalSrcSize(TextureRequest* apReq);
    };

    // src: PC_PDB_2019 0x141cb49b0
    unsigned int Manager::CalculateTotalSrcSize(TextureRequest* apReq)
    {
        unsigned int uiTotal = 0;
        for (unsigned int i = apReq->usFirstDesiredChunk, uiLast = apReq->usLastDesiredChunk; i <= uiLast; ++i)
        {
            uiTotal += apReq->Desc.GetChunks()[i].uiSrcSize;
        }
        apReq->uiTotalLoadSize = uiTotal;
        return uiTotal;
    }
}
}   // namespace f4m_141cb49b0

// @f4 0x141cb4a80
// BSResource::EntryDB<BSTextureDB::DBTraits>::Cancel   bsresourceentrydb.h:1744
namespace f4m_141cb4a90 {
struct EntryNode_141cb4a90 {
    uint64_t fields[4];
};

struct RHandle_141cb4a90 {
    EntryNode_141cb4a90* pEntry;
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode_141cb4a90* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_141cb4a90* apEntry);
extern "C" void BSResource_RHandleType_op_assign(RHandle_141cb4a90* apHandle, EntryNode_141cb4a90* apVal);

struct QueueSlot_141cb4a90 {
    EntryNode_141cb4a90* pHead;
    EntryNode_141cb4a90** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_141cb4a90* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_141cb4a90 {
    QueueSlot_141cb4a90 Buckets[64];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_141cb4a90* apEntry) {
        uint32_t s = uiStep + (64U - 1U);
        Buckets[s & (64U - 1U)].Push(apEntry);
    }
};

struct EntryDB_141cb4a90 {
    uint64_t aHeader[17632];
    BucketQueue_141cb4a90 CancelQueue;

    void Cancel(RHandle_141cb4a90& arHandle);
};

// src: PC_PDB_2019 0x141cb4a90
void EntryDB_141cb4a90::Cancel(RHandle_141cb4a90& arHandle) {
    EntryNode_141cb4a90* pEntry = arHandle.pEntry;
    if (pEntry) {
        if (BSResource_EntryDBBaseUtil_TryFailEntryAction(pEntry) == 1) {
            CancelQueue.Push(pEntry);
        }
        BSResource_RHandleType_op_assign(&arHandle, 0);
    }
}
}   // namespace f4m_141cb4a90

// @f4 0x141cb4af0
// BSTextureStreamer::TextureModifyBatch::Cleanup   bstexturestreamer.h:76
namespace f4m_141cb4b00 {
// Does nothing (an empty override or callback).
void BSTextureStreamer_TextureModifyBatch_Cleanup()
{
}
}   // namespace f4m_141cb4b00

// @f4 0x141cb4b00
// BSTextureStreamer::TextureModifyBatchNoLimit::Cleanup   bstexturestreamer.cpp:3374
namespace f4m_141cb4b10 {
// src: PC_PDB_2019 0x141cb4b10

namespace BSTextureStreamer {

struct TextureRequest {
    uint8_t m_pad00[0xb8];
    TextureRequest* m_next; // +0xb8
    uint8_t m_padC0[0x4d];
    uint8_t m_flag;         // +0x10d
    uint8_t m_pad10e[2];

    ~TextureRequest();
};

struct Chunk {
    TextureRequest m_items[0x200]; // 0x22000 bytes
    Chunk* m_next;                 // +0x22000
};

struct RequestQueue {
    Chunk* m_head;           // +0x00
    Chunk** m_tailNext;      // +0x08
    Chunk* m_tail;           // +0x10
    Chunk* m_freeList;       // +0x18
    TextureRequest* m_end;   // +0x20
    TextureRequest* m_begin; // +0x28
    uint32_t m_count;        // +0x30
    uint32_t m_pad34;

    struct Iterator {
        TextureRequest* m_cur;
        Chunk* m_chunk;

        Iterator(TextureRequest* cur, Chunk* chunk) : m_cur(cur), m_chunk(chunk) {}
        Iterator(const Iterator& rhs) : m_cur(rhs.m_cur), m_chunk(rhs.m_chunk) {}

        void Next() {
            ++m_cur;
            if (m_cur >= &m_chunk->m_items[0x200]) {
                m_chunk = m_chunk->m_next;
                if (m_chunk) {
                    m_cur = &m_chunk->m_items[0];
                }
            }
        }
    };

    TextureRequest* End() const {
        TextureRequest* cur = m_end;
        if (m_tail && cur >= &m_tail->m_items[0x200] && m_tail->m_next) {
            cur = &m_tail->m_next->m_items[0];
        }
        return cur;
    }

    Iterator Begin() const {
        return (m_begin == m_end)
            ? Iterator(End(), 0)
            : Iterator(m_head ? m_begin : 0, m_head);
    }

    void PopFront() {
        m_begin->~TextureRequest();
        Chunk* head = m_head;
        m_begin += 1;
        if (m_begin >= &head->m_items[0x200]) {
            Chunk* next = head->m_next;
            if (head == m_tail) {
                m_end = 0;
                m_begin = 0;
                m_tailNext = &m_head;
                m_tail = 0;
            } else {
                m_begin = &next->m_items[0];
            }
            head->m_next = m_freeList;
            Chunk* oldHead = m_head;
            m_head = next;
            m_freeList = oldHead;
        }
        --m_count;
    }
};

class TextureModifyBatchNoLimit {
public:
    uint8_t m_pad08[0x10];
    RequestQueue m_queue;    // +0x18
    TextureRequest* m_list0; // +0x50
    TextureRequest* m_list1; // +0x58
    bool m_dirty;            // +0x60

private:
    virtual void Cleanup();
};

void TextureModifyBatchNoLimit::Cleanup() {
    while (m_queue.m_count != 0) {
        if (m_queue.m_begin->m_flag != 0) {
            break;
        }
        m_queue.PopFront();
    }

    if (m_queue.m_count != 0) {
        m_list1 = 0;
        m_list0 = 0;
        RequestQueue::Iterator it = m_queue.Begin();
        TextureRequest* end = m_queue.End();
        while (it.m_cur != end) {
            TextureRequest* req = it.m_cur;
            req->m_next = 0;
            TextureRequest** slot = (req->m_flag != 0) ? &m_list1 : &m_list0;
            *slot = req;
            it.Next();
        }
        m_dirty = true;
    }
}

}
}   // namespace f4m_141cb4b10

// @f4 0x141cb4c80
// BSTArray<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141cb4c90 {
namespace BSResource
{
class Stream
{
public:
    virtual void Destroy(uint32_t flags) throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() throw()
    {
        T* s = pPtr;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    void Clear(bool abFreeMemory);

    BSTArrayBase base;                    // 0x10
};

// src: PC_PDB_2019 0x141cb4c90
template <>
void BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
    typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> T;
    T* items = static_cast<T*>(this->data);
    if (items)
    {
        uint32_t size = base.size;
        if (size != 0)
        {
            uint64_t count = size;
            T* it = items;
            do
            {
                it->~T();
                ++it;
            } while (--count != 0);
        }
        if (abFreeMemory)
            this->Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_141cb4c90

// @f4 0x141cb4d20
// BSTObjectArena<BSTextureStreamer::TextureRequest,BSTObjectArenaHeapAlloc,512>::Clear   bstobjectarena.h:367
namespace f4m_141cb4d30 {
struct QueueElem_141cb4d30;
extern void BSTextureStreamer_TextureRequest_dtor(QueueElem_141cb4d30* elem);
struct QueueElem_141cb4d30 {
    uint64_t payload[34];
    ~QueueElem_141cb4d30() {
        BSTextureStreamer_TextureRequest_dtor(this);
    }
};

struct QueuePage_141cb4d30 {
    QueueElem_141cb4d30 items[512];
    QueuePage_141cb4d30* next;
};

struct PagedQueue_141cb4d30 {
    QueuePage_141cb4d30* headPage;
    QueuePage_141cb4d30** tailNextPtr;
    QueuePage_141cb4d30* tailPage;
    QueuePage_141cb4d30* freePages;
    QueueElem_141cb4d30* writePtr;
    QueueElem_141cb4d30* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_141cb4d30* queue, QueuePage_141cb4d30* page);

inline void PagedQueue_141cb4d30::ReleaseHeadPage(bool freeMem) {
    QueuePage_141cb4d30* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear object-destructed paged queue entries and optionally release page pool)
void ClearPagedQueue_141cb4d30(PagedQueue_141cb4d30* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_141cb4d30();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 512) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_141cb4d30* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_141cb4d30

// @f4 0x141cb4e80
// BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *,BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::NameIDAccess> >::Clear   bstsmallindexscattertable.h:226
namespace f4m_141cb4e90 {
extern unsigned char BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

void BSTSmallIndexScatterTableUtil_DeleteTable(unsigned char* pointer);
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(unsigned char* pointer, int32_t count);

struct Object
{
    uint8_t unknown000[0x8];
    unsigned char* unknown008;
    int32_t unknown010;
    int32_t unknown014;
    int32_t unknown018;
    int32_t unknown01c;
};

void BSTSmallIndexScatterTable_Clear(Object* object, bool flag)
{
    unsigned char* pointer = object->unknown008;
    if (pointer == BSTSmallIndexScatterTableUtil_uiInvalidTableA)
        return;

    if (flag)
    {
        BSTSmallIndexScatterTableUtil_DeleteTable(pointer);
        object->unknown008 = BSTSmallIndexScatterTableUtil_uiInvalidTableA;
        object->unknown014 = 1;
        object->unknown010 = 2;
        object->unknown018 = 0;
        object->unknown01c = 1;
        return;
    }

    BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(pointer, object->unknown010);
    int32_t value = object->unknown010;
    object->unknown018 = value;
    object->unknown01c = value - 1;
}
}   // namespace f4m_141cb4e90

// @f4 0x141cb4ef0
// BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest,64,0>::Clear   bstlocklessqueue.h:202
namespace f4m_141cb4f00 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 0x200-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141cb4f00 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141cb4f00 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t       table[0x40];  // 0
    Bucket_141cb4f00 buckets[4];    // 200
};

void Object_141cb4f00::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141cb4f00

// @f4 0x141cb4f30
// BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureRequest,4096,0>::Clear   bstlocklessqueue.h:202
namespace f4m_141cb4f40 {
// BSTLocklessQueue_PtrMultiProdCons_Clear_2: clears the object's 0x8000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141cb4f40 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141cb4f40 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_2();

    uint64_t       table[0x1000];  // 0
    Bucket_141cb4f40 buckets[4];    // 8000
};

void Object_141cb4f40::BSTLocklessQueue_PtrMultiProdCons_Clear_2()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141cb4f40

// @f4 0x141cb4f70
// BSTObjectArena<BSTextureStreamer::TextureRequest,BSTObjectArenaHeapAlloc,512>::ClearFront   bstobjectarena.h:346
namespace f4m_141cb4f80 {
extern "C" void BSTextureStreamer_TextureRequest_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage(void* self, uint8_t flag);

struct Cls_141cb4f80 {
    uint64_t unk00;
    uint8_t unk08[0x20];
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" void BSTObjectArena_ClearFront(Cls_141cb4f80* self, uint8_t flag)
{
    BSTextureStreamer_TextureRequest_dtor(reinterpret_cast<void*>(self->unk28));
    uint64_t base = self->unk00;
    self->unk28 += 0x110;
    if (self->unk28 >= base + 0x22000) {
        BSTObjectArena_RemoveHeadPage(self, flag);
    }
    --self->unk30;
}
}   // namespace f4m_141cb4f80

// @f4 0x141cb4ff0
// BSTextureStreamer::Manager::ConsumeRescheduleRequests   bstexturestreamer.cpp:1214
namespace f4m_141cb5000 {
namespace BSTextureStreamer
{
    struct TextureRequest;

    class LocalHeap
    {
        struct FreeBlock;
        void* arena;
        FreeBlock* freeBlockTree;
        uint32_t freeBlockCount;
    };

    struct TextureModifyBatch
    {
        virtual ~TextureModifyBatch();

        TextureRequest* head;
        TextureRequest** tail;

        void Reset()
        {
            tail = &head;
            *tail = nullptr;
        }
    };

    class Manager
    {
    public:
        struct UpdateContext
        {
            LocalHeap heap;
            TextureModifyBatch pendingModifications;
            TextureModifyBatch rescheduleRequests;
        };

        void ConsumeRescheduleRequests(UpdateContext& context);
        void ScheduleList(TextureRequest** head);
    };

    // src: PC_PDB_2019 0x141cb5000
    void Manager::ConsumeRescheduleRequests(UpdateContext& context)
    {
        ScheduleList(&context.rescheduleRequests.head);
        context.rescheduleRequests.Reset();
    }
}
}   // namespace f4m_141cb5000

// @f4 0x141cb5020
// BSTextureStreamer::Manager::ConsumeToSchedule   bstexturestreamer.cpp:1221
namespace f4m_141cb5030 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct TextureEntry {
  char resourceState[0x18];
  TextureEntry *nextRelease;
};
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(TextureEntry *);
struct SafeSleep {
  unsigned count;
  SafeSleep() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else
      Sleep(1);
  }
};
struct QueueLock {
  volatile long value;
  void acquire() {
    SafeSleep backoff;
    while (_InterlockedCompareExchange(&value, 1, 0)) {
      backoff.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};
template <class Mutex> struct LockPolicy {
  static void acquire(Mutex &m) { m.acquire(); }
  static void release(Mutex &m) { m.release(); }
};
template <class Mutex, template <class> class Policy = LockPolicy>
struct AutoLock {
  Mutex *held;
  AutoLock(Mutex &m) : held(&m) { Policy<Mutex>::acquire(*held); }
  ~AutoLock() {
    if (held)
      Policy<Mutex>::release(*held);
  }
};
struct ReleaseQueue {
  QueueLock lock;
  TextureEntry *head;
  TextureEntry **tail;
  void append(TextureEntry *entry) {
    AutoLock<QueueLock> guard(lock);
    *tail = entry;
    tail = &entry->nextRelease;
  }
};
struct TextureDatabase {
  char entryStorage[0x22700];
  ReleaseQueue queues[64];
  volatile unsigned current;
  void enqueue(TextureEntry *entry, unsigned index) {
    queues[index % 64].append(entry);
  }
  void release(TextureEntry *entry) { enqueue(entry, current + 63); }
};
extern TextureDatabase *DAT_1458d0800;
struct TextureHandle {
  TextureEntry *entry;
  void clear() {
    TextureEntry *old = entry;
    if (old) {
      entry = 0;
      TextureDatabase *database = DAT_1458d0800;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old))
        database->release(old);
    }
  }
};
namespace BSTextureStreamer {
struct TextureRequest {
  char Desc[128];
  unsigned uiUncompressedSizesA[4];
  uintptr_t uiParentAndBlack;
  TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
  TextureHandle Handle;
  void *spTexture;
  const char *Name;
  volatile unsigned *puiUserTag;
  void *pInputBuffer;
  unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
  volatile unsigned uiIoTag;
  unsigned uiIoTagValue;
  unsigned short usFirstDesiredChunk, usLastDesiredChunk;
  int eType;
  bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal,
      bDegradeInProgress;

  unsigned __int64 key() const {
    return ((static_cast<unsigned __int64>(eType) << 28 | uiPriority) << 32) |
           uiReqID;
  }
  TextureRequest *parent() const {
    return reinterpret_cast<TextureRequest *>(uiParentAndBlack & ~uintptr_t(1));
  }
  static TextureRequest *successor(TextureRequest *child) {
    TextureRequest *next = 0;
    if (child) {
      if (child->pRight) {
        next = child->pRight;
        while (next->pLeft)
          next = next->pLeft;
      } else {
        TextureRequest *up = child->parent();
        while (up && !next) {
          if (up->pLeft == child)
            next = up;
          else {
            child = up;
            up = up->parent();
          }
        }
      }
    }
    return next;
  }
};
struct TextureEscalateRequest {
  TextureHandle Handle;
};

struct RequestQueues {
  TextureRequest requests[2048];
  char pending[0x8200], free[0x8200];
};
struct EscalationQueues {
  TextureEscalateRequest requests[32];
  char pending[0x400], free[0x400];
};
struct Manager {
  struct UpdateContext {
    char streamState[0x20];
    TextureRequest *pending;
  };
  char threadState[0x80];
  RequestQueues RequestQueue;
  EscalationQueues EscalateQueue;
  void *pThreadZStream, *pThreadShadowBuffer;
  TextureRequest *pRootRequest, *pLowestRequest;
  void ConsumeToSchedule(UpdateContext &arCtx);
  void insert(TextureRequest *);
};
} // namespace BSTextureStreamer
using namespace BSTextureStreamer;
extern TextureRequest *BSTLocklessQueue_PtrMultiProdCons_Next(void *);
extern void BSTIntrusiveRBTree_Insert_2(TextureRequest *&, TextureRequest *,
                          TextureRequest *&);
extern void BSTextureStreamer_Manager_ScheduleList(Manager *, TextureRequest *&);
extern TextureEscalateRequest *BSTLocklessQueue_PtrMultiProdCons_Next_2(void *);
extern void BSTIntrusiveRBTree_Remove(TextureRequest *);
extern void BSTLocklessQueue_PtrMultiProdCons_Add_2(void *, TextureEscalateRequest *);
inline void Manager::insert(TextureRequest *request) {
  if (!pLowestRequest || request->key() < pLowestRequest->key())
    pLowestRequest = request;
  TextureRequest *inserted;
  BSTIntrusiveRBTree_Insert_2(pRootRequest, request, inserted);
}

// src: PC_PDB_2019 0x141cb5030
void Manager::ConsumeToSchedule(UpdateContext &arCtx) {
  while (TextureRequest *request = BSTLocklessQueue_PtrMultiProdCons_Next(RequestQueue.pending)) {
    insert(request);
    BSTextureStreamer_Manager_ScheduleList(this, request->pNext);
  }
  while (TextureEscalateRequest *escalation =
             BSTLocklessQueue_PtrMultiProdCons_Next_2(EscalateQueue.pending)) {
    bool found = false;
    TextureRequest *current = pLowestRequest;
    while (current && !found) {
      TextureRequest *next = TextureRequest::successor(current);
      found = current->Handle.entry == escalation->Handle.entry;
      if (found) {
        if (current == pLowestRequest)
          pLowestRequest = TextureRequest::successor(current);
        BSTIntrusiveRBTree_Remove(current);
        current->uiPriority = 0;
        insert(current);
        current->bEscalated = true;
      }
      current = next;
    }
    if (!found) {
      for (current = arCtx.pending; !found && current;
           current = current->pNext) {
        found = current->Handle.entry == escalation->Handle.entry;
        if (found) {
          current->uiPriority = 0;
          current->bEscalated = true;
        }
      }
    }
    escalation->Handle.clear();
    BSTLocklessQueue_PtrMultiProdCons_Add_2(EscalateQueue.free, escalation);
  }
}
}   // namespace f4m_141cb5030

// @f4 0x141cb53e0
// BSBTreeFile::BPTree<BSTextureStreamer::Pager,BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>,16>::CursorBalancedInsert   bstbtreefile.h:1271
namespace f4m_141cb53f0 {
bool BSBTreeFile_BPTree_CursorTrySiblingOverflow(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);
void BSBTreeFile_BPTree_CursorInsertSplitNonRoot(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);

void BSBTreeFile_BPTree_CursorBalancedInsert(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags)
{
    if (!BSBTreeFile_BPTree_CursorTrySiblingOverflow(object, source, value, context, count, flags))
        BSBTreeFile_BPTree_CursorInsertSplitNonRoot(object, source, value, context, count, flags);
}
}   // namespace f4m_141cb53f0

// @f4 0x141cb5470
// BSBTreeFile::BPTree<BSTextureStreamer::Pager,BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>,16>::CursorGetAt   bstbtreefile.h:859
namespace f4m_141cb5480 {
// src: PC_PDB_2019 0x141cb5480

template <uint32_t N>
struct BSIntToType {};

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;

    __forceinline uint64_t GetValue64() const {
        return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
    }
    __forceinline void SetValue64(uint64_t aVal) {
        uiFile = static_cast<uint32_t>(aVal);
        uiExt = static_cast<uint32_t>(aVal >> 32);
    }
    __forceinline FileID& operator=(const FileID& arOther) {
        SetValue64(arOther.GetValue64());
        return *this;
    }
    __forceinline bool operator==(const FileID& arOther) const {
        return GetValue64() == arOther.GetValue64();
    }
    __forceinline bool operator<(const FileID& arOther) const {
        return GetValue64() < arOther.GetValue64();
    }
    __forceinline bool operator>(const FileID& arOther) const {
        return GetValue64() > arOther.GetValue64();
    }
};

struct ID : FileID {
    uint32_t uiDir;

    __forceinline ID() {
        uiFile = 0;
        uiExt = 0;
        uiDir = 0;
    }
    __forceinline ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
    __forceinline bool operator==(const ID& arOther) const {
        return (uiDir == arOther.uiDir) & FileID::operator==(arOther);
    }
    __forceinline bool operator<(const ID& arOther) const {
        return (uiDir < arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator<(arOther));
    }
    __forceinline bool operator>(const ID& arOther) const {
        return (uiDir > arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator>(arOther));
    }
};

class Stream {
public:
    virtual ~Stream();
    uint32_t pad08;
    long uiRefCount;

    __forceinline void DecRef() {
        long expected = uiRefCount;
        long oldVal;
        long newVal;
        do {
            oldVal = expected;
            newVal = oldVal - 0x1000;
            expected = _InterlockedCompareExchange(&uiRefCount, newVal, oldVal);
        } while (expected != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete this;
        }
    }
};

} // namespace BSResource

namespace BSBTreeFile {

class MemoryPager {
public:
    uint32_t uiPageSize;

    bool AllocatePage(void*& arpPage, uint64_t& aruiPageIndex);
    void DeallocatePage(void* apPage);

    template <class T>
    __forceinline bool AcquirePage(T*& arpPage, uint64_t auiPageIndex) {
        arpPage = reinterpret_cast<T*>(auiPageIndex);
        return true;
    }
};

} // namespace BSBTreeFile

namespace BSResource {
namespace Archive2 {
namespace Index {
class Pager : public BSBTreeFile::MemoryPager {};
struct EntryHeader {
    BSResource::ID NameID;
    uint8_t DataFileIndex;
    uint8_t ChunkCount;
    uint16_t ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    void* StringName;

    Entry(const Entry& arOther);
    ~Entry();
    Entry& operator=(const Entry& arOther);
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}
} // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    uint64_t HighBits;
    uint64_t LowBits;

    __forceinline CDXInfoKey() {
        HighBits = 0;
        LowBits = 0;
    }
    __forceinline const CDXInfoKey& GetKey() const { return *this; }
    __forceinline bool operator==(const CDXInfoKey& o) const {
        return HighBits == o.HighBits && LowBits == o.LowBits;
    }
    __forceinline bool operator<(const CDXInfoKey& o) const {
        return HighBits < o.HighBits || (HighBits == o.HighBits && LowBits < o.LowBits);
    }
    __forceinline bool operator>(const CDXInfoKey& o) const {
        return HighBits > o.HighBits || (HighBits == o.HighBits && LowBits > o.LowBits);
    }
};
namespace CDX { class Pager : public BSBTreeFile::MemoryPager {}; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType : public BSBTreeFile::MemoryPager {};
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline Info() {
        uiWidth = 0;
        uiHeight = 0;
        uiFormat = 0;
        uiUserKey = 0;
    }
    __forceinline uint64_t Low64() const {
        return (static_cast<uint64_t>(uiHeight) << 32) | uiWidth;
    }
    __forceinline uint64_t High64() const {
        return (static_cast<uint64_t>(uiUserKey) << 32) | uiFormat;
    }
    __forceinline bool operator==(const Info& o) const {
        return Low64() == o.Low64() && High64() == o.High64();
    }
    __forceinline bool operator<(const Info& o) const {
        return Low64() <= o.Low64() && (Low64() != o.Low64() || High64() < o.High64());
    }
    __forceinline bool operator>(const Info& o) const {
        return o < *this;
    }
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;

    __forceinline const Info& GetKey() const { return Key; }
};
}

class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;
        uint32_t uiVirtualIndex;

        __forceinline const BSResource::ID& GetKey() const { return ID; }
    };
};

} // namespace BSTextureArray

namespace BSGraphics {
struct TextureHeader {
    uint64_t ui64;
};
}

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSTextureStreamer {
class Pager : public BSBTreeFile::MemoryPager {};
struct TextureDescHeader {
    BSResource::ID ID;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};
struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};
template <class Hdr>
struct NativeDesc : TextureDescHeader {
    Hdr Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    NativeDesc(const NativeDesc& arOther);
    const NativeDesc& operator=(const NativeDesc& arOther);

    __forceinline const BSResource::ID& GetKey() const { return ID; }
};
}

namespace BSStaticTriShapeDB {
namespace Index {
class Pager : public BSBTreeFile::MemoryPager {};
struct Entry {
    BSResource::ID NameID;
    uint32_t BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;

    Entry(const Entry& arOther);
    __forceinline ~Entry() {
        if (Stream) {
            Stream->DecRef();
        }
    }
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

namespace BSBTreeFile {

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    static const uint32_t FooterOffset = PAGE_SIZE - sizeof(uint32_t);
    static const uint32_t MaxInteriorKeys = ((PAGE_SIZE - 12U) / (sizeof(Key) + sizeof(uint64_t))) & ~1U;
    static const uint32_t HalfInteriorKeys = MaxInteriorKeys / 2;

    struct InteriorNode {
        Key KeyA[MaxInteriorKeys];
        uint64_t uiPageIndexA[MaxInteriorKeys + 1];
    };

    static __forceinline uint32_t GetInteriorCount(const InteriorNode* apNode) {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(apNode) + FooterOffset);
    }
    static __forceinline void SetInteriorCount(InteriorNode* apNode, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(apNode) + FooterOffset) = auiCount;
    }
    static __forceinline bool IsLeafPage(const void* apPage) {
        return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x80000000U) != 0;
    }
    static __forceinline uint32_t GetLeafCount(const void* apPage) {
        return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x7fffffffU;
    }
    static __forceinline void SetLeafCount(void* apPage, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(apPage) + FooterOffset) = auiCount | 0x80000000U;
    }

    static void MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount);
    static void ShiftRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void ShiftLeft(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
    static bool TryOverflowLeft(InteriorNode* __restrict apLeft, InteriorNode* __restrict apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos, InteriorNode* __restrict apParent, uint32_t auiParentPos);
    static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos, InteriorNode* __restrict apParent, uint32_t auiParentPos);
    static InteriorNode* Underflow(InteriorNode* __restrict apLeft, InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, uint32_t auiNodePos, InteriorNode* __restrict apParent, uint32_t auiParentPos, uint32_t& aruiDirtyMask);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    typedef Entry EntryType;
    typedef Key KeyType;
    static const uint32_t PageSizeC = PAGE_SIZE;
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

    static __forceinline bool GetAt(const LeafNode* apNode, uint32_t auiPos, Entry& arEntry) {
        bool ok = auiPos < PageBasics<Key, PAGE_SIZE>::GetLeafCount(apNode);
        if (ok) {
            arEntry = apNode->EntryA[auiPos];
        }
        return ok;
    }
    static __forceinline bool RemoveAtInline(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow) {
        uint32_t count = PageBasics<Key, PAGE_SIZE>::GetLeafCount(apNode);
        if (auiPos < count) {
            uint32_t newCount = count - 1;
            Entry* p = apNode->EntryA + auiPos;
            arPrev = *p;
            p->~Entry();
            uint32_t moveCount = newCount - auiPos;
            if (moveCount != 0) {
                size_t bytes = uint32_t(moveCount * uint32_t(sizeof(Entry)));
                memmove_s(p, bytes, p + 1, bytes);
            }
            PageBasics<Key, PAGE_SIZE>::SetLeafCount(apNode, newCount);
            aruiUnderflow = newCount < HalfEntries ? 1U : 0U;
            return true;
        }
        return false;
    }
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryInsertAt(LeafNode* apNode, const Entry& arEntry, uint32_t auiPos);
    static bool TryReplaceAt(LeafNode* apNode, const Entry& arEntry, uint32_t auiPos, Entry& arPrevious);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
    static void InsertSplit(LeafNode* __restrict apDest, LeafNode* __restrict apSrc, const Entry& arEntry, uint32_t auiPos, Key& arKeySplit);
    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode, typename PageBasics<Key, PAGE_SIZE>::InteriorNode* __restrict apParent, uint32_t auiParentPos, uint32_t& aruiDirtyMask);
    static bool BalancedInsert(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode, const Entry& arEntry, uint32_t auiPos, typename PageBasics<Key, PAGE_SIZE>::InteriorNode* __restrict apParent, uint32_t auiParentPos, uint32_t& aruiDirtyFlags);
};

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree : public NodePolicy {
public:
    typedef typename NodePolicy::EntryType Entry;
    typedef typename NodePolicy::KeyType Key;
    typedef typename NodePolicy::LeafNode LeafNode;
    typedef typename NodePolicy::InteriorNode InteriorNode;

    class PagePtr {
    public:
        union {
            InteriorNode* pIN;
            LeafNode* pLN;
            void* pV;
        };
        __forceinline InteriorNode* GetInterior() const {
            return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(pV) + NodePolicy::FooterOffset) & 0x80000000U) ? nullptr : pIN;
        }
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            uint64_t uiPageIndex;
        };
        PageEntry PageA[MAX_DEPTH];
        uint32_t uiPosA[MAX_DEPTH];
        uint32_t uiDepth;
    };

    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };

    Pager* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    uint32_t uiActive;
    uint32_t uiDepth;

    bool CursorGetAt(const Cursor& arCursor, Entry& arEntry) const;
    bool CursorGoto(Cursor& arCursor, const Key& arKey) const;
    bool CursorInsertAt(Cursor& arCursor, const Entry& arEntry, Entry& arPrevious, bool abKeyFound);
    bool CursorNext(Cursor& arCursor, Entry& arEntry) const;
    bool CursorRemoveAt(Cursor& arCursor, Entry& arPrev);
    template <class Functor>
    void CursorClearEach(Cursor& arCursor, Functor& arFunctor);

private:
    void NewRoot(const Key& arKey, uint64_t auiRightPage);
    bool CursorBalancedInsert(Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry, uint32_t auiLeafPos, uint32_t auiParentIndex, BSIntToType<1>);
    bool CursorTrySiblingOverflow(const Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry, uint32_t auiLeafPos, uint32_t auiParentIndex) const;
    bool CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry, uint32_t auiLeafPos, uint32_t auiParentIndex);
    bool CursorUnderflow(Cursor& arCursor, LeafNode* apLeaf, uint32_t auiParentIndex);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
bool BPTree<BSTextureStreamer::Pager, PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::CursorGetAt(const Cursor& arCursor, Entry& arEntry) const {
    if (arCursor.uiDepth == uiDepth) {
        uint32_t d = uiDepth - 1;
        LeafNode* pLeaf = arCursor.PageA[d].pPage.pLN;
        uint32_t pos = arCursor.uiPosA[d];
        if (GetAt(pLeaf, pos, arEntry)) {
            return true;
        }
    }
    return false;
}
}
}   // namespace f4m_141cb5480

// @f4 0x141cb54d0
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::CursorGetAt   bstextureindex.h:144
namespace f4m_141cb54e0 {
namespace BSResource {
class Stream;
struct FileID {
    uint32_t file;
    uint32_t ext;
};
struct ID : FileID {
    uint32_t dir;
};
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
    T* ptr;
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace BSGraphics {
struct TextureHeader {
    uint16_t height;
    uint16_t width;
    uint8_t mipCount;
    uint8_t format;
    uint8_t flags;
    uint8_t tileMode;
};
}

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID id;
    uint8_t dataFileIndex;
    uint8_t chunkCount;
    uint16_t chunkOffset;
};
struct ChunkDesc {
    uint64_t offset;
    uint32_t compressedSize;
    uint32_t uncompressedSize;
    uint16_t firstMip;
    uint16_t lastMip;
};
template <class Header> struct NativeDesc : TextureDescHeader {
    Header header;
    ChunkDesc chunks[4];
    BSFixedString name;

    const NativeDesc& operator=(const NativeDesc& other);
};
}

namespace BSBTreeFile {
template <class Entry, class Key, unsigned PageSize> struct PGFSEDL {
    typedef Entry EntryType;
    struct LeafNode {
        Entry entries[(PageSize - sizeof(uint32_t)) / sizeof(Entry)];
        uint8_t unused[(PageSize - sizeof(uint32_t)) % sizeof(Entry)];
        uint32_t countAndLeafFlag;
    };

    static bool GetAt(const LeafNode* leaf, uint32_t index, Entry& entry) {
        const bool inRange = index < (leaf->countAndLeafFlag & 0x7fffffffu);
        if (inRange) {
            entry = leaf->entries[index];
            return true;
        }
        return inRange;
    }
};

template <class Pager, class Format, unsigned MaxDepth> class BPTree {
    struct PageHandle {
        void* page;
        uint64_t id;
    };
    Pager* pager;
    PageHandle root;
    uint32_t entryCount;
    uint32_t depth;

public:
    struct Cursor {
        PageHandle path[MaxDepth];
        uint32_t indices[MaxDepth];
        uint32_t depth;
    };

    bool CursorGetAt(const Cursor& cursor, typename Format::EntryType& entry) const {
        if (cursor.depth != depth)
            return false;
        const uint32_t level = depth - 1;
        const typename Format::LeafNode* leaf = static_cast<const typename Format::LeafNode*>(cursor.path[level].page);
        return Format::GetAt(leaf, cursor.indices[level], entry);
    }
};
}

namespace BSTextureIndex {
template <class Pager, class Header> class Index {
    typedef BSTextureStreamer::NativeDesc<Header> Entry;
    typedef BSBTreeFile::PGFSEDL<Entry, BSResource::ID, 4096> PageFormat;
    typedef BSBTreeFile::BPTree<Pager, PageFormat, 16> Tree;

    struct DataFileLookup {
        uint8_t allocatorStorage;
        uint32_t* buckets;
        uint32_t capacity;
        uint32_t mask;
        uint32_t freeCount;
        uint32_t lastFree;
    } dataFileLookup;
    BSTArray<BSTSmartPointer<BSResource::Stream> > dataFiles;
    BSResource::ID dataFileIDs[256];
    Tree tree;

public:
    class CursorWithEntry {
        friend class Index;
        typename Tree::Cursor cursor;
        Entry entry;
    };
    bool CursorGetAt(CursorWithEntry& cursor) const;
};

typedef Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader> TextureIndex;

// src: PC_PDB_2019 0x141cb54e0
template <> bool TextureIndex::CursorGetAt(CursorWithEntry& cursor) const {
    return tree.CursorGetAt(cursor.cursor, cursor.entry);
}
}
}   // namespace f4m_141cb54e0

// @f4 0x141cb5530
// BSBTreeFile::BPTree<BSTextureStreamer::Pager,BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>,16>::CursorGoto   bstbtreefile.h:809
namespace f4m_141cb5540 {
struct ResourceId
{
    uint32_t name;
    uint32_t extension;
    uint32_t directory;
};

struct ResourceNode
{
    ResourceNode* const& Child(uint32_t index) const
    {
        const size_t childrenOffset = 0x990;
        const char* bytes = reinterpret_cast<const char*>(this);
        return reinterpret_cast<ResourceNode* const*>(bytes + childrenOffset)[index];
    }

    ResourceNode* Branch()
    {
        const size_t flagsOffset = 0xffc;
        const uint32_t leafFlag = 0x80000000;
        const char* bytes = reinterpret_cast<const char*>(this);
        return (*reinterpret_cast<const uint32_t*>(bytes + flagsOffset) & leafFlag) ? 0 : this;
    }
};

uint32_t BSBTreeFile_PageBasics_QPosForKey(ResourceNode* node, const ResourceId& id);
bool BSBTreeFile_PGFSEDL_Search(ResourceNode* node, const ResourceId& id, uint32_t* index);

struct NodeCursor
{
    ResourceNode* node;
    ResourceNode* cached;
};

struct ResourcePath
{
    NodeCursor levels[16];
    uint32_t indices[16];
    uint32_t depth;
};

struct ResourceTree
{
    void* storage;
    NodeCursor root;
    uint32_t entryCount;
    uint32_t height;

    bool BSBTreeFile_BPTree_CursorGoto(ResourcePath& path, const ResourceId& id);
};

bool ResourceTree::BSBTreeFile_BPTree_CursorGoto(ResourcePath& path, const ResourceId& id)
{
    bool found = false;
    uint32_t depth = 0;
    if (path.levels[0].node != root.node)
    {
        path.levels[0].node = root.node;
        path.levels[0].cached = root.cached;
    }

    do
    {
        const uint32_t level = depth;
        ResourceNode* node = path.levels[level].node;
        ResourceNode* branch = node->Branch();
        if (branch)
        {
            const uint32_t index = BSBTreeFile_PageBasics_QPosForKey(branch, id);
            ++depth;
            path.indices[level] = index;
            ResourceNode* const& child = branch->Child(index);
            if (path.levels[depth].cached != child)
            {
                path.levels[depth].node = child;
                path.levels[depth].cached = child;
            }
        }
        else
        {
            found = BSBTreeFile_PGFSEDL_Search(node, id, &path.indices[level]);
            ++depth;
        }
    } while (depth < height);

    path.depth = depth;
    return found;
}
}   // namespace f4m_141cb5540

// @f4 0x141cb5630
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::CursorInsert   bstextureindex.h:150
namespace f4m_141cb5640 {
uint64_t BSBTreeFile_BPTree_CursorGoto(uint64_t);
uint64_t BSBTreeFile_BPTree_CursorInsertAt(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t);

uint64_t BSTextureIndex_Index_CursorInsert(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = BSBTreeFile_BPTree_CursorGoto(arg1 + 0xc38);
    const uint64_t callResult2 = BSBTreeFile_BPTree_CursorInsertAt(arg1 + 0xc38, arg2, arg3, arg2 + 0x148, static_cast<uint8_t>(callResult1));
    return callResult2;
}
}   // namespace f4m_141cb5640

// @f4 0x141cb5680
// BSBTreeFile::BPTree<BSTextureStreamer::Pager,BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>,16>::CursorInsertAt   bstbtreefile.h:1012
namespace f4m_141cb5690 {
// Source: disassembly of 0x141cb5690 + PC_PDB_2019 class layouts (BPTree, Cursor, PagePtr, PGFSEDL LeafNode,
// NativeDesc, TextureDescHeader, TextureHeader, ChunkDesc, BSResource::ID/FileID, MemoryPager) and parameter names.

// PC_PDB_2019 BSIntToType<1> (empty tag type)
template <int N>
struct BSIntToType {
};

// Layouts below: PC_PDB_2019 (bsresourceid.h, bstexturestreamertypes.h, bstbtreefile.h, bstexturestreamer.cpp)
namespace BSResource {
struct FileID {
    FileID() : uiFile(0), uiExt(0) {}

    uint32_t uiFile;   // 0x0
    uint32_t uiExt;    // 0x4
};

struct ID : public FileID {
    ID() : uiDir(0) {}

    uint32_t uiDir;    // 0x8
};
}

namespace BSGraphics {
struct TextureHeader {
    union {
        uint64_t ui64;   // 0x0
        struct {
            uint16_t uiHeight;     // 0x0
            uint16_t uiWidth;      // 0x2
            uint8_t uiMipCount;    // 0x4
            uint8_t uiFormat;      // 0x5
            uint8_t uiFlags;       // 0x6
            uint8_t uiTilemode;    // 0x7
        };
    };
};
}

namespace BSTextureStreamer {
struct TextureDescHeader {
    BSResource::ID ID;          // 0x0
    uint8_t ucDataFileIndex;    // 0xc
    uint8_t ucChunkCount;       // 0xd
    uint16_t usChunkOffset;     // 0xe
};

// 24 bytes in the PDB; the last 4 bytes are left to alignment
struct ChunkDesc {
    uint64_t uiDataFileOffset;     // 0x00
    uint32_t uiSize;               // 0x08
    uint32_t uiUncompressedSize;   // 0x0c
    uint16_t usMipFirst;           // 0x10
    uint16_t usMipLast;            // 0x12
};

template <class T>
struct NativeDesc : public TextureDescHeader {
    const NativeDesc& operator=(const NativeDesc& arDesc);

    T Info;                     // 0x10
    ChunkDesc ChunkA[4];        // 0x18
    BSFixedString StreamName;   // 0x78
};
}

namespace BSBTreeFile {
class MemoryPager {
public:
    bool AllocatePage(void*& apPage, uint64_t& auiPageIndex);

    uint32_t uiPageSize;   // 0x00
};

template <class Value, unsigned int PageSize>
struct PageBasics {
    struct InteriorNode;
};

template <class Key, class Value, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Value, PageSize> {
    struct LeafNode {
        Key EntryA[PageSize / sizeof(Key) - 2];   // 0x000
    };

    static bool TryInsertAt(LeafNode* apNode, const Key& akKey, uint32_t auiPos);
    static void InsertSplit(LeafNode* __restrict apNewNode, LeafNode* __restrict apNode, const Key& akKey, uint32_t auiPos, Value& akSplitKey);
};

template <class Pager, class Policy, unsigned int Depth>
class BPTree;
}

namespace BSTextureStreamer {
class Pager : public BSBTreeFile::MemoryPager {
};
}

namespace BSBTreeFile {
template <>
class BPTree<BSTextureStreamer::Pager, PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>
    : public PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096> {
public:
    class PagePtr {
    public:
        union {
            InteriorNode* pIN;
            LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;          // 0x00
            uint64_t uiPageIndex;   // 0x08
        };

        PageEntry PageA[16];        // 0x000
        uint32_t uiPosA[16];        // 0x100
        uint32_t uiDepth;           // 0x140
    };

    bool CursorInsertAt(Cursor& arCursor, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arEntry, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arPrevious, bool abKeyFound);

private:
    bool CursorBalancedInsert(Cursor& arCursor, LeafNode* apNode, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arEntry, uint32_t auiPos, uint32_t auiLevel, BSIntToType<1>);
    void NewRoot(const BSResource::ID& akSplitKey, uint64_t auiPageIndex);

    BSTextureStreamer::Pager* pFPol;   // 0x00
    PagePtr pRoot;                     // 0x08
    uint64_t uiRootPageIndex;          // 0x10
    uint32_t uiActive;                 // 0x18
    uint32_t uiDepth;                  // 0x1c
};
}

// src: PC_PDB_2019 0x141cb5690
bool BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::CursorInsertAt(
    Cursor& arCursor, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arEntry, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arPrevious, bool abKeyFound)
{
    bool bResult = false;
    if (arCursor.uiDepth == uiDepth) {
        uint32_t uiLevel = arCursor.uiDepth - 1;
        PagePtr pPage = arCursor.PageA[uiLevel].pPage;
        uint32_t uiPos = arCursor.uiPosA[uiLevel];
        if (abKeyFound) {
            arPrevious = pPage.pLN->EntryA[uiPos];
            pPage.pLN->EntryA[uiPos] = arEntry;
            bResult = true;
        } else {
            bResult = TryInsertAt(pPage.pLN, arEntry, uiPos);
            if (!bResult) {
                if (uiLevel) {
                    bResult = CursorBalancedInsert(arCursor, pPage.pLN, arEntry, uiPos, uiLevel - 1, BSIntToType<1>());
                } else {
                    BSResource::ID keysplit;
                    uint64_t uinewPage = 0;
                    void* pNewPage = 0;
                    if (pFPol->AllocatePage(pNewPage, uinewPage)) {
                        InsertSplit(static_cast<LeafNode*>(pNewPage), pPage.pLN, arEntry, uiPos, keysplit);
                        NewRoot(keysplit, uinewPage);
                        bResult = true;
                    }
                }
            }
            if (bResult)
                ++uiActive;
        }
    }
    return bResult;
}
}   // namespace f4m_141cb5690

// @f4 0x141cb5800
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::CursorInsertAt   bstextureindex.h:148
namespace f4m_141cb5810 {
struct Arg1;

struct Member148_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x148];
	Member148_Arg1 k148;
};

void BSBTreeFile_BPTree_CursorInsertAt(unsigned __int64, Arg1*, unsigned __int64, void*, unsigned char);

void BSTextureIndex_Index_CursorInsertAt(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2, unsigned char auiArg3)
{
	BSBTreeFile_BPTree_CursorInsertAt(auiArg0 + 0xc38, apArg1, auiArg2, &apArg1->k148, (unsigned char)((unsigned char)auiArg3));
}
}   // namespace f4m_141cb5810

// @f4 0x141cb5830
// BSBTreeFile::BPTree<BSTextureStreamer::Pager,BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>,16>::CursorInsertSplitNonRoot   bstbtreefile.h:1339
namespace f4m_141cb5840 {
namespace BSResource {
    // src: PC_PDB_2019, member names describe the three components of a resource key.
    struct ID {
        ID() : uiFile(0), uiExtension(0), uiDirectory(0) {}

        unsigned int uiFile;
        unsigned int uiExtension;
        unsigned int uiDirectory;
    };
}

namespace BSGraphics {
    struct TextureHeader;  // src: PC_PDB_2019
}

namespace BSTextureStreamer {
    template <class Header>
    struct NativeDesc;  // src: PC_PDB_2019
}

namespace BSBTreeFile {
    // src: PC_PDB_2019 0x141b59dd0
    class MemoryPager {
    public:
        bool AllocatePage(void*& apPage, uint64_t& auiPageIndex);
    };

    // src: PC_PDB_2019, node members describe the stored keys, child indices and entry count.
    template <class Key, unsigned int PageSize>
    struct PageBasics {
        enum { InteriorCapacity = (PageSize - sizeof(uint64_t) - 2 * sizeof(unsigned int)) /
                                  (sizeof(Key) + sizeof(uint64_t)) };

        struct InteriorNode {
            Key KeyA[InteriorCapacity];
            uint64_t ChildA[InteriorCapacity + 1];
            unsigned int uiPageMetadata;
            unsigned int uiCount;
        };

        // src: Reasoned name for shifting the entries at and after the insertion point.
        static void ShiftForInsert(InteriorNode* apNode, unsigned int auiPos, unsigned int auiCount)
        {
            const unsigned int shift = auiCount - auiPos;
            if (shift != 0) {
                const unsigned int keyBytes = static_cast<unsigned int>(shift * sizeof(Key));
                const unsigned int childBytes = static_cast<unsigned int>(shift * sizeof(uint64_t));
                Key* keys = apNode->KeyA + auiPos;
                memmove_s(keys + 1, keyBytes, keys, keyBytes);
                memmove_s(apNode->ChildA + auiPos + 2, childBytes,
                          apNode->ChildA + auiPos + 1, childBytes);
            }
        }

        // src: Reasoned name for inserting a separator without splitting the node.
        static bool TryInsert(InteriorNode* __restrict apNode, const Key& arKey,
                              uint64_t auiPageIndex, unsigned int auiPos)
        {
            const unsigned int count = apNode->uiCount;
            const bool hasRoom = count < InteriorCapacity;
            if (hasRoom) {
                ShiftForInsert(apNode, auiPos, count);
                struct KeySlot { Key* p; };
                KeySlot destination = { apNode->KeyA + auiPos };
                if (destination.p) {
                    new (destination.p) Key(arKey);
                }
                apNode->ChildA[auiPos + 1] = auiPageIndex;
                apNode->uiCount = count + 1;
            }
            return hasRoom;
        }

        static void InsertSplit(InteriorNode* __restrict apRight, InteriorNode* __restrict apLeft,
                                Key& arKey, uint64_t auiPageIndex, unsigned int auiPos);
        static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode,
                                     const Key& arKey, uint64_t auiPageIndex, unsigned int auiPos,
                                     InteriorNode* __restrict apParent, unsigned int auiParentPos);
        static bool TryOverflowLeft(InteriorNode* __restrict apLeft, InteriorNode* __restrict apNode,
                                    const Key& arKey, uint64_t auiPageIndex, unsigned int auiPos,
                                    InteriorNode* __restrict apParent, unsigned int auiParentPos);
    };

    // src: PC_PDB_2019 0x141cb79b0
    template <class Entry, class Key, unsigned int PageSize>
    struct PGFSEDL : PageBasics<Key, PageSize> {
        typedef Entry EntryType;
        typedef Key KeyType;
        typedef PageBasics<Key, PageSize> Basics;
        enum { PageBytes = PageSize };

        struct LeafNode;
        static void InsertSplit(LeafNode* __restrict apRight, LeafNode* __restrict apLeft,
                                const Entry& arEntry, unsigned int auiPos, Key& arKey);
    };
}

namespace BSTextureStreamer {
    class Pager : public BSBTreeFile::MemoryPager {};  // src: PC_PDB_2019
}

namespace BSBTreeFile {
    // src: PC_PDB_2019 0x141cb5840
    template <class Pager, class PagePolicy, unsigned int MaxDepth>
    class BPTree : public PagePolicy {
        typedef typename PagePolicy::Basics Basics;
        typedef typename Basics::InteriorNode InteriorNode;
        typedef typename PagePolicy::LeafNode LeafNode;
        typedef typename PagePolicy::EntryType Entry;
        typedef typename PagePolicy::KeyType Key;

        union PagePtr {
            void* pPage;
            LeafNode* pLeaf;
            InteriorNode* pInterior;
        };

        struct Cursor {
            struct PageEntry {
                PagePtr pPage;
                uint64_t uiPageIndex;
            };

            PageEntry PageA[MaxDepth];
            unsigned int uiPosA[MaxDepth];
            unsigned int uiDepth;
        };

        bool CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry,
                                      unsigned int auiLeafPos, unsigned int auiParentIndex);

        // src: PC_PDB_2019 0x141cb80c0
        void NewRoot(const Key& arKey, uint64_t auiPageIndex)
        {
            uint64_t rootCopyIndex = 0;
            void* rootCopy = 0;
            if (pFPol->AllocatePage(rootCopy, rootCopyIndex)) {
                memcpy_s(rootCopy, PagePolicy::PageBytes, pRoot.pPage, PagePolicy::PageBytes);
                struct ChildHandle { uint64_t v; };
                PagePtr root = pRoot;
                ChildHandle oldRootPage = { rootCopyIndex };
                new (root.pInterior->KeyA) Key(arKey);
                root.pInterior->ChildA[0] = oldRootPage.v;
                root.pInterior->ChildA[1] = auiPageIndex;
                root.pInterior->uiCount = 1;
                ++uiDepth;
            }
        }

        Pager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };

    // src: PC_PDB_2019 0x141cb5840
    template <class Pager, class PagePolicy, unsigned int MaxDepth>
    bool BPTree<Pager, PagePolicy, MaxDepth>::CursorInsertSplitNonRoot(
        Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry,
        unsigned int auiLeafPos, unsigned int auiParentIndex)
    {
        uint64_t uinewPage = 0;
        void* newLeaf = 0;
        if (pFPol->AllocatePage(newLeaf, uinewPage)) {
            Key keysplit;
            unsigned int level = auiParentIndex + 1;
            unsigned int nodeIndex = auiParentIndex;
            unsigned int pending = 1;
            uint64_t splitPage = uinewPage;
            PagePolicy::InsertSplit(static_cast<LeafNode*>(newLeaf), apLeaf, arEntry, auiLeafPos, keysplit);

            for (;;) {
                InteriorNode* node = arCursor.PageA[nodeIndex].pPage.pInterior;
                const unsigned int pos = arCursor.uiPosA[nodeIndex];
                if (Basics::TryInsert(node, keysplit, splitPage, pos)) {
                    pending = 0;
                } else {
                    if (nodeIndex != 0) {
                        const unsigned int parentIndex = nodeIndex - 1;
                        InteriorNode* parent = arCursor.PageA[parentIndex].pPage.pInterior;
                        const unsigned int parentPos = arCursor.uiPosA[parentIndex];
                        if (parentPos + 1 <= parent->uiCount &&
                            Basics::TryOverflowRight(
                                reinterpret_cast<InteriorNode*>(parent->ChildA[parentPos + 1]),
                                node, keysplit, splitPage, pos, parent, parentPos)) {
                            pending = 0;
                        }
                        if (pending && parentPos != 0 &&
                            Basics::TryOverflowLeft(
                                reinterpret_cast<InteriorNode*>(parent->ChildA[parentPos - 1]),
                                node, keysplit, splitPage, pos, parent, parentPos)) {
                            pending = 0;
                        }
                    }

                    if (pending) {
                        void* newInterior = 0;
                        if (pFPol->AllocatePage(newInterior, uinewPage)) {
                            Basics::InsertSplit(static_cast<InteriorNode*>(newInterior), node, keysplit, splitPage, pos);
                            splitPage = uinewPage;
                            level = nodeIndex;
                            --nodeIndex;
                        }
                    }
                }
                if (level == 0) {
                    break;
                }
                if (pending == 0) {
                    return true;
                }
            }

            if (pending) {
                NewRoot(keysplit, splitPage);
            }
            return true;
        }
        return false;
    }

    typedef PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>
        TexturePagePolicy;

    template bool BPTree<BSTextureStreamer::Pager, TexturePagePolicy, 16>::CursorInsertSplitNonRoot(
        Cursor&, TexturePagePolicy::LeafNode*, const TexturePagePolicy::EntryType&,
        unsigned int, unsigned int);
}
}   // namespace f4m_141cb5840

// @f4 0x141cb5ba0
// BSBTreeFile::BPTree<BSTextureStreamer::Pager,BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>,16>::CursorRemoveAt   bstbtreefile.h:1077
namespace f4m_141cb5bb0 {
// Source: disassembly of 0x141cb5bb0 (and of 0x141cbae70 for TryRemoveAt) + PDB facts: pdb_function names/params,
// pdb_class layouts of BPTree, Cursor, PageEntry, PGFSEDL LeafNode, NativeDesc, TextureDescHeader, TextureHeader,
// ChunkDesc, BSResource::ID / FileID (bstbtreefile.h, bstexturestreamertypes.h, bsgraphicsrenderer_win32.h)

namespace BSStringPool {
class Entry;
}

// BSFixedString.h layout; private copy only to declare the destructor the header does not declare yet
class BSFixedString {
public:
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x00
};

namespace BSResource {
struct FileID {
    unsigned int uiFile;   // 0x00
    unsigned int uiExt;    // 0x04
};

struct ID : public FileID {
    unsigned int uiDir;    // 0x08
};
}

namespace BSGraphics {
struct TextureHeader {
    union {
        unsigned __int64 ui64;          // 0x00
        struct {
            unsigned short uiHeight;    // 0x00
            unsigned short uiWidth;     // 0x02
            unsigned char uiMipCount;   // 0x04
            unsigned char uiFormat;     // 0x05
            unsigned char uiFlags;      // 0x06
            unsigned char uiTilemode;   // 0x07
        };
    };
};
}

namespace BSTextureStreamer {
struct ChunkDesc {
    unsigned __int64 uiDataFileOffset;   // 0x00
    unsigned int uiSize;                 // 0x08
    unsigned int uiUncompressedSize;     // 0x0c
    unsigned short usMipFirst;           // 0x10
    unsigned short usMipLast;            // 0x12
};

struct TextureDescHeader {
    BSResource::ID ID;                // 0x00
    unsigned char ucDataFileIndex;    // 0x0c
    unsigned char ucChunkCount;       // 0x0d
    unsigned short usChunkOffset;     // 0x0e
};

template <class T>
struct NativeDesc : public TextureDescHeader {
    const NativeDesc& operator=(const NativeDesc& arRHS);

    T Info;                     // 0x10
    ChunkDesc ChunkA[4];        // 0x18
    BSFixedString StreamName;   // 0x78
};
}

namespace BSBTreeFile {
class MemoryPager {
public:
    unsigned int uiPageSize;   // 0x00
};

template <class Key, unsigned int PageSize>
struct PageBasics {
};

template <class Value, class Key, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    struct LeafNode {
        Value EntryA[PageSize / sizeof(Value) - 2];   // 0x000
    };

    // @f4-second-body 0x141cbae70
    // Q14: __forceinline, the game inlines this body here and keeps an out-of-line copy too
    static __forceinline bool TryRemoveAt(LeafNode* __restrict apNode, Value& arPrev, unsigned int auiPos, unsigned int& aruiUnderflow)
    {
        // a leaf page keeps its entry count in the page's last word, top bit set
        bool bResult = false;
        unsigned int uiCount = ((unsigned int*)apNode)[PageSize / 4 - 1] & 0x7FFFFFFF;
        if (auiPos < uiCount) {
            unsigned int uiNewCount = uiCount - 1;
            // Q14: the copy-out comes before the entry pointer local, which gives the game's register choice
            arPrev = apNode->EntryA[auiPos];
            Value* pEntry = &apNode->EntryA[auiPos];
            pEntry->~Value();
            unsigned int uiMove = uiNewCount - auiPos;
            if (uiMove) {
                memmove_s(pEntry, uiMove * (unsigned int)sizeof(Value), pEntry + 1, uiMove * (unsigned int)sizeof(Value));
            }
            ((unsigned int*)apNode)[PageSize / 4 - 1] = uiNewCount | 0x80000000;
            aruiUnderflow = uiNewCount < (PageSize / sizeof(Value) - 2) / 2;
            bResult = true;
        }
        return bResult;
    }
};

template <class Pager, class Policy, unsigned int Depth>
class BPTree : public Policy {
public:
    class PagePtr {
    public:
        union {
            typename Policy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;                    // 0x00
            unsigned __int64 uiPageIndex;     // 0x08
        };

        PageEntry PageA[Depth];   // 0x000
        unsigned int uiPosA[Depth];   // 0x100
        unsigned int uiDepth;     // 0x140
    };

    bool CursorRemoveAt(Cursor& arCursor, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arPrev);

private:
    bool CursorUnderflow(Cursor& arCursor, typename Policy::LeafNode* apLeaf, unsigned int auiParentIndex);

    Pager* pFPol;                         // 0x00
    PagePtr pRoot;                        // 0x08
    unsigned __int64 uiRootPageIndex;     // 0x10
    unsigned int uiActive;                // 0x18
    unsigned int uiDepth;                 // 0x1c
};
}

namespace BSTextureStreamer {
class Pager : public BSBTreeFile::MemoryPager {
};
}

typedef BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16> TextureTree;  // src: reasoned (short name for the target tree instance, disasm 0x141cb5bb0)

// src: PC_PDB_2019 0x141cb5bb0
template <>
bool TextureTree::CursorRemoveAt(Cursor& arCursor, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arPrev)
{
    bool bResult = false;
    if (arCursor.uiDepth == uiDepth) {
        unsigned int uiLevel = arCursor.uiDepth - 1;
        unsigned int uiUnderflow = 0;
        PagePtr pPage = arCursor.PageA[uiLevel].pPage;
        bResult = TryRemoveAt(pPage.pLN, arPrev, arCursor.uiPosA[uiLevel], uiUnderflow);
        // Q14: compared with true, as the game's cmp against 1 shows
        if (bResult == true) {
            --uiActive;
            if (uiUnderflow) {
                if (uiLevel) {
                    bResult = CursorUnderflow(arCursor, pPage.pLN, uiLevel - 1);
                } else if (!(((unsigned int*)pPage.pLN)[4096 / 4 - 1] & 0x7FFFFFFF)) {
                    ((unsigned int*)pRoot.pLN)[4096 / 4 - 1] = 0x80000000;
                    uiDepth = 1;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_141cb5bb0

// @f4 0x141cb5cf0
// BSBTreeFile::BPTree<BSTextureStreamer::Pager,BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>,16>::CursorTrySiblingOverflow   bstbtreefile.h:1296
namespace f4m_141cb5d00 {
namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };

}

namespace BSGraphics
{
    struct TextureHeader;
}

namespace BSTextureStreamer
{
    class Pager;
    template <class T> struct NativeDesc;
}

namespace BSBTreeFile
{
    template <class TKey, unsigned int PAGE_SIZE>
    struct PageBasics
    {
        struct InteriorNode
        {
            TKey KeyA[204];
            void* ChildA[205];
            uint32_t uiReserved;
            uint32_t uiKeyCount;
        };
    };

    template <class TEntry, class TKey, unsigned int PAGE_SIZE>
    struct PGFSEDL
    {
        typedef typename PageBasics<TKey, PAGE_SIZE>::InteriorNode InteriorNode;

        struct LeafNode;

        static bool BalancedInsert(
            LeafNode* __restrict apLeft,
            LeafNode* __restrict apRight,
            LeafNode* __restrict apLeaf,
            const TEntry& arEntry,
            unsigned int auiLeafPos,
            InteriorNode* __restrict apParent,
            unsigned int auiParentPos,
            unsigned int& aruiDirtyMask);
    };

    template <class TPager, class TPageLayout, unsigned int MAX_DEPTH>
    class BPTree : public TPageLayout
    {
    public:
        typedef typename TPageLayout::LeafNode LeafNode;
        typedef typename TPageLayout::InteriorNode InteriorNode;

        struct PagePtr
        {
            PagePtr() : pPage(0) {}
            PagePtr(void* apPage) : pPage(apPage) {}
            void* pPage;
        };

        struct Cursor
        {
            struct PageEntry
            {
                InteriorNode* pPage;
                uint64_t uiPageIndex;
            };

            PageEntry PageA[MAX_DEPTH];
            unsigned int uiPosA[MAX_DEPTH];
            unsigned int uiDepth;
        };

    private:
        bool CursorTrySiblingOverflow(
            const Cursor& arCursor,
            LeafNode* apLeaf,
            const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arEntry,
            unsigned int auiLeafPos,
            unsigned int auiParentIndex) const;

        TPager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };
}

// src: PC_PDB_2019 0x141cb5d00
template <>
bool BSBTreeFile::BPTree<
    BSTextureStreamer::Pager,
    BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>,
    16>::CursorTrySiblingOverflow(
    const Cursor& arCursor,
    LeafNode* apLeaf,
    const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arEntry,
    unsigned int auiLeafPos,
    unsigned int auiParentIndex) const
{
    InteriorNode* pParent = arCursor.PageA[auiParentIndex].pPage;
    PagePtr kLeft;
    PagePtr kRight;
    unsigned int uiParentPos = arCursor.uiPosA[auiParentIndex];

    unsigned int uiSiblings = (uiParentPos != 0)
        ? (kLeft.pPage = pParent->ChildA[uiParentPos - 1], true)
        : false;
    uiSiblings += (uiParentPos + 1 <= pParent->uiKeyCount)
        ? (kRight.pPage = pParent->ChildA[uiParentPos + 1], true)
        : false;
    if (uiSiblings != 0)
    {
        unsigned int uidirtyMask;
        return BalancedInsert(
            static_cast<LeafNode*>(kLeft.pPage),
            static_cast<LeafNode*>(kRight.pPage),
            apLeaf,
            arEntry,
            auiLeafPos,
            pParent,
            uiParentPos,
            uidirtyMask);
    }

    return false;
}
}   // namespace f4m_141cb5d00

// @f4 0x141cb5da0
// BSBTreeFile::BPTree<BSTextureStreamer::Pager,BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>,16>::CursorUnderflow   bstbtreefile.h:1426
namespace f4m_141cb5db0 {
namespace BSResource {
struct ID {
    unsigned int uiRaw;
    unsigned int unk04;
    unsigned int unk08;
};
}

namespace BSGraphics {
struct TextureHeader {
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiMipLevels;
};
}

namespace BSTextureStreamer {
template <class T>
struct NativeDesc {
    T Header;
    void* pValue;
};
}

namespace BSBTreeFile {
class MemoryPager {
public:
    void DeallocatePage(void* apPage);
};

template <class TKey, unsigned int uiPageSize>
struct PageBasics {
    enum {
        kPageSize = uiPageSize,
        kKeyCount = (uiPageSize - 32) / (sizeof(TKey) + sizeof(unsigned __int64))
    };
    struct InteriorNode {
        TKey KeyA[kKeyCount];
        __declspec(align(16)) unsigned __int64 uiPageIndexA[kKeyCount + 1];
    };
    static unsigned int* QFlagsAddr(void* apPage)
    {
        return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(apPage) + uiPageSize -
                                               sizeof(unsigned int));
    }
    static const unsigned int* QFlagsAddr(const void* apPage)
    {
        return reinterpret_cast<const unsigned int*>(reinterpret_cast<const unsigned char*>(apPage) +
                                                     uiPageSize - sizeof(unsigned int));
    }
    static unsigned int QActiveCount(const InteriorNode* apNode) { return *QFlagsAddr(apNode); }
    static void SetActiveCount(InteriorNode* apNode, unsigned int auiCount) { *QFlagsAddr(apNode) = auiCount; }
    static InteriorNode* Underflow(InteriorNode* __restrict apLeft, InteriorNode* __restrict apRight, InteriorNode* __restrict apNode,
                                   unsigned int auiPos, InteriorNode* __restrict apParent,
                                   unsigned int auiParentPos, unsigned int& aruiDirtyMask);
    static void ShiftLeft(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd);
};

template <class TEntry, class TKey, unsigned int uiPageSize>
struct PGFSEDL : public PageBasics<TKey, uiPageSize> {
    typedef PageBasics<TKey, uiPageSize> TPageBasics;
    struct LeafNode {
        TEntry EntryA[(uiPageSize - 32) / sizeof(TEntry)];
    };
    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                               typename TPageBasics::InteriorNode* __restrict apParent, unsigned int auiPos,
                               unsigned int& aruiDirtyMask);
};

template <class TFPol, class TPolicy, int iMaxDepth>
class BPTree : public TPolicy {
public:
    class PagePtr {
    public:
        PagePtr() : pV(0) {}
        PagePtr(void* apPage) : pV(apPage) {}
        PagePtr(typename TPolicy::LeafNode* apLeafNode) : pLN(apLeafNode) {}
        PagePtr(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) : pIN(apInteriorNode) {}
        ~PagePtr() {}
        operator typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator const typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator typename TPolicy::LeafNode*() const { return pLN; }
        operator const typename TPolicy::LeafNode*() const { return pLN; }
        operator void*() const { return pV; }
        operator const void*() const { return pV; }
        operator bool() const { return pV != 0; }
        bool operator!() const { return pV == 0; }
        const PagePtr& operator=(void* apPage) { pV = apPage; return *this; }
        const PagePtr& operator=(typename TPolicy::LeafNode* apLeafNode) { pLN = apLeafNode; return *this; }
        const PagePtr& operator=(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode)
        {
            pIN = apInteriorNode;
            return *this;
        }
        bool operator==(const typename TPolicy::LeafNode* apLeafNode) const { return pLN == apLeafNode; }
        bool operator==(const typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) const
        {
            return pIN == apInteriorNode;
        }
        bool operator==(const void* apPage) const { return pV == apPage; }
        bool operator==(const PagePtr& arPagePtr) const { return pV == arPagePtr.pV; }
        union {
            typename TPolicy::TPageBasics::InteriorNode* pIN;
            typename TPolicy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            union {
                unsigned __int64 uiPageIndex;
                struct {
                    unsigned int uiLow;
                    unsigned int uiHigh;
                };
            };
        };
        PageEntry PageA[iMaxDepth];
        unsigned int uiPosA[iMaxDepth];
        unsigned int uiDepth;
    };

private:
    bool GetLeftSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                        unsigned int auiPos) const
    {
        if (auiPos != 0) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos - 1]);
            return true;
        }
        return false;
    }
    bool GetRightSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                         unsigned int auiPos) const
    {
        if (auiPos + 1 <= TPolicy::TPageBasics::QActiveCount(apParent)) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos + 1]);
            return true;
        }
        return false;
    }
    unsigned int GetSiblings(PagePtr& arpLeft, PagePtr& arpRight,
                             const typename TPolicy::TPageBasics::InteriorNode* apParent,
                             unsigned int auiPos) const
    {
        return GetLeftSibling(arpLeft, apParent, auiPos) + GetRightSibling(arpRight, apParent, auiPos);
    }

    bool CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf, unsigned int auiParentIndex);

public:
    TFPol* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

// src: PC_PDB_2019 0x141cb5db0
template <class TFPol, class TPolicy, int iMaxDepth>
bool BPTree<TFPol, TPolicy, iMaxDepth>::CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf,
                                                       unsigned int auiParentIndex)
{
    typedef typename TPolicy::TPageBasics TPageBasics;
    typedef typename TPageBasics::InteriorNode InteriorNode;

    PagePtr apNode = apLeaf;
    InteriorNode* apParent = arCursor.PageA[auiParentIndex].pPage;
    unsigned int uiChildPos;
    unsigned int uiPos = arCursor.uiPosA[auiParentIndex];
    PagePtr pleft;
    PagePtr pright;
    unsigned int uiSiblings = uiPos != 0 ? (pleft = reinterpret_cast<void*>(apParent->uiPageIndexA[uiPos - 1]), true) : false;
    uiSiblings += uiPos + 1 <= TPageBasics::QActiveCount(apParent)
                      ? (pright = reinterpret_cast<void*>(apParent->uiPageIndexA[uiPos + 1]), true)
                      : false;
    if (uiSiblings != 0) {
        unsigned int uidirtyMask;
        PagePtr pPage = TPolicy::Underflow(pleft, pright, apLeaf, apParent, uiPos, uidirtyMask);
        unsigned int uiParentPos = uiPos;
        unsigned int uiLevel = auiParentIndex + 1;
        unsigned int bDone = 0;

        do {
            if (!pPage)
                return true;

            uiChildPos = uiParentPos;
            if (pPage == apNode) {
                arCursor.PageA[uiLevel].pPage = (void*)0;
                arCursor.PageA[uiLevel].uiPageIndex = 0;
                arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
            } else if (pPage == pright) {
                uiChildPos = uiParentPos + 1;
            }

            pFPol->DeallocatePage(pPage);
            pleft = PagePtr();
            pright = PagePtr();
            apNode = apParent;

            if (auiParentIndex != 0) {
                if (TPageBasics::QActiveCount(apParent) > 102) {
                    unsigned int uiCount = TPageBasics::QActiveCount(apParent) - 1;
                    TPageBasics::ShiftLeft(apParent, uiChildPos - 1, uiCount);
                    TPageBasics::SetActiveCount(apParent, uiCount);
                    return true;
                }
                --auiParentIndex;
                uiParentPos = arCursor.uiPosA[auiParentIndex];
                apParent = arCursor.PageA[auiParentIndex].pPage;
                uiSiblings = uiParentPos != 0 ? (pleft = reinterpret_cast<void*>(apParent->uiPageIndexA[uiParentPos - 1]), true) : false;
                uiSiblings += uiParentPos + 1 <= TPageBasics::QActiveCount(apParent)
                                  ? (pright = reinterpret_cast<void*>(apParent->uiPageIndexA[uiParentPos + 1]), true)
                                  : false;
                if (uiSiblings != 0)
                    pPage = TPageBasics::Underflow(pleft, pright, static_cast<InteriorNode*>(apNode), uiChildPos,
                                                   apParent, uiParentPos, uidirtyMask);
                --uiLevel;
            } else {
                unsigned int uiCount = TPageBasics::QActiveCount(apParent);
                if (uiCount > 1) {
                    TPageBasics::ShiftLeft(apParent, uiChildPos - 1, uiCount - 1);
                    TPageBasics::SetActiveCount(apParent, uiCount - 1);
                } else {
                    PagePtr pnewRoot = reinterpret_cast<void*>(apParent->uiPageIndexA[0]);
                    memcpy_s(pRoot, 4096, pnewRoot, 4096);
                    pFPol->DeallocatePage(pnewRoot);
                    // Keep the null sibling available across the cursor shift (L0339).
                    pright = PagePtr();
                    bDone = 1;
                    unsigned int i = uiDepth - 1;
                    while (i > 1) {
                        unsigned int prev = i - 1;
                        arCursor.uiPosA[prev] = arCursor.uiPosA[i];
                        arCursor.PageA[prev].pPage = arCursor.PageA[i].pPage;
                        arCursor.PageA[prev].uiPageIndex = arCursor.PageA[i].uiPageIndex;
                        i = prev;
                    }
                    uiLevel = uiDepth - 1;
                    arCursor.PageA[uiLevel].pPage = (void*)0;
                    // L0236: clear both halves so VC2012 can share the zero before combining stores.
                    arCursor.PageA[uiLevel].uiLow = 0;
                    arCursor.PageA[uiLevel].uiHigh = 0;
                    arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
                    uiDepth = uiLevel;
                }
                pPage = pright;
            }
        } while (!bDone);
        return true;
    }
    return false;
}
}

namespace BSTextureStreamer {
class Pager : public BSBTreeFile::MemoryPager {};
}

template class BSBTreeFile::BPTree<BSTextureStreamer::Pager,
                                   BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,
                                                        BSResource::ID, 4096>,
                                   16>;
}   // namespace f4m_141cb5db0

// @f4 0x141cb60a0
// BSTextureStreamer::LocalHeap::Deallocate   bstexturestreamer.cpp:916
namespace f4m_141cb60b0 {
struct Allocator_141cb60b0;
struct Block_141cb60b0;

void BSTextureStreamer_LocalHeap_RemoveFreeBlock(Allocator_141cb60b0* allocator, Block_141cb60b0* block);
void BSTIntrusiveRBTree_Insert(Block_141cb60b0** root, Block_141cb60b0* block, Block_141cb60b0** existing);

struct Allocator_141cb60b0
{
    uint8_t* heapBase;                 
    Block_141cb60b0* root;             
    uint32_t freeCount;                
    uint32_t allocatedCount;           
};

struct Block_141cb60b0
{
    uint64_t size;                     
    Block_141cb60b0* previous;         
    uint8_t unk10[0x18];               
    Block_141cb60b0* listNext;         
    Block_141cb60b0* listPrev;         
};

struct BlockPrefix_141cb60b0
{
    uint64_t size;                     
    Block_141cb60b0* previous;         
};

static inline Block_141cb60b0* NextBlock_141cb60b0(Allocator_141cb60b0* allocator, Block_141cb60b0* block, uint64_t header)
{
    uint8_t* end = reinterpret_cast<uint8_t*>(block) + (header & 0x3fffffffffffffffULL) + 0x10;
    return end < allocator->heapBase + 0x2000000 ? reinterpret_cast<Block_141cb60b0*>(end) : 0;
}

// src: PC_PDB_2019 0x141cb60b0
void BSTextureStreamer_LocalHeap_Deallocate(Allocator_141cb60b0* allocator, uint8_t* memory)
{
    BlockPrefix_141cb60b0* prefix = reinterpret_cast<BlockPrefix_141cb60b0*>(memory - offsetof(Block_141cb60b0, unk10));
    Block_141cb60b0* block = reinterpret_cast<Block_141cb60b0*>(prefix);
    Block_141cb60b0* previous = prefix->previous;
    const uint64_t sizeMask = 0x3fffffffffffffffULL;
    const uint64_t allocatedBit = 0x8000000000000000ULL;

    while (previous != 0 && (previous->size & allocatedBit) == 0)
    {
        BSTextureStreamer_LocalHeap_RemoveFreeBlock(allocator, previous);
        uint64_t mergedSize = (block->size & sizeMask) + 0x10;
        previous->size += mergedSize;
        block = previous;
        previous = block->previous;
    }

    uint64_t header = block->size;
    Block_141cb60b0* following = NextBlock_141cb60b0(allocator, block, header);
    while (following != 0)
    {
        if ((following->size & allocatedBit) != 0)
        {
            following->previous = block;
            break;
        }
        uint64_t followingSize = following->size & sizeMask;
        block->size = header + 0x10 + followingSize;
        BSTextureStreamer_LocalHeap_RemoveFreeBlock(allocator, following);
        header = block->size;
        following = NextBlock_141cb60b0(allocator, block, header);
    }

    block->size &= 0x7fffffffffffffffULL;

    Block_141cb60b0* treeRoot = 0;
    BSTIntrusiveRBTree_Insert(&allocator->root, block, &treeRoot);
    Block_141cb60b0* found = treeRoot;

    if (found == block)
    {
        block->listPrev = block;
        block->listNext = block;
        block->size |= 0x4000000000000000ULL;
    }
    else
    {
        block->listPrev = found;
        block->listNext = found->listNext;
        found->listNext->listPrev = block;
        found->listNext = block;
    }

    ++allocator->freeCount;
    --allocator->allocatedCount;
}
}   // namespace f4m_141cb60b0

// @f4 0x141cb61f0
// BSTextureStreamer::Manager::DecompressStreamedLoad   bstexturestreamer.cpp:1293
namespace f4m_141cb6200 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned context) throw() : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContextScope() throw() { etMemContextS = previous; }
};

class BSEventFlag {
public:
  void *hEvent;
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock *lock) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *lock) throw();
template <class T> struct BSAutoLockReadLockPolicy {
  static void Lock(T &lock) throw() { BSReadWriteLock_LockForRead(&lock); }
  static void Unlock(T &lock) throw() { BSReadWriteLock_UnlockRead(&lock); }
};

namespace BSResource {
class Stream {
public:
  virtual ~Stream() throw();
  unsigned uiTotalSize;
  long uiFlags;
  void IncRef() throw() {
    long current = uiFlags;
    long expected;
    do {
      expected = current;
      current = _InterlockedCompareExchange(&uiFlags, expected + 0x1000, expected);
    } while (current != expected);
  }
  void DecRef() throw() {
    long current = uiFlags;
    long expected, updated;
    do {
      expected = current;
      updated = current - 0x1000;
      current = _InterlockedCompareExchange(&uiFlags, updated, expected);
    } while (current != expected);
    if ((updated & 0xfffff000) == 0)
      delete this;
  }
};
} // namespace BSResource
template <class T> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() throw() {
    if (ptr)
      ptr->DecRef();
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) throw() {
    T *old = ptr;
    if (old != rhs.ptr) {
      ptr = rhs.ptr;
      if (ptr)
        ptr->IncRef();
      if (old)
        old->DecRef();
    }
    return *this;
  }
  T *operator->() const { return ptr; }
};

class NiTexture;

namespace BSTextureStreamer {
class StreamDetailI;
struct ChunkDesc {
  unsigned __int64 uiOffset;
  unsigned uiSize;
  char pad0c[0xc];
};
struct RequestDesc {
  char pad00[0xc];
  unsigned char ucDataFileIndex;
  unsigned char ucMipCount;
  unsigned short usChunkOffset;
  char pad10[0x70];
};
struct TextureRequest {
  RequestDesc Desc;
  unsigned uiUncompressedSizesA[4];
  uintptr_t uiParentAndBlack;
  TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
  void *Handle;
  NiTexture *spTexture;
  const char *Name;
  volatile unsigned *puiUserTag;
  void *pInputBuffer;
  unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
  volatile unsigned uiIoTag;
  unsigned uiIoTagValue;
  unsigned short usFirstDesiredChunk, usLastDesiredChunk;
  int eType;
  bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal,
      bDegradeInProgress;

  const ChunkDesc *GetChunks() const {
    return reinterpret_cast<const ChunkDesc *>(
        reinterpret_cast<const char *>(this) + Desc.usChunkOffset);
  }
};

struct InputStream {
  void *pBuffer;
  void *pad[3];
};

struct StreamedLoad {
  StreamDetailI *pZStream;
  const ChunkDesc *pChunks;
  const unsigned *pUncompressedSizes;
  InputStream *pStream;
  void *pCurrent;
  void *pEnd;
  void *pShadowBuffer;
  unsigned __int64 uiShadowBufferSize;
  unsigned uiMipCount;
  unsigned uiMip;
  unsigned uiChunk;
  unsigned uiFirstChunk;
  unsigned uiLastChunk;
};
} // namespace BSTextureStreamer

class TextureLoader {
public:
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
  virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
  virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
  virtual void LoadStreamed(NiTexture *apTexture,
                            BSTextureStreamer::StreamedLoad *apLoad) throw();
  virtual void v29();
  virtual void LoadStreamedSlice(NiTexture *apTexture,
                                 BSTextureStreamer::StreamedLoad *apLoad,
                                 unsigned auiSlice) throw();
};
extern TextureLoader *IRendererResourceManager_pInstance;
inline void LoadStreamedNoThrow(TextureLoader *apLoader, NiTexture *apTexture, BSTextureStreamer::StreamedLoad *apLoad) throw() {
  apLoader->LoadStreamed(apTexture, apLoad);
}
inline void LoadStreamedSliceNoThrow(TextureLoader *apLoader, NiTexture *apTexture, BSTextureStreamer::StreamedLoad *apLoad, unsigned auiSlice) throw() {
  apLoader->LoadStreamedSlice(apTexture, apLoad, auiSlice);
}

namespace BSTextureStreamer {
class Manager {
public:
  virtual unsigned ThreadProc();

  char pad08[0x98d80 - 8];
  StreamDetailI *pThreadZStream;
  void *pThreadShadowBuffer;
  TextureRequest *pRootRequest;
  TextureRequest *pLowestRequest;
  BSEventFlag HasWork;
  BSEventFlag AnyTextureComplete;
  BSReadWriteLock StreamArrayLock;
  void *Pg;
  char pad98dc0[0x20];
  BSTSmartPointer<BSResource::Stream> *pStreams;
  unsigned uiStreamCapacity;
  unsigned pad98dec;
  unsigned uiStreamCount;

  void DecompressStreamedLoad(TextureRequest *apReq);
  bool GetStream(unsigned auiIndex,
                 BSTSmartPointer<BSResource::Stream> &aspStream) throw() {
    bool bFound = auiIndex < uiStreamCount;
    if (bFound)
      aspStream = pStreams[auiIndex];
    return bFound;
  }
};
} // namespace BSTextureStreamer
using namespace BSTextureStreamer;

// src: PC_PDB_2019 0x141cb6200
void Manager::DecompressStreamedLoad(TextureRequest *apReq) {
  MemoryContextScope memoryContext(0x2a);
  BSTSmartPointer<BSResource::Stream> spStream;
  BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(StreamArrayLock);
  if (GetStream(apReq->Desc.ucDataFileIndex, spStream)) {
    InputStream stream;
    StreamedLoad plst;
    plst.pZStream = pThreadZStream;
    plst.pEnd = 0;
    plst.uiMip = plst.uiChunk = 0;
    plst.pCurrent = 0;
    plst.pChunks = apReq->GetChunks();
    plst.pUncompressedSizes = apReq->uiUncompressedSizesA;
    plst.pStream = &stream;
    plst.pShadowBuffer = pThreadShadowBuffer;
    plst.uiShadowBufferSize = 0x80000;
    plst.uiMipCount = apReq->Desc.ucMipCount;
    plst.uiFirstChunk = apReq->usFirstDesiredChunk;
    plst.uiLastChunk = apReq->usLastDesiredChunk;
    stream.pBuffer = apReq->pInputBuffer;
    MemoryContextScope loadContext(0x2a);
    if (apReq->eType == 1)
      LoadStreamedSliceNoThrow(IRendererResourceManager_pInstance, apReq->spTexture, &plst,
                                       apReq->uiMinLODOrSlice);
    else
      LoadStreamedNoThrow(IRendererResourceManager_pInstance, apReq->spTexture, &plst);
  }
}
}   // namespace f4m_141cb6200

// @f4 0x141cb63d0
// BSTextureStreamer::Manager::Demand   bstexturestreamer.cpp:1902
namespace f4m_141cb63e0 {
struct TextureResult
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TextureRequest
{
    TextureResult* result;
    uint64_t unk08;
    uint16_t width;
    uint16_t height;
    uint16_t depth;
    uint16_t levels;
};

void NiTexture_SetLoadLevel(uint32_t format);
void* NiTexture_CreateStreaming(void* name, TextureRequest* request, void* data, uint64_t unused, bool flagA, bool flagB);
int BSTextureStreamer_Manager_LoadChunks(void* self, void* texture, void* name, TextureResult* result, uint32_t width, uint32_t height,
                  uint32_t depth, uint32_t levels, bool flag, uint32_t extra);
void BSResource_EntryDB_DemandUserCreate_2(void* manager, void* key, void** texture);
void BSResource_EntryDB_Cancel(void* manager, void* key);
extern void* DAT_1458d0800;

bool BSTextureStreamer_Manager_Demand(void* self, void* key, void* data, void* name, bool flagA, uint32_t format, bool flagB)
{
    NiTexture_SetLoadLevel(format);
    TextureResult result;
    TextureRequest request;
    request.result = &result;
    void* texture = NiTexture_CreateStreaming(name, &request, data, 0, flagA, flagB);
    int error = BSTextureStreamer_Manager_LoadChunks(self, texture, name, &result, request.width, request.height, request.depth,
                              request.levels, false, 0);
    if (error == 0)
    {
        void* created = texture;
        BSResource_EntryDB_DemandUserCreate_2(DAT_1458d0800, key, &created);
    }
    else
        BSResource_EntryDB_Cancel(DAT_1458d0800, key);
    return error == 0;
}
}   // namespace f4m_141cb63e0

// @f4 0x141cb64e0
// BSTArray<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141cb64f0 {
struct RefCountedNode_141cb64f0
{
    void* dispatch;
    uint32_t unk08;
    uint32_t refState;
};

struct ReferenceArrayOwner_141cb64f0
{
    RefCountedNode_141cb64f0** items;
};

void BSTArray_DestructItems(ReferenceArrayOwner_141cb64f0* owner, uint32_t firstIndex, uint32_t count)
{
    RefCountedNode_141cb64f0** slot = owner->items + firstIndex;
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedNode_141cb64f0* node = *slot;
        if (node != 0)
        {
            uint32_t observed = node->refState;
            uint32_t desired;
            uint32_t previous;
            do
            {
                previous = observed;
                desired = previous - 0x1000;
                observed = _InterlockedCompareExchange((long*)&node->refState, desired, previous);
            } while (observed != previous);

            if ((desired & 0xfffff000) == 0)
            {
                void** vtable = (void**)node->dispatch;
                ((void (*)(RefCountedNode_141cb64f0*, int))vtable[0])(node, 1);
            }
        }
        ++slot;
    }
}
}   // namespace f4m_141cb64f0

// @f4 0x141cb65c0
// BSTextureStreamer::Manager::EscalateHandle   bstexturestreamer.cpp:1916
namespace f4m_141cb65d0 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_2(void* self);
extern "C" void BSResource_RHandleType_op_assign(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_2(void* self, void* ptr);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" void* imp_SetEvent;

struct Cls_141cb65d0 {
    uint8_t unk00[0x98580];
    uint8_t unk98580[0x400];
    uint8_t unk98980[0x420];
    void* unk98da0;
};

struct RefCounted_141cb65d0 {
    uint8_t unk00[0xc];
    volatile long refCount;
};

extern "C" bool BSTextureStreamer_Manager_EscalateHandle(Cls_141cb65d0* self, void** param)
{
    void* rax = BSTLocklessQueue_PtrMultiProdCons_Next_2(&self->unk98980);
    void* rsi = rax;
    bool bl = rax != nullptr;
    if (bl) {
        RefCounted_141cb65d0* rc = *reinterpret_cast<RefCounted_141cb65d0**>(param);
        _InterlockedIncrement(&rc->refCount);
        BSResource_RHandleType_op_assign(rsi);
        BSTLocklessQueue_PtrMultiProdCons_Add_2(&self->unk98580, rsi);
        SetEvent(self->unk98da0);
    }
    return bl;
}
}   // namespace f4m_141cb65d0

// @f4 0x141cb6830
// BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>::GetAt   bstbtreefile.h:1798
namespace f4m_141cb6840 {
void BSTextureStreamer_NativeDesc_op_assign(void* target, void* entry);

struct Entry_141cb6840 {
    char bytes[0x80];
};

struct Table_141cb6840 {
    Entry_141cb6840 entries[0x1f];  // 000
    char unkf80[0x7c];
    unsigned int count;              // ffc (the high bit is a flag)
};

// src: reasoned; when the index is in range, hands that entry to BSTextureStreamer_NativeDesc_op_assign; returns whether it was. Name unknown.
bool BSBTreeFile_PGFSEDL_GetAt(Table_141cb6840* table, unsigned int index, void* target)
{
    bool valid = index < (table->count & 0x7fffffff);
    if (valid) {
        BSTextureStreamer_NativeDesc_op_assign(target, &table->entries[index]);
    }
    return valid;
}
}   // namespace f4m_141cb6840

// @f4 0x141cb6870
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::GetDataFileAt   bstextureindex.h:158
namespace f4m_141cb6880 {
// Counted pointer whose count lives in the upper bits of the object's word at +0x0C.
struct CountedPointer {
    void* object;

    CountedPointer& BSTSmartPointer_op_assign(const CountedPointer& other);
};

// Array of counted pointers.
struct CountedPointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Owner of a counted-pointer array at +0x20.
struct PointerArrayOwner {
    void* unk00;                 // +0x00
    void* unk08;                 // +0x08
    void* unk10;                 // +0x10
    void* unk18;                 // +0x18
    CountedPointerArray entries; // +0x20

    bool BSTextureIndex_Index_GetDataFileAt(CountedPointer& result, uint32_t index) const;
};

// Copies the entry at index into result; returns false when index is out of range.
bool PointerArrayOwner::BSTextureIndex_Index_GetDataFileAt(CountedPointer& result, uint32_t index) const
{
    bool valid = index < entries.size;
    if (valid) {
        result.BSTSmartPointer_op_assign(static_cast<const CountedPointer*>(entries.data)[index]);
    }
    return valid;
}
}   // namespace f4m_141cb6880

// @f4 0x141cb68a0
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::GetDataFileIndex   bstextureindex.h:167
namespace f4m_141cb68b0 {
namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ID, 12 bytes: a file, extension and directory hash; uiDir at 8, the other names assumed)
    struct ID
    {
        unsigned __int64 QFileAndExt() const { return (static_cast<unsigned __int64>(uiExt) << 32) | uiFile; }
        bool operator==(const ID& arOther) const { return (QFileAndExt() == arOther.QFileAndExt()) & (uiDir == arOther.uiDir); }

        unsigned int uiFile;   // 0x00
        unsigned int uiExt;    // 0x04
        unsigned int uiDir;    // 0x08
    };
}

namespace BSResource
{
    class Stream;
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

namespace BSTextureStreamer
{
    class Pager;
}

namespace BSGraphics
{
    struct TextureHeader;
}

namespace BSTextureIndex
{
    // src: PC_PDB_2019 (BSTSmallIndexScatterTable over the data file IDs, 32 bytes: a slot per ID hash, each holding the
    // file's index in its high half and the next slot of the chain in its low half, 0xffff ending either; field names
    // assumed)
    struct DataFileScatterTable
    {
        unsigned int QFirstSlot(unsigned int auiHash) const { return pSlots[auiHash & uiMask]; }
        unsigned int QNextSlot(unsigned int auiSlot) const { return pSlots[auiSlot & 0xffff]; }

        void* pArray;           // 0x00
        unsigned int* pSlots;   // 0x08
        unsigned int uiSize;    // 0x10
        unsigned int uiMask;    // 0x14
        char cData18[0x20 - 0x18];
    };

    // src: PC_PDB_2019 (BSTextureIndex::Index<Pager, Header>, 3168 bytes: NameTable at 0, DataFileA at 0x20,
    // DataFileNameIDA at 0x38)
    template <class Pager, class Header>
    class Index
    {
    public:
        unsigned int GetDataFileIndex(const BSResource::ID& aNameID);

        DataFileScatterTable NameTable;                                                                            // 0x00
        BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DataFileA;   // 0x20
        BSResource::ID DataFileNameIDA[256];                                                                       // 0x38
    };

    // The index of the data file with this ID, or the data file count when there is none.
    // src: PC_PDB_2019 0x141cb68b0
    template <class Pager, class Header>
    unsigned int Index<Pager, Header>::GetDataFileIndex(const BSResource::ID& aNameID)
    {
        unsigned int uiSlot = NameTable.QFirstSlot(aNameID.uiFile);
        unsigned int uiIndex = DataFileA.size;
        if ((uiSlot & 0xffff0000) != 0xffff0000)
        {
            const unsigned int uiFirst = uiSlot >> 16;
            if (DataFileNameIDA[uiFirst] == aNameID)
                uiIndex = uiFirst;
            else
            {
                const unsigned int uiNotFound = DataFileA.size;
                const DataFileScatterTable& rTable = NameTable;
                while (uiIndex == uiNotFound && (uiSlot & 0xffff) != 0xffff)
                {
                    uiSlot = rTable.QNextSlot(uiSlot);
                    const unsigned int uiFile = uiSlot >> 16;
                    if (DataFileNameIDA[uiFile] == aNameID)
                        uiIndex = uiFile;
                }
            }
        }
        return uiIndex;
    }

    template class Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>;
}
}   // namespace f4m_141cb68b0

// @f4 0x141cb6cf0
// BSTextureStreamer::zlibStreamDetail::GetTotalOut   bstexturestreamer.cpp:328
namespace f4m_141cb6d00 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
};
int BSTextureStreamer_zlibStreamDetail_GetTotalOut(const UnknownRecord* record)
{
    return record->unk2c;
}
}   // namespace f4m_141cb6d00

// @f4 0x141cb6d00
// BSTextureStreamer::Manager::HandleLoadRequest   bstexturestreamer.cpp:1961
namespace f4m_141cb6d10 {
extern __declspec(thread) unsigned etMemContextS;
namespace BSResource {
enum ErrorCode { Success = 0 };
}
extern void *DAT_1458d0800;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 42; }
  ~MemoryContext() { etMemContextS = previous; }
};
class NiTexture : public NiRefObject {
public:
  static void SetLoadLevel(unsigned);
  static NiTexture *CreateStreaming(const void *, void *, const char *, bool, bool, bool);
};

extern const char *BSFixedString_QString(const BSFixedString *);

extern void BSTIntrusiveRBTree_Remove(void *);
extern void BSResource_EntryDB_Cancel(void *, void *);

extern void BSResource_EntryDB_DemandUserCreate_2(void *, void *, NiTexture **);
namespace BSTextureStreamer {
class LocalHeap {
public:
  void *Allocate(unsigned);
};
struct TextureRequest {
  unsigned char Desc[128];
  unsigned uiUncompressedSizesA[4];
  size_t uiParentAndBlack;
  TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
  void *Handle;
  NiTexture *spTexture;
  BSFixedString Name;
  volatile unsigned *puiUserTag;
  void *pInputBuffer;
  unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
  volatile unsigned uiIoTag;
  unsigned uiIoTagValue;
  unsigned short usFirstDesiredChunk, usLastDesiredChunk;
  unsigned eType;
  bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal, bDegradeInProgress;
};
struct TextureModifyBatch {
  void *batch;
  TextureRequest *pHead;
  TextureRequest **ppTail;
};
struct ReadDescriptor {
  unsigned *sizes;
  void *buffer;
  unsigned short chunkCount, mipCount, firstChunk, lastChunk;
};
extern TextureRequest *BSTIntrusiveRBTree_Iterate(TextureRequest *);
extern void BSResource_EntryDB_DemandUserCreate(void *, void *, TextureRequest **);
class Manager {
  char queueAndThreadState[0x90280];
  char freeRequestQueue[626064 - 0x90280];
  TextureRequest *pRootRequest;
  TextureRequest *pLowestRequest;
  void Unlink(TextureRequest *request) {
    if (request == pLowestRequest)
      pLowestRequest = BSTIntrusiveRBTree_Iterate(request);
    BSTIntrusiveRBTree_Remove(request);
  }

public:
  static unsigned CalculateTotalSrcSize(TextureRequest *);
  void ReleaseRequest(TextureRequest *&);
  BSResource::ErrorCode LoadChunks(TextureRequest *);
  void StartStreamingChunks(TextureRequest *);
  void HandleLoadRequest(TextureModifyBatch &, LocalHeap &, TextureRequest *) throw();
};

extern void *BSResource_RHandleType_op_assign(void *, void *);
extern BSFixedString *BSFixedString_ctor_2(BSFixedString *);
extern BSFixedString &BSFixedString_op_assign_2(BSFixedString *, BSFixedString &&);
extern void BSFixedString_dtor(BSFixedString *);
extern void BSTLocklessQueue_PtrMultiProdCons_Add(void *, TextureRequest *);
// @f4-second-body 0x141cb9070
void Manager::ReleaseRequest(TextureRequest *&request) {
  if (request->puiUserTag) {
    unsigned prior = *request->puiUserTag;
    *request->puiUserTag = prior + request->bNeedTagSignal;
  }
  NiTexture *old = request->spTexture;
  if (old) {
    request->spTexture = 0;
    old->DecRefCount();
  }
  BSResource_RHandleType_op_assign(&request->Handle, 0);
  request->pNext = 0;
  BSFixedString empty;
  BSFixedString *value = BSFixedString_ctor_2(&empty);
  BSFixedString_op_assign_2(&request->Name, static_cast<BSFixedString &&>(*value));
  BSFixedString_dtor(&empty);
  request->pInputBuffer = 0;
  request->puiUserTag = 0;
  request->bEscalated = false;
  request->bNeedTagSignal = true;
  request->bDegradeInProgress = false;
  if (request->bQueueAllocated)
    BSTLocklessQueue_PtrMultiProdCons_Add(freeRequestQueue, request);
  request = 0;
}

// src: PC_PDB_2019 0x141cb6d10
void Manager::HandleLoadRequest(TextureModifyBatch &arWaitQueue, LocalHeap &arHeap,
                                TextureRequest *apReq) throw() {
  MemoryContext context;
  unsigned size;
  NiTexture *&destination = apReq->spTexture;
  if (!destination) {
    ReadDescriptor readDesc;
    readDesc.sizes = apReq->uiUncompressedSizesA;
    readDesc.buffer = 0;
    NiTexture::SetLoadLevel(apReq->uiMinLODOrSlice);
    const char *filename = BSFixedString_QString(&apReq->Name);
    NiTexture *texture = NiTexture::CreateStreaming(apReq, &readDesc, filename, false,
                                                    apReq->bForceSRGB, apReq->bAllowDegrade);
    NiTexture *old = destination;
    if (old != texture) {
      if (texture)
        texture->IncRefCount();
      destination = texture;
      if (old)
        old->DecRefCount();
    }
    apReq->usFirstDesiredChunk = readDesc.firstChunk;
    apReq->usLastDesiredChunk = readDesc.lastChunk;
    size = readDesc.chunkCount ? CalculateTotalSrcSize(apReq) : 0;
  } else {
    size = apReq->uiTotalLoadSize;
  }
  if (size) {
    if (size < 0x1ffffc0) {
      apReq->pInputBuffer = arHeap.Allocate(size);
      if (apReq->pInputBuffer) {
        StartStreamingChunks(apReq);
        Unlink(apReq);
        *arWaitQueue.ppTail = apReq;
        arWaitQueue.ppTail = &apReq->pNext;
        *arWaitQueue.ppTail = 0;
      }
      return;
    }
    if (LoadChunks(apReq) == BSResource::Success) {
      NiTexture *texture = destination;
      BSResource_EntryDB_DemandUserCreate_2(DAT_1458d0800, &apReq->Handle, &texture);
    } else {
      BSResource_EntryDB_Cancel(DAT_1458d0800, &apReq->Handle);
    }
  } else {
    TextureRequest *request = apReq;
    BSResource_EntryDB_DemandUserCreate(DAT_1458d0800, &apReq->Handle, &request);
  }
  Unlink(apReq);
  ReleaseRequest(apReq);
}
} // namespace BSTextureStreamer
}   // namespace f4m_141cb6d10

// @f4 0x141cb6f40
// BSTextureStreamer::Manager::HandleLoadToArraySliceRequest   bstexturestreamer.cpp:2212
namespace f4m_141cb6f50 {
namespace BSTextureStreamer
{
    struct TextureRequest;
    struct TextureModifyBatch { void* vtable; TextureRequest* pHead; TextureRequest** ppTail; };
    struct LocalHeap { char* pMemoryBase; void* pFreeList; unsigned int uiFreeBlocks; unsigned int uiAllocatedBlocks; };
    struct TextureRequest
    {
        char desc[0x80];
        unsigned int uiUncompressedSizesA[4];
        unsigned __int64 uiParentAndBlack;
        TextureRequest* pLeft;
        TextureRequest* pRight;
        TextureRequest** ppRoot;
        TextureRequest* pNext;
        TextureRequest* pAuxBatchLink;
        char handle[8];
        void* spTexture;
        char name[8];
        volatile unsigned int* puiUserTag;
        void* pInputBuffer;
        unsigned int uiMinLODOrSlice;
        unsigned int uiPriority;
        unsigned int uiReqID;
        unsigned int uiTotalLoadSize;
        volatile unsigned int uiIoTag;
        unsigned int uiIoTagValue;
        unsigned short usFirstDesiredChunk;
        unsigned short usLastDesiredChunk;
        unsigned int eType;
    };
    struct Manager
    {
        char base[0x98d98];
        TextureRequest* pLowestRequest;
        void HandleLoadToArraySliceRequest(TextureModifyBatch& arWaitQueue, LocalHeap& arHeap, TextureRequest* apReq);
    };
    struct ChunkReadDesc
    {
        unsigned int* puiUncompressedSizesA;
        unsigned int unk08;
        unsigned int unk0c;
        unsigned short usChunkCount;
        unsigned short usPad12;
        unsigned short usFirstDesiredChunk;
        unsigned short usLastDesiredChunk;
    };
    struct RendererVTable
    {
        char pad[0xe8];
        char (*createArraySlice)(void*, void*, TextureRequest*, ChunkReadDesc*, unsigned int);
    };
    struct RendererManager { RendererVTable* vtable; };
}

extern "C" __declspec(thread) int etMemContextS;
extern BSTextureStreamer::RendererManager* IRendererResourceManager_pInstance;

extern "C"
{
    unsigned int BSTextureStreamer_Manager_CalculateTotalSrcSize(BSTextureStreamer::TextureRequest*);
    void* BSTextureStreamer_LocalHeap_Allocate(BSTextureStreamer::LocalHeap*, unsigned int);
    void BSTextureStreamer_Manager_StartStreamingChunks(BSTextureStreamer::Manager*, BSTextureStreamer::TextureRequest*);
    BSTextureStreamer::TextureRequest* BSTIntrusiveRBTree_Iterate(BSTextureStreamer::TextureRequest*);
    void BSTIntrusiveRBTree_Remove(BSTextureStreamer::TextureRequest*);
    void BSTextureStreamer_Manager_LoadChunks_2(BSTextureStreamer::Manager*, BSTextureStreamer::TextureRequest*);
    __declspec(noalias) void BSTextureStreamer_Manager_ReleaseRequest(BSTextureStreamer::Manager*, BSTextureStreamer::TextureRequest**);
}

// Saves the thread-local load marker and installs a temporary one.
struct LoadTagScope
{
    int saved;
    LoadTagScope() : saved(etMemContextS) { etMemContextS = 42; }
};

// src: PC_PDB_2019 0x141cb6f50
void BSTextureStreamer::Manager::HandleLoadToArraySliceRequest(
        TextureModifyBatch& arWaitQueue, LocalHeap& arHeap, TextureRequest* apReq)
{
    unsigned int uiTotalLoadSize = 0;
    char createdSlice = 0;

    if (apReq->uiTotalLoadSize == 0)
    {
        ChunkReadDesc readDesc;
        readDesc.puiUncompressedSizesA = apReq->uiUncompressedSizesA;
        LoadTagScope scope;
        RendererManager* pRenderer = IRendererResourceManager_pInstance;
        createdSlice = pRenderer->vtable->createArraySlice(
            pRenderer, apReq->spTexture, apReq, &readDesc, apReq->uiMinLODOrSlice);
        if (createdSlice == 1)
        {
            apReq->usFirstDesiredChunk = readDesc.usFirstDesiredChunk;
            apReq->usLastDesiredChunk = readDesc.usLastDesiredChunk;
            if (readDesc.usChunkCount != 0)
                uiTotalLoadSize = BSTextureStreamer_Manager_CalculateTotalSrcSize(apReq);
        }
        etMemContextS = scope.saved;
    }
    else
    {
        uiTotalLoadSize = apReq->uiTotalLoadSize;
        createdSlice = 1;
    }

    if (uiTotalLoadSize != 0)
    {
        if (uiTotalLoadSize < 0x1ffffc0)
        {
            void* pBuffer = BSTextureStreamer_LocalHeap_Allocate(&arHeap, uiTotalLoadSize);
            apReq->pInputBuffer = pBuffer;
            if (pBuffer != nullptr)
            {
                BSTextureStreamer_Manager_StartStreamingChunks(this, apReq);
                if (apReq == this->pLowestRequest)
                    this->pLowestRequest = BSTIntrusiveRBTree_Iterate(apReq);
                BSTIntrusiveRBTree_Remove(apReq);
                *arWaitQueue.ppTail = apReq;
                arWaitQueue.ppTail = &apReq->pNext;
                apReq->pNext = nullptr;
            }
            return;
        }
        BSTextureStreamer_Manager_LoadChunks_2(this, apReq);
    }
    else if (createdSlice != 0)
    {
        return;
    }

    if (apReq == this->pLowestRequest)
        this->pLowestRequest = BSTIntrusiveRBTree_Iterate(apReq);
    BSTIntrusiveRBTree_Remove(apReq);
    BSTextureStreamer_Manager_ReleaseRequest(this, &apReq);
}
}   // namespace f4m_141cb6f50

// @f4 0x141cb70f0
// BSTextureStreamer::Manager::HandleModifyRequest   bstexturestreamer.cpp:2031
namespace f4m_141cb7100 {
extern __declspec(thread) unsigned etMemContextS;
namespace BSResource {
enum ErrorCode { Success = 0 };
}
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 42; }
  ~MemoryContext() { etMemContextS = previous; }
};
namespace BSGraphics {
class Texture { public: char header[0x3d]; unsigned char degradeLevel; };
class Renderer {
public:
  bool TextureUpgrade(Texture*, unsigned, bool, Texture*&);
  Texture* TextureDegrade(Texture*, unsigned, bool);
  void DecRef(Texture*);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
class NiTexture : public NiRefObject {
public:
  BSFixedString m_kName;
  unsigned uiFlags;
  NiTexture *m_pkPrev, *m_pkNext;
  void* spStream;
  BSGraphics::Texture* pRendererTexture;
  unsigned char DesiredDegradeLevel;
};

extern void BSTIntrusiveRBTree_Remove(void *);

namespace BSTextureStreamer {
class LocalHeap {
public:
  void *Allocate(unsigned);
};
struct TextureRequest {
  struct {
    char header[12];
    unsigned char ucDataFileIndex, ucMipCount;
    unsigned short usChunkOffset;
    char chunkData[0x70];
  } Desc;
  unsigned uiUncompressedSizesA[4];
  size_t uiParentAndBlack;
  TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
  void *Handle;
  NiTexture *spTexture;
  BSFixedString Name;
  volatile unsigned *puiUserTag;
  void *pInputBuffer;
  unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
  volatile unsigned uiIoTag;
  unsigned uiIoTagValue;
  unsigned short usFirstDesiredChunk, usLastDesiredChunk;
  unsigned eType;
  bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal, bDegradeInProgress;
};
struct TextureModifyBatch {
  void *batch;
  TextureRequest *pHead;
  TextureRequest **ppTail;
};
struct ReadDescriptor {
  unsigned *sizes;
  void *buffer;
  unsigned short mipCount, dataFileIndex, firstChunk, lastChunk;
};
extern TextureRequest *BSTIntrusiveRBTree_Iterate(TextureRequest *);
class Manager {
  char queueAndThreadState[0x98d90];
  TextureRequest *pRootRequest;
  TextureRequest *pLowestRequest;
  void Unlink(TextureRequest *request) {
    if (request == pLowestRequest)
      pLowestRequest = BSTIntrusiveRBTree_Iterate(request);
    BSTIntrusiveRBTree_Remove(request);
  }

public:
  static unsigned CalculateTotalSrcSize(TextureRequest *);
  void ReleaseRequest(TextureRequest *&);
  BSResource::ErrorCode LoadChunks(TextureRequest *);
  void StartStreamingChunks(TextureRequest *);
  void Schedule(TextureRequest*);
  void HandleModifyRequest(TextureModifyBatch&, TextureModifyBatch&, LocalHeap&, TextureRequest*) throw();
};

struct BSShaderResourceManager {
  struct Methods {
    void* resourceMethods[38];
    bool (*UpdateStreamingTextureToDesiredMipLevel)(BSShaderResourceManager*, NiTexture*, unsigned&, const void*, ReadDescriptor&);
    void (*FinishStreamingTextureUpgade)(BSShaderResourceManager*, NiTexture*);
  }* methods;
};
extern BSShaderResourceManager* IRendererResourceManager_pInstance;
inline void Append(TextureModifyBatch& batch, TextureRequest* req) {
  *batch.ppTail = req;
  batch.ppTail = &req->pNext;
  *batch.ppTail = 0;
}

// src: PC_PDB_2019 0x141cb7100
void Manager::HandleModifyRequest(TextureModifyBatch& arWaitQueue, TextureModifyBatch& arRescheduleQueue,
                                  LocalHeap& arHeap, TextureRequest* apReq) throw()
{
  TextureRequest* request = apReq;
  unsigned uioldLevel = 0;
  Unlink(request);
  NiTexture* texture = request->spTexture;
  if (texture->spStream) {
    BSGraphics::Texture* old = texture->pRendererTexture;
    if (old) {
      unsigned oldLevel = old->degradeLevel;
      unsigned desired = texture->DesiredDegradeLevel;
      if (desired < oldLevel) {
        BSGraphics::Texture* pnewbsgtex = 0;
        bool upgraded = BSGraphics_gRenderer.TextureUpgrade(old, desired, (texture->uiFlags >> 7) & 1, pnewbsgtex);
        texture->uiFlags &= ~0x80;
        if (pnewbsgtex != old) {
          texture->pRendererTexture = pnewbsgtex;
          BSGraphics_gRenderer.DecRef(old);
        }
        if (upgraded) {
          request->eType = 3;
          Schedule(request);
          return;
        }
      } else if (desired > oldLevel) {
        BSGraphics::Texture* degraded = BSGraphics_gRenderer.TextureDegrade(old, desired, false);
        if (degraded != old) {
          texture->pRendererTexture = degraded;
          BSGraphics_gRenderer.DecRef(old);
        }
      }
    }
    texture->uiFlags &= ~0x10;
    ReleaseRequest(apReq);
    return;
  }
  MemoryContext context;
  ReadDescriptor readDesc;
  readDesc.sizes = request->uiUncompressedSizesA;
  readDesc.buffer = 0;
  bool read = IRendererResourceManager_pInstance->methods->UpdateStreamingTextureToDesiredMipLevel(IRendererResourceManager_pInstance, request->spTexture, uioldLevel,
      reinterpret_cast<const char*>(&request->Desc) + request->Desc.usChunkOffset, readDesc);
  NiTexture* current = request->spTexture;
  if (uioldLevel > current->DesiredDegradeLevel) {
    if (read) {
      request->Desc.ucMipCount = static_cast<unsigned char>(readDesc.mipCount);
      request->Desc.ucDataFileIndex = static_cast<unsigned char>(readDesc.dataFileIndex);
      request->usFirstDesiredChunk = readDesc.firstChunk;
      request->usLastDesiredChunk = readDesc.lastChunk;
      if (CalculateTotalSrcSize(request)) {
        if (request->uiTotalLoadSize < 0x1ffffc0) {
          request->pInputBuffer = arHeap.Allocate(request->uiTotalLoadSize);
          if (request->pInputBuffer) {
            StartStreamingChunks(request);
            Append(arWaitQueue, request);
          } else {
            request->eType = 3;
            Schedule(request);
          }
        } else {
          LoadChunks(request);
          current = request->spTexture;
          goto finish;
        }
      }
      return;
    }
    current->uiFlags &= ~0x10;
    goto release;
  } else if (uioldLevel < current->DesiredDegradeLevel) {
    if (read)
      goto release;
    if (request->puiUserTag) {
      *request->puiUserTag += request->bNeedTagSignal;
      request->bNeedTagSignal = false;
      request = apReq;
      request->bDegradeInProgress = true;
    }
    Append(arRescheduleQueue, request);
    return;
  }
finish:
  IRendererResourceManager_pInstance->methods->FinishStreamingTextureUpgade(IRendererResourceManager_pInstance, current);
release:
  ReleaseRequest(apReq);
}
}
}   // namespace f4m_141cb7100

// @f4 0x141cb7520
// BSTextureStreamer::zlibStreamDetail::Inflate   bstexturestreamer.cpp:343
namespace f4m_141cb7530 {
unsigned int inflate_f(void* lock, unsigned int mode);

struct Object_141cb7530 {
    void* unk00;    // 00
    void* unk08;    // 08
    char lock[8];   // 10
};

// src: reasoned; true when inflate_f on the +0x10 lock (mode 2) returns 0 or 1. Name unknown.
bool BSTextureStreamer_zlibStreamDetail_Inflate(Object_141cb7530* object)
{
    return inflate_f(object->lock, 2) < 2;
}
}   // namespace f4m_141cb7530

// @f4 0x141cb7540
// BSTSingletonSDM<BSTextureStreamer::Manager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141cb7550 {
extern unsigned char DAT_145fff160[];
extern void* DAT_145fff158;
void* BSTextureStreamer_Manager_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_145fff158 == 0)
    {
        DAT_145fff158 = BSTextureStreamer_Manager_ctor(DAT_145fff160);
    }
}
}   // namespace f4m_141cb7550

// @f4 0x141cb7570
// BSTSingletonSDMBase<BSTSDMTraits<BSTextureStreamer::Manager,BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager> > >::InitSDM   bstsingleton.h:101
namespace f4m_141cb7580 {
extern unsigned char DAT_145fff160[];
extern void* DAT_145fff158;
void* BSTextureStreamer_Manager_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145fff158 == 0)
    {
        DAT_145fff158 = BSTextureStreamer_Manager_ctor(DAT_145fff160);
    }
}
}   // namespace f4m_141cb7580

// @f4 0x141cb75b0
// BSTextureStreamer::zlibStreamDetail::InitStream   bstexturestreamer.cpp:303
namespace f4m_141cb75c0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern __declspec(thread) unsigned int etMemContextS;
extern char DAT_142c57bb0[];
unsigned int inflateInit(void*, void*, unsigned int);

unsigned char BSTextureStreamer_zlibStreamDetail_InitStream(Object* apThis)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x2a;
	unsigned int r0 = inflateInit(&apThis->k10, DAT_142c57bb0, 0x58);
	etMemContextS = v0;
	return !(unsigned int)r0;
}
}   // namespace f4m_141cb75c0

// @f4 0x141cb7620
// BSTextureStreamer::zlibStreamDetail::InputAvailable   bstexturestreamer.cpp:287
namespace f4m_141cb7630 {
struct Object_141cb7630
{
    bool BSTextureStreamer_zlibStreamDetail_InputAvailable() const;

    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Compares the field with zero.
bool Object_141cb7630::BSTextureStreamer_zlibStreamDetail_InputAvailable() const
{
    return value != 0;
}
}   // namespace f4m_141cb7630

// @f4 0x141cb7630
// BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned __int64,BSTextureStreamer::LocalHeap::FreeBlockAccess>::Insert   bstintrusiverbtree.h:94
namespace f4m_141cb7640 {
namespace BSTextureStreamer {
struct LocalHeap {
    struct Block {
        uint64_t uiSizeAndFlags;
        void* pMem;
    };
    struct FreeBlock : Block {
        FreeBlock* pLeft;
        FreeBlock* pRight;
        FreeBlock** ppRoot;
        FreeBlock* pLeftSibling;
        FreeBlock* pRightSibling;
        uint64_t uiParentAndBlack;
    };
    struct FreeBlockAccess {
        static uint64_t GetKey(const FreeBlock* n) {
            return n->uiSizeAndFlags & 0x3FFFFFFFFFFFFFFFULL;
        }
    };
};
}  // namespace BSTextureStreamer

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree : public Access {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};


// src: PC_PDB_2019 0x141cb7640
template <>
void BSTIntrusiveRBTree<
    BSTextureStreamer::LocalHeap::FreeBlock,
    uint64_t,
    BSTextureStreamer::LocalHeap::FreeBlockAccess>::Insert(
    BSTextureStreamer::LocalHeap::FreeBlock*& arpTreeRoot,
    BSTextureStreamer::LocalHeap::FreeBlock* apInsertNode,
    BSTextureStreamer::LocalHeap::FreeBlock*& arpCurrent) {
    typedef BSTextureStreamer::LocalHeap::FreeBlock Node;
    typedef BSTextureStreamer::LocalHeap::FreeBlockAccess Access;
    if (!arpTreeRoot) {
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->uiParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Node* pparent;
    Node* pcurrent = arpTreeRoot;
    uint64_t insertKey = Access::GetKey(apInsertNode);
    bool found = false;
    do {        uint64_t curKey = Access::GetKey(pcurrent);

        pparent = pcurrent;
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
        Node* cur = apInsertNode;
        Node* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->uiParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Access::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if ((~par->uiParentAndBlack & 1) != 0) {
            for (;;) {
                Node* grandParent = reinterpret_cast<Node*>(par->uiParentAndBlack & ~static_cast<uintptr_t>(1));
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
}   // namespace f4m_141cb7640

// @f4 0x141cb7770
// BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int64,BSTextureStreamer::TextureRequestAccess>::Insert   bstintrusiverbtree.h:94
namespace f4m_141cb7780 {
// src: PC_PDB_2019 0x141cb7780

namespace BSTextureStreamer
{
    enum TextureRequestType
    {
        kTextureRequestTypeNone = 0
    };

    struct TextureRequest
    {
        unsigned __int64 Desc[16];
        unsigned int uiUncompressedSizesA[4];
        unsigned __int64 uiParentAndBlack;
        TextureRequest* pLeft;
        TextureRequest* pRight;
        TextureRequest** ppRoot;
        TextureRequest* pNext;
        TextureRequest* pAuxBatchLink;
        void* Handle;
        NiPointer<NiTexture> spTexture;
        BSFixedString Name;
        volatile unsigned int* puiUserTag;
        void* pInputBuffer;
        unsigned int uiMinLODOrSlice;
        unsigned int uiPriority;
        unsigned int uiReqID;
        unsigned int uiTotalLoadSize;
        volatile unsigned int uiIoTag;
        unsigned int uiIoTagValue;
        unsigned short usFirstDesiredChunk;
        unsigned short usLastDesiredChunk;
        TextureRequestType eType;
        bool bForceSRGB;
        bool bAllowDegrade;
        bool bEscalated;
        bool bQueueAllocated;
        bool bNeedTagSignal;
        bool bDegradeInProgress;
    };

    struct TextureRequestAccess
    {
        static unsigned __int64 QKey(const TextureRequest* apReq)
        {
            return ((static_cast<unsigned __int64>(apReq->eType) << 28 | apReq->uiPriority) << 32) | apReq->uiReqID;
        }
    };
}

template <class T0, class TA, class TB>
class BSTIntrusiveRBTree : public TB
{
public:
    struct LeftRight;
    struct RightLeft;

private:
    // Q14: out-of-line callee in the same header does not escape &pparent or &pcurrent
    template <class TDir>
    __declspec(noalias) static bool ResolveInsertUpwards(T0*& arpTreeRoot, T0*& arpCurrent, T0*& arpParent, T0* apGrandParent);

public:
    // src: PC_PDB_2019 0x141cb7780
    static void Insert(T0*& arpTreeRoot, T0* apInsertNode, T0*& arpCurrent)
    {
        if (arpTreeRoot == nullptr)
        {
            apInsertNode->pLeft = nullptr;
            apInsertNode->pRight = nullptr;
            apInsertNode->uiParentAndBlack = 1;
            apInsertNode->ppRoot = &arpTreeRoot;
            arpTreeRoot = apInsertNode;
            arpCurrent = apInsertNode;
        }
        else
        {
            T0* pparent = nullptr;
            T0* pcurrent = arpTreeRoot;
            TA insertKey = TB::QKey(apInsertNode);
            bool found = false;
            do
            {
                pparent = pcurrent;
                TA nodeKey = TB::QKey(pcurrent);
                if (insertKey < nodeKey)
                    pcurrent = pcurrent->pLeft;
                else if (insertKey > nodeKey)
                    pcurrent = pcurrent->pRight;
                else
                {
                    arpCurrent = pcurrent;
                    found = true;
                }
            } while (pcurrent && !found);

            if (!found)
            {
                pcurrent = apInsertNode;
                pcurrent->pLeft = nullptr;
                pcurrent->pRight = nullptr;
                pcurrent->uiParentAndBlack = reinterpret_cast<unsigned __int64>(pparent) & ~1ULL;
                pcurrent->ppRoot = &arpTreeRoot;
                TA parentKey = TB::QKey(pparent);
                // Q14: keeps parentKey distinct across the comparison so insertKey/found match the original register assignment
                std::atomic_signal_fence(std::memory_order_seq_cst);
                if (insertKey < parentKey)
                    pparent->pLeft = apInsertNode;
                else
                    pparent->pRight = apInsertNode;

                bool isRed = !(pparent->uiParentAndBlack & 1);
                if (isRed)
                {
                    while (true)
                    {
                        T0* pgrandparent = reinterpret_cast<T0*>(pparent->uiParentAndBlack & ~1ULL);
                        bool done = (pparent == pgrandparent->pLeft)
                            ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, pcurrent, pparent, pgrandparent)
                            : ResolveInsertUpwards<RightLeft>(arpTreeRoot, pcurrent, pparent, pgrandparent);
                        if (done)
                            break;
                    }
                }
                arpCurrent = apInsertNode;
            }
        }
    }
};

// src: PC_PDB_2019 0x141cb7780
template void BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest, unsigned __int64, BSTextureStreamer::TextureRequestAccess>::Insert(
    BSTextureStreamer::TextureRequest*& arpTreeRoot,
    BSTextureStreamer::TextureRequest* apInsertNode,
    BSTextureStreamer::TextureRequest*& arpCurrent);
}   // namespace f4m_141cb7780

// @f4 0x141cb7920
// BSTextureStreamer::LocalHeap::InsertFreeBlock   bstexturestreamer.cpp:756
namespace f4m_141cb7930 {
uint64_t BSTIntrusiveRBTree_Insert(uint64_t, uint64_t, uint64_t);

uint64_t BSTextureStreamer_LocalHeap_InsertFreeBlock(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    BSTIntrusiveRBTree_Insert((arg1 + 8), arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value3 = outputValue1;
    if (!(value3 != arg2)) {
        *reinterpret_cast<uint64_t*>(arg2 + 0x30) = arg2;
        *reinterpret_cast<uint64_t*>(arg2 + 0x28) = arg2;
        *reinterpret_cast<uint64_t*>(arg2) = (*reinterpret_cast<const uint64_t*>(arg2) | 0x4000000000000000ULL);
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + 1);
        return 0x4000000000000000ULL;
    }
    *reinterpret_cast<uint64_t*>(arg2 + 0x30) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x28);
    *reinterpret_cast<uint64_t*>(arg2 + 0x28) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value3 + 0x28);
    *reinterpret_cast<uint64_t*>(value7 + 0x30) = arg2;
    *reinterpret_cast<uint64_t*>(value3 + 0x28) = arg2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + 1);
    return value7;
}
}   // namespace f4m_141cb7930

// @f4 0x141cb7b70
// BSTSingletonSDM<BSTextureStreamer::Manager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141cb7b80 {
// BSTextureStreamer::Manager: the singleton object (destroyed through its virtual destructor).
class BSTextureStreamer_Manager {
public:
    virtual ~BSTextureStreamer_Manager();
};

extern BSTextureStreamer_Manager* g_145fff158;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTextureStreamer::Manager,BSTSingletonSDMOpStaticBuffer>
struct BSTextureStreamer_ManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTextureStreamer_ManagerSDM::KillSDM()
{
    if (g_145fff158) {
        g_145fff158->~BSTextureStreamer_Manager();
        g_145fff158 = nullptr;
    }
}
}   // namespace f4m_141cb7b80

// @f4 0x141cb7ba0
// BSTSingletonSDMBase<BSTSDMTraits<BSTextureStreamer::Manager,BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager> > >::KillSDM   bstsingleton.h:128
namespace f4m_141cb7bb0 {
// BSTextureStreamer::Manager: the singleton object (destroyed through its virtual destructor).
class BSTextureStreamer_Manager {
public:
    virtual ~BSTextureStreamer_Manager();
};

extern BSTextureStreamer_Manager* g_145fff158;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTextureStreamer::Manager,BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager>>>
struct BSTextureStreamer_ManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTextureStreamer_ManagerSDMBase::KillSDM()
{
    if (g_145fff158) {
        g_145fff158->~BSTextureStreamer_Manager();
        g_145fff158 = nullptr;
    }
}
}   // namespace f4m_141cb7bb0

// @f4 0x141cb7bd0
// BSTextureStreamer::Manager::LoadChunks   bstexturestreamer.cpp:1733
namespace f4m_141cb7be0 {
struct Request_141cb7be0
{
    uint8_t  unk000[0x0C];
    uint8_t  unk00C;
    uint8_t  unk00D;
    uint8_t  unk00E[0x72];
    uint64_t unk080;      // 0x80, passed by address
    uint8_t  unk088[0x40];
    void*    unk0C8;
    uint8_t  unk0D0[0x18];
    uint32_t unk0E8;
    uint8_t  unk0EC[0x14];
    uint16_t unk100;
    uint16_t unk102;
    uint32_t unk104;
};

struct Handler_141cb7be0;
void BSTextureStreamer_Manager_LoadChunks(Handler_141cb7be0* handler, void* unk0C8, Request_141cb7be0* request, uint64_t* unk080,
                   uint32_t unk00D, uint32_t unk00C, uint32_t unk100, uint32_t unk102, bool unk104IsOne,
                   uint32_t unk0E8);

// Unpacks the request's fields and forwards them to the handler's worker function.
void BSTextureStreamer_Manager_LoadChunks_2(Handler_141cb7be0* handler, Request_141cb7be0* request)
{
    BSTextureStreamer_Manager_LoadChunks(handler, request->unk0C8, request, &request->unk080, request->unk00D, request->unk00C,
                  request->unk100, request->unk102, request->unk104 == 1, request->unk0E8);
}
}   // namespace f4m_141cb7be0

// @f4 0x141cb8030
// BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>::MoveToNode   bstbtreefile.h:2088
namespace f4m_141cb8040 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void BSBTreeFile_PGFSEDL_MoveToNode(void* dest, uint32_t destIndex, const void* src, uint32_t srcIndex, uint32_t count)
{
    if (count != 0) {
        memcpy_s(static_cast<uint8_t*>(dest) + (static_cast<uint64_t>(destIndex) << 7),
                 count << 7,
                 static_cast<const uint8_t*>(src) + (static_cast<uint64_t>(srcIndex) << 7),
                 count << 7);
    }
}
}   // namespace f4m_141cb8040

// @f4 0x141cb8080
// BSBTreeFile::BPTree<BSTextureStreamer::Pager,BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>,16>::NewPage   bstbtreefile.h:1619
namespace f4m_141cb8090 {
uint64_t BSBTreeFile_MemoryPager_AllocatePage(uint64_t, uint64_t);

uint64_t BSBTreeFile_BPTree_NewPage(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult1 = BSBTreeFile_MemoryPager_AllocatePage(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg2) = value4;
    return callResult1;
}
}   // namespace f4m_141cb8090

// @f4 0x141cb80b0
// BSBTreeFile::BPTree<BSTextureStreamer::Pager,BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>,16>::NewRoot   bstbtreefile.h:1633
namespace f4m_141cb80c0 {
struct Object;
struct Local20;
struct Local8;
struct Arg1;
struct Type4_8;

struct Object
{
	unsigned __int64 u0;
	Type4_8* p8;
	char pad10[0xc];
	unsigned int u1c;
};

struct Local20
{
	unsigned __int64 u0;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Type4_8
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x984];
	unsigned __int64 u990;
	unsigned __int64 u998;
	char pad9a0[0x65c];
	unsigned int uffc;
};

unsigned char BSBTreeFile_MemoryPager_AllocatePage(unsigned __int64, void*, void*);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void BSBTreeFile_BPTree_NewRoot(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Local8 kLocal8;
	Local20 kLocal20;
	unsigned __int64 v0 = apThis->u0;
	kLocal20.u0 = 0;
	kLocal8.u0 = 0;
	unsigned char r0 = BSBTreeFile_MemoryPager_AllocatePage(v0, &kLocal8, &kLocal20);
	if ((unsigned char)r0)
	{
	memcpy_s((void*)kLocal8.u0, 0x1000, apThis->p8, 0x1000);
	Type4_8* v1 = apThis->p8;
	unsigned __int64 v2 = kLocal20.u0;
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->u4 = apArg1->u4;
	unsigned int v3 = apArg1->u8;
	v1->u8 = v3;
	}
	v1->u990 = v2;
	v1->u998 = auiArg2;
	v1->uffc = 1;
	++apThis->u1c;
	}
}
}   // namespace f4m_141cb80c0

// @f4 0x141cb8150
// BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest,64,0>::Next   bstlocklessqueue.h:289
namespace f4m_141cb8160 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_141cb8160 {
    void* slots[64];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_141cb8160(RingQueue_141cb8160* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x3f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x3f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_141cb8160

// @f4 0x141cb8200
// BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureRequest,4096,0>::Next   bstlocklessqueue.h:289
namespace f4m_141cb8210 {
struct LockFreeQueue_141cb8210 {
    void* items[0x1000];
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
void* LockFreeQueue_141cb8210::BSTLocklessQueue_PtrMultiProdCons_Next() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0xfff];
            items[head & 0xfff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0xfff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0xfff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_141cb8210

// @f4 0x141cb82c0
// BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::OnClearRegistry   bstextureindex.h:206
namespace f4m_141cb82d0 {
class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
  unsigned uiWriterThread;
  volatile unsigned uiLockCount;
};

class BSAutoWriteLock {
public:
  explicit BSAutoWriteLock(BSReadWriteLock *apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
  ~BSAutoWriteLock() throw() {
    if (pLock)
      pLock->UnlockWrite();
  }
  BSReadWriteLock *pLock;
};

namespace BSResource {
class Stream {
public:
  virtual ~Stream() throw();
  unsigned uiTotalSize;
  long uiFlags;
  void DecRef() throw() {
    long current = uiFlags;
    long expected, updated;
    do {
      expected = current;
      updated = current - 0x1000;
      current = _InterlockedCompareExchange(&uiFlags, updated, expected);
    } while (current != expected);
    if ((updated & 0xfffff000) == 0)
      delete this;
  }
};
struct ID {
  unsigned uiFile, uiExt, uiDir;
};
}

template <class T> class BSTSmartPointer {
public:
  T *ptr;
  ~BSTSmartPointer() throw() {
    if (ptr)
      ptr->DecRef();
  }
};

template <class T> struct BSTArray {
  T *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
  static __forceinline void DestructItems(T *apItems, unsigned auiCount) throw() {
    for (unsigned i = 0; i < auiCount; ++i)
      apItems[i].~T();
  }
  __forceinline void clear() throw() {
    if (data) {
      DestructItems(data, size);
      size = 0;
    }
  }
};

extern unsigned int BSTSmallIndexScatterTableUtil_uiInvalidTableA[];
class BSTSmallIndexScatterTableUtil {
public:
  static void InitializeToUnoccupied(unsigned int *apTableA, unsigned int auiSize) throw();
};
struct BSTSmallIndexScatterTable {
  void *pAccess;
  unsigned int *pTableA;
  unsigned int uiSize;
  unsigned int uiMask;
  unsigned int uiAvail;
  unsigned int uiLastFree;
  void Clear() throw() {
    if (pTableA != BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
      BSTSmallIndexScatterTableUtil::InitializeToUnoccupied(pTableA, uiSize);
      uiAvail = uiSize;
      uiLastFree = uiSize - 1;
    }
  }
};

struct PageRef {
  void *pPage;
  void *pID;
  PageRef() : pPage(0), pID(0) {}
  void Release() { pID = 0; }
};
struct Cursor {
  PageRef LevelA[16];
  unsigned PosA[16];
  unsigned uiDepth;
  ~Cursor() {
    if (uiDepth) {
      unsigned i = uiDepth - 1;
      do {
        LevelA[i].Release();
        PosA[i] = 0;
      } while (i-- != 0);
    }
  }
};
struct NOOPFunctor {};
struct BPTree {
  void *pPager;
  PageRef Root;
  unsigned uiCount, uiHeight;
};
extern void BSBTreeFile_BPTree_CursorClearEach(BPTree *self, Cursor &arCursor, NOOPFunctor &arFunctor) throw();

namespace BSTextureStreamer {
class Pager;
}
namespace BSGraphics {
struct TextureHeader;
}
namespace BSTextureIndex {
template <class P, class H> class Index {
public:
  BSTSmallIndexScatterTable NameTable;
  BSTArray<BSTSmartPointer<BSResource::Stream> > DataFileA;
  BSResource::ID DataFileNameIDA[256];
  BPTree Tr;
  BSReadWriteLock RWLock;
  void OnClearRegistry();
};
}

// src: PC_PDB_2019 0x141cb82d0
template <>
void BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::OnClearRegistry() {
  BSAutoWriteLock lock(&RWLock);
  {
    Cursor cursor = { {}, {}, 0 };
    NOOPFunctor functor;
    BSBTreeFile_BPTree_CursorClearEach(&Tr, cursor, functor);
  }
  DataFileA.clear();
  NameTable.Clear();
}
}   // namespace f4m_141cb82d0

// @f4 0x141cb8470
// BSTextureStreamer::Manager::PostLoadChunks   bstexturestreamer.cpp:1878
namespace f4m_141cb8480 {
extern "C" void* DAT_1458d0800;
extern "C" void BSResource_EntryDB_DemandUserCreate_2(void* a, void* b, void* c, uint32_t d);
extern "C" void BSResource_EntryDB_Cancel(void* a, void* b, void* c, uint32_t d);

extern "C" void BSTextureStreamer_Manager_PostLoadChunks(void* rcx, void* rdx, void* r8, uint32_t r9)
{
    void* p = DAT_1458d0800;
    if (r9 == 0) {
        void* local_r8 = r8;
        BSResource_EntryDB_DemandUserCreate_2(p, rdx, &local_r8, r9);
        return;
    }
    BSResource_EntryDB_Cancel(p, rdx, r8, r9);
}
}   // namespace f4m_141cb8480

// @f4 0x141cb84c0
// BSTextureStreamer::Manager::ProcessEvent   bstexturestreamer.cpp:1562
namespace f4m_141cb84d0 {
struct ResourceRepository;
struct CriticalSection;
struct PendingResources;

void BSReadWriteLock_LockForWrite(CriticalSection* lock);
void BSReadWriteLock_UnlockWrite(CriticalSection* lock);
void BSTextureIndex_Index_OnClearRegistry(PendingResources* resources);

struct ResourceLockScope
{
    CriticalSection* lock;

    void Enter(CriticalSection* section)
    {
        lock = section;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

int BSTextureStreamer_Manager_ProcessEvent(ResourceRepository* repository)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(repository);
    const size_t lockOffset = 0x98d50;
    const size_t pendingResourcesOffset = 0x98d60;
    ResourceLockScope scope;
    scope.Enter(reinterpret_cast<CriticalSection*>(base + lockOffset));
    BSTextureIndex_Index_OnClearRegistry(reinterpret_cast<PendingResources*>(base + pendingResourcesOffset));
    scope.Leave();
    return 0;
}
}   // namespace f4m_141cb84d0

// @f4 0x141cb8510
// BSTextureStreamer::Manager::ProcessEvent   bstexturestreamer.cpp:1501
namespace f4m_141cb8520 {
struct ResourceKey
{
    uint32_t directory;
    uint32_t type;
    uint32_t name;
};

struct ResourceEvent
{
    void* source;
    const ResourceKey* key;
};

struct ResourceLock
{
    uint32_t ownerThread;
    uint32_t depth;
};

struct ResourceTable
{
    uint8_t tableState[0x20];
    void* entries;
};

extern uint32_t DAT_145fff12c;
extern uint32_t DAT_145fff13c;
extern uint32_t DAT_145fff14c;

void BSReadWriteLock_LockForWrite(ResourceLock* lock);
void BSReadWriteLock_UnlockWrite(ResourceLock* lock);
void BSTScatterTableBase_SetAtIfNotPresentImpl_2(ResourceTable* table, const ResourceKey* key, const ResourceKey* value);

struct LockScope
{
    ResourceLock* lock;

    void Enter(ResourceLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

struct ResourceEventSink
{
    uint8_t cacheStorage[0x98d60];
    ResourceLock resourceLock;
    uint8_t synchronizedState[0xc70];
    ResourceTable resourceTable;

    uint32_t BSTextureStreamer_Manager_ProcessEvent_2(const ResourceEvent& event);
};

uint32_t ResourceEventSink::BSTextureStreamer_Manager_ProcessEvent_2(const ResourceEvent& event)
{
    uint32_t type = event.key->type;
    if (type == DAT_145fff12c || type == DAT_145fff13c || type == DAT_145fff14c)
    {
        LockScope scope;
        scope.Enter(&resourceLock);
        const ResourceKey* key = event.key;
        BSTScatterTableBase_SetAtIfNotPresentImpl_2(&resourceTable, key, key);
        scope.Leave();
    }
    return 0;
}
}   // namespace f4m_141cb8520

// @f4 0x141cb8fe0
// BSTextureStreamer::Manager::ReleaseBatch   bstexturestreamer.cpp:2482
namespace f4m_141cb8ff0 {
struct Flags
{
    uint8_t pad[0x18];
    uint32_t flags;             // 0x18
};

struct Node
{
    uint8_t pad0[0xb0];
    Node* next;                 // 0xb0
    uint8_t pad1[0xc8 - 0xb8];
    Flags* data;                // 0xc8
};

struct List
{
    virtual void v0();
    virtual void v1();
    virtual void Finish();      // 0x10
    Node* head;                 // 0x8
    Node** tail;                // 0x10
};

struct Processor;

void BSTextureStreamer_Manager_ReleaseRequest(Processor* self, Node** node);

static void ProcessAll(Processor* self, List* list)
{
    Node* node = list->head;
    list->tail = &list->head;
    list->head = 0;
    while (node)
    {
        Node* next = node->next;
        node->data->flags &= ~0x10u;
        BSTextureStreamer_Manager_ReleaseRequest(self, &node);
        node = next;
    }
}

void BSTextureStreamer_Manager_ReleaseBatch(Processor* self, List* list)
{
    ProcessAll(self, list);
    list->Finish();
}
}   // namespace f4m_141cb8ff0

// @f4 0x141cb9060
// BSTextureStreamer::Manager::ReleaseRequest   bstexturestreamer.cpp:1155
namespace f4m_141cb9070 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

struct StatCounter {
    volatile int count;
};

extern "C" void* BSResource_RHandleType_op_assign(void*, void*);
extern "C" __int64 BSFixedString_ctor_2(__int64);
extern "C" void BSFixedString_op_assign_2(__int64, __int64);
extern "C" void BSFixedString_dtor(__int64);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(__int64, __int64);

void BSTextureStreamer_Manager_ReleaseRequest(__int64 self, uint8_t** apReq)
{
    uint8_t* req = *apReq;
    StatCounter* stat = (StatCounter*)(*(void**)(req + 0xd8));
    if (stat != 0) {
        int value = stat->count;
        req = *apReq;
        ((StatCounter*)(*(void**)(req + 0xd8)))->count = *(uint8_t*)(req + 0x10c) + value;
    }

    req = *apReq;
    __int64 zero = (unsigned int)0;
    void* obj = *(void**)(req + 0xc8);
    if (obj != 0) {
        *(void**)(req + 0xc8) = (void*)(uintptr_t)zero;
        long n = _InterlockedDecrement((long*)((uint8_t*)obj + 8));
        if (n == 0) {
            ((vc0*)obj)->s1();
        }
    }

    req = *apReq;
    BSResource_RHandleType_op_assign((void*)(req + 0xc0), (void*)0);

    req = *apReq;
    __int64 temp;
    __int64* pTemp = &temp;
    *(uint64_t*)(req + 0xb0) = (uint64_t)zero;
    __int64 str = BSFixedString_ctor_2((__int64)pTemp);
    req = *apReq;
    BSFixedString_op_assign_2((__int64)(req + 0xd0), str);
    BSFixedString_dtor((__int64)pTemp);

    req = *apReq;
    *(uint64_t*)(req + 0xe0) = (uint64_t)zero;
    req = *apReq;
    *(uint64_t*)(req + 0xd8) = (uint64_t)zero;
    req = *apReq;
    *(uint8_t*)(req + 0x10a) = (uint8_t)zero;
    req = *apReq;
    *(uint8_t*)(req + 0x10c) = 1;
    req = *apReq;
    *(uint8_t*)(req + 0x10d) = (uint8_t)zero;

    req = *apReq;
    if (*(uint8_t*)(req + 0x10b) != (uint8_t)zero) {
        BSTLocklessQueue_PtrMultiProdCons_Add(self + 0x90280, (__int64)req);
    }

    *apReq = (uint8_t*)(uintptr_t)zero;
}
}   // namespace f4m_141cb9070

// @f4 0x141cb9160
// BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned __int64,BSTextureStreamer::LocalHeap::FreeBlockAccess>::Remove   bstintrusiverbtree.h:204
namespace f4m_141cb9170 {
struct TaggedRBNode_141cb9170 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_141cb9170* left;
    TaggedRBNode_141cb9170* right;
    TaggedRBNode_141cb9170** rootPtr;
    uint64_t entryField2;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode_141cb9170* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141cb9170*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141cb9170* p) {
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

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TaggedRBNode_141cb9170** rootPtr, TaggedRBNode_141cb9170*& x, TaggedRBNode_141cb9170*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_3(TaggedRBNode_141cb9170** rootPtr, TaggedRBNode_141cb9170*& x, TaggedRBNode_141cb9170*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_141cb9170(TaggedRBNode_141cb9170* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_141cb9170** rootPtr = node->rootPtr;
    TaggedRBNode_141cb9170* x;
    TaggedRBNode_141cb9170* xParent;
    TaggedRBNode_141cb9170* y = node;
    TaggedRBNode_141cb9170* cx;
    TaggedRBNode_141cb9170* cp;

    TaggedRBNode_141cb9170* left = node->left;
    TaggedRBNode_141cb9170* right = 0;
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
        TaggedRBNode_141cb9170* nodeParent = node->GetParent();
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
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_2(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_3(rootPtr, x, xParent);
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
}   // namespace f4m_141cb9170

// @f4 0x141cb9300
// BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int64,BSTextureStreamer::TextureRequestAccess>::Remove   bstintrusiverbtree.h:204
namespace f4m_141cb9310 {
struct _141cb9310_Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove(_141cb9310_Node** root, _141cb9310_Node** fixNode, _141cb9310_Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_4(_141cb9310_Node** root, _141cb9310_Node** fixNode, _141cb9310_Node** fixParent);

struct _141cb9310_Node {
    uint8_t pad_0[0x90];
    uintptr_t parentColor;
    _141cb9310_Node* left;
    _141cb9310_Node* right;
    _141cb9310_Node** root;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode_141cb9310(_141cb9310_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _141cb9310_Node** rootPtr = z->root;
    _141cb9310_Node* leftNode = z->left;
    _141cb9310_Node* y = z;
    _141cb9310_Node* fixNode;
    _141cb9310_Node* fixParent;
    _141cb9310_Node* fn;
    _141cb9310_Node* fp;
    _141cb9310_Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (_141cb9310_Node*)(z->parentColor & ~(uintptr_t)1);
        fixParent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            fixParent = fp;
        } else {
            fp = (_141cb9310_Node*)(y->parentColor & ~(uintptr_t)1);
            fixParent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        _141cb9310_Node* zParent = (_141cb9310_Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? BSTIntrusiveRBTree_RebalanceAfterRemove(rootPtr, &fixNode, &fixParent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_4(rootPtr, &fixNode, &fixParent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = fixParent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace f4m_141cb9310

// @f4 0x141cb9500
// BSBTreeFile::PageBasics<BSResource::ID,4096>::RemoveAt   bstbtreefile.h:621
namespace f4m_141cb9510 {
struct Object;

struct Object
{
	char pad00[0xffc];
	unsigned int uffc;
};

unsigned __int64 BSBTreeFile_PageBasics_ShiftLeft(Object*, unsigned int, unsigned int);

void BSBTreeFile_PageBasics_RemoveAt(Object* apThis, unsigned int auiArg1)
{
	unsigned int v0 = apThis->uffc - 1;
	unsigned __int64 r0 = BSBTreeFile_PageBasics_ShiftLeft(apThis, (unsigned int)auiArg1 - 1, v0);
	unsigned __int64 v1 = r0;
	apThis->uffc = v0;
}
}   // namespace f4m_141cb9510

// @f4 0x141cb9530
// BSTextureStreamer::LocalHeap::RemoveFreeBlock   bstexturestreamer.cpp:779
namespace f4m_141cb9540 {
struct TaggedRBNode_141cb9170 {
    uint64_t flags;
    uint64_t unk08;
    TaggedRBNode_141cb9170* left;
    TaggedRBNode_141cb9170* right;
    TaggedRBNode_141cb9170** rootPtr;
    TaggedRBNode_141cb9170* prev;
    TaggedRBNode_141cb9170* next;
    uintptr_t parentColor;
};

struct TaggedRBTree_141cb9540 {
    uint64_t unk00;
    TaggedRBNode_141cb9170* root;
    int32_t count;
};

void UnlinkTaggedRBNode_141cb9170(TaggedRBNode_141cb9170* node);

void remove_node_141cb9540(TaggedRBTree_141cb9540* tree, TaggedRBNode_141cb9170* node) {
    if (node->flags & 0x4000000000000000ULL) {
        TaggedRBNode_141cb9170* next = node->next;
        if (next != node) {
            TaggedRBNode_141cb9170** rootPtr = &tree->root;
            next->parentColor = (node->parentColor & 1) ? (next->parentColor | 1) : (next->parentColor & ~1ULL);
            TaggedRBNode_141cb9170* parent = (TaggedRBNode_141cb9170*)(node->parentColor & ~1ULL);
            next->parentColor = (next->parentColor & 1) | (uintptr_t)parent;
            if (!parent) {
                *rootPtr = next;
            } else if (parent->left == node) {
                parent->left = next;
            } else {
                parent->right = next;
            }
            TaggedRBNode_141cb9170* left = node->left;
            next->left = left;
            if (left) {
                left->parentColor = (left->parentColor & 1) | (uintptr_t)next;
            }
            TaggedRBNode_141cb9170* right = node->right;
            next->right = right;
            if (right) {
                right->parentColor = (right->parentColor & 1) | (uintptr_t)next;
            }
            next->flags |= 0x4000000000000000ULL;
            next->rootPtr = rootPtr;
            next->prev = node->prev;
            node->prev->next = next;
            node->flags &= ~0x4000000000000000ULL;
            --tree->count;
            return;
        }
        UnlinkTaggedRBNode_141cb9170(node);
        node->flags &= ~0x4000000000000000ULL;
    } else {
        node->next->prev = node->prev;
        node->prev->next = node->next;
    }
    --tree->count;
}
}   // namespace f4m_141cb9540

// @f4 0x141cb9650
// BSTObjectArena<BSTextureStreamer::TextureRequest,BSTObjectArenaHeapAlloc,512>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141cb9660 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x22000];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_141cb9660

// @f4 0x141cb9750
// BSTextureStreamer::Manager::Request   bstexturestreamer.cpp:1805
namespace f4m_141cb9760 {
class NiTexture;
template <class T> class NiPointer;

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);

    const char* pData;
};

namespace BSGraphics
{
    struct TextureHeader
    {
        uint64_t uiUnknown00;   // meaning unknown
    };
}

namespace BSTextureDB
{
    struct DBTraits;
}

namespace BSResource
{
    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class CArgs> class Entry;

    template <class E, class DB> class RHandleType
    {
    public:
        E* pEntry;
    };

    template <class E, class DB> void Replicate(RHandleType<E, DB>& arDest, const RHandleType<E, DB>& arSource);
}

namespace BSTLocklessQueue
{
    template <class T, unsigned int N, unsigned int M> class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T* apItem);

        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown
    };

    template <class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase
    {
    public:
        T aEntries[N];
        Ptr kUsed;   // name guessed: filled requests are added here
        Ptr kFree;   // name guessed: unused entries are taken from here
    };

    template <class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M>
    {
    };
}

class BSThread
{
public:
    virtual ~BSThread();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
};

template <class Event> class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

namespace BSResource
{
    struct NameFoundEvent;

    namespace Archive2
    {
        struct RegisteredEvent;
        struct ClearRegistryEvent;
    }
}

struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Op> class BSTSingletonSDM
{
};

class BSEventFlag
{
public:
    void Set() { SetEvent(hEvent); }

    HANDLE hEvent;
};

namespace BSTextureStreamer
{
    typedef BSResource::RHandleType<
        BSResource::Entry<NiPointer<NiTexture>,
            BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSTextureDB::DBTraits> > TextureHandle;

    struct TextureDescHeader
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
    };

    struct ChunkDesc
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
        uint64_t uiUnknown38;   // meaning unknown
        uint64_t uiUnknown40;   // meaning unknown
        uint64_t uiUnknown48;   // meaning unknown
        uint64_t uiUnknown50;   // meaning unknown
        uint64_t uiUnknown58;   // meaning unknown
    };

    template <class Header> struct NativeDesc : public TextureDescHeader
    {
        const NativeDesc& operator=(const NativeDesc& arDesc);

        Header Info;
        ChunkDesc ChunkA;
        BSFixedString StreamName;
    };

    struct TextureRequest
    {
        NativeDesc<BSGraphics::TextureHeader> Desc;   // field names below are guesses from the parameters they receive
        uint64_t uiUnknown80;           // meaning unknown
        uint64_t uiUnknown88;           // meaning unknown
        uint64_t uiUnknown90;           // meaning unknown
        uint64_t uiUnknown98;           // meaning unknown
        uint64_t uiUnknownA0;           // meaning unknown
        uint64_t uiUnknownA8;           // meaning unknown
        uint64_t uiUnknownB0;           // meaning unknown
        uint64_t uiUnknownB8;           // meaning unknown
        TextureHandle hTexture;
        uint64_t uiUnknownC8;           // meaning unknown
        BSFixedString Name;
        uint64_t uiUnknownD8;           // meaning unknown
        uint64_t uiUnknownE0;           // meaning unknown
        unsigned int uiMinLOD;
        unsigned int uiPriority;
        unsigned int uiID;
        unsigned int uiUnknownF4;       // meaning unknown
        uint64_t uiUnknownF8;           // meaning unknown
        unsigned int uiUnknown100;      // meaning unknown
        unsigned int uiUnknown104;      // meaning unknown
        bool bForceSRGB;
        bool bAllowDegrade;
        bool bUnknown10A;               // meaning unknown
        bool bUnknown10B;   // meaning unknown
        bool bUnknown10C;   // meaning unknown
        bool bUnknown10D;   // meaning unknown
    };

    struct TextureEscalateRequest
    {
        uint64_t uiUnknown00;   // meaning unknown
    };

    class StreamDetailI;

    class Manager :
        public BSThread,
        public BSTEventSink<BSResource::NameFoundEvent>,
        public BSTEventSink<BSResource::Archive2::RegisteredEvent>,
        public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
        public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        bool Request(const TextureHandle& arHandle, const char* apName, const NativeDesc<BSGraphics::TextureHeader>& arDesc,
            bool abForceSRGB, unsigned int auiMinLOD, unsigned int auiPriority, bool aAllowDegrade);

        BSTLocklessQueue::ObjMultiProdCons<TextureRequest, 2048, 0> RequestQueue;
        BSTLocklessQueue::ObjMultiProdCons<TextureEscalateRequest, 32, 0> EscalateQueue;
        std::unique_ptr<StreamDetailI> pThreadZStream;
        void* pThreadShadowBuffer;
        TextureRequest* pRootRequest;
        TextureRequest* pLowestRequest;
        BSEventFlag HasWork;
    };
}

extern long BSTextureStreamer_GlobalReqID;   // request id counter, real name unknown

// src: PC_PDB_2019 0x141cb9760
bool BSTextureStreamer::Manager::Request(const TextureHandle& arHandle, const char* apName,
    const NativeDesc<BSGraphics::TextureHeader>& arDesc, bool abForceSRGB, unsigned int auiMinLOD,
    unsigned int auiPriority, bool aAllowDegrade)
{
    unsigned int uiSpinCount = 0;
    TextureRequest* pRequest = RequestQueue.kFree.Next();
    while (!pRequest) {
        HasWork.Set();
        unsigned int uiSleep;
        if (uiSpinCount < 10000) {
            ++uiSpinCount;
            uiSleep = 0;
        } else {
            uiSleep = 1;
        }
        Sleep(uiSleep);
        pRequest = RequestQueue.kFree.Next();
    }

    pRequest->Desc = arDesc;
    pRequest->uiUnknownB0 = 0;
    BSResource::Replicate(pRequest->hTexture, arHandle);
    pRequest->Name = arDesc.StreamName;
    pRequest->uiPriority = auiPriority;
    pRequest->uiID = _InterlockedIncrement(&BSTextureStreamer_GlobalReqID) - 1;
    pRequest->uiMinLOD = auiMinLOD;
    pRequest->bForceSRGB = abForceSRGB;
    pRequest->bAllowDegrade = aAllowDegrade;
    pRequest->uiUnknownD8 = 0;
    pRequest->uiUnknown104 = 2;
    pRequest->bUnknown10A = false;
    pRequest->bUnknown10C = true;
    pRequest->bUnknown10D = false;
    RequestQueue.kUsed.Add(pRequest);
    HasWork.Set();
    return true;
}

static_assert(sizeof(BSTextureStreamer::TextureRequest) == 0x110, "TextureRequest size");
static_assert(sizeof(BSTextureStreamer::ChunkDesc) == 96, "ChunkDesc size");
static_assert(offsetof(BSTextureStreamer::Manager, RequestQueue) == 128, "RequestQueue offset");
static_assert(offsetof(BSTextureStreamer::Manager, EscalateQueue) == 623744, "EscalateQueue offset");
static_assert(offsetof(BSTextureStreamer::Manager, HasWork) == 626080, "HasWork offset");
}   // namespace f4m_141cb9760

// @f4 0x141cb9c50
// BSTObjectArena<BSTextureStreamer::TextureRequest,BSTObjectArenaHeapAlloc,512>::Reserve   bstobjectarena.h:72
namespace f4m_141cb9c60 {
extern "C" uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* alloc, uint32_t sz);

void* BSTObjectArena_Reserve(uint8_t* pool)
{
    uint8_t* cur_blk = *reinterpret_cast<uint8_t**>(pool + 0x10);
    if (!cur_blk || *reinterpret_cast<uint8_t**>(pool + 0x20) == cur_blk + 139264) {
        uint8_t* blk = *reinterpret_cast<uint8_t**>(pool + 0x18);
        if (blk) {
            *reinterpret_cast<uint8_t**>(pool + 0x18) = *reinterpret_cast<uint8_t**>(blk + 139264);
        } else {
            blk = BSTObjectArenaHeapAlloc_Allocate(pool, 139272);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 139264) = nullptr;
            **reinterpret_cast<uint8_t***>(pool + 8) = blk;
            *reinterpret_cast<uint8_t**>(pool + 8) = blk + 139264;
        }
        *reinterpret_cast<uint8_t**>(pool + 0x10) = blk;
        *reinterpret_cast<uint8_t**>(pool + 0x20) = blk;
        if (!*reinterpret_cast<uint8_t**>(pool + 0x28)) {
            *reinterpret_cast<uint8_t**>(pool + 0x28) = blk;
        }
    }
    void* res = *reinterpret_cast<void**>(pool + 0x20);
    ++(*reinterpret_cast<uint32_t*>(pool + 0x30));
    *reinterpret_cast<uint8_t**>(pool + 0x20) = static_cast<uint8_t*>(res) + 272;
    return res;
}
}   // namespace f4m_141cb9c60

// @f4 0x141cb9cf0
// BSTextureStreamer::zlibStreamDetail::Reset   bstexturestreamer.cpp:319
namespace f4m_141cb9d00 {
int inflateReset(void* p);

bool BSTextureStreamer_zlibStreamDetail_Reset(char* self)
{
    return inflateReset(self + 0x10) == 0;
}
}   // namespace f4m_141cb9d00

// @f4 0x141cb9d20
// BSTextureStreamer::Manager::Schedule   bstexturestreamer.cpp:1133
namespace f4m_141cb9d30 {
struct ComparableEntry_141cb9d30
{
    unsigned char unk00[0xec];   
    uint32_t key0;               
    uint32_t key1;               
    unsigned char unk_f4[0x10];  
    int32_t key2;                
};

struct ActiveEntryHolder_141cb9d30
{
    unsigned char unk00[0x98d90];          
    uint64_t unk98d90;                     
    ComparableEntry_141cb9d30* current;    
};

void BSTIntrusiveRBTree_Insert_2(void* slot, void* value, uint64_t* key);

void BSTextureStreamer_Manager_Schedule(ActiveEntryHolder_141cb9d30* holder, ComparableEntry_141cb9d30* entry)
{
    ComparableEntry_141cb9d30* current = holder->current;

    if (current != 0)
    {
        uint64_t currentKey = ((uint64_t)((int64_t)current->key2 << 0x1c) | current->key0) << 0x20 | current->key1;
        uint64_t entryKey   = ((uint64_t)((int64_t)entry->key2 << 0x1c) | entry->key0) << 0x20 | entry->key1;

        if (entryKey < currentKey)
            holder->current = entry;
    }
    else
    {
        holder->current = entry;
    }

    uint64_t key;
    BSTIntrusiveRBTree_Insert_2(&holder->unk98d90, entry, &key);
}
}   // namespace f4m_141cb9d30

// @f4 0x141cb9da0
// BSTextureStreamer::Manager::ScheduleList   bstexturestreamer.cpp:1202
namespace f4m_141cb9db0 {
void BSTIntrusiveRBTree_Insert_2(uint64_t, uint64_t, uint64_t);

void BSTextureStreamer_Manager_ScheduleList(int64_t argument1,int64_t *argument2)



{

  int64_t value1;

  int64_t value2;

  uint8_t auStackX_10 [8];

  

  value1 = *argument2;

  while (value1 != 0) {

    *argument2 = *(int64_t *)(value1 + 0xb0);

    *(uint64_t *)(value1 + 0xb0) = 0;

    value2 = *(int64_t *)(argument1 + 0x98d98);

    if ((value2 == 0) ||

       ((((int64_t)*(int *)(value1 + 0x104) << 0x1c | (uint64_t)*(uint32_t *)(value1 + 0xec)) << 0x20 |

        (uint64_t)*(uint32_t *)(value1 + 0xf0)) <

        (((int64_t)*(int *)(value2 + 0x104) << 0x1c | (uint64_t)*(uint32_t *)(value2 + 0xec)) << 0x20 |

        (uint64_t)*(uint32_t *)(value2 + 0xf0)))) {

      *(int64_t *)(argument1 + 0x98d98) = value1;

    }

    BSTIntrusiveRBTree_Insert_2((uint64_t)(argument1 + 0x98d90),(uint64_t)(value1),(uint64_t)(auStackX_10));

    value1 = *argument2;

  }

  return;

}
}   // namespace f4m_141cb9db0

// @f4 0x141cb9ed0
// BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>::Search   bstbtreefile.h:1770
namespace f4m_141cb9ee0 {
// src: PC_PDB_2019 0x141cb9ee0

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;

    __forceinline uint64_t GetValue64() const {
        return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
    }
    __forceinline void SetValue64(uint64_t aVal) {
        uiFile = static_cast<uint32_t>(aVal);
        uiExt = static_cast<uint32_t>(aVal >> 32);
    }
    __forceinline FileID& operator=(const FileID& arOther) {
        SetValue64(arOther.GetValue64());
        return *this;
    }
    __forceinline bool operator==(const FileID& arOther) const {
        return GetValue64() == arOther.GetValue64();
    }
    __forceinline bool operator<(const FileID& arOther) const {
        return GetValue64() < arOther.GetValue64();
    }
    __forceinline bool operator>(const FileID& arOther) const {
        return GetValue64() > arOther.GetValue64();
    }
};

struct ID : FileID {
    uint32_t uiDir;

    __forceinline ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
    __forceinline bool operator==(const ID& arOther) const {
        return (uiDir == arOther.uiDir) & FileID::operator==(arOther);
    }
    __forceinline bool operator<(const ID& arOther) const {
        return (uiDir < arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator<(arOther));
    }
    __forceinline bool operator>(const ID& arOther) const {
        return (uiDir > arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator>(arOther));
    }
};

class Stream {
public:
    virtual ~Stream();
    uint32_t pad08;
    long uiRefCount;

    __forceinline void DecRef() {
        long expected = uiRefCount;
        long oldVal;
        long newVal;
        do {
            oldVal = expected;
            newVal = oldVal - 0x1000;
            expected = _InterlockedCompareExchange(&uiRefCount, newVal, oldVal);
        } while (expected != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete this;
        }
    }
};

namespace Archive2 {
namespace Index {
class Pager;
struct EntryHeader {
    BSResource::ID NameID;
    uint8_t DataFileIndex;
    uint8_t ChunkCount;
    uint16_t ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    void* StringName;

    Entry(const Entry& arOther);
    ~Entry();
    Entry& operator=(const Entry& arOther);
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

} // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    uint64_t HighBits;
    uint64_t LowBits;

    __forceinline const CDXInfoKey& GetKey() const { return *this; }
    __forceinline bool operator==(const CDXInfoKey& o) const {
        return HighBits == o.HighBits && LowBits == o.LowBits;
    }
    __forceinline bool operator<(const CDXInfoKey& o) const {
        return HighBits < o.HighBits || (HighBits == o.HighBits && LowBits < o.LowBits);
    }
    __forceinline bool operator>(const CDXInfoKey& o) const {
        return HighBits > o.HighBits || (HighBits == o.HighBits && LowBits > o.LowBits);
    }
};
namespace CDX { class Pager; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType;
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline uint64_t Low64() const {
        return (static_cast<uint64_t>(uiHeight) << 32) | uiWidth;
    }
    __forceinline uint64_t High64() const {
        return (static_cast<uint64_t>(uiUserKey) << 32) | uiFormat;
    }
    __forceinline bool operator==(const Info& o) const {
        return Low64() == o.Low64() && High64() == o.High64();
    }
    __forceinline bool operator<(const Info& o) const {
        return Low64() <= o.Low64() && (Low64() != o.Low64() || High64() < o.High64());
    }
    __forceinline bool operator>(const Info& o) const {
        return o < *this;
    }
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;

    __forceinline const Info& GetKey() const { return Key; }
};
}

class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;
        uint32_t uiVirtualIndex;

        __forceinline const BSResource::ID& GetKey() const { return ID; }
    };
};

} // namespace BSTextureArray

namespace BSGraphics {
struct TextureHeader {
    uint64_t ui64;
};
}

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID ID;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};
struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};
template <class Hdr>
struct NativeDesc : TextureDescHeader {
    Hdr Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    NativeDesc(const NativeDesc& arOther);
    const NativeDesc& operator=(const NativeDesc& arOther);

    __forceinline const BSResource::ID& GetKey() const { return ID; }
};
}

namespace BSStaticTriShapeDB {
namespace Index {
class Pager;
struct Entry {
    BSResource::ID NameID;
    uint32_t BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;

    Entry(const Entry& arOther);
    __forceinline ~Entry() {
        if (Stream) {
            Stream->DecRef();
        }
    }
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

namespace BSBTreeFile {

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree {
public:
    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };
};

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    static const uint32_t FooterOffset = PAGE_SIZE - sizeof(uint32_t);
    static const uint32_t MaxInteriorKeys = ((PAGE_SIZE - 12U) / (sizeof(Key) + sizeof(uint64_t))) & ~1U;
    static const uint32_t HalfInteriorKeys = MaxInteriorKeys / 2;

    struct InteriorNode {
        Key KeyA[MaxInteriorKeys];
        uint64_t uiPageIndexA[MaxInteriorKeys + 1];
    };

    static __forceinline uint32_t GetInteriorCount(const InteriorNode* apNode) {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(apNode) + FooterOffset);
    }
    static __forceinline void SetInteriorCount(InteriorNode* apNode, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(apNode) + FooterOffset) = auiCount;
    }
    static __forceinline uint32_t GetLeafCount(const void* apPage) {
        return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x7fffffffU;
    }
    static __forceinline void SetLeafCount(void* apPage, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(apPage) + FooterOffset) = auiCount | 0x80000000U;
    }

    static void MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount);
    static void ShiftRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void ShiftLeft(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void MoveLeft(InteriorNode* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount);
    static void MoveRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiDest, uint32_t auiCount);
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

private:
    static inline void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSrc, uint32_t auiSrcPos, uint32_t auiCount) {
        if (auiCount != 0) {
            Entry* pDest = apDest->EntryA + auiDestPos;
            Entry* pSrc = apSrc->EntryA + auiSrcPos;
            size_t bytes = uint32_t(auiCount * uint32_t(sizeof(Entry)));
            memcpy_s(pDest, bytes, pSrc, bytes);
        }
    }
    static __forceinline void ShiftRight(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p + 1, bytes, p, bytes);
        }
    }
    static __forceinline void ShiftLeft(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p, bytes, p + 1, bytes);
        }
    }

public:
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
bool PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::Search(const LeafNode* apNode, const BSResource::ID& arKey, uint32_t& aruiPos) {
    uint32_t count = GetLeafCount(apNode);
    uint32_t low = 0;
    uint32_t high = count;
    while (low < high) {
        uint32_t mid = (low + high) >> 1;
        if (!(arKey > apNode->EntryA[mid].GetKey())) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }
    aruiPos = high;
    return high < count && apNode->EntryA[high].GetKey() == arKey;
}
}
}   // namespace f4m_141cb9ee0

// @f4 0x141cb9ff0
// BSTextureStreamer::zlibStreamDetail::SetAllocators   bstexturestreamer.cpp:256
namespace f4m_141cba000 {
struct Object;

struct Object
{
	char pad00[0x40];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
};



void BSTextureStreamer_zlibStreamDetail_SetAllocators(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u40 = auiArg1;
	apThis->u48 = auiArg2;
	apThis->u50 = 0;
}
}   // namespace f4m_141cba000

// @f4 0x141cba010
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,BSResource::ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResour   bstscattertable.h:1120
namespace f4m_141cba020 {
// An owner of the hash table the lookup runs against.  src: reasoned name
struct TableOwner {
    uint64_t unknown00;             // 0x00
    unsigned char unknown08[0x18];  // 0x08
    void* table;                    // 0x20
};

extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, const void* data, int32_t length, uint32_t seed);
extern "C" int32_t BSTScatterTableKernel_SetAtIfNotPresent(TableOwner* owner, void* table, uint32_t hash, const void* key, void* value,
                                 void* entry);
extern "C" void BSTScatterTableBase_Rehash(TableOwner* owner);

// Inserts or looks the key up, retrying after the owner flushes.  src: reasoned name
bool TableOwner_InsertOrFind(TableOwner* owner, const void* key, void* value)
{
    uint16_t entry;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0xc, 0);
    uint32_t cachedHash = hash;
    int32_t status = BSTScatterTableKernel_SetAtIfNotPresent(owner, owner->table, cachedHash, key, value, &entry);
    while (status == 0) {
        BSTScatterTableBase_Rehash(owner);
        status = BSTScatterTableKernel_SetAtIfNotPresent(owner, owner->table, cachedHash, key, value, &entry);
    }
    return status == 1;
}
}   // namespace f4m_141cba020

// @f4 0x141cba0c0
// BSTextureStreamer::zlibStreamDetail::SetAvailableIn   bstexturestreamer.cpp:273
namespace f4m_141cba0d0 {
struct Object_141cba0d0
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Sets the 32-bit field at offset 0x18.
void BSTextureStreamer_zlibStreamDetail_SetAvailableIn(Object_141cba0d0* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_141cba0d0

// @f4 0x141cba0d0
// BSTextureStreamer::Stream::SetAvailableOut   bstexturestreamer.cpp:555
namespace f4m_141cba0e0 {
struct Target_141cba0e0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Call(); // slot 4
};

struct Object_141cba0e0
{
    void BSTextureStreamer_Stream_SetAvailableOut();

    Target_141cba0e0* target; // 0x00
};

// Forwards to the target.
void Object_141cba0e0::BSTextureStreamer_Stream_SetAvailableOut()
{
    target->Call();
}
}   // namespace f4m_141cba0e0

// @f4 0x141cba0e0
// BSTextureStreamer::zlibStreamDetail::SetAvailableOut   bstexturestreamer.cpp:280
namespace f4m_141cba0f0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
};
void BSTextureStreamer_zlibStreamDetail_SetAvailableOut(UnknownRecord* record, int value)
{
    record->unk28 = value;
}
}   // namespace f4m_141cba0f0

// @f4 0x141cba0f0
// BSTextureStreamer::LocalHeap::FreeBlockAccess::SetBlack   bstexturestreamer.cpp:722
namespace f4m_141cba100 {
// Sets or clears the low bit of the object's flag word.
struct FlagOwner
{
    char padding[0x38];
    unsigned __int64 flags;
};

void LocalHeap_FreeBlockAccess_SetBlack(FlagOwner* owner, bool enable)
{
    if (enable)
        owner->flags |= 1ULL;
    else
        owner->flags &= ~1ULL;
}
}   // namespace f4m_141cba100

// @f4 0x141cba100
// BSTextureStreamer::TextureRequestAccess::SetBlack   bstexturestreamer.cpp:1033
namespace f4m_141cba110 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetQwordBitAt90Mask1(uint64_t* fields, bool enabled) {
    if (enabled) {
        fields[18] |= 0x1;
    } else {
        fields[18] &= ~0x1;
    }
}
}   // namespace f4m_141cba110

// @f4 0x141cba120
// BSTextureStreamer::Stream::SetInputBuffer   bstexturestreamer.cpp:535
namespace f4m_141cba130 {
struct Target_141cba130
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void Call(); // slot 6
};

struct Object_141cba130
{
    void BSTextureStreamer_Stream_SetInputBuffer();

    Target_141cba130* target; // 0x00
};

// Forwards to the target.
void Object_141cba130::BSTextureStreamer_Stream_SetInputBuffer()
{
    target->Call();
}
}   // namespace f4m_141cba130

// @f4 0x141cba130
// BSTextureStreamer::zlibStreamDetail::SetInputBuffer   bstexturestreamer.cpp:295
namespace f4m_141cba140 {
// mov qword ptr [rcx + 0x10], rdx. // src: reasoned name

void BSTextureStreamer_zlibStreamDetail_SetInputBuffer(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x10) = a2;
}
}   // namespace f4m_141cba140

// @f4 0x141cba140
// BSTextureStreamer::LocalHeap::FreeBlockAccess::SetLeftChild   bstexturestreamer.cpp:738
namespace f4m_141cba150 {
// mov qword ptr [rcx + 0x10], rdx. // src: reasoned name

void LocalHeap_FreeBlockAccess_SetLeftChild(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x10) = a2;
}
}   // namespace f4m_141cba150

// @f4 0x141cba150
// BSTextureStreamer::TextureRequestAccess::SetLeftChild   bstexturestreamer.cpp:1049
namespace f4m_141cba160 {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void BSTextureStreamer_TextureRequestAccess_SetLeftChild(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba160

// @f4 0x141cba160
// BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned __int64,BSTextureStreamer::LocalHeap::FreeBlockAccess>::LeftRight::SetOtherSide   bstintrusiverbtree.h:30
namespace f4m_141cba170 {
// mov qword ptr [rcx + 0x18], rdx. // src: reasoned name

void BSTIntrusiveRBTree_LeftRight_SetOtherSide(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x18) = a2;
}
}   // namespace f4m_141cba170

// @f4 0x141cba170
// BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int64,BSTextureStreamer::TextureRequestAccess>::LeftRight::SetOtherSide   bstintrusiverbtree.h:30
namespace f4m_141cba180 {
struct Obj {
    char m_pad_0x0[0xa0];
    void* m_value;
};

void BSTIntrusiveRBTree_LeftRight_SetOtherSide_2(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba180

// @f4 0x141cba180
// BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned __int64,BSTextureStreamer::LocalHeap::FreeBlockAccess>::RightLeft::SetOtherSide   bstintrusiverbtree.h:38
namespace f4m_141cba190 {
// mov qword ptr [rcx + 0x10], rdx. // src: reasoned name

void BSTIntrusiveRBTree_RightLeft_SetOtherSide(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x10) = a2;
}
}   // namespace f4m_141cba190

// @f4 0x141cba190
// BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int64,BSTextureStreamer::TextureRequestAccess>::RightLeft::SetOtherSide   bstintrusiverbtree.h:38
namespace f4m_141cba1a0 {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void BSTIntrusiveRBTree_RightLeft_SetOtherSide_2(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba1a0

// @f4 0x141cba1a0
// BSTextureStreamer::Stream::SetOutputBuffer   bstexturestreamer.cpp:540
namespace f4m_141cba1b0 {
struct Target_141cba1b0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void Call(); // slot 11
};

struct Object_141cba1b0
{
    void BSTextureStreamer_Stream_SetOutputBuffer();

    Target_141cba1b0* target; // 0x00
};

// Forwards to the target.
void Object_141cba1b0::BSTextureStreamer_Stream_SetOutputBuffer()
{
    target->Call();
}
}   // namespace f4m_141cba1b0

// @f4 0x141cba1b0
// BSTextureStreamer::zlibStreamDetail::SetOutputBuffer   bstexturestreamer.cpp:335
namespace f4m_141cba1c0 {
// mov qword ptr [rcx + 0x20], rdx. // src: reasoned name

void BSTextureStreamer_zlibStreamDetail_SetOutputBuffer(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x20) = a2;
}
}   // namespace f4m_141cba1c0

// @f4 0x141cba1c0
// BSTextureStreamer::LocalHeap::FreeBlockAccess::SetParent   bstexturestreamer.cpp:728
namespace f4m_141cba1d0 {
struct Object;

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
};



void LocalHeap_FreeBlockAccess_SetParent(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u38 = apThis->u38 & 1;
	apThis->u38 = apThis->u38 | auiArg1;
}
}   // namespace f4m_141cba1d0

// @f4 0x141cba1d0
// BSTextureStreamer::TextureRequestAccess::SetParent   bstexturestreamer.cpp:1039
namespace f4m_141cba1e0 {
struct Object;

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
};



void BSTextureStreamer_TextureRequestAccess_SetParent(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u90 = apThis->u90 & 1;
	apThis->u90 = apThis->u90 | auiArg1;
}
}   // namespace f4m_141cba1e0

// @f4 0x141cba1e0
// BSTextureStreamer::LocalHeap::FreeBlockAccess::SetRed   bstexturestreamer.cpp:724
namespace f4m_141cba1f0 {
void LocalHeap_FreeBlockAccess_SetRed(void *object, uint8_t value) {
  uint64_t *flags =
      reinterpret_cast<uint64_t *>(static_cast<char *>(object) + 0x38);
  if (value) {
    *flags &= ~1ULL;
  } else {
    *flags |= 1;
  }
}
}   // namespace f4m_141cba1f0

// @f4 0x141cba1f0
// BSTextureStreamer::TextureRequestAccess::SetRed   bstexturestreamer.cpp:1035
namespace f4m_141cba200 {
struct Object_141cba200 {
    char unk00[0x90];
    unsigned long long flags;  // 90
};

// src: reasoned; clears bit 0 of the flags when the argument is true, sets it otherwise. Name unknown.
void BSTextureStreamer_TextureRequestAccess_SetRed(Object_141cba200* object, bool clear)
{
    if (clear) {
        object->flags &= ~1ull;
        return;
    }
    object->flags |= 1;
}
}   // namespace f4m_141cba200

// @f4 0x141cba210
// BSTextureStreamer::LocalHeap::FreeBlockAccess::SetRightChild   bstexturestreamer.cpp:740
namespace f4m_141cba220 {
// mov qword ptr [rcx + 0x18], rdx. // src: reasoned name

void LocalHeap_FreeBlockAccess_SetRightChild(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x18) = a2;
}
}   // namespace f4m_141cba220

// @f4 0x141cba220
// BSTextureStreamer::TextureRequestAccess::SetRightChild   bstexturestreamer.cpp:1051
namespace f4m_141cba230 {
struct Obj {
    char m_pad_0x0[0xa0];
    void* m_value;
};

void BSTextureStreamer_TextureRequestAccess_SetRightChild(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba230

// @f4 0x141cba230
// BSTextureStreamer::LocalHeap::FreeBlockAccess::SetRootPtr   bstexturestreamer.cpp:744
namespace f4m_141cba240 {
// mov qword ptr [rcx + 0x20], rdx. // src: reasoned name

void LocalHeap_FreeBlockAccess_SetRootPtr(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x20) = a2;
}
}   // namespace f4m_141cba240

// @f4 0x141cba240
// BSTextureStreamer::TextureRequestAccess::SetRootPtr   bstexturestreamer.cpp:1055
namespace f4m_141cba250 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void BSTextureStreamer_TextureRequestAccess_SetRootPtr(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba250

// @f4 0x141cba250
// BSTextureStreamer::Stream::SetStreamDetail   bstexturestreamer.cpp:504
namespace f4m_141cba260 {
void BSTextureStreamer_Stream_SetStreamDetail(__int64* destination, __int64 value)
{
    *destination = value;
}
}   // namespace f4m_141cba260

// @f4 0x141cba260
// BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned __int64,BSTextureStreamer::LocalHeap::FreeBlockAccess>::LeftRight::SetThisSide   bstintrusiverbtree.h:29
namespace f4m_141cba270 {
struct ObjectWithWritablePointer10 {
  void *unk00;
  void *unk08;
  void *pointer10;
};

void BSTIntrusiveRBTree_LeftRight_SetThisSide(ObjectWithWritablePointer10 *object, void *value) {
  object->pointer10 = value;
}
}   // namespace f4m_141cba270

// @f4 0x141cba270
// BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int64,BSTextureStreamer::TextureRequestAccess>::LeftRight::SetThisSide   bstintrusiverbtree.h:29
namespace f4m_141cba280 {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void BSTIntrusiveRBTree_LeftRight_SetThisSide_2(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba280

// @f4 0x141cba280
// BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned __int64,BSTextureStreamer::LocalHeap::FreeBlockAccess>::RightLeft::SetThisSide   bstintrusiverbtree.h:37
namespace f4m_141cba290 {
// mov qword ptr [rcx + 0x18], rdx. // src: reasoned name

void BSTIntrusiveRBTree_RightLeft_SetThisSide(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x18) = a2;
}
}   // namespace f4m_141cba290

// @f4 0x141cba290
// BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest,unsigned __int64,BSTextureStreamer::TextureRequestAccess>::RightLeft::SetThisSide   bstintrusiverbtree.h:37
namespace f4m_141cba2a0 {
struct Obj {
    char m_pad_0x0[0xa0];
    void* m_value;
};

void BSTIntrusiveRBTree_RightLeft_SetThisSide_2(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba2a0

// @f4 0x141cba2a0
// BSTextureStreamer::Stream::SetTotalOut   bstexturestreamer.cpp:545
namespace f4m_141cba2b0 {
struct Target_141cba2b0
{
    virtual void unk00();
    virtual void unk01();
    virtual void Call(); // slot 2
};

struct Object_141cba2b0
{
    void BSTextureStreamer_Stream_SetTotalOut();

    Target_141cba2b0* target; // 0x00
};

// Forwards to the target.
void Object_141cba2b0::BSTextureStreamer_Stream_SetTotalOut()
{
    target->Call();
}
}   // namespace f4m_141cba2b0

// @f4 0x141cba2b0
// BSTextureStreamer::zlibStreamDetail::SetTotalOut   bstexturestreamer.cpp:266
namespace f4m_141cba2c0 {
struct Object_141cba2c0
{
    uint8_t unk00[0x2C];
    uint32_t value; // 0x2C
};

// Sets the 32-bit field at offset 0x2C.
void BSTextureStreamer_zlibStreamDetail_SetTotalOut(Object_141cba2c0* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_141cba2c0

// @f4 0x141cba2c0
// BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>::ShiftLeft   bstbtreefile.h:2116
namespace f4m_141cba2d0 {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dest, size_t destSize, const void* src, size_t count);

struct Elem_141cba2d0
{
    char data[0x80];
};

struct Table_141cba2d0
{
    Elem_141cba2d0 items[1];

    void BSBTreeFile_PGFSEDL_ShiftLeft(uint32_t index, uint32_t end);
};

void Table_141cba2d0::BSBTreeFile_PGFSEDL_ShiftLeft(uint32_t index, uint32_t end)
{
    uint32_t count = end - index;
    if (count)
    {
        uint32_t bytes = count * sizeof(Elem_141cba2d0);
        memmove_s(items + index, bytes, items + index + 1, bytes);
    }
}
}   // namespace f4m_141cba2d0

// @f4 0x141cba2f0
// BSBTreeFile::PageBasics<BSResource::ID,4096>::ShiftLeft   bstbtreefile.h:285
namespace f4m_141cba300 {
// Removes entry a_index from two parallel arrays (12-byte entries at +0x000, 8-byte entries at +0x998) by shifting the
// entries up to a_end down by one.

struct Entry12
{
	uint32_t unk00;  // 00
	uint32_t unk04;  // 04
	uint32_t unk08;  // 08
};

struct ParallelArrays
{
	void BSBTreeFile_PageBasics_ShiftLeft(uint32_t a_index, uint32_t a_end);

	Entry12 entries[204];  // 000
	uint64_t unk990;  // 990
	uint64_t values[1];    // 998
};

void ParallelArrays::BSBTreeFile_PageBasics_ShiftLeft(uint32_t a_index, uint32_t a_end)
{
	uint32_t count = a_end - a_index;
	if (count) {
		uint32_t entryBytes = count * 12;
		uint32_t valueBytes = count * 8;
		memmove_s(&entries[a_index], entryBytes, &entries[a_index] + 1, entryBytes);
		memmove_s(&values[a_index], valueBytes, &values[a_index] + 1, valueBytes);
	}
}
}   // namespace f4m_141cba300

// @f4 0x141cba3b0
// BSTextureStreamer::Manager::StartStreamingChunks   bstexturestreamer.cpp:1367
namespace f4m_141cba3c0 {
class BSEventFlag {
public:
    void* hEvent;
};

class BSReadWriteLock {
public:
    void LockForRead() throw();
    void UnlockRead() throw();
    unsigned writerThread;
    volatile unsigned lockCount;
};
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) throw() { lock.LockForRead(); }
    static void Unlock(T& lock) throw() { lock.UnlockRead(); }
};

namespace BSResource {
class Stream {
public:
    virtual ~Stream() throw();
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
    virtual unsigned DoPrefetchAt(unsigned __int64 uiBytes, unsigned __int64 uiOffset, unsigned uiPriority) const;
    virtual unsigned DoStartTaggedPrioritizedRead(void* apBuffer, unsigned __int64 uiBytes, unsigned __int64 uiOffset, unsigned uiPriority,
                                                  volatile unsigned* apCompletionTagOut, unsigned& arCompletionTagWaitValue,
                                                  BSEventFlag* apEventFlag) const throw();

    unsigned uiTotalSize;
    long uiFlags;

    bool IsWritable() const { return (uiFlags & 1) != 0; }
    unsigned StartTaggedPrioritizedRead(void* apBuffer, unsigned __int64 uiBytes, unsigned __int64 uiOffset, unsigned uiPriority,
                                        volatile unsigned* apCompletionTagOut, unsigned& arCompletionTagWaitValue,
                                        BSEventFlag* apEventFlag) const throw() {
        if (IsWritable())
            return 8;
        return DoStartTaggedPrioritizedRead(apBuffer, uiBytes, uiOffset, uiPriority, apCompletionTagOut, arCompletionTagWaitValue, apEventFlag);
    }
    void IncRef() throw() {
        long current = uiFlags;
        long expected;
        do {
            expected = current;
            current = _InterlockedCompareExchange(&uiFlags, expected + 0x1000, expected);
        } while (current != expected);
    }
    void DecRef() throw() {
        long current = uiFlags;
        long expected, updated;
        do {
            expected = current;
            updated = current - 0x1000;
            current = _InterlockedCompareExchange(&uiFlags, updated, expected);
        } while (current != expected);
        if ((updated & 0xfffff000) == 0)
            delete this;
    }
};
}
template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() throw() {
        if (ptr)
            ptr->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) throw() {
        T* old = ptr;
        if (old != rhs.ptr) {
            ptr = rhs.ptr;
            if (ptr)
                ptr->IncRef();
            if (old)
                old->DecRef();
        }
        return *this;
    }
    T* operator->() const { return ptr; }
};

struct RenderGlobals {
    char pad00[0x108];
    unsigned uiFrameTag;
};
extern RenderGlobals* DAT_1458d0800;

namespace BSTextureStreamer {
struct ChunkDesc {
    unsigned __int64 uiOffset;
    unsigned uiSize;
    char pad0c[0xc];
};
struct RequestDesc {
    char pad00[0xc];
    unsigned char ucDataFileIndex;
    unsigned char pad0d;
    unsigned short usChunkOffset;
    char pad10[0x70];
};
struct TextureRequest {
    RequestDesc Desc;
    unsigned uiUncompressedSizesA[4];
    uintptr_t uiParentAndBlack;
    TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
    void* Handle;
    void* spTexture;
    const char* Name;
    volatile unsigned* puiUserTag;
    void* pInputBuffer;
    unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
    volatile unsigned uiIoTag;
    unsigned uiIoTagValue;
    unsigned short usFirstDesiredChunk, usLastDesiredChunk;
    int eType;
    bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal, bDegradeInProgress;

    const ChunkDesc& GetChunk(unsigned auiIndex) const {
        return *reinterpret_cast<const ChunkDesc*>(reinterpret_cast<const char*>(this) + (Desc.usChunkOffset + static_cast<size_t>(auiIndex) * sizeof(ChunkDesc)));
    }
};

class Manager {
public:
    virtual unsigned ThreadProc();

    char pad08[0x98d80 - 8];
    void* pThreadZStream;
    void* pThreadShadowBuffer;
    TextureRequest* pRootRequest;
    TextureRequest* pLowestRequest;
    BSEventFlag HasWork;
    BSEventFlag AnyTextureComplete;
    BSReadWriteLock StreamArrayLock;
    void* Pg;
    char pad98dc0[0x20];
    BSTSmartPointer<BSResource::Stream>* pStreams;
    unsigned uiStreamCapacity;
    unsigned pad98dec;
    unsigned uiStreamCount;

    void StartStreamingChunks(TextureRequest* apReq);
    bool GetStream(unsigned auiIndex, BSTSmartPointer<BSResource::Stream>& aspStream) throw() {
        bool bFound = auiIndex < uiStreamCount;
        if (bFound)
            aspStream = pStreams[auiIndex];
        return bFound;
    }
};
}
using namespace BSTextureStreamer;

// src: PC_PDB_2019 0x141cba3c0
void Manager::StartStreamingChunks(TextureRequest* apReq)
{
    BSTSmartPointer<BSResource::Stream> spStream;
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(StreamArrayLock);
    if (GetStream(apReq->Desc.ucDataFileIndex, spStream)) {
        char* pBuffer = static_cast<char*>(apReq->pInputBuffer);
        apReq->uiIoTag = 0;
        apReq->uiIoTagValue = 0;
        unsigned uiPriority = apReq->bEscalated ? 0 : (apReq->uiPriority << 8) | DAT_1458d0800->uiFrameTag;
        unsigned uiError = 0;
        unsigned uiLast = apReq->usLastDesiredChunk;
        for (unsigned uiChunk = apReq->usFirstDesiredChunk; uiChunk <= uiLast && uiError == 0; ++uiChunk) {
            const ChunkDesc& chunk = apReq->GetChunk(uiChunk);
            uiError = spStream->StartTaggedPrioritizedRead(pBuffer, chunk.uiSize, chunk.uiOffset, uiPriority, &apReq->uiIoTag, apReq->uiIoTagValue, &HasWork);
            pBuffer += chunk.uiSize;
        }
        apReq->bEscalated = false;
    }
}
}   // namespace f4m_141cba3c0

// @f4 0x141cba5b0
// BSTextureStreamer::Manager::SubmitBatch   bstexturestreamer.cpp:2470
namespace f4m_141cba5c0 {
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(void* self, void* ptr);
extern "C" void* imp_SetEvent;

struct Cls_141cba5c0 {
    uint8_t unk00[0x98da0];
    void* event;
};

struct Node_141cba5c0 {
    uint64_t unk00;
    void* ptr;
    void* unk10;
};

extern "C" bool BSTextureStreamer_Manager_SubmitBatch(Cls_141cba5c0* self, Node_141cba5c0* node)
{
    void** slot = &node->ptr;
    if (node->ptr != nullptr) {
        BSTLocklessQueue_PtrMultiProdCons_Add(reinterpret_cast<uint8_t*>(self) + 0x88080, node->ptr);
        node->unk10 = slot;
        *slot = nullptr;
        reinterpret_cast<int(__stdcall*)(void*)>(imp_SetEvent)(self->event);
    }
    return true;
}
}   // namespace f4m_141cba5c0

// @f4 0x141cbacf0
// BSTextureStreamer::Manager::TryAddToBatch   bstexturestreamer.cpp:2447
namespace f4m_141cbad00 {
// src: PC_PDB_2019 0x141cbad00 (declaration types; members are read and written at byte offsets)

uint8_t* BSFixedString_op_assign(uint8_t*, uint8_t*);

bool BSTextureStreamer_Manager_TryAddToBatch(uint8_t* self, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint32_t a4)
{
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    uint64_t t3;
    int32_t r4;
    if (((uint64_t)a2 != (uint64_t)0)) {
        t0 = *(uint64_t*)(a1);
        r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x8))(a1);
        t2 = *(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x8);
        if ((r1 != (uint64_t)0)) {
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)r1 + 0xc8);
            if ((t3 != (uint64_t)a2)) {
                _InterlockedIncrement((long*)(a2 + 0x8));
                *(uint64_t*)((uint8_t*)(uint8_t*)r1 + 0xc8) = (uint64_t)a2;
                if ((t3 != (uint64_t)0)) {
                    r4 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
                    if ((r4 == 0)) {
                        ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
                    }
                }
            }
            *(uint32_t*)((uint8_t*)(uint8_t*)r1 + 0x104) = 0;
            *(uint32_t*)((uint8_t*)(uint8_t*)r1 + 0xec) = (a4 + 9);
            BSFixedString_op_assign((uint8_t*)(r1 + (uint64_t)0xd0), (a2 + 0x10));
            *(uint64_t*)((uint8_t*)(uint8_t*)r1 + 0xd8) = (uint64_t)a3;
            *(uint8_t*)((uint8_t*)(uint8_t*)r1 + 0x10c) = (uint8_t)0x1;
            *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1 + 0x10)) = r1;
            *(uint64_t*)(a1 + 0x10) = (r1 + (uint64_t)0xb0);
            *(uint64_t*)((uint8_t*)(uint8_t*)(r1 + (uint64_t)0xb0)) = (uint64_t)0;
            return true;
        } else {
            return false;
        }
    } else {
        return false;
    }
}
}   // namespace f4m_141cbad00

// @f4 0x141cbadd0
// BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>::TryInsertAt   bstbtreefile.h:1837
namespace f4m_141cbade0 {
struct Element_141cbade0
{
    char data[0x80];
};

struct Source_141cbade0;

void BSTextureStreamer_NativeDesc_ctor(Element_141cbade0* element, const Source_141cbade0* source) throw();

struct Table_141cbade0
{
    bool BSBTreeFile_PGFSEDL_TryInsertAt(const Source_141cbade0* source, uint32_t index);

    Element_141cbade0 elements[0x1f];   // 0x00
    char pad[0x7c];
    uint32_t count : 31;                // 0xffc
    uint32_t flag : 1;
};

bool Table_141cbade0::BSBTreeFile_PGFSEDL_TryInsertAt(const Source_141cbade0* source, uint32_t index)
{
    uint32_t used = count;
    if (used < 30)
    {
        uint32_t tail = used - index;
        if (tail != 0)
        {
            Element_141cbade0* from = &elements[index];
            memmove_s(from + 1, tail << 7, from, tail << 7);
        }
        Element_141cbade0* slot = &elements[index];
        if (slot)
            BSTextureStreamer_NativeDesc_ctor(slot, source);
        count = used + 1;
        flag = 1;
        return true;
    }
    return false;
}
}   // namespace f4m_141cbade0

// @f4 0x141cbae60
// BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>::TryRemoveAt   bstbtreefile.h:1990
namespace f4m_141cbae70 {
// src: PC_PDB_2019 0x141cbae70

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;

    __forceinline uint64_t GetValue64() const {
        return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
    }
    __forceinline void SetValue64(uint64_t aVal) {
        uiFile = static_cast<uint32_t>(aVal);
        uiExt = static_cast<uint32_t>(aVal >> 32);
    }
    __forceinline FileID& operator=(const FileID& arOther) {
        SetValue64(arOther.GetValue64());
        return *this;
    }
    __forceinline bool operator==(const FileID& arOther) const {
        return GetValue64() == arOther.GetValue64();
    }
    __forceinline bool operator<(const FileID& arOther) const {
        return GetValue64() < arOther.GetValue64();
    }
    __forceinline bool operator>(const FileID& arOther) const {
        return GetValue64() > arOther.GetValue64();
    }
};

struct ID : FileID {
    uint32_t uiDir;

    __forceinline ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
    __forceinline bool operator==(const ID& arOther) const {
        return (uiDir == arOther.uiDir) & FileID::operator==(arOther);
    }
    __forceinline bool operator<(const ID& arOther) const {
        return (uiDir < arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator<(arOther));
    }
    __forceinline bool operator>(const ID& arOther) const {
        return (uiDir > arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator>(arOther));
    }
};

class Stream {
public:
    virtual ~Stream();
    uint32_t pad08;
    long uiRefCount;

    __forceinline void DecRef() {
        long expected = uiRefCount;
        long oldVal;
        long newVal;
        do {
            oldVal = expected;
            newVal = oldVal - 0x1000;
            expected = _InterlockedCompareExchange(&uiRefCount, newVal, oldVal);
        } while (expected != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete this;
        }
    }
};

namespace Archive2 {
namespace Index {
class Pager;
struct EntryHeader {
    BSResource::ID NameID;
    uint8_t DataFileIndex;
    uint8_t ChunkCount;
    uint16_t ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    void* StringName;

    Entry(const Entry& arOther);
    ~Entry();
    Entry& operator=(const Entry& arOther);
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

} // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    uint64_t HighBits;
    uint64_t LowBits;

    __forceinline const CDXInfoKey& GetKey() const { return *this; }
    __forceinline bool operator==(const CDXInfoKey& o) const {
        return HighBits == o.HighBits && LowBits == o.LowBits;
    }
    __forceinline bool operator<(const CDXInfoKey& o) const {
        return HighBits < o.HighBits || (HighBits == o.HighBits && LowBits < o.LowBits);
    }
    __forceinline bool operator>(const CDXInfoKey& o) const {
        return HighBits > o.HighBits || (HighBits == o.HighBits && LowBits > o.LowBits);
    }
};
namespace CDX { class Pager; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType;
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline uint64_t Low64() const {
        return (static_cast<uint64_t>(uiHeight) << 32) | uiWidth;
    }
    __forceinline uint64_t High64() const {
        return (static_cast<uint64_t>(uiUserKey) << 32) | uiFormat;
    }
    __forceinline bool operator==(const Info& o) const {
        return Low64() == o.Low64() && High64() == o.High64();
    }
    __forceinline bool operator<(const Info& o) const {
        return Low64() <= o.Low64() && (Low64() != o.Low64() || High64() < o.High64());
    }
    __forceinline bool operator>(const Info& o) const {
        return o < *this;
    }
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;

    __forceinline const Info& GetKey() const { return Key; }
};
}

class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;
        uint32_t uiVirtualIndex;

        __forceinline const BSResource::ID& GetKey() const { return ID; }
    };
};

} // namespace BSTextureArray

namespace BSGraphics {
struct TextureHeader {
    uint64_t ui64;
};
}

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID ID;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};
struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};
template <class Hdr>
struct NativeDesc : TextureDescHeader {
    Hdr Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    NativeDesc(const NativeDesc& arOther);
    const NativeDesc& operator=(const NativeDesc& arOther);

    __forceinline const BSResource::ID& GetKey() const { return ID; }
};
}

namespace BSStaticTriShapeDB {
namespace Index {
class Pager;
struct Entry {
    BSResource::ID NameID;
    uint32_t BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;

    Entry(const Entry& arOther);
    __forceinline ~Entry() {
        if (Stream) {
            Stream->DecRef();
        }
    }
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

namespace BSBTreeFile {

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree {
public:
    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };
};

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    static const uint32_t FooterOffset = PAGE_SIZE - sizeof(uint32_t);
    static const uint32_t MaxInteriorKeys = ((PAGE_SIZE - 12U) / (sizeof(Key) + sizeof(uint64_t))) & ~1U;
    static const uint32_t HalfInteriorKeys = MaxInteriorKeys / 2;

    struct InteriorNode {
        Key KeyA[MaxInteriorKeys];
        uint64_t uiPageIndexA[MaxInteriorKeys + 1];
    };

    static __forceinline uint32_t GetInteriorCount(const InteriorNode* apNode) {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(apNode) + FooterOffset);
    }
    static __forceinline void SetInteriorCount(InteriorNode* apNode, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(apNode) + FooterOffset) = auiCount;
    }
    static __forceinline uint32_t GetLeafCount(const void* apPage) {
        return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x7fffffffU;
    }
    static __forceinline void SetLeafCount(void* apPage, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(apPage) + FooterOffset) = auiCount | 0x80000000U;
    }

    static void MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount);
    static void ShiftRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void ShiftLeft(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void MoveLeft(InteriorNode* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount);
    static void MoveRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiDest, uint32_t auiCount);
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

private:
    static inline void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSrc, uint32_t auiSrcPos, uint32_t auiCount) {
        if (auiCount != 0) {
            Entry* pDest = apDest->EntryA + auiDestPos;
            Entry* pSrc = apSrc->EntryA + auiSrcPos;
            size_t bytes = uint32_t(auiCount * uint32_t(sizeof(Entry)));
            memcpy_s(pDest, bytes, pSrc, bytes);
        }
    }
    static __forceinline void ShiftRight(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p + 1, bytes, p, bytes);
        }
    }
    static __forceinline void ShiftLeft(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p, bytes, p + 1, bytes);
        }
    }

public:
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
bool PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::TryRemoveAt(LeafNode* __restrict apNode, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow) {
    typedef BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> EntryT;
    uint32_t count = GetLeafCount(apNode);
    if (auiPos < count) {
        --count;
        EntryT* p = apNode->EntryA + auiPos;
        arPrev = *p;
        p->~EntryT();
        ShiftLeft(apNode, auiPos, count);
        SetLeafCount(apNode, count);
        aruiUnderflow = count < HalfEntries ? 1U : 0U;
        return true;
    }
    return false;
}
}
}   // namespace f4m_141cbae70

// @f4 0x141cbaf10
// BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>::TryReplaceAt   bstbtreefile.h:1823
namespace f4m_141cbaf20 {
struct Slot_141cbaf20
{
    char data[128];
};

void BSTextureStreamer_NativeDesc_op_assign(void* dst, void* src);

bool BSBTreeFile_PGFSEDL_TryReplaceAt(Slot_141cbaf20* slots, void* first, uint32_t index, void* second)
{
    Slot_141cbaf20* slot = slots + index;
    BSTextureStreamer_NativeDesc_op_assign(second, slot);
    BSTextureStreamer_NativeDesc_op_assign(slot, first);
    return true;
}
}   // namespace f4m_141cbaf20

// @f4 0x141cbaf50
// BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>::Underflow   bstbtreefile.h:2015
namespace f4m_141cbaf60 {
namespace BSResource {
struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    ID& operator=(const ID& arID) {
        uiDir = arID.uiDir;
        const uint64_t uiKey = (static_cast<uint64_t>(arID.uiExt) << 32) | arID.uiFile;
        uiFile = static_cast<uint32_t>(uiKey);
        uiExt = static_cast<uint32_t>(uiKey >> 32);
        return *this;
    }

    uint32_t uiDir;
};
}  // namespace BSResource

namespace BSGraphics {
struct TextureHeader {
    uint8_t Data[0x60];
};
}  // namespace BSGraphics

namespace BSTextureStreamer {
template <class T>
struct NativeDesc {
    BSResource::ID kID;
    uint32_t uiReserved;
    T kHeader;
    uint64_t uiReserved2;
    const char* pName;
};
}  // namespace BSTextureStreamer

namespace BSBTreeFile {

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    // An interior page: the separating keys, then the child pages, then the key count.
    struct InteriorNode {
        Key KeyA[(PAGE_SIZE - 16) / (sizeof(Key) + 8)];
        uint64_t ChildA[(PAGE_SIZE - 16) / (sizeof(Key) + 8) + 1];
        uint32_t uiReserved;
        uint32_t uiFlags;
    };
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : public PageBasics<Key, PAGE_SIZE> {
    typedef typename PageBasics<Key, PAGE_SIZE>::InteriorNode InteriorNode;
    typedef Entry EntryType;

    enum {
        MAX_ENTRIES = (PAGE_SIZE - 4) / sizeof(Entry),
        MIN_ENTRIES = MAX_ENTRIES / 2
    };

    // A leaf page: the entries, then the entry count with the leaf bit on top.
    struct LeafNode {
        uint32_t GetCount() const { return uiFlags & 0x7FFFFFFF; }
        void SetCount(uint32_t auiCount) { uiFlags = auiCount | 0x80000000; }

        Entry EntryA[MAX_ENTRIES];
        uint8_t Pad[PAGE_SIZE - 4 - MAX_ENTRIES * sizeof(Entry)];
        uint32_t uiFlags;
    };

    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                               InteriorNode* __restrict apParent, uint32_t auiPos, uint32_t& aruiRemoved);

private:
    static void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSource, uint32_t auiSourcePos,
                           uint32_t auiCount) {
        if (auiCount) {
            const uint32_t uiSize = auiCount * sizeof(Entry);
            memcpy_s(&apDest->EntryA[auiDestPos], uiSize, &apSource->EntryA[auiSourcePos], uiSize);
        }
    }
};

}  // namespace BSBTreeFile

typedef BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096> TexturePolicy;

// src: PC_PDB_2019 0x141cbaf60
// Rebalances a leaf that fell below half full: borrow an entry from a sibling with spares, or merge with one and return
// the emptied page.
template <>
TexturePolicy::LeafNode* TexturePolicy::Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                                                  InteriorNode* __restrict apParent, uint32_t auiPos, uint32_t& aruiRemoved) {
    uint32_t uiLeft = apLeft ? apLeft->GetCount() : 0;
    uint32_t uiRight = apRight ? apRight->GetCount() : 0;
    uint32_t uiNode = apNode->GetCount();
    LeafNode* pResult = nullptr;
    if (uiRight > MIN_ENTRIES) {
        apParent->KeyA[auiPos] = apRight->EntryA[0].kID;
        MoveToNode(apNode, uiNode, apRight, 0, 1);
        const uint32_t uiRightCount = uiRight - 1;
        if (uiRightCount) {
            const uint32_t uiSize = uiRightCount * sizeof(EntryType);
            memmove_s(&apRight->EntryA[0], uiSize, &apRight->EntryA[1], uiSize);
        }
        apRight->SetCount(uiRightCount);
        apNode->SetCount(uiNode + 1);
        aruiRemoved = 2;
    } else if (uiLeft > MIN_ENTRIES) {
        const uint32_t uiLeftCount = uiLeft - 1;
        if (uiNode) {
            const uint32_t uiSize = uiNode * sizeof(EntryType);
            memmove_s(&apNode->EntryA[1], uiSize, &apNode->EntryA[0], uiSize);
        }
        MoveToNode(apNode, 0, apLeft, uiLeftCount, 1);
        apLeft->SetCount(uiLeftCount);
        apNode->SetCount(uiNode + 1);
        apParent->KeyA[auiPos - 1] = apLeft->EntryA[uiLeftCount - 1].kID;
        aruiRemoved = 1;
    } else if (uiRight) {
        MoveToNode(apNode, uiNode, apRight, 0, uiRight);
        apNode->SetCount(uiNode + uiRight);
        pResult = apRight;
    } else if (uiLeft) {
        MoveToNode(apLeft, uiLeft, apNode, 0, uiNode);
        apLeft->SetCount(uiNode + uiLeft);
        aruiRemoved = 1;
        pResult = apNode;
    }
    return pResult;
}
}   // namespace f4m_141cbaf60

// @f4 0x141cbb180
// BSBTreeFile::PageBasics<BSResource::ID,4096>::Underflow   bstbtreefile.h:643
namespace f4m_141cbb190 {
struct TreeKey {
    unsigned file;
    unsigned extension;
    unsigned directory;
    void copyFrom(const TreeKey& source) {
        memcpy_s(this, sizeof(*this), &source, sizeof(source));
    }
};

struct ArchiveTreePage {
    TreeKey keys[204];
    ArchiveTreePage* children[205];
    unsigned char reserved[4];
    unsigned count;
    
};
typedef ArchiveTreePage TreePage;

extern void BSBTreeFile_PageBasics_ShiftLeft(TreePage*, unsigned first, unsigned last);
extern void BSBTreeFile_PageBasics_ShiftRight(TreePage*, unsigned first, unsigned last);
extern void BSBTreeFile_PageBasics_MoveToNode(TreePage*, unsigned dest, const TreePage*, unsigned first, unsigned count);

enum ChangedSibling { NoSibling, LeftSibling, RightSibling };

TreePage* BSBTreeFile_PageBasics_Underflow(TreePage* left, TreePage* right, TreePage* page, unsigned child,
                        TreePage* parent, unsigned parentChild, ChangedSibling& changed)
{
    unsigned leftCount = left ? left->count : 0;
    unsigned rightCount = right ? right->count : 0;
    unsigned count = page->count;
    unsigned index = child - 1;
    TreePage* retired = 0;
    if (rightCount > 102) {
        unsigned last = rightCount - 1;
        unsigned tail = count - index - 1;
        if (tail) {
            unsigned keyBytes = tail * unsigned(sizeof(TreeKey));
            unsigned childBytes = tail * unsigned(sizeof(TreePage*));
            memmove_s(page->keys + index, keyBytes, page->keys + index + 1, keyBytes);
            memmove_s(page->children + index + 1, childBytes, page->children + index + 2, childBytes);
        }
        (page->keys + count)[-1].copyFrom(parent->keys[parentChild]);
        page->children[count] = right->children[0];
        parent->keys[parentChild].copyFrom(right->keys[0]);
        right->children[0] = right->children[1];
        BSBTreeFile_PageBasics_ShiftLeft(right, 0, last);
        right->count = last;
        changed = RightSibling;
    } else if (leftCount > 102) {
        unsigned last = leftCount - 1;
        unsigned separator = parentChild - 1;
        BSBTreeFile_PageBasics_ShiftRight(page, 0, index);
        page->children[1] = page->children[0];
        page->keys[0].copyFrom(parent->keys[separator]);
        page->children[0] = left->children[leftCount];
        parent->keys[separator].copyFrom(left->keys[last]);
        left->count = last;
        changed = LeftSibling;
    } else if (rightCount) {
        BSBTreeFile_PageBasics_ShiftLeft(page, index, count - 1);
        (page->keys + count)[-1].copyFrom(parent->keys[parentChild]);
        page->children[count] = right->children[0];
        BSBTreeFile_PageBasics_MoveToNode(page, count, right, 0, rightCount);
        page->count = count + rightCount;
        retired = right;
    } else if (leftCount) {
        unsigned dest = leftCount + 1;
        left->keys[leftCount].copyFrom((parent->keys + parentChild)[-1]);
        left->children[dest] = page->children[0];
        BSBTreeFile_PageBasics_MoveToNode(left, dest, page, 0, index);
        BSBTreeFile_PageBasics_MoveToNode(left, dest + index, page, child, count - child);
        left->count = leftCount + count;
        changed = LeftSibling;
        retired = page;
    }
    return retired;
}
}   // namespace f4m_141cbb190

// @f4 0x141cbb4b0
// BSTextureStreamer::zlibStreamDetail::Uninitialize   bstexturestreamer.cpp:312
namespace f4m_141cbb4c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void inflateEnd(void*);

void BSTextureStreamer_zlibStreamDetail_Uninitialize(Object* apArg1)
{
    inflateEnd(&apArg1->m10);
}
}   // namespace f4m_141cbb4c0

// @f4 0x141cbb4c0
// BSTextureStreamer::Manager::Unschedule   bstexturestreamer.cpp:1145
namespace f4m_141cbb4d0 {
struct Object;

struct Object
{
	char pad00[0x98d98];
	unsigned __int64 u98d98;
};

unsigned __int64 BSTIntrusiveRBTree_Iterate(unsigned __int64);
void BSTIntrusiveRBTree_Remove(unsigned __int64);

void BSTextureStreamer_Manager_Unschedule(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1 == apThis->u98d98)
	{
	unsigned __int64 r0 = BSTIntrusiveRBTree_Iterate(auiArg1);
	apThis->u98d98 = r0;
	}
	BSTIntrusiveRBTree_Remove(auiArg1);
}
}   // namespace f4m_141cbb4d0

// @f4 0x141cbb500
// BSTextureStreamer::Manager::WaitForStreamedHandle   bstexturestreamer.cpp:1931
namespace f4m_141cbb510 {
class NiTexture;
template<class T> class NiPointer;
namespace BSTextureDB { struct DBTraits; }

namespace BSResource {
    enum ErrorCode { kNone, kNotExist };
    struct FileID { unsigned int uiFile, uiExt; };
    struct ID : FileID { unsigned int uiDir; };
    struct EntryBase {
        ID NameID;
        long Ctrl;
    };
    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase*);
    };
    template<class T, class Args> class Entry : public EntryBase {};
    template<class Traits> class EntryDB;
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class E, class DB> class RHandleType {
    public:
        E* pEntry;
    };
    template<class E> class EntryQueue {
    public:
        void Push(E*);
        char pad[24];
    };
}
static __forceinline bool Pending_141cbb510(const void* owner, BSResource::EntryBase* e)
{
    if (!owner) return false;
    unsigned int s = (unsigned int)e->Ctrl & 0x70000000u;
    if (s == 0x20000000u || s == 0x10000000u) return true;
    return false;
}

namespace BSTextureStreamer {
    typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
    typedef BSResource::Entry<NiPointer<NiTexture>,
        BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
    typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;
    struct TextureEscalateRequest { TextureHandle handle; };
}

namespace BSResource {
    template<> class EntryDB<BSTextureDB::DBTraits> {
    public:
        char pad[0x22700];
        EntryQueue<BSTextureStreamer::TextureEntry> releaseQueues[64];
        volatile uint32_t releaseCount;
    };
}
extern BSTextureStreamer::TextureDB* DAT_1458d0800;

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        void Add(T*);
        char pad[0x400];
    };
    template<class T, unsigned int N, unsigned int M> class ObjMultiProdCons {
    public:
        PtrMultiProdCons<T, 2 * N, M> used;
        PtrMultiProdCons<T, 2 * N, M> free;
    };
}

struct RingQueue_141cb8160;
void* RingQueuePop_141cb8160(RingQueue_141cb8160*);

class BSEventFlag {
public:
    HANDLE hEvent;
};

namespace BSTextureStreamer {
    class Manager {
    public:
        BSResource::ErrorCode WaitForStreamedHandle(const TextureHandle& arHandle);
        char pad0[0x98580];
        BSTLocklessQueue::ObjMultiProdCons<TextureEscalateRequest, 32, 0> EscalateQueue;
        char pad1[0x98da0 - 0x98d80];
        BSEventFlag HasWork;
        BSEventFlag AnyTextureComplete;
        char pad2[0x99a50 - 0x98db0];
        bool bRun;
    };
}

// src: PC_PDB_2019 0x141cbb510
BSResource::ErrorCode BSTextureStreamer::Manager::WaitForStreamedHandle(const TextureHandle& arHandle)
{
    bool escalated = false;
    while (true) {
        if (!Pending_141cbb510(arHandle.pEntry, arHandle.pEntry)) break;
        if (!escalated) {
            TextureEscalateRequest* request = static_cast<TextureEscalateRequest*>(
                RingQueuePop_141cb8160(reinterpret_cast<RingQueue_141cb8160*>(&EscalateQueue.free)));
            escalated = request != 0;
            if (escalated) {
                TextureEntry* entry = arHandle.pEntry;
                _InterlockedIncrement(&entry->Ctrl);
                TextureEntry* old = request->handle.pEntry;
                if (entry != old) {
                    request->handle.pEntry = entry;
                    if (old) {
                        TextureDB* db = DAT_1458d0800;
                        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(old)) {
                            unsigned int i = db->releaseCount + 0x3f;
                            db->releaseQueues[i & 0x3f].Push(old);
                        }
                    }
                }
                EscalateQueue.used.Add(request);
                SetEvent(HasWork.hEvent);
            }
        }
        if (bRun) {
            SetEvent(HasWork.hEvent);
            WaitForSingleObjectEx(AnyTextureComplete.hEvent, 16u, FALSE);
        }
    }
    bool missing = false;
    if (arHandle.pEntry) {
        unsigned int state = 0x70000000 & arHandle.pEntry->Ctrl;
        missing = state == 0x50000000 || state == 0;
    }
    return missing ? BSResource::kNotExist : BSResource::kNone;
}
}   // namespace f4m_141cbb510

// @f4 0x141cbb690
// BSTObjectArena<BSTextureStreamer::TextureRequest,BSTObjectArenaHeapAlloc,512>::begin   bstobjectarena.h:555
namespace f4m_141cbb6a0 {
struct Page
{
    unsigned char data[0x22000];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x22000 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141cbb6a0

// @f4 0x141cbb770
// std::unique_ptr<BSTextureStreamer::StreamDetailI,std::default_delete<BSTextureStreamer::StreamDetailI> >::reset   memory:1432
namespace f4m_141cbb780 {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_reset(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace f4m_141cbb780

// @f4 0x141cbb7b0
// BSTextureStreamer::Manager::zscrapAllocate   bstexturestreamer.cpp:1118
namespace f4m_141cbb7c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ScrapHeap_Allocate(void*, uint32_t, uint32_t);

void BSTextureStreamer_Manager_zscrapAllocate(void*, uint32_t value2, uint32_t value3)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), value2 * value3, 8);
}
}   // namespace f4m_141cbb7c0

// @f4 0x141cbb810
// BSTextureStreamer::Manager::zscrapDeallocate   bstexturestreamer.cpp:1126
namespace f4m_141cbb820 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTextureStreamer_Manager_zscrapDeallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141cbb820

// @f4 0x142af46d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142af46e0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142af46e0

// @f4 0x142af46e0
// BSTextureStreamer::`dynamic initializer for 'DDSEXT''   bstexturestreamer.cpp:1078
namespace f4m_142af46f0 {
extern unsigned char DDSEXT_f[];
void BSResource_ID_ctor(void*, const char*);

void BSTextureStreamer_init_DDSEXT()
{
    BSResource_ID_ctor(DDSEXT_f, ".dds");
}
}   // namespace f4m_142af46f0

// @f4 0x142af4700
// BSTextureStreamer::`dynamic initializer for 'DDXEXT''   bstexturestreamer.cpp:1079
namespace f4m_142af4710 {
struct ResourceId
{
    uint32_t fileHash;
    uint32_t extension;
    uint32_t directoryHash;
};

extern ResourceId DDXEXT_f;
ResourceId* BSResource_ID_ctor(ResourceId* id, const char* path);

ResourceId* BSTextureStreamer_init_DDXEXT()
{
    return BSResource_ID_ctor(&DDXEXT_f, ".ddx");
}
}   // namespace f4m_142af4710

// @f4 0x142af4720
// BSTextureStreamer::`dynamic initializer for 'GNFEXT''   bstexturestreamer.cpp:1080
namespace f4m_142af4730 {
extern unsigned char GNFEXT_f[];
void BSResource_ID_ctor(void*, const char*);

void BSTextureStreamer_init_GNFEXT()
{
    BSResource_ID_ctor(GNFEXT_f, ".gnf");
}
}   // namespace f4m_142af4730

// @f4 0x142af4740
// BSTextureStreamer::`dynamic initializer for 'TDXEXT''   bstexturestreamer.cpp:1077
namespace f4m_142af4750 {
extern unsigned char TDXEXT_f[];
void BSResource_ID_ctor(void*, const char*);

void BSTextureStreamer_init_TDXEXT()
{
    BSResource_ID_ctor(TDXEXT_f, ".tdx");
}
}   // namespace f4m_142af4750

// @f4 0x142bfe4f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bfe500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfe500
