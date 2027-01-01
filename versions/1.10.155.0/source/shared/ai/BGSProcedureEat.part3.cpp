#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406cbb60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406cbb70 {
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
}   // namespace f4m_1406cbb70

// @f4 0x1406cbbb0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406cbbc0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406cbbc0

// @f4 0x1406cbc00
// BGSProcedureEat::GetNumParamsExpected   bgsprocedureeat.cpp:82
namespace f4m_1406cbc10 {
// src: RTTI .?AVBGSProcedureEat@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureEat {
public:
    virtual uint32_t BGSProcedureEat_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureEat_GetCanSucceed();  // vtable slot 21
};

// Returns the constant 2 for this class.
uint32_t BGSProcedureEat::BGSProcedureEat_GetNumParamsExpected()
{
    return 2;
}
}   // namespace f4m_1406cbc10

// @f4 0x1406cbde0
// BGSProcedureEat::InitSDM   bgsprocedureeat.cpp:91
namespace f4m_1406cbdf0 {
class BGSProcedureEat; // src: RTTI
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
typedef BSTDerivedCreator<BGSProcedureEat, IProcedure>          ProcedureEatCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" const char    DAT_142cf0d10[];
extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureEat_f;
extern "C" uint32_t      DAT_145a05198;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureEat();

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

void RegisterProcedureEatFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( DAT_142cf0d10 );

    if ( ( DAT_145a05198 & 1 ) == 0 )
    {
        DAT_145a05198 |= 1;
        void* self = new ( &autoRegBGSProcedureEat_f )
            AutoRegisterFactory<ProcedureEatCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureEat_f ) AutoRegisterCreator<BGSProcedureEat, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureEat );
    }
}
}   // namespace f4m_1406cbdf0

// @f4 0x1406cbf10
// BGSProcedureEatExecState::~BGSProcedureEatExecState   bgsprocedureeat.cpp:405
namespace f4m_1406cbf20 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
};
extern void* DAT_142c49808[];

void BGSProcedureEatExecState_dtor(Object* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = DAT_142c49808;
}
}   // namespace f4m_1406cbf20

// @f4 0x1406cbf30
// BGSProcedureEatExecState::CleanUp   bgsprocedureeat.cpp:413
namespace f4m_1406cbf40 {
struct Container
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

void AIProcess_StopCurrentIdle(void* item, Container* container, int index, bool flag);
void AIProcess_SetEating(void* item, int index);

void BGSProcedureEatExecState_CleanUp(void* object, Container* const& containerRef)
{
    Container* container = containerRef;
    void* item = container->unknown300;
    if (item != NULL)
    {
        AIProcess_StopCurrentIdle(item, container, 0, true);
        AIProcess_SetEating(item, 0);
    }
}
}   // namespace f4m_1406cbf40

// @f4 0x1406cbf70
// BGSProcedureEatExecState::RecycleChildren   bgsprocedureeat.cpp:434
namespace f4m_1406cbf80 {
void BGSProcedureEatExecState_RecycleChildren(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_1406cbf80

// @f4 0x1406cbf80
// BGSProcedureEatExecState::Init   bgsprocedureeat.cpp:364
namespace f4m_1406cbf90 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
};



void BGSProcedureEatExecState_Init(Object* apThis, unsigned char auiArg1)
{
	apThis->u14 = 0;
	apThis->u15 = (unsigned char)auiArg1;
	apThis->u8 = 0;
	apThis->u10 = 0xf;
}
}   // namespace f4m_1406cbf90

// @f4 0x1406cbfa0
// BGSProcedureEatExecState::Process   bgsprocedureeat.cpp:198
namespace f4m_1406cbfb0 {
int32_t Actor_GetProcessLevel(void *object);
void BGSProcedureEatExecState_ProcessHigh(void *object, void *input);
void BGSProcessContext_SetNodeSucceeded(void *input);

void BGSProcedureEatExecState_Process(void *object, void *input) {
  void *root = *static_cast<void **>(input);
  void *nested = *static_cast<void **>(root);
  int32_t status = Actor_GetProcessLevel(nested);
  switch (status) {
  case 0:
  case 1:
    BGSProcedureEatExecState_ProcessHigh(object, input);
    break;
  case 2:
  case 3:
    BGSProcessContext_SetNodeSucceeded(input);
    break;
  default:
    break;
  }
}
}   // namespace f4m_1406cbfb0

// @f4 0x1406cc000
// BGSProcedureEatExecState::SaveGame   bgsprocedureeat.cpp:377
namespace f4m_1406cc010 {
extern "C" void BGSSaveGameBuffer_SaveFormID(void* self, void* data, uint32_t a);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls_1406cc010 {
    uint8_t unk00[8];
    void* unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15;
};

struct Buf_1406cc010 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t unk14;
};

extern "C" void BGSProcedureEatExecState_SaveGame(Cls_1406cc010* self, Buf_1406cc010* buf)
{
    BGSSaveGameBuffer_SaveFormID(buf, self->unk08, 0);

    uint32_t edi = buf->unk14 + 4;
    uint32_t ebp = self->unk10;
    if (edi > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, edi);
    }
    *reinterpret_cast<uint32_t*>(buf->data + buf->unk14) = ebp;
    buf->unk14 = edi;

    uint8_t b1 = self->unk14;
    ++edi;
    if (edi > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, edi);
    }
    buf->data[buf->unk14] = b1;
    buf->unk14 = edi;

    uint8_t b2 = self->unk15;
    ++edi;
    if (edi > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, edi);
    }
    buf->data[buf->unk14] = b2;
    buf->unk14 = edi;
}
}   // namespace f4m_1406cc010

// @f4 0x1406cc0b0
// BGSProcedureEatExecState::LoadGame   bgsprocedureeat.cpp:387
namespace f4m_1406cc0c0 {
class BGSLoadFormBuffer;

class TESBoundObject : public TESForm
{
};

struct BGSProcedureEatExecState {
    void* vtable;
    TESBoundObject* food;
    uint32_t count;
    bool started;
    bool finished;

    void LoadGame(BGSLoadFormBuffer* buffer);
};

void BGSLoadGameBuffer_LoadFormID(BGSLoadFormBuffer* buffer, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);

inline TESForm* ReadFormFromBuffer(BGSLoadFormBuffer* buffer)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &formID);
    return TESForm_GetFormByNumericID(formID);
}

// src: RTTI (BGSProcedureEatExecState vtable slot 7; reads the saved food form and state fields)
void BGSProcedureEatExecState::LoadGame(BGSLoadFormBuffer* buffer)
{
    food = dynamic_cast<TESBoundObject*>(ReadFormFromBuffer(buffer));
    BGSLoadGameBuffer_LoadDataEndian(buffer, &count, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &started, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &finished, 1, 1);
}
}   // namespace f4m_1406cc0c0

// @f4 0x1406cc160
// BGSProcedureEatExecState::InitLoadGame   bgsprocedureeat.cpp:397
namespace f4m_1406cc170 {
// src: RTTI .?AVBGSProcedureEatExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureEatExecState {
public:
    virtual void BGSProcedureEatExecState_InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureEatExecState::BGSProcedureEatExecState_InitLoadGame()
{
}
}   // namespace f4m_1406cc170

// @f4 0x1406cc4d0
// <lambda_a9777aedb83b0e2eeadab834c09f3de1>::operator()   aiprocess.h:1380
namespace f4m_1406cc4e0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_a9777aed_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406cc4e0

// @f4 0x1406cc500
// <lambda_1472332c9c04bf8d6c2cfb2615f82674>::operator()   aiprocess.h:1395
namespace f4m_1406cc510 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_1472332c_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406cc510

// @f4 0x1406cc520
// <lambda_ab951320936cac50ae0ee49ad257b884>::operator()   bgsbasealias.h:166
namespace f4m_1406cc530 {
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
int lambda_ab951320_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1406cc530

// @f4 0x1406cc550
// <lambda_ab951320936cac50ae0ee49ad257b884>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1406cc560 {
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
int lambda_ab951320(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1406cc560

// @f4 0x1406cc5a0
// <lambda_1f523da62d11c61fdae61f6b2b4a7903>::operator()   bgsprocedureeat.cpp:312
namespace f4m_1406cc5b0 {
struct Inner {
    void* unk00;
    uint64_t key;
};

struct Outer {
    Inner* inner;
    uint8_t* flag;
};

uint8_t TESPackage_FormMatchesPackageObjectType(uint64_t value, int kind);

bool lambda_1f523da6_op_call(Outer* obj, uint64_t* other)
{
    Inner* inner = obj->inner;
    if (inner->key && *other == inner->key || !inner->key && TESPackage_FormMatchesPackageObjectType(*other, *(int*)((uint8_t*)inner + 0x10)))
        *obj->flag = 1;
    return *obj->flag == 0;
}
}   // namespace f4m_1406cc5b0

// @f4 0x1406cc5f0
// UnitTestBGSProcedureEat   bgsprocedureeat.cpp:442
namespace f4m_1406cc600 {
struct BSFixedString_1406cc600 {
    const char* data;
};

struct _Obj_1406cc600 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406cc600 {
    void** vtbl;
    _Obj_1406cc600* GetObj() {
        typedef _Obj_1406cc600* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406cc600 {
    const char* key;
    _Val_1406cc600* val;
    _Entry_1406cc600* next;
};

extern "C" {
    extern BSFixedString_1406cc600 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406cc600 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406cc600* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406cc600* entries;

    _Entry_1406cc600* Find(uint32_t h, const BSFixedString_1406cc600& key) {
        _Entry_1406cc600* res = 0;
        if (entries) {
            _Entry_1406cc600* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406cc600* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406cc600() {
    _Table_1406cc600* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_1406cc600& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_1406cc600* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406cc600* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406cc600

// @f4 0x1406cc6b0
// <lambda_7a471d4e75aa1e350fa1da0147a77982>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406cc6c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_7a471d4e_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406cc6c0

// @f4 0x1406cc730
// <lambda_fc9b0d257635f2ff05565785f60ca776>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406cc740 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_fc9b0d25_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406cc740

// @f4 0x1406cc7b0
// <lambda_7cc675f74a4941d8e9fed691ad65e783>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406cc7c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_7cc675f7_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406cc7c0

// @f4 0x1406cc860
// <lambda_850d2132cab3224a92b462cb699ad33b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406cc870 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_850d2132_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406cc870

// @f4 0x1406cc880
// <lambda_850d2132cab3224a92b462cb699ad33b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406cc890 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_850d2132(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406cc890

// @f4 0x1406cc8d0
// <lambda_a4078916410edb2acc4382a439bf70b5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406cc8e0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_a4078916_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406cc8e0

// @f4 0x1406cc920
// <lambda_a4078916410edb2acc4382a439bf70b5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406cc930 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a4078916(ManagedObject* const& object)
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
}   // namespace f4m_1406cc930

// @f4 0x1406cc980
// <lambda_150bdeea24b0e6b6e678ffd3c071d7c2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406cc990 {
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
bool lambda_150bdeea_op_call(void* unused, Record** recordSlot)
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
}   // namespace f4m_1406cc990

// @f4 0x1406cc9d0
// <lambda_150bdeea24b0e6b6e678ffd3c071d7c2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406cc9e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_150bdeea(ManagedObject* const& object)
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
}   // namespace f4m_1406cc9e0

// @f4 0x1406cca50
// <lambda_cedc862baa66ade386a76ce7fb9a5518>::operator()   aiprocess.h:1441
namespace f4m_1406cca60 {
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
int lambda_cedc862b_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406cca60

// @f4 0x1406cca90
// <lambda_e5bbe01a505bc10e745e16e8d3b5e9ce>::operator()   aiprocess.h:1453
namespace f4m_1406ccaa0 {
void BSTArray_Add_2(void* apArg1);

int lambda_e5bbe01a_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406ccaa0

// @f4 0x1406ccad0
// <lambda_c57f90eec5bb9c94763e2542c000f2fa>::operator()   tesobjectrefr.h:1042
namespace f4m_1406ccae0 {
// addr: 0x1406ccae0
// src: public symbols, PC_PDB_2019 0x1406ccae0

class TESForm;

enum PACKAGE_OBJECT_TYPE_1406ccae0
{
    PACKAGE_OBJECT_TYPE_NONE_1406ccae0 = 0
};

bool TESPackage_FormMatchesPackageObjectType(TESForm* apForm, PACKAGE_OBJECT_TYPE_1406ccae0 aeType);

struct EatStackData_1406ccae0
{
    char pad00[0x20];
    unsigned int uiCount;
};

struct EatItem_1406ccae0
{
    TESForm* pObject;
    EatStackData_1406ccae0* pStack;
};

struct EatTarget_1406ccae0
{
    void* pUnk00;
    TESForm* pForm;
    PACKAGE_OBJECT_TYPE_1406ccae0 eType;
};

struct EatContainerObject_1406ccae0
{
    unsigned int uiCount;
    TESForm* pForm;
};

struct EatMatchFunctor_1406ccae0
{
    EatTarget_1406ccae0* pTarget;
    bool* pbFound;
};

struct EatContainerFunctor_1406ccae0
{
    EatItem_1406ccae0* pItem;
    EatMatchFunctor_1406ccae0* pMatch;
};

unsigned int lambda_c57f90ee_op_call(EatContainerFunctor_1406ccae0* apThis, EatContainerObject_1406ccae0* apContObj)
{
    unsigned int uiResult = 1;
    if (apContObj) {
        EatItem_1406ccae0* pItem = apThis->pItem;
        unsigned int uiCount = apContObj->uiCount;
        pItem->pObject = apContObj->pForm;
        if (pItem->pStack)
            pItem->pStack->uiCount = uiCount < uiResult ? uiResult : uiCount;
        EatItem_1406ccae0* pItem2 = apThis->pItem;
        EatMatchFunctor_1406ccae0* pMatch = apThis->pMatch;
        EatTarget_1406ccae0* pTarget = pMatch->pTarget;
        if ((pTarget->pForm && pItem2->pObject == pTarget->pForm) || (!pTarget->pForm && TESPackage_FormMatchesPackageObjectType(pItem2->pObject, pTarget->eType)))
            *pMatch->pbFound = true;
        uiResult = !*pMatch->pbFound;
    }
    return uiResult;
}
}   // namespace f4m_1406ccae0

// @f4 0x1406ccb80
// <lambda_75fb3ff499b9f2b1150fad4fec679e3e>::operator()   aiprocess.h:1441
namespace f4m_1406ccb90 {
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
int lambda_75fb3ff4_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406ccb90

// @f4 0x1406ccbb0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_1f523da62d11c61fdae61f6b2b4a7903> >   bstarray.h:712
namespace f4m_1406ccbc0 {
class TESForm;
bool TESPackage_FormMatchesPackageObjectType(TESForm* form, uint32_t id);

struct Entry {
    TESForm* form;
    uint64_t unk08;
};

struct SearchTarget {
    uint64_t unk00;
    TESForm* form;
    uint32_t id;
};

struct FindVisitor {
    __forceinline uint32_t operator()(const Entry& entry) const {
        SearchTarget* current = target;
        if ((current->form && entry.form == current->form) || (!current->form && TESPackage_FormMatchesPackageObjectType(entry.form, current->id))) {
            *found = true;
        }
        return *found == false;
    }

    SearchTarget* target;
    bool* found;
};

struct EntryArray {
    __forceinline Entry* begin() {
        return size == 0 ? 0 : data;
    }
    __forceinline Entry* end() {
        return size == 0 ? 0 : data + size;
    }

    uint32_t BSTArray_ForEach(FindVisitor& visitor);

    Entry* data;
    uint64_t capacity;
    uint32_t size;
};

// Visits every entry until the visitor stops.
uint32_t EntryArray::BSTArray_ForEach(FindVisitor& visitor) {
    uint32_t result = 1;
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it) {
        result = visitor(*it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1406ccbc0

// @f4 0x1406ccc60
// BGSInventoryList::ForEach<<lambda_1f523da62d11c61fdae61f6b2b4a7903> >   bgsinventorylist.h:151
namespace f4m_1406ccc70 {
struct ReadWriteLock
{
    uint64_t lockData;
};

void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock) throw();

// Holds a read lock for the scope.
struct ReadLocker
{
    explicit ReadLocker(ReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLocker()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    ReadWriteLock* lock;
};

struct EntryVisitor;

// Table of entries guarded by a read/write lock.
struct GuardedTable
{
    uint8_t headerData[0x58];
    uint8_t entries[0x20];  // 0x58
    ReadWriteLock lock;     // 0x78

    void BGSInventoryList_ForEach(EntryVisitor* visitor);
};

void BSTArray_ForEach(void* entries, EntryVisitor* visitor) throw();

// Visits the entries while holding the read lock.
void GuardedTable::BGSInventoryList_ForEach(EntryVisitor* visitor)
{
    ReadLocker locker(&lock);
    BSTArray_ForEach(entries, visitor);
}
}   // namespace f4m_1406ccc70

// @f4 0x1406cccb0
// TESContainer::ForEachContainerObject<<lambda_c57f90eec5bb9c94763e2542c000f2fa> >   tescontainer.h:183
namespace f4m_1406cccc0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class TESForm;
enum PACKAGE_OBJECT_TYPE {};

class TESPackage {
public:
    static bool FormMatchesPackageObjectType(TESForm* apForm, PACKAGE_OBJECT_TYPE aeType);
};

struct ContainerObject {
    unsigned int uiCount;
    TESForm* pObj;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;

    template <class T>
    BSContainer::ForEachResult ForEachContainerObject(const T& arFunc);
};

struct PackageObjectData {
    uint64_t pad0;
    TESForm* pForm;
    PACKAGE_OBJECT_TYPE eObjectType;
};

struct InventoryEntryStack {
    uint8_t pad0[0x20];
    unsigned int uiCount;
};

struct InventoryItemEntry {
    TESForm* pObject;
    InventoryEntryStack* pStack;
};

struct EatObjectMatchFunc {
    PackageObjectData* pData;
    bool* pbFound;

    BSContainer::ForEachResult operator()(const InventoryItemEntry& arItem) const {
        if ((pData->pForm && arItem.pObject == pData->pForm) ||
            (!pData->pForm && TESPackage::FormMatchesPackageObjectType(arItem.pObject, pData->eObjectType))) {
            *pbFound = true;
        }
        return *pbFound ? BSContainer::kStop : BSContainer::kContinue;
    }
};

struct EatContainerObjectFunc {
    InventoryItemEntry* pItem;
    const EatObjectMatchFunc* pInnerFunc;

    BSContainer::ForEachResult operator()(ContainerObject* apObj) const {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (apObj) {
            unsigned int uiCount = apObj->uiCount;
            InventoryItemEntry* pEntry = pItem;
            pEntry->pObject = apObj->pObj;
            if (pEntry->pStack) {
                pEntry->pStack->uiCount = (uiCount < 1u) ? 1u : uiCount;
            }
            eResult = (*pInnerFunc)(*pItem);
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x1406cccc0
template <class T>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const T& arFunc) {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::kContinue) {
            i = uiNumContainerObjects;
        }
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<EatContainerObjectFunc>(
    const EatContainerObjectFunc& arFunc);
}   // namespace f4m_1406cccc0

// @f4 0x1406cce10
// AutoRegisterCreator<BGSProcedureEat,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureEat,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406cce20 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142cf3220[];
extern const void* const DAT_142cf3240[];

struct FixedString1406cce20 {
    const char* data;
};

struct FactoryManager1406cce20 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1406cce20* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString1406cce20& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1406cce20 {
    const void* const* vftable;

    AutoRegisterCreator1406cce20* AutoRegisterCreator_ctor(const FixedString1406cce20& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1406cce20* AutoRegisterCreator1406cce20::AutoRegisterCreator_ctor(const FixedString1406cce20& name)
{
    vftable = DAT_142cf3220;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142cf3240;
    return this;
}
}   // namespace f4m_1406cce20

// @f4 0x1406cce60
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEat,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEat,IProcedure>,BSTCreateFa   bstfactory.h:205
namespace f4m_1406cce70 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf3220;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf3220;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406cce70

// @f4 0x1406cceb0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureEatParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureEatParamTypes>
namespace f4m_1406ccec0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureEatParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406ccec0 {
    ParamArray_1406ccec0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1406ccec0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406ccec0 {
    ParamList_1406ccec0() { flag = false; }

    ParamArray_1406ccec0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406ccec0  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406ccec0

// @f4 0x1406ccf10
// BGSProcedureEat::BGSProcedureEat   bgsprocedureeat.h:50
namespace f4m_1406ccf20 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureEat)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureEat : public BGSProcedureBase
{
public:
    BGSProcedureEat();
};

BGSProcedureEat::BGSProcedureEat()
{
}
}   // namespace f4m_1406ccf20

// @f4 0x1406ccfb0
// AutoRegisterCreator<BGSProcedureEat,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406ccfc0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142c49d38[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ProcedureCreator
{
    const void* const* dispatchTable;
};

ProcedureCreator* AutoRegisterCreator_scalar_deleting_destructor(ProcedureCreator* creator, uint32_t deletionFlags)
{
    creator->dispatchTable = DAT_142c49d38;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1406ccfc0

// @f4 0x1406cd000
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEat,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406cd010 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406cd010

// @f4 0x1406cd050
// BGSProcedureTyped<BGSProcedureBase,&kProcedureEatParamTypes>::`scalar deleting destructor'
namespace f4m_1406cd060 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406cd060

// @f4 0x1406cd0b0
// BSTDerivedCreator<BGSProcedureEat,IProcedure>::`scalar deleting destructor'
namespace f4m_1406cd0c0 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureEat, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureEat_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406cd0c0

// @f4 0x1406cd100
// BGSProcedureEat::`scalar deleting destructor'
namespace f4m_1406cd110 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureEat, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureEat
{
public:
	virtual ~BGSProcedureEat() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureEat_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureEat::BGSProcedureEat_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureEat::~BGSProcedureEat();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406cd110

// @f4 0x1406cd200
// BSTDerivedCreator<BGSProcedureEat,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406cd210 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_Destroy(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406cd210
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406cd220
// BGSProcedureEat::GetCanSucceed   bgsprocedureeat.h:54
namespace f4m_1406cd230 {
// src: RTTI .?AVBGSProcedureEat@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureEat {
public:
    virtual uint32_t BGSProcedureEat_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureEat_GetCanSucceed();  // vtable slot 21
};

// Always answers false for this class.
bool BGSProcedureEat::BGSProcedureEat_GetCanSucceed()
{
    return false;
}
}   // namespace f4m_1406cd230

// @f4 0x1406cd230
// AIProcess::GetItemBeingUsed   aiprocess.h:767
namespace f4m_1406cd240 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void* AIProcess_GetItemBeingUsed(Obj* self) { return self->m_value; }
}   // namespace f4m_1406cd240

// @f4 0x1406cd240
// BGSProcedureTyped<BGSProcedureBase,&kProcedureEatParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406cd250 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureEatParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired(const void*, uint32_t index)
{
    return kProcedureEatParamTypes_f[index].type;
}
}   // namespace f4m_1406cd250

// @f4 0x1406cd260
// BGSProcedureTyped<BGSProcedureBase,&kProcedureEatParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406cd270 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureEatParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedureEatParamTypes_f[index].name;
}
}   // namespace f4m_1406cd270

// @f4 0x1406cd280
// BGSProcedureTyped<BGSProcedureBase,&kProcedureEatParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406cd290 {
extern "C" {
    extern void* DAT_14373c8b8[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373c8b8[index];
}
}   // namespace f4m_1406cd290

// @f4 0x1406cd2a0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureEatParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406cd2b0 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_14373c8b8.
// src: reasoned (name unknown)
class Inner_1406cd2b0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406cd2b0 {
    Inner_1406cd2b0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406cd2b0 DAT_14373c8b8[];

struct Object_1406cd2b0 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_1406cd2b0::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_14373c8b8[a_index].object->Unk01();
}
}   // namespace f4m_1406cd2b0

// @f4 0x1406cd2c0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureEatParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406cd2d0 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureEatParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406cd2d0

// @f4 0x1406cd2d0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureEatParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406cd2e0 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName[];

void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406cd2e0

// @f4 0x142a59050
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a59060 {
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
}   // namespace f4m_142a59060

// @f4 0x142a59080
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a59090 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a59090

// @f4 0x142a59090
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a590a0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a590a0

// @f4 0x142a590a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a590b0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a590b0

// @f4 0x142a590b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a590c0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a590c0

// @f4 0x142a590c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a590d0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a590d0

// @f4 0x142a590d0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureActivateParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a590e0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName() {
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a590e0

// @f4 0x142a590f0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a59100 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_2();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_2() {
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName_3);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a59100

// @f4 0x142a59110
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureEatParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a59120 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_3();
extern uint64_t BGSProcedureTyped_ProcedureTypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_3() {
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a59120

// @f4 0x142a59130
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59140 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a59140

// @f4 0x142a59150
// `dynamic initializer for 'BGSTypedItem<BGSProcedureActivateExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59160 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_2();
extern uint64_t BGSTypedItem_TypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_2() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a59160

// @f4 0x142a59170
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59180 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_3();
extern uint64_t BGSTypedItem_TypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_3() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a59180

// @f4 0x142a59190
// `dynamic initializer for 'BGSTypedItem<BGSProcedureEatExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a591a0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_4();
extern uint64_t BGSTypedItem_TypeName_4;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_4() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a591a0

// @f4 0x142a591b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a591c0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_5();
extern uint64_t BGSTypedItem_TypeName_5;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_5() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a591c0

// @f4 0x142a591d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a591e0 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a591e0

// @f4 0x142a591f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59200 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a59200

// @f4 0x142a59210
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59220 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a59220

// @f4 0x142a59230
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59240 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a59240

// @f4 0x142a59250
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59260 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a59260

// @f4 0x142a59270
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59280 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a59280

// @f4 0x142a59290
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a592a0 {
extern unsigned char BGSTypedItem_TypeName_12[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_12();

void init_TypeName_12()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a592a0

// @f4 0x142a592b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a592c0 {
extern unsigned char BGSTypedItem_TypeName_13[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_13();

void init_TypeName_13()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_13);
    atexit_f(destroy_TypeName_13);
}
}   // namespace f4m_142a592c0

// @f4 0x142a592d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a592e0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a592e0

// @f4 0x142a592f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a59300 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a59300

// @f4 0x142a59310
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a59320 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a59320

// @f4 0x142a59320
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a59330 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a59330

// @f4 0x142a59340
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a59350 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a59350

// @f4 0x142a59360
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a59370 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a59370

// @f4 0x142a59380
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a59390 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a59390

// @f4 0x142a593a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a593b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a593b0

// @f4 0x142a593c0
// `dynamic initializer for 'kProcedureEatParamTypes''   bgsprocedureeat.cpp:74
namespace f4m_142a593d0 {
extern const char* DAT_14373c8c8;
extern int DAT_1458cd1c0;
extern int DAT_1458cea88;
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142c4a2e0[];
extern unsigned char DAT_14373c8c0;
extern unsigned char DAT_14373c8d8;
extern void* DAT_14373c8b8;
extern void* DAT_14373c8d0;
extern void* DAT_1458cd1b8;
extern void* DAT_1458cea80;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance();
void QInstanceS_2_destroy_Instance_2();

void* init_kProcedureEatParamTypes()
{
    if ((DAT_1458cea88 & 1) == 0)
    {
        DAT_1458cea88 = DAT_1458cea88 | 1;
        DAT_1458cea80 = DAT_142c4a2e0;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373c8c0 = 0;
    DAT_14373c8b8 = &DAT_1458cea80;
    DAT_14373c8c8 = "CreateFakeFood";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        DAT_1458cd1b8 = DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373c8d8 = 0;
    DAT_14373c8d0 = &DAT_1458cd1b8;
    return &DAT_1458cd1b8;
}
}   // namespace f4m_142a593d0

// @f4 0x142a59460
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a59470 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05184;
extern float DAT_145a05188;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a05184 = fBS2HkScaleSC_f;
	DAT_145a05188 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a59470

// @f4 0x142a59490
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a594a0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05174;
extern float DAT_145a05178;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a05174 = fHk2BSScaleSC;
	DAT_145a05178 = fHk2BSScaleSC;
}
}   // namespace f4m_142a594a0

// @f4 0x142bb9880
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb9890 {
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
void DestroyNiPtrArray_142bb9890() {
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
}   // namespace f4m_142bb9890

// @f4 0x142bb98e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bb98f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bb98f0

// @f4 0x142bb98f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bb9900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bb9900

// @f4 0x142bb9900
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bb9910 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bb9910

// @f4 0x142bb9910
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb9920 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bb9920

// @f4 0x142bb9920
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureActivateParamTypes>::ProcedureTypeName''
namespace f4m_142bb9930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_4() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bb9930

// @f4 0x142bb9930
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bb9940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_5() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bb9940

// @f4 0x142bb9940
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureEatParamTypes>::ProcedureTypeName''
namespace f4m_142bb9950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_6() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bb9950

// @f4 0x142bb9950
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bb9960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_14() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bb9960

// @f4 0x142bb9960
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureActivateExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb9970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_15() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bb9970

// @f4 0x142bb9970
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb9980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_16() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bb9980

// @f4 0x142bb9980
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureEatExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb9990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_17() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bb9990

// @f4 0x142bb9990
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bb99a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_18() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bb99a0

// @f4 0x142bb99a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb99b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bb99b0

// @f4 0x142bb99b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb99c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bb99c0

// @f4 0x142bb99c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb99d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bb99d0

// @f4 0x142bb99d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb99e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bb99e0

// @f4 0x142bb99e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb99f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bb99f0

// @f4 0x142bb99f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb9a00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bb9a00

// @f4 0x142bb9a00
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9a10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bb9a10

// @f4 0x142bb9a10
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9a20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_13;
void BSFixedString_dtor(void *object);

void destroy_TypeName_13() { BSFixedString_dtor(&BGSTypedItem_TypeName_13); }
}   // namespace f4m_142bb9a20

// @f4 0x142bb9a20
// `BGSProcedureEat::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureEat''
namespace f4m_142bb9a30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureEat_f;

void InitSDM_2_destroy_autoRegBGSProcedureEat_2()
{
    autoRegBGSProcedureEat_f = &DAT_142c49d38;
}
}   // namespace f4m_142bb9a30
