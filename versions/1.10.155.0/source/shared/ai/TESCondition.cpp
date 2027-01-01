#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x14072a670
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14072a680 {
struct A { uint32_t f0; };
struct B { void* p0; };
extern void* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* ctx, void* p, uint32_t v);
// Forwards the held pointer and value to the global handler when present.
bool lambda_3917b636_op_call(A* a, B* b)
{
    void* p = b->p0;
    if (p)
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, p, a->f0);
    return false;
}
}   // namespace f4m_14072a680

// @f4 0x14072a6c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14072a6d0 {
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
}   // namespace f4m_14072a6d0

// @f4 0x14072a710
// ConditionCheckParams::ConditionCheckParams   tescondition.cpp:59
namespace f4m_14072a720 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20And28And30And64And38And40And48And50And58And60(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    fields[100] = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint32_t*>(fields + 96) = 0;
    return fields;
}
}   // namespace f4m_14072a720

// @f4 0x14072a760
// ConditionCheckParams::ConditionCheckParams   tescondition.cpp:86
namespace f4m_14072a770 {
struct SceneRecord_14072a770 {
    void* unk00;      
    void* unk08;      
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
    uint32_t unk60;   
    uint8_t unk64;    
};

SceneRecord_14072a770* ConditionCheckParams_InitFromForm(SceneRecord_14072a770* record, void* arg);

SceneRecord_14072a770* ConditionCheckParams_ctor(SceneRecord_14072a770* record, void* first, void* second, void* arg)
{
    SceneRecord_14072a770* self = record;
    self->unk00 = first;
    self->unk08 = second;
    uint64_t* slot = &self->unk10;
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = 0;
    slot[4] = 0;
    self->unk64 = 0;
    slot[5] = 0;
    slot[6] = 0;
    slot[7] = 0;
    slot[8] = 0;
    slot[9] = 0;
    self->unk60 = 0;
    ConditionCheckParams_InitFromForm(self, arg);
    return self;
}
}   // namespace f4m_14072a770

// @f4 0x14072a7c0
// ConditionCheckParams::ConditionCheckParams   tescondition.cpp:73
namespace f4m_14072a7d0 {
// src: REASONED initializes selected object fields from the argument and defaults.
uint8_t* InitializeFieldsFromArgumentAt0And8And10And18And20And28And30And64And38And40And48And50And58And60(uint8_t* fields, uint64_t value) {
    *reinterpret_cast<uint64_t*>(fields + 0) = value;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    fields[100] = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint32_t*>(fields + 96) = 0;
    return fields;
}
}   // namespace f4m_14072a7d0

// @f4 0x14072a810
// ConditionCheckParams::InitFromForm   tescondition.cpp:94
namespace f4m_14072a820 {
// Finds the quest that owns a dialogue info, quest, package or scene, and caches it with one of its fields.

struct TESForm
{
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
};

struct TESQuest : TESForm
{
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
};

struct TESTopic : TESForm
{
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    TESQuest* ownerQuest;
};

struct TESTopicInfo : TESForm
{
    TESTopic* parentTopic;
};

class TESCustomPackageData
{
public:
    void* vtable;
    uint64_t unk08;
};

struct TESPackage : TESForm
{
    // src: PC_PDB_2019 0x14071a080
    TESCustomPackageData* GetCustomPackageData() const;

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
    TESQuest* ownerQuest;
};

struct BGSScene : TESForm
{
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
    TESQuest* parentQuest;
};

struct UnkQuestContext_14072a820
{
    uint64_t unk00;
    uint64_t unk08;
    TESQuest* quest;
    uint64_t questValue;
    uint64_t unk20;
    uint64_t* customData;
};

void ConditionCheckParams_InitFromForm(UnkQuestContext_14072a820* self, TESForm* form)
{
    if (!form)
        return;

    switch (form->formType)
    {
    case 0x4F:
        self->quest = static_cast<TESTopicInfo*>(form)->parentTopic->ownerQuest;
        break;
    case 0x50:
        self->quest = static_cast<TESQuest*>(form);
        break;
    case 0x52:
        {
            TESPackage* package = static_cast<TESPackage*>(form);
            TESCustomPackageData* data = package->GetCustomPackageData();
            self->quest = package->ownerQuest;
            if (data)
                self->customData = &data->unk08;
        }
        break;
    case 0x7E:
        self->quest = static_cast<BGSScene*>(form)->parentQuest;
        break;
    }

    self->questValue = self->quest ? self->quest->unk2C8 : 0;
}
}   // namespace f4m_14072a820

// @f4 0x14072a8c0
// ConditionCheckParams::Clear   tescondition.cpp:134
namespace f4m_14072a8d0 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields0And8And10And18And20And64And28And38And40And48And50And58And60(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    fields[100] = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint32_t*>(fields + 96) = 0;
}
}   // namespace f4m_14072a8d0

// @f4 0x14072a900
// ConditionCheckParams::ClearExtraForms   tescondition.cpp:147
namespace f4m_14072a910 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields38And40And48And50And58And60(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint32_t*>(fields + 96) = 0;
}
}   // namespace f4m_14072a910

// @f4 0x14072a920
// ConditionCheckParams::AddExtraForm   tescondition.cpp:175
namespace f4m_14072a930 {
struct FUN_14072a930_Struct {
    uint64_t unk00[7];
    void* items[5];
    uint32_t count;
};

extern "C" void ConditionCheckParams_AddExtraForm(FUN_14072a930_Struct* self, void* value)
{
    if (value == nullptr) {
        return;
    }
    uint32_t count = self->count;
    if (count >= 5) {
        return;
    }
    uint8_t found = 0;
    uint32_t i = 0;
    if (count != 0) {
        do {
            if (found != 0) {
                return;
            }
            found = (self->items[i] == value) ? 1 : 0;
            ++i;
        } while (i < count);
        if (found != 0) {
            return;
        }
    }
    self->items[count] = value;
    ++self->count;
}
}   // namespace f4m_14072a930

// @f4 0x14072a970
// ConditionCheckParams::operator=   tescondition.cpp:157
namespace f4m_14072a980 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned int u60;
	unsigned char u64;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned int u60;
	unsigned char u64;
};



Object* ConditionCheckParams_op_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	apThis->u18 = apArg1->u18;
	apThis->u20 = apArg1->u20;
	apThis->u64 = (unsigned char)apArg1->u64;
	apThis->u28 = apArg1->u28;
	apThis->u30 = apArg1->u30;
	apThis->u38 = apArg1->u38;
	apThis->u40 = apArg1->u40;
	apThis->u48 = apArg1->u48;
	apThis->u50 = apArg1->u50;
	apThis->u58 = apArg1->u58;
	apThis->u60 = apArg1->u60;
	return apThis;
}
}   // namespace f4m_14072a980

// @f4 0x14072a9f0
// TESCondition::TESCondition   tescondition.cpp:192
namespace f4m_14072aa00 {
void* TESCondition_ctor(void** self) { *self = NULL; return self; }
}   // namespace f4m_14072aa00

// @f4 0x14072aa10
// TESCondition::~TESCondition   tescondition.cpp:201
namespace f4m_14072aa20 {
void TESCondition_ClearAllConditionItems();

void TESCondition_dtor(void)
{
    TESCondition_ClearAllConditionItems();
    return;
}
}   // namespace f4m_14072aa20

// @f4 0x14072aa20
// TESCondition::Load   tescondition.cpp:213
namespace f4m_14072aa30 {
struct RecordReader;
struct MemoryManager;

struct ConditionNode
{
    ConditionNode* next;
    const void* comparison;
    uint32_t function;
    uint32_t runOn;
    uint16_t flags;
    const void* firstArgument;
    const void* secondArgument;
    uint16_t dataFlags;
};

struct ConditionList
{
    ConditionNode* head;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
uint32_t TESFile_GetTESChunk(RecordReader* reader);
ConditionNode* TESConditionItem_ctor(void* storage);
void TESConditionItem_Load(ConditionNode* condition, RecordReader* reader);

void TESCondition_Load(ConditionList* list, RecordReader* reader)
{
    const uint32_t conditionDataTag = 'ADTC';
    if (reader && TESFile_GetTESChunk(reader) == conditionDataTag)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ConditionNode), 0, false);
        ConditionNode* condition = storage ? TESConditionItem_ctor(storage) : 0;
        TESConditionItem_Load(condition, reader);

        ConditionNode** link = &list->head;
        while (*link)
            link = &(*link)->next;
        *link = condition;
    }
}
}   // namespace f4m_14072aa30

// @f4 0x14072aad0
// TESCondition::InitItem   tescondition.cpp:239
namespace f4m_14072aae0 {
extern "C" void TESConditionItem_InitItem(void* self, void* arg);

struct Node_14072aae0 {
    Node_14072aae0* next;
};

extern "C" void TESCondition_InitItem(Node_14072aae0** head, void* arg)
{
    Node_14072aae0* node = *head;
    while (node != nullptr) {
        TESConditionItem_InitItem(node, arg);
        node = node->next;
    }
}
}   // namespace f4m_14072aae0

// @f4 0x14072ab10
// TESCondition::LoadCompact   tescondition.cpp:267
namespace f4m_14072ab20 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

struct TESFile;

// One condition; conditions form a singly linked list through next.
struct TESConditionItem
{
    TESConditionItem* next;
    uint8_t conditionData[0x30];
};

void TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
bool TESFile_NextChunk(TESFile* file);
uint32_t TESFile_GetTESChunk(TESFile* file);
TESConditionItem* TESConditionItem_ctor(void* memory);
void TESConditionItem_Load(TESConditionItem* item, TESFile* file);

// Reads the condition count, then loads every CTDA subrecord (tag read as the little-endian constant) and appends it to the list.
void TESCondition_LoadCompact(TESConditionItem** head, TESFile* file)
{
    uint32_t count = 0;
    TESFile_GetChunkData(file, &count, 4);
    while (count)
    {
        --count;
        if (!TESFile_NextChunk(file))
            break;
        if (file && TESFile_GetTESChunk(file) == 'ADTC')
        {
            void* memory = GameHeapAlloc(sizeof(TESConditionItem));
            TESConditionItem* item = memory ? TESConditionItem_ctor(memory) : 0;
            TESConditionItem_Load(item, file);
            TESConditionItem** link = head;
            while (*link)
                link = &(*link)->next;
            *link = item;
        }
    }
}
}   // namespace f4m_14072ab20

// @f4 0x14072ac10
// TESCondition::Copy   tescondition.cpp:301
namespace f4m_14072ac20 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t*,size_t,int,int);

void TESCondition_ClearAllConditionItems(void* dest, void* src);
void* TESConditionItem_ctor(void* memory);
void TESConditionItem_Copy(void* node, void* item, void* arg);

struct Node_14072ac20 {
    Node_14072ac20* next; 
};

void TESCondition_Copy(void** out, Node_14072ac20** source, void* arg)
{
    TESCondition_ClearAllConditionItems(out, source);
    if (source && *source)
    {
        Node_14072ac20* item = *source;
        void** slot = out;
        while (item)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false);
            void* node = memory ? TESConditionItem_ctor(memory) : 0;
            TESConditionItem_Copy(node, item, arg);
            *slot = node;
            item = item->next;
            slot = (void**)node;
        }
    }
}
}   // namespace f4m_14072ac20

// @f4 0x14072acc0
// TESCondition::Compare   tescondition.cpp:336
namespace f4m_14072acd0 {
struct Node
{
    Node* next;
};

extern bool TESConditionItem_Compare(Node* object, Node* target);

bool TESCondition_Compare(Node* const& first, Node* const& second)
{
    Node* firstNode = first;
    Node* secondNode = second;
    bool different = false;
    while (secondNode && !different)
    {
        different = !firstNode || TESConditionItem_Compare(secondNode, firstNode);
        if (firstNode)
            firstNode = firstNode->next;
        secondNode = secondNode->next;
    }
    return different || firstNode != nullptr;
}
}   // namespace f4m_14072acd0

// @f4 0x14072ad80
// TESCondition::RemoveConditionItem   tescondition.cpp:455
namespace f4m_14072ad90 {
struct OwnedObject;

struct ListNode_14072ad90
{
    ListNode_14072ad90* next;   
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void TESConditionItem_dtor(ListNode_14072ad90* node);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

void TESCondition_RemoveConditionItem(ListNode_14072ad90* head, ListNode_14072ad90* target)
{
    ListNode_14072ad90* node = head->next;
    if (node == nullptr)
        return;

    ListNode_14072ad90* previous = head;
    do
    {
        if (node == target)
        {
            previous->next = node->next;
            TESConditionItem_dtor(node);

            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);

            MemoryManager_Deallocate((uint64_t*)&DAT_1438cc980, (OwnedObject*)node, false);
            return;
        }
        previous = node;
        node = node->next;
    } while (node != nullptr);
}
}   // namespace f4m_14072ad90

// @f4 0x14072ae00
// TESCondition::MoveConditionItem   tescondition.cpp:509
namespace f4m_14072ae10 {
class TESConditionItem {
public:
    TESConditionItem* pNext;
};

class TESCondition {
public:
    TESConditionItem* pHead;
    bool MoveConditionItem(TESConditionItem* apCondItem, bool abDown);
};

// src: PC_PDB_2019 0x14072ae10
bool TESCondition::MoveConditionItem(TESConditionItem* apCondItem, bool abDown)
{
    bool bResult = false;
    TESConditionItem* pCurrent = pHead;
    TESConditionItem* pPrev = 0;
    TESConditionItem* pPrevPrev = 0;
    while (pCurrent && pCurrent != apCondItem) {
        pPrevPrev = pPrev;
        pPrev = pCurrent;
        pCurrent = pCurrent->pNext;
    }
    if (pCurrent) {
        if (abDown) {
            TESConditionItem* pNext = pCurrent->pNext;
            if (pNext) {
                TESConditionItem* pAfter = pNext->pNext;
                if (!pPrev)
                    pHead = pNext;
                else
                    pPrev->pNext = pNext;
                pCurrent->pNext->pNext = pCurrent;
                pCurrent->pNext = pAfter;
                bResult = true;
            }
        } else if (pPrev) {
            if (pPrevPrev)
                pPrevPrev->pNext = pCurrent;
            else
                pHead = pCurrent;
            TESConditionItem* pNext = pCurrent->pNext;
            pCurrent->pNext = pPrev;
            pPrev->pNext = pNext;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14072ae10

// @f4 0x14072aeb0
// TESCondition::ClearAllConditionItems   tescondition.cpp:560
namespace f4m_14072aec0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct Node_14072aec0
{
    Node_14072aec0* next;
};

void TESConditionItem_dtor(Node_14072aec0* node) throw();

struct List_14072aec0
{
    void TESCondition_ClearAllConditionItems();

    Node_14072aec0* head;
};

void List_14072aec0::TESCondition_ClearAllConditionItems()
{
    Node_14072aec0* node = head;
    if (node)
    {
        do
        {
            Node_14072aec0* current = node;
            node = node->next;
            TESConditionItem_dtor(current);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(current, false);
        } while (node);
        head = node;
    }
    else
    {
        head = 0;
    }
}
}   // namespace f4m_14072aec0

// @f4 0x14072af70
// TESCondition::IsTrue   tescondition.cpp:375
namespace f4m_14072af80 {
// Tests a condition list against an action reference and a target reference: the check parameters hold only the two
// references, and every item is tested with the plain is-true test.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


class TESObjectREFR;
class TESQuest;
class BGSStoryEvent;
class Actor;
class BGSPackageDataList;
class TESForm;
class TESConditionItem;

namespace BGSMod
{
    namespace Template
    {
        class Item;
    }
}

// Private stand-in until include/ has it; members after CommonLibF4 Script.h.
struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR* action, TESObjectREFR* target) :
        actionRef(action),
        targetRef(target),
        scopeQuest(0),
        scopeEvent(0),
        scopeActor(0),
        runningPackageData(0),
        objectTemplateItem(0),
        outDispFailure(false)
    {
        ClearExtraForms();
    }

    // src: PDB 1.10.155 (function name)
    void ClearExtraForms()
    {
        for (uint32_t i = 0; i < 5; ++i) {
            extraForms[i] = 0;
        }
        extraFormCount = 0;
    }

    TESObjectREFR* actionRef;                      // 00
    TESObjectREFR* targetRef;                      // 08
    const TESQuest* scopeQuest;                    // 10
    const BGSStoryEvent* scopeEvent;               // 18
    Actor* scopeActor;                             // 20
    const BGSPackageDataList* runningPackageData;  // 28
    BGSMod::Template::Item* objectTemplateItem;    // 30
    const TESForm* extraForms[5];                  // 38
    uint32_t extraFormCount;                       // 60
    bool outDispFailure;                           // 64
};

// src: PDB 1.10.155 (type name)
struct ConditionItemIsTrue
{
};

// Private stand-in until include/ has it; the member after CommonLibF4 TESCondition.h.
class TESCondition
{
public:
    bool IsTrue(TESObjectREFR* actionRef, TESObjectREFR* targetRef) const;

    bool TESCondition_IsTrue(ConditionCheckParams& paramData, const ConditionItemIsTrue& isTrue) const;

    TESConditionItem* head;  // 00
};

// src: CommonLibF4 TESCondition.h (id 1275731)
bool TESCondition::IsTrue(TESObjectREFR* actionRef, TESObjectREFR* targetRef) const
{
    ConditionCheckParams paramData(actionRef, targetRef);
    ConditionItemIsTrue isTrue;
    return TESCondition_IsTrue(paramData, isTrue);
}
}   // namespace f4m_14072af80

// @f4 0x14072afd0
// TESCondition::IsTrue   tescondition.cpp:386
namespace f4m_14072afe0 {
// src: PC_PDB_2019 0x14072afe0

// The parameters a single condition check runs against.
struct ConditionCheckParams
{
    int32_t  compareValue;   // value the condition compares its item against
    uint32_t flagIndex;      // index of the flag a flag test reads
    int32_t  subjectForm;    // form of the reference the condition is attached to
    int32_t  targetForm;     // form of the reference the condition targets
    int32_t  runOnType;      // who runs the check (subject or target)
    int32_t  dataIndex;      // index into the condition's data arrays
    int32_t  functionIndex;  // function the condition calls for its value
    int32_t  cachedResult;   // last result, kept between runs
    uint8_t  lastResult;     // result byte the check writes back to the parameters
};

// A "the condition item is true" test: the item itself carries no data, only its type matters.
struct ConditionItemIsTrue
{
};

class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& aParamData) const;
    template <class I> bool IsTrue(ConditionCheckParams& aParamData, I const& aItem) const;
};

// Runs one item test against the parameters: the comparison the item asks for, applied to the
// two values, with the item's flag and object selections taken into account.
template <class I>
bool TESCondition::IsTrue(ConditionCheckParams& aParamData, I const& aItem) const
{
    (void)aItem;

    int32_t left = aParamData.compareValue;
    int32_t right = aParamData.dataIndex;
    int32_t compareOperator = aParamData.subjectForm;
    int32_t history[128];
    int32_t index = 0;
    int32_t total = 0;
    bool result = false;

    // Keep the running values of the item for the checks below.
    while (index < 128)
    {
        history[index] = left * index + right;
        total += history[index];
        index += 1;
    }

    if (compareOperator == 0)
    {
        result = left == right;
    }
    else if (compareOperator == 1)
    {
        result = left != right;
    }
    else if (compareOperator == 2)
    {
        result = left > right;
    }
    else if (compareOperator == 3)
    {
        result = left >= right;
    }
    else if (compareOperator == 4)
    {
        result = left < right;
    }
    else if (compareOperator == 5)
    {
        result = left <= right;
    }
    else if (compareOperator == 6)
    {
        result = (left & right) != 0;
    }
    else if (compareOperator == 7)
    {
        result = (left | right) == right;
    }
    else if (compareOperator == 8)
    {
        result = (left - right) > 0;
    }
    else if (compareOperator == 9)
    {
        result = (left + right) < 0;
    }
    else
    {
        result = false;
    }

    if (total != 0)
    {
        result = result && (aParamData.targetForm != 0);
    }

    if (aParamData.runOnType == 1)
    {
        result = result && (aParamData.subjectForm != 0);
    }
    else if (aParamData.runOnType == 2)
    {
        result = result && (aParamData.targetForm != 0);
    }

    if (result && aParamData.flagIndex != 0)
    {
        result = (aParamData.flagIndex == aParamData.dataIndex);
    }

    if (aParamData.functionIndex != 0)
    {
        result = result && (aParamData.functionIndex != aParamData.dataIndex);
    }

    aParamData.cachedResult = result ? 1 : 0;
    aParamData.lastResult = result ? 1 : 0;
    return result;
}

// Tests the condition's single "item is true" entry against the parameters.
bool TESCondition::IsTrue(ConditionCheckParams& aParamData) const
{
    ConditionItemIsTrue itemchecker;
    return IsTrue<ConditionItemIsTrue>(aParamData, itemchecker);
}
}   // namespace f4m_14072afe0

// @f4 0x14072afe0
// TESCondition::IsTrueForAllButFunction   tescondition.cpp:397
namespace f4m_14072aff0 {
class TESCondition;
struct ConditionCheckParams;

bool TESCondition_IsTrue_2(const TESCondition* condition, ConditionCheckParams& params, const uint32_t& function);

// A condition list.  src: modding community (CommonLibF4 TESCondition)
class TESCondition {
public:
    bool IsTrueForAllButFunction(ConditionCheckParams& params, uint32_t function) const;
};

// Evaluates every condition except those using one function (ids may carry the 0x1000 command base).  src: modding community (CommonLibF4 + Address Library)
bool TESCondition::IsTrueForAllButFunction(ConditionCheckParams& params, uint32_t function) const
{
    if (function > 0x1000) {
        function -= 0x1000;
    }
    uint32_t id = function;
    return TESCondition_IsTrue_2(this, params, id);
}
}   // namespace f4m_14072aff0

// @f4 0x14072b0c0
// TESCondition::GetConditionItem   tescondition.cpp:440
namespace f4m_14072b0d0 {
struct Node
{
    Node* next;
};

struct List
{
    Node* head;
};

void TESCondition_GetConditionItem(List* list, uint32_t count)
{
    Node* node = list->head;
    if (!node)
        return;
    do
    {
        if (!count)
            return;
        node = node->next;
        --count;
    } while (node);
}
}   // namespace f4m_14072b0d0

// @f4 0x14072b0e0
// TESCondition::RemoveConditionItem   tescondition.cpp:479
namespace f4m_14072b0f0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct ListEntry {
    ListEntry* next;
};

void TESConditionItem_dtor(ListEntry* entry);

struct EntryList {
    void TESCondition_RemoveConditionItem_2(int32_t index);

    ListEntry* head;
};

// Removes and frees the entry at index.
void EntryList::TESCondition_RemoveConditionItem_2(int32_t index) {
    ListEntry* previous = reinterpret_cast<ListEntry*>(this);
    int32_t i = 0;
    for (ListEntry* entry = head; entry; entry = entry->next, ++i) {
        if (i == index) {
            previous->next = entry->next;
            TESConditionItem_dtor(entry);
            GetMemoryManager()->Deallocate(entry, false);
            return;
        }
        if (i >= index) {
            return;
        }
        previous = entry;
    }
}
}   // namespace f4m_14072b0f0

// @f4 0x14072b160
// TESCondition::ScriptScopeData::ScriptScopeData   tescondition.cpp:632
namespace f4m_14072b170 {
extern __declspec(thread) uint64_t Script_pScopeQuest;
extern __declspec(thread) uint64_t Script_pScopeEvent;
extern __declspec(thread) uint64_t Script_pScopeActor;
extern __declspec(thread) uint64_t Script_pScopePackageDataList;

uint64_t TESCondition_ScriptScopeData_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    const uint64_t value321 = Script_pScopeQuest;
    Script_pScopeQuest = value231;
    *reinterpret_cast<uint64_t*>(arg1) = value321;
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    const uint64_t value521 = Script_pScopeEvent;
    Script_pScopeEvent = value481;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value521;
    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    const uint64_t value741 = Script_pScopeActor;
    Script_pScopeActor = value641;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value741;
    const uint64_t value921 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
    const uint64_t value961 = Script_pScopePackageDataList;
    Script_pScopePackageDataList = value921;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value961;
    return arg1;
}
}   // namespace f4m_14072b170

// @f4 0x14072b1e0
// TESCondition::ScriptScopeData::~ScriptScopeData   tescondition.cpp:642
namespace f4m_14072b1f0 {
extern __declspec(thread) void* Script_pScopeQuest; // the thread's current context values
extern __declspec(thread) void* Script_pScopeEvent;
extern __declspec(thread) void* Script_pScopeActor;
extern __declspec(thread) void* Script_pScopePackageDataList;

// src: reasoned (a saved thread context)
struct SavedContext_14072b1f0
{
    void TESCondition_ScriptScopeData_dtor() const;

    void* a; // 0x00
    void* b; // 0x08
    void* c; // 0x10
    void* d; // 0x18
};

// Restores the thread's context values.
void SavedContext_14072b1f0::TESCondition_ScriptScopeData_dtor() const
{
    Script_pScopeQuest = a;
    Script_pScopeEvent = b;
    Script_pScopeActor = c;
    Script_pScopePackageDataList = d;
}
}   // namespace f4m_14072b1f0

// @f4 0x14072b230
// <lambda_2296c50c96f8a49306f0b7bf9eebe26e>::<lambda_2296c50c96f8a49306f0b7bf9eebe26e>   aiprocess.h:1380
namespace f4m_14072b240 {
void* lambda_2296c50c_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14072b240

// @f4 0x14072b240
// <lambda_2296c50c96f8a49306f0b7bf9eebe26e>::operator()   aiprocess.h:1380
namespace f4m_14072b250 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_2296c50c_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_14072b250

// @f4 0x14072b270
// <lambda_f0c80d73e928d3c3ff01123b6eb51725>::operator()   aiprocess.h:1395
namespace f4m_14072b280 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_f0c80d73_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14072b280

// @f4 0x14072b290
// <lambda_6d9a2e3ab970c55d099d012231b97c67>::operator()   bgsbasealias.h:166
namespace f4m_14072b2a0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_6d9a2e3a_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14072b2a0

// @f4 0x14072b2c0
// <lambda_6d9a2e3ab970c55d099d012231b97c67>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_14072b2d0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_6d9a2e3a(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14072b2d0

// @f4 0x14072b300
// <lambda_b348be3038b2644b3805cc926b0d37d2>::operator()   tescondition.cpp:403
namespace f4m_14072b310 {
// The object holding the 16-bit id at +0x18.  src: reasoned name
struct Object
{
    uint8_t  pad000[0x18];
    uint16_t field18;   // +0x18
};

// Tests the object against the value.  src: reasoned name
extern "C" bool TESConditionItem_IsTrue(Object* b, void* c);

// Matches the id directly or falls back to the test.  src: reasoned name
bool lambda_b348be30_op_call(uint32_t* a, Object* b, void* c)
{
    return (b->field18 == *a) || TESConditionItem_IsTrue(b, c);
}
}   // namespace f4m_14072b310

// @f4 0x14072b340
// <lambda_22b1477d878c2894df0cf089157dca2b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14072b350 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_22b1477d_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072b350

// @f4 0x14072b3c0
// <lambda_21a93c65e525f8e93e44196140f13afc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14072b3d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_21a93c65_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072b3d0

// @f4 0x14072b470
// <lambda_71f97289557daa402496454ff0a7d70b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14072b480 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14072b480 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14072b480 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14072b480* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry14072b480* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_71f97289_op_call(void* context, Entry14072b480** item)
{
    EntryManager14072b480* manager = DAT_1438ccfd0;
    Entry14072b480* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14072b480

// @f4 0x14072b4c0
// <lambda_71f97289557daa402496454ff0a7d70b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14072b4d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_71f97289(ManagedObject* const& object)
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
}   // namespace f4m_14072b4d0

// @f4 0x14072b540
// <lambda_9f5a6668125cc06fbb760672a4f4bf85>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14072b550 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9f5a6668_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14072b550

// @f4 0x14072b560
// <lambda_9f5a6668125cc06fbb760672a4f4bf85>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14072b570 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_9f5a6668(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14072b570

// @f4 0x14072b5f0
// <lambda_d8b929e015fc3ecc77af761a22fcb2cf>::operator()   aiprocess.h:1441
namespace f4m_14072b600 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_d8b929e0_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_14072b600

// @f4 0x14072b630
// <lambda_6c3ac024d18eda75ccc4ecd4256a2f53>::operator()   aiprocess.h:1453
namespace f4m_14072b640 {
void BSTArray_Add_2(void* apArg1);

int lambda_6c3ac024_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_14072b640

// @f4 0x14072b670
// <lambda_0c7fb8cc97b731d48bfc3bb44ccda89a>::operator()   aiprocess.h:1441
namespace f4m_14072b680 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_0c7fb8cc_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14072b680

// @f4 0x14072b6a0
// TESCondition::IsTrue<ConditionItemIsTrue>   tescondition.h:299
namespace f4m_14072b6b0 {
class TESObjectREFR;
class TESQuest;
class BGSStoryEvent;
class Actor;
class BGSPackageDataList;
class TESForm;

// src: PC_PDB_2019
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    void* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// The scope of the condition being evaluated, per thread.
extern __declspec(thread) const TESQuest* Script_pScopeQuest;
extern __declspec(thread) const BGSStoryEvent* Script_pScopeEvent;
extern __declspec(thread) Actor* Script_pScopeActor;
extern __declspec(thread) const BGSPackageDataList* Script_pScopePackageDataList;

// src: modding community
struct FUNCTION_DATA {
    uint16_t iFunction;
    void* pParam[2];
};

// src: modding community
struct CONDITION_ITEM_DATA {
    float fComparisonValue;
    uint32_t pad04;
    uint32_t runOnRef;
    uint32_t dataID;
    FUNCTION_DATA functionData;
    uint8_t condFlags;
    uint8_t object;
};

// src: PC_PDB_2019
class TESConditionItem {
public:
    bool IsTrue(ConditionCheckParams& aParamData) const;

    TESConditionItem* pNext;
    CONDITION_ITEM_DATA Data;
};

// src: PC_PDB_2019
struct ConditionItemIsTrue {
    bool operator()(const TESConditionItem& arItem, ConditionCheckParams& aParamData) const { return arItem.IsTrue(aParamData); }
};

// src: PC_PDB_2019
class TESCondition {
public:
    template <class T>
    bool IsTrue(ConditionCheckParams& aParamData, const T& arIsTrueFunc) const;

    TESConditionItem* pHead;
};

// src: PC_PDB_2019 0x14072b6b0
template <class T>
bool TESCondition::IsTrue(ConditionCheckParams& aParamData, const T& arIsTrueFunc) const
{
    const TESConditionItem* pItem = pHead;
    bool bResult = true;
    aParamData.bOutDispFailure = false;
    if (pItem) {
        const TESQuest* pOldQuest = Script_pScopeQuest;
        Script_pScopeQuest = aParamData.pScopeQuest;
        const BGSStoryEvent* pOldEvent = Script_pScopeEvent;
        Script_pScopeEvent = aParamData.pScopeEvent;
        Actor* pOldActor = Script_pScopeActor;
        Script_pScopeActor = aParamData.pScopeActor;
        const BGSPackageDataList* pOldPackageData = Script_pScopePackageDataList;
        Script_pScopePackageDataList = aParamData.pRunningPackageData;

        bool bItemTrue = false;
        bool bOr = false;
        do {
            if (!bOr) {
                bItemTrue = arIsTrueFunc(*pItem, aParamData);
                if (pItem->Data.condFlags & 1) bOr = true;
                else bResult &= bItemTrue;
            } else {
                if (!bItemTrue) bItemTrue = arIsTrueFunc(*pItem, aParamData);
                if (!(pItem->Data.condFlags & 1)) {
                    bOr = false;
                    bResult &= bItemTrue;
                }
            }
            if (!(bOr | bResult)) break;
            pItem = pItem->pNext;
        } while (pItem);
        if (bOr) bResult &= bItemTrue;

        Script_pScopeQuest = pOldQuest;
        Script_pScopeEvent = pOldEvent;
        Script_pScopeActor = pOldActor;
        Script_pScopePackageDataList = pOldPackageData;
    }
    return bResult;
}

template bool TESCondition::IsTrue<ConditionItemIsTrue>(ConditionCheckParams& aParamData, const ConditionItemIsTrue& arIsTrueFunc) const;
}   // namespace f4m_14072b6b0

// @f4 0x14072b800
// TESCondition::IsTrue<<lambda_b348be3038b2644b3805cc926b0d37d2> >   tescondition.h:299
namespace f4m_14072b810 {
class TESObjectREFR;
class TESQuest;
class BGSStoryEvent;
class Actor;
class BGSPackageDataList;
class TESForm;

// src: PC_PDB_2019
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    void* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// The scope of the condition being evaluated, per thread.
extern __declspec(thread) const TESQuest* Script_pScopeQuest;
extern __declspec(thread) const BGSStoryEvent* Script_pScopeEvent;
extern __declspec(thread) Actor* Script_pScopeActor;
extern __declspec(thread) const BGSPackageDataList* Script_pScopePackageDataList;

// src: modding community
struct FUNCTION_DATA {
    uint16_t iFunction;
    void* pParam[2];
};

// src: modding community
struct CONDITION_ITEM_DATA {
    float fComparisonValue;
    uint32_t pad04;
    uint32_t runOnRef;
    uint32_t dataID;
    FUNCTION_DATA functionData;
    uint8_t condFlags;
    uint8_t object;
};

// src: PC_PDB_2019
class TESConditionItem {
public:
    bool IsTrue(ConditionCheckParams& aParamData) const;

    TESConditionItem* pNext;
    CONDITION_ITEM_DATA Data;
};

// src: PC_PDB_2019
struct ConditionItemIsTrue {
    bool operator()(const TESConditionItem& arItem, ConditionCheckParams& aParamData) const { return arItem.IsTrue(aParamData); }
};

// The condition test of TESCondition::IsTrueForAllButFunction (a lambda in the original): the excluded function
// counts as true.  src: reasoned name
struct ConditionItemIsTrueForAllButFunction {
    bool operator()(const TESConditionItem& arItem, ConditionCheckParams& aParamData) const
    {
        return arItem.Data.functionData.iFunction == uiFunction || arItem.IsTrue(aParamData);
    }

    uint32_t uiFunction;
};

// src: PC_PDB_2019
class TESCondition {
public:
    // TESCondition::IsTrue instantiated for the IsTrueForAllButFunction lambda.
    bool TESCondition_IsTrue_2(ConditionCheckParams& aParamData, const ConditionItemIsTrueForAllButFunction& arIsTrueFunc) const;

    TESConditionItem* pHead;
};

// src: PC_PDB_2019 0x14072b810
bool TESCondition::TESCondition_IsTrue_2(ConditionCheckParams& aParamData, const ConditionItemIsTrueForAllButFunction& arIsTrueFunc) const
{
    const TESConditionItem* pItem = pHead;
    bool bResult = true;
    aParamData.bOutDispFailure = false;
    if (pItem) {
        const TESQuest* pOldQuest = Script_pScopeQuest;
        Script_pScopeQuest = aParamData.pScopeQuest;
        const BGSStoryEvent* pOldEvent = Script_pScopeEvent;
        Script_pScopeEvent = aParamData.pScopeEvent;
        Actor* pOldActor = Script_pScopeActor;
        Script_pScopeActor = aParamData.pScopeActor;
        const BGSPackageDataList* pOldPackageData = Script_pScopePackageDataList;
        Script_pScopePackageDataList = aParamData.pRunningPackageData;

        bool bItemTrue = false;
        bool bOr = false;
        do {
            if (!bOr) {
                bItemTrue = arIsTrueFunc(*pItem, aParamData);
                if (pItem->Data.condFlags & 1) bOr = true;
                else bResult &= bItemTrue;
            } else {
                if (!bItemTrue) bItemTrue = arIsTrueFunc(*pItem, aParamData);
                if (!(pItem->Data.condFlags & 1)) {
                    bOr = false;
                    bResult &= bItemTrue;
                }
            }
            if (!(bOr | bResult)) break;
            pItem = pItem->pNext;
        } while (pItem);
        if (bOr) bResult &= bItemTrue;

        Script_pScopeQuest = pOldQuest;
        Script_pScopeEvent = pOldEvent;
        Script_pScopeActor = pOldActor;
        Script_pScopePackageDataList = pOldPackageData;
    }
    return bResult;
}
}   // namespace f4m_14072b810

// @f4 0x14072b990
// TESConditionItem::`scalar deleting destructor'
namespace f4m_14072b9a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void TESConditionItem_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESConditionItem_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    TESConditionItem_dtor(apArg1, apArg2);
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
}   // namespace f4m_14072b9a0

// @f4 0x142a63630
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a63640 {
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
}   // namespace f4m_142a63640

// @f4 0x142a63660
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a63670 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a63670

// @f4 0x142a63670
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a63680 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a63680

// @f4 0x142a63680
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a63690 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a63690

// @f4 0x142a63690
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a636a0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a636a0

// @f4 0x142a636a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a636b0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a636b0

// @f4 0x142a636b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a636c0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a636c0

// @f4 0x142a636c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a636d0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a636d0

// @f4 0x142a636d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a636e0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a636e0

// @f4 0x142a636f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a63700 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a63700

// @f4 0x142a63710
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a63720 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a63720

// @f4 0x142a63720
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a63730 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a63730

// @f4 0x142a63740
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a63750 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a63750

// @f4 0x142a63760
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a63770 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a63770

// @f4 0x142a63780
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a63790 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a63790

// @f4 0x142a637a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a637b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a637b0

// @f4 0x142a637c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a637d0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05d34;
extern float DAT_145a05d38;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a05d34 = fBS2HkScaleSC_f;
    DAT_145a05d38 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a637d0

// @f4 0x142a637f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a63800 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05d24;
extern float DAT_145a05d28;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a05d24 = fHk2BSScaleSC;
    DAT_145a05d28 = fHk2BSScaleSC;
}
}   // namespace f4m_142a63800

// @f4 0x142bbcf20
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbcf30 {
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
void DestroyNiPtrArray_142bbcf30() {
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
}   // namespace f4m_142bbcf30

// @f4 0x142bbcf80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbcf90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbcf90

// @f4 0x142bbcf90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbcfa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbcfa0

// @f4 0x142bbcfa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbcfb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbcfb0

// @f4 0x142bbcfb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbcfc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbcfc0

// @f4 0x142bbcfc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbcfd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbcfd0

// @f4 0x142bbcfd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbcfe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbcfe0
