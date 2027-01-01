#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x1406fdc40
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406fdc50 {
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
}   // namespace f4m_1406fdc50

// @f4 0x1406fdc90
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406fdca0 {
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
}   // namespace f4m_1406fdca0

// @f4 0x1406fdce0
// BGSProcedureSay::GetNumParamsExpected   bgsproceduresay.cpp:54
namespace f4m_1406fdcf0 {
// src: RTTI .?AVBGSProcedureSay@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSay {
public:
    virtual uint32_t BGSProcedureSay_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureSay_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureSay::BGSProcedureSay_GetNumParamsExpected()
{
    return 5;
}
}   // namespace f4m_1406fdcf0

// @f4 0x1406fe0f0
// BGSProcedureSay::InitSDM   bgsproceduresay.cpp:61
namespace f4m_1406fe100 {
class BGSProcedureSay; // src: RTTI
class IProcedure;      // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_op_assign( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash( ProcedureFactoryTable* table );
extern "C" int  atexit_f( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_op_assign( this, BSFixedString_ctor( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureSay, IProcedure>          ProcedureSayCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" const char    DAT_142cb0dcc[];
extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureSay_f;
extern "C" uint32_t      DAT_145a05848;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureSay();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureSayFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( DAT_142cb0dcc );

    if ( ( DAT_145a05848 & 1 ) == 0 )
    {
        DAT_145a05848 |= 1;
        void* self = new ( &autoRegBGSProcedureSay_f )
            AutoRegisterFactory<ProcedureSayCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureSay_f ) AutoRegisterCreator<BGSProcedureSay, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureSay );
    }
}
}   // namespace f4m_1406fe100

// @f4 0x1406fe220
// BGSProcedureSayExecState::~BGSProcedureSayExecState   bgsproceduresay.cpp:214
namespace f4m_1406fe230 {
// The destructor of IProcedureTreeExecState: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

IProcedureTreeExecState::~IProcedureTreeExecState()
{
}
}   // namespace f4m_1406fe230

// @f4 0x1406fe240
// BGSProcedureSayExecState::RecycleChildren   bgsproceduresay.cpp:221
namespace f4m_1406fe250 {
// src: RTTI .?AVBGSProcedureSayExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSayExecState {
public:
    virtual void BGSProcedureSayExecState_RecycleChildren();  // vtable slot 2
    virtual void BGSProcedureSayExecState_InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureSayExecState::BGSProcedureSayExecState_RecycleChildren()
{
}
}   // namespace f4m_1406fe250

// @f4 0x1406fe250
// BGSProcedureSayExecState::SaveGame   bgsproceduresay.cpp:193
namespace f4m_1406fe260 {
struct BoolSource {
    void* unk00;
    uint8_t value;
};

struct ByteBufferWriter {
    void* vtable;
    char* data;
    uint32_t size;
    uint32_t position;
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBufferWriter* buffer, uint32_t newSize);

void BGSProcedureSayExecState_SaveGame(BoolSource* source, ByteBufferWriter* buffer)
{
    uint32_t newPosition = buffer->position + 1;
    uint8_t value = source->value;
    if (newPosition > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
    buffer->data[buffer->position] = value;
    buffer->position = newPosition;
}
}   // namespace f4m_1406fe260

// @f4 0x1406fe2a0
// BGSProcedureSayExecState::LoadGame   bgsproceduresay.cpp:200
namespace f4m_1406fe2b0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void BGSProcedureSayExecState_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k8, 1, 1);
}
}   // namespace f4m_1406fe2b0

// @f4 0x1406fe2c0
// BGSProcedureSayExecState::InitLoadGame   bgsproceduresay.cpp:207
namespace f4m_1406fe2d0 {
// src: RTTI .?AVBGSProcedureSayExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSayExecState {
public:
    virtual void BGSProcedureSayExecState_RecycleChildren();  // vtable slot 2
    virtual void BGSProcedureSayExecState_InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureSayExecState::BGSProcedureSayExecState_InitLoadGame()
{
}
}   // namespace f4m_1406fe2d0

// @f4 0x1406fe2d0
// <lambda_0ca4d36f44aba069fa884f93af455cba>::<lambda_0ca4d36f44aba069fa884f93af455cba>   aiprocess.h:1380
namespace f4m_1406fe2e0 {
void* lambda_0ca4d36f_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1406fe2e0

// @f4 0x1406fe2e0
// <lambda_0ca4d36f44aba069fa884f93af455cba>::operator()   aiprocess.h:1380
namespace f4m_1406fe2f0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_0ca4d36f_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406fe2f0

// @f4 0x1406fe310
// <lambda_ff79dc257169255d637fd1aae730d4e0>::operator()   aiprocess.h:1395
namespace f4m_1406fe320 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_ff79dc25_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406fe320

// @f4 0x1406fe330
// UnitTestBGSProcedureSay   bgsproceduresay.cpp:228
namespace f4m_1406fe340 {
struct BSFixedString_1406fe340 {
    const char* data;
};

struct _Obj_1406fe340 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406fe340 {
    void** vtbl;
    _Obj_1406fe340* GetObj() {
        typedef _Obj_1406fe340* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406fe340 {
    const char* key;
    _Val_1406fe340* val;
    _Entry_1406fe340* next;
};

extern "C" {
    extern BSFixedString_1406fe340 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406fe340 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406fe340* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406fe340* entries;

    _Entry_1406fe340* Find(uint32_t h, const BSFixedString_1406fe340& key) {
        _Entry_1406fe340* res = 0;
        if (entries) {
            _Entry_1406fe340* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_1406fe340* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406fe340() {
    _Table_1406fe340* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_1406fe340& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_1406fe340* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406fe340* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406fe340

// @f4 0x1406fe3f0
// <lambda_c23edfac4893091b10bfa1a1c121bc43>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406fe400 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_c23edfac_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406fe400

// @f4 0x1406fe470
// <lambda_30a9e1b9b92fc07ae1969b5ce1660653>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406fe480 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_30a9e1b9_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406fe480

// @f4 0x1406fe520
// <lambda_934ffd2c52459f5a18854f58bf5f29ec>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406fe530 {
// Global manager object passed to the handler below.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* arg);

// Forwards the argument to the global manager's handler and reports success.
bool lambda_934ffd2c_op_call(void* unused, void* arg)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, arg);
    return true;
}
}   // namespace f4m_1406fe530

// @f4 0x1406fe540
// <lambda_934ffd2c52459f5a18854f58bf5f29ec>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406fe550 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_934ffd2c(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406fe550

// @f4 0x1406fe590
// <lambda_d2412b121742f112522944cbd2127845>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406fe5a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1406fe5a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1406fe5a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1406fe5a0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1406fe5a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_d2412b12_op_call(void* context, Entry1406fe5a0** item)
{
    EntryManager1406fe5a0* manager = DAT_1438ccfd0;
    Entry1406fe5a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1406fe5a0

// @f4 0x1406fe5e0
// <lambda_d2412b121742f112522944cbd2127845>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406fe5f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d2412b12(ManagedObject* const& object)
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
}   // namespace f4m_1406fe5f0

// @f4 0x1406fe660
// <lambda_b03f5823fc06a4649dda5114bd03b546>::operator()   aiprocess.h:1441
namespace f4m_1406fe670 {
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
int lambda_b03f5823_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406fe670

// @f4 0x1406fe6a0
// <lambda_5894083ae7f30ae102f96e7bc904313a>::operator()   aiprocess.h:1453
namespace f4m_1406fe6b0 {
void BSTArray_Add_2(void* apArg1);

int lambda_5894083a_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406fe6b0

// @f4 0x1406fe6e0
// <lambda_f4a5777773ad4e240323d9756527b800>::operator()   aiprocess.h:1441
namespace f4m_1406fe6f0 {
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
int lambda_f4a57777_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406fe6f0

// @f4 0x1406feb50
// TESObjectREFR::GetSayToTopic   tesobjectrefr.h:840
namespace f4m_1406feb60 {
// TESObjectREFR_GetSayToTopic: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_1406feb60 {
    uint64_t unk00;  // 00

    void ExtraDataList_GetExtraSayToTopic();
};

struct Object_1406feb60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_1406feb60* inner;  // 100

    void TESObjectREFR_GetSayToTopic();
};

void Object_1406feb60::TESObjectREFR_GetSayToTopic()
{
    inner->ExtraDataList_GetExtraSayToTopic();
}
}   // namespace f4m_1406feb60

// @f4 0x142a5f4a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a5f4b0 {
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
}   // namespace f4m_142a5f4b0

// @f4 0x142a5f4d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a5f4e0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a5f4e0

// @f4 0x142a5f4e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a5f4f0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a5f4f0

// @f4 0x142a5f4f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a5f500 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a5f500

// @f4 0x142a5f500
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a5f510 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a5f510

// @f4 0x142a5f510
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a5f520 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a5f520

// @f4 0x142a5f5a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5f5b0 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a5f5b0

// @f4 0x142a5f5c0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5f5d0 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a5f5d0

// @f4 0x142a5f5e0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5f5f0 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a5f5f0

// @f4 0x142a5f600
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5f610 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a5f610

// @f4 0x142a5f620
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5f630 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a5f630

// @f4 0x142a5f640
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5f650 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a5f650

// @f4 0x142a5f660
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5f670 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a5f670

// @f4 0x142a5f680
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5f690 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a5f690

// @f4 0x142a5f6a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5f6b0 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a5f6b0

// @f4 0x142a5f700
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a5f710 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a5f710

// @f4 0x142a5f710
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a5f720 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a5f720

// @f4 0x142a5f730
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a5f740 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a5f740

// @f4 0x142a5f750
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a5f760 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a5f760

// @f4 0x142a5f770
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a5f780 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a5f780

// @f4 0x142a5f790
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a5f7a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a5f7a0

// @f4 0x142a5f7b0
// `dynamic initializer for 'kProcedureSayParamTypes''   bgsproceduresay.cpp:44
namespace f4m_142a5f7c0 {
extern const char* DAT_143740a88;
extern const char* DAT_143740aa0;
extern const char* DAT_143740ab8;
extern const char* DAT_143740ad0;
extern int DAT_1458cd1b0;
extern int DAT_1458cd1c0;
extern int DAT_145a050b8;
extern unsigned char DAT_142c49c98[];
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142cf2910[];
extern unsigned char DAT_143740a80;
extern unsigned char DAT_143740a98;
extern unsigned char DAT_143740ab0;
extern unsigned char DAT_143740ac8;
extern unsigned char DAT_143740ae0;
extern void* DAT_143740a78;
extern void* DAT_143740a90;
extern void* DAT_143740aa8;
extern void* DAT_143740ac0;
extern void* DAT_143740ad8;
extern void* DAT_1458cd1a8;
extern void* DAT_1458cd1b8;
extern void* DAT_145a050b0;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance();
void QInstanceS_2_destroy_Instance_2();
void QInstanceS_2_destroy_Instance_3();

void init_kProcedureSayParamTypes()
{
    if ((DAT_145a050b8 & 1) == 0)
    {
        DAT_145a050b8 = DAT_145a050b8 | 1;
        DAT_145a050b0 = DAT_142cf2910;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    DAT_143740a80 = 1;
    DAT_143740a78 = &DAT_145a050b0;
    DAT_143740a88 = "Target";
    if ((DAT_1458cd1b0 & 1) == 0)
    {
        DAT_1458cd1b0 = DAT_1458cd1b0 | 1;
        DAT_1458cd1a8 = DAT_142c49c98;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_143740a98 = 0;
    DAT_143740a90 = &DAT_1458cd1a8;
    DAT_143740aa0 = "FinishSpeaking";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_143740ab0 = 1;
    DAT_143740aa8 = &DAT_1458cd1b8;
    DAT_143740ab8 = "LookAtTarget";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_143740ac0 = &DAT_1458cd1b8;
    DAT_143740ac8 = 1;
    DAT_143740ad0 = "ForceSubtitle";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_143740ad8 = &DAT_1458cd1b8;
    DAT_143740ae0 = 1;
}
}   // namespace f4m_142a5f7c0

// @f4 0x142a5f930
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a5f940 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05834;
extern float DAT_145a05838;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a05834 = fBS2HkScaleSC_f;
	DAT_145a05838 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a5f940

// @f4 0x142a5f960
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a5f970 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05824;
extern float DAT_145a05828;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a05824 = fHk2BSScaleSC;
	DAT_145a05828 = fHk2BSScaleSC;
}
}   // namespace f4m_142a5f970

// @f4 0x142bbb880
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbb890 {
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
void DestroyNiPtrArray_142bbb890() {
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
}   // namespace f4m_142bbb890

// @f4 0x142bbb8e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbb8f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbb8f0

// @f4 0x142bbb8f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbb900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbb900

// @f4 0x142bbb900
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbb910 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbb910

// @f4 0x142bbb910
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbb920 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbb920

// @f4 0x142bbb960
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbb970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbb970

// @f4 0x142bbb970
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbb980

// @f4 0x142bbb980
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbb990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbb990

// @f4 0x142bbb990
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb9a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbb9a0

// @f4 0x142bbb9a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbb9b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbb9b0

// @f4 0x142bbb9b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb9c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbb9c0

// @f4 0x142bbb9c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb9d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbb9d0

// @f4 0x142bbb9d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb9e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbb9e0

// @f4 0x142bbb9e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbb9f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbb9f0

// @f4 0x142bbb9f0
// `BGSProcedureSay::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureSay''
namespace f4m_142bbba00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureSay_f;

void InitSDM_2_destroy_autoRegBGSProcedureSay_2()
{
    autoRegBGSProcedureSay_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbba00
