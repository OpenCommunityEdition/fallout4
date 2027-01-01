#include "f4_common.h"
#include <string.h>

// @f4 0x1402130e0
// Workshop::CanScrapPlacementRef   workshop.cpp:7947
namespace f4m_1402130f0 {
struct Entity;
extern bool Workshop_MultiSelect;

bool Workshop_IsReferenceWithinBuildableArea(Entity* entity);
bool Workshop_IsActiveEditItem(Entity* entity);
bool Workshop_WorkshopCanScrapRef(Entity* entity, bool includeDisabled);
bool Workshop_WorkshopCanSelectRef(Entity* entity);

bool Workshop_CanScrapPlacementRef(Entity* source, Entity* candidate, bool applyExtraFilter)
{
    if (source && !Workshop_MultiSelect && candidate
        && (Workshop_IsReferenceWithinBuildableArea(source) || Workshop_IsActiveEditItem(candidate))
        && Workshop_WorkshopCanScrapRef(candidate, false))
    {
        if (!applyExtraFilter || !Workshop_WorkshopCanSelectRef(candidate))
            return true;
    }
    return false;
}
}   // namespace f4m_1402130f0

// @f4 0x140213710
// Workshop::CanStoreRef   workshop.cpp:8359
namespace f4m_140213720 {
class BGSKeyword;
class TESForm;

class TESBoundObject {
public:
  char header[0x14];
  unsigned formID;
};

class TESObjectREFR {
public:
  struct Methods {
    void *before[0xc0];
    bool (*IsDead)(const TESObjectREFR *, bool);
  };
  Methods *vtbl;
  char formFields[0x8];
  unsigned formFlags;
  unsigned formID;
  char pad18[2];
  unsigned char formType;
  char pad1b[0xe0 - 0x1b];
  TESBoundObject *objectReference;
  bool IsDestroyed() const { return (formFlags >> 23) & 1; }
  bool IsDead(bool abNotEssential) const { return vtbl->IsDead(this, abNotEssential); }
  bool IsSpline() const;
};

extern TESBoundObject *TESObjectREFR_GetOriginalObjectReference(const TESObjectREFR *self);

static __forceinline TESBoundObject *GetObjectReference(const TESObjectREFR &arRef) {
  if ((arRef.formType == 0x41 ? &arRef : 0) != 0)
    return TESObjectREFR_GetOriginalObjectReference(&arRef);
  return arRef.objectReference;
}

struct ConditionCheckParams {
  char data[0x70];
  ConditionCheckParams(TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef, const TESForm *apForm);
};

class TESCondition {
public:
  void *head;
  bool IsTrueForAllButFunction(ConditionCheckParams &aParamData, unsigned aiFunction) const;
};

template <int T> class BGSTypedKeywordValueArray {
public:
  bool HasKeyword(BGSKeyword *apKeyword) const;
};

class BGSConstructibleObject {
public:
  char header[0x58];
  TESCondition conditions;
  char pad60[0x78 - 0x60];
  BGSTypedKeywordValueArray<9> keywords;
};

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
}

struct FormIDEntry {
  unsigned key;
  FormIDEntry *next;
};

struct FormIDSet {
  void *header;
  unsigned flags;
  unsigned capacity;
  unsigned freeCount;
  unsigned freeIdx;
  FormIDEntry *sentinel;
  void *allocator;
  FormIDEntry *entries;
  __forceinline bool Contains(unsigned key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    if (entries) {
      FormIDEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key)
            return true;
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return false;
  }
};

extern TESObjectREFR *pPlayer;
extern BGSKeyword *DAT_1458df7c8;
extern FormIDSet Workshop_BuildableItemsMap;

namespace Workshop {
bool IsActiveExplosive(TESObjectREFR &arRef);
BGSConstructibleObject *GetRecipe(unsigned aFormID);
bool IsInventoryItem(const TESObjectREFR &arRefr);
bool IsWorkshopItem(const TESObjectREFR &arRefr);
bool CanStoreRef(TESObjectREFR &arRef);
}

// src: PC_PDB_2019 0x140213720
bool Workshop::CanStoreRef(TESObjectREFR &arRef) {
  bool bExplosive = IsActiveExplosive(arRef);
  BGSConstructibleObject *pRecipe = GetRecipe(GetObjectReference(arRef)->formID);
  ConditionCheckParams params(pPlayer, pPlayer, 0);
  bool bScrappable = !pRecipe || pRecipe->conditions.IsTrueForAllButFunction(params, 0x12b3) ||
                     pRecipe->keywords.HasKeyword(DAT_1458df7c8);
  bool bDead = arRef.IsDestroyed() || arRef.IsDead(false);
  return !bExplosive && !bDead && bScrappable &&
         (IsInventoryItem(arRef) || Workshop_BuildableItemsMap.Contains(GetObjectReference(arRef)->formID) ||
          (arRef.IsSpline() && IsWorkshopItem(arRef)));
}
}   // namespace f4m_140213720

// @f4 0x1402138b0
// <lambda_74f91fcbb0f1035f5ebd928e0883dd76>::operator()   workshop.cpp:8557
namespace f4m_1402138c0 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class Target_1402138c0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetName();
};

struct Request_1402138c0
{
    Target_1402138c0* target;   // 0x00
    uint32_t count;             // 0x08
};

extern bool DAT_1436dc1e8;
extern const char* DAT_1436dc0e0;
extern float DAT_1436dbbe8;

void SendHUDMessage_ShowHUDMessage(const char* text, int a, bool b, bool c);
void Workshop_RemoveItemFromWorkshopContainers(Target_1402138c0* target, int64_t value);

int lambda_74f91fcb_op_call(void* unused, Request_1402138c0* req)
{
    if (DAT_1436dc1e8) {
        const char* prefix = DAT_1436dc0e0;
        if (prefix && *prefix) {
            char text[0x104];
            FormatTextBuffer(text, sizeof(text), "%s %s %u", prefix, req->target->GetName(), req->count);
            SendHUDMessage_ShowHUDMessage(text, 0, true, true);
        }
    }
    float seconds = (float)req->count * DAT_1436dbbe8;
    float minimum = 1.0f;
    if (seconds >= minimum)
        minimum = seconds;
    Workshop_RemoveItemFromWorkshopContainers(req->target, (int64_t)minimum);
    return 1;
}
}   // namespace f4m_1402138c0

// @f4 0x140213e00
// <lambda_c8d4f21bd0f0d48425398a8baf0d9308>::operator()   workshop.cpp:8614
namespace f4m_140213e10 {
class TESForm;

extern "C" __declspec(dllimport) int strcat_s(char* dst, size_t size, const char* src);

int BSsprintf_f(char* apBuffer, size_t aSize, const char* apFormat, ...);   // BSsprintf
const char* TESFullName_GetFullName(const TESForm* apForm);                              // TESFullName::GetFullName

extern const char DAT_142c65fb8[];
extern float DAT_142c48d60;
extern float DAT_1436dbbe8;

struct WorkshopLambda
{
    const bool* pHideCount;
    char* pText;

    int lambda_c8d4f21b_op_call(TESForm* apForm, unsigned int auiCount) const;
};

// src: PC_PDB_2019 0x140213e10
int WorkshopLambda::lambda_c8d4f21b_op_call(TESForm* apForm, unsigned int auiCount) const
{
    if (apForm && auiCount)
    {
        uint32_t count;
        if (*pHideCount)
            count = 0;
        else
        {
            float scaled = (float)auiCount * DAT_1436dbbe8;
            float value = DAT_142c48d60;
            if (scaled >= value)
                value = scaled;
            count = (uint32_t)value;
        }
        char cbuffer[0x100];
        BSsprintf_f(cbuffer, 0x100, DAT_142c65fb8, TESFullName_GetFullName(apForm), count);
        strcat_s(pText, 0x400, cbuffer);
    }
    return 1;
}
}   // namespace f4m_140213e10

// @f4 0x140213ed0
// <lambda_6ce5cb09dd1a0b48004079e4ef2cf62c>::operator()   workshop.cpp:8633
namespace f4m_140213ee0 {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual bool IsBoundObject() const;    // 46
    virtual bool IsObject() const;         // 47
    virtual bool IsMagicItem() const;      // 48
    virtual bool IsWater() const;          // 49

    uint64_t sourceFiles;   // 08
    uint32_t formFlags;     // 10
    uint32_t formID;        // 14
    uint16_t inGameFormFlags;  // 18
    uint8_t formType;       // 1a
};

// src: PC_PDB_2019 (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (BGSComponent, form type 8 = CMPO)
class BGSComponent : public TESBoundObject
{
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    uint32_t GetInventoryObjectCount(const TESBoundObject* apObject) const;
    uint32_t GetComponentItemCount(BGSComponent* apComponent, bool abIncludeScrap) const;
};

// src: PC_PDB_2019 (TESFullName)
class TESFullName
{
public:
    static const char* GetFullName(const TESForm* apForm);
};

// src: PC_PDB_2019 (FormatTextBuffer)
int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

extern const float DAT_1436dbbe8;   // required-count scale
extern const float DAT_142c48d60;   // minimum required count
extern const char DAT_142c65fc8[];  // "name: have/need" line format

// src: PC_PDB_2019 (the Workshop.cpp lambda that appends one "have/need" line per required item)
struct WorkshopRequirementLineFunctor
{
    TESObjectREFR** ppContainer;    // 00
    char* pText;                    // 08

    // src: PC_PDB_2019 0x140213ee0 (<lambda_6ce5cb09dd1a0b48004079e4ef2cf62c>::operator())
    BSContainer::ForEachResult lambda_6ce5cb09_op_call(TESBoundObject* apObject, uint32_t auiRequired) const;
};

BSContainer::ForEachResult WorkshopRequirementLineFunctor::lambda_6ce5cb09_op_call(TESBoundObject* apObject, uint32_t auiRequired) const
{
    if (apObject && auiRequired) {
        float fRequired = auiRequired * DAT_1436dbbe8;
        float fMin = DAT_142c48d60;
        if (fRequired >= fMin)
            fMin = fRequired;
        uint32_t uiRequired = (uint32_t)fMin;
        uint32_t uiCount = 0;
        if (apObject->IsBoundObject()) {
            const TESObjectREFR* pContainer = *ppContainer;
            uiCount = pContainer->GetInventoryObjectCount(apObject);
        }
        if (apObject->formType == 8)
            uiCount += (*ppContainer)->GetComponentItemCount(static_cast<BGSComponent*>(apObject), true);
        char cbuffer[256];
        FormatTextBuffer(cbuffer, 256, DAT_142c65fc8, TESFullName::GetFullName(apObject), uiCount, uiRequired);
        strcat_s(pText, 1024, cbuffer);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140213ee0

// @f4 0x140213fd0
// Workshop::SetPowerConnectionType   workshop.cpp:8682
namespace f4m_140213fe0 {
extern int32_t Workshop_CurrentPowerConnectionType; // current value
extern int32_t BSUntypedPointerHandle_hNull;

// The change notification.
struct Message_140213fe0
{
    int32_t value;  // 0x00
    uint8_t unk04;  // 0x04
    uint8_t unk05;  // 0x05
    uint8_t notify; // 0x06
};

void* Workshop_QSource();
void  BSTEventSource_Notify(void* target, Message_140213fe0* message);

// Sets the value and sends a notification when it changed.
void Workshop_SetPowerConnectionType(int32_t value)
{
    int32_t old = Workshop_CurrentPowerConnectionType;
    Workshop_CurrentPowerConnectionType = value;
    if (value != old)
    {
        Message_140213fe0 message;
        message.value = BSUntypedPointerHandle_hNull;
        message.unk04 = 0;
        message.unk05 = 0;
        message.notify = 1;
        BSTEventSource_Notify(Workshop_QSource(), &message);
    }
}
}   // namespace f4m_140213fe0
