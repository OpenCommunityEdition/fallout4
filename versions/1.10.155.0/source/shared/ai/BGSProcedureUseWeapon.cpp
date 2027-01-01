#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <stdint.h>
#include <new>
#include "BSFixedString.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "Actor.h"
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x14070ecb0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14070ecc0 {
uint64_t *lambda_3763db3e_ctor(uint64_t *destination, uint64_t first,
                        uint64_t second) {
  destination[0] = first;
  destination[1] = second;
  return destination;
}
}   // namespace f4m_14070ecc0

// @f4 0x14070ecd0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14070ece0 {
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
}   // namespace f4m_14070ece0

// @f4 0x14070ed10
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14070ed20 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14070ed20

// @f4 0x14070ed20
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14070ed30 {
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
}   // namespace f4m_14070ed30

// @f4 0x14070ed70
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14070ed80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14070ed80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14070ed80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14070ed80* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry14070ed80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry14070ed80** item)
{
    EntryManager14070ed80* manager = DAT_1458cd0a0;
    Entry14070ed80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14070ed80

// @f4 0x14070edc0
// BGSProcedureUseWeapon::GetNumParamsExpected   bgsprocedureuseweapon.cpp:215
namespace f4m_14070edd0 {
// src: RTTI .?AVBGSProcedureUseWeapon@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseWeapon {
public:
    virtual uint32_t BGSProcedureUseWeapon_GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 20 for this class.
uint32_t BGSProcedureUseWeapon::BGSProcedureUseWeapon_GetNumParamsExpected()
{
    return 20;
}
}   // namespace f4m_14070edd0

// @f4 0x14070f100
// BGSProcedureUseWeapon::InitActorLocation   bgsprocedureuseweapon.cpp:388
namespace f4m_14070f110 {
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialLocation(void* self, void* ptr);

struct Cls_14070f110_1 {
    uint8_t unk00[0x10];
    void* ptr10;
    uint8_t unk18[0x10];
    void* ptr28;
    uint8_t unk30[0x30];
};

struct Cls_14070f110_2 {
    uint8_t unk00[0x48];
    void (*fn48)();
};

extern "C" void BGSProcedureUseWeapon_InitActorLocation(void* self, void* a2, void* a3)
{
    Cls_14070f110_1* p = *reinterpret_cast<Cls_14070f110_1**>(reinterpret_cast<uint8_t*>(a2) + 8);
    if (p->ptr28 == nullptr && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x30) == 0) {
        Cls_14070f110_2* v = *reinterpret_cast<Cls_14070f110_2**>(self);
        v->fn48();
    }
    void* rdx = p->ptr10;
    if (rdx != nullptr) {
        BGSVisitProceduresInitActorLocation_SetInitialLocation(a3, rdx);
    }
}
}   // namespace f4m_14070f110

// @f4 0x14070f150
// BGSProcedureUseWeapon::Process   bgsprocedureuseweapon.cpp:235
namespace f4m_14070f160 {
extern "C" int Actor_GetProcessLevel(void* self);
extern "C" void BGSProcedureUseWeapon_ProcessLow(void* self, void* arg);
extern "C" void BGSProcedureUseWeapon_ProcessHigh(void* self, void* arg);

extern "C" void BGSProcedureUseWeapon_Process(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* obj = *reinterpret_cast<void**>(vtable);
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x300) == nullptr) {
        return;
    }
    int result = Actor_GetProcessLevel(obj);
    if (result < 0) {
        return;
    }
    if (result > 1) {
        if (result > 3) {
            return;
        }
        BGSProcedureUseWeapon_ProcessLow(self, arg);
        return;
    }
    BGSProcedureUseWeapon_ProcessHigh(self, arg);
}
}   // namespace f4m_14070f160

// @f4 0x14070f1c0
// BGSProcedureUseWeapon::InitSDM   bgsprocedureuseweapon.cpp:222
namespace f4m_14070f1d0 {
class BGSProcedureUseWeapon; // src: RTTI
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
typedef BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure>    ProcedureUseWeaponCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureUseWeapon_f;
extern "C" uint32_t      DAT_145a05a88;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureUseWeapon();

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

void RegisterProcedureUseWeaponFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "UseWeapon" );

    if ( ( DAT_145a05a88 & 1 ) == 0 )
    {
        DAT_145a05a88 |= 1;
        void* self = new ( &autoRegBGSProcedureUseWeapon_f )
            AutoRegisterFactory<ProcedureUseWeaponCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureUseWeapon_f )
            AutoRegisterCreator<BGSProcedureUseWeapon, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureUseWeapon );
    }
}
}   // namespace f4m_14070f1d0

// @f4 0x140711450
// BGSProcedureUseWeapon::ProcessLow   bgsprocedureuseweapon.cpp:1326
namespace f4m_140711460 {
// src: PC_PDB_2019 0x140711460 (function name, parameter and the absence of locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, TSecond, ...) and the typedef names are
// ours; bytes no member names are gaps named by their offset)

class BGSPackageDataList;
class BGSListForm;
class BGSProcessContext;
class TESObjectCELL;
class TESWorldSpace;
class BGSPackageFlagOverrides;
class BGSProcedureCleanUpContext;
class BGSProcedureTravelExecState;
class BGSProcedureUseWeaponExecState;
class BGSVisitProceduresInitActorLocation;
class BGSTopicSubtypeUnion;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;
class IPackageDataTypeCheck;
class IProcedureTreeExecState;
class TESBoundObject;
class TESFile;
class TESForm;
class WeaponFiredEvent;
enum BSEventNotifyControl;
template <class T0, class TSecond> class BSTArray;
template <class T0> class BSTEventSource;
template <class T0, int I1, template <class, class> class T2> class BSStringT;
template <class T0, class TPolicy> class DynamicMemoryManagementPol;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
class PathingRequest;

// src: PDB 1.10.155 (function operator== of BSFixedString)
// The interned-string equality the scatter table's key comparison uses, in our own words.
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs) { return aLhs.pData == aRhs.pData; }

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template StaticAllocator: the buffer)
template <class TEntry, unsigned int CHUNK>
struct StaticAllocator
{
    char Buffer[CHUNK * sizeof(TEntry)];
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the eight-byte form and the one that picks it by size)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetEntry(const KeyType& aKey) const { return this->GetAt(pTable, this->Hash(aKey), aKey); }

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTStaticHashMapBase: the allocator and the scatter-table type; the typedef name is ours)
template <class TLookup, class TStored, unsigned int CHUNK, template <class> class THashPolicy>
struct BSTStaticHashMapBase
{
    template <class TEntry>
    struct Allocator;

    template <class TLookup2, class TStored2>
    struct ScatterTableType : public BSTScatterTable<TLookup2, TStored2, BSTScatterTableDefaultKVStorage, THashPolicy, Allocator, CHUNK>
    {
    };
};

// src: PDB 1.10.155 (struct template BSTStaticHashMapBase: the nested allocator)
template <class TLookup, class TStored, unsigned int CHUNK, template <class> class THashPolicy>
template <class TEntry>
struct BSTStaticHashMapBase<TLookup, TStored, CHUNK, THashPolicy>::Allocator : public StaticAllocator<TEntry, CHUNK>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    const typename TTraits::TableType::EntryType* GetEntry(const typename TTraits::KeyType& aKey) const { return this->TableType::GetEntry(aKey); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class template BSTStaticHashMap: base)
template <class TLookup, class TStored, unsigned int CHUNK, template <class> class THashPolicy>
class BSTStaticHashMap : public BSTHashMap<TLookup, TStored, BSTStaticHashMapBase<TLookup, TStored, CHUNK, THashPolicy>::ScatterTableType>
{
};

// src: PDB 1.10.155 (struct template IBSTCreator: virtual slots 0 to 2, the size, 0x8)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
    virtual void Destroy(const T*) const = 0;
};

// src: PDB 1.10.155 (class template BSTSingletonImplicit: QInstance with its parameter, the size, 0x1)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 0x1406bf130 (QInstance); src: PDB 1.10.155 (class template BSTFactoryManager: base, the factories table, GetFactory with its parameter)
template <class TLookupKey, class TCreator, unsigned int CHUNK, template <class> class TSingletonPolicy>
class BSTFactoryManager : public TSingletonPolicy<BSTFactoryManager<TLookupKey, TCreator, CHUNK, TSingletonPolicy> >
{
public:
    const TCreator* GetFactory(const TLookupKey& arName)
    {
        const TCreator* pCreator = 0;
        Factories.GetAt(arName, pCreator);
        return pCreator;
    }

    BSTStaticHashMap<TLookupKey, const TCreator*, CHUNK, BSTScatterTableDefaultHashPolicy> Factories;
};

// src: PDB 1.10.155 (class template BSTCreateFactoryManager: base)
template <class TLookupKey, class TObjectType, unsigned int CHUNK>
class BSTCreateFactoryManager : public BSTFactoryManager<TLookupKey, IBSTCreator<TObjectType>, CHUNK, BSTSingletonImplicit>
{
public:
    static TObjectType* Create(const TLookupKey& arIdentifier)
    {
        TObjectType* pCreated = 0;
        const typename BSTStaticHashMap<TLookupKey, const IBSTCreator<TObjectType>*, CHUNK, BSTScatterTableDefaultHashPolicy>::TableType::EntryType* pEntry = QInstance().Factories.GetEntry(arIdentifier);
        if (pEntry && pEntry->QValue())
            pCreated = pEntry->QValue()->Create();
        return pCreated;
    }
};

// src: PDB 1.10.155 (class BGSProcedureTreeExecStateFactory: base)
class BGSProcedureTreeExecStateFactory : public BSTCreateFactoryManager<BSFixedString, IProcedureTreeExecState, 256>
{
};

// src: PDB 1.10.155 (the virtual destructor, virtual slots 1 to 8, the size, 0x8)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext&);
    virtual void RecycleChildren() = 0;
    virtual const BGSTopicSubtypeUnion* GetDialogueTopicSelection() const;
    virtual const IAIWorldLocation* GetHoldPositionLocation() const;
    virtual const BSFixedString& QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer*, CustomActorPackageData*);
    virtual void LoadGame(BGSLoadFormBuffer*, CustomActorPackageData*);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
};

// src: PDB 1.10.155 (class template BGSTypedItem: base, the static TypeName, virtual slot 5 override, the size, 0x8)
template <class T0, class TSecond>
class BGSTypedItem : public TSecond
{
public:
    virtual const BSFixedString& QType() const;

    static BSFixedString TypeName;
};

// the travel exec state's type name (BGSTypedItem<BGSProcedureTravelExecState, IProcedureTreeExecState>::TypeName, src: PDB 1.10.155), read through its placeholder
extern BSFixedString BGSTypedItem_TypeName;

// src: PDB 1.10.155 (class template BSTSmartPointer: the pointer member, the size, 0x8)
template <class T0, template <class> class TPolicy>
class BSTSmartPointer
{
public:
    T0* pPtr;
};

// src: PDB 1.10.155 (base, the members at their offsets, Init and Process with their parameters, the size, 0x30)
class BGSProcedureTravelExecState : public BGSTypedItem<BGSProcedureTravelExecState, IProcedureTreeExecState>
{
public:
    // src: PC_PDB_2019 0x140702750
    void Init(const IAIWorldLocation* apDestination);
    // src: PC_PDB_2019 0x140702790
    void Process(BGSProcessContext& arContext, bool abRideHorse);

    const IAIWorldLocation* pDestination;                                            // 08
    const class IPackageDataAIWorldLocationHandle* pPackLocData;                       // 10
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;       // 18
    bool bNewPackage;                                                                  // 20
    bool bDoneClothesChange;                                                           // 21
    bool bPreferPreferredPath;                                                         // 22
    bool bAtDestination;                                                               // 23
    bool bForceSoftRadius;                                                             // 24
    bool bForceHardRadius;                                                             // 25
    bool bIgnoreHeading;                                                               // 26
    bool bSearchForLandingSite;                                                        // 27
    bool bAllowWarpingInDialogue;                                                      // 28
    bool bTriggeredLandingProcedure;                                                   // 29
    uint8_t unknown02a[0x6];
};

// src: PDB 1.10.155 (the destructor, virtual slots 1 to 26, the size, 0x8)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const = 0;
    virtual void RecycleChildren() const = 0;
    virtual bool IsInSameSpaceAs(TESObjectREFR*) const = 0;
    virtual float GetRefDistanceSqFrom(TESObjectREFR*) const = 0;
    virtual bool IsRefAt(TESObjectREFR*) const = 0;
    virtual float GetOrientation() const = 0;
    virtual const NiPoint3& GetLocationCoord() const = 0;
    virtual TESObjectCELL* GetParentCell() const = 0;
    virtual TESWorldSpace* GetWorldSpace() const = 0;
    virtual float GetOuterBoundRadius() const = 0;
    virtual float GetRadius() const = 0;
    virtual bool IsMobile() const = 0;
    virtual bool GetPathingShouldOrientAtEnd() const = 0;
    virtual bool GetPreferSoftPathing() const = 0;
    virtual float GetPathingOrientAtEndTolerance() const = 0;
    virtual bool GetWorldLocation(class BGSWorldLocation&) const = 0;
    virtual bool IsSpherical() const = 0;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAsRef() const = 0;
    virtual bool IsValid() const = 0;
    virtual bool IsAirborne() const = 0;
    virtual float GetHeight() const = 0;
    virtual void SetRadius(float);
    virtual const BSFixedString& QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer*) const = 0;
    virtual void LoadGame(BGSLoadFormBuffer*) = 0;
    virtual void InitLoadGame(BGSLoadFormBuffer*) = 0;
};

// src: PDB 1.10.155 (enumeration PROCESS_TYPE)
enum PROCESS_TYPE : int
{
};

// src: PDB 1.10.155 (the members at their offsets, the size, 0x38)
class BGSProcessParams
{
public:
    Actor& rProcessingActor;          // 00
    class TESQuest* pQuest;           // 08
    BGSPackageDataList& PackageData;  // 10
    class ActorPackage& rActorPackage; // 18
    class IVisitProcedures& rVisitor; // 20
    float fSeconds;                   // 28
    PROCESS_TYPE eProcessLevel;       // 2c
    bool bPackageDone;                // 30
    bool bEvaluateConditions;         // 31
    bool bContinueProcessing;         // 32
    bool bProcedureControlsSpeedAtPathEnd;  // 33
    bool bLoadIntoFurniture;          // 34
    uint8_t unknown035[0x3];
};

// src: PC_PDB_2019 0x140717100 (SetNodeFailed); src: PDB 1.10.155 (the members at their offsets, the size, 0x18)
class BGSProcessContext
{
public:
    void SetNodeFailed();
    Actor& QActor() const { return rParams.rProcessingActor; }

    BGSProcessParams& rParams;                  // 00
    IProcedureTreeExecState& rExecState;        // 08
    bool bNodeDone;                             // 10
    bool bNodeSucceeded;                        // 11
    bool bSuccessCompletesPackage;              // 12
    uint8_t unknown013[0x5];
};

// src: PDB 1.10.155 (bases at 0 and 8, the members at their offsets, QInitialized, the size, 0x50)
class BGSProcedureUseWeaponExecState : public BGSTypedItem<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>, public BSTEventSink<WeaponFiredEvent>
{
public:
    bool QInitialized() const { return pWeaponObject != 0 || uiWeaponType != 0; }

    virtual ~BGSProcedureUseWeaponExecState();
    virtual void RecycleChildren();
    virtual BSEventNotifyControl ProcessEvent(const WeaponFiredEvent&, BSTEventSource<WeaponFiredEvent>*);

    const IAIWorldLocation* pLocation;                                          // 10
    const IAIWorldLocation* pTargetLocation;                                    // 18
    BGSProcedureTravelExecState* pTravelExecState;                              // 20
    TESBoundObject* pWeaponObject;                                              // 28
    unsigned int uiWeaponType;                                                  // 30
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAttacker;   // 34
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAttackTarget; // 38
    unsigned int eUseWeaponStatus;                                              // 3c
    float fUseItemTimer;                                                        // 40
    short sShotsToFire;                                                         // 44
    short sShotsFired;                                                          // 46
    short sVolleysFired;                                                        // 48
    unsigned char ucPowerAttacks;                                               // 4a
    unsigned char ucNormalAttacks;                                              // 4b
    uint8_t unknown04c[0x4];
};

// src: PDB 1.10.155 (the destructor, virtual slots 1 to 31, the size, 0x8)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void Copy(IProcedure*);
    virtual bool Compare(IProcedure*);
    virtual void Save();
    virtual void Load(TESFile*);
    virtual void InitItem(TESForm*) = 0;
    virtual bool Validate(BGSProcessContext&) const = 0;
    virtual bool ValidateExecState(const IProcedureTreeExecState&) const = 0;
    virtual IProcedureTreeExecState* CreateExecState() const = 0;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const = 0;
    virtual void InitActorAnimPose(BGSProcessContext&) const = 0;
    virtual void Process(BGSProcessContext&) const = 0;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFollowTarget(BGSProcessContext&) const = 0;
    virtual const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>* GetEscortTargets(BGSProcessContext&) const = 0;
    virtual bool CheckGuardWarnTargets(BGSProcessContext&, BGSListForm&) const = 0;
    virtual bool GetWarningToLeave(BGSProcessContext&) const = 0;
    virtual unsigned int GetNumParamsExpected() const = 0;
    virtual const IPackageDataTypeCheck& QExpectedParamType(unsigned int) const = 0;
    virtual const char* QExpectedParamName(unsigned int) const = 0;
    virtual bool GetParamRequired(unsigned int) const = 0;
    virtual bool GetCanSucceed() const = 0;
    virtual bool GetSuccessCompletesPackage() const = 0;
    virtual bool GetContinueWhenDone() const = 0;
    virtual bool GetSandbox() const = 0;
    virtual bool GetCombatProcedure() const = 0;
    virtual bool IsForceGreet() const = 0;
    virtual bool GetAllowPreferredSpeed() const = 0;
    virtual const BGSPackageFlagOverrides* GetFlagOverrides() const = 0;
    virtual void SetFlagOverrides(BGSPackageFlagOverrides*) = 0;
    virtual void SetParameterListToPointerMode(const BGSPackageDataList&, bool) = 0;
    virtual const BSFixedString& QType() const = 0;
};

// src: PDB 1.10.155 (base, the nested class ParameterArray, the members at their offsets, virtual slots 32 to 34 and the overrides declared, the size, 0x38)
class BGSProcedureBase : public IProcedure
{
public:
    class ParameterArray
    {
    public:
        uint8_t unknown000[0x20];
    };

    virtual ~BGSProcedureBase();
    virtual bool GetMentalOnly() const;
    virtual bool CanHaveFlagOverrides() const;
    virtual void SetSuccessCompletesPackage(bool);
    virtual void InitItem(TESForm*);
    virtual bool Validate(BGSProcessContext&) const;
    virtual bool ValidateExecState(const IProcedureTreeExecState&) const;
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void InitActorAnimPose(BGSProcessContext&) const;
    virtual void Process(BGSProcessContext&) const = 0;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFollowTarget(BGSProcessContext&) const;
    virtual const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>* GetEscortTargets(BGSProcessContext&) const;
    virtual bool CheckGuardWarnTargets(BGSProcessContext&, BGSListForm&) const;
    virtual bool GetWarningToLeave(BGSProcessContext&) const;
    virtual bool GetCanSucceed() const;
    virtual bool GetSuccessCompletesPackage() const;
    virtual bool GetContinueWhenDone() const;
    virtual bool GetSandbox() const;
    virtual bool GetCombatProcedure() const;
    virtual bool IsForceGreet() const;
    virtual bool GetAllowPreferredSpeed() const;
    virtual const BGSPackageFlagOverrides* GetFlagOverrides() const;
    virtual void SetFlagOverrides(BGSPackageFlagOverrides*);
    virtual void SetParameterListToPointerMode(const BGSPackageDataList&, bool);

    ParameterArray Parameters;               // 08
    unsigned int uiFlags;                    // 28
    uint8_t unknown02c[0x4];
    BGSPackageFlagOverrides* pFlagOverrides; // 30
};

extern const IPackageDataTypeCheck* const kProcedureUseWeaponParamTypes[];
// src: PDB 1.10.155 (class template, from its instance BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes> (the parameter names are ours), base, virtual slot 35 and the overrides declared, the size, 0x38)
template <class T0, const IPackageDataTypeCheck* const* TSecond>
class BGSProcedureTyped : public T0
{
public:
    virtual const BSFixedString& QExpectedParamTypeName(unsigned int) const;
    virtual unsigned int GetNumParamsExpected() const = 0;
    virtual const IPackageDataTypeCheck& QExpectedParamType(unsigned int) const;
    virtual const char* QExpectedParamName(unsigned int) const;
    virtual bool GetParamRequired(unsigned int) const;
    virtual const BSFixedString& QType() const;
};

// src: PDB 1.10.155 (base, the destructor, the overrides declared, ProcessLow, the size, 0x38)
class BGSProcedureUseWeapon : public BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>
{
public:
    virtual ~BGSProcedureUseWeapon();
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void Process(BGSProcessContext&) const;
    virtual unsigned int GetNumParamsExpected() const;

    void ProcessLow(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x140711460
void BGSProcedureUseWeapon::ProcessLow(BGSProcessContext& arContext) const
{
    Actor& rActor = arContext.QActor();  // Q14: the processing actor, kept for the bytes (the PDB lists no such local)
    if (!rActor.pCurrentProcess)
        return;

    BGSProcedureUseWeaponExecState& rExecState = static_cast<BGSProcedureUseWeaponExecState&>(arContext.rExecState);
    if (!rExecState.QInitialized())
        InitExecState(arContext);
    if (rExecState.QInitialized())
    {
        arContext.SetNodeFailed();
        return;
    }

    if (rExecState.pLocation && !rExecState.pLocation->IsInSameSpaceAs(&rActor))
    {
        if (!rExecState.pTravelExecState)
        {
            rExecState.pTravelExecState =
                static_cast<BGSProcedureTravelExecState*>(BGSProcedureTreeExecStateFactory::Create(BGSTypedItem_TypeName));
            rExecState.pTravelExecState->Init(rExecState.pLocation);
        }
        if (rExecState.pTravelExecState)
            rExecState.pTravelExecState->Process(arContext, false);
    }
}
}   // namespace f4m_140711460

// @f4 0x1407115b0
// BGSProcedureUseWeaponExecState::BGSProcedureUseWeaponExecState   bgsprocedureuseweapon.cpp:1415
namespace f4m_1407115c0 {
class WeaponFiredEvent;

// src: RTTI (vtable ??_7?$BSTEventSink@VWeaponFiredEvent@@@@6B@)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() throw() {}
    virtual int ProcessEvent(const Event* event, void* source) = 0;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState() throw() {}
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

extern uint32_t BSUntypedPointerHandle_hNull;

void TESObjectWEAP_RegisterWeaponFiredEvent(void* sink) throw();

class BGSProcedureUseWeaponExecState : public BGSTypedItem<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>, public BSTEventSink<WeaponFiredEvent>
{
public:
    BGSProcedureUseWeaponExecState() throw();
    virtual ~BGSProcedureUseWeaponExecState() throw();
    virtual int ProcessEvent(const WeaponFiredEvent* event, void* source);
    void* ptr10;
    void* ptr18;
    void* ptr20;
    void* ptr28;
    uint32_t value30;
    uint32_t value34;
    uint32_t value38;
    float pair3c[2];
    float pair44[2];
};
BGSProcedureUseWeaponExecState::BGSProcedureUseWeaponExecState() throw() : ptr10(0), ptr18(0), ptr20(0), ptr28(0), value30(0), value34(BSUntypedPointerHandle_hNull), value38(BSUntypedPointerHandle_hNull)
{
    pair3c[0] = pair3c[1] = 0.0f;
    pair44[0] = pair44[1] = 0.0f;
    TESObjectWEAP_RegisterWeaponFiredEvent(static_cast<BSTEventSink<WeaponFiredEvent>*>(this));
}
}   // namespace f4m_1407115c0

// @f4 0x140711620
// BGSProcedureUseWeaponExecState::~BGSProcedureUseWeaponExecState   bgsprocedureuseweapon.cpp:1422
namespace f4m_140711630 {
uint64_t BGSProcedureUseWeaponExecState_RecycleChildren();
uint64_t TESObjectWEAP_UnregisterWeaponFiredEvent(uint64_t);

extern unsigned char DAT_142cfa968[];
extern unsigned char DAT_142cfa9b8[];
extern unsigned char DAT_142cfa948[];
extern unsigned char DAT_142c49808[];

uint64_t BGSProcedureUseWeaponExecState_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfa968);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cfa9b8);
    BGSProcedureUseWeaponExecState_RecycleChildren();
    TESObjectWEAP_UnregisterWeaponFiredEvent(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cfa948);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c49808);
    return reinterpret_cast<uintptr_t>(DAT_142c49808);
}
}   // namespace f4m_140711630

// @f4 0x140711680
// BGSProcedureUseWeaponExecState::ProcessEvent   bgsprocedureuseweapon.cpp:1433
namespace f4m_140711690 {
struct NiRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct BSHandleRefObject : NiRefObject
{
};

struct TESObjectREFR
{
    unsigned char pad0[0x20];
    BSHandleRefObject handleRefObject;      // +0x20
};

struct BSPointerHandleSmartPointerBase
{
    BSPointerHandleSmartPointerBase() {}
    BSPointerHandleSmartPointerBase(const BSPointerHandleSmartPointerBase&) {}
};

struct ActorSmartPointer : BSPointerHandleSmartPointerBase
{
    TESObjectREFR* m_pObject;
};

void BSPointerHandleManagerInterface_GetSmartPointer(void* apHandle, ActorSmartPointer* aspOut);

struct ExecContext_140711690
{
    char pad00[8];
    TESObjectREFR* target;                  // 0x08
};

class BGSProcedureUseWeaponExecState
{
public:
    virtual void v00();
    virtual int BGSProcedureUseWeaponExecState_ProcessEvent(ExecContext_140711690* ctx);

    char pad08[0x2c - 8];
    uint32_t handle;                        // 0x2c
    char pad30[0x3e - 0x30];
    uint16_t counter;                       // 0x3e
};

int BGSProcedureUseWeaponExecState::BGSProcedureUseWeaponExecState_ProcessEvent(ExecContext_140711690* ctx)
{
    ActorSmartPointer sp;
    sp.m_pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &sp);
    TESObjectREFR* refr = sp.m_pObject;
    if (refr)
    {
        if (refr == ctx->target)
            ++counter;
        refr->handleRefObject.DecRefHandle();
    }
    return 0;
}
}   // namespace f4m_140711690

// @f4 0x140711a30
// BGSProcedureUseWeaponExecState::RecycleChildren   bgsprocedureuseweapon.cpp:1601
namespace f4m_140711a40 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t);
typedef void (*StoredCallback6)(uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance_2();
uint64_t BSTFactoryManager_GetFactory(uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance_3();
uint64_t BSTFactoryManager_GetFactory_2(uint64_t, uint64_t);

void BGSProcedureUseWeaponExecState_RecycleChildren(int64_t argument1)



{

  int64_t *value1;

  uint64_t value2;

  uint64_t value3;

  int64_t *value4;

  

  value1 = *(int64_t **)(argument1 + 0x10);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_2();

    value4 = (int64_t *)BSTFactoryManager_GetFactory((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t **)(argument1 + 0x18);

  *(uint64_t *)(argument1 + 0x10) = 0;

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_2();

    value4 = (int64_t *)BSTFactoryManager_GetFactory((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback4*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t **)(argument1 + 0x20);

  *(uint64_t *)(argument1 + 0x18) = 0;

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x28)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_3();

    value4 = (int64_t *)BSTFactoryManager_GetFactory_2((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback6*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  *(uint64_t *)(argument1 + 0x20) = 0;

  return;

}
}   // namespace f4m_140711a40

// @f4 0x140711b40
// BGSProcedureUseWeaponExecState::SaveGame   bgsprocedureuseweapon.cpp:1499
namespace f4m_140711b50 {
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
class BGSProcedureUseWeaponExecState {
public:
  void SaveGame(BGSSaveFormBuffer *out, void *context) const;
  void *procedureType;
  void *eventSink;
  ProcedureItem *target, *location;
  ProcedureState *child;
  TESForm *weapon;
  unsigned stage;
  ReferenceHandle targetHandle, sourceHandle;
  unsigned counter;
  float delay;
  unsigned short shots, volleys, remaining;
  unsigned char flags, mode;
};
// src: RTTI BGSProcedureUseWeaponExecState, virtual slot 6
void BGSProcedureUseWeaponExecState::SaveGame(BGSSaveFormBuffer *out,
                                              void *context) const {
  {
    bool present = this->target != 0;
    out->SaveData(&present, sizeof(present));
    if (present) {
      BGSSaveGameBuffer_SaveString(
          out, BSFixedString_QString(this->target->methods->type(this->target)), false);
      this->target->methods->save(this->target, out);
    }
  }
  {
    bool present = this->location != 0;
    out->SaveData(&present, sizeof(present));
    if (present) {
      BGSSaveGameBuffer_SaveString(
          out, BSFixedString_QString(this->location->methods->type(this->location)),
          false);
      this->location->methods->save(this->location, out);
    }
  }
  bool present = this->child != 0;
  out->SaveData(&present, sizeof(present));
  if (present)
    this->child->methods->save(this->child, out, context);
  BGSSaveGameBuffer_SaveFormID(out, this->weapon, false);
  out->SaveData(&this->stage, sizeof(this->stage));
  {
    ReferenceHandle handle = this->targetHandle;
    ObjectReference *ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, ref);
    ResolvedReference resolved(ref);
    BGSSaveGameBuffer_SaveFormID(out, resolved.value, false);
    resolved.release();
  }
  {
    ReferenceHandle handle = this->sourceHandle;
    ObjectReference *ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, ref);
    ResolvedReference resolved(ref);
    BGSSaveGameBuffer_SaveFormID(out, resolved.value, false);
    resolved.release();
  }
  out->SaveData(&this->shots, sizeof(this->shots));
  out->SaveData(&this->volleys, sizeof(this->volleys));
  out->SaveData(&this->remaining, sizeof(this->remaining));
  out->SaveData(&this->delay, sizeof(this->delay));
  out->SaveData(&this->mode, sizeof(this->mode));
  out->SaveData(&this->flags, sizeof(this->flags));
}
}   // namespace f4m_140711b50

// @f4 0x140711e50
// BGSProcedureUseWeaponExecState::LoadGame   bgsprocedureuseweapon.cpp:1538
namespace f4m_140711e60 {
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

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ProcedureTreeExecStateFactory;

extern const BSFixedString BGSTypedItem_TypeName;      // type name of the travel exec state

// src: RTTI (BGSProcedureTravelExecState)
class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (BSTEventSink<WeaponFiredEvent>)
class WeaponFiredEventSink
{
public:
    virtual ~WeaponFiredEventSink();
};

// src: reasoned name (reads a form ID and looks the form up)
template <class T>
inline T* LoadForm(BGSLoadGameBuffer* buffer)
{
    uint32_t formID = 0;
    buffer->LoadFormID(formID);
    return dynamic_cast<T*>(TESForm::GetFormByNumericID(formID));
}

// src: PC_PDB_2019 (BGSProcedureUseWeaponExecState)
class BGSProcedureUseWeaponExecState : public IProcedureTreeExecState, public WeaponFiredEventSink
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pLocation;                      // 10
    const IAIWorldLocation* pTargetLocation;                // 18
    BGSProcedureTravelExecState* pTravelExecState;          // 20
    TESBoundObject* pWeaponObject;                          // 28
    uint32_t uiWeaponType;                                  // 30
    BSPointerHandle<TESObjectREFR> hAttacker;               // 34
    BSPointerHandle<TESObjectREFR> hAttackTarget;           // 38
    uint32_t eUseWeaponStatus;                              // 3c
    float fUseItemTimer;                                    // 40
    int16_t sShotsToFire;                                   // 44
    int16_t sShotsFired;                                    // 46
    int16_t sVolleysFired;                                  // 48
    uint8_t ucPowerAttacks;                                 // 4a
    uint8_t ucNormalAttacks;                                // 4b
};

// src: PC_PDB_2019 0x140711e60
void BGSProcedureUseWeaponExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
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
    bool btravelExecState;
    apLoadGameBuffer->LoadDataEndian(&btravelExecState, sizeof(btravelExecState), sizeof(btravelExecState));
    if (btravelExecState) {
        IProcedureTreeExecState* state = 0;
        IBSTCreator<IProcedureTreeExecState>* creator = BSTSingletonImplicit<ProcedureTreeExecStateFactory>::QInstance().GetCreator(BGSTypedItem_TypeName);
        if (creator)
            state = creator->Create();
        pTravelExecState = static_cast<BGSProcedureTravelExecState*>(state);
        pTravelExecState->LoadGame(apLoadGameBuffer, apCustomData);
    }
    pWeaponObject = LoadForm<TESBoundObject>(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&uiWeaponType, sizeof(uiWeaponType), sizeof(uiWeaponType));
    apLoadGameBuffer->LoadFormID(hAttacker);
    apLoadGameBuffer->LoadFormID(hAttackTarget);
    apLoadGameBuffer->LoadDataEndian(&sShotsToFire, sizeof(sShotsToFire), sizeof(sShotsToFire));
    apLoadGameBuffer->LoadDataEndian(&sShotsFired, sizeof(sShotsFired), sizeof(sShotsFired));
    apLoadGameBuffer->LoadDataEndian(&sVolleysFired, sizeof(sVolleysFired), sizeof(sVolleysFired));
    apLoadGameBuffer->LoadDataEndian(&fUseItemTimer, sizeof(fUseItemTimer), sizeof(fUseItemTimer));
    apLoadGameBuffer->LoadDataEndian(&ucNormalAttacks, sizeof(ucNormalAttacks), sizeof(ucNormalAttacks));
    apLoadGameBuffer->LoadDataEndian(&ucPowerAttacks, sizeof(ucPowerAttacks), sizeof(ucPowerAttacks));
    eUseWeaponStatus = 0;
}
}   // namespace f4m_140711e60

// @f4 0x1407121c0
// BGSProcedureUseWeaponExecState::InitLoadGame   bgsprocedureuseweapon.cpp:1587
namespace f4m_1407121d0 {
struct Object;
class Type1_10;
class Type2_18;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	Type2_18* p18;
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

class Type2_18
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



void BGSProcedureUseWeaponExecState_InitLoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	v0->V26();
	}
	Type2_18* v1 = apThis->p18;
	if (v1)
	{
	v1->V26(auiArg1);
	}
}
}   // namespace f4m_1407121d0

// @f4 0x140712220
// <lambda_72c298def8ded941d20503b92ba8dc31>::operator()   aiprocess.h:1380
namespace f4m_140712230 {
void BSTArray_Add(void* target);

int32_t lambda_72c298de_op_call(void** owner)
{
    BSTArray_Add(*owner);
    return true;
}
}   // namespace f4m_140712230

// @f4 0x140712250
// <lambda_d1af22c5f02de0bb14a3c3c3ac3c9a87>::operator()   aiprocess.h:1395
namespace f4m_140712260 {
void BSTArray_Add_2(void* target);

int32_t lambda_d1af22c5_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_140712260

// @f4 0x140712270
// <lambda_44e31d9363935ce4eea659aa6944e4c3>::operator()   bgsbasealias.h:166
namespace f4m_140712280 {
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
int lambda_44e31d93_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140712280

// @f4 0x1407122a0
// <lambda_44e31d9363935ce4eea659aa6944e4c3>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1407122b0 {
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
int lambda_44e31d93(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1407122b0

// @f4 0x140712320
// <lambda_c90f35d1385197946b382cdf889f24a6>::operator()   bgsprocedureuseweapon.cpp:620
namespace f4m_140712330 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;
struct Object13;

struct Object
{
    Object3* m0;
    Object5* m8;
    void* m10;
    Object11* m18;
    Object8* m20;
    Object9* m28;
    Object10* m30;
    Object13* m38;
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object3
{
    int m0;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    virtual void* vf0(int);
    int m8;
};

struct Object7
{
    virtual void* vf0(int);
    int m8;
};

struct Object8
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object9
{
    unsigned char m0;
};

struct Object10
{
    int m0;
};

struct Object11
{
    Object12* m0;
};

struct Object12
{
    uint8_t pad0[0x2cf];
    unsigned char m2cf;
};

struct Object13
{
    unsigned char m0;
};

struct StackObj30
{
    uint8_t pad0[0x8];
    Object7* m8;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object6* m8;
};

void BGSObjectInstance_op_assign(void*, void*);
unsigned char TESPackage_FormMatchesPackageObjectType(void*, int);
void* Actor_GetCurrentAmmo(void*, int);
void* Actor_EquipAmmo(void*, int);
Object4* Actor_GetEquippedItem(void*, void*, int);
void* Actor_GetCurrentWeapon(void*, void*, int);

bool lambda_c90f35d1_op_call(Object* apArg1, Object2* apArg2)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    apArg1->m0->m0 = apArg2->m18;
    Object4* result = (Object4*)(Actor_GetEquippedItem(apArg1->m10, &tmp, apArg1->m0->m0));
    apArg1->m8->m0 = result->m0;
    Object6* value = tmp.m8;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m8) == 0)
        {
            value->vf0(1);
        }
    }
    void* result3 = Actor_GetCurrentWeapon(apArg1->m10, &tmp2, apArg1->m0->m0);
    BGSObjectInstance_op_assign((&apArg1->m18)[0], result3);
    Object6* value4 = (Object6 *)(tmp2.m8);
    if (0 != value4)
    {
        if (_InterlockedDecrement((long*)&value4->m8) == 0)
        {
            value4->vf0(1);
        }
    }
    if (apArg1->m20->m28 != 0)
    {
        apArg1->m28->m0 = ((void*)apArg1->m8->m0 == (void*)apArg1->m20->m28);
    }
    else
    {
        unsigned char result6 = TESPackage_FormMatchesPackageObjectType(apArg1->m8->m0, apArg1->m30->m0);
        apArg1->m28->m0 = result6;
    }
    unsigned char flags = apArg1->m18->m0->m2cf;
    if (!((unsigned char)(flags - 7) & 0xFD))
    {
        void* result7 = Actor_GetCurrentAmmo(apArg1->m10, apArg1->m0->m0);
        if (result7 == 0)
        {
            Actor_EquipAmmo(apArg1->m10, apArg1->m0->m0);
            void* result9 = Actor_GetCurrentAmmo(apArg1->m10, apArg1->m0->m0);
            if (result9 == 0)
            {
                apArg1->m28->m0 = 0;
                apArg1->m38->m0 = 1;
            }
        }
    }
    return apArg1->m28->m0 == 0;
}
}   // namespace f4m_140712330

// @f4 0x1407126e0
// UnitTestBGSProcedureUseWeapon   bgsprocedureuseweapon.cpp:1623
namespace f4m_1407126f0 {
struct BSFixedString_1407126f0 {
    const char* data;
};

struct _Obj_1407126f0 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1407126f0 {
    void** vtbl;
    _Obj_1407126f0* GetObj() {
        typedef _Obj_1407126f0* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1407126f0 {
    const char* key;
    _Val_1407126f0* val;
    _Entry_1407126f0* next;
};

extern "C" {
    extern BSFixedString_1407126f0 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1407126f0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1407126f0* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1407126f0* entries;

    _Entry_1407126f0* Find(uint32_t h, const BSFixedString_1407126f0& key) {
        _Entry_1407126f0* res = 0;
        if (entries) {
            _Entry_1407126f0* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1407126f0* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1407126f0() {
    _Table_1407126f0* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_1407126f0& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_1407126f0* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1407126f0* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1407126f0

// @f4 0x1407127a0
// <lambda_56e7361f839c83a13c8e66b6e894baa7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407127b0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_56e7361f_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407127b0

// @f4 0x140712820
// <lambda_e27bd4810e2e1a3ad8f6403d01fb0732>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140712830 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e27bd481_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140712830

// @f4 0x1407128d0
// <lambda_b9c0aa90a26542307a47a42feb98cb98>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407128e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b9c0aa90_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407128e0

// @f4 0x1407128f0
// <lambda_b9c0aa90a26542307a47a42feb98cb98>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140712900 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_b9c0aa90(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140712900

// @f4 0x140712940
// <lambda_48558cb665af468dad6e69938aab92e3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140712950 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140712950 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140712950 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140712950* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140712950* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_48558cb6_op_call(void* context, Entry140712950** item)
{
    EntryManager140712950* manager = DAT_1438ccfd0;
    Entry140712950* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140712950

// @f4 0x140712990
// <lambda_48558cb665af468dad6e69938aab92e3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407129a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_48558cb6(ManagedObject* const& object)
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
}   // namespace f4m_1407129a0

// @f4 0x140712a10
// <lambda_e8f67e45be97c293885cc3bb00698956>::operator()   aiprocess.h:1441
namespace f4m_140712a20 {
// src: modding community (TESForm_140712a20, formType at 0x1A)
struct TESForm_140712a20
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_Add(void* array, TESForm_140712a20* const& form);

struct FormTypeFilter_140712a20
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_e8f67e45_op_call(const FormTypeFilter_140712a20* filter, TESForm_140712a20* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_140712a20

// @f4 0x140712a50
// <lambda_6ced74c966475748a590af05660cb95b>::operator()   aiprocess.h:1453
namespace f4m_140712a60 {
void BSTArray_Add_2(void* apArg1);

int lambda_6ced74c9_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140712a60

// @f4 0x140712bb0
// <lambda_447064fae2e6a79bc2eb166552b29631>::operator()   aiprocess.h:1441
namespace f4m_140712bc0 {
struct Form_140712bc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140712bc0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140712bc0** form);

struct Functor_140712bc0
{
    const uint8_t* formType;
    Collector_140712bc0** collector;

    uint32_t operator()(Form_140712bc0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_447064fa_op_call(Functor_140712bc0* self, Form_140712bc0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140712bc0

// @f4 0x140712c40
// BSTArray<BSTTuple<NiPointer<BGSAttackData>,float>,BSScrapArrayAllocator>::Add<NiPointer<BGSAttackData>,float>   bstarray.inl:641
namespace f4m_140712c50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object4
{
    void* m0;
    float m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c49db8[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_Add_3(Object* aP0, Object2* aP1, float apArg1)
{
    StackObj20 tmp;
    tmp.m0 = DAT_142c49db8;
    tmp.m8 = aP0;
    int result = BSTArrayBase_AddUninitialized(&aP0->m18, &tmp, aP0->m10, 0x10);
    if (result != -1)
    {
        Object3* value4 = aP1->m0;
        if (value4 != 0)
        {
            _InterlockedIncrement((long*)&value4->m8);
        }
        Object4* sub = (Object4*)((uint8_t*)aP0->m8 + ((uint64_t)(uint32_t)result << 4));
        if (sub != 0)
        {
            sub->m0 = value4;
            if (value4 != 0)
            {
                _InterlockedIncrement((long*)&value4->m8);
            }
            sub->m8 = apArg1;
            sub->m0 = value4;
        }
        if (value4 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value4->m8);
            if (count0 == 0)
            {
                value4->vf1();
            }
        }
    }
    if (aP1->m0 != 0)
    {
        Object3* value7 = aP1->m0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf1();
        }
    }
    return result;
}
}   // namespace f4m_140712c50

// @f4 0x140712d60
// Find<InteractionUtils::InteractionCombatData,<lambda_462fdddb444bead400786d1fb7711db2>,BSScrapArrayAllocator,BSFixedString>   bstarrayalg.h:197
namespace f4m_140712d70 {
struct Item
{
    uint8_t unknown000[0x18];
    uint64_t key;
    uint8_t unknown020[0x8];
};

struct List
{
    uint8_t unknown000[0x8];
    Item* items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct Target
{
    uint64_t key;
};

int Find_f(List* object, Target* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (uint32_t index = startIndex; index < count; ++index)
    {
        if (result != -1)
            break;
        if (object->items[index].key == target->key)
            result = (int)index;
    }
    return result;
}
}   // namespace f4m_140712d70

// @f4 0x140712dc0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_6895fb164bb9d82c54710ab4354eec6e> >   bstarray.h:712
namespace f4m_140712dd0 {
// BSTArray_ForEach: hands each item of an array whose object has the filter's type to lambda_c90f35d1_op_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t lambda_c90f35d1_op_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? lambda_c90f35d1_op_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_ForEach(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_ForEach(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140712dd0

// @f4 0x140712e60
// TESContainer::ForEachContainerObject<<lambda_186ccedc1abb328ffd3eff0b23b765da> >   tescontainer.h:183
namespace f4m_140712e70 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t GetObjectbyPackObjTypeFunctor_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = GetObjectbyPackObjTypeFunctor_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140712e70

// @f4 0x140712ef0
// AIProcess::ForEachEquippedItem<<lambda_3d58248175f9bd040dcc1d0d77c5df28> >   aiprocess.h:1438
namespace f4m_140712f00 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult_140d23300 : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140d23300;

struct TESForm_140d23300 {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem_140d23300 {
	TESForm_140d23300* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray_140d23300 {
	EquippedItem_140d23300* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9_140d23300 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(AIProcess_140d23300* thisPtr);
EquippedItemArray_140d23300* __fastcall AIProcess_GetEquippedItemArray(AIProcess_140d23300* thisPtr);

BSContainer::ForEachResult_140d23300 __fastcall lambda_c90f35d1_op_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor,
	EquippedItem_140d23300* arItem);

BSContainer::ForEachResult_140d23300 __fastcall AIProcess_ForEachEquippedItem(
	AIProcess_140d23300* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9_140d23300& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray_140d23300* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult_140d23300 result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem_140d23300* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem_140d23300* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = lambda_c90f35d1_op_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace f4m_140712f00

// @f4 0x140712fe0
// AIProcess::ForEachEquippedWeapon<<lambda_c90f35d1385197946b382cdf889f24a6> >   aiprocess.h:1452
namespace f4m_140712ff0 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem(process, 0x2b, &slot);
}
}   // namespace f4m_140712ff0

// @f4 0x1407130f0
// LoadedReferenceMap::ForEachRef<<lambda_36a9ba64d93d9b07b73d77ce660cc4c0> >   bgsloadedreferencecollection.h:59
namespace f4m_140713100 {
class LockedKeyCollection;
class KeyTable140713100;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl(KeyTable140713100* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_140713100(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = key;
    KeyTable140713100* table = reinterpret_cast<KeyTable140713100*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace f4m_140713100

// @f4 0x140713130
// AutoRegisterCreator<BGSProcedureUseWeapon,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureUseWeapon,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_140713140 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142cfaae8[];
extern const void* const DAT_142cfab08[];

struct FixedString140713140 {
    const char* data;
};

struct FactoryManager140713140 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140713140* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString140713140& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140713140 {
    const void* const* vftable;

    AutoRegisterCreator140713140* AutoRegisterCreator_ctor(const FixedString140713140& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140713140* AutoRegisterCreator140713140::AutoRegisterCreator_ctor(const FixedString140713140& name)
{
    vftable = DAT_142cfaae8;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142cfab08;
    return this;
}
}   // namespace f4m_140713140

// @f4 0x140713180
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeapon,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeapon,IProcedure>   bstfactory.h:205
namespace f4m_140713190 {
class BGSProcedureUseWeapon;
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
AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IProcedure>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140713190

// @f4 0x1407131d0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseWeaponParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureUseWeaponParamTypes>
namespace f4m_1407131e0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureUseWeaponParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1407131e0 {
    ParamArray_1407131e0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1407131e0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1407131e0 {
    ParamList_1407131e0() { flag = false; }

    ParamArray_1407131e0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1407131e0  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1407131e0

// @f4 0x140713230
// BSScrapArray<BSTTuple<NiPointer<BGSAttackData>,float> >::BSScrapArray<BSTTuple<NiPointer<BGSAttackData>,float> >   bsscraparray.inl:35
namespace f4m_140713240 {
// A BSScrapArray of 16-byte items: the allocator first, then the element count.
struct BSScrapArray16 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scrap array and reserves room for capacity items.
BSScrapArray16* BSScrapArray_ctor(BSScrapArray16* array, uint32_t capacity) {
    array->allocator.heap = 0;
    array->allocator.data = 0;
    array->allocator.capacity = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, capacity, 16);
    return array;
}
}   // namespace f4m_140713240

// @f4 0x1407132a0
// BSTArray<BSTTuple<NiPointer<BGSAttackData>,float>,BSScrapArrayAllocator>::BSTArray<BSTTuple<NiPointer<BGSAttackData>,float>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1407132b0 {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

// Stand-in for the array base; its default constructor is BSTArrayBase_ctor (listed in BSTArray.h).
class ArrayBase_FUN_141b10d00
{
public:
    ArrayBase_FUN_141b10d00();

    uint32_t size;
};

void BSTArrayBase_InitialReserve(ArrayBase_FUN_141b10d00* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

class ScrapArray_1407132b0 : public BSScrapArrayAllocator
{
public:
    explicit ScrapArray_1407132b0(uint32_t initialCapacity);

    ArrayBase_FUN_141b10d00 base;   // 0x18
};

// Constructs an empty scrap array of 16-byte items with room for initialCapacity items.
ScrapArray_1407132b0::ScrapArray_1407132b0(uint32_t initialCapacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(&base, functor, initialCapacity, 0x10);
}
}   // namespace f4m_1407132b0

// @f4 0x140713360
// BGSProcedureUseWeapon::BGSProcedureUseWeapon   bgsprocedureuseweapon.h:54
namespace f4m_140713370 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureUseWeapon)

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
class BGSProcedureUseWeapon : public BGSProcedureBase
{
public:
    BGSProcedureUseWeapon();
};

BGSProcedureUseWeapon::BGSProcedureUseWeapon()
{
}
}   // namespace f4m_140713370

// @f4 0x1407133b0
// EquippedItem::EquippedItem   aiprocess.h:288
namespace f4m_1407133c0 {
// EquippedWeapon layout: two counted-pointer words at +0/+8, a qword at +0x10,
// an int at +0x18 and a qword at +0x20.
struct EquippedWeapon {
    void* ptr00;
    void* ptr08;
    unsigned long long field10;
    volatile int field18;
    volatile unsigned long long field20;
};

extern void BGSObjectInstance_ctor(EquippedWeapon* self, void* first, void* second);

// src: PC_PDB_2019 0x1407133c0
EquippedWeapon* EquippedItem_ctor(EquippedWeapon* self)
{
    BGSObjectInstance_ctor(self, 0, 0);
    self->field10 = 0;
    self->field18 = -1;
    self->field20 = 0;
    return self;
}
}   // namespace f4m_1407133c0

// @f4 0x1407133e0
// EquippedWeapon::EquippedWeapon
namespace f4m_1407133f0 {
// Initialises the base object.  src: reasoned name
extern "C" void BGSObjectInstance_ctor(void* aSelf, void* a2, void* a3);

// The object being constructed.  src: reasoned name
struct Self
{
    char pad000[0x10];
    void* m_p10;          // 0x10
    int m_i18;            // 0x18
    char pad01C[0x04];
    void* m_p20;          // 0x20
};

// Constructs the object.  src: reasoned name
Self* EquippedWeapon_ctor(Self* self)
{
    BGSObjectInstance_ctor(self, NULL, NULL);
    void** p10 = &self->m_p10;
    *p10 = NULL;
    self->m_i18 = -1;
    void** p20 = &self->m_p20;
    *p20 = NULL;
    return self;
}
}   // namespace f4m_1407133f0

// @f4 0x140713460
// BSTArray<BSTTuple<NiPointer<BGSAttackData>,float>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<NiPointer<BGSAttackData>,float>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140713470 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct RefObject_140713470 {
    virtual void v0();
    virtual void Destroy();
    long refCount;
};

struct Elem_140713470 {
    RefObject_140713470* ptr;
    uint64_t extra;
};

void BSTArrayBase_dtor(BSTArrayBase*) throw();

struct ScrapArray_140713470 {
    BSScrapArrayAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x18

    void BSTArray_dtor();
};

void ScrapArray_140713470::BSTArray_dtor()
{
    Elem_140713470* e = (Elem_140713470*)allocator.data;
    if (e) {
        uint32_t n = base.size;
        if (n != 0) {
            uint64_t i = n;
            do {
                RefObject_140713470* p = e->ptr;
                if (p) {
                    if (AtomicDecrement(&p->refCount) == 0)
                        p->Destroy();
                }
                ++e;
                --i;
            } while (i != 0);
        }
        allocator.Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140713470

// @f4 0x140713520
// EquippedWeapon::~EquippedWeapon
namespace f4m_140713530 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140713530_39 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface140713530_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void EquippedWeapon_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value131 == 0)) {
        const uint32_t atomicValue221 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue221 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface140713530_1f*>(value131)->Invoke();
        }
    }
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value341 == 0)) {
        const uint32_t atomicValue431 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value));
        if (!(atomicValue431 != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<DispatchInterface140713530_39*>(value341)->Invoke(1);
        }
    }
}
}   // namespace f4m_140713530

// @f4 0x140713570
// NiPointer<EquippedItemData>::operator=   nismartpointer.h:143
namespace f4m_140713580 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140713580

// @f4 0x1407135b0
// EquippedItem::operator=
namespace f4m_1407135c0 {
// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class EquippedItemData;

class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7c20
    BGSObjectInstance& operator=(const BGSObjectInstance&);

    uint8_t unknown000[0x10];
};

class EquippedItem
{
public:
    // src: PC_PDB_2019 0x1407135c0
    EquippedItem& operator=(const EquippedItem&);

    BGSObjectInstance Item;
    uint64_t unknown010;
    uint32_t unknown018;
    uint8_t unknown01c[0x4];
    NiPointer<EquippedItemData> spData;
};

class EquippedItemData : public NiRefObject
{
public:
};

// src: PC_PDB_2019 0x1407135c0 (function name)
// src: PDB 1.10.155 (class names, member names, member types)
EquippedItem& EquippedItem::operator=(const EquippedItem& rhs)
{
    this->Item = rhs.Item;
    this->unknown010 = rhs.unknown010;
    this->unknown018 = rhs.unknown018;
    this->spData = rhs.spData;
    return *this;
}
}   // namespace f4m_1407135c0

// @f4 0x140713610
// EquippedWeapon::operator=
namespace f4m_140713620 {
// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class EquippedItemData;

class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7c20
    BGSObjectInstance& operator=(const BGSObjectInstance&);

    uint8_t unknown000[0x10];
};

class EquippedWeapon
{
public:
    // src: PC_PDB_2019 0x140713620
    EquippedWeapon& operator=(const EquippedWeapon&);

    BGSObjectInstance Item;
    uint64_t unknown010;
    uint32_t unknown018;
    uint8_t unknown01c[0x4];
    NiPointer<EquippedItemData> spData;
};

class EquippedItemData : public NiRefObject
{
public:
};

// src: PC_PDB_2019 0x140713620 (function name)
// src: PDB 1.10.155 (class names, member names, member types)
EquippedWeapon& EquippedWeapon::operator=(const EquippedWeapon& rhs)
{
    this->Item = rhs.Item;
    this->unknown010 = rhs.unknown010;
    this->unknown018 = rhs.unknown018;
    this->spData = rhs.spData;
    return *this;
}
}   // namespace f4m_140713620

// @f4 0x1407136b0
// AutoRegisterCreator<BGSProcedureUseWeapon,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1407136c0 {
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
}   // namespace f4m_1407136c0

// @f4 0x140713700
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeapon,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_140713710 {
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
}   // namespace f4m_140713710

// @f4 0x140713750
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseWeaponParamTypes>::`scalar deleting destructor'
namespace f4m_140713760 {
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
}   // namespace f4m_140713760

// @f4 0x1407137b0
// BGSTypedItem<BGSProcedureUseWeaponExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1407137c0 {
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
}   // namespace f4m_1407137c0

// @f4 0x140713800
// BSTDerivedCreator<BGSProcedureUseWeapon,IProcedure>::`scalar deleting destructor'
namespace f4m_140713810 {
class IProcedure;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Creator base for procedure factories.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_destructor(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<IProcedure>;
}   // namespace f4m_140713810

// @f4 0x140713850
// BSTEventSink<WeaponFiredEvent>::`scalar deleting destructor'
namespace f4m_140713860 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfa948;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfa948;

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
}   // namespace f4m_140713860

// @f4 0x1407138a0
// BSTTuple<NiPointer<BGSAttackData>,float>::`scalar deleting destructor'
namespace f4m_1407138b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* BSTTuple_scalar_deleting_destructor(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1407138b0

// @f4 0x140713910
// BGSProcedureUseWeapon::`scalar deleting destructor'
namespace f4m_140713920 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureUseWeapon, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureUseWeapon
{
public:
	virtual ~BGSProcedureUseWeapon() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureUseWeapon_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureUseWeapon::BGSProcedureUseWeapon_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureUseWeapon::~BGSProcedureUseWeapon();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140713920

// @f4 0x140713970
// BGSProcedureUseWeaponExecState::`scalar deleting destructor'
namespace f4m_140713980 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c49808[];
extern unsigned char DAT_142cfa948[];
extern unsigned char DAT_142cfa968[];
extern unsigned char DAT_142cfa9b8[];
extern unsigned char DAT_1438cc980[];
void* TESObjectWEAP_UnregisterWeaponFiredEvent(void*);
void* BGSProcedureUseWeaponExecState_RecycleChildren(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureUseWeaponExecState_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfa968;
    apArg1->m8 = DAT_142cfa9b8;
    BGSProcedureUseWeaponExecState_RecycleChildren(apArg1, apArg2);
    TESObjectWEAP_UnregisterWeaponFiredEvent(&apArg1->m8);
    apArg1->m8 = DAT_142cfa948;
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
}   // namespace f4m_140713980

// @f4 0x140713a10
// BSTArray<BSTTuple<NiPointer<BGSAttackData>,float>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140713a20 {
struct BSTTupleNiPointerBGSAttackDataFloat;  // BSTTuple<NiPointer<BGSAttackData>,float>
class ScrapHeap;

// BSTArray<BSTTuple<NiPointer<BGSAttackData>,float>, BSScrapArrayAllocator>
struct BSTTupleNiPointerBGSAttackDataFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleNiPointerBGSAttackDataFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<NiPointer<BGSAttackData>,float>) */);
}
}   // namespace f4m_140713a20

// @f4 0x140713a50
// BSTArray<BSTTuple<NiPointer<BGSAttackData>,float>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140713a60 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class BGSAttackData : public NiRefObject
{
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// The block of a BSTArray taken from a thread's scrap heap.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    uint64_t unk00;
    void* data;
    uint32_t capacity;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x140713a60
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::Clear(bool);
}   // namespace f4m_140713a60

// @f4 0x140713b70
// BSTDerivedCreator<BGSProcedureUseWeapon,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_140713b80 {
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
}   // namespace f4m_140713b80
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x140713b90
// BSTArray<BSTTuple<NiPointer<BGSAttackData>,float>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140713ba0 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class BGSAttackData : public NiRefObject {};
template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>
    : public BSScrapArrayAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x140713ba0
void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<NiPointer<BGSAttackData>, float> Item;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        item[i].~Item();
}
}   // namespace f4m_140713ba0

// @f4 0x140713be0
// AIProcess::GetEquippedWeapon   aiprocess.h:1386
namespace f4m_140713bf0 {
// src: PC_PDB_2019 0x140713bf0
// AIProcess::GetEquippedWeapon (Shared/AI/BGSProcedureUseWeapon.cpp): the item equipped at the index when it is a
// weapon; otherwise the result is reset to an empty item and false is returned.

class TBO_InstanceData;

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    enum FormType
    {
        kWEAP = 0x2b
    };

    char pad00[0x1a];
    unsigned char formType;    // 1a
};

// src: PC_PDB_2019 (TBO_InstanceData, intrusively ref-counted)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long iRefCount;   // 08
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData) {
            long count = _InterlockedDecrement(&pData->iRefCount);
            if (count == 0)
                delete pData;
        }
    }

    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);

    TESForm* pObject;                   // 00
    TBO_InstanceData* spInstanceData;   // 08
};

class BGSEquipSlot;

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0xffffffff) {}

    unsigned int uiIndex;
};

// src: PC_PDB_2019 (EquippedItemData, intrusively ref-counted, reduced)
class EquippedItemData
{
public:
    virtual ~EquippedItemData();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        long count = _InterlockedDecrement(&uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject)
            pObject->DecRef();
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOld = pObject;
        if (pOld != arOther.pObject) {
            T* pNew = arOther.pObject;
            if (pNew)
                pNew->IncRef();
            pObject = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }

    T* pObject;
};

// src: PC_PDB_2019 (EquippedItem)
class EquippedItem
{
public:
    EquippedItem() : kItem(0, 0), pEquipSlot(0) {}

    BGSObjectInstance kItem;                    // 00
    const BGSEquipSlot* pEquipSlot;             // 10
    BGSEquipIndex kEquipIndex;                  // 18
    BSTSmartPointer<EquippedItemData> spData;   // 20
};

// src: PC_PDB_2019 (EquippedWeapon)
class EquippedWeapon : public EquippedItem
{
};

// src: PC_PDB_2019 (AIProcess, reduced)
class AIProcess
{
public:
    bool GetEquippedItem(BGSEquipIndex aEquipIndex, EquippedItem& arItem) const;
    bool GetEquippedWeapon(BGSEquipIndex aEquipIndex, EquippedWeapon& arWeapon) const;
};

bool AIProcess::GetEquippedWeapon(BGSEquipIndex aEquipIndex, EquippedWeapon& arWeapon) const throw()
{
    bool bResult = GetEquippedItem(aEquipIndex, arWeapon) && arWeapon.kItem.pObject->formType == TESForm::kWEAP;
    if (!bResult)
        arWeapon = EquippedWeapon();
    return bResult;
}
}   // namespace f4m_140713bf0

// @f4 0x140713cd0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseWeaponParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_140713ce0 {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b DAT_143742130[];

unsigned char BGSProcedureTyped_GetParamRequired(void* apThis, unsigned int auiIndex)
{
	return DAT_143742130[auiIndex].ucValue;
}
}   // namespace f4m_140713ce0

// @f4 0x140713cf0
// BSTArray<BSTTuple<NiPointer<BGSAttackData>,float>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140713d00 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_140713d00 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_140713d00::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 16);
}
}   // namespace f4m_140713d00

// @f4 0x140713d30
// BSTArray<BSTTuple<NiPointer<BGSAttackData>,float>,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140713d40 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_MoveItems(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace f4m_140713d40

// @f4 0x140713d60
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseWeaponParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_140713d70 {
struct BGSProcedureParamInfo
{
    const char* name;    // 0x00
    uint64_t unk08;
    uint64_t unk10;
};

extern const BGSProcedureParamInfo kProcedureUseWeaponParamTypes_f[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* BGSProcedureTyped_QExpectedParamName(const void* object, uint32_t index)
{
    return kProcedureUseWeaponParamTypes_f[index].name;
}
}   // namespace f4m_140713d70

// @f4 0x140713d80
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseWeaponParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_140713d90 {
extern "C" char DAT_143742128[];

void* BGSProcedureTyped_QExpectedParamType(void* self, unsigned i) { return *(void**)(DAT_143742128 + (unsigned __int64)i * 24); }
}   // namespace f4m_140713d90

// @f4 0x140713da0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseWeaponParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_140713db0 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_143742128.
// src: reasoned (name unknown)
class Inner_140713db0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_140713db0 {
    Inner_140713db0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_140713db0 DAT_143742128[];

struct Object_140713db0 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_140713db0::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_143742128[a_index].object->Unk01();
}
}   // namespace f4m_140713db0

// @f4 0x140713dc0
// ActorState::QGunLowered   actorstate.h:141
namespace f4m_140713dd0 {
bool ActorState_QGunLowered(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    return (((value1 >> 14) & 15) - 1) <= 2;
}
}   // namespace f4m_140713dd0

// @f4 0x140713de0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseWeaponParamTypes>::QType   bgsprocedure.h:313
namespace f4m_140713df0 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureUseWeaponParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_140713df0

// @f4 0x140713df0
// BGSTypedItem<BGSProcedureUseWeaponExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_140713e00 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_2;

class BGSProcedureUseWeaponExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureUseWeaponExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName_2;
}
}   // namespace f4m_140713e00

// @f4 0x140713e00
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseWeaponParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_140713e10 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName[];

void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_140713e10

// @f4 0x140713e10
// BSTArray<BSTTuple<NiPointer<BGSAttackData>,float>,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140713e20 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class BGSAttackData : public NiRefObject {};
template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>
    : public BSScrapArrayAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140713e20
void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef BSTTuple<NiPointer<BGSAttackData>, float> Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace f4m_140713e20

// @f4 0x142a61210
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a61220 {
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
}   // namespace f4m_142a61220

// @f4 0x142a61240
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a61250 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a61250

// @f4 0x142a61250
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a61260 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a61260

// @f4 0x142a61260
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a61270 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a61270

// @f4 0x142a61270
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a61280 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a61280

// @f4 0x142a61280
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a61290 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a61290

// @f4 0x142a61290
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a612a0 {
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
}   // namespace f4m_142a612a0

// @f4 0x142a612b0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a612c0 {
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
}   // namespace f4m_142a612c0

// @f4 0x142a612d0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseWeaponParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a612e0 {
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
}   // namespace f4m_142a612e0

// @f4 0x142a612f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61300 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_3;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_3);
    return atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a61300

// @f4 0x142a61310
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61320 {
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
}   // namespace f4m_142a61320

// @f4 0x142a61330
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61340 {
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
}   // namespace f4m_142a61340

// @f4 0x142a61350
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61360 {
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
}   // namespace f4m_142a61360

// @f4 0x142a61370
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61380 {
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
}   // namespace f4m_142a61380

// @f4 0x142a61390
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a613a0 {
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
}   // namespace f4m_142a613a0

// @f4 0x142a613b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a613c0 {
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
}   // namespace f4m_142a613c0

// @f4 0x142a613d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a613e0 {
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
}   // namespace f4m_142a613e0

// @f4 0x142a613f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61400 {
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
}   // namespace f4m_142a61400

// @f4 0x142a61410
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61420 {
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
}   // namespace f4m_142a61420

// @f4 0x142a61430
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61440 {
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
}   // namespace f4m_142a61440

// @f4 0x142a61450
// `dynamic initializer for 'BGSTypedItem<BGSProcedureUseWeaponExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a61460 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_2;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_12();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_12()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_2);
    return atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a61460

// @f4 0x142a61470
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a61480 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a61480

// @f4 0x142a61490
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a614a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a614a0

// @f4 0x142a614b0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142a614c0 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142a614c0

// @f4 0x142a614d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a614e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a614e0

// @f4 0x142a614e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a614f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a614f0

// @f4 0x142a61500
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a61510 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a61510

// @f4 0x142a61520
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a61530 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a61530

// @f4 0x142a61540
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a61550 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a61550

// @f4 0x142a61560
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a61570 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a61570

// @f4 0x142a61580
// `dynamic initializer for 'kProcedureUseWeaponParamTypes''   bgsprocedureuseweapon.cpp:103
namespace f4m_142a61590 {
// Fills the parameter table of a package procedure (Weapon, Target, AlwaysHit, ...): each entry pairs a
// parameter name with the shared type check for its data type (a function-local static, constructed
// once and destroyed at exit).

// The type check of one package data type (BGSPackageDataTypeCheck<T>).  src: RTTI
struct PackageDataTypeCheck
{
    const void* vtable;
};

// One parameter of the table.
struct PackageDataParam
{
    const char* name;                    // 0x00
    PackageDataTypeCheck* typeCheck;     // 0x08
    bool unk10;                          // 0x10
};

extern const char DAT_142c49c98;   // BGSPackageDataTypeCheck<IAITarget> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cd1a8;
extern uint32_t DAT_1458cd1b0;
void QInstanceS_2_destroy_Instance();
extern const char DAT_142c49cc8;   // BGSPackageDataTypeCheck<BGSPackageDataBool> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cd1b8;
extern uint32_t DAT_1458cd1c0;
void QInstanceS_2_destroy_Instance_2();
extern const char DAT_142c49cf0;   // BGSPackageDataTypeCheck<BGSPackageDataFloat> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cd1c8;
extern uint32_t DAT_1458cd1d0;
void QInstanceS_2_destroy_Instance_3();
extern const char DAT_142c4a2e0;   // BGSPackageDataTypeCheck<BGSPackageDataTargetSelector> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cea80;
extern uint32_t DAT_1458cea88;
void QInstanceS_2_destroy_Instance_4();
extern const char DAT_142c4b0d0;   // BGSPackageDataTypeCheck<BGSPackageDataInt> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458ceb08;
extern uint32_t DAT_1458ceb10;
void QInstanceS_2_destroy_Instance_5();
extern const char DAT_142cf2de8;   // BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle> vtable  src: RTTI
extern PackageDataTypeCheck DAT_145a05130;
extern uint32_t DAT_145a05138;
void QInstanceS_2_destroy_Instance_6();
extern PackageDataParam kProcedureUseWeaponParamTypes_f[20];

int atexit_f(void (*function)());

void init_kProcedureUseWeaponParamTypes()
{
    if (!(DAT_145a05138 & 1))
    {
        DAT_145a05138 |= 1;
        DAT_145a05130.vtable = &DAT_142cf2de8;
        atexit_f(QInstanceS_2_destroy_Instance_6);
    }
    kProcedureUseWeaponParamTypes_f[0].typeCheck = &DAT_145a05130;
    kProcedureUseWeaponParamTypes_f[0].unk10 = false;
    kProcedureUseWeaponParamTypes_f[1].name = "Weapon";
    if (!(DAT_1458cea88 & 1))
    {
        DAT_1458cea88 |= 1;
        DAT_1458cea80.vtable = &DAT_142c4a2e0;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    kProcedureUseWeaponParamTypes_f[1].typeCheck = &DAT_1458cea80;
    kProcedureUseWeaponParamTypes_f[1].unk10 = true;
    kProcedureUseWeaponParamTypes_f[2].name = "Target";
    if (!(DAT_1458cd1b0 & 1))
    {
        DAT_1458cd1b0 |= 1;
        DAT_1458cd1a8.vtable = &DAT_142c49c98;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    kProcedureUseWeaponParamTypes_f[2].typeCheck = &DAT_1458cd1a8;
    kProcedureUseWeaponParamTypes_f[2].unk10 = true;
    kProcedureUseWeaponParamTypes_f[3].name = "AlwaysHit";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureUseWeaponParamTypes_f[3].typeCheck = &DAT_1458cd1b8;
    kProcedureUseWeaponParamTypes_f[3].unk10 = true;
    kProcedureUseWeaponParamTypes_f[4].name = "DoHeadtracking";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureUseWeaponParamTypes_f[4].typeCheck = &DAT_1458cd1b8;
    kProcedureUseWeaponParamTypes_f[4].unk10 = false;
    kProcedureUseWeaponParamTypes_f[5].name = "VolleyFire";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureUseWeaponParamTypes_f[5].typeCheck = &DAT_1458cd1b8;
    kProcedureUseWeaponParamTypes_f[5].unk10 = true;
    kProcedureUseWeaponParamTypes_f[6].name = "CrouchReload";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureUseWeaponParamTypes_f[6].typeCheck = &DAT_1458cd1b8;
    kProcedureUseWeaponParamTypes_f[6].unk10 = true;
    kProcedureUseWeaponParamTypes_f[7].name = "DoNoDamage";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureUseWeaponParamTypes_f[7].typeCheck = &DAT_1458cd1b8;
    kProcedureUseWeaponParamTypes_f[7].unk10 = true;
    kProcedureUseWeaponParamTypes_f[8].name = "HoldWhenBlocked";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureUseWeaponParamTypes_f[8].typeCheck = &DAT_1458cd1b8;
    kProcedureUseWeaponParamTypes_f[8].unk10 = true;
    kProcedureUseWeaponParamTypes_f[9].name = "VolleyWaitMin";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    kProcedureUseWeaponParamTypes_f[9].typeCheck = &DAT_1458cd1c8;
    kProcedureUseWeaponParamTypes_f[9].unk10 = true;
    kProcedureUseWeaponParamTypes_f[10].name = "VolleyWaitMax";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    kProcedureUseWeaponParamTypes_f[10].typeCheck = &DAT_1458cd1c8;
    kProcedureUseWeaponParamTypes_f[10].unk10 = true;
    kProcedureUseWeaponParamTypes_f[11].name = "VolleysToFire";
    if (!(DAT_1458ceb10 & 1))
    {
        DAT_1458ceb10 |= 1;
        DAT_1458ceb08.vtable = &DAT_142c4b0d0;
        atexit_f(QInstanceS_2_destroy_Instance_5);
    }
    kProcedureUseWeaponParamTypes_f[11].typeCheck = &DAT_1458ceb08;
    kProcedureUseWeaponParamTypes_f[11].unk10 = true;
    kProcedureUseWeaponParamTypes_f[12].name = "VolleyShotsMin";
    if (!(DAT_1458ceb10 & 1))
    {
        DAT_1458ceb10 |= 1;
        DAT_1458ceb08.vtable = &DAT_142c4b0d0;
        atexit_f(QInstanceS_2_destroy_Instance_5);
    }
    kProcedureUseWeaponParamTypes_f[12].typeCheck = &DAT_1458ceb08;
    kProcedureUseWeaponParamTypes_f[12].unk10 = true;
    kProcedureUseWeaponParamTypes_f[13].name = "VolleyShotsMax";
    if (!(DAT_1458ceb10 & 1))
    {
        DAT_1458ceb10 |= 1;
        DAT_1458ceb08.vtable = &DAT_142c4b0d0;
        atexit_f(QInstanceS_2_destroy_Instance_5);
    }
    kProcedureUseWeaponParamTypes_f[13].typeCheck = &DAT_1458ceb08;
    kProcedureUseWeaponParamTypes_f[13].unk10 = true;
    kProcedureUseWeaponParamTypes_f[14].name = "AllowCombatStart";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureUseWeaponParamTypes_f[14].typeCheck = &DAT_1458cd1b8;
    kProcedureUseWeaponParamTypes_f[14].unk10 = false;
    kProcedureUseWeaponParamTypes_f[15].name = "AimWithoutFiring";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureUseWeaponParamTypes_f[15].typeCheck = &DAT_1458cd1b8;
    kProcedureUseWeaponParamTypes_f[15].unk10 = false;
    kProcedureUseWeaponParamTypes_f[16].name = "Stationary";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureUseWeaponParamTypes_f[16].typeCheck = &DAT_1458cd1b8;
    kProcedureUseWeaponParamTypes_f[16].unk10 = false;
    kProcedureUseWeaponParamTypes_f[17].name = "BlockPercent";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    kProcedureUseWeaponParamTypes_f[17].typeCheck = &DAT_1458cd1c8;
    kProcedureUseWeaponParamTypes_f[17].unk10 = false;
    kProcedureUseWeaponParamTypes_f[18].name = "PowerAttackPercent";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    kProcedureUseWeaponParamTypes_f[18].typeCheck = &DAT_1458cd1c8;
    kProcedureUseWeaponParamTypes_f[18].unk10 = false;
    kProcedureUseWeaponParamTypes_f[19].name = "BodyLocation";
    if (!(DAT_1458ceb10 & 1))
    {
        DAT_1458ceb10 |= 1;
        DAT_1458ceb08.vtable = &DAT_142c4b0d0;
        atexit_f(QInstanceS_2_destroy_Instance_5);
    }
    kProcedureUseWeaponParamTypes_f[19].typeCheck = &DAT_1458ceb08;
    kProcedureUseWeaponParamTypes_f[19].unk10 = false;
}
}   // namespace f4m_142a61590

// @f4 0x142a61b40
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a61b50 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05a74;
extern float DAT_145a05a78;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a05a74 = fBS2HkScaleSC_f;
    DAT_145a05a78 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a61b50

// @f4 0x142a61b70
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a61b80 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05a64;
extern float DAT_145a05a68;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a05a64 = fHk2BSScaleSC;
    DAT_145a05a68 = fHk2BSScaleSC;
}
}   // namespace f4m_142a61b80

// @f4 0x142bbc200
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbc210 {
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
void DestroyNiPtrArray_142bbc210() {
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
}   // namespace f4m_142bbc210

// @f4 0x142bbc260
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbc270 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbc270

// @f4 0x142bbc270
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbc280 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbc280

// @f4 0x142bbc280
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbc290 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbc290

// @f4 0x142bbc290
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbc2a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbc2a0

// @f4 0x142bbc2a0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bbc2b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bbc2b0

// @f4 0x142bbc2b0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::ProcedureTypeName''
namespace f4m_142bbc2c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bbc2c0

// @f4 0x142bbc2c0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseWeaponParamTypes>::ProcedureTypeName''
namespace f4m_142bbc2d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bbc2d0

// @f4 0x142bbc2d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc2e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbc2e0

// @f4 0x142bbc2e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc2f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbc2f0

// @f4 0x142bbc2f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbc300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbc300

// @f4 0x142bbc300
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbc310

// @f4 0x142bbc310
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbc320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbc320

// @f4 0x142bbc320
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbc330

// @f4 0x142bbc330
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbc340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbc340

// @f4 0x142bbc340
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbc350

// @f4 0x142bbc350
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbc360

// @f4 0x142bbc360
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbc370

// @f4 0x142bbc370
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbc380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bbc380

// @f4 0x142bbc380
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureUseWeaponExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbc390

// @f4 0x142bbc390
// `BGSProcedureUseWeapon::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureUseWeapon''
namespace f4m_142bbc3a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureUseWeapon_f;

void InitSDM_2_destroy_autoRegBGSProcedureUseWeapon_2()
{
    autoRegBGSProcedureUseWeapon_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbc3a0
