#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Actor.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "AIProcess.h"
#include "ActorState.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "Setting.h"
#include "TESForm.h"
#include "hkPlanarPrelude.h"

// @f4 0x140dfcd70
// Actor::AttachArrow   actor_combat.cpp:2896
namespace f4m_140dfcd80 {
class BGSEquipIndex {
public:
  unsigned int uiIndex;
};

class BSFixedString {
  const char *data;
public:
  BSFixedString(const char *) throw();
  ~BSFixedString() throw();
  unsigned int QLength() const throw();
  const char *QString() const throw();
};

class NiObject {
public:
  NiObject *Clone() throw();
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
  virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
  virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
  virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
  virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
  virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
  virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
  virtual void v44();
};

class NiAVObject : public NiObject {
public:
  virtual void SetAppCulled(bool abAppCulled);
  virtual NiAVObject *GetObjectByName(const BSFixedString &arName);
};

class NiNode : public NiAVObject {};

class TaskQueueInterface {
public:
  void QueueNodeAttach(NiAVObject *__restrict apChildNode, NiNode *__restrict apNewParetNode,
                       bool abFirstAvailable, bool abUpdateProperties) throw();
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;

class TESBoundObject {};
class TESAmmo : public TESBoundObject {
public:
  unsigned char pad00[0x80];
  BSFixedString ShortDesc;
  unsigned char pad88[0x16c - 0x88];
  unsigned char cFlags;
  bool GetPlayable() const { return ((cFlags >> 1) & 1) == 0; }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
};
class BipedAnim;
class Actor;

class AIProcess {
public:
  NiNode *GetQuiverBone(const BSTSmartPointer<BipedAnim> &aspBiped) throw();
  NiNode *GetWeaponBone(const Actor &arActor, const BSTSmartPointer<BipedAnim> &aspBiped,
                        BGSEquipIndex aEquipIndex) throw();
};

extern TESAmmo *Actor_GetCurrentAmmo(Actor *self, BGSEquipIndex aEquipIndex) throw();

class TESObjectREFR {
public:
  virtual void v00();
  unsigned int GetInventoryObjectCount(const TESBoundObject *apObject) const throw();
};

class PlayerCharacter {
public:
  static bool IsGodMode() throw();
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern int DAT_1436e2c58;
extern BSFixedString FixedStrings_strArrow0;
extern BSFixedString FixedStrings_strArrow;

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
protected:
  static void UpdateInitState(char *, unsigned *) throw();
  void Deallocate(void *, bool) throw();
public:
  static __forceinline void Free(void *apMem) {
    if (DAT_1438cce00 != 2)
      UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Deallocate(apMem, false);
  }
};

class BSString {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  BSString() : pString(0), sLen(0), sMaxLen(0) {}
};
extern int FormatBSString(BSString *, const char *, ...) throw();

class Actor : public TESObjectREFR {
public:
  unsigned char pad08[0x300 - 8];
  AIProcess *pCurrentProcess;
  virtual void AttachArrow(const BSTSmartPointer<BipedAnim> &aspBiped, BGSEquipIndex aEquipIndex) throw();
};

// src: PC_PDB_2019 0x140dfcd80
void Actor::AttachArrow(const BSTSmartPointer<BipedAnim> &aspBiped, BGSEquipIndex aEquipIndex) {
  NiNode *pQuiverBone = pCurrentProcess->GetQuiverBone(aspBiped);
  NiNode *pWeaponBone = pCurrentProcess->GetWeaponBone(*this, aspBiped, aEquipIndex);
  TESAmmo *pAmmo = Actor_GetCurrentAmmo(this, aEquipIndex);
  if (pQuiverBone && pWeaponBone && pAmmo && pAmmo->GetPlayable() && pAmmo->ShortDesc.QLength()) {
    NiAVObject *pArrow = pQuiverBone->GetObjectByName(FixedStrings_strArrow0);
    if (pArrow) {
      TaskQueueInterface_pInstance->QueueNodeAttach(static_cast<NiAVObject *>(pArrow->Clone()), pWeaponBone, true, false);
      if (this == TESObjectREFR_pPlayerRefr && !PlayerCharacter::IsGodMode() && (pAmmo->cFlags & 4)) {
        unsigned int uiCount = GetInventoryObjectCount(pAmmo);
        if (uiCount != 1) {
          if ((int)uiCount > DAT_1436e2c58)
            return;
          BSString arrowName;
          FormatBSString(&arrowName, "%s%d", FixedStrings_strArrow.QString(), uiCount - 1);
          char *pText = arrowName.pString;
          pArrow = pQuiverBone->GetObjectByName(BSFixedString(pText ? pText : ""));
          if (pText)
            MemoryManager::Free(pText);
        }
        if (pArrow)
          pArrow->SetAppCulled(true);
      }
    }
  }
}
}   // namespace f4m_140dfcd80

// @f4 0x140dfcf60
// Actor::DetachArrow   actor_combat.cpp:2944
namespace f4m_140dfcf70 {
class BGSEquipIndex {
public:
  unsigned int uiIndex;
};

class BSFixedString {
  const char *data;
public:
  BSFixedString(const char *) throw();
  ~BSFixedString() throw();
  unsigned int QLength() const throw();
  const char *QString() const throw();
};

class NiObject {
public:
  NiObject *Clone() throw();
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
  virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
  virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
  virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
  virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
  virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
  virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
  virtual void v44();
};

class NiAVObject : public NiObject {
public:
  virtual void SetAppCulled(bool abAppCulled);
  virtual NiAVObject *GetObjectByName(const BSFixedString &arName);
};

class NiNode : public NiAVObject {
public:
  unsigned char pad008[0x134 - 8];
  unsigned short usChildCount;
  unsigned short GetChildCount() const { return usChildCount; }
};

class TaskQueueInterface {
public:
  void QueueNodeAttach(NiAVObject *__restrict apChildNode, NiNode *__restrict apNewParetNode,
                       bool abFirstAvailable, bool abUpdateProperties) throw();
  void QueueNodeRemoveAllChildren(NiNode *__restrict apNode) throw();
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;

class TESBoundObject {};
class TESAmmo : public TESBoundObject {
public:
  unsigned char pad00[0x80];
  BSFixedString ShortDesc;
  unsigned char pad88[0x16c - 0x88];
  unsigned char cFlags;
  bool GetPlayable() const { return ((cFlags >> 1) & 1) == 0; }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
};
class BipedAnim;
class Actor;

class AIProcess {
public:
  NiNode *GetQuiverBone(const BSTSmartPointer<BipedAnim> &aspBiped) throw();
  NiNode *GetWeaponBone(const Actor &arActor, const BSTSmartPointer<BipedAnim> &aspBiped,
                        BGSEquipIndex aEquipIndex) throw();
};

extern TESAmmo *Actor_GetCurrentAmmo(Actor *self, BGSEquipIndex aEquipIndex) throw();

class TESObjectREFR {
public:
  virtual void v00();
  unsigned int GetInventoryObjectCount(const TESBoundObject *apObject) const throw();
};

class PlayerCharacter {
public:
  static bool IsGodMode() throw();
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern int DAT_1436e2c58;
extern BSFixedString FixedStrings_strArrow0;
extern BSFixedString FixedStrings_strArrow;

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
protected:
  static void UpdateInitState(char *, unsigned *) throw();
  void Deallocate(void *, bool) throw();
public:
  static __forceinline void Free(void *apMem) {
    if (DAT_1438cce00 != 2)
      UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Deallocate(apMem, false);
  }
};

class BSString {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  BSString() : pString(0), sLen(0), sMaxLen(0) {}
};
extern int FormatBSString(BSString *, const char *, ...) throw();

class Actor : public TESObjectREFR {
public:
  unsigned char pad08[0x300 - 8];
  AIProcess *pCurrentProcess;
  virtual void DetachArrow(const BSTSmartPointer<BipedAnim> &aspBiped, BGSEquipIndex aEquipIndex) throw();
};

// src: PC_PDB_2019 0x140dfcf70
void Actor::DetachArrow(const BSTSmartPointer<BipedAnim> &aspBiped, BGSEquipIndex aEquipIndex) {
  NiNode *pQuiverBone = pCurrentProcess->GetQuiverBone(aspBiped);
  TESAmmo *pAmmo = Actor_GetCurrentAmmo(this, aEquipIndex);
  if (pQuiverBone && pAmmo) {
    NiAVObject *pArrow = pQuiverBone->GetObjectByName(FixedStrings_strArrow0);
    if (pArrow && this == TESObjectREFR_pPlayerRefr && !PlayerCharacter::IsGodMode() && (pAmmo->cFlags & 4)) {
      unsigned int uiCount = GetInventoryObjectCount(pAmmo);
      if (uiCount != 1) {
        if ((int)uiCount > DAT_1436e2c58)
          goto weapon;
        BSString arrowName;
        FormatBSString(&arrowName, "%s%d", FixedStrings_strArrow.QString(), uiCount - 1);
        char *pText = arrowName.pString;
        pArrow = pQuiverBone->GetObjectByName(BSFixedString(pText ? pText : ""));
        if (pText)
          MemoryManager::Free(pText);
      }
      if (pArrow)
        pArrow->SetAppCulled(false);
    }
  }
weapon:
  NiNode *pWeaponBone = pCurrentProcess->GetWeaponBone(*this, aspBiped, aEquipIndex);
  if (pWeaponBone && pWeaponBone->GetChildCount())
    TaskQueueInterface_pInstance->QueueNodeRemoveAllChildren(pWeaponBone);
}
}   // namespace f4m_140dfcf70

// @f4 0x140dfd130
// Actor::AdjustArrowsInQuiver   actor_combat.cpp:2998
namespace f4m_140dfd140 {
// Heap-backed formatted string filled by FormatBSString.
class BSString {
public:
    BSString() : data(0), length(0), capacity(0) {}
    char* data;
    uint16_t length;
    uint16_t capacity;
};

// Interned string handle.
struct StringHandle {
    const char* value;
};

// Scene graph object; only the two virtuals used here are named.
class SceneNode {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void SetHidden(bool hidden);
    virtual SceneNode* FindByName(const StringHandle& name);
};

struct ModelEntry;
struct ModelOwner;

struct ModelRoot {
    void* unk00;
    void* resources;
    void* GetResources() const { return resources; }
};

struct ModelHolder {
    ModelRoot* root;
};

extern int DAT_1436e2c58;
extern StringHandle FixedStrings_strArrow;
extern StringHandle FixedStrings_strArrowQuiver;
extern StringHandle FixedStrings_strArrow0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

int FormatBSString(BSString* string, const char* format, ...);
ModelEntry* Actor_GetCurrentAmmo(ModelOwner* owner, int index);
int TESObjectREFR_GetInventoryObjectCount(ModelOwner* owner, ModelEntry* entry);
SceneNode* BSUtilities_GetObjectByName(void* resources, StringHandle* name, bool first, bool second);
const char* BSFixedString_QString(StringHandle* name);
StringHandle* BSFixedString_ctor(StringHandle* out, const char* text);
void BSFixedString_dtor(StringHandle* handle);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Shows the base part of an entry's model and the numbered parts below the entry's count, hiding the rest.
void Actor_AdjustArrowsInQuiver(ModelOwner* owner, ModelHolder* holder, int index, SceneNode* node)
{
    ModelEntry* entry = Actor_GetCurrentAmmo(owner, index);
    if (!entry || (*((uint8_t*)entry + 0x16c) & 4) == 0)
        return;
    int count = TESObjectREFR_GetInventoryObjectCount(owner, entry);
    SceneNode* root = node ? node : BSUtilities_GetObjectByName(holder->root->GetResources(), &FixedStrings_strArrowQuiver, true, true);
    if (!root)
        return;
    SceneNode* base = root->FindByName(FixedStrings_strArrow0);
    if (base)
        base->SetHidden(false);
    for (int i = 1; i < DAT_1436e2c58; i++) {
        BSString name;
        FormatBSString(&name, "%s%d", BSFixedString_QString(&FixedStrings_strArrow), i);
        StringHandle handle;
        char* buffer = name.data;
        const char* text = buffer ? buffer : "";
        SceneNode* part = root->FindByName(*BSFixedString_ctor(&handle, text));
        BSFixedString_dtor(&handle);
        if (part)
            part->SetHidden(i >= count);
        if (buffer) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, buffer, 0);
            name.data = 0;
        }
    }
}
}   // namespace f4m_140dfd140

// @f4 0x140dfd2d0
// Actor::InterruptAttack   actor_combat.cpp:3032
namespace f4m_140dfd2e0 {
extern void Actor_ForEachAttackState(void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
struct Cls140dfd2e0 {
    char pad1[0x300];       // Q4 debt (0x00-0x2ff)
    void* f300;             // +0x300
};

void Actor_InterruptAttack(Cls140dfd2e0* p1)
{
    if (p1->f300) {
        Cls140dfd2e0* v = p1;
        Actor_ForEachAttackState(p1, &v);
    }
}
}   // namespace f4m_140dfd2e0

// @f4 0x140dfe6e0
// Actor::CalculateDamagePerSecond   actor_combat.cpp:3209
namespace f4m_140dfe6f0 {
// src: PC_PDB_2019 0x140dfe6f0   Actor::CalculateDamagePerSecond(apTarget), local fresult
// unit Actor_Combat.obj (Game/AI/Actor_Combat.cpp)

class Actor;
class TESForm;
class TESRace;
class AIProcess;
class CombatController;
class CombatInventory;
class TBO_InstanceData;

// src: PC_PDB_2019 (class TBO_InstanceData, 16 bytes: vtable, BSIntrusiveRefCounted at 8)
class TBO_InstanceData {
public:
    virtual void DeleteThis(unsigned int auiFreeMemory);
    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointerIntrusiveRefCount {
public:
    static void Attach(T* apObject);
    static void Detach(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
            apObject->DeleteThis(1);
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

// src: PC_PDB_2019 (class BGSObjectInstance, 16 bytes)
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);   // 0x1402f7b50

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (class EquippedItem, 40 bytes, game/ai/aiprocess.h)
class EquippedItem {
public:
    BGSObjectInstance Item;
    const void* pEquipSlot;
    uint32_t EquipIndex;
    uint32_t uiPad1c;
    void* spData;
};

// src: PC_PDB_2019 (class BSTArray<EquippedItem,BSTArrayHeapAllocator>, 24 bytes)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* QBegin() const { return static_cast<const T*>(this->data); }
    const T* QEnd() const { return size == 0 ? 0 : static_cast<const T*>(this->data) + size; }
    const T* end() const { return size != 0 ? static_cast<const T*>(this->data) + size : 0; }
};

template <class T>
class BSTArrayIterator {
public:
    __forceinline BSTArrayIterator(const BSTArray<T>& arArray, uint32_t auiCount)
    {
        pCurrent = 0;
        if (auiCount != 0)
            pCurrent = arArray.QBegin();
    }

    const T* pCurrent;
};

template <class T, class Functor>
__forceinline void ForEachEquippedItem(const BSTArray<T>& arArray, Functor& arFunctor)
{
    const uint32_t uiCount = arArray.size;
    BSTArrayIterator<T> kIt(arArray, uiCount);
    const T* pEnd = arArray.QEnd();
    while (kIt.pCurrent != pEnd)
    {
        arFunctor(kIt.pCurrent->Item);
        ++kIt.pCurrent;
    }
}

class CombatInventory {
public:
    float CalculateMaximumDPS(Actor* apTarget) const;                          // 0x14103efd0
};

// src: PC_PDB_2019 (class CombatController, pCombatInventory at 0x50)
class CombatController {
public:
    unsigned char unk000[0x50];
    CombatInventory* pCombatInventory;
};

class CombatUtilities {
public:
    static float CalculateItemDPS(Actor* apAttacker, const BGSObjectInstance& arItem,
                                  TESForm* apSecondaryItem, Actor* apTarget);  // 0x1410b7f70
    static bool IsActorUsingUnarmed(Actor* apActor);                           // 0x1410b1da0
};

// src: PC_PDB_2019 (TESRace, the unarmed weapon at 0x5f8)
class TESRace {
public:
    unsigned char unk000[0x5f8];
    TESForm* pUnarmedWeapon;
};

class ActorVtbl {
public:
    uint64_t unk000[0x91];
    TESRace* (*GetRace)(Actor*);            // 0x488
};

extern TESForm* pDefaultUnarmedWeapon;

// AIProcess::GetEquippedItemArray and its lock twin share one decorated name in the
// symbol facts, so both stay FUN_ placeholders (0x140e7ace0 -> +0x280, 0x140e7ad00 -> +0x288).
BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess* apProcess);
const BSTArray<EquippedItem>* AIProcess_GetEquippedItemArray(const AIProcess* apProcess);

// The equipped-item lock, held the way the sibling walks hold theirs: an inline
// acquire and a null-checked inline release.
class EquippedItemsLock {
public:
    __forceinline EquippedItemsLock(const AIProcess* apProcess)
    {
        pLock = AIProcess_GetEquippedItemArrayLock(apProcess);
        if (pLock)
            pLock->Lock();
    }

    __forceinline void Unlock() const
    {
        if (pLock)
            pLock->Unlock();
    }

    BSSpinLock* pLock;
};

// src: PC_PDB_2019 (class Actor, 1168 bytes: pCurrentProcess at 0x300, pCombatController at 0x328)
class Actor {
public:
    float CalculateDamagePerSecond(Actor* apTarget);
    BGSObjectInstance GetUnarmedWeapon();                                      // 0x140dffd80

    ActorVtbl* vtbl;
    unsigned char unk008[0x2f8];
    AIProcess* pCurrentProcess;
    unsigned char unk308[0x20];
    CombatController* pCombatController;
};

__forceinline BGSObjectInstance Actor::GetUnarmedWeapon()
{
    TESRace* pRace = vtbl->GetRace(this);
    TESForm* pForm = pDefaultUnarmedWeapon;
    if (pRace->pUnarmedWeapon)
        pForm = pRace->pUnarmedWeapon;
    return BGSObjectInstance(pForm, 0);
}


// A hand-written closure: the accumulator holds the result and the target by address,
// the way the item walk's functor does.
class DPSAccumulator {
public:
    __forceinline DPSAccumulator(Actor* apAttacker, float& arResult, Actor*& arpTarget)
        : pAttacker(apAttacker), pResult(&arResult), ppTarget(&arpTarget) { }

    __forceinline void operator()(const BGSObjectInstance& arItem) const
    {
        *pResult += CombatUtilities::CalculateItemDPS(pAttacker, arItem, 0, *ppTarget);
    }

    Actor* pAttacker;
    float* pResult;
    Actor** ppTarget;
};

__forceinline void ReleaseInstanceData(BGSObjectInstance& arInstance)
{
    TBO_InstanceData* pData = arInstance.spInstanceData.pObject;
    if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
        pData->DeleteThis(1);
}

// src: PC_PDB_2019 0x140dfe6f0
float Actor::CalculateDamagePerSecond(Actor* apTarget)
{
    float fresult = 0.0f;

    AIProcess* pProcess = pCurrentProcess;
    if (pProcess)
    {
        EquippedItemsLock kLock(pProcess);

        const BSTArray<EquippedItem>* pArray = AIProcess_GetEquippedItemArray(pProcess);
        if (pArray)
        {
            DPSAccumulator kAccumulate(this, fresult, apTarget);
            ForEachEquippedItem(*pArray, kAccumulate);
        }

        kLock.Unlock();

        if (CombatUtilities::IsActorUsingUnarmed(this))
        {
            BGSObjectInstance kUnarmed = GetUnarmedWeapon();
            fresult += CombatUtilities::CalculateItemDPS(this, kUnarmed, 0, apTarget);
            ReleaseInstanceData(kUnarmed);
        }

        if (pCombatController)
        {
            const float fmaximum = pCombatController->pCombatInventory->CalculateMaximumDPS(apTarget);
            float fbest = fmaximum;
            if (fresult > fmaximum)
                fbest = fresult;
            return fbest;
        }

        return fresult;
    }

    {
        BGSObjectInstance kUnarmed = GetUnarmedWeapon();
        fresult = CombatUtilities::CalculateItemDPS(this, kUnarmed, 0, apTarget);
        TBO_InstanceData* pData = kUnarmed.spInstanceData.pObject;
        if (!pData)
            return fresult;
        if (_InterlockedDecrement(&pData->uiRefCount) == 0)
            pData->DeleteThis(1);
    }
    return fresult;
}
}   // namespace f4m_140dfe6f0

// @f4 0x140dfe920
// Actor::ResetDamagePerSecond   actor_combat.cpp:3252
namespace f4m_140dfe930 {
// addr: 0x140dfe930
// src: public symbol PC_PDB_2019 0x140dfe930
// Actor::ResetDamagePerSecond(apTarget)

class Actor_140dfe930;
class ActorKnowledge_140dfe930;
class BSReadWriteLock_140dfe930;
class AIProcess_140dfe930;
struct KnowledgeArray_140dfe930;

// Actor::GetActorKnowledge, BSReadWriteLock::LockForRead, BSReadWriteLock::UnlockRead
extern ActorKnowledge_140dfe930* Actor_GetActorKnowledge(Actor_140dfe930* self, Actor_140dfe930* apTarget);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock_140dfe930* self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock_140dfe930* self);
extern BSReadWriteLock_140dfe930* AIProcess_QKnowledgeLock(AIProcess_140dfe930* process);
extern KnowledgeArray_140dfe930* AIProcess_QKnowledgeArray(AIProcess_140dfe930* process);

class BSReadWriteLock_140dfe930 {
public:
    void LockForRead() { BSReadWriteLock_LockForRead(this); }
    void UnlockRead() { BSReadWriteLock_UnlockRead(this); }
};

struct KnowledgeReadLocker_140dfe930 {
    BSReadWriteLock_140dfe930* lock;
    void Lock(BSReadWriteLock_140dfe930* l) { lock = l; lock->LockForRead(); }
    void Unlock() { if (lock) lock->UnlockRead(); }
};

class ActorKnowledge_140dfe930 {
public:
    uint8_t pad00[0x20];
    float fDamagePerSecond;
};

struct KnowledgeEntry_140dfe930 {
    void* key;
    ActorKnowledge_140dfe930* value;
};

struct KnowledgeArray_140dfe930 {
    KnowledgeEntry_140dfe930* data;
    uint64_t capacity;
    uint32_t size;
};

struct KnowledgeRange_140dfe930 {
    KnowledgeEntry_140dfe930* last;
    KnowledgeEntry_140dfe930* first;
    KnowledgeRange_140dfe930(const KnowledgeArray_140dfe930& a) : last(0), first(0) {
        if (a.size) {
            first = a.data;
            last = a.data + a.size;
        }
    }
};

struct CombatTarget_140dfe930 {
    uint8_t pad00[0x2c];
    uint32_t flags;
};

class AIProcess_140dfe930 {
public:
    uint8_t pad00[0x10];
    void* middleHigh;
    uint8_t pad18[0x40];
    CombatTarget_140dfe930* unk58;
};

class Actor_140dfe930 {
public:
    ActorKnowledge_140dfe930* GetActorKnowledge(Actor_140dfe930* apTarget) { return Actor_GetActorKnowledge(this, apTarget); }
    void Actor_ResetDamagePerSecond(Actor_140dfe930* apTarget);

    uint8_t pad000[0x300];
    AIProcess_140dfe930* currentProcess;
};

void Actor_140dfe930::Actor_ResetDamagePerSecond(Actor_140dfe930* apTarget)
{
    AIProcess_140dfe930* process = currentProcess;
    if (!process)
        return;
    if (apTarget) {
        ActorKnowledge_140dfe930* knowledge = GetActorKnowledge(apTarget);
        if (knowledge)
            knowledge->fDamagePerSecond = -3.402823466e38f;
        return;
    }
    if (process->middleHigh) {
        KnowledgeReadLocker_140dfe930 locker;
        locker.Lock(AIProcess_QKnowledgeLock(process));
        KnowledgeArray_140dfe930* array = AIProcess_QKnowledgeArray(process);
        KnowledgeEntry_140dfe930* it;
        KnowledgeEntry_140dfe930* end;
        KnowledgeRange_140dfe930 range(*array);
        for (it = range.first, end = range.last; it != end; ++it)
            it->value->fDamagePerSecond = -3.402823466e38f;
        locker.Unlock();
    }
    AIProcess_140dfe930* current = currentProcess;
    if (current->unk58) {
        CombatTarget_140dfe930*& target = current->unk58;
        if (target)
            target->flags &= ~8u;
    }
}
}   // namespace f4m_140dfe930

// @f4 0x140dffac0
// Actor::GetWeaponPosition   actor_combat.cpp:2520
namespace f4m_140dffad0 {
extern "C" unsigned __int64 TESObjectREFR_pPlayerRefr;
extern "C" unsigned __int64 pPlayer;
extern "C" unsigned char NiPoint3_ZERO[];

struct BGSEquipIndex {
    unsigned int uiIndex;
}; // src: PDB 1.10.155

struct NiNode;

struct NiTransform {
    unsigned char pad_0000[0x30];
    NiPoint3 m_Translate;
    float m_fScale;
}; // src: PDB 1.10.155

struct NiAVObject : NiRefObject {
    unsigned char pad_0010[0x18];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    unsigned char pad_00b0[0x70];
}; // src: PDB 1.10.155

struct BoneBasePointer {
    NiAVObject* m_pObject;
}; // src: PDB 1.10.155

struct BSFlattenedBoneRef {
    BoneBasePointer spBaseObj;
    int iBone;
}; // src: PDB 1.10.155

struct BoneTransformRecord {
    unsigned char pad_0000[0x70];
    NiPoint3 m_Translate;
    unsigned char pad_007c[0x0c];
    struct BoneWorldTransform* pWorldTransform;
    unsigned char pad_0090[0x10];
}; // src: PDB 1.10.155

struct BoneWorldTransform {
    unsigned char pad_0000[0xa0];
    NiPoint3 m_Translate;
}; // src: PDB 1.10.155

struct ActorVTable {
    void* slots_000_to_08b[0x8c];
    NiAVObject* (*Get3D)(Actor*);
    void* slot_08d;
    bool (*Is3rdPersonVisible)(Actor*);
    void* slots_08f_to_090[2];
    const TESRace* (*GetVisualsRace)(Actor*);
};

struct ActorWeaponPosition : Actor {
    const NiPoint3 GetWeaponPosition(BGSEquipIndex aEquipIndex);
}; // src: reasoned

extern "C" const BSFixedString* ActorUtils_GetWeaponBoneName(const TESRace* race, BGSEquipIndex equipIndex);
extern "C" bool BSFlattenedBoneTree_GetBoneByName(NiAVObject* root, const BSFixedString* boneName, BSFlattenedBoneRef* foundBone);

const NiPoint3 ActorWeaponPosition::GetWeaponPosition(BGSEquipIndex aEquipIndex) // src: PC_PDB_2019 0x140dffad0
{
    Actor* actor = this;
    NiPoint3 result;
    NiPoint3* p_m_Translate = reinterpret_cast<NiPoint3*>(NiPoint3_ZERO);
    NiPoint3A* p_Location;
    if (actor != reinterpret_cast<Actor*>(TESObjectREFR_pPlayerRefr) ||
        (*reinterpret_cast<ActorVTable* const*>(reinterpret_cast<Actor*>(pPlayer)))
            ->Is3rdPersonVisible(reinterpret_cast<Actor*>(pPlayer))) {
        p_Location = reinterpret_cast<NiPoint3A*>(NiPoint3_ZERO);
    } else {
        p_Location = &reinterpret_cast<Actor*>(pPlayer)->data.Location;
    }
    result.x = p_Location->x;
    result.y = p_Location->y;
    result.z = p_Location->z;

    NiAVObject* root = (*reinterpret_cast<ActorVTable* const*>(actor))->Get3D(actor);
    if (root != nullptr) {
        const TESRace* race = (*reinterpret_cast<ActorVTable* const*>(actor))->GetVisualsRace(actor);
        const BSFixedString* boneName = ActorUtils_GetWeaponBoneName(race, aEquipIndex);
        BSFlattenedBoneRef foundBone;
        foundBone.spBaseObj.m_pObject = nullptr;
        foundBone.iBone = -1;

        const bool boneByName = BSFlattenedBoneTree_GetBoneByName(root, boneName, &foundBone);
        NiAVObject* m_pObject = foundBone.spBaseObj.m_pObject;
        if (boneByName) {
            if (m_pObject != nullptr) {
                if (foundBone.iBone >= 0) {
                    BoneTransformRecord* boneTransform = reinterpret_cast<BoneTransformRecord*>(m_pObject[1].m_pkParent) + foundBone.iBone;
                    if (boneTransform->pWorldTransform != nullptr) {
                        p_m_Translate = &boneTransform->pWorldTransform->m_Translate;
                    } else {
                        p_m_Translate = &boneTransform->m_Translate;
                    }
                } else {
                    p_m_Translate = &m_pObject->m_kWorld.m_Translate;
                }
            }
            float translatedY = p_m_Translate->y + result.y;
            result.x = p_m_Translate->x + result.x;
            float z = p_m_Translate->z;
            result.y = translatedY;
            result.z = z + result.z;
        }

        if (m_pObject != nullptr) {
            m_pObject->DecRefCount();
        }
    }

    return result;
}
}   // namespace f4m_140dffad0

// @f4 0x140dffc10
// Actor::GetWeaponMovement   actor_combat.cpp:2545
namespace f4m_140dffc20 {
struct BGSEquipIndex
{
    uint32_t index;
};

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        NiPoint3 r;
        r.x = x - rhs.x;
        r.y = y - rhs.y;
        r.z = z - rhs.z;
        return r;
    }
};

extern NiPoint3 NiPoint3_ZERO;

struct AIProcess;
struct Actor;

const NiPoint3& AIProcess_GetWeaponLastPos(const AIProcess* process, BGSEquipIndex equipIndex);
NiPoint3* Actor_GetWeaponPosition(Actor* actor, NiPoint3* outPos, BGSEquipIndex equipIndex);
void NiPoint3_Unitize(NiPoint3* pt);

struct Actor
{
    virtual ~Actor();
    virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0a0(); virtual void vf0a8(); virtual void vf0b0(); virtual void vf0b8();
    virtual void vf0c0(); virtual void vf0c8(); virtual void vf0d0(); virtual void vf0d8();
    virtual void vf0e0(); virtual void vf0e8(); virtual void vf0f0(); virtual void vf0f8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1a0(); virtual void vf1a8(); virtual void vf1b0(); virtual void vf1b8();
    virtual void vf1c0(); virtual void vf1c8(); virtual void vf1d0(); virtual void vf1d8();
    virtual void vf1e0(); virtual void vf1e8(); virtual void vf1f0(); virtual void vf1f8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2a0(); virtual void vf2a8(); virtual void vf2b0(); virtual void vf2b8();
    virtual void vf2c0(); virtual void vf2c8(); virtual void vf2d0(); virtual void vf2d8();
    virtual void vf2e0(); virtual void vf2e8(); virtual void vf2f0(); virtual void vf2f8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3a0(); virtual void vf3a8(); virtual void vf3b0(); virtual void vf3b8();
    virtual void vf3c0(); virtual void vf3c8(); virtual void vf3d0(); virtual void vf3d8();
    virtual void vf3e0(); virtual void vf3e8(); virtual void vf3f0(); virtual void vf3f8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450();
    virtual void* Get3D(bool firstPerson) const;

    uint8_t pad08[0x2F8];
    AIProcess* currentProcess;

    // src: PC_PDB_2019 0x140dffc20
    bool GetWeaponMovement(BGSEquipIndex aEquipIndex, NiPoint3& arDirection);
};

bool Actor::GetWeaponMovement(BGSEquipIndex aEquipIndex, NiPoint3& arDirection)
{
    arDirection.x = NiPoint3_ZERO.x;
    arDirection.y = NiPoint3_ZERO.y;
    arDirection.z = NiPoint3_ZERO.z;
    if (!Get3D(false) || !currentProcess)
    {
        return false;
    }

    const NiPoint3& lastPos = AIProcess_GetWeaponLastPos(currentProcess, aEquipIndex);
    NiPoint3 curPosBuf;
    const NiPoint3* curPos = Actor_GetWeaponPosition(this, &curPosBuf, aEquipIndex);
    arDirection = *curPos - lastPos;
    NiPoint3_Unitize(&arDirection);
    return true;
}
}   // namespace f4m_140dffc20

// @f4 0x140e00080
// Actor::GetAttackEquipIndex   actor_combat.cpp:2399
namespace f4m_140e00090 {
// A 4-byte object handle; it starts as the global "no object" handle.
struct ObjectHandle {
	uint32_t handle;
	ObjectHandle();
};

extern uint32_t BGSEquipIndex_INVALID;
inline ObjectHandle::ObjectHandle() : handle(BGSEquipIndex_INVALID) {}

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* manager);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void* AIProcess_GetEquippedItemArray(void* manager);

// What the search fills in: the result handle and the key it looks for.
struct HandleSearch {
	ObjectHandle* result;
	uint32_t* key;
};

struct HandleSearchRef {
	HandleSearch* search;
};

struct SearchVisitor {
	char* mode;
	HandleSearchRef* search;
};

void BSTArray_ForEach(void* list, SearchVisitor* visitor);

struct Owner {
	char pad[0x300];
	void* manager;

	ObjectHandle Actor_GetAttackEquipIndex(uint32_t key);
};

// Looks up the handle for key in the owner's manager, under the manager's lock.
ObjectHandle Owner::Actor_GetAttackEquipIndex(uint32_t key)
{
	ObjectHandle result;
	void* owned = manager;
	if (owned) {
		HandleSearch search = { &result, &key };
		HandleSearchRef ref = { &search };
		char mode = 0x2b;
		BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(owned);
		if (lock) {
			BSSpinLock_Lock(lock, 0);
		}
		void* list = AIProcess_GetEquippedItemArray(owned);
		if (list) {
			SearchVisitor visitor = { &mode, &ref };
			BSTArray_ForEach(list, &visitor);
		}
		if (lock) {
			lock->Unlock();
		}
	}
	return result;
}
}   // namespace f4m_140e00090

// @f4 0x140e007b0
// Actor::GetAttackState   actor_combat.cpp:3792
namespace f4m_140e007c0 {
void BGSObjectInstance_ctor(void*, int, int);

struct AIProcess;
struct EquippedWeapon;

bool AIProcess_GetEquippedWeapon(AIProcess* apProcess, int aEquipIndex, EquippedWeapon& aWeapon) throw();

struct InstanceData
{
    virtual void vf0(int) throw();
    long refs;
};

struct WeaponData
{
    virtual void vf0() throw();
    virtual void vf1() throw();
    long refs;
    uint8_t padc[0x2c];
    int attackState;
};

struct EquippedWeapon
{
    void* form;
    InstanceData* instanceData;
    unsigned __int64 unk10;
    unsigned int unk18;
    WeaponData* weapon;
};

struct BGSEquipIndex
{
    int index;
};

struct Actor
{
    uint8_t pad0[0x130];
    unsigned int stateFlags;
    uint8_t pad134[0x1cc];
    AIProcess* pCurrentProcess;

    int Actor_GetAttackState(BGSEquipIndex aEquipIndex) const;
};

int Actor::Actor_GetAttackState(BGSEquipIndex aEquipIndex) const
{
    EquippedWeapon weapon;
    BGSObjectInstance_ctor(&weapon, 0, 0);
    AIProcess* process = pCurrentProcess;
    weapon.unk10 = 0;
    weapon.unk18 = 0xffffffff;
    weapon.weapon = 0;
    int state;
    if (process != 0 && AIProcess_GetEquippedWeapon(process, aEquipIndex.index, weapon))
    {
        WeaponData* w = weapon.weapon;
        state = w->attackState;
    }
    else
    {
        state = (int)((stateFlags >> 25) & 7);
    }
    WeaponData* w = weapon.weapon;
    if (w != 0)
    {
        long n = _InterlockedDecrement(&w->refs);
        if (n == 0)
        {
            w->vf1();
        }
    }
    InstanceData* inst = weapon.instanceData;
    if (inst != 0)
    {
        long m = _InterlockedDecrement(&inst->refs);
        if (m == 0)
        {
            inst->vf0(1);
        }
    }
    return state;
}
}   // namespace f4m_140e007c0

// @f4 0x140e00860
// Actor::SetAttackState   actor_combat.cpp:3802
namespace f4m_140e00870 {
namespace
{
struct BGSEquipIndex
{
    uint32_t m_index;
    ~BGSEquipIndex() {}
};

struct ActorStandIn
{
    uint8_t unk00[0x130];
    uint32_t flags;
    uint8_t unk134[0x1cc];
    void* aiProcess;
};

struct InstanceData
{
    virtual void Release(int flags) = 0;
    long refCount;
};

struct WeaponData
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    long refCount;
    uint8_t unk0c[0x2c];
    uint32_t attackState;
};

struct EquippedWeapon
{
    void* form;
    InstanceData* instanceData;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    WeaponData* weaponData;
};
}

void BGSObjectInstance_ctor(EquippedWeapon* instance, void* form, InstanceData* data);
bool AIProcess_GetEquippedWeapon(void* aiProcess, BGSEquipIndex equipIndex, EquippedWeapon* weapon);
void EquippedWeaponData_StopLoopingFireSounds(WeaponData* data);
uint32_t* Actor_GetAttackEquipIndex(ActorStandIn* actor, uint32_t* out, uint32_t state);

static inline void ReleaseInstanceData(InstanceData* data)
{
    if (data)
    {
        uint32_t newCount = (uint32_t)_InterlockedDecrement(&data->refCount);
        if (newCount == 0)
            data->Release(1);
    }
}

static inline void ReleaseWeaponData(WeaponData* data)
{
    if (data)
    {
        uint32_t newCount = (uint32_t)_InterlockedDecrement(&data->refCount);
        if (newCount == 0)
            data->Unk08();
    }
}

// src: PC_PDB_2019 0x140e00870
void Actor_SetAttackState(ActorStandIn* actor, BGSEquipIndex equipIndex, uint32_t state)
{
    uint32_t previousState = (actor->flags >> 25) & 7u;

    EquippedWeapon weapon;
    BGSObjectInstance_ctor(&weapon, 0, 0);
    weapon.unk10 = 0;
    weapon.unk18 = 0xffffffffu;
    weapon.weaponData = 0;

    if (actor->aiProcess && AIProcess_GetEquippedWeapon(actor->aiProcess, equipIndex, &weapon))
    {
        previousState = weapon.weaponData->attackState;
        weapon.weaponData->attackState = state;
        if (previousState == 0x10u && (uint32_t)(state - 0xfu) > 1u)
            EquippedWeaponData_StopLoopingFireSounds(weapon.weaponData);
    }

    WeaponData* previousWeaponData = 0;

    if ((uint32_t)(state - 1u) <= 5u)
    {
        EquippedWeapon other;
        BGSObjectInstance_ctor(&other, 0, 0);
        other.unk10 = 0;
        other.unk18 = 0xffffffffu;
        other.weaponData = 0;

        if (weapon.form != 0)
        {
            int32_t currentState = (int32_t)((actor->flags >> 25) & 7u);
            if (currentState > 0 && previousState != currentState)
            {
                void* aiProcess = actor->aiProcess;
                uint32_t outIndex;
                uint32_t* indexPointer = Actor_GetAttackEquipIndex(actor, &outIndex, currentState);
                BGSEquipIndex indexValue;
                indexValue.m_index = *indexPointer;
                if (AIProcess_GetEquippedWeapon(aiProcess, indexValue, &other))
                    other.weaponData->attackState = 0;
                previousWeaponData = other.weaponData;
            }
        }

        actor->flags &= ~(7u << 25);
        actor->flags |= (state & 7u) << 25;

        ReleaseWeaponData(previousWeaponData);
        ReleaseInstanceData(other.instanceData);
    }
    else if ((uint32_t)(previousState - 1u) <= 5u)
    {
        actor->flags &= ~(7u << 25);
    }

    ReleaseWeaponData(weapon.weaponData);
    ReleaseInstanceData(weapon.instanceData);
}
}   // namespace f4m_140e00870

// @f4 0x140e00bb0
// Actor::IsPowerAttacking   actor_combat.cpp:3895
namespace f4m_140e00bc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x130];
    int m130; // +0x130
    uint8_t pad134[0x1cc];
    void* m300; // +0x300
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x28];
    unsigned int m28; // +0x28
};

extern unsigned char BGSAttackData_spNull[];
Object2* AIProcess_GetAttackData(void*);

bool Actor_IsPowerAttacking(Object* apArg1)
{
    if ((apArg1->m130 & 0xe000000) != 0)
    {
        Object2* value2;
        if (apArg1->m300 != 0)
        {
            auto t1 = apArg1->m300;
            Object2* result = (Object2*)AIProcess_GetAttackData(t1);
            value2 = result;
        }
        else
        {
            value2 = (Object2*)BGSAttackData_spNull;
        }
        if (value2->m0 != 0)
        {
            if ((((uint8_t)(value2->m0->m28 >> 2) & 1)) != 0)
            {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140e00bc0

// @f4 0x140e00d80
// Actor::IsStartingAction   actor_combat.cpp:3988
namespace f4m_140e00d90 {
// src: PC_PDB_2019 0x140e00d90

enum ATTACK_STATE_ENUM {
    kAttackState_None = 0,
    kAttackState_Draw = 1,
    kAttackState_Swing = 2,
    kAttackState_Hit = 3,
    kAttackState_NextAttack = 4,
    kAttackState_FollowThrough = 5,
    kAttackState_Bash = 6,
    kAttackState_BowDraw = 8,
    kAttackState_BowAttached = 9,
    kAttackState_BowDrawn = 10,
    kAttackState_BowReleasing = 11,
    kAttackState_BowReleased = 12,
    kAttackState_Fire = 15
};

class BGSEquipIndex {
public:
    unsigned int index;
};

extern "C" BGSEquipIndex BGSEquipIndex_INVALID;

class MagicItem;
class Actor;

extern "C" int Actor_ForEachAttackState_3(const Actor* actor, void* lambda);

class IAnimationGraphManagerHolder {
public:
    virtual void vfn0() {}
    virtual void vfn1() {}
    virtual void vfn2() {}
    virtual void vfn3() {}
    virtual void vfn4() {}
    virtual void vfn5() {}
    virtual void vfn6() {}
    virtual void vfn7() {}
    virtual void vfn8() {}
    virtual void vfn9() {}
    virtual void vfn10() {}
    virtual void vfn11() {}
    virtual void vfn12() {}
    virtual void vfn13() {}
    virtual void vfn14() {}
    virtual void vfn15() {}
    virtual void vfn16() {}
    virtual bool GetGraphVariableImpl(unsigned int index, bool& val) const = 0;

    bool GetGraphVariable(unsigned int index, bool& val) const {
        return GetGraphVariableImpl(index, val);
    }
};

class TESObjectREFRBase {
public:
    virtual ~TESObjectREFRBase() {}
    char pad08[0x40];
};

class TESObjectREFR : public TESObjectREFRBase, public IAnimationGraphManagerHolder {
public:
    char pad50[296 - 0x50];
};

class ActorState {
public:
    virtual ~ActorState() {}
    unsigned int flags0;
    unsigned int weaponState : 3;
    unsigned int padBits3 : 6;
    unsigned int bit9 : 1;
    unsigned int padBits10 : 4;
    unsigned int sitSleepState : 4;
    unsigned int padBits18 : 14;

    bool IsBit9() const { return bit9 != 0; }
    unsigned int GetSitSleepState() const { return sitSleepState; }
};

class Actor : public TESObjectREFR, public ActorState {
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex index) const;
    bool IsCasting(MagicItem* item);

    static bool CheckState(ATTACK_STATE_ENUM state) {
        bool b = false;
        if (state >= kAttackState_Draw && state <= kAttackState_Swing)
            b = true;
        else if (state == kAttackState_Bash)
            b = true;
        else if (state >= kAttackState_BowDraw && state <= kAttackState_BowReleasing)
            b = true;
        else if (state == kAttackState_Fire)
            b = true;
        return b;
    }

    bool IsStartingAttack(BGSEquipIndex index) const {
        if (index.index != (unsigned int)-1)
            return CheckState(GetAttackState(index));
        bool found;
        memset(&found, 0, sizeof(found));
        return Actor_ForEachAttackState_3(this, &found) == 0;
    }

    bool IsStartingAction();
};

bool Actor::IsStartingAction() {
    bool bresult = false;
    if (IsStartingAttack(BGSEquipIndex_INVALID) ||
        GetSitSleepState() == 4 ||
        IsCasting(0) ||
        IsBit9())
    {
        return true;
    }
    GetGraphVariable(0x15, bresult);
    return bresult;
}
}   // namespace f4m_140e00d90

// @f4 0x140e01160
// Actor::StopAttack   actor_combat.cpp:4141
namespace f4m_140e01170 {
class Actor;
class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

enum ATTACK_STATE_ENUM : uint32_t
{
    ATTACK_STATE_NONE = 0
};

class Actor_140e0a9f0
{
public:
    int ForEachAttackState(void** callback);
};

class Actor : public Actor_140e0a9f0
{
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const;
    // src: PC_PDB_2019 0x140e01170
    void StopAttack(BGSEquipIndex aEquipIndex);
};

void StopActorAttack_f(Actor* actor, BGSEquipIndex aEquipIndex, ATTACK_STATE_ENUM attackState);

void Actor::StopAttack(BGSEquipIndex aEquipIndex)
{
    if (aEquipIndex.uiIndex != 0xFFFFFFFF)
    {
        ATTACK_STATE_ENUM attackState = GetAttackState(aEquipIndex);
        StopActorAttack_f(this, aEquipIndex, attackState);
    }
    else
    {
        Actor* actor = this;
        ForEachAttackState((void**)&actor);
    }
}
}   // namespace f4m_140e01170

// @f4 0x140e044c0
// Actor::GetCurrentFireLocation   actor_combat.cpp:4431
namespace f4m_140e044d0 {
// src: PC_PDB_2019 0x140e044d0
// Actor::GetCurrentFireLocation
// Works out where the actor's equipped weapon would fire from: the aim angles and the
// full stance feed the per-limb fire offset, which is rotated by the actor's rotation
// and finally added to the actor's world position.

// Private stand-ins until include/ has these types (Q5).
class NiPoint2
{
public:
    float x; // 0x00
    float y; // 0x04
};

class NiPoint3
{
public:
    NiPoint3()
    {
    }

    NiPoint3(const NiPoint3& arRhs) : x(arRhs.x), y(arRhs.y), z(arRhs.z)
    {
    }

    NiPoint3& operator=(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
        return *this;
    }

    // Points are added four lanes at a time; the fourth lane is padding.
    NiPoint3 operator+(const NiPoint3& arRhs) const
    {
        __m128 sum = _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&arRhs.x));

        NiPoint3 result;
        result.x = sum.m128_f32[0];
        result.y = sum.m128_f32[1];
        result.z = sum.m128_f32[2];
        return result;
    }

    float x; // 0x00
    float y; // 0x04
    float z; // 0x08
};

// Returned by value through a hidden slot.
class ActorStance
{
public:
    ActorStance(const ActorStance&);

    uint8_t m_bStance;       // 0x00
    uint8_t m_bCombatStance; // 0x01
    uint8_t m_bWeaponDrawn;  // 0x02
};

class BGSEquipIndex
{
public:
    uint32_t uiIndex; // 0x00
};

// The shared zero point and zero aim angles the game keeps for defaults.
extern NiPoint2 NiPoint2_ZERO;
extern NiPoint3 NiPoint3_ZERO;

class Actor
{
public:
    bool GetCurrentFireLocation(BGSEquipIndex aEquipIndex, NiPoint3& arFireLocation) const;

    bool GetCurrentAimAngles(float& arX, float& arY) const;
    ActorStance GetFullStance() const;
    bool GetFireLocationOffset(BGSEquipIndex aEquipIndex, const ActorStance& arStance,
                               const NiPoint2& arAimAngles, NiPoint3& arOffset) const;
    NiPoint3& GetActorRotation(NiPoint3& arRotation) const;

    uint8_t aucUnk00[0xd0]; // 0x00
    NiPoint3 m_position;    // 0xd0
};

namespace ActorUtils
{
    void ApplyActorRotation(const NiPoint3& arRotation, NiPoint3& arVector);
}

bool Actor::GetCurrentFireLocation(BGSEquipIndex aEquipIndex, NiPoint3& arFireLocation) const
{
    NiPoint2 aimAngles = NiPoint2_ZERO;
    GetCurrentAimAngles(aimAngles.x, aimAngles.y);

    NiPoint3 fireLocationOffset = NiPoint3_ZERO;
    if (GetFireLocationOffset(aEquipIndex, GetFullStance(), aimAngles, fireLocationOffset))
    {
        __declspec(align(16)) NiPoint3 actorRotation;
        ActorUtils::ApplyActorRotation(GetActorRotation(actorRotation), fireLocationOffset);

        // The rotation scratch is finished with, so it carries the rotated offset from here on.
        actorRotation = fireLocationOffset;
        arFireLocation = m_position + actorRotation;
        return true;
    }
    return false;
}
}   // namespace f4m_140e044d0

// @f4 0x140e04a70
// Actor::GetFireLocationHorizontalOffset   actor_combat.cpp:4516
namespace f4m_140e04a80 {
class BGSEquipSlot;

// src: PC_PDB_2019 0x140e04a80
class BGSEquipIndex
{
public:
    explicit BGSEquipIndex(unsigned int index = UINT32_MAX) : uiIndex(index) {}

    unsigned int uiIndex;
};

// src: PC_PDB_2019 0x140e04a80
class ActorStance
{
public:
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

// src: PC_PDB_2019 0x14069af10
enum ACTOR_STANCE : unsigned int;
enum ACTOR_STANCE_MODIFIER : unsigned int;
// Q14: The stance lookup has no exception path.
__declspec(nothrow) unsigned int GetStanceKey(ACTOR_STANCE stance, ACTOR_STANCE_MODIFIER modifier);

// src: PC_PDB_2019 0x1402f7b50, with the reference count inferred from instance destruction
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long refCount;
};

// src: PC_PDB_2019 0x1402f7b50, with fields inferred from the instance layout
class BGSObjectInstance
{
public:
    // Q14: Construct the empty instance without an exception path.
    __declspec(nothrow) BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);

    // Q14: Releasing the instance has no exception path.
    __declspec(nothrow) ~BGSObjectInstance()
    {
        TBO_InstanceData* instanceData = instance;
        if (instanceData && _InterlockedDecrement(&instanceData->refCount) == 0) {
            delete instanceData;
        }
    }

    TESForm* form;
    TBO_InstanceData* instance;
};

// src: PC_PDB_2019 0x140e6edf0, with the offset inferred from its first coordinate
template <class T>
class AnimationStanceFireLocationData
{
public:
    T offset;
};

class EquippedWeaponData : public NiRefObject
{
public:
    // Q14: The fire-location lookup has no exception path.
    __declspec(nothrow) const AnimationStanceFireLocationData<NiPoint3>* GetFireLocationData(unsigned int stanceKey) const;
};

// src: PC_PDB_2019 0x140713bf0, with slot and weapon data inferred from initialization and use
class EquippedWeapon
{
public:
    EquippedWeapon() : object(nullptr, nullptr), equipSlot(nullptr), data(nullptr)
    {
    }

    // Q14: Release both references without an exception path.
    __declspec(nothrow) ~EquippedWeapon()
    {
        if (data) {
            data->DecRefCount();
        }
    }

    BGSObjectInstance object;
    BGSEquipSlot* equipSlot;
    BGSEquipIndex equipIndex;
    EquippedWeaponData* data;
};

// Q14: The equipped-weapon lookup has no exception path.
__declspec(nothrow) bool AIProcess_GetEquippedWeapon(const AIProcess* process, BGSEquipIndex equipIndex, EquippedWeapon& equippedWeapon);

// src: PC_PDB_2019 0x140e04a80
float Actor_GetFireLocationHorizontalOffset(const Actor* actor, BGSEquipIndex aEquipIndex, const ActorStance& arStance)
{
    float horizontalOffset = 0.0f;
    EquippedWeapon equippedWeapon;
    AIProcess* process = actor->pCurrentProcess;
    if (process && AIProcess_GetEquippedWeapon(process, aEquipIndex, equippedWeapon)) {
        unsigned int stanceKey = GetStanceKey(static_cast<ACTOR_STANCE>(arStance.ucStance),
                                               static_cast<ACTOR_STANCE_MODIFIER>(arStance.ucStanceModifier));
        const auto* fireLocation = equippedWeapon.data->GetFireLocationData(stanceKey);
        if (fireLocation) {
            horizontalOffset = arStance.bMirrored ? -fireLocation->offset.x : fireLocation->offset.x;
        }
    } else {
        horizontalOffset = 0.0f;
    }
    return horizontalOffset;
}
}   // namespace f4m_140e04a80

// @f4 0x140e04b50
// Actor::GetFireLocationVerticalOffset   actor_combat.cpp:4536
namespace f4m_140e04b60 {
// addr: 0x140e04b60
// src: Fallout 4 PC_PDB_2019 0x140e04b60 (Actor::GetFireLocationVerticalOffset(aEquipIndex, arStance))

struct TESForm_140e04b60;

struct TBO_InstanceData_140e04b60 {
    virtual void DeleteThis(unsigned int flags) throw();
    volatile long refCount;
};

struct BGSObjectInstance_140e04b60 {
    ~BGSObjectInstance_140e04b60() throw() {
        TBO_InstanceData_140e04b60* p = instanceData;
        if (p) {
            uint32_t newCount = _InterlockedDecrement(&p->refCount);
            if (newCount == 0) {
                p->DeleteThis(1);
            }
        }
    }
    TESForm_140e04b60* object;
    TBO_InstanceData_140e04b60* instanceData;
};

struct FireLocationData_140e04b60 {
    char pad00[8];
    float z;
};

struct EquippedWeaponData_140e04b60 {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long refCount;
};

struct EquippedWeapon_140e04b60 {
    ~EquippedWeapon_140e04b60() throw() {
        EquippedWeaponData_140e04b60* p = data;
        if (p) {
            uint32_t newCount = _InterlockedDecrement(&p->refCount);
            if (newCount == 0) {
                p->DeleteThis();
            }
        }
    }
    BGSObjectInstance_140e04b60 instance;
    void* equipData;
    unsigned int index;
    EquippedWeaponData_140e04b60* data;
};

struct BGSEquipIndex_140e04b60 {
    unsigned int uiIndex;
};

struct ActorStance_140e04b60 {
    unsigned char ucStance;
    unsigned char ucStanceModifier;
};

struct AIProcess_140e04b60;

struct Actor_140e04b60 {
    char pad00[0x300];
    AIProcess_140e04b60* pCurrentProcess;
};

// BGSObjectInstance::BGSObjectInstance
BGSObjectInstance_140e04b60* BGSObjectInstance_ctor(BGSObjectInstance_140e04b60* self, TESForm_140e04b60* apObject, TBO_InstanceData_140e04b60* apInstanceData) throw();
// AIProcess::GetEquippedWeapon
bool AIProcess_GetEquippedWeapon(const AIProcess_140e04b60* self, BGSEquipIndex_140e04b60 aEquipIndex, EquippedWeapon_140e04b60& arWeapon) throw();
// GetStanceKey
unsigned int GetStanceKey_f(unsigned int aeStance, unsigned int aeModifier) throw();
// EquippedWeaponData::GetFireLocationData
const FireLocationData_140e04b60* EquippedWeaponData_GetFireLocationData(const EquippedWeaponData_140e04b60* self, unsigned int auiStanceKey) throw();

float Actor_GetFireLocationVerticalOffset(const Actor_140e04b60* self, BGSEquipIndex_140e04b60 aEquipIndex, const ActorStance_140e04b60& arStance) {
    float result = 0.0f;
    EquippedWeapon_140e04b60 equippedWeapon;
    BGSObjectInstance_ctor(&equippedWeapon.instance, 0, 0);
    equippedWeapon.equipData = 0;
    equippedWeapon.index = 0xffffffff;
    equippedWeapon.data = 0;
    AIProcess_140e04b60* process = self->pCurrentProcess;
    if (process && AIProcess_GetEquippedWeapon(process, aEquipIndex, equippedWeapon)) {
        unsigned int key = GetStanceKey_f(arStance.ucStance, arStance.ucStanceModifier);
        const FireLocationData_140e04b60* d = EquippedWeaponData_GetFireLocationData(equippedWeapon.data, key);
        result = d ? d->z : 0.0f;
    }
    return result;
}
}   // namespace f4m_140e04b60

// @f4 0x140e04e30
// Actor::GetStanceLookingLocation   actor_combat.cpp:4614
namespace f4m_140e04e40 {
// src: PC_PDB_2019 0x140e04e40
// Actor::GetStanceLookingLocation

inline NiPoint3 operator+(const NiPoint3& arA, const NiPoint3& arB)
{
    NiPoint3 kResult;
    kResult.x = arA.x + arB.x;
    kResult.y = arA.y + arB.y;
    kResult.z = arA.z + arB.z;
    return kResult;
}

class ActorStance;

enum ACTOR_STANCE_LOCATION
{
    ACTOR_STANCE_LOCATION_NONE = 0,
    ACTOR_STANCE_LOCATION_ONE = 1,
    ACTOR_STANCE_LOCATION_LOOKING = 2
};

// The stance helper subobject: the looking height is virtual slot 16.
class ActorState
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual float GetStanceLookingHeight() const;
};

class Actor
{
public:
    bool GetStanceLocation(ACTOR_STANCE_LOCATION aeLocation, const ActorStance& arStance,
                           const NiPoint3& arActorLocation, const NiPoint3& arActorRotation,
                           NiPoint3& arLookingLocation) const;
    void GetStanceLookingLocation(const ActorStance& arStance, const NiPoint3& arActorLocation,
                                  const NiPoint3& arActorRotation, NiPoint3& arLookingLocation) const;

    unsigned char m_pad[0x128];  // +0x000
    ActorState m_state;          // +0x128
};

namespace ActorUtils
{
    void ActorUtils_ApplyActorRotation(const NiPoint3& arRotation, NiPoint3& arPoint);
}

void Actor::GetStanceLookingLocation(const ActorStance& arStance, const NiPoint3& arActorLocation,
                                     const NiPoint3& arActorRotation, NiPoint3& arLookingLocation) const
{
    if (GetStanceLocation(ACTOR_STANCE_LOCATION_LOOKING, arStance, arActorLocation, arActorRotation,
                          arLookingLocation))
        return;

    const float fLookingHeight = m_state.GetStanceLookingHeight();
    NiPoint3 kOffset;
    kOffset.x = 0.0f;
    kOffset.y = 0.0f;
    kOffset.z = fLookingHeight;
    ActorUtils::ActorUtils_ApplyActorRotation(arActorRotation, kOffset);

    arLookingLocation = kOffset + arActorLocation;
}
}   // namespace f4m_140e04e40

// @f4 0x140e07cb0
// <lambda_bfc5a60933ab6b9fdfafbce36119cb2b>::operator()   actor_combat.cpp:1172
namespace f4m_140e07cc0 {
struct GameRef;
struct Owner;
struct Context;

// The world object this predicate looks at; only the two virtuals it asks about are of interest.
struct GameRef
{
    virtual void Unk_000();
    virtual void Unk_008();
    virtual void Unk_010();
    virtual void Unk_018();
    virtual void Unk_020();
    virtual void Unk_028();
    virtual void Unk_030();
    virtual void Unk_038();
    virtual void Unk_040();
    virtual void Unk_048();
    virtual void Unk_050();
    virtual void Unk_058();
    virtual void Unk_060();
    virtual void Unk_068();
    virtual void Unk_070();
    virtual void Unk_078();
    virtual void Unk_080();
    virtual void Unk_088();
    virtual void Unk_090();
    virtual void Unk_098();
    virtual void Unk_0A0();
    virtual void Unk_0A8();
    virtual void Unk_0B0();
    virtual void Unk_0B8();
    virtual void Unk_0C0();
    virtual void Unk_0C8();
    virtual void Unk_0D0();
    virtual void Unk_0D8();
    virtual void Unk_0E0();
    virtual void Unk_0E8();
    virtual void Unk_0F0();
    virtual void Unk_0F8();
    virtual void Unk_100();
    virtual void Unk_108();
    virtual void Unk_110();
    virtual void Unk_118();
    virtual void Unk_120();
    virtual void Unk_128();
    virtual void Unk_130();
    virtual void Unk_138();
    virtual void Unk_140();
    virtual void Unk_148();
    virtual void Unk_150();
    virtual void Unk_158();
    virtual void Unk_160();
    virtual void Unk_168();
    virtual void Unk_170();
    virtual void Unk_178();
    virtual void Unk_180();
    virtual void Unk_188();
    virtual void Unk_190();
    virtual void Unk_198();
    virtual void Unk_1A0();
    virtual void Unk_1A8();
    virtual void Unk_1B0();
    virtual void Unk_1B8();
    virtual void Unk_1C0();
    virtual void Unk_1C8();
    virtual void Unk_1D0();
    virtual void Unk_1D8();
    virtual void Unk_1E0();
    virtual void Unk_1E8();
    virtual void Unk_1F0();
    virtual void Unk_1F8();
    virtual void Unk_200();
    virtual void Unk_208();
    virtual void Unk_210();
    virtual void Unk_218();
    virtual void Unk_220();
    virtual void Unk_228();
    virtual void Unk_230();
    virtual void Unk_238();
    virtual void Unk_240();
    virtual void Unk_248();
    virtual void Unk_250();
    virtual void Unk_258();
    virtual void Unk_260();
    virtual void Unk_268();
    virtual void Unk_270();
    virtual void Unk_278();
    virtual void Unk_280();
    virtual void Unk_288();
    virtual void Unk_290();
    virtual void Unk_298();
    virtual void Unk_2A0();
    virtual void Unk_2A8();
    virtual void Unk_2B0();
    virtual void Unk_2B8();
    virtual void Unk_2C0();
    virtual void Unk_2C8();
    virtual void Unk_2D0();
    virtual void Unk_2D8();
    virtual void Unk_2E0();
    virtual void Unk_2E8();
    virtual void Unk_2F0();
    virtual void Unk_2F8();
    virtual void Unk_300();
    virtual void Unk_308();
    virtual void Unk_310();
    virtual void Unk_318();
    virtual void Unk_320();
    virtual void Unk_328();
    virtual void Unk_330();
    virtual void Unk_338();
    virtual void Unk_340();
    virtual int Unk_348();
    virtual void Unk_350();
    virtual int Unk_358();
};

// The clock the owner keeps at 0x58.
struct TimeSource
{
    virtual void Unk_000();
    virtual float Unk_008(void* entry);
};

// The object that owns the world state this predicate runs against.
struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    TimeSource timeSource; // 58
};

// The small record the predicate is handed.
struct Context
{
    Owner* owner;        // 00
    int32_t* id;         // 08
    void** condition;    // 10
    void** other;        // 18
};

extern Owner* TESObjectREFR_pPlayerRefr;
extern void* pPlayer;

int Actor_GetMagicCastingSource(Owner* owner, int32_t id);
void* MagicUtilities_GetAssociatedResource(GameRef* object, int32_t value);
float MagicItem_GetCost(GameRef* object, Owner* owner);
void PlayerCharacter_ShowInsufficientChargeMessage(void* list, int32_t id);
void TESObjectREFR_QuickRelease_2(Owner* owner, GameRef* object, void* condition, void* other);

int lambda_bfc5a609_op_call(Context* context, GameRef* object)
{
    if (!object)
        return 1;
    if (object->Unk_348() != 1)
        return 1;
    if (object->Unk_358() != 1)
        return 1;

    void* entry = MagicUtilities_GetAssociatedResource(object, Actor_GetMagicCastingSource(context->owner, *context->id));
    if (entry)
    {
        float time = MagicItem_GetCost(object, context->owner);
        float whole = (float)(int)time;
        float fraction = time - whole;
        if (fraction >= 0.0f)
        {
        }
        else
        {
            whole -= 1.0f;
        }

        if (context->owner->timeSource.Unk_008(entry) >= whole)
        {
        }
        else
        {
            if (context->owner == TESObjectREFR_pPlayerRefr)
                PlayerCharacter_ShowInsufficientChargeMessage(pPlayer, *context->id);
            return 1;
        }
    }

    TESObjectREFR_QuickRelease_2(context->owner, object, *context->condition, *context->other);
    return 1;
}
}   // namespace f4m_140e07cc0

// @f4 0x140e07de0
// <lambda_0a08e2cbf962b261c872b472f09f5270>::operator()   actor_combat.cpp:1302
namespace f4m_140e07df0 {
// src: modding community (F4SE TESForm: formID at 0x14, formType at 0x1a)
struct TESForm
{
    uint8_t unknown000[0x14];
    uint32_t formID;
    uint8_t unknown018[0x2];
    uint8_t formType;
};

struct FormOwner
{
    uint8_t unknown000[0xe0];
    TESForm* linkedForm;
};

struct FormMatchVisitor
{
    FormOwner** owner;
    void* matches;
};

enum VisitResult
{
    kVisitStop = 0,
    kVisitContinue = 1
};

void FatmanDeaths_NotifyOfFatmanDeaths(void* matches, TESForm* form);

// Stops at the first form of type 0x5a that is the owner's linked form, and records it.
VisitResult lambda_0a08e2cb_op_call(FormMatchVisitor* visitor, TESForm* form)
{
    if (form != NULL && form->formType == 0x5a)
    {
        TESForm* linked = (*visitor->owner)->linkedForm;
        if (linked != NULL && form->formID == linked->formID)
        {
            FatmanDeaths_NotifyOfFatmanDeaths(visitor->matches, form);
            return kVisitStop;
        }
    }
    return kVisitContinue;
}
}   // namespace f4m_140e07df0

// @f4 0x140e07e40
// <lambda_41f4d82f81eaf1075d8e0e2cec9c7563>::operator()   actor_combat.cpp:1543
namespace f4m_140e07e50 {
struct Iface_140e07e50 {
    virtual void v0();
    virtual bool v1(void* a, void* b);
};

struct Inner_140e07e50 {
    uint8_t pad00[0x50];
    Iface_140e07e50 iface;
    uint8_t pad58[0xa8];
    void* field100;
};

struct Outer_140e07e50 {
    Inner_140e07e50* inner;

    uint8_t lambda_41f4d82f_op_call();
};

extern void* DAT_1459d7270;
void* ExtraDataList_GetInstanceData(void* p);

uint8_t Outer_140e07e50::lambda_41f4d82f_op_call() {
    uint8_t result = 1;
    void* g = DAT_1459d7270;
    if (g) {
        void* f = inner->field100;
        void* r = ExtraDataList_GetInstanceData(f);
        if (inner->iface.v1(g, r)) result = 0;
    }
    return result;
}
}   // namespace f4m_140e07e50

// @f4 0x140e07ec0
// `anonymous namespace'::CombatSpellApplySuccessCallback   actor_combat.cpp:1926
namespace f4m_140e07ed0 {
class TESFile;
class TESObjectREFR;
class BGSTransform;
class BGSSoundTagSet;

// src: RTTI and the known form and bound object layouts
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
    virtual void ReservedVirtual001();
    virtual void ReservedVirtual002();
    virtual void ReservedVirtual003();
    virtual void ReservedVirtual004();
    virtual void ReservedVirtual005();
    virtual void ReservedVirtual006();
    virtual void ReservedVirtual007();
    virtual void ReservedVirtual008();
    virtual void ReservedVirtual009();
    virtual void ReservedVirtual010();
    virtual void ReservedVirtual011();
    virtual void ReservedVirtual012();
    virtual void ReservedVirtual013();
    virtual void ReservedVirtual014();
    virtual void ReservedVirtual015();
    virtual void ReservedVirtual016();
    virtual void ReservedVirtual017();
    virtual void ReservedVirtual018();
    virtual void ReservedVirtual019();
    virtual void ReservedVirtual020();
    virtual void ReservedVirtual021();
    virtual void ReservedVirtual022();
    virtual void ReservedVirtual023();
    virtual void ReservedVirtual024();
    virtual void ReservedVirtual025();
    virtual void ReservedVirtual026();
    virtual void ReservedVirtual027();
    virtual void ReservedVirtual028();
    virtual void ReservedVirtual029();
    virtual void ReservedVirtual030();
    virtual void ReservedVirtual031();
    virtual void ReservedVirtual032();
    virtual void ReservedVirtual033();
    virtual void ReservedVirtual034();
    virtual void ReservedVirtual035();
    virtual void ReservedVirtual036();
    virtual void ReservedVirtual037();
    virtual void ReservedVirtual038();
    virtual void ReservedVirtual039();
    virtual void ReservedVirtual040();
    virtual void ReservedVirtual041();
    virtual void ReservedVirtual042();
    virtual void ReservedVirtual043();
    virtual void ReservedVirtual044();
    virtual void ReservedVirtual045();
    virtual void ReservedVirtual046();
    virtual void ReservedVirtual047();
    virtual void ReservedVirtual048();
    virtual void ReservedVirtual049();
    virtual void ReservedVirtual050();
    virtual void ReservedVirtual051();
    virtual void ReservedVirtual052();
    virtual void ReservedVirtual053();
    virtual void ReservedVirtual054();
    virtual void ReservedVirtual055();
    virtual void ReservedVirtual056();
    virtual void ReservedVirtual057();
    virtual void ReservedVirtual058();
    virtual void ReservedVirtual059();
    virtual void ReservedVirtual060();
    virtual void ReservedVirtual061();
    virtual void ReservedVirtual062();
    virtual void ReservedVirtual063();
    virtual void ReservedVirtual064();
    virtual void ReservedVirtual065();
    virtual void ReservedVirtual066();
    virtual void ReservedVirtual067();
    virtual void ReservedVirtual068();
    virtual void ReservedVirtual069();
    virtual void ReservedVirtual070();
    virtual void ReservedVirtual071();
    virtual void ReservedVirtual072();
    virtual void ReservedVirtual073();
    virtual void ReservedVirtual074();
    virtual void ReservedVirtual075();
    virtual void ReservedVirtual076();
    virtual void ReservedVirtual077();
    virtual void ReservedVirtual078();
    virtual void ReservedVirtual079();
    virtual void ReservedVirtual080();
    virtual void ReservedVirtual081();
    virtual void ReservedVirtual082();
    virtual void ReservedVirtual083();
    virtual void ReservedVirtual084();
    virtual void ReservedVirtual085();
    virtual void ReservedVirtual086();
    virtual void ReservedVirtual087();
    virtual void ReservedVirtual088();
    virtual void ReservedVirtual089();
    virtual void ReservedVirtual090();
    virtual void ReservedVirtual091();
    virtual void ReservedVirtual092();
    virtual void ReservedVirtual093();
    virtual void ReservedVirtual094();
    virtual void ReservedVirtual095();
    virtual void ReservedVirtual096();
    virtual void ReservedVirtual097();
    virtual void ReservedVirtual098();
    virtual void ReservedVirtual099();
    virtual void ReservedVirtual100();
    virtual void ReservedVirtual101();
    virtual void ReservedVirtual102();

private:
    struct BoundPoint
    {
        int16_t x;
        int16_t y;
        int16_t z;
    };

    struct ObjectTemplateItems
    {
        void* componentTable;
        void* items;
        void* combinations;
    };

    struct PreviewTransform
    {
        void* componentTable;
        BGSTransform* transform;
    };

    struct SoundTags
    {
        void* componentTable;
        BGSSoundTagSet* tagSet;
    };

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    __declspec(align(8)) BoundPoint boundMin;
    BoundPoint boundMax;
    ObjectTemplateItems objectTemplate;
    PreviewTransform previewTransform;
    SoundTags soundTags;
};

// src: RTTI and the full-name accessor symbols
class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void ReservedVirtual1();
    virtual void ReservedVirtual2();
    virtual void ReservedVirtual3();
    virtual void ReservedVirtual4();
    virtual void ReservedVirtual5();
    virtual void ReservedVirtual6();
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;

private:
    const char* fullName;
};

// src: PC_PDB_2019 base layout and the disease spell type check
class MagicItem : public TESBoundObject, public TESFullName
{
public:
    enum SpellType
    {
        kDisease = 1
    };

    virtual SpellType GetSpellType() const;
};

// src: PC_PDB_2019
namespace ContractedDisease
{
struct Event
{};
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& event);
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern SettingT<GameSettingCollection> sContractedDisease;  // src: PC_PDB_2019

int BSsprintf(char* buffer, size_t size, const char* format, ...);  // src: PC_PDB_2019

namespace SendHUDMessage
{
void ShowHUDMessage(const char* text, const char* sound, bool queue, bool playSound);  // src: PC_PDB_2019
}

BSTEventSource<ContractedDisease::Event>* ContractedDisease_QEventSource();

// src: PC_PDB_2019 0x140e07ed0
void CombatSpellApplySuccessCallback(MagicItem& arSpell, TESObjectREFR* apTarget, unsigned int)
{
    if (arSpell.GetSpellType() == MagicItem::kDisease && apTarget && apTarget == TESObjectREFR_pPlayerRefr)
    {
        char strmsg[512];
        const char* prefix = sContractedDisease.uValue.str;
        const char* spellName = arSpell.GetFullName();
        BSsprintf(strmsg, sizeof(strmsg), "%s %s.", prefix, spellName);
        SendHUDMessage::ShowHUDMessage(strmsg, nullptr, true, true);
        ContractedDisease_QEventSource()->Notify(ContractedDisease::Event());
    }
}
}   // namespace f4m_140e07ed0

// @f4 0x140e07fc0
// <lambda_2ed18b728d9d0a86ac7302e3fce2005d>::operator()   actor_combat.cpp:2329
namespace f4m_140e07fd0 {
uint64_t BGSObjectInstance_op_assign(uint64_t, uint64_t, uint32_t);

bool lambda_2ed18b72_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    const uint32_t value131 = *reinterpret_cast<const uint32_t*>(value61 + 0x38);
    if (!((value131 - 1) > 5)) {
        const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1);
        BGSObjectInstance_op_assign(value261, arg2, (value131 - 1));
    }
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value341);
    return value391 == static_cast<uint64_t>(0);
}
}   // namespace f4m_140e07fd0

// @f4 0x140e08280
// <lambda_f6564e63f8297b134410d9b3c3bc9223>::operator()   actor_combat.cpp:2871
namespace f4m_140e08290 {
extern float DAT_142c48d60; // the value used when the extra data is missing

struct BSReadWriteLock_140e08290
{
    void BSReadWriteLock_LockForRead() throw(); // locks for reading
    void BSReadWriteLock_UnlockRead() throw(); // unlocks for reading
    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker_140e08290
{
    ReadLocker_140e08290(BSReadWriteLock_140e08290* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~ReadLocker_140e08290()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }
    BSReadWriteLock_140e08290* lock;
};

struct FUN_140e08290_Extra
{
    uint8_t unk00[0x18];
    float   value; // 0x18
};

struct FUN_140e08290_ExtraList
{
    FUN_140e08290_Extra* BaseExtraList_GetExtraData(uint8_t type) throw(); // finds the extra data of a type
    uint8_t data[0x18];
};

// src: Bethesda's ExtraDataList (the list at 0x08, its lock at 0x20)
struct FUN_140e08290_Data
{
    uint64_t                  unk00;
    FUN_140e08290_ExtraList   list; // 0x08
    BSReadWriteLock_140e08290 lock; // 0x20
};

struct FUN_140e08290_Item
{
    uint8_t             unk00[0x18];
    FUN_140e08290_Data* extra; // 0x18
};

// Reasoned: a visitor that remembers the index of the item with the largest type-0x25 value.
struct FUN_140e08290_FindBest
{
    float*    best;      // 0x00
    uint32_t* bestIndex; // 0x08
    uint32_t* index;     // 0x10

    int32_t lambda_f6564e63_op_call(FUN_140e08290_Item* item);
};

int32_t FUN_140e08290_FindBest::lambda_f6564e63_op_call(FUN_140e08290_Item* item)
{
    FUN_140e08290_Data*  data = item->extra;
    FUN_140e08290_Extra* found;
    {
        ReadLocker_140e08290 locker(&data->lock);
        found = data->list.BaseExtraList_GetExtraData(0x25);
    }
    float value = found ? found->value : DAT_142c48d60;
    if (value > *best)
    {
        *best = value;
        *bestIndex = *index;
    }
    ++*index;
    return 1;
}
}   // namespace f4m_140e08290

// @f4 0x140e08580
// <lambda_5eaa2077d2e58be8607e5e5b2560b811>::operator()   actor_combat.cpp:3215
namespace f4m_140e08590 {
// Evaluates the animation channel and returns its value.  src: traced callee
extern "C" float CombatUtilities_CalculateItemDPS(void* pOwner, void* pArg, int32_t iFlags,
                               void* pContext);

// The object wiring the value pointer, the owner and the context.  src:
// reasoned name
struct Self {
    void* m_pValue00;    // +0x00
    void* m_pOwner08;    // +0x08
    void* m_pContext10;  // +0x10
};

// Adds the evaluated channel value to the accumulator.  src: reasoned name
//
// The accumulator pointer is kept in rbx across the call, and eax is set to 1
// before the add/store so the function returns true.
int lambda_5eaa2077_op_call(Self* self, void* pArg)
{
    float* pValue = (float*)self->m_pValue00;

    *pValue += CombatUtilities_CalculateItemDPS(self->m_pOwner08, pArg, 0,
                             *(void**)self->m_pContext10);

    return 1;
}
}   // namespace f4m_140e08590

// @f4 0x140e088f0
// StopActorAttack   actor_combat.cpp:4123
namespace f4m_140e08900 {
class BGSAction;
class BGSEquipIndex { public: unsigned int uiIndex; };
enum ATTACK_STATE_ENUM { ATTACK_STATE_NONE = 0 };
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* pString;
};

class BGSDefaultObjectManager
{
public:
    char pad0[0x20];
    BGSAction* pObjectArray[1];
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: RTTI
class __declspec(novtable) ActionInput
{
public:
    enum ACTIONPRIORITY { kPriority0, kPriority1, kPriority2 };
    struct Data
    {
        union { float fData; int iData; unsigned int uiData; };
    };

    virtual ~ActionInput() throw();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData) throw();

    void* spRef;
    void* spTargetRef;
    BGSAction* pAction;
    int ePriority;
    Data ActionData;
};

struct ActionOutput
{
    ActionOutput() throw() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}

    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    void* pSequence;
    const void* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData) throw()
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData), uiFlags(0)
    {
    }

    ~BGSActionData() throw() {}

    unsigned int uiFlags;
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData) throw()
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData)
    {
    }

    virtual bool DoIt() throw();
};

extern const BGSActionData TESActionData_vtable[];
extern const BGSActionData BGSActionData_vtable[];

// src: PC_PDB_2019 0x140e08900
void StopActorAttack(Actor* apActor, BGSEquipIndex aEquipIndex, ATTACK_STATE_ENUM aeAttackState)
{
    int object;
    if ((unsigned)(aeAttackState - 8) <= 2)
        object = 0x28;
    else if ((unsigned)(aeAttackState - 15) <= 2)
        object = 0x27;
    else
        return;

    ActionInput::Data data;
    data.uiData = aEquipIndex.uiIndex;
    BGSDefaultObjectManager& objMgr = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
    BGSAction* pAction = objMgr.pObjectArray[object];
    TESActionData actionData(ActionInput::kPriority2, apActor, pAction, 0, data);
    actionData.DoIt();
}
}   // namespace f4m_140e08900

// @f4 0x140e089f0
// <lambda_193bef10fb170070f3c9e94fa8f835ae>::operator()   actor_combat.cpp:4146
namespace f4m_140e08a00 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void StopActorAttack_f(unsigned __int64, unsigned int, unsigned int);

unsigned int lambda_193bef10_op_call(Object* apThis, unsigned int auiArg1, void*, unsigned int auiArg3)
{
	StopActorAttack_f(apThis->u0, (unsigned int)auiArg3, (unsigned int)auiArg1);
	return 1;
}
}   // namespace f4m_140e08a00

// @f4 0x140e08b30
// <lambda_1d8407455a861835486df9a00a23daee>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e08b40 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1d840745_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e08b40

// @f4 0x140e08d00
// <lambda_6872377f295ba9eeb0a0d0a0d77646cb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e08d10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6872377f_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e08d10

// @f4 0x140e08e80
// <lambda_de5c96e45eccdf9a62c61fb94eed599a>::operator()   aiprocess.h:1453
namespace f4m_140e08e90 {
uint64_t BGSObjectInstance_op_assign(uint64_t);

bool lambda_de5c96e4_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    const uint32_t value131 = *reinterpret_cast<const uint32_t*>(value91 + 0x38);
    if (!((value131 - 1) > 5)) {
        const uint64_t value231 = *reinterpret_cast<const uint64_t*>(value61);
        BGSObjectInstance_op_assign(value231);
    }
    const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value61);
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value311);
    return value361 == static_cast<uint64_t>(0);
}
}   // namespace f4m_140e08e90

// @f4 0x140e093e0
// <lambda_8b7375a5ad1fb3e69a3dca97ce445bcf>::operator()   actor.h:3135
namespace f4m_140e093f0 {
struct FlagHolder
{
    uint8_t flag;
};

struct Outer
{
    FlagHolder* holder;
    void** target;
};

struct Record
{
    uint8_t unknown000[0x38];
    uint32_t value;
};

struct Source
{
    uint8_t unknown000[0x18];
    uint32_t index;
    uint8_t unknown01c[4];
    Record* record;
};

extern "C" void StopActorAttack_f(void* target, uint32_t index);

uint32_t lambda_8b7375a5_op_call(Outer* outer, Source* source)
{
    FlagHolder* holder = outer->holder;
    Record* record = source->record;
    uint32_t value = record->value;
    int enabled = (holder->flag != 0 || value - 1 <= 5) ? 1 : 0;
    holder->flag = (uint8_t)enabled;
    if (value != 0)
        StopActorAttack_f(*outer->target, source->index);
    return 1;
}
}   // namespace f4m_140e093f0

// @f4 0x140e094b0
// <lambda_ec6ee90b257a2b2c5187ec43698ddc1f>::operator()   aiprocess.h:1441
namespace f4m_140e094c0 {
// Callee: refcounted pointer assignment (object/counter pair).  src: call target 0x1402f7c20
struct RefPtr {
    void* object;
    void* counter;
};

void BGSObjectInstance_op_assign(RefPtr* dst, RefPtr* src);

// A form-like record: the discriminator at offset 0 and the one compared at offset 0x1a.
struct FormInfo {
    uint8_t kind;
    uint8_t reserved[0x19];
    uint8_t matchKind;
};

// Holder of the refcounted slot managed by this routine.
struct RefCell {
    RefPtr* slot;
};

struct Arg1 {
    FormInfo* info;
    RefCell** cell;
};

struct RangeInfo {
    uint8_t reserved[0x38];
    uint32_t selector;
};

struct Arg2 {
    RefPtr ref;
    uint8_t reserved[0x10];
    RangeInfo* range;
};

// lambda_ec6ee90b_op_call: compared discriminators decide whether the refcounted slot is rebound.
int lambda_ec6ee90b_op_call(Arg1* a, Arg2* b)
{
    FormInfo* left = a->info;
    FormInfo* right = (FormInfo*)b->ref.object;
    if (right->matchKind == left->kind)
    {
        RefCell* cell = *a->cell;
        uint32_t selector = b->range->selector - 1;
        if (selector <= 5)
            BGSObjectInstance_op_assign(cell->slot, &b->ref);

        return cell->slot->object == nullptr;
    }
    return 1;
}
}   // namespace f4m_140e094c0

// @f4 0x140e09860
// <lambda_747b3f9ca05c711e12408bbdc7d95218>::<lambda_747b3f9ca05c711e12408bbdc7d95218>   aiprocess.h:1453
namespace f4m_140e09870 {
void* lambda_747b3f9c_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140e09870

// @f4 0x140e098c0
// <lambda_aacee7fb58c27798a82d7acdfdb5180f>::<lambda_aacee7fb58c27798a82d7acdfdb5180f>   aiprocess.h:1453
namespace f4m_140e098d0 {
void* lambda_aacee7fb_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140e098d0

// @f4 0x140e09940
// <lambda_26e7295b7f4d5a22e4ff729d1ecbc610>::<lambda_26e7295b7f4d5a22e4ff729d1ecbc610>   aiprocess.h:1453
namespace f4m_140e09950 {
void* lambda_26e7295b_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140e09950

// @f4 0x140e09950
// <lambda_26e7295b7f4d5a22e4ff729d1ecbc610>::operator()   aiprocess.h:1453
namespace f4m_140e09960 {
struct Entry_140e09960
{
    char pad00[0x38];
    uint32_t type;                  // 0x38
};

struct Item_140e09960
{
    char pad00[0x18];
    uint32_t id;                    // 0x18
    uint32_t pad1c;
    Entry_140e09960* entry;         // 0x20
};

struct Target_140e09960;
void StopActorAttack_f(Target_140e09960* target, uint32_t id);

struct Captures_140e09960
{
    bool* found;                    // 0x00
    Target_140e09960** target;      // 0x08
};

struct Visitor_140e09960
{
    Captures_140e09960* captures;

    int lambda_26e7295b_op_call(Item_140e09960* item);
};

int Visitor_140e09960::lambda_26e7295b_op_call(Item_140e09960* item)
{
    uint32_t type = item->entry->type;
    Captures_140e09960* c = captures;
    bool* found = c->found;
    *found = *found || (type - 1) <= 5;
    if (type)
        StopActorAttack_f(*c->target, item->id);
    return true;
}
}   // namespace f4m_140e09960

// @f4 0x140e09c80
// <lambda_b467c6d88bbb32418b754d7cc26e71cf>::operator()   aiprocess.h:1441
namespace f4m_140e09c90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    Object3* m0;
    Object5* m8;
};

struct Object2
{
    Object4* m0;
    uint8_t pad8[0x10];
    int m18;
    uint8_t pad1c[0x4];
    Object7* m20;
};

struct Object3
{
    unsigned char m0;
};

struct Object4
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    Object8* m0;
    Object9* m8;
};

struct Object7
{
    uint8_t pad0[0x38];
    int m38;
};

struct Object8
{
    unsigned char m0;
};

struct Object9
{
    void* m0;
};

extern "C" void StopActorAttack_f(void*, int, int, void*);

int lambda_b467c6d8_op_call(Object* apArg1, Object2* apArg2)
{
    if (apArg2->m0->m1a == apArg1->m0->m0)
    {
        Object6* value3 = apArg1->m8->m0;
        Object8* value4 = value3->m0;
        int value2 = apArg2->m20->m38;
        int value;
        if (value4->m0 == 0 && ((unsigned int)(value2 - 1)) > 5)
        {
            value = 0;
        }
        else
        {
            value = 1;
        }
        (&value4->m0)[0] = value;
        if (value2 != 0)
        {
            StopActorAttack_f(value3->m8->m0, apArg2->m18, value2, value3);
        }
    }
    return 1;
}
}   // namespace f4m_140e09c90

// @f4 0x140e09e80
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_5eaa2077d2e58be8607e5e5b2560b811> >   bstarray.h:712
#pragma push_macro("BGSObjectInstance_140e09e90")
#pragma push_macro("CombatUtilities_140e09e90")
namespace f4m_140e09e90 {
// BSTArray<EquippedItem_140e09e90,BSTArrayHeapAllocator>::ForEach<<lambda_5eaa2077d2e58be8607e5e5b2560b811> >
// addr: 0x140e09e90
// src: public symbol name, PC_PDB_2019 0x140e09e90
#define CombatUtilities_140e09e90 CombatUtilities
#define BGSObjectInstance_140e09e90 BGSObjectInstance

class Actor;
class TESForm;
class BGSObjectInstance_140e09e90 { public: TESForm* pObject; void* pInstanceData; };

class CombatUtilities_140e09e90
{
public:
    static float CalculateItemDPS(Actor* apActor, const BGSObjectInstance_140e09e90& arInstance, TESForm* apAmmo, Actor* apTarget);
};

struct EquippedItem_140e09e90
{
    BGSObjectInstance_140e09e90 kItem;
    char pad[0x18];
};

namespace BSContainer { enum ForEachResult_140e09e90 { kStop = 0, kContinue = 1 }; }

// lambda captures: [&fTotalDPS, pActor, &pTarget]
struct Lambda_140e09e90
{
    float* pTotalDPS;
    Actor* pActor;
    Actor** ppTarget;
    BSContainer::ForEachResult_140e09e90 operator()(const EquippedItem_140e09e90& arItem) const
    {
        *pTotalDPS += CombatUtilities_140e09e90::CalculateItemDPS(pActor, arItem.kItem, 0, *ppTarget);
        return BSContainer::kContinue;
    }
};

struct EquippedItemArray_140e09e90
{
    EquippedItem_140e09e90* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;

    class iterator_140e09e90
    {
    public:
        explicit iterator_140e09e90(const EquippedItem_140e09e90* apCurrent = 0) : pCurrent(apCurrent) {}
        const EquippedItem_140e09e90& operator*() const { return *pCurrent; }
        iterator_140e09e90& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator_140e09e90& arOther) const { return pCurrent != arOther.pCurrent; }
    private:
        const EquippedItem_140e09e90* pCurrent;
    };

    iterator_140e09e90 begin() const
    {
        if (!uiSize)
            return iterator_140e09e90();
        return iterator_140e09e90(pData);
    }

    iterator_140e09e90 end() const
    {
        return iterator_140e09e90(uiSize ? pData + uiSize : 0);
    }

    BSContainer::ForEachResult_140e09e90 BSTArray_ForEach_2(Lambda_140e09e90& arFunctor) const;
};

BSContainer::ForEachResult_140e09e90 EquippedItemArray_140e09e90::BSTArray_ForEach_2(Lambda_140e09e90& arFunctor) const
{
    for (iterator_140e09e90 iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
    {
        if (arFunctor(*iter) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140e09e90
#pragma pop_macro("BGSObjectInstance_140e09e90")
#pragma pop_macro("CombatUtilities_140e09e90")

// @f4 0x140e09f10
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_6d3f1e982d87b5cf0043dd2ce2f630dd> >   bstarray.h:712
namespace f4m_140e09f20 {
// Index of an equip slot (0xFFFFFFFF = none).
struct BGSEquipIndex
{
    uint32_t index;
    BGSEquipIndex(const BGSEquipIndex& other) : index(other.index) {}
    BGSEquipIndex(uint32_t value) : index(value) {}
};

extern const BGSEquipIndex BGSEquipIndex_INVALID;

class TESForm
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;

    uint8_t GetEquipKind() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x2cf); }
};

struct EquippedItem
{
    TESForm* object;
    void* unk08;
    void* unk10;
    BGSEquipIndex equipIndex;
    uint32_t unk1c;
    void* unk20;
};

struct EquippedItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        EquippedItem* ptr;
        iterator(EquippedItem* p) : ptr(p) {}
        EquippedItem& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& o) const { return ptr != o.ptr; }
    };
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<EquippedItem*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<EquippedItem*>(data) + size); }
};

struct IndexCapture
{
    BGSEquipIndex* index;
};

// Stores the equip index of the first equipped item of the wanted form type.
struct FindEquipIndex
{
    const uint8_t* formType;
    IndexCapture* const* capture;

    int operator()(EquippedItem& item) const
    {
        if (item.object->formType == *formType)
        {
            IndexCapture* target = *capture;
            *target->index = static_cast<uint8_t>(item.object->GetEquipKind() - 7) <= 2 ? BGSEquipIndex(item.equipIndex) : BGSEquipIndex(BGSEquipIndex_INVALID);
            return target->index->index == 0xFFFFFFFF ? 1 : 0;
        }
        return 1;
    }
};

// Visits each equipped item until the visitor stops; returns the last visit result (1 = continue).
int BSTArray_ForEach_3(EquippedItemArray& items, const FindEquipIndex& visitor)
{
    int result = 1;
    for (EquippedItem& item : items)
    {
        result = visitor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e09f20

// @f4 0x140e09fc0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_6eaaeefbfc3c6e6f620e3809f75eb2f4> >   bstarray.h:712
namespace f4m_140e09fd0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// Read-only iterator over a BSTArray.
template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator(const T* apItem) : pItem(apItem) {}
    const T& operator*() const { return *pItem; }
    BSTArrayConstIterator& operator++() {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pItem != arOther.pItem; }

    const T* pItem;
};

// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(this->data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(this->data) + size); }
};

class TESForm {
public:
    uint8_t GetFormType() const { return cFormType; }

    uint8_t aUnknown[0x1a];
    uint8_t cFormType;
};

// The slot index an item is equipped in.
struct BGSEquipIndex {
    BGSEquipIndex(uint32_t auiIndex) : uiIndex(auiIndex) {}
    BGSEquipIndex(const BGSEquipIndex& arIndex) : uiIndex(arIndex.uiIndex) {}

    uint32_t uiIndex;
};

extern uint32_t BGSEquipIndex_INVALID;

struct BGSObjectInstance {
    bool operator==(const BGSObjectInstance& arInstance) const {
        return pObject == arInstance.pObject && pInstanceData == arInstance.pInstanceData;
    }

    TESForm* pObject;
    void* pInstanceData;
};

struct EquippedItem {
    BGSObjectInstance kItem;
    const void* pEquipSlot;
    BGSEquipIndex kEquipIndex;
    void* pData;
};

// The search of Actor::GetWeaponEquipIndex: stores the equip index of the item that holds the instance.
struct EquipIndexSearch {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const {
        *pResult = (!pInstance->pObject || *pInstance == arItem.kItem) ? arItem.kEquipIndex : BGSEquipIndex(BGSEquipIndex_INVALID);
        return pResult->uiIndex == 0xffffffff ? BSContainer::kContinue : BSContainer::kStop;
    }

    BGSEquipIndex* pResult;
    const BGSObjectInstance* pInstance;
};

// Runs the search on the equipped items of one form type.
struct EquipIndexFinder {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const {
        if (arItem.kItem.pObject->GetFormType() == *pFormType) {
            return (**ppSearch)(arItem);
        }
        return BSContainer::kContinue;
    }

    const uint8_t* pFormType;
    EquipIndexSearch* const* ppSearch;
};

// Calls the functor on every equipped item until it stops the walk.
// src: PC_PDB_2019 0x140e09fd0
BSContainer::ForEachResult BSTArray_ForEach_4(const BSTArray<EquippedItem>* apItems, const EquipIndexFinder& arFunctor) {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const EquippedItem& rItem : *apItems) {
        eResult = arFunctor(rItem);
        if (eResult != BSContainer::kContinue) {
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_140e09fd0

// @f4 0x140e0a230
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_b467c6d88bbb32418b754d7cc26e71cf> >   bstarray.h:712
namespace f4m_140e0a240 {
struct ActionTarget;
void StopActorAttack_f(ActionTarget* target, uint32_t entryId, uint32_t status);

struct EntryDescriptor
{
    void** dispatch;
    void* owner;
    uint32_t identifier;
    uint32_t flags;
    uint16_t revision;
    uint8_t category;
};

struct EntryState
{
    uint64_t stateData[7];
    uint32_t status;
};

struct Entry
{
    EntryDescriptor* descriptor;
    void* source;
    void* target;
    uint32_t identifier;
    EntryState* state;
};

struct EntryArray
{
    Entry* entries;
    size_t capacity;
    uint32_t count;

    Entry* Begin() const { return count == 0 ? 0 : entries; }
    Entry* End() const { return count == 0 ? 0 : entries + count; }
};

struct ScanResult
{
    bool* hasActiveEntry;
    ActionTarget** target;
};

struct EntryVisitor
{
    const uint8_t* category;
    ScanResult** result;

    void Visit(const Entry& entry) const
    {
        if (entry.descriptor->category == *category)
        {
            ScanResult* output = *result;
            const uint32_t status = entry.state->status;
            *output->hasActiveEntry = (*output->hasActiveEntry || status - 1 <= 5) ? 1 : 0;
            if (status)
                StopActorAttack_f(*output->target, entry.identifier, status);
        }
    }
};

uint32_t BSTArray_ForEach_6(const EntryArray* source, const EntryVisitor& visitor)
{
    Entry* current = source->Begin();
    Entry* end = source->End();

    for (; current != end; ++current)
        visitor.Visit(*current);
    return 1;
}
}   // namespace f4m_140e0a240

// @f4 0x140e0a360
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::ForEach<<lambda_bfc5a60933ab6b9fdfafbce36119cb2b> >   bstarray.h:712
namespace f4m_140e0a370 {
struct Item;
struct Context;

uint32_t lambda_bfc5a609_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_7(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_bfc5a609_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140e0a370

// @f4 0x140e0a470
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_d1f1d820f4d603b7f8daa68c376499ed> >   bstarray.h:712
namespace f4m_140e0a480 {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

struct EquippedItemData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t uiCategory;
};

struct EquippedItem
{
    TESForm* pObject;
    void* pInstanceData;
    void* pEquipSlot;
    uint32_t uiEquipIndex;
    uint32_t uiPad1C;
    EquippedItemData* pData;
};

extern "C" BSContainer::ForEachResult lambda_7ef71a16_op_call(void* apCallback, uint32_t auiCategory, const EquippedItem* apItem, uint32_t auiEquipIndex);

struct EquippedItemOuterCapture
{
    bool* pbHasMatchingCategory;
    void* pCallback;
};

struct EquippedItemLambda
{
    const uint8_t* pExpectedFormType;
    EquippedItemOuterCapture** ppOuter;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == *pExpectedFormType)
        {
            EquippedItemOuterCapture* pOuter = *ppOuter;
            uint32_t uiCategory = arItem.pData->uiCategory;
            bool* pbFlag = pOuter->pbHasMatchingCategory;
            *pbFlag = *pbFlag || (uiCategory >= 1 && uiCategory <= 6);

            if (uiCategory != 0)
                return lambda_7ef71a16_op_call(pOuter->pCallback, uiCategory, &arItem, arItem.uiEquipIndex);
        }
        return BSContainer::FER_CONTINUE;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    BSContainer::ForEachResult ForEach(const EquippedItemLambda& functor) const;
};

// src: PC_PDB_2019 0x140e0a480
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach(const EquippedItemLambda& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::FER_CONTINUE)
            break;
    }
    return eResult;
}
}   // namespace f4m_140e0a480

// @f4 0x140e0a580
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_e04f30467662860a5a0c9295fbd50dfb> >   bstarray.h:712
namespace f4m_140e0a590 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cTESForm[0x1a];
    unsigned char cFormType;
};

class TBO_InstanceData;
class BGSEquipSlot;

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex(const BGSEquipIndex& arIndex) : uiIndex(arIndex.uiIndex) {}

    unsigned int uiIndex;
};

extern BGSEquipIndex BGSEquipIndex_INVALID;   // the invalid equip index

// The data kept with an equipped item (its value at 0x38 is the one this lambda compares).  src: offsets used here
struct EquippedItemData
{
    char cData[0x38];
    unsigned int uiValue;
};

// src: PC_PDB_2019 (EquippedItem, 40 bytes)
struct EquippedItem
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex kEquipIndex;
    EquippedItemData* spData;
};

// What the enclosing lambda in Actor_Combat.cpp captures: where the equip index goes, and the value to look for.
struct FindEquipIndexCaptures
{
    BGSEquipIndex& rEquipIndex;
    const unsigned int& ruiValue;
};

// The lambda in Actor_Combat.cpp that finds the equip index of the equipped item of a type with the value.
class lambda_e04f30467662860a5a0c9295fbd50dfb
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == rcFormType)
        {
            const FindEquipIndexCaptures* pCaptures = rpCaptures;
            pCaptures->rEquipIndex = arItem.spData->uiValue == pCaptures->ruiValue ? arItem.kEquipIndex : BGSEquipIndex(BGSEquipIndex_INVALID);
            return pCaptures->rEquipIndex.uiIndex == 0xffffffff ? BSContainer::Continue : BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    const unsigned char& rcFormType;
    const FindEquipIndexCaptures* const& rpCaptures;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140e0a590
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<EquippedItem>::ForEach<lambda_e04f30467662860a5a0c9295fbd50dfb>(
    const lambda_e04f30467662860a5a0c9295fbd50dfb& functor) const;
}   // namespace f4m_140e0a590

// @f4 0x140e0a800
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_ec6ee90b257a2b2c5187ec43698ddc1f> >   bstarray.h:712
namespace f4m_140e0a810 {
struct EntryKind
{
    uint8_t GetKind() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x1A); }
};

struct EntryState
{
    uint32_t GetState() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x38); }
};

// 40-byte entry.
struct ListedEntry
{
    EntryKind* kind;
    void* unk08;
    void* unk10;
    void* unk18;
    EntryState* state;
};

struct ResultSlot
{
    void* object;
};

struct ResultHolder
{
    ResultSlot* slot;
};

void BGSObjectInstance_op_assign(ResultSlot* slot, ListedEntry* entry);

// Captured state of the visitor: the kind to match and the holder of the result slot.
struct EntryVisitor
{
    const uint8_t* kind;
    ResultHolder** holder;

    int operator()(ListedEntry& entry) const
    {
        if (entry.kind->GetKind() == *kind)
        {
            ResultHolder* target = *holder;
            if (entry.state->GetState() - 1 <= 5)
                BGSObjectInstance_op_assign(target->slot, &entry);
            return target->slot->object == 0;
        }
        return 1;
    }
};

struct ListedEntryArray
{
    ListedEntry* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    ListedEntry* begin() { return size == 0 ? 0 : data; }
    ListedEntry* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_10(const EntryVisitor& visitor);
};

// Visits the entries until the visitor asks to stop.
int ListedEntryArray::BSTArray_ForEach_10(const EntryVisitor& visitor)
{
    int result = 1;
    for (ListedEntry& entry : *this)
    {
        result = visitor(entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e0a810

// @f4 0x140e0a960
// AIProcess::ForEachActorKnowledge<<lambda_affc49e4fbab7821860d2e1a9c33f52e> >   aiprocess.h:1725
namespace f4m_140e0a970 {
struct BSReadWriteLock140e0a970
{
    uint8_t data[0x10];
};

struct KnowledgeTarget140e0a970
{
    uint8_t pad00[0x20];
    float value;
};

struct KnowledgeEntry140e0a970
{
    uint8_t pad00[8];
    KnowledgeTarget140e0a970* target;
};

struct KnowledgeArray140e0a970
{
    KnowledgeEntry140e0a970* entries;
    uint8_t pad08[8];
    uint32_t count;
};

class AIProcess
{
public:
    uint8_t pad00[0x10];
    void* highProcess;

    void ForEachActorKnowledge_lambda_affc49e4fbab7821860d2e1a9c33f52e();
};

extern "C" BSReadWriteLock140e0a970* AIProcess_QKnowledgeLock(AIProcess* self) throw();
extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock140e0a970* lock) throw();
extern "C" KnowledgeArray140e0a970* AIProcess_QKnowledgeArray(AIProcess* self) throw();
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock140e0a970* lock) throw();

struct ReadLockGuard140e0a970
{
    BSReadWriteLock140e0a970* lock;

    ReadLockGuard140e0a970(BSReadWriteLock140e0a970* target) : lock(target)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ReadLockGuard140e0a970()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

static inline KnowledgeEntry140e0a970* KnowledgeBegin140e0a970(KnowledgeArray140e0a970* array, uint32_t count)
{
    KnowledgeEntry140e0a970* entries = 0;
    if (count)
        entries = array->entries;
    return entries;
}

static inline KnowledgeEntry140e0a970* KnowledgeEnd140e0a970(KnowledgeArray140e0a970* array, uint32_t count)
{
    KnowledgeEntry140e0a970* entries = 0;
    if (count)
        entries = array->entries + count;
    return entries;
}

// src: PC_PDB_2019 0x140e0a970
void AIProcess_ForEachActorKnowledge(AIProcess* self)
{
    if (!self->highProcess)
        return;

    ReadLockGuard140e0a970 guard(AIProcess_QKnowledgeLock(self));
    KnowledgeArray140e0a970* array = AIProcess_QKnowledgeArray(self);

    uint32_t count = array->count;
    KnowledgeEntry140e0a970* current = KnowledgeBegin140e0a970(array, count);
    KnowledgeEntry140e0a970* end = KnowledgeEnd140e0a970(array, count);

    for (; current != end; ++current)
        current->target->value = -3.402823466e+38f;
}
}   // namespace f4m_140e0a970

// @f4 0x140e0a9e0
// Actor::ForEachAttackState<<lambda_193bef10fb170070f3c9e94fa8f835ae> >   actor.h:3130
namespace f4m_140e0a9f0 {
struct Ref_140e0a9f0 {
    virtual void DeleteThis(int freeMem) {}
    long refCount;
};

struct Obj_140e0a9f0 {
    uint64_t f00;
    Ref_140e0a9f0* sp08;
    ~Obj_140e0a9f0() {
        Ref_140e0a9f0* p = sp08;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Functor_140e0a9f0 {
    uint8_t* flagPtr;
    void** arg;
};

struct Wrapper_140e0a9f0 {
    uint8_t* typePtr;
    Functor_140e0a9f0** fnPtr;
};

extern "C" {
extern uint32_t BGSEquipIndex_DEFAULT;
BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(void* proc);
void* __fastcall AIProcess_GetEquippedItemArray(void* proc);
int __fastcall BSTArray_ForEach_6(void* mh, Wrapper_140e0a9f0* w);
void __fastcall BGSObjectInstance_ctor(Obj_140e0a9f0* obj, uint32_t a, uint32_t b);
void __fastcall StopActorAttack_f(void* arg, uint32_t g, uint32_t bits);
}

class Actor_140e0a9f0 {
public:
    uint64_t f000[0x130 / 8];
    uint32_t f130;
    uint32_t f134;
    uint64_t f138[(0x300 - 0x138) / 8];
    void* proc;

    int __fastcall ForEachAttackState(void** arArg);
};

// src: PC_PDB_2019 0x140e0a9f0
int __fastcall Actor_140e0a9f0::ForEachAttackState(void** arArg) {
    uint8_t local70 = 0;
    Wrapper_140e0a9f0 w;
    Functor_140e0a9f0 fn;
    fn.flagPtr = &local70;
    fn.arg = arArg;
    Functor_140e0a9f0* pFn = &fn;
    uint8_t local78 = 0x2b;
    void* p = proc;
    int res;
    {
        BSAutoLock<BSSpinLock> guard(AIProcess_GetEquippedItemArrayLock(p));
        void* mh = AIProcess_GetEquippedItemArray(p);
        if (mh) {
            w.typePtr = &local78;
            w.fnPtr = &pFn;
            res = BSTArray_ForEach_6(mh, &w);
        } else {
            res = 1;
        }
    }
    if (res == 1 && !local70 && (f130 & 0xe000000) != 0) {
        Obj_140e0a9f0 obj;
        BGSObjectInstance_ctor(&obj, 0, 0);
        StopActorAttack_f(*arArg, BGSEquipIndex_DEFAULT, (f130 >> 0x19) & 7);
        return 1;
    }
    return res;
}
}   // namespace f4m_140e0a9f0

// @f4 0x140e0ac80
// Actor::ForEachAttackState<<lambda_7ef71a16ea91ad4a432ce65b65d322a3> >   actor.h:3130
namespace f4m_140e0ac90 {
struct Ref_140e0ac90 {
    virtual void DeleteThis(int freeMem) {}
    long refCount;
};

struct Obj_140e0ac90 {
    uint64_t f00;
    Ref_140e0ac90* sp08;
    ~Obj_140e0ac90() {
        Ref_140e0ac90* p = sp08;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Functor_140e0ac90 {
    uint8_t* flagPtr;
    void* arg;
};

struct Wrapper_140e0ac90 {
    uint8_t* typePtr;
    Functor_140e0ac90** fnPtr;
};

extern "C" {
extern uint32_t BGSEquipIndex_DEFAULT;
BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(void* proc);
void* __fastcall AIProcess_GetEquippedItemArray(void* proc);
int __fastcall BSTArray_ForEach_11(void* mh, Wrapper_140e0ac90* w);
void __fastcall BGSObjectInstance_ctor(Obj_140e0ac90* obj, uint32_t a, uint32_t b);
int __fastcall lambda_7ef71a16_op_call(void* arg, uint32_t bits, Obj_140e0ac90* obj, uint32_t g);
}

class Actor_140e0ac90 {
public:
    uint64_t f000[0x130 / 8];
    uint32_t f130;
    uint32_t f134;
    uint64_t f138[(0x300 - 0x138) / 8];
    void* proc;

    int __fastcall ForEachAttackState(void* arArg);
};

// src: PC_PDB_2019 0x140e0ac90
int __fastcall Actor_140e0ac90::ForEachAttackState(void* arArg) {
    uint8_t local70 = 0;
    Wrapper_140e0ac90 w;
    Functor_140e0ac90 fn;
    fn.flagPtr = &local70;
    fn.arg = arArg;
    Functor_140e0ac90* pFn = &fn;
    uint8_t local78 = 0x2b;
    void* p = proc;
    int res;
    {
        BSAutoLock<BSSpinLock> guard(AIProcess_GetEquippedItemArrayLock(p));
        void* mh = AIProcess_GetEquippedItemArray(p);
        if (mh) {
            w.typePtr = &local78;
            w.fnPtr = &pFn;
            res = BSTArray_ForEach_11(mh, &w);
        } else {
            res = 1;
        }
    }
    if (res == 1 && !local70 && (f130 & 0xe000000) != 0) {
        Obj_140e0ac90 obj;
        BGSObjectInstance_ctor(&obj, 0, 0);
        res = lambda_7ef71a16_op_call(arArg, (f130 >> 0x19) & 7, &obj, BGSEquipIndex_DEFAULT);
    }
    return res;
}
}   // namespace f4m_140e0ac90

// @f4 0x140e0b210
// TESEnchantableForm::ForEachEnchantingOnForm<<lambda_bfc5a60933ab6b9fdfafbce36119cb2b> >   tesenchantableform.h:84
namespace f4m_140e0b220 {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* ExtraDataList_GetInstanceData(Owner* owner);
void* ExtraDataList_GetEnchantment(Owner* owner);
void BSTArray_ForEach_7(void* target, Output* output);
void lambda_bfc5a609_op_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = ExtraDataList_GetInstanceData(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                BSTArray_ForEach_7(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = ExtraDataList_GetEnchantment(owner);
        }
        lambda_bfc5a609_op_call(output, value);
    }
}
}   // namespace f4m_140e0b220

// @f4 0x140e0b7c0
// AIProcess::ForEachEquippedItem<<lambda_747b3f9ca05c711e12408bbdc7d95218> >   aiprocess.h:1438
namespace f4m_140e0b7d0 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach_13(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_8(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach_13(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140e0b7d0

// @f4 0x140e0b870
// AIProcess::ForEachEquippedItem<<lambda_88af0a14f43ea018da4bada82a0c40eb> >   aiprocess.h:1438
namespace f4m_140e0b880 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach_3(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_9(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach_3(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140e0b880

// @f4 0x140e0b920
// AIProcess::ForEachEquippedItem<<lambda_aacee7fb58c27798a82d7acdfdb5180f> >   aiprocess.h:1438
namespace f4m_140e0b930 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach_9(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_10(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach_9(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140e0b930

// @f4 0x140e0b9d0
// AIProcess::ForEachEquippedItem<<lambda_ac80c29998f9562f0f9ad8132f34948f> >   aiprocess.h:1438
namespace f4m_140e0b9e0 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach_11(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_11(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach_11(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140e0b9e0

// @f4 0x140e0bb70
// AIProcess::ForEachEquippedItem<<lambda_de5c96e45eccdf9a62c61fb94eed599a> >   aiprocess.h:1438
namespace f4m_140e0bb80 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach_10(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_12(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach_10(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140e0bb80

// @f4 0x140e0c020
// AIProcess::ForEachEquippedWeapon<<lambda_8b7375a5ad1fb3e69a3dca97ce445bcf> >   aiprocess.h:1452
namespace f4m_140e0c030 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e0c030 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_ForEach_6(void*, void**);

int AIProcess_ForEachEquippedWeapon_7(Rel140e0c030* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e0c030* obj = (Rel140e0c030*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_ForEach_6(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140e0c030

// @f4 0x140e0c0e0
// AIProcess::ForEachEquippedWeapon<<lambda_9b50db13c4c3ba0cece1603d6ef1667b> >   aiprocess.h:1452
namespace f4m_140e0c0f0 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e0c0f0 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_ForEach_12(void*, void**);

int AIProcess_ForEachEquippedWeapon_9(Rel140e0c0f0* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e0c0f0* obj = (Rel140e0c0f0*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_ForEach_12(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140e0c0f0

// @f4 0x140e0c180
// AIProcess::ForEachEquippedWeapon<<lambda_ec6e9f4f7bfb5238b8b2817547a9049c> >   aiprocess.h:1452
namespace f4m_140e0c190 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e0c190 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_ForEach_11(void*, void**);

int AIProcess_ForEachEquippedWeapon_10(Rel140e0c190* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e0c190* obj = (Rel140e0c190*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_ForEach_11(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140e0c190

// @f4 0x140e0c220
// AIProcess::ForEachEquippedWeapon<<lambda_eebc02126c762a4c8f3e9b3221a96dfa> >   aiprocess.h:1452
namespace f4m_140e0c230 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e0c230 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_ForEach_5(void*, void**);

int AIProcess_ForEachEquippedWeapon_11(Rel140e0c230* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e0c230* obj = (Rel140e0c230*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_ForEach_5(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140e0c230

// @f4 0x140e0c2c0
// AIProcess::ForEachEquippedWeapon<<lambda_fae163dd463086b38ee97dc5ac2cc69e> >   aiprocess.h:1452
namespace f4m_140e0c2d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e0c2d0 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_ForEach_13(void*, void**);

int AIProcess_ForEachEquippedWeapon_12(Rel140e0c2d0* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e0c2d0* obj = (Rel140e0c2d0*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_ForEach_13(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140e0c2d0

// @f4 0x140e0d350
// SweepAttackFunctor::operator()   actor_combat.cpp:823
namespace f4m_140e0d360 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);
extern "C" float CombatUtilities_GetAttackerTargetExtents(void* a, void* b);
extern "C" float CombatUtilities_CalculateMeleeDistanceSquared(void* a, void* b);
extern "C" bool CombatUtilities_IsTargetWithinStrikeAngle(void* a, void* b, void* c, float d, void* e, uint8_t f);
extern "C" void Actor_CombatHit(void* a, void* b, uint32_t c, uint32_t d);
extern "C" float DAT_143725f40;

struct Cls_140e0d360 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    float unk1c;
};

struct RefCounted_140e0d360 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" char SweepAttackFunctor_op_call(Cls_140e0d360* self, void* arg)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(arg, &result);
    void* rsi = self->unk00;
    void* rbx = result;
    if (rsi != nullptr) {
        if (rbx != nullptr) {
            if (rbx != self->unk08) {
                float d = CombatUtilities_GetAttackerTargetExtents(rsi, rbx);
                float dist = CombatUtilities_CalculateMeleeDistanceSquared(rsi, rbx);
                float limit = d + self->unk1c;
                limit = limit * limit;
                if (!(dist > limit)) {
                    void* r8 = self->unk10;
                    void* rcx = self->unk00;
                    bool ok = CombatUtilities_IsTargetWithinStrikeAngle(rcx, rbx, r8, DAT_143725f40, nullptr, 1);
                    if (ok) {
                        Actor_CombatHit(self->unk00, rbx, self->unk18, 0);
                    }
                }
            }
        }
    }
    if (rbx != nullptr) {
        RefCounted_140e0d360* rc = reinterpret_cast<RefCounted_140e0d360*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_140e0d360

// @f4 0x140e0d440
// `anonymous namespace'::hknpBSIgnorePoseBoundForActorsInFurnitureCollector::`scalar deleting destructor'
namespace f4m_140e0d450 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBSIgnorePoseBoundForActorsInFurnitureCollector_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0xa0));
  }
  return argument1;
}
}   // namespace f4m_140e0d450

// @f4 0x140e0e7d0
// `anonymous namespace'::hknpBSIgnorePoseBoundForActorsInFurnitureCollector::addHit   actor_combat.cpp:3363
namespace f4m_140e0e7e0 {
// Layouts below carry only what addHit needs; offsets are real, names marked "Unknown" are unidentified.

struct hknpBodyId
{
    int32_t m_serialAndIndex;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        uint32_t m_shapeKey;
        uint16_t m_shapeMaterialId;
        uint32_t m_shapeCollisionFilterInfo;
        uint64_t m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint32_t m_queryType;  // hknpCollisionQueryType::Enum
    hkPadSpu<hkUint32> m_hitResult;
};

class hknpBody
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    uint64_t uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    hknpBodyId m_id;
    uint32_t uiUnknown64;
    uint64_t uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // Scoped read access; the helper name is a guess (inlined, no out-of-line copy found).
    struct ReadScope
    {
        ReadScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadScope() { m_check.releaseReadAccess(); }
        hknpThreadSafetyCheck& m_check;
    };
};

class hknpBSWorld
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18;
    hknpBody* m_bodies;
    uint64_t uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50;
    uint64_t uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80;
    uint64_t uiUnknown88, uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0;
    uint64_t uiUnknownB8, uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0;
    uint64_t uiUnknownE8, uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110;
    uint64_t uiUnknown118, uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140;
    uint64_t uiUnknown148, uiUnknown150, uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170;
    uint64_t uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0;
    uint64_t uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0;
    uint64_t uiUnknown1D8, uiUnknown1E0, uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200;
    uint64_t uiUnknown208, uiUnknown210, uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230;
    uint64_t uiUnknown238, uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260;
    uint64_t uiUnknown268, uiUnknown270, uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290;
    uint64_t uiUnknown298, uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0;
    uint64_t uiUnknown2C8, uiUnknown2D0, uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0;
    uint64_t uiUnknown2F8, uiUnknown300, uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320;
    uint64_t uiUnknown328, uiUnknown330, uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350;
    uint64_t uiUnknown358, uiUnknown360, uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380;
    uint64_t uiUnknown388, uiUnknown390, uiUnknown398, uiUnknown3A0, uiUnknown3A8, uiUnknown3B0;
    uint64_t uiUnknown3B8, uiUnknown3C0, uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0;
    uint64_t uiUnknown3E8, uiUnknown3F0, uiUnknown3F8, uiUnknown400, uiUnknown408, uiUnknown410;
    uint64_t uiUnknown418, uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438, uiUnknown440;
    uint64_t uiUnknown448, uiUnknown450, uiUnknown458, uiUnknown460, uiUnknown468, uiUnknown470;
    uint64_t uiUnknown478, uiUnknown480, uiUnknown488, uiUnknown490, uiUnknown498, uiUnknown4A0;
    uint64_t uiUnknown4A8, uiUnknown4B0, uiUnknown4B8, uiUnknown4C0, uiUnknown4C8, uiUnknown4D0;
    uint64_t uiUnknown4D8, uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8, uiUnknown500;
    uint64_t uiUnknown508, uiUnknown510, uiUnknown518, uiUnknown520, uiUnknown528, uiUnknown530;
    uint64_t uiUnknown538, uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558, uiUnknown560;
    uint64_t uiUnknown568, uiUnknown570, uiUnknown578, uiUnknown580, uiUnknown588, uiUnknown590;
    uint64_t uiUnknown598, uiUnknown5A0, uiUnknown5A8, uiUnknown5B0, uiUnknown5B8, uiUnknown5C0;
    uint64_t uiUnknown5C8, uiUnknown5D0, uiUnknown5D8, uiUnknown5E0, uiUnknown5E8, uiUnknown5F0;
    uint64_t uiUnknown5F8, uiUnknown600, uiUnknown608, uiUnknown610, uiUnknown618, uiUnknown620;
    uint64_t uiUnknown628, uiUnknown630, uiUnknown638, uiUnknown640, uiUnknown648, uiUnknown650;
    uint64_t uiUnknown658, uiUnknown660, uiUnknown668, uiUnknown670, uiUnknown678, uiUnknown680;
    uint64_t uiUnknown688;
    hknpThreadSafetyCheck m_threadSafetyCheck;

    // Inlined body lookup under the world's read-access check (name is a guess).
    const hknpBody& getBody(hknpBodyId id)
    {
        hknpThreadSafetyCheck::ReadScope kScope(m_threadSafetyCheck);
        return m_bodies[id.m_serialAndIndex];
    }
};

class TESForm
{
public:
    virtual ~TESForm();
    uint64_t uiUnknown08, uiUnknown10;
    uint16_t uiUnknown18;
    uint8_t cFormType;
    uint8_t ucUnknown1B;
    uint32_t uiUnknown1C;
};

class TESObjectREFR : public TESForm
{
public:
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;
    uint64_t uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
    uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8;
    uint64_t uiUnknownB0, uiUnknownB8, uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8;
    uint64_t uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint64_t uiUnknown08, uiUnknown10;
};

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0  // enumerator name guessed
};

class ActorState
{
public:
    // Slots 0x00-0x110 are not identified here.
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

protected:
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE eState);  // +118, ActorState::SetSitSleepState forwards here
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;      // +120, Actor::DoGetSitSleepState

public:
    uint64_t uiUnknown08;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& body);
};

class AIProcess
{
public:
    bhkNPCollisionObject* GetPoseBound() const;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    uint64_t uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150, uiUnknown158, uiUnknown160;
    uint64_t uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190;
    uint64_t uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0;
    uint64_t uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0, uiUnknown1E8, uiUnknown1F0;
    uint64_t uiUnknown1F8, uiUnknown200, uiUnknown208, uiUnknown210, uiUnknown218, uiUnknown220;
    uint64_t uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240, uiUnknown248, uiUnknown250;
    uint64_t uiUnknown258, uiUnknown260, uiUnknown268, uiUnknown270, uiUnknown278, uiUnknown280;
    uint64_t uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0, uiUnknown2A8, uiUnknown2B0;
    uint64_t uiUnknown2B8, uiUnknown2C0, uiUnknown2C8;
    uint32_t m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    void* pEditorLocation;
    AIProcess* pCurrentProcess;
};

namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& world, hknpBodyId id);
}

class hknpClosestHitCollector
{
public:
    virtual ~hknpClosestHitCollector();
    virtual void __first_virtual_table_function__();
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    uint64_t uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    uint64_t uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    uint64_t uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    hknpBSWorld* m_world;
};

namespace {

class hknpBSIgnorePoseBoundForActorsInFurnitureCollector : public hknpClosestHitCollector
{
public:
    virtual void addHit(const hknpCollisionResult& hit);
};

// src: PC_PDB_2019 0x140e0e7e0
void hknpBSIgnorePoseBoundForActorsInFurnitureCollector::addHit(const hknpCollisionResult& hit)
{
    if ((hit.m_hitBodyInfo.m_shapeCollisionFilterInfo & 0x7f) == 8)
    {
        const hknpBody& body = m_world->getBody(hit.m_hitBodyInfo.m_bodyId);
        TESObjectREFR* pRef = TESHavokUtilities::FindBodyIdRef(*m_world, body.m_id);
        if (pRef)
        {
            Actor* pActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
            if (pActor)
            {
                bhkNPCollisionObject* pPoseBound = pActor->pCurrentProcess ? pActor->pCurrentProcess->GetPoseBound() : 0;
                bhkNPCollisionObject* pHitObject = bhkNPCollisionObject::Getbhk(body);
                if (pHitObject && pHitObject == pPoseBound && pActor->GetSitSleepState() != SIT_SLEEP_STATE_NORMAL)
                    return;
            }
        }
    }
    hknpClosestHitCollector::addHit(hit);
}

}
}   // namespace f4m_140e0e7e0

// @f4 0x142aa6c90
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstscattertable.h:163
namespace f4m_142aa6ca0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa6ca0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142aa6ca0

// @f4 0x142aa6d20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aa6d30 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142aa6d30

// @f4 0x142aa6d30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa6d40 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142aa6d40

// @f4 0x142bdea30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bdea40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bdea40

// @f4 0x142bdea40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bdea50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bdea50
