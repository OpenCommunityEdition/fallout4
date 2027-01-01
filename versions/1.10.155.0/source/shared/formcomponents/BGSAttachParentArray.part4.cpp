#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include <string.h>
#include "TESForm.h"
#include <typeinfo>

// @f4 0x140046dd0
// BGSAttachParentArray::BGSAttachParentArray   bgsattachparentarray.cpp:63
namespace f4m_140046dd0 {
struct AttachParentArrayBase {
    uint64_t unk08;
    uint32_t unk10;
    AttachParentArrayBase();
};

AttachParentArrayBase::AttachParentArrayBase() : unk08(0), unk10(0) {}

class BGSAttachParentArray : public AttachParentArrayBase {
public:
    virtual ~BGSAttachParentArray() {}
    BGSAttachParentArray();
};

BGSAttachParentArray::BGSAttachParentArray() {}

BGSAttachParentArray* BGSAttachParentArray_ctor(BGSAttachParentArray* self)
{
    self->BGSAttachParentArray::BGSAttachParentArray();
    return self;
}
}   // namespace f4m_140046dd0

// @f4 0x140046df0
// BGSAttachParentArray::~BGSAttachParentArray   bgsattachparentarray.cpp:71
namespace f4m_140046df0 {
extern "C" char DAT_142c4bf78[];
extern "C" char DAT_142c4bf38[];
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, int);
extern "C" void BGSAttachParentArray_ClearAllParentGroups(void* self);

struct S { void* vtbl; void* p8; uint32_t f10; };

void BGSAttachParentArray_dtor(S* self)
{
    self->vtbl = DAT_142c4bf78;
    BGSAttachParentArray_ClearAllParentGroups(self);
    void* p = self->p8;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    self->p8 = nullptr;
    self->f10 = 0;
    self->vtbl = DAT_142c4bf38;
}
}   // namespace f4m_140046df0

// @f4 0x140046e70
// BGSAttachParentArray::ClearDataComponent   bgsattachparentarray.cpp:77
namespace f4m_140046e70 {
struct AttachParent;
struct MemoryManager;

struct BGSAttachParentArray
{
    const void* vtable;
    AttachParent** parents;
    uint32_t count;

    void BGSAttachParentArray_ClearDataComponent();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BGSAttachParentArray_ClearAllParentGroups(BGSAttachParentArray* parents);

inline void FreeParents(AttachParent** parents)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, parents, false);
}

void BGSAttachParentArray::BGSAttachParentArray_ClearDataComponent()
{
    FreeParents(parents);
    parents = nullptr;
    count = 0;
    return BGSAttachParentArray_ClearAllParentGroups(this);
}
}   // namespace f4m_140046e70

// @f4 0x140046ed0
// BGSAttachParentArray::GetParentGroupNumber   bgsattachparentarray.cpp:110
namespace f4m_140046ed0 {
// src: PC_PDB_2019 0x140046ed0

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> entry_type;

    __forceinline const entry_type* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        if (!pTable) {
            return 0;
        }
        const entry_type* pFound = 0;
        {
            const entry_type* pEntry = &pTable[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const K& akKey, V& arValue) const
    {
        const entry_type* pEntry = Find(akKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    char pad20[0x08];
    entry_type* pTable;
};

class BGSKeyword;
struct AttachParentGroups;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class BGSAttachParentArray : public BaseFormComponent
{
public:
    unsigned int GetParentGroupNumber(BGSKeyword* apParent) const;
    char pad08[0x18 - 0x08];
};

extern "C" BSTHashMap<const BGSAttachParentArray*, const AttachParentGroups*> DAT_1436cdf10;

unsigned int FindGroupForParent_f(BGSKeyword* apParent, const AttachParentGroups* apGroups);

unsigned int BGSAttachParentArray::GetParentGroupNumber(BGSKeyword* apParent) const
{
    const AttachParentGroups* pGroups;
    if (DAT_1436cdf10.GetAt(this, pGroups)) {
        return FindGroupForParent_f(apParent, pGroups);
    }
    return 0;
}
}   // namespace f4m_140046ed0

// @f4 0x140047310
// BGSAttachParentArray::GetParentGroup   bgsattachparentarray.cpp:169
namespace f4m_140047310 {
class BGSKeyword;

namespace BSCRC32
{
    void GenerateCRC(uint32_t& aruiCRC, uint64_t auiKey, uint32_t auiSeed);
}

template <uint32_t N>
class BGSTypedKeywordValueArray
{
public:
    BGSKeyword** pEntries;
    uint32_t uiCapacity;
    uint32_t uiCount;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const { return !this->size ? 0 : static_cast<T*>(this->data); }
    T* end() const { return !this->size ? 0 : static_cast<T*>(this->data) + this->size; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct KeywordGroupItem
{
    BGSKeyword* pKeyword;
    uint32_t uiGroupId;
    uint32_t uiPad0C;
};

class BGSAttachParentArray;

struct AttachParentEntry
{
    const BGSAttachParentArray* pKey;
    BSTArray<KeywordGroupItem>* pValue;
    AttachParentEntry* pNext;
};

struct AttachParentMap
{
    uint32_t uiField00;
    uint32_t uiField04;
    uint32_t uiField08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    AttachParentEntry* pSentinel;
    uint64_t uiField20;
    AttachParentEntry* pEntries;

    static uint32_t CalcHash(const BGSAttachParentArray* const& arKey)
    {
        uint32_t uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<uint64_t>(arKey), 0);
        return uiCRC;
    }

    AttachParentEntry* FindEntryInChain(AttachParentEntry* apEntry, const BGSAttachParentArray* const& arKey) const
    {
        AttachParentEntry* pResult = 0;
        if (apEntry && apEntry->pNext)
        {
            do
            {
                if (apEntry->pKey == arKey)
                {
                    pResult = apEntry;
                    break;
                }
                apEntry = apEntry->pNext;
            } while (apEntry && apEntry != pSentinel);
        }
        return pResult;
    }

    AttachParentEntry* FindEntry(const BGSAttachParentArray* const& arKey) const
    {
        uint32_t uiHash = CalcHash(arKey);
        AttachParentEntry* pTable = pEntries;
        if (!pTable)
            return 0;
        return FindEntryInChain(&pTable[uiHash & (uiCapacity - 1)], arKey);
    }

    bool GetAt(const BGSAttachParentArray* const& arKey, BSTArray<KeywordGroupItem>*& arOut) const
    {
        AttachParentEntry* pFound = FindEntry(arKey);
        bool bResult = (pFound != 0);
        if (bResult)
            arOut = pFound->pValue;
        return bResult;
    }
};

extern AttachParentMap DAT_1436cdf10;

uint32_t FindGroupForParent_f(BGSKeyword* apParent, BSTArray<KeywordGroupItem>* apList);

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2>
{
public:
    bool GetParentGroup(BGSKeyword* apParent, BSScrapArray<BGSKeyword*>& arOutArray) const;
};

// src: PC_PDB_2019 0x140047310
bool BGSAttachParentArray::GetParentGroup(BGSKeyword* apParent, BSScrapArray<BGSKeyword*>& arOutArray) const
{
    bool bFound = false;
    BSTArray<KeywordGroupItem>* pList;
    if (DAT_1436cdf10.GetAt(this, pList))
    {
        uint32_t uiGroup = FindGroupForParent_f(apParent, pList);
        for (KeywordGroupItem* pIt = pList->begin(), *pEnd = pList->end(); pIt != pEnd; ++pIt)
        {
            if (pIt->uiGroupId == uiGroup)
            {
                AddUnique(arOutArray, pIt->pKeyword);
                bFound = true;
            }
        }
    }
    return bFound;
}
}   // namespace f4m_140047310

// @f4 0x140047740
// BGSAttachParentArray::Load   bgsattachparentarray.cpp:252
namespace f4m_140047740 {
// src: PC_PDB_2019 0x140047740
// Shared/FormComponents/BGSAttachParentArray.cpp

class BGSKeyword;
class TESFile;

namespace BSStreamer
{
class ScrapStreamer
{
public:
    unsigned long long unk00;   // 0x00
    unsigned int uiSize;        // 0x08
    unsigned int uiUnk0C;       // 0x0c
    unsigned char* pCursor;     // 0x10
    unsigned short usVersion;   // 0x18
    unsigned short usUnk1A;     // 0x1a
    unsigned int uiUnk1C;       // 0x1c

    template <typename T>
    ScrapStreamer& operator>>(T& arValue)
    {
        unsigned char* pValue = reinterpret_cast<unsigned char*>(&arValue);
        for (unsigned int i = 0; i < sizeof(T); ++i)
            *pValue++ = *pCursor++;
        return *this;
    }
};
} // namespace BSStreamer

class TESForm
{
public:
    void* pVftable;                  // 0x00
    void* SourceFiles;               // 0x08
    unsigned int iFormFlags;         // 0x10
    unsigned int iFormID;            // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;         // 0x1a

    TESFile* GetFile(int auiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSTypedKeywordValue
{
public:
    unsigned short uiIndex; // 0x00
};

template <unsigned int N>
class BGSTypedKeywordValueArray
{
public:
    void LoadData(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner);

    BGSTypedKeywordValue* pArray; // 0x00
    unsigned int uiSize;          // 0x08
};

class BGSAttachParentArray
{
public:
    void* pVftable;                        // 0x00
    BGSTypedKeywordValueArray<2> Keywords; // 0x08

    void Load(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner);
    void SetParentGroupNumber(BGSKeyword* apKeyword, unsigned int auiGroup);
};

void BGSAttachParentArray::Load(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner)
{
    Keywords.LoadData(arStream, apOwner);

    if (arStream.usVersion >= 0x39)
    {
        unsigned int uisize = 0;
        arStream >> uisize;

        for (unsigned int i = 1; i <= uisize; ++i)
        {
            unsigned int uiid;
            unsigned int uinum;

            arStream >> uiid;
            arStream >> uinum;

            if (uinum == 0)
                continue;

            TESFile* pFile = apOwner->GetFile(-1);
            TESForm::AddCompileIndex(uiid, pFile);

            TESForm* pForm = TESForm::GetFormByNumericID(uiid);
            if (!pForm || pForm->cFormType != 4)
                continue;

            SetParentGroupNumber((BGSKeyword*)pForm, uinum);
        }
    }
}
}   // namespace f4m_140047740

// @f4 0x1400478b0
// BGSAttachParentArray::CopyComponent   bgsattachparentarray.cpp:85
namespace f4m_1400478b0 {
// src: PC_PDB_2019 0x1400478b0
// Shared/FormComponents/BGSAttachParentArray.cpp

class TESForm;

class BGSKeyword
{
public:
    enum KeywordType
    {
        kType0 = 0,
        kType1 = 1,
        kType2 = 2,
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, uint16_t ausFormID);
};

class BaseFormComponent
{
public:
    virtual void v00();
    virtual int GetComponentType();
    virtual void v02();
    virtual void v03();
    virtual void v04();
};

template <uint32_t N>
class BGSTypedKeywordValueArray
{
public:
    void Copy(BGSTypedKeywordValueArray const& arSource, TESForm* apOwner);

    uint16_t* data;         // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0c
};

class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2>
{
public:
    uint32_t GetParentGroupNumber(BGSKeyword* apKeyword) const;
    void SetParentGroupNumber(BGSKeyword* apKeyword, uint32_t aiGroup);
    void ClearAllParentGroups();

    virtual void CopyComponent(BaseFormComponent* apCopyFC, TESForm* apOwner);
};


void BGSAttachParentArray::CopyComponent(BaseFormComponent* apCopyFC, TESForm* apOwner)
{
    if (!apCopyFC)
        return;

    if (apCopyFC->GetComponentType() != GetComponentType())
        return;

    BGSAttachParentArray* pCopy = static_cast<BGSAttachParentArray*>(apCopyFC);
    BGSTypedKeywordValueArray<2>* pKeywords = pCopy;

    Copy(*pKeywords, apOwner);
    ClearAllParentGroups();

    for (uint32_t i = 0; i < pKeywords->size; ++i)
    {
        BGSKeyword* pKeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kType2, pKeywords->data[i]);
        uint32_t uiGroup = pCopy->GetParentGroupNumber(pKeyword);
        if (uiGroup)
            SetParentGroupNumber(pKeyword, uiGroup);
    }
}
}   // namespace f4m_1400478b0

// @f4 0x140047980
// `anonymous namespace'::FindGroupForParent   bgsattachparentarray.cpp:46
namespace f4m_140047980 {
struct Form;

struct FormValue
{
    const Form* form;
    uint32_t value;
};

struct FormValues
{
    const FormValue* data;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    uint32_t FindIndex(const Form* form) const
    {
        const uint32_t missing = UINT32_MAX;
        uint32_t found = missing;
        uint32_t index = 0;
        const uint32_t length = count;
        if (index < length)
        {
            size_t byteOffset = 0;
                do
            {
                if (found != missing)
                    break;
                const FormValue* entry = reinterpret_cast<const FormValue*>(
                    reinterpret_cast<const char*>(data) + byteOffset);
                if (form == entry->form)
                    found = index;
                byteOffset += sizeof(FormValue);
            } while (++index < length);
        }
        return found;
    }
};

uint32_t FindGroupForParent_f(const Form* form, const FormValues* values)
{
    uint32_t value = 0;
    if (form && values)
    {
        const uint32_t index = values->FindIndex(form);
        if (index != UINT32_MAX)
            value = values->data[index].value;
    }
    return value;
}
}   // namespace f4m_140047980

// @f4 0x140047a20
// <lambda_930cf47e2b7d5689840cc2e01d8aceff>::operator()   bgsattachparentarray.cpp:96
namespace f4m_140047a20 {
struct H_47a20 { void* f0; void* f8; };
extern "C" uint32_t BGSAttachParentArray_GetParentGroupNumber(void*, void*);
extern "C" void BGSAttachParentArray_SetParentGroupNumber(void*, void*, uint32_t);
int lambda_930cf47e_op_call(H_47a20* self, void* a2)
{
    void** p = (void**)self->f0;
    uint32_t r = BGSAttachParentArray_GetParentGroupNumber(*p, a2);
    if (r)
        BGSAttachParentArray_SetParentGroupNumber(self->f8, a2, r);
    return 1;
}
}   // namespace f4m_140047a20

// @f4 0x140047a90
// <lambda_a08bec8d9d8283b63a5fcbeb641e115a>::operator()   bgsattachparentarray.cpp:178
namespace f4m_140047a90 {
extern "C" void AddUnique_f(void* p);

struct S { void* p0; void* p8; void* p10; };
struct T { char pad[8]; uint32_t f8; };

int lambda_a08bec8d_op_call(S* self, T* other)
{
    uint32_t v = *(uint32_t*)self->p0;
    if (other->f8 == v) {
        AddUnique_f(self->p8);
        *(uint8_t*)self->p10 = 1;
    }
    return 1;
}
}   // namespace f4m_140047a90

// @f4 0x140047c70
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:606
namespace f4m_140047c70 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_140047c70(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140047c70

// @f4 0x140047e80
// BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator>::ForEach<<lambda_a08bec8d9d8283b63a5fcbeb641e115a> >   bstarray.h:700
namespace f4m_140047e80 {
class BGSKeyword;

class BSScrapArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

template <class T, class Allocator>
class BSTArray {
public:
    Allocator allocator;
    uint32_t size;

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor const& functor);
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& array, T const& item);

// src: PC_PDB_2019 0x140047e80
// The lambda from BGSAttachParentArray.cpp that collects the keywords whose
// parent group equals the captured group number.
struct lambda_a08bec8d9d8283b63a5fcbeb641e115a {
    uint32_t const* groupNumber;
    BSTArray<BGSKeyword*, BSScrapArrayAllocator>* collected;
    bool* found;

    void operator()(BSTTuple<BGSKeyword*, uint32_t> const& entry) const {
        if (entry.second == *groupNumber) {
            AddUnique(*collected, entry.first);
            *found = true;
        }
    }
};

template <class T, class Allocator>
template <class Functor>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(Functor const& functor)
{
    T* iter = 0;
    if (size)
        iter = static_cast<T*>(allocator.data);
    T* end = 0;
    if (size)
        end = static_cast<T*>(allocator.data) + size;
    while (iter != end) {
        functor(*iter);
        ++iter;
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult BSTArray<BSTTuple<BGSKeyword*, uint32_t>, BSTArrayHeapAllocator>::ForEach<lambda_a08bec8d9d8283b63a5fcbeb641e115a>(lambda_a08bec8d9d8283b63a5fcbeb641e115a const&);
}   // namespace f4m_140047e80

// @f4 0x140047ef0
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_930cf47e2b7d5689840cc2e01d8aceff> >   bgskeyword.h:463
namespace f4m_140047ef0 {
struct Source_140047ef0
{
    void* first;
};

struct Context_140047ef0
{
    void** source;
    void* sink;
};

void* BGSKeyword_GetTypedKeywordByIndex(uint32_t kind, uint32_t value);
uint32_t BGSAttachParentArray_GetParentGroupNumber(void* source, void* item);
void BGSAttachParentArray_SetParentGroupNumber(void* sink, void* item, uint32_t count);

struct Array_140047ef0
{
    uint16_t* data;
    uint32_t size;

    void BGSTypedKeywordValueArray_ForEachKeyword(Context_140047ef0* ctx);
};

void Array_140047ef0::BGSTypedKeywordValueArray_ForEachKeyword(Context_140047ef0* ctx)
{
    for (uint32_t i = 0; i < size; ++i) {
        void* item = BGSKeyword_GetTypedKeywordByIndex(2, data[i]);
        uint32_t count = BGSAttachParentArray_GetParentGroupNumber(*ctx->source, item);
        if (count)
            BGSAttachParentArray_SetParentGroupNumber(ctx->sink, item, count);
    }
}
}   // namespace f4m_140047ef0

// @f4 0x140048140
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:438
namespace f4m_140048140 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140048140

// @f4 0x1400482b0
// BSTScatterTableBase<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1058
namespace f4m_1400482b0 {
struct HashEntry
{
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t& key,
                  void* const& value, bool* inserted);
void BSTScatterTableBase_Rehash(HashTable* table);

inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl(HashTable* table, const uint64_t& key, void* const& value, bool* inserted)
{
    const uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, value, inserted))
    {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1400482b0

// @f4 0x1400484f0
// BGSTypedKeywordValueArray<2>::~BGSTypedKeywordValueArray<2>   bgskeyword.h:377
namespace f4m_1400484f0 {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSTypedKeywordValueArray_dtor(Object* object)
{
    void* link = object->link;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace f4m_1400484f0

// @f4 0x1400487e0
// BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_1400487e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1400487e0

// @f4 0x140048910
// BaseFormComponent::`scalar deleting destructor'
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_140048910 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* BaseFormComponent_scalar_deleting_destructor(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140048910
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x140048aa0
// BGSTypedKeywordValueArray<2>::Clear   bgskeyword.h:383
namespace f4m_140048aa0 {
extern "C" {
    extern int DAT_1438cce00;
    extern char DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

void BGSTypedKeywordValueArray_Clear(void* self)
{
    void* p = *(void**)self;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    *(uint64_t*)self = 0;
    *(uint32_t*)((char*)self + 8) = 0;
}
}   // namespace f4m_140048aa0

// @f4 0x140048b90
// BGSTypedKeywordValueArray<2>::Copy   bgskeyword.h:488
namespace f4m_140048b90 {
// src: PC_PDB_2019 0x140048b90
// Shared/FormComponents/BGSAttachParentArray.cpp

class TESForm;

extern "C"
{
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitState);
    void* MemoryManager_Allocate(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
    void MemoryManager_Deallocate(char* apBuffer, void* apData, bool abUnknown);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

inline void* operator new[](size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, auiSize, 0, false);
}

inline void operator delete[](void* apData)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, apData, false);
}

class BGSTypedKeywordValue
{
public:
    BGSTypedKeywordValue() : uiIndex(0xFFFF) {}

    unsigned short uiIndex; // 0x00
};

class BGSTypedKeywordValueArray
{
public:
    void Copy(BGSTypedKeywordValueArray const& arCopyFrom, TESForm* apOwner);

    BGSTypedKeywordValue* pArray; // 0x00
    unsigned int uiSize;          // 0x08
};

void BGSTypedKeywordValueArray::Copy(BGSTypedKeywordValueArray const& arCopyFrom, TESForm* apOwner)
{
    delete[] pArray;
    pArray = 0;
    uiSize = 0;

    uiSize = arCopyFrom.uiSize;
    pArray = new BGSTypedKeywordValue[uiSize];
    for (unsigned int i = 0; i < uiSize; ++i)
        pArray[i] = arCopyFrom.pArray[i];
}
}   // namespace f4m_140048b90

// @f4 0x140048f80
// BGSTypedKeywordValue<2>::Load   bgskeyword.h:261
namespace f4m_140048f80 {
struct SaveReader;

class BGSKeyword : public TESForm
{
};

void* TESForm_GetFile(SaveReader* reader, int32_t index);
void TESForm_AddCompileIndex(uint32_t* formId, void* mapping);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);
uint16_t BGSKeyword_GetIndexForTypedKeyword(const BGSKeyword* keyword, int32_t category);

void BGSTypedKeywordValue_Load(uint16_t* keywordIndex, uint32_t formId, SaveReader* reader)
{
    BGSKeyword* keyword = reinterpret_cast<BGSKeyword*>(static_cast<uintptr_t>(formId));
    uint32_t adjustedFormId = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(keyword));
    if (formId && reader)
    {
        TESForm_AddCompileIndex(&adjustedFormId, TESForm_GetFile(reader, -1));
        keyword = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(adjustedFormId));
    }
    if (keyword)
        *keywordIndex = BGSKeyword_GetIndexForTypedKeyword(keyword, 2);
}
}   // namespace f4m_140048f80

// @f4 0x140049000
// BGSTypedKeywordValueArray<2>::LoadData   bgskeyword.h:444
namespace f4m_140049000 {
class TESFile;
class MemoryManager;
class TESForm {
public:
  virtual ~TESForm();
  TESFile *GetFile(int aiIndex) const;
  static void AddCompileIndex(unsigned int &aiID, TESFile *apFile);
  static TESForm *GetFormByNumericID(unsigned int aiSearchID);
};
class BGSKeyword : public TESForm {
public:
  enum KeywordType {};
  static unsigned short GetIndexForTypedKeyword(const BGSKeyword *apKeyword, KeywordType aeType);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);

namespace BSStreamer {
class ScrapStreamer {
public:
  char pad00[0x10];
  unsigned char *pCursor;
  template <class T> void Read(T &arValue) {
    for (unsigned int i = 0; i < sizeof(T); ++i)
      reinterpret_cast<unsigned char *>(&arValue)[i] = *pCursor++;
  }
};
}

template <int N> class BGSTypedKeywordValue {
public:
  unsigned short usIndex;
  BGSTypedKeywordValue() : usIndex(0xFFFF) {}
  static void *operator new[](size_t aSize) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), aSize, 0, false);
  }
};

template <int N> class BGSTypedKeywordValueArray {
public:
  BGSTypedKeywordValue<N> *pArray;
  unsigned int uiSize;
  void LoadData(BSStreamer::ScrapStreamer &arStream, TESForm *apOwner);
};

template <class T> __forceinline void ResolveFormID(T *&rpForm, TESForm *apOwner) {
  unsigned int uiID = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(rpForm));
  if (uiID && apOwner) {
    TESForm::AddCompileIndex(uiID, apOwner->GetFile(-1));
    rpForm = dynamic_cast<T *>(TESForm::GetFormByNumericID(uiID));
  }
}
// src: PC_PDB_2019 0x140049000
template <> void BGSTypedKeywordValueArray<2>::LoadData(BSStreamer::ScrapStreamer &arStream, TESForm *apOwner) {
  arStream.Read(uiSize);
  if (uiSize) {
    pArray = new BGSTypedKeywordValue<2>[uiSize];
    for (unsigned int i = 0; i < uiSize; ++i) {
      unsigned int uiid;
      arStream.Read(uiid);
      BGSTypedKeywordValue<2> &rValue = pArray[i];
      BGSKeyword *pKeyword = reinterpret_cast<BGSKeyword *>(static_cast<unsigned __int64>(uiid)); ResolveFormID(pKeyword, apOwner);
      if (pKeyword)
        rValue.usIndex = BGSKeyword::GetIndexForTypedKeyword(pKeyword, static_cast<BGSKeyword::KeywordType>(2));
    }
  }
}
}   // namespace f4m_140049000

// @f4 0x1400495d0
// BSTHashMapBase<BSTHashMapTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<BGSAttachParentArray const *,BSTArray<BSTTuple   bsthashmap.h:238
namespace f4m_1400495d0 {
// Removes a 64-bit key from the owner's scatter table; returns whether it was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Removes the key from the chain of its bucket. The last argument is a one-byte out flag that this callee
    // leaves unset.
    bool BSTScatterTableKernel_ConditionalRemoveAt(Entry* table, uint32_t hash, const uint64_t& key, bool& flag);

    bool Remove(const uint64_t& key)
    {
        uint32_t hash = HashKey(key);
        bool flag;
        return BSTScatterTableKernel_ConditionalRemoveAt(entries, hash, key, flag);
    }

    unsigned char unknown000[0x20];
    Entry* entries;
};

class TableOwner
{
public:
    bool BSTHashMapBase_Remove(const uint64_t& key);

    unsigned char unknown000[8];
    ScatterTable table;
};

bool TableOwner::BSTHashMapBase_Remove(const uint64_t& key)
{
    return table.Remove(key);
}
}   // namespace f4m_1400495d0

// @f4 0x140049620
// BSTScatterTableKernel<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:691
namespace f4m_140049620 {
// BSTScatterTableKernel_Remove: 24 bytes.
// Read it with `python3 f4check.py --disasm 0x140049620` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

void BSTScatterTableKernel_ConditionalRemoveAt(void* object, void* value, void* extra, void* extra2, void* buffer);

struct TempBuffer
{
    void* first;
    void* second;
};

void BSTScatterTableKernel_Remove(void* object, void* value, void* extra, void* extra2)
{
    TempBuffer buffer;
    BSTScatterTableKernel_ConditionalRemoveAt(object, value, extra, extra2, &buffer);
}
}   // namespace f4m_140049620

// @f4 0x140049640
// BSTScatterTableBase<BSTScatterTableTraits<BGSAttachParentArray const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1159
namespace f4m_140049640 {
// Removes a 64-bit key from a scatter table; returns whether it was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Removes the key from the chain of its bucket. The last argument is a one-byte out flag that this callee
    // leaves unset.
    bool BSTScatterTableKernel_ConditionalRemoveAt(Entry* table, uint32_t hash, const uint64_t& key, bool& flag);
    bool BSTScatterTableBase_RemoveImpl(const uint64_t& key);

    unsigned char unknown000[0x20];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_RemoveImpl(const uint64_t& key)
{
    uint32_t hash = HashKey(key);
    bool flag;
    return BSTScatterTableKernel_ConditionalRemoveAt(entries, hash, key, flag);
}
}   // namespace f4m_140049640

// @f4 0x1429a27e0
// `anonymous namespace'::`dynamic initializer for 'AttachParentGroupArrayMap''   bgsattachparentarray.cpp:39
namespace f4m_1429a27f0 {
void destroy_AttachParentGroupArrayMap();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_AttachParentGroupArrayMap()
{
    return atexit_f(destroy_AttachParentGroupArrayMap);
}
}   // namespace f4m_1429a27f0

// @f4 0x142b527a0
// `anonymous namespace'::`dynamic atexit destructor for 'AttachParentGroupArrayMap''
namespace f4m_142b527b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436cdf18;
void BSTScatterTableBase_dtor(void *object);

void destroy_AttachParentGroupArrayMap_2() { BSTScatterTableBase_dtor(&DAT_1436cdf18); }
}   // namespace f4m_142b527b0
