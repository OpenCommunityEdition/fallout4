#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x1406b2340
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406b2350 {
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
}   // namespace f4m_1406b2350

// @f4 0x1406b2360
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406b2370 {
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
}   // namespace f4m_1406b2370

// @f4 0x1406b23a0
// BGSPackageDataTopic::Copy   bgspackagedatatopic.cpp:46
namespace f4m_1406b23b0 {
extern "C" void* DAT_1437365a0;
extern "C" void* DAT_143734e60;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flag);
extern "C" void BGSTopicSubtypeUnion_Copy(void* dst, void* src);

extern "C" void BGSPackageDataTopic_Copy(void* self, void* obj)
{
    void* result = RTDynamicCast(obj, nullptr, &DAT_143734e60, &DAT_1437365a0, 0);
    if (result != nullptr) {
        BGSTopicSubtypeUnion_Copy(reinterpret_cast<uint8_t*>(self) + 0x10, reinterpret_cast<uint8_t*>(result) + 0x10);
    }
}
}   // namespace f4m_1406b23b0

// @f4 0x1406b23f0
// BGSPackageDataTopic::Compare   bgspackagedatatopic.cpp:57
namespace f4m_1406b2400 {
// src: PC_PDB_2019 (BSFixedString: one pool entry pointer; equal when the entries match, the low two bits aside)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRhs) const { return (((uintptr_t)pData ^ (uintptr_t)arRhs.pData) & ~(uintptr_t)3) == 0; }

    void* pData;
};

// src: PC_PDB_2019 (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual bool Compare(const IPackageData* apCompare) const;
};

// src: PC_PDB_2019 (BGSNamedPackageData<T>: the name at 0x8)
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual bool Compare(const IPackageData* apCompare) const
    {
        const BGSNamedPackageData* pNamed = dynamic_cast<const BGSNamedPackageData*>(apCompare);
        if (pNamed && pNamed->sName == sName)
            return false;
        return true;
    }

    BSFixedString sName;
};

// src: PC_PDB_2019 (BGSTopicSubtypeUnion)
class BGSTopicSubtypeUnion
{
public:
    bool Compare(const BGSTopicSubtypeUnion* apCompare) const;

    void* pData;
};

// src: PC_PDB_2019 (BGSPackageDataTopic: Data at 0x10, 24 bytes)
class BGSPackageDataTopic : public BGSNamedPackageData<IPackageData>
{
public:
    virtual bool Compare(const IPackageData* apCompare) const;

    BGSTopicSubtypeUnion Data;
};

// Whether the other package data differs from this one (in name, type or topic).
// src: PC_PDB_2019 0x1406b2400
bool BGSPackageDataTopic::Compare(const IPackageData* apCompare) const
{
    const bool bNameDiffers = BGSNamedPackageData<IPackageData>::Compare(apCompare);
    bool bDiffers = bNameDiffers;
    if (!bNameDiffers)
    {
        const BGSPackageDataTopic* pOther = dynamic_cast<const BGSPackageDataTopic*>(apCompare);
        bDiffers = pOther == 0;
        if (pOther)
            bDiffers = Data.Compare(&pOther->Data);
    }
    return bDiffers;
}
}   // namespace f4m_1406b2400

// @f4 0x1406b24a0
// BGSPackageDataTopic::Validate   bgspackagedatatopic.cpp:73
namespace f4m_1406b24b0 {
// Looks up the topic's package data.  src: traced callee
extern "C" void* BGSTopicSubtypeUnion_QTopicSpecific(void* pField);

// The topic package data object.  src: RTTI (BGSPackageDataTopic)
struct BGSPackageDataTopic {
    uint8_t m_pad00[0x10];
    int32_t m_iField10;   // +0x10
    int32_t m_iField14;   // +0x14
};

// Tells whether the topic is valid.  src: RTTI (BGSPackageDataTopic,
// virtual function slot 5)
//
// The goto form makes cl lay out the false block before the shared true
// block, which is the game's order.
bool BGSPackageDataTopic_Validate(BGSPackageDataTopic* self)
{
    int32_t* pField = &self->m_iField10;

    if (BGSTopicSubtypeUnion_QTopicSpecific(pField))
        goto true_;
    if (pField[0] != 1)
        goto false_;
    if (pField[1] < 0x7d)
        goto true_;

false_:
    return false;
true_:
    return true;
}
}   // namespace f4m_1406b24b0

// @f4 0x1406b24e0
// BGSPackageDataTopic::GetTopicInfo   bgspackagedatatopic.cpp:161
namespace f4m_1406b24f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BGSTopicSubtypeUnion_GetTopicInfo(void*);

void BGSPackageDataTopic_GetTopicInfo(Object* apArg1)
{
    BGSTopicSubtypeUnion_GetTopicInfo(&apArg1->m10);
}
}   // namespace f4m_1406b24f0

// @f4 0x1406b24f0
// BGSPackageDataTopic::InitItem   bgspackagedatatopic.cpp:145
namespace f4m_1406b2500 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BGSTopicSubtypeUnion_InitItem(void*);

void BGSPackageDataTopic_InitItem(Object* apArg1)
{
    BGSTopicSubtypeUnion_InitItem(&apArg1->m10);
}
}   // namespace f4m_1406b2500

// @f4 0x1406b2500
// BGSPackageDataTopic::Load   bgspackagedatatopic.cpp:118
namespace f4m_1406b2510 {
uint64_t BGSNamedPackageData_Load();
uint64_t TESFile_GetTESChunk(uint64_t);
uint64_t BGSTopicSubtypeUnion_Load(uint64_t, uint64_t);
uint64_t TESFile_NextChunk(uint64_t);
uint64_t TESFile_GetChunkData(uint64_t, uint64_t, uint32_t);
uint64_t BGSTopicSubtypeUnion_SetTopic(uint64_t, uint32_t);

uint64_t BGSPackageDataTopic_Load(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    BGSNamedPackageData_Load();
    const uint64_t callResult2 = TESFile_GetTESChunk(arg2);
    if (!(static_cast<uint32_t>(callResult2) != 0x43495054)) {
        outputValue1 = 0;
        const uint64_t callResult3 = TESFile_GetChunkData(arg2, reinterpret_cast<uintptr_t>(&outputValue1), 4);
        const uint64_t callResult4 = TESFile_NextChunk(arg2);
        const uint32_t value6 = outputValue1;
        const uint64_t callResult5 = BGSTopicSubtypeUnion_SetTopic(arg1 + 0x10, value6);
        return callResult5;
    }
    if (!(static_cast<uint32_t>(callResult2) != 0x4f544450)) {
        const uint64_t callResult3 = BGSTopicSubtypeUnion_Load(arg1 + 0x10, arg2);
        const uint64_t callResult4 = TESFile_NextChunk(arg2);
        return callResult4;
    }
    return callResult2;
}
}   // namespace f4m_1406b2510

// @f4 0x1406b2590
// BGSPackageDataTopic::GetDescription   bgspackagedatatopic.cpp:151
namespace f4m_1406b25a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BGSTopicSubtypeUnion_GetDescription(void*);

void BGSPackageDataTopic_GetDescription(Object* apArg1)
{
    BGSTopicSubtypeUnion_GetDescription(&apArg1->m10);
}
}   // namespace f4m_1406b25a0

// @f4 0x1406b25a0
// BGSPackageDataTopic::InitSDM   bgspackagedatatopic.cpp:35
namespace f4m_1406b25b0 {
class BGSPackageDataTopic; // src: RTTI
class IPackageData;        // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct PackageDataFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_op_assign( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt(
    PackageDataFactoryTable* table,
    void*                    entries,
    uint32_t                 hash,
    const BSFixedString*     key,
    void* const*             value,
    bool*                    existingOut );
extern "C" void BSTScatterTableBase_Rehash( PackageDataFactoryTable* table );
extern "C" int  atexit_f( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_op_assign( this, BSFixedString_ctor( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct PackageDataFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t                headerWord00;
    PackageDataFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IPackageData, 256> PackageDataFactoryManager;
typedef BSTDerivedCreator<BGSPackageDataTopic, IPackageData>      PackageDataTopicCreator;

extern "C" PackageDataFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSPackageDataTopic_Type;
extern "C" uint64_t      autoRegBGSPackageDataTopic_f;
extern "C" uint32_t      DAT_145a03040;
extern "C" void          InitSDM_2_destroy_autoRegBGSPackageDataTopic();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IPackageData>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterPackageDataTopicFactory() // src: RTTI
{
    BGSPackageDataTopic_Type.Assign( "Topic" );

    if ( ( DAT_145a03040 & 1 ) == 0 )
    {
        DAT_145a03040 |= 1;
        void* self = new ( &autoRegBGSPackageDataTopic_f )
            AutoRegisterFactory<PackageDataTopicCreator, PackageDataFactoryManager>();
        PackageDataFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t                 crc;
        BSCRC32_GenerateCRC( &crc, BGSPackageDataTopic_Type.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSPackageDataTopic_Type, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSPackageDataTopic_f ) AutoRegisterCreator<BGSPackageDataTopic, PackageDataFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSPackageDataTopic );
    }
}
}   // namespace f4m_1406b25b0

// @f4 0x1406b27b0
// <lambda_56e1480bcbce0359d4740d1a00b80d99>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406b27c0 {
struct ItemQueueOwner1406b27c0 {
    uint8_t unk000[0x200];
    uint8_t queue[0x10]; // 200
};

extern ItemQueueOwner1406b27c0* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* queue, void* item, uint32_t flags);

// Visitor that queues each visited item with a fixed flag value.
struct QueueItemVisitor1406b27c0 {
    bool Visit(void* const* item);

    uint32_t flags; // 00
};

// src: reasoned name (queues one visited item; returns false so the visit continues)
bool QueueItemVisitor1406b27c0::Visit(void* const* item)
{
    if (*item)
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0->queue, *item, flags);
    return false;
}
}   // namespace f4m_1406b27c0

// @f4 0x1406b2830
// <lambda_3697b6e7dbcfea36c60b547723801f28>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406b2840 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3697b6e7_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406b2840

// @f4 0x1406b28c0
// <lambda_36f35599c4fe4307df9c44b1c62f6519>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406b28d0 {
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

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_36f35599_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406b28d0

// @f4 0x1406b2910
// <lambda_36f35599c4fe4307df9c44b1c62f6519>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406b2920 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_36f35599(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406b2920

// @f4 0x1406b2990
// <lambda_3193af7ce8fba610e8fa526c50d83598>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406b29a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_3193af7c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406b29a0

// @f4 0x1406b29b0
// <lambda_3193af7ce8fba610e8fa526c50d83598>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406b29c0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_3193af7c(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406b29c0

// @f4 0x1406b29e0
// AutoRegisterCreator<BGSPackageDataTopic,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterCreator<BGSPackageDataTopic,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >   bstcreatefactory.h:124
namespace f4m_1406b29f0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef4b8;
// vtable of AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef4d8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataTopic(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cef4b8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142cef4d8;
    return creator;
}
}   // namespace f4m_1406b29f0

// @f4 0x1406b2a30
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic,IPackageDat   bstfactory.h:205
namespace f4m_1406b2a40 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef4b8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataTopic(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cef4b8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b2a40

// @f4 0x1406b2a90
// BGSPackageDataTopic::BGSPackageDataTopic
namespace f4m_1406b2aa0 {
extern "C" void BSFixedString_ctor_2(void* member);
extern "C" void BGSTopicSubtypeUnion_ctor(void* member);

// The base and derived class virtual tables.  src: RTTI (class key)
extern "C" uint8_t DAT_142cee258[];
extern "C" uint8_t DAT_142cef428[];

// An eight-byte payload that also exposes its address for the null test.  src: reasoned name
union Payload8 {
    uint64_t value;
    char bytes[8];
};

// The package data base: vtable first, then the eight-byte payload.  src: reasoned name
struct PackageDataBase {
    void* vtable;    // 0x00
    Payload8 payload;  // 0x08
    char field10[1]; // 0x10
};

// Initializes the base payload and the derived state.  src: reasoned name
PackageDataBase* PackageDataTopic_Init(PackageDataBase* self)
{
    *(void**)self = DAT_142cee258;
    self->payload.value = 1;

    char* payload = self->payload.bytes;
    if (payload != NULL)
        BSFixedString_ctor_2(payload);

    *(void**)self = DAT_142cef428;
    BGSTopicSubtypeUnion_ctor(self->field10);
    return self;
}
}   // namespace f4m_1406b2aa0

// @f4 0x1406b2b10
// BGSPackageDataTopic::~BGSPackageDataTopic
namespace f4m_1406b2b20 {
extern "C" void BGSTopicSubtypeUnion_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* DAT_142cee258;
extern "C" void* DAT_142cee048;

struct BGSNamedPackageData_1406b2b20 {
    void* vtable;
    uint64_t flags;
    uint64_t unk10;
};

extern "C" void BGSPackageDataTopic_dtor(BGSNamedPackageData_1406b2b20* self)
{
    BGSTopicSubtypeUnion_dtor(&self->unk10);
    self->flags &= 0xFFFFFFFFFFFFFFFCULL;
    self->vtable = &DAT_142cee258;
    BSFixedString_dtor(&self->flags);
    self->vtable = &DAT_142cee048;
}
}   // namespace f4m_1406b2b20

// @f4 0x1406b2b50
// AutoRegisterCreator<BGSPackageDataTopic,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406b2b60 {
class IPackageData;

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
//   AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataTopic_BSTCreateFactoryManager_BSFixedString_IPackageData_256_ScalarDeletingDestructor(IBSTCreator<IPackageData>* object, uint32_t flags)
{
    object->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406b2b60

// @f4 0x1406b2ba0
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406b2bb0 {
class IPackageData;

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
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataTopic_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b2bb0

// @f4 0x1406b2bf0
// BSTDerivedCreator<BGSPackageDataTopic,IPackageData>::`scalar deleting destructor'
namespace f4m_1406b2c00 {
class IPackageData;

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

// src: RTTI (BSTDerivedCreator<BGSPackageDataTopic, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataTopic_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b2c00

// @f4 0x1406b2c40
// BGSPackageDataTopic::`scalar deleting destructor'
namespace f4m_1406b2c50 {
extern "C" void BGSTopicSubtypeUnion_dtor(void* base);
extern "C" void BSFixedString_dtor(void* string);
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);
extern "C" void MemoryManager_Deallocate(void* manager, void* object, bool unk);

extern "C" uint8_t DAT_142cee258[];
extern "C" uint8_t DAT_142cee048[];
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// The package-data object.  src: reasoned name
struct PackageData
{
    void* m_pVtable;      // 0x00
    uint64_t m_uField08;  // 0x08
    uint8_t m_auBase10[0x8];  // 0x10
};

// src: reasoned name — the deleting destructor for the package data.
void* BGSPackageDataTopic_scalar_deleting_destructor(PackageData* self, uint32_t flags)
{
    BGSTopicSubtypeUnion_dtor(self->m_auBase10);

    self->m_uField08 &= ~(uint64_t)3;
    void* string = &self->m_uField08;

    self->m_pVtable = DAT_142cee258;
    BSFixedString_dtor(string);

    self->m_pVtable = DAT_142cee048;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_1406b2c50

// @f4 0x1406b2cc0
// BSTDerivedCreator<BGSPackageDataTopic,IPackageData>::Create   bstcreatefactory.h:110
namespace f4m_1406b2cd0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { BSFixedString_ctor_2(this); }
};

class IPackageData {
public:
    virtual ~IPackageData();
};
template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSTopicSubtypeUnion;
extern void BGSTopicSubtypeUnion_ctor(BGSTopicSubtypeUnion*) throw();
class BGSTopicSubtypeUnion {
    int mode;
    union { unsigned generalTopicSubtype; unsigned specificTopicID; };
public:
    BGSTopicSubtypeUnion() { BGSTopicSubtypeUnion_ctor(this); }
};

class BGSPackageDataTopic : public BGSNamedPackageData<IPackageData> {
public:
    virtual ~BGSPackageDataTopic();
private:
    BGSTopicSubtypeUnion Data;
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406b2cd0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataTopic, IPackageData>::Create() const;
}   // namespace f4m_1406b2cd0

// @f4 0x1406b2d50
// BSTDerivedCreator<BGSPackageDataTopic,IPackageData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406b2d60 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void BSTDerivedCreator_Destroy(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406b2d60
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406b2d70
// BGSPackageDataTopic::QType   bgspackagedatatopic.h:78
namespace f4m_1406b2d80 {
class BSFixedString;
extern const BSFixedString BGSPackageDataTopic_Type;

class BGSPackageDataTopic {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the class. The static fixed string names the package data type.
const BSFixedString& BGSPackageDataTopic::GetTypeName() const
{
    return BGSPackageDataTopic_Type;
}
}   // namespace f4m_1406b2d80

// @f4 0x1406b2d80
// BGSPackageDataTopic::QTypeS   bgspackagedatatopic.h:79
namespace f4m_1406b2d90 {
extern void* BGSPackageDataTopic_Type;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03030.
void* BGSPackageDataTopic_QTypeS()
{
    return &BGSPackageDataTopic_Type;
}
}   // namespace f4m_1406b2d90

// @f4 0x142a56db0
// `dynamic initializer for 'BGSPackageDataTopic::Type''   bgspackagedatatopic.cpp:28
namespace f4m_142a56dc0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_Type();
extern uint64_t BGSPackageDataTopic_Type;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_Type() {
    BSFixedString_ctor_2(&BGSPackageDataTopic_Type);
    atexit_f(destroy_Type);
}
}   // namespace f4m_142a56dc0

// @f4 0x142a56dd0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a56de0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a56de0

// @f4 0x142bb87c0
// `dynamic atexit destructor for 'BGSPackageDataTopic::Type''
namespace f4m_142bb87d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSPackageDataTopic_Type;
void BSFixedString_dtor(void *object);

void destroy_Type_2() { BSFixedString_dtor(&BGSPackageDataTopic_Type); }
}   // namespace f4m_142bb87d0

// @f4 0x142bb87d0
// `BGSPackageDataTopic::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSPackageDataTopic''
namespace f4m_142bb87e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataTopic_f;

void InitSDM_2_destroy_autoRegBGSPackageDataTopic_2()
{
    autoRegBGSPackageDataTopic_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb87e0
