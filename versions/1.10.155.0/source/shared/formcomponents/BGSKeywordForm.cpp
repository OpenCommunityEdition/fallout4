#include "f4_common.h"
#include "TESObjectREFR.h"
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <stdint.h>
#include "TESForm.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x140140ed0
// IKeywordFormBase::~IKeywordFormBase   bgskeywordform.cpp:519
namespace f4m_140140ee0 {
// Object whose vtable is installed here (src: RTTI IKeywordFormBase).
struct IKeywordFormBase {
    const void* const* vtable;
};

// vtable of IKeywordFormBase (src: RTTI .?AVIKeywordFormBase@@)
extern const void* const DAT_142c58250[];

// src: RTTI (constructor of IKeywordFormBase with nothing to do but install its vtable)
void ConstructIKeywordFormBase(IKeywordFormBase* object)
{
    object->vtable = DAT_142c58250;
}
}   // namespace f4m_140140ee0

// @f4 0x140140ef0
// BGSKeywordForm::BGSKeywordForm   bgskeywordform.cpp:46
namespace f4m_140140f00 {
struct Object
{
	void** pVtable;
	void** pVtable8;
	unsigned __int64 u10;
	unsigned int u18;
};
extern void* DAT_142c58278[];
extern void* DAT_142c582c0[];

Object* BGSKeywordForm_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142c58278;
	apThis->pVtable8 = DAT_142c582c0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140140f00

// @f4 0x140140f20
// BGSKeywordForm::~BGSKeywordForm   bgskeywordform.cpp:51
namespace f4m_140140f30 {
struct Object;

struct Object
{
	void** pVtable;
	void** pVtable8;
	unsigned __int64 u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c58278[];
extern void* DAT_142c582c0[];
extern void* DAT_142c58250[];
extern void* DAT_142c4bf38[];
void MemoryManager_UpdateInitState(void*, void*);

void BGSKeywordForm_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u10;
	apThis->pVtable = DAT_142c58278;
	apThis->pVtable8 = DAT_142c582c0;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	apThis->pVtable8 = DAT_142c58250;
	apThis->pVtable = DAT_142c4bf38;
}
}   // namespace f4m_140140f30

// @f4 0x140140fa0
// BGSKeywordForm::InitializeDataComponent   bgskeywordform.cpp:59
namespace f4m_140140fb0 {
// Does nothing (an empty override or callback).
void BGSKeywordForm_InitializeDataComponent()
{
}
}   // namespace f4m_140140fb0

// @f4 0x140140fb0
// BGSKeywordForm::ClearDataComponent   bgskeywordform.cpp:64
namespace f4m_140140fc0 {
class BGSKeyword;

// src: PC_PDB_2019 0x140140fc0
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual void ClearDataComponent() override;
    void ClearAllKeywords();

    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

// src: PC_PDB_2019 0x140140fc0
void BGSKeywordForm::ClearDataComponent()
{
    ClearAllKeywords();
}
}   // namespace f4m_140140fc0

// @f4 0x140140fc0
// BGSKeywordForm::CopyComponent   bgskeywordform.cpp:71
namespace f4m_140140fd0 {
// src: PC_PDB_2019 0x140140fd0
// Shared/FormComponents/BGSKeywordForm.cpp

class BGSKeyword;

class BaseFormComponent
{
public:
    virtual void v00();
    virtual void v02();
    virtual void v04();
    virtual void v06();
    virtual void v08();
};

class IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const void* apInstanceData) const = 0;
    virtual void AddKeyword(BGSKeyword* apKeyword) = 0;
    virtual void RemoveKeyword(BGSKeyword* apKeyword) = 0;
    virtual void RemoveAllKeywords() = 0;
    virtual void CollectAllKeywords(void* apKeywords, const void* apInstanceData) const = 0;
    virtual const BGSKeyword* GetKeywordAt(unsigned int auiIndex) const = 0;
    virtual unsigned int GetKeywordCount() const = 0;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);

    void ClearAllKeywords();

    BGSKeyword** pKeywordsA;    // 0x10
    unsigned int uiNumKeywords; // 0x18
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t DAT_1438cce00;
    extern char DAT_1438cc980[];
}

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

void BGSKeywordForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    BGSKeywordForm* pCopy = dynamic_cast<BGSKeywordForm*>(apCopyFC);
    if (!pCopy)
        return;

    ClearAllKeywords();

    uiNumKeywords = pCopy->uiNumKeywords;
    if (uiNumKeywords == 0)
        return;

    pKeywordsA = new BGSKeyword*[uiNumKeywords];

    for (unsigned int i = 0; i < uiNumKeywords; ++i)
        pKeywordsA[i] = pCopy->pKeywordsA[i];
}
}   // namespace f4m_140140fd0

// @f4 0x1401412c0
// BGSKeywordForm::InitComponent   bgskeywordform.cpp:174
namespace f4m_1401412d0 {
// Does nothing (an empty override or callback).
void BGSKeywordForm_InitComponent()
{
}
}   // namespace f4m_1401412d0

// @f4 0x1401412d0
// BGSKeywordForm::GetInstanceKeywordData   bgskeywordform.cpp:215
namespace f4m_1401412e0 {
inline void *QueryOptionalObject(void *object) {
  if (object) {
    typedef void *(*Query)(void *);
    return reinterpret_cast<Query>((*static_cast<void ***>(object))[1])(object);
  }
  return 0;
}

// src: reasoned optional virtual result with a caller-provided fallback.
void *QueryObjectOrFallback(void *fallback, void *object) {
  void *value = QueryOptionalObject(object);
  return value ? value : fallback;
}
}   // namespace f4m_1401412e0

// @f4 0x140141310
// BGSKeywordForm::HasKeyword   bgskeywordform.cpp:225
namespace f4m_140141320 {
class BGSKeyword;
class BGSKeywordForm;

class IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const class TBO_InstanceData* apData) const = 0;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    virtual BGSKeywordForm* GetKeywordData() const;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual BGSKeyword* GetDefaultKeyword() const;

    bool HasKeywordInArray(const BGSKeyword* apKeyword) const
    {
        bool bFound = false;
        for (uint32_t i = 0; i < uiNumKeywords && !bFound; ++i)
            bFound = pKeywordsA[i] == apKeyword;
        return bFound;
    }

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

// src: PC_PDB_2019 0x140141320
bool BGSKeywordForm::HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const
{
    const BGSKeywordForm* pForm;
    if (apData)
    {
        const BGSKeywordForm* pDataForm = apData->GetKeywordData();
        const BGSKeywordForm* pSelf = this;
        pForm = pDataForm ? pDataForm : pSelf;
    }
    else
        pForm = this;
    const BGSKeyword* pDefault = pForm->GetDefaultKeyword();
    return apKeyword && ((pDefault && pDefault == apKeyword) || pForm->HasKeywordInArray(apKeyword));
}
}   // namespace f4m_140141320

// @f4 0x1401413b0
// BGSKeywordForm::CollectAllKeywords   bgskeywordform.cpp:238
namespace f4m_1401413c0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class BGSKeyword;
class BGSKeywordForm;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1401413c0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x1401413c0 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        Unknown1401413c0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
    }
};

// The data of an instance of a template object.  src: PC_PDB_2019 0x1401413c0 (parameter type)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    virtual BGSKeywordForm* Unknown08() const;
};

// src: PC_PDB_2019 BaseFormComponent
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const = 0;
};

// src: PC_PDB_2019 BGSKeywordForm
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual BGSKeyword* Unknown38() const;

    void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const;

    const BGSKeywordForm* GetDataKeywordForm(const TBO_InstanceData* apData) const
    {
        const BGSKeywordForm* pDataForm = apData->Unknown08();
        return pDataForm ? pDataForm : this;
    }

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

// src: PC_PDB_2019 0x1401413c0
void BGSKeywordForm::CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const
{
    const BGSKeywordForm* pForm = apData ? GetDataKeywordForm(apData) : this;
    const BGSKeyword* pDefault = pForm->Unknown38();
    if (pDefault) {
        arOutKeywordA.Add(pDefault);
    }
    for (uint32_t i = 0; i < uiNumKeywords; ++i) {
        const BGSKeyword* pKeyword = pKeywordsA[i];
        arOutKeywordA.Add(pKeyword);
    }
}
}   // namespace f4m_1401413c0

// @f4 0x1401414c0
// BGSKeywordForm::GetFormAsKeywordForm   bgskeywordform.cpp:306
namespace f4m_1401414d0 {
class BGSKeyword;

// src: PC_PDB_2019 0x1401414d0
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* apForm);

    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

// src: PC_PDB_2019 0x1401414d0
BGSKeywordForm* BGSKeywordForm::GetFormAsKeywordForm(TESForm* apForm)
{
    return const_cast<BGSKeywordForm*>(GetFormAsKeywordFormConst(apForm));
}
}   // namespace f4m_1401414d0

// @f4 0x1401414d0
// BGSKeywordForm::GetFormAsKeywordFormConst   bgskeywordform.cpp:315
namespace f4m_1401414e0 {
struct BGSKeywordForm_1414e0 {
    uint8_t unk00[0x18];
};

struct TESForm_1414e0 {
    uint8_t unk00[0x1A];
    uint8_t formType;

    // src: PC_PDB_2019 0x1401414e0
    static const BGSKeywordForm_1414e0* GetFormAsKeywordFormConst(const TESForm_1414e0* form);
};

const BGSKeywordForm_1414e0* TESForm_1414e0::GetFormAsKeywordFormConst(const TESForm_1414e0* form) {
    const BGSKeywordForm_1414e0* ret = 0;
    if (form) {
        switch (form->formType) {
        case 0x15:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x40);
            break;
        case 0x2D:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x158);
            break;
        case 0x11:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x21:
        case 0x30:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x78);
            break;
        case 0x1D:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x208);
            break;
        case 0x2B:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x150);
            break;
        case 0x6B:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x30);
            break;
        case 0x1B:
        case 0x1C:
        case 0x20:
        case 0x29:
        case 0x2A:
        case 0x37:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0xD0);
            break;
        case 0x22:
        case 0x23:
        case 0x2F:
        case 0x36:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x128);
            break;
        case 0x2C:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x130);
            break;
        case 0x1E:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x140);
            break;
        case 0x1F:
        case 0x26:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0xF8);
            break;
        case 0x31:
        case 0x81:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x68);
            break;
        default:
            break;
        }
    }
    return ret;
}
}   // namespace f4m_1401414e0

// @f4 0x140141630
// BGSKeywordForm::ClearAllKeywords   bgskeywordform.cpp:293
namespace f4m_140141640 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140141640
{
    explicit ScopedMemoryContext_140141640(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140141640() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* block, bool aligned) throw();
};

struct Buffer_140141640
{
    char pad00[0x10];
    void* data;                 // 0x10
    uint32_t count;             // 0x18

    void BGSKeywordForm_ClearAllKeywords();
};

void Buffer_140141640::BGSKeywordForm_ClearAllKeywords()
{
    ScopedMemoryContext_140141640 scope(0x62);
    void* block = data;
    if (block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
        data = 0;
    }
    count = 0;
}
}   // namespace f4m_140141640

// @f4 0x1401416d0
// BGSKeywordForm::AddKeyword   bgskeywordform.cpp:254
namespace f4m_1401416e0 {
// src: PC_PDB_2019 0x1401416e0
// Shared/FormComponents/BGSKeywordForm.cpp

class BGSKeyword;

class BaseFormComponent
{
public:
    void* pVftable; // 0x00
};

class IKeywordFormBase
{
public:
    void* pVftable; // 0x08
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    void AddKeyword(BGSKeyword* apKeyword);

    BGSKeyword** pKeywordsA;    // 0x10
    unsigned int uiNumKeywords; // 0x18
};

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

class MemoryContext
{
public:
    MemoryContext(unsigned int auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~MemoryContext() { etMemContextS = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

void BGSKeywordForm::AddKeyword(BGSKeyword* apKeyword)
{
    MemoryContext context(98);

    if (!apKeyword)
        return;

    bool bFound = false;
    for (unsigned int i = 0; i < uiNumKeywords && !bFound; ++i)
        bFound = pKeywordsA[i] == apKeyword;

    if (bFound)
        return;

    BGSKeyword** pNewKeywords = new BGSKeyword*[uiNumKeywords + 1];
    for (unsigned int i = 0; i < uiNumKeywords; ++i)
        pNewKeywords[i] = pKeywordsA[i];
    pNewKeywords[uiNumKeywords] = apKeyword;

    delete[] pKeywordsA;
    ++uiNumKeywords;
    pKeywordsA = pNewKeywords;
}
}   // namespace f4m_1401416e0

// @f4 0x140141830
// BGSKeywordForm::RemoveKeyword   bgskeywordform.cpp:277
namespace f4m_140141840 {
extern "C" uint32_t KeywordIndex_f(void* self, void* item);

struct Container_140141840 {
    uint64_t unk00;
    uint64_t unk08;
    void** data;
    uint32_t size;
    uint32_t pad1c;
};

extern "C" void BGSKeywordForm_RemoveKeyword(Container_140141840* self, void* item)
{
    if (item == nullptr) {
        return;
    }
    uint32_t index = KeywordIndex_f(self, item);
    if (index != 0xFFFFFFFF) {
        uint32_t count = self->size;
        void** data = self->data;
        void* last = data[count - 1];
        data[index] = last;
        --self->size;
    }
}
}   // namespace f4m_140141840

// @f4 0x140141870
// BGSKeywordForm::ModKeywords   bgskeywordform.cpp:461
namespace f4m_140141880 {
struct BGSKeyword; // src: PDB 1.10.155
struct TESBoundObject; // src: PDB 1.10.155

struct BaseFormComponent // src: PDB 1.10.155
{
  void *vtable;
};

struct IKeywordFormBase // src: PDB 1.10.155
{
  void *vtable;
};

struct TESForm : BaseFormComponent // src: PDB 1.10.155
{
  void *sourceFiles; // 0x08
  unsigned int iFormFlags; // 0x10
  unsigned int iFormID; // 0x14
  unsigned short sInGameFormFlags; // 0x18
  unsigned char cFormType; // 0x1a
};

struct BGSKeywordForm : BaseFormComponent, IKeywordFormBase // src: PDB 1.10.155
{
  BGSKeyword **pKeywordsA; // 0x10
  unsigned int uiNumKeywords; // 0x18
};

struct BGSKeyword : TESForm // src: PDB 1.10.155
{
};

struct KeywordContainer // src: reasoned
{
  unsigned char pad[0x78];
  BGSKeywordForm keywordForm; // 0x78
};

struct TESBoundObject : TESForm // src: PDB 1.10.155
{
  unsigned char pad[0x198];
  KeywordContainer *keywordData; // 0x1b8
};

struct TBO_InstanceData // src: PDB 1.10.155
{
  void *vtable;
};

union ModData // src: PDB 1.10.155
{
  BGSKeyword *pform;
  unsigned __int64 raw;
};

struct BGSModPropertyMod // src: PDB 1.10.155 (BGSMod::Property::Mod)
{
  ModData Data; // 0x00
  unsigned int uiTarget : 11; // 0x08
  unsigned int eOp : 2;
  unsigned int eType : 3;
  short sStep; // 0x0c
};

typedef BGSKeywordForm *(*GetKeywordDataFn)(TBO_InstanceData *, const BGSModPropertyMod *, const TESBoundObject *, __int64);
typedef BGSKeywordForm *(*GetKeywordData1Fn)(TBO_InstanceData *);
typedef void (*InstanceFn)(TBO_InstanceData *);
typedef void (*CopyComponentFn)(BGSKeywordForm *, BaseFormComponent *);
typedef BGSKeyword *(*GetDefaultKeywordFn)(BGSKeywordForm *);

TESForm *BGSKeywordForm_GetFormAsKeywordFormConst(const TESBoundObject *apObj);
void BGSKeywordForm_ClearAllKeywords(BGSKeywordForm *form);
void BGSKeywordForm_AddKeyword(BGSKeywordForm *form, BGSKeyword *keyword);
void BGSKeywordForm_RemoveKeyword(BGSKeywordForm *form, BGSKeyword *keyword);

// Adds or removes a keyword on the form's instance data. // src: PDB 1.10.155 (BGSKeywordForm::ModKeywords)
void BGSKeywordForm_ModKeywords(TBO_InstanceData *arData, const BGSModPropertyMod *arMod, const TESBoundObject *apObj, __int64 acRank)
{
  BGSKeyword *pform = arMod->Data.pform;
  if (pform == nullptr || pform->cFormType != 4)
    return;

  void **getVtable = *(void ***)arData;
  BGSKeywordForm *keywords = ((GetKeywordDataFn)getVtable[1])(arData, arMod, apObj, acRank);
  if (keywords == nullptr)
  {
    if (arMod->eOp == 1)
      return;
    void **createVtable = *(void ***)arData;
    ((InstanceFn)createVtable[3])(arData);
    void **getVtable2 = *(void ***)arData;
    keywords = ((GetKeywordData1Fn)getVtable2[1])(arData);

    TESForm *source = BGSKeywordForm_GetFormAsKeywordFormConst(apObj);
    if (source != nullptr)
    {
      void **formVtable = *(void ***)keywords;
      ((CopyComponentFn)formVtable[6])(keywords, source);
      if (apObj->cFormType == 45)
      {
        KeywordContainer *container = apObj->keywordData;
        if (container != nullptr)
        {
          for (unsigned int i = 0; i < container->keywordForm.uiNumKeywords; ++i)
          {
            BGSKeyword *keyword = container->keywordForm.pKeywordsA[i];
            if (keyword != nullptr)
              BGSKeywordForm_AddKeyword(keywords, keyword);
          }
          BGSKeywordForm *keywordForm = &container->keywordForm;
          void **keywordVtable = *(void ***)keywordForm;
          BGSKeyword *defaultKeyword = ((GetDefaultKeywordFn)keywordVtable[7])(keywordForm);
          if (defaultKeyword != nullptr)
            BGSKeywordForm_AddKeyword(keywords, defaultKeyword);
        }
      }
    }
  }

  if (keywords == nullptr)
    return;

  int op = static_cast<int>(arMod->eOp);
  switch (op)
  {
  case 0:
    BGSKeywordForm_ClearAllKeywords(keywords);
    // fall through
  case 2:
    BGSKeywordForm_AddKeyword(keywords, pform);
    break;
  case 1:
    BGSKeywordForm_RemoveKeyword(keywords, pform);
    break;
  }

  if (keywords->uiNumKeywords == 0)
  {
    void **deleteVtable = *(void ***)arData;
    ((InstanceFn)deleteVtable[2])(arData);
  }
}
}   // namespace f4m_140141880

// @f4 0x1401419e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401419f0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401419f0

// @f4 0x140141a30
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140141a40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140141a40

// @f4 0x140141a90
// <lambda_2134234a12a140da8f3ede0489c2df55>::operator()   bgskeywordform.cpp:483
namespace f4m_140141aa0 {
void BGSKeywordForm_AddKeyword(void* target, void* source);

int lambda_2134234a_op_call(void*** handle, void* source)
{
    if (source != 0)
        BGSKeywordForm_AddKeyword(**handle, source);
    return 1;
}
}   // namespace f4m_140141aa0

// @f4 0x140141ad0
// <lambda_cbc57b4b0e168001a6a607a9c0d16de4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140141ae0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_cbc57b4b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140141ae0

// @f4 0x140141b50
// <lambda_f07b6d6138b112344673d07082cd2a73>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140141b60 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f07b6d61_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140141b60

// @f4 0x140141bd0
// <lambda_a2001931356c94339e1250dfe071653a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140141be0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a2001931_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140141be0

// @f4 0x140141c60
// <lambda_7ab1aec4737b211446e651de9365070a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140141c70 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_7ab1aec4_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140141c70

// @f4 0x140141c80
// <lambda_7ab1aec4737b211446e651de9365070a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140141c90 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_7ab1aec4(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140141c90

// @f4 0x140141cb0
// <lambda_824e76f53c34e16e4bd5a78e1075b986>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140141cc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_824e76f5_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140141cc0

// @f4 0x140141d00
// <lambda_824e76f53c34e16e4bd5a78e1075b986>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140141d10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_824e76f5(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140141d10

// @f4 0x140141d80
// <lambda_0cf9b78afab3e8f2286e86024ab8a6e8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140141d90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0cf9b78a_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140141d90

// @f4 0x140141dd0
// <lambda_0cf9b78afab3e8f2286e86024ab8a6e8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140141de0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0cf9b78a(ManagedObject* const& object)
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
}   // namespace f4m_140141de0

// @f4 0x140141e30
// BGSKeywordForm::ForEachKeyword<`anonymous namespace'::FindKeywordFTor>   bgskeywordform.h:64
namespace f4m_140141e40 {
// Forward declarations
struct BGSKeyword; // src: PDB 1.10.155

struct IKeywordFormBase // src: PDB 1.10.155
{
  void *vtable; // offset 0x8 in BGSKeywordForm (second base)
};

struct BGSKeywordForm // src: PDB 1.10.155
{
  void *vtable1; // offset 0x0 (BaseFormComponent vtable)
  void *vtable2; // offset 0x8 (IKeywordFormBase vtable)
  BGSKeyword **pKeywordsA; // offset 0x10
  unsigned int uiNumKeywords; // offset 0x18
};

struct FindKeywordFTor // src: PDB 1.10.155
{
  BGSKeyword *pKeyword; // offset 0x0
  int uiIndex; // offset 0x8
  unsigned int uiRunningIndex; // offset 0xc
};

void BGSKeywordForm_ForEachKeyword(BGSKeywordForm *form, FindKeywordFTor *arFunc)
{
  unsigned int idx = 0;
  if (form->uiNumKeywords > 0)
  {
    BGSKeyword *pKeyword = arFunc->pKeyword;
    unsigned int uiRunningIndex = arFunc->uiRunningIndex;
    do
    {
      int notFound = 1;
      if (form->pKeywordsA[idx] == pKeyword)
      {
        notFound = 0;
        arFunc->uiIndex = uiRunningIndex;
      }
      arFunc->uiRunningIndex = ++uiRunningIndex;
      if (notFound != 1)
        idx = form->uiNumKeywords;
      idx = idx + 1;
    }
    while (idx < form->uiNumKeywords);
  }
  const BGSKeyword *defaultKeyword = ((const BGSKeyword *(*)(BGSKeywordForm *))((void **)form->vtable1)[0x38 / 8])(form);
  if (defaultKeyword != nullptr)
  {
    if (defaultKeyword == arFunc->pKeyword)
      arFunc->uiIndex = arFunc->uiRunningIndex;
    ++arFunc->uiRunningIndex;
  }
}
}   // namespace f4m_140141e40

// @f4 0x140141ea0
// BGSKeywordForm::ForEachKeyword<<lambda_2134234a12a140da8f3ede0489c2df55> >   bgskeywordform.h:81
namespace f4m_140141eb0 {
struct Visitor;
struct VisitedForm;
void BGSKeywordForm_AddKeyword(Visitor* visitor, VisitedForm* form);

struct VisitorHolder {
    Visitor* visitor;
};

struct VisitContext {
    VisitorHolder* holder;
};

class FormGroup {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual VisitedForm* GetExtra();

    void BGSKeywordForm_ForEachKeyword_2(VisitContext* context);

    uint64_t unk08;
    VisitedForm** forms;
    uint32_t count;
};

// Visits every form and the extra one.
void FormGroup::BGSKeywordForm_ForEachKeyword_2(VisitContext* context) {
    for (uint32_t i = 0; i < count; ++i) {
        VisitedForm* form = forms[i];
        if (form) {
            BGSKeywordForm_AddKeyword(context->holder->visitor, form);
        }
    }
    VisitedForm* extra = GetExtra();
    if (extra) {
        BGSKeywordForm_AddKeyword(context->holder->visitor, extra);
    }
}
}   // namespace f4m_140141eb0

// @f4 0x140141f70
// BGSKeywordForm::`scalar deleting destructor'
namespace f4m_140141f80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSKeywordForm_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSKeywordForm_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSKeywordForm_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140141f80

// @f4 0x140141fd0
// IKeywordFormBase::`scalar deleting destructor'
namespace f4m_140141fe0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* mgr, uint32_t* initFlag);
void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

class IKeywordFormBase {  // src: RTTI
public:
    virtual ~IKeywordFormBase() {}

    static void FreeData(void* ptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
    }
};

IKeywordFormBase* IKeywordFormBase_scalar_deleting_destructor(IKeywordFormBase* self, uint32_t flags) {  // src: RTTI
    self->IKeywordFormBase::~IKeywordFormBase();
    if (flags & 1) {
        IKeywordFormBase::FreeData(self);
    }
    return self;
}
}   // namespace f4m_140141fe0

// @f4 0x140142060
// `anonymous namespace'::KeywordIndex   bgskeywordform.cpp:204
namespace f4m_140142070 {
// addr: 0x140142070
// src: reasoned from keyword array lookup with virtual fallback
struct KeywordForm_140142070 { void** vtable; char pad[8]; void** arr; unsigned int count; };
int KeywordIndex_f(KeywordForm_140142070* self, void* keyword) {
    unsigned int count = self->count;
    int found = -1;
    unsigned int i = 0;
    unsigned int n = 0;
    if (count) {
        void** arr = self->arr;
        do {
            unsigned int keep = 1;
            if (arr[n] == keyword) { keep = 0; found = (int)i; }
            ++i;
            if (keep != 1) n = count;
            ++n;
        } while (n < count);
    }
    void* p = ((void*(__fastcall*)(void*))self->vtable[7])(self);
    if (p && p == keyword) found = (int)i;
    return found;
}
}   // namespace f4m_140142070

// @f4 0x1429aad00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429aad10 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429aad10

// @f4 0x1429aad10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429aad20 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429aad20

// @f4 0x1429aad20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429aad30 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429aad30

// @f4 0x1429aad30
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429aad40 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429aad40

// @f4 0x1429aad50
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429aad60 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429aad60

// @f4 0x1429aad70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429aad80 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429aad80

// @f4 0x1429aad80
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429aad90 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429aad90

// @f4 0x1429aada0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429aadb0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429aadb0

// @f4 0x1429aadc0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429aadd0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429aadd0

// @f4 0x142b57350
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b57360 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b57360

// @f4 0x142b57360
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b57370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b57370

// @f4 0x142b57370
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b57380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b57380
