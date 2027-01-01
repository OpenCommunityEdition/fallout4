#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14056a6b0
// BGSLocAlias::BGSLocAlias   bgslocalias.cpp:45
namespace f4m_14056a6c0 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* const DAT_142cb5488[];
extern const void* const DAT_142cb54d8[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void* MemoryManager_Allocate(uint64_t* manager, uint64_t size, uint32_t alignment, bool aligned);

struct AliasData_14056a6c0;
AliasData_14056a6c0* TESCondition_ctor(void* memory);

// The pooled string holding the alias name.
struct AliasName_14056a6c0 {
    const char* data;
};

AliasName_14056a6c0* BSFixedString_ctor(AliasName_14056a6c0* name, const char* text);

// A location alias being constructed: the base alias fields followed by the location ones.
struct LocationAlias_14056a6c0 {
    const void* dispatch;           // 0x00
    AliasName_14056a6c0 name;       // 0x08
    uint64_t unk10;                 // 0x10
    int32_t unk18;                  // 0x18
    uint32_t unk1c;                 // 0x1c
    uint16_t unk20;                 // 0x20
    uint64_t unk28;                 // 0x28
    uint64_t unk30;                 // 0x30
    uint64_t unk38;                 // 0x38
    AliasData_14056a6c0* data;      // 0x40
    int64_t unk48;                  // 0x48
    int64_t unk50;                  // 0x50
    int32_t unk58;                  // 0x58
};

LocationAlias_14056a6c0* BGSLocAlias_ctor(LocationAlias_14056a6c0* alias)
{
    alias->dispatch = DAT_142cb5488;
    BSFixedString_ctor(&alias->name, 0);
    alias->unk10 = 0;
    alias->unk18 = -1;
    alias->unk1c = 0;
    alias->dispatch = DAT_142cb54d8;
    alias->unk20 = 0;
    alias->unk28 = 0;
    alias->unk30 = 0;
    alias->unk38 = 0;
    alias->unk48 = -1;
    alias->unk50 = -1;
    alias->unk58 = -1;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 8, 0, false);
    alias->data = memory ? TESCondition_ctor(memory) : 0;
    return alias;
}
}   // namespace f4m_14056a6c0

// @f4 0x14056a780
// BGSLocAlias::BGSLocAlias   bgslocalias.cpp:60
namespace f4m_14056a790 {
// External data declarations  // src: DECLS.txt
extern const unsigned char DAT_142cb5488[]; // BGSBaseAlias::`vftable'  src: PDB 1.10.155
extern const unsigned char DAT_142cb54d8[]; // BGSLocAlias::`vftable'   src: PDB 1.10.155
extern unsigned int DAT_1438cce00;          // MemoryManager fence      src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];       // MemoryManager instance   src: PDB 1.10.155

// Forward declarations
struct TESQuest;
struct BGSLocation;
struct BGSKeyword;

// TESCondition  // src: PDB 1.10.155
struct TESCondition {
    void* head; // +0x00
};

// Callee declarations
extern "C" BSFixedString* BSFixedString_ctor(BSFixedString* a_string, const char* a_init); // BSFixedString::BSFixedString  src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* a_buffer, unsigned int* a_fence);                 // MemoryManager::UpdateInitState  src: PDB 1.10.155
extern "C" void* MemoryManager_Allocate(void* a_mgr, size_t a_size, unsigned int a_align, bool a_alignReq); // MemoryManager::Allocate  src: PDB 1.10.155
extern "C" TESCondition* TESCondition_ctor(TESCondition* a_cond);                         // TESCondition::TESCondition  src: PDB 1.10.155

// BGSBaseAlias  // src: PDB 1.10.155
struct BGSBaseAlias {
    const void* vftable;      // +0x00
    BSFixedString AliasName;  // +0x08
    TESQuest* pOwningQuest;   // +0x10
    uint32_t uiAliasID;       // +0x18
    uint32_t uiFlags;         // +0x1C
    uint16_t eFillType;       // +0x20
    uint16_t pad22;           // +0x22
    uint32_t pad24;           // +0x24
};

// BGSLocAlias  // src: PDB 1.10.155
struct BGSLocAlias : BGSBaseAlias {
    BGSLocation* pForcedLoc;            // +0x28
    BGSKeyword* pForcedFromAliasFilter; // +0x30
    TESQuest* pExternalQuest;           // +0x38
    TESCondition* pConditions;          // +0x40
    uint32_t uiForcedFromAlias;         // +0x48
    uint32_t uiForcedFromEvent;         // +0x4C
    uint32_t uiForcedEventData;         // +0x50
    uint32_t uiExternalAlias;           // +0x54
    uint32_t uiClosestToAlias;          // +0x58
    uint32_t pad5C;                     // +0x5C

    BGSLocAlias(TESQuest* apQuest, uint32_t aiID);
};

// BGSLocAlias::BGSLocAlias  // src: PDB 1.10.155
BGSLocAlias::BGSLocAlias(TESQuest* apQuest, uint32_t aiID)
{
    this->vftable = DAT_142cb5488;
    BSFixedString_ctor(&this->AliasName, nullptr);
    this->pOwningQuest = apQuest;
    this->uiAliasID = aiID;
    this->uiForcedFromAlias = 0xFFFFFFFF;
    this->uiForcedFromEvent = 0xFFFFFFFF;
    this->uiForcedEventData = 0xFFFFFFFF;
    this->uiExternalAlias = 0xFFFFFFFF;
    this->uiClosestToAlias = 0xFFFFFFFF;
    this->vftable = DAT_142cb54d8;
    this->uiFlags = 0;
    this->eFillType = 0;
    this->pForcedLoc = nullptr;
    this->pForcedFromAliasFilter = nullptr;
    this->pExternalQuest = nullptr;

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 8, 0, false);
    if (mem != nullptr) {
        this->pConditions = TESCondition_ctor((TESCondition*)mem);
    } else {
        this->pConditions = nullptr;
    }
}
}   // namespace f4m_14056a790

// @f4 0x14056a860
// BGSLocAlias::BGSLocAlias   bgslocalias.cpp:74
namespace f4m_14056a870 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct BSFixedString;
void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* source);

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, &other); }

    void* data;
};

class TESQuest;

// The base of a quest's aliases.  src: RTTI
class BGSBaseAlias {
public:
    BGSBaseAlias(TESQuest* quest, uint32_t id, const BSFixedString& name)
        : aliasName(name), owningQuest(quest), aliasID(id), flags(0), fillType(0)
    {
    }

    virtual void Unknown0();

    BSFixedString aliasName;
    TESQuest* owningQuest;
    uint32_t aliasID;
    uint32_t flags;
    uint16_t fillType;
};

// The conditions an alias is filled by; an 8-byte object built on raw memory by TESCondition_ctor.
struct AliasConditions;
AliasConditions* TESCondition_ctor(AliasConditions* memory);

// A quest alias that stands for a location.  src: RTTI
class BGSLocAlias : public BGSBaseAlias {
public:
    BGSLocAlias(TESQuest* quest, uint32_t id, const BSFixedString& name);

    virtual void Unknown0();

    void* unk28;
    void* unk30;
    void* unk38;
    AliasConditions* conditions;
    int64_t unk48;
    int64_t unk50;
    int32_t unk58;
};

// src: RTTI (the two vtables this constructor installs)
BGSLocAlias::BGSLocAlias(TESQuest* quest, uint32_t id, const BSFixedString& name)
    : BGSBaseAlias(quest, id, name), unk28(0), unk30(0), unk38(0), unk48(-1), unk50(-1), unk58(-1)
{
    void* memory = MemoryManager_Allocate(GetMemoryManager(), 8, 0, false);
    conditions = memory ? TESCondition_ctor(static_cast<AliasConditions*>(memory)) : 0;
}
}   // namespace f4m_14056a870

// @f4 0x14056aa80
// BGSLocAlias::Load   bgslocalias.cpp:115
namespace f4m_14056aa90 {
// Loads one quest alias from the plugin file, from its ALST chunk up to ALED:
// fill type, flags, forced and linked references, and the editor name.

struct TESFile
{
    uint64_t unk000[87];
    uint32_t chunkSize;          // +0x2b8
};

struct WorldCellSecondaryMapTag;

template <class Key, class Value, class Tag>
struct BSTScatterTable
{
    void Grow();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    void*    chainEnd;
    uint64_t unk18;
    void*    entries;            // +0x20
};

typedef BSTScatterTable<uint64_t, uint64_t, WorldCellSecondaryMapTag> AliasRefTable;

struct AliasConditions
{
    void* head;
};

class QuestAlias
{
public:
    bool BGSLocAlias_Load(TESFile* file);

    void*            vtable;
    uint64_t         name;           // +0x08
    uint64_t         unk10;
    uint32_t         unk18;
    uint32_t         flags;          // +0x1c
    uint16_t         fillType;       // +0x20
    uint16_t         unk22;
    uint32_t         unk24;
    uint64_t         locationID;     // +0x28
    uint64_t         keywordID;      // +0x30
    uint64_t         equipID;        // +0x38
    AliasConditions* conditions;     // +0x40
    uint32_t         forcedRef;      // +0x48
    uint32_t         aliasRef;       // +0x4c
    uint32_t         aliasLink;      // +0x50
    uint32_t         externalRef;    // +0x54
    uint32_t         createRef;      // +0x58
};

int32_t  TESFile_GetTESChunk(TESFile* file);
bool     TESFile_NextChunk(TESFile* file);
bool     TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void     TESCondition_Load(AliasConditions* conditions, TESFile* file);
void*    BSTSingletonImplicit_QInstance();
uint32_t BGSStoryEventManager_GetEventIndex(void* quests, uint32_t id);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* quests, uint32_t id, uint32_t link);
void     BSFixedString_op_shift_left(uint64_t* name, const char* text);
void     BSCRC32_GenerateCRC(uint32_t* result, void* key, uint32_t seed);
bool     BSTScatterTableKernel_SetAt(AliasRefTable* table, void* entries, uint32_t hash, void** key, uint32_t* value, uint32_t* added);
extern AliasRefTable DAT_143714138;

inline uint32_t AliasHash(void* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

bool QuestAlias::BGSLocAlias_Load(TESFile* file)
{
    if (!file || TESFile_GetTESChunk(file) != 0x534c4c41)
        return false;
    if (!TESFile_NextChunk(file))
        return false;
    uint32_t value;
    fillType = 0;
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk != 0x44454c41) {
        switch (chunk) {
        case 0x41464c41:
            TESFile_GetChunkData(file, &forcedRef, 4);
            fillType = 2;
            break;
        case 0x41454c41:
            TESFile_GetChunkData(file, &externalRef, 4);
            break;
        case 0x41445443:
            TESCondition_Load(conditions, file);
            break;
        case 0x43434c41:
            TESFile_GetChunkData(file, &createRef, 4);
            break;
        case 0x44464c41:
            {
                TESFile_GetChunkData(file, &aliasLink, 4);
                uint32_t id = aliasRef;
                if (id != 0xffffffff)
                    aliasLink = BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_QInstance(), id, aliasLink);
                else
                    aliasLink = 0xffffffff;
            }
            break;
        case 0x44494c41:
            {
                char text[0x104];
                TESFile_GetChunkData(file, text, 0x104);
                BSFixedString_op_shift_left(&name, text);
            }
            break;
        case 0x45464c41:
            TESFile_GetChunkData(file, &aliasRef, 4);
            fillType = 3;
            aliasRef = BGSStoryEventManager_GetEventIndex(BSTSingletonImplicit_QInstance(), aliasRef);
            break;
        case 0x49464c41:
            {
                uint32_t ref = 0xffffffff;
                TESFile_GetChunkData(file, &ref, 4);
                if (ref != 0xffffffff) {
                    void* key = this;
                    uint32_t hash = AliasHash(key);
                    while (!BSTScatterTableKernel_SetAt(&DAT_143714138, DAT_143714138.entries, hash, &key, &ref, &value))
                        DAT_143714138.Grow();
                }
            }
            break;
        case 0x4c464c41:
            {
                value = 0;
                TESFile_GetChunkData(file, &value, 4);
                locationID = value;
                fillType = 1;
            }
            break;
        case 0x4d414e42:
            flags |= 1;
            break;
        case 0x4d414e46:
            if (file->chunkSize == 4) {
                TESFile_GetChunkData(file, &flags, 4);
            } else {
                value = 0;
                TESFile_GetChunkData(file, &value, 4);
                flags = (uint16_t)value;
            }
            break;
        case 0x4d414e4b:
            {
                value = 0;
                TESFile_GetChunkData(file, &value, 4);
                keywordID = value;
            }
            break;
        case 0x4d414e4f:
            flags |= 2;
            break;
        case 0x51454c41:
            {
                value = 0;
                TESFile_GetChunkData(file, &value, 4);
                equipID = value;
                fillType = 4;
            }
            break;
        }
        if (!TESFile_NextChunk(file))
            return false;
        chunk = TESFile_GetTESChunk(file);
    }
    if (fillType == 0 && !conditions->head)
        fillType = 1;
    return true;
}
}   // namespace f4m_14056aa90

// @f4 0x14056aeb0
// BGSLocAlias::InitItem   bgslocalias.cpp:273
namespace f4m_14056aec0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct BGSLocAlias;

struct BGSLocAlias
{
    void InitItem(void* apOwner);
    uint8_t pad0[0x28];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    int m30; // +0x30
    uint8_t pad34[0x4];
    int m38; // +0x38
    uint8_t pad3c[0x4];
    void* m40; // +0x40
};

extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cdf48[];
extern unsigned char DAT_1436d13f0[];
extern unsigned char DAT_1436d1598[];
void* TESForm_GetFormByNumericID(int);
void* TESForm_GetFile(void*, int);
void* TESForm_AddCompileIndex(void*, void*);
void* TESCondition_InitItem(void*, void*);
void* RTDynamicCast(void*, int, void*, void*, int);

// src: PC_PDB_2019 0x14056aec0
void BGSLocAlias::InitItem(void* apOwner)
{
    int tmp;
    TESCondition_InitItem(this->m40, apOwner);
    tmp = this->m28;
    if (this->m28 != 0 && apOwner != 0)
    {
        void* result2 = TESForm_GetFile(apOwner, -1);
        TESForm_AddCompileIndex(&tmp, result2);
        void* result4 = TESForm_GetFormByNumericID(tmp);
        void* result5 = RTDynamicCast(result4, 0, DAT_1436cb140, DAT_1436d13f0, 0);
        (*(void**)&this->m28) = result5;
    }
    tmp = this->m30;
    if (this->m30 != 0 && apOwner != 0)
    {
        void* result6 = TESForm_GetFile(apOwner, -1);
        TESForm_AddCompileIndex(&tmp, result6);
        void* result8 = TESForm_GetFormByNumericID(tmp);
        void* result9 = RTDynamicCast(result8, 0, DAT_1436cb140, DAT_1436cdf48, 0);
        (*(void**)&this->m30) = result9;
    }
    tmp = this->m38;
    if (this->m38 != 0 && apOwner != 0)
    {
        void* result10 = TESForm_GetFile(apOwner, -1);
        TESForm_AddCompileIndex(&tmp, result10);
        void* result12 = TESForm_GetFormByNumericID(tmp);
        void* result13 = RTDynamicCast(result12, 0, DAT_1436cb140, DAT_1436d1598, 0);
        (*(void**)&this->m38) = result13;
    }
}
}   // namespace f4m_14056aec0

// @f4 0x14056afe0
// BGSLocAlias::UpdateFromExternalAlias   bgslocalias.cpp:354
namespace f4m_14056aff0 {
extern "C" void* TESQuest_GetAliasedLoc(void* self, uint32_t a);
extern "C" void TESQuest_ForceLocIntoAlias(void* self, uint32_t a, void* b);
extern "C" void TESQuest_ClearLocAlias(void* self, void* b);

struct Cls_14056aff0 {
    void** vtbl;
    uint8_t unk08[8];
    void* unk10;
    uint32_t unk18;
    uint8_t unk1c[0x38];
    uint32_t unk54;
};

struct Sub_14056aff0 {
    uint8_t unk00[0xf4];
    uint8_t unk_f4;
};

extern "C" void BGSLocAlias_UpdateFromExternalAlias(Cls_14056aff0* self)
{
    void* p = self->unk10;
    if (p == nullptr) {
        return;
    }
    if ((static_cast<Sub_14056aff0*>(p)->unk_f4 & 1) == 0) {
        return;
    }
    void* r = reinterpret_cast<void*(*)(void*)>(self->vtbl[4])(self);
    if (r == nullptr) {
        return;
    }
    void* rdi = nullptr;
    if ((static_cast<Sub_14056aff0*>(r)->unk_f4 & 1) != 0) {
        rdi = TESQuest_GetAliasedLoc(r, self->unk54);
    }
    void* rax = TESQuest_GetAliasedLoc(self->unk10, self->unk18);
    if (rax == rdi) {
        return;
    }
    if (rdi != nullptr) {
        TESQuest_ForceLocIntoAlias(self->unk10, self->unk18, rdi);
        return;
    }
    if (rax != nullptr) {
        TESQuest_ClearLocAlias(self->unk10, self);
    }
}
}   // namespace f4m_14056aff0

// @f4 0x14056b080
// BGSLocAlias::GetLinkedAlias   bgslocalias.cpp:342
namespace f4m_14056b090 {
extern void *TESQuest_GetAlias(void *owner, uint32_t identifier);
// src: RTTI for BGSLocAlias, reasoned resolution through the alias owner.
void *ResolveLocationAlias(void *alias) {
  typedef void *(*GetOwner)(void *);
  GetOwner *methods = *static_cast<GetOwner **>(alias);
  void *owner = methods[4](alias);
  if (owner)
    return TESQuest_GetAlias(owner,
                         *reinterpret_cast<const uint32_t *>(
                             static_cast<const uint8_t *>(alias) + 0x54));
  return 0;
}
}   // namespace f4m_14056b090

// @f4 0x14056b0c0
// <lambda_a5f710773447911adac340f710f861c5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14056b0d0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a5f71077_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14056b0d0

// @f4 0x14056b150
// <lambda_4129046f619562736ce8d8669e1c70fb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14056b160 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_4129046f_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14056b160

// @f4 0x14056b170
// <lambda_4129046f619562736ce8d8669e1c70fb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14056b180 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_4129046f(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14056b180

// @f4 0x14056b860
// BGSBaseAlias::BGSBaseAlias   bgsbasealias.h:45
namespace f4m_14056b870 {
uint64_t BSFixedString_ctor(uint64_t, uint32_t);

extern unsigned char DAT_142cb5488[];

uint64_t BGSBaseAlias_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cb5488);
    BSFixedString_ctor((arg1 + 8), 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0xffffffffu;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = 0;
    *reinterpret_cast<uint16_t*>(arg1 + 0x20) = static_cast<uint16_t>(0);
    return arg1;
}
}   // namespace f4m_14056b870

// @f4 0x1429d3cb0
// `dynamic initializer for 'BGSLocAlias::Type''   bgslocalias.cpp:29
namespace f4m_1429d3cc0 {
extern unsigned char BGSLocAlias_Type[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void destroy_Type();

void init_Type()
{
    BSFixedString_ctor(BGSLocAlias_Type, "Loc");
    atexit_f(destroy_Type);
}
}   // namespace f4m_1429d3cc0

// @f4 0x142b6d450
// `dynamic atexit destructor for 'BGSLocAlias::Type''
namespace f4m_142b6d460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSLocAlias_Type;
void BSFixedString_dtor(void *object);

void destroy_Type() { BSFixedString_dtor(&BGSLocAlias_Type); }
}   // namespace f4m_142b6d460
