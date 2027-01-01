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

// @f4 0x14056b1a0
// BSCRC32::CRC<BGSBaseAlias const *>   bscrc32.h:107
namespace f4m_14056b1b0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14056b1b0

// @f4 0x14056b1c0
// BSCRC32::CRC<BGSBaseAlias const *>   bscrc32.h:96
namespace f4m_14056b1d0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_14056b1d0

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

// @f4 0x14056b380
// Find<BGSBaseAlias *,ArrayEqualFunctor<BGSBaseAlias *,BGSBaseAlias *>,BSTArrayHeapAllocator,BGSBaseAlias *>   bstarrayalg.h:197
namespace f4m_14056b390 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14056b390

// @f4 0x14056b3d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>   bstscattertable.h:342
namespace f4m_14056b3e0 {
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t bucketCount;
    uint8_t unknown008[8];
    HashNode* endMarker;
};

bool BSTScatterTableKernel_GetAt(HashTable* table, HashNode* buckets, uint32_t index, uint64_t* key, uint64_t* valueOut)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint64_t slot = (uint64_t)(table->bucketCount - 1) & index;
        HashNode* node = &buckets[slot];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *key;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->endMarker);
        }
    }
    bool result = (found != NULL);
    if (result)
        *valueOut = found->value;
    return result;
}
}   // namespace f4m_14056b3e0

// @f4 0x14056b440
// RemoveFirstEqual<BGSBaseAlias *,ArrayEqualFunctor<BGSBaseAlias *,BGSBaseAlias *>,BSTArrayHeapAllocator,BGSBaseAlias *>   bstarrayalg.h:409
namespace f4m_14056b450 {
// A BSTArray of 8-byte elements on the heap allocator.
struct BSTPointerArray {
    bool Remove(void* const& item);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: reasoned name (BSTArray remove of the first element equal to item)
bool BSTPointerArray::Remove(void* const& item)
{
    uint32_t index = 0xffffffff;
    for (int i = 0; (uint32_t)i < base.size && index == 0xffffffff; ++i) {
        if (((void**)allocator.data)[i] == item)
            index = i;
    }
    if (index != 0xffffffff) {
        if (base.size == 1) {
            if (allocator.data)
                base.size = 0;
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, 8);
            --base.size;
        }
    }
    return index != 0xffffffff;
}
}   // namespace f4m_14056b450

// @f4 0x14056b4e0
// RemoveFirstEqual<BGSBaseAlias *,BSTArrayHeapAllocator,BGSBaseAlias *>   bstarrayalg.h:417
namespace f4m_14056b4f0 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_f(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_14056b4f0

// @f4 0x14056b580
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:438
namespace f4m_14056b590 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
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
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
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
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14056b590

// @f4 0x14056b6f0
// BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1058
namespace f4m_14056b700 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_14056b700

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

// @f4 0x14056b8a0
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::~BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14056b8b0 {
struct BGSBaseAlias;  // BGSBaseAlias
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>
struct BGSBaseAliasPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSBaseAliasPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14056b8b0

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

// @f4 0x14056b9e0
// BSTScatterTableEntry<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14056b9f0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned);

class BGSBaseAlias;

struct AliasEntry
{
    const BGSBaseAlias* Key;   // 0x00
    unsigned int Value;        // 0x08
    AliasEntry* pNext;         // 0x10
};

// BSTScatterTableEntry<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'  // src: PDB 1.10.155
AliasEntry* BSTScatterTableEntry_scalar_deleting_destructor(AliasEntry* entry, int flags)
{
    entry->pNext = nullptr;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, entry, false);
    }
    return entry;
}
}   // namespace f4m_14056b9f0

// @f4 0x14056ba30
// BSTScatterTableEntry<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14056ba40 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14056ba40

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

// @f4 0x14056baf0
// BGSLocAlias::`scalar deleting destructor'
namespace f4m_14056bb00 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void ReleaseMemory(void* allocation)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
}

class BGSLocAlias;
void BGSLocAlias_dtor(BGSLocAlias* alias);

BGSLocAlias* BGSLocAlias_scalar_deleting_destructor(BGSLocAlias* alias, uint32_t flags)
{
    BGSLocAlias_dtor(alias);
    if (flags & 1)
        ReleaseMemory(alias);
    return alias;
}
}   // namespace f4m_14056bb00

// @f4 0x14056bb50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14056bb60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14056bb60

// @f4 0x14056bba0
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14056bbb0 {
struct BGSBaseAlias;  // BGSBaseAlias

// BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>
struct BGSBaseAliasPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSBaseAliasPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14056bbb0

// @f4 0x14056bbd0
// BGSLocAlias::ClearExternalQuest   bgslocalias.h:88
namespace f4m_14056bbe0 {
// BGSLocAlias_ClearExternalQuest: clears the pointer at +0x38.
// src: reasoned (name unknown)
struct Object_14056bbe0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    void*    value;  // 38

    void BGSLocAlias_ClearExternalQuest();
};

void Object_14056bbe0::BGSLocAlias_ClearExternalQuest()
{
    value = 0;
}
}   // namespace f4m_14056bbe0

// @f4 0x14056bbe0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:209
namespace f4m_14056bbf0 {
// BSTScatterTableKernel_ConstructEntry: builds a table entry in place from a key, a 32-bit value and the next entry of its chain. The entry
// is a private stand-in in own words (the layout of a scatter-table entry: key, value, next).

struct TableEntry
{
    TableEntry(void* const& key, const uint32_t& value, TableEntry* next) : key(key), value(value), next(next) {}

    void* key;
    uint32_t value;
    TableEntry* next;
};

void BSTScatterTableKernel_ConstructEntry(TableEntry* where, TableEntry* next, void* const& key, const uint32_t& value)
{
    new (where) TableEntry(key, value, next);
}
}   // namespace f4m_14056bbf0

// @f4 0x14056bc00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14056bc10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14056bc10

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

// @f4 0x14056bdf0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>   bstscattertable.h:301
namespace f4m_14056be00 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14056be00

// @f4 0x14056be50
// BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,B   bstscattertable.h:1133
namespace f4m_14056be60 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14056be60
{
    uint64_t key;
    uint64_t value;
    HashEntry_14056be60* next;
};

struct HashMap_14056be60
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14056be60* sentinel;
    uint64_t unk18;
    HashEntry_14056be60* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_14056be60* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_14056be60* found = nullptr;
    if (map->entries) {
        HashEntry_14056be60* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_14056be60

// @f4 0x14056bef0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:236
namespace f4m_14056bf00 {
// Scatter-table free slot search: walks the free offset backwards around the power-of-two table until it finds an
// entry with no chain link, and takes it from the free count.

struct ScatterEntry14056bf00
{
	uint64_t key;                  // 00
	uint64_t value;                // 08
	ScatterEntry14056bf00* next;  // 10
};

struct ScatterTable14056bf00
{
	ScatterEntry14056bf00* BSTScatterTableKernel_GetNewEntry(ScatterEntry14056bf00* a_entries);

	uint32_t unk00;       // 00
	uint32_t capacity;    // 04
	uint32_t freeCount;   // 08
	uint32_t freeOffset;  // 0C
};

ScatterEntry14056bf00* ScatterTable14056bf00::BSTScatterTableKernel_GetNewEntry(ScatterEntry14056bf00* a_entries)
{
	ScatterEntry14056bf00* entry = 0;
	if (freeCount) {
		uint32_t mask = capacity - 1;
		do {
			freeOffset = (freeOffset - 1) & mask;
			ScatterEntry14056bf00* candidate = a_entries + freeOffset;
			if (!candidate->next)
				entry = candidate;
		} while (!entry);
		--freeCount;
	}
	return entry;
}
}   // namespace f4m_14056bf00

// @f4 0x14056bf50
// BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>::Hash   bstscattertable.h:1634
namespace f4m_14056bf60 {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14056bf60

// @f4 0x14056c010
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14056c020 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_14056c020

// @f4 0x14056c050
// BGSLocAlias::QExternalQuest   bgslocalias.h:87
namespace f4m_14056c060 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* BGSLocAlias_QExternalQuest(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_14056c060

// @f4 0x14056c060
// BSTScatterTableDefaultKVStorage<BGSBaseAlias const *,unsigned int>::QKey   bstscattertable.h:1615
namespace f4m_14056c070 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_14056c070

// @f4 0x14056c070
// BSTScatterTableDefaultKVStorage<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *>::QKey   bstscattertable.h:1615
namespace f4m_14056c080 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* self) { return self; }
}   // namespace f4m_14056c080

// @f4 0x14056c080
// BSTScatterTableEntry<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14056c090 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_14056c090

// @f4 0x14056c090
// BSTScatterTableEntry<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14056c0a0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_2(void* self) { return self; }
}   // namespace f4m_14056c0a0

// @f4 0x14056c0a0
// BGSLocAlias::QType   bgslocalias.h:92
namespace f4m_14056c0b0 {
class BSFixedString;
class BGSLocAlias;
extern const BSFixedString BGSLocAlias_Type;

// src: RTTI identifies BGSLocAlias at BGSLocAlias_QType_f. The public BGSBaseAlias declaration names slot 3.
const BSFixedString& BGSLocAlias_QType(const BGSLocAlias*)
{
    return BGSLocAlias_Type;
}
}   // namespace f4m_14056c0b0

// @f4 0x14056c0b0
// BSTScatterTableDefaultKVStorage<BGSBaseAlias const *,unsigned int>::QValue   bstscattertable.h:1616
namespace f4m_14056c0c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14056c0c0

// @f4 0x14056c0c0
// BSTScatterTableDefaultKVStorage<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *>::QValue   bstscattertable.h:1616
namespace f4m_14056c0d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14056c0d0

// @f4 0x14056c0d0
// BSTScatterTableEntry<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14056c0e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14056c0e0

// @f4 0x14056c0e0
// BSTScatterTableEntry<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14056c0f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14056c0f0

// @f4 0x14056c0f0
// BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:916
namespace f4m_14056c100 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// src: reasoned
struct WorldCellSecondaryMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, WorldCellSecondaryMapTag> WorldCellSecondaryScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    WorldCellSecondaryScatterTable* table,
    WorldCellSecondaryScatterTable::Entry* entries,
    uint32_t hash,
    WorldCellSecondaryScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, WorldCellSecondaryMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, WorldCellSecondaryMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14056c100

// @f4 0x14056c200
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14056c210 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14056c210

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

// @f4 0x14056c590
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:370
namespace f4m_14056c5a0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14056c5a0

// @f4 0x14056c6e0
// BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1077
namespace f4m_14056c6f0 {
struct HashMap_14056c6f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14056c6f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14056c6f0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14056c6f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14056c6f0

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
