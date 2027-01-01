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
