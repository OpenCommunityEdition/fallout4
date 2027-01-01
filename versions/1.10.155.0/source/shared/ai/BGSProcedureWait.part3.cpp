#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x140713ff0
// BGSProcedureWait::Process   bgsprocedurewait.cpp:66
namespace f4m_140714000 {
class AIProcess {
public:
    float GetTimeDelta() const;
};

class Actor;
extern "C" int Actor_GetProcessLevel(const Actor* actor);

class Actor {
public:
    AIProcess* GetProcess() const { return currentProcess; }
    int GetProcessLevel() const { return Actor_GetProcessLevel(this); }
    bool GetMoving() const;
    void StopMoving(float speed);

private:
    char actorFields[0x300];
    AIProcess* currentProcess;
};

class TESQuest;
class BGSPackageDataList;
class ActorPackage;
class IVisitProcedures;

class BGSProcessParams {
public:
    Actor& actor;
    TESQuest* quest;
    BGSPackageDataList& packageData;
    ActorPackage& actorPackage;
    IVisitProcedures& visitor;
    float deltaTime;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureWaitExecState : public IProcedureTreeExecState {
public:
    float remainingTime;
};

class BGSProcessContext {
public:
    void SetNodeSucceeded();

    const BGSProcessParams& params;
    IProcedureTreeExecState* execState;
};

class IPackageData {
public:
    virtual ~IPackageData();
};

template <class Base> class BGSNamedPackageData : public Base {
protected:
    uint64_t nameAndFlags;
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    bool GetValue() const { return (nameAndFlags >> 1) & 1; }
};

class BGSPackageDataFloat : public BGSNamedPackageData<IPackageData> {
public:
    float GetValue() const { return value; }

private:
    float value;
};

void* PackageDataArray_GetAt_1406c09e0(void* parameters, unsigned int index, void* packageData);

class IProcedure {
public:
    virtual ~IProcedure();
};

class BGSProcedureBase : public IProcedure {
protected:
    template <class T> const T* GetParam(const BGSPackageDataList& packageData, unsigned int index) const
    {
        return static_cast<const T*>(static_cast<const IPackageData*>(PackageDataArray_GetAt_1406c09e0(
            const_cast<ParameterArray*>(&parameters), index, const_cast<BGSPackageDataList*>(&packageData))));
    }

private:
    class ParameterArray : private BSTArrayHeapAllocator, private BSTArrayBase {
        bool usesPackageDataIDs;
    };
    ParameterArray parameters;
};

class BGSProcedureWait : public BGSProcedureBase {
public:
    virtual void Process(BGSProcessContext& context) const;

private:
    enum { kWaitDuration, kStopMoving };
};

extern "C" const float DAT_142c52e94;
extern "C" const float DAT_142c48d60;

// src: PC_PDB_2019 0x140714000
void BGSProcedureWait::Process(BGSProcessContext& context) const
{
    Actor& actor = context.params.actor;
    AIProcess* process = actor.GetProcess();
    if (process) {
        const float deltaTime = actor.GetProcessLevel() == 0 ? context.params.deltaTime : process->GetTimeDelta();
        BGSProcedureWaitExecState& state = static_cast<BGSProcedureWaitExecState&>(*context.execState);
        if (state.remainingTime < 0.0f) {
            const BGSPackageDataFloat* duration =
                GetParam<BGSPackageDataFloat>(context.params.packageData, kWaitDuration);
            state.remainingTime = duration ? duration->GetValue() : DAT_142c52e94;
        }

        const BGSPackageDataBool* stop = GetParam<BGSPackageDataBool>(context.params.packageData, kStopMoving);
        if (stop && stop->GetValue() && actor.GetMoving())
            actor.StopMoving(DAT_142c48d60);

        if (state.remainingTime > 0.0f) {
            state.remainingTime -= deltaTime;
            if (!(state.remainingTime > 0.0f))
                context.SetNodeSucceeded();
        }
    }
}
}   // namespace f4m_140714000

// @f4 0x140714110
// BGSProcedureWait::InitSDM   bgsprocedurewait.cpp:52
namespace f4m_140714120 {
class BGSProcedureWait; // src: RTTI
class IProcedure;       // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureWait, IProcedure>         ProcedureWaitCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureWait_f;
extern "C" uint32_t      DAT_145a05ae8;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureWait();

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

void RegisterProcedureWaitFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "Wait" );

    if ( ( DAT_145a05ae8 & 1 ) == 0 )
    {
        DAT_145a05ae8 |= 1;
        void* self = new ( &autoRegBGSProcedureWait_f )
            AutoRegisterFactory<ProcedureWaitCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureWait_f ) AutoRegisterCreator<BGSProcedureWait, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureWait );
    }
}
}   // namespace f4m_140714120

// @f4 0x140714270
// BGSProcedureWaitExecState::SaveGame   bgsprocedurewait.cpp:148
namespace f4m_140714280 {
struct SaveBuffer;

void BGSSaveGameBuffer_ExpandBuffer(SaveBuffer* buffer, uint32_t size);

// Growable byte buffer that values are appended to.
struct SaveBuffer
{
    void* header;
    uint8_t* data;      // 0x08
    uint32_t capacity;  // 0x10
    uint32_t size;      // 0x14

    template <class T>
    void Write(T value)
    {
        uint32_t newSize = size + sizeof(T);
        if (newSize > capacity)
            BGSSaveGameBuffer_ExpandBuffer(this, newSize);
        *reinterpret_cast<T*>(data + size) = value;
        size = newSize;
    }
};

// Execution state of a procedure's wait step.
struct WaitExecState
{
    void* vtable;
    float remainingTime;  // 0x08

    void BGSProcedureWaitExecState_SaveGame(SaveBuffer* buffer);
};

// Saves the remaining wait time.
void WaitExecState::BGSProcedureWaitExecState_SaveGame(SaveBuffer* buffer)
{
    buffer->Write(remainingTime);
}
}   // namespace f4m_140714280

// @f4 0x140714360
// UnitTestBGSProcedureWait   bgsprocedurewait.cpp:183
namespace f4m_140714370 {
struct BSFixedString_140714370 {
    const char* data;
};

struct _Obj_140714370 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_140714370 {
    void** vtbl;
    _Obj_140714370* GetObj() {
        typedef _Obj_140714370* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_140714370 {
    const char* key;
    _Val_140714370* val;
    _Entry_140714370* next;
};

extern "C" {
    extern BSFixedString_140714370 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_140714370 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_140714370* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_140714370* entries;

    _Entry_140714370* Find(uint32_t h, const BSFixedString_140714370& key) {
        _Entry_140714370* res = 0;
        if (entries) {
            _Entry_140714370* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_140714370* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_140714370() {
    _Table_140714370* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_140714370& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_140714370* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_140714370* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_140714370

// @f4 0x142a61bd0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a61be0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a61be0

// @f4 0x142a61c80
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61c90 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_2;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_2();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_2()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_2);
    return atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a61c90

// @f4 0x142a61ca0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61cb0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_3;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_3();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_3()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_3);
    return atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a61cb0

// @f4 0x142a61cc0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61cd0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_4;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_4();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_4()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_4);
    return atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a61cd0

// @f4 0x142a61ce0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61cf0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_5;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_5();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_5()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_5);
    return atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a61cf0

// @f4 0x142a61d00
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61d10 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_6;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_6();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_6()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_6);
    return atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a61d10

// @f4 0x142a61d20
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61d30 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_7;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_7();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_7()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_7);
    return atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a61d30

// @f4 0x142a61d40
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61d50 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_8;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_8();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_8()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_8);
    return atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a61d50

// @f4 0x142a61d60
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61d70 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_9;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_9();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_9()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_9);
    return atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a61d70

// @f4 0x142a61d80
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61d90 {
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
}   // namespace f4m_142a61d90

// @f4 0x142a61eb0
// `dynamic initializer for 'kProcedureWaitParamTypes''   bgsprocedurewait.cpp:38
namespace f4m_142a61ec0 {
extern const char* DAT_143742680;
extern int DAT_1458cd1c0;
extern int DAT_1458cd1d0;
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142c49cf0[];
extern unsigned char DAT_143742678;
extern unsigned char DAT_143742690;
extern void* DAT_143742670;
extern void* DAT_143742688;
extern void* DAT_1458cd1b8;
extern void* DAT_1458cd1c8;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance();
void QInstanceS_2_destroy_Instance_2();

void* init_kProcedureWaitParamTypes()
{
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        DAT_1458cd1c8 = DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_143742678 = 1;
    DAT_143742670 = &DAT_1458cd1c8;
    DAT_143742680 = "StopMovement";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        DAT_1458cd1b8 = DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_143742690 = 1;
    DAT_143742688 = &DAT_1458cd1b8;
    return &DAT_1458cd1b8;
}
}   // namespace f4m_142a61ec0

// @f4 0x142bbc470
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbc480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbc480

// @f4 0x142bbc480
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbc490

// @f4 0x142bbc490
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbc4a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbc4a0

// @f4 0x142bbc4a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc4b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbc4b0

// @f4 0x142bbc4b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbc4c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbc4c0

// @f4 0x142bbc4c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc4d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbc4d0

// @f4 0x142bbc4d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc4e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbc4e0

// @f4 0x142bbc4e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc4f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbc4f0

// @f4 0x142bbc4f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbc500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbc500

// @f4 0x142bbc510
// `BGSProcedureWait::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureWait''
namespace f4m_142bbc520 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureWait_f;

void InitSDM_2_destroy_autoRegBGSProcedureWait_2()
{
    autoRegBGSProcedureWait_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbc520
