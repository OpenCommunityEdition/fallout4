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

// @f4 0x14056a650
// <lambda_95457f201b91b50493e5e11fbd9c8082>::operator()   bgsbasealias.h:166
namespace f4m_14056a660 {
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
int lambda_95457f20_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14056a660

// @f4 0x14056a680
// <lambda_95457f201b91b50493e5e11fbd9c8082>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_14056a690 {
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
int lambda_95457f20(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14056a690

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

// @f4 0x14056b1e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:606
namespace f4m_14056b1f0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_14056b1f0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14056b1f0

// @f4 0x14056b2b0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>   bstscattertable.h:606
namespace f4m_14056b2c0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_14056b2c0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14056b2c0

// @f4 0x14056b800
// BGSBaseAlias::BGSBaseAlias   bgsbasealias.h:59
namespace f4m_14056b810 {
// Constructor of a small alias record: vtable pointer, a BSFixedString name, an owner pointer, an id and two zeroed fields.
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    void* data;
};

extern char DAT_142cb5488;

class BGSBaseAlias {
public:
    BGSBaseAlias(void* owner_, int id_, const BSFixedString& name_);

    void* vtable;         // +0x00
    BSFixedString name;   // +0x08
    void* owner;          // +0x10
    int id;               // +0x18
    int unk1C;            // +0x1C
    uint16_t unk20;       // +0x20
};

BGSBaseAlias::BGSBaseAlias(void* owner_, int id_, const BSFixedString& name_)
    : vtable(&DAT_142cb5488), name(name_), owner(owner_), id(id_), unk1C(0), unk20(0)
{
}
}   // namespace f4m_14056b810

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

// @f4 0x14056b960
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_14056b970 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14056b970

// @f4 0x14056ba80
// BGSBaseAlias::`scalar deleting destructor'
namespace f4m_14056ba90 {
// src: PC_PDB_2019 0x14056ba90
// BGSBaseAlias::`scalar deleting destructor'

extern "C" {
    extern char DAT_142cb5488[];
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void MemoryManager_UpdateInitState(char*, unsigned int*);
    void Deallocate(void*, bool);
    void BSFixedString_dtor(void*);
}

class BGSBaseAlias
{
public:
    void* AliasName;                     // +0x08
    char pad[0x18];                      // +0x10 .. +0x28
};

// src: PC_PDB_2019 0x14056ba90
void* BGSBaseAlias_scalar_deleting_destructor(BGSBaseAlias* p, unsigned int flags)
{
    char* base = (char*)p;
    *(void**)p = DAT_142cb5488;
    BSFixedString_dtor(base + 8);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(p, false);
    }
    return p;
}
}   // namespace f4m_14056ba90

// @f4 0x14056bc70
// BGSBaseAlias::DetachFromAlias   bgsbasealias.h:202
namespace f4m_14056bc80 {
class BGSBaseAlias;

// Array of alias pointers stored per key (size at +0x10).
struct AliasArray {
    BGSBaseAlias** data;
    uint64_t capacity;
    uint32_t count;
};

struct AliasMapEntry {
    BGSBaseAlias* key;
    AliasArray* value;
    AliasMapEntry* next;
};

extern AliasMapEntry* DAT_143714188;
extern uint32_t DAT_14371416c;
extern uint32_t DAT_143714170;
extern AliasMapEntry* DAT_143714178;

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed);
}
bool RemoveFirstEqual_f(AliasArray& arr, BGSBaseAlias* const& value);
void* BSTArray_scalar_deleting_destructor(AliasArray* arr, uint32_t flags);

class BGSBaseAlias {
public:
    void DetachFromAlias(BGSBaseAlias* apAlias);
};

// src: PC_PDB_2019 0x14056bc80
void BGSBaseAlias::DetachFromAlias(BGSBaseAlias* apAlias)
{
    if (!apAlias)
        return;
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, (uint64_t)apAlias, 0);
    AliasMapEntry* entry = 0;
    if (DAT_143714188) {
        entry = &DAT_143714188[hash & (DAT_14371416c - 1)];
    }
    if (!entry || !entry->next)
        return;
    AliasMapEntry* end = DAT_143714178;
    AliasMapEntry* found = 0;
    do {
        if (entry->key == apAlias) {
            found = entry;
            break;
        }
        entry = entry->next;
    } while (entry && entry != end);
    entry = found;
    if (!entry)
        return;
    AliasArray* arr = entry->value;
    if (!arr)
        return;
    {
        BGSBaseAlias* self = this;
        RemoveFirstEqual_f(*arr, self);
    }
    if (arr->count != 0)
        return;
    {
    uint32_t hash2;
    BSCRC32::GenerateCRC(hash2, (uint64_t)apAlias, 0);
    if (DAT_143714188) {
        AliasMapEntry* head = &DAT_143714188[hash2 & (DAT_14371416c - 1)];
        if (head->next) {
            AliasMapEntry* prev = 0;
            AliasMapEntry* cur = head;
            do {
                if (cur->key == apAlias) {
                    AliasMapEntry* next = cur->next;
                    if (next == DAT_143714178) {
                        if (prev)
                            prev->next = DAT_143714178;
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(AliasMapEntry), next, sizeof(AliasMapEntry));
                        next->next = 0;
                    }
                    ++DAT_143714170;
                    break;
                }
                prev = cur;
                cur = cur->next;
            } while (cur != DAT_143714178);
        }
    }
    }
    BSTArray_scalar_deleting_destructor(arr, 1);
}
}   // namespace f4m_14056bc80

// @f4 0x14056c260
// BSTHashMapBase<BSTHashMapTraits<BGSBaseAlias const *,unsigned int,BSTDefaultScatterTable<BGSBaseAlias const *,unsigned int> > >::Remove   bsthashmap.h:238
namespace f4m_14056c270 {
struct UnkTable_14056c270
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14056c270
{
    uint64_t unk00;
    UnkTable_14056c270 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_14056c270* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_14056c270* owner, uint64_t* key)
{
    UnkTable_14056c270* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14056c270

// @f4 0x14056c2b0
// BSTHashMapBase<BSTHashMapTraits<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *> > >:   bsthashmap.h:238
namespace f4m_14056c2c0 {
struct UnkTable_14056c2c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14056c2c0
{
    uint64_t unk00;
    UnkTable_14056c2c0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_2(UnkTable_14056c2c0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_2(UnkOwner_14056c2c0* owner, uint64_t* key)
{
    UnkTable_14056c2c0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14056c2c0

// @f4 0x14056c300
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:691
namespace f4m_14056c310 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, hash, key, removed);
}
}   // namespace f4m_14056c310

// @f4 0x14056c320
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>   bstscattertable.h:691
namespace f4m_14056c330 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_2(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_2(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_2(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(table, hash, key, removed);
}
}   // namespace f4m_14056c330

// @f4 0x14056c340
// BGSBaseAlias::RemoveFromLinkedExternalMap   bgsbasealias.h:145
namespace f4m_14056c350 {
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned) throw();
}
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *) throw();
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void MemoryManager_Deallocate(void *, void *, bool) throw();
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct LinkedAliasArray {
  BSTArrayHeapAllocator a;
  BSTArrayBase b;
  ~LinkedAliasArray() throw() {
    if (a.data) {
      a.Deallocate();
      b.size = 0;
    }
    BSTArrayBase_dtor(&b);
    BSTArrayHeapAllocator_dtor(&a);
  }
  static void operator delete(void *p) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, p, false);
  }
};

class BGSBaseAlias;

struct LinkedAliasMap {
  struct Entry {
    BGSBaseAlias *key;
    LinkedAliasArray *value;
    Entry *next;
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(BGSBaseAlias *key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  __forceinline bool GetAt(BGSBaseAlias *key, LinkedAliasArray *&value) {
    unsigned hash = Hash(key);
    Entry *result = 0;
    if (entries) {
      Entry *cursor = entries + (hash & (capacity - 1));
      if (cursor && cursor->next) {
        do {
          if (cursor->key == key) {
            result = cursor;
            break;
          }
          cursor = cursor->next;
        } while (cursor && cursor != sentinel);
      }
    }
    bool found = result != 0;
    if (found)
      value = result->value;
    return found;
  }
  __forceinline void Erase(BGSBaseAlias *key) {
    unsigned hash = Hash(key);
    if (entries) {
      Entry *cursor = entries + (hash & (capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == key) {
            Entry *next = cursor->next;
            if (next == sentinel) {
              if (previous)
                previous->next = sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != sentinel);
      }
    }
  }
};

extern LinkedAliasMap DAT_143714168;

class BGSBaseAlias {
public:
  virtual ~BGSBaseAlias();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual BGSBaseAlias *GetLinkedAlias() throw();
  void DetachFromAlias(BGSBaseAlias *apAlias) throw();
  void RemoveFromLinkedExternalMap();
};

// src: PC_PDB_2019 0x14056c350
void BGSBaseAlias::RemoveFromLinkedExternalMap() {
  DetachFromAlias(GetLinkedAlias());
  LinkedAliasArray *pArray;
  if (DAT_143714168.GetAt(this, pArray) && pArray) {
    DAT_143714168.Erase(this);
    delete pArray;
  }
}
}   // namespace f4m_14056c350

// @f4 0x14056c4e0
// BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1159
namespace f4m_14056c4f0 {
// Chained hash container: bucket count, live entry count, a sentinel node and the bucket array.
struct HashContainer {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t count;
    uint32_t unk0c;
    void* sentinel;
    uint64_t unk18;
    void* buckets;
};

// Hashes a 64-bit value with the given seed and stores the 32-bit result in the low half of hash.
void BSCRC32_GenerateCRC(uint64_t* hash, uint64_t value, uint32_t seed);

// Unlinks the entry whose key matches from the bucket chain and returns whether it was found.
bool BSTScatterTableKernel_ConditionalRemoveAt(HashContainer* container, void* buckets, uint32_t hash, const uint64_t* key, uint32_t* out);

bool BSTScatterTableBase_RemoveImpl(HashContainer* self, const uint64_t* key)
{
    uint32_t out;
    uint64_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(self, self->buckets, (uint32_t)hash, key, &out);
}
}   // namespace f4m_14056c4f0

// @f4 0x14056c530
// BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,B   bstscattertable.h:1159
namespace f4m_14056c540 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_2(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_14056c540(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_14056c540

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
