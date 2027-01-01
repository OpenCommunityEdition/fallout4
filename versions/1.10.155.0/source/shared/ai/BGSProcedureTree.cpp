#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <type_traits>
#include "BSFixedString.h"
#include <string.h>
#include <atomic>

// @f4 0x1407056f0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140705700 {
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
}   // namespace f4m_140705700

// @f4 0x140705710
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140705720 {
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
}   // namespace f4m_140705720

// @f4 0x140705750
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140705760 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140705760

// @f4 0x140705760
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140705770 {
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
}   // namespace f4m_140705770

// @f4 0x1407057b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407057c0 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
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
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool lambda_4b841932_op_call(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1407057c0

// @f4 0x140705800
// LoadProcedureTreeItem   bgsproceduretree.cpp:603
namespace f4m_140705810 {
class L5810Loader;

// A string as the loader reads it (a pointer to pooled text).
struct L5810Name {
    void* data;
};

// An object made by a factory: slot 3 (vtable offset 0x18) loads it.
class L5810Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Load(L5810Loader* loader);  // 3
};

// A factory filed in the registry: slot 1 makes an object.
class L5810Factory {
public:
    virtual void Unk00();
    virtual L5810Object* Create();  // 1
};

// One registry entry (24 bytes): its key, factory and chain link.
struct L5810Entry {
    const void* key;            // 00
    L5810Factory* factory;      // 08
    L5810Entry* next;           // 10
};

// The factory registry: a hash map of type names to factories.
struct L5810Registry {
    char unk00[0x0C];           // 00
    uint32_t capacity;          // 0C
    char unk10[0x08];           // 10
    L5810Entry* sentinel;       // 18
    char unk20[0x300];          // 20
    L5810Entry* entries;        // 320
};

int32_t TESFile_GetTESChunk(L5810Loader* loader);                  // the current chunk's type
void TESFile_GetChunkData(L5810Loader* loader, char* buffer);       // reads the chunk's text
void TESFile_NextChunk(L5810Loader* loader);                     // moves to the next chunk
void BSFixedString_ctor(L5810Name* name, const char* text);       // makes a pooled string
void BSFixedString_dtor(L5810Name* name);                         // destroys the string
L5810Registry* BSTSingletonImplicit_QInstance();                              // the factory registry
void BSCRC32_GenerateCRC(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

// The registry entry filed under a key, or NULL.
__forceinline L5810Entry* L5810Find(L5810Registry* registry, const L5810Name& key)
{
    L5810Entry* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key.data, 0);
    L5810Entry* entries = registry->entries;
    if (entries) {
        L5810Entry* entry = &entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key.data) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != registry->sentinel);
        }
    }
    return found;
}

// Makes an object through the factory registered under a name, or returns NULL.
__forceinline L5810Object* L5810Make(L5810Registry* registry, const L5810Name& name)
{
    L5810Object* object = NULL;
    L5810Entry* entry = L5810Find(registry, name);
    if (entry && entry->factory) {
        object = entry->factory->Create();
    }
    return object;
}

// src: reasoned name (makes an object from its type name chunk; the real name is not known yet).
// When the current chunk is ANAM, reads the type name, makes the object through the registered factory and lets it
// load itself; returns it (or NULL).
L5810Object* LoadProcedureTreeItem_f(L5810Loader* loader)
{
    L5810Object* object = NULL;
    if (TESFile_GetTESChunk(loader) == 0x4D414E41) {
        char text[260];
        TESFile_GetChunkData(loader, text);
        TESFile_NextChunk(loader);
        L5810Name name;
        BSFixedString_ctor(&name, text);
        object = L5810Make(BSTSingletonImplicit_QInstance(), name);
        if (object) {
            object->Load(loader);
        }
        BSFixedString_dtor(&name);
    }
    return object;
}
}   // namespace f4m_140705810

// @f4 0x140705920
// BGSProcedureTreeConditionalItem::Copy   bgsproceduretree.cpp:106
namespace f4m_140705930 {
// The condition list a conditional procedure item carries.
struct ProcedureItemConditions {
    void* head;  // 00

    void TESCondition_Copy(ProcedureItemConditions* other);  // copies the other item's conditions
};

// src: RTTI .?AVBGSProcedureTreeConditionalItem@@; slot 1 of its vtable (inherited unchanged by derived items) copies
// another item's conditions. Its real name is not known yet.
class BGSProcedureTreeConditionalItem {
public:
    virtual void BGSProcedureTreeConditionalItem_Copy(BGSProcedureTreeConditionalItem* other);  // vtable slot 1

    ProcedureItemConditions conditions;  // 08
};

// Takes over the other item's conditions.
void BGSProcedureTreeConditionalItem::BGSProcedureTreeConditionalItem_Copy(BGSProcedureTreeConditionalItem* other)
{
    conditions.TESCondition_Copy(&other->conditions);
}
}   // namespace f4m_140705930

// @f4 0x140705940
// BGSProcedureTreeConditionalItem::InitItem   bgsproceduretree.cpp:132
namespace f4m_140705950 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void TESCondition_InitItem(void*);

void BGSProcedureTreeConditionalItem_InitItem(Object* apArg1)
{
    TESCondition_InitItem(&apArg1->m8);
}
}   // namespace f4m_140705950

// @f4 0x140705950
// BGSProcedureTreeConditionalItem::Load   bgsproceduretree.cpp:150
namespace f4m_140705960 {
// Loads a conditional item of a procedure tree from a plugin file: its conditions, then the file moves on to its
// next chunk.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.
class TESFile
{
public:
    void TESFile_NextChunk();   // moves to the next chunk (Skyrim SE counterpart: TESFile::NextChunk, skyrim_decomp)
};

// src: CommonLibF4 TESCondition.h
class TESCondition
{
public:
    void TESCondition_LoadCompact(TESFile* file);   // reads the conditions from the file

    void* head;
};

// src: RTTI (BGSProcedureTreeConditionalItem)
class BGSProcedureTreeConditionalItem
{
public:
    virtual ~BGSProcedureTreeConditionalItem();
    void BGSProcedureTreeConditionalItem_Load(TESFile* file);

    TESCondition conditions;
};

void BGSProcedureTreeConditionalItem::BGSProcedureTreeConditionalItem_Load(TESFile* file)
{
    conditions.TESCondition_LoadCompact(file);
    file->TESFile_NextChunk();
}
}   // namespace f4m_140705960

// @f4 0x140705980
// BGSProcedureTreeConditionalItem::CreateExecState   bgsproceduretree.cpp:156
namespace f4m_140705990 {
extern "C" void* BSTSingletonImplicit_QInstance_2();
extern "C" void* BSTFactoryManager_GetFactory(void* self, void* arg);

extern "C" void BGSProcedureTreeConditionalItem_CreateExecState(void* self)
{
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void* (__fastcall *Fn30)(void*);
    void* r = reinterpret_cast<Fn30>(vtable[6])(self);
    void* a = BSTSingletonImplicit_QInstance_2();
    void* obj = BSTFactoryManager_GetFactory(a, r);
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (__fastcall *Fn8)(void*);
        reinterpret_cast<Fn8>(vt[1])(obj);
    }
}
}   // namespace f4m_140705990

// @f4 0x1407059c0
// BGSProcedureTreeConditionalItem::ValidateExecState   bgsproceduretree.cpp:161
namespace f4m_1407059d0 {
struct Value
{
    uint64_t unknown000;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Value* unknown028();
    virtual Value* unknown030();
};

bool BGSProcedureTreeConditionalItem_ValidateExecState(Object* object, Object* other)
{
    Value* otherValue = other->unknown028();
    Value* objectValue = object->unknown030();
    return objectValue->unknown000 == otherValue->unknown000;
}
}   // namespace f4m_1407059d0

// @f4 0x140705a00
// BGSProcedureTreeProcedure::BGSProcedureTreeProcedure   bgsproceduretree.cpp:168
namespace f4m_140705a10 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
	unsigned __int64 u10;
};
extern void* DAT_142cef788[];
void TESCondition_ctor(void* apThis);
extern void* DAT_142cf9788[];

Object* BGSProcedureTreeProcedure_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142cef788;
	TESCondition_ctor(&apThis->k8);
	apThis->pVtable = DAT_142cf9788;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_140705a10

// @f4 0x140705a40
// BGSProcedureTreeProcedure::~BGSProcedureTreeProcedure   bgsproceduretree.cpp:172
namespace f4m_140705a50 {
extern "C" void* DAT_142cf9788;
extern "C" void* DAT_142cef788;
extern "C" void* DAT_142cef648;
extern "C" void TESCondition_dtor(void* self);

struct BGSProcedureTreeProcedure_140705a50 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void BGSProcedureTreeProcedure_dtor(BGSProcedureTreeProcedure_140705a50* self)
{
    self->vtable = &DAT_142cf9788;
    void* p = self->unk10;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
    }
    self->vtable = &DAT_142cef788;
    TESCondition_dtor(&self->unk08);
    self->vtable = &DAT_142cef648;
}
}   // namespace f4m_140705a50

// @f4 0x140705a90
// BGSProcedureTreeProcedure::Copy   bgsproceduretree.cpp:177
namespace f4m_140705aa0 {
class BSFixedString;

class ProcedureItem
{
public:
    virtual ~ProcedureItem();
    virtual void CopyFrom(const ProcedureItem* other);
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
    virtual const BSFixedString& GetTypeName() const;
};

class ProcedureItemCreator
{
public:
    virtual ~ProcedureItemCreator();
    virtual ProcedureItem* Create();
};

class ProcedureItemFactoryManager
{
public:
    ProcedureItemCreator* BSTFactoryManager_GetFactory_2(const BSFixedString& name);
};

ProcedureItemFactoryManager* BSTSingletonImplicit_QInstance_3();

struct ProcedureChildList
{
    void* head;
};

inline ProcedureItem* CreateProcedureItem(const BSFixedString& name)
{
    ProcedureItem* result = 0;
    ProcedureItemCreator* creator = BSTSingletonImplicit_QInstance_3()->BSTFactoryManager_GetFactory_2(name);
    if (creator)
        result = creator->Create();
    return result;
}

void TESCondition_Copy(ProcedureChildList* list, const ProcedureChildList* source, void* context);

class BGSProcedureTreeProcedure
{
public:
    const void* const* vtable;
    ProcedureChildList children;
    ProcedureItem* item;

    void BGSProcedureTreeProcedure_Copy(const BGSProcedureTreeProcedure* other, void* context);
};

void BGSProcedureTreeProcedure::BGSProcedureTreeProcedure_Copy(const BGSProcedureTreeProcedure* other, void* context)
{
    TESCondition_Copy(&children, &other->children, context);
    if (other) {
        item = other->item ? CreateProcedureItem(other->item->GetTypeName()) : 0;
        if (item)
            item->CopyFrom(other->item);
    }
}
}   // namespace f4m_140705aa0

// @f4 0x140705b30
// BGSProcedureTreeProcedure::Load   bgsproceduretree.cpp:218
namespace f4m_140705b40 {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::BSFixedString(const char*)); out of line
    BSFixedString* BSFixedString_ctor(const char* apString);
    // src: symbol map (BSFixedString::~BSFixedString); out of line
    void BSFixedString_dtor();

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019
enum CHUNK_ID
{
    CHUNK_PNAM = 0x4D414E50,
};

// src: PC_PDB_2019
class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(char* apBuffer);
    bool NextChunk();
};

// src: PC_PDB_2019
class TESCondition
{
public:
    void LoadCompact(TESFile* apFile);

    void* pHead;
};

// src: symbol map (IProcedure; vtable slots from the code)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void Load(TESFile* apFile);     // slot 4
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;

// src: reasoned name (creates a procedure of a registered type)
inline IProcedure* CreateProcedure(const BSFixedString& arTypeName)
{
    IProcedure* pProcedure = 0;
    IBSTCreator<IProcedure>* pCreator = BSTSingletonImplicit<ProcedureFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pProcedure = pCreator->Create();
    return pProcedure;
}

// src: PC_PDB_2019 (vtable slots from the code)
class BGSProcedureTreeConditionalItem
{
public:
    virtual ~BGSProcedureTreeConditionalItem();
    virtual void vt01();
    virtual void vt02();
    virtual void Load(TESFile* apFile);     // slot 3

    TESCondition Conditions;                // 08
};

// src: PC_PDB_2019
class BGSProcedureTreeProcedure : public BGSProcedureTreeConditionalItem
{
public:
    virtual void Load(TESFile* apFile);

    IProcedure* pProcedure;                 // 10
};

// src: PC_PDB_2019 0x140705b40
void BGSProcedureTreeProcedure::Load(TESFile* apFile)
{
    Conditions.LoadCompact(apFile);
    apFile->NextChunk();
    IProcedure* pNewProcedure = 0;
    if (apFile->GetTESChunk() == CHUNK_PNAM) {
        char ctypeNameID[260];
        apFile->GetChunkData(ctypeNameID);
        apFile->NextChunk();
        BSFixedString ctypeName;
        ctypeName.BSFixedString_ctor(ctypeNameID);
        pNewProcedure = CreateProcedure(ctypeName);
        if (pNewProcedure)
            pNewProcedure->Load(apFile);
        ctypeName.BSFixedString_dtor();
    }
    pProcedure = pNewProcedure;
}
}   // namespace f4m_140705b40

// @f4 0x140705c60
// BGSProcedureTreeProcedure::InitItem   bgsproceduretree.cpp:248
namespace f4m_140705c70 {
extern "C" void TESCondition_InitItem(void* self);

struct Obj_140705c70 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void BGSProcedureTreeProcedure_InitItem(Obj_140705c70* self, void* arg)
{
    TESCondition_InitItem(reinterpret_cast<uint8_t*>(self) + 8);
    void* p = self->unk10;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vt[5]);
        fn(p, arg);
    }
}
}   // namespace f4m_140705c70

// @f4 0x140705ca0
// BGSProcedureTreeProcedure::Process   bgsproceduretree.cpp:267
namespace f4m_140705cb0 {
class FUN_140705cb0_Handler
{
public:
    virtual void Unk00();
    virtual void Handle(void* value, void* item); // 0x08
};

struct FUN_140705cb0_Item
{
    uint8_t                 unk00[0x20];
    FUN_140705cb0_Handler* handler; // 0x20
};

// Reasoned: a visitor: passes its value (0x10) and the item to the item's handler.
struct FUN_140705cb0_Visitor
{
    void BGSProcedureTreeProcedure_Process(FUN_140705cb0_Item* const* item);

    uint8_t unk00[0x10];
    void*   value; // 0x10
};

void FUN_140705cb0_Visitor::BGSProcedureTreeProcedure_Process(FUN_140705cb0_Item* const* item)
{
    (*item)->handler->Handle(value, (void*)item);
}
}   // namespace f4m_140705cb0

// @f4 0x140705cc0
// BGSProcedureTreeProcedure::Validate   bgsproceduretree.cpp:256
namespace f4m_140705cd0 {
// BGSProcedureTreeProcedure_Validate: calls virtual function 6 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_140705cd0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object_140705cd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140705cd0* inner;  // 10

    void BGSProcedureTreeProcedure_Validate();
};

void Object_140705cd0::BGSProcedureTreeProcedure_Validate()
{
    inner->Unk06();
}
}   // namespace f4m_140705cd0

// @f4 0x140705ce0
// BGSProcedureTreeProcedure::ValidateExecState   bgsproceduretree.cpp:262
namespace f4m_140705cf0 {
// BGSProcedureTreeProcedure_ValidateExecState: calls virtual function 7 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_140705cf0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();  // 38
};

struct Object_140705cf0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140705cf0* inner;  // 10

    void BGSProcedureTreeProcedure_ValidateExecState();
};

void Object_140705cf0::BGSProcedureTreeProcedure_ValidateExecState()
{
    inner->Unk07();
}
}   // namespace f4m_140705cf0

// @f4 0x140705d00
// BGSProcedureTreeProcedure::SetParameterListToPointerMode   bgsproceduretree.cpp:274
namespace f4m_140705d10 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Handle(Arg* arg) = 0;  // vtable +0xf0
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void BGSProcedureTreeProcedure_SetParameterListToPointerMode(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BGSProcedureTreeProcedure_SetParameterListToPointerMode(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_140705d10

// @f4 0x140705d20
// BGSProcedureTreeProcedure::CreateExecState   bgsproceduretree.cpp:280
namespace f4m_140705d30 {
// BGSProcedureTreeProcedure_CreateExecState: calls virtual function 8 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_140705d30 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();  // 40
};

struct Object_140705d30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140705d30* inner;  // 10

    void BGSProcedureTreeProcedure_CreateExecState();
};

void Object_140705d30::BGSProcedureTreeProcedure_CreateExecState()
{
    inner->Unk08();
}
}   // namespace f4m_140705d30

// @f4 0x140705d40
// BGSProcedureTreeProcedure::GetCanSucceed   bgsproceduretree.cpp:327
namespace f4m_140705d50 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual bool Check() = 0;  // vtable +0xa8
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool BGSProcedureTreeProcedure_GetCanSucceed() const;
};

// True when there is a part and it says yes.
bool Owner::BGSProcedureTreeProcedure_GetCanSucceed() const
{
    return part && part->Check();
}
}   // namespace f4m_140705d50

// @f4 0x140705d70
// BGSProcedureTreeProcedure::GetAllowPreferredSpeed   bgsproceduretree.cpp:333
namespace f4m_140705d80 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual bool Check() = 0;  // vtable +0xd8
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool BGSProcedureTreeProcedure_GetAllowPreferredSpeed() const;
};

// True when there is a part and it says yes.
bool Owner::BGSProcedureTreeProcedure_GetAllowPreferredSpeed() const
{
    return part && part->Check();
}
}   // namespace f4m_140705d80

// @f4 0x140705da0
// BGSProcedureTreeProcedure::ReceiveVisitor   bgsproceduretree.cpp:339
namespace f4m_140705db0 {
struct VTable_140705db0 {
    void (*fn00)(void*, void*);
    void (*fn08)(void*, void*);
    void (*fn10)(void*, void*);
};

struct Obj_140705db0 {
    VTable_140705db0* vtable;
};

extern "C" void BGSProcedureTreeProcedure_ReceiveVisitor(Obj_140705db0* self, Obj_140705db0* other)
{
    VTable_140705db0* vt = other->vtable;
    vt->fn00(other, self);
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (p != nullptr) {
        VTable_140705db0* vt2 = other->vtable;
        vt2->fn10(other, p);
    }
    VTable_140705db0* vt3 = other->vtable;
    vt3->fn08(other, self);
}
}   // namespace f4m_140705db0

// @f4 0x140705df0
// BGSProcedureTreeProcedure::GetFlagOverrides   bgsproceduretree.cpp:288
namespace f4m_140705e00 {
// BGSProcedureTreeProcedure_GetFlagOverrides: calls virtual function 28 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_140705e00 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();  // E0
};

struct Object_140705e00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140705e00* inner;  // 10

    void BGSProcedureTreeProcedure_GetFlagOverrides();
};

void Object_140705e00::BGSProcedureTreeProcedure_GetFlagOverrides()
{
    inner->Unk1C();
}
}   // namespace f4m_140705e00

// @f4 0x140705e10
// BGSProcedureTreeProcedure::SetFlagOverrides   bgsproceduretree.cpp:293
namespace f4m_140705e20 {
// BGSProcedureTreeProcedure_SetFlagOverrides: calls virtual function 29 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_140705e20 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();  // E8
};

struct Object_140705e20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140705e20* inner;  // 10

    void BGSProcedureTreeProcedure_SetFlagOverrides();
};

void Object_140705e20::BGSProcedureTreeProcedure_SetFlagOverrides()
{
    inner->Unk1D();
}
}   // namespace f4m_140705e20

// @f4 0x140705e30
// BGSProcedureTreeProcedure::GetSuccessCompletesPackage   bgsproceduretree.cpp:298
namespace f4m_140705e40 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual bool Check() = 0;  // vtable +0xb0
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool BGSProcedureTreeProcedure_GetSuccessCompletesPackage() const;
};

// True when there is a part and it says yes.
bool Owner::BGSProcedureTreeProcedure_GetSuccessCompletesPackage() const
{
    return part && part->Check();
}
}   // namespace f4m_140705e40

// @f4 0x140705e60
// BGSProcedureTreeProcedure::GetCombatProcedure   bgsproceduretree.cpp:305
namespace f4m_140705e70 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual bool Check() = 0;  // vtable +0xc8
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool BGSProcedureTreeProcedure_GetCombatProcedure() const;
};

// True when there is a part and it says yes.
bool Owner::BGSProcedureTreeProcedure_GetCombatProcedure() const
{
    return part && part->Check();
}
}   // namespace f4m_140705e70

// @f4 0x140705e90
// BGSProcedureTreeProcedure::SetProcedure   bgsproceduretree.cpp:320
namespace f4m_140705ea0 {
class Owned_140705ea0
{
public:
    virtual ~Owned_140705ea0();
};

class Holder_140705ea0
{
public:
    void BGSProcedureTreeProcedure_SetProcedure(Owned_140705ea0* object);

    char pad00[0x10];
    Owned_140705ea0* object;    // 0x10
};

// Replaces the owned object, deleting the old one.
void Holder_140705ea0::BGSProcedureTreeProcedure_SetProcedure(Owned_140705ea0* newObject)
{
    delete object;
    object = newObject;
}
}   // namespace f4m_140705ea0

// @f4 0x140705fc0
// BGSProcedureTreeBranch::Copy   bgsproceduretree.cpp:372
namespace f4m_140705fd0 {
class TESForm;
class TESCondition;

namespace BSCRC32 {
void GenerateCRC(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

class BSFixedString {
public:
    const char* data;
};


extern __declspec(thread) unsigned etMemContextS;

extern void TESCondition_Copy(TESCondition* self, const TESCondition* apCopy, TESForm* apOwner);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, void* arFunctor, unsigned auiAllocSize, unsigned auiNewAllocSize, unsigned auiElemSize);

extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

struct BranchFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class IProcedureTreeItem;

struct ItemCreator {
    virtual void v0();
    virtual IProcedureTreeItem* Create();
};

struct ItemEntry {
    const char* key;
    ItemCreator* value;
    ItemEntry* next;
};

struct ItemFactory {
    char pad0[0xc];
    unsigned capacity;
    char pad10[8];
    ItemEntry* sentinel;
    ItemEntry local[32];
    ItemEntry* entries;

    __forceinline ItemEntry* Find(const BSFixedString& name)
    {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)name.data, 0);
        ItemEntry* found = 0;
        if (entries) {
            ItemEntry* e = entries + (hash & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key == name.data) {
                        found = e;
                        break;
                    }
                    e = e->next;
                    if (!e)
                        break;
                } while (e != sentinel);
            }
        }
        return found;
    }
};
extern ItemFactory& BSTSingletonImplicit_QInstance();

struct MemoryContext {
    unsigned prev;
    explicit MemoryContext(unsigned n) : prev(etMemContextS) { etMemContextS = n; }
    void restore() const { etMemContextS = prev; }
};

struct BranchData {
    BranchData() : a(0), b(0), c(0) {}
    void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }
    unsigned __int64 a;
    unsigned b;
    unsigned char c;
};

class IProcedureTreeItem {
public:
    virtual void v0();
    virtual void Copy(const IProcedureTreeItem* apCopy, TESForm* apOwner);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual const BSFixedString& GetName() const;
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual const BranchData* GetData() const;
    virtual void SetData(BranchData* apData);
    virtual bool HasData() const;
};

class BGSProcedureTreeConditionalItem : public IProcedureTreeItem {
public:
    char conditions[8];
};

class ItemArray {
public:
    IProcedureTreeItem** Data() const { return static_cast<IProcedureTreeItem**>(allocator.data); }

    __forceinline void Reserve(unsigned auiCount)
    {
        unsigned uiNeeded = base.size + auiCount;
        if (uiNeeded > allocator.capacity) {
            BranchFunctor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &allocator;
            BSTArrayBase_SetAllocSize(&base, &functor, allocator.capacity, uiNeeded, 8);
        }
    }

    __forceinline void Push(IProcedureTreeItem* apItem)
    {
        unsigned capacity = allocator.capacity;
        BranchFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        unsigned index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 8);
        functor.vtable = DAT_142c496c8;
        new (&Data()[index]) IProcedureTreeItem*(apItem);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    virtual void Copy(const IProcedureTreeItem* apCopy, TESForm* apOwner);

    ItemArray ChildrenA;
    unsigned uiFlags;
};

// src: PC_PDB_2019 0x140705fd0
void BGSProcedureTreeBranch::Copy(const IProcedureTreeItem* apCopy, TESForm* apOwner)
{
    const BGSProcedureTreeBranch* pCopy = static_cast<const BGSProcedureTreeBranch*>(apCopy);
    TESCondition_Copy(reinterpret_cast<TESCondition*>(conditions), reinterpret_cast<const TESCondition*>(pCopy->conditions), apOwner);
    uiFlags = pCopy->uiFlags;
    unsigned uiCount = pCopy->ChildrenA.base.size;
    ItemArray* pChildren = &ChildrenA;
    pChildren->Reserve(uiCount);
    for (unsigned i = 0; i < uiCount; ++i) {
        const BSFixedString& name = pCopy->ChildrenA.Data()[i]->GetName();
        IProcedureTreeItem* pNew = 0;
        ItemEntry* it = BSTSingletonImplicit_QInstance().Find(name);
        if (it && it->value)
            pNew = it->value->Create();
        pChildren->Push(pNew);
        IProcedureTreeItem* pItem = pChildren->Data()[i];
        pItem->Copy(pCopy->ChildrenA.Data()[i], apOwner);
    }
    if (HasData()) {
        BranchData* pData = 0;
        if (pCopy->GetData()) {
            MemoryContext context(0x70);
            pData = new BranchData;
            *pData = *pCopy->GetData();
            context.restore();
        }
        SetData(pData);
    }
}
}   // namespace f4m_140705fd0

// @f4 0x140706250
// BGSProcedureTreeBranch::Load   bgsproceduretree.cpp:462
namespace f4m_140706260 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140706260Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The id of a record chunk.  src: PC_PDB_2019 0x140706260 (callee TESFile::GetTESChunk)
enum CHUNK_ID {
    CHUNK_ID_PRCB = 0x42435250
};

// A plugin file being read.  src: PC_PDB_2019 0x140706260 (callee names)
class TESFile {
public:
    bool NextChunk();
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);
};

class TESConditionItem;

// A list of conditions.  src: PC_PDB_2019 0x140706260 (callee TESCondition::LoadCompact)
class TESCondition {
public:
    void LoadCompact(TESFile* apFile);

    TESConditionItem* pHead;
};

class IProcedureTreeItem;

// src: PC_PDB_2019 0x140706260 (callee name)
IProcedureTreeItem* LoadProcedureTreeItem(TESFile* apFile);

// The engine's dynamic array.  src: PC_PDB_2019 0x140706260 (field type)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        Unknown140706260Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(this->data) + index) T(item);
        }
    }
};

// A procedure tree item with conditions.  src: PC_PDB_2019 0x140706260 (base class)
class BGSProcedureTreeConditionalItem {
public:
    virtual ~BGSProcedureTreeConditionalItem();

    TESCondition Conditions;
};

// A procedure tree item with children.  src: PC_PDB_2019 0x140706260
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    virtual void Load(TESFile* apFile);

    BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator> ChildrenA;
    uint32_t uiFlags;
};

// The PRCB chunk: how many children follow and the branch flags.
struct Unknown140706260Data {
    uint32_t uiCount;
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140706260
void BGSProcedureTreeBranch::Load(TESFile* apFile)
{
    Conditions.LoadCompact(apFile);
    apFile->NextChunk();
    if (apFile->GetTESChunk() == CHUNK_ID_PRCB) {
        Unknown140706260Data dataStruct = {};
        apFile->GetChunkData(&dataStruct, sizeof(dataStruct));
        apFile->NextChunk();
        uiFlags = dataStruct.uiFlags;
        for (uint32_t i = 0; i < dataStruct.uiCount; ++i) {
            IProcedureTreeItem* pItem = LoadProcedureTreeItem(apFile);
            if (pItem) {
                ChildrenA.Add(pItem);
            }
        }
    }
}
}   // namespace f4m_140706260

// @f4 0x140706360
// BGSProcedureTreeBranch::InitItem   bgsproceduretree.cpp:488
namespace f4m_140706370 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void TESCondition_InitItem(uint64_t);

void BGSProcedureTreeBranch_InitItem(int64_t argument1,uint64_t argument2)



{

  int64_t *value1;

  int64_t value2;

  uint64_t value3;

  

  TESCondition_InitItem((uint64_t)(argument1 + 8));

  if (*(uint32_t *)(argument1 + 0x20) != 0) {

    value3 = (uint64_t)*(uint32_t *)(argument1 + 0x20);

    value2 = 0;

    do {

      value1 = *(int64_t **)(value2 + *(int64_t *)(argument1 + 0x10));

      (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x10)))((uint64_t)(value1), (uint64_t)(argument2));

      value2 = value2 + 8;

      value3 = value3 - 1;

    } while (value3 != 0);

  }

  return;

}
}   // namespace f4m_140706370

// @f4 0x1407063d0
// BGSProcedureTreeBranch::SetParameterListToPointerMode   bgsproceduretree.cpp:498
namespace f4m_1407063e0 {
struct Entry
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028(void* value, uint8_t flag) = 0;
};

struct Object
{
    uint8_t unknown000[0x10];
    Entry** entries;
    uint8_t unknown018[0x8];
    uint32_t count;
};

void BGSProcedureTreeBranch_SetParameterListToPointerMode(Object* object, void* value, uint8_t flag)
{
    uint32_t count = object->count;
    if (count == 0)
        return;
    uint64_t index = 0;
    uint64_t remaining = count;
    do
    {
        Entry* entry = object->entries[index];
        entry->unknown028(value, flag);
        ++index;
    } while (--remaining != 0);
}
}   // namespace f4m_1407063e0

// @f4 0x140706440
// BGSProcedureTreeBranch::GetCanSucceed   bgsproceduretree.cpp:536
namespace f4m_140706450 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual bool unknown058();
};

struct Container
{
    uint8_t unknown000[0x10];
    Element** elements;
    uint8_t unknown018[0x8];
    uint32_t count;
};

void BGSProcedureTreeBranch_GetCanSucceed(Container* container)
{
    uint32_t count = container->count;
    bool done = false;
    for (uint32_t index = 0; index < count && !done; ++index)
        done = container->elements[index]->unknown058();
}
}   // namespace f4m_140706450

// @f4 0x1407064a0
// BGSProcedureTreeBranch::ValidateExecState   bgsproceduretree.cpp:508
namespace f4m_1407064b0 {
// addr: 0x1407064b0
// src: public symbol name, PC_PDB_2019 0x1407064b0

template <class T>
class BSTArray_1407064b0 {
public:
    T& operator[](uint32_t auiIndex) const { return data[auiIndex]; }

    T* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

// Type key of a procedure tree item or exec state; two keys are equal when they hold the same pointer.
class ProcedureTreeTypeKey_1407064b0 {
public:
    bool operator==(const ProcedureTreeTypeKey_1407064b0& arKey) const { return pData == arKey.pData; }

    void* pData;
};

class IProcedureTreeExecState_1407064b0 {
public:
    virtual ~IProcedureTreeExecState_1407064b0();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual const ProcedureTreeTypeKey_1407064b0& GetType() const;
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
};

class BGSProcedureTreeOneChildExecState_1407064b0 : public IProcedureTreeExecState_1407064b0 {
public:
    virtual uint32_t GetCurrentChildIndex() const = 0;

    IProcedureTreeExecState_1407064b0* pChildState;
    uint32_t uiCurrentChild;
};

class IProcedureTreeItem_1407064b0 {
public:
    virtual ~IProcedureTreeItem_1407064b0();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual const ProcedureTreeTypeKey_1407064b0& GetExecStateType() const = 0;
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual bool ValidateExecState(const IProcedureTreeExecState_1407064b0& arState) const;
};

class BGSProcedureTreeConditionalItem_1407064b0 : public IProcedureTreeItem_1407064b0 {
public:
    void* pConditionsUnknown08;
};

class BGSProcedureTreeBranch_1407064b0 : public BGSProcedureTreeConditionalItem_1407064b0 {
public:
    bool BGSProcedureTreeBranch_ValidateExecState(const IProcedureTreeExecState_1407064b0& arState) const;

    BSTArray_1407064b0<IProcedureTreeItem_1407064b0*> ChildrenA;
    uint32_t uiFlags;
};

bool BGSProcedureTreeBranch_1407064b0::BGSProcedureTreeBranch_ValidateExecState(const IProcedureTreeExecState_1407064b0& arState) const {
    bool bSameType = GetExecStateType() == arState.GetType();
    if (bSameType) {
        const BGSProcedureTreeOneChildExecState_1407064b0& rState = static_cast<const BGSProcedureTreeOneChildExecState_1407064b0&>(arState);
        IProcedureTreeExecState_1407064b0* pChildState = rState.pChildState;
        const uint32_t uiChild = rState.GetCurrentChildIndex();
        if (ChildrenA.size != 0 && uiChild >= ChildrenA.size) {
            return false;
        }
        if (pChildState) {
            return ChildrenA[uiChild]->ValidateExecState(*pChildState);
        }
        bSameType = true;
    }
    return bSameType;
}
}   // namespace f4m_1407064b0

// @f4 0x140706550
// BGSProcedureTreeBranch::ReceiveVisitor   bgsproceduretree.cpp:549
namespace f4m_140706560 {
struct BehaviorGroup;
struct BehaviorVisitor;
struct BehaviorNode;

struct BehaviorNodeDispatch
{
    std::aligned_storage<0x68, 8>::type nodeMethods;
    void (*visit)(BehaviorNode* node, BehaviorVisitor* visitor);
};

struct BehaviorNode
{
    const BehaviorNodeDispatch* dispatch;
};

struct BehaviorVisitorDispatch
{
    void (*enterGroup)(BehaviorVisitor* visitor, BehaviorGroup* group);
    void (*leaveGroup)(BehaviorVisitor* visitor, BehaviorGroup* group);
    void (*visitNode)(BehaviorVisitor* visitor, BehaviorNode* node);
    bool (*shouldStop)(BehaviorVisitor* visitor);
};

struct BehaviorVisitor
{
    const BehaviorVisitorDispatch* dispatch;
};

struct BehaviorGroup : BehaviorNode
{
    void* groupState;
    BehaviorNode** children;
    size_t capacity;
    uint32_t childCount;

    void BGSProcedureTreeBranch_ReceiveVisitor(BehaviorVisitor* visitor);
};

void BehaviorGroup::BGSProcedureTreeBranch_ReceiveVisitor(BehaviorVisitor* visitor)
{
    visitor->dispatch->enterGroup(visitor, this);
    const uint32_t count = childCount;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (visitor->dispatch->shouldStop(visitor))
            break;

        BehaviorNode* child = children[index];
        child->dispatch->visit(child, visitor);
    }
    visitor->dispatch->leaveGroup(visitor, this);
}
}   // namespace f4m_140706560

// @f4 0x1407065f0
// BGSProcedureTreeOneChildExecState::SetChildState   bgsproceduretree.cpp:635
namespace f4m_140706600 {
struct Context_140706600
{
    void* first;                // 0x00
    char pad08[0x18 - 0x8];
    void* second;               // 0x18
};

struct DetachInfo_140706600
{
    void* first;
    void* second;
};

class Listener_140706600;

class Registry_140706600
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Remove(Listener_140706600* listener);     // 0x10
};

class Listener_140706600
{
public:
    virtual void Unk00();
    virtual void Detach(DetachInfo_140706600* info);       // 0x08
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void* GetKey();                                // 0x28
};

void* BSTSingletonImplicit_QInstance_2();
Registry_140706600* BSTFactoryManager_GetFactory(void* manager, void* key);

struct Owner_140706600
{
    void BGSProcedureTreeOneChildExecState_SetChildState(Listener_140706600* listener, Context_140706600** context);

    void* vtable;                       // 0x00
    Listener_140706600* listener;       // 0x08
};

// Replaces the listener: the old one is detached with the context's info and removed from its registry.
void Owner_140706600::BGSProcedureTreeOneChildExecState_SetChildState(Listener_140706600* newListener, Context_140706600** context)
{
    if (listener == newListener)
        return;
    if (listener)
    {
        Context_140706600* source = *context;
        DetachInfo_140706600 info = { source->first, source->second };
        listener->Detach(&info);
        Listener_140706600* old = listener;
        if (old)
        {
            Registry_140706600* registry = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance_2(), old->GetKey());
            if (registry)
                registry->Remove(old);
        }
    }
    listener = newListener;
}
}   // namespace f4m_140706600

// @f4 0x140706690
// BGSProcedureTreeOneChildExecState::SaveGame   bgsproceduretree.cpp:653
namespace f4m_1407066a0 {
uint64_t BGSSaveGameBuffer_SaveString(uint64_t, uint64_t, uint32_t);
class DispatchInterface1407066a0_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSFixedString_QString(uint64_t);
class DispatchInterface1407066a0_59 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};

extern unsigned char DAT_142c4bb83[];

uint64_t BGSProcedureTreeOneChildExecState_SaveGame(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface1407066a0_24*>(value1)->Invoke();
        const uint64_t callResult2 = BSFixedString_QString(callResult1);
        BGSSaveGameBuffer_SaveString(arg2, callResult2, 0);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
        return reinterpret_cast<DispatchInterface1407066a0_59*>(value6)->Invoke(arg2, arg3);
    }
    return BGSSaveGameBuffer_SaveString(arg2, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
}
}   // namespace f4m_1407066a0

// @f4 0x140706810
// BGSProcedureTreeOneChildExecState::InitLoadGame   bgsproceduretree.cpp:683
namespace f4m_140706820 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x40
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void BGSProcedureTreeOneChildExecState_InitLoadGame(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BGSProcedureTreeOneChildExecState_InitLoadGame(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_140706820

// @f4 0x140706830
// BGSProcedureTreeSequence::Process   bgsproceduretree.cpp:695
namespace f4m_140706840 {
// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};

class TESForm;
class TESPackage;
class IAIWorldLocation;

// src: symbol map (ActorPackage)
class ActorPackage
{
public:
    uint8_t pad00[0x08];
    TESPackage* pPackage;               // 08
};

// src: symbol map (AIProcess)
class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();
    void SetSandboxLocation(const IAIWorldLocation* apLocation);
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    uint8_t pad000[0x300];
    AIProcess* pCurrentProcess;         // 300
};

// stand-in: the parameters a procedure tree is processed with
struct BGSProcessParams
{
    Actor* pActor;                      // 00
    uint8_t pad08[0x10 - 0x08];
    void* pTarget;                      // 10
    ActorPackage* pActorPackage;        // 18
    uint8_t pad20[0x31 - 0x20];
    bool bReevaluate;                   // 31
};

// stand-in: what a condition is evaluated on
struct ConditionCheckParams
{
    // src: symbol map (ConditionCheckParams::ConditionCheckParams); out of line
    ConditionCheckParams* ConditionCheckParams_ctor();
    void InitFromForm(const TESForm* apForm);

    Actor* pSubject;                    // 00
    uint8_t pad08[0x20 - 0x08];
    void* pActor;                       // 20
    void* pTarget;                      // 28
    uint8_t pad30[0x70 - 0x30];
};

// src: PC_PDB_2019 (TESCondition)
class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;

    void* pHead;
};

class BGSProcessContext;
class BSFixedString;

// src: symbol map (BGSProcedureCleanUpContext)
struct BGSProcedureCleanUpContext
{
    Actor* pActor;                      // 00
    ActorPackage* pActorPackage;        // 08
};

// src: symbol map (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext& arContext);       // slot 1
    virtual void ve02();
    virtual void ve03();
    virtual void ve04();
    // src: reasoned name (slot 5, the registered type name of the exec state)
    virtual const BSFixedString& GetTypeName() const;
    virtual void ve06();
    virtual void ve07();
    virtual void ve08();
    // src: reasoned name (slot 9, the index of the child being run)
    virtual uint32_t GetCurrentChildIndex() const;
};

// src: symbol map (BGSProcedureTreeOneChildExecState)
class BGSProcedureTreeOneChildExecState : public IProcedureTreeExecState
{
public:
    void SetChildState(IProcedureTreeExecState* apChildState, BGSProcessContext& arContext);

    IProcedureTreeExecState* pChildState;   // 08
};

// src: symbol map (BGSProcedureTreeSequenceExecState)
class BGSProcedureTreeSequenceExecState : public BGSProcedureTreeOneChildExecState
{
public:
    uint32_t uiIndex;                       // 10
};

// src: PC_PDB_2019 (BGSProcessContext)
class BGSProcessContext
{
public:
    BGSProcessContext(BGSProcessParams& arParams, IProcedureTreeExecState& arExecState, bool abSuccessCompletesPackage)
        : rParams(arParams), rExecState(arExecState), bNodeDone(false), bNodeSucceeded(false), bSuccessCompletesPackage(abSuccessCompletesPackage) {}

    void SetNodeSucceeded();
    void SetNodeFailed();

    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

// src: symbol map (IProcedureTreeItem)
class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
    virtual void vi01();
    virtual void vi02();
    virtual void vi03();
    virtual void Process(BGSProcessContext& arContext) const;          // slot 4
    virtual void vi05();
    virtual void vi06();
    virtual IProcedureTreeExecState* CreateExecState() const;          // slot 7
    // src: reasoned name (slot 8, whether the item succeeding completes the package)
    virtual bool GetSuccessCompletesPackage() const;
    virtual void vi09();
    // src: reasoned name (slot 10, whether the item can run in this context)
    virtual bool CanProcess(BGSProcessContext& arContext) const;

    TESCondition Conditions;                // 08
};

// src: symbol map (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    BSTArray<IProcedureTreeItem*> Children; // 10
    uint32_t uiFlags;                       // 28
};

// src: symbol map (BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>)
template <class T, class Base>
class BGSTypedItem : public Base
{
};

// src: symbol map (`anonymous namespace'::ApplyFlagOverrides)
void ApplyFlagOverrides_f(BGSProcessContext& arContext, const IProcedureTreeItem* apItem);

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;              // slot 1
    virtual void Destroy(T* apObject) const;    // slot 2
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    const Creator* GetFactory(const Key& key);
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: symbol map (BGSProcedureTreeExecStateFactory)
class BGSProcedureTreeExecStateFactory
{
public:
    typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> Factory;

    static void DestroySafe(IProcedureTreeExecState* apState)
    {
        if (apState) {
            const IBSTCreator<IProcedureTreeExecState>* pCreator = BSTSingletonImplicit<Factory>::QInstance().GetFactory(apState->GetTypeName());
            if (pCreator)
                pCreator->Destroy(apState);
        }
    }
};

// src: PC_PDB_2019 (BGSProcedureTreeSequence)
class BGSProcedureTreeSequence : public BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch>
{
public:
    virtual void Process(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x140706840
void BGSProcedureTreeSequence::Process(BGSProcessContext& arContext) const
{
    const uint32_t uiCount = Children.size;
    BGSProcedureTreeSequenceExecState& rExecState = static_cast<BGSProcedureTreeSequenceExecState&>(arContext.rExecState);
    Actor* pActor = arContext.rParams.pActor;
    IProcedureTreeItem* pChild = 0;
    ActorPackage* pPackage = pActor->pCurrentProcess->GetActorPackageThatIsRunning();
    TESPackage* pPackageForm = pPackage ? pPackage->pPackage : 0;
    if (rExecState.pChildState && !arContext.rParams.bReevaluate) {
        pChild = Children[rExecState.GetCurrentChildIndex()];
    } else {
        ConditionCheckParams conditionParams;
        conditionParams.ConditionCheckParams_ctor();
        conditionParams.pSubject = pActor;
        conditionParams.InitFromForm(reinterpret_cast<const TESForm*>(arContext.rParams.pActorPackage->pPackage));
        conditionParams.pTarget = arContext.rParams.pTarget;
        conditionParams.pActor = arContext.rParams.pActor;
        uint32_t uiRemaining = uiCount;
        uint32_t uiIndex = rExecState.GetCurrentChildIndex();
        while (uiRemaining) {
            IProcedureTreeItem* pItem = Children[uiIndex];
            if (pItem->CanProcess(arContext) && pItem->Conditions.IsTrue(conditionParams)) {
                pChild = pItem;
                rExecState.uiIndex = uiIndex;
                break;
            }
            if (rExecState.pChildState) {
                BGSProcedureCleanUpContext cleanUpContext;
                cleanUpContext.pActor = arContext.rParams.pActor;
                cleanUpContext.pActorPackage = arContext.rParams.pActorPackage;
                rExecState.pChildState->CleanUp(cleanUpContext);
                BGSProcedureTreeExecStateFactory::DestroySafe(rExecState.pChildState);
                rExecState.pChildState = 0;
            }
            ++uiIndex;
            --uiRemaining;
            if (uiIndex >= uiCount) {
                if (!(uiFlags & 1))
                    break;
                uiIndex = 0;
            }
        }
    }

    bool bReset = false;
    if (pChild) {
        bool bApplyOverrides = arContext.rParams.bReevaluate;
        if (!rExecState.pChildState) {
            rExecState.SetChildState(pChild->CreateExecState(), arContext);
            bApplyOverrides = true;
        }
        if (bApplyOverrides)
            ApplyFlagOverrides_f(arContext, pChild);
        IProcedureTreeExecState& rChildState = *rExecState.pChildState;
        BGSProcessContext childContext(arContext.rParams, rChildState, pChild->GetSuccessCompletesPackage());
        pChild->Process(childContext);
        ActorPackage* pNewPackage = arContext.rParams.pActor->pCurrentProcess->GetActorPackageThatIsRunning();
        TESPackage* pNewPackageForm = pNewPackage ? pNewPackage->pPackage : 0;
        if (pNewPackage != pPackage || pNewPackageForm != pPackageForm)
            return;
        if (!childContext.bNodeDone)
            return;
        uint32_t uiNext = rExecState.GetCurrentChildIndex() + 1;
        const bool bHasNext = uiNext < uiCount;
        if (!bHasNext) {
            bReset = (uiFlags & 1) != 0;
            uiNext = 0;
        }
        if (bHasNext || bReset) {
            arContext.rParams.pActor->pCurrentProcess->SetSandboxLocation(0);
            rExecState.SetChildState(0, arContext);
            rExecState.uiIndex = uiNext;
        } else
            arContext.SetNodeSucceeded();
    } else {
        rExecState.SetChildState(0, arContext);
        if (!(uiFlags & 1))
            arContext.SetNodeFailed();
        bReset = true;
    }
    if (bReset)
        rExecState.uiIndex = 0;
}
}   // namespace f4m_140706840

// @f4 0x140706b30
// BGSProcedureTreeSequenceExecState::SaveGame   bgsproceduretree.cpp:868
namespace f4m_140706b40 {
extern "C" void BGSProcedureTreeOneChildExecState_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newSize);

struct BSWriter_140706b40 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct Source_140706b40 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" void BGSProcedureTreeSequenceExecState_SaveGame(Source_140706b40* self, BSWriter_140706b40* writer)
{
    BGSProcedureTreeOneChildExecState_SaveGame(self);
    uint32_t value = self->unk10;
    uint32_t newSize = writer->unk14 + 4;
    if (newSize > writer->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    }
    uint32_t pos = writer->unk14;
    uint8_t* data = reinterpret_cast<uint8_t*>(writer->unk08);
    *reinterpret_cast<uint32_t*>(data + pos) = value;
    writer->unk14 = newSize;
}
}   // namespace f4m_140706b40

// @f4 0x140706b90
// BGSProcedureTreeSequenceExecState::LoadGame   bgsproceduretree.cpp:876
namespace f4m_140706ba0 {
// Loads a sequence procedure state from a save: its base state, then the index of its active child.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSLoadGameBuffer
{
public:
    void BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
};

// src: RTTI (BGSProcedureTreeOneChildExecState)
class BGSProcedureTreeOneChildExecState
{
public:
    void BGSProcedureTreeOneChildExecState_LoadGame(BGSLoadGameBuffer* buffer);   // the base class's own LoadGame

    unsigned char unknown000[0x10];
};

// src: RTTI (BGSProcedureTreeSequenceExecState)
class BGSProcedureTreeSequenceExecState : public BGSProcedureTreeOneChildExecState
{
public:
    void BGSProcedureTreeSequenceExecState_LoadGame(BGSLoadGameBuffer* buffer);

    uint32_t activeChildIndex;
};

void BGSProcedureTreeSequenceExecState::BGSProcedureTreeSequenceExecState_LoadGame(BGSLoadGameBuffer* buffer)
{
    BGSProcedureTreeOneChildExecState::BGSProcedureTreeOneChildExecState_LoadGame(buffer);
    buffer->BGSLoadGameBuffer_LoadDataEndian(&activeChildIndex, sizeof(activeChildIndex), sizeof(activeChildIndex));
}
}   // namespace f4m_140706ba0

// @f4 0x140706bd0
// BGSProcedureTreeSequenceExecState::InitLoadGame   bgsproceduretree.cpp:884
namespace f4m_140706be0 {
struct FUN_140706be0_Object
{
    uint64_t unk00;
    void* unk08;
};

struct FUN_140706be0_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

extern "C" void FUN_140706be0_VirtualMethod(void* rdx);

extern "C" void BGSProcedureTreeSequenceExecState_InitLoadGame(FUN_140706be0_Object* rcx)
{
    void* obj = rcx->unk08;

    if (obj != nullptr)
    {
        FUN_140706be0_VirtualTable* vtable = (FUN_140706be0_VirtualTable*)*(void**)obj;
        void* method_ptr = vtable->unk40;
        ((void (*)(void*))method_ptr)(obj);
    }
}
}   // namespace f4m_140706be0

// @f4 0x140706bf0
// BGSProcedureTreeStacked::Process   bgsproceduretree.cpp:892
namespace f4m_140706c00 {
class TESForm;
class TESPackage;
class BGSProcessContext;

class ActorPackage
{
public:
    void* owner;
    TESPackage* package;
};

class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();
};

class Actor
{
public:
    uint8_t referenceData[0x300];
    AIProcess* currentProcess;
};

class BGSProcedure
{
public:
    void* owner;
    TESForm* form;
};

class BGSProcessParams
{
public:
    Actor* actor;
    void* package;
    void* target;
    BGSProcedure* procedure;
    void* procedureData;
    void* reserved;
    bool succeeded;
    bool reevaluate;
};

struct ConditionCheckParams
{
    void InitFromForm(const TESForm* form);

    void* actionRef;
    void* targetRef;
    void* quest;
    void* form;
    void* subject;
    void* target;
    void* extraData[6];
    uint32_t flags;
    bool ignoreConditions;
};

void ConditionCheckParams_ctor(ConditionCheckParams* params);

class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& params) const;

    void* head;
};

class IProcedureTreeExecState
{
public:
    virtual void Reserved00();
    virtual void Reserved08();
    virtual void Reserved10();
    virtual void Reserved18();
    virtual void Reserved20();
    virtual void Reserved28();
    virtual void Reserved30();
    virtual void Reserved38();
    virtual void Reserved40();
    virtual uint32_t GetChildIndex() const;
};

class BGSProcedureTreeOneChildExecState : public IProcedureTreeExecState
{
public:
    void SetChildState(IProcedureTreeExecState* childState, BGSProcessContext& context);

    IProcedureTreeExecState* childState;
    uint32_t childIndex;
};

class BGSProcessContext
{
public:
    BGSProcessContext(BGSProcessParams& params, IProcedureTreeExecState& execState, bool successCompletesPackage)
        : rParams(params), rExecState(execState), bNodeDone(false), bNodeSucceeded(false),
          bSuccessCompletesPackage(successCompletesPackage)
    {
    }

    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

void BGSProcessContext_SetNodeSucceeded(BGSProcessContext* context);

class BGSProcedureTreeNode
{
public:
    virtual void Reserved00();
    virtual void Reserved08();
    virtual void Reserved10();
    virtual void Reserved18();
    virtual void Process(BGSProcessContext& context) const;
    virtual void Reserved28();
    virtual void Reserved30();
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual bool GetSuccessCompletesPackage() const;
    virtual void Reserved48();
    virtual bool CanRun(BGSProcessContext& context) const;

    TESCondition conditions;
};

void ApplyFlagOverrides_f(BGSProcessContext& context, const BGSProcedureTreeNode* child);

struct ProcedureTreeChildren : BSTArrayHeapAllocator, BSTArrayBase
{
    BGSProcedureTreeNode* operator[](uint32_t index) const
    {
        return static_cast<BGSProcedureTreeNode**>(data)[index];
    }
};

class BGSProcedureTreeStacked : public BGSProcedureTreeNode
{
    // src: PC_PDB_2019 0x140706c00
    virtual void Process(BGSProcessContext& arContext) const;

    ProcedureTreeChildren children;
    uint32_t flags;
};

// Runs the first child whose conditions pass (or keeps running the current one), and finishes this node
// when the child finishes without the actor's running package changing.
void BGSProcedureTreeStacked::Process(BGSProcessContext& arContext) const
{
    BGSProcedureTreeOneChildExecState& execState =
        static_cast<BGSProcedureTreeOneChildExecState&>(arContext.rExecState);
    AIProcess* process = arContext.rParams.actor->currentProcess;
    const uint32_t childCount = children.size;
    const BGSProcedureTreeNode* child = 0;
    ActorPackage* startPackage = process->GetActorPackageThatIsRunning();
    TESPackage* startPackageForm = startPackage ? startPackage->package : 0;
    if (execState.childState && !arContext.rParams.reevaluate) {
        child = children[execState.GetChildIndex()];
    } else {
        ConditionCheckParams conditionParams;
        ConditionCheckParams_ctor(&conditionParams);
        conditionParams.actionRef = arContext.rParams.actor;
        conditionParams.InitFromForm(arContext.rParams.procedure->form);
        conditionParams.subject = arContext.rParams.actor;
        conditionParams.target = arContext.rParams.target;
        const uint32_t previousIndex = execState.GetChildIndex();
        for (uint32_t index = 0; index < childCount && !child; ++index) {
            const BGSProcedureTreeNode* branch = children[index];
            if (branch && branch->CanRun(arContext) && branch->conditions.IsTrue(conditionParams)) {
                child = branch;
                execState.childIndex = index;
            }
        }
        if (execState.childState && (previousIndex != execState.GetChildIndex() || !child))
            execState.SetChildState(0, arContext);
    }

    if (child) {
        bool applyOverrides = arContext.rParams.reevaluate;
        if (!execState.childState) {
            execState.SetChildState(child->CreateExecState(), arContext);
            applyOverrides = true;
        }
        if (applyOverrides)
            ApplyFlagOverrides_f(arContext, child);
        IProcedureTreeExecState& childState = *execState.childState;
        BGSProcessContext childContext(arContext.rParams, childState, child->GetSuccessCompletesPackage());
        child->Process(childContext);
        ActorPackage* endPackage = arContext.rParams.actor->currentProcess->GetActorPackageThatIsRunning();
        TESPackage* endPackageForm = endPackage ? endPackage->package : 0;
        if (endPackage == startPackage && endPackageForm == startPackageForm && childContext.bNodeDone) {
            if (flags & 1) {
                execState.SetChildState(0, arContext);
                execState.childIndex = 0;
            } else {
                BGSProcessContext_SetNodeSucceeded(&arContext);
            }
        }
    } else {
        execState.SetChildState(0, arContext);
        if (!(flags & 1))
            arContext.SetNodeFailed();
    }
}
}   // namespace f4m_140706c00

// @f4 0x140706e70
// BGSProcedureTreeStackedExecState::SaveGame   bgsproceduretree.cpp:1026
namespace f4m_140706e80 {
struct ByteWriter_140706e80
{
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

void BGSSaveGameBuffer_ExpandBuffer(ByteWriter_140706e80* writer, uint32_t newCapacity);

class BGSProcedureTreeStackedExecState
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void BGSProcedureTreeStackedExecState_SaveGame(ByteWriter_140706e80* writer);

    void BGSProcedureTreeOneChildExecState_SaveGame(ByteWriter_140706e80* writer);

    char pad08[8];
    uint32_t value10;
};

void BGSProcedureTreeStackedExecState::BGSProcedureTreeStackedExecState_SaveGame(ByteWriter_140706e80* writer)
{
    BGSProcedureTreeOneChildExecState_SaveGame(writer);
    uint32_t value = value10;
    uint32_t newSize = writer->size + 4;
    if (newSize > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    *(uint32_t*)(writer->data + writer->size) = value;
    writer->size = newSize;
}
}   // namespace f4m_140706e80

// @f4 0x140706ed0
// BGSProcedureTreeStackedExecState::LoadGame   bgsproceduretree.cpp:1034
namespace f4m_140706ee0 {
extern "C" void BGSProcedureTreeOneChildExecState_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* dst, void* src, uint32_t size, uint32_t count);

extern "C" void BGSProcedureTreeStackedExecState_LoadGame(void* self, void* dst)
{
    BGSProcedureTreeOneChildExecState_LoadGame(self);
    BGSLoadGameBuffer_LoadDataEndian(dst, reinterpret_cast<uint8_t*>(self) + 0x10, 4, 4);
}
}   // namespace f4m_140706ee0

// @f4 0x140706f10
// BGSProcedureTreeStackedExecState::InitLoadGame   bgsproceduretree.cpp:1042
namespace f4m_140706f20 {
struct FUN_140706be0_Object
{
    uint64_t unk00;
    void* unk08;
};

struct FUN_140706be0_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

extern "C" void FUN_140706be0_VirtualMethod(void* rdx);

extern "C" void BGSProcedureTreeStackedExecState_InitLoadGame(FUN_140706be0_Object* rcx)
{
    void* obj = rcx->unk08;

    if (obj != nullptr)
    {
        FUN_140706be0_VirtualTable* vtable = (FUN_140706be0_VirtualTable*)*(void**)obj;
        void* method_ptr = vtable->unk40;
        ((void (*)(void*))method_ptr)(obj);
    }
}
}   // namespace f4m_140706f20

// @f4 0x140706f30
// BGSProcedureTreeSimultaneous::Process   bgsproceduretree.cpp:1050
namespace f4m_140706f40 {
class TESForm;
class TESPackage;
class BGSPackageFlagOverrides;
class IProcedureTreeExecState;
class BGSProcessContext;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// BSTArrayBase::InsertUninitialized (not declared in the shared header yet).  src: f4decomp_symbols.json
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arFunctor, void* apData, uint32_t auiCapacity, uint32_t auiIndex, uint32_t auiItemSize);

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct HeapAllocatorFunctor
{
    const void* const* vtable;
    BSTArrayHeapAllocator* pAllocator;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}

    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }

    T* pItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(this->data)[auiIndex]; }

    iterator begin() { return iterator(!this->size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(!this->size ? 0 : static_cast<T*>(this->data) + this->size); }

    // Inserts a copy of the item before the index.
    bool InsertAt(uint32_t auiIndex, const T& arItem)
    {
        HeapAllocatorFunctor kFunctor;
        kFunctor.vtable = DAT_142c4a948;
        kFunctor.pAllocator = this;
        bool bResult = BSTArrayBase_InsertUninitialized(this, reinterpret_cast<const BSTArrayBase::IAllocatorFunctor&>(kFunctor), this->data, this->capacity, auiIndex, sizeof(T));
        kFunctor.vtable = DAT_142c496c8;
        if (bResult) {
            new (&static_cast<T*>(this->data)[auiIndex]) T(arItem);
        }
        return bResult;
    }

    // Index of the first item equal to the given one, or -1.
    template <class Key>
    uint32_t Find(const Key& arKey) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < this->size && uiFound == 0xFFFFFFFF; ++i) {
            if ((*this)[i] == arKey) {
                uiFound = i;
            }
        }
        return uiFound;
    }

    // Drops all items but keeps the block.
    void Clear()
    {
        if (this->data) {
            this->size = 0;
        }
    }

    // Removes the item at the index, keeping the order of the rest.
    void RemoveAt(uint32_t auiIndex)
    {
        if (this->size == 1) {
            Clear();
        } else {
            MoveItems(this->data, auiIndex, auiIndex + 1, this->size - auiIndex - 1, sizeof(T));
            --this->size;
        }
    }
};

template <class T>
struct ArrayQuickSortFunctor
{
    static int Compare(const T& arA, const T& arB)
    {
        if (arA > arB) {
            return 1;
        }
        if (arB > arA) {
            return -1;
        }
        return 0;
    }
};

// Index of the item in a sorted array, or of the first greater one when it is not there.
template <class T, class Functor, class Allocator>
uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const T& arItem)
{
    uint32_t uiFound = 0xFFFFFFFF;
    if (!arArray.size) {
        uiFound = 0;
    } else {
        int32_t iLow = 0;
        int32_t iHigh = arArray.size - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFF) {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            int iCompare = Functor::Compare(arItem, arArray[iMid]);
            if (iCompare < 0) {
                iHigh = iMid - 1;
            } else if (iCompare == 0) {
                uiFound = iMid;
            } else {
                iLow = iMid + 1;
            }
        }
        if (uiFound == 0xFFFFFFFF) {
            uiFound = iLow;
        }
    }
    return uiFound;
}

// Inserts the item into a sorted array and returns its index.
template <class T, class Allocator>
uint32_t SortedInsert(BSTArray<T, Allocator>& arArray, const T& arItem)
{
    uint32_t uiIndex = FindFirstGreaterEqualSorted<T, ArrayQuickSortFunctor<T> >(arArray, arItem);
    if (uiIndex != 0xFFFFFFFF) {
        arArray.InsertAt(uiIndex, arItem);
    }
    return uiIndex;
}

class ActorPackage
{
public:
    uint64_t unk00;
    TESPackage* pPackage;  // 08
};

class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();
};

class Actor
{
public:
    char pad000[0x300];
    AIProcess* currentProcess;  // 300
};

// What a procedure tree evaluates its conditions with.
struct ConditionCheckParams
{
    ConditionCheckParams();
    void InitFromForm(const TESForm* apForm);

    Actor* pActionRef;     // 00
    char pad08[0x18];
    Actor* pActor;         // 20
    void* unk28;           // 28
    char pad30[0x70 - 0x30];
};

class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;

    void* pHead;
};

// The data a package run shares with every procedure in its tree.
struct ProcedureContextData
{
    Actor* pActor;               // 00
    void* unk08;                 // 08
    void* unk10;                 // 10
    ActorPackage* pActorPackage; // 18
    char pad20[0x10];
    bool unk30;                  // 30
    bool unk31;                  // 31
};

class BGSProcessContext
{
public:
    BGSProcessContext(ProcedureContextData* apData, IProcedureTreeExecState* apExecState, bool abUnk12) :
        pData(apData), pExecState(apExecState), bNodeComplete(false), bNodeSucceeded(false), bUnk12(abUnk12)
    {
    }

    void SetNodeSucceeded();

    ProcedureContextData* pData;          // 00
    IProcedureTreeExecState* pExecState;  // 08
    bool bNodeComplete;                   // 10
    bool bNodeSucceeded;                  // 11
    bool bUnk12;                          // 12
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class TESFile;

class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Load(TESFile* apFile);
    virtual void Process(BGSProcessContext& arContext) const;
    virtual void Unk05();
    virtual void Unk06();
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual bool Unk08() const;  // passed to the child context
    virtual void Unk09();
    virtual bool Unk10(BGSProcessContext& arContext) const;

    TESCondition kConditions;  // 08
};

class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator> children;  // 10
    bool IsFlagSet(uint32_t auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    uint32_t uiFlags;                                               // 28
};

class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState
{
public:
    // One running child: its index in the tree and its state.
    struct ChildInfo
    {
        bool operator==(uint32_t auiChildIndex) const { return uiChildIndex == auiChildIndex; }
        bool operator>(const ChildInfo& arOther) const { return uiChildIndex > arOther.uiChildIndex; }

        uint32_t uiChildIndex;
        IProcedureTreeExecState* pExecState;
    };

    BSTArray<ChildInfo, BSTArrayHeapAllocator> kChildren;  // 08
};

// Applies the child's package flag overrides to the running package (calls ActorPackage::ApplyFlagOverrides).
void ApplyFlagOverrides_f(BGSProcessContext& arContext, const IProcedureTreeItem* apChild);

class BGSProcedureTreeSimultaneous : public BGSProcedureTreeBranch
{
public:
    virtual void Process(BGSProcessContext& arContext) const;

    BGSPackageFlagOverrides* pFlagOverrides;  // 30
    bool bRequireAllChildrenToComplete;       // 38
};

// src: PC_PDB_2019 0x140706f40
void BGSProcedureTreeSimultaneous::Process(BGSProcessContext& arContext) const
{
    BGSProcedureTreeSimultaneousExecState* pExecState = static_cast<BGSProcedureTreeSimultaneousExecState*>(arContext.pExecState);
    AIProcess* pProcess = arContext.pData->pActor->currentProcess;
    ActorPackage* pRunningPackage = pProcess->GetActorPackageThatIsRunning();
    TESPackage* pRunningTESPackage = pRunningPackage ? pRunningPackage->pPackage : 0;

    // Start the children whose conditions now pass and drop the ones whose conditions fail.
    if (!pExecState->kChildren.size || arContext.pData->unk31) {
        ConditionCheckParams conditionParams;
        conditionParams.pActionRef = arContext.pData->pActor;
        conditionParams.InitFromForm(reinterpret_cast<const TESForm*>(arContext.pData->pActorPackage->pPackage));
        conditionParams.pActor = arContext.pData->pActor;
        conditionParams.unk28 = arContext.pData->unk10;
        const uint32_t uiChildCount = children.size;
        for (uint32_t i = 0; i < uiChildCount; ++i) {
            IProcedureTreeItem* pChild = children[i];
            uint32_t uiInfoIndex = pExecState->kChildren.Find(i);
            if (pChild->Unk10(arContext) && pChild->kConditions.IsTrue(conditionParams)) {
                if (uiInfoIndex >= pExecState->kChildren.size) {
                    BGSProcedureTreeSimultaneousExecState::ChildInfo info;
                    info.uiChildIndex = i;
                    info.pExecState = pChild->CreateExecState();
                    SortedInsert(pExecState->kChildren, info);
                }
            } else if (uiInfoIndex < pExecState->kChildren.size) {
                pExecState->kChildren.RemoveAt(uiInfoIndex);
            }
        }
    }

    // Run the started children until enough of them complete or the package changes.
    int32_t iRemaining = pExecState->kChildren.size;
    if (!IsFlagSet(1)) {
        iRemaining = iRemaining > 0;
    }
    const bool bApplyOverrides = arContext.pData->unk31;
    for (BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::iterator it = pExecState->kChildren.begin(), itEnd = pExecState->kChildren.end(); it != itEnd; ++it) {
        BGSProcedureTreeSimultaneousExecState::ChildInfo info = *it;
        IProcedureTreeItem* pChild = children[info.uiChildIndex];
        BGSProcessContext childContext(arContext.pData, info.pExecState, pChild->Unk08());
        if (bApplyOverrides) {
            ApplyFlagOverrides_f(arContext, pChild);
        }
        pChild->Process(childContext);
        if (childContext.bNodeComplete) {
            --iRemaining;
        }
        ActorPackage* pPackage = arContext.pData->pActor->currentProcess->GetActorPackageThatIsRunning();
        TESPackage* pTESPackage = pPackage ? pPackage->pPackage : 0;
        if (pPackage != pRunningPackage || pTESPackage != pRunningTESPackage) {
            break;
        }
        if (iRemaining <= 0) {
            break;
        }
    }
    if (iRemaining <= 0) {
        arContext.SetNodeSucceeded();
    }
}
}   // namespace f4m_140706f40

// @f4 0x1407072c0
// BGSProcedureTreeSimultaneous::SetFlagOverrides   bgsproceduretree.cpp:1169
namespace f4m_1407072d0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1406c0870_Struct
{
    uint64_t unk00[6];
    void* unk30;
};

extern "C" void BGSProcedureTreeSimultaneous_SetFlagOverrides(FUN_1406c0870_Struct* self, void* newPtr)
{
    void* oldPtr = self->unk30;
    if (oldPtr != nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, oldPtr, false);
    }
    self->unk30 = newPtr;
}
}   // namespace f4m_1407072d0

// @f4 0x140707340
// BGSProcedureTreeSimultaneous::Load   bgsproceduretree.cpp:1215
namespace f4m_140707350 {
void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019
enum CHUNK_ID
{
    CHUNK_PFO2 = 0x324F4650,
    CHUNK_PFOR = 0x524F4650,
};

// src: PC_PDB_2019
class TESFile
{
public:
    CHUNK_ID GetTESChunk();
};

// src: PC_PDB_2019
class BGSPackageFlagOverrides
{
public:
    BGSPackageFlagOverrides()
        : uiSetFlags(0), uiClearFlags(0), sSetInterruptFlags(0), sClearInterruptFlags(0), cPreferredSpeed(0)
    {
    }

    void Load(TESFile* apFile);
    void Load_DEPRECATED(TESFile* apFile);

    uint32_t uiSetFlags;                // 00
    uint32_t uiClearFlags;              // 04
    uint16_t sSetInterruptFlags;        // 08
    uint16_t sClearInterruptFlags;      // 0a
    uint8_t cPreferredSpeed;            // 0c
};

// src: PC_PDB_2019
class BGSProcedureTreeBranch
{
public:
    virtual ~BGSProcedureTreeBranch();
    virtual void Load(TESFile* apFile);

    uint8_t pad08[0x30 - 0x08];
};

// src: PC_PDB_2019
class BGSProcedureTreeSimultaneous : public BGSProcedureTreeBranch
{
public:
    virtual void Load(TESFile* apFile);

    BGSPackageFlagOverrides* pFlagOverrides;    // 30
    bool bRequireAllChildrenToComplete;         // 38
};

// src: PC_PDB_2019 0x140707350
void BGSProcedureTreeSimultaneous::Load(TESFile* apFile)
{
    FormTypeScope scope(0x70);
    BGSProcedureTreeBranch::Load(apFile);
    const CHUNK_ID chunk = apFile->GetTESChunk();
    if (chunk == CHUNK_PFO2) {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSPackageFlagOverrides), 0, false);
        pFlagOverrides = pMemory ? new (pMemory) BGSPackageFlagOverrides : 0;
        pFlagOverrides->Load(apFile);
    } else if (chunk == CHUNK_PFOR) {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSPackageFlagOverrides), 0, false);
        pFlagOverrides = pMemory ? new (pMemory) BGSPackageFlagOverrides : 0;
        pFlagOverrides->Load_DEPRECATED(apFile);
    }
    scope.Restore();
}
}   // namespace f4m_140707350

// @f4 0x140707480
// BGSProcedureTreeSimultaneous::ValidateExecState   bgsproceduretree.cpp:1176
namespace f4m_140707490 {
// BGSProcedureTreeSimultaneous::ValidateExecState  // src: PDB 1.10.155

struct IProcedureTreeExecState;  // src: PDB 1.10.155

struct ProcedureChildInfo  // src: PDB 1.10.155 (BGSProcedureTreeSimultaneousExecState::ChildInfo)
{
    unsigned int iIndex;                  // +0
    IProcedureTreeExecState* pExecState;  // +8
};

struct IProcedureTreeExecState  // src: PDB 1.10.155
{
    virtual void vtbl0() = 0;
    virtual void vtbl1() = 0;
    virtual void vtbl2() = 0;
    virtual void vtbl3() = 0;
    virtual void vtbl4() = 0;
    virtual const BSFixedString* QType() const = 0;  // slot 5, +0x28
    virtual void vtbl6() = 0;

    ProcedureChildInfo* children;  // +8
    char pad0[8];                  // +0x10
    unsigned int childCount;       // +0x18
};

struct IProcedureTreeItem  // src: PDB 1.10.155
{
    virtual void vtbl0() = 0;
    virtual void vtbl1() = 0;
    virtual void vtbl2() = 0;
    virtual void vtbl3() = 0;
    virtual void vtbl4() = 0;
    virtual void vtbl5() = 0;
    virtual void vtbl6() = 0;
    virtual void vtbl7() = 0;
    virtual void vtbl8() = 0;
    virtual void vtbl9() = 0;
    virtual void vtbl10() = 0;
    virtual void vtbl11() = 0;
    virtual void vtbl12() = 0;
    virtual void vtbl13() = 0;
    virtual void vtbl14() = 0;
    virtual void vtbl15() = 0;
    virtual void vtbl16() = 0;
    virtual bool ValidateExecState(const IProcedureTreeExecState* state) = 0;  // slot 17, +0x88
};

struct BGSProcedureTreeSimultaneous  // src: PDB 1.10.155
{
    virtual void vtbl0() = 0;
    virtual void vtbl1() = 0;
    virtual void vtbl2() = 0;
    virtual void vtbl3() = 0;
    virtual void vtbl4() = 0;
    virtual void vtbl5() = 0;
    virtual const BSFixedString* QType() = 0;  // slot 6, +0x30

    char pad0[8];                  // +8
    IProcedureTreeItem** children; // +0x10
    char pad1[8];                  // +0x18
    unsigned int childCount;       // +0x20

    bool ValidateExecState(const IProcedureTreeExecState* arState);  // src: PDB 1.10.155
};

bool BGSProcedureTreeSimultaneous::ValidateExecState(const IProcedureTreeExecState* arState)
{
    const BSFixedString* stateType = arState->QType();
    bool valid = QType()->pData == stateType->pData;
    if (valid)
    {
        unsigned int count = arState->childCount;
        unsigned int index = 0;
        if (count != 0)
        {
            do
            {
                if (!valid)
                    break;
                const ProcedureChildInfo* info = &arState->children[index];
                IProcedureTreeExecState* childState = info->pExecState;
                if (childState != nullptr)
                {
                    unsigned int childIndex = info->iIndex;
                    valid = childIndex < childCount;
                    if (valid)
                        valid = children[childIndex]->ValidateExecState(childState);
                }
                ++index;
            } while (index < count);
        }
    }
    return valid;
}
}   // namespace f4m_140707490

// @f4 0x140707530
// BGSProcedureTreeSimultaneous::GetCanSucceed   bgsproceduretree.cpp:1235
namespace f4m_140707540 {
class Child_140707540
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual bool Process();     // slot 11
};

class BGSProcedureTreeSimultaneous
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual bool BGSProcedureTreeSimultaneous_GetCanSucceed();   // slot 11

    uint8_t pad08[8];
    Child_140707540** children;     // 0x10
    uint32_t pad18[2];
    uint32_t count;                 // 0x20
};

bool BGSProcedureTreeSimultaneous::BGSProcedureTreeSimultaneous_GetCanSucceed()
{
    bool result = false;
    uint32_t n = count;
    for (uint32_t i = 0; i < n; ++i)
    {
        if (result)
            break;
        result = children[i]->Process();
    }
    return result;
}
}   // namespace f4m_140707540

// @f4 0x140707590
// BGSProcedureTreeSimultaneousExecState::ChildInfo::SaveGame   bgsproceduretree.cpp:1288
namespace f4m_1407075a0 {
extern const char DAT_142c4bb83[];

struct Object2_1407075a0 {
    uint8_t unk00[8];
    uint8_t* data;       
    uint32_t capacity;   
    uint32_t size;       
};

struct Source_1407075a0 {
    uint32_t value;      
    uint8_t unk04[4];
    void* object;        
};

struct Object_1407075a0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* unk28();
    virtual void unk30(Object2_1407075a0* buffer, void* arg);
};

void BGSSaveGameBuffer_ExpandBuffer(Object2_1407075a0* buffer, uint32_t capacity);
void BGSSaveGameBuffer_SaveString(Object2_1407075a0* buffer, const void* data, uint32_t size);
void* BSFixedString_QString(void* something);

void BGSProcedureTreeSimultaneousExecState_ChildInfo_SaveGame(Source_1407075a0* source, Object2_1407075a0* buffer, void* arg)
{
    uint32_t value = source->value;
    uint32_t newSize = buffer->size + 4;

    if (newSize > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);

    *(uint32_t*)(buffer->data + buffer->size) = value;
    buffer->size = newSize;

    Object_1407075a0* object = (Object_1407075a0*)source->object;
    if (object)
    {
        void* something = object->unk28();
        void* result = BSFixedString_QString(something);
        BGSSaveGameBuffer_SaveString(buffer, result, 0);
        object = (Object_1407075a0*)source->object;
        object->unk30(buffer, arg);
    }
    else
    {
        BGSSaveGameBuffer_SaveString(buffer, DAT_142c4bb83, 0);
    }
}
}   // namespace f4m_1407075a0

// @f4 0x140707770
// BGSProcedureTreeSimultaneousExecState::SaveGame   bgsproceduretree.cpp:1332
namespace f4m_140707780 {
struct FixedString;
struct ProcedureSaveContext;
struct ProcedureState;
struct SaveBuffer;

struct ProcedureDispatch
{
    void (*stateOperations[5])();
    const FixedString* (*getTypeName)(ProcedureState*);
    void (*save)(ProcedureState*, SaveBuffer*, ProcedureSaveContext*);
};

struct ProcedureState
{
    ProcedureDispatch* dispatch;
};

struct ChildState
{
    uint32_t procedureIndex;
    ProcedureState* state;
};

struct ChildStates
{
    ChildState* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct BGSProcedureTreeSimultaneousExecState
{
    const void* dispatch;
    ChildStates children;
};

void BGSSaveGameBuffer_SaveVariableSizedValue(SaveBuffer* buffer, uint32_t value);
void BGSSaveGameBuffer_ExpandBuffer(SaveBuffer* buffer, uint32_t minimumCapacity);
void BGSSaveGameBuffer_SaveString(SaveBuffer* buffer, const char* text, uint32_t flags);
const char* BSFixedString_QString(const FixedString* text);

struct SaveBuffer
{
    void* context;
    char* data;
    uint32_t capacity;
    uint32_t position;

    void WriteIndex(uint32_t index)
    {
        uint32_t nextPosition = position + sizeof(index);
        if (nextPosition > capacity)
            BGSSaveGameBuffer_ExpandBuffer(this, nextPosition);
        memcpy(data + position, &index, sizeof(index));
        position = nextPosition;
    }
};

void BGSProcedureTreeSimultaneousExecState_SaveGame(BGSProcedureTreeSimultaneousExecState* state, SaveBuffer* buffer,
                   ProcedureSaveContext* context)
{
    ChildStates* children = &state->children;
    size_t offset = 0;
    const uint32_t count = children ? state->children.count : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(buffer, count);
    if (count) {
        size_t remaining = count;
        do {
            ChildState* child = reinterpret_cast<ChildState*>(
                reinterpret_cast<char*>(children->entries) + offset);
            buffer->WriteIndex(child->procedureIndex);
            if (ProcedureState* procedure = child->state) {
                BGSSaveGameBuffer_SaveString(buffer, BSFixedString_QString(procedure->dispatch->getTypeName(procedure)), 0);
                child->state->dispatch->save(child->state, buffer, context);
            } else {
                BGSSaveGameBuffer_SaveString(buffer, "", 0);
            }
            offset += sizeof(*child);
        } while (--remaining);
    }
}
}   // namespace f4m_140707780

// @f4 0x140707860
// BGSProcedureTreeSimultaneousExecState::LoadGame   bgsproceduretree.cpp:1341
namespace f4m_140707870 {
struct Entry_140707870 {
    uint8_t unk00[0x10];
};

struct Owner_140707870 {
    uint8_t unk00[8];
    Entry_140707870* entries;
};

uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* stream);
void BSTArray_SetSize(Entry_140707870** array, uint32_t count);
void BGSProcedureTreeSimultaneousExecState_ChildInfo_LoadGame(Entry_140707870* entry, void* stream, void* context);

void BGSProcedureTreeSimultaneousExecState_LoadGame(Owner_140707870* owner, void* stream, void* context)
{
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(stream);
    BSTArray_SetSize(&owner->entries, count);
    for (uint32_t i = 0; i < count; i++)
    {
        Entry_140707870* entry = &owner->entries[i];
        BGSProcedureTreeSimultaneousExecState_ChildInfo_LoadGame(entry, stream, context);
    }
}
}   // namespace f4m_140707870

// @f4 0x1407078e0
// BGSProcedureTreeSimultaneousExecState::InitLoadGame   bgsproceduretree.cpp:1350
namespace f4m_1407078f0 {
// The virtual interface of a running procedure.  src: reasoned name
struct ProcedureTreeExecStateVtable {
    void* unused00[8];                          // +0x00..+0x3f
    void (*run)(void* self, void* argument);    // +0x40 (slot 8)
};

// A running child procedure.  src: reasoned name
struct IProcedureTreeExecState {
    ProcedureTreeExecStateVtable* vtable;  // +0x00
};

// One child entry of a simultaneous tree (0x10 bytes).  src: reasoned name
struct ChildInfo {
    void* pad00;                     // +0x00
    IProcedureTreeExecState* state;  // +0x08
};

// The exec state's child array: data at +0, capacity at +8, count at +0x10.
// src: RTTI (?Clear@BGSProcedureTreeSimultaneousExecState_ChildInfoArray)
struct ChildInfoArray {
    ChildInfo* data;    // +0x00
    uint32_t capacity;  // +0x08
    uint32_t pad0c;     // +0x0c
    uint32_t size;      // +0x10

    // First child, or null when the array is empty.  src: reasoned name
    ChildInfo* begin() const { return size == 0 ? 0 : data; }

    // One past the last child, or null when the array is empty.
    // src: reasoned name
    ChildInfo* end() const { return size == 0 ? 0 : data + size; }
};

// A running simultaneous tree.  src: RTTI
// (BGSProcedureTreeSimultaneousExecState, virtual function slot 8)
struct BGSProcedureTreeSimultaneousExecState {
    char pad00[8];            // +0x000
    ChildInfoArray children;  // +0x008
};

// Runs every valid child once.  src: reasoned name
void RunChildren(BGSProcedureTreeSimultaneousExecState* self, void* argument)
{
    ChildInfo* first = self->children.begin();
    ChildInfo* last = self->children.end();

    for (ChildInfo* child = first; child != last; ++child) {
        if (child->state != NULL)
            child->state->vtable->run(child->state, argument);
    }
}
}   // namespace f4m_1407078f0

// @f4 0x140707950
// BGSProcedureTreeRandom::Process   bgsproceduretree.cpp:1429
namespace f4m_140707960 {
// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};

class TESForm;
class TESPackage;
class IAIWorldLocation;

// src: symbol map (ActorPackage)
class ActorPackage
{
public:
    uint8_t pad00[0x08];
    TESPackage* pPackage;               // 08
};

// src: symbol map (AIProcess)
class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();
    void SetSandboxLocation(const IAIWorldLocation* apLocation);
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    uint8_t pad000[0x300];
    AIProcess* pCurrentProcess;         // 300
};

// stand-in: the parameters a procedure tree is processed with
struct BGSProcessParams
{
    Actor* pActor;                      // 00
    uint8_t pad08[0x10 - 0x08];
    void* pTarget;                      // 10
    ActorPackage* pActorPackage;        // 18
    uint8_t pad20[0x31 - 0x20];
    bool bReevaluate;                   // 31
};

// stand-in: what a condition is evaluated on
struct ConditionCheckParams
{
    // src: symbol map (ConditionCheckParams::ConditionCheckParams); out of line
    ConditionCheckParams* ConditionCheckParams_ctor();
    void InitFromForm(const TESForm* apForm);

    Actor* pSubject;                    // 00
    uint8_t pad08[0x20 - 0x08];
    void* pActor;                       // 20
    void* pTarget;                      // 28
    uint8_t pad30[0x70 - 0x30];
};

// src: PC_PDB_2019 (TESCondition)
class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;

    void* pHead;
};

class BGSProcessContext;

// src: symbol map (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void ve01();
    virtual void ve02();
    virtual void ve03();
    virtual void ve04();
    virtual void ve05();
    virtual void ve06();
    virtual void ve07();
    virtual void ve08();
    // src: reasoned name (slot 9, the index of the child being run)
    virtual uint32_t GetCurrentChildIndex() const;
};

// src: symbol map (BGSProcedureTreeOneChildExecState)
class BGSProcedureTreeOneChildExecState : public IProcedureTreeExecState
{
public:
    void SetChildState(IProcedureTreeExecState* apChildState, BGSProcessContext& arContext);

    IProcedureTreeExecState* pChildState;   // 08
};

// src: symbol map (BGSProcedureTreeRandomExecState)
class BGSProcedureTreeRandomExecState : public BGSProcedureTreeOneChildExecState
{
public:
    void CreateNewPermutation();

    uint32_t uiIndex;                       // 10
    BSTArray<uint32_t> Permutation;         // 18
};

// src: PC_PDB_2019 (BGSProcessContext)
class BGSProcessContext
{
public:
    BGSProcessContext(BGSProcessParams& arParams, IProcedureTreeExecState& arExecState, bool abSuccessCompletesPackage)
        : rParams(arParams), rExecState(arExecState), bNodeDone(false), bNodeSucceeded(false), bSuccessCompletesPackage(abSuccessCompletesPackage) {}

    void SetNodeSucceeded();
    void SetNodeFailed();

    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

// src: symbol map (IProcedureTreeItem)
class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
    virtual void vi01();
    virtual void vi02();
    virtual void vi03();
    virtual void Process(BGSProcessContext& arContext) const;          // slot 4
    virtual void vi05();
    virtual void vi06();
    virtual IProcedureTreeExecState* CreateExecState() const;          // slot 7
    // src: reasoned name (slot 8, whether the item succeeding completes the package)
    virtual bool GetSuccessCompletesPackage() const;
    virtual void vi09();
    // src: reasoned name (slot 10, whether the item can run in this context)
    virtual bool CanProcess(BGSProcessContext& arContext) const;

    TESCondition Conditions;                // 08
};

// src: symbol map (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    BSTArray<IProcedureTreeItem*> Children; // 10
    uint32_t uiFlags;                       // 28
};

// src: symbol map (BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>)
template <class T, class Base>
class BGSTypedItem : public Base
{
};

// src: symbol map (`anonymous namespace'::ApplyFlagOverrides)
void ApplyFlagOverrides_f(BGSProcessContext& arContext, const IProcedureTreeItem* apItem);

// src: PC_PDB_2019 (BGSProcedureTreeRandom)
class BGSProcedureTreeRandom : public BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>
{
public:
    virtual void Process(BGSProcessContext& arContext) const;

    bool bTryEachBeforeRepeating;           // 30
};

// src: PC_PDB_2019 0x140707960
void BGSProcedureTreeRandom::Process(BGSProcessContext& arContext) const
{
    BGSProcedureTreeRandomExecState& rExecState = static_cast<BGSProcedureTreeRandomExecState&>(arContext.rExecState);
    Actor* pActor = arContext.rParams.pActor;
    IProcedureTreeExecState* pChildState = rExecState.pChildState;
    bool bAdvanced = false;
    ActorPackage* pPackage = pActor->pCurrentProcess->GetActorPackageThatIsRunning();
    TESPackage* pPackageForm = pPackage ? pPackage->pPackage : 0;
    IProcedureTreeItem* pChild;
    if (pChildState && !arContext.rParams.bReevaluate) {
        pChild = Children[rExecState.GetCurrentChildIndex()];
    } else {
        ConditionCheckParams conditionParams;
        conditionParams.ConditionCheckParams_ctor();
        conditionParams.pSubject = pActor;
        conditionParams.InitFromForm(reinterpret_cast<const TESForm*>(arContext.rParams.pActorPackage->pPackage));
        conditionParams.pActor = arContext.rParams.pActor;
        conditionParams.pTarget = arContext.rParams.pTarget;
        pChild = 0;
        while (rExecState.uiIndex < rExecState.Permutation.size) {
            IProcedureTreeItem* pItem = Children[rExecState.GetCurrentChildIndex()];
            if (pItem->CanProcess(arContext) && pItem->Conditions.IsTrue(conditionParams)) {
                pChild = pItem;
                break;
            }
            ++rExecState.uiIndex;
            bAdvanced = true;
        }
        if (bAdvanced) {
            rExecState.SetChildState(0, arContext);
            pChildState = 0;
        }
    }

    const bool bFailed = pChild == 0;
    bool bDone = false;
    if (pChild) {
        bool bApplyOverrides = arContext.rParams.bReevaluate;
        if (!pChildState) {
            pChildState = pChild->CreateExecState();
            rExecState.SetChildState(pChildState, arContext);
            bApplyOverrides = true;
        }
        if (bApplyOverrides)
            ApplyFlagOverrides_f(arContext, pChild);
        BGSProcessContext childContext(arContext.rParams, *pChildState, pChild->GetSuccessCompletesPackage());
        pChild->Process(childContext);
        ActorPackage* pNewPackage = arContext.rParams.pActor->pCurrentProcess->GetActorPackageThatIsRunning();
        TESPackage* pNewPackageForm = pNewPackage ? pNewPackage->pPackage : 0;
        if (pNewPackage != pPackage || pNewPackageForm != pPackageForm)
            return;
        if (childContext.bNodeDone) {
            if (uiFlags & 1) {
                arContext.rParams.pActor->pCurrentProcess->SetSandboxLocation(0);
                rExecState.SetChildState(0, arContext);
                if (bTryEachBeforeRepeating)
                    ++rExecState.uiIndex;
                else
                    rExecState.CreateNewPermutation();
            } else {
                bDone = true;
            }
        }
    }
    if (rExecState.uiIndex >= rExecState.Permutation.size || bFailed || bDone) {
        if (uiFlags & 1)
            rExecState.CreateNewPermutation();
        if (bFailed)
            arContext.SetNodeFailed();
        else
            arContext.SetNodeSucceeded();
    }
}
}   // namespace f4m_140707960

// @f4 0x140707bd0
// BGSProcedureTreeRandom::CreateExecState   bgsproceduretree.cpp:1416
namespace f4m_140707be0 {
class BSFixedString;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};
template <class T> inline void SwapElements(BSTArray<T>& arA, unsigned int a, unsigned int b) { T tmp = arA[a]; arA[a] = arA[b]; arA[b] = tmp; }
typedef BSTArray<unsigned int> UIntArray;

bool BSTArray_SetSize_2(UIntArray* apArray, unsigned int auiSize);

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

class ProcedureTreeRandomExecState : public IProcedureTreeExecState {
public:
    uint8_t unk08[0x10 - 0x08];
    unsigned int uiCurrent;
    UIntArray kOrder;
};

class IBSTCreatorExecState {
public:
    virtual ~IBSTCreatorExecState();
    virtual ProcedureTreeRandomExecState* CreateObject();
};

void* BSTSingletonImplicit_QInstance_2();
IBSTCreatorExecState* BSTFactoryManager_GetFactory(void* apManager, const BSFixedString& arName);

namespace BSRandom {
    int Int(int aiMin, int aiMax);
}

class BGSProcedureTreeRandom {
public:
    virtual ~BGSProcedureTreeRandom();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual const BSFixedString& GetExecStateType() const;
    virtual IProcedureTreeExecState* CreateExecState() const;

    uint8_t unk08[0x20 - 0x08];
    unsigned int uiChildCount;
    uint8_t unk24[0x30 - 0x24];
    bool bTryEachBeforeRepeating;
};

// src: PC_PDB_2019 0x140707be0
IProcedureTreeExecState* BGSProcedureTreeRandom::CreateExecState() const
{
    const BSFixedString& kType = GetExecStateType();
    ProcedureTreeRandomExecState* pState = nullptr;
    IBSTCreatorExecState* pCreator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance_2(), kType);
    if (pCreator) {
        pState = pCreator->CreateObject();
    }

    BSTArray_SetSize_2(&pState->kOrder, uiChildCount);
    pState->uiCurrent = 0;
    const unsigned int uiSize = pState->kOrder.size;
    for (unsigned int i = 0; i < uiSize; ++i) {
        pState->kOrder[i] = i;
    }
    for (unsigned int i = uiSize - 1; i > 0; --i) {
        const unsigned int j = static_cast<unsigned int>(BSRandom::Int(0, i));
        SwapElements(pState->kOrder, i, j);
    }
    return pState;
}
}   // namespace f4m_140707be0

// @f4 0x140707cb0
// BGSProcedureTreeRandomExecState::CreateNewPermutation   bgsproceduretree.cpp:1361
namespace f4m_140707cc0 {
uint32_t BSRandom_Int(void *rng, uint32_t n) throw();

template <class T> inline void std_swap(T& a, T& b) { T t = a; a = b; b = t; }
struct IndexArray_140707cc0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    uint32_t& operator[](uint32_t i) { return ((uint32_t*)data)[i]; }
};

struct Deck_140707cc0 {
    char pad[0x10];
    uint32_t position;      // 0x10
    char pad14[4];
    IndexArray_140707cc0 order;        // 0x18
    void BGSProcedureTreeRandomExecState_CreateNewPermutation();
};

void Deck_140707cc0::BGSProcedureTreeRandomExecState_CreateNewPermutation() {
    position = 0;
    uint32_t count = order.size;
    for (uint32_t i = 0; i < count; ++i)
        order[i] = i;
    for (uint32_t n = count - 1; n > 0; --n) {
        uint32_t j = BSRandom_Int(0, n);
        uint32_t* p = &order[n];
        uint32_t tmp = *p;
        *p = order[j];
        order[j] = tmp;
    }
}
}   // namespace f4m_140707cc0

// @f4 0x140707d40
// BGSProcedureTreeRandomExecState::SaveGame   bgsproceduretree.cpp:1385
namespace f4m_140707d50 {
struct BGSSaveFormBuffer;
struct BGSProcedureTreeRandomExecState;
struct Object3;

struct BGSSaveFormBuffer
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned int m10; // +0x10
    int m14; // +0x14
};

struct BGSProcedureTreeRandomExecState
{
    uint8_t pad0[0x10];
    unsigned int iPermutationArrayIndex; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    int m28; // +0x28
};

struct Object3
{
    void* m0; // +0x0
};

void* BGSProcedureTreeOneChildExecState_SaveGame(void*, void*);
void* BGSSaveGameBuffer_SaveVariableSizedValue(void*, int);
void* BGSSaveGameBuffer_ExpandBuffer(void*, int);

void BGSProcedureTreeRandomExecState_SaveGame(BGSProcedureTreeRandomExecState* apThis, BGSSaveFormBuffer* apSaveGameBuffer)
{
    BGSProcedureTreeOneChildExecState_SaveGame(apThis, apSaveGameBuffer);
    int value5 = apSaveGameBuffer->m14 + 4;
    int value6 = apThis->iPermutationArrayIndex;
    if (((unsigned int)(apSaveGameBuffer->m14 + 4)) > apSaveGameBuffer->m10)
    {
        int value2 = apSaveGameBuffer->m14 + 4;
        int value3 = apThis->iPermutationArrayIndex;
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, apSaveGameBuffer->m14 + 4);
        value5 = value2;
        value6 = value3;
    }
    (*(int*)((uint8_t*)apSaveGameBuffer->m8 + ((unsigned int)apSaveGameBuffer->m14))) = value6;
    apSaveGameBuffer->m14 = value5;
    int value9;
    if (&apThis->m18 != 0)
    {
        value9 = apThis->m28;
    }
    else
    {
        value9 = 0;
    }
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, value9);
    unsigned __int64 value19 = (unsigned __int64)apThis;
    int value20 = value9;
    __int64 value21 = 0;
    if (value9 != 0)
    {
        unsigned __int64 cur = (unsigned int)value9;
        __int64 cur2 = 0;
        int value17;
        int value18;
        do
        {
            Object3* sub = (Object3*)&apThis->m18;
            value17 = apSaveGameBuffer->m14 + 4;
            value18 = (*(int*)((uint8_t*)sub->m0 + cur2));
            if (((unsigned int)(apSaveGameBuffer->m14 + 4)) > apSaveGameBuffer->m10)
            {
                int value14 = apSaveGameBuffer->m14 + 4;
                int value15 = (*(int*)((uint8_t*)sub->m0 + cur2));
                BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, apSaveGameBuffer->m14 + 4);
                value17 = value14;
                value18 = value15;
            }
            (*(int*)((uint8_t*)apSaveGameBuffer->m8 + ((unsigned int)apSaveGameBuffer->m14))) = value18;
            apSaveGameBuffer->m14 = value17;
            cur = cur - 1;
            cur2 = cur2 + 4;
        } while ((cur) != 0);
        value19 = cur;
        value20 = value17;
        value21 = cur2;
    }
}
}   // namespace f4m_140707d50

// @f4 0x140707e10
// BGSProcedureTreeRandomExecState::LoadGame   bgsproceduretree.cpp:1397
namespace f4m_140707e20 {
struct Owner_140707e20 {
    uint8_t unk00[0x10];
    uint32_t value;
    uint32_t* array;
};

void BGSProcedureTreeOneChildExecState_LoadGame(Owner_140707e20* owner);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* stream);
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* destination, uint32_t size, uint32_t count);
void BSTArray_SetSize_2(uint32_t** array, uint32_t count);

void BGSProcedureTreeRandomExecState_LoadGame(Owner_140707e20* owner, void* stream)
{
    BGSProcedureTreeOneChildExecState_LoadGame(owner);
    BGSLoadGameBuffer_LoadDataEndian(stream, &owner->value, 4, 4);
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(stream);
    BSTArray_SetSize_2(&owner->array, count);
    for (uint32_t i = 0; i < count; i++)
        BGSLoadGameBuffer_LoadDataEndian(stream, &owner->array[i], 4, 4);
}
}   // namespace f4m_140707e20

// @f4 0x140707eb0
// BGSProcedureTreeRandomExecState::InitLoadGame   bgsproceduretree.cpp:1409
namespace f4m_140707ec0 {
struct FUN_140706be0_Object
{
    uint64_t unk00;
    void* unk08;
};

struct FUN_140706be0_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

extern "C" void FUN_140706be0_VirtualMethod(void* rdx);

extern "C" void BGSProcedureTreeRandomExecState_InitLoadGame(FUN_140706be0_Object* rcx)
{
    void* obj = rcx->unk08;

    if (obj != nullptr)
    {
        FUN_140706be0_VirtualTable* vtable = (FUN_140706be0_VirtualTable*)*(void**)obj;
        void* method_ptr = vtable->unk40;
        ((void (*)(void*))method_ptr)(obj);
    }
}
}   // namespace f4m_140707ec0

// @f4 0x140707ed0
// <lambda_0cd2f9730f07225fb18f7da1e0c46a43>::<lambda_0cd2f9730f07225fb18f7da1e0c46a43>   aiprocess.h:1380
namespace f4m_140707ee0 {
void* lambda_0cd2f973_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140707ee0

// @f4 0x140707ee0
// <lambda_0cd2f9730f07225fb18f7da1e0c46a43>::operator()   aiprocess.h:1380
namespace f4m_140707ef0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_0cd2f973_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140707ef0

// @f4 0x140707f10
// <lambda_9874e6aabc638a54f759324b0afa381b>::operator()   aiprocess.h:1395
namespace f4m_140707f20 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_9874e6aa_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140707f20

// @f4 0x140707f30
// `anonymous namespace'::ApplyFlagOverrides   bgsproceduretree.cpp:60
namespace f4m_140707f40 {
// src: PC_PDB_2019 0x140707f40

struct Actor_140707f40;
struct ActorPackage_140707f40;
struct FlagOverrides_140707f40;
struct AIProcess_140707f40;
struct TaskQueue_140707f40;
struct HandleManager_140707f40;

struct FlagOverrides_140707f40
{
    uint32_t unk00;              
    uint8_t flags;               
};

struct RefObj_140707f40
{
    virtual void unk00();
    virtual void unk08();
    long refCount;               
};

struct Package_140707f40
{
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual bool unk048();
    virtual void unk050();
    virtual void unk058();
    virtual bool unk060();
    virtual void unk068();
    virtual FlagOverrides_140707f40* unk070();
    virtual void unk078();
    virtual bool unk080();
};

struct ActorPackage_140707f40
{
    uint64_t unk00;              
    void* unk08;                 
    uint64_t unk10;              
    uint64_t unk18;              
    uint32_t unk20;              
    uint32_t flags;              
};

struct AIProcess_140707f40
{
};

struct HandleManager_140707f40
{
    uint32_t unk00;              
};

struct TaskQueue_140707f40
{
};

struct Actor_140707f40
{
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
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
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0();
    virtual void unk4a8();
    virtual void unk4b0();
    virtual void unk4b8();
    virtual void unk4c0();
    virtual void unk4c8();
    virtual void unk4d0();
    virtual void unk4d8();
    virtual void unk4e0();
    virtual void unk4e8();
    virtual void unk4f0();
    virtual void unk4f8();
    virtual void unk500();
    virtual void unk508();
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void unk5b8();
    virtual void unk5c0();
    virtual void unk5c8();
    virtual void unk5d0();
    virtual void unk5d8();
    virtual void unk5e0();
    virtual void unk5e8();
    virtual void unk5f0();
    virtual void unk5f8();
    virtual void unk600();
    virtual void unk608();
    virtual void unk610();
    virtual void unk618();
    virtual void unk620();
    virtual void unk628();
    virtual void unk630();
    virtual void unk638();
    virtual void unk640();
    virtual void unk648(int arg);
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    RefObj_140707f40 refObj;     
    uint8_t unk30[0x104];        
    uint32_t unk134;             
    uint8_t unknown138[0x1c8];   
    AIProcess_140707f40* aiProcess; 
};

struct SmartPointer_140707f40
{
    Actor_140707f40* actor;      
};

struct Inner_140707f40
{
    Actor_140707f40* actor;              
    uint64_t unk08;                      
    uint64_t unk10;                      
    ActorPackage_140707f40* package;     
};

struct Holder_140707f40
{
    Inner_140707f40* inner;              
};

extern HandleManager_140707f40 hPlayer;
extern TaskQueue_140707f40* TaskQueueInterface_pInstance;
extern float DAT_142c4b7a8;
extern uint32_t BSUntypedPointerHandle_hNull;

void ActorPackage_ApplyFlagOverrides(ActorPackage_140707f40* package, FlagOverrides_140707f40* overrides);
int TESPackage_QInterruptOverrideType(void* obj);
void AIProcess_CalculateIgnoreCombatState(AIProcess_140707f40* ai, Actor_140707f40* actor, void* package);
bool Actor_IsInActiveCombat(Actor_140707f40* actor);
void AIProcess_SetActorsAnimation(AIProcess_140707f40* ai, Actor_140707f40* actor, int anim, bool flag);
bool __declspec(noalias) BSPointerHandleManagerInterface_GetSmartPointer(HandleManager_140707f40* manager, SmartPointer_140707f40* out);
uint64_t Actor_GetActorHandle(Actor_140707f40* actor, uint32_t* out);
void TaskQueueInterface_QueueAddFollower(TaskQueue_140707f40* queue, uint32_t* first, uint64_t second, float scale);
bool Actor_IsFollowing(Actor_140707f40* actor, Actor_140707f40* other);
void AIProcess_SetFollowTarget(AIProcess_140707f40* ai, uint32_t* value);

void ApplyFlagOverrides_f(Holder_140707f40* holder, Package_140707f40* package)
{
    Inner_140707f40* inner = holder->inner;
    ActorPackage_140707f40* actorPackage = inner->package;
    Actor_140707f40* actor = inner->actor;
    AIProcess_140707f40* aiProcess = actor->aiProcess;

    ActorPackage_ApplyFlagOverrides(actorPackage, package->unk070());

    if (aiProcess)
    {
        if (TESPackage_QInterruptOverrideType(actorPackage->unk08) == 4)
        {
            if (package->unk080() && !package->unk048())
                actorPackage->flags |= 0x100000;
        }

        AIProcess_CalculateIgnoreCombatState(aiProcess, actor, 0);

        if (!Actor_IsInActiveCombat(actor))
        {
            if (((uint8_t)(actorPackage->flags >> 13) & 1) && package->unk060())
                AIProcess_SetActorsAnimation(aiProcess, actor, 0x41, true);
            if (((uint8_t)(actorPackage->flags >> 21) & 1) && (actor->unk134 & 0xe) == 6)
                actor->unk648(0);
        }

        SmartPointer_140707f40 smartPtr;
        smartPtr.actor = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(&hPlayer, &smartPtr);
        Actor_140707f40* followed = smartPtr.actor;

        if ((uint8_t)(actorPackage->flags >> 4) & 1)
        {
            uint32_t handle1 = hPlayer.unk00;
            TaskQueue_140707f40* queue = TaskQueueInterface_pInstance;
            uint32_t handle2;
            uint64_t returned = Actor_GetActorHandle(actor, &handle2);
            TaskQueueInterface_QueueAddFollower(queue, &handle1, returned, DAT_142c4b7a8);
            uint32_t value = hPlayer.unk00;
            AIProcess_SetFollowTarget(aiProcess, &value);
        }
        else if (package->unk070() && (package->unk070()->flags & 0x10))
        {
            if (Actor_IsFollowing(actor, followed))
            {
                uint32_t value = BSUntypedPointerHandle_hNull;
                AIProcess_SetFollowTarget(aiProcess, &value);
            }
        }

        if (followed)
        {
            RefObj_140707f40* ref = &followed->refObj;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
                ref->unk08();
        }
    }
}
}   // namespace f4m_140707f40

// @f4 0x1407080f0
// UnitTestBGSProcedureTreeFactory   bgsproceduretree.cpp:1570
namespace f4m_140708100 {
// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.pData, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: symbol map (IProcedureTreeItem)
class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> ProcedureTreeItemFactory;

// src: reasoned name (creates a procedure tree item of a registered type)
inline IProcedureTreeItem* CreateProcedureTreeItem(const BSFixedString& arTypeName)
{
    IProcedureTreeItem* pItem = 0;
    IBSTCreator<IProcedureTreeItem>* pCreator = BSTSingletonImplicit<ProcedureTreeItemFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pItem = pCreator->Create();
    return pItem;
}

// the registered type names of the procedure tree items
extern const BSFixedString BGSTypedItem_TypeName;
extern const BSFixedString BGSTypedItem_TypeName_2;
extern const BSFixedString BGSTypedItem_TypeName_3;
extern const BSFixedString BGSTypedItem_TypeName_4;
extern const BSFixedString BGSTypedItem_TypeName_5;

// src: PC_PDB_2019 0x140708100
void UnitTestBGSProcedureTreeFactory()
{
    IProcedureTreeItem* pItem = CreateProcedureTreeItem(BGSTypedItem_TypeName);
    delete pItem;
    pItem = CreateProcedureTreeItem(BGSTypedItem_TypeName_2);
    delete pItem;
    pItem = CreateProcedureTreeItem(BGSTypedItem_TypeName_3);
    delete pItem;
    pItem = CreateProcedureTreeItem(BGSTypedItem_TypeName_4);
    delete pItem;
    pItem = CreateProcedureTreeItem(BGSTypedItem_TypeName_5);
    delete pItem;
}
}   // namespace f4m_140708100

// @f4 0x1407083e0
// <lambda_5f1b2852a58bdcf8640a4ec6390f162c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407083f0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_5f1b2852_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1407083f0

// @f4 0x140708460
// <lambda_345dd3f5f0ea5e50176fc5202bd7463a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140708470 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_345dd3f5_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140708470

// @f4 0x1407084f0
// <lambda_79f84ad889893f6e45d67ae0561e04d1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140708500 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_79f84ad8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140708500

// @f4 0x140708510
// <lambda_79f84ad889893f6e45d67ae0561e04d1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140708520 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_79f84ad8(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140708520

// @f4 0x140708560
// <lambda_f476a6e2777e83c13cd3b2bdc2db26d8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140708570 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f476a6e2_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140708570

// @f4 0x1407085b0
// <lambda_f476a6e2777e83c13cd3b2bdc2db26d8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407085c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f476a6e2(ManagedObject* const& object)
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
}   // namespace f4m_1407085c0

// @f4 0x140708650
// <lambda_9eba01d54cecfcd634328f7f5a6cd42d>::operator()   aiprocess.h:1441
namespace f4m_140708660 {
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
int lambda_9eba01d5_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140708660

// @f4 0x140708690
// <lambda_1e0fe45d0ab1d79c65e1fb2af5197a82>::operator()   aiprocess.h:1453
namespace f4m_1407086a0 {
void BSTArray_Add_2(void* apArg1);

int lambda_1e0fe45d_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1407086a0

// @f4 0x1407086d0
// <lambda_2d1a45b420a719c6491cb01ffd00e2a0>::operator()   aiprocess.h:1441
namespace f4m_1407086e0 {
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
int lambda_2d1a45b4_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1407086e0

// @f4 0x140708700
// AllocateSufficient<IProcedureTreeItem *,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_140708710 {
// A BSTArray of pointers: the heap block, its capacity and the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

bool BSTArrayBase_SetAllocSize(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                  uint32_t capacity, uint32_t requested, uint32_t elementSize);

// Grows the array so that additionalCount more pointers fit, if they do not already.
void AllocateSufficient_f(PointerArray* array, uint32_t additionalCount)
{
    uint32_t requested = array->size + additionalCount;
    if (requested > array->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
        BSTArrayBase_SetAllocSize(&array->size, &allocator, array->capacity, requested, sizeof(void*));
    }
}
}   // namespace f4m_140708710

// @f4 0x140708810
// Find<BGSProcedureTreeSimultaneousExecState::ChildInfo,BGSProcedureTreeSimultaneousExecState::ChildInfo::EqualityFunctor,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:197
namespace f4m_140708820 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride10FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 4 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140708820

// @f4 0x140708860
// FindFirstGreaterEqualSorted<BGSProcedureTreeSimultaneousExecState::ChildInfo,ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>,BSTArrayHeapAllocator,BGSProcedureTreeSimultaneousE   bstarrayalg.inl:262
namespace f4m_140708870 {
class IProcedureTreeExecState;

class BGSProcedureTreeSimultaneousExecState {
public:
    struct ChildInfo {
        unsigned int iIndex;
        IProcedureTreeExecState* pExecState;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(this->data)[auiIndex];
    }
};

template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& arLeft, const T& arRight) const {
        if (arLeft.iIndex > arRight.iIndex) {
            return 1;
        }
        if (arRight.iIndex <= arLeft.iIndex) {
            return 0;
        }
        return -1;
    }
};

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor)
{
    unsigned int uiFound = 0xFFFFFFFFu;
    if (arArray.size == 0) {
        uiFound = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                uiFound = static_cast<unsigned int>(iMid);
            }
        }
        if (uiFound == 0xFFFFFFFFu) {
            uiFound = static_cast<unsigned int>(iLow);
        }
    }
    return uiFound;
}

// src: PC_PDB_2019 0x140708870
template unsigned int FindFirstGreaterEqualSorted<
    BGSProcedureTreeSimultaneousExecState::ChildInfo,
    ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>,
    BSTArrayHeapAllocator,
    BGSProcedureTreeSimultaneousExecState::ChildInfo>(
    const BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>& arArray,
    const BGSProcedureTreeSimultaneousExecState::ChildInfo& arValue,
    const ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>& arFunctor);
}   // namespace f4m_140708870

// @f4 0x1407088e0
// FindFirstGreaterEqualSorted<BGSProcedureTreeSimultaneousExecState::ChildInfo,ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>,BSTArrayHeapAllocator,BGSProcedureTreeSimultaneousE   bstarrayalg.inl:210
namespace f4m_1407088f0 {
class IProcedureTreeExecState;
class BGSProcedureTreeSimultaneousExecState
{
public:
    struct ChildInfo
    {
        bool operator>(const ChildInfo& arOther) const { return iIndex > arOther.iIndex; }
        unsigned int iIndex;
        IProcedureTreeExecState* pExecState;
    };
};
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != -1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

// src: PC_PDB_2019 0x1407088f0
template <>
unsigned int FindFirstGreaterEqualSorted<BGSProcedureTreeSimultaneousExecState::ChildInfo, ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>, BSTArrayHeapAllocator, BGSProcedureTreeSimultaneousExecState::ChildInfo>(const BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>& arArray, const BGSProcedureTreeSimultaneousExecState::ChildInfo& arKey, const ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    unsigned int uiResult;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, iFound, arbFoundExact);
        if (iFound != -1)
            uiResult = iFound;
        else
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace f4m_1407088f0

// @f4 0x140708980
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:342
namespace f4m_140708990 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_140708990

// @f4 0x140708a00
// SortedInsert<BGSProcedureTreeSimultaneousExecState::ChildInfo,ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>,BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_140708a10 {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_f(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_140708a10

// @f4 0x140708a40
// SortedInsert<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>   bstarrayalg.inl:346
namespace f4m_140708a50 {
class IProcedureTreeExecState;
class BGSProcedureTreeSimultaneousExecState {
public:
    struct ChildInfo {
        unsigned iIndex;
        IProcedureTreeExecState* pExecState;
        bool operator>(const ChildInfo& other) const { return iIndex > other.iIndex; }
    };
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void BSTArray_Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140708a50
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.BSTArray_Insert(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>&, const BGSProcedureTreeSimultaneousExecState::ChildInfo&);
}   // namespace f4m_140708a50

// @f4 0x140708ae0
// BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>
namespace f4m_140708af0 {
struct Condition;
struct ProcedureDispatch;
struct ConditionList {
    Condition* first;
};

extern const ProcedureDispatch DAT_142cef788;
extern const ProcedureDispatch DAT_142cf96e8;

ConditionList* TESCondition_ctor(ConditionList* conditions);

struct TypedProcedureItem {
    const ProcedureDispatch* dispatch;
    ConditionList conditions;

    TypedProcedureItem* BGSTypedItem_ctor();
};

TypedProcedureItem* TypedProcedureItem::BGSTypedItem_ctor()
{
    dispatch = &DAT_142cef788;
    TESCondition_ctor(&conditions);
    dispatch = &DAT_142cf96e8;
    return this;
}
}   // namespace f4m_140708af0

// @f4 0x140708b40
// BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::~BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>
namespace f4m_140708b50 {
// Object with the vtable pointer at 0 and a stored member at 0x8.
struct ImplObject {
    void* vtable;
    char storage_0008;
};

extern char DAT_142cef788;
extern char DAT_142cef648;
void TESCondition_dtor(void* storage);

// Destroys the stored member, then leaves the object with the base vtable.
void BGSTypedItem_dtor(ImplObject* object) {
    object->vtable = &DAT_142cef788;
    TESCondition_dtor(&object->storage_0008);
    object->vtable = &DAT_142cef648;
}
}   // namespace f4m_140708b50

// @f4 0x140708c40
// BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::`scalar deleting destructor'
namespace f4m_140708c50 {
extern const void* const DAT_142cef788[];
void TESCondition_dtor(void* subobject);
extern const void* const DAT_142cef648[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BGSTypedItemOfBGSProcedureTreeProcedure; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSTypedItemOfBGSProcedureTreeProcedure(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cef788;
    TESCondition_dtor(static_cast<unsigned char*>(object) + 8);
    *static_cast<const void* const**>(object) = DAT_142cef648;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140708c50

// @f4 0x140708cb0
// BGSProcedureTreeProcedure::`scalar deleting destructor'
namespace f4m_140708cc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cef648[];
extern unsigned char DAT_142cef788[];
extern unsigned char DAT_142cf9788[];
extern unsigned char DAT_1438cc980[];
void* TESCondition_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTreeProcedure_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cf9788;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    apArg1->m0 = DAT_142cef788;
    TESCondition_dtor(&apArg1->m8);
    apArg1->m0 = DAT_142cef648;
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
}   // namespace f4m_140708cc0

// @f4 0x140708d40
// BSTArray<IProcedureTreeItem *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140708d50 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add_3(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140708d50

// @f4 0x140708da0
// BGSProcedureTreeProcedure::CanHaveFlagOverrides   bgsproceduretree.h:117
namespace f4m_140708db0 {
class BGSProcedureTreeProcedure;

bool BGSProcedureTreeProcedure_CanHaveFlagOverrides(const BGSProcedureTreeProcedure*)
{
    return true;
}
}   // namespace f4m_140708db0

// @f4 0x140708db0
// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140708dc0 {
struct Entry
{
    uint32_t first;
    uint8_t unknown004[4];
    uint64_t second;
};

struct Container
{
    Entry* entries;
};

void BSTArray_ConstructDefaultItems(Container* container, uint32_t index, uint32_t count)
{
    Entry* entry = &container->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != nullptr)
        {
            entry->first = 0;
            entry->second = 0;
        }
        ++entry;
    }
}
}   // namespace f4m_140708dc0

// @f4 0x140708de0
// BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32>::Create   bstcreatefactory.h:79
namespace f4m_140708df0 {
class BSFixedString;
class FactoryManager_140708df0;

class FactoryCreator_140708df0
{
public:
    virtual ~FactoryCreator_140708df0();
    virtual void* Create();
};

FactoryManager_140708df0* BSTSingletonImplicit_QInstance();
FactoryCreator_140708df0* BSTFactoryManager_GetFactory_3(FactoryManager_140708df0* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_140708df0(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_140708df0* creator = BSTFactoryManager_GetFactory_3(BSTSingletonImplicit_QInstance(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_140708df0

// @f4 0x140708e30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:301
namespace f4m_140708e40 {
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
}   // namespace f4m_140708e40

// @f4 0x140708e90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSF   bstscattertable.h:1133
namespace f4m_140708ea0 {
// A node of the bucket chains: a 64-bit key, a 64-bit value, and the next node.
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

// The table the lookup runs on.  The fields are the ones the listing reaches.
struct HashTable
{
    uint8_t unk00[4];
    uint32_t count;      // +0x04
    uint8_t unk08[8];
    HashNode* end;       // +0x10
    uint8_t unk18[0x300];
    HashNode* data;      // +0x318
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint64_t* key, uint64_t* result)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashNode* found = 0;
    HashNode* data = table->data;
    if (data)
    {
        size_t mask = table->count - 1;
        HashNode* entry = &data[hash & mask];
        if (entry && entry->next)
        {
            uint64_t want = *key;
            do
            {
                if (entry->key == want)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *result = found->value;
    return ok;
}
}   // namespace f4m_140708ea0

// @f4 0x140708f30
// BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeItem>,32,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_140708f40 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_140708f40 { uint64_t key; void* value; Entry_140708f40* next; };

struct Table_140708f40 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140708f40* sentinel;
    uint8_t pad18[0x300];
    Entry_140708f40* entries;

    __forceinline Entry_140708f40* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140708f40* result = 0;
        if (entries) {
            Entry_140708f40* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140708f40 {
    uint8_t pad0[0x8];
    Table_140708f40 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140708f40(Owner_140708f40* table, const uint64_t& key)
{
    void* value = 0;
    Entry_140708f40* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140708f40

// @f4 0x140708fe0
// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140708ff0 {
// BSTArray_Insert: inserts a 16-byte element at a given index of an engine array.
// src: RTTI (?$BSTArrayAllocatorFunctor@VBSTArrayHeapAllocator@@@@6B@)

struct ArrayElement {
    void* first;
    void* second;
};

class ElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(ElementArray* array, uint32_t index, const ArrayElement& value)
{
    void* data = array->allocator.data;
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, &functor, data, capacity, index, sizeof(ArrayElement));
    if (inserted) {
        ArrayElement* slot = static_cast<ArrayElement*>(array->allocator.data) + index;
        if (slot)
            *slot = value;
    }
    return inserted;
}
}   // namespace f4m_140708ff0

// @f4 0x140709060
// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140709070 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 16);
}
}   // namespace f4m_140709070

// @f4 0x1407090a0
// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407090b0 {
struct BGSProcedureTreeSimultaneousExecState_ChildInfo;  // BGSProcedureTreeSimultaneousExecState::ChildInfo

// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>
struct BGSProcedureTreeSimultaneousExecState_ChildInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSProcedureTreeSimultaneousExecState_ChildInfoArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BGSProcedureTreeSimultaneousExecState::ChildInfo) */);
}
}   // namespace f4m_1407090b0

// @f4 0x140709180
// BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::QType   bgstypeditem.h:46
namespace f4m_140709190 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName;

class BGSProcedureTreeProcedure;
class BGSProcedureTreeConditionalItem;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName;
}
}   // namespace f4m_140709190

// @f4 0x140709190
// BGSProcessContext::QVisitor   bgsprocesscontext.h:267
namespace f4m_1407091a0 {
struct Inner_1407091a0
{
    uint8_t unk00[0x20];
    void* value; // 0x20
};

struct Object_1407091a0
{
    void* BGSProcessContext_QVisitor() const;

    Inner_1407091a0* inner; // 0x00
};

// Returns the inner object's value.
void* Object_1407091a0::BGSProcessContext_QVisitor() const
{
    return inner->value;
}
}   // namespace f4m_1407091a0

// @f4 0x1407091a0
// BGSProcessParams::QVisitor   bgsprocesscontext.h:182
namespace f4m_1407091b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BGSProcessParams_QVisitor(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1407091b0

// @f4 0x1407091b0
// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1407091c0 {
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
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1407091c0

// @f4 0x140709210
// BSTArray<IProcedureTreeItem *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140709220 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140709220

// @f4 0x140709290
// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1407092a0 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
                   uint32_t backCount, uint32_t itemSize);

// A 16-byte element that starts out empty.
struct Item {
    Item() : kind(0), value(0) {}

    uint32_t kind;
    void* value;
};

// An array of the elements, laid out as the engine's dynamic array.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool BSTArray_SetSize(uint32_t newSize);

    Item* items() { return static_cast<Item*>(data); }

    // Gives up all elements; the storage is kept.
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    // Grows the storage to hold at least count elements.
    bool Grow(uint32_t count)
    {
        if (capacity == 0) {
            return BSTArrayHeapAllocator_Allocate(this, count, sizeof(Item));
        }
        return BSTArrayHeapAllocator_Reallocate(this, count, size, 0, 0, sizeof(Item));
    }

    // Builds count empty elements starting at an index.
    void Construct(uint32_t index, uint32_t count)
    {
        Item* item = &items()[index];
        for (uint32_t i = 0; i < count; ++i) {
            new (item) Item;
            ++item;
        }
    }
};

// Sets the number of elements, growing the storage when needed and building the new elements empty.  Returns false
// when the storage could not grow.
bool ItemArray::BSTArray_SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        result = Grow(newSize);
        if (result) {
            Construct(size, newSize - size);
        }
    } else if (newSize >= size) {
        Construct(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1407092a0

// @f4 0x142a60410
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a60420 {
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
}   // namespace f4m_142a60420

// @f4 0x142a60440
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a60450 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a60450

// @f4 0x142a60450
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a60460 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a60460

// @f4 0x142a60460
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a60470 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a60470

// @f4 0x142a60470
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a60480 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a60480

// @f4 0x142a60480
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a60490 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a60490

// @f4 0x142a60490
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a604a0 {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_ProcedureTypeName();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ProcedureTypeName()
{
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName);
    return atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a604a0

// @f4 0x142a604b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a604c0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_6;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_6);
    return atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a604c0

// @f4 0x142a604d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a604e0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_2();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_2()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName);
    return atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a604e0

// @f4 0x142a604f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60500 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_5;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_3();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_3()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_5);
    return atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a60500

// @f4 0x142a60510
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60520 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_7;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_4();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_4()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_7);
    return atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a60520

// @f4 0x142a60530
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60540 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_2;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_5();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_5()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_2);
    return atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a60540

// @f4 0x142a60550
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60560 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_8;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_6();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_6()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_8);
    return atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a60560

// @f4 0x142a60570
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60580 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_4;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_7();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_7()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_4);
    return atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a60580

// @f4 0x142a60590
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a605a0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_9;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_8();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_8()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_9);
    return atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a605a0

// @f4 0x142a605b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a605c0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_3;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_9();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_9()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_3);
    return atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a605c0

// @f4 0x142a605d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a605e0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_10;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_10();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_10()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_10);
    return atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a605e0

// @f4 0x142a605f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a60600 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a60600

// @f4 0x142a60610
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a60620 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a60620

// @f4 0x142a60630
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a60640 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a60640

// @f4 0x142a60640
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a60650 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a60650

// @f4 0x142a60660
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a60670 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a60670

// @f4 0x142a60680
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a60690 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a60690

// @f4 0x142a606a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a606b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a606b0

// @f4 0x142a606c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a606d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a606d0

// @f4 0x142a606e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a606f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05964;
extern float DAT_145a05968;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a05964 = fBS2HkScaleSC_f;
    DAT_145a05968 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a606f0

// @f4 0x142a60710
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a60720 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05954;
extern float DAT_145a05958;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a05954 = fHk2BSScaleSC;
    DAT_145a05958 = fHk2BSScaleSC;
}
}   // namespace f4m_142a60720

// @f4 0x142bbbd80
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbbd90 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bbbd90

// @f4 0x142bbbde0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbbdf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbbdf0

// @f4 0x142bbbdf0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbbe00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbbe00

// @f4 0x142bbbe00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbbe10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbbe10

// @f4 0x142bbbe10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbbe20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbbe20

// @f4 0x142bbbe20
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bbbe30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bbbe30

// @f4 0x142bbbe30
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbbe40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbbe40

// @f4 0x142bbbe40
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbbe50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbbe50

// @f4 0x142bbbe50
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbbe60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbbe60

// @f4 0x142bbbe60
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbbe70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbbe70

// @f4 0x142bbbe70
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbbe80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbbe80

// @f4 0x142bbbe80
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbbe90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbbe90

// @f4 0x142bbbe90
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbbea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbbea0

// @f4 0x142bbbea0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbbeb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbbeb0

// @f4 0x142bbbeb0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbbec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbbec0

// @f4 0x142bbbec0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbbed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbbed0
