#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>
#include "NiRefObject.h"
#include <atomic>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141cc0a20
// BSAttachTechniques::AttachTechniqueInput::~AttachTechniqueInput   bsattachtechniques.cpp:27
namespace f4m_141cc0a30 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cc0a30_3e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141cc0a30_29 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142d2d620[];

void BSAttachTechniques_AttachTechniqueInput_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d2d620);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value231 == 0)) {
        const uint32_t atomicValue321 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (!(atomicValue321 != 0)) {
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface141cc0a30_29*>(value231)->Invoke();
        }
    }
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value441 == 0)) {
        const uint32_t atomicValue531 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value441)->value));
        if (!(atomicValue531 != 0)) {
            const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value441);
            reinterpret_cast<DispatchInterface141cc0a30_3e*>(value441)->Invoke();
        }
    }
}
}   // namespace f4m_141cc0a30

// @f4 0x141cc0a80
// BSAttachTechniques::AttachTechniqueInput::Clear   bsattachtechniques.cpp:30
namespace f4m_141cc0a90 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cc0a90_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141cc0a90_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void BSAttachTechniques_AttachTechniqueInput_Clear(uint64_t arg1)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value181 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        const uint32_t atomicValue331 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value181)->value));
        if (!(atomicValue331 != 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value181);
            reinterpret_cast<DispatchInterface141cc0a90_2a*>(value181)->Invoke();
        }
    }
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value451 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
        const uint32_t atomicValue581 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value451)->value));
        if (!(atomicValue581 != 0)) {
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(value451);
            reinterpret_cast<DispatchInterface141cc0a90_43*>(value451)->Invoke();
        }
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0;
}
}   // namespace f4m_141cc0a90

// @f4 0x141cc0ae0
// BSAttachTechniques::BSAttachTechnique::~BSAttachTechnique   bsattachtechniques.cpp:34
namespace f4m_141cc0af0 {
// The destructor of BSAttachTechniques::BSAttachTechnique: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSAttachTechniques {
// src: RTTI
class BSAttachTechnique {
public:
    virtual ~BSAttachTechnique();
};
}

BSAttachTechniques::BSAttachTechnique::~BSAttachTechnique()
{
}
}   // namespace f4m_141cc0af0

// @f4 0x141cc0b00
// BSAttachTechniques::BSAttachTechnique::Detach   bsattachtechniques.cpp:36
namespace f4m_141cc0b10 {
// Always true (a trivial override).
bool BSAttachTechniques_BSAttachTechnique_Detach()
{
    return true;
}
}   // namespace f4m_141cc0b10

// @f4 0x141cc0b10
// BSAttachTechniques::BSAttachTechnique::Init   bsattachtechniques.cpp:41
namespace f4m_141cc0b20 {
class BGSHavokGeometryAttach;

void BSAttachTechniques_BSAttachTechnique_Init(BGSHavokGeometryAttach*)
{
}
}   // namespace f4m_141cc0b20

// @f4 0x141cc0b20
// BSAttachTechniques::Register   bsattachtechniques.cpp:49
namespace f4m_141cc0b30 {
namespace BSStringPool { struct Entry; }

namespace BSAttachTechniques
{
class AttachTechniqueInput;

class BSAttachTechnique
{
public:
    virtual ~BSAttachTechnique();
    virtual bool Attach(const AttachTechniqueInput* apInput);
    virtual bool Detach(const AttachTechniqueInput* apInput);
    virtual void Init();
};

BSAttachTechnique* GetTechnique(BSFixedString& arTag);
bool Register(BSFixedString& arTag, BSAttachTechnique* apTechnique);
}

namespace BSCRC32
{
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct NoOpPreviousValueFunctor
{
};

extern unsigned char DAT_14384e390[];
extern unsigned __int64 DAT_14384e3b0;

bool BSTScatterTableKernel_SetAt(unsigned char* apTable, void* apTableEntry, unsigned int aiCRC, BSFixedString* apKey,
                   BSAttachTechniques::BSAttachTechnique* const& arpValue,
                   NoOpPreviousValueFunctor* apPreviousHandler);
void BSTScatterTableBase_Rehash(unsigned char* apTable);

// src: PC_PDB_2019 0x141cc0b30
bool BSAttachTechniques::Register(BSFixedString& arTag, BSAttachTechnique* apTechnique)
{
    unsigned int aiCRC;
    NoOpPreviousValueFunctor previousValueHandler;
    BSAttachTechnique* apTarget = apTechnique;

    if (apTechnique == nullptr || GetTechnique(arTag) != nullptr)
        return false;

    apTarget->Init();

    BSCRC32::GenerateCRC(aiCRC, (unsigned __int64)arTag.pData, 0);
    unsigned int uiKey = aiCRC;

    while (!BSTScatterTableKernel_SetAt(DAT_14384e390, (void*)DAT_14384e3b0, uiKey, &arTag, apTechnique, &previousValueHandler))
        BSTScatterTableBase_Rehash(DAT_14384e390);

    return true;
}
}   // namespace f4m_141cc0b30

// @f4 0x141cc0c00
// BSAttachTechniques::KillAll   bsattachtechniques.cpp:65
namespace f4m_141cc0c10 {
class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

namespace BSAttachTechniques {
    class BSAttachTechnique;
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* apEntries) const { MemoryManager::Instance().Deallocate(apEntries, false); }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    void Clear(bool abFreeMemory = true) { KillTable(BSTScatterTableKernel<Traits>::NoOpFunctor, abFreeMemory); }

private:
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory)
    {
        if (pTable) {
            unsigned int uiCount = this->uiSize;
            if (uiCount) {
                typename Traits::entry_type* pNext = pTable + 1;
                do {
                    --uiCount;
                    typename Traits::entry_type& rEntry = pNext[-1];
                    if (rEntry.pNext) {
                        aFunctor(rEntry.key, rEntry.value);
                        rEntry.pNext = 0;
                        rEntry.~entry_type();
                    }
                    ++pNext;
                } while (uiCount);
            }
            if (abFreeMemory) {
                Traits::allocator_type::Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        } else {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

protected:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

typedef BSTScatterTableTraits<BSFixedString, BSAttachTechniques::BSAttachTechnique*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique*, BSTScatterTableDefaultKVStorage> >, 8>
    TechniqueTableTraits;

void BSTScatterTableKernel_NoOpFunctor(const BSFixedString& arKey, BSAttachTechniques::BSAttachTechnique* const& arValue);

template <>
inline void BSTScatterTableBase<TechniqueTableTraits>::Clear(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel_NoOpFunctor, abFreeMemory);
}

extern BSTHashMap<BSFixedString, BSAttachTechniques::BSAttachTechnique*> AttachTechniqueM_f;

namespace BSAttachTechniques {
    void KillAll();
}

// src: PC_PDB_2019 0x141cc0c10
void BSAttachTechniques::KillAll()
{
    AttachTechniqueM_f.Clear(false);
}
}   // namespace f4m_141cc0c10

// @f4 0x141cc0cc0
// BSAttachTechniques::GetTechnique   bsattachtechniques.cpp:73
namespace f4m_141cc0cd0 {
// src: PC_PDB_2019 0x141cc0cd0
// BSMain/BSAttachTechniques.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

// the hash is the CRC of the key's raw value (a pointer, an integer, or the pool entry of a fixed string)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

inline bool operator==(const BSFixedString& a_lhs, const BSFixedString& a_rhs)
{
    return a_lhs.pData == a_rhs.pData;
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
        {
            rValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

struct BSTDefaultScatterTable;

// the scatter table sits at +8: the second empty base takes a byte, padded to the table's alignment
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

namespace BSAttachTechniques
{
    class BSAttachTechnique;

    BSAttachTechnique* GetTechnique(BSFixedString& arTag);
}

// the registered attach techniques, by tag
extern BSTHashMap<BSFixedString, BSAttachTechniques::BSAttachTechnique*, BSTDefaultScatterTable> AttachTechniqueM_f;

BSAttachTechniques::BSAttachTechnique* BSAttachTechniques::GetTechnique(BSFixedString& arTag)
{
    BSAttachTechnique* pTechnique = 0;
    AttachTechniqueM_f.GetValue(arTag, pTechnique);
    return pTechnique;
}
}   // namespace f4m_141cc0cd0

// @f4 0x142af48d0
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142af48e0 {
void BSAttachTechniques_destroy_AttachTechniqueM();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142af48e0

// @f4 0x142bfe510
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142bfe520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14384e390;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_14384e390); }
}   // namespace f4m_142bfe520
