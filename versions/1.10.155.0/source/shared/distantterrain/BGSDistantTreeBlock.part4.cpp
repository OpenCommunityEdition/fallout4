#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include "BSFixedString.h"
#include <Windows.h>

// @f4 0x1407af6d0
// BGSBttDB::DBTraits::Destroy   bgsdistanttreeblock.cpp:712
namespace f4m_1407af6e0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct WaypointList {
    void BSTScatterTableBase_dtor();
};

struct WaypointMap {
    void BSTScatterTableBase_dtor_2();
};

struct PatrolData {
    __forceinline ~PatrolData() {
        map.BSTScatterTableBase_dtor_2();
        list.BSTScatterTableBase_dtor();
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    static void operator delete(void* memory) { GetMemoryManager()->Deallocate(memory, false); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint8_t unk14[0xc];
    WaypointList list;
    uint8_t unk21[0x2f];
    WaypointMap map;
};

struct PatrolHolder {
    void BGSBttDB_DBTraits_Destroy();

    PatrolData* data;
};

// Destroys the patrol data and clears the pointer.
void PatrolHolder::BGSBttDB_DBTraits_Destroy() {
    PatrolData* current = data;
    if (current) {
        delete current;
    }
    data = 0;
}
}   // namespace f4m_1407af6e0

// @f4 0x1407af780
// BGSBttDB::DBTraits::IsReleasable   bgsdistanttreeblock.cpp:718
namespace f4m_1407af790 {
// Always true (a trivial override).
bool BGSBttDB_DBTraits_IsReleasable()
{
    return true;
}
}   // namespace f4m_1407af790

// @f4 0x1407af790
// BGSBttDB::InitSDM   bgsdistanttreeblock.cpp:724
namespace f4m_1407af7a0 {
extern "C" void BSResource_GetLocationRoot(void* self, int32_t value);
extern "C" void* BSResource_EntryDB_ctor(void* self);
extern "C" void BSResource_RegisterDBForExtension(uint32_t value, void* ptr);

extern "C" void* DAT_145a1cc18;
extern "C" uint8_t DAT_145a1cc20;
extern "C" uint32_t DAT_145a1cc0c;

extern "C" void BGSBttDB_InitSDM()
{
    uint64_t local;
    BSResource_GetLocationRoot(&local, 0);
    void* ptr = DAT_145a1cc18;
    if (ptr == nullptr) {
        ptr = BSResource_EntryDB_ctor(&DAT_145a1cc20);
        DAT_145a1cc18 = ptr;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x100) = local;
    BSResource_RegisterDBForExtension(DAT_145a1cc0c, DAT_145a1cc18);
}
}   // namespace f4m_1407af7a0

// @f4 0x1407af7f0
// BGSBttDB::KillSDM   bgsdistanttreeblock.cpp:734
namespace f4m_1407af800 {
extern "C" void BSResource_UnregisterDBExtension(uint32_t a, void* b);
extern "C" void BSResource_EntryBucketQueue_Process(void* self, void* arg);
extern "C" uint32_t DAT_145a1cc0c;
extern "C" void* DAT_145a1cc18;

extern "C" void BGSBttDB_KillSDM()
{
    uint64_t local;
    BSResource_UnregisterDBExtension(DAT_145a1cc0c, &local);
    uint8_t* base = static_cast<uint8_t*>(DAT_145a1cc18) + 0x100;
    uint64_t slot = reinterpret_cast<uint64_t>(base);
    uint8_t* rdi = base + 0x22600;
    uint64_t count = 0x80;
    do {
        BSResource_EntryBucketQueue_Process(rdi, &slot);
        --count;
    } while (count != 0);
    void* rcx = DAT_145a1cc18;
    if (rcx != nullptr) {
        void** vtbl = *static_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0])(rcx, 0);
        DAT_145a1cc18 = nullptr;
    }
}
}   // namespace f4m_1407af800

// @f4 0x1407af870
// BGSBttDB::Request   bgsdistanttreeblock.cpp:751
namespace f4m_1407af880 {
// BGSBttDB::Request, 0x1407af880 (408 bytes).
// Stand-ins for the BSResource types of BGSDistantTreeBlock.cpp (none of them is in include/ yet).

class BGSTerrainNode;
class BGSTerrainManager;
class BGSDistantTreeBlock;

enum ErrorCode
{
    EC_SUCCESS = 0,
    EC_NOTFOUND = 1,
    EC_BUSY = 6
};

// BSResource::ID
struct BSResourceID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

// BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock*, ...>>: one entry pointer
struct TreeBlockHandle
{
    BGSDistantTreeBlock* pEntry;
};

// BGSBttDB::DBTraits::ArgsType
struct TreeBlockArgs
{
    BGSTerrainNode* pNode;
    int iLevel;
};

// BSResource::REntryCache<EntryCacheTraits<BGSDistantTreeBlock*, ...>>: only its address is used
struct TreeBlockEntryCache
{
    void* unk00;
};

// src: PC_PDB_2019 (EntryDBBase<EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits>>>: 0x80 bytes after
// the IEntryDB part of EntryDB). Q14: the entry cache is a member of EntryDB right after this part; it is named here
// so that Request reaches it from its own this pointer.
class TreeBlockEntryDBBase
{
public:
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    unsigned __int64 unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    TreeBlockEntryCache Cache;

    __forceinline ErrorCode Request(TreeBlockHandle& arResult, BSResourceID* pID, const char* apPath, TreeBlockArgs& arArgs);
};

// src: PC_PDB_2019 (EntryDB<BGSBttDB::DBTraits>: the IEntryDB base part, 0x100 bytes, layout not read yet; then
// the EntryDBBase part at +0x100)
class TreeBlockEntryDB
{
public:
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    unsigned __int64 unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    unsigned __int64 unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    unsigned __int64 unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    TreeBlockEntryDBBase Base;
};

extern void (*DAT_1436d8c38)();
BSResourceID* BSResource_ID_ctor(BSResourceID* pID, const char* apPath);
void BGSTerrainUtils_BuildTreeMeshFileName(char* apName, unsigned int auiSize, const char* apEditorID, short asCellX, short asCellY, int aiLevel);
BGSDistantTreeBlock* BSResource_REntryCache_AcquireIfExist(TreeBlockEntryCache* pCache, const BSResourceID* pID);
BGSDistantTreeBlock* BSResource_REntryCache_Acquire(TreeBlockEntryCache* pCache, const BSResourceID* pID, const void* apFunctor);
void BSResource_SDirectory2_GetReader(void** apReader);
bool BSResource_SDirectory2_Exists(void* pCursor, const BSResourceID* pID);
void SDirectory2_HandlePolicy_ReleaseReader(void* pCursor);
void BSResource_RHandleType_op_assign(TreeBlockHandle* pHandle, BGSDistantTreeBlock* pEntry);
ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(TreeBlockEntryDBBase* pBase, BGSDistantTreeBlock* pEntry, int* pAction, unsigned int auiFlags);
ErrorCode BSResource_EntryDBBase_QueueToStreamer(TreeBlockEntryDBBase* pBase, const char* apName, BGSDistantTreeBlock* pEntry, unsigned int auiFlags, const TreeBlockArgs* pArgs);

// The body of EntryDBBase::Request, inlined into BGSBttDB::Request below.
__forceinline ErrorCode TreeBlockEntryDBBase::Request(TreeBlockHandle& arResult, BSResourceID* pID, const char* apPath, TreeBlockArgs& arArgs)
{
    ErrorCode e = EC_NOTFOUND;
    BGSDistantTreeBlock* pEntry = BSResource_REntryCache_AcquireIfExist(&Cache, pID);
    if (pEntry == nullptr)
    {
        // BSTSmartPointer<SDirectory2::Cursor> (pointer-sized); its destructor is the ReleaseReader call below
        void* pReader;
        BSResource_SDirectory2_GetReader(&pReader);
        if (BSResource_SDirectory2_Exists(pReader, pID))
        {
            // the retrieve lambda captures the reader smart pointer by reference: the closure is that one pointer
            void* Retrieve = &pReader;
            pEntry = BSResource_REntryCache_Acquire(&Cache, pID, &Retrieve);
        }
        SDirectory2_HandlePolicy_ReleaseReader(pReader);
    }
    if (pEntry)
    {
        if (arResult.pEntry == pEntry)
            BSResource_RHandleType_op_assign(&arResult, nullptr);

        int iAction = 0;
        e = BSResource_EntryDBBaseUtil_RequestEntryAction(this, pEntry, &iAction, 0);
        BSResource_RHandleType_op_assign(&arResult, pEntry);
        if (iAction == 1)
            e = BSResource_EntryDBBase_QueueToStreamer(this, apPath, pEntry, 0, &arArgs);

        if (e == EC_BUSY)
            DAT_1436d8c38();
    }
    return e;
}

// src: PC_PDB_2019 (class BGSTerrainManager: constructed with the TESWorldSpace*)
class BGSTerrainManager
{
public:
    void* unk00;
    TESForm* pWorld;
};

// src: PC_PDB_2019 (class BGSTerrainNode, 80 bytes; the five handles are BSResource::RHandleType<...> objects,
// each one entry pointer: BGSTerrainChunk, BGSDistantObjectBlock, BGSDistantTreeBlock, BGSTerrainChunk, BGSDistantObjectBlock)
class BGSTerrainNode
{
public:
    BGSTerrainManager* pManager;
    void* ChunkHandle;
    void* BlockHandle;
    void* TreeHandle;
    void* MapChunkHandle;
    void* MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;
};

extern TreeBlockEntryDB* DAT_145a1cc18;

namespace BGSBttDB
{
// src: PC_PDB_2019 0x1407af880
ErrorCode Request(TreeBlockHandle& arResult, BGSTerrainNode* apNode, int aiLevel, short asCellX, short asCellY)
{
    char name[0x104];
    BGSTerrainUtils_BuildTreeMeshFileName(name, 0x104, apNode->pManager->pWorld->GetFormEditorID(), asCellX, asCellY, aiLevel);

    TreeBlockArgs kArgs;
    kArgs.pNode = apNode;
    kArgs.iLevel = aiLevel;

    TreeBlockEntryDB* pDB = DAT_145a1cc18;

    BSResourceID kID;
    BSResourceID* pID = BSResource_ID_ctor(&kID, name + 5);

    ErrorCode ec = pDB->Base.Request(arResult, pID, name + 5, kArgs);
    if (ec != EC_SUCCESS && ec != EC_BUSY)
        BSResource_RHandleType_op_assign(&arResult, nullptr);
    return ec;
}
}
}   // namespace f4m_1407af880

// @f4 0x1407afa10
// BGSDistantTreeBlock::BGSDistantTreeBlock   bgsdistanttreeblock.cpp:48
namespace f4m_1407afa20 {
// addr: 0x1407afa20
// src: public symbol names and reasoned layout

extern const unsigned char DAT_143749114[];
extern const unsigned char DAT_143749118[];
extern uint32_t BGSDistantTreeBlock_uiLevel;
extern void BSTArrayHeapAllocator_ctor(void* p);
extern void BSTArrayBase_ctor(void* p);

struct Table_1407afa20 {
    uint8_t head[0xc];
    uint8_t a[8];
    uint32_t b;
    const void* alloc;
    uint8_t mid[8];
    uint8_t c[8];
    Table_1407afa20(const void* p) {
        alloc = p;
        *(uint64_t*)a = 0;
        b = 0;
        *(uint64_t*)c = 0;
    }
};

struct Alloc_1407afa20 {
    BSTArrayHeapAllocator a;
    Alloc_1407afa20() { BSTArrayHeapAllocator_ctor(this); }
};

struct Base_1407afa20 {
    BSTArrayBase a;
    Base_1407afa20() { BSTArrayBase_ctor(this); }
};

struct TreeBlock_1407afa20 {
    Alloc_1407afa20 allocator;
    Base_1407afa20 base;
    uint8_t pad14[4];
    Table_1407afa20 t1;
    Table_1407afa20 t2;
    void* f78;
    uint16_t f80;
    uint8_t f82;
    TreeBlock_1407afa20(void* node, uint32_t level);
};

TreeBlock_1407afa20::TreeBlock_1407afa20(void* node, uint32_t level)
    : t1(DAT_143749114), t2(DAT_143749118) {
    f78 = node;
    f80 = 0;
    f82 = 1;
    BGSDistantTreeBlock_uiLevel = level;
}
}   // namespace f4m_1407afa20

// @f4 0x1407afaa0
// BGSDistantTreeBlock::~BGSDistantTreeBlock   bgsdistanttreeblock.cpp:54
namespace f4m_1407afab0 {
extern "C" void BSTScatterTableBase_dtor_2(void* self);
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);

extern "C" void BGSDistantTreeBlock_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_dtor_2(p + 0x50);
    BSTScatterTableBase_dtor(p + 0x20);
    if (*reinterpret_cast<void**>(p) != nullptr) {
        BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(p));
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0;
    }
    BSTArrayBase_dtor(p + 0x10);
    BSTArrayHeapAllocator_dtor(p);
}
}   // namespace f4m_1407afab0

// @f4 0x1407afe00
// BGSDistantTreeBlock::AddType   bgsdistanttreeblock.cpp:280
namespace f4m_1407afe10 {
// The thread's current memory context.
extern __declspec(thread) uint32_t etMemContextS;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& item);

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

class BGSDistantTreeBlock
{
public:
    struct TreeType
    {
        char data[0x28];
    };

    static void AddType(const TreeType& type);

private:
    static void AllocateStaticDataForTreeType(TreeType& type);
};

// The registered tree types.
extern BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator> BGSDistantTreeBlock_TreeTypes;

// src: PC_PDB_2019 0x1407afe10
void BGSDistantTreeBlock::AddType(const TreeType& type)
{
    uint32_t previousContext = etMemContextS;
    etMemContextS = 0x53;
    BGSDistantTreeBlock_TreeTypes.Add(type);
    AllocateStaticDataForTreeType(BGSDistantTreeBlock_TreeTypes[BGSDistantTreeBlock_TreeTypes.size - 1]);
    etMemContextS = previousContext;
}
}   // namespace f4m_1407afe10

// @f4 0x1407b0030
// BGSDistantTreeBlock::OnLoadFinished   bgsdistanttreeblock.cpp:318
namespace f4m_1407b0040 {
struct Local10;
struct Local8;
struct Object;
struct Type3_78;

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Object
{
	char pad00[0x78];
	Type3_78* p78;
	unsigned char u80;
};

struct Type3_78
{
	unsigned __int64 u0;
	char pad08[0x40];
	short u48;
	short u4a;
};

extern __declspec(thread) unsigned int etMemContextS;
void BGSTerrainManager_SetNeedsImmediateUpdate(unsigned __int64, void*, void*);

void BGSDistantTreeBlock_OnLoadFinished(Object* apThis)
{
	Local8 kLocal8;
	Local10 kLocal10;
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x53;
	apThis->u80 = 1;
	Type3_78* v1 = apThis->p78;
	kLocal8.u0 = apThis->p78->u4a;
	kLocal10.u0 = v1->u48;
	BGSTerrainManager_SetNeedsImmediateUpdate(v1->u0, &kLocal10, &kLocal8);
	etMemContextS = v0;
}
}   // namespace f4m_1407b0040

// @f4 0x1407b0390
// BGSDistantTreeBlock::Detach   bgsdistanttreeblock.cpp:326
namespace f4m_1407b03a0 {
void BGSDistantTreeBlock_ClearTrees();

void BGSDistantTreeBlock_Detach(void)
{
    BGSDistantTreeBlock_ClearTrees();
    return;
}
}   // namespace f4m_1407b03a0

// @f4 0x1407b03a0
// BGSDistantTreeBlock::CompressInstance   bgsdistanttreeblock.cpp:643
namespace f4m_1407b03b0 {
struct Object;
struct Arg1;

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	unsigned int u14;
	char pad18[0x4];
	unsigned char u1c;
};

struct Arg1
{
	unsigned int u0;
	unsigned short u4;
	unsigned short u6;
	unsigned short u8;
	unsigned short ua;
	unsigned short uc;
	unsigned char ue;
};

unsigned short BSUtilities_ConvertFloatToHalf(float);

void BGSDistantTreeBlock_CompressInstance(Object* apThis, Arg1* apArg1)
{
	unsigned short r0 = BSUtilities_ConvertFloatToHalf(apThis->f0);
	apArg1->u4 = (unsigned short)r0;
	unsigned __int64 v0 = r0;
	unsigned short r1 = BSUtilities_ConvertFloatToHalf(apThis->f4);
	apArg1->u6 = (unsigned short)r1;
	unsigned __int64 v1 = r1;
	unsigned short r2 = BSUtilities_ConvertFloatToHalf(apThis->f8);
	apArg1->u8 = (unsigned short)r2;
	unsigned __int64 v2 = r2;
	unsigned short r3 = BSUtilities_ConvertFloatToHalf(apThis->f10);
	apArg1->uc = (unsigned short)r3;
	unsigned __int64 v3 = r3;
	float v4 = apThis->fc;
	unsigned short r4 = BSUtilities_ConvertFloatToHalf(v4);
	apArg1->ua = (unsigned short)r4;
	apArg1->u0 = apThis->u14;
	unsigned char v5 = apThis->u1c;
	apArg1->ue = (unsigned char)v5;
}
}   // namespace f4m_1407b03b0

// @f4 0x1407b0420
// BGSDistantTreeBlock::ExpandInstance   bgsdistanttreeblock.cpp:655
namespace f4m_1407b0430 {
float BSUtilities_ConvertHalfToFloat(uint32_t);

uint32_t BGSDistantTreeBlock_ExpandInstance(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x4);
    const float callResult1 = BSUtilities_ConvertHalfToFloat(static_cast<uint32_t>(value1));
    *reinterpret_cast<float*>(arg2) = callResult1;
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(arg1 + 0x6);
    const float callResult2 = BSUtilities_ConvertHalfToFloat(static_cast<uint32_t>(value4));
    *reinterpret_cast<float*>(arg2 + 0x4) = callResult2;
    const uint16_t value7 = *reinterpret_cast<const uint16_t*>(arg1 + 0x8);
    const float callResult3 = BSUtilities_ConvertHalfToFloat(static_cast<uint32_t>(value7));
    *reinterpret_cast<float*>(arg2 + 0x8) = callResult3;
    const uint16_t value10 = *reinterpret_cast<const uint16_t*>(arg1 + 0xc);
    const float callResult4 = BSUtilities_ConvertHalfToFloat(static_cast<uint32_t>(value10));
    *reinterpret_cast<float*>(arg2 + 0x10) = callResult4;
    const uint16_t value13 = *reinterpret_cast<const uint16_t*>(arg1 + 0xa);
    const float callResult5 = BSUtilities_ConvertHalfToFloat(static_cast<uint32_t>(value13));
    *reinterpret_cast<float*>(arg2 + 0xc) = callResult5;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg1);
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = value16;
    const uint8_t value18 = *reinterpret_cast<const uint8_t*>(arg1 + 0xe);
    *reinterpret_cast<uint8_t*>(arg2 + 0x1c) = static_cast<uint8_t>(static_cast<uint32_t>(value18));
    return static_cast<uint32_t>(value18);
}
}   // namespace f4m_1407b0430

// @f4 0x1407b0930
// BGSDistantTreeBlock::UpdateShaderProperties   bgsdistanttreeblock.cpp:571
namespace f4m_1407b0940 {
extern "C" void BGSDistantTreeBlock_SetupInstanceVB(void* self, void* item);

struct Cls_1407b0940 {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

struct Cls_1407b0940_item {
    void* unk00;
    uint8_t unk08[0x1c];
    uint8_t unk24;
};

struct Cls_1407b0940_sub {
    uint8_t unk00[0x180];
    uint32_t unk180;
};

extern "C" void BGSDistantTreeBlock_UpdateShaderProperties(Cls_1407b0940* self)
{
    uint32_t i = 0;
    if (self->count <= i) {
        return;
    }
    do {
        Cls_1407b0940_item* item = static_cast<Cls_1407b0940_item*>(self->data[i]);
        if (item->unk24 == 0) {
            Cls_1407b0940_sub* sub = static_cast<Cls_1407b0940_sub*>(item->unk00);
            if (sub != nullptr && sub->unk180 > 0) {
                void** vtbl = *reinterpret_cast<void***>(sub);
                reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x238 / 8])(sub, 0);
                BGSDistantTreeBlock_SetupInstanceVB(self, item);
            }
        }
        ++i;
    } while (i < self->count);
}
}   // namespace f4m_1407b0940

// @f4 0x1407b09b0
// BGSDistantTreeBlock::UpdateTreeVisibility   bgsdistanttreeblock.cpp:586
namespace f4m_1407b09c0 {
// A part of a base object: flags at +0x108 (bit 0).
struct B09C0Part {
    char unk000[0x108];   // 000
    uint8_t flags;        // 108
};

// The type data of a base object: its kind at +0x44.
struct B09C0TypeData {
    char unk00[0x44];     // 00
    uint8_t kind;         // 44
};

// A base object: form flags at +0x10 (bits 5 and 11) and type data at +0xB8; slot 140 (vtable offset 0x460) gives
// its part.
class B09C0Base {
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
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual B09C0Part* GetPart();  // 140

    char unk08[0x08];             // 08
    uint32_t flags;               // 10
    char unk14[0xA4];             // 14
    B09C0TypeData* typeData;      // B8
};

// A form as looked up: slot 51 (vtable offset 0x198) gives its base object.
class B09C0Form {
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
    virtual B09C0Base* GetBase();  // 51
};

// A slot of a group (16 bytes): the form id and a cached flag at +0x0E.
struct B09C0Slot {
    uint32_t formID;      // 00
    char unk04[0x0A];     // 04
    uint8_t flag;         // 0E
    char unk0F[0x01];     // 0F
};

// A group of slots: the slots at +0x08, their count at +0x18 and a dirty flag at +0x24.
struct B09C0Group {
    char unk00[0x08];     // 00
    B09C0Slot* slots;     // 08
    char unk10[0x08];     // 10
    uint32_t count;       // 18
    char unk1C[0x08];     // 1C
    uint8_t clean;        // 24
};

// The owner of the groups: the groups, their count and a clean flag at +0x82.
struct B09C0Owner {
    B09C0Group** groups;  // 00
    char unk08[0x08];     // 08
    uint32_t count;       // 10
    char unk14[0x6E];     // 14
    uint8_t clean;        // 82
};

// The data handler: the number of loaded files at +0xFD0.
struct B09C0DataHandler {
    char unk000[0xFD0];   // 000
    uint32_t fileCount;   // FD0
};

extern B09C0DataHandler* DAT_1458cf080;  // the data handler

B09C0Form* TESForm_GetFormByNumericID(uint32_t formID);  // looks a form up

// Whether a bit is set.
inline bool B09C0Bit(uint32_t value, int bit)
{
    return (value >> bit) & 1;
}

// src: reasoned name (refreshes cached slot flags; the real name is not known yet).
// For every slot of every group: finds the slot's base object (trying the form id under each loaded file index), then
// sets the slot's flag when the base is of kind 8 without its part's bit 0, or has form flag 11 or 5. A changed flag
// marks the group dirty; any set flag marks the owner dirty.
void BGSDistantTreeBlock_UpdateTreeVisibility(B09C0Owner* owner)
{
    for (uint32_t i = 0; i < owner->count; ++i) {
        B09C0Group* group = owner->groups[i];
        for (uint32_t j = 0; j < group->count; ++j) {
            B09C0Slot* slot = &group->slots[j];
            B09C0Base* base = NULL;
            for (uint32_t file = 0; file < DAT_1458cf080->fileCount && !base; ++file) {
                B09C0Form* form = TESForm_GetFormByNumericID((slot->formID & 0xFFFFFF) | (file << 24));
                base = form ? form->GetBase() : NULL;
            }
            const uint8_t old = slot->flag;
            bool flag = false;
            if (base) {
                if (base->GetPart() && !B09C0Bit(base->GetPart()->flags, 0)) {
                    if (base->typeData->kind == 8) {
                        flag = true;
                    }
                }
                if (B09C0Bit(base->flags, 11) || B09C0Bit(base->flags, 5)) {
                    flag = true;
                }
            }
            if (static_cast<uint8_t>(flag) != old) {
                slot->flag = flag;
                group->clean = 0;
            }
            if (flag) {
                owner->clean = 0;
            }
        }
    }
}
}   // namespace f4m_1407b09c0

// @f4 0x1407b0b40
// BGSDistantTreeBlock::CullTrees   bgsdistanttreeblock.cpp:633
namespace f4m_1407b0b50 {
struct Cls_1407b0b50 {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" void BGSDistantTreeBlock_CullTrees(Cls_1407b0b50* self, uint8_t flag)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->data[i];
            void* obj = *reinterpret_cast<void**>(item);
            if (obj != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(obj);
                typedef void (*Fn)(void*, uint8_t);
                Fn fn = reinterpret_cast<Fn>(vtbl[0x2d]);
                fn(obj, flag);
            }
            ++i;
        } while (i < self->count);
    }
}
}   // namespace f4m_1407b0b50

// @f4 0x1407b0fc0
// BGSDistantTreeBlock::AllocateStaticDataForTreeType   bgsdistanttreeblock.cpp:101
namespace f4m_1407b0fd0 {
extern __declspec(thread) unsigned etMemContextS;
struct ScrapHeap {
  void *ScrapHeap_Allocate(size_t bytes, size_t alignment);
  void ScrapHeap_Deallocate(void *);
};
struct MemoryManager {
  void MemoryManager_UpdateInitState(unsigned *);
  ScrapHeap *MemoryManager_GetThreadScrapHeap();
};
extern unsigned DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
struct Point {
  float x, y, z;
  Point &operator=(const Point &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  Point(float x, float y, float z) : x(x), y(y), z(z) {}
};
struct TexCoord {
  float u, v;
  void set(float a, float b) {
    u = a;
    v = b;
  }
};
struct Geometry {
  virtual ~Geometry();
  virtual void DeleteThis();
  long references;
  unsigned release() {
    unsigned remaining = _InterlockedDecrement(&references);
    if (!remaining)
      DeleteThis();
    return remaining;
  }
};
extern Geometry *BSGraphics_Utility_CreateTriShape(unsigned triangles, unsigned short *indices,
                               unsigned vertices, Point *positions,
                               TexCoord *uv, void *, void *, void *, void *,
                               void *, void *, void *, void *, void *, void *,
                               bool);
struct GeometryRef {
  Geometry *ptr;
  void operator=(Geometry *mesh) {
    Geometry *old = ptr;
    if (old != mesh) {
      if (mesh)
        _InterlockedIncrement(&mesh->references);
      ptr = mesh;
      if (old)
        old->release();
    }
  }
};
struct CrossedQuads {
  unsigned flags;
  float width, height, left, top, right, bottom;
  GeometryRef geometry;
};

void BGSDistantTreeBlock_AllocateStaticDataForTreeType(CrossedQuads *quads) {
  Point *positions;
  TexCoord *uv;
  unsigned short *indices;
  MemoryContext context(83);
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
  ScrapHeap *heap = DAT_1438cc980.MemoryManager_GetThreadScrapHeap();
  positions = static_cast<Point *>(heap->ScrapHeap_Allocate(8 * sizeof(Point), 8));
  uv = static_cast<TexCoord *>(heap->ScrapHeap_Allocate(8 * sizeof(TexCoord), 8));
  indices = static_cast<unsigned short *>(
      heap->ScrapHeap_Allocate(12 * sizeof(unsigned short), 8));
  float half = quads->width * .5f, height = quads->height;
  float left = quads->left, top = quads->top, right = quads->right,
        bottom = quads->bottom;
  positions[0] = Point(-half, 0, height);
  uv[0].set(left, top);
  positions[1] = Point(half, 0, height);
  uv[1].set(right, top);
  positions[2] = Point(-half, 0, 0);
  uv[2].set(left, bottom);
  positions[3] = Point(half, 0, 0);
  uv[3].set(right, bottom);
  positions[4] = Point(0, -half, height);
  uv[4].set(left, top);
  positions[5] = Point(0, half, height);
  uv[5].set(right, top);
  positions[6] = Point(0, -half, 0);
  uv[6].set(left, bottom);
  positions[7] = Point(0, half, 0);
  uv[7].set(right, bottom);
  unsigned short base = 0;
  for (unsigned i = 0; i < 2; ++i) {
    indices[i * 6] = base;
    indices[i * 6 + 1] = base + 1;
    indices[i * 6 + 2] = base + 2;
    indices[i * 6 + 3] = base + 1;
    indices[i * 6 + 4] = base + 3;
    indices[i * 6 + 5] = base + 2;
    base += 4;
  }
  Geometry *mesh = BSGraphics_Utility_CreateTriShape(4, indices, 8, positions, uv, 0, 0, 0, 0, 0, 0,
                                 0, 0, 0, 0, false);
  quads->geometry = mesh;
  heap->ScrapHeap_Deallocate(indices);
  heap->ScrapHeap_Deallocate(uv);
  heap->ScrapHeap_Deallocate(positions);
  context.restore();
}
}   // namespace f4m_1407b0fd0

// @f4 0x1407b14c0
// <lambda_077a64ac163575491dbd03bae38166db>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407b14d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_077a64ac_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407b14d0

// @f4 0x1407b1540
// <lambda_6449f72f02ecc5b93ceacf5aa0752b4d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407b1550 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_6449f72f_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407b1550

// @f4 0x1407b1630
// <lambda_d3e76b28d4a4d7c79b6ceec1540b6b12>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407b1640 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d3e76b28_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407b1640

// @f4 0x1407b1650
// <lambda_d3e76b28d4a4d7c79b6ceec1540b6b12>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407b1660 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_d3e76b28(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407b1660

// @f4 0x1407b16e0
// <lambda_eee1313548517ee9bebba4e2328301bd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407b16f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_eee13135_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407b16f0

// @f4 0x1407b1730
// <lambda_eee1313548517ee9bebba4e2328301bd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407b1740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_eee13135(ManagedObject* const& object)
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
}   // namespace f4m_1407b1740

// @f4 0x1407b17b0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire<   bsresourceentrycache.h:415
namespace f4m_1407b17c0 {
// DistantTree entry cache: a lock-free-read, open-addressed table of resource entries keyed by ID.
// src: PC_PDB_2019 0x1407b17c0

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct ResourceID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DistantTreeEntry;
struct DistantTreeEntryCache;

extern DistantTreeEntry DAT_1436d4fcc;
extern uint32_t DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* manager, uint32_t* initFence);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void* BSResource_DAP_Allocate(uint32_t size);
void BSResource_DAP_Deallocate(void* memory);
void BSResource_EntryBase_ctor(DistantTreeEntry* entry, const ResourceID& id);
DistantTreeEntry** BSResource_REntryCache_Search(const DistantTreeEntryCache* cache, const ResourceID& id, const DistantTreeEntry* tombstone);
DistantTreeEntry* BSResource_REntryCache_Create(DistantTreeEntryCache* cache, const ResourceID& id);
void BSResource_REntryCache_RemoveTombstones(DistantTreeEntryCache* cache);

struct DistantTreeEntry {
    ResourceID id;
    volatile long refCount;
    uint64_t cacheLink;
    uint64_t treeBlock;
    uint64_t loadState;
    uint32_t flags;

    DistantTreeEntry* Construct(const ResourceID& arID)
    {
        BSResource_EntryBase_ctor(this, arID);
        treeBlock = 0;
        loadState = 0;
        flags = 0;
        return this;
    }
    void IncRef() { _InterlockedIncrement(&refCount); }
};

template <class T>
struct BSTAtomicValue {
    T value;

    T CompareExchange(T aNewValue, T aComparand)
    {
        return _InterlockedCompareExchange(&value, aNewValue, aComparand);
    }
    void Exchange(T aNewValue)
    {
        _mm_mfence();
        _InterlockedExchange(&value, aNewValue);
    }
    void Decrement() { _InterlockedDecrement(&value); }
};

inline void* MemoryAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

struct SpinWait {
    uint32_t uiCount;

    void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

inline void InsertEntry(DistantTreeEntry** appTable, uint32_t auiSize, DistantTreeEntry* apEntry)
{
    const uint32_t uiMask = auiSize - 1;
    uint32_t uiIndex = apEntry->id.uiFile & uiMask;
    uint32_t uiProbes = uiMask;
    do {
        if (!appTable[uiIndex]) {
            appTable[uiIndex] = apEntry;
            uiProbes = 1;
        } else {
            uiIndex = (uiIndex * 5 + 1) & uiMask;
        }
    } while (--uiProbes);
}

struct DistantTreeEntryCache {
    BSTAtomicValue<volatile long> Ctrl;
    DistantTreeEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

    void LockRead(SpinWait& arWait)
    {
        long iCurrent = Ctrl.value & 0x7fffffff;
        for (;;) {
            const long iPrevious = Ctrl.CompareExchange(iCurrent + 1, iCurrent);
            if (iPrevious == iCurrent)
                break;
            if (iPrevious < 0) {
                arWait.Wait();
                iCurrent = Ctrl.value;
            } else {
                iCurrent = iPrevious;
            }
            iCurrent &= 0x7fffffff;
        }
    }
    void UnlockRead()
    {
        _mm_mfence();
        Ctrl.Decrement();
    }
    bool TryUpgrade(SpinWait& arWait)
    {
        const bool bUpgraded = Ctrl.CompareExchange(static_cast<long>(0x80000000), 1) == 1;
        if (!bUpgraded) {
            Ctrl.Decrement();
            arWait.Wait();
            return false;
        }
        _mm_mfence();
        return true;
    }
    void UnlockWrite() { Ctrl.Exchange(0); }

    DistantTreeEntry* BSResource_REntryCache_Acquire_2(const ResourceID& arID, void (&arFunctor)(const DistantTreeEntry&));
};

DistantTreeEntry* DistantTreeEntryCache::BSResource_REntryCache_Acquire_2(const ResourceID& arID, void (&arFunctor)(const DistantTreeEntry&))
{
    DistantTreeEntry* pEntry = 0;
    SpinWait kWait = { 0 };
    do {
        LockRead(kWait);
        DistantTreeEntry** ppEntry = BSResource_REntryCache_Search(this, arID, &DAT_1436d4fcc);
        uint32_t uiTombstone = 0;
        if (ppEntry) {
            DistantTreeEntry* pExisting = *ppEntry;
            uiTombstone = pExisting == &DAT_1436d4fcc;
            if (!uiTombstone && pExisting) {
                pExisting->IncRef();
                pEntry = pExisting;
                UnlockRead();
                continue;
            }
            if (Active + 1 < MaxActive) {
                if (TryUpgrade(kWait)) {
                    pEntry = BSResource_REntryCache_Create(this, arID);
                    arFunctor(*pEntry);
                    if (TableSize > 32 && TombstoneCount > TableSize / 2) {
                        BSResource_REntryCache_RemoveTombstones(this);
                        InsertEntry(ppTable, TableSize, pEntry);
                    } else {
                        *ppEntry = pEntry;
                        TombstoneCount -= uiTombstone;
                    }
                    ++Active;
                    ++Misses;
                    UnlockWrite();
                }
                continue;
            }
        }
        if (TryUpgrade(kWait)) {
            const uint32_t uiNewSize = TableSize << 1;
            DistantTreeEntry** ppNewTable = static_cast<DistantTreeEntry**>(BSResource_DAP_Allocate(uiNewSize * sizeof(DistantTreeEntry*)));
            memset(ppNewTable, 0, uiNewSize * sizeof(DistantTreeEntry*));
            for (uint32_t i = 0; i < TableSize; ++i) {
                DistantTreeEntry* pOld = ppTable[i];
                if (pOld && pOld != &DAT_1436d4fcc)
                    InsertEntry(ppNewTable, uiNewSize, pOld);
            }
            void* pMemory = MemoryAllocate(sizeof(DistantTreeEntry));
            pEntry = pMemory ? static_cast<DistantTreeEntry*>(pMemory)->Construct(arID) : 0;
            arFunctor(*pEntry);
            InsertEntry(ppNewTable, uiNewSize, pEntry);
            BSResource_DAP_Deallocate(ppTable);
            TableSize = uiNewSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            const uint32_t uiMax = uiNewSize * 2 / 3;
            MaxActive = uiMax < 16 ? 16 : uiMax;
            ++Active;
            ++Misses;
            UnlockWrite();
        }
    } while (!pEntry);
    return pEntry;
}
}   // namespace f4m_1407b17c0

// @f4 0x1407b1b40
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire<   bsresourceentrycache.h:415
namespace f4m_1407b1b50 {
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

class BGSDistantTreeBlock;
namespace BGSBttDB { struct DBTraits {}; }

namespace anon_1407b1b50 {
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
    friend class anon_1407b1b50::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    BGSDistantTreeBlock*,
    BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits_1407b1b50;

extern "C" CacheTraits_1407b1b50::TEntry DAT_1436d4fcc;

namespace anon_1407b1b50 {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits_1407b1b50::TEntry* apEntry) const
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

static __forceinline void InsertFresh(CacheTraits_1407b1b50::TEntry** appTable, uint32_t auiTableSize, CacheTraits_1407b1b50::TEntry* apEntry)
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

class CacheWrapper : public BSResource::REntryCache<CacheTraits_1407b1b50> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x1407b1b50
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

        TEntry** ppSlot = Search(arID, &DAT_1436d4fcc);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &DAT_1436d4fcc);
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
                if (pOld && pOld != &DAT_1436d4fcc) {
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

} // namespace anon_1407b1b50
}   // namespace f4m_1407b1b50

// @f4 0x1407b2050
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CA   bstintrusiverbtree.h:45
namespace f4m_1407b2060 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28_1407b2060(const uintptr_t* node) {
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
}   // namespace f4m_1407b2060

// @f4 0x1407b2300
// BSResource::EntryBucketQueue<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>,128>::Process<<lambda_91b0d3ee69c7b2   bsresourceentryqueue.h:275
namespace f4m_1407b2310 {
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
}   // namespace f4m_1407b2310

// @f4 0x1407b23f0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CA   bstintrusiverbtree.h:547
namespace f4m_1407b2400 {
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
}   // namespace f4m_1407b2400

// @f4 0x1407b2530
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CA   bstintrusiverbtree.h:547
namespace f4m_1407b2540 {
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
}   // namespace f4m_1407b2540

// @f4 0x1407b2670
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CA   bstintrusiverbtree.h:491
namespace f4m_1407b2680 {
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
}   // namespace f4m_1407b2680

// @f4 0x1407b27c0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CA   bstintrusiverbtree.h:491
namespace f4m_1407b27d0 {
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
}   // namespace f4m_1407b27d0

// @f4 0x1407b29f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSDistantTreeBlock::InstanceData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:438
namespace f4m_1407b2a00 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1407b2a00

// @f4 0x1407b2b60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSDistantTreeBlock::TreeGroup *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:438
namespace f4m_1407b2b70 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1407b2b70

// @f4 0x1407b2cd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSDistantTreeBlock::InstanceData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1058
namespace f4m_1407b2ce0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_1407b2ce0

// @f4 0x1407b2d60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSDistantTreeBlock::TreeGroup *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1058
namespace f4m_1407b2d70 {
struct TableValue;
struct InsertPolicy;

struct ScatterEntry
{
    uint32_t key;
    TableValue* value;
    ScatterEntry* next;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterTable
{
    uint32_t used;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ScatterEntry* end;
    void* allocator;
    ScatterEntry* buckets;

    bool BSTScatterTableKernel_SetAt_2(ScatterEntry* storage, uint32_t hash, const uint32_t& key,
                       const InsertPolicy& policy, TableValue* const& value);
    void BSTScatterTableBase_Rehash_2();
    bool BSTScatterTableBase_SetAtImpl_2(const uint32_t& key, const InsertPolicy& policy, TableValue* const& value);
};

bool ScatterTable::BSTScatterTableBase_SetAtImpl_2(const uint32_t& key, const InsertPolicy& policy, TableValue* const& value)
{
    uint32_t hashResult;
    BSCRC32_GenerateCRC(&hashResult, key, 0);
    const uint32_t hash = hashResult;

    bool inserted = BSTScatterTableKernel_SetAt_2(buckets, hash, key, policy, value);
    while (!inserted)
    {
        BSTScatterTableBase_Rehash_2();
        inserted = BSTScatterTableKernel_SetAt_2(buckets, hash, key, policy, value);
    }
    return inserted;
}
}   // namespace f4m_1407b2d70

// @f4 0x1407b3190
// BSResource::EntryDB<BGSBttDB::DBTraits>::EntryDB<BGSBttDB::DBTraits>   bsresourceentrydb.h:1385
namespace f4m_1407b31a0 {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor(void* p);
extern "C" uint8_t DAT_142d01978[];

struct _1407b31a0_Derived;
extern "C" _1407b31a0_Derived* DAT_145a1cc18;

struct _1407b31a0_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _1407b31a0_Base0() { BSResource_IEntryDB_ctor(this); }
};

struct _1407b31a0_Base1 {
    uint8_t pad[0x23280];
    _1407b31a0_Base1() { BSResource_EntryDBBase_ctor(this); }
};

struct _1407b31a0_Base2 {
    uint64_t val;
};

struct _1407b31a0_Derived : public _1407b31a0_Base0, public _1407b31a0_Base1, public _1407b31a0_Base2 {
    // src: reasoned name
    _1407b31a0_Derived();
};

_1407b31a0_Derived::_1407b31a0_Derived() {
    _1407b31a0_Base2* b = (_1407b31a0_Base2*)((char*)this + 0x23380);
    DAT_145a1cc18 = b ? (_1407b31a0_Derived*)((char*)b - 0x23380) : 0;
    vtbl = DAT_142d01978;
}
}   // namespace f4m_1407b31a0

// @f4 0x1407b3200
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> > >::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB:   bsresourceentrydb.h:486
namespace f4m_1407b3210 {
extern "C" {
void* BSResource_DAP_Allocate(uint64_t size);
void* memset_f(void* dst, int val, uint64_t size);
void BSResource_Streamer_ctor(void* streamer);
}

namespace BSResource {

struct VolInt_1407b3210 {
    volatile uint32_t v;
    explicit VolInt_1407b3210(uint32_t x) : v(x) {}
};

struct Queue_1407b3210 {
    uint32_t uiLock;
    uint32_t pad04;
    void* pHead;
    void** ppTail;
    Queue_1407b3210() : uiLock(0), pHead(0), ppTail(&pHead) {}
};

struct REntryCache_1407b3210 {
    VolInt_1407b3210 kLock;
    uint32_t pad04;
    void* ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiMinCap;
    uint32_t uiMaxLoad;

    REntryCache_1407b3210() : kLock(VolInt_1407b3210(0).v) {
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

struct Streamer_1407b3210 {
    uint8_t raw[0x22500];
    Streamer_1407b3210() { BSResource_Streamer_ctor(this); }
};

struct EntryDBBase_1407b3210 {
    void* p0;
    uint32_t ui8;
    uint8_t bC;
    uint8_t pad0d[0x73];
    REntryCache_1407b3210 kCache;
    uint8_t padA8[0x58];
    Streamer_1407b3210 kStreamer;
    Queue_1407b3210 aQueues[128];
    uint32_t uiCur;

    EntryDBBase_1407b3210();
};

// Initializes the resource entry database, hash table, streamer, and release queues.
// src: PC_PDB_2019 0x1407b3210
EntryDBBase_1407b3210::EntryDBBase_1407b3210()
    : p0(0), ui8(8), bC(0), uiCur(0)
{
}

} // namespace BSResource
}   // namespace f4m_1407b3210

// @f4 0x1407b3310
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTrait   bstlocklessqueue.h:386
namespace f4m_1407b3320 {
struct _1407b3320_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _1407b3320_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _1407b3320_Ring {
    void* buf[2048];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _1407b3320_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(_1407b3320_Ring* r, _1407b3320_Entry* e);

struct LockFreeEntryMap_1407b3320 {
    _1407b3320_Entry entries[1024];
    _1407b3320_Ring ring1;
    _1407b3320_Ring ring2;

    LockFreeEntryMap_1407b3320();
};

// Initializes the lock-free entry map and enqueues all 1024 free entries.
// src: reasoned name
LockFreeEntryMap_1407b3320::LockFreeEntryMap_1407b3320() {
    for (int i = 0; i < 1024; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add(&ring2, &entries[i]);
    }
}
}   // namespace f4m_1407b3320

// @f4 0x1407b35a0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>,BSResource::EntryDB<   bsresourcestreamer.h:441
namespace f4m_1407b35b0 {
extern char DAT_143749110;
void* memset_f(void* dst, int value, size_t size);

struct LockFreeEntryMap_1407b3320
{
    LockFreeEntryMap_1407b3320() throw();
    char data[0x18400];
};

struct Slot_FUN_141b41ca0
{
    Slot_FUN_141b41ca0() throw();
    uint64_t data;
};

struct Bucket_1407b35b0
{
    Bucket_1407b35b0() throw() : head(0), count(0) {}

    void* head;             // 0x00
    int count;              // 0x08
    Slot_FUN_141b41ca0 slot;    // 0x10
};

struct Head_1407b35b0
{
    Head_1407b35b0() throw() : value(0) {}
    int value;
    char pad[0x3c];
};

struct Cursor_1407b35b0
{
    Cursor_1407b35b0() throw() : first(-1), second(-1) {}
    int64_t first;
    int64_t second;
};

struct Counters_1407b35b0
{
    Counters_1407b35b0() throw() : a(0), b(0), c(0), d(0), e(0), f(0), g(0) {}
    int64_t a, b, c, d, e, f;
    int g;
};

struct Tail_1407b35b0
{
        int64_t a;
    int64_t b;
    char* c;
    int d;
};

struct EntryTable_1407b35b0
{
    EntryTable_1407b35b0() throw();

    char table[0x4000];                                 // 0x0000
    LockFreeEntryMap_1407b3320 map;                     // 0x4000
    Bucket_1407b35b0 buckets[0x400];                    // 0x1c400
    Head_1407b35b0 head;                                // 0x22400
    Cursor_1407b35b0 cursor;                            // 0x22440
    Counters_1407b35b0 counters;                        // 0x22450
    Tail_1407b35b0 tail;
};

EntryTable_1407b35b0::EntryTable_1407b35b0() throw()
{
    tail.a = 0;
    tail.c = &DAT_143749110;
    tail.b = 0;
    tail.d = 0;
    cursor.first = 0;
    cursor.second = 0;
    memset_f(this, 0, 0x4000);
}
}   // namespace f4m_1407b35b0

// @f4 0x1407b3690
// BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:436
namespace f4m_1407b36a0 {
uint64_t BSFixedString_ctor(uint64_t);

uint64_t EntryDBTraits_CArgs_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg3 + 0x8);
    *reinterpret_cast<uint32_t*>((arg1 + 16) - 0x8) = value3;
    BSFixedString_ctor((arg1 + 16));
    return arg1;
}
}   // namespace f4m_1407b36a0

// @f4 0x1407b36c0
// BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:440
namespace f4m_1407b36d0 {
uint64_t BSFixedString_ctor(uint64_t, uint64_t);

uint64_t EntryDBTraits_CArgs_ctor_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>((arg2 + 16) - 0x8);
    *reinterpret_cast<uint32_t*>((arg1 + 16) - 0x8) = value3;
    BSFixedString_ctor((arg1 + 16), (arg2 + 16));
    return arg1;
}
}   // namespace f4m_1407b36d0

// @f4 0x1407b36f0
// BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_1407b3700 {
void BSFixedString_ctor_2(void*);

void* EntryDBTraits_CArgs_ctor_3(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    BSFixedString_ctor_2((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1407b3700

// @f4 0x1407b37a0
// BGSDistantTreeBlock::TreeGroup::TreeGroup
namespace f4m_1407b37b0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BGSDistantTreeBlock {
// The distant trees of one kind in a block.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class TreeGroup {
public:
    TreeGroup();

    void* tree;
    BSTArray instances;
};

// src: modding community (Buffout 4 PDB)
TreeGroup::TreeGroup() : tree(0)
{
}
}
}   // namespace f4m_1407b37b0

// @f4 0x1407b3d00
// BSResource::EntryDB<BGSBttDB::DBTraits>::~EntryDB<BGSBttDB::DBTraits>   bsresourceentrydb.h:1388
namespace f4m_1407b3d10 {
extern void* DAT_142d01978[];extern void* DAT_145a1cc18;
struct Manager;struct Entry{void* field00;void* field08;void* field10;void BSFixedString_dtor();};struct Queue{void BSResource_EntryBucketQueue_Process(Manager**);};struct Member{void BSResource_REntryCache_Clear();};struct Manager{void BSResource_EntryDBBase_EmptyLoadQueue();};void BSResource_DAP_Deallocate(void*);
// The shared headers do not yet describe this manager's large embedded layout.
struct Object{void* vtable;void BSResource_IEntryDB_dtor();void BSResource_EntryDB_dtor();};
void Object::BSResource_EntryDB_dtor(){vtable=DAT_142d01978;Manager* manager=reinterpret_cast<Manager*>(reinterpret_cast<char*>(this)+0x100);manager->BSResource_EntryDBBase_EmptyLoadQueue();{Manager* current=manager;for(size_t count=128;count;--count)reinterpret_cast<Queue*>(reinterpret_cast<char*>(manager)+0x22600)->BSResource_EntryBucketQueue_Process(&current);}DAT_145a1cc18=0;Entry* end=reinterpret_cast<Entry*>(reinterpret_cast<char*>(manager)+0x22510);for(int i=1023;i>=0;--i)(--end)->BSFixedString_dtor();reinterpret_cast<Member*>(reinterpret_cast<char*>(manager)+0x80)->BSResource_REntryCache_Clear();BSResource_DAP_Deallocate(*reinterpret_cast<void**>(reinterpret_cast<char*>(manager)+0x88));BSResource_IEntryDB_dtor();}
}   // namespace f4m_1407b3d10

// @f4 0x1407b3dc0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> > >::~EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB   bsresourceentrydb.h:488
namespace f4m_1407b3dd0 {
struct BSFixedString
{
    ~BSFixedString();
    uint8_t unknown000[0x18];
};

extern "C" void BSResource_REntryCache_Clear(void* object);
extern "C" void BSResource_DAP_Deallocate(void* object);

struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080[8];
    void* unknown088;
    uint8_t unknown090[0x1c480];
    BSFixedString strings[0x400];
};

void BSResource_EntryDBBase_dtor(Object* object)
{
    int count = 0x3ff;
    BSFixedString* element = &object->strings[0x400];
    do
    {
        --element;
        element->~BSFixedString();
    } while (--count >= 0);
    BSResource_REntryCache_Clear(&object->unknown080);
    BSResource_DAP_Deallocate(object->unknown088);
}
}   // namespace f4m_1407b3dd0

// @f4 0x1407b3e90
// BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSBttDB::DBTraits> >   bsresourceentrydb.h:351
namespace f4m_1407b3ea0 {
struct EntryNode_1407b3ea0 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_1407b3ea0* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1407b3ea0* apEntry);

struct QueueSlot_1407b3ea0 {
    EntryNode_1407b3ea0* pHead;
    EntryNode_1407b3ea0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407b3ea0* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1407b3ea0 {
    QueueSlot_1407b3ea0 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407b3ea0* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407b3ea0 {
    uint64_t aHeader[17632];
    BucketQueue_1407b3ea0 ReleaseQueue;
};

extern "C" EntryDBMgr_1407b3ea0* DAT_145a1cc18;

struct RHandle_1407b3ea0 {
    EntryNode_1407b3ea0* pEntry;
    ~RHandle_1407b3ea0();
};

// src: PC_PDB_2019 0x1407b3ea0
RHandle_1407b3ea0::~RHandle_1407b3ea0() {
    EntryNode_1407b3ea0* entry = pEntry;
    if (entry) {
        EntryDBMgr_1407b3ea0* db = DAT_145a1cc18;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_1407b3ea0

// @f4 0x1407b3f50
// BGSDistantTreeBlock::TreeGroup::~TreeGroup
namespace f4m_1407b3f60 {
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class RefCounted_1407b3f60
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    volatile long count;
};

class Array_1407b3f60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Array_1407b3f60() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder_1407b3f60
{
public:
    void BGSDistantTreeBlock_TreeGroup_dtor() throw();

    RefCounted_1407b3f60* object;
    Array_1407b3f60 array;
};

void Holder_1407b3f60::BGSDistantTreeBlock_TreeGroup_dtor() throw()
{
    array.~Array_1407b3f60();
    RefCounted_1407b3f60* p = object;
    if (p && AtomicDecrement(&p->count) == 0)
        p->DeleteThis();
}
}   // namespace f4m_1407b3f60

// @f4 0x1407b4010
// BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSBttDB::DBTraits> >   bsresourceentrydb.h:353
namespace f4m_1407b4020 {
// src: PC_PDB_2019 0x1407b4020

class BGSDistantTreeBlock;
namespace BGSBttDB { struct DBTraits {}; }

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
    typedef Entry<BGSDistantTreeBlock*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[8800];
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

extern "C" BSResource::EntryDB<BGSBttDB::DBTraits>* DAT_145a1cc18;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> >::CArgs>,
    EntryDB<BGSBttDB::DBTraits>
>& RHandleType<
    Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> >::CArgs>,
    EntryDB<BGSBttDB::DBTraits>
>::operator=(Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BGSBttDB::DBTraits>* db = DAT_145a1cc18;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_1407b4020

// @f4 0x1407b4090
// BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs::operator=   bsresourceentrydb.h:444
namespace f4m_1407b40a0 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Arg1 k10;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
};

void BSFixedString_op_assign(void*, void*);

Object* EntryDBTraits_CArgs_op_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	BSFixedString_op_assign(&apThis->k10, &apArg1->k10);
	return apThis;
}
}   // namespace f4m_1407b40a0

// @f4 0x1407b4390
// BGSDistantTreeBlock::`scalar deleting destructor'
namespace f4m_1407b43a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0xc];
    unsigned char m20; // +0x20
    uint8_t pad21[0x2f];
    unsigned char m50; // +0x50
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSTScatterTableBase_dtor(void*);
void* BSTScatterTableBase_dtor_2(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* BGSDistantTreeBlock_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_2(&apArg1->m50, apArg2);
    BSTScatterTableBase_dtor(&apArg1->m20);
    if (apArg1->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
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
}   // namespace f4m_1407b43a0

// @f4 0x1407b4480
// BGSDistantTreeBlock::TreeGroup::`scalar deleting destructor'
namespace f4m_1407b4490 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

Object* BGSDistantTreeBlock_TreeGroup_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m8, apArg2);
        apArg1->m18 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m18);
    BSTArrayHeapAllocator_dtor(&apArg1->m8);
    if (apArg1->m0 != 0)
    {
        Object2* value4 = apArg1->m0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m0->m8);
        if (count0 == 0)
        {
            value4->vf1();
        }
    }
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
}   // namespace f4m_1407b4490

// @f4 0x1407b45c0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>,BSResource::EntryDB<   bsresourcestreamer.h:365
namespace f4m_1407b45d0 {
// src: reasoned name. Takes a node out of a fixed pool: copies the node's parallel info record (id, value, name) to
// the caller, clears the node's link and returns the node that followed it.

void BSFixedString_op_assign(BSFixedString* string, const BSFixedString* other);   // BSFixedString assignment

struct PoolInfo
{
    uint64_t id;          // 00
    uint32_t value;       // 08
    BSFixedString name;   // 10
};

struct PoolNode
{
    char unk00[0x38];
    PoolNode* next;       // 38
};

struct NodePool1407b45d0
{
    PoolNode* Take(PoolNode* node, PoolInfo& out);

    char unk00000[0x4000];
    PoolNode nodes[0x610];        // 04000
    PoolInfo infos[0x610];        // 1c400
};

PoolNode* NodePool1407b45d0::Take(PoolNode* node, PoolInfo& out)
{
    PoolNode* next = node->next;
    uint32_t index = (uint32_t)(node - nodes);
    PoolInfo& info = infos[index];
    out.id = info.id;
    out.value = info.value;
    BSFixedString_op_assign(&out.name, &info.name);
    node->next = 0;
    return next;
}
}   // namespace f4m_1407b45d0

// @f4 0x1407b46e0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs,BSResource::DAP,64> >::AcquireI   bsresourceentrycache.h:296
namespace f4m_1407b46f0 {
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

extern Entry DAT_1436d4fcc;

Entry** BSResource_REntryCache_Search(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search(a_map, a_key, &DAT_1436d4fcc);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436d4fcc && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1407b46f0

// @f4 0x1407b4d60
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> > >::CancelEntry   bsresourceentrydb.h:1227
namespace f4m_1407b4d70 {
struct EntryNode_1407b4d70 {
    uint64_t fields[4];
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode_1407b4d70* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1407b4d70* apEntry);

struct QueueSlot_1407b4d70 {
    EntryNode_1407b4d70* pHead;
    EntryNode_1407b4d70** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407b4d70* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1407b4d70 {
    QueueSlot_1407b4d70 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407b4d70* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_1407b4d70 {
    uint64_t aHeader[17600];
    BucketQueue_1407b4d70 CancelQueue;

    void CancelEntry(EntryNode_1407b4d70* apEntry);
};

// src: PC_PDB_2019 0x1407b4d70
void EntryDBBase_1407b4d70::CancelEntry(EntryNode_1407b4d70* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace f4m_1407b4d70

// @f4 0x1407b5110
// BSTObjectArena<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::ClearFront   bstobjectarena.h:346
namespace f4m_1407b5120 {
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
}   // namespace f4m_1407b5120

// @f4 0x1407b5650
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> > >::FlushReleaseQueue   bsresourceentrydb.h:966
namespace f4m_1407b5660 {
extern "C" void BSResource_EntryBucketQueue_Process(void* arg1, void* arg2);

extern "C" void BSResource_EntryDBBase_FlushReleaseQueue(void* self)
{
    void* ptr = self;
    BSResource_EntryBucketQueue_Process((uint8_t*)self + 0x22600, &ptr);
}
}   // namespace f4m_1407b5660

// @f4 0x1407b5670
// BSResource::EntryDB<BGSBttDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1700
namespace f4m_1407b5680 {
extern "C" void BSResource_EntryBucketQueue_Process(void* target, void** pptr);

struct _1407b5680_Inner {
    uint8_t arr[0x22600];
    uint64_t target;
};

struct _1407b5680_Obj {
    uint8_t pad00[0x100];
    _1407b5680_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_1407b5680(_1407b5680_Obj* self, bool all) {
    if (all) {
        _1407b5680_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x80; ++i) {
            BSResource_EntryBucketQueue_Process(&p->target, &ptr);
        }
    } else {
        _1407b5680_Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process(&p->target, &ptr);
    }
}
}   // namespace f4m_1407b5680

// @f4 0x1407b56f0
// BSResource::EntryDB<BGSBttDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1691
namespace f4m_1407b5700 {
void BSResource_EntryBucketQueue_Process(void* arg, void* local);

void BSResource_EntryDB_FlushReleases(void* base)
{
    char* p = (char*)base;
    p += 0x100;
    void* local = p;
    p += 0x22600;
    BSResource_EntryBucketQueue_Process(p, &local);
}
}   // namespace f4m_1407b5700

// @f4 0x1407b5b10
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CA   bstintrusiverbtree.h:94
namespace f4m_1407b5b20 {
class BGSDistantTreeBlock;
namespace BGSBttDB { struct DBTraits {}; }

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
            BGSDistantTreeBlock*,
            BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSBttDB::DBTraits> >,
    1024> Traits_1407b5b20;

extern "C" const Traits_1407b5b20::StreamRequest BSResource_StreamerTraits_MaxKeyValue;

template <>
inline Traits_1407b5b20::StreamRequestKey Traits_1407b5b20::RBTNodeAccess::GetKey(const Traits_1407b5b20::StreamRequest* n) {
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

// src: PC_PDB_2019 0x1407b5b20
template <>
void BSTIntrusiveRBTree<
    Traits_1407b5b20::StreamRequest,
    Traits_1407b5b20::StreamRequestKey,
    Traits_1407b5b20::RBTNodeAccess>::Insert(
    Traits_1407b5b20::StreamRequest*& arpTreeRoot,
    Traits_1407b5b20::StreamRequest* apInsertNode,
    Traits_1407b5b20::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1407b5b20::StreamRequest* pparent;
    Traits_1407b5b20::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1407b5b20::StreamRequestKey& insertKey = Traits_1407b5b20::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1407b5b20::StreamRequestKey& curKey = Traits_1407b5b20::RBTNodeAccess::GetKey(pcurrent);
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
        Traits_1407b5b20::StreamRequest* cur = apInsertNode;
        Traits_1407b5b20::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1407b5b20::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1407b5b20::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1407b5b20::StreamRequest* grandParent = Traits_1407b5b20::RBTNodeAccess::GetParent(par);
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
}   // namespace f4m_1407b5b20

// @f4 0x1407b6290
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> > >::PopIfSameOrBetter   bsresourceentrydb.h:947
namespace f4m_1407b62a0 {
struct ResourceEntry;
struct ResourceStream;

struct StreamReference
{
    ResourceStream* stream;

    void BSFixedString_ctor_2();
    void BSFixedString_dtor();
};

struct ResourceScan
{
    ResourceEntry* cursor;
    uint32_t index;
    StreamReference stream;

    void Initialize()
    {
        cursor = 0;
        index = 0;
        stream.BSFixedString_ctor_2();
    }

    void Release() { stream.BSFixedString_dtor(); }
};

struct ResourceIndex
{
    ResourceEntry* BSResource_Streamer_PopRequestIfSameOrBetter(uint32_t key, ResourceScan& scan);
};

struct ResourceManager
{
    ResourceIndex& Index()
    {
        return *reinterpret_cast<ResourceIndex*>(reinterpret_cast<char*>(this) + 0x100);
    }

    bool BSResource_EntryDBBase_LoadEntryFromQueue(ResourceEntry* entry, ResourceScan& scan, bool option);
    bool BSResource_EntryDBBase_PopIfSameOrBetter(uint32_t key, bool option);
};

bool ResourceManager::BSResource_EntryDBBase_PopIfSameOrBetter(uint32_t key, bool option)
{
    ResourceScan scan;
    scan.Initialize();

    ResourceEntry* entry = Index().BSResource_Streamer_PopRequestIfSameOrBetter(key, scan);
    bool found = entry ? true : false;
    if (found)
    {
        if (!BSResource_EntryDBBase_LoadEntryFromQueue(entry, scan, option))
        {
            while ((entry = Index().BSResource_Streamer_PopRequestIfSameOrBetter(key, scan)) != 0)
            {
                if (BSResource_EntryDBBase_LoadEntryFromQueue(entry, scan, option))
                    break;
            }
        }
    }

    scan.Release();
    return found;
}
}   // namespace f4m_1407b62a0

// @f4 0x1407b6570
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>,BSResource::EntryDB<   bsresourcestreamer.h:273
namespace f4m_1407b6580 {
struct TrackedTreeObj_1407b6580 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_1407b6580 {
    uint64_t fields0[2];
    TaggedRBNode_1407b6580* left;
    TaggedRBNode_1407b6580* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_1407b6580* obj;

    TaggedRBNode_1407b6580* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1407b6580*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_1407b6580 {
    uint8_t headerData[0x22490];
    TaggedRBNode_1407b6580* minNode;
    void* sentinel;
    uint32_t count;
};

extern void BSTIntrusiveRBTree_Remove(TaggedRBNode_1407b6580* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_1407b6580* PruneExpiredTreeNodes_1407b6580(RBTreeOwner_1407b6580* owner, TaggedRBNode_1407b6580** freeList) {
    TaggedRBNode_1407b6580* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_1407b6580* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_1407b6580* child = cur;
        TaggedRBNode_1407b6580* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_1407b6580* parent = cur->GetParent();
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
}   // namespace f4m_1407b6580

// @f4 0x1407b6990
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> > >::QueueToStreamer   bsresourceentrydb.h:549
namespace f4m_1407b69a0 {
namespace BSResource {

struct Entry_1407b69a0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString_1407b69a0 {
    const char* pData;
};

struct CArgs_1407b69a0 {
    uint64_t f0;
    uint32_t f8;
    BSFixedString_1407b69a0 str;
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString_1407b69a0* BSFixedString_ctor_3(BSResource::BSFixedString_1407b69a0* dst, const char* src);
BSResource::BSFixedString_1407b69a0* BSFixedString_ctor(BSResource::BSFixedString_1407b69a0* dst, const BSResource::BSFixedString_1407b69a0* src);
void BSFixedString_dtor(BSResource::BSFixedString_1407b69a0* str);
bool BSResource_Streamer_Request(void* streamer, BSResource::Entry_1407b69a0* entry, uint32_t prio, const BSResource::CArgs_1407b69a0* args);
bool BSResource_EntryDBBase_PopIfSameOrBetter(void* db, uint32_t prio, bool flag);
void BSResource_EntryDBBase_LoadEntryFromQueue(void* db, BSResource::Entry_1407b69a0* entry, const BSResource::CArgs_1407b69a0* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase_1407b69a0 {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry_1407b69a0* apEntry, uint32_t auiPriority, const CArgs_1407b69a0& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x1407b69a0
uint32_t EntryDBBase_1407b69a0::QueueToStreamer(const char* apPath, Entry_1407b69a0* apEntry, uint32_t auiPriority, const CArgs_1407b69a0& arArgs) {
    BSFixedString_1407b69a0 tmp;
    BSFixedString_1407b69a0* pTmp = BSFixedString_ctor_3(&tmp, apPath);

    CArgs_1407b69a0 local;
    local.f0 = arArgs.f0;
    local.f8 = arArgs.f8;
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
    return res;
}

} // namespace BSResource
}   // namespace f4m_1407b69a0

// @f4 0x1407b6cc0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> > >::Release   bsresourceentrydb.h:534
namespace f4m_1407b6cd0 {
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
    char             m_pad00[0x22600];
    EntryBucketQueue ReleaseQueue;      // +0x22600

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
}   // namespace f4m_1407b6cd0

// @f4 0x1407b6d30
// BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSBttDB::DBTraits> >   bsresourceentrydb.h:315
namespace f4m_1407b6d40 {
struct EntryNode_1407b6d40 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_1407b6d40* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1407b6d40* apEntry);

struct QueueSlot_1407b6d40 {
    EntryNode_1407b6d40* pHead;
    EntryNode_1407b6d40** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407b6d40* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1407b6d40 {
    QueueSlot_1407b6d40 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407b6d40* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407b6d40 {
    uint64_t aHeader[17632];
    BucketQueue_1407b6d40 ReleaseQueue;
};

extern "C" EntryDBMgr_1407b6d40* DAT_145a1cc18;

// src: PC_PDB_2019 0x1407b6d40
void ReleaseHandle_1407b6d40(EntryNode_1407b6d40* apEntry) {
    if (apEntry) {
        EntryDBMgr_1407b6d40* db = DAT_145a1cc18;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace f4m_1407b6d40

// @f4 0x1407b6da0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>,BSResource::EntryDB<   bsresourcestreamer.h:289
namespace f4m_1407b6db0 {
// addr: 0x1407b6db0
// src: PC_PDB_2019 0x1407b6db0
// src: reasoned

struct Entry_1407b6db0;
struct Request_1407b6db0;

void BSFixedString_dtor(void* apThis) throw();
void BSTLocklessQueue_PtrMultiProdCons_Add(void* apThis, Request_1407b6db0* apReq) throw();
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry_1407b6db0* apEntry) throw();
void BSResource_EntryQueue_Push(void* apThis, Entry_1407b6db0* apEntry) throw();

class BSFixedString_1407b6db0
{
public:
    ~BSFixedString_1407b6db0() { BSFixedString_dtor(this); }
    const char* pData;
};

// database entry creation arguments
struct CArgs_1407b6db0
{
    uint64_t uiA;
    uint64_t uiB;
    BSFixedString_1407b6db0 kName;
};

struct Request_1407b6db0
{
    uint8_t pad00[0x38];
    Entry_1407b6db0* pEntry;
};

struct EntryQueue_1407b6db0
{
    void* pItems[3];
    void Push(Entry_1407b6db0* apEntry) { BSResource_EntryQueue_Push(this, apEntry); }
};

struct EntryDB_1407b6db0
{
    uint8_t pad00[0x22700];
    EntryQueue_1407b6db0 kQueues[128];
    volatile uint32_t uiQueueIndex;
    EntryQueue_1407b6db0& GetQueue(uint32_t auiOffset)
    {
        uint32_t i = uiQueueIndex + auiOffset; return kQueues[i % 128];
    }
    void Release(Entry_1407b6db0* apEntry)
    {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        {
            GetQueue(127).Push(apEntry);
        }
    }
};

extern EntryDB_1407b6db0* DAT_145a1cc18;

// owning reference to a database entry
class RHandle_1407b6db0
{
public:
    RHandle_1407b6db0(Entry_1407b6db0* apEntry) : pEntry(apEntry) {}
    ~RHandle_1407b6db0()
    {
        if (pEntry)
        {
            DAT_145a1cc18->Release(pEntry);
        }
    }
    Entry_1407b6db0* pEntry;
};

struct FreeQueue_1407b6db0
{
    void Add(Request_1407b6db0* apReq) { BSTLocklessQueue_PtrMultiProdCons_Add(this, apReq); }
};

// resource streamer with 1024 request slots
struct Streamer_1407b6db0
{
    uint8_t pHeader[0x4000];
    Request_1407b6db0 kRequests[1024];
    uint8_t pad14000[0x4200];
    FreeQueue_1407b6db0 kFreeQueue;
    uint8_t pad18201[0x41FF];
    CArgs_1407b6db0 kArgs[1024];

    // ReleaseRequest
    void BSResource_Streamer_ReleaseRequest(Request_1407b6db0* apReq);
};

void Streamer_1407b6db0::BSResource_Streamer_ReleaseRequest(Request_1407b6db0* apReq)
{
    RHandle_1407b6db0 kHandle(apReq->pEntry);
    apReq->pEntry = 0;
    uint32_t uiIndex = (uint32_t)(apReq - kRequests);
    kArgs[uiIndex].~CArgs_1407b6db0();
    kFreeQueue.Add(apReq);
}
}   // namespace f4m_1407b6db0

// @f4 0x1407b6f40
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CA   bstintrusiverbtree.h:204
namespace f4m_1407b6f50 {
struct TaggedRBNode_1407b6f50 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_1407b6f50* left;
    TaggedRBNode_1407b6f50* right;
    TaggedRBNode_1407b6f50** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_1407b6f50* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1407b6f50*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_1407b6f50* p) {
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

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove(TaggedRBNode_1407b6f50** rootPtr, TaggedRBNode_1407b6f50*& x, TaggedRBNode_1407b6f50*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TaggedRBNode_1407b6f50** rootPtr, TaggedRBNode_1407b6f50*& x, TaggedRBNode_1407b6f50*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_1407b6f50(TaggedRBNode_1407b6f50* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_1407b6f50** rootPtr = node->rootPtr;
    TaggedRBNode_1407b6f50* x;
    TaggedRBNode_1407b6f50* xParent;
    TaggedRBNode_1407b6f50* y = node;
    TaggedRBNode_1407b6f50* cx;
    TaggedRBNode_1407b6f50* cp;

    TaggedRBNode_1407b6f50* left = node->left;
    TaggedRBNode_1407b6f50* right = 0;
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
        TaggedRBNode_1407b6f50* nodeParent = node->GetParent();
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
}   // namespace f4m_1407b6f50

// @f4 0x1407b7160
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs,BSResource::DAP,64> >::RemoveTo   bsresourceentrycache.h:881
namespace f4m_1407b7170 {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor(void* q);
extern "C" uint8_t DAT_1436d4fcc;

struct _1407b7170_Entry {
    uint32_t hash;
};

struct BSTScatterTable_1407b7170 {
    uint64_t f00;
    _1407b7170_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _1407b7170_Page {
    _1407b7170_Entry* items[128];
    _1407b7170_Page* next;
};

struct _1407b7170_Iter {
    _1407b7170_Entry** cur;
    _1407b7170_Page* page;

    _1407b7170_Iter(_1407b7170_Entry** c, _1407b7170_Page* p) : cur(c), page(p) {}
    bool operator!=(const _1407b7170_Iter& o) const { return cur != o.cur; }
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

struct _1407b7170_Alloc {
    uint64_t unk00;
    _1407b7170_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _1407b7170_ChunkQueue {
    _1407b7170_Alloc alloc;
    _1407b7170_Page* head;
    _1407b7170_Page** tailNext;
    _1407b7170_Page* tail;
    _1407b7170_Page* freeList;
    _1407b7170_Entry** tailEnd;
    _1407b7170_Entry** headPtr;
    uint32_t count;

    _1407b7170_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_1407b7170_ChunkQueue() {
        BSTObjectArena_dtor(this);
    }

    _1407b7170_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _1407b7170_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_1407b7170_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_1407b7170_Page));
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
                headPtr = (_1407b7170_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _1407b7170_Entry** EndPtr() const {
        _1407b7170_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _1407b7170_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _1407b7170_Iter(EndPtr(), NULL)
            : _1407b7170_Iter(head ? headPtr : NULL, head);
    }

    _1407b7170_Iter End() const {
        return _1407b7170_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_1407b7170::RehashClearTombstones() {
    if (count != 0) {
        _1407b7170_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _1407b7170_Entry* const* slot = &buckets[i];
            _1407b7170_Entry* e = *slot;
            if (e && e != (_1407b7170_Entry*)&DAT_1436d4fcc) {
                _1407b7170_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _1407b7170_Iter it = queue.Begin();
        _1407b7170_Iter end = queue.End();
        while (it != end) {
            _1407b7170_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _1407b7170_Entry** b = buckets;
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
}   // namespace f4m_1407b7170

// @f4 0x1407b7770
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>,BSResource::EntryDB<   bsresourcestreamer.h:478
namespace f4m_1407b7780 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BttStreaming {

enum { RequestCapacity = 1024, TableCapacity = 2 * RequestCapacity };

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
    unsigned char arguments[RequestCapacity][24];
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

// src: RTTI and modding community. The BGSBttDB entry database forwards its load-priority merge to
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

} // namespace BttStreaming
}   // namespace f4m_1407b7780

// @f4 0x1407b7e70
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Search   bsresourceentrycache.h:814
namespace f4m_1407b7e80 {
struct HashKey_1407b7e80
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_1407b7e80** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_1407b7e80* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_1407b7e80** BSResource_REntryCache_Search(HashTable* table, const HashKey_1407b7e80* key, HashKey_1407b7e80* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_1407b7e80** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_1407b7e80** slot = &table->entries[index];
        HashKey_1407b7e80* entry = *slot;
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
}   // namespace f4m_1407b7e80

// @f4 0x142a67120
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a67130 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a67130

// @f4 0x142a67130
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a67140 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a67140

// @f4 0x142a67140
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits   bsresourcestreamer.h:162
namespace f4m_142a67150 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a67150

// @f4 0x142a67150
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >:   bsresourcestreamer.h:162
namespace f4m_142a67160 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a67160

// @f4 0x142a67160
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a67170 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a67170

// @f4 0x142a67170
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a67180 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a67180

// @f4 0x142a67180
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a67190 {
void destroy_MaxKeyValue_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_142a67190

// @f4 0x142a67190
// `dynamic initializer for 'BGSDistantTreeBlock::TreeTypes''   bgsdistanttreeblock.cpp:41
namespace f4m_142a671a0 {
extern unsigned char BGSDistantTreeBlock_TreeTypes[];
extern unsigned char DAT_145a1cc00[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_TreeTypes();

void init_TreeTypes()
{
    BSTArrayHeapAllocator_ctor(BGSDistantTreeBlock_TreeTypes);
    BSTArrayBase_ctor(DAT_145a1cc00);
    atexit_f(destroy_TreeTypes);
}
}   // namespace f4m_142a671a0

// @f4 0x142a671c0
// `dynamic initializer for 'BGSDistantTreeBlock::spAtlasTexture''   bgsdistanttreeblock.cpp:37
namespace f4m_142a671d0 {
void destroy_spAtlasTexture();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spAtlasTexture()
{
    atexit_f(destroy_spAtlasTexture);
}
}   // namespace f4m_142a671d0

// @f4 0x142a671d0
// `dynamic initializer for 'BGSDistantTreeBlock::spSharedAlpha''   bgsdistanttreeblock.cpp:40
namespace f4m_142a671e0 {
void destroy_spSharedAlpha();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spSharedAlpha()
{
    atexit_f(destroy_spSharedAlpha);
}
}   // namespace f4m_142a671e0

// @f4 0x142a671e0
// BGSBttDB::`anonymous namespace'::`dynamic initializer for 'BttID''   bgsdistanttreeblock.cpp:669
namespace f4m_142a671f0 {
extern unsigned char DAT_145a1cc08[];
void BSResource_ID_ctor(void*, const char*);

void BGSBttDB_init_BttID()
{
    BSResource_ID_ctor(DAT_145a1cc08, ".btt");
}
}   // namespace f4m_142a671f0

// @f4 0x142a67200
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a67210 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a67210

// @f4 0x142bbe880
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbe890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbe890

// @f4 0x142bbe890
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::
namespace f4m_142bbe8a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbe8a0

// @f4 0x142bbe8a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DB
namespace f4m_142bbe8b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbe8b0

// @f4 0x142bbe8b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTrai
namespace f4m_142bbe8c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbe8c0

// @f4 0x142bbe8c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbe8d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbe8d0

// @f4 0x142bbe8d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbe8e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bbe8e0

// @f4 0x142bbe8e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbe8f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bbe8f0

// @f4 0x142bbe8f0
// `dynamic atexit destructor for 'BGSDistantTreeBlock::TreeTypes''
namespace f4m_142bbe900 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern Object* BGSDistantTreeBlock_TreeTypes;
extern int DAT_145a1cc00;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void destroy_TreeTypes()
{
    Object2* value6 = (Object2*)BGSDistantTreeBlock_TreeTypes;
    if (BGSDistantTreeBlock_TreeTypes != 0)
    {
        Object2* value5 = (Object2*)BGSDistantTreeBlock_TreeTypes;
        if (DAT_145a1cc00 != 0)
        {
            int value = DAT_145a1cc00;
            Object2* cur = (Object2*)&BGSDistantTreeBlock_TreeTypes->m20;
            unsigned __int64 cur2 = (unsigned int)value;
            do
            {
                if (cur->m0 != 0)
                {
                    Object3* value4 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value4->vf1();
                    }
                }
                cur = (Object2*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value5 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&BGSDistantTreeBlock_TreeTypes);
        DAT_145a1cc00 = 0;
        value6 = value5;
    }
    BSTArrayBase_dtor(&DAT_145a1cc00);
    BSTArrayHeapAllocator_dtor(&BGSDistantTreeBlock_TreeTypes);
}
}   // namespace f4m_142bbe900

// @f4 0x142bbe970
// `dynamic atexit destructor for 'BGSDistantTreeBlock::spAtlasTexture''
namespace f4m_142bbe980 {
struct RefObject_142bbe980
{
    virtual ~RefObject_142bbe980();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bbe980* BGSDistantTreeBlock_spAtlasTexture;

void destroy_spAtlasTexture()
{
    RefObject_142bbe980* object = BGSDistantTreeBlock_spAtlasTexture;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bbe980

// @f4 0x142bbe990
// `dynamic atexit destructor for 'BGSDistantTreeBlock::spSharedAlpha''
namespace f4m_142bbe9a0 {
struct RefObject_142bbe9a0
{
    virtual ~RefObject_142bbe9a0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bbe9a0* BGSDistantTreeBlock_spSharedAlpha;

void destroy_spSharedAlpha()
{
    RefObject_142bbe9a0* object = BGSDistantTreeBlock_spSharedAlpha;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bbe9a0
