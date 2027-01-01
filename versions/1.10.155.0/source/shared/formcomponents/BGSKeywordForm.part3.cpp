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
