#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <float.h>

// @f4 0x1406da3b0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406da3c0 {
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
}   // namespace f4m_1406da3c0

// @f4 0x1406da3d0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406da3e0 {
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
}   // namespace f4m_1406da3e0

// @f4 0x1406da410
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406da420 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406da420

// @f4 0x1406da420
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406da430 {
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
}   // namespace f4m_1406da430

// @f4 0x1406da470
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406da480 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1406da480 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1406da480 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1406da480* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1406da480* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1406da480** item)
{
    EntryManager1406da480* manager = DAT_1458cd0a0;
    Entry1406da480* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1406da480

// @f4 0x1406da4c0
// BGSProcedureFollow::GetNumParamsExpected   bgsprocedurefollow.cpp:115
namespace f4m_1406da4d0 {
// src: RTTI .?AVBGSProcedureFollow@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFollow {
public:
    virtual uint32_t BGSProcedureFollow_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureFollow_GetCanSucceed();  // vtable slot 21
    virtual bool BGSProcedureFollow_GetAllowPreferredSpeed();  // vtable slot 27
};

// Returns the constant 6 for this class.
uint32_t BGSProcedureFollow::BGSProcedureFollow_GetNumParamsExpected()
{
    return 6;
}
}   // namespace f4m_1406da4d0

// @f4 0x1406da4d0
// BGSProcedureFollow::CreateExecState   bgsprocedurefollow.cpp:173
namespace f4m_1406da4e0 {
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

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* BGSProcedureFollow_CreateExecState(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::BGSProcedureFollow_CreateExecState()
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
}   // namespace f4m_1406da4e0

// @f4 0x1406da570
// BGSProcedureFollow::ValidateExecState   bgsprocedurefollow.cpp:182
namespace f4m_1406da580 {
struct Result
{
    void* unknown000;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Result* unknown028();
};

extern void* BGSTypedItem_TypeName;

bool BGSProcedureFollow_ValidateExecState(void* context, Object* object)
{
    Result* result = object->unknown028();
    return result->unknown000 == BGSTypedItem_TypeName;
}
}   // namespace f4m_1406da580

// @f4 0x1406da5a0
// BGSProcedureFollow::InitActorLocation   bgsprocedurefollow.cpp:256
namespace f4m_1406da5b0 {
extern "C" void* BGSProcedureBase_ParameterArray_GetParam(void* self, uint64_t key, void* arg);
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialTarget(void* self, void* arg);

extern "C" void BGSProcedureFollow_InitActorLocation(void* self, void* keyPtr, void* out)
{
    void* vtable = *reinterpret_cast<void**>(keyPtr);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    void* result = BGSProcedureBase_ParameterArray_GetParam(reinterpret_cast<uint8_t*>(self) + 8, 0, arg);
    if (result != nullptr) {
        void* obj = reinterpret_cast<uint8_t*>(result) - 8;
        if (obj != nullptr) {
            BGSVisitProceduresInitActorLocation_SetInitialTarget(out, obj);
        }
    }
}
}   // namespace f4m_1406da5b0

// @f4 0x1406da7b0
// BGSProcedureFollow::InitActorAnimPose   bgsprocedurefollow.cpp:278
namespace f4m_1406da7c0 {
class Actor {
public:
    bool CanUseMount() const;
    void FindHorsetoRideOnLoad();
};

class BGSPackageDataList;
class TESQuest;
class ActorPackage;
class IVisitProcedures;
class IProcedureTreeExecState;

class BGSProcessParams {
public:
    Actor& actor;
    TESQuest* quest;
    BGSPackageDataList& packageData;
    ActorPackage& actorPackage;
    IVisitProcedures& visitor;
};

class BGSProcessContext {
public:
    const BGSProcessParams& params;
    IProcedureTreeExecState* execState;
};

class IPackageData {
public:
    virtual ~IPackageData();
};

template <class Base>
class BGSNamedPackageData : public Base {
protected:
    uint64_t nameAndFlags;
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    bool GetValue() const { return (nameAndFlags >> 1) & 1; }
};

void* PackageDataArray_GetAt_1406c09e0(void* parameters, unsigned int index, void* packageData);

class IProcedure {
public:
    virtual ~IProcedure();
};

class BGSProcedureBase : public IProcedure {
protected:
    template <class T>
    T* GetParam(const BGSPackageDataList& packageData, unsigned int index) const
    {
        return static_cast<T*>(static_cast<IPackageData*>(PackageDataArray_GetAt_1406c09e0(
            const_cast<ParameterArray*>(&parameters), index, const_cast<BGSPackageDataList*>(&packageData))));
    }

private:
    class ParameterArray : private BSTArrayHeapAllocator, private BSTArrayBase {
        bool directlyStoresPackageData;
    };
    ParameterArray parameters;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFollowParamTypes[];

template <class Base, const BGSProcedureParamInfo* Parameters>
class BGSProcedureTyped : public Base {};

class BGSProcedureFollow : public BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes> {
public:
    virtual void InitActorAnimPose(BGSProcessContext& context) const;

private:
    enum { kUseMount = 4 };
};

// src: PC_PDB_2019 0x1406da7c0
void BGSProcedureFollow::InitActorAnimPose(BGSProcessContext& context) const
{
    const BGSProcessParams& params = context.params;
    const BGSPackageDataBool* useMount = GetParam<BGSPackageDataBool>(params.packageData, kUseMount);
    const bool shouldRide = useMount ? useMount->GetValue() : false;
    if (shouldRide) {
        Actor& actor = context.params.actor;
        if (actor.CanUseMount())
            actor.FindHorsetoRideOnLoad();
    }
}
}   // namespace f4m_1406da7c0

// @f4 0x1406da960
// BGSProcedureFollow::GetFollowTarget   bgsprocedurefollow.cpp:345
namespace f4m_1406da970 {
// addr: 0x1406da970
// src: reasoned name, follow target getter from PC_PDB_2019 0x1406da970

struct HandleObject_1406da970 {
    void* vtbl;
    unsigned int uiHandleBits;
};

struct HandleEntry_1406da970 {
    unsigned int uiBits;
    unsigned int uiPad;
    HandleObject_1406da970* pObject;
};

extern HandleEntry_1406da970 BSPointerHandleManager_HandleEntries[];

struct ObjectRefHandle_1406da970 {
    unsigned int uiHandle;
    ObjectRefHandle_1406da970(const ObjectRefHandle_1406da970& a) : uiHandle(a.uiHandle) {}
    bool IsValid() const {
        unsigned int idx = uiHandle & 0x1fffff;
        HandleEntry_1406da970& e = BSPointerHandleManager_HandleEntries[idx];
        unsigned int bits = e.uiBits;
        if ((bits & 0x4000000) && !((bits ^ uiHandle) & 0x3e00000)) {
            return (e.pObject->uiHandleBits >> 11) == idx;
        }
        return false;
    }
};

struct FollowData_1406da970 {
    void* vtbl;
    ObjectRefHandle_1406da970 hTarget;
};

struct ProcedureContext_1406da970 {
    void* vtbl;
    FollowData_1406da970* pData;
};

class BGSProcedureFollow_1406da970 {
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
    virtual void UpdateTarget(ProcedureContext_1406da970& arContext);
    ObjectRefHandle_1406da970 BGSProcedureFollow_GetFollowTarget(ProcedureContext_1406da970& arContext);
};

ObjectRefHandle_1406da970 BGSProcedureFollow_1406da970::BGSProcedureFollow_GetFollowTarget(ProcedureContext_1406da970& arContext) {
    FollowData_1406da970* pData = arContext.pData;
    if (!pData->hTarget.IsValid()) {
        UpdateTarget(arContext);
    }
    return pData->hTarget;
}
}   // namespace f4m_1406da970

// @f4 0x1406da9e0
// BGSProcedureFollow::GetWarningToLeave   bgsprocedurefollow.cpp:360
namespace f4m_1406da9f0 {
struct Data_1406da9f0
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60;
    unsigned short field68;
    unsigned char field6a;
    unsigned char value;
};
struct Record_1406da9f0
{
    unsigned __int64 field00;
    Data_1406da9f0* data;
};

// src: reasoned - reads the byte value from the record's data object.
unsigned char GetDataByteValue(const void*, const Record_1406da9f0* record)
{
    return record->data->value;
}
}   // namespace f4m_1406da9f0

// @f4 0x1406da9f0
// BGSProcedureFollow::InitSDM   bgsprocedurefollow.cpp:120
namespace f4m_1406daa00 {
class BGSProcedureFollow; // src: RTTI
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
typedef BSTDerivedCreator<BGSProcedureFollow, IProcedure>       ProcedureFollowCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_2();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureFollow_f;
extern "C" uint32_t      DAT_145a053c8;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureFollow();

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

void RegisterProcedureFollowFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "Follow" );

    if ( ( DAT_145a053c8 & 1 ) == 0 )
    {
        DAT_145a053c8 |= 1;
        void* self = new ( &autoRegBGSProcedureFollow_f )
            AutoRegisterFactory<ProcedureFollowCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_2()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureFollow_f ) AutoRegisterCreator<BGSProcedureFollow, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureFollow );
    }
}
}   // namespace f4m_1406daa00

// @f4 0x1406dab20
// BGSProcedureFollowTo::GetNumParamsExpected   bgsprocedurefollow.cpp:156
namespace f4m_1406dab30 {
// src: RTTI .?AVBGSProcedureFollowTo@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFollowTo {
public:
    virtual uint32_t BGSProcedureFollowTo_GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 7 for this class.
uint32_t BGSProcedureFollowTo::BGSProcedureFollowTo_GetNumParamsExpected()
{
    return 7;
}
}   // namespace f4m_1406dab30

// @f4 0x1406dab30
// BGSProcedureFollowTo::CreateExecState   bgsprocedurefollow.cpp:373
namespace f4m_1406dab40 {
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

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* BGSProcedureFollowTo_CreateExecState(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::BGSProcedureFollowTo_CreateExecState()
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
}   // namespace f4m_1406dab40

// @f4 0x1406dabd0
// BGSProcedureFollowTo::ValidateExecState   bgsprocedurefollow.cpp:382
namespace f4m_1406dabe0 {
struct Result
{
    void* unknown000;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Result* unknown028();
};

extern void* BGSTypedItem_TypeName;

bool BGSProcedureFollowTo_ValidateExecState(void* context, Object* object)
{
    Result* result = object->unknown028();
    return result->unknown000 == BGSTypedItem_TypeName;
}
}   // namespace f4m_1406dabe0

// @f4 0x1406dac00
// BGSProcedureFollowTo::InitActorLocation   bgsprocedurefollow.cpp:461
namespace f4m_1406dac10 {
extern "C" void* BGSProcedureBase_ParameterArray_GetParam(void* self, uint64_t key, void* arg);
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialTarget(void* self, void* arg);

extern "C" void BGSProcedureFollowTo_InitActorLocation(void* self, void* keyPtr, void* out)
{
    void* vtable = *reinterpret_cast<void**>(keyPtr);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    void* result = BGSProcedureBase_ParameterArray_GetParam(reinterpret_cast<uint8_t*>(self) + 8, 0, arg);
    if (result != nullptr) {
        void* obj = reinterpret_cast<uint8_t*>(result) - 8;
        if (obj != nullptr) {
            BGSVisitProceduresInitActorLocation_SetInitialTarget(out, obj);
        }
    }
}
}   // namespace f4m_1406dac10

// @f4 0x1406daf70
// BGSProcedureFollowTo::GetFollowTarget   bgsprocedurefollow.cpp:527
namespace f4m_1406daf80 {
// addr: 0x1406da970
// src: reasoned name, follow target getter from PC_PDB_2019 0x1406da970

struct HandleObject_1406da970 {
    void* vtbl;
    unsigned int uiHandleBits;
};

struct HandleEntry_1406da970 {
    unsigned int uiBits;
    unsigned int uiPad;
    HandleObject_1406da970* pObject;
};

extern HandleEntry_1406da970 BSPointerHandleManager_HandleEntries[];

struct ObjectRefHandle_1406da970 {
    unsigned int uiHandle;
    ObjectRefHandle_1406da970(const ObjectRefHandle_1406da970& a) : uiHandle(a.uiHandle) {}
    bool IsValid() const {
        unsigned int idx = uiHandle & 0x1fffff;
        HandleEntry_1406da970& e = BSPointerHandleManager_HandleEntries[idx];
        unsigned int bits = e.uiBits;
        if ((bits & 0x4000000) && !((bits ^ uiHandle) & 0x3e00000)) {
            return (e.pObject->uiHandleBits >> 11) == idx;
        }
        return false;
    }
};

struct FollowData_1406da970 {
    void* vtbl;
    ObjectRefHandle_1406da970 hTarget;
};

struct ProcedureContext_1406da970 {
    void* vtbl;
    FollowData_1406da970* pData;
};

class BGSProcedureFollow_1406da970 {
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
    virtual void UpdateTarget(ProcedureContext_1406da970& arContext);
    ObjectRefHandle_1406da970 BGSProcedureFollowTo_GetFollowTarget(ProcedureContext_1406da970& arContext);
};

ObjectRefHandle_1406da970 BGSProcedureFollow_1406da970::BGSProcedureFollowTo_GetFollowTarget(ProcedureContext_1406da970& arContext) {
    FollowData_1406da970* pData = arContext.pData;
    if (!pData->hTarget.IsValid()) {
        UpdateTarget(arContext);
    }
    return pData->hTarget;
}
}   // namespace f4m_1406daf80

// @f4 0x1406daff0
// BGSProcedureFollowTo::InitSDM   bgsprocedurefollow.cpp:161
namespace f4m_1406db000 {
class BGSProcedureFollowTo; // src: RTTI
class IProcedure;           // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>     ProcedureFollowToCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_2();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_2;
extern "C" uint64_t      autoRegBGSProcedureFollowTo_f;
extern "C" uint32_t      DAT_145a053d8;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureFollowTo();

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

void RegisterProcedureFollowToFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_2.Assign( "FollowTo" );

    if ( ( DAT_145a053d8 & 1 ) == 0 )
    {
        DAT_145a053d8 |= 1;
        void* self = new ( &autoRegBGSProcedureFollowTo_f )
            AutoRegisterFactory<ProcedureFollowToCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_2()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName_2.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_2, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureFollowTo_f ) AutoRegisterCreator<BGSProcedureFollowTo, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureFollowTo );
    }
}
}   // namespace f4m_1406db000

// @f4 0x1406db120
// BGSProcedureFollowExecState::BGSProcedureFollowExecState   bgsprocedurefollow.cpp:1768
namespace f4m_1406db130 {
uint64_t CompanionWarpUtil_ctor(uint64_t);
uint64_t CompanionWarpUtil_Initialize(uint64_t, uint32_t, float, uint32_t, uint8_t);

extern unsigned char DAT_142cf4cf8[];
extern uint32_t DAT_14373dd50;
extern float DAT_14373dd68;

uint64_t BGSProcedureFollowExecState_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cf4cf8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = static_cast<uint64_t>(0);
    CompanionWarpUtil_ctor((arg1 + 0x48));
    *reinterpret_cast<uint32_t*>(arg1 + 0x54) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x5c) = 0x43000000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 0x43800000;
    *reinterpret_cast<uint64_t*>(arg1 + 0x64) = 0x7f7fffff;
    *reinterpret_cast<uint16_t*>(arg1 + 0x6c) = static_cast<uint16_t>(0);
    const uint32_t value17 = DAT_14373dd50;
    const float value18 = DAT_14373dd68;
    CompanionWarpUtil_Initialize(arg1 + 0x48, value17, value18, 0x96, 1);
    return arg1;
}
}   // namespace f4m_1406db130

// @f4 0x1406db1d0
// BGSProcedureFollowExecState::~BGSProcedureFollowExecState   bgsprocedurefollow.cpp:1950
namespace f4m_1406db1e0 {
struct Object;
struct Type1_40;
class Type2_38;
struct Type3_30;
class Type4_28;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Type4_28* p28;
	Type3_30* p30;
	Type2_38* p38;
	Type1_40* p40;
};

struct Type1_40
{
	volatile long u0;
};

class Type2_38
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Type3_30
{
	volatile long u0;
};

class Type4_28
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cf4cf8[];
extern void* DAT_142c49808[];
void BGSProcedureFollowExecState_RecycleChildren();
void BSPathingSolution_dtor(Type1_40*);
void MemoryManager_UpdateInitState(void*, void*);
void BSActorPathingMessageQueue_scalar_deleting_destructor(Type3_30*, unsigned int);

void BGSProcedureFollowExecState_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142cf4cf8;
	BGSProcedureFollowExecState_RecycleChildren();
	Type1_40* v0 = apThis->p40;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	BSPathingSolution_dtor(v0);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v0, false);
	}
	}
	Type2_38* v1 = apThis->p38;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V0(1);
	}
	}
	Type3_30* v2 = apThis->p30;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u0))
	{
	BSActorPathingMessageQueue_scalar_deleting_destructor(v2, 1);
	}
	}
	Type4_28* v3 = apThis->p28;
	if (v3)
	{
	if (!_InterlockedDecrement(&v3->u8))
	{
	v3->V0(1);
	}
	}
	apThis->pVtable = DAT_142c49808;
}
}   // namespace f4m_1406db1e0

// @f4 0x1406db2a0
// BGSProcedureFollowExecState::CleanUp   bgsprocedurefollow.cpp:1959
namespace f4m_1406db2b0 {
struct Object_6db2b0;
struct Object2_6db2b0;
struct Object3_6db2b0;
struct Object4_6db2b0;
struct Object5_6db2b0;
struct Object6_6db2b0;
struct Object7_6db2b0;

struct Object_6db2b0
{
    Object5_6db2b0* m0;
};

struct Object2_6db2b0
{
    Object3_6db2b0* m0;
};

struct Object3_6db2b0
{
    virtual void* vf0(int);
    int m8;
};

struct Object4_6db2b0
{
    uint8_t pad0[0x6b];
    unsigned char m6b;
};

struct Object5_6db2b0
{
    uint8_t pad0[0xb8];
    void* mb8;
    uint8_t padc0[0x240];
    void* m300;
};

struct Object6_6db2b0
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object7_6db2b0
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct StackObj48_6db2b0
{
    Object6_6db2b0* m0;
};

extern "C" int BSUntypedPointerHandle_hNull;
extern "C" void TESObjectCELL_SetWarnToLeave(void*, int);
extern "C" Object2_6db2b0* Actor_QMovementControllerNPC(void*);
extern "C" void* Actor_GetMount(void*, void*);
extern "C" void AIProcess_SetFollowTarget(void*, void*);
extern "C" void MovementControllerNPC_SetSprinting(void*, int);

void BGSProcedureFollowExecState_CleanUp(Object4_6db2b0* apArg1, Object_6db2b0* apArg2)
{
    StackObj48_6db2b0 tmp;
    int tmp2;
    Object5_6db2b0* value = apArg2->m0;
    tmp.m0 = 0;
    Actor_GetMount(value, &tmp);
    Object2_6db2b0* result2 = (Object2_6db2b0*)Actor_QMovementControllerNPC(value);
    Object3_6db2b0* value6 = result2->m0;
    if (result2->m0 != 0)
    {
        void* value4 = result2->m0;
        _InterlockedIncrement((long*)&result2->m0->m8);
        if (value4 != 0)
        {
            MovementControllerNPC_SetSprinting(value4, 0);
        }
        value6 = (Object3_6db2b0*)value4;
    }
    if (tmp.m0 != 0)
    {
        Object2_6db2b0* result4 = (Object2_6db2b0*)Actor_QMovementControllerNPC(tmp.m0);
        void* value11 = result4->m0;
        if (result4->m0 != 0)
        {
            Object3_6db2b0* value8 = result4->m0;
            _InterlockedIncrement((long*)&result4->m0->m8);
            if (value8 != 0)
            {
                MovementControllerNPC_SetSprinting(value8, 0);
                if (_InterlockedDecrement((long*)&value8->m8) == 0)
                {
                    value8->vf0(-1 + 2);
                }
            }
            value11 = value8;
        }
    }
    if (apArg1->m6b != 0 && value->mb8 != 0)
    {
        TESObjectCELL_SetWarnToLeave(value->mb8, 0);
    }
    if (value->m300 != 0)
    {
        void* value13 = value->m300;
        tmp2 = BSUntypedPointerHandle_hNull;
        AIProcess_SetFollowTarget(value13, &tmp2);
    }
    if (value6 != 0)
    {
        if (_InterlockedDecrement((long*)&value6->m8) == 0)
        {
            value6->vf0(1);
        }
    }
    int value19 = -1;
    if (tmp.m0 != 0)
    {
        Object7_6db2b0* sub = (Object7_6db2b0*)&tmp.m0->m20;
        value19 = _InterlockedExchangeAdd((long*)&sub->m8, -1) - 1;
        if ((value19 & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace f4m_1406db2b0

// @f4 0x1406db3d0
// BGSProcedureFollowExecState::RecycleChildren   bgsprocedurefollow.cpp:2158
namespace f4m_1406db3e0 {
// An object the follow procedure holds: virtual slot 23 (vtable offset 0xB8) gives the key its handler is filed under.
class FollowExecObjectVirtuals23 {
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
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void* GetHandlerKey();  // 23
};

// A handler for such objects: virtual slot 2 releases one.
class FollowExecHandler {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Release(FollowExecObjectVirtuals23* object);  // 2
};

// The follow procedure's running state.
struct FollowExecState {
    void* vtable;                           // 00
    uint32_t targetHandle;                  // 08
    FollowExecObjectVirtuals23* object10;   // 10
    FollowExecObjectVirtuals23* object18;   // 18
    FollowExecObjectVirtuals23* object20;   // 20
    char unk28[0x20];                       // 28
    char timer[0x08];                       // 48
};

extern uint32_t BSUntypedPointerHandle_hNull;  // the invalid reference handle
extern uint32_t DAT_14373dd50;  // the follow timer's interval setting value
extern float DAT_14373dd68;     // the follow timer's duration setting value

void* BSTSingletonImplicit_QInstance_3();                                          // the handler registry
FollowExecHandler* BSTFactoryManager_GetFactory(void* registry, void* key);    // the handler for a key, or NULL
void CompanionWarpUtil_Initialize(void* timer, uint32_t interval, float duration, uint32_t unk1, bool unk2);  // restarts a timer

// Hands an object back to its handler.
inline void FollowExecRelease(FollowExecObjectVirtuals23* object)
{
    if (object) {
        FollowExecHandler* handler = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance_3(), object->GetHandlerKey());
        if (handler) {
            handler->Release(object);
        }
    }
}

// src: RTTI .?AVBGSProcedureFollowExecState@@, virtual function slot 2; the real name is not known yet.
// Clears the state: hands its three objects back to their handlers, forgets them and the target, and restarts its
// timer from the follow settings.
void BGSProcedureFollowExecState_RecycleChildren(FollowExecState* state)
{
    FollowExecRelease(state->object10);
    FollowExecRelease(state->object18);
    FollowExecRelease(state->object20);
    state->object10 = NULL;
    state->object18 = NULL;
    state->object20 = NULL;
    state->targetHandle = BSUntypedPointerHandle_hNull;
    CompanionWarpUtil_Initialize(state->timer, DAT_14373dd50, DAT_14373dd68, 0x96, true);
}
}   // namespace f4m_1406db3e0

// @f4 0x1406db4e0
// BGSProcedureFollowExecState::Process   bgsprocedurefollow.cpp:545
namespace f4m_1406db4f0 {
struct Arg1;
struct Type1_0;
struct Type2_0;
struct Object;
struct Local10;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	Type2_0* p0;
};

struct Type2_0
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
};

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

extern unsigned int hPlayer;
extern unsigned __int64 DAT_1458d0ac0;
void AIProcess_SetFollowTarget(unsigned __int64, void*);
unsigned int Actor_GetProcessLevel(Type2_0*);
void BGSProcedureFollowExecState_ProcessLow(Object*, Arg1*, unsigned int);
void BGSProcedureFollowExecState_ProcessHigh(Object*, Arg1*, unsigned int);
float Calendar_GetHour(unsigned __int64);
void AIProcess_SetLastTimeProcessed(unsigned __int64, float, unsigned char);

void BGSProcedureFollowExecState_Process(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	Local10 kLocal10;
	Type2_0* v0 = (Type2_0*)apArg1->p0->p0;
	unsigned __int64 v1 = apArg1->p0->p0->u300;
	if (v1)
	{
	kLocal10.u0 = apThis->u8;
	AIProcess_SetFollowTarget(v1, &kLocal10);
	unsigned int r1 = Actor_GetProcessLevel(v0);
	if ((unsigned int)r1)
	{
	if ((unsigned int)r1 != 1)
	{
	if (((unsigned int)r1 + 0xfffffffe) <= 1)
	{
	BGSProcedureFollowExecState_ProcessLow(apThis, apArg1, (unsigned char)((unsigned char)auiArg2));
	}
	return;
	}
	BGSProcedureFollowExecState_ProcessHigh(apThis, apArg1, (unsigned char)((unsigned char)auiArg2));
	if (apThis->u8 == hPlayer)
	{
	float r4 = Calendar_GetHour(DAT_1458d0ac0);
	AIProcess_SetLastTimeProcessed(v1, r4 - 1.0f, 1);
	}
	}
	else
	{
	BGSProcedureFollowExecState_ProcessHigh(apThis, apArg1, (unsigned char)((unsigned char)auiArg2));
	}
	}
}
}   // namespace f4m_1406db4f0

// @f4 0x1406db5c0
// BGSProcedureFollowExecState::SaveGame   bgsprocedurefollow.cpp:2004
namespace f4m_1406db5d0 {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void BGSSaveGameBuffer_SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      BGSSaveGameBuffer_SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

struct TESForm {
  char formData[0x20];
};
extern void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer *, TESForm *, bool);
extern void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer *, const char *, bool);
struct TypeName;
extern const char *BSFixedString_QString(const TypeName *);
struct ProcedureItem {
  struct Methods {
    void (*baseMethods[23])();
    const TypeName *(*type)(ProcedureItem *);
    void (*save)(ProcedureItem *, BGSSaveFormBuffer *);
  } *methods;
};
struct ProcedureState {
  struct Methods {
    void (*baseMethods[6])();
    void (*save)(ProcedureState *, BGSSaveFormBuffer *, void *);
  } *methods;
};
struct HandleRef {
  virtual ~HandleRef();
  virtual void DeleteThis();
  long referenceCount;
  void release() {
    if (!(_InterlockedDecrement(&referenceCount) & 0x3ff))
      DeleteThis();
  }
};
struct ObjectReference : TESForm {
  HandleRef handle;
};
struct ResolvedReference {
  ObjectReference *value;
  ResolvedReference(ObjectReference *p) : value(p) {}
  void release() {
    ObjectReference *old = value;
    if (old)
      old->handle.release();
  }
};
struct ReferenceHandle {
  unsigned value;
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer(const ReferenceHandle &, ObjectReference *&);

struct SavedPath {
  virtual ~SavedPath();
  long references;
  static void release(SavedPath *p) {
    if (p && !_InterlockedDecrement(&p->references))
      delete p;
  }
};
struct PathingStreamSaveGame {
  struct Methods {
    void *baseMethods[12];
    void (*writePath)(PathingStreamSaveGame *, SavedPath **);
    void (*writeLocation)(PathingStreamSaveGame *, const void *);
  } *methods;
  BGSSaveFormBuffer *buffer;
};
extern void PathingStreamSaveGame_ctor(PathingStreamSaveGame *, BGSSaveFormBuffer *);
extern void PathingStreamSaveGame_dtor(PathingStreamSaveGame *);

struct BGSProcedureFollowExecState {
  void *methods;
  ReferenceHandle followHandle;
  ProcedureItem *target, *location, *destination;
  SavedPath *path;
  void *followData;
  SavedPath *previousPath;
  char savedLocation[0x14];
  float delay, distance, speed, timer;
  char followState[4];
  bool flags[6];
  void SaveGame(BGSSaveFormBuffer *out, void *context) const;
};
// src: RTTI BGSProcedureFollowExecState, save virtual
void BGSProcedureFollowExecState::SaveGame(BGSSaveFormBuffer *out,
                                           void *) const {
  bool hasTarget = target != 0, hasLocation = location != 0,
       hasDestination = destination != 0;
  {
    ReferenceHandle handle = followHandle;
    ObjectReference *ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, ref);
    ResolvedReference resolved(ref);
    BGSSaveGameBuffer_SaveFormID(out, resolved.value, false);
    resolved.release();
  }
  out->SaveData(&hasTarget, sizeof(hasTarget));
  if (hasTarget) {
    BGSSaveGameBuffer_SaveString(out, BSFixedString_QString(target->methods->type(target)), false);
    target->methods->save(target, out);
  }
  out->SaveData(&hasLocation, sizeof(hasLocation));
  if (hasLocation) {
    BGSSaveGameBuffer_SaveString(out, BSFixedString_QString(location->methods->type(location)), false);
    location->methods->save(location, out);
  }
  out->SaveData(&hasDestination, sizeof(hasDestination));
  if (hasDestination) {
    BGSSaveGameBuffer_SaveString(out, BSFixedString_QString(destination->methods->type(destination)),
                  false);
    destination->methods->save(destination, out);
  }
  out->SaveData(&distance, sizeof(distance));
  out->SaveData(&speed, sizeof(speed));
  out->SaveData(&timer, sizeof(timer));
  PathingStreamSaveGame archive;
  PathingStreamSaveGame_ctor(&archive, out);
  SavedPath *first = path;
  if (first)
    _InterlockedIncrement(&first->references);
  archive.methods->writePath(&archive, &first);
  out->SaveData(&flags[0], sizeof(flags[0]));
  out->SaveData(&flags[1], sizeof(flags[1]));
  out->SaveData(&flags[2], sizeof(flags[2]));
  out->SaveData(&flags[3], sizeof(flags[3]));
  out->SaveData(&flags[4], sizeof(flags[4]));
  SavedPath *previous = previousPath;
  if (previous)
    _InterlockedIncrement(&previous->references);
  archive.methods->writePath(&archive, &previous);
  SavedPath::release(previous);
  archive.methods->writeLocation(&archive, &savedLocation);
  out->SaveData(&delay, sizeof(delay));
  out->SaveData(&flags[5], sizeof(flags[5]));
  SavedPath::release(first);
  PathingStreamSaveGame_dtor(&archive);
}
}   // namespace f4m_1406db5d0

// @f4 0x1406db9a0
// BGSProcedureFollowExecState::LoadGame   bgsprocedurefollow.cpp:2056
namespace f4m_1406db9b0 {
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

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class TESObjectREFR;

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
    bool LoadFormID(uint32_t& formID);
    void BGSLoadGameBuffer_LoadStringA(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IPackageDataAIWorldLocationHandleBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    IPackageData* GetByUID(uint8_t uid) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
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

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: RTTI (PathingRequest)
class PathingRequest : public BSPathingRequest
{
};

// src: RTTI (BSPathingSolution)
class BSPathingSolution
{
public:
    virtual ~BSPathingSolution();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSActorPathingMessageQueue)
class BSActorPathingMessageQueue
{
public:
    BSActorPathingMessageQueue* BSActorPathingMessageQueue_ctor();                 // constructor
    void* BSActorPathingMessageQueue_scalar_deleting_destructor(uint32_t flags);                          // scalar deleting destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { BSActorPathingMessageQueue_scalar_deleting_destructor(1); }

    volatile long m_refCount;   // 00
    uint8_t pad04[0x38 - 0x04];
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    __forceinline BSTSmartPointer& operator=(T* pointer)
    {
        T* old = m_pointer;
        if (pointer != old) {
            if (pointer)
                _InterlockedIncrement(&pointer->m_refCount);
            m_pointer = pointer;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                old->Destroy();
        }
        return *this;
    }

    template <class U>
    BSTSmartPointer& operator=(const BSTSmartPointer<U>& other)
    {
        return *this = static_cast<T*>(other.m_pointer);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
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
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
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

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (BSPathManager)
class BSPathManager
{
public:
    static BSPathManager* QInstance();
    bool BuildPath(const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSActorPathingMessageQueue>& queue, bool async);
};

extern bool DAT_14373dc60;      // allows the target-not-following path

// src: PC_PDB_2019 (CompanionWarpUtil)
struct CompanionWarpUtil
{
    uint8_t pad00[0x0c];
};

// src: PC_PDB_2019 (BGSProcedureFollowExecState)
class BGSProcedureFollowExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*);

    // src: reasoned name (sets TargetNotFollowingPath and starts the path build)
    __forceinline void SetTargetNotFollowingPath(bool value)
    {
        bool& current = TargetNotFollowingPath;
        if (current != value && current) {
            ClearTargetNotFollowingPathData();
            fDelayUntilMove = FLT_MAX;
        }
        current = value;
        if (value && spTargetNotFollowingPathRequest.m_pointer && !spTargetNotFollowingPathNextPath.m_pointer) {
            void* memory = GetMemoryManager().Allocate(sizeof(BSActorPathingMessageQueue), 0, false);
            BSActorPathingMessageQueue* queue = 0;
            if (memory)
                queue = static_cast<BSActorPathingMessageQueue*>(memory)->BSActorPathingMessageQueue_ctor();
            spTargetNotFollowingPathBuildingQueue = queue;
            BSTSmartPointer<BSPathingRequest> request(spTargetNotFollowingPathRequest);
            BSPathManager::QInstance()->BuildPath(request, spTargetNotFollowingPathBuildingQueue, true);
            request.Release();
        }
    }

protected:
    void ClearTargetNotFollowingPathData();

public:
    BSPointerHandle<TESObjectREFR> hTarget;                                             // 08
    const IAIWorldLocation* pEndWhenFollowerAtLocation;                                 // 10
    const IAIWorldLocation* pEndWhenLeaderAtLocation;                                   // 18
    const IAIWorldLocation* pEndWhenLeaderLeavesLocation;                               // 20
    BSTSmartPointer<PathingRequest> spRequest;                                          // 28
    BSTSmartPointer<BSActorPathingMessageQueue> spTargetNotFollowingPathBuildingQueue;  // 30
    BSTSmartPointer<PathingRequest> spTargetNotFollowingPathRequest;                    // 38
    BSTSmartPointer<BSPathingSolution> spTargetNotFollowingPathNextPath;                // 40
    CompanionWarpUtil WarpUtil;                                                         // 48
    float SpliceParameter;                                                              // 54
    float fPursueTimer;                                                                 // 58
    float fFollowRadiusMin;                                                             // 5c
    float fFollowRadiusMax;                                                             // 60
    float fDelayUntilMove;                                                              // 64
    bool bNeedLOS;                                                                      // 68
    bool bAccompany;                                                                    // 69
    bool bOnlyNeedLOS;                                                                  // 6a
    bool bWarnToLeave;                                                                  // 6b
    bool bProtectLeader;                                                                // 6c
    bool TargetNotFollowingPath;                                                        // 6d
};

// src: reasoned name (exchanges two values)
template <class T>
inline void Swap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// src: PC_PDB_2019 0x1406db9b0
void BGSProcedureFollowExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasEndWhenFollowerAtLocation = false;
    bool bhasEndWhenLeaderAtLocation = false;
    bool bhasEndWhenLeaderLeavesLocation = false;
    apLoadGameBuffer->LoadFormID(hTarget);
    apLoadGameBuffer->LoadDataEndian(&bhasEndWhenFollowerAtLocation, sizeof(bhasEndWhenFollowerAtLocation), sizeof(bhasEndWhenFollowerAtLocation));
    if (bhasEndWhenFollowerAtLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pEndWhenFollowerAtLocation = location;
        string.BSFixedString_dtor();
    }
    apLoadGameBuffer->LoadDataEndian(&bhasEndWhenLeaderAtLocation, sizeof(bhasEndWhenLeaderAtLocation), sizeof(bhasEndWhenLeaderAtLocation));
    if (bhasEndWhenLeaderAtLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pEndWhenLeaderAtLocation = location;
        string.BSFixedString_dtor();
    }
    apLoadGameBuffer->LoadDataEndian(&bhasEndWhenLeaderLeavesLocation, sizeof(bhasEndWhenLeaderLeavesLocation), sizeof(bhasEndWhenLeaderLeavesLocation));
    if (bhasEndWhenLeaderLeavesLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pEndWhenLeaderLeavesLocation = location;
        string.BSFixedString_dtor();
    }
    apLoadGameBuffer->LoadDataEndian(&fPursueTimer, sizeof(fPursueTimer), sizeof(fPursueTimer));
    apLoadGameBuffer->LoadDataEndian(&fFollowRadiusMin, sizeof(fFollowRadiusMin), sizeof(fFollowRadiusMin));
    apLoadGameBuffer->LoadDataEndian(&fFollowRadiusMax, sizeof(fFollowRadiusMax), sizeof(fFollowRadiusMax));
    PathingStreamLoadGame stream;
    stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest;
    stream.Stream().ReadRequest(sprequest);
    spRequest = sprequest;
    apLoadGameBuffer->LoadDataEndian(&bNeedLOS, sizeof(bNeedLOS), sizeof(bNeedLOS));
    apLoadGameBuffer->LoadDataEndian(&bAccompany, sizeof(bAccompany), sizeof(bAccompany));
    apLoadGameBuffer->LoadDataEndian(&bOnlyNeedLOS, sizeof(bOnlyNeedLOS), sizeof(bOnlyNeedLOS));
    apLoadGameBuffer->LoadDataEndian(&bWarnToLeave, sizeof(bWarnToLeave), sizeof(bWarnToLeave));
    apLoadGameBuffer->LoadDataEndian(&bProtectLeader, sizeof(bProtectLeader), sizeof(bProtectLeader));
    stream.Stream().ReadRequest(sprequest);
    spTargetNotFollowingPathRequest = sprequest;
    stream.Stream().ReadSolution(spTargetNotFollowingPathNextPath);
    apLoadGameBuffer->LoadDataEndian(&SpliceParameter, sizeof(SpliceParameter), sizeof(SpliceParameter));
    apLoadGameBuffer->LoadDataEndian(&TargetNotFollowingPath, sizeof(TargetNotFollowingPath), sizeof(TargetNotFollowingPath));
    SetTargetNotFollowingPath(TargetNotFollowingPath && DAT_14373dc60);
    if (fFollowRadiusMin > fFollowRadiusMax)
        Swap(fFollowRadiusMin, fFollowRadiusMax);
    sprequest.Release();
    stream.PathingStreamLoadGame_dtor();
}
}   // namespace f4m_1406db9b0

// @f4 0x1406dbf00
// BGSProcedureFollowExecState::InitLoadGame   bgsprocedurefollow.cpp:2129
namespace f4m_1406dbf10 {
class ActorProcess;
class Actor
{
public:
    unsigned char actorState[0x300];
    ActorProcess* currentProcess;
};
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion();
private:
    unsigned char loadState[0x20];
};
class BGSLoadFormData
{
public:
    Actor* GetActor();
    unsigned char formState[0x20];
    uint16_t flags;
    bool SkipActorInitialization() const { return ((flags >> 5) & 1) != 0; }
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {};
class IAIWorldLocation
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void InitLoadGame(BGSLoadFormBuffer*) const;
};
class CompanionWarpUtil
{
public:
    void Initialize(unsigned int, float, unsigned int, bool);
    unsigned char state[12];
};
class TESObjectREFR;
template<unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle
{
public:
    unsigned int value;
};
template<class T, class Handle>
class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

extern void AIProcess_SetFollowTarget(ActorProcess*, const ReferenceHandle&);
extern unsigned int DAT_14373dd50;
extern float DAT_14373dd68;

class IProcedureTreeExecState
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void InitLoadGame(BGSLoadFormBuffer*);
};
template<class Item, class Base> class BGSTypedItem : public Base {};

class BGSProcedureFollowExecState : public BGSTypedItem<BGSProcedureFollowExecState, IProcedureTreeExecState>
{
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    ReferenceHandle hTarget;
    const IAIWorldLocation* pEndWhenFollowerAtLocation;
    const IAIWorldLocation* pEndWhenLeaderAtLocation;
    const IAIWorldLocation* pEndWhenLeaderLeavesLocation;
    void* spRequest;
    void* spTargetNotFollowingPathBuildingQueue;
    void* spTargetNotFollowingPathRequest;
    void* spTargetNotFollowingPathNextPath;
    CompanionWarpUtil WarpUtil;
};

// src: PC_PDB_2019 0x1406dbf10
void BGSProcedureFollowExecState::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (!apLoadGameBuffer->SkipActorInitialization())
    {
        Actor* actor = apLoadGameBuffer->GetActor();
        if (actor && actor->currentProcess)
        {
            ReferenceHandle target = hTarget;
            AIProcess_SetFollowTarget(actor->currentProcess, target);
        }
    }
    WarpUtil.Initialize(DAT_14373dd50, DAT_14373dd68, 150, true);
    if (pEndWhenFollowerAtLocation)
        pEndWhenFollowerAtLocation->InitLoadGame(apLoadGameBuffer);
    if (pEndWhenLeaderAtLocation)
        pEndWhenLeaderAtLocation->InitLoadGame(apLoadGameBuffer);
    if (pEndWhenLeaderLeavesLocation)
        pEndWhenLeaderLeavesLocation->InitLoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1406dbf10

// @f4 0x1406deaf0
// BGSProcedureFollowExecState::SetTargetNotFollowingPath   bgsprocedurefollow.cpp:1786
namespace f4m_1406deb00 {
extern "C" void BGSProcedureFollowExecState_ClearTargetNotFollowingPathData(void* self);

extern "C" void BGSProcedureFollowExecState_SetTargetNotFollowingPath(void* self, uint8_t value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t old = p[0x6D];
    if (old != value && old != 0) {
        BGSProcedureFollowExecState_ClearTargetNotFollowingPathData(self);
        *reinterpret_cast<uint32_t*>(p + 0x64) = 0x7F7FFFFF;
        p[0x6D] = value;
        return;
    }
    p[0x6D] = value;
}
}   // namespace f4m_1406deb00

// @f4 0x1406deb40
// BGSProcedureFollowExecState::ClearTargetNotFollowingPathData   bgsprocedurefollow.cpp:1799
namespace f4m_1406deb50 {
extern "C" void BSActorPathingMessageQueue_scalar_deleting_destructor(void* self, uint32_t flag);
extern "C" void BSPathingSolution_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* other);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_1406deb50 {
    volatile long refCount;
};

struct RefCounted8_1406deb50 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_1406deb50 {
    uint8_t unk00[0x28];
    uint8_t* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    uint8_t unk48[0xc];
    uint32_t unk54;
};

extern "C" void BGSProcedureFollowExecState_ClearTargetNotFollowingPathData(Cls_1406deb50* self)
{
    void* p30 = self->unk30;
    if (p30 != nullptr) {
        self->unk30 = nullptr;
        RefCounted_1406deb50* rc = static_cast<RefCounted_1406deb50*>(p30);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSActorPathingMessageQueue_scalar_deleting_destructor(p30, 1);
        }
    }

    void* p38 = self->unk38;
    if (p38 != nullptr) {
        self->unk38 = nullptr;
        RefCounted8_1406deb50* rc = static_cast<RefCounted8_1406deb50*>(p38);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p38);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p38, 1);
        }
    }

    void* p40 = self->unk40;
    if (p40 != nullptr) {
        self->unk40 = nullptr;
        RefCounted_1406deb50* rc = static_cast<RefCounted_1406deb50*>(p40);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSPathingSolution_dtor(p40);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p40, false);
        }
    }

    uint8_t* p28 = self->unk28;
    self->unk54 = 0xff7fffffU;
    if (p28 != nullptr) {
        *reinterpret_cast<uint32_t*>(p28 + 0x90) = 0;
        uint8_t* p28b = self->unk28;
        *(p28b + 0x13a) = 0;
    }
}
}   // namespace f4m_1406deb50

// @f4 0x1406defb0
// BGSProcedureFollowExecState::CheckForPlayerFollowerWarping   bgsprocedurefollow.cpp:1872
namespace f4m_1406defc0 {
extern "C" bool CompanionWarpUtil_UpdateTrackerAndCheckIfReadyToRun(void* self);
extern "C" void CompanionWarpUtil_Initialize(void* self, int a, float b, int c, uint8_t d);
extern "C" bool CompanionWarpUtil_CheckDistancesWarpRequest(void* self, void* a, void* b, int c);
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" int DAT_14373dd50;
extern "C" float DAT_14373dd68;

struct Cls_1406defc0 {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x18];
};

struct RefCounted_1406defc0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void BGSProcedureFollowExecState_CheckForPlayerFollowerWarping(Cls_1406defc0* self, void* a, void* b)
{
    if (b == TESObjectREFR_pPlayerRefr) {
        if (CompanionWarpUtil_UpdateTrackerAndCheckIfReadyToRun(&self->unk30[0x18])) {
            CompanionWarpUtil_Initialize(&self->unk30[0x18], DAT_14373dd50, DAT_14373dd68, 0x96, 0);
            if (CompanionWarpUtil_CheckDistancesWarpRequest(&self->unk30[0x18], a, b, 0)) {
                void* ptr = self->unk28;
                if (ptr != nullptr) {
                    self->unk28 = nullptr;
                    RefCounted_1406defc0* rc = static_cast<RefCounted_1406defc0*>(ptr);
                    if (_InterlockedDecrement(&rc->refCount) == 0) {
                        void** vtbl = *reinterpret_cast<void***>(rc);
                        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1406defc0

// @f4 0x1406df070
// <lambda_097edaa3bc65ef2b317bce16a8c86e33>::operator()   aiprocess.h:1380
namespace f4m_1406df080 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_097edaa3_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406df080

// @f4 0x1406df0a0
// <lambda_6c11690d7437b6afa021caddd9c9caf6>::operator()   aiprocess.h:1395
namespace f4m_1406df0b0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_6c11690d_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406df0b0

// @f4 0x1406df6f0
// UnitTestBGSProcedureFollow   bgsprocedurefollow.cpp:2176
namespace f4m_1406df700 {
// A string as the registry keys it (a pointer to pooled text).
struct DF700Name {
    void* data;
};

// An object made by a factory (deleted through its virtual destructor).
class DF700Object {
public:
    virtual ~DF700Object();
};

// A factory filed in the registry: slot 1 makes an object.
class DF700Factory {
public:
    virtual void Unk00();
    virtual DF700Object* Create();  // 1
};

// One registry entry (24 bytes): its key, factory and chain link.
struct DF700Entry {
    const void* key;            // 00
    DF700Factory* factory;      // 08
    DF700Entry* next;           // 10
};

// The factory registry.
struct DF700Registry {
    char unk0000[0x0C];          // 0000
    uint32_t capacity;           // 000C
    char unk0010[0x08];          // 0010
    DF700Entry* sentinel;        // 0018
    char unk0020[0x1800];        // 0020
    DF700Entry* entries;         // 1820
};

extern DF700Name BGSProcedureTyped_ProcedureTypeName;   // the first registered type name
extern DF700Name BGSProcedureTyped_ProcedureTypeName_2;   // the second registered type name

DF700Registry* BSTSingletonImplicit_QInstance_2();                                        // the factory registry
void BSCRC32_GenerateCRC(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

// The registry entry filed under a key, or NULL.
__forceinline DF700Entry* DF700Find(DF700Registry* registry, const DF700Name& key)
{
    DF700Entry* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key.data, 0);
    DF700Entry* entries = registry->entries;
    if (entries) {
        DF700Entry* entry = &entries[hash & (registry->capacity - 1)];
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
__forceinline DF700Object* DF700Make(DF700Registry* registry, const DF700Name& name)
{
    DF700Object* object = NULL;
    DF700Entry* entry = DF700Find(registry, name);
    if (entry && entry->factory) {
        object = entry->factory->Create();
    }
    return object;
}

// src: reasoned name (touches two registered types; the real name is not known yet).
// Makes and at once deletes one object of each of the two registered types.
void UnitTestBGSProcedureFollow()
{
    delete DF700Make(BSTSingletonImplicit_QInstance_2(), BGSProcedureTyped_ProcedureTypeName);
    delete DF700Make(BSTSingletonImplicit_QInstance_2(), BGSProcedureTyped_ProcedureTypeName_2);
}
}   // namespace f4m_1406df700

// @f4 0x1406df830
// <lambda_928e009228dc5f501e463c64bae93111>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406df840 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_928e0092_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406df840

// @f4 0x1406df8b0
// <lambda_4de2c0ddd191dc4e2133c651f3e43814>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406df8c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_4de2c0dd_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406df8c0

// @f4 0x1406df9a0
// <lambda_5b5aa13db0aa688305a7048d1777f1db>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406df9b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5b5aa13d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406df9b0

// @f4 0x1406df9c0
// <lambda_5b5aa13db0aa688305a7048d1777f1db>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406df9d0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_5b5aa13d(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406df9d0

// @f4 0x1406dfa10
// <lambda_aa7cdf15551c01d078a3204159f09457>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406dfa20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_aa7cdf15_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406dfa20

// @f4 0x1406dfa60
// <lambda_aa7cdf15551c01d078a3204159f09457>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406dfa70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_aa7cdf15(ManagedObject* const& object)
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
}   // namespace f4m_1406dfa70

// @f4 0x1406dfae0
// <lambda_158cdf1cbb377a0c02502b60bd7935dc>::operator()   aiprocess.h:1441
namespace f4m_1406dfaf0 {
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
int lambda_158cdf1c_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406dfaf0

// @f4 0x1406dfb20
// <lambda_59cf52072bb15a967a4055fee1ae954c>::operator()   aiprocess.h:1453
namespace f4m_1406dfb30 {
void BSTArray_Add_2(void* apArg1);

int lambda_59cf5207_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406dfb30

// @f4 0x1406dfb60
// <lambda_c556db2eb31b1da49257a1c3ccd7f01c>::operator()   aiprocess.h:1441
namespace f4m_1406dfb70 {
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
int lambda_c556db2e_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406dfb70

// @f4 0x1406dfc00
// CombatManager::ForEachCombatGroupTargetingActor<`anonymous namespace'::EnterIntoCombatToProtectLeaderFunctor>   combatmanager.h:183
namespace f4m_1406dfc10 {
struct Item;

struct Container {
    uint8_t pad0[0x10];
    Item** items;
    uint8_t pad18[0x2];
    uint16_t count;
};

bool CombatGroup_IsTarget(Item* item, void* arg);
int EnterIntoCombatToProtectLeaderFunctor_op_call(void* visitor, Item* item);

int CombatManager_ForEachCombatGroupTargetingActor(Container* self, void* visitor, void* arg)
{
    int result = 1;
    for (uint32_t i = 0; i < self->count; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = self->items[i];
        if (item && CombatGroup_IsTarget(item, arg))
        {
            result = EnterIntoCombatToProtectLeaderFunctor_op_call(visitor, item);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_1406dfc10

// @f4 0x1406dfcd0
// AutoRegisterCreator<BGSProcedureFollow,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureFollow,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406dfce0 {
class BGSProcedureFollow;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollow, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureFollow, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureFollow, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollow, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureFollow, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollow, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406dfce0

// @f4 0x1406dfd20
// AutoRegisterCreator<BGSProcedureFollowTo,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureFollowTo,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406dfd30 {
class BGSProcedureFollowTo;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowTo, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureFollowTo, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureFollowTo, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowTo, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureFollowTo, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowTo, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406dfd30

// @f4 0x1406dfd70
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollow,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollow,IProcedure>,BSTCr   bstfactory.h:205
namespace f4m_1406dfd80 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf5000;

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
    object->vtable = &DAT_142cf5000;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_2(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406dfd80

// @f4 0x1406dfdc0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowTo,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowTo,IProcedure>,B   bstfactory.h:205
namespace f4m_1406dfdd0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf50a0;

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
    object->vtable = &DAT_142cf50a0;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_2(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406dfdd0

// @f4 0x1406dfe20
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>
namespace f4m_1406dfe30 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureFollowParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406dfe30 {
    ParamArray_1406dfe30()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1406dfe30();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406dfe30 {
    ParamList_1406dfe30() { flag = false; }

    ParamArray_1406dfe30 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406dfe30  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406dfe30

// @f4 0x1406dfe70
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>
namespace f4m_1406dfe80 {
struct ProcedureCondition;
struct ProcedureParameter;

struct ConditionList
{
    ProcedureCondition* entries;
    uint32_t count;

    ConditionList() throw();
};

struct ConditionLock
{
    uint32_t state;
    uint32_t ownerThread;

    ConditionLock() throw();
};

void BSTArrayHeapAllocator_ctor(ConditionList* conditions) throw();
void BSTArrayBase_ctor(ConditionLock* lock) throw();

inline ConditionList::ConditionList() throw()
{
    BSTArrayHeapAllocator_ctor(this);
}

inline ConditionLock::ConditionLock() throw()
{
    BSTArrayBase_ctor(this);
}

struct ProcedureConditions
{
    ConditionList list;
    ConditionLock lock;
    bool enabled;

    ProcedureConditions() throw() : enabled(false) {}
};

class BGSProcedureBase
{
public:
    virtual void Execute();

    ProcedureConditions conditions;
    uint32_t parameterCount;
    ProcedureParameter* parameters;

    BGSProcedureBase() throw() : parameterCount(0), parameters(0) {}
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFollowToParamTypes[];

template <class Base, const BGSProcedureParamInfo* ParameterTypes>
class BGSProcedureTyped : public Base
{
public:
    BGSProcedureTyped() throw() {}
    BGSProcedureTyped* BGSProcedureTyped_ctor();
};

template <>
BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>*
BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::BGSProcedureTyped_ctor()
{
    this->BGSProcedureTyped::BGSProcedureTyped();
    return this;
}
}   // namespace f4m_1406dfe80

// @f4 0x1406dff30
// BGSProcedureFollow::BGSProcedureFollow   bgsprocedurefollow.h:67
namespace f4m_1406dff40 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureFollow)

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
class BGSProcedureFollow : public BGSProcedureBase
{
public:
    BGSProcedureFollow();
};

BGSProcedureFollow::BGSProcedureFollow()
{
}
}   // namespace f4m_1406dff40

// @f4 0x1406dff80
// BGSProcedureFollowTo::BGSProcedureFollowTo   bgsprocedurefollow.h:95
namespace f4m_1406dff90 {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* apBase);

struct ProcedureParamsArray
{
    BSTArrayHeapAllocator kAlloc;
    BSTArrayBase kBase;

    ProcedureParamsArray()
    {
        BSTArrayHeapAllocator_ctor(&kAlloc);
        BSTArrayBase_ctor(&kBase);
    }
};

struct ProcedureSub28
{
    uint32_t uiField28;
    void* pField30;
    ProcedureSub28() : uiField28(0), pField30(nullptr) {}
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : bFlag20(false) {}
    virtual ~BGSProcedureBase();

    ProcedureParamsArray kParams;
    bool bFlag20;
    uint32_t uiUnk24;
    ProcedureSub28 kSub28;
};

class BGSProcedureFollowTo : public BGSProcedureBase
{
public:
    BGSProcedureFollowTo();
    virtual ~BGSProcedureFollowTo();

    bool bProtectLeader;
};

// src: PC_PDB_2019 0x1406dff90
BGSProcedureFollowTo::BGSProcedureFollowTo()
    : bProtectLeader(false)
{
}
}   // namespace f4m_1406dff90

// @f4 0x1406e0190
// `anonymous namespace'::EnterIntoCombatToProtectLeaderFunctor::operator()   bgsprocedurefollow.cpp:593
namespace f4m_1406e01a0 {
// src: PC_PDB_2019 0x1406e01a0

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

class NiRefObject
{
public:
	virtual ~NiRefObject();       // 0x00
	virtual void DeleteThis();    // 0x08
	long m_uiRefCount;            // 0x08

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

class BSHandleRefObject : public NiRefObject
{
};

// The handle-carrying base subobject sits at 0x20.
class ActorBaseObject
{
public:
	virtual void Unk_00();
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
};

class Actor : public ActorBaseObject, public BSHandleRefObject
{
public:
	bool IsInCombatantFaction() const;
	bool AreCombatTargetsInCombatantFaction() const;
};

template <class T> class NiPointer
{
public:
	T* m_pObject;
};

template <unsigned int Index, unsigned int Age> class BSUntypedPointerHandle
{
public:
	unsigned int iBits;
};

template <class T, class Untyped> class BSPointerHandle
{
public:
	unsigned int iBits;
};

class HandleManager;

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
	static bool __declspec(noalias) GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

class AIProcess
{
public:
	bool EnterCombat(Actor* apTarget, Actor* apCombatant, Actor* apOther);
};

struct CombatMember
{
	BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle;   // 0x00
	unsigned int unk04;                                              // 0x04
	unsigned long long unk08;                                        // 0x08
	unsigned long long unk10;                                        // 0x10
};

class CombatMemberArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class CombatGroup
{
public:
	unsigned int uiGroupID;                                          // 0x00
	unsigned int uiGroupNum;                                         // 0x04
	unsigned long long unk08;                                        // 0x08
	unsigned long long unk10;                                        // 0x10
	unsigned long long unk18;                                        // 0x18
	CombatMemberArray MemberArray;                                   // 0x20
};

// PROCESS_TYPE_HIGH is the low value.
int Actor_GetProcessLevel(Actor* apActor);

namespace
{
	class EnterIntoCombatToProtectLeaderFunctor
	{
	public:
		BSContainer::ForEachResult operator()(CombatGroup* apGroup);

		Actor* pActor;        // 0x00
		AIProcess* pProc;     // 0x08
		bool bEntered;        // 0x10
	};
}

BSContainer::ForEachResult EnterIntoCombatToProtectLeaderFunctor::operator()(CombatGroup* apGroup)
{
	for (unsigned int i = 0; i < apGroup->MemberArray.size; ++i)
	{
		NiPointer<Actor> spActor;
		spActor.m_pObject = nullptr;
		BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle =
			static_cast<CombatMember*>(apGroup->MemberArray.data)[i].handle;
		BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spActor);
		Actor* pActor = spActor.m_pObject;
		if (pActor != nullptr)
		{
			if (Actor_GetProcessLevel(pActor) == 0
				&& (!pActor->IsInCombatantFaction() || !pActor->AreCombatTargetsInCombatantFaction())
				&& pProc->EnterCombat(this->pActor, pActor, nullptr))
			{
				bEntered = true;
				i = apGroup->MemberArray.size;
			}
			pActor->DecRefCount();
		}
	}
	return BSContainer::kContinue;
}
}   // namespace f4m_1406e01a0

// @f4 0x1406e0270
// AutoRegisterCreator<BGSProcedureFollow,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e0280 {
struct ProcedureCreator
{
    const void* dispatch;

    ProcedureCreator* AutoRegisterCreator_scalar_deleting_destructor(uint32_t flags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142c49d38[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

ProcedureCreator* ProcedureCreator::AutoRegisterCreator_scalar_deleting_destructor(uint32_t flags)
{
    dispatch = DAT_142c49d38;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406e0280

// @f4 0x1406e02c0
// AutoRegisterCreator<BGSProcedureFollowTo,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e02d0 {
class IProcedure;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterCreator<BGSProcedureFollowTo, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureFollowTo_BSTCreateFactoryManager_BSFixedString_IProcedure_256_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406e02d0

// @f4 0x1406e0310
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollow,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e0320 {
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
}   // namespace f4m_1406e0320

// @f4 0x1406e0360
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowTo,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e0370 {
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
}   // namespace f4m_1406e0370

// @f4 0x1406e03b0
// BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle,BGSPackageDataRef>::`scalar deleting destructor'
namespace f4m_1406e03c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49858;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPackageDataTypeCheck_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49858;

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
}   // namespace f4m_1406e03c0

// @f4 0x1406e0400
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>::`scalar deleting destructor'
namespace f4m_1406e0410 {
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
}   // namespace f4m_1406e0410

// @f4 0x1406e0460
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>::`scalar deleting destructor'
namespace f4m_1406e0470 {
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
}   // namespace f4m_1406e0470

// @f4 0x1406e04c0
// BGSTypedItem<BGSProcedureFollowExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406e04d0 {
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
}   // namespace f4m_1406e04d0

// @f4 0x1406e0510
// BSTDerivedCreator<BGSProcedureFollow,IProcedure>::`scalar deleting destructor'
namespace f4m_1406e0520 {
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
//   BSTDerivedCreator<BGSProcedureFollow, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureFollow_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e0520

// @f4 0x1406e0560
// BSTDerivedCreator<BGSProcedureFollowTo,IProcedure>::`scalar deleting destructor'
namespace f4m_1406e0570 {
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
//   BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureFollowTo_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e0570

// @f4 0x1406e05b0
// BGSProcedureFollow::`scalar deleting destructor'
namespace f4m_1406e05c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureFollow, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureFollow
{
public:
	virtual ~BGSProcedureFollow() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureFollow_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureFollow::BGSProcedureFollow_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureFollow::~BGSProcedureFollow();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e05c0

// @f4 0x1406e0610
// BGSProcedureFollowExecState::`scalar deleting destructor'
namespace f4m_1406e0620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureFollowExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureFollowExecState_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureFollowExecState_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406e0620

// @f4 0x1406e0670
// BGSProcedureFollowTo::`scalar deleting destructor'
namespace f4m_1406e0680 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureFollowTo, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureFollowTo
{
public:
	virtual ~BGSProcedureFollowTo() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureFollowTo_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureFollowTo::BGSProcedureFollowTo_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureFollowTo::~BGSProcedureFollowTo();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e0680

// @f4 0x1406e0810
// BSTDerivedCreator<BGSProcedureFollow,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e0820 {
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
}   // namespace f4m_1406e0820
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e0830
// BSTDerivedCreator<BGSProcedureFollowTo,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e0840 {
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
}   // namespace f4m_1406e0840
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e0850
// BGSProcedureFollow::GetAllowPreferredSpeed   bgsprocedurefollow.h:80
namespace f4m_1406e0860 {
// src: RTTI .?AVBGSProcedureFollow@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFollow {
public:
    virtual uint32_t BGSProcedureFollow_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureFollow_GetCanSucceed();  // vtable slot 21
    virtual bool BGSProcedureFollow_GetAllowPreferredSpeed();  // vtable slot 27
};

// Always answers false for this class.
bool BGSProcedureFollow::BGSProcedureFollow_GetAllowPreferredSpeed()
{
    return false;
}
}   // namespace f4m_1406e0860

// @f4 0x1406e0860
// BSTArray<CombatMember,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1406e0870 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt0Stride18(const uint64_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_1406e0870

// @f4 0x1406e0870
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::GetAt   nitarray.inl:144
namespace f4m_1406e0880 {
struct Object_1406e0880
{
    uint64_t* NiTArray_GetAt(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object_1406e0880::NiTArray_GetAt(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1406e0880

// @f4 0x1406e0880
// BGSProcedureFollow::GetCanSucceed   bgsprocedurefollow.h:79
namespace f4m_1406e0890 {
// src: RTTI .?AVBGSProcedureFollow@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFollow {
public:
    virtual uint32_t BGSProcedureFollow_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureFollow_GetCanSucceed();  // vtable slot 21
    virtual bool BGSProcedureFollow_GetAllowPreferredSpeed();  // vtable slot 27
};

// Always answers false for this class.
bool BGSProcedureFollow::BGSProcedureFollow_GetCanSucceed()
{
    return false;
}
}   // namespace f4m_1406e0890

// @f4 0x1406e0890
// BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle,BGSPackageDataRef>::GetDefaultTypeName   ipackagedata.h:148
namespace f4m_1406e08a0 {
// src: reasoned name

extern unsigned char kPackageDataRef2TypeName[];

void* BGSPackageDataTypeCheck_GetDefaultTypeName()
{
    return kPackageDataRef2TypeName;
}
}   // namespace f4m_1406e08a0

// @f4 0x1406e08a0
// BSPathingRequest::GetFaceTargetAtGoal   bspathingrequest.h:173
namespace f4m_1406e08b0 {
bool BSPathingRequest_GetFaceTargetAtGoal(const void* self)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x83) & 0xcu) != 0;
}
}   // namespace f4m_1406e08b0

// @f4 0x1406e08b0
// BSPathingGoal::GetGoalAngleToFace   bspathinggoal.h:120
namespace f4m_1406e08c0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

void BSPathingGoal_GetZAngle(Object*, void*, float);

void BSPathingGoal_GetGoalAngleToFace(Object* apThis, float afArg1)
{
	BSPathingGoal_GetZAngle(apThis, &apThis->k10, afArg1);
}
}   // namespace f4m_1406e08c0

// @f4 0x1406e08c0
// BSPathingRequest::GetGoalAngleToFace   bspathingrequest.h:174
namespace f4m_1406e08d0 {
struct FUN_1406e08d0_Target
{
    uint8_t data[0x10];
};

struct FUN_1406e08d0_Part
{
    void BSPathingGoal_GetZAngle(FUN_1406e08d0_Target* target, float amount);
    void Update(float amount) { BSPathingGoal_GetZAngle(&target, amount); }
    uint8_t              data[0x10];
    FUN_1406e08d0_Target target; // 0x10
};

// Reasoned: updates the part at 0x48 toward the target at 0x58.
struct FUN_1406e08d0_Owner
{
    void BSPathingRequest_GetGoalAngleToFace(float amount);

    uint8_t              unk00[0x48];
    FUN_1406e08d0_Part   part;   // 0x48 (its target at 0x58)
};

void FUN_1406e08d0_Owner::BSPathingRequest_GetGoalAngleToFace(float amount)
{
    part.Update(amount);
}
}   // namespace f4m_1406e08d0

// @f4 0x1406e08d0
// CombatGroup::GetMember   combatgroup.h:425
namespace f4m_1406e08e0 {
// A 32-bit id (copied by its own constructor, so it is returned through memory).
struct FUN_1406e08e0_Id
{
    FUN_1406e08e0_Id(const FUN_1406e08e0_Id& o) : value(o.value) {}
    uint32_t value;
};

struct FUN_1406e08e0_Entry
{
    FUN_1406e08e0_Id id;
    uint8_t          unk04[0x14];
};

// Reasoned: the id of entry i (24-byte entries at 0x20).
struct FUN_1406e08e0_Table
{
    FUN_1406e08e0_Id CombatGroup_GetMember(uint32_t index) const;

    uint8_t              unk00[0x20];
    FUN_1406e08e0_Entry* entries; // 0x20
};

FUN_1406e08e0_Id FUN_1406e08e0_Table::CombatGroup_GetMember(uint32_t index) const
{
    return entries[index].id;
}
}   // namespace f4m_1406e08e0

// @f4 0x1406e08f0
// ActorState::GetMoveMode   actorstate.h:100
namespace f4m_1406e0900 {
void ActorState_DoGetMoveMode();

void ActorState_GetMoveMode(void)
{
    ActorState_DoGetMoveMode();
    return;
}
}   // namespace f4m_1406e0900

// @f4 0x1406e0900
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406e0910 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFollowParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired(const void*, uint32_t index)
{
    return kProcedureFollowParamTypes_f[index].type;
}
}   // namespace f4m_1406e0910

// @f4 0x1406e0920
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406e0930 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFollowToParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired_2(const void*, uint32_t index)
{
    return kProcedureFollowToParamTypes_f[index].type;
}
}   // namespace f4m_1406e0930

// @f4 0x1406e0940
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::GetSize   nitarray.inl:53
namespace f4m_1406e0950 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

unsigned int NiTArray_GetSize(UnkObject* self) {
    return self->unk12;
}
}   // namespace f4m_1406e0950

// @f4 0x1406e0950
// BSPathingRequest::GetSoftGoalRadius   bspathingrequest.h:203
namespace f4m_1406e0960 {
extern "C" uint8_t BSPathingRequest_GetSoftGoalRadius(void* param_rcx);

uint8_t BSPathingRequest_GetSoftGoalRadius(void* param_rcx) {
    struct UnkStruct {
        uint8_t unk00[0x83];
        uint8_t field_83;
    };

    UnkStruct* self = (UnkStruct*)param_rcx;
    uint8_t val = self->field_83;
    bool result = ((val & 0x3) == 1);

    return (uint8_t)result;
}
}   // namespace f4m_1406e0960

// @f4 0x1406e0970
// BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle,BGSPackageDataRef>::GetTypeName   ipackagedata.h:143
namespace f4m_1406e0980 {
extern int DAT_145a05118;
extern unsigned char DAT_145a05110[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void QTypeS_2_destroy_str();

void* BGSPackageDataTypeCheck_GetTypeName()
{
    if ((DAT_145a05118 & 1) == 0)
    {
        DAT_145a05118 = DAT_145a05118 | 1;
        BSFixedString_ctor_2(DAT_145a05110, "Location");
        atexit_f(QTypeS_2_destroy_str);
    }
    return DAT_145a05110;
}
}   // namespace f4m_1406e0980

// @f4 0x1406e0a20
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406e0a30 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFollowParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedureFollowParamTypes_f[index].name;
}
}   // namespace f4m_1406e0a30

// @f4 0x1406e0a40
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406e0a50 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFollowToParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName_2(const void*, uint32_t index)
{
    return kProcedureFollowToParamTypes_f[index].name;
}
}   // namespace f4m_1406e0a50

// @f4 0x1406e0a60
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406e0a70 {
struct BGSProcedureParamInfo
{
    const char* name;    // 0x00
    uint64_t unk08;
    uint64_t unk10;
};

extern const BGSProcedureParamInfo DAT_14373daf8[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* BGSProcedureTyped_QExpectedParamType(const void* object, uint32_t index)
{
    return DAT_14373daf8[index].name;
}
}   // namespace f4m_1406e0a70

// @f4 0x1406e0a80
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406e0a90 {
extern "C" {
    extern void* DAT_14373db88[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_2(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373db88[index];
}
}   // namespace f4m_1406e0a90

// @f4 0x1406e0aa0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406e0ab0 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_14373daf8.
// src: reasoned (name unknown)
class Inner_1406e0ab0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406e0ab0 {
    Inner_1406e0ab0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406e0ab0 DAT_14373daf8[];

struct Object_1406e0ab0 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_1406e0ab0::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_14373daf8[a_index].object->Unk01();
}
}   // namespace f4m_1406e0ab0

// @f4 0x1406e0ac0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406e0ad0 {
// BGSProcedureTyped_QExpectedParamTypeName_2: calls virtual function 1 of the object in entry a_index of the table DAT_14373db88.
// src: reasoned (name unknown)
class Inner_1406e0ad0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406e0ad0 {
    Inner_1406e0ad0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406e0ad0 DAT_14373db88[];

struct Object_1406e0ad0 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_2(uint32_t a_index);
};

void Object_1406e0ad0::BGSProcedureTyped_QExpectedParamTypeName_2(uint32_t a_index)
{
    DAT_14373db88[a_index].object->Unk01();
}
}   // namespace f4m_1406e0ad0

// @f4 0x1406e0ae0
// BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle,BGSPackageDataRef>::QInstanceS   ipackagedata.h:153
namespace f4m_1406e0af0 {
class IPackageDataAIWorldLocationHandle;
class BGSPackageDataRef;

// src: RTTI
class IPackageDataTypeCheck
{
public:
    virtual ~IPackageDataTypeCheck();
};

// src: RTTI
template <class Interface, class Data>
class BGSPackageDataTypeCheck : public IPackageDataTypeCheck
{
public:
    BGSPackageDataTypeCheck() {}
    virtual ~BGSPackageDataTypeCheck();
};

typedef BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataRef> LocationRefCheck;

// The function's static checker and its "initialised" flag, written out because a static local cannot be
// bound to these addresses by name.
extern LocationRefCheck DAT_145a053e0;
extern uint32_t         DAT_145a053e8;

void QInstanceS_2_destroy_Instance();                       // destroys the checker at exit
int  atexit_f(void (*function)());     // atexit

// Returns the type check for world-location packages given a reference (built on first use).
IPackageDataTypeCheck* BGSPackageDataTypeCheck_QInstanceS()
{
    if (!(DAT_145a053e8 & 1))
    {
        DAT_145a053e8 |= 1;
        DAT_145a053e0.BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataRef>::BGSPackageDataTypeCheck();
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    return &DAT_145a053e0;
}
}   // namespace f4m_1406e0af0

// @f4 0x1406e0b50
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406e0b60 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFollowParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406e0b60

// @f4 0x1406e0b60
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406e0b70 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_2;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFollowToParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType_2() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::BGSProcedureTyped_QType_2() const
{
    return BGSProcedureTyped_ProcedureTypeName_2;
}
}   // namespace f4m_1406e0b70

// @f4 0x1406e0b70
// BGSTypedItem<BGSProcedureFollowExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406e0b80 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName;

class BGSProcedureFollowExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureFollowExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureFollowExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName;
}
}   // namespace f4m_1406e0b80

// @f4 0x1406e0b80
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406e0b90 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName[];

void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406e0b90

// @f4 0x1406e0b90
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406e0ba0 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];

void* BGSProcedureTyped_QTypeS_2()
{
    return BGSProcedureTyped_ProcedureTypeName_2;
}
}   // namespace f4m_1406e0ba0

// @f4 0x1406e0ba0
// BSPathingStream::Trait<BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount> >::Read   bspathingstream.h:331
namespace f4m_1406e0bb0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
};


void BSPathingStream_Trait_Read(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s14();
    return;
}
}   // namespace f4m_1406e0bb0

// @f4 0x1406e0bb0
// MovementParameters::SetParameters   movementparameters.h:117
namespace f4m_1406e0bc0 {
struct Point3_1406e0bc0
{
    float x;
    float y;
    float z;
};

struct Transform_1406e0bc0
{
    char pad00[0x10];
    Point3_1406e0bc0 position;
    float rotationX;
    float rotationY;
    float rotationZ;
    float scale;
};

void MovementParameters_SetParameters(Transform_1406e0bc0* transform, float rotX, float rotY, float rotZ, const Point3_1406e0bc0* position, float scale)
{
    transform->rotationX = rotX;
    transform->rotationY = rotY;
    transform->rotationZ = rotZ;
    transform->position = *position;
    transform->scale = scale;
}
}   // namespace f4m_1406e0bc0

// @f4 0x1406e0bf0
// BSPathingStream::Trait<BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount> >::Write   bspathingstream.h:330
namespace f4m_1406e0c00 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
};


void BSPathingStream_Trait_Write(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s13();
    return;
}
}   // namespace f4m_1406e0c00

// @f4 0x142a5ae70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a5ae80 {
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
}   // namespace f4m_142a5ae80

// @f4 0x142a5aea0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a5aeb0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a5aeb0

// @f4 0x142a5aeb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a5aec0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a5aec0

// @f4 0x142a5aec0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a5aed0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a5aed0

// @f4 0x142a5aed0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a5aee0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a5aee0

// @f4 0x142a5aee0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a5aef0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a5aef0

// @f4 0x142a5aef0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a5af00 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a5af00

// @f4 0x142a5af00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a5af10 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a5af10

// @f4 0x142a5af10
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5af20 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_3[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_3);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a5af20

// @f4 0x142a5af30
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5af40 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a5af40

// @f4 0x142a5af50
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5af60 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_3();

void init_ProcedureTypeName_3()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a5af60

// @f4 0x142a5af70
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5af80 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a5af80

// @f4 0x142a5af90
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5afa0 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a5afa0

// @f4 0x142a5afb0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureFollowExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5afc0 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a5afc0

// @f4 0x142a5afd0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5afe0 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a5afe0

// @f4 0x142a5aff0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5b000 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a5b000

// @f4 0x142a5b010
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5b020 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a5b020

// @f4 0x142a5b030
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5b040 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a5b040

// @f4 0x142a5b050
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5b060 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a5b060

// @f4 0x142a5b070
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5b080 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a5b080

// @f4 0x142a5b090
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5b0a0 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a5b0a0

// @f4 0x142a5b0b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5b0c0 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a5b0c0

// @f4 0x142a5b0d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5b0e0 {
extern unsigned char BGSTypedItem_TypeName_12[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_12();

void init_TypeName_12()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a5b0e0

// @f4 0x142a5b0f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a5b100 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a5b100

// @f4 0x142a5b110
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a5b120 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a5b120

// @f4 0x142a5b130
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142a5b140 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142a5b140

// @f4 0x142a5b150
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a5b160 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a5b160

// @f4 0x142a5b220
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a5b230 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a5b230

// @f4 0x142a5b400
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a5b410 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a5b410

// @f4 0x142a5b420
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a5b430 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a5b430

// @f4 0x142a5b6e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a5b6f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a5b6f0

// @f4 0x142a5b700
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a5b710 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a5b710

// @f4 0x142a5b720
// `dynamic initializer for 'kProcedureFollowParamTypes''   bgsprocedurefollow.cpp:106
namespace f4m_142a5b730 {
extern const char* DAT_14373db08;
extern const char* DAT_14373db20;
extern const char* DAT_14373db38;
extern const char* DAT_14373db50;
extern const char* DAT_14373db68;
extern int DAT_1458cd1b0;
extern int DAT_1458cd1c0;
extern int DAT_1458cd1d0;
extern unsigned char DAT_142c49c98[];
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142c49cf0[];
extern unsigned char DAT_14373db00;
extern unsigned char DAT_14373db18;
extern unsigned char DAT_14373db30;
extern unsigned char DAT_14373db48;
extern unsigned char DAT_14373db60;
extern unsigned char DAT_14373db78;
extern void* DAT_14373daf8;
extern void* DAT_14373db10;
extern void* DAT_14373db28;
extern void* DAT_14373db40;
extern void* DAT_14373db58;
extern void* DAT_14373db70;
extern void* DAT_1458cd1a8;
extern void* DAT_1458cd1b8;
extern void* DAT_1458cd1c8;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance_2();
void QInstanceS_2_destroy_Instance_3();
void QInstanceS_2_destroy_Instance_4();

void init_kProcedureFollowParamTypes()
{
    if ((DAT_1458cd1b0 & 1) == 0)
    {
        DAT_1458cd1b0 = DAT_1458cd1b0 | 1;
        DAT_1458cd1a8 = DAT_142c49c98;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    DAT_14373db00 = 1;
    DAT_14373daf8 = &DAT_1458cd1a8;
    DAT_14373db08 = "MinRadius";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    DAT_14373db18 = 1;
    DAT_14373db10 = &DAT_1458cd1c8;
    DAT_14373db20 = "MaxRadius";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    DAT_14373db28 = &DAT_1458cd1c8;
    DAT_14373db30 = 1;
    DAT_14373db38 = "GoToLeadersGoal";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373db48 = 0;
    DAT_14373db40 = &DAT_1458cd1b8;
    DAT_14373db50 = "RideHorseIfPossible";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373db58 = &DAT_1458cd1b8;
    DAT_14373db60 = 0;
    DAT_14373db68 = "NeedLOS";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373db70 = &DAT_1458cd1b8;
    DAT_14373db78 = 0;
}
}   // namespace f4m_142a5b730

// @f4 0x142a5b8e0
// `dynamic initializer for 'kProcedureFollowToParamTypes''   bgsprocedurefollow.cpp:146
namespace f4m_142a5b8f0 {
class BGSPackageDataBool;
class BGSPackageDataFloat;
class BGSPackageDataRef;
class IAITarget;
class IPackageDataAIWorldLocationHandle;


class PackageTypeInfo;
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck();
    virtual const PackageTypeInfo* GetInputType() const = 0;
    virtual const PackageTypeInfo* GetStorageType() const = 0;
};

template<class Input, class Storage>
class BGSPackageDataTypeCheck : public IPackageDataTypeCheck {
public:
    virtual const PackageTypeInfo* GetInputType() const;
    virtual const PackageTypeInfo* GetStorageType() const;
};

struct PackageParameter {
    const char* name;
    const IPackageDataTypeCheck* checker;
    bool required;
};

extern int atexit_f(void (*cleanup)());
extern PackageParameter kProcedureFollowToParamTypes_f[];

typedef BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef> AITargetRefTypeCheck;
extern AITargetRefTypeCheck DAT_1458cd1a8;
extern unsigned DAT_1458cd1b0;
extern void QInstanceS_2_destroy_Instance_4();

typedef BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataRef> AIWorldLocationHandleRefTypeCheck;
extern AIWorldLocationHandleRefTypeCheck DAT_145a053e0;
extern unsigned DAT_145a053e8;
extern void QInstanceS_2_destroy_Instance_5();

typedef BGSPackageDataTypeCheck<BGSPackageDataFloat, BGSPackageDataFloat> FloatTypeCheck;
extern FloatTypeCheck DAT_1458cd1c8;
extern unsigned DAT_1458cd1d0;
extern void QInstanceS_2_destroy_Instance_3();

typedef BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> BoolTypeCheck;
extern BoolTypeCheck DAT_1458cd1b8;
extern unsigned DAT_1458cd1c0;
extern void QInstanceS_2_destroy_Instance_2();

void init_kProcedureFollowToParamTypes()
{
    if (!(DAT_1458cd1b0 & 1)) {
        DAT_1458cd1b0 |= 1;
        new (&DAT_1458cd1a8) AITargetRefTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    kProcedureFollowToParamTypes_f[0].checker = &DAT_1458cd1a8;
    kProcedureFollowToParamTypes_f[0].required = true;

    kProcedureFollowToParamTypes_f[1].name = "EndLocation";
    if (!(DAT_145a053e8 & 1)) {
        DAT_145a053e8 |= 1;
        new (&DAT_145a053e0) AIWorldLocationHandleRefTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_5);
    }
    kProcedureFollowToParamTypes_f[1].checker = &DAT_145a053e0;
    kProcedureFollowToParamTypes_f[1].required = false;

    kProcedureFollowToParamTypes_f[2].name = "MinRadius";
    if (!(DAT_1458cd1d0 & 1)) {
        DAT_1458cd1d0 |= 1;
        new (&DAT_1458cd1c8) FloatTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    kProcedureFollowToParamTypes_f[2].checker = &DAT_1458cd1c8;
    kProcedureFollowToParamTypes_f[2].required = true;

    kProcedureFollowToParamTypes_f[3].name = "MaxRadius";
    if (!(DAT_1458cd1d0 & 1)) {
        DAT_1458cd1d0 |= 1;
        new (&DAT_1458cd1c8) FloatTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    kProcedureFollowToParamTypes_f[3].checker = &DAT_1458cd1c8;
    kProcedureFollowToParamTypes_f[3].required = true;

    kProcedureFollowToParamTypes_f[4].name = "GoToLeadersGoal";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureFollowToParamTypes_f[4].checker = &DAT_1458cd1b8;
    kProcedureFollowToParamTypes_f[4].required = true;

    kProcedureFollowToParamTypes_f[5].name = "RideHorseIfPossible";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureFollowToParamTypes_f[5].checker = &DAT_1458cd1b8;
    kProcedureFollowToParamTypes_f[5].required = false;

    kProcedureFollowToParamTypes_f[6].name = "NeedLOS";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureFollowToParamTypes_f[6].checker = &DAT_1458cd1b8;
    kProcedureFollowToParamTypes_f[6].required = false;
}
}   // namespace f4m_142a5b8f0

// @f4 0x142a5bb50
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a5bb60 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a053b4;
extern float DAT_145a053b8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a053b4 = fBS2HkScaleSC_f;
	DAT_145a053b8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a5bb60

// @f4 0x142a5bb80
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a5bb90 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a053a4;
extern float DAT_145a053a8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a053a4 = fHk2BSScaleSC;
	DAT_145a053a8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a5bb90

// @f4 0x142bba110
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bba120 {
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
void DestroyNiPtrArray_142bba120() {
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
}   // namespace f4m_142bba120

// @f4 0x142bba170
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bba180 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bba180

// @f4 0x142bba180
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bba190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bba190

// @f4 0x142bba190
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bba1a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bba1a0

// @f4 0x142bba1a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bba1b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bba1b0

// @f4 0x142bba1b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bba1c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bba1c0

// @f4 0x142bba1c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bba1d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bba1d0

// @f4 0x142bba1d0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bba1e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bba1e0

// @f4 0x142bba1e0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>::ProcedureTypeName''
namespace f4m_142bba1f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bba1f0

// @f4 0x142bba1f0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>::ProcedureTypeName''
namespace f4m_142bba200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bba200

// @f4 0x142bba200
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bba210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bba210

// @f4 0x142bba210
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bba220 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bba220

// @f4 0x142bba220
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureFollowExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bba230 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bba230

// @f4 0x142bba230
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bba240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bba240

// @f4 0x142bba240
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bba250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bba250

// @f4 0x142bba250
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bba260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bba260

// @f4 0x142bba260
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bba270 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bba270

// @f4 0x142bba270
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bba280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bba280

// @f4 0x142bba280
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bba290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bba290

// @f4 0x142bba290
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bba2a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bba2a0

// @f4 0x142bba2a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bba2b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bba2b0

// @f4 0x142bba2b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bba2c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bba2c0

// @f4 0x142bba2c0
// `BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle,BGSPackageDataRef>::QInstanceS'::`2'::`dynamic atexit destructor for 'Instance''
namespace f4m_142bba2d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_145a053e0;

void QInstanceS_2_destroy_Instance_5()
{
    DAT_145a053e0 = &DAT_142c49858;
}
}   // namespace f4m_142bba2d0

// @f4 0x142bba2d0
// `BGSProcedureFollow::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureFollow''
namespace f4m_142bba2e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureFollow_f;

void InitSDM_2_destroy_autoRegBGSProcedureFollow_2()
{
    autoRegBGSProcedureFollow_f = &DAT_142c49d38;
}
}   // namespace f4m_142bba2e0

// @f4 0x142bba2e0
// `BGSProcedureFollowTo::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureFollowTo''
namespace f4m_142bba2f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureFollowTo_f;

void InitSDM_2_destroy_autoRegBGSProcedureFollowTo_2()
{
    autoRegBGSProcedureFollowTo_f = &DAT_142c49d38;
}
}   // namespace f4m_142bba2f0
