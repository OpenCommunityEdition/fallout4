#include "f4_common.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x140ce50a0
// BGSSaveLoadGlobalData::LoadGlobalData   bgssaveloadglobaldata.cpp:336
namespace f4m_140ce50b0 {
class BGSSaveLoadFile;
class BSStorage;
extern "C" void BSStorage_dtor(BSStorage* storage);  // BSStorage destructor.

class BSStorage {
    const void* storageVtable;
    uint32_t streamBufferSize;
    void* streamBuffer;
    bool ownsStreamBuffer;
public:
    ~BSStorage() { BSStorage_dtor(this); }
};

class LoadStorageWrapper : public BSStorage {
    BGSSaveLoadFile* file;
    uint32_t startPosition;
public:
    LoadStorageWrapper(BGSSaveLoadFile& file);
};

class BSInputEnableManager {
public:
    bool LoadGame(const BSStorage& storage);
};
class GameVM {
public:
    void LoadGame(const BSStorage& storage);
};

extern "C" BSInputEnableManager* DAT_1458d0780;
extern "C" GameVM* DAT_1458d3308;
extern "C" const char DAT_142d37468[];
void SaveGameWarning(const char* format, ...);

class BGSSaveLoadGlobalData {
public:
    static bool LoadGlobalData(uint32_t type, BGSSaveLoadFile* file);
};

// src: PC_PDB_2019 0x140ce50b0
bool BGSSaveLoadGlobalData::LoadGlobalData(uint32_t type, BGSSaveLoadFile* file) {
    LoadStorageWrapper storage(*file);
    bool loaded = false;
    switch (type) {
    case 9:
        loaded = DAT_1458d0780->LoadGame(storage);
        break;
    case 1001:
        DAT_1458d3308->LoadGame(storage);
        loaded = true;
        break;
    default:
        SaveGameWarning(DAT_142d37468, type);
        break;
    }
    return loaded;
}
}   // namespace f4m_140ce50b0

// @f4 0x140ce64d0
// BGSSaveLoadGlobalData::LoadGlobals   bgssaveloadglobaldata.cpp:851
namespace f4m_140ce64e0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, unsigned __int64 aData, unsigned int aSeed);
}

class TESGlobal : public TESForm {
public:
    unsigned char pad20[0x10];
    float fValue;   // 0x30

    bool TestBoolFlag(unsigned int auiBit) const { return ((iFormFlags >> auiBit) & 1) != 0; }
};

struct BSTScatterTableDefaultKVStorage {};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class E>
class BSTScatterTableScrapAllocator {
public:
    BSTScatterTableScrapAllocator() : pHeap(MemoryManager::Instance().GetThreadScrapHeap()), pEntries(0) {}
    ScrapHeap* pHeap;
    E* pEntries;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef A allocator_type;
};

extern unsigned char DAT_143789a30;

template <class T>
class BSTScatterTableKernel {
public:
    typedef typename T::key_type key_type;
    typedef typename T::mapped_type mapped_type;
    typedef typename T::entry_type entry_type;

    struct NoOpPreviousValueFunctor {};

    BSTScatterTableKernel()
    {
        uiCapacity = 0;
        uiFreeCount = 0;
        uiFreeIdx = 0;
        pEOL = reinterpret_cast<entry_type*>(&DAT_143789a30);
    }

    template <class F>
    __declspec(noalias) bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, F& arFunctor);

    unsigned int uiPad;         // 0x0
    unsigned int uiCapacity;    // 0x4
    unsigned int uiFreeCount;   // 0x8
    unsigned int uiFreeIdx;     // 0xc
    entry_type* pEOL;           // 0x10
};


class BGSSaveLoadGlobalData;

template <class T>
class BSTScatterTableBase : public BSTScatterTableKernel<T> {
    friend class BGSSaveLoadGlobalData;
protected:
    BSTScatterTableBase() {}
    __declspec(noalias) ~BSTScatterTableBase();
private:
    __declspec(noalias) void Rehash();
protected:
    typename T::allocator_type kAllocator;   // 0x18
};

struct BSTHashMapHeader_ce64e0 {
    unsigned __int64 uiHeader;
};

template <class K, class V>
class BSTScrapHashMap
    : public BSTHashMapHeader_ce64e0, public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
          BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
};

class BGSLoadGameBuffer {
public:
    bool LoadFormID(unsigned int& arFormID);
    unsigned int LoadVariableSizedValue();
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiCount);
};

class BGSConstructFormsInAllFilesMap {
public:
    void AddForm(TESForm* apForm, unsigned int auiFile);
};

class Calendar {
public:
    void SetRawDaysPassed();
};

struct GlobalFormArray {
    unsigned char pad00[0x170];
    TESGlobal** pData;
    unsigned int uiCapacity;
    unsigned int pad17c;
    unsigned int uiSize;

    TESGlobal** begin()
    {
        if (!uiSize)
            return 0;
        return pData;
    }
    TESGlobal** end()
    {
        if (!uiSize)
            return 0;
        return pData + uiSize;
    }
};

inline unsigned int CalculateHash(TESGlobal* apKey)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(apKey), 0);
    return uiHash;
}

struct FormSystem {
    unsigned char pad00[0x1a8];
    BGSConstructFormsInAllFilesMap kConstructFormsMap;
};

extern GlobalFormArray* DAT_1458cf080;
extern FormSystem* pSaveLoadGame;
extern Calendar* DAT_1458d0ac0;
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

class BGSSaveLoadGlobalData {
protected:
    static void LoadGlobals(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140ce64e0
void BGSSaveLoadGlobalData::LoadGlobals(BGSLoadGameBuffer* apLoadGameBuffer)
{
    typedef BSTScrapHashMap<TESGlobal*, bool> GlobalsMapType;
    typedef GlobalsMapType::entry_type Entry;

    BGSConstructFormsInAllFilesMap* pConstructMap = &pSaveLoadGame->kConstructFormsMap;
    GlobalsMapType GlobalsMap;

    GlobalFormArray* pArray = DAT_1458cf080;
    for (TESGlobal** pIt = pArray->begin(), **pEnd = pArray->end(); pIt != pEnd; ++pIt) {
        TESGlobal* pGlobal = *pIt;
        if (!pGlobal)
            continue;
        TESGlobal* pKey = pGlobal;
        bool bValue = true;
        GlobalsMapType::NoOpPreviousValueFunctor kFunctor;
        unsigned int uiHash = CalculateHash(pGlobal);
        while (!GlobalsMap.SetAt(GlobalsMap.kAllocator.pEntries, uiHash, pKey, bValue, kFunctor))
            GlobalsMap.Rehash();
    }

    Entry* pEntries = GlobalsMap.kAllocator.pEntries;
    Entry* pEOL = GlobalsMap.pEOL;
    unsigned int uiRemoved = GlobalsMap.uiFreeCount;
    unsigned int uiCapacity = GlobalsMap.uiCapacity;
    unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    if (uiCount) {
        for (unsigned int i = 0; i < uiCount; ++i) {
            unsigned int uiFormID = 0;
            apLoadGameBuffer->LoadFormID(uiFormID);
            TESGlobal* pGlobal = dynamic_cast<TESGlobal*>(TESForm_GetFormByNumericID(uiFormID));
            float fValue = 0.0f;
            apLoadGameBuffer->LoadDataEndian(&fValue, 4, 4);
            if (!pGlobal)
                continue;
            if (!pGlobal->TestBoolFlag(6))
                pGlobal->fValue = fValue;
            unsigned int uiHash = CalculateHash(pGlobal);
            if (!pEntries)
                continue;
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (!pEntry->next)
                continue;
            Entry* pPrev = 0;
            Entry* pFound = 0;
            do {
                if (pEntry->key == pGlobal) {
                    pFound = pEntry;
                    break;
                }
                pPrev = pEntry;
                pEntry = pEntry->next;
            } while (pEntry != pEOL);
            if (!pFound)
                continue;
            pEntry = pFound;
            Entry* pNext = pEntry->next;
            if (pNext == pEOL) {
                if (pPrev)
                    pPrev->next = pEOL;
                pEntry->next = 0;
            } else {
                pEntry->next = 0;
                memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                pNext->next = 0;
            }
            ++uiRemoved;
        }
        GlobalsMap.uiFreeCount = uiRemoved;
    }

    Entry* pCur = 0;
    Entry* pLimit = 0;
    if (pEntries) {
        pCur = pEntries;
        pLimit = pEntries + uiCapacity;
        for (bool b = true; b;) {
            if (pCur < pLimit && !pCur->next)
                ++pCur;
            else
                b = false;
        }
    }
    while (pCur != (pEntries ? pEntries + uiCapacity : 0)) {
        TESGlobal* pGlobal = 0;
        if (pCur)
            pGlobal = pCur->key;
        if (!pGlobal->TestBoolFlag(6))
            pConstructMap->AddForm(pGlobal, 0);
        do
            ++pCur;
        while (pCur < pLimit && !pCur->next);
    }
    DAT_1458d0ac0->SetRawDaysPassed();
}
}   // namespace f4m_140ce64e0

// @f4 0x140ce6be0
// BGSSaveLoadGlobalData::RevertEffects   bgssaveloadglobaldata.cpp:1011
namespace f4m_140ce6bf0 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

inline void operator delete(void* p)
{
    MemoryManager::GetSingleton().Deallocate(p, false);
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long IncRefCount() { return _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& ptr);
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class ImageSpaceModifierInstance : public NiRefObject
{
public:
    float fStrength;           // 0x10 (name a guess)
    unsigned int uiUnknown14;  // meaning unknown
    uint64_t uiUnknown18;      // meaning unknown
    unsigned int uiUnknown20;  // meaning unknown
    unsigned int uiFlags;      // 0x24 (name a guess); bit 0 keeps the modifier on revert
};

typedef NiPointer<ImageSpaceModifierInstance> ImageSpaceModifierInstancePtr;

// The game's BSSimpleList<T>::Remove (out-of-line copy 0x1403986c0) and destructor (0x140106170).
template <>
class BSSimpleList<ImageSpaceModifierInstancePtr>
{
public:
    ~BSSimpleList();

    bool IsEmpty() const { return !m_pkNext && !m_item; }

    void Remove(const ImageSpaceModifierInstancePtr& item, void (*pfnCallback)(BSSimpleList*, void*) = 0, void* pData = 0)
    {
        if (!item)
            return;
        if (IsEmpty())
            return;
        BSSimpleList* pCur = this;
        BSSimpleList* pPrev = this;
        while (pCur && pCur->m_item != item)
        {
            pPrev = pCur;
            pCur = pCur->m_pkNext;
        }
        if (!pCur)
            return;
        if (pCur == this)
        {
            BSSimpleList* pNext = m_pkNext;
            if (pNext)
            {
                m_pkNext = pNext->m_pkNext;
                m_item = pNext->m_item;
                pNext->m_pkNext = 0;
                if (pfnCallback)
                    pfnCallback(pNext, pData);
                else
                    delete pNext;
            }
            else
            {
                m_item = 0;
            }
        }
        else
        {
            pPrev->m_pkNext = pCur->m_pkNext;
            pCur->m_pkNext = 0;
            if (pfnCallback)
                pfnCallback(pCur, pData);
            else
                delete pCur;
        }
    }

    ImageSpaceModifierInstancePtr m_item;
    BSSimpleList* m_pkNext;
};

class TESWorldSpace;
class TESObjectCELL;
class Sky;

// Layout from PC_PDB_2019, declared up to listActiveImageSpaceModifiers.
class TES
{
public:
    void* pEventSinkVtblA;              // 0x00 BSTEventSink<StreamOpenedEvent> base
    void* pEventSinkVtblB;              // 0x08 BSTEventSink<PositionPlayerEvent> base
    void* pGridDistantA;
    void* pGridCellA;
    void* pObjRoot;
    void* pLODLandRoot;
    void* pObjLODWaterRoot;
    void* pObjLight;
    void* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* pfnTACCallbackFunc;
    void* pTACCallbackData;
    void* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<ImageSpaceModifierInstancePtr> listActiveImageSpaceModifiers;   // 0xA0
};

extern TES* tes_f;   // TES singleton

class BSParticleSystemManager
{
public:
    void ClearAllParticles();
};

extern BSParticleSystemManager* BSParticleSystemManager_spInstance;   // BSParticleSystemManager singleton

class ScreenSplatter
{
public:
    static void Clear();
};

namespace NVFlex
{
    void Reset();
}

class BGSSaveLoadGlobalData
{
protected:
    static void RevertEffects();
};

// src: PC_PDB_2019 0x140ce6bf0
void BGSSaveLoadGlobalData::RevertEffects()
{
    ScreenSplatter::Clear();
    BSParticleSystemManager_spInstance->ClearAllParticles();
    NVFlex::Reset();

    BSSimpleList<ImageSpaceModifierInstancePtr>* pIter = &tes_f->listActiveImageSpaceModifiers;
    while (pIter)
    {
        ImageSpaceModifierInstance* pModifier = pIter->m_item;
        if (pModifier && !(pModifier->uiFlags & 1))
        {
            ImageSpaceModifierInstancePtr spModifier = pModifier;
            pIter->Remove(spModifier);
        }
        else
        {
            if (pModifier)
                pModifier->fStrength = 0.0f;
            pIter = pIter->m_pkNext;
        }
    }
}
}   // namespace f4m_140ce6bf0
