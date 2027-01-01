#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "ENUM_FORM_ID.h"
#include <type_traits>
#include "Setting.h"

// @f4 0x140148160
// TESActorBaseData::~TESActorBaseData   tesactorbasedata.cpp:130
namespace f4m_140148170 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESLevItem;
class BGSVoiceType;
class TESForm;
class TESGlobal;
struct FACTION_RANK;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() {}
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};

struct ACTOR_BASE_DATA
{
    unsigned int uiFlags;
    short sXPValueOffset;
    unsigned short usLevel;
    unsigned short usCalcLevelMin;
    unsigned short usCalcLevelMax;
    short sDispositionBase;
    unsigned short usBaseTemplateUseFlags;
    short sBleedoutOverride;
};

class TESActorBaseData : public BaseFormComponent
{
public:
    virtual ~TESActorBaseData();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    ACTOR_BASE_DATA actorData;
    int iChangeFlags;
    TESLevItem* pDeathItem;
    BGSVoiceType* pVoiceType;
    TESForm* pBaseTemplateForm;
    TESForm** ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    BSTArray<FACTION_RANK> FactionsA;
};

// src: PC_PDB_2019 0x140148170
TESActorBaseData::~TESActorBaseData()
{
    ClearDataComponent();
}
}   // namespace f4m_140148170

// @f4 0x140148270
// TESActorBaseData::CopyComponent   tesactorbasedata.cpp:703
namespace f4m_140148280 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

enum MEM_CONTEXT { kActorBaseDataContext = 0x62 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void ComponentSlot01();
    virtual void ComponentSlot02();
    virtual void ComponentSlot03();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* component);
};

class TESFile;
class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual bool LoadPartial(TESFile* file);
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool copyEditorID, void* formMap);
    virtual bool AddChange(int flags);
};

class TESBoundAnimObject : public TESForm {
    char boundObjectFields[0x60];
};

class TESFaction;
class TESLevItem;
class BGSVoiceType;
class TESActorBase;

struct FACTION_RANK {
    TESFaction* faction;
    signed char rank;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& destination) const;

    void Clear()
    {
        if (this->data)
            this->size = 0;
    }
};

class TESActorBaseData : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* component);

private:
    enum { kActorBaseChange = 2, kTemplateCount = 13 };

    void MarkActorBaseChanged();

    struct ACTOR_BASE_DATA {
        int flags;
        short xpValueOffset;
        short level;
        unsigned short calcLevelMin;
        unsigned short calcLevelMax;
        unsigned short dispositionBase;
        unsigned short templateUseFlags;
        unsigned short bleedoutOverride;
    } actorData;
    unsigned int changeFlags;
    TESLevItem* deathItem;
    BGSVoiceType* voiceType;
    TESForm* baseTemplateForm;
    TESForm** templateForms;
    TESForm* originalBaseTemplateForm;
    TESForm* legendaryTemplate;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> factions;
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {};

inline void TESActorBaseData::MarkActorBaseChanged()
{
    TESActorBase* actor = static_cast<TESActorBase*>(this);
    if (actor)
        actor->AddChange(kActorBaseChange);
}

// src: PC_PDB_2019 0x140148280
void TESActorBaseData::CopyComponent(BaseFormComponent* component)
{
    TESActorBaseData* source = dynamic_cast<TESActorBaseData*>(component);
    if (!source)
        return;

    actorData.flags = source->actorData.flags;
    MarkActorBaseChanged();
    actorData.xpValueOffset = source->actorData.xpValueOffset;
    MarkActorBaseChanged();
    actorData.level = source->actorData.level;
    MarkActorBaseChanged();
    actorData.calcLevelMin = source->actorData.calcLevelMin;
    MarkActorBaseChanged();
    actorData.calcLevelMax = source->actorData.calcLevelMax;
    MarkActorBaseChanged();
    actorData.dispositionBase = source->actorData.dispositionBase;
    MarkActorBaseChanged();

    {
        AutoMemContext context(kActorBaseDataContext);
        factions.Clear();
        etMemContextS = kActorBaseDataContext;
        source->factions.CopyTo(factions);
    }

    deathItem = source->deathItem;
    voiceType = source->voiceType;
    baseTemplateForm = source->baseTemplateForm;
    actorData.templateUseFlags = source->actorData.templateUseFlags;
    if (source->templateForms) {
        if (!templateForms) {
            templateForms = static_cast<TESForm**>(
                MemoryManager::GetSingleton().Allocate(kTemplateCount * sizeof(TESForm*), 0, false));
        }
        for (unsigned int index = 0; index < kTemplateCount; ++index)
            templateForms[index] = source->templateForms[index];
    } else {
        ::operator delete[](templateForms);
        templateForms = 0;
    }
    originalBaseTemplateForm = source->originalBaseTemplateForm;
    legendaryTemplate = source->legendaryTemplate;
    actorData.bleedoutOverride = source->actorData.bleedoutOverride;
}
}   // namespace f4m_140148280

// @f4 0x140149330
// TESActorBaseData::CreateTemplateActorBase   tesactorbasedata.cpp:576
namespace f4m_140149340 {
// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// The memory contexts allocations are filed under. Only the one this function uses is listed; its enumerator name
// is reasoned.
enum MEM_CONTEXT
{
    MEM_CONTEXT_TEMPLATE_ACTOR_BASE = 0x64
};

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
// src: shared symbol map ??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z (the constructor, which the game inlines
// here). Its last three parameters leave no code in this build, so their defaults are reasoned.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool = false, const char* = 0, int = 0) : uiPreviousContext(etMemContextS)
    {
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// A per-thread flag word. Bit 0 is set while a template actor base is being built. What it switches off is not
// known and the published symbols do not name the two accessors, so they are named after the bit. They are written
// in the sense the game uses them: true means the bit is clear.
extern __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;

inline bool IsTemplateBuildFlagClear() { return !(BGSSaveLoadGame_iThreadSpecificFlags & 1); }

inline void SetTemplateBuildFlagClear(bool abClear)
{
    if (!abClear)
        BGSSaveLoadGame_iThreadSpecificFlags |= 1;
    else
        BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
}

class TESDataHandler
{
public:
    static TESForm* CreateFormOfType(ENUM_FORM_ID aeType);
};

class TESActorBase;

// Actor base data (field names from the modding community; layout from the 2019 PC symbols).
struct ACTOR_BASE_DATA
{
    unsigned int   uiActorBaseFlags;    // 0x0
    short          sXPValueOffset;      // 0x4
    short          sLevel;              // 0x6
    short          sCalcLevelMin;       // 0x8
    short          sCalcLevelMax;       // 0xA
    short          sBaseDisposition;    // 0xC
    unsigned short usTemplateUseFlags;  // 0xE: bit 15 marks a base whose template data has been copied in
};

class TESActorBaseData : public BaseFormComponent
{
public:
    // src: shared symbol map ?CopyFromTemplateForms@TESNPC@@UEAAXPEAPEAVTESActorBase@@@Z (the override of this slot)
    virtual void CopyFromTemplateForms(TESActorBase** appTemplateBaseA);   // 0x38

    // src: shared symbol map ?SetCopiedTemplate@TESActorBaseData@@QEAAX_N@Z (inlined in this function)
    void SetCopiedTemplate(bool abCopied)
    {
        if (abCopied)
            actorData.usTemplateUseFlags |= 0x8000;
        else
            actorData.usTemplateUseFlags &= 0x7FFF;
    }

    static TESActorBase* CreateTemplateActorBase(TESActorBase* apOriginalBase, TESActorBase** appTemplateBaseA);

    ACTOR_BASE_DATA actorData;   // 0x08
};

// The bound-object part of an actor base (0x68 bytes with TESForm); not modelled here.
class TESBoundAnimObject : public TESForm
{
public:
    std::aligned_storage<0x48, 8>::type unk020;
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData   // TESActorBaseData at 0x68
{
};

// src: PC_PDB_2019 0x140149340
TESActorBase* TESActorBaseData::CreateTemplateActorBase(TESActorBase* apOriginalBase, TESActorBase** appTemplateBaseA)
{
    AutoMemContext memContext(MEM_CONTEXT_TEMPLATE_ACTOR_BASE);
    const bool bWasClear = IsTemplateBuildFlagClear();
    SetTemplateBuildFlagClear(false);
    TESActorBase* pNewBase = static_cast<TESActorBase*>(
        TESDataHandler::CreateFormOfType(static_cast<ENUM_FORM_ID>(apOriginalBase->cFormType)));
    pNewBase->Copy(apOriginalBase);
    pNewBase->SetCopiedTemplate(false);
    pNewBase->CopyFromTemplateForms(appTemplateBaseA);
    SetTemplateBuildFlagClear(bWasClear);
    return pNewBase;
}
}   // namespace f4m_140149340

// @f4 0x140149ac0
// TESActorBaseData::SetFactionRank   tesactorbasedata.cpp:900
namespace f4m_140149ad0 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

class TESForm;
class TESFile;
template<class K, class V> class BSTHashMap;
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* a_copy);
    virtual void CopyComponent(BaseFormComponent* a_copy, TESForm* a_owner);
};
class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* a_file);
    virtual bool LoadPartial(TESFile* a_file);
    virtual bool LoadEdit(TESFile* a_file);
    virtual TESForm* CreateDuplicateForm(bool a_createEditorID, BSTHashMap<TESForm*, TESForm*>* a_copyMap);
    virtual bool AddChange(uint32_t a_changeFlags);

    char formState[24];
};
class TESBoundAnimObject : public TESForm {
public:
    char boundState[0x48];
};
class TESFaction;
struct FACTION_RANK {
    TESFaction* pFaction;
    char cRank;
    FACTION_RANK(const FACTION_RANK& other) : pFaction(other.pFaction), cRank(other.cRank) {}
    FACTION_RANK(TESFaction* faction, char rank) : pFaction(faction), cRank(rank) {}
};
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator {
        T* current;
        iterator(T* value) : current(value) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
    };
    iterator begin() const { return !size ? 0 : static_cast<T*>(data); }
    iterator end() const { return !size ? 0 : static_cast<T*>(data) + size; }
    void Add(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != unsigned(-1))
            new (static_cast<T*>(data) + index) T(value);
    }
    void RemoveAt(unsigned index) {
        if (size == 1) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};
class TESActorBaseData : public BaseFormComponent {
public:
    char actorFields[0x48];
    BSTArray<FACTION_RANK> FactionsA;
    void SetFactionRank(TESFaction* apFaction, char acRank);
};
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {};

// src: PC_PDB_2019 0x140149ad0
void TESActorBaseData::SetFactionRank(TESFaction* apFaction, char acRank)
{
    MemoryContextScope context(0x62);
    if (!apFaction)
        return;
    unsigned index = 0;
    bool found = false;
    for (FACTION_RANK& entry : FactionsA) {
        found = (entry.pFaction == apFaction);
        if (found) {
            if (acRank == -1)
                FactionsA.RemoveAt(index);
            else
                entry.cRank = acRank;
            break;
        }
        ++index;
    }
    if (!found)
        FactionsA.Add(FACTION_RANK(apFaction, acRank));
    TESActorBase* owner = static_cast<TESActorBase*>(this);
    if (owner)
        owner->AddChange(0x40);
}
}   // namespace f4m_140149ad0

// @f4 0x14014a7b0
// BSTArray<FACTION_RANK,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_58c5dc61cf0d6e774f0f71f82c50982e> >   bstarray.h:614
namespace f4m_14014a7c0 {
struct Elem_14014a7c0 { void* ptr; uint64_t pad; };
struct Ctx_14014a7c0 {
    int operator()(const Elem_14014a7c0& e, bool& remove) const {
        remove = (e.ptr == 0); return 1;
    }
};

struct Array_14014a7c0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_14014a7c0* Data() const { return static_cast<Elem_14014a7c0*>(data); }

    struct Iter {
        Elem_14014a7c0* ptr;
        Iter(Elem_14014a7c0* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx_14014a7c0& ctx, bool fastRemove);
};

// Iterates array entries and removes null pointer elements.
// src: PC_PDB_2019 0x14014a7c0
void Array_14014a7c0::ForEachRemovable(Ctx_14014a7c0& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem_14014a7c0));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_14014a7c0));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace f4m_14014a7c0

// @f4 0x14014b890
// CALCED_OBJECT::`scalar deleting destructor'
namespace f4m_14014b8a0 {
// src: PC_PDB_2019 0x14014b8a0
// Shared/FormComponents/TESActorBaseData.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void BSTArrayBase_dtor(BSTArrayBase* pBase);

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    unsigned int uiCapacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class TESBoundObject;
class TESForm;
class TESGlobal;
class BGSKeyword;

struct ContainerItemExtra
{
    ~ContainerItemExtra();

    // Reasoned from its constructor, Compare and Copy (0x14007e920, 0x14007ea90, 0x14007eac0); names after the Skyrim struct.
    TESForm* pOwner;
    union
    {
        TESGlobal* pGlobal;
        int iRank;
    } Conditional;
    float fHealthPercent;
};

struct INSTANCE_FILTER
{
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};

struct CALCED_OBJECT
{
    TESBoundObject* pObject;
    const char* pOverrideName;
    int iCount;
    ContainerItemExtra ItemExtra;
    INSTANCE_FILTER InstanceFilter;
};

// CALCED_OBJECT::`scalar deleting destructor'
void* CALCED_OBJECT_scalar_deleting_destructor(CALCED_OBJECT* p, unsigned int uiFlags)
{
    p->CALCED_OBJECT::~CALCED_OBJECT();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_14014b8a0

// @f4 0x1429ab580
// `dynamic initializer for 'fAlignMaxKarma''   tesactorbasedata.cpp:98
namespace f4m_1429ab590 {
// src: PC_PDB_2019 0x1429ab590: fAlignMaxKarma. One definition, two functions: its dynamic initializer 0x1429ab590 and its atexit
// destructor 0x142b577d0.
SettingT<GameSettingCollection> fAlignMaxKarma("fAlignMaxKarma", 1000.0f);
}   // namespace f4m_1429ab590

// @f4 0x1429ab5f0
// `dynamic initializer for 'fAlignMinKarma''   tesactorbasedata.cpp:97
namespace f4m_1429ab600 {
// src: PC_PDB_2019 0x1429ab600: fAlignMinKarma. One definition, two functions: its dynamic initializer 0x1429ab600 and its atexit
// destructor 0x142b57810.
SettingT<GameSettingCollection> fAlignMinKarma("fAlignMinKarma", -1000.0f);
}   // namespace f4m_1429ab600

// @f4 0x1429ab6e0
// `dynamic initializer for 'uLegendaryRarity''   tesactorbasedata.cpp:95
namespace f4m_1429ab6f0 {
// src: PC_PDB_2019 0x1429ab6f0: uLegendaryRarity. One definition, two functions: its dynamic initializer 0x1429ab6f0 and its atexit
// destructor 0x142b57850.
SettingT<GameSettingCollection> uLegendaryRarity("uLegendaryRarity", 200u);
}   // namespace f4m_1429ab6f0

// @f4 0x142b577c0
// `dynamic atexit destructor for 'fAlignMaxKarma''
namespace f4m_142b577d0 {
// src: PC_PDB_2019 0x1429ab590: fAlignMaxKarma. One definition, two functions: its dynamic initializer 0x1429ab590 and its atexit
// destructor 0x142b577d0.
SettingT<GameSettingCollection> fAlignMaxKarma("fAlignMaxKarma", 1000.0f);
}   // namespace f4m_142b577d0

// @f4 0x142b57800
// `dynamic atexit destructor for 'fAlignMinKarma''
namespace f4m_142b57810 {
// src: PC_PDB_2019 0x1429ab600: fAlignMinKarma. One definition, two functions: its dynamic initializer 0x1429ab600 and its atexit
// destructor 0x142b57810.
SettingT<GameSettingCollection> fAlignMinKarma("fAlignMinKarma", -1000.0f);
}   // namespace f4m_142b57810

// @f4 0x142b57840
// `dynamic atexit destructor for 'uLegendaryRarity''
namespace f4m_142b57850 {
// src: PC_PDB_2019 0x1429ab6f0: uLegendaryRarity. One definition, two functions: its dynamic initializer 0x1429ab6f0 and its atexit
// destructor 0x142b57850.
SettingT<GameSettingCollection> uLegendaryRarity("uLegendaryRarity", 200u);
}   // namespace f4m_142b57850
