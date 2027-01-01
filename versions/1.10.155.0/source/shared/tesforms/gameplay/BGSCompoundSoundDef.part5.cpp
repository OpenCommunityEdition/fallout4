#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>
#include <new>
#include "BSFixedString.h"
#include "BSTSmallArrayHeapAllocator_24.h"
#include <stddef.h>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1402ce180
// BGSCompoundSoundDef::Load   bgscompoundsounddef.cpp:218
namespace f4m_1402ce190 {
enum ChunkID
{
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_GNAM = 0x4D414E47,
    CHUNK_SNAM = 0x4D414E53,
};

class TESFile
{
public:
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool TESFile_GetChunkData(void* buffer, uint32_t size);             // reads the current chunk
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

class BGSSoundDescriptorForm;

// src: PC_PDB_2019 (BSTScatterTableEntry<BGSSoundDescriptorForm*, ..., BSTSetKeyValuePolicy>)
struct SoundSetEntry
{
    BGSSoundDescriptorForm* key;    // 00
    SoundSetEntry* next;            // 08
};

// src: PC_PDB_2019 (BSTScatterTableBase of the BSTSet; layout from the code)
struct SoundSetTable
{
    void BSTScatterTableBase_Rehash();                                         // Rehash (grows the table)

    static uint32_t CalcHash(BGSSoundDescriptorForm* apKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)apKey, 0);
        return hash;
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    SoundSetEntry* GetFreeEntry(SoundSetEntry* apEntries)
    {
        SoundSetEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                SoundSetEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            m_freeCount = freeCount - 1;
        }
        return free;
    }

    // BSTScatterTable insert, inlined.  src: reasoned name
    void Insert(BGSSoundDescriptorForm* apKey)
    {
        const uint64_t hash = CalcHash(apKey);
        for (;;) {
            SoundSetEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                SoundSetEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    SoundSetEntry* sentinel = m_sentinel;
                    entry->key = apKey;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                SoundSetEntry* iter = entry;
                do {
                    if (iter->key == apKey)
                        return;
                    iter = iter->next;
                } while (iter != m_sentinel);
                SoundSetEntry* free = GetFreeEntry(entries);
                if (free) {
                    SoundSetEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        SoundSetEntry* next = entry->next;
                        free->key = apKey;
                        free->next = next;
                        entry->next = free;
                    } else {
                        SoundSetEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(SoundSetEntry), entry, sizeof(SoundSetEntry));
                        prev->next = free;
                        entry->next = m_sentinel;
                        entry->key = apKey;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash();
        }
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;            // 04
    uint32_t m_freeCount;           // 08
    uint32_t m_freeIndex;           // 0c
    SoundSetEntry* m_sentinel;      // 10
    uint8_t pad18[0x20 - 0x18];
    SoundSetEntry* m_entries;       // 20
};

// src: PC_PDB_2019 (BSTSet<BGSSoundDescriptorForm*, BSTScatterTableDefaultHashPolicy>)
struct SoundSet
{
    uint8_t pad00[0x08];
    SoundSetTable m_table;          // 08
};

// src: PC_PDB_2019
class BGSSoundDescriptor
{
public:
    virtual ~BGSSoundDescriptor();
    virtual void vf01();
    virtual void vf02();
    virtual void Load(TESFile* apFile);

    uint8_t pad08[0x18 - 0x08];
};

// src: PC_PDB_2019
class BGSCompoundSoundDef : public BGSSoundDescriptor
{
public:
    virtual void Load(TESFile* apFile);

    SoundSet kChildDescriptors;     // 18
};

// src: PC_PDB_2019 (BGSCompoundSoundDef::Load)
void BGSCompoundSoundDef::Load(TESFile* apFile)
{
    ChunkID chunk = apFile->TESFile_GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_DNAM: {
            uint32_t uitemp = 0;
            apFile->TESFile_GetChunkData(&uitemp, sizeof(uitemp));
            BGSSoundDescriptorForm* pDescriptor = (BGSSoundDescriptorForm*)(uintptr_t)uitemp;
            kChildDescriptors.m_table.Insert(pDescriptor);
            break;
        }
        case CHUNK_GNAM:
        case CHUNK_SNAM:
            BGSSoundDescriptor::Load(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->TESFile_GetTESChunk();
    }
}
}   // namespace f4m_1402ce190

// @f4 0x1402ce380
// BGSCompoundSoundDef::GetTypeS   bgscompoundsounddef.cpp:177
namespace f4m_1402ce390 {
extern int DAT_1458e2e30;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BGSCompoundSoundDef_GetTypeS()
{
    if (DAT_1458e2e30 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1458e2e30, "BGSCompoundSoundDef", 0, 0);
    }
    return DAT_1458e2e30;
}
}   // namespace f4m_1402ce390

// @f4 0x1402ce3c0
// BGSCompoundSoundDef::DoGetMaxAudibleDistance   bgscompoundsounddef.cpp:262
namespace f4m_1402ce3d0 {
// Evaluates the compound sound through the sub-object at +0x20.  src: traced
// callee
extern "C" void BSTScatterTableBase_ForEachImpl(void* pObject, float** ppValue);

// The compound sound definition.  src: RTTI (BGSCompoundSoundDef)
struct BGSCompoundSoundDef {
    uint8_t m_pad00[0x20];
};

// Returns the evaluated float value of the definition.  src: RTTI
// (BGSCompoundSoundDef, virtual function slot 8)
//
// The callee writes the value through the pointer pair: the pointer lives in
// the rdx home slot and points at the float in the rcx home slot.
float BGSCompoundSoundDef_DoGetMaxAudibleDistance(BGSCompoundSoundDef* self)
{
    float fValue = 0.0f;
    float* pValue = &fValue;

    BSTScatterTableBase_ForEachImpl((char*)self + 0x20, &pValue);

    return fValue;
}
}   // namespace f4m_1402ce3d0

// @f4 0x1402ce450
// BGSCompoundSoundDef::DoGetType   bgscompoundsounddef.cpp:288
namespace f4m_1402ce460 {
extern int DAT_1458e2e30;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BGSCompoundSoundDef_DoGetType()
{
    if (DAT_1458e2e30 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1458e2e30, "BGSCompoundSoundDef", 0, 0);
    }
    return DAT_1458e2e30;
}
}   // namespace f4m_1402ce460

// @f4 0x1402ce490
// BGSCompoundSoundDef::DoAudibilityTest   bgscompoundsounddef.cpp:296
namespace f4m_1402ce4a0 {
uint64_t BSTScatterTableBase_ForEachImpl_3(uint64_t, uint64_t);

uint32_t BGSCompoundSoundDef_DoAudibilityTest(uint64_t arg1, float arg2)
{
    struct LocalHelperState1 {
        float value1;
        uint8_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    localState1.value1 = arg2;
    localState1.value2 = 0;
    localState2 = reinterpret_cast<uintptr_t>(&localState1);
    BSTScatterTableBase_ForEachImpl_3((arg1 + 0x20), reinterpret_cast<uintptr_t>(&localState2));
    const uint8_t value5 = localState1.value2;
    return static_cast<uint32_t>(value5);
}
}   // namespace f4m_1402ce4a0

// @f4 0x1402ce6a0
// BGSCompoundSoundDef::DoHasChildForm   bgscompoundsounddef.cpp:370
namespace f4m_1402ce6b0 {
struct Request_1402ce6b0 {
    void* name;
    uint32_t value;
    bool found;
};

struct Member_1402ce6b0 { char data[8]; };
void BSTScatterTableBase_ForEachImpl_4(Member_1402ce6b0* member, Request_1402ce6b0** request);

// src: RTTI (BGSCompoundSoundDef, virtual slot 10)
class BGSCompoundSoundDef {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual bool Lookup(void* name, uint32_t value);   // slot 10 placeholder
    char pad[0x20 - 8];
    Member_1402ce6b0 member;   // 0x20
    bool BGSCompoundSoundDef_DoHasChildForm(void* name, uint32_t value);
};

bool BGSCompoundSoundDef::BGSCompoundSoundDef_DoHasChildForm(void* name, uint32_t value)
{
    if (name) {
        Request_1402ce6b0 request;
        request.name = name;
        request.value = value;
        request.found = false;
        Request_1402ce6b0* pointer = &request;
        BSTScatterTableBase_ForEachImpl_4(&member, &pointer);
        return request.found;
    }
    return false;
}
}   // namespace f4m_1402ce6b0

// @f4 0x1402ce6f0
// `anonymous namespace'::ResolveDescriptorFormsFunctor::operator()   bgscompoundsounddef.cpp:48
namespace f4m_1402ce700 {
struct _1402ce700_Form {
    uint8_t pad0[0x10];
    uint32_t flags;
    uint8_t pad14[6];
    uint8_t formType;
};

extern "C" {
void* TESForm_GetFile(void* pForm, int32_t iIdx);
void TESForm_AddCompileIndex(uint32_t* pFormID, void* pFile);
_1402ce700_Form* TESForm_GetFormByNumericID(uint32_t uiFormID);
void TESForm_InitItem(_1402ce700_Form* pForm);
bool BGSSoundDescriptorForm_HasChildForm(_1402ce700_Form* pForm, void* pOwner, uint32_t uiType);
void BSCRC32_GenerateCRC_2(uint32_t* pOutHash, uint64_t ullKey, uint32_t uiSeed);
void BSTScatterTableBase_Rehash(void* pBase);
}

struct _1402ce700_Entry {
    _1402ce700_Form* key;
    _1402ce700_Entry* next;
    __forceinline _1402ce700_Entry(_1402ce700_Form* k, _1402ce700_Entry* n) : key(k), next(n) {}
};

struct _1402ce700_Table {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIdx;
    _1402ce700_Entry* sentinel;
    uint64_t pad20;
    _1402ce700_Entry* entries;

    static __forceinline uint32_t Hash(_1402ce700_Form* k) {
        uint32_t uiHash;
        BSCRC32_GenerateCRC_2(&uiHash, (uint64_t)k, 0);
        return uiHash;
    }

    __forceinline _1402ce700_Entry* GetFreeEntry(_1402ce700_Entry* pEntries) {
        _1402ce700_Entry* pSpare = 0;
        if (freeCount) {
            uint32_t uiMask = capacity - 1;
            do {
                freeIdx = (freeIdx - 1) & uiMask;
                _1402ce700_Entry* pCand = &pEntries[freeIdx];
                if (!pCand->next) {
                    pSpare = pCand;
                }
            } while (!pSpare);
            --freeCount;
        }
        return pSpare;
    }

    __forceinline int SetAtIfNotPresent(_1402ce700_Entry* pEntries, uint32_t uiHash, _1402ce700_Form* k) {
        int result = 0;
        if (pEntries) {
            _1402ce700_Entry* pSlot = &pEntries[(capacity - 1) & uiHash];
            if (!pSlot->next) {
                new (pSlot) _1402ce700_Entry(k, sentinel);
                --freeCount;
                result = 1;
            } else {
                _1402ce700_Entry* pCur = pSlot;
                bool bFound = false;
                do {
                    if (pCur->key == k) {
                        bFound = true;
                        break;
                    }
                    pCur = pCur->next;
                } while (pCur != sentinel);
                if (bFound) {
                    result = -1;
                } else {
                    _1402ce700_Entry* pSpare = GetFreeEntry(pEntries);
                    if (pSpare) {
                        uint32_t uiHomeHash = Hash(pSlot->key);
                        _1402ce700_Entry* pHome = &pEntries[(capacity - 1) & uiHomeHash];
                        if (pSlot == pHome) {
                            new (pSpare) _1402ce700_Entry(k, pSlot->next);
                            pSlot->next = pSpare;
                        } else {
                            _1402ce700_Entry* pPrev = pHome;
                            while (pPrev->next != pSlot) {
                                pPrev = pPrev->next;
                            }
                            memcpy_s(pSpare, sizeof(_1402ce700_Entry), pSlot, sizeof(_1402ce700_Entry));
                            pPrev->next = pSpare;
                            new (pSlot) _1402ce700_Entry(k, sentinel);
                        }
                        result = 1;
                    }
                }
            }
        }
        return result;
    }

    __forceinline void Insert(_1402ce700_Form* k) {
        uint32_t uiHash = Hash(k);
        while (!SetAtIfNotPresent(entries, uiHash, k)) {
            BSTScatterTableBase_Rehash(&pad08);
        }
    }
};

struct _1402ce700_Ctx {
    void* pOwner;
    _1402ce700_Table table;
};

// Resolves a sound descriptor form by ID and inserts it into the scatter set.
// src: PC_PDB_2019 0x1402ce700
uint32_t CollectSoundDescriptor_1402ce700(_1402ce700_Ctx* pCtx, uint64_t uiFormID) {
    uint32_t uiResolvedID = (uint32_t)uiFormID;
    void* pFile = TESForm_GetFile(pCtx->pOwner, -1);
    TESForm_AddCompileIndex(&uiResolvedID, pFile);
    _1402ce700_Form* pForm = TESForm_GetFormByNumericID(uiResolvedID);
    if (pForm && pForm->formType == 0x84) {
        if (!((uint8_t)(pForm->flags >> 3) & 1)) {
            TESForm_InitItem(pForm);
        }
        if (!BGSSoundDescriptorForm_HasChildForm(pForm, pCtx->pOwner, 0x14)) {
            pCtx->table.Insert(pForm);
        }
    }
    return 1;
}
}   // namespace f4m_1402ce700

// @f4 0x1402cedb0
// BSTArray<BSAudioMonitor::Request,BSTSmallArrayHeapAllocator<24> >::CopyTo<BSAudioMonitor::Request,BSTSmallArrayHeapAllocator<24> >   bstarray.inl:166
namespace f4m_1402cedc0 {
class BSAudioMonitor
{
public:
    class Request
    {
    public:
        uint64_t uiValue;
    };
};


template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> > : public BSTSmallArrayHeapAllocator<24>, public BSTArrayBase
{
    typedef BSAudioMonitor::Request T;

public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(ExtendedBuffer + 8) : *reinterpret_cast<T**>(ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1402cedc0
template <>
bool BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> >::CopyTo<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> >(BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> >(&arDestArray), uiCapacity, size, sizeof(T)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1402cedc0

// @f4 0x1402cf090
// BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<`anonymous namespace'::AudibilityTestFunctor>   bstset.h:95
namespace f4m_1402cf0a0 {
void BSTScatterTableBase_ForEachImpl_3(void* self, void** value);

void BSTSetBase_ForEach_2(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_3((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1402cf0a0

// @f4 0x1402cf0b0
// BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<`anonymous namespace'::HasChildFormFunctor>   bstset.h:95
namespace f4m_1402cf0c0 {
void BSTScatterTableBase_ForEachImpl_4(void* self, void** value);

void BSTSetBase_ForEach_3(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_4((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1402cf0c0

// @f4 0x1402cf0d0
// BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<`anonymous namespace'::MaxAudibleDistanceFunctor>   bstset.h:95
namespace f4m_1402cf0e0 {
void BSTScatterTableBase_ForEachImpl(void* self, void** value);

void BSTSetBase_ForEach_4(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1402cf0e0

// @f4 0x1402cf380
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundDescriptorForm *,BGSSoundDescriptorForm *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundDescriptorForm *>,BSTScatterTableHeapAllocator   bstscattertable.h:1520
namespace f4m_1402cf390 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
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

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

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

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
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
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    struct SetForEachShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) { return (*pFunctor)(arKey); }
        F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};


class TESForm
{
public:
    virtual ~TESForm();
    char cFormData[0x18];
};
class BSISoundDescriptor
{
public:
    virtual ~BSISoundDescriptor();
    virtual void FUN_vslot01();
    virtual void FUN_vslot02();
    // src: reasoned name (slot 3)
    virtual bool IsAudible(float afDistance) const;
};
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

namespace
{
    // src: reasoned names (a distance in, the result out)
    struct AudibilityTestFunctor
    {
        BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* const& arpForm)
        {
            bAudible = arpForm && arpForm->IsAudible(fDistance);
            return bAudible ? BSContainer::kStop : BSContainer::kContinue;
        }
        float fDistance;
        bool bAudible;
    };
}

typedef BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm*, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > SoundSet;

// BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<...>::SetForEachShimFunctor<`anonymous namespace'::AudibilityTestFunctor> >;
// the anonymous-namespace functor cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x1402cf390
void BSTScatterTableBase_ForEachImpl_3(const SoundSet::table_type* apTable, SoundSet::SetForEachShimFunctor<AudibilityTestFunctor>& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_1402cf390

// @f4 0x1402cf450
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundDescriptorForm *,BGSSoundDescriptorForm *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundDescriptorForm *>,BSTScatterTableHeapAllocator   bstscattertable.h:1520
namespace f4m_1402cf460 {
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

// A sound descriptor.  src: RTTI
class BGSSoundDescriptorForm : public TESForm {
public:
    // BGSSoundDescriptorForm::HasChildForm  // src: modding community (Buffout 4 PDB)
    bool BGSSoundDescriptorForm_HasChildForm(TESForm* child, uint32_t depth);
};

// A hash table: a set of sound descriptors.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SoundSet {
public:
    struct Entry {
        BGSSoundDescriptorForm* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm*,BSTScatterTableDefaultHashPoli  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_4(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Looks for a form among the sounds and their children.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct HasChildFormFunctor {
    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* sound)
    {
        found = found || sound == child;
        if (!found && sound && depth) {
            found = sound->BGSSoundDescriptorForm_HasChildForm(child, depth - 1);
        }
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    TESForm* child;
    uint32_t depth;
    bool found;
};
}


// BSTSetBase<...>::SetForEachShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachShimFunctor {
    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm*& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void SoundSet::BSTScatterTableBase_ForEachImpl_4<SetForEachShimFunctor<HasChildFormFunctor>>(SetForEachShimFunctor<HasChildFormFunctor>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1402cf460

// @f4 0x1402cf530
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundDescriptorForm *,BGSSoundDescriptorForm *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundDescriptorForm *>,BSTScatterTableHeapAllocator   bstscattertable.h:1520
namespace f4m_1402cf540 {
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

// A sound descriptor.  src: RTTI
class BGSSoundDescriptorForm {
public:
    // BGSSoundDescriptorForm::GetMaxAudibleDistance  // src: modding community (Buffout 4 PDB)
    float BGSSoundDescriptorForm_GetMaxAudibleDistance();
    // BGSSoundDescriptorForm::GetIsLoop  // src: modding community (Buffout 4 PDB)
    bool BGSSoundDescriptorForm_GetIsLoop();
};

// A hash table: a set of sound descriptors.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SoundSet {
public:
    struct Entry {
        BGSSoundDescriptorForm* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm*,BSTScatterTableDefaultHashPoli  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Finds the largest audible distance of the sounds.  src: modding community (Buffout 4 PDB, name)
struct MaxAudibleDistanceFunctor {
    void operator()(BGSSoundDescriptorForm* sound)
    {
        if (sound) {
            float distance = sound->BGSSoundDescriptorForm_GetMaxAudibleDistance();
            maxDistance = maxDistance > distance ? maxDistance : distance;
        }
    }

    float maxDistance;
};
}

// BSTSetBase<...>::SetForEachShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachShimFunctor {
    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm*& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void SoundSet::BSTScatterTableBase_ForEachImpl<SetForEachShimFunctor<MaxAudibleDistanceFunctor>>(SetForEachShimFunctor<MaxAudibleDistanceFunctor>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1402cf540

// @f4 0x1402cfe30
// BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachShimFunctor<`anonymous namespace'::AudibilityTestFunctor>::operator()   bstset.h:136
namespace f4m_1402cfe40 {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1
    };
}

struct BGSSoundDescriptorForm;
struct BSISoundDescriptor;

// The functor first holds the distance threshold, then the last test result.  // src: reasoned
struct AudibilityTestFunctor
{
    float threshold;
    uint8_t bAudible;
};

// DoAudibilityTest is virtual slot 3 of BSISoundDescriptor.  // src: CommonLibF4
struct BSISoundDescriptorVTable
{
    uint8_t pad00[0x18];
    bool (__fastcall* DoAudibilityTest)(BSISoundDescriptor* self, float distance);
};

struct BSISoundDescriptor
{
    BSISoundDescriptorVTable* vtable;
};

struct BGSSoundDescriptorForm
{
    uint8_t pad00[0x20];
    BSISoundDescriptor soundDescriptor;
};

struct SetForEachShim
{
    AudibilityTestFunctor* rFunctor;
};

// src: PC_PDB_2019 0x1402cfe40
BSContainer::ForEachResult BSTSetBase_SetForEachShimFunctor_op_call(SetForEachShim* self,
                                         BGSSoundDescriptorForm* const& akKey,
                                         BGSSoundDescriptorForm* const& formal)
{
    BGSSoundDescriptorForm* form = akKey;
    AudibilityTestFunctor* functor = self->rFunctor;
    (void)formal;
    uint32_t result = 0;
    uint32_t audible = form != nullptr &&
        form->soundDescriptor.vtable->DoAudibilityTest(&form->soundDescriptor, functor->threshold) ? 1 : 0;
    functor->bAudible = (uint8_t)audible;
    result = (functor->bAudible == 0);
    return (BSContainer::ForEachResult)result;
}
}   // namespace f4m_1402cfe40

// @f4 0x1402cfe80
// BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachShimFunctor<`anonymous namespace'::HasChildFormFunctor>::operator()   bstset.h:136
namespace f4m_1402cfe90 {
namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class BGSSoundDescriptor;

class BGSSoundDescriptorForm {
public:
    uint8_t pad00[40];
    BGSSoundDescriptor* pImpl;

    bool HasChildForm(BGSSoundDescriptorForm* apForm, uint32_t auiMaxDepth);
};

extern "C" bool BGSSoundDescriptorForm_HasChildForm(BGSSoundDescriptorForm* self, BGSSoundDescriptorForm* apForm, uint32_t auiMaxDepth);

struct BSTScatterTableDefaultHashPolicy {};
struct BSTScatterTableHeapAllocator {};

template <class Key, class HashPolicy, class Allocator>
struct BSTSetTraits {};

template <class Traits>
class BSTSetBase {
public:
    template <class Functor>
    struct SetForEachShimFunctor {
        Functor* functor;

        BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* const& akKey, BGSSoundDescriptorForm* const&);
    };
};

namespace {
    struct HasChildFormFunctor {
        BGSSoundDescriptorForm* target;
        uint32_t maxDepth;
        bool found;

        BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* akKey) {
            found = found || (akKey == target);
            if (!found && akKey && maxDepth) {
                found = BGSSoundDescriptorForm_HasChildForm(akKey, target, maxDepth - 1);
            }
            return found ? BSContainer::kAbort : BSContainer::kContinue;
        }
    };
}

// src: PC_PDB_2019 0x1402cfe90
template <>
template <>
BSContainer::ForEachResult
BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm*, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> >::
SetForEachShimFunctor<HasChildFormFunctor>::operator()(BGSSoundDescriptorForm* const& akKey, BGSSoundDescriptorForm* const&) {
    return (*functor)(akKey);
}
}   // namespace f4m_1402cfe90

// @f4 0x1402cfee0
// BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachShimFunctor<`anonymous namespace'::MaxAudibleDistanceFunctor>::operator()   bstset.h:136
namespace f4m_1402cfef0 {
extern "C" float BGSSoundDescriptorForm_GetMaxAudibleDistance(void* self);

extern "C" int BSTSetBase_SetForEachShimFunctor_op_call_2(void** self, void** param)
{
    void* value = *param;
    float* out = static_cast<float*>(*self);
    if (value != nullptr) {
        float result = BGSSoundDescriptorForm_GetMaxAudibleDistance(value);
        float current = *out;
        if (!(current > result)) {
            current = result;
        }
        *out = current;
    }
    return 1;
}
}   // namespace f4m_1402cfef0

// @f4 0x1402cff30
// `anonymous namespace'::AudibilityTestFunctor::operator()   bgscompoundsounddef.cpp:100
namespace f4m_1402cff40 {
struct Handler { virtual void Method0(); virtual void Method1(); virtual void Method2(); virtual bool Test(float); };
struct Object { uint64_t a, b, c, d; Handler handler; };
struct State { float value; bool result; };
int AudibilityTestFunctor_op_call(State* state, Object* object)
{
    state->result = object && object->handler.Test(state->value);
    return state->result ? 0 : 1;
}
}   // namespace f4m_1402cff40

// @f4 0x1402cff80
// `anonymous namespace'::HasChildFormFunctor::operator()   bgscompoundsounddef.cpp:152
namespace f4m_1402cff90 {
// src: PC_PDB_2019 0x1402cff90
struct BGSSoundDescriptorForm;

bool BGSSoundDescriptorForm_HasChildForm(const BGSSoundDescriptorForm* apDescriptor, const void* apList, unsigned int auiLast);

struct HasChildFormFunctor {
    const void* pList;
    unsigned int uiCount;
    bool bFound;

    unsigned int HasChildFormFunctor_op_call(const BGSSoundDescriptorForm* apDescriptor);
};

unsigned int HasChildFormFunctor::HasChildFormFunctor_op_call(const BGSSoundDescriptorForm* apDescriptor)
{
    bFound = bFound || apDescriptor == pList;
    if (!bFound && apDescriptor && uiCount)
        bFound = BGSSoundDescriptorForm_HasChildForm(apDescriptor, pList, uiCount - 1);
    return !bFound;
}
}   // namespace f4m_1402cff90

// @f4 0x1402cffe0
// `anonymous namespace'::MaxAudibleDistanceFunctor::operator()   bgscompoundsounddef.cpp:125
namespace f4m_1402cfff0 {
extern "C" float BGSSoundDescriptorForm_GetMaxAudibleDistance(void* self);

extern "C" int MaxAudibleDistanceFunctor_op_call(float* self, void* param)
{
    if (param != nullptr) {
        float value = BGSSoundDescriptorForm_GetMaxAudibleDistance(param);
        float current = *self;
        if (!(current > value)) {
            current = value;
        }
        *self = current;
    }
    return 1;
}
}   // namespace f4m_1402cfff0

// @f4 0x1402d0500
// BSTDerivedCreator<BGSCompoundSoundDef,BGSSoundDescriptor>::Create   bstcreatefactory.h:110
namespace f4m_1402d0510 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class BSISoundDescriptor {
public:
    virtual ~BSISoundDescriptor();
};

class BGSSoundCategory;
class BGSSoundDescriptor : public BSISoundDescriptor {
    BGSSoundCategory* category;
    unsigned flags;
public:
    BGSSoundDescriptor() : category(0), flags(0) {}
};

struct SoundEntry;
extern const unsigned char DAT_1436e0a20;
class SoundTable {
    unsigned __int64 policyStorage;
    unsigned hashPolicy;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    const void* sentinel;
    unsigned __int64 allocatorState;
    SoundEntry* entries;
public:
    SoundTable() : capacity(0), freeCount(0), lastFree(0), sentinel(&DAT_1436e0a20), entries(0) {}
};

class BGSCompoundSoundDef : public BGSSoundDescriptor {
    SoundTable sounds;
public:
    virtual ~BGSCompoundSoundDef();
};

template<class Base>
class IBSTCreator {
public:
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1402d0510
Base* BSTDerivedCreator<Derived, Base>::Create() const
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template BGSSoundDescriptor* BSTDerivedCreator<BGSCompoundSoundDef, BGSSoundDescriptor>::Create() const;
}   // namespace f4m_1402d0510

// @f4 0x1429c0ae0
// `anonymous namespace'::`dynamic initializer for 'registerBGSSoundDescriptorCompound''   bgscompoundsounddef.cpp:24
namespace f4m_1429c0af0 {
extern uint32_t DAT_1458e2e30;
extern void* DAT_1458e2e38;
extern char DAT_142c6ca18;
extern char DAT_142c6ca38;
extern char destroy_registerBGSSoundDescriptorCompound;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void BSCRC32_GenerateCRC(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_3(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt_3(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash_2(Registry* registry);
int atexit_f(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSSoundDescriptorCompound() {
    if (DAT_1458e2e30 == 0) {
        BSCRC32_GenerateCRC(&DAT_1458e2e30, "BGSCompoundSoundDef", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = DAT_1458e2e30;
        DAT_1458e2e38 = &DAT_142c6ca18;
        void* factory = &DAT_1458e2e38;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_3(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt_3(registry, registry->table, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash_2(registry);
        }
    }
    DAT_1458e2e38 = &DAT_142c6ca38;
    return atexit_f(&destroy_registerBGSSoundDescriptorCompound);
}
}   // namespace f4m_1429c0af0

// @f4 0x142b62500
// `anonymous namespace'::`dynamic atexit destructor for 'registerBGSSoundDescriptorCompound''
namespace f4m_142b62510 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c6c318;
extern void* DAT_1458e2e38;

void destroy_registerBGSSoundDescriptorCompound_2()
{
    DAT_1458e2e38 = &DAT_142c6c318;
}
}   // namespace f4m_142b62510
