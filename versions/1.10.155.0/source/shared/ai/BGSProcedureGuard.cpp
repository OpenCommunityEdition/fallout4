#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1406e1a70
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406e1a80 {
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
}   // namespace f4m_1406e1a80

// @f4 0x1406e1a90
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406e1aa0 {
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
}   // namespace f4m_1406e1aa0

// @f4 0x1406e1ad0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406e1ae0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406e1ae0

// @f4 0x1406e1ae0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406e1af0 {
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
}   // namespace f4m_1406e1af0

// @f4 0x1406e1b30
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406e1b40 {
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
}   // namespace f4m_1406e1b40

// @f4 0x1406e1b80
// BGSProcedureGuard::GetNumParamsExpected   bgsprocedureguard.cpp:101
namespace f4m_1406e1b90 {
// src: RTTI .?AVBGSProcedureGuard@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureGuard {
public:
    virtual uint32_t BGSProcedureGuard_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureGuard_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureGuard::BGSProcedureGuard_GetNumParamsExpected()
{
    return 5;
}
}   // namespace f4m_1406e1b90

// @f4 0x1406e1b90
// BGSProcedureGuard::CreateExecState   bgsprocedureguard.cpp:120
namespace f4m_1406e1ba0 {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class BGSLoadGameBuffer_1406e8500;
class IProcedureTreeExecState_1406e8500;

// BSFixedString::BSFixedString
void BSFixedString_ctor(void* apString) throw();
// BSFixedString::~BSFixedString
void BSFixedString_dtor(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer_1406e8500* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void BGSLoadGameBuffer_LoadStringA(BGSLoadGameBuffer_1406e8500* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void BSCRC32_GenerateCRC(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class BSFixedString_1406e8500
{
public:
    BSFixedString_1406e8500() { BSFixedString_ctor(this); }
    ~BSFixedString_1406e8500() { BSFixedString_dtor(this); }

    const char* m_pData;
};

class IProcedureTreeExecState_1406e8500
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(BGSLoadGameBuffer_1406e8500* apLoadGameBuffer, void* apCustomData) throw();
};

struct IBSTCreator_1406e8500
{
    virtual void Unk00();
    virtual IProcedureTreeExecState_1406e8500* Create() const throw();
};

struct FactoryEntry_1406e8500
{
    BSFixedString_1406e8500 key;
    IBSTCreator_1406e8500* value;
    FactoryEntry_1406e8500* next;
};

class BSTFactoryManager_1406e8500
{
public:
    const FactoryEntry_1406e8500* FindEntry(const BSFixedString_1406e8500& arKey, unsigned int& uiHash) const
    {
        BSCRC32_GenerateCRC(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry_1406e8500* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry_1406e8500* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry_1406e8500* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
BSTFactoryManager_1406e8500& BSTSingletonImplicit_QInstance() throw();

extern BSFixedString_1406e8500 BGSTypedItem_TypeName;

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* BGSProcedureGuard_CreateExecState(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::BGSProcedureGuard_CreateExecState()
{
    unsigned int uiHash;
    IProcedureTreeExecState_1406e8500* pState = 0;
    const FactoryEntry_1406e8500* pEntry = BSTSingletonImplicit_QInstance().FindEntry(BGSTypedItem_TypeName, uiHash);
    if (pEntry)
    {
        IBSTCreator_1406e8500* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace f4m_1406e1ba0

// @f4 0x1406e1c30
// BGSProcedureGuard::InitExecState   bgsprocedureguard.cpp:129
namespace f4m_1406e1c40 {
extern "C" {
void* BGSProcedureBase_AllocateLocation(const void*, void*, uint32_t, void**);
void* BGSProcedureBase_ParameterArray_GetParam(const void*, uint32_t, void*);
void BGSProcessContext_SetNodeFailed(void*);
}

struct WorldLoc {
    void** vtbl;
    WorldLoc* Clone() {
        typedef WorldLoc* (*Fn)(WorldLoc*);
        return ((Fn)vtbl[1])(this);
    }
    float GetRadius() {
        typedef float (*Fn)(WorldLoc*);
        return ((Fn)vtbl[0x50 / 8])(this);
    }
    bool IsValid() {
        typedef bool (*Fn)(WorldLoc*);
        return ((Fn)vtbl[0x98 / 8])(this);
    }
    void SetRadius(float r) {
        typedef void (*Fn)(WorldLoc*, float);
        ((Fn)vtbl[0xb0 / 8])(this, r);
    }
};

struct FloatParam {
    uint8_t pad0[0x10];
    float value;
};

struct ProcData {
    uint64_t pad0;
    WorldLoc* loc8;
    WorldLoc* loc10;
    WorldLoc* loc18;
    WorldLoc* loc20;
};

struct CtxInner {
    uint8_t pad0[0x10];
    void* pkgData;
};

struct ProcessCtx {
    CtxInner* inner;
    ProcData* data;
    void* GetPkg() const { return inner->pkgData; }
};

struct ProcBase {
    uint64_t pad0;
    uint64_t arr8;
};

extern "C" void BGSProcedureGuard_InitExecState(const ProcBase* self, ProcessCtx* ctx) {
    ProcData* data = ctx->data;
    if (data->loc10 && data->loc10->IsValid()) {
        return;
    }

    BGSProcedureBase_AllocateLocation(self, ctx, 0, (void**)&data->loc10);
    if (data->loc10) {
        WorldLoc* loc1 = data->loc10->Clone();
        WorldLoc* loc2 = data->loc10->Clone();
        float r1 = data->loc10->GetRadius();

        FloatParam* fp2 = (FloatParam*)BGSProcedureBase_ParameterArray_GetParam(&self->arr8, 2, ctx->GetPkg());
        if (fp2) {
            r1 = fp2->value;
        }
        FloatParam* fp3 = (FloatParam*)BGSProcedureBase_ParameterArray_GetParam(&self->arr8, 3, ctx->GetPkg());
        float r2 = fp3 ? fp3->value : 0.0f;

        loc1->SetRadius(r1);
        loc2->SetRadius(r2);
        data->loc8 = loc1;
        data->loc18 = loc2;

        BGSProcedureBase_AllocateLocation(self, ctx, 4, (void**)&data->loc20);
        if (!data->loc20) {
            data->loc20 = data->loc10;
        }
    } else {
        BGSProcessContext_SetNodeFailed(ctx);
    }
}
}   // namespace f4m_1406e1c40

// @f4 0x1406e1d90
// BGSProcedureGuard::Process   bgsprocedureguard.cpp:212
namespace f4m_1406e1da0 {
extern "C" int Main_iSceneIsComplex;
extern "C" void BGSProcedureGuard_ProcessHigh(void* self, void* arg);

struct VTable_1406e1da0 {
    uint64_t unk_field_1[9];
    void (*func48)(void*, void*);
    uint64_t unk_field_2[9];
    bool (*func98)(void*);
};

struct Obj_1406e1da0 {
    VTable_1406e1da0* vtable;
};

struct Inner_1406e1da0 {
    uint64_t unk_field_3[2];
    Obj_1406e1da0* obj10;
};

struct Arg_1406e1da0 {
    uint64_t unk_field_4;
    Inner_1406e1da0* inner08;
};

struct ArgVTable_1406e1da0 {
    uint64_t unk_field_5[5];
    uint32_t unk_field_6;
    uint32_t field2c;
};

struct ArgObj_1406e1da0 {
    ArgVTable_1406e1da0* vtable;
};

extern "C" void BGSProcedureGuard_Process(Obj_1406e1da0* self, ArgObj_1406e1da0* arg)
{
    if (Main_iSceneIsComplex != 0) {
        return;
    }

    Arg_1406e1da0* a = reinterpret_cast<Arg_1406e1da0*>(arg);
    Inner_1406e1da0* inner = a->inner08;
    Obj_1406e1da0* obj = inner->obj10;

    bool flag = false;
    if (obj != nullptr) {
        flag = obj->vtable->func98(obj);
    }

    if (!flag) {
        self->vtable->func48(self, arg);
        obj = inner->obj10;
        if (obj == nullptr) {
            return;
        }
        if (!obj->vtable->func98(obj)) {
            return;
        }
    }

    if (arg->vtable->field2c > 1) {
        return;
    }

    BGSProcedureGuard_ProcessHigh(self, arg);
}
}   // namespace f4m_1406e1da0

// @f4 0x1406e1e20
// BGSProcedureGuard::CheckGuardWarnTargets   bgsprocedureguard.cpp:182
namespace f4m_1406e1e30 {
class Checkable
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
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual bool unknown098();
};

struct Node
{
    uint8_t unknown000[0x10];
    Checkable* unknown010;
};

struct Source
{
    uint8_t unknown000[8];
    Node* unknown008;
};

class Object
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
    virtual void unknown048(Source* source);
};

bool BGSProcedureGuardExecState_CheckGuardWarnTargets(Node* node, Source* source, void* data);

bool BGSProcedureGuard_CheckGuardWarnTargets(Object* object, Source* source, void* data)
{
    Node* node = source->unknown008;
    Checkable* checkable = node->unknown010;
    if (!checkable || !checkable->unknown098())
        object->unknown048(source);
    return BGSProcedureGuardExecState_CheckGuardWarnTargets(node, source, data);
}
}   // namespace f4m_1406e1e30

// @f4 0x1406e1e90
// BGSProcedureGuard::InitSDM   bgsprocedureguard.cpp:108
namespace f4m_1406e1ea0 {
class BGSProcedureGuard; // src: RTTI
class IProcedure;        // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_2( BSFixedString* outStr, const char* text );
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
    BSFixedString_op_assign( this, BSFixedString_ctor_2( &temp, text ) );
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
typedef BSTDerivedCreator<BGSProcedureGuard, IProcedure>        ProcedureGuardCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_2();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureGuard_f;
extern "C" uint32_t      DAT_145a054a8;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureGuard();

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

void RegisterProcedureGuardFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "Guard" );

    if ( ( DAT_145a054a8 & 1 ) == 0 )
    {
        DAT_145a054a8 |= 1;
        void* self = new ( &autoRegBGSProcedureGuard_f )
            AutoRegisterFactory<ProcedureGuardCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_2()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureGuard_f ) AutoRegisterCreator<BGSProcedureGuard, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureGuard );
    }
}
}   // namespace f4m_1406e1ea0

// @f4 0x1406e1fc0
// BGSProcedureGuard::ProcessHigh   bgsprocedureguard.cpp:255
namespace f4m_1406e1fd0 {
void* BGSProcedureBase_ParameterArray_GetParam(void** object, int index, void* value);
void BGSProcedureGuardExecState_ProcessHigh(void* object, void* source);

struct Node
{
    uint8_t unknown000[0x10];
    void* unknown010;
    uint8_t unknown018[0x10];
    void* unknown028;
};

void BGSProcedureGuard_ProcessHigh(void** object, Node** source)
{
    Node* first = *source;
    Node* second = source[1];
    void* value = first->unknown010;
    void* result = BGSProcedureBase_ParameterArray_GetParam(object + 1, 1, value);
    if (result != nullptr)
        result = ((Node*)result)->unknown010;
    second->unknown028 = result;
    BGSProcedureGuardExecState_ProcessHigh(second, source);
}
}   // namespace f4m_1406e1fd0

// @f4 0x1406e2020
// BGSProcedureGuardArea::GetNumParamsExpected   bgsprocedureguard.cpp:283
namespace f4m_1406e2030 {
// src: RTTI .?AVBGSProcedureGuardArea@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureGuardArea {
public:
    virtual uint32_t BGSProcedureGuardArea_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureGuardArea_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureGuardArea::BGSProcedureGuardArea_GetNumParamsExpected()
{
    return 5;
}
}   // namespace f4m_1406e2030

// @f4 0x1406e2030
// BGSProcedureGuardArea::CreateExecState   bgsprocedureguard.cpp:337
namespace f4m_1406e2040 {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class BGSLoadGameBuffer_1406e8500;
class IProcedureTreeExecState_1406e8500;

// BSFixedString::BSFixedString
void BSFixedString_ctor(void* apString) throw();
// BSFixedString::~BSFixedString
void BSFixedString_dtor(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer_1406e8500* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void BGSLoadGameBuffer_LoadStringA(BGSLoadGameBuffer_1406e8500* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void BSCRC32_GenerateCRC(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class BSFixedString_1406e8500
{
public:
    BSFixedString_1406e8500() { BSFixedString_ctor(this); }
    ~BSFixedString_1406e8500() { BSFixedString_dtor(this); }

    const char* m_pData;
};

class IProcedureTreeExecState_1406e8500
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(BGSLoadGameBuffer_1406e8500* apLoadGameBuffer, void* apCustomData) throw();
};

struct IBSTCreator_1406e8500
{
    virtual void Unk00();
    virtual IProcedureTreeExecState_1406e8500* Create() const throw();
};

struct FactoryEntry_1406e8500
{
    BSFixedString_1406e8500 key;
    IBSTCreator_1406e8500* value;
    FactoryEntry_1406e8500* next;
};

class BSTFactoryManager_1406e8500
{
public:
    const FactoryEntry_1406e8500* FindEntry(const BSFixedString_1406e8500& arKey, unsigned int& uiHash) const
    {
        BSCRC32_GenerateCRC(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry_1406e8500* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry_1406e8500* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry_1406e8500* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
BSTFactoryManager_1406e8500& BSTSingletonImplicit_QInstance() throw();

extern BSFixedString_1406e8500 BGSTypedItem_TypeName;

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* BGSProcedureGuardArea_CreateExecState(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::BGSProcedureGuardArea_CreateExecState()
{
    unsigned int uiHash;
    IProcedureTreeExecState_1406e8500* pState = 0;
    const FactoryEntry_1406e8500* pEntry = BSTSingletonImplicit_QInstance().FindEntry(BGSTypedItem_TypeName, uiHash);
    if (pEntry)
    {
        IBSTCreator_1406e8500* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace f4m_1406e2040

// @f4 0x1406e20d0
// BGSProcedureGuardArea::InitExecState   bgsprocedureguard.cpp:302
namespace f4m_1406e20e0 {
extern "C" void BGSProcedureBase_AllocateLocation(void* self, void* a, uint32_t index, void* out);

struct Cls_1406e20e0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

struct Arg_1406e20e0 {
    uint8_t unk00[8];
    Cls_1406e20e0* unk08;
};

extern "C" void BGSProcedureGuardArea_InitExecState(void* self, Arg_1406e20e0* arg)
{
    Cls_1406e20e0* s = arg->unk08;
    void* p = s->unk10;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        bool r = reinterpret_cast<bool(*)(void*)>(vtbl[0x13])(p);
        if (r) {
            return;
        }
    }
    BGSProcedureBase_AllocateLocation(self, arg, 0, &s->unk10);
    BGSProcedureBase_AllocateLocation(self, arg, 2, &s->unk08);
    BGSProcedureBase_AllocateLocation(self, arg, 3, &s->unk18);
    BGSProcedureBase_AllocateLocation(self, arg, 4, &s->unk20);
    if (s->unk20 == nullptr) {
        s->unk20 = s->unk10;
    }
}
}   // namespace f4m_1406e20e0

// @f4 0x1406e2180
// BGSProcedureGuardArea::Process   bgsprocedureguard.cpp:377
namespace f4m_1406e2190 {
extern "C" int Main_iSceneIsComplex;
extern "C" void BGSProcedureGuardArea_ProcessHigh(void* self, void* arg);

struct VTable_1406e1da0 {
    uint64_t unk_field_1[9];
    void (*func48)(void*, void*);
    uint64_t unk_field_2[9];
    bool (*func98)(void*);
};

struct Obj_1406e1da0 {
    VTable_1406e1da0* vtable;
};

struct Inner_1406e1da0 {
    uint64_t unk_field_3[2];
    Obj_1406e1da0* obj10;
};

struct Arg_1406e1da0 {
    uint64_t unk_field_4;
    Inner_1406e1da0* inner08;
};

struct ArgVTable_1406e1da0 {
    uint64_t unk_field_5[5];
    uint32_t unk_field_6;
    uint32_t field2c;
};

struct ArgObj_1406e1da0 {
    ArgVTable_1406e1da0* vtable;
};

extern "C" void BGSProcedureGuardArea_Process(Obj_1406e1da0* self, ArgObj_1406e1da0* arg)
{
    if (Main_iSceneIsComplex != 0) {
        return;
    }

    Arg_1406e1da0* a = reinterpret_cast<Arg_1406e1da0*>(arg);
    Inner_1406e1da0* inner = a->inner08;
    Obj_1406e1da0* obj = inner->obj10;

    bool flag = false;
    if (obj != nullptr) {
        flag = obj->vtable->func98(obj);
    }

    if (!flag) {
        self->vtable->func48(self, arg);
        obj = inner->obj10;
        if (obj == nullptr) {
            return;
        }
        if (!obj->vtable->func98(obj)) {
            return;
        }
    }

    if (arg->vtable->field2c > 1) {
        return;
    }

    BGSProcedureGuardArea_ProcessHigh(self, arg);
}
}   // namespace f4m_1406e2190

// @f4 0x1406e2210
// BGSProcedureGuardArea::CheckGuardWarnTargets   bgsprocedureguard.cpp:348
namespace f4m_1406e2220 {
class Checkable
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
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual bool unknown098();
};

struct Node
{
    uint8_t unknown000[0x10];
    Checkable* unknown010;
};

struct Source
{
    uint8_t unknown000[8];
    Node* unknown008;
};

class Object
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
    virtual void unknown048(Source* source);
};

bool BGSProcedureGuardExecState_CheckGuardWarnTargets(Node* node, Source* source, void* data);

bool BGSProcedureGuardArea_CheckGuardWarnTargets(Object* object, Source* source, void* data)
{
    Node* node = source->unknown008;
    Checkable* checkable = node->unknown010;
    if (!checkable || !checkable->unknown098())
        object->unknown048(source);
    return BGSProcedureGuardExecState_CheckGuardWarnTargets(node, source, data);
}
}   // namespace f4m_1406e2220

// @f4 0x1406e2280
// BGSProcedureGuardArea::InitSDM   bgsprocedureguard.cpp:290
namespace f4m_1406e2290 {
class BGSProcedureGuardArea; // src: RTTI
class IProcedure;            // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_2( BSFixedString* outStr, const char* text );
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
    BSFixedString_op_assign( this, BSFixedString_ctor_2( &temp, text ) );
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
typedef BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>    ProcedureGuardAreaCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_2();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_2;
extern "C" uint64_t      autoRegBGSProcedureGuardArea_f;
extern "C" uint32_t      DAT_145a054b8;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureGuardArea();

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

void RegisterProcedureGuardAreaFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_2.Assign( "GuardArea" );

    if ( ( DAT_145a054b8 & 1 ) == 0 )
    {
        DAT_145a054b8 |= 1;
        void* self = new ( &autoRegBGSProcedureGuardArea_f )
            AutoRegisterFactory<ProcedureGuardAreaCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_2()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName_2.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_2, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureGuardArea_f ) AutoRegisterCreator<BGSProcedureGuardArea, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureGuardArea );
    }
}
}   // namespace f4m_1406e2290

// @f4 0x1406e23b0
// BGSProcedureGuardArea::ProcessHigh   bgsprocedureguard.cpp:420
namespace f4m_1406e23c0 {
void* BGSProcedureBase_ParameterArray_GetParam(void** object, int index, void* value);
void BGSProcedureGuardExecState_ProcessHigh(void* object, void* source);

struct Node
{
    uint8_t unknown000[0x10];
    void* unknown010;
    uint8_t unknown018[0x10];
    void* unknown028;
};

void BGSProcedureGuardArea_ProcessHigh(void** object, Node** source)
{
    Node* first = *source;
    Node* second = source[1];
    void* value = first->unknown010;
    void* result = BGSProcedureBase_ParameterArray_GetParam(object + 1, 1, value);
    if (result != nullptr)
        result = ((Node*)result)->unknown010;
    second->unknown028 = result;
    BGSProcedureGuardExecState_ProcessHigh(second, source);
}
}   // namespace f4m_1406e23c0

// @f4 0x1406e2410
// BGSProcedureGuardExecState::BGSProcedureGuardExecState   bgsprocedureguard.cpp:657
namespace f4m_1406e2420 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
};
extern void* DAT_142cf5b38[];

Object* BGSProcedureGuardExecState_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142cf5b38;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_1406e2420

// @f4 0x1406e2750
// BGSProcedureGuardExecState::~BGSProcedureGuardExecState   bgsprocedureguard.cpp:662
namespace f4m_1406e2760 {
extern void* DAT_142cf5b38[];
extern void* DAT_142c49808[];
void BGSProcedureGuardExecState_RecycleChildren(void* apThis);

void BGSProcedureGuardExecState_dtor(void** apThis)
{
	*apThis = DAT_142cf5b38;
	BGSProcedureGuardExecState_RecycleChildren(apThis);
	*apThis = DAT_142c49808;
}
}   // namespace f4m_1406e2760

// @f4 0x1406e2780
// BGSProcedureGuardExecState::RecycleChildren   bgsprocedureguard.cpp:672
namespace f4m_1406e2790 {
class Watched
{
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
	virtual const uint64_t& GetKey();  // B8
};

class Handler
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void OnRemoved(Watched* a_object);  // 10
};

struct Owner_140004370;

Owner_140004370* BSTSingletonImplicit_QInstance_3();
void* ScatterTableFindValue_140004370(Owner_140004370* a_owner, const uint64_t& a_key);

inline void NotifyRemoved(Watched* a_object)
{
	if (a_object) {
		Handler* handler = static_cast<Handler*>(ScatterTableFindValue_140004370(BSTSingletonImplicit_QInstance_3(), a_object->GetKey()));
		if (handler)
			handler->OnRemoved(a_object);
	}
}

class WatchPair
{
public:
	void BGSProcedureGuardExecState_RecycleChildren();

	uint8_t  unk00[0x10];
	Watched* first;   // 10
	uint64_t unk18;   // 18
	Watched* second;  // 20
};

void WatchPair::BGSProcedureGuardExecState_RecycleChildren()
{
	bool different = first != second;
	NotifyRemoved(first);
	if (different)
		NotifyRemoved(second);
	first = 0;
	second = 0;
}
}   // namespace f4m_1406e2790

// @f4 0x1406e2840
// BGSProcedureGuardExecState::CleanUp   bgsprocedureguard.cpp:634
namespace f4m_1406e2850 {
struct FUN_1406e2850_Process;
void AIProcess_SetHostileGuard(FUN_1406e2850_Process* process, void* argument);

struct FUN_1406e2850_Actor
{
    uint8_t                 unk000[0x300];
    FUN_1406e2850_Process* process; // 0x300
};

// Reasoned: a visitor: runs AIProcess_SetHostileGuard on the actor's process (the visitor itself is not used).
struct FUN_1406e2850_Visitor
{
    void BGSProcedureGuardExecState_CleanUp(FUN_1406e2850_Actor* const* actor);
};

void FUN_1406e2850_Visitor::BGSProcedureGuardExecState_CleanUp(FUN_1406e2850_Actor* const* actor)
{
    if (FUN_1406e2850_Process* p = (*actor)->process)
        AIProcess_SetHostileGuard(p, NULL);
}
}   // namespace f4m_1406e2850

// @f4 0x1406e2860
// BGSProcedureGuardExecState::SaveGame   bgsprocedureguard.cpp:561
namespace f4m_1406e2870 {
class BSFixedString;
class CustomActorPackageData;
class PackageTarget;
struct BGSSaveGameBuffer;
class IAIWorldLocation;

void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* aBuffer, const char* aString, unsigned int aUnusedMetaData);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* aBuffer, unsigned int aMinSize);
const char* BSFixedString_QString(const BSFixedString* aString);

struct BGSSaveLoadBuffer
{
    char* pBuffer;   // 00
};

struct BGSSaveGameBuffer
{
    void** __vftable;              // 00
    BGSSaveLoadBuffer Buffer;      // 08
    unsigned int iBufferSize;      // 10
    unsigned int iBufferPosition;  // 14

    template <class T>
    void SaveSimpleData(T aData, unsigned int& rPosition)
    {
        rPosition = iBufferPosition + 1;
        if (rPosition > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, rPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = rPosition;
    }

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aUnusedMetaData, unsigned int& rPosition)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData, rPosition);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aUnusedMetaData);
    }

    void SaveDataEndian(const void*, unsigned int, unsigned int, unsigned int);
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

struct IAIWorldLocation_vtbl
{
    void* reservedSlots[23];
    const BSFixedString* (*QType)(const IAIWorldLocation* apThis);
    void (*SaveGame)(const IAIWorldLocation* apThis, BGSSaveFormBuffer* apBuffer);
};

class IAIWorldLocation
{
public:
    IAIWorldLocation_vtbl* __vftable;   // 00
};

namespace IAIWorldLocationSaveLoadUtils
{
    void SaveGame(BGSSaveFormBuffer* apBuffer, const IAIWorldLocation* apLocation);
}

class BGSProcedureGuardExecState
{
public:
    // src: PC_PDB_2019 0x1406e2870 - SaveGame, virtual function slot 6 (RTTI).
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apPackageData);

    const IAIWorldLocation* pWarnOnlyArea;           // 08
    const IAIWorldLocation* pWarnAndAttackArea;      // 10
    const IAIWorldLocation* pAttackImmediatelyArea;  // 18
    const IAIWorldLocation* pWarnFromLoc;            // 20
    PackageTarget* pSuspiciousOf;                    // 28
};

void BGSProcedureGuardExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bhasGuardedArea = pWarnAndAttackArea != nullptr;
    bool bhasWarnFromLocation = pWarnFromLoc != nullptr && pWarnFromLoc != pWarnAndAttackArea;

    unsigned int uiPosition;
    apSaveGameBuffer->SaveData(&bhasGuardedArea, 1, 0, uiPosition);
    apSaveGameBuffer->SaveData(&bhasWarnFromLocation, 1, 0, uiPosition);

    if (bhasGuardedArea)
    {
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(pWarnAndAttackArea->__vftable->QType(pWarnAndAttackArea)), 0);
        pWarnAndAttackArea->__vftable->SaveGame(pWarnAndAttackArea, apSaveGameBuffer);
    }
    if (bhasWarnFromLocation)
    {
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(pWarnFromLoc->__vftable->QType(pWarnFromLoc)), 0);
        pWarnFromLoc->__vftable->SaveGame(pWarnFromLoc, apSaveGameBuffer);
    }

    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pWarnOnlyArea);
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pAttackImmediatelyArea);
}
}   // namespace f4m_1406e2870

// @f4 0x1406e2980
// BGSProcedureGuardExecState::LoadGame   bgsprocedureguard.cpp:584
namespace f4m_1406e2990 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void BSFixedString_ctor();       // constructor (empty string)
    void BSFixedString_dtor();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void BGSLoadGameBuffer_LoadStringA(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class CustomActorPackageData;

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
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

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    void reset()
    {
        T* pointer = m_pointer;
        if (pointer) {
            m_pointer = 0;
            if (_InterlockedDecrement(&pointer->m_refCount) == 0)
                delete pointer;
        }
    }

    T* m_pointer;
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

// src: symbol map (IAIWorldLocationSaveLoadUtils::LoadGame)
namespace IAIWorldLocationSaveLoadUtils
{
    void LoadGame(BGSLoadFormBuffer* buffer, const IAIWorldLocation*& location);
}

class PackageTarget;

// src: PC_PDB_2019 (BGSProcedureGuardExecState)
class BGSProcedureGuardExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pWarnOnlyArea;                  // 08
    const IAIWorldLocation* pWarnAndAttackArea;             // 10
    const IAIWorldLocation* pAttackImmediatelyArea;         // 18
    const IAIWorldLocation* pWarnFromLoc;                   // 20
    PackageTarget* pSuspiciousOf;                           // 28
};

// src: PC_PDB_2019 0x1406e2990
void BGSProcedureGuardExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasWarnFromLocation = false;
    bool bhasGuardedArea;
    apLoadGameBuffer->LoadDataEndian(&bhasGuardedArea, sizeof(bhasGuardedArea), sizeof(bhasGuardedArea));
    apLoadGameBuffer->LoadDataEndian(&bhasWarnFromLocation, sizeof(bhasWarnFromLocation), sizeof(bhasWarnFromLocation));
    if (bhasGuardedArea) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pWarnAndAttackArea = location;
        string.BSFixedString_dtor();
    }
    if (bhasWarnFromLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pWarnFromLoc = location;
        string.BSFixedString_dtor();
    } else {
        pWarnFromLoc = pWarnAndAttackArea;
    }
    IAIWorldLocationSaveLoadUtils::LoadGame(apLoadGameBuffer, pWarnOnlyArea);
    IAIWorldLocationSaveLoadUtils::LoadGame(apLoadGameBuffer, pAttackImmediatelyArea);
}
}   // namespace f4m_1406e2990

// @f4 0x1406e2b90
// BGSProcedureGuardExecState::InitLoadGame   bgsprocedureguard.cpp:617
namespace f4m_1406e2ba0 {
struct Object;
class Type1_10;
class Type2_20;
class Type3_8;
class Type4_18;

struct Object
{
	char pad00[0x8];
	Type3_8* p8;
	Type1_10* p10;
	Type4_18* p18;
	Type2_20* p20;
};

class Type1_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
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
};

class Type2_20
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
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
	virtual void V26(unsigned __int64);
};

class Type3_8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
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
	virtual void V26(unsigned __int64);
};

class Type4_18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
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
	virtual void V26(unsigned __int64);
};



void BGSProcedureGuardExecState_InitLoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	v0->V26();
	}
	Type2_20* v1 = apThis->p20;
	if (v1)
	{
	v1->V26(auiArg1);
	}
	Type3_8* v2 = apThis->p8;
	if (v2)
	{
	v2->V26(auiArg1);
	}
	Type4_18* v3 = apThis->p18;
	if (v3)
	{
	v3->V26(auiArg1);
	}
}
}   // namespace f4m_1406e2ba0

// @f4 0x1406e2c10
// BGSProcedureGuardExecState::CheckGuardWarnTargets   bgsprocedureguard.cpp:453
#pragma push_macro("BGSListForm_1406e2c20")
#pragma push_macro("BGSProcedureGuardExecState_1406e2c20")
#pragma push_macro("BSHandleRefObject_1406e2c20")
#pragma push_macro("IAIWorldLocation_1406e2c20")
#pragma push_macro("SmartPtr_14000ac90_1406e2c20")
namespace f4m_1406e2c20 {
// addr: 0x1406e2c20
// src: Fallout BGSProcedureGuardExecState::CheckGuardWarnTargets (PC_PDB_2019 0x1406e2c20)

#define BSHandleRefObject_1406e2c20 BSHandleRefObject
#define SmartPtr_14000ac90_1406e2c20 SmartPtr_14000ac90
#define IAIWorldLocation_1406e2c20 IAIWorldLocation
#define BGSListForm_1406e2c20 BGSListForm
#define BGSProcedureGuardExecState_1406e2c20 BGSProcedureGuardExecState

class TESForm;
class BGSProcessContext;

class BSHandleRefObject_1406e2c20
{
public:
    virtual ~BSHandleRefObject_1406e2c20();
    volatile long uiRefCountAndHandle;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }
    virtual void DeleteThis();
};

class TESObjectREFR_1406e2c20
{
public:
    uint8_t pad00[0x20];
    BSHandleRefObject_1406e2c20 kHandleRef;
    uint8_t pad30[0xe0 - 0x30];
    TESForm* pBaseForm;
};

struct SmartPtr_14000ac90_1406e2c20
{
    TESObjectREFR_1406e2c20* pPtr;
};

bool ResolveHandle_14000ac90(const uint32_t* apHandle, SmartPtr_14000ac90_1406e2c20& arPtr);

struct ObjectRefHandle_1406e2c20
{
    uint32_t uiHandle;
    ObjectRefHandle_1406e2c20() : uiHandle(0) {}
    const uint32_t* GetPtr() const { return &uiHandle; }
};

class IAIWorldLocation_1406e2c20
{
public:
    virtual ~IAIWorldLocation_1406e2c20();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void V28();
    virtual void V30();
    virtual void V38();
    virtual TESForm* GetForm() const;
    virtual void V48();
    virtual void V50();
    virtual void V58();
    virtual void V60();
    virtual void V68();
    virtual void V70();
    virtual void V78();
    virtual void V80();
    virtual void V88();
    virtual ObjectRefHandle_1406e2c20 GetRefHandle() const;
};

inline SmartPtr_14000ac90_1406e2c20 GetSmartPointer_1406e2c20(const ObjectRefHandle_1406e2c20& arHandle)
{
    SmartPtr_14000ac90_1406e2c20 spResult;
    spResult.pPtr = 0;
    ResolveHandle_14000ac90(arHandle.GetPtr(), spResult);
    return spResult;
}

class BGSListForm_1406e2c20
{
public:
    int GetItemIndex(const TESForm* apForm) const;
};

class PackageTarget;

class BGSProcedureGuardExecState_1406e2c20
{
public:
    virtual ~BGSProcedureGuardExecState_1406e2c20();
    const IAIWorldLocation_1406e2c20* pWarnOnlyArea;
    const IAIWorldLocation_1406e2c20* pWarnAndAttackArea;
    const IAIWorldLocation_1406e2c20* pAttackImmediatelyArea;
    const IAIWorldLocation_1406e2c20* pWarnFromLoc;
    PackageTarget* pSuspiciousOf;

    bool CheckGuardWarnTargets(BGSProcessContext& arContext, BGSListForm_1406e2c20& arFormList) const;
};

bool BGSProcedureGuardExecState_1406e2c20::CheckGuardWarnTargets(BGSProcessContext& arContext, BGSListForm_1406e2c20& arFormList) const
{
    bool bResult = false;
    const IAIWorldLocation_1406e2c20* pArea = pWarnAndAttackArea;
    if (pArea)
    {
        SmartPtr_14000ac90_1406e2c20 spguardedRef = GetSmartPointer_1406e2c20(pArea->GetRefHandle());
        if (spguardedRef.pPtr)
        {
            bResult = arFormList.GetItemIndex((TESForm*)spguardedRef.pPtr) >= 0 || arFormList.GetItemIndex(spguardedRef.pPtr->pBaseForm) >= 0;
            spguardedRef.pPtr->kHandleRef.DecRefCount();
        }
        else
            bResult = arFormList.GetItemIndex(pArea->GetForm()) >= 0;
    }
    return bResult;
}
}   // namespace f4m_1406e2c20
#pragma pop_macro("BGSListForm_1406e2c20")
#pragma pop_macro("BGSProcedureGuardExecState_1406e2c20")
#pragma pop_macro("BSHandleRefObject_1406e2c20")
#pragma pop_macro("IAIWorldLocation_1406e2c20")
#pragma pop_macro("SmartPtr_14000ac90_1406e2c20")

// @f4 0x1406e2d10
// <lambda_3841c9683ac1b4842bfcabe4cde39fd2>::operator()   aiprocess.h:1380
namespace f4m_1406e2d20 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_3841c968_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406e2d20

// @f4 0x1406e2d40
// <lambda_bdcc92db2f7ef9075c6e4e9e6a938a28>::operator()   aiprocess.h:1395
namespace f4m_1406e2d50 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_bdcc92db_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406e2d50

// @f4 0x1406e2d60
// UnitTestBGSProcedureGuard   bgsprocedureguard.cpp:686
namespace f4m_1406e2d70 {
struct BSFixedString_1406e2d70 {
    const char* data;
};

struct _Obj_1406e2d70 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406e2d70 {
    void** vtbl;
    _Obj_1406e2d70* GetObj() {
        typedef _Obj_1406e2d70* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406e2d70 {
    const char* key;
    _Val_1406e2d70* val;
    _Entry_1406e2d70* next;
};

extern "C" {
    extern BSFixedString_1406e2d70 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406e2d70 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406e2d70* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406e2d70* entries;

    _Entry_1406e2d70* Find(uint32_t h, const BSFixedString_1406e2d70& key) {
        _Entry_1406e2d70* res = 0;
        if (entries) {
            _Entry_1406e2d70* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406e2d70* BSTSingletonImplicit_QInstance_2();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406e2d70() {
    _Table_1406e2d70* tbl = BSTSingletonImplicit_QInstance_2();
    const BSFixedString_1406e2d70& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_1406e2d70* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406e2d70* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406e2d70

// @f4 0x1406e2e20
// <lambda_d71aeccbce7e1420ebe8d633da3c3c2f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406e2e30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_d71aeccb_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e2e30

// @f4 0x1406e2ea0
// <lambda_fc7fab7dc94cc3eb675da04eec2c9747>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406e2eb0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_fc7fab7d_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e2eb0

// @f4 0x1406e2f90
// <lambda_853cd0406aca749759651086eb3586ae>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406e2fa0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_853cd040_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406e2fa0

// @f4 0x1406e2fb0
// <lambda_853cd0406aca749759651086eb3586ae>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406e2fc0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_853cd040(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406e2fc0

// @f4 0x1406e3000
// <lambda_d5628ab9cd54cabf4ebc0bbcbc444780>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406e3010 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1406e3010 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1406e3010 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1406e3010* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1406e3010* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_d5628ab9_op_call(void* context, Entry1406e3010** item)
{
    EntryManager1406e3010* manager = DAT_1438ccfd0;
    Entry1406e3010* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1406e3010

// @f4 0x1406e3050
// <lambda_d5628ab9cd54cabf4ebc0bbcbc444780>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406e3060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d5628ab9(ManagedObject* const& object)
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
}   // namespace f4m_1406e3060

// @f4 0x1406e30d0
// <lambda_d9ca0027be697f1a5a0ee10e0e6362a7>::operator()   aiprocess.h:1441
namespace f4m_1406e30e0 {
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
int lambda_d9ca0027_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e30e0

// @f4 0x1406e3110
// <lambda_bee513c8d72994d3342b260acb0ec712>::operator()   aiprocess.h:1453
namespace f4m_1406e3120 {
void BSTArray_Add_2(void* apArg1);

int lambda_bee513c8_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406e3120

// @f4 0x1406e3180
// <lambda_94075058165cbb4df8a74a1fbeeacfbc>::operator()   aiprocess.h:1441
namespace f4m_1406e3190 {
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
int lambda_94075058_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e3190

// @f4 0x1406e31b0
// BSTArray<BSTTuple<unsigned int,NiPointer<ActorKnowledge> >,BSTArrayHeapAllocator>::ForEach<<lambda_5beed36be6137792ac28760258406804> >   bstarray.h:700
namespace f4m_1406e31c0 {
struct Element
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    uint8_t unknown008[0x8];
};

class Visitor
{
public:
    uint32_t GuardUtils_FindActorToWarn_op_call(uint32_t value, uint8_t* data);
};

struct Context
{
    Visitor* visitor;
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach(Context* context);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach(Context* context)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        uint32_t value = element->unknown000;
        result = context->visitor->GuardUtils_FindActorToWarn_op_call(value, element->unknown008);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1406e31c0

// @f4 0x1406e3230
// AIProcess::ForEachActorKnowledge<GuardUtils::FindActorToWarn>   aiprocess.h:1724
namespace f4m_1406e3240 {
enum ForEachResult_1406e93f0
{
    kStop_1406e93f0 = 0,
    kContinue_1406e93f0 = 1
};

class BSReadWriteLock_1406e93f0
{
public:
    void BSReadWriteLock_LockForRead() throw();   // LockForRead
    void BSReadWriteLock_UnlockRead() throw();   // UnlockRead
};

class BSAutoReadLock_1406e93f0
{
public:
    BSAutoReadLock_1406e93f0(BSReadWriteLock_1406e93f0* apLock) : pLock(apLock) { pLock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock_1406e93f0() { if (pLock) pLock->BSReadWriteLock_UnlockRead(); }
    BSReadWriteLock_1406e93f0* pLock;
};

class Actor_1406e93f0;
class ActorKnowledge_1406e93f0;

struct KnowledgePtr_1406e93f0
{
    ActorKnowledge_1406e93f0* m_pObject;
};

struct FindActorToWarn_1406e93f0
{
    Actor_1406e93f0* pActor;
    Actor_1406e93f0* pActorToWarn;
    bool bNeedToRepeat;
    ForEachResult_1406e93f0 GuardUtils_FindActorToWarn_op_call(unsigned int aeHandle, const KnowledgePtr_1406e93f0& aspKnowledge) throw();   // operator()
};

struct KnowledgeEntry_1406e93f0
{
    unsigned int uiHandle;
    KnowledgePtr_1406e93f0 spKnowledge;
};

struct KnowledgeIter_1406e93f0
{
    KnowledgeEntry_1406e93f0* p;
    KnowledgeIter_1406e93f0(KnowledgeEntry_1406e93f0* ap) : p(ap) {}
    bool operator!=(const KnowledgeIter_1406e93f0& o) const { return p != o.p; }
    void operator++() { ++p; }
    KnowledgeEntry_1406e93f0* operator->() const { return p; }
};

struct KnowledgeArray_1406e93f0
{
    KnowledgeEntry_1406e93f0* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;

    KnowledgeIter_1406e93f0 begin() { return KnowledgeIter_1406e93f0(size == 0 ? 0 : data); }
    KnowledgeIter_1406e93f0 end() { return KnowledgeIter_1406e93f0(size == 0 ? 0 : data + size); }
};

class AIProcess_1406e93f0;

BSReadWriteLock_1406e93f0* AIProcess_QKnowledgeLock() throw();
KnowledgeArray_1406e93f0* AIProcess_QKnowledgeArray(AIProcess_1406e93f0* apProcess) throw();

class AIProcess_1406e93f0
{
public:
    void AIProcess_ForEachActorKnowledge(FindActorToWarn_1406e93f0& arFunctor);   // ForEachActorKnowledge<LockUtils::FindActorToWarn>

    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;
};

// addr: 0x1406e93f0
// src: reasoned from PC_PDB_2019 0x1406e93f0 (AIProcess::ForEachActorKnowledge<LockUtils::FindActorToWarn>)
void AIProcess_1406e93f0::AIProcess_ForEachActorKnowledge(FindActorToWarn_1406e93f0& arFunctor)
{
    if (pHigh)
    {
        BSAutoReadLock_1406e93f0 lock(AIProcess_QKnowledgeLock());
        KnowledgeArray_1406e93f0* pKnowledge = AIProcess_QKnowledgeArray(this);
        KnowledgeIter_1406e93f0 it = pKnowledge->begin();
        KnowledgeIter_1406e93f0 last = pKnowledge->end();
        for (; it != last; ++it)
        {
            if (arFunctor.GuardUtils_FindActorToWarn_op_call(it->uiHandle, it->spKnowledge) != kContinue_1406e93f0)
                break;
        }
    }
}
}   // namespace f4m_1406e3240

// @f4 0x1406e32d0
// BGSProcedureBase::GetParam<BGSPackageDataTargetSelector,PackageTarget *>   bgsprocedure.h:192
namespace f4m_1406e32e0 {
struct Obj
{
    uint8_t m_auGap00[0x10];
    void*   m_pField10;
};

struct A2
{
    Obj* m_pObj;
};

extern "C" void* BGSProcedureBase_ParameterArray_GetParam(void* c, uint32_t index, void* fallback, void* a4);

void* BGSProcedureBase_GetParam(void* a1, A2* a2, uint32_t a3, void* a4)
{
    void* fb = a2->m_pObj->m_pField10;
    void* r = BGSProcedureBase_ParameterArray_GetParam((char*)a1 + 8, a3, fb, a4);
    if (r)
        return *(void**)((char*)r + 0x10);
    return a4;
}
}   // namespace f4m_1406e32e0

// @f4 0x1406e3310
// AutoRegisterCreator<BGSProcedureGuard,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureGuard,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406e3320 {
class BGSProcedureGuard;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureGuard, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureGuard, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureGuard, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406e3320

// @f4 0x1406e3360
// AutoRegisterCreator<BGSProcedureGuardArea,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureGuardArea,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406e3370 {
class BGSProcedureGuardArea;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureGuardArea, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureGuardArea, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureGuardArea, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406e3370

// @f4 0x1406e33b0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard,IProcedure>,BSTCrea   bstfactory.h:205
namespace f4m_1406e33c0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf5c18;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_2(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf5c18;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_2(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406e33c0

// @f4 0x1406e3400
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea,IProcedure>   bstfactory.h:205
namespace f4m_1406e3410 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf5c88;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_2(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_2(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf5c88;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_2(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406e3410

// @f4 0x1406e3450
// BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardAreaParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardAreaParamTypes>
namespace f4m_1406e3460 {
struct ProcedureCondition;
struct ConditionArrayStorage
{
    ProcedureCondition* entries;
    uint32_t capacity;
    uint32_t count;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureGuardAreaParamTypes[];

ConditionArrayStorage* BSTArrayHeapAllocator_ctor(ConditionArrayStorage* storage);
uint32_t* BSTArrayBase_ctor(uint32_t* count);

struct ConditionArray
{
    ConditionArrayStorage storage;
    uint32_t count;
};

struct ProcedureConditions
{
    ConditionArray array;
    bool active;

    ProcedureConditions()
    {
        BSTArrayHeapAllocator_ctor(&array.storage);
        BSTArrayBase_ctor(&array.count);
        active = false;
    }
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : procedureFlags(0), parent(0) {}

    virtual void Execute();

    ProcedureConditions conditions;
    uint32_t procedureFlags;
    BGSProcedureBase* parent;
};

template<class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped : public Base
{
public:
    BGSProcedureTyped() {}
    BGSProcedureTyped* BGSProcedureTyped_ctor();
};

template<>
BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>*
BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::BGSProcedureTyped_ctor()
{
    this->BGSProcedureTyped::BGSProcedureTyped();
    return this;
}
}   // namespace f4m_1406e3460

// @f4 0x1406e34a0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardParamTypes>
namespace f4m_1406e34b0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureGuardParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406e34b0 {
    ParamArray_1406e34b0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1406e34b0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406e34b0 {
    ParamList_1406e34b0() { flag = false; }

    ParamArray_1406e34b0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406e34b0  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406e34b0

// @f4 0x1406e3520
// BGSProcedureGuard::BGSProcedureGuard   bgsprocedureguard.h:53
namespace f4m_1406e3530 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureGuard)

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
class BGSProcedureGuard : public BGSProcedureBase
{
public:
    BGSProcedureGuard();
};

BGSProcedureGuard::BGSProcedureGuard()
{
}
}   // namespace f4m_1406e3530

// @f4 0x1406e3570
// BGSProcedureGuardArea::BGSProcedureGuardArea   bgsprocedureguard.h:81
namespace f4m_1406e3580 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureGuardArea)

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
class BGSProcedureGuardArea : public BGSProcedureBase
{
public:
    BGSProcedureGuardArea();
};

BGSProcedureGuardArea::BGSProcedureGuardArea()
{
}
}   // namespace f4m_1406e3580

// @f4 0x1406e3670
// AutoRegisterCreator<BGSProcedureGuard,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e3680 {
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
//   AutoRegisterCreator<BGSProcedureGuard, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureGuard_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e3680

// @f4 0x1406e36c0
// AutoRegisterCreator<BGSProcedureGuardArea,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e36d0 {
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
void* AutoRegisterCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406e36d0

// @f4 0x1406e3710
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e3720 {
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
}   // namespace f4m_1406e3720

// @f4 0x1406e3760
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e3770 {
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
void* AutoRegisterFactory_scalar_deleting_destructor_2(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406e3770

// @f4 0x1406e37b0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardAreaParamTypes>::`scalar deleting destructor'
namespace f4m_1406e37c0 {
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
}   // namespace f4m_1406e37c0

// @f4 0x1406e3810
// BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardParamTypes>::`scalar deleting destructor'
namespace f4m_1406e3820 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_1406e3820

// @f4 0x1406e3870
// BGSTypedItem<BGSProcedureGuardExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406e3880 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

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
}   // namespace f4m_1406e3880

// @f4 0x1406e38c0
// BSTDerivedCreator<BGSProcedureGuard,IProcedure>::`scalar deleting destructor'
namespace f4m_1406e38d0 {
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
//   BSTDerivedCreator<BGSProcedureGuard, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureGuard_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e38d0

// @f4 0x1406e3910
// BSTDerivedCreator<BGSProcedureGuardArea,IProcedure>::`scalar deleting destructor'
namespace f4m_1406e3920 {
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
//   BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureGuardArea_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e3920

// @f4 0x1406e3960
// BGSProcedureGuard::`scalar deleting destructor'
namespace f4m_1406e3970 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureGuard, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureGuard
{
public:
	virtual ~BGSProcedureGuard() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureGuard_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureGuard::BGSProcedureGuard_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureGuard::~BGSProcedureGuard();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e3970

// @f4 0x1406e39c0
// BGSProcedureGuardArea::`scalar deleting destructor'
namespace f4m_1406e39d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureGuardArea, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureGuardArea
{
public:
	virtual ~BGSProcedureGuardArea() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureGuardArea_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureGuardArea::BGSProcedureGuardArea_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureGuardArea::~BGSProcedureGuardArea();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e39d0

// @f4 0x1406e3a20
// BGSProcedureGuardExecState::`scalar deleting destructor'
namespace f4m_1406e3a30 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142cf5b38[];
    extern char DAT_142c49808[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void BGSProcedureGuardExecState_RecycleChildren(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct BGSProcedureGuardExecState_scalar_deleting_destructor {
    void* vptr;

    BGSProcedureGuardExecState_scalar_deleting_destructor(int flag);
};

BGSProcedureGuardExecState_scalar_deleting_destructor::BGSProcedureGuardExecState_scalar_deleting_destructor(int flag)
{
    vptr = DAT_142cf5b38;
    BGSProcedureGuardExecState_RecycleChildren(this);
    vptr = DAT_142c49808;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1406e3a30

// @f4 0x1406e3bd0
// BSTDerivedCreator<BGSProcedureGuard,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e3be0 {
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
}   // namespace f4m_1406e3be0
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e3bf0
// BSTDerivedCreator<BGSProcedureGuardArea,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e3c00 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_Destroy_2(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406e3c00
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e3c10
// BGSProcedureGuard::GetMentalOnly   bgsprocedureguard.h:62
namespace f4m_1406e3c20 {
// src: RTTI .?AVBGSProcedureGuard@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureGuard {
public:
    virtual uint32_t BGSProcedureGuard_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureGuard_GetMentalOnly();  // vtable slot 32
};

// Always answers true for this class.
bool BGSProcedureGuard::BGSProcedureGuard_GetMentalOnly()
{
    return true;
}
}   // namespace f4m_1406e3c20

// @f4 0x1406e3c20
// BGSProcedureGuardArea::GetMentalOnly   bgsprocedureguard.h:90
namespace f4m_1406e3c30 {
// src: RTTI .?AVBGSProcedureGuardArea@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureGuardArea {
public:
    virtual uint32_t BGSProcedureGuardArea_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureGuardArea_GetMentalOnly();  // vtable slot 32
};

// Always answers true for this class.
bool BGSProcedureGuardArea::BGSProcedureGuardArea_GetMentalOnly()
{
    return true;
}
}   // namespace f4m_1406e3c30

// @f4 0x1406e3c30
// BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardAreaParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406e3c40 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureGuardAreaParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired(const void*, uint32_t index)
{
    return kProcedureGuardAreaParamTypes_f[index].type;
}
}   // namespace f4m_1406e3c40

// @f4 0x1406e3c50
// BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406e3c60 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureGuardParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired_2(const void*, uint32_t index)
{
    return kProcedureGuardParamTypes_f[index].type;
}
}   // namespace f4m_1406e3c60

// @f4 0x1406e3c70
// GuardUtils::FindActorToWarn::QActorToWarn   bgsaiguardutils.h:76
namespace f4m_1406e3c80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* GuardUtils_FindActorToWarn_QActorToWarn(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1406e3c80

// @f4 0x1406e3c80
// BGSProcedureGuardExecState::QAttackImmediatelyArea   bgsprocedureguard.h:129
namespace f4m_1406e3c90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BGSProcedureGuardExecState_QAttackImmediatelyArea(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1406e3c90

// @f4 0x1406e3c90
// BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardAreaParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406e3ca0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureGuardAreaParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedureGuardAreaParamTypes_f[index].name;
}
}   // namespace f4m_1406e3ca0

// @f4 0x1406e3cb0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406e3cc0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureGuardParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName_2(const void*, uint32_t index)
{
    return kProcedureGuardParamTypes_f[index].name;
}
}   // namespace f4m_1406e3cc0

// @f4 0x1406e3cd0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardAreaParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406e3ce0 {
extern "C" {
    extern void* DAT_14373e698[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373e698[index];
}
}   // namespace f4m_1406e3ce0

// @f4 0x1406e3cf0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406e3d00 {
extern "C" {
    extern void* DAT_14373e618[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_2(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373e618[index];
}
}   // namespace f4m_1406e3d00

// @f4 0x1406e3d10
// BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardAreaParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406e3d20 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_14373e698.
// src: reasoned (name unknown)
class Inner_1406e3d20 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406e3d20 {
    Inner_1406e3d20* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406e3d20 DAT_14373e698[];

struct Object_1406e3d20 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_1406e3d20::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_14373e698[a_index].object->Unk01();
}
}   // namespace f4m_1406e3d20

// @f4 0x1406e3d30
// BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406e3d40 {
// BGSProcedureTyped_QExpectedParamTypeName_2: calls virtual function 1 of the object in entry a_index of the table DAT_14373e618.
// src: reasoned (name unknown)
class Inner_1406e3d40 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406e3d40 {
    Inner_1406e3d40* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406e3d40 DAT_14373e618[];

struct Object_1406e3d40 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_2(uint32_t a_index);
};

void Object_1406e3d40::BGSProcedureTyped_QExpectedParamTypeName_2(uint32_t a_index)
{
    DAT_14373e618[a_index].object->Unk01();
}
}   // namespace f4m_1406e3d40

// @f4 0x1406e3d50
// BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardAreaParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406e3d60 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_2;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureGuardAreaParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_2;
}
}   // namespace f4m_1406e3d60

// @f4 0x1406e3d60
// BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406e3d70 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureGuardParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType_2() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::BGSProcedureTyped_QType_2() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406e3d70

// @f4 0x1406e3d70
// BGSTypedItem<BGSProcedureGuardExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406e3d80 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName;

class BGSProcedureGuardExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureGuardExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureGuardExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName;
}
}   // namespace f4m_1406e3d80

// @f4 0x1406e3d80
// BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardAreaParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406e3d90 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];

void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_2;
}
}   // namespace f4m_1406e3d90

// @f4 0x1406e3d90
// BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406e3da0 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName[];

void* BGSProcedureTyped_QTypeS_2()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406e3da0

// @f4 0x1406e3da0
// BGSProcedureGuardExecState::QWarnAndAttackArea   bgsprocedureguard.h:128
namespace f4m_1406e3db0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BGSProcedureGuardExecState_QWarnAndAttackArea(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1406e3db0

// @f4 0x1406e3db0
// BGSProcedureGuardExecState::QWarnOnlyArea   bgsprocedureguard.h:127
namespace f4m_1406e3dc0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BGSProcedureGuardExecState_QWarnOnlyArea(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1406e3dc0

// @f4 0x142a5c030
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a5c040 {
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
}   // namespace f4m_142a5c040

// @f4 0x142a5c060
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a5c070 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a5c070

// @f4 0x142a5c070
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a5c080 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a5c080

// @f4 0x142a5c080
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a5c090 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a5c090

// @f4 0x142a5c090
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a5c0a0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a5c0a0

// @f4 0x142a5c0a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a5c0b0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a5c0b0

// @f4 0x142a5c0b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a5c0c0 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a5c0c0

// @f4 0x142a5c0c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a5c0d0 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a5c0d0

// @f4 0x142a5c0d0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5c0e0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_3[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_3);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a5c0e0

// @f4 0x142a5c0f0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardAreaParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5c100 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a5c100

// @f4 0x142a5c110
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5c120 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_3();

void init_ProcedureTypeName_3()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a5c120

// @f4 0x142a5c130
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c140 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a5c140

// @f4 0x142a5c150
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c160 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a5c160

// @f4 0x142a5c170
// `dynamic initializer for 'BGSTypedItem<BGSProcedureGuardExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c180 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a5c180

// @f4 0x142a5c190
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c1a0 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a5c1a0

// @f4 0x142a5c1b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c1c0 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a5c1c0

// @f4 0x142a5c1d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c1e0 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a5c1e0

// @f4 0x142a5c1f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c200 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a5c200

// @f4 0x142a5c210
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c220 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a5c220

// @f4 0x142a5c230
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c240 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a5c240

// @f4 0x142a5c250
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c260 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a5c260

// @f4 0x142a5c270
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c280 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a5c280

// @f4 0x142a5c290
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c2a0 {
extern unsigned char BGSTypedItem_TypeName_12[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_12();

void init_TypeName_12()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a5c2a0

// @f4 0x142a5c2b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a5c2c0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

// Scales the stored value by the shared factor.
void init_DEG_15()
{
    DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a5c2c0

// @f4 0x142a5c2d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a5c2e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a5c2e0

// @f4 0x142a5c2f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a5c300 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a5c300

// @f4 0x142a5c300
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a5c310 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a5c310

// @f4 0x142a5c320
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a5c330 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a5c330

// @f4 0x142a5c340
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a5c350 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a5c350

// @f4 0x142a5c360
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a5c370 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a5c370

// @f4 0x142a5c380
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a5c390 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a5c390

// @f4 0x142a5c3a0
// `dynamic initializer for 'kProcedureGuardAreaParamTypes''   bgsprocedureguard.cpp:91
namespace f4m_142a5c3b0 {
extern const char* DAT_14373e6a8;
extern const char* DAT_14373e6c0;
extern const char* DAT_14373e6d8;
extern const char* DAT_14373e6f0;
extern int DAT_1458cea88;
extern int DAT_145a05138;
extern unsigned char DAT_142c4a2e0[];
extern unsigned char DAT_142cf2de8[];
extern unsigned char DAT_14373e6a0;
extern unsigned char DAT_14373e6b8;
extern unsigned char DAT_14373e6d0;
extern unsigned char DAT_14373e6e8;
extern unsigned char DAT_14373e700;
extern void* DAT_14373e698;
extern void* DAT_14373e6b0;
extern void* DAT_14373e6c8;
extern void* DAT_14373e6e0;
extern void* DAT_14373e6f8;
extern void* DAT_1458cea80;
extern void* DAT_145a05130;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance();
void QInstanceS_2_destroy_Instance_2();

void init_kProcedureGuardAreaParamTypes()
{
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05130 = DAT_142cf2de8;
        DAT_145a05138 = DAT_145a05138 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373e6a0 = 1;
    DAT_14373e6a8 = "SuspiciousOf";
    DAT_14373e698 = &DAT_145a05130;
    if ((DAT_1458cea88 & 1) == 0)
    {
        DAT_1458cea88 = DAT_1458cea88 | 1;
        DAT_1458cea80 = DAT_142c4a2e0;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373e6b8 = 0;
    DAT_14373e6b0 = &DAT_1458cea80;
    DAT_14373e6c0 = "WarnOnlyArea";
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05130 = DAT_142cf2de8;
        DAT_145a05138 = DAT_145a05138 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373e6c8 = &DAT_145a05130;
    DAT_14373e6d0 = 0;
    DAT_14373e6d8 = "ImmediateAttackArea";
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05130 = DAT_142cf2de8;
        DAT_145a05138 = DAT_145a05138 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373e6e0 = &DAT_145a05130;
    DAT_14373e6e8 = 0;
    DAT_14373e6f0 = "WarnFromLoc";
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05130 = DAT_142cf2de8;
        DAT_145a05138 = DAT_145a05138 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373e6f8 = &DAT_145a05130;
    DAT_14373e700 = 0;
}
}   // namespace f4m_142a5c3b0

// @f4 0x142a5c520
// `dynamic initializer for 'kProcedureGuardParamTypes''   bgsprocedureguard.cpp:79
namespace f4m_142a5c530 {
extern const char* DAT_14373e628;
extern const char* DAT_14373e640;
extern const char* DAT_14373e658;
extern const char* DAT_14373e670;
extern int DAT_1458cd1d0;
extern int DAT_1458cea88;
extern int DAT_145a05138;
extern unsigned char DAT_142c49cf0[];
extern unsigned char DAT_142c4a2e0[];
extern unsigned char DAT_142cf2de8[];
extern unsigned char DAT_14373e620;
extern unsigned char DAT_14373e638;
extern unsigned char DAT_14373e650;
extern unsigned char DAT_14373e668;
extern unsigned char DAT_14373e680;
extern void* DAT_14373e618;
extern void* DAT_14373e630;
extern void* DAT_14373e648;
extern void* DAT_14373e660;
extern void* DAT_14373e678;
extern void* DAT_1458cd1c8;
extern void* DAT_1458cea80;
extern void* DAT_145a05130;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance_3();
void QInstanceS_2_destroy_Instance();
void QInstanceS_2_destroy_Instance_2();

void init_kProcedureGuardParamTypes()
{
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05138 |= 1;
        DAT_145a05130 = DAT_142cf2de8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373e620 = 1;
    DAT_14373e628 = "SuspiciousOf";
    DAT_14373e618 = &DAT_145a05130;
    if ((DAT_1458cea88 & 1) == 0)
    {
        DAT_1458cea88 = DAT_1458cea88 | 1;
        DAT_1458cea80 = DAT_142c4a2e0;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373e638 = 0;
    DAT_14373e630 = &DAT_1458cea80;
    DAT_14373e640 = "WarnOnlyRadius";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    DAT_14373e650 = 0;
    DAT_14373e648 = &DAT_1458cd1c8;
    DAT_14373e658 = "ImmediateAttackRadius";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    DAT_14373e660 = &DAT_1458cd1c8;
    DAT_14373e668 = 0;
    DAT_14373e670 = "WarnFromLoc";
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05138 |= 1;
        DAT_145a05130 = DAT_142cf2de8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373e678 = &DAT_145a05130;
    DAT_14373e680 = 0;
}
}   // namespace f4m_142a5c530

// @f4 0x142a5c6b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a5c6c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05494;
extern float DAT_145a05498;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a05494 = fBS2HkScaleSC_f;
	DAT_145a05498 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a5c6c0

// @f4 0x142a5c6e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a5c6f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05484;
extern float DAT_145a05488;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a05484 = fHk2BSScaleSC;
	DAT_145a05488 = fHk2BSScaleSC;
}
}   // namespace f4m_142a5c6f0

// @f4 0x142bba7c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bba7d0 {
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
}   // namespace f4m_142bba7d0

// @f4 0x142bba820
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bba830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bba830

// @f4 0x142bba830
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bba840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bba840

// @f4 0x142bba840
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bba850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bba850

// @f4 0x142bba850
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bba860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bba860

// @f4 0x142bba860
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bba870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bba870

// @f4 0x142bba870
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bba880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bba880

// @f4 0x142bba880
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bba890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bba890

// @f4 0x142bba890
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardAreaParamTypes>::ProcedureTypeName''
namespace f4m_142bba8a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bba8a0

// @f4 0x142bba8a0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardParamTypes>::ProcedureTypeName''
namespace f4m_142bba8b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bba8b0

// @f4 0x142bba8b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bba8c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bba8c0

// @f4 0x142bba8c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bba8d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bba8d0

// @f4 0x142bba8d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureGuardExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bba8e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bba8e0

// @f4 0x142bba8e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bba8f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bba8f0

// @f4 0x142bba8f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bba900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bba900

// @f4 0x142bba900
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bba910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bba910

// @f4 0x142bba910
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bba920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bba920

// @f4 0x142bba920
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bba930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bba930

// @f4 0x142bba930
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bba940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bba940

// @f4 0x142bba940
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bba950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bba950

// @f4 0x142bba950
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bba960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bba960

// @f4 0x142bba960
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bba970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bba970

// @f4 0x142bba970
// `BGSProcedureGuard::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureGuard''
namespace f4m_142bba980 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureGuard_f;

void InitSDM_2_destroy_autoRegBGSProcedureGuard_2()
{
    autoRegBGSProcedureGuard_f = &DAT_142c49d38;
}
}   // namespace f4m_142bba980

// @f4 0x142bba980
// `BGSProcedureGuardArea::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureGuardArea''
namespace f4m_142bba990 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureGuardArea_f;

void InitSDM_2_destroy_autoRegBGSProcedureGuardArea_2()
{
    autoRegBGSProcedureGuardArea_f = &DAT_142c49d38;
}
}   // namespace f4m_142bba990
