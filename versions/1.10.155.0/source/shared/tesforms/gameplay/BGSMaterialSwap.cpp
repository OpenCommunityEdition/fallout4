#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <float.h>
#include <string.h>
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x1402d62e0
// BGSMaterialSwap::BGSMaterialSwap   bgsmaterialswap.cpp:25
namespace f4m_1402d62f0 {
class BSFixedString;
class TESFileArray;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

struct TESFileContainer {
    const TESFileArray* files;
};

class TESForm : public BaseFormComponent {
public:
    TESForm();

protected:
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct BSTScatterTableDefaultKVStorage;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const Entry* terminator;

protected:
    explicit BSTScatterTableKernel(const Entry* endEntry)
        : uiSize(0), uiFree(0), uiLastFree(0), terminator(endEntry) {}
};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;

protected:
    explicit BSTDefaultScatterTable(const Entry* endEntry)
        : BSTScatterTableKernel<Key, Value>(endEntry), entries(nullptr) {}
};

template <class Key, class Value> struct BSTHashMapTraits {};
template <class Key, class Value> class BSTHashMap
    : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    explicit BSTHashMap(const BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage>* endEntry)
        : BSTDefaultScatterTable<Key, Value>(endEntry) {}
};

class BGSMaterialSwap : public TESForm {
public:
    struct Entry;
    BGSMaterialSwap();

private:
    enum { FORM_TYPE = 0x91 };
    BSTHashMap<BSFixedString, Entry> materialSwaps;
};

extern "C" const BSTScatterTableEntry<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage>
    DAT_1436e0eb0;

// src: PC_PDB_2019 0x1402d62f0
BGSMaterialSwap::BGSMaterialSwap() : materialSwaps(&DAT_1436e0eb0)
{
    static_assert(sizeof(BGSMaterialSwap) == 0x50, "material swap form layout");
    static_assert(offsetof(BGSMaterialSwap, cFormType) == 0x1a, "form type layout");
    cFormType = FORM_TYPE;
}
}   // namespace f4m_1402d62f0

// @f4 0x1402d6330
// BGSMaterialSwap::~BGSMaterialSwap   bgsmaterialswap.cpp:31
namespace f4m_1402d6340 {
extern "C" void* DAT_142c6d3c8;
extern "C" void BSTScatterTableKernel_NoOpFunctor(void);
extern "C" void BSTScatterTableBase_KillTable(void* self, void* fn, uint8_t flag);
extern "C" void TESForm_dtor(void* self);

extern "C" void BGSMaterialSwap_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142c6d3c8;
    BSTScatterTableBase_KillTable(p + 0x28, reinterpret_cast<void*>(&BSTScatterTableKernel_NoOpFunctor), 1);
    TESForm_dtor(self);
}
}   // namespace f4m_1402d6340

// @f4 0x1402d6370
// BGSMaterialSwap::ClearData   bgsmaterialswap.cpp:36
namespace f4m_1402d6380 {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NameEntry {
    BSFixedString key;
    BSFixedString value;
    uint64_t unk10;
    NameEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor(NameEntry* entry, BSFixedString* value);

struct NameMap {
    void BGSMaterialSwap_ClearData();

    uint8_t unk00[0x2c];
    uint32_t capacity;
    uint32_t free;
    uint32_t freeIndex;
    uint8_t unk38[0x10];
    NameEntry* entries;
};

// Destroys every used entry and resets the free counters.
void NameMap::BGSMaterialSwap_ClearData() {
    NameEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                entry->next = 0;
                entry->value.~BSFixedString();
                entry->key.~BSFixedString();
            }
            ++entry;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_1402d6380

// @f4 0x1402d6410
// BGSMaterialSwap::Load   bgsmaterialswap.cpp:43
namespace f4m_1402d6420 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_CNAM = 0x4D414E43,
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_2(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor(size_t size, size_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void TESForm_LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void TESForm_LoadVMData(TESFile* file);                            // loads VMAD
    void TESForm_LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* BSFixedString_QString() const;                            // the string (c_str)
    BSFixedString* BSFixedString_ctor(const char* string);             // constructor
    BSFixedString& BSFixedString_op_assign(BSFixedString& other);           // move assignment
    void BSFixedString_dtor();                                         // destructor
    void BSFixedString_ctor_2();                                         // default constructor
    uint32_t QLength() const;

    const char* m_data;
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

struct NoOpPreviousValueFunctor
{
};

// src: RTTI (BGSMaterialSwap)
class BGSMaterialSwap : public TESForm
{
public:
    // src: symbol map (BGSMaterialSwap::Entry)
    struct Entry
    {
        BSFixedString m_swapMaterial;   // 00
        float m_colorRemappingIndex;    // 08
    };

    // src: symbol map (BSTScatterTable<BSFixedString, BGSMaterialSwap::Entry>)
    struct SwapTable
    {
        bool BSTScatterTableKernel_SetAt(void* entries, uint32_t hash, const BSFixedString& key, const Entry& value,
                           NoOpPreviousValueFunctor& functor);    // SetAt
        void BSTScatterTableBase_Rehash();                                     // Rehash

        static uint32_t CalcHash(const BSFixedString& key)
        {
            uint32_t hash;
            BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
            return hash;
        }

        __forceinline void Insert(const BSFixedString& key, const Entry& value)
        {
            const uint32_t hash = CalcHash(key);
            NoOpPreviousValueFunctor functor;
            while (!BSTScatterTableKernel_SetAt(m_entries, hash, key, value, functor))
                BSTScatterTableBase_Rehash();
        }

        uint8_t pad00[0x20];
        void* m_entries;    // 20
    };

    virtual bool Load(TESFile* file);
    void SetSwapMaterial(const BSFixedString& originalMaterial, const char* swapMaterial);
    void SetColorRemappingIndex(const BSFixedString& originalMaterial, float index);

    uint8_t pad20[0x28 - 0x20];
    SwapTable m_swapMap;    // 28
};

// src: symbol map (BGSMaterialSwap::Load)
bool BGSMaterialSwap::Load(TESFile* file)
{
    const uint8_t formType = file->TESFile_GetTESForm();
    char originalMaterial[0x104];
    memset(originalMaterial, 0, sizeof(originalMaterial));
    if (formType != 0x91)
        return false;
    TESForm_LoadForm(file);
    TESForm_SetInitialized(false);
    FormTypeScope outer(0x62);
    ChunkID chunk = file->TESFile_GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->TESFile_GetChunkData_2(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(file);
            break;
        case CHUNK_BNAM: {
            file->TESFile_GetChunkData_2(originalMaterial, sizeof(originalMaterial));
            Entry entry;
            entry.m_swapMaterial.BSFixedString_ctor_2();
            entry.m_colorRemappingIndex = 3.402823466e+38F;
            BSFixedString key;
            m_swapMap.Insert(*key.BSFixedString_ctor(originalMaterial), entry);
            key.BSFixedString_dtor();
            entry.m_swapMaterial.BSFixedString_dtor();
            break;
        }
        case CHUNK_SNAM: {
            char swapMaterial[0x104];
            file->TESFile_GetChunkData_2(swapMaterial, sizeof(swapMaterial));
            BSFixedString key;
            SetSwapMaterial(*key.BSFixedString_ctor(originalMaterial), swapMaterial);
            key.BSFixedString_dtor();
            break;
        }
        case CHUNK_CNAM: {
            float index = 3.402823466e+38F;
            file->TESFile_GetChunkData_2(&index, sizeof(index));
            BSFixedString key;
            SetColorRemappingIndex(*key.BSFixedString_ctor(originalMaterial), index);
            key.BSFixedString_dtor();
            break;
        }
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
            break;
        }
        case CHUNK_STCP:
            TESForm_LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->TESFile_GetTESChunk();
    }
    outer.Restore();
    return true;
}
}   // namespace f4m_1402d6420

// @f4 0x1402d67d0
// BGSMaterialSwap::GetSwapMaterial   bgsmaterialswap.cpp:106
namespace f4m_1402d67e0 {
class BSFixedString {
public:
    const char *data;
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString &operator=(const BSFixedString &) throw();
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();
}

namespace BSContainer { enum ForEachResult { Stop, Continue }; }

template <class Key, class Value, template<class, class> class Policy = BSTDefaultScatterTable>
class BSTHashMap {
public:
    struct Slot {
        Key key;
        Value value;
        Slot *next;
    };
    struct Iterator {
        Slot *cur;
        Slot *end;
        bool AtEmpty() const { return cur < end && !cur->next; }
    };
    unsigned char policyData[12];
    unsigned capacity, free, good;
    Slot *sentinel;
    void *policy;
    Slot *entries;

    static unsigned GetHash(const Key &key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, (unsigned __int64)key.data, 0);
        return crc;
    }

    static __forceinline Slot *FindIn(Slot *table, unsigned mask, unsigned hash, const Key &key, const Slot *stop) {
        Slot *found = 0;
        if (table) {
            Slot *slot = &table[mask & hash];
            if (slot && slot->next) {
                do {
                    if (slot->key.data == key.data) {
                        found = slot;
                        break;
                    }
                    slot = slot->next;
                } while (slot && slot != stop);
            }
        }
        return found;
    }
    __forceinline bool GetAtImpl(const Key &key, Value *apValue) const {
        // Q14: this guard leaves no code; it keeps the key's parameter home unshared (the CRC takes the fourth home)
        if (!apValue)
            return false;
        unsigned hash = GetHash(key);
        Slot *found = FindIn(entries, capacity - 1, hash, key, sentinel);
        bool result = found != 0;
        if (result)
            *apValue = found->value;
        return result;
    }
    __forceinline bool GetAt(const Key &key, Value &value) const {
        return GetAtImpl(key, &value);
    }

    template <class F>
    __forceinline void ForEach(F &f) const {
        Slot *it = 0, *last = 0;
        if (entries) {
            Iterator i;
            i.cur = entries;
            i.end = entries + capacity;
            while (i.AtEmpty())
                ++i.cur;
            it = i.cur;
            last = i.end;
        }
        Slot *end = entries ? entries + capacity : 0;
        BSContainer::ForEachResult result = BSContainer::Continue;
        while (it != end) {
            if (result != BSContainer::Continue)
                break;
            result = f(it->key, it->value.swap);
            do {
                ++it;
            } while (it < last && !it->next);
        }
    }
};

struct SwapLambda;
extern BSContainer::ForEachResult lambda_8b297e85_op_call(SwapLambda *self, const BSFixedString &arcBasePattern,
                                                const BSFixedString &arkData) throw();

struct SwapLambda {
    const BSFixedString &arkPath;
    BSFixedString &arkResult;
    bool &abFound;
    __forceinline BSContainer::ForEachResult operator()(const BSFixedString &a, const BSFixedString &b) {
        return lambda_8b297e85_op_call(this, a, b);
    }
};

class BGSMaterialSwap : public TESForm {
public:
    struct Entry {
        BSFixedString swap;
        float colorRemapIndex;
        Entry() : colorRemapIndex(3.402823466e+38f) {}
    };
    BSTHashMap<BSFixedString, Entry> SwapMap;
    bool GetSwapMaterial(const BSFixedString &arcBase, BSFixedString &arcSwap) const;
};

// src: PC_PDB_2019 0x1402d67e0
bool BGSMaterialSwap::GetSwapMaterial(const BSFixedString &arcBase, BSFixedString &arcSwap) const {
    bool bfound;
    Entry kdata;
    bfound = SwapMap.GetAt(arcBase, kdata);
    arcSwap = kdata.swap;
    if (!bfound) {
        SwapLambda lambda = {arcBase, arcSwap, bfound};
        SwapMap.ForEach(lambda);
    }
    return bfound;
}
}   // namespace f4m_1402d67e0

// @f4 0x1402d6980
// BGSMaterialSwap::SetSwapMaterial   bgsmaterialswap.cpp:307
namespace f4m_1402d6990 {
class BSFixedString {
public:
    const char* data;
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString&) throw();
    BSFixedString& operator<<(const char*) throw();
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();
}

extern bool BSTScatterTableKernel_SetAt(void* self, void* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const void* aValue, void* arPreviousValueHandler) throw();
extern void BSTScatterTableBase_Rehash(void* self) throw();

template <class Key, class Value>
struct BSTScatterTableKernel {
    struct Slot {
        Key key;
        Value value;
        Slot* next;
    };
    struct NoOpPreviousValueFunctor {};
    struct const_iterator {
        const Slot* pEntry;
        const_iterator(const Slot* p = 0) : pEntry(p) {}
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
    };

    static unsigned GetHash(const Key& key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, (unsigned __int64)key.data, 0);
        return crc;
    }

    // Forced inline: listing +0x0041..+0x00a4 inlines BSTScatterTable::find, GetAtImpl, and SetAt with no call.
    __forceinline const_iterator find(const Key& key) const {
        unsigned hash = GetHash(key);
        const Slot* found = 0;
        if (entries) {
            const Slot* slot = &entries[(capacity - 1) & hash];
            if (slot && slot->next) {
                do {
                    if (slot->key.data == key.data) {
                        found = slot;
                        break;
                    }
                    slot = slot->next;
                } while (slot && slot != sentinel);
            }
        }
        return const_iterator(found);
    }

    __forceinline const_iterator end() const {
        return const_iterator(0);
    }

    __forceinline bool GetAtImpl(const Key& key, Value* apValue) const {
        // Null out-pointer guard folds away on &value and keeps key's parameter home unshared so rbx saves at [rsp+0x10] and the second CRC takes [rsp+0x78].
        if (!apValue)
            return false;
        const_iterator it = find(key);
        if (it != end()) {
            *apValue = it.pEntry->value;
            return true;
        }
        return false;
    }

    __forceinline bool GetAt(const Key& key, Value& value) const {
        return GetAtImpl(key, &value);
    }

    __forceinline void SetAtImpl(const Key& key, const Value* apValue) {
        if (!apValue)
            return;
        unsigned hash = GetHash(key);
        NoOpPreviousValueFunctor kPrevious;
        while (!BSTScatterTableKernel_SetAt(this, entries, hash, key, apValue, &kPrevious))
            BSTScatterTableBase_Rehash(this);
    }

    __forceinline void SetAt(const Key& key, const Value& value) {
        SetAtImpl(key, &value);
    }

    unsigned char policyTail[4];
    unsigned capacity, free, good;
    Slot* sentinel;
    void* policy;
    Slot* entries;
};

struct BSTHashMapPolicy {
    unsigned char policyHead[8];
};

template <class Key, class Value, template <class, class> class Policy = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapPolicy, public BSTScatterTableKernel<Key, Value> {};

class BGSMaterialSwap : public TESForm {
public:
    struct Entry {
        BSFixedString swap;
        float colorRemapIndex;
        Entry() : colorRemapIndex(3.402823466e+38f) {}
    };
    BSTHashMap<BSFixedString, Entry> SwapMap;
    void SetSwapMaterial(const BSFixedString& arcBaseMaterial, const char* apSwapMaterial);
};

// src: PC_PDB_2019 0x1402d6990
void BGSMaterialSwap::SetSwapMaterial(const BSFixedString& arcBaseMaterial, const char* apSwapMaterial) {
    Entry kentry;
    SwapMap.GetAt(arcBaseMaterial, kentry);
    kentry.swap << apSwapMaterial;
    SwapMap.SetAt(arcBaseMaterial, kentry);
}
}   // namespace f4m_1402d6990

// @f4 0x1402d6ba0
// BGSMaterialSwap::SetColorRemappingIndex   bgsmaterialswap.cpp:328
namespace f4m_1402d6bb0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);
    BSFixedString& operator=(const char* apString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }
    void BSFixedString_ctor_2();                                         // default constructor
    void BSFixedString_dtor();                                         // destructor

    void* pData;                // 00 (BSStringPool::Entry*)
};

// The value a string key is hashed by (its pool entry).  src: reasoned name
inline uint64_t GetHashValue(const BSFixedString& arKey)
{
    return (uint64_t)arKey.pData;
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, GetHashValue(arKey), 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

class TESForm
{
public:
    virtual ~TESForm();
    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019
class BGSMaterialSwap : public TESForm
{
public:
    // src: PC_PDB_2019 (BGSMaterialSwap::Entry)
    struct Entry
    {
        // Default entry: no swap, no color remapping.  src: reasoned name
        void Construct()
        {
            SwapMaterial.BSFixedString_ctor_2();
            fColorRemappingIndex = FLT_MAX;
        }

        BSFixedString SwapMaterial;     // 00
        float fColorRemappingIndex;     // 08
    };

    typedef BSTScatterTableTraits<BSFixedString, Entry, BSTScatterTableDefaultKVStorage,
                                  BSTScatterTableDefaultHashPolicy<BSFixedString>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, Entry,
                                                                                    BSTScatterTableDefaultKVStorage> >,
                                  8>
        SwapTraits;

    // src: PC_PDB_2019 (BSTHashMap<BSFixedString, Entry, BSTDefaultScatterTable>; layout from the code)
    struct SwapHashMap
    {
        uint8_t pad00[0x08];
        BSTScatterTable<SwapTraits> m_table;    // 08
    };

    void SetColorRemappingIndex(const BSFixedString& arcBaseMaterial, float afIndex);

    SwapHashMap SwapMap;            // 20
};

// src: PC_PDB_2019 0x1402d6bb0
void BGSMaterialSwap::SetColorRemappingIndex(const BSFixedString& arcBaseMaterial, float afIndex)
{
    Entry kentry;
    kentry.Construct();
    SwapMap.m_table.GetAt(arcBaseMaterial, kentry);
    kentry.fColorRemappingIndex = afIndex;
    SwapMap.m_table.SetAt(arcBaseMaterial, kentry);
    kentry.SwapMaterial.BSFixedString_dtor();
}
}   // namespace f4m_1402d6bb0

// @f4 0x1402d7570
// BSTArray<char const *,BSScrapArrayAllocator>::Add<char *>   bstarray.inl:629
namespace f4m_1402d7580 {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t BSTArray_Add(ScrapArray<void*>* array, void* item)
{
    return array->push_back(item);
}
}   // namespace f4m_1402d7580

// @f4 0x1402d7640
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1505
namespace f4m_1402d7650 {
// src: PDB 1.10.155 - BGSMaterialSwap::Entry held in a scatter-table slot.
struct MaterialSwapKey {
	unsigned char data[8];  // 00
};

struct MaterialSwapValue {
	unsigned char data[0x10];  // 00
};

struct MaterialSwapEntry {
	MaterialSwapKey key;       // 00
	MaterialSwapValue value;   // 08
	MaterialSwapEntry* pNext;  // 18
};

struct MaterialSwapTable {
	unsigned char gap00[4];    // 00
	unsigned int uiSize;       // 04
	unsigned char gap08[0x18]; // 08
	MaterialSwapEntry* pTable; // 20
};

struct ScatterIterator {
	MaterialSwapEntry* entry;  // 00
	MaterialSwapEntry* stop;   // 08

	ScatterIterator() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(MaterialSwapEntry* current, MaterialSwapEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterIterator tableBegin(MaterialSwapTable* table)
{
	MaterialSwapEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterIterator tableEnd(MaterialSwapTable* table)
{
	MaterialSwapEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

// src: PDB 1.10.155 - lambda_8b297e853be91dc3c22f6b8186142a5b::operator()
extern "C" int lambda_8b297e85_op_call(MaterialSwapKey* functor, MaterialSwapKey* key, MaterialSwapValue* value);

// src: PDB 1.10.155 - BSTScatterTableBase::ForEachImpl<lambda_8b297e>
void BSTScatterTableBase_ForEachImpl(MaterialSwapTable* table, MaterialSwapKey* functor)
{
	ScatterIterator current = tableBegin(table);
	ScatterIterator last = tableEnd(table);
	int result = 1;
	for (;;) {
		if (current.entry == last.entry)
			break;
		if (result != 1)
			break;
		result = lambda_8b297e85_op_call(functor, &current.entry->key, &current.entry->value);
		do {
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace f4m_1402d7650

// @f4 0x1402d76e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:342
namespace f4m_1402d76f0 {
class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& other);
    bool operator==(const BSFixedString& other) const { return data == other.data; }

private:
    const void* data;
};

class BGSMaterialSwap {
public:
    struct Entry {
        BSFixedString material;
        float colorRemappingIndex;
    };
};

struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;

public:
    template <class Value>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, Value& aValue) const;

private:
    const Entry* FindEntry(const Entry* apTable, unsigned int auiHashValue, const Key& aKey) const
    {
        const Entry* result = nullptr;
        if (apTable) {
            const Entry* entry = apTable + (auiHashValue & (uiSize - 1));
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage>
    ScatterEntry;
typedef BSTScatterTableTraits<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage,
                             BSTScatterTableDefaultHashPolicy<BSFixedString>,
                             BSTScatterTableHeapAllocator<ScatterEntry>, 8> ScatterTraits;

// src: PC_PDB_2019 0x1402d76f0
template <>
template <>
bool BSTScatterTableKernel<ScatterTraits>::GetAt(const ScatterEntry* apTable, unsigned int auiHashValue,
                                                const BSFixedString& aKey, BGSMaterialSwap::Entry& aValue) const
{
    const ScatterEntry* entry = FindEntry(apTable, auiHashValue, aKey);
    const bool found = entry != nullptr;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace f4m_1402d76f0

// @f4 0x1402d7770
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:962
namespace f4m_1402d7780 {
struct MapEntry_1402df260;

struct String_1402d7780;
struct Object2_1402d7780;

typedef void (*Callback_1402d7780)(Object2_1402d7780* entry, String_1402d7780* value);
void BSFixedString_dtor(MapEntry_1402df260*);
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void*,void*,bool);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct String_1402d7780 {
    uint64_t unk00;               
};

struct Object2_1402d7780 {
    String_1402d7780 stringA;     
    String_1402d7780 stringB;     
    uint64_t unk10;               
    uint64_t next;                
};

struct Table_1402d7780 {
    uint32_t unk00;               
    uint32_t count;               
    uint32_t unk08;               
    uint32_t unk0c;               
    uint64_t unk10;               
    uint64_t unk18;               
    Object2_1402d7780* entries;     
};

int BSTScatterTableBase_KillTable(Table_1402d7780* table, Callback_1402d7780 callback, bool freeAll)
{
    Object2_1402d7780* entry = table->entries;
    if (entry != 0) {
        uint32_t remaining = table->count;
        while (remaining--) {
            if (entry->next != 0) {
                callback(entry, &entry->stringB);
                entry->next = 0;
                BSFixedString_dtor((MapEntry_1402df260*)&entry->stringB);
                BSFixedString_dtor((MapEntry_1402df260*)&entry->stringA);
            }
            ++entry;
        }
        if (freeAll) {
            Object2_1402d7780* released = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState((void*)&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate((void*)&DAT_1438cc980, released, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->unk08 = table->count;
    table->unk0c = table->count;
    return table->count;
}
}   // namespace f4m_1402d7780

// @f4 0x1402d7860
// RemoveAllEqual<BGSMaterialSwap *,ArrayEqualFunctor<BGSMaterialSwap *,BGSMaterialSwap *>,BSTArrayHeapAllocator,BGSMaterialSwap *>   bstarrayalg.h:428
namespace f4m_1402d7870 {
// addr: 0x1402d7870
// src: public symbol RemoveAllEqual for an array of BGSMaterialSwap pointers, PC_PDB_2019 0x1402d7870

class BGSMaterialSwap;

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct MaterialSwapArray_1402d7870 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct MaterialSwapIterator_1402d7870
{
    BGSMaterialSwap** ptr;
};

struct ArrayEqualFunctor_1402d7870
{
    uint8_t unk00;
};

uint32_t RemoveAllEqual_f(MaterialSwapArray_1402d7870& arArray, BGSMaterialSwap* const& arValue, const ArrayEqualFunctor_1402d7870& arFunctor)
{
    uint32_t uiOldSize = arArray.size;
    MaterialSwapIterator_1402d7870 it;
    it.ptr = 0;
    if (arArray.size)
        it.ptr = (BGSMaterialSwap**)arArray.data;
    while (it.ptr != (arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + arArray.size)) {
        if (*it.ptr == arValue) {
            uint32_t uiIndex = (uint32_t)(it.ptr - (BGSMaterialSwap**)arArray.data);
            if (arArray.size == 1) {
                if (arArray.data)
                    arArray.size = 0;
            } else {
                uint32_t uiCount = arArray.size - uiIndex - 1;
                arArray.MoveItems(arArray.data, uiIndex, uiIndex + 1, uiCount, sizeof(BGSMaterialSwap*));
                --arArray.size;
            }
            it.ptr = arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + uiIndex;
        } else {
            ++it.ptr;
        }
    }
    return uiOldSize - arArray.size;
}
}   // namespace f4m_1402d7870

// @f4 0x1402d7940
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:438
namespace f4m_1402d7950 {
extern "C" {
void* __fastcall BSFixedString_ctor_3(void* dst, const void* src);
void* __fastcall BSFixedString_op_assign_2(void* dst, const void* src);
void* __fastcall BSTScatterTableKernel_GetNewEntry(void* table, void* entries);
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
void __fastcall BSTScatterTableKernel_ConstructEntry(void* dst, void* next, const void* key, const void* val);
}

struct FixedStr_1402d7950 {
    const char* data;
    __forceinline FixedStr_1402d7950(const FixedStr_1402d7950& o) { BSFixedString_ctor_3(this, &o); }
    __forceinline FixedStr_1402d7950& operator=(const FixedStr_1402d7950& o) { BSFixedString_op_assign_2(this, &o); return *this; }
};

struct ValEntry_1402d7950 {
    FixedStr_1402d7950 name;
    uint32_t f08;
    __forceinline ValEntry_1402d7950(const ValEntry_1402d7950& o) : name(o.name), f08(o.f08) {}
    __forceinline ValEntry_1402d7950& operator=(const ValEntry_1402d7950& o) {
        name = o.name;
        f08 = o.f08;
        return *this;
    }
};

struct ScatterEntry_1402d7950 {
    FixedStr_1402d7950 key;
    ValEntry_1402d7950 val;
    ScatterEntry_1402d7950* next;
    __forceinline ScatterEntry_1402d7950(const FixedStr_1402d7950& k, const ValEntry_1402d7950& v, ScatterEntry_1402d7950* n)
        : key(k), val(v), next(n) {}
};

struct ScatterTable_1402d7950 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_1402d7950* sentinel;

    // Inserts or updates a fixed-string key/value entry in the scatter table.
    // src: PC_PDB_2019 0x1402d7950
    bool SetAt(ScatterEntry_1402d7950* entries, uint32_t hash, const FixedStr_1402d7950& key, const ValEntry_1402d7950& val);
};

bool ScatterTable_1402d7950::SetAt(ScatterEntry_1402d7950* entries, uint32_t hash, const FixedStr_1402d7950& key, const ValEntry_1402d7950& val) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402d7950* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry_1402d7950(key, val, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402d7950* cur = slot;
            const char* k = key.data;
            bool found = false;
            do {
                if (cur->key.data == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                cur->val = val;
                result = true;
            } else {
                ScatterEntry_1402d7950* spare = reinterpret_cast<ScatterEntry_1402d7950*>(BSTScatterTableKernel_GetNewEntry(this, entries));
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, reinterpret_cast<uint64_t>(slot->key.data), 0);
                    ScatterEntry_1402d7950* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        BSTScatterTableKernel_ConstructEntry(spare, slot->next, &key, &val);
                        slot->next = spare;
                    } else {
                        ScatterEntry_1402d7950* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry_1402d7950), slot, sizeof(ScatterEntry_1402d7950));
                        prev->next = spare;
                        BSTScatterTableKernel_ConstructEntry(slot, sentinel, &key, &val);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402d7950

// @f4 0x1402d7ab0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1058
namespace f4m_1402d7ac0 {
struct InternedName
{
    const char* text;
};

struct NameMapValue
{
    InternedName name;
    uint32_t flags;
};

struct NameMapEntry
{
    InternedName key;
    NameMapValue value;
    NameMapEntry* next;
};

struct NameMap
{
    uint32_t growthLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    NameMapEntry* chainEnd;
    void* allocator;
    NameMapEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(NameMap* map, NameMapEntry* entries, uint32_t hash, const InternedName& key, const NameMapValue& value, bool* inserted);
void BSTScatterTableBase_Rehash(NameMap* map);

inline uint32_t HashName(const InternedName& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key.text, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl(NameMap* map, const InternedName& key, const NameMapValue& value, bool* inserted)
{
    const uint32_t hash = HashName(key);
    if (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, inserted))
    {
        do
        {
            BSTScatterTableBase_Rehash(map);
        } while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, inserted));
    }
}
}   // namespace f4m_1402d7ac0

// @f4 0x1402d7b50
// BSScrapArray<char const *>::BSScrapArray<char const *>   bsscraparray.inl:23
namespace f4m_1402d7b60 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402d7b60 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402d7b60* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1402d7b60* Cls1402d7b60::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1402d7b60

// @f4 0x1402d7b80
// BSTArray<char const *,BSScrapArrayAllocator>::BSTArray<char const *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1402d7b90 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402d7b90 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402d7b90* BSTArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1402d7b90* Cls1402d7b90::BSTArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1402d7b90

// @f4 0x1402d7cb0
// BSTScatterTableEntry<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_1402d7cc0 {
// A one-pointer string value whose copy constructor is out of line.  src: reasoned name
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();

    void* data;
};

// A string paired with a 32-bit value.  src: reasoned name
struct CountedString {
    BSFixedString text;  // +0x00
    uint32_t value;      // +0x08
};

// A destination record: a name, a counted string and the owning path.  src: reasoned name
struct Destination {
    BSFixedString name;   // +0x00
    CountedString tail;   // +0x08
    void* owner;          // +0x18

    Destination(void* owner, const BSFixedString& name, const CountedString& source);
};

// Builds a destination from the owning path, a name and a counted string.  src: reasoned name
Destination::Destination(void* owner, const BSFixedString& name, const CountedString& source)
    : name(name), tail(source), owner(owner)
{
}
}   // namespace f4m_1402d7cc0

// @f4 0x1402d7d40
// ConcreteFormFactory<BGSMaterialSwap,145>::ConcreteFormFactory<BGSMaterialSwap,145>   tesform.h:206
namespace f4m_1402d7d50 {
class TESForm;
class BGSMaterialSwap;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSMaterialSwap, 145>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(145, this);
}
}   // namespace f4m_1402d7d50

// @f4 0x1402d7dc0
// BGSMaterialSwap::Entry::Entry
namespace f4m_1402d7dd0 {
void BSFixedString_ctor_3(void*, void*);

void* BGSMaterialSwap_Entry_ctor(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_3(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_1402d7dd0

// @f4 0x1402d7df0
// BGSMaterialSwap::Entry::Entry   bgsmaterialswap.h:83
namespace f4m_1402d7e00 {
struct Object
{
	char pad00[0x8];
	unsigned int u8;
};
void BSFixedString_ctor_2(Object* apThis);

Object* BGSMaterialSwap_Entry_ctor_2(Object* apThis)
{
	BSFixedString_ctor_2(apThis);
	apThis->u8 = 0x7f7fffff;
	return apThis;
}
}   // namespace f4m_1402d7e00

// @f4 0x1402d7e10
// BSScrapArray<char const *>::~BSScrapArray<char const *>
namespace f4m_1402d7e20 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<char*, BSScrapArrayAllocator>
struct CharPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CharPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1402d7e20

// @f4 0x1402d7e40
// BSTArray<char const *,BSScrapArrayAllocator>::~BSTArray<char const *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1402d7e50 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1402d7e50

// @f4 0x1402d7ee0
// BSTScatterTableDefaultKVStorage<BSFixedString,BGSMaterialSwap::Entry>::~BSTScatterTableDefaultKVStorage<BSFixedString,BGSMaterialSwap::Entry>
namespace f4m_1402d7ef0 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_1402d7ef0

// @f4 0x1402d7f00
// BSTScatterTableEntry<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage>   bstscattertable.h:73
namespace f4m_1402d7f10 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableEntry_dtor(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_1402d7f10

// @f4 0x1402d7f50
// ConcreteFormFactory<BGSMaterialSwap,145>::~ConcreteFormFactory<BGSMaterialSwap,145>   tesform.h:207
namespace f4m_1402d7f60 {
class TESForm;
class BGSMaterialSwap;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSMaterialSwap, 145>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(145);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1402d7f60

// @f4 0x1402d7fe0
// BGSMaterialSwap::Entry::operator=
namespace f4m_1402d7ff0 {
void BSFixedString_op_assign_2(void*, void*);

void* BGSMaterialSwap_Entry_op_assign(void* apArg1, void* apArg2)
{
    BSFixedString_op_assign_2(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_1402d7ff0

// @f4 0x1402d8070
// BSTScatterTableEntry<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1402d8080 {
// BSFixedString: a single reference-counted string handle.  // src: F4SE
struct BSFixedString {
    void* m_data;
};

// BGSMaterialSwap::Entry, the mapped value stored in the material swap table.  // src: PDB 1.10.155
struct BGSMaterialSwapEntry {
    BSFixedString cSwapMaterial;
    float fColorRemappingIndex;
};

// One bucket of a scatter table: key, mapped value, chain link.  // src: PDB 1.10.155
struct BSTScatterTableEntry {
    BSFixedString Key;
    BGSMaterialSwapEntry Value;
    BSTScatterTableEntry* pNext;
};

void MemoryManager_Deallocate(void* allocator, void* p, bool a3);             // MemoryManager::Deallocate
void MemoryManager_UpdateInitState(void* state, unsigned int* fence);              // MemoryManager::UpdateInitState
void BSFixedString_dtor(BSFixedString* a1);                             // BSFixedString::~BSFixedString

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// BSTScatterTableEntry<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage>::
// scalar deleting destructor  // src: PDB 1.10.155
BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_destructor(BSTScatterTableEntry* self, int a2)
{
    self->pNext = nullptr;
    BSFixedString_dtor(&self->Value.cSwapMaterial);
    BSFixedString_dtor(&self->Key);

    if ((a2 & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_1402d8080

// @f4 0x1402d80e0
// ConcreteFormFactory<BGSMaterialSwap,145>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402d80f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSMaterialSwap;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSMaterialSwap, 145>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSMaterialSwap, 145>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSMaterialSwap, 145>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402d80f0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402d8150
// ConcreteObjectFormFactory<BGSMaterialSwap,145,111,4>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402d8160 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSMaterialSwap;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSMaterialSwap, 145>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSMaterialSwap, 145>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSMaterialSwap, 145>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402d8160
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402d81c0
// BGSMaterialSwap::`scalar deleting destructor'
namespace f4m_1402d81d0 {
struct MaterialPath;
struct MaterialReplacement;
struct MemoryManager;

typedef void (*ScrubMaterialSwap)(MaterialPath* path, MaterialReplacement* replacement);

struct MaterialSwapTable
{
    uint32_t count;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    void* chainEnd;
    void* allocator;
    void* entries;
};

struct BGSMaterialSwap
{
    const void* const* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
    void* formData;
    MaterialSwapTable swaps;
};

extern const void* DAT_142c6d3c8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor(MaterialPath* path, MaterialReplacement* replacement);
void BSTScatterTableBase_KillTable(MaterialSwapTable* table, ScrubMaterialSwap scrub, bool freeStorage);
void TESForm_dtor(BGSMaterialSwap* materialSwap);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BGSMaterialSwap* BGSMaterialSwap_scalar_deleting_destructor(BGSMaterialSwap* materialSwap, uint32_t deleteFlags)
{
    materialSwap->vtable = &DAT_142c6d3c8;
    BSTScatterTableBase_KillTable(&materialSwap->swaps, BSTScatterTableKernel_NoOpFunctor, true);
    TESForm_dtor(materialSwap);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, materialSwap, false);
    }
    return materialSwap;
}
}   // namespace f4m_1402d81d0

// @f4 0x1402d8240
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1402d8250 {
struct BGSMaterialSwap;  // BGSMaterialSwap

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct BGSMaterialSwapPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_2(BGSMaterialSwap* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSMaterialSwapPtrArray::BSTArray_Add_2(BGSMaterialSwap* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSMaterialSwap*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSMaterialSwap**>(data)[index]) BGSMaterialSwap*(item);
    }
    return index;
}
}   // namespace f4m_1402d8250

// @f4 0x1402d82a0
// BSTArray<char const *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1402d82b0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_Add_3(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_1402d82b0

// @f4 0x1402d8300
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402d8310 {
struct BGSMaterialSwap;  // BGSMaterialSwap

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct BGSMaterialSwapPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSMaterialSwapPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSMaterialSwap*));
}
}   // namespace f4m_1402d8310

// @f4 0x1402d8340
// BSTArray<char const *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402d8350 {
class ScrapHeap;

// BSTArray<char*, BSScrapArrayAllocator>
struct CharPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CharPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(char*));
}
}   // namespace f4m_1402d8350

// @f4 0x1402d8380
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1402d8390 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, static_cast<uint64_t>(count) * 32, 0, false);
}
}   // namespace f4m_1402d8390

// @f4 0x1402d8410
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402d8420 {
struct BGSMaterialSwap;  // BGSMaterialSwap

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct BGSMaterialSwapPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSMaterialSwapPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402d8420

// @f4 0x1402d8440
// BSTArray<char const *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402d8450 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1402d8450

// @f4 0x1402d84a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:209
namespace f4m_1402d84b0 {
// BGSMaterialSwap::Entry  // src: PDB 1.10.155
struct MaterialSwapEntry
{
    BSFixedString cSwapMaterial;
    uint32_t fColorRemappingIndex;
};

// BSTScatterTableEntry<BSFixedString, BGSMaterialSwap::Entry>  // src: PDB 1.10.155
struct MaterialSwapTableEntry
{
    BSFixedString Key;
    MaterialSwapEntry Value;
    void* pNext;
};

// BSFixedString copy constructor. // src: PDB 1.10.155
extern "C" void BSFixedString_ctor_3(BSFixedString* destination, const BSFixedString* source);

// Copies the key and value into a material-swap scatter-table entry and links it into its chain.
// src: PDB 1.10.155 (BSTScatterTableKernel<...>::ConstructEntry)
void BSTScatterTableKernel_ConstructEntry(MaterialSwapTableEntry* apEntry, void* apNext,
                   const BSFixedString* aKey, const MaterialSwapEntry* aValue)
{
    if (apEntry != nullptr)
    {
        MaterialSwapEntry* pValue = &apEntry->Value;
        BSFixedString_ctor_3(&apEntry->Key, aKey);
        BSFixedString_ctor_3(&pValue->cSwapMaterial, &aValue->cSwapMaterial);
        pValue->fColorRemappingIndex = aValue->fColorRemappingIndex;
        apEntry->pNext = apNext;
    }
}
}   // namespace f4m_1402d84b0

// @f4 0x1402d8500
// ConcreteFormFactory<BGSMaterialSwap,145>::Create   tesform.h:210
namespace f4m_1402d8510 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class BSFixedString;
extern char DAT_1436e0eb0;

template<class Key, class Value>
class BSTHashMap {
    struct Entry;
    unsigned char policyData[12];
    unsigned capacity, free, good;
    const void* sentinel;
    struct Allocator {
        void* policy;
        Entry* entries;
        Allocator() : entries(0) {}
    } allocator;
public:
    BSTHashMap() : capacity(0), free(0), good(0), sentinel(&DAT_1436e0eb0) {}
};

class BGSMaterialSwap : public TESForm {
    struct Entry;
    BSTHashMap<BSFixedString, Entry> swapMap;
public:
    BGSMaterialSwap() { formType = 145; }
    virtual ~BGSMaterialSwap();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x1402d8510
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSMaterialSwap, 145>::Create();
}   // namespace f4m_1402d8510

// @f4 0x1402d8580
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1402d8590 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402d8590

// @f4 0x1402d85c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:211
namespace f4m_1402d85d0 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableKernel_DestructEntry(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_1402d85d0

// @f4 0x1402d8640
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BGSMaterialSwap::Entry,BSTDefaultScatterTable<BSFixedString,BGSMaterialSwap::Entry> > >::GetAt   bsthashmap.h:211
namespace f4m_1402d8650 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1402d8650

// @f4 0x1402d86f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1133
namespace f4m_1402d8700 {
// A wrapper whose first field is the object passed to the setup helper.
struct Source {
    void* object;
};

// The receiver keeps the cached state at offset 0x20.
struct Target {
    int unk00;
    int unk04;
    void* unk08;
    void* unk10;
    void* unk18;
    void* cached;
};

extern "C" {
void BSCRC32_GenerateCRC(int* result, void* object, int flags);
void BSTScatterTableKernel_GetAt(Target* target, void* cached, int result, Source* source, void* extra);
}

extern "C" void BSTScatterTableBase_GetAtImpl(Target* target, Source* source, void* extra)
{
    int result;
    BSCRC32_GenerateCRC(&result, source->object, 0);
    BSTScatterTableKernel_GetAt(target, target->cached, result, source, extra);
}
}   // namespace f4m_1402d8700

// @f4 0x1402d8750
// ConcreteFormFactory<BGSMaterialSwap,145>::GetFormID   tesform.h:219
namespace f4m_1402d8760 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMaterialSwap factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMaterialSwapFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x91);
}
}   // namespace f4m_1402d8760

// @f4 0x1402d8760
// ConcreteFormFactory<BGSMaterialSwap,145>::GetFormName   tesform.h:215
namespace f4m_1402d8770 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402d8770

// @f4 0x1402d8770
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_1402d8780 {
int64_t BSTArray_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_1402d8780

// @f4 0x1402d8780
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:236
namespace f4m_1402d8790 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_1402d8790

// @f4 0x1402d87d0
// ConcreteObjectFormFactory<BGSMaterialSwap,145,111,4>::GetObjectCategory   tesform.h:235
namespace f4m_1402d87e0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMaterialSwap factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMaterialSwapFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1402d87e0

// @f4 0x1402d87e0
// ConcreteObjectFormFactory<BGSMaterialSwap,145,111,4>::GetObjectName   tesform.h:233
namespace f4m_1402d87f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402d87f0

// @f4 0x1402d87f0
// ConcreteObjectFormFactory<BGSMaterialSwap,145,111,4>::GetObjectType   tesform.h:234
namespace f4m_1402d8800 {
class MaterialSwapFactory
{
public:
    uint32_t ConcreteObjectFormFactory_GetObjectType() const;
};

uint32_t MaterialSwapFactory::ConcreteObjectFormFactory_GetObjectType() const
{
    return 111;
}
}   // namespace f4m_1402d8800

// @f4 0x1402d8800
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:171
namespace f4m_1402d8810 {
// A 32-byte element; +0x18 is an optional pointer.  src: reasoned name
struct Element {
    uint8_t m_pad00[0x18];
    void* m_field18;  // +0x18
};

// Returns the first element in [begin, end) whose +0x18 pointer is null, or
// end when none is.  src: reasoned name
Element* BSTScatterTableKernel_GetOccupied(Element* begin, Element* end)
{
    for (;;) {
        bool stop = begin >= end || begin->m_field18 != NULL;
        if (stop)
            break;
        ++begin;
    }
    return begin;
}
}   // namespace f4m_1402d8810

// @f4 0x1402d8820
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:217
namespace f4m_1402d8830 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_1402d8830

// @f4 0x1402d8840
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:215
namespace f4m_1402d8850 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_1402d8850

// @f4 0x1402d8860
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:213
namespace f4m_1402d8870 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1402d8870

// @f4 0x1402d8870
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:701
namespace f4m_1402d8880 {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace f4m_1402d8880

// @f4 0x1402d8890
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1402d88a0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_1402d88a0

// @f4 0x1402d88c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:148
namespace f4m_1402d88d0 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1402d88d0

// @f4 0x1402d88d0
// BSTScatterTableDefaultKVStorage<BSFixedString,BGSMaterialSwap::Entry>::QKey   bstscattertable.h:1615
namespace f4m_1402d88e0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_1402d88e0

// @f4 0x1402d88e0
// BSTScatterTableEntry<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1402d88f0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_1402d88f0

// @f4 0x1402d88f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:163
namespace f4m_1402d8900 {
// src: reasoned name

extern unsigned char DAT_1436e0eb0[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436e0eb0;
}
}   // namespace f4m_1402d8900

// @f4 0x1402d8900
// BSTScatterTableDefaultKVStorage<BSFixedString,BGSMaterialSwap::Entry>::QValue   bstscattertable.h:1616
namespace f4m_1402d8910 {
struct Object_1402d8910
{
    uint8_t unk00[0x8];
    uint8_t value; // 0x08
};

// Returns the address of the member at offset 0x8.
uint8_t* BSTScatterTableDefaultKVStorage_QValue(Object_1402d8910* object)
{
    return &object->value;
}
}   // namespace f4m_1402d8910

// @f4 0x1402d8910
// BSTScatterTableEntry<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1402d8920 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402d8920

// @f4 0x1402d8920
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402d8930 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 24> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402d8930
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402d8a30
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1402d8a40 {
struct PointerArray
{
    void** entries;
    void* allocator;
    uint32_t size;
};

void BSTArrayBase_MoveItems(uint32_t* size, void** entries, uint32_t destination,
                   uint32_t source, uint32_t count, uint32_t elementSize);

void BSTArray_Remove(PointerArray* array, uint32_t start, uint32_t count)
{
    if (count == array->size)
    {
        if (array->entries)
            array->size = 0;
    }
    else
    {
        BSTArrayBase_MoveItems(&array->size, array->entries, start, start + count,
                      array->size - start - count, sizeof(*array->entries));
        array->size -= count;
    }
}
}   // namespace f4m_1402d8a40

// @f4 0x1402d8a90
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1402d8aa0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1402d8aa0

// @f4 0x1402d8b40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:370
namespace f4m_1402d8b50 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1402d8b50

// @f4 0x1402d8ce0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1077
namespace f4m_1402d8cf0 {
struct HashMap_1402d8cf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1402d8cf0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1402d8cf0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1402d8cf0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1402d8cf0

// @f4 0x1402d8d80
// BSTScatterTableDefaultKVStorage<BSFixedString,BGSMaterialSwap::Entry>::SetValue   bstscattertable.h:1617
namespace f4m_1402d8d90 {
extern "C" {
    void BSFixedString_op_assign_2(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_8;
    uint32_t unk_field_c;
    uint64_t unk_field_10;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint32_t unk_field_8;
    uint32_t unk_field_c;
    uint64_t unk_field_10;
};

void BSTScatterTableDefaultKVStorage_SetValue(TargetObject* self, SourceObject* source) {
    TargetObject* target_plus_8 = (TargetObject*)((uint8_t*)self + 8);
    
    BSFixedString_op_assign_2(target_plus_8);
    
    uint32_t val = source->unk_field_8;
    ((uint32_t*)target_plus_8)[2] = val; 
    
    
    
    
    
    
    
    
    
}
}   // namespace f4m_1402d8d90

// @f4 0x1402d8db0
// BSTScatterTableEntry<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_1402d8dc0 {
extern "C" {
    void BSFixedString_op_assign_2(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_8;
    uint32_t unk_field_c;
    uint64_t unk_field_10;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint32_t unk_field_8;
    uint32_t unk_field_c;
    uint64_t unk_field_10;
};

void BSTScatterTableEntry_SetValue(TargetObject* self, SourceObject* source) {
    TargetObject* target_plus_8 = (TargetObject*)((uint8_t*)self + 8);
    
    BSFixedString_op_assign_2(target_plus_8);
    
    uint32_t val = source->unk_field_8;
    ((uint32_t*)target_plus_8)[2] = val; 
    
    
    
    
    
    
    
    
    
}
}   // namespace f4m_1402d8dc0

// @f4 0x1429c0cf0
// `anonymous namespace'::`dynamic initializer for 'sMaterialSwapFactory''   bgsmaterialswap.cpp:20
namespace f4m_1429c0d00 {
extern void* sMaterialSwapFactory_f;
extern void* DAT_142c6d678[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sMaterialSwapFactory();
int atexit_f(void (*apFunc)());

void init_sMaterialSwapFactory()
{
	IFormFactory_RegisterFormFactory(0x91, &sMaterialSwapFactory_f);
	sMaterialSwapFactory_f = DAT_142c6d678;
	atexit_f(destroy_sMaterialSwapFactory);
}
}   // namespace f4m_1429c0d00
