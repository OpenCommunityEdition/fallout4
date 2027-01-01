#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "TESObjectREFR.h"

// @f4 0x1402f3350
// BGSMod::Attachment::Mod::TryAttach3DRecurse   bgsmod_object.cpp:600
namespace f4m_1402f3360 {
class NiObject;
class NiAVObject;
class NiNode;
class NiCloningProcess;
class TBO_InstanceData;
class BGSMaterialSwap;

namespace BSResource
{
enum ErrorCode
{
    kNone = 0
};
}

namespace BSTextureDB
{
class QueuedHandles;
}

class NiObject : public NiRefObject
{
public:
    void DeleteThis() override;

    NiObject* Clone(NiCloningProcess& arProcess);
};

class NiAVObject : public NiObject
{
};

class NiNode : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        // Q14: local copy keeps the destructor null-check separate from the caller's check
        T* pObject = m_pObject;
        if (pObject != nullptr)
            pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject != nullptr)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject != nullptr)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != nullptr; }

private:
    T* m_pObject;
};

extern const unsigned char DAT_1436d8ca8[];
extern const unsigned char DAT_1436d8cac[];
extern unsigned int NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;

struct BSTScatterTableDefaultKVStorage;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class TKey, class TValue, class TStorage> struct BSTScatterTableEntry;
template <class TEntry> struct BSTScatterTableHeapAllocator;
template <class TKey, class TValue, class TStorage, class THash, class TAlloc, unsigned int uiMinSize>
struct BSTScatterTableTraits;

template <class TTraits>
class BSTScatterTableBase
{
    friend class NiCloningProcess;
protected:
    BSTScatterTableBase(const void* apSentinel)
        : uiCapacity(0)
        , uiFree(0)
        , uiGood(0)
        , pSentinel(apSentinel)
        , pEntries(nullptr)
    {}
    ~BSTScatterTableBase();

public:
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* pAllocatorPad;
    void* pEntries;
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        NiObject*,
        NiObject*,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<NiObject*>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage> >,
        256> > CloneMapTable;

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        NiObject*,
        bool,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<NiObject*>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage> >,
        256> > ProcessMapTable;

class NiCloningProcess
{
public:
    NiCloningProcess()
        : pkCloneMap(DAT_1436d8ca8)
        , pkProcessMap(DAT_1436d8cac)
        , eCopyType(NiObjectNET_ms_eCopyType)
        , cAppendChar(NiObjectNET_ms_cAppendCharacter)
    {}

    void* pCloneMapPrefix;
    CloneMapTable pkCloneMap;
    void* pProcessMapPrefix;
    ProcessMapTable pkProcessMap;
    uint32_t eCopyType;
    uint8_t cAppendChar;
    NiPoint3 Scale;
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString cFullName;
};

class TESDescription : public BaseFormComponent
{
public:
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    uint32_t unk10;
    uint32_t unk14;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    virtual const char* GetModel() const;

    static void SwapMaterials(
        NiAVObject* apObject,
        const BGSModelMaterialSwap* apModelMaterialSwap,
        const BGSMaterialSwap* apMaterialSwap,
        const TBO_InstanceData* apInstanceData,
        BSTextureDB::QueuedHandles* apQueuedHandles);

    BSFixedString cModel;
};

TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* apObject);
float TESObjectREFR_GetScale(const TESObjectREFR* apReference);

namespace BSModelDB
{
namespace DBTraits
{
struct ArgsType
{
    ArgsType()
        : uiLODFadeMult(0)
        , bBit0(true)
        , bBit1(false)
        , bBit2(true)
        , bBit3(true)
        , bBit4(false)
        , bBit5(true)
    {}

    uint64_t uiLODFadeMult;
    uint8_t bBit0 : 1;
    uint8_t bBit1 : 1;
    uint8_t bBit2 : 1;
    uint8_t bBit3 : 1;
    uint8_t bBit4 : 1;
    uint8_t bBit5 : 1;
};
}

BSResource::ErrorCode Demand(const char* apName, NiPointer<NiNode>& arOut, const DBTraits::ArgsType& arArgs);
}

namespace BSConnectPoint
{
struct ConnectData
{
    NiNode* pParent;
    NiNode* pChild;
    const char* pSuffix;
    unsigned int uiSourceFormID;
    bool bRec;
};

bool Connect(const ConnectData& arData);
}

namespace BGSMod
{
namespace Attachment
{
class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap
{
public:
    bool TryAttach3DRecurse(NiNode* apRoot, const char* apSuffix, const TBO_InstanceData* apBaseInstanceData) const;
};
}
}

// src: PC_PDB_2019 0x1402f3360
bool BGSMod::Attachment::Mod::TryAttach3DRecurse(NiNode* apRoot, const char* apSuffix, const TBO_InstanceData* apBaseInstanceData) const
{
    bool bResult = false;
    if (apRoot)
    {
        BSModelDB::DBTraits::ArgsType args;
        NiPointer<NiNode> spobject;

        if (cModel.QLength() != 0)
        {
            if (BSModelDB::Demand(GetModel(), spobject, args) == BSResource::kNone)
            {
                TESObjectREFR* pRef = TESObjectREFR_FindReferenceFor3D(apRoot);
                float fScale = pRef != nullptr ? TESObjectREFR_GetScale(pRef) : 1.0f;

                NiCloningProcess cloneData;
                cloneData.Scale.x = cloneData.Scale.y = cloneData.Scale.z = fScale;

                spobject = static_cast<NiNode*>(spobject->Clone(cloneData));
            }
        }

        if (spobject)
        {
            BGSModelMaterialSwap::SwapMaterials(spobject.get(), this, nullptr, apBaseInstanceData, nullptr);

            BSConnectPoint::ConnectData cdata;
            cdata.pParent = apRoot;
            cdata.pChild = spobject.get();
            cdata.pSuffix = apSuffix;
            cdata.uiSourceFormID = iFormID;
            cdata.bRec = true;

            if (BSConnectPoint::Connect(cdata))
                bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1402f3360

// @f4 0x1402f6bb0
// BGSTypedKeywordValueArray<4>::LoadData   bgskeyword.h:422
namespace f4m_1402f6bc0 {
class TESFile {
public:
    uint8_t unk00[0x2b8];
    uint32_t uiChunkSize;
    bool GetChunkData(void* apBuffer, uint32_t auiMaxSize);
};

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSKeyword : public TESForm {
public:
    enum KeywordType { kType0 = 0, kTypeN = 4 };
    static uint16_t GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class MemoryManager {
public:
    struct AutoScrapBuffer {
        void* pBuffer;
        AutoScrapBuffer(size_t auiSize, size_t auiAlign);
        ~AutoScrapBuffer();
    };
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
    friend struct TypedKeywordValue;
public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAlign);
};

extern "C" char DAT_1438cc980[1];
extern "C" uint32_t DAT_1438cce00;

struct TypedKeywordValue {
    uint16_t usKeywordIndex;
    __forceinline TypedKeywordValue() : usKeywordIndex(0xFFFF) {}
    void* operator new[](size_t auiSize) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0, false);
    }
};

static __forceinline BGSKeyword* ResolveKeyword(uint32_t auiFormID, TESForm* apForm) {
    if (auiFormID && apForm) {
        TESForm::AddCompileIndex(auiFormID, apForm->GetFile(-1));
        return dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(auiFormID));
    }
    return reinterpret_cast<BGSKeyword*>(static_cast<uintptr_t>(auiFormID));
}

template <int N>
class BGSTypedKeywordValueArray {
public:
    TypedKeywordValue* pArray;
    uint32_t uiSize;

    void LoadData(TESFile* apFile, TESForm* apForm);
};

// src: PC_PDB_2019 0x1402f6bc0
template <>
void BGSTypedKeywordValueArray<4>::LoadData(TESFile* apFile, TESForm* apForm) {
    uiSize = apFile->uiChunkSize >> 2;
    if (uiSize) {
        pArray = new TypedKeywordValue[uiSize];
        MemoryManager::AutoScrapBuffer kBuf(static_cast<size_t>(uiSize) * 4, 8);
        uint32_t* pIDs = static_cast<uint32_t*>(kBuf.pBuffer);
        apFile->GetChunkData(pIDs, uiSize * 4);
        for (uint32_t i = 0; i < uiSize; ++i) {
            TypedKeywordValue* pDst = &pArray[i];
            BGSKeyword* pKw = ResolveKeyword(pIDs[i], apForm);
            if (pKw) {
                pDst->usKeywordIndex = BGSKeyword::GetIndexForTypedKeyword(pKw, static_cast<BGSKeyword::KeywordType>(4));
            }
        }
    }
}
}   // namespace f4m_1402f6bc0

// @f4 0x1402f6d50
// BGSTypedKeywordValueArray<5>::LoadData   bgskeyword.h:422
namespace f4m_1402f6d60 {
class TESFile {
public:
    uint8_t unk00[0x2b8];
    uint32_t uiChunkSize;
    bool GetChunkData(void* apBuffer, uint32_t auiMaxSize);
};

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSKeyword : public TESForm {
public:
    enum KeywordType { kType0 = 0, kTypeN = 5 };
    static uint16_t GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class MemoryManager {
public:
    struct AutoScrapBuffer {
        void* pBuffer;
        AutoScrapBuffer(size_t auiSize, size_t auiAlign);
        ~AutoScrapBuffer();
    };
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
    friend struct TypedKeywordValue;
public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAlign);
};

extern "C" char DAT_1438cc980[1];
extern "C" uint32_t DAT_1438cce00;

struct TypedKeywordValue {
    uint16_t usKeywordIndex;
    __forceinline TypedKeywordValue() : usKeywordIndex(0xFFFF) {}
    void* operator new[](size_t auiSize) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0, false);
    }
};

static __forceinline BGSKeyword* ResolveKeyword(uint32_t auiFormID, TESForm* apForm) {
    if (auiFormID && apForm) {
        TESForm::AddCompileIndex(auiFormID, apForm->GetFile(-1));
        return dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(auiFormID));
    }
    return reinterpret_cast<BGSKeyword*>(static_cast<uintptr_t>(auiFormID));
}

template <int N>
class BGSTypedKeywordValueArray {
public:
    TypedKeywordValue* pArray;
    uint32_t uiSize;

    void LoadData(TESFile* apFile, TESForm* apForm);
};

// src: PC_PDB_2019 0x1402f6d60
template <>
void BGSTypedKeywordValueArray<5>::LoadData(TESFile* apFile, TESForm* apForm) {
    uiSize = apFile->uiChunkSize >> 2;
    if (uiSize) {
        pArray = new TypedKeywordValue[uiSize];
        MemoryManager::AutoScrapBuffer kBuf(static_cast<size_t>(uiSize) * 4, 8);
        uint32_t* pIDs = static_cast<uint32_t*>(kBuf.pBuffer);
        apFile->GetChunkData(pIDs, uiSize * 4);
        for (uint32_t i = 0; i < uiSize; ++i) {
            TypedKeywordValue* pDst = &pArray[i];
            BGSKeyword* pKw = ResolveKeyword(pIDs[i], apForm);
            if (pKw) {
                pDst->usKeywordIndex = BGSKeyword::GetIndexForTypedKeyword(pKw, static_cast<BGSKeyword::KeywordType>(5));
            }
        }
    }
}
}   // namespace f4m_1402f6d60
