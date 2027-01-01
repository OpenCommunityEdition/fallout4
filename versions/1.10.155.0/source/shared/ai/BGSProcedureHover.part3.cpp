#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <new>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1406e5170
// BGSProcedureHover::InitExecState   bgsprocedurehover.cpp:102
namespace f4m_1406e5180 {
extern "C" void BGSProcedureBase_AllocateLocation(void* self, void* a, uint32_t b, void* c);
extern "C" void BGSProcessContext_SetNodeFailed(void* self);

struct Cls_1406e5180 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void BGSProcedureHover_InitExecState(void* self, Cls_1406e5180* obj)
{
    void* rdi = obj->unk08;
    void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8);
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        if (reinterpret_cast<bool(*)(void*)>(vtbl[0x13])(rcx)) {
            return;
        }
    }
    BGSProcedureBase_AllocateLocation(self, obj, 0, reinterpret_cast<uint8_t*>(rdi) + 8);
    rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8);
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        if (reinterpret_cast<bool(*)(void*)>(vtbl[0x13])(rcx)) {
            return;
        }
    }
    BGSProcessContext_SetNodeFailed(obj);
}
}   // namespace f4m_1406e5180

// @f4 0x1406e51f0
// BGSProcedureHover::InitActorLocation   bgsprocedurehover.cpp:130
namespace f4m_1406e5200 {
class TESObjectCELL;
class TESWorldSpace;
class BGSPackageDataList;

enum FLY_STATE {
    FLY_STATE_NONE,
    FLY_STATE_TAKEOFF,
    FLY_STATE_CRUISING,
    FLY_STATE_HOVERING
};

class Actor;
struct ActorVtbl {
    void *pad0[0x460 / 8];
    void *(*GetFlightController)(Actor *);
    void *pad1[(0x638 - 0x468) / 8];
    float (*GetHeading)(const Actor *);
};

class TESObjectREFR {
public:
    void SetLocationOnReference(const NiPoint3 &arPoint);
    static void MoveRefToNewSpace(TESObjectREFR *apRef, TESObjectCELL *apInterior, TESWorldSpace *apWorld);
};
class Actor : public TESObjectREFR {
public:
    ActorVtbl *vtbl;
    void StartFlight(FLY_STATE aeState);
};

class TaskQueueInterface {
public:
    void QueueActorSetPosition(Actor *apActor, TESObjectCELL *apCell, const NiPoint3 &aLocation, float afHeading, bool abUpdatePitchRoll, bool aUpdate3dPosition);
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual float GetAngle() const;
    virtual const NiPoint3 &GetLocation() const;
    virtual TESObjectCELL *GetCell() const;
    virtual TESWorldSpace *GetWorldSpace() const;
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual bool HasAngle() const;
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual bool IsValid() const;
};

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    long uiRefCount;
};

template <class T> class BSTSmartPointer {
public:
    T *pObject;
    void reset() {
        T *pOld = pObject;
        if (pOld) {
            pObject = 0;
            if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
    }
};

class IPackageData {
public:
    virtual ~IPackageData();
    unsigned char flags;
};
class BGSPackageDataFloat : public IPackageData {
public:
    float fData;
};

struct BGSProcedureHoverExecState {
    void *vtable;
    const IAIWorldLocation *pLocation;
    BSTSmartPointer<BSIntrusiveRefCounted> spPath;
};

struct PackageContext {
    Actor *actor;
    void *package;
    BGSPackageDataList *data;
};
class BGSProcessContext {
public:
    PackageContext *package;
    BGSProcedureHoverExecState *state;
    BGSPackageDataList &Data() const { return *package->data; }
};

class BGSVisitProceduresInitActorLocation {
public:
    char pad[0x1f];
    bool bStop;
    bool bResult;
};

class BGSProcedureBase {
public:
    struct ParameterArray {
        void *entries;
        unsigned capacity;
        unsigned size;
        bool bPointerMode;
        IPackageData *BGSProcedureBase_ParameterArray_GetParam(unsigned aiIndex, BGSPackageDataList &aPackageDataList) const;
    };
    virtual ~BGSProcedureBase();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void InitExecState(BGSProcessContext &arContext) const;
    ParameterArray Parameters;
    float GetFloat(const BGSProcessContext &arContext, unsigned aiIndex, float afDefault) const {
        BGSPackageDataFloat *pParam = static_cast<BGSPackageDataFloat *>(Parameters.BGSProcedureBase_ParameterArray_GetParam(aiIndex, arContext.Data()));
        return pParam ? pParam->fData : afDefault;
    }
};

class BGSProcedureHover : public BGSProcedureBase {
public:
    char pad[0x38 - 0x20];
    virtual void InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const;
};

// src: PC_PDB_2019 0x1406e5200
void BGSProcedureHover::InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const {
    if (arVisitor.bStop) {
        arVisitor.bResult = false;
        return;
    }
    BGSProcedureHoverExecState *pState = arContext.state;
    if (!pState->pLocation || !pState->pLocation->IsValid())
        InitExecState(arContext);
    if (pState->pLocation && pState->pLocation->IsValid()) {
        Actor *pActor = arContext.package->actor;
        const IAIWorldLocation *pLocation = pState->pLocation;
        NiPoint3 elevatedPos = pLocation->GetLocation();
        elevatedPos.z += GetFloat(arContext, 1, 0.0f);
        pActor->SetLocationOnReference(elevatedPos);
        TESObjectCELL *pCell = pLocation->GetCell();
        TESWorldSpace *pWorld = pLocation->GetWorldSpace();
        float fHeading = pLocation->HasAngle() ? pLocation->GetAngle() : pActor->vtbl->GetHeading(pActor);
        TaskQueueInterface_pInstance->QueueActorSetPosition(pActor, pCell, elevatedPos, fHeading, false, false);
        pActor->StartFlight(FLY_STATE_HOVERING);
        TESObjectREFR::MoveRefToNewSpace(pActor, pCell, pWorld);
        pState->spPath.reset();
    }
}
}   // namespace f4m_1406e5200

// @f4 0x1406e53b0
// BGSProcedureHover::InitActorAnimPose   bgsprocedurehover.cpp:200
namespace f4m_1406e53c0 {
uint64_t Actor_DoesFly(uint64_t);
uint64_t Actor_StartFlight(uint64_t, uint32_t);
class DispatchInterface1406e53c0_66 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t BGSProcedureHover_InitActorAnimPose(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t callResult1 = Actor_DoesFly(value2);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value2 + 0x130);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    if ((value4 & 0x1c000) != 0xc000) {
        const uint64_t callResult2 = Actor_StartFlight(value2, 2);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x10);
        if (value7 == 0) {
            return callResult2;
        }
        *reinterpret_cast<uint64_t*>(value5 + 0x10) = 0;
        const uint32_t atomicValue9 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
        if (atomicValue9 != 0) {
            return callResult2;
        }
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value7);
        const uint64_t callResult3 = reinterpret_cast<DispatchInterface1406e53c0_66*>(value7)->Invoke(1);
        return callResult3;
    }
    const uint64_t callResult2 = Actor_StartFlight(value2, 3);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x10);
    if (value7 == 0) {
        return callResult2;
    }
    *reinterpret_cast<uint64_t*>(value5 + 0x10) = 0;
    const uint32_t atomicValue9 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue9 != 0) {
        return callResult2;
    }
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value7);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface1406e53c0_66*>(value7)->Invoke(1);
    return callResult3;
}
}   // namespace f4m_1406e53c0

// @f4 0x1406e5440
// BGSProcedureHover::Process   bgsprocedurehover.cpp:248
namespace f4m_1406e5450 {
// The target object, with the state word far into it.
struct Object
{
    unsigned char pad300[0x300];
    void* state;              // 0x300
};

// A helper object exposing a virtual test.
struct Helper
{
    void** vtable;            // 0x00
};

// The parameter pair.
struct Param
{
    Object** target;          // 0x00
    struct Holder* holder;    // 0x08
    unsigned char pad10[0x10];
};

struct Holder
{
    unsigned char pad08[8];
    Helper* helper;           // 0x08
};

// The procedure object.
struct Self
{
    void** vtable;            // 0x00
};

typedef bool (*HelperTest)(Helper* helper);
typedef void (*SelfSlot)(Self* self, Param* param);

extern "C" int32_t Actor_GetProcessLevel(Object* object);
extern "C" void BGSProcessContext_SetNodeFailed(Param* param);
extern "C" void BGSProcedureHover_ProcessHigh(Self* self, Param* param);
extern "C" void BGSProcedureHover_ProcessLow(Self* self, Param* param);

// Runs the hover procedure for the current state.
extern "C" void BGSProcedureHover_Process(Self* self, Param* param)
{
    Object* object = *param->target;
    Holder* holder = param->holder;
    void* state = object->state;
    Helper* helper = holder->helper;
    if (helper == 0 || !((HelperTest)helper->vtable[19])(helper))
        ((SelfSlot)self->vtable[9])(self, param);

    helper = holder->helper;
    if (helper == 0 || !((HelperTest)helper->vtable[19])(helper))
    {
        BGSProcessContext_SetNodeFailed(param);
        return;
    }

    if (state == 0)
        return;

    int32_t value = Actor_GetProcessLevel(object);
    if (value < 0)
        return;
    if (value > 1)
    {
        if (value <= 3)
            BGSProcedureHover_ProcessLow(self, param);
    }
    else
    {
        BGSProcedureHover_ProcessHigh(self, param);
    }
}
}   // namespace f4m_1406e5450

// @f4 0x1406e5510
// BGSProcedureHover::InitSDM   bgsprocedurehover.cpp:88
namespace f4m_1406e5520 {
class BGSProcedureHover; // src: RTTI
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
typedef BSTDerivedCreator<BGSProcedureHover, IProcedure>        ProcedureHoverCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureHover_f;
extern "C" uint32_t      DAT_145a05578;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureHover();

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

void RegisterProcedureHoverFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "Hover" );

    if ( ( DAT_145a05578 & 1 ) == 0 )
    {
        DAT_145a05578 |= 1;
        void* self = new ( &autoRegBGSProcedureHover_f )
            AutoRegisterFactory<ProcedureHoverCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureHover_f ) AutoRegisterCreator<BGSProcedureHover, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureHover );
    }
}
}   // namespace f4m_1406e5520

// @f4 0x1406e5f80
// BGSProcedureHoverExecState::~BGSProcedureHoverExecState   bgsprocedurehover.cpp:596
namespace f4m_1406e5f90 {
struct RefObj_1406e5f90 {
    virtual void* Destroy(uint32_t flags) throw();
    volatile long refCount;
    int pad;
};

struct IProcedureTreeExecState {
    virtual ~IProcedureTreeExecState() throw() {}
};

struct BGSProcedureHoverExecState : IProcedureTreeExecState {
    char pad[8];
    RefObj_1406e5f90* ref;

    void BGSProcedureHoverExecState_RecycleChildren() throw();
    virtual ~BGSProcedureHoverExecState() throw();
};

BGSProcedureHoverExecState::~BGSProcedureHoverExecState() throw() {
    BGSProcedureHoverExecState_RecycleChildren();
    RefObj_1406e5f90* r = ref;
    if (r && _InterlockedDecrement((long*)&r->refCount) == 0)
        r->Destroy(1);
}
}   // namespace f4m_1406e5f90

// @f4 0x1406e5fe0
// BGSProcedureHoverExecState::RecycleChildren   bgsprocedurehover.cpp:602
namespace f4m_1406e5ff0 {
extern "C" void* BSTSingletonImplicit_QInstance_2();
extern "C" void* BSTFactoryManager_GetFactory(void* a, void* b);

struct Obj_1406e5ff0 {
    uint64_t unk00;
    void* unk08;
};

extern "C" void BGSProcedureHoverExecState_RecycleChildren(Obj_1406e5ff0* self)
{
    void* p = self->unk08;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void* (*FnB8)(void*);
        void* r = reinterpret_cast<FnB8>(vtable[0x17])(p);
        void* a = BSTSingletonImplicit_QInstance_2();
        void* b = BSTFactoryManager_GetFactory(a, r);
        if (b != nullptr) {
            void** vt = *reinterpret_cast<void***>(b);
            typedef void (*Fn10)(void*, void*);
            reinterpret_cast<Fn10>(vt[2])(b, p);
        }
        self->unk08 = nullptr;
    } else {
        self->unk08 = nullptr;
    }
}
}   // namespace f4m_1406e5ff0

// @f4 0x1406e6060
// BGSProcedureHoverExecState::SaveGame   bgsprocedurehover.cpp:527
namespace f4m_1406e6070 {
class BGSSaveFormBuffer;
class CustomActorPackageData;
class PathingRequest;
class BSTSmartPointerIntrusiveRefCount;

// src: RTTI
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    // src: PC_PDB_2019 0x140d09b30
    void SaveString(const char* text, unsigned int flags);

    // src: reasoned names for the growable save buffer
    unsigned char* pBuffer;
    unsigned int uiCapacity;
    unsigned int uiPosition;

    void SaveData(const unsigned char* pData, unsigned int uiSize, unsigned int uiFlags)
    {
        if (uiSize != 1 || uiFlags != 0)
        {
            SaveDataToBuffer(pData, uiSize, uiFlags, false);
            return;
        }
        const unsigned char cData = *pData;
        unsigned int uiEnd = uiPosition + 1;
        if (uiEnd > uiCapacity)
            ExpandBuffer(uiEnd);
        pBuffer[uiPosition] = cData;
        uiPosition = uiEnd;
    }

protected:
    // src: PC_PDB_2019 0x140d0a090
    void SaveDataToBuffer(const void* data, unsigned int size, unsigned int flags, bool useEndian);

    // src: PC_PDB_2019 0x140d0a110
    void ExpandBuffer(unsigned int requiredSize);
};

// src: PC_PDB_2019 0x1406e6070
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    using BGSSaveGameBuffer::ExpandBuffer;
};

// src: RTTI
class IAIWorldLocation
{
    // src: reasoned names for unidentified virtual entries preceding serialization
    virtual ~IAIWorldLocation();
    virtual void UnidentifiedVirtual01();
    virtual void UnidentifiedVirtual02();
    virtual void UnidentifiedVirtual03();
    virtual void UnidentifiedVirtual04();
    virtual void UnidentifiedVirtual05();
    virtual void UnidentifiedVirtual06();
    virtual void UnidentifiedVirtual07();
    virtual void UnidentifiedVirtual08();
    virtual void UnidentifiedVirtual09();
    virtual void UnidentifiedVirtual10();
    virtual void UnidentifiedVirtual11();
    virtual void UnidentifiedVirtual12();
    virtual void UnidentifiedVirtual13();
    virtual void UnidentifiedVirtual14();
    virtual void UnidentifiedVirtual15();
    virtual void UnidentifiedVirtual16();
    virtual void UnidentifiedVirtual17();
    virtual void UnidentifiedVirtual18();
    virtual void UnidentifiedVirtual19();
    virtual void UnidentifiedVirtual20();
    virtual void UnidentifiedVirtual21();
    virtual void UnidentifiedVirtual22();

public:
    // src: reasoned name for the serialized location type identifier
    virtual const BSFixedString& GetTypeName() const;
    // src: PC_PDB_2019 0x140009460
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1406e6070
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pObject; // src: reasoned name for the stored pointer
};

// src: PC_PDB_2019 0x1406e6070
class BGSProcedureHoverExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

private:
    const IAIWorldLocation* pTargetLocation;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;
    bool bHasPathingRequest;
};

// src: PC_PDB_2019 0x1406e6070
void BGSProcedureHoverExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bhasTargetLocation = pTargetLocation != 0;
    apSaveGameBuffer->SaveData(reinterpret_cast<const unsigned char*>(&bhasTargetLocation),
                               sizeof(bhasTargetLocation), 0);

    if (bhasTargetLocation)
    {
        apSaveGameBuffer->SaveString(pTargetLocation->GetTypeName().QString(), 0);
        pTargetLocation->SaveGame(apSaveGameBuffer);
    }

    const bool bHasRequest = spPathRequest.pObject != 0;
    bHasPathingRequest = bHasRequest;

    unsigned int uiEnd = apSaveGameBuffer->uiPosition + sizeof(bHasRequest);
    if (uiEnd > apSaveGameBuffer->uiCapacity)
        apSaveGameBuffer->ExpandBuffer(uiEnd);
    memcpy(apSaveGameBuffer->pBuffer + apSaveGameBuffer->uiPosition, &bHasRequest, sizeof(bHasRequest));
    apSaveGameBuffer->uiPosition = uiEnd;
}
}   // namespace f4m_1406e6070

// @f4 0x1406e6130
// BGSProcedureHoverExecState::LoadGame   bgsprocedurehover.cpp:544
namespace f4m_1406e6140 {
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

// src: PC_PDB_2019 (BGSProcedureHoverExecState)
class BGSProcedureHoverExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pTargetLocation;            // 08
    BSTSmartPointer<BSPathingRequest> spPathRequest;    // 10
    bool bHasPathingRequest;                            // 18
};

// src: PC_PDB_2019 0x1406e6140
void BGSProcedureHoverExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasTargetLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasTargetLocation, sizeof(bhasTargetLocation), sizeof(bhasTargetLocation));
    if (bhasTargetLocation) {
        BSFixedString string;
        string.BSFixedString_ctor_2();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pTargetLocation = location;
        string.BSFixedString_dtor();
    }
    apLoadGameBuffer->LoadDataEndian(&bHasPathingRequest, sizeof(bHasPathingRequest), sizeof(bHasPathingRequest));
    spPathRequest.reset();
}
}   // namespace f4m_1406e6140

// @f4 0x1406e6c10
// BGSProcedureHoverExecState::`scalar deleting destructor'
namespace f4m_1406e6c20 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c49808[];
extern unsigned char DAT_142cf64b8[];
extern unsigned char DAT_1438cc980[];
void* BGSProcedureHoverExecState_RecycleChildren(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureHoverExecState_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cf64b8;
    BGSProcedureHoverExecState_RecycleChildren(apArg1, apArg2);
    if (apArg1->m10 != 0)
    {
        Object2* value2 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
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
}   // namespace f4m_1406e6c20

// @f4 0x142a5cc20
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5cc30 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a5cc30

// @f4 0x142a5cc80
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5cc90 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a5cc90

// @f4 0x142a5cca0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ccb0 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a5ccb0

// @f4 0x142a5ccc0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ccd0 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a5ccd0

// @f4 0x142a5cce0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ccf0 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a5ccf0

// @f4 0x142a5cd00
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5cd10 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a5cd10

// @f4 0x142a5cd20
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5cd30 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a5cd30

// @f4 0x142a5cd40
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5cd50 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a5cd50

// @f4 0x142a5cd60
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5cd70 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a5cd70

// @f4 0x142a5cd80
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5cd90 {
extern unsigned char BGSTypedItem_TypeName_12[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_12();

void init_TypeName_12()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a5cd90

// @f4 0x142a5ce90
// `dynamic initializer for 'kProcedureHoverParamTypes''   bgsprocedurehover.cpp:78
namespace f4m_142a5cea0 {
extern const char* DAT_14373ef48;
extern int DAT_1458cd1d0;
extern int DAT_145a05138;
extern unsigned char DAT_142c49cf0[];
extern unsigned char DAT_142cf2de8[];
extern unsigned char DAT_14373ef40;
extern unsigned char DAT_14373ef58;
extern void* DAT_14373ef38;
extern void* DAT_14373ef50;
extern void* DAT_1458cd1c8;
extern void* DAT_145a05130;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance();
void QInstanceS_2_destroy_Instance_2();

void* init_kProcedureHoverParamTypes()
{
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05138 = DAT_145a05138 | 1;
        DAT_145a05130 = DAT_142cf2de8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373ef40 = 1;
    DAT_14373ef38 = &DAT_145a05130;
    DAT_14373ef48 = "Height";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        DAT_1458cd1c8 = DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373ef58 = 1;
    DAT_14373ef50 = &DAT_1458cd1c8;
    return &DAT_1458cd1c8;
}
}   // namespace f4m_142a5cea0

// @f4 0x142bbabd0
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bbabe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbabe0

// @f4 0x142bbac00
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbac10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbac10

// @f4 0x142bbac10
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbac20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbac20

// @f4 0x142bbac20
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbac30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbac30

// @f4 0x142bbac30
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbac40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbac40

// @f4 0x142bbac40
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbac50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbac50

// @f4 0x142bbac50
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbac60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbac60

// @f4 0x142bbac60
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbac70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbac70

// @f4 0x142bbac70
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbac80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbac80

// @f4 0x142bbac80
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbac90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bbac90

// @f4 0x142bbac90
// `BGSProcedureHover::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureHover''
namespace f4m_142bbaca0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureHover_f;

void InitSDM_2_destroy_autoRegBGSProcedureHover_2()
{
    autoRegBGSProcedureHover_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbaca0
