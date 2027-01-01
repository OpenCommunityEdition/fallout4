#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"

// @f4 0x140714c00
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140714c10 {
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
}   // namespace f4m_140714c10

// @f4 0x140714c20
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140714c30 {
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
}   // namespace f4m_140714c30

// @f4 0x140714c60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140714c70 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140714c70

// @f4 0x140714c70
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140714c80 {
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
}   // namespace f4m_140714c80

// @f4 0x140714cc0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140714cd0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140714cd0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140714cd0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140714cd0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140714cd0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140714cd0** item)
{
    EntryManager140714cd0* manager = DAT_1458cd0a0;
    Entry140714cd0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140714cd0

// @f4 0x140714d10
// BGSProcedureWander::GetNumParamsExpected   bgsprocedurewander.cpp:75
namespace f4m_140714d20 {
// src: RTTI .?AVBGSProcedureWander@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureWander {
public:
    virtual uint32_t BGSProcedureWander_GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 4 for this class.
uint32_t BGSProcedureWander::BGSProcedureWander_GetNumParamsExpected()
{
    return 4;
}
}   // namespace f4m_140714d20

// @f4 0x140714d20
// BGSProcedureWander::Process   bgsprocedurewander.cpp:153
namespace f4m_140714d30 {
struct Holder_140714d30;

struct Source_140714d30
{
	virtual void unk00() = 0;
	virtual void unk08() = 0;
	virtual void unk10() = 0;
	virtual void unk18() = 0;
	virtual void unk20() = 0;
	virtual void unk28() = 0;
	virtual void unk30() = 0;
	virtual void unk38() = 0;
	virtual void unk40() = 0;
	virtual void unk48(Holder_140714d30* holder) = 0;
	void* context;                      
};

struct Checker_140714d30
{
	virtual void unk00() = 0;
	virtual void unk08() = 0;
	virtual void unk10() = 0;
	virtual void unk18() = 0;
	virtual void unk20() = 0;
	virtual void unk28() = 0;
	virtual void unk30() = 0;
	virtual void unk38() = 0;
	virtual void unk40() = 0;
	virtual void unk48() = 0;
	virtual void unk50() = 0;
	virtual void unk58() = 0;
	virtual void unk60() = 0;
	virtual void unk68() = 0;
	virtual void unk70() = 0;
	virtual void unk78() = 0;
	virtual void unk80() = 0;
	virtual void unk88() = 0;
	virtual void unk90() = 0;
	virtual bool unk98() = 0;
};

struct Sub_140714d30
{
	uint64_t unk00;                     
	Checker_140714d30* checker;         
};

struct Inner_140714d30
{
	uint64_t* object;                   
	uint64_t unk08;                     
	void* unk10;                        
	uint64_t unk18;                     
	uint64_t unk20;                     
	uint32_t unk28;                     
	uint32_t unk2c;                     
};

struct Holder_140714d30
{
	Inner_140714d30* inner;             
	Sub_140714d30* sub;                 
};

struct Result_140714d30
{
	uint64_t unk00;                     
	uint8_t flags;                      
};

Result_140714d30* BGSProcedureBase_ParameterArray_GetParam(void* context, int mode, void* extra);
void BGSProcedureWanderExecState_ProcessLow(Sub_140714d30* sub, Holder_140714d30* holder, uint8_t bit);
void BGSProcedureWanderExecState_ProcessHigh(Sub_140714d30* sub, Holder_140714d30* holder, uint8_t bit);

void BGSProcedureWander_Process(Source_140714d30* source, Holder_140714d30* holder)
{
	Inner_140714d30* inner = holder->inner;
	Sub_140714d30* sub = holder->sub;
	void* extra = inner->unk10;

	Result_140714d30* result = BGSProcedureBase_ParameterArray_GetParam(&source->context, 2, extra);
	uint8_t bit;
	if (result != 0)
		bit = (uint8_t)(result->flags >> 1) & 1;
	else
		bit = 0;

	Checker_140714d30* checker = sub->checker;
	if (checker == 0 || !checker->unk98())
	{
		source->unk48(holder);
		checker = sub->checker;
		if (checker == 0 || !checker->unk98())
			return;
	}

	Inner_140714d30* current = holder->inner;
	if (current->object[96] == 0)
		return;

	uint32_t state = current->unk2c;
	if (state != 0)
	{
		--state;
		if (state <= 2)
			BGSProcedureWanderExecState_ProcessLow(sub, holder, bit);
	}
	else
	{
		BGSProcedureWanderExecState_ProcessHigh(sub, holder, bit);
	}
}
}   // namespace f4m_140714d30

// @f4 0x140714e00
// BGSProcedureWander::InitActorLocation   bgsprocedurewander.cpp:124
namespace f4m_140714e10 {
struct Node {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual bool IsValid();
};

struct Link {
    uint64_t unk00;
    Node* node;
};

struct Request {
    uint64_t unk00;
    Link* link;
};

struct Handler {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Reject(Request* request);
};

void BGSVisitProceduresInitActorLocation_SetInitialLocation(void* target, Node* node);

void BGSProcedureWander_InitActorLocation(Handler* self, Request* request, void* target)
{
    Link* link = request->link;
    if (!(link->node && link->node->IsValid()))
        self->Reject(request);
    if (link->node && link->node->IsValid())
        BGSVisitProceduresInitActorLocation_SetInitialLocation(target, link->node);
}
}   // namespace f4m_140714e10

// @f4 0x140714e80
// BGSProcedureWander::InitExecState   bgsprocedurewander.cpp:96
namespace f4m_140714e90 {
// addr: 0x140714e90
// src: public symbol name, PC_PDB_2019 0x140714e90
// BGSProcedureWander::InitExecState(arContext)

struct Location_140714e90
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual bool IsValid();
};

struct ExecState_140714e90
{
    void* m_00;
    Location_140714e90* m_location;
    char m_gap10[4];
    float m_wanderDistance;
    char m_gap18[0x10];
    unsigned char m_flag;
};

struct Owner_140714e90
{
    void* m_00;
    void* m_08;
    void* m_package;
};

struct Context_140714e90
{
    Owner_140714e90* m_owner;
    ExecState_140714e90* m_state;
};

extern "C" void* BGSProcedureBase_ParameterArray_GetParam(void* array, unsigned int index, void* data);
extern "C" float DAT_14371acb8;

struct DataBool_140714e90
{
    void* m_vtbl;
    unsigned char m_flags;
};

struct DataFloat_140714e90
{
    char m_gap00[0x10];
    float m_value;
};

inline unsigned char GetBoolData_140714e90(DataBool_140714e90* data)
{
    if (!data)
        return 0;
    unsigned char bits = data->m_flags;
    bits = (unsigned char)(bits >> 1);
    return (unsigned char)(bits & 1);
}

inline void* GetPackageData_140714e90(void* array, unsigned int index, void* package)
{
    return BGSProcedureBase_ParameterArray_GetParam(array, index, package);
}

struct Procedure_140714e90
{
    void* m_vtbl;
    char m_data[0x30];

    void BGSProcedureWander_InitExecState(Context_140714e90* arContext);
};

extern "C" void* BGSProcedureBase_AllocateLocation(Procedure_140714e90* self, Context_140714e90* context, unsigned int index, Location_140714e90** location);

void Procedure_140714e90::BGSProcedureWander_InitExecState(Context_140714e90* arContext)
{
    ExecState_140714e90* state = arContext->m_state;
    if (!state->m_location || !state->m_location->IsValid())
    {
        BGSProcedureBase_AllocateLocation(this, arContext, 0, &state->m_location);
        state->m_flag = GetBoolData_140714e90((DataBool_140714e90*)GetPackageData_140714e90(m_data, 1, arContext->m_owner->m_package));
    }
    float fallback = DAT_14371acb8;
    DataFloat_140714e90* dist = (DataFloat_140714e90*)GetPackageData_140714e90(m_data, 3, arContext->m_owner->m_package);
    state->m_wanderDistance = dist ? dist->m_value : fallback;
}
}   // namespace f4m_140714e90

// @f4 0x140714f50
// BGSProcedureWander::InitSDM   bgsprocedurewander.cpp:82
namespace f4m_140714f60 {
class BGSProcedureWander; // src: RTTI
class IProcedure;         // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureWander, IProcedure>       ProcedureWanderCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureWander_f;
extern "C" uint32_t      DAT_145a05b48;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureWander();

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

void RegisterProcedureWanderFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "Wander" );

    if ( ( DAT_145a05b48 & 1 ) == 0 )
    {
        DAT_145a05b48 |= 1;
        void* self = new ( &autoRegBGSProcedureWander_f )
            AutoRegisterFactory<ProcedureWanderCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureWander_f ) AutoRegisterCreator<BGSProcedureWander, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureWander );
    }
}
}   // namespace f4m_140714f60

// @f4 0x140715080
// BGSProcedureWanderExecState::BGSProcedureWanderExecState   bgsprocedurewander.cpp:510
namespace f4m_140715090 {
// src: PC_PDB_2019 0x140715090 (class layouts from the same build)
class IAIWorldLocation;
class PathingRequest;
struct BSTSmartPointerIntrusiveRefCount {};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

struct AITimeStamp
{
    float fTime;
    AITimeStamp() : fTime(-3.402823466e+38f) {}
};

template <class T, class RefCount>
struct BSTSmartPointer
{
    T* pObject;
    BSTSmartPointer() : pObject(0) {}
};

class BGSProcedureWanderExecState : public BGSTypedItem<BGSProcedureWanderExecState, IProcedureTreeExecState>
{
public:
    BGSProcedureWanderExecState();

    const IAIWorldLocation* pLocation;   // 08
    AITimeStamp fDelayTimer;             // 10
    float fMinDist;                      // 14
    int FramesWaitedForSuccess;          // 18
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;   // 20
    bool bPreferredOnly;                 // 28
};

BGSProcedureWanderExecState::BGSProcedureWanderExecState()
    : pLocation(0), fMinDist(0.0f), FramesWaitedForSuccess(0), bPreferredOnly(false)
{
}
}   // namespace f4m_140715090

// @f4 0x1407150b0
// BGSProcedureWanderExecState::SetTimeRemaining   bgsprocedurewander.cpp:540
namespace f4m_1407150c0 {
extern float AITimer_fTimer;

struct Gauge {
    uint8_t pad0[0x10];
    float value;

    void BGSProcedureWanderExecState_SetTimeRemaining(float delta);
};

void Gauge::BGSProcedureWanderExecState_SetTimeRemaining(float delta)
{
    if (value - AITimer_fTimer > 0.0f) {
        value = AITimer_fTimer + delta;
    }
}
}   // namespace f4m_1407150c0

// @f4 0x1407150e0
// BGSProcedureWanderExecState::Process   bgsprocedurewander.cpp:185
namespace f4m_1407150f0 {
uint64_t BGSProcedureWanderExecState_ProcessHigh(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BGSProcedureWanderExecState_ProcessLow(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BGSProcedureWanderExecState_Process(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x300);
    if (!(value3 == 0)) {
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value1 + 0x2c);
        if (!(value4 == 0)) {
            if (!((value4 - 1) > 2)) {
                return BGSProcedureWanderExecState_ProcessLow(arg1, arg2, arg3, value1);
            }
            return static_cast<uint64_t>((value4 - 1));
        }
        return BGSProcedureWanderExecState_ProcessHigh(arg1, arg2, arg3, value1);
    }
    return value2;
}
}   // namespace f4m_1407150f0

// @f4 0x140715120
// BGSProcedureWanderExecState::~BGSProcedureWanderExecState   bgsprocedurewander.cpp:515
namespace f4m_140715130 {
struct RefObj_140715130 {
    virtual void* Destroy(uint32_t flags) throw();
    volatile long refCount;
    int pad;
};

struct IProcedureTreeExecState {
    virtual ~IProcedureTreeExecState() throw() {}
};

struct BGSProcedureWanderExecState : IProcedureTreeExecState {
    char pad[0x18];
    RefObj_140715130* ref;

    void BGSProcedureWanderExecState_RecycleChildren() throw();
    virtual ~BGSProcedureWanderExecState() throw();
};

BGSProcedureWanderExecState::~BGSProcedureWanderExecState() throw() {
    BGSProcedureWanderExecState_RecycleChildren();
    RefObj_140715130* r = ref;
    if (r && _InterlockedDecrement((long*)&r->refCount) == 0)
        r->Destroy(1);
}
}   // namespace f4m_140715130

// @f4 0x140715170
// BGSProcedureWanderExecState::RecycleChildren   bgsprocedurewander.cpp:550
namespace f4m_140715180 {
extern "C" void* BSTSingletonImplicit_QInstance_2();
extern "C" void* BSTFactoryManager_GetFactory(void* a, void* b);
extern "C" long _InterlockedDecrement(volatile long* p);

// A reference-counted engine object: vtable at +0, ref count at +8.  src: RTTI
struct BSIntrusiveRefCounted {
    virtual ~BSIntrusiveRefCounted() {}
    long refCount;
};

// The wander procedure held by the exec state.  src: RTTI
struct BGSProcedure {
    virtual void unk00() = 0;
    virtual void unk01() = 0;
    virtual void unk02() = 0;
    virtual void unk03() = 0;
    virtual void unk04() = 0;
    virtual void unk05() = 0;
    virtual void unk06() = 0;
    virtual void unk07() = 0;
    virtual void unk08() = 0;
    virtual void unk09() = 0;
    virtual void unk0a() = 0;
    virtual void unk0b() = 0;
    virtual void unk0c() = 0;
    virtual void unk0d() = 0;
    virtual void unk0e() = 0;
    virtual void unk0f() = 0;
    virtual void unk10() = 0;
    virtual void unk11() = 0;
    virtual void unk12() = 0;
    virtual void unk13() = 0;
    virtual void unk14() = 0;
    virtual void unk15() = 0;
    virtual void unk16() = 0;
    virtual void* getTarget() = 0;   // +0xb8
};

// The target resolved for the procedure.  src: RTTI
struct BGSTargetHandle {
    virtual void unk00() = 0;
    virtual void unk01() = 0;
    virtual void setTarget(void* p) = 0;   // +0x10
};

// BGSProcedureWanderExecState, virtual function slot 2.  src: RTTI
struct BGSProcedureWanderExecState {
    virtual void unkSlot0() = 0;
    virtual void unkSlot1() = 0;
    void clear();

    BGSProcedure* volatile m_pProcedure;   // +0x08
    uint64_t m_unk10;              // +0x10
    uint64_t m_unk18;              // +0x18
    BSIntrusiveRefCounted* volatile m_pRef; // +0x20
};

// clear: reasoned name from the body (drops the procedure and releases the held reference).  src: RTTI
void BGSProcedureWanderExecState::clear() {
    BGSProcedure* p = m_pProcedure;
    if (p) {
        void* a = p->getTarget();
        void* b = BSTSingletonImplicit_QInstance_2();
        void* c = BSTFactoryManager_GetFactory(b, a);
        if (c) {
            ((BGSTargetHandle*)c)->setTarget(p);
        }
    }
    m_pProcedure = 0;
    BSIntrusiveRefCounted* r = m_pRef;
    if (r) {
        m_pRef = 0;
        if (_InterlockedDecrement(&r->refCount) == 0) {
            delete r;
        }
    }
}
}   // namespace f4m_140715180

// @f4 0x140715200
// BGSProcedureWanderExecState::Init   bgsprocedurewander.cpp:522
namespace f4m_140715210 {
struct Source
{
    virtual ~Source();
    virtual void* GetTarget();
};

extern float AITimer_fTimer;

struct Entry
{
    void* unk00;
    void* target;
    float unk10;
    float unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint64_t unk20;
    bool unk28;

    void BGSProcedureWanderExecState_Init(Source* source, bool flag, float value);
};

void Entry::BGSProcedureWanderExecState_Init(Source* source, bool flag, float value)
{
    target = source->GetTarget();
    unk10 = AITimer_fTimer;
    unk14 = value;
    unk28 = flag;
    unk18 = 0;
}
}   // namespace f4m_140715210

// @f4 0x140715300
// BGSProcedureWanderExecState::SaveGame   bgsprocedurewander.cpp:450
namespace f4m_140715310 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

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
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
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
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* buffer);                // constructor
    void PathingStreamSaveGame_dtor();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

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
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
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
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void SaveGame(BGSSaveGameBuffer* buffer) const;

    float m_time;
};

// src: PC_PDB_2019 (BGSProcedureWanderExecState)
class BGSProcedureWanderExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pLocation;                          // 08
    AITimeStamp fDelayTimer;                                    // 10
    float fMinDist;                                             // 14
    int32_t FramesWaitedForSuccess;                             // 18
    BSTSmartPointer<BSPathingRequest> spPathRequest;            // 20
    bool bPreferredOnly;                                        // 28
};

// src: PC_PDB_2019 0x140715310
void BGSProcedureWanderExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->GetSaveTypeName().QString(), 0);
        pLocation->SaveGame(apSaveGameBuffer);
    }
    fDelayTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bPreferredOnly);
    apSaveGameBuffer->Write(fMinDist);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().WriteRequest(sprequest);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace f4m_140715310

// @f4 0x140715450
// BGSProcedureWanderExecState::LoadGame   bgsprocedurewander.cpp:470
namespace f4m_140715460 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void BSFixedString_ctor_2();       // constructor (empty string)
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
    BSTSmartPointer() : m_pointer(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pointer = other.m_pointer;
        T* old = m_pointer;
        if (pointer != old) {
            if (pointer)
                _InterlockedIncrement(&pointer->m_refCount);
            m_pointer = pointer;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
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
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void LoadGame(BGSLoadGameBuffer* buffer);

    float m_time;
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

// src: PC_PDB_2019 (BGSProcedureWanderExecState)
class BGSProcedureWanderExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pLocation;                          // 08
    AITimeStamp fDelayTimer;                                    // 10
    float fMinDist;                                             // 14
    int32_t FramesWaitedForSuccess;                             // 18
    BSTSmartPointer<BSPathingRequest> spPathRequest;            // 20
    bool bPreferredOnly;                                        // 28
};

// src: PC_PDB_2019 0x140715460
void BGSProcedureWanderExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, sizeof(bhasLocation), sizeof(bhasLocation));
    if (bhasLocation) {
        BSFixedString string;
        string.BSFixedString_ctor_2();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pLocation = location;
        string.BSFixedString_dtor();
    }
    fDelayTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&bPreferredOnly, sizeof(bPreferredOnly), sizeof(bPreferredOnly));
    apLoadGameBuffer->LoadDataEndian(&fMinDist, sizeof(fMinDist), sizeof(fMinDist));
    PathingStreamLoadGame stream;
    stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest;
    stream.Stream().ReadRequest(sprequest);
    spPathRequest = sprequest;
    FramesWaitedForSuccess = 0;
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamLoadGame_dtor();
}
}   // namespace f4m_140715460

// @f4 0x140715620
// BGSProcedureWanderExecState::InitLoadGame   bgsprocedurewander.cpp:497
namespace f4m_140715630 {
class DispatchInterface140715630_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke() = 0;
};

void BGSProcedureWanderExecState_InitLoadGame(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value1 == 0)) {
        const uint64_t value91 = *reinterpret_cast<const uint64_t*>(value1);
        reinterpret_cast<DispatchInterface140715630_c*>(value1)->Invoke();
    }
}
}   // namespace f4m_140715630

// @f4 0x140715f10
// BGSProcedureWanderExecState::ProcessLow   bgsprocedurewander.cpp:407
namespace f4m_140715f20 {
class TESObjectCELL;
class TESWorldSpace;
class Actor;

class BGSProcessContext
{
public:
    struct Data { Actor* pActor; } *pData;
};

extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryContext
{
    unsigned previous;
    __forceinline ScopedMemoryContext() throw() : previous(etMemContextS) { etMemContextS = 0x4a; }
    __forceinline ~ScopedMemoryContext() throw() { etMemContextS = previous; }
};

struct BSPathingGoal
{
    float fTargetAngle;
    char facingPoint[8];
    float fTargetAngleTolerance;
    char goalData[0x3b - 0x10];
    unsigned char flags;
};

struct BSIntrusiveRefCounted { long refCount; };
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual void DeleteThis(unsigned flags) throw();
    char startLocation[0x48 - 0xc];
    BSPathingGoal Goal;
    char requestData[0x140 - 0x84];
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest* PathingRequest_ctor() throw();
};

void* op_new(unsigned __int64 n) throw();

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;
    __forceinline BSTSmartPointer(T* p = 0) throw() : pPtr(p) { if (p) _InterlockedIncrement(&p->refCount); }
    template <class U>
    __forceinline BSTSmartPointer(const BSTSmartPointer<U>& p) throw() : pPtr(p.pPtr) { if (pPtr) _InterlockedIncrement(&pPtr->refCount); }
    __forceinline ~BSTSmartPointer() throw() { T* old = pPtr; if (old && !_InterlockedDecrement(&old->refCount)) old->DeleteThis(1); }
    __forceinline T* operator->() const throw() { return pPtr; }
    void BSTSmartPointer_op_assign(T* p) throw();
};

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation() throw();
    virtual void v1() throw();
    virtual void v2() throw();
    virtual bool IsInLocation(const Actor* apActor) const throw();
    virtual void v4() throw();
    virtual void v5() throw();
    virtual void v6() throw();
    virtual const NiPoint3& GetCenter() const throw();
    virtual TESObjectCELL* GetCell() const throw();
    virtual TESWorldSpace* GetWorldSpace() const throw();
    virtual void v10() throw();
    virtual float GetRadius() const throw();
};

bool Actor_IsPathing(const Actor*) throw();
bool BGSProcedureBase_MountOrDismountHorse(BGSProcessContext&, bool) throw();
void Actor_BuildRequest(Actor*, const BSTSmartPointer<BSPathingRequest>&, const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, void*, bool) throw();
bool Actor_SetPathfindingGoal(Actor*, const BSTSmartPointer<BSPathingRequest>&) throw();
int Actor_GetActorBaseEnergyLevel(const Actor*) throw();
float AiFormulas_ComputeTimeTillNextWander(int) throw();
extern float AITimer_fTimer;
struct AITimeStamp
{
    float fTime;
    __forceinline void SetFromNow(float afSeconds) throw() { fTime = AITimer_fTimer + afSeconds; }
};

class BGSProcedureWanderExecState
{
public:
    void* vtbl;
    const IAIWorldLocation* pWanderLocation;
    AITimeStamp RepathTimer;
    char pad14[0xc];
    BSTSmartPointer<PathingRequest> spRequest;

    void BGSProcedureWanderExecState_ProcessLow(BGSProcessContext& arContext, bool abRideHorse) throw();
};

void BGSProcedureWanderExecState::BGSProcedureWanderExecState_ProcessLow(BGSProcessContext& arContext, bool abRideHorse) throw()
{
    Actor* pActor = arContext.pData->pActor;
    if (pWanderLocation)
    {
        if (!Actor_IsPathing(pActor) && !pWanderLocation->IsInLocation(pActor))
        {
            if (!BGSProcedureBase_MountOrDismountHorse(arContext, abRideHorse))
            {
                ScopedMemoryContext memoryContext;
                PathingRequest* pNew = (PathingRequest*)op_new(0x140);
                pNew = pNew ? pNew->PathingRequest_ctor() : 0;
                spRequest.BSTSmartPointer_op_assign(pNew);
                Actor_BuildRequest(pActor, spRequest, pWanderLocation->GetCenter(), pWanderLocation->GetCell(),
                              pWanderLocation->GetWorldSpace(), pWanderLocation->GetRadius(), 0, false);
                BSPathingGoal& goal = spRequest->Goal;
                goal.flags &= ~1;
                goal.flags |= 2;
                if (Actor_SetPathfindingGoal(pActor, spRequest))
                    RepathTimer.SetFromNow(AiFormulas_ComputeTimeTillNextWander(Actor_GetActorBaseEnergyLevel(pActor)));
            }
        }
    }
}
}   // namespace f4m_140715f20

// @f4 0x140716130
// <lambda_5f3f689f794f39ba0913b78053e54fa7>::operator()   aiprocess.h:1380
namespace f4m_140716140 {
void BSTArray_Add(void* target);

int32_t lambda_5f3f689f_op_call(void** owner)
{
    BSTArray_Add(*owner);
    return true;
}
}   // namespace f4m_140716140

// @f4 0x140716160
// <lambda_96be119a1a1f253a12fcfadd1595d664>::operator()   aiprocess.h:1395
namespace f4m_140716170 {
void BSTArray_Add_2(void* target);

int32_t lambda_96be119a_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_140716170

// @f4 0x140716180
// UnitTestBGSProcedureWander   bgsprocedurewander.cpp:560
namespace f4m_140716190 {
struct BSFixedString_140716190 {
    const char* data;
};

struct _Obj_140716190 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_140716190 {
    void** vtbl;
    _Obj_140716190* GetObj() {
        typedef _Obj_140716190* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_140716190 {
    const char* key;
    _Val_140716190* val;
    _Entry_140716190* next;
};

extern "C" {
    extern BSFixedString_140716190 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_140716190 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_140716190* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_140716190* entries;

    _Entry_140716190* Find(uint32_t h, const BSFixedString_140716190& key) {
        _Entry_140716190* res = 0;
        if (entries) {
            _Entry_140716190* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_140716190* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_140716190() {
    _Table_140716190* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_140716190& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_140716190* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_140716190* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_140716190

// @f4 0x140716240
// <lambda_b374c971cf4c145fea4ad97fc5144f85>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140716250 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_b374c971_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140716250

// @f4 0x1407162c0
// <lambda_661e83b71881a2baf526676d06fa84f4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407162d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_661e83b7_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407162d0

// @f4 0x140716370
// <lambda_22ff365c92cb18ff6e0e7350ad44f8cb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140716380 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_22ff365c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140716380

// @f4 0x1407163c0
// <lambda_22ff365c92cb18ff6e0e7350ad44f8cb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407163d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_22ff365c(ManagedObject* const& object)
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
}   // namespace f4m_1407163d0

// @f4 0x140716440
// <lambda_c13a22310756cc1584c1847a643bd1ec>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140716450 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c13a2231_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140716450

// @f4 0x140716460
// <lambda_c13a22310756cc1584c1847a643bd1ec>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140716470 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_c13a2231(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140716470

// @f4 0x1407164b0
// <lambda_a53736265e62cffee0e9075308e1df4b>::operator()   aiprocess.h:1441
namespace f4m_1407164c0 {
// src: modding community (TESForm_1407164c0, formType at 0x1A)
struct TESForm_1407164c0
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_Add(void* array, TESForm_1407164c0* const& form);

struct FormTypeFilter_1407164c0
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_a5373626_op_call(const FormTypeFilter_1407164c0* filter, TESForm_1407164c0* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_1407164c0

// @f4 0x1407164f0
// <lambda_0e936e3b1939285c086367eb884b2ec8>::operator()   aiprocess.h:1453
namespace f4m_140716500 {
void BSTArray_Add_2(void* apArg1);

int lambda_0e936e3b_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140716500

// @f4 0x140716530
// <lambda_55b30771876bf4c836f2a7699a466773>::operator()   aiprocess.h:1441
namespace f4m_140716540 {
struct Form_140716540
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140716540
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140716540** form);

struct Functor_140716540
{
    const uint8_t* formType;
    Collector_140716540** collector;

    uint32_t operator()(Form_140716540** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_55b30771_op_call(Functor_140716540* self, Form_140716540** form)
{
    return (*self)(form);
}
}   // namespace f4m_140716540

// @f4 0x140716580
// BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestClosePoint>   bstsmartpointer.h:224
namespace f4m_140716590 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign_2(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_140716590

// @f4 0x1407165c0
// AutoRegisterCreator<BGSProcedureWander,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureWander,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1407165d0 {
class BGSProcedureWander;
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
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureWander, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureWander, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureWander, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1407165d0

// @f4 0x140716610
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander,IProcedure>,BSTCr   bstfactory.h:205
namespace f4m_140716620 {
class BGSProcedureWander;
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
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IProcedure>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140716620

// @f4 0x140716660
// BGSProcedureTyped<BGSProcedureBase,&kProcedureWanderParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureWanderParamTypes>
namespace f4m_140716670 {
struct HeapArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void BSTArrayHeapAllocator_ctor(HeapArrayStorage* storage) throw();
void BSTArrayBase_ctor(uint32_t* count) throw();

struct ConditionArray
{
    HeapArrayStorage storage;
    uint32_t count;
    uint32_t flags;
    bool active;

    __forceinline ConditionArray() throw()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&count);
        active = false;
    }
};

class BGSProcedureBase
{
public:
    virtual void Evaluate();
    ConditionArray conditions;

    struct Target
    {
        uint32_t id;
        void* object;

        Target() : id(0), object(0) {}
    };

    Target target;

    __forceinline BGSProcedureBase() throw() {}
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureWanderParamTypes[];

template<class Base, const BGSProcedureParamInfo* Parameters>
class BGSProcedureTyped : public Base
{
public:
    virtual void Evaluate();

    __forceinline BGSProcedureTyped() throw() {}
};

typedef BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes> WanderProcedure;

WanderProcedure* BGSProcedureTyped_ctor(WanderProcedure* procedure)
{
    procedure->WanderProcedure::BGSProcedureTyped();
    return procedure;
}
}   // namespace f4m_140716670

// @f4 0x1407166f0
// BGSProcedureWander::BGSProcedureWander   bgsprocedurewander.h:56
namespace f4m_140716700 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureWander)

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
class BGSProcedureWander : public BGSProcedureBase
{
public:
    BGSProcedureWander();
};

BGSProcedureWander::BGSProcedureWander()
{
}
}   // namespace f4m_140716700

// @f4 0x1407167d0
// AutoRegisterCreator<BGSProcedureWander,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1407167e0 {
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
}   // namespace f4m_1407167e0

// @f4 0x140716820
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_140716830 {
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
}   // namespace f4m_140716830

// @f4 0x140716870
// BGSProcedureTyped<BGSProcedureBase,&kProcedureWanderParamTypes>::`scalar deleting destructor'
namespace f4m_140716880 {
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
}   // namespace f4m_140716880

// @f4 0x1407168d0
// BGSTypedItem<BGSProcedureWanderExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1407168e0 {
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
}   // namespace f4m_1407168e0

// @f4 0x140716920
// BSTDerivedCreator<BGSProcedureWander,IProcedure>::`scalar deleting destructor'
namespace f4m_140716930 {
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
//   BSTDerivedCreator<BGSProcedureWander, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureWander_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_140716930

// @f4 0x140716970
// BGSProcedureWander::`scalar deleting destructor'
namespace f4m_140716980 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureWander, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureWander
{
public:
	virtual ~BGSProcedureWander() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureWander_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureWander::BGSProcedureWander_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureWander::~BGSProcedureWander();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140716980

// @f4 0x1407169d0
// BGSProcedureWanderExecState::`scalar deleting destructor'
namespace f4m_1407169e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c49808[];
extern unsigned char DAT_142cfb2f8[];
extern unsigned char DAT_1438cc980[];
void* BGSProcedureWanderExecState_RecycleChildren(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureWanderExecState_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfb2f8;
    BGSProcedureWanderExecState_RecycleChildren(apArg1, apArg2);
    if (apArg1->m20 != 0)
    {
        Object2* value2 = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    apArg1->m0 = DAT_142c49808;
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
}   // namespace f4m_1407169e0

// @f4 0x140716b10
// BSTDerivedCreator<BGSProcedureWander,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_140716b20 {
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
}   // namespace f4m_140716b20
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x140716b30
// BGSProcedureTyped<BGSProcedureBase,&kProcedureWanderParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_140716b40 {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b DAT_143742910[];

unsigned char BGSProcedureTyped_GetParamRequired(void* apThis, unsigned int auiIndex)
{
	return DAT_143742910[auiIndex].ucValue;
}
}   // namespace f4m_140716b40

// @f4 0x140716b50
// BGSProcedureTyped<BGSProcedureBase,&kProcedureWanderParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_140716b60 {
extern "C" char kProcedureWanderParamTypes_f[];

void* BGSProcedureTyped_QExpectedParamName(void* self, unsigned i) { return *(void**)(kProcedureWanderParamTypes_f + (unsigned __int64)i * 24); }
}   // namespace f4m_140716b60

// @f4 0x140716b70
// BGSProcedureTyped<BGSProcedureBase,&kProcedureWanderParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_140716b80 {
extern "C" char DAT_143742908[];

void* BGSProcedureTyped_QExpectedParamType(void* self, unsigned i) { return *(void**)(DAT_143742908 + (unsigned __int64)i * 24); }
}   // namespace f4m_140716b80

// @f4 0x140716b90
// BGSProcedureTyped<BGSProcedureBase,&kProcedureWanderParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_140716ba0 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_143742908.
// src: reasoned (name unknown)
class Inner_140716ba0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_140716ba0 {
    Inner_140716ba0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_140716ba0 DAT_143742908[];

struct Object_140716ba0 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_140716ba0::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_143742908[a_index].object->Unk01();
}
}   // namespace f4m_140716ba0

// @f4 0x140716bb0
// PathingRequestClosePoint::QSucceeded   pathingrequestclosepoint.h:76
namespace f4m_140716bc0 {
// PathingRequestClosePoint_QSucceeded: 8 bytes.
// Returns the byte stored at offset 0x183 in the object pointed to by its argument.
uint8_t PathingRequestClosePoint_QSucceeded(void* a)
{
    return *(uint8_t*)((char*)a + 0x183);
}
}   // namespace f4m_140716bc0

// @f4 0x140716bc0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureWanderParamTypes>::QType   bgsprocedure.h:313
namespace f4m_140716bd0 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureWanderParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_140716bd0

// @f4 0x140716bd0
// BGSTypedItem<BGSProcedureWanderExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_140716be0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName[];

void* BGSTypedItem_QType()
{
    return BGSTypedItem_TypeName;
}
}   // namespace f4m_140716be0

// @f4 0x140716be0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureWanderParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_140716bf0 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName[];

void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_140716bf0

// @f4 0x140716bf0
// BSTSmartPointerIntrusiveRefCount<PathingRequestClosePoint>::Release   bstsmartpointer.h:428
namespace f4m_140716c00 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_140716c00

// @f4 0x140716c10
// PathingRequestClosePoint::SetMaxDistance   pathingrequestclosepoint.h:125
namespace f4m_140716c20 {
// PathingRequestClosePoint_SetMaxDistance: sets the float at +0x17C.
// src: reasoned (name unknown)
struct Object_140716c20 {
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
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint32_t unk178;  // 178
    float    value;  // 17C

    void PathingRequestClosePoint_SetMaxDistance(float a_value);
};

void Object_140716c20::PathingRequestClosePoint_SetMaxDistance(float a_value)
{
    value = a_value;
}
}   // namespace f4m_140716c20

// @f4 0x140716c20
// PathingRequestClosePoint::SetMinDistance   pathingrequestclosepoint.h:117
namespace f4m_140716c30 {
// PathingRequestClosePoint_SetMinDistance: sets the float at +0x178.
// src: reasoned (name unknown)
struct Object_140716c30 {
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
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    float    value;  // 178

    void PathingRequestClosePoint_SetMinDistance(float a_value);
};

void Object_140716c30::PathingRequestClosePoint_SetMinDistance(float a_value)
{
    value = a_value;
}
}   // namespace f4m_140716c30

// @f4 0x140716c30
// PathingRequestClosePoint::SetMinDistanceLocation   pathingrequestclosepoint.h:121
namespace f4m_140716c40 {
struct Object;

struct Object
{
    uint8_t pad0[0x148];
    unsigned char m8; // +0x8
};

void BSPathingLocation_op_assign(void*);

void PathingRequestClosePoint_SetMinDistanceLocation(Object* apArg1)
{
    BSPathingLocation_op_assign(&apArg1->m8);
}
}   // namespace f4m_140716c40

// @f4 0x140716c40
// PathingRequestClosePoint::SetNonPreferredTrisOnly   pathingrequestclosepoint.h:135
namespace f4m_140716c50 {
struct Object
{
    uint8_t unknown000[0x180];
    uint8_t unknown180;
    uint8_t unknown181;
};

void PathingRequestClosePoint_SetNonPreferredTrisOnly(Object* object, uint8_t value)
{
    object->unknown181 = value;
    if (value != 0)
    {
        object->unknown180 = 0;
    }
}
}   // namespace f4m_140716c50

// @f4 0x140716c60
// PathingRequestClosePoint::SetPreferredTrisOnly   pathingrequestclosepoint.h:129
namespace f4m_140716c70 {
struct Object
{
    uint8_t unknown000[0x180];
    uint8_t unknown180;
    uint8_t unknown181;
};

void PathingRequestClosePoint_SetPreferredTrisOnly(Object* object, uint8_t value)
{
    object->unknown180 = value;
    if (value != 0)
        object->unknown181 = 0;
}
}   // namespace f4m_140716c70

// @f4 0x140716c80
// PathingRequestClosePoint::SetStochasticGoalSearch   pathingrequestclosepoint.h:65
namespace f4m_140716c90 {
struct Obj {
    char m_pad[0x182];
    unsigned char m_value;
};

void PathingRequestClosePoint_SetStochasticGoalSearch(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140716c90

// @f4 0x142a61fb0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a61fc0 {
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
}   // namespace f4m_142a61fc0

// @f4 0x142a61fe0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a61ff0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a61ff0

// @f4 0x142a61ff0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a62000 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a62000

// @f4 0x142a62000
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a62010 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a62010

// @f4 0x142a62010
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a62020 {
// Data object whose address is passed to the callee.
extern char destroy_MaxKeyValue_3;

// Callee taking the object address.
void atexit_f(void* object);

// Forwards the address of the data object to the callee in tail position.
void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a62020

// @f4 0x142a62020
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a62030 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a62030

// @f4 0x142a62030
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a62040 {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_ProcedureTypeName();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ProcedureTypeName()
{
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName_2);
    return atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a62040

// @f4 0x142a62050
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a62060 {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_ProcedureTypeName_2();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ProcedureTypeName_2()
{
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName_3);
    return atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a62060

// @f4 0x142a62070
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureWanderParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a62080 {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_ProcedureTypeName_3();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ProcedureTypeName_3()
{
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName);
    return atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a62080

// @f4 0x142a62090
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a620a0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_2;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_2);
    return atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a620a0

// @f4 0x142a620b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a620c0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_3;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_2();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_2()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_3);
    return atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a620c0

// @f4 0x142a620d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a620e0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_4;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_3();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_3()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_4);
    return atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a620e0

// @f4 0x142a620f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62100 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_5;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_4();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_4()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_5);
    return atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a62100

// @f4 0x142a62110
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62120 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_6;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_5();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_5()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_6);
    return atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a62120

// @f4 0x142a62130
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62140 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_7;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_6();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_6()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_7);
    return atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a62140

// @f4 0x142a62150
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62160 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_8;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_7();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_7()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_8);
    return atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a62160

// @f4 0x142a62170
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62180 {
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
}   // namespace f4m_142a62180

// @f4 0x142a62190
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a621a0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_10;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_9();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_9()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_10);
    return atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a621a0

// @f4 0x142a621b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a621c0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_11;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_10();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_10()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_11);
    return atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a621c0

// @f4 0x142a621d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a621e0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_12;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_11();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_11()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_12);
    return atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a621e0

// @f4 0x142a621f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62200 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_13;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_12();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_12()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_13);
    return atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a62200

// @f4 0x142a62210
// `dynamic initializer for 'BGSTypedItem<BGSProcedureWanderExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62220 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_13();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_13()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName);
    return atexit_f(destroy_TypeName_13);
}
}   // namespace f4m_142a62220

// @f4 0x142a62230
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a62240 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a62240

// @f4 0x142a62250
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a62260 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a62260

// @f4 0x142a62270
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a62280 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a62280

// @f4 0x142a62280
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a62290 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a62290

// @f4 0x142a622a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a622b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a622b0

// @f4 0x142a622c0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a622d0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a622d0

// @f4 0x142a622e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a622f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a622f0

// @f4 0x142a62300
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a62310 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a62310

// @f4 0x142a62380
// `dynamic initializer for 'kProcedureWanderParamTypes''   bgsprocedurewander.cpp:66
namespace f4m_142a62390 {
extern const char* DAT_143742918;
extern const char* DAT_143742930;
extern const char* DAT_143742948;
extern int DAT_1458cd1c0;
extern int DAT_1458cd1d0;
extern int DAT_145a05138;
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142c49cf0[];
extern unsigned char DAT_142cf2de8[];
extern unsigned char DAT_143742910;
extern unsigned char DAT_143742928;
extern unsigned char DAT_143742940;
extern unsigned char DAT_143742958;
extern void* DAT_143742908;
extern void* DAT_143742920;
extern void* DAT_143742938;
extern void* DAT_143742950;
extern void* DAT_1458cd1b8;
extern void* DAT_1458cd1c8;
extern void* DAT_145a05130;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance();
void QInstanceS_2_destroy_Instance_2();
void QInstanceS_2_destroy_Instance_3();

void* init_kProcedureWanderParamTypes()
{
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05138 = DAT_145a05138 | 1;
        DAT_145a05130 = DAT_142cf2de8;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    DAT_143742910 = 1;
    DAT_143742908 = &DAT_145a05130;
    DAT_143742918 = "Preferred Path Only";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_143742928 = 1;
    DAT_143742920 = &DAT_1458cd1b8;
    DAT_143742930 = "RideHorseIfPossible";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_143742938 = &DAT_1458cd1b8;
    DAT_143742940 = 0;
    DAT_143742948 = "MinimumDistance";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        DAT_1458cd1c8 = DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_143742958 = 0;
    DAT_143742950 = &DAT_1458cd1c8;
    return &DAT_1458cd1c8;
}
}   // namespace f4m_142a62390

// @f4 0x142a624c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a624d0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05b34;
extern float DAT_145a05b38;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a05b34 = fBS2HkScaleSC_f;
    DAT_145a05b38 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a624d0

// @f4 0x142a624f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a62500 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05b24;
extern float DAT_145a05b28;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a05b24 = fHk2BSScaleSC;
    DAT_145a05b28 = fHk2BSScaleSC;
}
}   // namespace f4m_142a62500

// @f4 0x142bbc520
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbc530 {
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
}   // namespace f4m_142bbc530

// @f4 0x142bbc580
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbc590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbc590

// @f4 0x142bbc590
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbc5a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbc5a0

// @f4 0x142bbc5a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbc5b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbc5b0

// @f4 0x142bbc5b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbc5c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbc5c0

// @f4 0x142bbc5c0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bbc5d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bbc5d0

// @f4 0x142bbc5d0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::ProcedureTypeName''
namespace f4m_142bbc5e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bbc5e0

// @f4 0x142bbc5e0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureWanderParamTypes>::ProcedureTypeName''
namespace f4m_142bbc5f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bbc5f0

// @f4 0x142bbc5f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bbc600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbc600

// @f4 0x142bbc600
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbc610

// @f4 0x142bbc610
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbc620

// @f4 0x142bbc620
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbc630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbc630

// @f4 0x142bbc630
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbc640

// @f4 0x142bbc640
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbc650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbc650

// @f4 0x142bbc650
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbc660

// @f4 0x142bbc660
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbc670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbc670

// @f4 0x142bbc670
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbc680

// @f4 0x142bbc680
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbc690

// @f4 0x142bbc690
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bbc6a0

// @f4 0x142bbc6a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbc6b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_13;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_13); }
}   // namespace f4m_142bbc6b0

// @f4 0x142bbc6b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureWanderExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_13() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbc6c0

// @f4 0x142bbc6c0
// `BGSProcedureWander::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureWander''
namespace f4m_142bbc6d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureWander_f;

void InitSDM_2_destroy_autoRegBGSProcedureWander_2()
{
    autoRegBGSProcedureWander_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbc6d0
