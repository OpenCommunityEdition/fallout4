#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406d1a40
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406d1a50 {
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
}   // namespace f4m_1406d1a50

// @f4 0x1406d1a60
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406d1a70 {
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
}   // namespace f4m_1406d1a70

// @f4 0x1406d1aa0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406d1ab0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406d1ab0

// @f4 0x1406d1ab0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406d1ac0 {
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
}   // namespace f4m_1406d1ac0

// @f4 0x1406d1b00
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406d1b10 {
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
}   // namespace f4m_1406d1b10

// @f4 0x1406d1b50
// BGSProcedureFind::GetNumParamsExpected   bgsprocedurefind.cpp:114
namespace f4m_1406d1b60 {
// src: RTTI .?AVBGSProcedureFind@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFind {
public:
    virtual uint32_t BGSProcedureFind_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureFind_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 6 for this class.
uint32_t BGSProcedureFind::BGSProcedureFind_GetNumParamsExpected()
{
    return 6;
}
}   // namespace f4m_1406d1b60

// @f4 0x1406d1b60
// BGSProcedureFind::InitExecState   bgsprocedurefind.cpp:216
namespace f4m_1406d1b70 {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

void BGSProcedureBase_AllocateLocation(unsigned __int64, Arg1*, unsigned int, unsigned __int64);

void BGSProcedureFind_InitExecState(unsigned __int64 auiArg0, Arg1* apArg1)
{
	BGSProcedureBase_AllocateLocation(auiArg0, apArg1, 0, apArg1->u8 + 8);
}
}   // namespace f4m_1406d1b70

// @f4 0x1406d1b80
// BGSProcedureFind::InitActorLocation   bgsprocedurefind.cpp:138
namespace f4m_1406d1b90 {
struct Settings_1406d1b90
{
    char pad000[0x1e0];
    uint32_t count;
};

struct Source_1406d1b90
{
    char pad00[0x30];
    uint8_t blocked;
};

struct Result_1406d1b90
{
    char pad00[8];
    void* target;
    char pad10[4];
    uint8_t found;
};

struct Context_1406d1b90
{
    Source_1406d1b90* source;
    Result_1406d1b90* result;
};

extern Settings_1406d1b90* DAT_1458d0898;

class BGSProcedureBase_1406d1b90
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09(Context_1406d1b90* ctx);
    virtual void BGSProcedureFind_InitActorLocation(Context_1406d1b90* ctx);
    virtual void Slot11();
    virtual void Slot12(Context_1406d1b90* ctx);
};

// src: RTTI (class name)
class BGSProcedureFind : public BGSProcedureBase_1406d1b90
{
public:
    virtual void BGSProcedureFind_InitActorLocation(Context_1406d1b90* ctx);
};

void BGSProcedureFind::BGSProcedureFind_InitActorLocation(Context_1406d1b90* ctx)
{
    Result_1406d1b90* result = ctx->result;
    bool empty = result->target == 0;
    Slot09(ctx);
    if (empty && DAT_1458d0898->count > 0 && !ctx->source->blocked)
    {
        result->found = 1;
        Slot12(ctx);
    }
}
}   // namespace f4m_1406d1b90

// @f4 0x1406d1c00
// BGSProcedureFind::InitActorAnimPose   bgsprocedurefind.cpp:182
namespace f4m_1406d1c10 {
struct Cls_1406d1c10 {
    void* vtable;
};

extern "C" void BGSProcedureFind_InitActorAnimPose(Cls_1406d1c10* self, void* arg)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rsi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 8);
    void (*fn48)(Cls_1406d1c10*, void*) = reinterpret_cast<void (*)(Cls_1406d1c10*, void*)>(vtbl[9]);
    fn48(self, arg);
    void** argVtbl = *reinterpret_cast<void***>(arg);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(argVtbl) + 0x30) == 0) {
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rsi) + 0x14) = 1;
        void** vtbl2 = *reinterpret_cast<void***>(self);
        void (*fn60)(Cls_1406d1c10*, void*) = reinterpret_cast<void (*)(Cls_1406d1c10*, void*)>(vtbl2[12]);
        fn60(self, arg);
    }
}
}   // namespace f4m_1406d1c10

// @f4 0x1406d2250
// BGSProcedureFind::InitSDM   bgsprocedurefind.cpp:123
namespace f4m_1406d2260 {
class BGSProcedureFind; // src: RTTI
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
typedef BSTDerivedCreator<BGSProcedureFind, IProcedure>         ProcedureFindCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureFind_f;
extern "C" uint32_t      DAT_145a05288;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureFind();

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

void RegisterProcedureFindFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "Find" );

    if ( ( DAT_145a05288 & 1 ) == 0 )
    {
        DAT_145a05288 |= 1;
        void* self = new ( &autoRegBGSProcedureFind_f )
            AutoRegisterFactory<ProcedureFindCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureFind_f ) AutoRegisterCreator<BGSProcedureFind, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureFind );
    }
}
}   // namespace f4m_1406d2260

// @f4 0x1406d2810
// BGSProcedureFindExecState::~BGSProcedureFindExecState   bgsprocedurefind.cpp:797
namespace f4m_1406d2820 {
// The execution state of a procedure tree node.  src: RTTI
struct ProcedureExecState {
    void* vtbl;  // 0x00
};

extern "C" void* DAT_142cf0298;  // ??_7BGSProcedureFindExecState@@6B@
extern "C" void* DAT_142c49808;  // ??_7IProcedureTreeExecState@@6B@
extern "C" void BGSProcedureFindExecState_RecycleChildren(void* state);

// Releases the derived state and restores the base vtable.  src: RTTI
void BGSProcedureFindExecState_dtor(ProcedureExecState* state)
{
    state->vtbl = &DAT_142cf0298;
    BGSProcedureFindExecState_RecycleChildren(state);
    state->vtbl = &DAT_142c49808;
}
}   // namespace f4m_1406d2820

// @f4 0x1406d2840
// BGSProcedureFindExecState::RecycleChildren   bgsprocedurefind.cpp:807
namespace f4m_1406d2850 {
extern "C" {
void* BSTSingletonImplicit_QInstance_2();
void* BSTFactoryManager_GetFactory(void* a, void* b);
}

struct State {
    void* unk00;
    void* held;
};

// src: RTTI
void BGSProcedureFindExecState_Unk2(State* self)
{
    void* obj = self->held;
    if (obj) {
        void** vt = *(void***)obj;
        void* result = ((void*(__fastcall*)(void*))vt[23])(obj);
        void* a = BSTSingletonImplicit_QInstance_2();
        void* b = BSTFactoryManager_GetFactory(a, result);
        if (b) {
            void** vt2 = *(void***)b;
            ((void(__fastcall*)(void*, void*))vt2[2])(b, obj);
        }
        self->held = nullptr;
    } else {
        self->held = nullptr;
    }
}
}   // namespace f4m_1406d2850

// @f4 0x1406d28c0
// BGSProcedureFindExecState::SaveGame   bgsprocedurefind.cpp:755
namespace f4m_1406d28d0 {
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveString(const char* string, unsigned int length = 0);

    void SaveData(const unsigned char* source, unsigned int count, unsigned int elementCount = 1) {
        if (count != 1) {
            SaveDataEndian(source, count, 1, elementCount);
            return;
        }
        const unsigned char value = *source;
        const unsigned int end = position + 1;
        if (end > capacity)
            ExpandBuffer(end);
        buffer[position] = value;
        position = end;
    }

    template <class T>
    void SaveData(const T* source) {
        const T value = *source;
        const unsigned int end = position + sizeof(T);
        if (end > capacity)
            ExpandBuffer(end);
        *reinterpret_cast<T*>(buffer + position) = value;
        position = end;
    }

    void SaveDataEndian(const void* source, unsigned int size, unsigned int elementSize, unsigned int elementCount);

protected:
    void ExpandBuffer(unsigned int size);

private:
    unsigned char* buffer;
    unsigned int capacity;
    unsigned int position;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class BGSLoadFormBuffer;
class CustomActorPackageData;
class NiPoint3;
class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual bool IsRefInSameCellOrWorld(TESObjectREFR*) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR*) const;
    virtual bool IsRefAt(TESObjectREFR*) const;
    virtual float GetHeading() const;
    virtual const NiPoint3& GetPosition() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual float GetRadius() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual void LocationSlot14();
    virtual void LocationSlot15();
    virtual void LocationSlot16();
    virtual void LocationSlot17();
    virtual void LocationSlot18();
    virtual void LocationSlot19();
    virtual void LocationSlot20();
    virtual void LocationSlot21();
    virtual void LocationSlot22();
    virtual const BSFixedString& QType() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

template <class T, class Base>
class BGSTypedItem : public Base {};

class BGSProcedureFindExecState : public BGSTypedItem<BGSProcedureFindExecState, IProcedureTreeExecState> {
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

private:
    const IAIWorldLocation* pLocation;
    float fRepeatSearchDelay;
    bool bInitializing;
};

// src: PC_PDB_2019 0x1406d28d0
void BGSProcedureFindExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*) {
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->SaveData(reinterpret_cast<const unsigned char*>(&bhasLocation), sizeof(bhasLocation));
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->QType().QString());
        pLocation->SaveGame(apSaveGameBuffer);
    }
    apSaveGameBuffer->SaveData(&fRepeatSearchDelay);
}
}   // namespace f4m_1406d28d0

// @f4 0x1406d29a0
// BGSProcedureFindExecState::LoadGame   bgsprocedurefind.cpp:769
namespace f4m_1406d29b0 {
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

// src: PC_PDB_2019 (BGSProcedureFindExecState)
class BGSProcedureFindExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*);

    const IAIWorldLocation* pLocation;      // 08
    float fRepeatSearchDelay;               // 10
    bool bInitializing;                     // 14
};

// src: PC_PDB_2019 0x1406d29b0
void BGSProcedureFindExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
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
    apLoadGameBuffer->LoadDataEndian(&fRepeatSearchDelay, sizeof(fRepeatSearchDelay), sizeof(fRepeatSearchDelay));
}
}   // namespace f4m_1406d29b0

// @f4 0x1406d2ac0
// BGSProcedureFindExecState::InitLoadGame   bgsprocedurefind.cpp:787
namespace f4m_1406d2ad0 {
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
    virtual void Handle(Arg* arg) = 0;  // vtable +0xd0
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void BGSProcedureFindExecState_InitLoadGame(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BGSProcedureFindExecState_InitLoadGame(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_1406d2ad0

// @f4 0x1406d2ae0
// <lambda_7b1fdf4f4b85d350a81cd85dcd9718d5>::<lambda_7b1fdf4f4b85d350a81cd85dcd9718d5>   aiprocess.h:1380
namespace f4m_1406d2af0 {
void* lambda_7b1fdf4f_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1406d2af0

// @f4 0x1406d2af0
// <lambda_7b1fdf4f4b85d350a81cd85dcd9718d5>::operator()   aiprocess.h:1380
namespace f4m_1406d2b00 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_7b1fdf4f_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406d2b00

// @f4 0x1406d2b20
// <lambda_f52d15843d41b75111f7fa7fb46cb04c>::operator()   aiprocess.h:1395
namespace f4m_1406d2b30 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_f52d1584_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406d2b30

// @f4 0x1406d2b40
// <lambda_86440b62fef8e93c69752610622e28f1>::operator()   bgsbasealias.h:166
namespace f4m_1406d2b50 {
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
int lambda_86440b62_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1406d2b50

// @f4 0x1406d2b70
// <lambda_86440b62fef8e93c69752610622e28f1>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1406d2b80 {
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
int lambda_86440b62(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1406d2b80

// @f4 0x1406d2de0
// UnitTestBGSProcedureFind   bgsprocedurefind.cpp:816
namespace f4m_1406d2df0 {
struct BSFixedString_1406d2df0 {
    const char* data;
};

struct _Obj_1406d2df0 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406d2df0 {
    void** vtbl;
    _Obj_1406d2df0* GetObj() {
        typedef _Obj_1406d2df0* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406d2df0 {
    const char* key;
    _Val_1406d2df0* val;
    _Entry_1406d2df0* next;
};

extern "C" {
    extern BSFixedString_1406d2df0 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406d2df0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406d2df0* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406d2df0* entries;

    _Entry_1406d2df0* Find(uint32_t h, const BSFixedString_1406d2df0& key) {
        _Entry_1406d2df0* res = 0;
        if (entries) {
            _Entry_1406d2df0* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406d2df0* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406d2df0() {
    _Table_1406d2df0* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_1406d2df0& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_1406d2df0* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406d2df0* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406d2df0

// @f4 0x1406d2ea0
// <lambda_7dbdabbf18b375ed3cadf71e71b232e3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406d2eb0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_7dbdabbf_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406d2eb0

// @f4 0x1406d2f20
// <lambda_96c65b3d506d4b8a4e22bd2da4c55827>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406d2f30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_96c65b3d_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406d2f30

// @f4 0x1406d2fd0
// <lambda_422804a42dedd9feb9c257ccbcebd006>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406d2fe0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_422804a4_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406d2fe0

// @f4 0x1406d2ff0
// <lambda_422804a42dedd9feb9c257ccbcebd006>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406d3000 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_422804a4(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406d3000

// @f4 0x1406d3080
// <lambda_e11e22326125dd527770e1cd5df8f166>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406d3090 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e11e2232_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406d3090

// @f4 0x1406d30d0
// <lambda_e11e22326125dd527770e1cd5df8f166>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406d30e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e11e2232(ManagedObject* const& object)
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
}   // namespace f4m_1406d30e0

// @f4 0x1406d3150
// <lambda_79474cfa9167a06528c35330e3f5eb94>::operator()   aiprocess.h:1441
namespace f4m_1406d3160 {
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
int lambda_79474cfa_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406d3160

// @f4 0x1406d3190
// <lambda_47a980725bccab9f36228cec488373e9>::operator()   aiprocess.h:1453
namespace f4m_1406d31a0 {
void BSTArray_Add_2(void* apArg1);

int lambda_47a98072_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406d31a0

// @f4 0x1406d31d0
// <lambda_c4051fff2e1a86eb81d786504a110ee9>::operator()   tesobjectrefr.h:1015
namespace f4m_1406d31e0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        char cData[0x20];
        unsigned int iCount;
    };

    bool BGSInventoryItem_IsEquipped(unsigned int auiStackID) const;   // BGSInventoryItem::IsEquipped

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Collects the objects a procedure may pick.  src: PC_PDB_2019 (ValidateAndAddToObjectListFunctor; its done flag at 0x20)
class ValidateAndAddToObjectListFunctor
{
public:
    bool ValidateAndAddToObjectList(TESBoundObject* apObject, bool abEquipped);

    // Adds the item's object; stops once the list is complete.
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        TESBoundObject* pObject = arItem.pObject;
        const bool bEquipped = arItem.BGSInventoryItem_IsEquipped(0);
        if (ValidateAndAddToObjectList(pObject, bEquipped) && bDone)
            return BSContainer::Stop;
        return BSContainer::Continue;
    }

    char cData[0x20];
    bool bDone;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};

// The lambda of TESContainer::ForEachContainerObject used in BGSProcedureFind.cpp: loads a base container entry into
// the scratch item and hands it to the functor.
class ContainerObjectLambda
{
public:
    BSContainer::ForEachResult lambda_c4051fff_op_call(const ContainerObject* apObject) const;

    BGSInventoryItem& rScratchItem;
    ValidateAndAddToObjectListFunctor& rFunctor;
};

// src: PC_PDB_2019 0x1406d31e0
BSContainer::ForEachResult ContainerObjectLambda::lambda_c4051fff_op_call(const ContainerObject* apObject) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (apObject)
    {
        BGSInventoryItem& rItem = rScratchItem;
        const unsigned int uiCount = apObject->uiCount;
        rItem.pObject = apObject->pObject;
        if (rItem.pStackData)
            rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
        eResult = rFunctor(rScratchItem);
    }
    return eResult;
}
}   // namespace f4m_1406d31e0

// @f4 0x1406d3290
// <lambda_0ed7e322733f39820975a57b40393f48>::operator()   aiprocess.h:1441
namespace f4m_1406d32a0 {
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
int lambda_0ed7e322_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406d32a0

// @f4 0x1406d32e0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<ValidateAndAddToObjectListFunctor>   bstarray.h:688
namespace f4m_1406d32f0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {

    TESBoundObject* object;
    void* stacks;
};

// src: modding community (Buffout 4 PDB)
bool HasIndexedStackActivity(const void* item, uint32_t stackIndex);

// Adds valid inventory objects to a list.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ValidateAndAddToObjectListFunctor {
    // ValidateAndAddToObjectListFunctor::ValidateAndAddToObjectList  // src: modding community (Buffout 4 PDB)
    bool ValidateAndAddToObjectListFunctor_ValidateAndAddToObjectList(TESBoundObject* object, bool active);

    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        TESBoundObject* object = item.object;
        if (ValidateAndAddToObjectListFunctor_ValidateAndAddToObjectList(object, HasIndexedStackActivity(&item, 0)) && stopAtFirst) {
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }

    uint8_t pad00[0x20];
    bool stopAtFirst;  // src: reasoned (+0x20)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<ValidateAndAddToObjectListFunctor>(ValidateAndAddToObjectListFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1406d32f0

// @f4 0x1406d3390
// BGSInventoryList::ForEach<ValidateAndAddToObjectListFunctor>   bgsinventorylist.h:147
namespace f4m_1406d33a0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1406d33a0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1406d33a0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1406d33a0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1406d33a0 {
    explicit ReadLockGuard1406d33a0(ReadWriteLock1406d33a0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1406d33a0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1406d33a0* lock;
};

struct Collection1406d33a0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1406d33a0 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach(void* items, void* argument) throw();

// Run BSTArray_ForEach on the items under the read lock.
void Collection1406d33a0::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard1406d33a0 guard(&lock);
    BSTArray_ForEach(items, argument);
}
}   // namespace f4m_1406d33a0

// @f4 0x1406d33e0
// TESContainer::ForEachContainerObject<<lambda_c4051fff2e1a86eb81d786504a110ee9> >   tescontainer.h:183
namespace f4m_1406d33f0 {
class TESBoundObject;

struct Element_1406d33f0 {
    uint32_t value;
    TESBoundObject* pointer;
};

struct LimitHolder_1406d33f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t limit;
};

struct Context_1406d33f0 {
    TESBoundObject* current;
    LimitHolder_1406d33f0* holder;
};

class ValidateAndAddToObjectListFunctor {
public:
    bool ValidateAndAddToObjectList(TESBoundObject* apObject, bool abFlag);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t flag;
};

struct Array_1406d33f0 {
    void* unk00;
    Element_1406d33f0** items;
    uint32_t count;
};

struct Wrapper_1406d33f0 {
    Context_1406d33f0* context;
    ValidateAndAddToObjectListFunctor* state;
};

bool HasIndexedStackActivity(const void* apContext, unsigned int auiFlags);

struct Visitor_1406d33f0 {
    Wrapper_1406d33f0* captures;

    uint32_t operator()(Element_1406d33f0* element) const
    {
        uint32_t result = 1;
        if (element != 0) {
            Context_1406d33f0* ctx = captures->context;
            TESBoundObject* pointer = element->pointer;
            uint32_t value = element->value;
            ctx->current = pointer;
            LimitHolder_1406d33f0* holder = ctx->holder;
            if (holder != 0) {
                uint32_t limited = value < 1u ? 1u : value;
                holder->limit = limited;
            }
            Context_1406d33f0* ctx2 = captures->context;
            ValidateAndAddToObjectListFunctor* state = captures->state;
            TESBoundObject* current = ctx2->current;
            bool check = HasIndexedStackActivity(ctx2, 0);
            if (!state->ValidateAndAddToObjectList(current, check) || state->flag == 0)
                result = 1;
            else
                result = 0;
        }
        return result;
    }
};

// src: PC_PDB_2019 0x1406d33f0
uint32_t TESContainer_ForEachContainerObject(Array_1406d33f0* array, Wrapper_1406d33f0* wrapper)
{
    Visitor_1406d33f0 visitor = { wrapper };
    uint32_t result = 1;
    uint32_t i = 0;
    for (; i < array->count; ++i) {
        result = visitor(array->items[i]);
        if (result != 1u)
            i = array->count;
    }
    return result;
}
}   // namespace f4m_1406d33f0

// @f4 0x1406d3540
// AutoRegisterCreator<BGSProcedureFind,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureFind,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406d3550 {
// src: RTTI (the vtables this constructor stores, from the shared symbol map)
class BGSProcedureFind;
class BSFixedString;
class IProcedure;

struct FactoryMap
{
    uint8_t unknown000[8];
};

template <class T, class U, unsigned int N>
class BSTCreateFactoryManager
{
public:
    uint8_t unknown000[8];
    FactoryMap creators;
};

template <class T, class U>
struct BSTDerivedCreator
{
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    explicit AutoRegisterFactory(const BSFixedString& name);
    virtual ~AutoRegisterFactory();
};

template <class T, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<T, IProcedure>, Manager>
{
public:
    explicit AutoRegisterCreator(const BSFixedString& name);
    virtual ~AutoRegisterCreator();
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> Manager;
typedef AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFind, IProcedure>, Manager> Factory;

Manager* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(FactoryMap* creators, const BSFixedString& name, Factory* const& factory);

template <>
inline Factory::AutoRegisterFactory(const BSFixedString& name)
{
    BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance()->creators, name, this);
}

template <>
AutoRegisterCreator<BGSProcedureFind, Manager>::AutoRegisterCreator(const BSFixedString& name)
    : Factory(name)
{
}
}   // namespace f4m_1406d3550

// @f4 0x1406d3590
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFind,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFind,IProcedure>,BSTCreate   bstfactory.h:205
namespace f4m_1406d35a0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf3c88;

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
    object->vtable = &DAT_142cf3c88;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406d35a0

// @f4 0x1406d35f0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFindParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureFindParamTypes>
namespace f4m_1406d3600 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureFindParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406d3600 {
    ParamArray_1406d3600()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1406d3600();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406d3600 {
    ParamList_1406d3600() { flag = false; }

    ParamArray_1406d3600 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406d3600  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406d3600

// @f4 0x1406d3650
// BGSProcedureFind::BGSProcedureFind   bgsprocedurefind.h:62
namespace f4m_1406d3660 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureFind)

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
class BGSProcedureFind : public BGSProcedureBase
{
public:
    BGSProcedureFind();
};

BGSProcedureFind::BGSProcedureFind()
{
}
}   // namespace f4m_1406d3660

// @f4 0x1406d3780
// ValidateAndAddToObjectListFunctor::operator()   bgsprocedurefind.cpp:247
namespace f4m_1406d3790 {
extern "C" uint8_t BGSInventoryItem_IsEquipped(void* self, uint32_t flags);
extern "C" bool ValidateAndAddToObjectListFunctor_ValidateAndAddToObjectList(void* self, void* a, uint8_t b);

struct Cls_1406d3790 {
    uint8_t unk00[0x20];
    uint8_t f20;
};

extern "C" uint32_t ValidateAndAddToObjectListFunctor_op_call(Cls_1406d3790* self, void** arg)
{
    void* rbx = *arg;
    uint8_t al = BGSInventoryItem_IsEquipped(arg, 0);
    if (ValidateAndAddToObjectListFunctor_ValidateAndAddToObjectList(self, rbx, al)) {
        if (self->f20 != 0) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1406d3790

// @f4 0x1406d37e0
// AutoRegisterCreator<BGSProcedureFind,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406d37f0 {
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
}   // namespace f4m_1406d37f0

// @f4 0x1406d3830
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFind,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406d3840 {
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
}   // namespace f4m_1406d3840

// @f4 0x1406d3880
// BGSPackageDataTypeCheck<BGSPackageDataObjectList,BGSPackageDataObjectList>::`scalar deleting destructor'
namespace f4m_1406d3890 {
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
}   // namespace f4m_1406d3890

// @f4 0x1406d38d0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFindParamTypes>::`scalar deleting destructor'
namespace f4m_1406d38e0 {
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
}   // namespace f4m_1406d38e0

// @f4 0x1406d3930
// BSTDerivedCreator<BGSProcedureFind,IProcedure>::`scalar deleting destructor'
namespace f4m_1406d3940 {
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
//   BSTDerivedCreator<BGSProcedureFind, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureFind_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406d3940

// @f4 0x1406d3980
// BGSProcedureFind::`scalar deleting destructor'
namespace f4m_1406d3990 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureFind, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureFind
{
public:
	virtual ~BGSProcedureFind() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureFind_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureFind::BGSProcedureFind_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureFind::~BGSProcedureFind();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406d3990

// @f4 0x1406d3a80
// BSTDerivedCreator<BGSProcedureFind,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406d3a90 {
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
}   // namespace f4m_1406d3a90
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406d3aa0
// BGSPackageDataTypeCheck<BGSPackageDataObjectList,BGSPackageDataObjectList>::GetDefaultTypeName   ipackagedata.h:148
namespace f4m_1406d3ab0 {
// src: reasoned name

extern unsigned char kPackageDataObjectListTypeName[];

void* BGSPackageDataTypeCheck_GetDefaultTypeName()
{
    return kPackageDataObjectListTypeName;
}
}   // namespace f4m_1406d3ab0

// @f4 0x1406d3ab0
// BGSProcedureFind::GetMentalOnly   bgsprocedurefind.h:72
namespace f4m_1406d3ac0 {
// src: RTTI .?AVBGSProcedureFind@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFind {
public:
    virtual uint32_t BGSProcedureFind_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureFind_GetMentalOnly();  // vtable slot 32
};

// Always answers true for this class.
bool BGSProcedureFind::BGSProcedureFind_GetMentalOnly()
{
    return true;
}
}   // namespace f4m_1406d3ac0

// @f4 0x1406d3ac0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFindParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406d3ad0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFindParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired(const void*, uint32_t index)
{
    return kProcedureFindParamTypes_f[index].type;
}
}   // namespace f4m_1406d3ad0

// @f4 0x1406d3ae0
// BGSPackageDataTypeCheck<BGSPackageDataObjectList,BGSPackageDataObjectList>::GetTypeName   ipackagedata.h:143
namespace f4m_1406d3af0 {
// src: reasoned name

extern unsigned char kPackageDataObjectListTypeName[];

void* BGSPackageDataTypeCheck_GetTypeName()
{
    return kPackageDataObjectListTypeName;
}
}   // namespace f4m_1406d3af0

// @f4 0x1406d3af0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFindParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406d3b00 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFindParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedureFindParamTypes_f[index].name;
}
}   // namespace f4m_1406d3b00

// @f4 0x1406d3b10
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFindParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406d3b20 {
extern "C" {
    extern void* DAT_14373d028[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373d028[index];
}
}   // namespace f4m_1406d3b20

// @f4 0x1406d3b30
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFindParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406d3b40 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_14373d028.
// src: reasoned (name unknown)
class Inner_1406d3b40 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406d3b40 {
    Inner_1406d3b40* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406d3b40 DAT_14373d028[];

struct Object_1406d3b40 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_1406d3b40::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_14373d028[a_index].object->Unk01();
}
}   // namespace f4m_1406d3b40

// @f4 0x1406d3b50
// BGSPackageDataTypeCheck<BGSPackageDataObjectList,BGSPackageDataObjectList>::QInstanceS   ipackagedata.h:153
namespace f4m_1406d3b60 {
extern int DAT_145a05298;
extern unsigned char DAT_142cf3c10[];
extern void* DAT_145a05290;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance();

void* BGSPackageDataTypeCheck_QInstanceS()
{
    if ((DAT_145a05298 & 1) == 0)
    {
        DAT_145a05298 = DAT_145a05298 | 1;
        DAT_145a05290 = DAT_142cf3c10;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    return &DAT_145a05290;
}
}   // namespace f4m_1406d3b60

// @f4 0x1406d3bb0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFindParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406d3bc0 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFindParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406d3bc0

// @f4 0x1406d3bc0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFindParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406d3bd0 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName[];

void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406d3bd0

// @f4 0x1406d3bd0
// BGSProcessContext::SetContinueProcessing   bgsprocesscontext.h:285
namespace f4m_1406d3be0 {
struct Node_1406d3be0
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    unsigned char value;
};
struct Record_1406d3be0
{
    Node_1406d3be0* target;
};
void BGSProcessContext_SetContinueProcessing(Record_1406d3be0* record, unsigned char value)
{
    record->target->value = value;
}
}   // namespace f4m_1406d3be0

// @f4 0x1406d3be0
// BGSProcessParams::SetContinueProcessing   bgsprocesscontext.h:195
namespace f4m_1406d3bf0 {
// An object with a byte field at 0x32; the words below it are not read here.
struct SetterTarget
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint8_t value;   // 0x32
};

// Stores a byte into the object's field at 0x32.
void BGSProcessParams_SetContinueProcessing(SetterTarget* target, uint8_t value)
{
    target->value = value;
}
}   // namespace f4m_1406d3bf0

// @f4 0x1406d3bf0
// ValidateAndAddToObjectListFunctor::SetStopAfterFirstFind   bgsprocedurefind.cpp:254
namespace f4m_1406d3c00 {
// An object with a byte field at 0x20; the words below it are not read here.
struct ByteFieldObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t value;   // 0x20
};

// Stores a byte into the object's field at 0x20.
void ValidateAndAddToObjectListFunctor_SetStopAfterFirstFind(ByteFieldObject* target, uint8_t value)
{
    target->value = value;
}
}   // namespace f4m_1406d3c00

// @f4 0x142a59d70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a59d80 {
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
}   // namespace f4m_142a59d80

// @f4 0x142a59da0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a59db0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a59db0

// @f4 0x142a59db0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a59dc0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a59dc0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a59dc0

// @f4 0x142a59e00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a59e10 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a59e10

// @f4 0x142a59e10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a59e20 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a59e20

// @f4 0x142a59e20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a59e30 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a59e30

// @f4 0x142a59e30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a59e40 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a59e40

// @f4 0x142a59e40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a59e50 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a59e50

// @f4 0x142a59e50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a59e60 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a59e60

// @f4 0x142a59e60
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a59e70 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a59e70

// @f4 0x142a59e80
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFindParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a59e90 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a59e90

// @f4 0x142a59ea0
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59eb0 {
extern char BGSTypedItem_TypeName[8];
void BSFixedString_ctor_2(void* str);
void destroy_TypeName();
int atexit_f(void (*fn)());

// src: reasoned name (constructs the global empty string and registers its exit-time destructor)
int InitGlobalFixedString_1458cd050()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName);
    return atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a59eb0

// @f4 0x142a59ec0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59ed0 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a59ed0

// @f4 0x142a59ee0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureFindExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59ef0 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_2()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a59ef0

// @f4 0x142a59f00
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59f10 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_3()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a59f10

// @f4 0x142a59f20
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59f30 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_4()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a59f30

// @f4 0x142a59f40
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59f50 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_5()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a59f50

// @f4 0x142a59f60
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59f70 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_6()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a59f70

// @f4 0x142a59f80
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59f90 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_7()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a59f90

// @f4 0x142a59fa0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59fb0 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_8()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a59fb0

// @f4 0x142a59fc0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59fd0 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_9()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a59fd0

// @f4 0x142a59fe0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a59ff0 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_10()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a59ff0

// @f4 0x142a5a000
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5a010 {
extern unsigned char BGSTypedItem_TypeName_12[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_12();

void init_TypeName_11()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a5a010

// @f4 0x142a5a020
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a5a030 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a5a030

// @f4 0x142a5a040
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a5a050 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a5a050

// @f4 0x142a5a060
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a5a070 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a5a070

// @f4 0x142a5a070
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a5a080 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a5a080

// @f4 0x142a5a090
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a5a0a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a5a0a0

// @f4 0x142a5a0b0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a5a0c0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a5a0c0

// @f4 0x142a5a0d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a5a0e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a5a0e0

// @f4 0x142a5a0f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a5a100 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a5a100

// @f4 0x142a5a110
// `dynamic initializer for 'kProcedureFindParamTypes''   bgsprocedurefind.cpp:101
namespace f4m_142a5a120 {
extern const char* DAT_14373d038;
extern const char* DAT_14373d050;
extern const char* DAT_14373d068;
extern const char* DAT_14373d080;
extern const char* DAT_14373d098;
extern int DAT_1458cd1c0;
extern int DAT_1458cea88;
extern int DAT_145a05138;
extern int DAT_145a05298;
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142c4a2e0[];
extern unsigned char DAT_142cf2de8[];
extern unsigned char DAT_142cf3c10[];
extern unsigned char DAT_14373d030;
extern unsigned char DAT_14373d048;
extern unsigned char DAT_14373d060;
extern unsigned char DAT_14373d078;
extern unsigned char DAT_14373d090;
extern unsigned char DAT_14373d0a8;
extern void* DAT_14373d028;
extern void* DAT_14373d040;
extern void* DAT_14373d058;
extern void* DAT_14373d070;
extern void* DAT_14373d088;
extern void* DAT_14373d0a0;
extern void* DAT_1458cd1b8;
extern void* DAT_1458cea80;
extern void* DAT_145a05130;
extern void* DAT_145a05290;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance_2();
void QInstanceS_2_destroy_Instance_3();
void QInstanceS_2_destroy_Instance_4();
void QInstanceS_2_destroy_Instance();

void init_kProcedureFindParamTypes()
{
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05138 = DAT_145a05138 | 1;
        DAT_145a05130 = DAT_142cf2de8;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    DAT_14373d030 = 1;
    DAT_14373d028 = &DAT_145a05130;
    DAT_14373d038 = "TargetSelector";
    if ((DAT_1458cea88 & 1) == 0)
    {
        DAT_1458cea88 = DAT_1458cea88 | 1;
        DAT_1458cea80 = DAT_142c4a2e0;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    DAT_14373d048 = 1;
    DAT_14373d040 = &DAT_1458cea80;
    DAT_14373d050 = "ObjectList";
    if ((DAT_145a05298 & 1) == 0)
    {
        DAT_145a05298 = DAT_145a05298 | 1;
        DAT_145a05290 = DAT_142cf3c10;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373d060 = 0;
    DAT_14373d058 = &DAT_145a05290;
    DAT_14373d068 = "SearchOwnInventory";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373d078 = 0;
    DAT_14373d070 = &DAT_1458cd1b8;
    DAT_14373d080 = "RandomizeList";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373d088 = &DAT_1458cd1b8;
    DAT_14373d090 = 0;
    DAT_14373d098 = "UseOwnedOnly";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373d0a0 = &DAT_1458cd1b8;
    DAT_14373d0a8 = 0;
}
}   // namespace f4m_142a5a120

// @f4 0x142a5a2e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a5a2f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05274;
extern float DAT_145a05278;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a05274 = fBS2HkScaleSC_f;
	DAT_145a05278 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a5a2f0

// @f4 0x142a5a310
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a5a320 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05264;
extern float DAT_145a05268;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a05264 = fHk2BSScaleSC;
	DAT_145a05268 = fHk2BSScaleSC;
}
}   // namespace f4m_142a5a320

// @f4 0x142bb9be0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb9bf0 {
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
void DestroyNiPtrArray_142bb9bf0() {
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
}   // namespace f4m_142bb9bf0

// @f4 0x142bb9c40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bb9c50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bb9c50

// @f4 0x142bb9c50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bb9c60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bb9c60

// @f4 0x142bb9c60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bb9c70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bb9c70

// @f4 0x142bb9c70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bb9c80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bb9c80

// @f4 0x142bb9c80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bb9c90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bb9c90

// @f4 0x142bb9c90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb9ca0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bb9ca0

// @f4 0x142bb9ca0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bb9cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bb9cb0

// @f4 0x142bb9cb0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFindParamTypes>::ProcedureTypeName''
namespace f4m_142bb9cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bb9cc0

// @f4 0x142bb9cc0
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bb9cd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_13() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bb9cd0

// @f4 0x142bb9cd0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb9ce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bb9ce0

// @f4 0x142bb9ce0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureFindExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb9cf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bb9cf0

// @f4 0x142bb9cf0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bb9d00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bb9d00

// @f4 0x142bb9d00
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9d10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bb9d10

// @f4 0x142bb9d10
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9d20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bb9d20

// @f4 0x142bb9d20
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9d30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bb9d30

// @f4 0x142bb9d30
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bb9d40

// @f4 0x142bb9d40
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bb9d50

// @f4 0x142bb9d50
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb9d60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bb9d60

// @f4 0x142bb9d60
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9d70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bb9d70

// @f4 0x142bb9d70
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9d80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bb9d80

// @f4 0x142bb9d80
// `BGSPackageDataTypeCheck<BGSPackageDataObjectList,BGSPackageDataObjectList>::QInstanceS'::`2'::`dynamic atexit destructor for 'Instance''
namespace f4m_142bb9d90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_145a05290;

void QInstanceS_2_destroy_Instance()
{
    DAT_145a05290 = &DAT_142c49858;
}
}   // namespace f4m_142bb9d90

// @f4 0x142bb9d90
// `BGSProcedureFind::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureFind''
namespace f4m_142bb9da0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureFind_f;

void InitSDM_2_destroy_autoRegBGSProcedureFind_2()
{
    autoRegBGSProcedureFind_f = &DAT_142c49d38;
}
}   // namespace f4m_142bb9da0
