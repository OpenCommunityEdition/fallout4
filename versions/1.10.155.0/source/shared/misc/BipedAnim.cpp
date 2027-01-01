#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include <emmintrin.h>
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include <new>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include "NiPoint4.h"
#include <stdint.h>
#include <string.h>
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x1401bd4d0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1401bd4e0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1401bd4e0

// @f4 0x1401bd4f0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1401bd500 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1401bd500

// @f4 0x1401bd530
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1401bd540 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1401bd540

// @f4 0x1401bd540
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401bd550 {
struct Form;
struct FormIndex;

struct FormRegistry
{
    FormIndex* GetFormIndex()
    {
        return reinterpret_cast<FormIndex*>(reinterpret_cast<uint8_t*>(this) + 0x200);
    }
};

struct FormVisitor
{
    uint32_t mode;
};

extern FormRegistry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(FormIndex* index, Form* form, uint32_t mode);

bool lambda_3917b636_op_call(const FormVisitor* visitor, Form* const& entry)
{
    Form* form = entry;
    if (form)
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->GetFormIndex(), form, visitor->mode);
    return false;
}
}   // namespace f4m_1401bd550

// @f4 0x1401bd590
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401bd5a0 {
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
}   // namespace f4m_1401bd5a0

// @f4 0x1401bd600
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1401bd610 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1401bd610

// @f4 0x1401bd660
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1401bd670 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1401bd670;

class Checker_1401bd670 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1401bd670* a_item);  // 20
};

struct Callback_1401bd670 {
    bool*              result;   // 00
    Checker_1401bd670* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_1401bd670* a_item);
};

uint32_t Callback_1401bd670::lambda_8070c6ed_op_call(void* a_key, Item_1401bd670* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1401bd670

// @f4 0x1401bd6a0
// BIPOBJECT::BIPOBJECT   bipedanim.cpp:204
namespace f4m_1401bd6b0 {
extern "C" void BGSObjectInstance_ctor(void* self, uint32_t a, uint32_t b);

struct Cls_1401bd6b0 {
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
    uint8_t unk50;
};

extern "C" Cls_1401bd6b0* BIPOBJECT_ctor(Cls_1401bd6b0* self)
{
    BGSObjectInstance_ctor(self, 0, 0);
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk40 = 0;
    self->unk48 = 0;
    self->unk50 = 0;
    return self;
}
}   // namespace f4m_1401bd6b0

// @f4 0x1401bd8a0
// BIPOBJECT::SetModExtra   bipedanim.cpp:224
namespace f4m_1401bd8b0 {
extern "C" void* BGSObjectInstanceExtra_MakeCopy(void* param);

struct FUN_1401bd8b0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" void BIPOBJECT_SetModExtra(FUN_1401bd8b0_Struct* self, void* param)
{
    void* obj = self->unk10;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*ReleaseFunc)(void*, int);
        ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
        release(obj, 1);
        self->unk10 = nullptr;
    }
    if (param != nullptr) {
        void* result = BGSObjectInstanceExtra_MakeCopy(param);
        self->unk10 = result;
    }
}
}   // namespace f4m_1401bd8b0

// @f4 0x1401bd8f0
// BIPOBJECT::operator=   bipedanim.cpp:237
namespace f4m_1401bd900 {
// src: PC_PDB_2019 0x1401bd900 (declaration types; members are read and written at byte offsets)

uint8_t* BGSObjectInstanceExtra_MakeCopy(uint8_t*);
uint8_t* BGSObjectInstance_op_assign(uint8_t*, uint8_t*);

uint8_t* BIPOBJECT_op_assign(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    uint64_t t3;
    int32_t r4;
    uint64_t t5;
    uint64_t t6;
    int32_t r7;
    uint64_t t8;
    uint64_t t9;
    int32_t r10;
    uint64_t t11;
    t0 = *(uint64_t*)(a1 + 0x10);
    if ((*(uint64_t*)(self + 0x10) != (uint64_t)0)) {
        ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x10))))(*(uint64_t*)(self + 0x10), 1);
        *(uint64_t*)(self + 0x10) = (uint64_t)0;
    }
    if ((t0 != (uint64_t)0)) {
        r1 = BGSObjectInstanceExtra_MakeCopy((uint8_t*)t0);
        *(uint64_t*)(self + 0x10) = (uint64_t)r1;
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    BGSObjectInstance_op_assign(self, a1);
    *(uint64_t*)(self + 0x18) = *(uint64_t*)(a1 + 0x18);
    *(uint64_t*)(self + 0x20) = *(uint64_t*)(a1 + 0x20);
    *(uint64_t*)(self + 0x28) = *(uint64_t*)(a1 + 0x28);
    t2 = ((uint64_t*)(self + 0x30))[0];
    t3 = *(uint64_t*)(a1 + 0x30);
    if ((t2 != t3)) {
        if ((t3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
            v1 = t3;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x30) = v1;
        if ((t2 != (uint64_t)0)) {
            r4 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((r4 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
            }
        }
    }
    t5 = *(uint64_t*)(a1 + 0x40);
    t6 = *(uint64_t*)(self + 0x40);
    if ((t5 != t6)) {
        if ((t5 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t5 + 0x10));
            v2 = t5;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x40) = v2;
        if ((t6 != (uint64_t)0)) {
            r7 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t6 + 0x10));
            if ((r7 == 0)) {
                ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t6)))(t6, 1);
            }
        }
    }
    t8 = *(uint64_t*)(self + 0x48);
    t9 = *(uint64_t*)(a1 + 0x48);
    if ((t8 != t9)) {
        if ((t9 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t9 + 0x8));
            v3 = t9;
        } else {
            v3 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x48) = v3;
        if ((t8 != (uint64_t)0)) {
            r10 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t8 + 0x8));
            if ((r10 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t8) + 0x8))();
            }
        }
    }
    *(uint8_t*)(self + 0x50) = (uint8_t)*(uint8_t*)(a1 + 0x50);
    t11 = *(uint64_t*)(a1 + 0x38);
    *(uint64_t*)(a1 + 0x38) = *(uint64_t*)(self + 0x38);
    *(uint64_t*)(self + 0x38) = t11;
    return self;
}
}   // namespace f4m_1401bd900

// @f4 0x1401bda10
// UpdateAnimationBIPObjectVisitor::UpdateAnimationBIPObjectVisitor   bipedanim.cpp:273
namespace f4m_1401bda20 {
void* UpdateAnimationBIPObjectVisitor_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1401bda20

// @f4 0x1401bda20
// UpdateAnimationBIPObjectVisitor::operator()   bipedanim.cpp:280
namespace f4m_1401bda30 {
void WeaponAnimationGraphManagerHolder_UpdateWeaponManager(void* target, void* value);

struct FUN_1401bda30_Context
{
    uint8_t unk00[0x40];
    void*   target; // 0x40
};

// Reasoned: a visitor callback; hands the value to the context's target when there is one.
bool UpdateAnimationBIPObjectVisitor_op_call(void* const* value, void* unused, FUN_1401bda30_Context* context)
{
    if (context->target)
        WeaponAnimationGraphManagerHolder_UpdateWeaponManager(context->target, *value);
    return true;
}
}   // namespace f4m_1401bda30

// @f4 0x1401bda50
// BipedAnim::BipedAnim   bipedanim.cpp:318
#pragma push_macro("V1")
#pragma push_macro("V10")
namespace f4m_1401bda60 {
class TESForm;
class TBO_InstanceData;
class NiNode;
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
};
class BIPOBJECT {
public:
  BGSObjectInstance parent;
  void *modExtra;
  void *armorAddon;
  void *part;
  void *skinTexture;
  void *partClone;
  void *handleList;
  void *spare40;
  void *spare48;
  bool skinned;
  BIPOBJECT()
      : parent(0, 0), modExtra(0), armorAddon(0), part(0), skinTexture(0),
        partClone(0), handleList(0), spare40(0), spare48(0), skinned(false) {}
  void Clear() throw();
};
struct NiRTTI {
  const char *pcName;
  const NiRTTI *pkBaseRTTI;
};
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  bool IsKindOf(const NiRTTI *pkRTTI) const {
    for (const NiRTTI *pkType = GetRTTI(); pkType; pkType = pkType->pkBaseRTTI)
      if (pkType == pkRTTI)
        return true;
    return false;
  }
};
extern NiRTTI NiNode_ms_RTTI;
#define V1(n) virtual void v##n();
#define V10(n) V1(n##0) V1(n##1) V1(n##2) V1(n##3) V1(n##4) V1(n##5) V1(n##6) V1(n##7) V1(n##8) V1(n##9)
class TESObjectREFR {
public:
  V10(0) V10(1) V10(2) V10(3) V10(4) V10(5) V10(6) V10(7) V10(8) V10(9)
  V10(10) V10(11) V10(12)
  V1(130) V1(131) V1(132) V1(133) V1(134) V1(135) V1(136) V1(137) V1(138)
  virtual NiAVObject *Get3D(bool abFirstPerson) const;
  char formData[0x12];
  unsigned char formType;
  char handleData[0xd];
  unsigned int uiRefCount;
};
class Actor : public TESObjectREFR {};
extern unsigned BSUntypedPointerHandle_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle() : value(0) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};
class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T> CreateHandle(T *apPtr);
};
static __forceinline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR *apRef) {
  if (apRef && (apRef->uiRefCount & 0x3ff) == 0) {
    BSPointerHandle<TESObjectREFR> null;
    null.value = BSUntypedPointerHandle_hNull;
    return null;
  }
  return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}
namespace BGSBodyPartDefs {
enum LIMB_ENUM { LIMB_NONE = -1 };
}
namespace ActorUtils {
NiAVObject *GetBodyPart3D(const Actor &arActor, NiAVObject &ar3D,
                          const BGSBodyPartDefs::LIMB_ENUM &arePart, bool abTarget);
}
class BSIntrusiveRefCounted {
public:
  unsigned int uiRefCount;
  BSIntrusiveRefCounted() : uiRefCount(0) {}
};
class BipedAnim : public BSIntrusiveRefCounted {
public:
  NiNode *pRoot;
  BIPOBJECT object[44];
  BIPOBJECT bufferedObjects[44];
  BSPointerHandle<TESObjectREFR> hActorRef;
  BipedAnim(TESObjectREFR *apRef, bool abFirst);
};

// src: PC_PDB_2019 0x1401bda60
BipedAnim::BipedAnim(TESObjectREFR *apRef, bool abFirst) : pRoot(0) {
  for (int i = 0; i < 44; ++i) {
    bufferedObjects[i].Clear();
    object[i].Clear();
  }
  hActorRef = GetHandle(apRef);
  if (apRef) {
    NiAVObject *p3D = apRef->Get3D(abFirst);
    if (p3D) {
      Actor *pActor = apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
      if (pActor) {
        NiAVObject *pRootObj = ActorUtils::GetBodyPart3D(
            *pActor, *p3D, BGSBodyPartDefs::LIMB_ENUM(0x12), false);
        if (pRootObj && pRootObj->IsKindOf(&NiNode_ms_RTTI))
          pRoot = reinterpret_cast<NiNode *>(pRootObj);
      }
    }
  }
}
}   // namespace f4m_1401bda60
#pragma pop_macro("V1")
#pragma pop_macro("V10")

// @f4 0x1401bdc00
// BipedAnim::~BipedAnim   bipedanim.cpp:352
namespace f4m_1401bdc10 {
extern "C" void BipedAnim_RemoveAllParts(void* self);
extern "C" void BIPOBJECT_dtor(void* self);

struct Cls_1401bdc10 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void BipedAnim_dtor(Cls_1401bdc10* self)
{
    self->unk08 = nullptr;
    BipedAnim_RemoveAllParts(self);
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x1e50;
    int esi = 0x2b;
    do {
        rbx -= 0x58;
        BIPOBJECT_dtor(rbx);
        --esi;
    } while (esi >= 0);
    rbx = reinterpret_cast<uint8_t*>(self) + 0xf30;
    int edi = 0x2b;
    do {
        rbx -= 0x58;
        BIPOBJECT_dtor(rbx);
        --edi;
    } while (edi >= 0);
}
}   // namespace f4m_1401bdc10

// @f4 0x1401bdc80
// BipedAnim::InitRoot   bipedanim.cpp:335
namespace f4m_1401bdc90 {
extern unsigned char NiNode_ms_RTTI[];  // NiNode::ms_RTTI  // src: PDB 1.10.155

struct NiRTTI
{
    const char* m_pcName;
    NiRTTI* m_pkBaseRTTI;
};

struct NiNode;

struct NiAVObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    virtual NiRTTI* GetRTTI();
};

enum LIMB_ENUM : int
{
    LIMB_BODY = 18
};

NiAVObject* ActorUtils_GetBodyPart3D(const Actor* apActor, NiAVObject* apRoot, const LIMB_ENUM* apLimb, bool abSkip);

struct BipedAnim
{
    unsigned int uiRefCount;
    unsigned char pad[4];
    NiNode* pRoot;  // src: PDB 1.10.155

    void InitRoot(const Actor* apRefr, NiAVObject* apRoot);  // src: PDB 1.10.155
};

// src: PDB 1.10.155
void BipedAnim::InitRoot(const Actor* apRefr, NiAVObject* apRoot)
{
    const Actor* actor = (apRefr->cFormType == 65) ? apRefr : nullptr;
    if (actor == nullptr)
        return;

    LIMB_ENUM limb = LIMB_BODY;
    NiAVObject* bodyPart = ActorUtils_GetBodyPart3D(actor, apRoot, &limb, false);
    if (bodyPart == nullptr)
        return;

    NiRTTI* rtti = bodyPart->GetRTTI();
    if (rtti != nullptr)
    {
        NiRTTI* nodeRTTI = reinterpret_cast<NiRTTI*>(NiNode_ms_RTTI);
        do
        {
            if (rtti == nodeRTTI)
            {
                pRoot = reinterpret_cast<NiNode*>(bodyPart);
                break;
            }
            rtti = rtti->m_pkBaseRTTI;
        } while (rtti != nullptr);
    }
}
}   // namespace f4m_1401bdc90

// @f4 0x1401bdd10
// BipedAnim::RemoveClothingAndArmor   bipedanim.cpp:373
namespace f4m_1401bdd20 {
// BipedAnim::RemoveClothingAndArmor: strip every clothing/armor part from the object slots. // src: PDB 1.10.155

struct BIPOBJECT  // src: PDB 1.10.155
{
    unsigned char data[0x58];
};

struct BipedAnim  // src: PDB 1.10.155
{
    unsigned int refCount;
    unsigned int pad;
    void* pRoot;
    BIPOBJECT object[44];
};

extern unsigned char bSkipRemovePart_f;  // bSkipRemovePart // src: PDB 1.10.155

void BipedAnim_RemovePart(BipedAnim* pAnim, BIPOBJECT* pObject, bool bRemove);  // BipedAnim::RemovePart // src: PDB 1.10.155

void BipedAnim_RemoveClothingAndArmor(BipedAnim* pAnim)
{
    BIPOBJECT* object = pAnim->object;
    for (__int64 i = 44; i != 0; --i)
    {
        if (!bSkipRemovePart_f)
            BipedAnim_RemovePart(pAnim, object, true);
        ++object;
    }
}
}   // namespace f4m_1401bdd20

// @f4 0x1401bdd70
// BipedAnim::RemoveAllParts   bipedanim.cpp:362
namespace f4m_1401bdd80 {
struct SceneNode;
struct EquipmentForm;
struct EquipmentAttachment;
struct EquipmentEffect;

struct EquipmentSlot
{
    EquipmentForm* form;
    EquipmentForm* replacement;
    EquipmentAttachment* attachment;
    uint64_t attachmentHandle;
    uint64_t attachmentFlags;
    uint64_t modelState;
    SceneNode* model;
    SceneNode* parent;
    SceneNode* overlay;
    EquipmentEffect* effect;
    uint64_t effectFlags;
};

struct EquipmentModel
{
    void* dispatch;
    void* owner;

    enum { SlotCount = 44 };
    EquipmentSlot slots[2 * SlotCount];
};

struct EquipmentLock
{
    uint32_t ownerThread;
    volatile long depth;

    void Release()
    {
        const long previous = depth;
        const long remaining = previous - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

extern EquipmentLock sPartsCriticalSection_f;
extern bool bSkipRemovePart_f;

void BSSpinLock_Lock(EquipmentLock* lock, uint32_t retries);
void BipedAnim_RemovePart(EquipmentModel* model, EquipmentSlot* slot, bool reset);

void BipedAnim_RemoveAllParts(EquipmentModel* model)
{
    BSSpinLock_Lock(&sPartsCriticalSection_f, 0);

    EquipmentSlot* slot = model->slots + EquipmentModel::SlotCount;
    size_t remaining = EquipmentModel::SlotCount;
    do
    {
        if (!bSkipRemovePart_f)
            BipedAnim_RemovePart(model, slot - EquipmentModel::SlotCount, true);
        BipedAnim_RemovePart(model, slot, true);
        ++slot;
    } while (--remaining);

    sPartsCriticalSection_f.Release();
}
}   // namespace f4m_1401bdd80

// @f4 0x1401be4e0
// BipedAnim::RemovePart   bipedanim.cpp:444
namespace f4m_1401be4f0 {
extern bool bSkipRemovePart_f;
extern void BipedAnim_RemovePart(void *owner, void *record);
// src: reasoned — processes an indexed record unless the global bypass is
// enabled.
void ProcessIndexedRecordUnlessBypassed(void *owner, int32_t index) {
  if (!bSkipRemovePart_f) {
    BipedAnim_RemovePart(owner, static_cast<uint8_t *>(owner) + 0x10 +
                             static_cast<int64_t>(index) * 0x58);
  }
}
}   // namespace f4m_1401be4f0

// @f4 0x1401be510
// BipedAnim::RemovePart   bipedanim.cpp:427
namespace f4m_1401be520 {
extern bool bSkipRemovePart_f;

struct Entry_1401be520
{
    char pad00[0x20];
    void* key;          // 0x20
    char pad28[0x58 - 0x28];
};

class Owner_1401be520
{
public:
    void BipedAnim_RemovePart(void* entry, bool flag);
    void BipedAnim_RemovePart_2(void* key, bool flag);

    char pad00[0x10];
    Entry_1401be520 entries[0x2c];  // 0x10
};

void Owner_1401be520::BipedAnim_RemovePart_2(void* target, bool flag)
{
    if (!bSkipRemovePart_f && target)
    {
        for (int i = 0; i < 0x2c; ++i)
        {
            if (entries[i].key == target && !bSkipRemovePart_f)
                BipedAnim_RemovePart(&entries[i], flag);
        }
    }
}
}   // namespace f4m_1401be520

// @f4 0x1401be5a0
// BipedAnim::Revert   bipedanim.cpp:3652
namespace f4m_1401be5b0 {
extern void* DAT_1458cee98;

class BSTempEffect;

void ProcessLists_RemoveTempEffect(void* apProcessLists, BSTempEffect* apEffect);

class BSTempEffect {
public:
    virtual ~BSTempEffect() {}
    virtual void DeleteThis() {}

    volatile long m_uiRefCount;
};

struct BIPOBJECT {
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    BSTempEffect* m_pTempEffect;
    uint64_t m_unk50;
};

class BipedAnim {
public:
    uint64_t m_refCount;
    void* pRoot;
    BIPOBJECT object[44];

    void Revert();
};

// src: PC_PDB_2019 0x1401be5b0
void BipedAnim::Revert()
{
    for (int i = 0; i < 44; ++i) {
        BIPOBJECT* pEntry = &object[i];
        BSTempEffect* pEffect = pEntry->m_pTempEffect;
        if (pEffect) {
            ProcessLists_RemoveTempEffect(DAT_1458cee98, pEffect);
            pEffect = pEntry->m_pTempEffect;
            if (pEffect) {
                pEntry->m_pTempEffect = 0;
                long refCount = _InterlockedDecrement(&pEffect->m_uiRefCount);
                if (refCount == 0) {
                    pEffect->DeleteThis();
                }
            }
        }
    }
}
}   // namespace f4m_1401be5b0

// @f4 0x1401bfe40
// BipedAnim::FadeNodeOrParentCulled   bipedanim.cpp:3670
namespace f4m_1401bfe50 {
class BSFadeNode;
class NiNode;

struct NiTransform
{
    float m_kRotate[3][4];
    float m_kTranslate[3];
    float m_fScale;
};

struct NiBound
{
    float m_kCenter[3];
    float m_fRadius;
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual BSFadeNode* IsFadeNode();

    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void* m_spCollisionObject;
    uint64_t m_uFlags;
};

class NiNode : public NiAVObject
{
};

class BipedAnim
{
public:
    static bool FadeNodeOrParentCulled(NiAVObject* apObj);
};

// src: PC_PDB_2019 0x1401bfe50
bool BipedAnim::FadeNodeOrParentCulled(NiAVObject* apObj)
{
    bool bCulled = false;
    if (apObj)
    {
        NiNode* pNode = apObj->m_pkParent;
        bool bFoundFadeNode = false;
        while (pNode && !bCulled && !bFoundFadeNode)
        {
            bCulled = (pNode->m_uFlags & 1) != 0;
            if (!bCulled && pNode->IsFadeNode())
            {
                pNode = pNode->m_pkParent;
                bFoundFadeNode = true;
                if (pNode)
                {
                    bCulled = (pNode->m_uFlags & 1) != 0;
                }
            }
            else
            {
                pNode = pNode->m_pkParent;
            }
        }
    }
    return bCulled;
}
}   // namespace f4m_1401bfe50

// @f4 0x1401c08d0
// BipedAnim::GetGearedUpWeaponCount   bipedanim.cpp:3204
namespace f4m_1401c08e0 {
struct SlotHolder_1401c08e0
{
    uint8_t unk0000[0xb40];   
    void* slot0;              
    uint8_t unk0b48[0x50];    
    void* slot1;              
    uint8_t unk0ba0[0x50];    
    void* slot2;              
    uint8_t unk0bf8[0x50];    
    void* slot3;              
    uint8_t unk0c50[0x50];    
    void* slot4;              
    uint8_t unk0ca8[0x50];    
    void* slot5;              
    uint8_t unk0d00[0x50];    
    void* slot6;              
    uint8_t unk0d58[0x50];    
    void* slot7;              
};

uint8_t BipedAnim_GetGearedUpWeaponCount(SlotHolder_1401c08e0* holder)
{
    uint8_t count = 0;
    if (holder->slot0 != 0)
        count = 1;
    if (holder->slot1 != 0)
        ++count;
    if (holder->slot2 != 0)
        ++count;
    if (holder->slot3 != 0)
        ++count;
    if (holder->slot4 != 0)
        ++count;
    if (holder->slot5 != 0)
        ++count;
    if (holder->slot6 != 0)
        ++count;
    if (holder->slot7 != 0)
        ++count;
    return count;
}
}   // namespace f4m_1401c08e0

// @f4 0x1401c0cd0
// BipedAnim::RemoveBipedAmmo   bipedanim.cpp:992
namespace f4m_1401c0ce0 {
extern "C" {
    extern uint8_t bSkipRemovePart_f;
    extern void BipedAnim_RemovePart(void* rcx, void* rdx, uint8_t r8);
}

extern "C" void BipedAnim_RemoveBipedAmmo(void* rcx)
{
    if (bSkipRemovePart_f == 0)
    {
        uint8_t* arg_rdx = (uint8_t*)rcx + 0xdd0;
        BipedAnim_RemovePart(rcx, arg_rdx, 1);
    }
}
}   // namespace f4m_1401c0ce0

// @f4 0x1401c15a0
// BipedAnim::GetShieldObject   bipedanim.cpp:1196
namespace f4m_1401c15b0 {
// addr: 0x1401c1650
// src: Fallout 4 PC_PDB_2019 0x1401c1650 (BipedAnim::GetBodyObject); Gamebryo (NiPointer<T>)

struct BSHandleRefObject_1401c1650 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_1401c1650 {
    char pad00[0x20];
    BSHandleRefObject_1401c1650 handleRef;
};

template <class T>
struct NiPointer_1401c1650 {
    T* m_pObject;

    ~NiPointer_1401c1650() throw() {
        if (m_pObject) {
            BSHandleRefObject_1401c1650* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct TESForm_1401c1650 {
    char pad00[0x1a];
    uint8_t cFormType;
};

struct BIPOBJECT_1401c1650 {
    TESForm_1401c1650* parent;
    char pad08[0x50];
};

struct BipedAnim_1401c1650 {
    char pad00[0x10];
    BIPOBJECT_1401c1650 object[44];
    char pad1e50[0x1e50 - 0x10 - 44 * 0x58];
    uint32_t actorRef;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, TESObjectREFR_1401c1650*& out) throw();
// TESObjectREFR::GetBodyObject
int TESObjectREFR_GetShieldObject(TESObjectREFR_1401c1650* ref) throw();

BIPOBJECT_1401c1650* BipedAnim_GetShieldObject(BipedAnim_1401c1650* self) {
    BIPOBJECT_1401c1650* result = 0;
    TESObjectREFR_1401c1650* pRef = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(self->actorRef, pRef);
    NiPointer_1401c1650<TESObjectREFR_1401c1650> spactorRef;
    spactorRef.m_pObject = pRef;
    int index = spactorRef.m_pObject ? TESObjectREFR_GetShieldObject(spactorRef.m_pObject) : -1;
    BIPOBJECT_1401c1650* body = index != -1 ? &self->object[index] : 0;
    if (index == -1 || (body->parent && body->parent->cFormType == 0x1d)) {
        result = body;
    } else {
        result = 0;
    }
    return result;
}
}   // namespace f4m_1401c15b0

// @f4 0x1401c1640
// BipedAnim::GetBodyObject   bipedanim.cpp:1216
namespace f4m_1401c1650 {
// addr: 0x1401c1650
// src: Fallout 4 PC_PDB_2019 0x1401c1650 (BipedAnim::GetBodyObject); Gamebryo (NiPointer<T>)

struct BSHandleRefObject_1401c1650 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_1401c1650 {
    char pad00[0x20];
    BSHandleRefObject_1401c1650 handleRef;
};

template <class T>
struct NiPointer_1401c1650 {
    T* m_pObject;

    ~NiPointer_1401c1650() throw() {
        if (m_pObject) {
            BSHandleRefObject_1401c1650* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct TESForm_1401c1650 {
    char pad00[0x1a];
    uint8_t cFormType;
};

struct BIPOBJECT_1401c1650 {
    TESForm_1401c1650* parent;
    char pad08[0x50];
};

struct BipedAnim_1401c1650 {
    char pad00[0x10];
    BIPOBJECT_1401c1650 object[44];
    char pad1e50[0x1e50 - 0x10 - 44 * 0x58];
    uint32_t actorRef;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, TESObjectREFR_1401c1650*& out) throw();
// TESObjectREFR::GetBodyObject
int TESObjectREFR_GetBodyObject(TESObjectREFR_1401c1650* ref) throw();

BIPOBJECT_1401c1650* BipedAnim_GetBodyObject(BipedAnim_1401c1650* self) {
    BIPOBJECT_1401c1650* result = 0;
    TESObjectREFR_1401c1650* pRef = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(self->actorRef, pRef);
    NiPointer_1401c1650<TESObjectREFR_1401c1650> spactorRef;
    spactorRef.m_pObject = pRef;
    int index = spactorRef.m_pObject ? TESObjectREFR_GetBodyObject(spactorRef.m_pObject) : -1;
    BIPOBJECT_1401c1650* body = index != -1 ? &self->object[index] : 0;
    if (index == -1 || (body->parent && body->parent->cFormType == 0x1d)) {
        result = body;
    } else {
        result = 0;
    }
    return result;
}
}   // namespace f4m_1401c1650

// @f4 0x1401c1710
// BipedAnim::LoadFaceBonesModel   bipedanim.cpp:2648
namespace f4m_1401c1720 {
class NiNode : public NiRefObject {};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    void reset(T* ptr) {
        if (m_pObject != ptr) {
            T* old = m_pObject;
            if (ptr) ptr->IncRefCount();
            m_pObject = ptr;
            if (old) old->DecRefCount();
        }
    }
};
class TESModel {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual const char *GetModel() throw();
};

struct ModelEntry {
  char entryState[0x20];
  NiPointer<NiNode> model;
};
struct ModelQueue {
  unsigned lock;
  ModelEntry *head, **tail;
};
extern void BSResource_EntryQueue_Push(void *, void *) throw();
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    BSResource_EntryQueue_Push(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};
struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *DAT_1458cd0a0;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *) throw();

struct ModelHandle {
  ModelEntry *entry;
  ModelHandle() : entry(0) {}
  ~ModelHandle() throw() {
    ModelEntry *current = entry;
    if (current) {
      ModelDatabase *db = DAT_1458cd0a0;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(current))
        db->queue.Push(current, 511);
    }
  }
};
struct ModelArgs {
  unsigned lod, priority;
  unsigned char useLOD : 1, forceLoad : 1, loadTextures : 1, loadCollision : 1,
      background : 1, postProcess : 1;
  ModelArgs() : lod(3), priority(0) {
    useLOD = 0;
    forceLoad = 1;
    loadTextures = 1;
    loadCollision = 1;
    background = 0;
    postProcess = 1;
  }
};
extern int BSModelDB_Demand(const char *, void *, void *) throw();


extern BSSpinLock sPartsCriticalSection_f;
extern const char DAT_142c4bb83[];
class TESObjectARMA;
struct ModelHandleList { ModelHandle* head; };
struct BIPOBJECT {
    char parentAndInstanceData[0x18];
    TESObjectARMA* armorAddon;
    TESModel* part;
    void* skinTexture;
    NiNode* partClone;
    ModelHandleList modelHandles;
    char bufferedState[0x18];
};
enum BIPED_OBJECT : int;
class BipedAnim {
public:
    unsigned refCount;
    NiNode* pRoot;
    BIPOBJECT object[44], bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hActorRef;
    void LoadFaceBonesModel(BIPED_OBJECT aBipedObject, NiPointer<NiNode>& aspModel) throw();
};
struct ModelPath {
    char buffer[260];
    char* text;
    unsigned short length, capacity;
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut.reset(static_cast<T *>(rEntry.pObject));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut.reset(0);
    }
  } else {
    spSmartPointerOut.reset(0);
  }
  return spSmartPointerOut.m_pObject != 0;
}



extern int Actor_GetSex(Actor const*) throw();
extern TESModel* TESObjectARMA_GetFacebonesTESModel(TESObjectARMA*, int) throw();
extern bool BSStringT_Set(void*, const char*, size_t) throw();
extern void* BSStringT_op_add(void*, const char*) throw();
extern void* NiPointer_op_assign(void*, void*) throw();
extern void BSModelDB_HandleListHead_Add(void*, void*) throw();

// src: PC_PDB_2019 0x1401c1720
void BipedAnim::LoadFaceBonesModel(BIPED_OBJECT aBipedObject, NiPointer<NiNode>& aspModel) throw() {
    aspModel.reset(0);
    BSAutoLock<BSSpinLock> lock(sPartsCriticalSection_f);
    BIPOBJECT& part = object[aBipedObject];
    TESObjectARMA* addon = part.armorAddon;
    if (addon) {
        NiPointer<TESObjectREFR> spactorRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
        if (spactorRef.m_pObject) {
            Actor* actor = spactorRef.m_pObject->cFormType == 65 ? static_cast<Actor*>(spactorRef.m_pObject) : 0;
            if (actor) {
                TESModel* model = TESObjectARMA_GetFacebonesTESModel(addon, Actor_GetSex(actor));
                if (model) {
                    ModelPath fullFaceBonesPath;
                    fullFaceBonesPath.text = 0;
                    fullFaceBonesPath.length = fullFaceBonesPath.capacity = 0;
                    BSStringT_Set(&fullFaceBonesPath, "Meshes\\", 0);
                    BSStringT_op_add(&fullFaceBonesPath, model->GetModel());
                    ModelHandle hres;
                    ModelArgs args;
                    if (!BSModelDB_Demand(fullFaceBonesPath.text ? fullFaceBonesPath.text : DAT_142c4bb83, &hres, &args)) {
                        NiPointer_op_assign(&aspModel, &hres.entry->model);
                        BSModelDB_HandleListHead_Add(&part.modelHandles, &hres);
                    }
                }
            }
        }
    }

}
}   // namespace f4m_1401c1720

// @f4 0x1401c1970
// BipedAnim::SetBipObjectGraphVar   bipedanim.cpp:3628
namespace f4m_1401c1980 {
struct Target1401c1980;
// Apply (argument, flags) to the slot's target.
bool IAnimationGraphManagerHolder_SetGraphVariable(Target1401c1980* target, void* argument, uint32_t flags);

// One 0x58-byte slot; its target at +0x40.
struct Slot1401c1980 {
    char pad00[0x40];
    Target1401c1980* target;  // 40
    char pad48[0x10];
};

struct Slots1401c1980 {
    char pad00[0x10];
    Slot1401c1980 slots[1];  // 10

    bool BipedAnim_SetBipObjectGraphVar(int32_t index, void* argument, uint32_t flags);
};

// Forward to slot `index`'s target, or false when it has none.
bool Slots1401c1980::BipedAnim_SetBipObjectGraphVar(int32_t index, void* argument, uint32_t flags)
{
    Slot1401c1980* slot = &slots[index];
    if (slot != NULL && slot->target != NULL)
    {
        return IAnimationGraphManagerHolder_SetGraphVariable(slot->target, argument, flags);
    }
    return false;
}
}   // namespace f4m_1401c1980

// @f4 0x1401c19a0
// BipedAnim::SetBipObjectGraphVar   bipedanim.cpp:3642
namespace f4m_1401c19b0 {
// An 0x58-byte entry with a target at +0x40.
struct Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* target;
    uint64_t unk48;
    uint64_t unk50;
};

struct EntryTable {
    uint64_t unk00;
    uint64_t unk08;
    Entry entries[1];
};

bool IAnimationGraphManagerHolder_SetGraphVariable_2(void* target, void* argument, float value);

// BipedAnim_SetBipObjectGraphVar_2: forwards to the target of an indexed entry, or fails when there is none.  src: reasoned name (placeholder kept)
bool BipedAnim_SetBipObjectGraphVar_2(EntryTable* table, int index, void* argument, float value)
{
    Entry* entry = &table->entries[index];
    if (entry && entry->target)
        return IAnimationGraphManagerHolder_SetGraphVariable_2(entry->target, argument, value);
    return false;
}
}   // namespace f4m_1401c19b0

// @f4 0x1401c19d0
// BipedAnim::AttachToSkeleton   bipedanim.cpp:2426
namespace f4m_1401c19e0 {
class NiNode;
class NiAVObject;
class BSGeometry;
struct NiRTTI {
  const char *pName;
  const NiRTTI *pBaseRTTI;
};
extern const NiRTTI BSFadeNode_ms_RTTI;
class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  __forceinline bool IsKindOf(const NiRTTI *apRTTI) const {
    for (const NiRTTI *pRTTI = GetRTTI(); pRTTI; pRTTI = pRTTI->pBaseRTTI) {
      if (pRTTI == apRTTI)
        return true;
    }
    return false;
  }
  void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&m_uiRefCount));
  }
  void DecRefCount() {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) == 0)
      DeleteThis();
  }
  virtual void ObjectSlot003();
  virtual NiNode *AsNode();
  virtual void ObjectSlot005();
  virtual void ObjectSlot006();
  virtual void ObjectSlot007();
  virtual BSGeometry *AsGeometry();
  virtual void ObjectSlot009();
  virtual void ObjectSlot010();
  virtual void ObjectSlot011();
  virtual void ObjectSlot012();
  virtual void ObjectSlot013();
  virtual void ObjectSlot014();
  virtual void ObjectSlot015();
  virtual void ObjectSlot016();
  virtual void ObjectSlot017();
  virtual void ObjectSlot018();
  virtual void ObjectSlot019();
  virtual void ObjectSlot020();
  virtual void ObjectSlot021();
  virtual void ObjectSlot022();
  virtual void ObjectSlot023();
  virtual void ObjectSlot024();
  virtual void ObjectSlot025();
  virtual void ObjectSlot026();
  virtual void ObjectSlot027();
  virtual void ObjectSlot028();
  virtual void ObjectSlot029();
  virtual void ObjectSlot030();
  virtual void ObjectSlot031();
  virtual void ObjectSlot032();
  virtual void ObjectSlot033();
  virtual void ObjectSlot034();
  virtual void ObjectSlot035();
  virtual void ObjectSlot036();
  virtual void ObjectSlot037();
  virtual void ObjectSlot038();
  virtual void ObjectSlot039();
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      if (apObject)
        apObject->IncRefCount();
      T *pOld = m_pObject;
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  bool operator!=(const NiPointer &aRhs) const {
    return m_pObject != aRhs.m_pObject;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

class NiObjectNET : public NiObject {
public:
  char netData[0x18];
};
class NiAVObject : public NiObjectNET {
public:
  virtual void AVObjectSlot040();
  virtual void AVObjectSlot041();
  virtual void AVObjectSlot042();
  virtual void AVObjectSlot043();
  virtual void AVObjectSlot044();
  virtual void SetAppCulled(bool abCulled);
  virtual void AVObjectSlot046();
  virtual void AVObjectSlot047();
  virtual void AVObjectSlot048();
  virtual void AVObjectSlot049();
  virtual void AVObjectSlot050();
  virtual void AVObjectSlot051();
  virtual void AVObjectSlot052();
  virtual void AVObjectSlot053();
  virtual void AVObjectSlot054();
  virtual void AVObjectSlot055();
  virtual void AVObjectSlot056();
  virtual void AVObjectSlot057();
  NiNode *GetParent() const { return m_pParent; }
  NiNode *m_pParent;
  char transform[0x6c - 0x30];
  float fLocalScale;
  char avData[0x120 - 0x70];
};
template <class T> class NiTNewInterface {};
template <class T, class TAlloc> class NiTArray {
public:
  virtual ~NiTArray();
  void Compact();
  void UpdateSize() {
    while (m_usSize > 0) {
      if (m_pBase[m_usSize - 1] != T(0))
        break;
      m_usSize--;
    }
  }
  T &GetAt(size_t i) { return m_pBase[i]; }
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize, m_usESize, m_usGrowBy;
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);
  virtual void NodeSlot059();
  virtual void NodeSlot060();
  virtual void DetachChild(NiAVObject *apChild);
  NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>
      children;
};

struct SkinInstance {
  void *dispatch;
  void *referenceData;
  NiAVObject **bones;
  unsigned capacity;
  unsigned used;
  unsigned count;
  char skinState[0x48 - 0x24];
  NiNode *rootParent;
  bool empty() const { return count == 0; }
  NiAVObject **begin() const { return empty() ? 0 : bones; }
  NiAVObject **end() const { return empty() ? 0 : bones + count; }
};
class BSGeometry : public NiAVObject {
public:
  char geometryState[0x20];
  SkinInstance *skinInstance;
};
struct BoneVisitor {
  NiNode *&skeleton;
  SkinInstance *&skin;
  unsigned &index;
};
extern int lambda_85d514ab_op_call(BoneVisitor *, NiAVObject **);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
struct ScratchBones : BSScrapArrayAllocator, BSTArrayBase {};
struct Functor {
  const void *dispatch;
  BSScrapArrayAllocator *allocator;
};
extern const void *DAT_142c49db8[];
extern const void *DAT_142c496c8[];
class BipedAnim {
public:
  static void AttachToSkeleton(NiNode *, NiAVObject *, NiNode *, bool);
};
// src: PC_PDB_2019 0x1401c19e0
void BipedAnim::AttachToSkeleton(NiNode *apSkeleton, NiAVObject *apSkin,
                                 NiNode *apParentNode, bool abShowWarnings) {
  if (!apSkin)
    return;
  NiNode *node = apSkin->AsNode();
  if (apSkin->AsGeometry()) {
    SkinInstance *pskin = static_cast<BSGeometry *>(apSkin)->skinInstance;
    if (pskin) {
      unsigned m = 0;
      BoneVisitor visitor = {apSkeleton, pskin, m};
      NiAVObject **first = pskin->begin();
      NiAVObject **end = pskin->end();
      for (; first != end; ++first)
        if (lambda_85d514ab_op_call(&visitor, first) != 1)
          break;
      if (apParentNode) {
        pskin->rootParent = apParentNode;
        if (!apSkin->m_pParent)
          apParentNode->AttachChild(apSkin, true);
      }
    }
  }
  bool warned = false;
  if (!node)
    return;
  node->children.Compact();
  node->children.UpdateSize();
  unsigned count = node->children.m_usSize;
  ScratchBones TempBoneArray;
  TempBoneArray.heap = 0;
  TempBoneArray.data = 0;
  TempBoneArray.capacity = 0;
  BSTArrayBase_ctor(&TempBoneArray);
  {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> alloc(&TempBoneArray);
    BSTArrayBase_InitialReserve(&TempBoneArray, alloc, count, sizeof(NiPointer<NiAVObject>));
  }
  for (unsigned i = 0; i < node->children.m_usSize; ++i) {
    NiAVObject *child = node->children.GetAt(i);
    if (!child)
      continue;
    NiNode *childNode = child->AsNode();
    if (node->IsKindOf(&BSFadeNode_ms_RTTI) && childNode) {
      AttachToSkeleton(apSkeleton, child, apParentNode, true);
      continue;
    }
    if (!child->AsGeometry()) {
      if (!warned && childNode && static_cast<NiNode *>(child)->children.m_usESize)
        warned = true;
      Functor alloc = {DAT_142c49db8, &TempBoneArray};
      unsigned slot = TempBoneArray.AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(alloc),
          TempBoneArray.capacity, sizeof(NiPointer<NiAVObject>));
      alloc.dispatch = DAT_142c496c8;
      if (slot != -1)
        new (static_cast<NiPointer<NiAVObject> *>(TempBoneArray.data) + slot)
            NiPointer<NiAVObject>(child);
      node->DetachChild(child);
    } else
      AttachToSkeleton(apSkeleton, child, apParentNode, abShowWarnings);
  }
  node->children.Compact();
  node->children.UpdateSize();
  if (TempBoneArray.data) {
    NiPointer<NiAVObject> *p =
        static_cast<NiPointer<NiAVObject> *>(TempBoneArray.data);
    unsigned boneCount = TempBoneArray.size;
    if (boneCount != 0) {
      for (size_t n = boneCount; n; --n, ++p)
        p->~NiPointer();
    }
    BSScrapArrayAllocator_Deallocate(&TempBoneArray);
    TempBoneArray.size = 0;
  }
  BSTArrayBase_dtor(&TempBoneArray);
}
}   // namespace f4m_1401c19e0

// @f4 0x1401c1d40
// BipedAnim::AddMissingBones   bipedanim.cpp:2571
namespace f4m_1401c1d50 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class NiNode;
class BSGeometry;
class NiRTTI;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
class NiProperty;
class NiAVObject;

// Stand-in for NiAVObject (inherits NiRefObject -> NiObject -> NiObjectNET; PC_PDB_2019 size 0x120).
class NiAVObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;          // +0x10 (slot 2)
    virtual const NiNode* IsNodeConst() const;      // +0x18 (slot 3)
    virtual NiNode* IsNode();                       // +0x20 (slot 4)
    virtual void* IsSwitchNode();                   // +0x28 (slot 5)
    virtual void* IsFadeNode();                     // +0x30 (slot 6)
    virtual void* IsMultiBoundNode();               // +0x38 (slot 7)
    virtual BSGeometry* IsGeometry();               // +0x40 (slot 8)

    BSFixedString m_kName;                          // +0x10 (NiObjectNET)
    NiTimeController* m_spControllers;              // +0x18
    NiExtraData* m_ppkExtra;                        // +0x20
    NiNode* m_pkParent;                             // +0x28 (NiAVObject)
    NiTransform m_kLocal;                           // +0x30
    NiTransform m_kWorld;                           // +0x70
    NiPoint4 m_kWorldBound;                         // +0xb0
    NiTransform m_kPreviousWorld;                   // +0xc0
    NiCollisionObject* m_spCollisionObject;         // +0x100
    uint64_t m_uFlags;                              // +0x108
    uint64_t uiUserData;                            // +0x110
    float fFadeAmount;                              // +0x118
    uint8_t eMultType;                              // +0x11c
    uint8_t cMeshLODFadingLevel;                    // +0x11d
    uint8_t ucCurrentMeshLODLevel;                  // +0x11e
    uint8_t ucPreviousMeshLODLevel;                 // +0x11f
};

// Stand-in for NiTObjectArray<NiPointer<NiAVObject>> (PC_PDB_2019 size 0x18).
class NiAVObjectChildArray {
public:
    virtual ~NiAVObjectChildArray();
    NiAVObject** m_pBase;                           // +0x08 (+0x128 in NiNode)
    uint16_t m_usMaxSize;                           // +0x10 (+0x130 in NiNode)
    uint16_t m_usSize;                              // +0x12 (+0x132 in NiNode)
    uint16_t m_usESize;                             // +0x14 (+0x134 in NiNode)
    uint16_t m_usGrowBy;                            // +0x16 (+0x136 in NiNode)

    uint32_t GetSize() const { return m_usSize; }
    NiAVObject* GetAt(uint32_t uiIndex) const { return m_pBase[uiIndex]; }
};

// Stand-in for NiNode (PC_PDB_2019 size 0x140).
class NiNode : public NiAVObject {
public:
    NiAVObjectChildArray m_kChildren;               // +0x120
    uint32_t DirtyState;                            // +0x138
    float fMeshLODFadeAmount;                       // +0x13c

    template <class TFunctor>
    BSContainer::ForEachResult ForEachChild(const TFunctor& arFunctor) const {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (uint32_t i = 0; eResult == BSContainer::kContinue && i < m_kChildren.GetSize(); ++i) {
            NiAVObject* pChild = m_kChildren.GetAt(i);
            if (pChild) {
                eResult = arFunctor(pChild);
            }
        }
        return eResult;
    }
};

// Const iterator wrapper over BSTArray<T, BSTArrayHeapAllocator>.
template <class T>
struct BSTArrayBoneConstIterator {
    const T* pItem;
    explicit BSTArrayBoneConstIterator(const T* apItem) : pItem(apItem) {}
    bool operator!=(const BSTArrayBoneConstIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayBoneConstIterator& operator++() { ++pItem; return *this; }
    const T& operator*() const { return *pItem; }
};

template <class T>
inline BSTArrayBoneConstIterator<T> BoneArrayBegin(const BSTArray<T, BSTArrayHeapAllocator>& arArray) {
    return BSTArrayBoneConstIterator<T>(!arArray.size ? 0 : static_cast<const T*>(arArray.data));
}

template <class T>
inline BSTArrayBoneConstIterator<T> BoneArrayEnd(const BSTArray<T, BSTArrayHeapAllocator>& arArray) {
    return BSTArrayBoneConstIterator<T>(!arArray.size ? 0 : static_cast<const T*>(arArray.data) + arArray.size);
}

template <class T, class TFunctor>
inline BSContainer::ForEachResult ForEachBoneArray(
    const BSTArray<T, BSTArrayHeapAllocator>& arArray,
    const TFunctor& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BSTArrayBoneConstIterator<T> it = BoneArrayBegin(arArray), itEnd = BoneArrayEnd(arArray); it != itEnd; ++it) {
        eResult = arFunctor(*it);
        if (eResult != BSContainer::kContinue) {
            break;
        }
    }
    return eResult;
}

namespace BSSkin {
// Stand-in for BSSkin::Instance (inherits NiObject/NiRefObject; BoneArray at +0x10).
class Instance : public NiRefObject {
public:
    BSTArray<NiAVObject*, BSTArrayHeapAllocator> BoneArray;   // +0x10
};
}

// Stand-in for BSGeometry (spSkinInstance at +0x140).
class BSGeometry : public NiAVObject {
public:
    NiPoint4 kModelBound;                           // +0x120
    NiProperty* spProperty0;                        // +0x130
    NiProperty* spProperty1;                        // +0x138
    BSSkin::Instance* spSkinInstance;               // +0x140
};

struct AddMissingBoneClosure;

// Inner lambda body (0x1401c5350): adds a bone missing from apSkeleton using apParentNode and increments m.
BSContainer::ForEachResult lambda_91cfe80c_op_call(const AddMissingBoneClosure* apClosure, NiAVObject* const& arBone);

struct AddMissingBoneClosure {
    NiNode*& rpSkeleton;
    NiNode*& rpParentNode;
    uint32_t& rm;

    AddMissingBoneClosure(NiNode*& arpSkeleton, NiNode*& arpParentNode, uint32_t& arm)
        : rpSkeleton(arpSkeleton), rpParentNode(arpParentNode), rm(arm) {}

    BSContainer::ForEachResult operator()(NiAVObject* const& arBone) const {
        return lambda_91cfe80c_op_call(this, arBone);
    }
};

class BipedAnim {
public:
    static void AddMissingBones(NiNode* apSkeleton, NiAVObject* apSkin, NiNode* apParentNode);
};

// src: PC_PDB_2019 0x1401c1d50
// Walks a skinned scene-graph subtree, adding any skin bones missing from apSkeleton, then recurses into children.
void BipedAnim::AddMissingBones(NiNode* apSkeleton, NiAVObject* apSkin, NiNode* apParentNode)
{
    if (apSkin) {
        NiNode* pNode = apSkin->IsNode();
        BSGeometry* pGeometry = apSkin->IsGeometry();
        if (pGeometry) {
            BSSkin::Instance* pSkin = pGeometry->spSkinInstance;
            if (pSkin) {
                uint32_t m = 0;
                ForEachBoneArray(pSkin->BoneArray, AddMissingBoneClosure(apSkeleton, apParentNode, m));
            }
        }
        if (pNode) {
            pNode->ForEachChild([&](NiAVObject* apChild) -> BSContainer::ForEachResult {
                AddMissingBones(apSkeleton, apChild, apParentNode);
                return BSContainer::kContinue;
            });
        }
    }
}
}   // namespace f4m_1401c1d50

// @f4 0x1401c2410
// BipedAnim::AddAddonNodes   bipedanim.cpp:2805
namespace f4m_1401c2420 {
class NiNode;
class NiObjectNET;
class NiAVObject;
class BSLight;
class NiLight;
template <class T> class NiPointer;
class TESObjectREFR;
class BipedAnim;

enum BIPED_OBJECT { BIPED_OBJECT_NONE = -1 };

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& other);
    T* pPtr;
    operator bool() const { return pPtr != 0; }
};

class TESObjectLIGH
{
public:
    NiLight* GenDynamic(TESObjectREFR* apRefr, NiAVObject* apNode, bool abA, bool abB, bool abC, NiPointer<BSLight>* apOut, float afFade, bool abD);
};

class TESBoundObject
{
public:
    char pad00[0x1a];
    uint8_t formType;               // 0x1a
};

struct BIPOBJECT
{
    TESBoundObject* pParent;        // 0x00
    char pad08[0x58 - 0x8];
};

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);
    bool Flag() const { return (iFlags >> 4) & 1; }
    char pad00[0x18];
    uint32_t iFlags;                // 0x18
};

class TESObjectREFR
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
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped();
    static bool AddAddonNodes(NiNode* apNode);
};

class BipedAnim
{
public:
    static void AddAddonNodes(NiNode* apClonedFrom, NiNode* apNode, BIPED_OBJECT aeAttachmentType, TESObjectREFR* apRequester, BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& apBiped);

    int refCount;
    int pad04;
    NiNode* pRoot;                  // 0x08
    BIPOBJECT object[42];           // 0x10
};

// src: PC_PDB_2019 0x1401c2420
void BipedAnim::AddAddonNodes(NiNode* apClonedFrom, NiNode* apNode, BIPED_OBJECT aeAttachmentType, TESObjectREFR* apRequester, BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& apBiped)
{
    BSXFlags* xflags = BSXFlags::Find((NiObjectNET*)apClonedFrom);
    if (xflags)
    {
        if (apRequester && aeAttachmentType != BIPED_OBJECT_NONE)
        {
            if (!apBiped)
                apBiped = apRequester->GetBiped();
            if (apBiped)
            {
                TESBoundObject* parent = apBiped.pPtr->object[aeAttachmentType].pParent;
                if (parent && parent->formType == 0x22)
                    ((TESObjectLIGH*)parent)->GenDynamic(apRequester, (NiAVObject*)apNode, true, true, false, 0, 0.0f, false);
            }
        }
        if (xflags->Flag())
            TESObjectREFR::AddAddonNodes(apNode);
    }
}
}   // namespace f4m_1401c2420

// @f4 0x1401c2500
// BipedAnim::GetLightingProperty   bipedanim.cpp:2845
namespace f4m_1401c2510 {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t);
extern uint8_t BSLightingShaderProperty_ms_RTTI[];

int64_t * BipedAnim_GetLightingProperty(int64_t *argument1)



{

  int64_t *value1;

  int64_t value2;

  int64_t *value3;

  

  if (argument1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x40)))();

    if (value2 != 0) {

      value1 = (int64_t *)argument1[0x27];

      value3 = (int64_t *)0x0;

      if (value1 != (int64_t *)0x0) {

        value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x10)))((uint64_t)(value1));

        if (value2 == reinterpret_cast<uintptr_t>(BSLightingShaderProperty_ms_RTTI)) {

          value3 = value1;

        }

      }

      return value3;

    }

  }

  return (int64_t *)0x0;

}
}   // namespace f4m_1401c2510

// @f4 0x1401c2560
// BipedAnim::GetSkinBipedObject   bipedanim.cpp:2864
namespace f4m_1401c2570 {
class NiRTTI;
extern NiRTTI BSLightingShaderProperty_ms_RTTI;

class NiObject
{
public:
    virtual void v00(); virtual void v01();
    virtual const NiRTTI* GetRTTI() const;
    virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void* IsGeometry();

    char pad8[0x28];
    uint64_t m_uiFlags;
};

class NiAVObject : public NiObject
{
public:
    char pad38[0x138 - 0x38];
    NiObject* m_spSkinInstance;
};

namespace BipedAnim {
NiObject* GetSkinBipedObject(NiAVObject* apObj);

// src: PC_PDB_2019 0x1401c2570
NiObject* GetSkinBipedObject(NiAVObject* apObj)
{
    if (!apObj || !apObj->IsGeometry())
        return 0;
    NiObject* pSkin = apObj->m_spSkinInstance;
    if (!pSkin || pSkin->GetRTTI() != &BSLightingShaderProperty_ms_RTTI)
        return 0;
    if ((pSkin->m_uiFlags & 0x400) > 0 || (pSkin->m_uiFlags & 0x200000) > 0)
        return pSkin;
    return 0;
}
}
}   // namespace f4m_1401c2570

// @f4 0x1401c25d0
// BipedAnim::GetSkinModelFlags   bipedanim.cpp:2878
namespace f4m_1401c25e0 {
class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* IsNode();
};

template <class T>
struct NiTObjectArray
{
    const void* const* vtable;
    T* data;
    uint16_t capacity;
    uint16_t size;

    uint16_t GetSize() const { return size; }
    T GetAt(uint32_t index) const { return data[index]; }
};

class NiNode : public NiAVObject
{
public:
    uint8_t unk08[0x118];
    NiTObjectArray<NiAVObject*> children;
};

void* BipedAnim_GetSkinBipedObject(NiAVObject* object);

// Collects flag 2 for every object in the subtree that BipedAnim_GetSkinBipedObject accepts.
uint32_t BipedAnim_GetSkinModelFlags(NiAVObject* object)
{
    if (!object)
        return 0;
    uint32_t result = 0;
    if (BipedAnim_GetSkinBipedObject(object))
        result = 2;
    NiNode* node = object->IsNode();
    if (node)
    {
        for (uint32_t i = 0; i < node->children.GetSize(); ++i)
            result |= BipedAnim_GetSkinModelFlags(node->children.GetAt(i));
    }
    return result;
}
}   // namespace f4m_1401c25e0

// @f4 0x1401c2660
// BipedAnim::FindSkinnedNode   bipedanim.cpp:3000
namespace f4m_1401c2670 {
void BSVisit_TraverseScenegraphAVObjects(void* apThis, bool** appResult);

bool BipedAnim_FindSkinnedNode(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	BSVisit_TraverseScenegraphAVObjects(apThis, &pResult);
	return bResult;
}
}   // namespace f4m_1401c2670

// @f4 0x1401c2690
// BipedAnim::FindParentExtra   bipedanim.cpp:3280
namespace f4m_1401c26a0 {
void BSVisit_TraverseScenegraphAVObjects_2(void* object, uint64_t** output);

uint64_t BipedAnim_FindParentExtra(void* object)
{
    uint64_t result = 0;
    uint64_t* resultPointer = &result;
    BSVisit_TraverseScenegraphAVObjects_2(object, &resultPointer);
    return result;
}
}   // namespace f4m_1401c26a0

// @f4 0x1401c2dc0
// BipedAnim::GetBipedObject   bipedanim.cpp:3250
namespace f4m_1401c2dd0 {
struct Block64 {  // src: reasoned
    uint64_t u0, u1, u2, u3, u4, u5, u6, u7;
};

struct TESNPC {  // src: RTTI
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1b;
    uint32_t unk1c;
    Block64 blk020;
    Block64 blk060;
    Block64 blk0a0;
    Block64 blk0e0;
    Block64 blk120;
    Block64 blk160;
    Block64 blk1a0;
    Block64 blk1e0;
    Block64 blk220;
    Block64 blk260;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint32_t unk2c8;
    uint16_t unk2cc;
    uint8_t unk2ce;
    int8_t unk2cf;
};

struct ArgTag {  // src: reasoned
    int32_t value;
};

extern int32_t weaponToBipedObject[];

int32_t TESObjectREFR_GetShieldObject(void* ctx, const TESNPC* npc, ArgTag flag);

int32_t BipedAnim_GetBipedObject(void* ctx, const TESNPC* npc, ArgTag flag) {  // src: reasoned
    if (npc && npc->formType == 0x2b) {
        if (flag.value != 0) {
            return TESObjectREFR_GetShieldObject(ctx, npc, flag);
        }
        return weaponToBipedObject[npc->unk2cf];
    }
    if (flag.value != 0) {
        return TESObjectREFR_GetShieldObject(ctx, npc, flag);
    }
    return 0x20;
}
}   // namespace f4m_1401c2dd0

// @f4 0x1401c2e10
// BipedAnim::GetBipedObjectEquipIndex   bipedanim.cpp:3271
namespace f4m_1401c2e20 {
extern uint32_t TESObjectREFR_GetShieldObject(void *object);
struct ObjectEqualityResult {
  ObjectEqualityResult(void *object, void *, uint32_t expected);
  uint32_t equal;
};

// src: reasoned construction of an object-property equality result.
ObjectEqualityResult::ObjectEqualityResult(void *object, void *,
                                           uint32_t expected)
    : equal(expected == TESObjectREFR_GetShieldObject(object)) {}
}   // namespace f4m_1401c2e20

// @f4 0x1401c3190
// BipedAnim::BuildObjectArray   bipedanim.cpp:3238
namespace f4m_1401c31a0 {
class TESBoundObject {
public:
    virtual ~TESBoundObject();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void V28();
    virtual void V30();
    virtual void V38();
    virtual void V40();
    virtual void V48();
    virtual void V50();
    virtual void V58();
    virtual void V60();
    virtual void V68();
    virtual void V70();
    virtual void V78();
    virtual void V80();
    virtual void V88();
    virtual void V90();
    virtual void V98();
    virtual void Va0();
    virtual void Va8();
    virtual void Vb0();
    virtual void Vb8();
    virtual void Vc0();
    virtual void Vc8();
    virtual void Vd0();
    virtual void Vd8();
    virtual void Ve0();
    virtual void Ve8();
    virtual void Vf0();
    virtual void Vf8();
    virtual void V100();
    virtual void V108();
    virtual void V110();
    virtual void V118();
    virtual void V120();
    virtual void V128();
    virtual void V130();
    virtual void V138();
    virtual void V140();
    virtual void V148();
    virtual void V150();
    virtual void V158();
    virtual void V160();
    virtual void V168();
    virtual bool IsPlayable() const;
};

class TBO_InstanceData;

class BGSObjectInstance {
public:
    bool operator==(const BGSObjectInstance& arRHS) const { return pObject == arRHS.pObject && pInstanceData == arRHS.pInstanceData; }

    TESBoundObject* pObject;
    TBO_InstanceData* pInstanceData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& arItem);
    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = 0xffffffff;
        for (uint32_t i = 0; i < size && uiIndex == 0xffffffff; ++i) {
            if (arItem == static_cast<T*>(data)[i])
                uiIndex = i;
        }
        return uiIndex;
    }
};

struct BIPOBJECT {
    BGSObjectInstance kItem;
    unsigned char pad10[0x48];
};

class BipedAnim {
public:
    void BuildObjectArray(BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>& arObjects);

    unsigned char pad00[0x10];
    BIPOBJECT kObjects[44];
};

// src: PC_PDB_2019 0x1401c31a0
void BipedAnim::BuildObjectArray(BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>& arObjects)
{
    for (int i = 0; i < 44; ++i) {
        BGSObjectInstance& rItem = kObjects[i].kItem;
        if (rItem.pObject && rItem.pObject->IsPlayable()) {
            if (arObjects.Find(rItem) == 0xffffffff)
                arObjects.Add(rItem);
        }
    }
}
}   // namespace f4m_1401c31a0

// @f4 0x1401c3460
// BipedAnim::HideShowBufferedSkin   bipedanim.cpp:2241
namespace f4m_1401c3470 {
struct Node_1401c3470;

class Object_1401c3470
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_1401c3470* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50();
};

struct Node_1401c3470
{
    uint8_t unk00[0x128];
    Object_1401c3470** children;   
    uint8_t unk130[2];
    uint16_t childCount;           
};

void BipedAnim_HideShowSkinParts(void* ctx, void* leaf, uint32_t flags, uint8_t mode);

void BipedAnim_HideShowBufferedSkin(void* ctx, Object_1401c3470* object, uint32_t flags, uint8_t mode)
{
    if (object == 0)
        return;

    Node_1401c3470* node = object->unk20();
    if (node != 0)
    {
        for (uint32_t i = 0; i < node->childCount; ++i)
        {
            Object_1401c3470* child = node->children[i];
            BipedAnim_HideShowBufferedSkin(ctx, child, flags, mode);
        }
    }
    else
    {
        void* leaf = object->unk50();
        BipedAnim_HideShowSkinParts(ctx, leaf, flags, mode);
    }
}
}   // namespace f4m_1401c3470

// @f4 0x1401c39d0
// BipedAnim::HideHeadTri   bipedanim.cpp:2394
namespace f4m_1401c39e0 {
// Consumes the value through the pointer.  src: reasoned name
extern "C" void BSVisit_TraverseScenegraphGeometries(void* aObject, int** aValue);

// Forwards the parameter by address to the callee.
// src: reasoned name
void BipedAnim_HideHeadTri(void* aUnused, void* aObject, int aCount)
{
    int* pCount = &aCount;
    BSVisit_TraverseScenegraphGeometries(aObject, &pCount);
}
}   // namespace f4m_1401c39e0

// @f4 0x1401c4100
// BipedAnim::AdjustSkinComplexion   bipedanim.cpp:2990
namespace f4m_1401c4110 {
// src: RTTI
class NiAVObject;
class Object_1401c6f90;

int BSVisit_TraverseScenegraphGeometries_2(Object_1401c6f90*,void*);

// src: PC_PDB_2019 0x1401c4110
enum BIPED_OBJECT
{
    BIPED_OBJECT_FIRST_1401c4110 = 0
};

struct BipedObjects_1401c4110
{
    uint8_t data[3872];
};

struct Handle_1401c4110
{
    Handle_1401c4110(const Handle_1401c4110& other)
        : value(other.value)
    {
    }

    uint32_t value;
};

struct Functor_1401c4110
{
    Functor_1401c4110(BIPED_OBJECT object, BipedObjects_1401c4110* objects, Handle_1401c4110 handle)
        : eObject(object), pObjects(objects), actorHandle(handle)
    {
    }

    BIPED_OBJECT eObject;
    BipedObjects_1401c4110* pObjects;
    Handle_1401c4110 actorHandle;
};

// src: PC_PDB_2019 0x1401c4110
class BipedAnim
{
protected:
    void AdjustSkinComplexion(NiAVObject* apObj, BIPED_OBJECT aeBipedObject);

    uint8_t base[16];
    BipedObjects_1401c4110 object;
    BipedObjects_1401c4110 bufferedObjects;
    Handle_1401c4110 hActorRef;
};

// src: PC_PDB_2019 0x1401c4110
void BipedAnim::AdjustSkinComplexion(NiAVObject* apObj, BIPED_OBJECT aeBipedObject)
{
    Functor_1401c4110 adjustSkinComplexionFunctor(aeBipedObject, &object, hActorRef);
    BSVisit_TraverseScenegraphGeometries_2(reinterpret_cast<Object_1401c6f90*>(apObj), &adjustSkinComplexionFunctor);
}
}   // namespace f4m_1401c4110

// @f4 0x1401c46e0
// <lambda_2b709dc2a330a3aa1b8a20bb89111f19>::operator()   aiprocess.h:1380
namespace f4m_1401c46f0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_2b709dc2_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1401c46f0

// @f4 0x1401c4710
// <lambda_b43830f05775d6e59225313d20e1345e>::operator()   aiprocess.h:1395
namespace f4m_1401c4720 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_b43830f0_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1401c4720

// @f4 0x1401c4730
// `anonymous namespace'::StripFaceBonesName   bipedanim.cpp:134
namespace f4m_1401c4740 {
struct FixedString
{
    const char* entry;
};

struct ScratchBuffer
{
    char* data;
};

extern size_t FaceBonesSuffixLenC;

void BSFixedString_ctor(FixedString* destination, const FixedString* source);
const char* BSFixedString_QString(const FixedString* text);
uint32_t BSFixedString_QLength(const FixedString* text);
void BSFixedString_op_shift_left(FixedString* text, const char* replacement);
void MemoryManager_AutoScrapBuffer_ctor(ScratchBuffer* buffer, size_t size, size_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(ScratchBuffer* buffer);
const char* BSstristr(const char* text, const char* substring);

FixedString* StripFaceBonesName_f(FixedString* result, const FixedString* name)
{
    BSFixedString_ctor(result, name);
    const char* marker = BSstristr(BSFixedString_QString(name), "_faceBones");
    if (marker)
    {
        const size_t markerOffset = marker - BSFixedString_QString(name);
        const uint32_t bufferSize = BSFixedString_QLength(name) + 1;
        ScratchBuffer scratch;
        MemoryManager_AutoScrapBuffer_ctor(&scratch, bufferSize, 8);
        char* buffer = scratch.data;
        memcpy_s(buffer, bufferSize, BSFixedString_QString(name), bufferSize);

        const size_t suffixOffset = markerOffset + FaceBonesSuffixLenC;
        memmove_s(buffer + markerOffset, bufferSize - markerOffset,
                  buffer + suffixOffset, bufferSize - suffixOffset);
        BSFixedString_op_shift_left(result, buffer);
        MemoryManager_AutoScrapBuffer_dtor(&scratch);
    }
    return result;
}
}   // namespace f4m_1401c4740

// @f4 0x1401c4810
// `anonymous namespace'::StripFaceBonesNamesFromSkins   bipedanim.cpp:166
namespace f4m_1401c4820 {
// StripFaceBonesNamesFromSkins_f: starts a recursive walk of a scene object's tree (BSVisit_TraverseScenegraphGeometries_3) with a fresh visitor, and returns
// the walk's answer. The visitor is a private stand-in: it holds no state (its work is inlined in the walk).

struct WalkVisitor
{
};

int BSVisit_TraverseScenegraphGeometries_3(void* object, const WalkVisitor& visitor);   // the recursive walk

int StripFaceBonesNamesFromSkins_f(void* object)
{
    return BSVisit_TraverseScenegraphGeometries_3(object, WalkVisitor());
}
}   // namespace f4m_1401c4820

// @f4 0x1401c48e0
// `anonymous namespace'::ScaleSkinBones   bipedanim.cpp:186
namespace f4m_1401c48f0 {
struct Pair1401c48f0 {
    void* first;    // 00
    void* second;   // 08
};
void BSVisit_TraverseScenegraphGeometries_4(void* b, const Pair1401c48f0* pair);

void ScaleSkinBones_f(void* a, void* b, void* c)
{
    Pair1401c48f0 pair;
    pair.first = a;
    pair.second = c;
    BSVisit_TraverseScenegraphGeometries_4(b, &pair);
}
}   // namespace f4m_1401c48f0

// @f4 0x1401c4930
// <lambda_08be9c4398c7ca5465977db7abd0941d>::operator()   bipedanim.cpp:188
namespace f4m_1401c4940 {
uint64_t TESNPC_ScaleSkinBones(uint64_t, uint64_t, uint32_t, uint32_t);

uint32_t lambda_08be9c43_op_call(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 0;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x140);
    if (value1 == 0) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    TESNPC_ScaleSkinBones(value1, value2, 0, 0);
    return 0;
}
}   // namespace f4m_1401c4940

// @f4 0x1401c49b0
// <lambda_48165cac60c71c22889d8ef3fe6d3c4d>::operator()   bipedanim.cpp:566
namespace f4m_1401c49c0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0;
    unsigned char m8;
    void* m10;
    uint8_t pad9[0x7];
    Object(const Object& rhs_) { m0 = (&rhs_.m0)[0]; m8 = (&rhs_.m8)[0]; m10 = (&rhs_.m10)[0]; memcpy(pad9, (&rhs_.pad9)[0], sizeof(pad9)); }
    Object() {}
};

struct Object2
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};

__declspec(noalias) void NiNode_ForEachChild(void*, void*, unsigned char);

int lambda_48165cac_op_call(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    StackObj20 tmp;
    tmp.m0 = apArg2;
    StackObj20* arg = &tmp;
    tmp.m8 = &apArg3;
    tmp.m10 = &apArg1->m8;
    tmp.m18 = apArg1->m10;
    void* target = apArg1->m0->m0;
    NiNode_ForEachChild(target, arg, apArg3);
    return 1;
}
}   // namespace f4m_1401c49c0

// @f4 0x1401c4a20
// <lambda_ef41a04ce03ad144061c1f2d3cec361a>::operator()   bipedanim.cpp:569
namespace f4m_1401c4a30 {
struct Target_1401c4a30
{
    char pad00[0x14];
    uint32_t key;           // 0x14
};

struct Context_1401c4a30
{
    char pad00[0x1e50];
    uint32_t value;         // 0x1e50
};

struct Match_1401c4a30
{
    char pad00[0x28];
    uint32_t key;           // 0x28
    uint8_t kind;           // 0x2c
};

struct Object_1401c4a30;
struct Manager_1401c4a30;

extern char BSConnectPoint_ChildOrigin_TagS;
extern Manager_1401c4a30* TaskQueueInterface_pInstance;

Match_1401c4a30* NiObjectNET_GetExtraData(Object_1401c4a30* object, void* typeInfo);
void TaskQueueInterface_QueueBiped3DDetach(Manager_1401c4a30* manager, uint32_t* value, Object_1401c4a30* object, uint32_t flag);

struct Visitor_1401c4a30
{
    Target_1401c4a30* target;      // 0x00
    uint8_t* kind;                  // 0x08
    Context_1401c4a30** context;   // 0x10
    uint8_t* flag;                  // 0x18

    int lambda_ef41a04c_op_call(Object_1401c4a30* object);
};

int Visitor_1401c4a30::lambda_ef41a04c_op_call(Object_1401c4a30* object)
{
    Match_1401c4a30* match = NiObjectNET_GetExtraData(object, &BSConnectPoint_ChildOrigin_TagS);
    if (match && match->key == target->key && match->kind == *kind)
    {
        uint32_t value = (*context)->value;
        TaskQueueInterface_QueueBiped3DDetach(TaskQueueInterface_pInstance, &value, object, *flag);
    }
    return 1;
}
}   // namespace f4m_1401c4a30

// @f4 0x1401c4ac0
// <lambda_bb9b499b59714c92d63514925638e778>::operator()   bipedanim.cpp:830
namespace f4m_1401c4ad0 {
class DispatchInterface1401c4ad0_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t ShadowSceneNode_RemoveLight(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t PlayerCharacter_RemovePlayerLight(uint64_t, uint64_t, uint32_t);
class DispatchInterface1401c4ad0_7a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t TESObjectREFR_pPlayerRefr;
extern uint64_t pPlayer;

uint32_t lambda_bb9b499b_op_call(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    if (!(arg2 == 0)) {
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult251 = reinterpret_cast<DispatchInterface1401c4ad0_19*>(arg2)->Invoke();
        if (!(callResult251 == 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t value451 = *reinterpret_cast<const uint64_t*>(value391);
            ShadowSceneNode_RemoveLight(value451, callResult251);
            const uint64_t value531 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value571 = TESObjectREFR_pPlayerRefr;
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(value531);
            if (!(value641 != value571)) {
                outputValue1 = callResult251;
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult251)->value);
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
                const uint64_t value821 = pPlayer;
                const uint8_t value941 = *reinterpret_cast<const uint8_t*>(value781);
                PlayerCharacter_RemovePlayerLight(value821, reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint32_t>(value941));
                const uint64_t value1031 = outputValue1;
                if (!(value1031 == 0)) {
                    const uint32_t atomicValue1131 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1031)->value));
                    if (!(atomicValue1131 != 0)) {
                        const uint64_t value1191 = *reinterpret_cast<const uint64_t*>(value1031);
                        reinterpret_cast<DispatchInterface1401c4ad0_7a*>(value1031)->Invoke();
                    }
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_1401c4ad0

// @f4 0x1401c4ed0
// <lambda_ba6f0b0c00bed2701a84ac5f392bc874>::operator()   bipedanim.cpp:1808
namespace f4m_1401c4ee0 {
extern "C" void* NiObjectNET_GetExtraData(void* self, void* arg);
extern "C" void* BSClothExtraData_ExtraDataStr;

struct FUN_1401c4ee0_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool lambda_ba6f0b0c_op_call(FUN_1401c4ee0_Struct* self, void* arg)
{
    void* result = NiObjectNET_GetExtraData(arg, &BSClothExtraData_ExtraDataStr);
    uint8_t* flag = self->unk08;
    *flag = (result != nullptr) ? 1 : 0;
    return *self->unk08 != 0;
}
}   // namespace f4m_1401c4ee0

// @f4 0x1401c4f30
// <lambda_8a2b0c07a04a53207c7c700ccae44fb2>::operator()   bipedanim.cpp:1934
namespace f4m_1401c4f40 {
class Arg1;
struct Object;
struct Type2_18;
struct Type3_10;
struct Type4_0;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual unsigned __int64 V4();
};

struct Object
{
	Type4_0* p0;
	unsigned __int64 u8;
	Type3_10* p10;
	Type2_18* p18;
};

struct Type2_18
{
	unsigned char u0;
};

struct Type3_10
{
	unsigned int u0;
};

struct Type4_0
{
	unsigned __int64 u0;
};

unsigned __int64 BipedAnim_AttachSkinnedObject(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned char);

unsigned int lambda_8a2b0c07_op_call(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	unsigned __int64 r0 = apArg1->V4();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	unsigned __int64 r1 = BipedAnim_AttachSkinnedObject(apThis->u8, v0, 0, apThis->p10->u0, (unsigned char)apThis->p18->u0);
	apThis->p0->u0 = r1;
	}
	}
	return 1;
}
}   // namespace f4m_1401c4f40

// @f4 0x1401c5110
// <lambda_79cae000fc97e679212bbfba28f0089d>::operator()   bipedanim.cpp:2396
namespace f4m_1401c5120 {
enum BIPED_OBJECT
{
    BO_NONE = -1
};

namespace BSVisit
{
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

class BSGeometrySegmentData
{
public:
    void DisableSegment(unsigned int segmentIndex, unsigned int subSegmentIndex, bool disable);
    unsigned int GetSubSegmentIndex(unsigned int segmentIndex, unsigned int userIndex) const;
};

extern "C" unsigned int BSGeometrySegmentData_GetNumSegments(BSGeometrySegmentData* segmentData);

class BSGeometry
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual BSGeometrySegmentData* GetSegmentData();
};

struct HideHeadTriLambda
{
    BIPED_OBJECT* aeBipedObject;
};

// src: PC_PDB_2019 0x1401c5120
BSVisit::BSVisitControl lambda_79cae000_op_call(HideHeadTriLambda* self, BSGeometry* apGeom)
{
    BSGeometrySegmentData* segmentData = apGeom->GetSegmentData();
    if (segmentData)
    {
        int object = *self->aeBipedObject;
        for (unsigned int i = 0; i < BSGeometrySegmentData_GetNumSegments(segmentData); ++i)
        {
            unsigned int subSegmentIndex = segmentData->GetSubSegmentIndex(i, object + 30);
            if (subSegmentIndex != 0xff)
                segmentData->DisableSegment(i, subSegmentIndex, false);
        }
    }
    return BSVisit::Continue;
}
}   // namespace f4m_1401c5120

// @f4 0x1401c5600
// <lambda_61e0ec467b3df0da4e0b6deaa1d5790b>::operator()   bipedanim.cpp:2627
namespace f4m_1401c5610 {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Type1_0
{
	unsigned __int64 u0;
};

struct Type2_8
{
	unsigned __int64 u0;
};

void BipedAnim_AddMissingBones(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int lambda_61e0ec46_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	BipedAnim_AddMissingBones(apThis->p0->u0, auiArg1, apThis->p8->u0);
	return 1;
}
}   // namespace f4m_1401c5610

// @f4 0x1401c5640
// <lambda_bf3ef7aab69c4ec82789f7803a8defc9>::operator()   bipedanim.cpp:3005
namespace f4m_1401c5650 {
struct Vtbl_1401c5650 {
    uint64_t unk_field_1[8];
    void* (__fastcall* func40)(void*);
};

struct Obj_1401c5650 {
    Vtbl_1401c5650* vtable;
};

struct Result_1401c5650 {
    uint8_t unk000[0x140];
    uint64_t unk140;
};

extern "C" bool lambda_bf3ef7aa_op_call(uint8_t** out, Obj_1401c5650* obj)
{
    Result_1401c5650* result = static_cast<Result_1401c5650*>(obj->vtable->func40(obj));
    if (result != nullptr) {
        uint8_t* p = *out;
        *p = (result->unk140 != 0) ? 1 : 0;
    }
    uint8_t* p = *out;
    return *p != 0;
}
}   // namespace f4m_1401c5650

// @f4 0x1401c5690
// <lambda_170789d241c91d9361aaaea80beb7801>::operator()   bipedanim.cpp:3282
namespace f4m_1401c56a0 {
// The table this lookup reads and its first-stage lookup.  src: reasoned name
extern "C" uint8_t FixedStrings_strPrn[];
extern "C" void* NiObjectNET_GetExtraData(const void* pKey, void* pTable);

// Looks an entry up by key and reports whether the destination received one.
// src: reasoned name
bool lambda_170789d2_op_call(void*** pppDest, const void* pKey)
{
    *(*pppDest) = NiObjectNET_GetExtraData(pKey, FixedStrings_strPrn);
    return *(*pppDest) != NULL;
}
}   // namespace f4m_1401c56a0

// @f4 0x1401c56f0
// <lambda_1de7ca08cd97ca09d7edfc791ad4c76c>::operator()   bipedanim.cpp:3610
namespace f4m_1401c5700 {
// Saves the record to a stream: its pointer through slot +0x168, its value through slot +0x180, then a type-2
// trailer. Always reports success (0).
// src: reasoned name unknown; kept as the placeholder.

struct Stream1401c5700 {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void WritePointer(void* value);   // +0x168
    virtual void unk170();
    virtual void unk178();
    virtual void WriteUInt(uint32_t value);   // +0x180
};

struct Record1401c5700 {
    void* pointer;
    uint32_t value;
};

void bhkNPCollisionObject_SetMotionType(Stream1401c5700* stream, uint32_t kind);

uint32_t lambda_1de7ca08_op_call(Record1401c5700* record, Stream1401c5700* stream)
{
    stream->WritePointer(record->pointer);
    stream->WriteUInt(record->value);
    bhkNPCollisionObject_SetMotionType(stream, 2);
    return 0;
}
}   // namespace f4m_1401c5700

// @f4 0x1401c5750
// <lambda_a63eeb20e103bb1716a6bd86cc761209>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401c5760 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a63eeb20_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401c5760

// @f4 0x1401c57d0
// <lambda_9ebca2b19158103edeb1ba7a0dd5eea6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401c57e0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_9ebca2b1_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401c57e0

// @f4 0x1401c5820
// <lambda_7e5edb2002e2c70bdf0a79208ecc93ce>::<helper_func_cdecl>   bsqueuedresourcecollection.h:234
namespace f4m_1401c5830 {
// Same code as 0x141a02b80 (matched). Original name unknown.

bool lambda_7e5edb20()
{
    return false;
}
}   // namespace f4m_1401c5830

// @f4 0x1401c5830
// <lambda_7e5edb2002e2c70bdf0a79208ecc93ce>::operator bool (__cdecl*)(BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSR   bsqueuedresourcecollection.h:234
namespace f4m_1401c5840 {
// src: reasoned name

extern unsigned char lambda_7e5edb20_2[];

void* lambda_7e5edb20_operator_bool_cdecl_BSResource_RHandleType_const()
{
    return lambda_7e5edb20_2;
}
}   // namespace f4m_1401c5840

// @f4 0x1401c5840
// <lambda_fe292b1845a15aea88efb76a31f23f2d>::<lambda_fe292b1845a15aea88efb76a31f23f2d>   bsqueuedresourcecollection.h:216
namespace f4m_1401c5850 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_fe292b18_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1401c5850

// @f4 0x1401c5850
// <lambda_fe292b1845a15aea88efb76a31f23f2d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401c5860 {
extern void* DAT_1458d08a0;

void BSResource_Streamer_RescheduleEntry_4(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_fe292b18_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_4(static_cast<char*>(DAT_1458d08a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401c5860

// @f4 0x1401c58d0
// <lambda_64070ba24c208f6540ceb4df85be8ad6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401c58e0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_64070ba2_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401c58e0

// @f4 0x1401c5960
// <lambda_c223a6b84e953777dba2bb43ab7b267e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401c5970 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c223a6b8_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401c5970

// @f4 0x1401c59b0
// <lambda_c223a6b84e953777dba2bb43ab7b267e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401c59c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c223a6b8(ManagedObject* const& object)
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
}   // namespace f4m_1401c59c0

// @f4 0x1401c5a50
// <lambda_f7787319766fa6308afeebc3ed898815>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401c5a60 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_f7787319_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401c5a60

// @f4 0x1401c5a70
// <lambda_f7787319766fa6308afeebc3ed898815>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401c5a80 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_f7787319(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1401c5a80

// @f4 0x1401c5ac0
// <lambda_0e1d8e7b0a70d18e0a156661694b1d97>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401c5ad0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0e1d8e7b_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401c5ad0

// @f4 0x1401c5b10
// <lambda_0e1d8e7b0a70d18e0a156661694b1d97>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401c5b20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0e1d8e7b(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401c5b20

// @f4 0x1401c5b90
// <lambda_39cb396ce92d4a04313af07ec5aff8f1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401c5ba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_39cb396c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401c5ba0

// @f4 0x1401c5be0
// <lambda_39cb396ce92d4a04313af07ec5aff8f1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401c5bf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_39cb396c(ManagedObject* const& object)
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
}   // namespace f4m_1401c5bf0

// @f4 0x1401c5ca0
// <lambda_660359ddce2937705e7577c1bade6710>::operator()   aiprocess.h:1441
namespace f4m_1401c5cb0 {
class TESForm;
class FormEntryArray;

struct FormEntry1401c5cb0 {
    TESForm* form;
};

struct FormTypeCollector1401c5cb0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1401c5cb0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1401c5cb0(FormTypeCollector1401c5cb0* collector, const FormEntry1401c5cb0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1401c5cb0

// @f4 0x1401c5ce0
// <lambda_90c6c7417e8feb3a9a7c562057f4cf17>::operator()   aiprocess.h:1453
namespace f4m_1401c5cf0 {
void BSTArray_Add_2(void* apArg1);

int lambda_90c6c741_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1401c5cf0

// @f4 0x1401c5d20
// <lambda_e8e6ca5966f092b0f919d9da797bb8b6>::operator()   bgsobjectinstanceextra.h:177
namespace f4m_1401c5d30 {
// src: PC_PDB_2019 0x1401c5d30 (declaration types; members are read and written at byte offsets)

struct Item_1401c5d30 {
    uint64_t pad0[2];
    uint32_t flags;
    bool IsFlag7() const { return ((flags >> 7) & 1) != 0; }
};

struct Stack_1401c5d30 {
    uint8_t pad0[4];
    uint8_t b4;
    uint8_t pad5;
    uint8_t b6;
};

struct Args_1401c5d30 {
    Item_1401c5d30* item;
    uint8_t* value;
    uint64_t* list;
    uint64_t extra;
};

void NiNode_ForEachChild(uint64_t*, Args_1401c5d30*);

struct Tree_1401c5d30 {
    uint64_t* head;
    void Visit(Item_1401c5d30* item, uint8_t v, uint64_t* list, uint64_t extra)
    {
        Args_1401c5d30 args;
        args.item = item;
        args.value = &v;
        args.list = list;
        args.extra = extra;
        NiNode_ForEachChild(head, &args);
    }
};

struct Owner_1401c5d30 {
    Tree_1401c5d30* root;
    uint64_t list;
    uint64_t extra;
};

struct Outer_1401c5d30 {
    uint8_t* enabled;
    Owner_1401c5d30* owner;
};

int lambda_e8e6ca59_op_call(Outer_1401c5d30* a0, Item_1401c5d30* a1, Stack_1401c5d30* a2)
{
    if (!a2->b6) {
        if (!*a0->enabled || !a1->IsFlag7()) {
            Owner_1401c5d30* o = a0->owner;
            o->root->Visit(a1, a2->b4, &o->list, o->extra);
        }
    }
    return 1;
}
}   // namespace f4m_1401c5d30

// @f4 0x1401c5db0
// <lambda_2aef960eda00e421c07d088a0df43411>::operator()   aiprocess.h:1441
namespace f4m_1401c5dc0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_2aef960e_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1401c5dc0

// @f4 0x1401c5e00
// <lambda_a72887d3b1be46a31c4749e4bd96227b>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1401c5e10 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int lambda_e8e6ca59_op_call(void* object, void* found, uint32_t* source);

int lambda_a72887d3_op_call(void** object, uint32_t* source)
{
    void* found = BGSObjectInstanceExtra_GetModFromID(*source);
    if (found != NULL)
        return lambda_e8e6ca59_op_call(*object, found, source);
    return 1;
}
}   // namespace f4m_1401c5e10

// @f4 0x1401c5ed0
// BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>::Add<NiAVObject *>   bstarray.inl:629
namespace f4m_1401c5ee0 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    ReferencedObject* object;

    explicit ObjectPointer(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
class BSScrapArrayAllocator {
public:
    void* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add_3(ObjectPointerArray* array, ReferencedObject* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(object);
    return index;
}
}   // namespace f4m_1401c5ee0

// @f4 0x1401c5f40
// AllocateSufficient<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_1401c5f50 {
struct EightByteArrayStorage {
    uint64_t* data;
    uint32_t capacity;
};
struct EightByteArray : EightByteArrayStorage {
    uint32_t size;
};
struct HeapAllocatorView {
    const void* dispatch;
    EightByteArray* array;
};
extern "C" const void* const DAT_142c4a948[];
extern "C" bool BSTArrayBase_SetAllocSize(uint32_t* size, HeapAllocatorView* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t elementSize);

extern "C" void AllocateSufficient_f(EightByteArray* array, uint32_t additional)
{
    const uint32_t requested = array->size + additional;
    if (requested > array->capacity) {
        HeapAllocatorView allocator = { DAT_142c4a948, array };
        BSTArrayBase_SetAllocSize(&array->size, &allocator, array->capacity, requested, sizeof(uint64_t));
    }
}
}   // namespace f4m_1401c5f50

// @f4 0x1401c5fa0
// BipedAnim::CollectBipedAnimationProjects<6>   bipedanim.cpp:3035
namespace f4m_1401c5fb0 {
extern "C" void BSFixedString_ctor_2(void* self);
extern "C" bool BipedAnim_RetrieveProjectForBipedSlot(void* self, uint32_t index, void* out);
extern "C" void* BSTObjectArena_Reserve(void* self);
extern "C" void BSFixedString_ctor(void* self, const void* other);
extern "C" void BSFixedString_dtor(void* self);

struct BSFixedString_1401c5fb0 {
    void* data;
};

extern "C" bool BipedAnim_CollectBipedAnimationProjects(void* self, void* arg)
{
    BSFixedString_1401c5fb0 str;
    bool found = false;
    uint32_t i;
    BSFixedString_ctor_2(&str);
    i = 0;
    do {
        if (BipedAnim_RetrieveProjectForBipedSlot(self, i, &str)) {
            void* p = BSTObjectArena_Reserve(arg);
            if (p != nullptr) {
                BSFixedString_ctor(p, &str);
            }
            found = true;
        }
        ++i;
    } while (i < 0x2c);
    BSFixedString_dtor(&str);
    return found;
}
}   // namespace f4m_1401c5fb0

// @f4 0x1401c6070
// BSTArray<BGSObjectInstance,BSTArrayHeapAllocator>::ConstructItems<BGSObjectInstance const &>   bstarray.inl:1352
namespace f4m_1401c6080 {
void BGSObjectInstance_ctor_2(void* item, void* context);

struct Slot
{
    void* unk00;
    void* unk08;
};

struct SlotArray
{
    Slot* slots;
};

void BSTArray_ConstructItems(SlotArray* array, uint32_t index, uint32_t count, void* context)
{
    Slot* slot = &array->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
            BGSObjectInstance_ctor_2(slot, context);
        ++slot;
    }
}
}   // namespace f4m_1401c6080

// @f4 0x1401c60f0
// Find<BGSObjectInstance,ArrayEqualFunctor<BGSObjectInstance,BGSObjectInstance>,BSTArrayHeapAllocator,BGSObjectInstance>   bstarrayalg.h:197
namespace f4m_1401c6100 {
struct Entry
{
    uint64_t first;
    uint64_t second;
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint64_t first;
    uint64_t second;
};

int Find_f(Container* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (target->first == object->entries[startIndex].first &&
            target->second == object->entries[startIndex].second)
            result = startIndex;
    }
    return result;
}
}   // namespace f4m_1401c6100

// @f4 0x1401c6140
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::ForEach<<lambda_626d76149994807d5485aae6653c556a> >   bstarray.h:712
namespace f4m_1401c6150 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_626d7614_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_626d7614_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401c6150

// @f4 0x1401c61b0
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::ForEach<<lambda_85d514ab1754718b91a3565984871ead> >   bstarray.h:712
namespace f4m_1401c61c0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_85d514ab_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_2(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_85d514ab_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401c61c0

// @f4 0x1401c6220
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::ForEach<<lambda_91cfe80c27bc297ded60b35ddbcc811c> >   bstarray.h:712
namespace f4m_1401c6230 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_91cfe80c_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_3(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_91cfe80c_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401c6230

// @f4 0x1401c6290
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_48165cac60c71c22889d8ef3fe6d3c4d> >   bgsobjectinstanceextra.h:175
namespace f4m_1401c62a0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData(object, &holderPtr);
}
}   // namespace f4m_1401c62a0

// @f4 0x1401c62c0
// BipedAnim::ForEachBipedObject<BuildObjectArrayFunctor>   bipedanim.h:189
namespace f4m_1401c62d0 {
class TBO_InstanceData;

class TESForm
{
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
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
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
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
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
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual bool IsBoundObject() const;  // 170
};

class BGSObjectInstance
{
public:
	bool operator==(const BGSObjectInstance& rhs) const { return object == rhs.object && instanceData == rhs.instanceData; }
	TESForm* object;                 // 00
	TBO_InstanceData* instanceData;  // 08
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
	unsigned Add(const T& item);
	const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
	unsigned Find(const T& item) const
	{
		unsigned found = 0xFFFFFFFF;
		for (unsigned i = 0; i < size; ++i) {
			if (found != 0xFFFFFFFF)
				break;
			if (item == (*this)[i])
				found = i;
		}
		return found;
	}
};

struct BuildObjectArrayFunctor
{
	BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>* pArray;

	bool operator()(const BGSObjectInstance& arObject) const
	{
		if (arObject.object && arObject.object->IsBoundObject()) {
			if (pArray->Find(arObject) == 0xFFFFFFFF)
				pArray->Add(arObject);
		}
		return true;
	}
};

struct BIPOBJECT
{
	BGSObjectInstance instance;  // 00
	uint8_t unk10[0x48];
};

class BipedAnim
{
public:
	template <class F> void ForEachBipedObject(const F& visitor) const;

	uint8_t unk00[0x10];
	BIPOBJECT objects[44];  // 10
};

// src: PC_PDB_2019 0x1401c62d0
template <>
void BipedAnim::ForEachBipedObject<BuildObjectArrayFunctor>(const BuildObjectArrayFunctor& visitor) const
{
	for (int i = 0; i < 44; ++i)
		visitor(objects[i].instance);
}
}   // namespace f4m_1401c62d0

// @f4 0x1401c63a0
// NiNode::ForEachChild<<lambda_61e0ec467b3df0da4e0b6deaa1d5790b> >   ninode.inl:64
namespace f4m_1401c63b0 {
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

// A bounding sphere.  src: RTTI (NiBound); layout src: reasoned
struct NiBound {
    float center[3];
    float radius;
};

// The collision object of a scene-graph object.  src: RTTI
class NiCollisionObject;

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_61e0ec467b3df0da4e0b6deaa1d5790b_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult NiNode_ForEachChild_2(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

// The parts an actor wears.  src: RTTI
class BipedAnim {
public:
    // BipedAnim::AddMissingBones  // src: modding community (Buffout 4 PDB)
    static void BipedAnim_AddMissingBones(NiNode* skeleton, NiAVObject* object, NiNode* root);
};

// _lambda_61e0ec467b3df0da4e0b6deaa1d5790b_: adds the missing bones of each child (its type has no name in C++).
struct AddBones61e0ec46 {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        BipedAnim::BipedAnim_AddMissingBones(skeleton, child, root);
        return BSContainer::kContinue;
    }

    NiNode*& skeleton;
    NiNode*& root;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::NiNode_ForEachChild_2<AddBones61e0ec46>(AddBones61e0ec46& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace f4m_1401c63b0

// @f4 0x1401c6410
// NiNode::ForEachChild<<lambda_8a2b0c07a04a53207c7c700ccae44fb2> >   ninode.inl:64
namespace f4m_1401c6420 {
class Child_1401c6420 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void* GetTarget();
};

struct Owner_1401c6420 {
    char pad000[0x128];
    Child_1401c6420** children;     // 0x128
    char pad130[2];
    uint16_t childCount;            // 0x132
};

struct Closure_1401c6420 {
    void** result;                  // 0x00
    void* context;                  // 0x08
    uint32_t* mode;                 // 0x10
    uint8_t* flag;                  // 0x18
};

void* BipedAnim_AttachSkinnedObject(void* context, void* target, void* zero, uint32_t mode, uint8_t flag);

int NiNode_ForEachChild_3(Owner_1401c6420* owner, Closure_1401c6420* closure)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= owner->childCount)
            done = true;
        else
        {
            Child_1401c6420* child = owner->children[i];
            if (child)
            {
                void* target = child->GetTarget();
                if (target)
                    *closure->result = BipedAnim_AttachSkinnedObject(closure->context, target, 0, *closure->mode, *closure->flag);
            }
            ++i;
        }
    }
    return 1;
}
}   // namespace f4m_1401c6420

// @f4 0x1401c64a0
// NiNode::ForEachChild<<lambda_ef41a04ce03ad144061c1f2d3cec361a> >   ninode.inl:64
namespace f4m_1401c64b0 {
// src: PC_PDB_2019 class and member names, with scene object layouts from the modding community.
class BSFixedString;
class NiTimeController;
class NiCollisionObject;
class NiNode;
class TESObjectREFR;

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;

    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
    uint16_t m_usExtraDataSize;
    uint16_t m_usMaxSize;
};

class NiMatrix3
{
public:
    float m_aafEntry[3][4];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    TESObjectREFR* m_pkUserData;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

namespace BSContainer
{
    // src: PC_PDB_2019 enum type. The enumerator describes completing the traversal.
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: Reasoned names for the attachment key checked before queuing a detach.
class BipedAttachmentExtraData : public NiExtraData
{
public:
    const char* parentName;
    const char* attachmentName;
    uint32_t partID;
    bool firstPerson;
};

// src: PC_PDB_2019 handle type and task queue member.
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TaskQueueInterface
{
public:
    void QueueBiped3DDetach(ObjectRefHandle owner, NiAVObject* __restrict child, bool deferRemoval);
};

class TESForm;
class TESObjectARMA;
class TESModel;
class BGSObjectInstanceExtra;
class BShkbAnimationGraph;
class BSAnimationGraphManager;
class BGSTextureSet;

// src: Modding community biped inventory layout. The attachment key names are reasoned.
struct BIPOBJECT
{
    TESForm* item;
    const BGSObjectInstanceExtra* modExtra;
    uint32_t slot;
    uint32_t partID;
    TESObjectARMA* addon;
    TESModel* part;
    NiPointer<NiAVObject> partClone;
    BShkbAnimationGraph* animationGraph;
    BSAnimationGraphManager* graphManager;
    BGSTextureSet* textureSet;
    NiPointer<NiAVObject> attachParent;
    NiPointer<NiAVObject> attachChild;
};

class BipedAnim
{
public:
    uint32_t refCount;
    NiPointer<NiNode> root;
    BIPOBJECT objects[44];
    BIPOBJECT bufferedObjects[44];
    ObjectRefHandle actorRef;
};

extern const BSFixedString BSConnectPoint_ChildOrigin_TagS;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

// src: Reasoned names for the detach operation's captures.
struct QueueBipedDetach
{
    const BIPOBJECT& part;
    const bool& firstPerson;
    BipedAnim* const& biped;
    const bool& deferRemoval;

    BSContainer::ForEachResult operator()(NiAVObject* child) const
    {
        if (!child)
            return BSContainer::kContinue;

        const BipedAttachmentExtraData* attachment =
            static_cast<const BipedAttachmentExtraData*>(child->GetExtraData(BSConnectPoint_ChildOrigin_TagS));
        if (attachment && attachment->partID == part.partID && attachment->firstPerson == firstPerson)
            TaskQueueInterface_pInstance->QueueBiped3DDetach(biped->actorRef, child, deferRemoval);

        return BSContainer::kContinue;
    }
};

class NiNode : public NiAVObject
{
public:
    template <class Functor>
    BSContainer::ForEachResult ForEachChild(const Functor& aFunctor) const;

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019 0x1401c64b0
template <>
BSContainer::ForEachResult NiNode::ForEachChild<QueueBipedDetach>(const QueueBipedDetach& aFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t index = 0; result == BSContainer::kContinue && index < m_kChildren.m_usSize; ++index)
    {
        NiAVObject* child = m_kChildren.m_pBase[index].m_pObject;
        result = aFunctor(child);
    }
    return result;
}
}   // namespace f4m_1401c64b0

// @f4 0x1401c6560
// BGSObjectInstanceExtra::ForEachMod<<lambda_e8e6ca5966f092b0f919d9da797bb8b6> >   bgsobjectinstanceextra.h:162
namespace f4m_1401c6570 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData(owner, &saved);
}
}   // namespace f4m_1401c6570

// @f4 0x1401c6580
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_a72887d3b1be46a31c4749e4bd96227b> >   bgsobjectinstanceextra.h:144
namespace f4m_1401c6590 {
// addr: 0x1401c6590

namespace BGSMod {
namespace Attachment {
class Mod_1401c6590
{
public:
    char m_pad00[0x10];
    unsigned int uiFormFlags;   // +0x10
};
}
}

// One typed block of a data buffer: byte size and type id packed together.
struct BSDataBufferBlock_1401c6590
{
    unsigned int uiSize : 24;
    unsigned int uiType : 8;
};

template <unsigned int N>
class BSTDataBuffer_1401c6590
{
public:
    char* pData;            // +0x00
    unsigned int uiSize;    // +0x08

    template <class T>
    unsigned int GetData(unsigned int auiType, T*& arpData) const
    {
        arpData = 0;
        if (pData)
        {
            const BSDataBufferBlock_1401c6590* pBlock = (const BSDataBufferBlock_1401c6590*)(pData + uiSize);
            if (pBlock)
            {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < N; ++i, ++pBlock)
                {
                    if (pBlock->uiType == auiType)
                    {
                        arpData = (T*)(pData + uiOffset);
                        return pBlock->uiSize / sizeof(T);
                    }
                    if (pBlock->uiType == 0xff)
                    {
                        break;
                    }
                    uiOffset += pBlock->uiSize;
                }
            }
        }
        return 0;
    }
};

struct ModIndexData_1401c6590
{
    unsigned int uiModID;       // +0x00
    unsigned char ucAttachIndex;// +0x04
    unsigned char ucRank;       // +0x05
    bool bDisabled;             // +0x06
};

struct ModIndexFunctor_1401c6590;

class BGSObjectInstanceExtra_1401c6590
{
public:
    char m_pad00[0x18];
    const BSTDataBuffer_1401c6590<1>* pData;  // +0x18
    unsigned short usItemIndex;     // +0x20

    void BGSObjectInstanceExtra_ForEachModIndexData(ModIndexFunctor_1401c6590& arFunctor) const;
};

BGSMod::Attachment::Mod_1401c6590* BGSObjectInstanceExtra_GetModFromID(unsigned int auiModID);   // BGSObjectInstanceExtra::GetModFromID

struct ApplyModFunctor_1401c6590
{
    BGSMod::Attachment::Mod_1401c6590* pMod;
    unsigned char* pucAttachIndex;
    void* pTarget;
    void* pUser;
};

void NiNode_ForEachChild(void* apObject, ApplyModFunctor_1401c6590& arFunctor);

inline void ApplyToObject(void* apObject, void* apUser, BGSMod::Attachment::Mod_1401c6590* apMod, unsigned char* apucAttachIndex, void* apTarget)
{
    ApplyModFunctor_1401c6590 functor = { apMod, apucAttachIndex, apTarget, apUser };
    NiNode_ForEachChild(apObject, functor);
}

struct ModVisitor_1401c6590
{
    void** ppObject;    // +0x00
    void* target;       // +0x08
    void* pUser;        // +0x10

    void operator()(BGSMod::Attachment::Mod_1401c6590* apMod, unsigned char aucAttachIndex)
    {
        ApplyToObject(*ppObject, pUser, apMod, &aucAttachIndex, &target);
    }
};

struct FilteredModVisitor_1401c6590
{
    const bool* pbSkipFlagged;
    ModVisitor_1401c6590* pVisitor;

    void operator()(BGSMod::Attachment::Mod_1401c6590* apMod, const unsigned char& aucAttachIndex)
    {
        if (*pbSkipFlagged && ((unsigned char)(apMod->uiFormFlags >> 7) & 1))
        {
            return;
        }
        (*pVisitor)(apMod, aucAttachIndex);
    }
};

struct ModIndexFunctor_1401c6590
{
    FilteredModVisitor_1401c6590* pFunctor;

    void operator()(ModIndexData_1401c6590& arData)
    {
        BGSMod::Attachment::Mod_1401c6590* pMod = BGSObjectInstanceExtra_GetModFromID(arData.uiModID);
        if (pMod)
        {
            const bool bDisabled = arData.bDisabled;
            FilteredModVisitor_1401c6590& rFunctor = *pFunctor;
            if (!bDisabled)
                rFunctor(pMod, arData.ucAttachIndex);
        }
    }
};

// src: public PC_PDB_2019 0x1401c6590 BGSObjectInstanceExtra::ForEachModIndexData
void BGSObjectInstanceExtra_1401c6590::BGSObjectInstanceExtra_ForEachModIndexData(ModIndexFunctor_1401c6590& arFunctor) const
{
    if (pData)
    {
        ModIndexData_1401c6590* pIndexData;
        unsigned int uiCount = pData->GetData(0, pIndexData);
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            arFunctor(pIndexData[i]);
        }
    }
}
}   // namespace f4m_1401c6590

// @f4 0x1401c6860
// IsInArray<BGSObjectInstance,ArrayEqualFunctor<BGSObjectInstance,BGSObjectInstance>,BSTArrayHeapAllocator,BGSObjectInstance>   bstarrayalg.h:305
namespace f4m_1401c6870 {
// An entry of the local form ID table: two 64-bit words compared as a unit.
struct ScopeEntry {
    uint64_t low;
    uint64_t high;
};

// Table of scope entries with the element count in the functor vtable slot
// that follows the allocator pointer.
struct ScopeTable {
    ScopeEntry* entries;
    uint64_t unused;
    uint32_t size;
};

// Returns true when no entry of the table matches the given 16-byte key.
bool IsInArray_f(ScopeTable* table, const ScopeEntry* key) {
    uint32_t index = 0;
    uint32_t found = 0xFFFFFFFF;
    for (; index < table->size && found == 0xFFFFFFFF; ++index) {
        const ScopeEntry& entry = table->entries[index];
        if (key->low == entry.low && key->high == entry.high) {
            found = index;
        }
    }
    return found != 0xFFFFFFFF;
}
}   // namespace f4m_1401c6870

// @f4 0x1401c68c0
// IsInArray<BGSObjectInstance,BSTArrayHeapAllocator,BGSObjectInstance>   bstarrayalg.h:310
namespace f4m_1401c68d0 {
struct BindingKey
{
    const void* handler;
    const void* context;

    bool operator==(const BindingKey& other) const
    {
        return handler == other.handler && context == other.context;
    }
};

struct BindingArray
{
    const BindingKey* entries;
    void* allocator;
    uint32_t count;
};

bool IsInArray_2(const BindingArray* bindings, const BindingKey& key)
{
    uint32_t index = 0;
    uint32_t found = uint32_t(-1);
    const uint32_t count = bindings->count;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (found != uint32_t(-1))
                break;
            const BindingKey* entry = reinterpret_cast<const BindingKey*>(
                reinterpret_cast<const uint8_t*>(bindings->entries) + byteOffset);
            if (key == *entry)
                found = index;
            ++index;
            byteOffset += sizeof(BindingKey);
        } while (index < count);
    }
    return found != uint32_t(-1);
}
}   // namespace f4m_1401c68d0

// @f4 0x1401c6920
// BSVisit::TraverseScenegraphAVObjects<<lambda_170789d241c91d9361aaaea80beb7801> >   bsnodevisitation.h:431
namespace f4m_1401c6930 {
extern void* NiObjectNET_GetExtraData(void*, void*);
extern unsigned char FixedStrings_strPrn[];

struct Object {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* v4();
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

    int BSVisit_TraverseScenegraphAVObjects_2(void*** arg);
};

int Object::BSVisit_TraverseScenegraphAVObjects_2(void*** arg)
{
    uint32_t i = 0;
    int result = 0;
    if (this) {
        **arg = NiObjectNET_GetExtraData(this, FixedStrings_strPrn);
        result = (**arg != nullptr);
        if (result == 2) {
            result = 0;
        } else {
            void* inner = this->v4();
            if (inner) {
                uint32_t count = *(uint16_t*)((uint8_t*)inner + 0x132);
                if (count != 0) {
                    do {
                        if (result == 1) {
                            break;
                        }
                        Object* child = *(Object**)(*(uint8_t**)((uint8_t*)inner + 0x128) + (uint64_t)i * 8);
                        result = child->BSVisit_TraverseScenegraphAVObjects_2(arg);
                        ++i;
                    } while (i < count);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c6930

// @f4 0x1401c69e0
// BSVisit::TraverseScenegraphAVObjects<<lambda_b548809170cc7245b61d6187626d0412> >   bsnodevisitation.h:431
namespace f4m_1401c69f0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_b5488091_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_3(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_b5488091_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_3(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c69f0

// @f4 0x1401c6ab0
// BSVisit::TraverseScenegraphAVObjects<<lambda_ba6f0b0c00bed2701a84ac5f392bc874> >   bsnodevisitation.h:431
namespace f4m_1401c6ac0 {
void* NiObjectNET_GetExtraData(void*, void*);
extern uint8_t BSClothExtraData_ExtraDataStr;

struct Visitor {
    void* m0;
    uint8_t* pFlag;
};

class Object {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
};

struct Node {
    uint8_t pad0[0x128];
    Object** objects;
    uint8_t pad1[0x2];
    uint16_t count;
};

int BSVisit_TraverseScenegraphAVObjects_4(Object* apAVObject, const Visitor& visitor)
{
    uint32_t i = 0;
    int result = 0;
    if (apAVObject) {
        bool found = NiObjectNET_GetExtraData(apAVObject, &BSClothExtraData_ExtraDataStr) != 0;
        visitor.pFlag[0] = found;
        result = (visitor.pFlag[0] != 0);
        if (result == 2) {
            result = 0;
        } else {
            Node* node = (Node*)apAVObject->vf4();
            if (node) {
                uint32_t count = node->count;
                if (count != 0) {
                    do {
                        if (result == 1)
                            break;
                        Object* child = node->objects[i];
                        result = BSVisit_TraverseScenegraphAVObjects_4(child, visitor);
                        ++i;
                    } while (i < count);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c6ac0

// @f4 0x1401c6b70
// BSVisit::TraverseScenegraphAVObjects<<lambda_bb9b499b59714c92d63514925638e778> >   bsnodevisitation.h:431
namespace f4m_1401c6b80 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_bb9b499b_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_5(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_bb9b499b_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_5(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c6b80

// @f4 0x1401c6c40
// BSVisit::TraverseScenegraphAVObjects<<lambda_bf3ef7aab69c4ec82789f7803a8defc9> >   bsnodevisitation.h:431
namespace f4m_1401c6c50 {
// Scene graph visit: stops at the first object whose geometry has a skin.

struct Object3_1401c6c50;

struct Geometry_1401c6c50
{
    char pad0[0x140];
    void* skinInstance;  // +0x140
};

struct Object2_1401c6c50
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Object3_1401c6c50* unk20();  // +0x20
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Geometry_1401c6c50* unk40();  // +0x40
};

struct Object3_1401c6c50 : Object2_1401c6c50
{
    char pad8[0x120];
    Object2_1401c6c50** children;  // +0x128
    unsigned short capacity;          // +0x130
    unsigned short count;             // +0x132

    Object2_1401c6c50* GetAt(unsigned int index) const { return children[index]; }
};

enum BSVisitControl_1401c6c50
{
    kContinue_1401c6c50 = 0,
    kStop_1401c6c50 = 1,
    kSkipChildren_1401c6c50 = 2
};

struct Visitor_1401c6c50
{
    bool* found;

    BSVisitControl_1401c6c50 operator()(Object2_1401c6c50* obj) const
    {
        Geometry_1401c6c50* geom = obj->unk40();
        if (geom)
            *found = geom->skinInstance != 0;
        return *found ? kStop_1401c6c50 : kContinue_1401c6c50;
    }
};

// src: PC_PDB_2019 0x1401c6c50
BSVisitControl_1401c6c50 BSVisit_TraverseScenegraphAVObjects(Object2_1401c6c50* apAVObject, const Visitor_1401c6c50& visitor)
{
    BSVisitControl_1401c6c50 result = kContinue_1401c6c50;
    if (apAVObject) {
        result = visitor(apAVObject);
        if (result == kSkipChildren_1401c6c50) {
            result = kContinue_1401c6c50;
        } else {
            Object3_1401c6c50* node = apAVObject->unk20();
            if (node) {
                unsigned int count = node->count;
                for (unsigned int i = 0; i < count && result != kStop_1401c6c50; ++i)
                    result = BSVisit_TraverseScenegraphAVObjects(node->GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c6c50

// @f4 0x1401c6d10
// BSVisit::TraverseScenegraphGeometries<<lambda_08be9c4398c7ca5465977db7abd0941d> >   bsnodevisitation.h:165
namespace f4m_1401c6d20 {
extern "C" void TESNPC_ScaleSkinBones(void* p, void* arg, uint32_t a, uint32_t b);

struct NiNode_1401c6d20;
struct BSGeom_1401c6d20 {
    uint8_t pad00[0x140];
    void* p140;
};
struct NiAVObject_1401c6d20 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_1401c6d20* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_1401c6d20* IsGeometry();
};
struct NiNode_1401c6d20 : public NiAVObject_1401c6d20 {
    uint8_t pad08[0x120];
    NiAVObject_1401c6d20** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_1401c6d20 {
    void* pad00;
    void* arg;
    uint32_t operator()(BSGeom_1401c6d20* g) const {
        if (g->p140) {
            TESNPC_ScaleSkinBones(g->p140, arg, 0, 0);
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1401c6d20
uint32_t Traverse_1401c6d20(NiAVObject_1401c6d20* obj, Functor_1401c6d20& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_1401c6d20* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_1401c6d20* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_1401c6d20* child = node->children[i];
                    res = Traverse_1401c6d20(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_1401c6d20

// @f4 0x1401c6dd0
// BSVisit::TraverseScenegraphGeometries<<lambda_46f8217d3df31a7dcc502b7f6b06aa17> >   bsnodevisitation.h:165
namespace f4m_1401c6ea0 {
extern "C" void* StripFaceBonesName_f(void* outStr, void* namePtr);
extern "C" void NiObjectNET_SetName(void* g, void* str);
extern "C" void BSFixedString_dtor(void* str);

struct NiNode_1401c6ea0;
struct BSGeom_1401c6ea0 {
    uint8_t pad00[0x10];
    void* name;
    uint8_t pad18[0x128];
    void* p140;
};
struct NiAVObject_1401c6ea0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_1401c6ea0* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_1401c6ea0* IsGeometry();
};
struct NiNode_1401c6ea0 : public NiAVObject_1401c6ea0 {
    uint8_t pad08[0x120];
    NiAVObject_1401c6ea0** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_1401c6ea0 {

    uint32_t operator()(BSGeom_1401c6ea0* g) const {
        if (g->p140) {
            uint64_t tmp;
            void* s = StripFaceBonesName_f(&tmp, &g->name);
            NiObjectNET_SetName(g, s);
            BSFixedString_dtor(&tmp);
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1401c6ea0
uint32_t Traverse_1401c6ea0(NiAVObject_1401c6ea0* obj, Functor_1401c6ea0& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_1401c6ea0* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_1401c6ea0* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_1401c6ea0* child = node->children[i];
                    res = Traverse_1401c6ea0(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_1401c6ea0

// @f4 0x1401c6ec0
// BSVisit::TraverseScenegraphGeometries<<lambda_79cae000fc97e679212bbfba28f0089d> >   bsnodevisitation.h:165
namespace f4m_1401c6de0 {
struct Node_1401c6de0;
struct Leaf_1401c6de0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1401c6de0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1401c6de0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1401c6de0* AsLeaf();
};

struct Node_1401c6de0 {
    uint8_t unk00[0x128];
    Object_1401c6de0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_79cae000_op_call(void* visitor, Leaf_1401c6de0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_1401c6de0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401c6de0* leaf = object->AsLeaf()) {
            result = lambda_79cae000_op_call(visitor, leaf);
        } else if (Node_1401c6de0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401c6de0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c6de0

// @f4 0x1401c6f80
// BSVisit::TraverseScenegraphGeometries<DoAdjustSkinComplexion>   bsnodevisitation.h:130
namespace f4m_1401c6f90 {
struct Node_1401c6f90;
struct Leaf_1401c6f90;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1401c6f90 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1401c6f90* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1401c6f90* AsLeaf();
};

struct Node_1401c6f90 {
    uint8_t unk00[0x128];
    Object_1401c6f90** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int DoAdjustSkinComplexion_op_call(void* visitor, Leaf_1401c6f90* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_2(Object_1401c6f90* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401c6f90* leaf = object->AsLeaf()) {
            result = DoAdjustSkinComplexion_op_call(visitor, leaf);
        } else if (Node_1401c6f90* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401c6f90* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_2(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c6f90

// @f4 0x1401c7040
// BSVisit::TraverseScenegraphGeometries<`anonymous namespace'::RemoveDecalsFunctor>   bsnodevisitation.h:130
namespace f4m_1401c7050 {
struct Node_1401c7050;
struct Leaf_1401c7050;

class Object_1401c7050 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_1401c7050* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf_1401c7050* unk40();
};

struct Node_1401c7050 {
    uint8_t unk00[0x128];
    Object_1401c7050** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

extern void* DAT_1458d4660;

void BGSDecalManager_RemoveAllDecalsFrom3D(void* manager, Leaf_1401c7050* leaf);

int BSVisit_TraverseScenegraphGeometries_5(Object_1401c7050* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401c7050* leaf = object->unk40()) {
            BGSDecalManager_RemoveAllDecalsFrom3D(DAT_1458d4660, leaf);
        } else if (Node_1401c7050* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401c7050* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_5(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c7050

// @f4 0x1401c7110
// BSVisit::TraverseScenegraphNPCollision<<lambda_1de7ca08cd97ca09d7edfc791ad4c76c> >   bsnodevisitation.h:241
namespace f4m_1401c7120 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_1de7ca08_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_1de7ca08_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c7120

// @f4 0x1401c7220
// BGSObjectInstanceT<TESObjectARMO>::BGSObjectInstanceT<TESObjectARMO>   bgsobjectinstance.h:63
namespace f4m_1401c7230 {
void BGSObjectInstance_ctor(void* apThis);

void* BGSObjectInstanceT_ctor(void* apThis)
{
	BGSObjectInstance_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1401c7230

// @f4 0x1401c7240
// BGSObjectInstanceT<TESObjectWEAP>::BGSObjectInstanceT<TESObjectWEAP>   bgsobjectinstance.h:64
namespace f4m_1401c7250 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void BGSObjectInstance_ctor(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 BGSObjectInstanceT_ctor_2(unsigned __int64 auiArg0, Arg1* apArg1)
{
	BGSObjectInstance_ctor(auiArg0, apArg1->u0, apArg1->u8);
	return auiArg0;
}
}   // namespace f4m_1401c7250

// @f4 0x1401c7260
// BSScrapArray<NiPointer<NiAVObject> >::BSScrapArray<NiPointer<NiAVObject> >   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1401c7270 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1401c7270
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401c72d0
// BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>::BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1401c72e0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1401c72e0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401c7570
// OwnedController::OwnedController   referenceeffectcontrollers.h:210
namespace f4m_1401c7580 {
class TESForm;
class TESObjectREFR;
class BGSArtObject;
class NiAVObject;
class TESEffectShader;
class OwnedController;

struct RefCountedNiObject {
    char pad00[8];
    volatile long refCount;
};

struct BSPointerHandleTESObjectREFR {
    uint64_t value;
};

extern "C" uint32_t BSPointerHandleManagerInterface_CreateHandle(BSPointerHandleTESObjectREFR* result, TESObjectREFR* target);
extern "C" void OwnedController_SetTargetReference(OwnedController* controller, TESObjectREFR* target);
extern "C" void OwnedController_UpdateAttachRootOverride(OwnedController* controller);

extern uint32_t BSUntypedPointerHandle_hNull;
extern void* DAT_142c5d9b8;

class ReferenceEffectController {
public:
    void* vtable;
};

class OwnedController : public ReferenceEffectController {
public:
    OwnedController(TESObjectREFR* apTarget, BGSArtObject* apArt, TESObjectREFR* apFacingTarget, NiAVObject* apAttachRootOverride);

    TESEffectShader* pShader;
    BGSArtObject* pArt;
    NiAVObject* spAttachRootOverride;
    BSPointerHandleTESObjectREFR hTarget;
    BSPointerHandleTESObjectREFR hFacingTarget;
};

// src: PC_PDB_2019 0x1401c7580
OwnedController::OwnedController(TESObjectREFR* apTarget, BGSArtObject* apArt, TESObjectREFR* apFacingTarget, NiAVObject* apAttachRootOverride)
{
    ReferenceEffectController::vtable = &DAT_142c5d9b8;
    pShader = nullptr;
    pArt = apArt;
    spAttachRootOverride = apAttachRootOverride;
    if (apAttachRootOverride) {
        _InterlockedIncrement(&((RefCountedNiObject*)apAttachRootOverride)->refCount);
    }
    hTarget.value = 0;
    uint32_t handleValue;
    if (apFacingTarget && (*(uint32_t*)((uint8_t*)apFacingTarget + 0x28) & 0x3ff) == 0) {
        handleValue = BSUntypedPointerHandle_hNull;
    }
    else {
        BSPointerHandleTESObjectREFR result;
        BSPointerHandleManagerInterface_CreateHandle(&result, apFacingTarget);
        handleValue = (uint32_t)result.value;
    }
    *(uint32_t*)((uint8_t*)this + 0x24) = handleValue;
    OwnedController_SetTargetReference(this, apTarget);
    OwnedController_UpdateAttachRootOverride(this);
}
}   // namespace f4m_1401c7580

// @f4 0x1401c7670
// BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>::~BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401c7680 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiAVObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};


// BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>
struct NiPointerNiAVObjectArray : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: releases every item, frees the block, then runs the base destructor.
void NiPointerNiAVObjectArray::BSTArray_dtor()
{
    if (data) {
        NiPointer<NiAVObject>* items = (NiPointer<NiAVObject>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<NiAVObject>();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1401c7680

// @f4 0x1401c7770
// BSCloningProcess::~BSCloningProcess
namespace f4m_1401c7780 {
extern "C" {
    void BSTScatterTableBase_dtor(void* param);
    void BSTScatterTableBase_dtor_2(void* param);
}

void BSCloningProcess_dtor(void* param) {
    BSTScatterTableBase_dtor((uint8_t*)param + 0x38);
    BSTScatterTableBase_dtor_2((uint8_t*)param + 8);
}
}   // namespace f4m_1401c7780

// @f4 0x1401c7790
// BSModelDB::HandleListHead::HandleList::~HandleList
namespace f4m_1401c77a0 {
class NiNode;

template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint64_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

extern "C" ModelDB* DAT_1458cd0a0;

template <class T, class DB>
BSResource::RHandleType<T, DB>::~RHandleType() {
    T* pEntry = this->pEntry;
    if (pEntry) {
        DB* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry))
            pDB->ReleaseQueue.Push(pEntry);
    }
}

namespace BSModelDB {
    class HandleListHead {
    public:
        class HandleList {
        public:
            BSResource::RHandleType<ModelEntry, ModelDB> hHandle;
            HandleList* pNext;
            ~HandleList();
        };
    };
}

// src: PC_PDB_2019 0x1401c77a0
BSModelDB::HandleListHead::HandleList::~HandleList() {
}
}   // namespace f4m_1401c77a0

// @f4 0x1401c7800
// OwnedController::~OwnedController
namespace f4m_1401c7810 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x18];
	NiRefObject* p18;
};
void ReferenceEffectController_dtor(Object* apThis);

void OwnedController_dtor(Object* apThis)
{
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	ReferenceEffectController_dtor(apThis);
}
}   // namespace f4m_1401c7810

// @f4 0x1401c7830
// BSTSmartPointer<WeaponAnimationGraphManagerHolder,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1401c7840 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x8];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* BSTSmartPointer_op_assign(RefPointerSlot* target, RefPointerSlot* source)
{
    RefObject* newPointer = source->pointer;
    RefObject* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                oldPointer->unknown000(1);
        }
    }
    return target;
}
}   // namespace f4m_1401c7840

// @f4 0x1401c7870
// BSTSmartPointer<WeaponAnimationGraphManagerHolder,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1401c7880 {
// A reference-counted object with a virtual destructor; the count lives at +0x10.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x8];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign_2(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign_2(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_1401c7880

// @f4 0x1401c78b0
// NiPointer<ModelReferenceEffect>::operator=   nismartpointer.h:143
namespace f4m_1401c78c0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_2(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1401c78c0

// @f4 0x1401c78f0
// NiPointer<ModelReferenceEffect>::operator=   nismartpointer.h:155
namespace f4m_1401c7900 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_3(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1401c7900

// @f4 0x1401c7930
// NiPointer<NiNode>::operator=   nismartpointer.h:143
namespace f4m_1401c7940 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1401c7940

// @f4 0x1401c7970
// NiPointer<NiObject>::operator=   nismartpointer.h:155
namespace f4m_1401c7980 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_4(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1401c7980

// @f4 0x1401c79b0
// NiPointer<NiTexture>::operator=   nismartpointer.h:143
namespace f4m_1401c79c0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_5(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1401c79c0

// @f4 0x1401c7bb0
// BuildObjectArrayFunctor::operator()   bipedanim.cpp:3221
namespace f4m_1401c7bc0 {
// BuildObjectArrayFunctor::operator()  // src: PDB 1.10.155

struct TESForm;
struct BIPED_OBJECT;

struct BGSObjectInstance {
    TESForm* pObject;  // src: PDB 1.10.155
};

struct BIPOBJECT {
    BGSObjectInstance Parent;  // src: PDB 1.10.155
};

struct TESFormVTbl {
    unsigned char reserved[0x170];
    unsigned char (*IsBoundObject)(TESForm* self, const BIPED_OBJECT* object);  // src: PDB 1.10.155
};

struct TESForm {
    TESFormVTbl* vtable;
};

// BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct BGSObjectInstanceArray;

bool IsInArray_2(BGSObjectInstanceArray* array, const BGSObjectInstance* item);
void BSTArray_Add_4(BGSObjectInstanceArray* array, const BGSObjectInstance* item);

struct BuildObjectArrayFunctor {
    BGSObjectInstanceArray* rObjectA;  // src: PDB 1.10.155
};

char BuildObjectArrayFunctor_op_call(BuildObjectArrayFunctor* self, const BIPED_OBJECT* formal, const BIPOBJECT* arObject)
{
    TESForm* form = arObject->Parent.pObject;
    if (form != nullptr && form->vtable->IsBoundObject(form, formal)) {
        BGSObjectInstanceArray* objects = self->rObjectA;
        if (!IsInArray_2(objects, &arObject->Parent))
            BSTArray_Add_4(objects, &arObject->Parent);
    }
    return 1;
}
}   // namespace f4m_1401c7bc0

// @f4 0x1401c7e20
// `anonymous namespace'::RemoveDecalsFunctor::operator()   bipedanim.cpp:634
namespace f4m_1401c7e30 {
extern void* DAT_1458d4660;
void BGSDecalManager_RemoveAllDecalsFrom3D(void*);

int RemoveDecalsFunctor_op_call()
{
    BGSDecalManager_RemoveAllDecalsFrom3D(DAT_1458d4660);
    return 0;
}
}   // namespace f4m_1401c7e30

// @f4 0x1401c7e40
// `anonymous namespace'::Unculler::operator()   bipedanim.cpp:3299
namespace f4m_1401c7e50 {
struct Node_1401c7e50 {
    void* vtable;
    uint8_t unk08[0x20];
    Node_1401c7e50* next;
};

struct List_1401c7e50 {
    Node_1401c7e50* head;
};

extern "C" void Unculler_op_call(List_1401c7e50* self, Node_1401c7e50* node)
{
    if (node == nullptr) {
        return;
    }
    do {
        if (node == self->head) {
            break;
        }
        void** vtbl = *reinterpret_cast<void***>(node);
        typedef void (*Fn)(Node_1401c7e50*, int);
        Fn fn = reinterpret_cast<Fn>(vtbl[0x168 / 8]);
        fn(node, 0);
        node = node->next;
    } while (node != nullptr);
}
}   // namespace f4m_1401c7e50

// @f4 0x1401c7e80
// BSModelDB::HandleListHead::HandleList::`scalar deleting destructor'
namespace f4m_1401c7e90 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_1458cd0a0;

struct HandleBucket_1401c7e90
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
};

struct HandleRegistry_1401c7e90
{
    unsigned char pad[0x88700];
    HandleBucket_1401c7e90 buckets[512];
    unsigned uiStep;
};

struct HandleList_1401c7e90
{
    void* hHandle;
    HandleList_1401c7e90* pNext;
};

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
void BSResource_EntryQueue_Push(HandleBucket_1401c7e90* bucket, void* entry);
void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
void MemoryManager_Deallocate(void* cbuffer, void* object, bool freeMemory);

// BSModelDB::HandleListHead::HandleList::`scalar deleting destructor'  // src: PC_PDB_2019 0x1401c7e90
void* HandleListHead_HandleList_scalar_deleting_destructor(HandleList_1401c7e90* object, unsigned int flags)
{
    void* entry = object->hHandle;
    if (entry != nullptr)
    {
        HandleRegistry_1401c7e90* registry =
            (HandleRegistry_1401c7e90*)DAT_1458cd0a0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            unsigned current = registry->uiStep;
            const unsigned* pCurrent = &current;
            const unsigned& queueStep = *pCurrent + 0x1ff;
            unsigned index = queueStep & 0x1ff;
            BSResource_EntryQueue_Push(&registry->buckets[index], entry);
        }
    }
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1401c7e90

// @f4 0x1401c7f30
// OwnedController::`scalar deleting destructor'
namespace f4m_1401c7f40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void ReferenceEffectController_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* OwnedController_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[3]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    ReferenceEffectController_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1401c7f40

// @f4 0x1401c7fa0
// ReferenceEffectController::`scalar deleting destructor'
namespace f4m_1401c7fb0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void ReferenceEffectController_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ReferenceEffectController_scalar_deleting_destructor(void* object, uint32_t flags)
{
    ReferenceEffectController_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401c7fb0

// @f4 0x1401c8060
// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1401c8070 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace BSConnectPoint {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class Parent : public BSIntrusiveRefCounted {
};
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> BSConnectPoint_ParentPtr;

// BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSConnectPoint_ParentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSConnectPoint_ParentPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSConnectPoint_ParentPtrArray::Add(const BSConnectPoint_ParentPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSConnectPoint_ParentPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSConnectPoint_ParentPtr*>(data)[index]) BSConnectPoint_ParentPtr(item);
    }
    return index;
}
}   // namespace f4m_1401c8070

// @f4 0x1401c8150
// BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,6>::Add   bstobjectarena.h:176
namespace f4m_1401c8160 {
extern "C" void* BSTObjectArena_Reserve(void* self);
extern "C" void BSFixedString_ctor(void* self, const void* other);

extern "C" uint32_t BSTObjectArena_Add(void* self, const void* other)
{
    void* result = BSTObjectArena_Reserve(self);
    if (result != nullptr) {
        BSFixedString_ctor(result, other);
    }
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38) - 1;
}
}   // namespace f4m_1401c8160

// @f4 0x1401c8190
// BSModelDB::HandleListHead::Add   bsmodeldb.h:382
#pragma push_macro("MemoryManager_1401c81a0")
namespace f4m_1401c81a0 {
// addr: 0x1401c81a0
// src: Fallout BSModelDB::HandleListHead::Add (PC_PDB_2019 0x1401c81a0)

#define MemoryManager_1401c81a0 MemoryManager
class MemoryManager_1401c81a0
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc_1401c81a0(unsigned __int64 size);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_1401c81a0 DAT_1438cc980;

inline void* MemoryManager_1401c81a0::Alloc_1401c81a0(unsigned __int64 size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_1401c81a0::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}

struct Handle_1401c81a0
{
    void* pEntry;
    Handle_1401c81a0(Handle_1401c81a0& aOther)
    {
        void* pTemp = aOther.pEntry;
        aOther.pEntry = 0;
        pEntry = pTemp;
    }
};

struct HandleList_1401c81a0
{
    Handle_1401c81a0 Handle;
    HandleList_1401c81a0* pNext;
    HandleList_1401c81a0(Handle_1401c81a0& aHandle) : Handle(aHandle), pNext(0) {}
};

struct HandleListHead_1401c81a0
{
    HandleList_1401c81a0* pHead;
    void Add(Handle_1401c81a0& aHandle);
};

void BSModelDB_HandleListHead_Add(HandleListHead_1401c81a0* self, Handle_1401c81a0& aHandle)
{
    HandleList_1401c81a0* pHead = self->pHead;
    void* pMem = MemoryManager_1401c81a0::Alloc_1401c81a0(sizeof(HandleList_1401c81a0));
    HandleList_1401c81a0* pNode = pMem ? new (pMem) HandleList_1401c81a0(aHandle) : 0;
    if (pHead)
    {
        HandleList_1401c81a0* pNext = pHead->pNext;
        pHead->pNext = pNode;
        pNode->pNext = pNext;
        self->pHead = pHead;
    }
    else
    {
        self->pHead = pNode;
    }
}
}   // namespace f4m_1401c81a0
#pragma pop_macro("MemoryManager_1401c81a0")

// @f4 0x1401c8240
// BSConnectPoint::Parents::Add   bsconnectpoint.h:246
namespace f4m_1401c8250 {
extern const void* DAT_142c496c8[];

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t allocSize, uint32_t required, uint32_t itemSize);

struct RefCounted {
    long refCount;
};

struct ParentArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

__forceinline uint32_t addSizes(uint32_t a, uint32_t b)
{
    return a + b;
}

struct BSConnectPoint {
    struct Parents {
        char niExtraData[0x18];
        ParentArray pParentA;

        void Add(const Parents& arAddParents); // src: PC_PDB_2019 0x1401c8250
    };
};

void BSConnectPoint::Parents::Add(const Parents& arAddParents)
{
    ParentArray* pParentA = &this->pParentA;
    uint32_t allocSize = pParentA->allocator.capacity;
    uint32_t required = addSizes(pParentA->base.size, arAddParents.pParentA.base.size);
    BSTArrayBase* base = &pParentA->base;

    if (required > allocSize) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&pParentA->allocator);
        BSTArrayBase_SetAllocSize(base, &functor, allocSize, required, 8);
    }

    for (uint32_t i = 0; i < arAddParents.pParentA.base.size; ++i) {
        RefCounted** sourceSlot = (RefCounted**)arAddParents.pParentA.allocator.data + i;
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&pParentA->allocator);
            index = base->AddUninitialized(functor, pParentA->allocator.capacity, 8);
            *(const void**)&functor = DAT_142c496c8;
        }
        if (index != 0xFFFFFFFF) {
            RefCounted** destSlot = (RefCounted**)pParentA->allocator.data + index;
            if (destSlot) {
                *destSlot = *sourceSlot;
                if (*sourceSlot)
                    _InterlockedIncrement((long*)*sourceSlot);
            }
        }
    }
}
}   // namespace f4m_1401c8250

// @f4 0x1401c8330
// BSModelDB::HandleListHead::HandleList::AddTo   bsmodeldb.h:299
namespace f4m_1401c8340 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_1401c8340(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

struct Item_1401c8340;

struct ItemPtr_1401c8340
{
    Item_1401c8340* ptr;
    Item_1401c8340* release() { Item_1401c8340* p = ptr; ptr = 0; return p; }
    ItemPtr_1401c8340(ItemPtr_1401c8340& other) throw() : ptr(other.release()) {}
};

struct Node_1401c8340
{
    Node_1401c8340(ItemPtr_1401c8340& s) throw() : value(s), next(0) {}
    static void* operator new(size_t size) { return Allocate_1401c8340(size); }
    ItemPtr_1401c8340 value;
    Node_1401c8340* next;
};

Node_1401c8340* HandleListHead_HandleList_AddTo(Node_1401c8340* where, ItemPtr_1401c8340& source)
{
    Node_1401c8340* node = new Node_1401c8340(source);
    if (where)
    {
        Node_1401c8340* old = where->next;
        where->next = node;
        node->next = old;
        return where;
    }
    return node;
}
}   // namespace f4m_1401c8340

// @f4 0x1401c83c0
// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401c83d0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_1401c83d0

// @f4 0x1401c8400
// BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401c8410 {
struct NiPointerNiAVObject;  // NiPointer<NiAVObject>
class ScrapHeap;

// BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>
struct NiPointerNiAVObjectArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiAVObjectArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiAVObject>) */);
}
}   // namespace f4m_1401c8410

// @f4 0x1401c8440
// BSTArray<BGSObjectInstance,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401c8450 {
struct BGSObjectInstance;  // BGSObjectInstance

// BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>
struct BGSObjectInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSObjectInstanceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSObjectInstance) */);
}
}   // namespace f4m_1401c8450

// @f4 0x1401c8520
// BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401c8530 {
struct RefCountedObject {
    virtual void DeleteThis();
    virtual void DeleteThisWithFlag();
    uint32_t refCount;

    uint32_t DecRefCount()
    {
        uint32_t count = static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&refCount)));
        if (count == 0) {
            DeleteThisWithFlag();
        }
        return count;
    }
};

struct RefCountedArray {
    uint64_t field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSScrapArrayAllocator_Deallocate(void*);

void BSTArray_Clear(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object) {
                    object->DecRefCount();
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            BSScrapArrayAllocator_Deallocate(array);
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_1401c8530

// @f4 0x1401c85a0
// BSModelDB::HandleListHead::Clear   bsmodeldb.h:385
namespace f4m_1401c85b0 {
// src: PC_PDB_2019 0x1401c85b0
// BSModelDB::HandleListHead::Clear (Shared/Misc/BipedAnim.cpp)
//
// Unlinks and deletes every node of the list; deleting a node releases the
// model handle it holds.

namespace BSResource
{
    struct EntryBase;

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

// One of the queues the model database parks released entries in.
struct ModelEntryQueue
{
    void* pHead;   // 0x00
    void* pTail;   // 0x08
    void* pLock;   // 0x10
};

void BSResource_EntryQueue_Push(ModelEntryQueue* apQueue, BSResource::EntryBase* apEntry);   // BSResource::EntryQueue<...>::Push

// The database's ring of release queues and the index of the one in use.
struct ModelEntryQueueRing
{
    enum { QUEUE_COUNT = 512 };

    // A released entry goes on the queue before the current one.
    void PushReleased(BSResource::EntryBase* apEntry)
    {
        // Q14: the un-wrapped index is given a second use (the range hint), which
        // keeps the add and the wrap as two separate steps.
        unsigned int uiIndex = uiCurrentQueue + (QUEUE_COUNT - 1);
        __assume(uiIndex < 2 * QUEUE_COUNT);
        BSResource_EntryQueue_Push(&aQueues[uiIndex % QUEUE_COUNT], apEntry);
    }

    ModelEntryQueue aQueues[QUEUE_COUNT];   // 0x0000
    unsigned int    uiCurrentQueue;         // 0x3000
};

// BSResource::EntryDB<BSModelDB::DBTraits>, as far as this function uses it.
struct ModelEntryDB
{
    unsigned char       pad_00000[0x88700];
    ModelEntryQueueRing kReleaseQueues;     // 0x88700
};

extern ModelEntryDB* DAT_1458cd0a0;   // BSResource::EntryDB<BSModelDB::DBTraits> instance pointer

// BSResource::RHandleType<Entry<NiPointer<NiNode>>, EntryDB<BSModelDB::DBTraits>>:
// a counted reference to a model database entry.
class ModelHandle
{
public:
    ~ModelHandle()
    {
        if (pEntry)
            Release(pEntry);
    }

    static void Release(BSResource::EntryBase* apEntry)
    {
        ModelEntryDB* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            pDB->kReleaseQueues.PushReleased(apEntry);
    }

    BSResource::EntryBase* pEntry;   // 0x0
};

namespace BSModelDB
{
    struct HandleListHead
    {
        // One link of the list: a model handle and the next link.
        struct HandleList
        {
            void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

            ModelHandle hModel;   // 0x00
            HandleList* pNext;    // 0x08
        };

        void Clear();

        HandleList* pHead;   // 0x00
    };
}

void BSModelDB::HandleListHead::Clear()
{
    while (pHead)
    {
        HandleList* pOld = pHead;
        pHead = pHead->pNext;
        delete pOld;
    }
}
}   // namespace f4m_1401c85b0

// @f4 0x1401c8670
// NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > >::Compact   nitarray.inl:400
namespace f4m_1401c8680 {
// Source: disassembly of 0x1401c8680 + PDB layouts (NiTArray<NiPointer<NiAVObject>,...>, NiPointer<NiAVObject>) + NiRefObject.h

// src: PC_PDB_2019 NiAVObject (class name; only used through pointers here)
class NiAVObject : public NiRefObject
{
};

// src: PC_PDB_2019 NiPointer<NiAVObject> (one field, m_pObject at +0)
template <class T>
class NiPointer
{
public:
    // Holding a pointer means holding a reference: the same add / drop steps the assignment shows at +0x75 and +0x82..+0x91.
    NiPointer(T* object = 0) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // The game tests element i with a separate true/false value (setne / test at +0x52..+0x55) and an unused
    // element address before it (+0x4b): the compare is a bool member against a short-lived pointer object for 0,
    // whose end of life (nothing to release for 0) sits between the compare and the branch.
    bool operator!=(const NiPointer& other) const { return m_pObject != other.m_pObject; }

    // Assignment as the game's code does it (+0x65..+0x91 and +0xd7..+0x10a): the held object is read first
    // (+0x65, +0xd7) and compared with the source's; only then is the source's pointer taken as the new object
    // (the separate copy at +0x68). Add a reference to the new one, store it, then drop the reference on the old one.
    NiPointer& operator=(const NiPointer& other)
    {
        T* oldObject = m_pObject;   // src: reasoned (the object held before the store)
        if (oldObject != other.m_pObject)
        {
            T* newObject = other.m_pObject;   // src: reasoned (the object being stored)
            if (newObject)
                newObject->IncRefCount();
            m_pObject = newObject;
            if (oldObject)
                oldObject->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;   // +0x00
};

// src: PC_PDB_2019 NiTNewInterface<NiPointer<NiAVObject> > (static Allocate / Deallocate, bound in the shared map)
template <class T>
class NiTNewInterface
{
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* items);
};

// src: PC_PDB_2019 NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > > (size 0x18, vtable at +0)
template <class T, class Alloc>
class NiTArray
{
public:
    virtual ~NiTArray();
    void Compact();

    T* m_pBase;                  // +0x08
    unsigned short m_usMaxSize;  // +0x10
    unsigned short m_usSize;     // +0x12
    unsigned short m_usESize;    // +0x14
    unsigned short m_usGrowBy;   // +0x16
};

// Moves the set slots to the front, then copies them into a new block of exactly m_usESize slots and frees the old block.
// src: PC_PDB_2019 0x1401c8680
template <class T, class Alloc>
void NiTArray<T, Alloc>::Compact()
{
    if (m_usESize == m_usSize)
        return;

    if (m_usESize)
    {
        unsigned short dest = 0;   // src: reasoned (next slot to fill)
        for (unsigned short i = 0; i < m_usSize; i++)
        {
            if (m_pBase[i] != T(0))   // T(0): the empty element of the generic array
            {
                if (m_pBase[dest] != m_pBase[i])
                    m_pBase[dest] = m_pBase[i];
                dest++;
            }
        }
    }

    T* oldBase = m_pBase;   // src: reasoned (block freed at the end)
    m_usMaxSize = m_usSize = m_usESize;
    if (m_usMaxSize)
    {
        m_pBase = Alloc::Allocate(m_usMaxSize);
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = oldBase[i];
    }
    else
    {
        m_pBase = 0;
    }
    Alloc::Deallocate(oldBase);
}

template void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::Compact();
}   // namespace f4m_1401c8680

// @f4 0x1401c87b0
// NiNode::CompactChildArray   ninode.inl:24
namespace f4m_1401c87c0 {
class NiCollisionObject;
class NiExtraDataContainer;
class NiNode;
class NiTimeController;

template <class T> class NiPointer {
public:
    ~NiPointer();
    operator bool() const { return m_pObject != nullptr; }

private:
    T* m_pObject;
};

struct NiPoint4 {
    float x, y, z, w;
};

struct NiMatrix3 {
    NiPoint4 entry[3];
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

struct NiBound {
    NiPoint3 center;
    union {
        float fRadius;
        int32_t iRadius;
    };
};

template <class T, class Owner> struct NiTFlags {
    T flags;
};

class NiObjectNET : public NiObject {
    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extra;
};

class NiAVObject : public NiObjectNET {
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

template <class T> class NiTNewInterface;

template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    void Compact();
    void RemoveEmptySlotsAtEnd() {
        if (m_usSize > 0) {
            bool assigned;
            do {
                assigned = m_pBase[m_usSize - 1];
                if (!assigned)
                    --m_usSize;
            } while (!assigned && m_usSize > 0);
        }
    }

private:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    void CompactChildArray();

private:
    typedef NiPointer<NiAVObject> ChildPointer;
    NiTArray<ChildPointer, NiTNewInterface<ChildPointer>> children;
    uint32_t dirtyState;
    float meshLODFadeAmount;
};

// src: PC_PDB_2019 0x1401c87c0
void NiNode::CompactChildArray() {
    static_assert(offsetof(NiNode, children) == 0x120, "child array layout");
    children.Compact();
    children.RemoveEmptySlotsAtEnd();
}
}   // namespace f4m_1401c87c0

// @f4 0x1401c87f0
// NiTNewInterface<NiPointer<NiAVObject> >::Deallocate   nitcollection.h:42
namespace f4m_1401c8800 {
struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t field_08;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_Deallocate(RefCounted** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        RefCounted** cursor = items + count;
        while (--count >= 0) {
            RefCounted* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->field_08));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, header, false);
    }
}
}   // namespace f4m_1401c8800

// @f4 0x1401c8890
// BSFlattenedBoneRef::DemandBoneNode   bsflattenedbonetree.h:437
namespace f4m_1401c88a0 {
struct Object
{
    void* unknown000;
    int32_t unknown008;
};

void BSFlattenedBoneTree_GetOrCreateBoneNode(void* target, int32_t index, bool* flag);

void BSFlattenedBoneRef_DemandBoneNode(Object* object)
{
    void* target = object->unknown000;
    int32_t index = object->unknown008;
    if (index >= 0 && target != nullptr)
    {
        bool flag = false;
        BSFlattenedBoneTree_GetOrCreateBoneNode(target, index, &flag);
    }
}
}   // namespace f4m_1401c88a0

// @f4 0x1401c88c0
// BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401c88d0 {
class RefCounted_1401c88d0 { public: virtual ~RefCounted_1401c88d0(); virtual void DeleteThis(); volatile long refCount; };
struct RefPtrArray_1401c88d0 { void* owner; RefCounted_1401c88d0** data; void ReleaseRange(uint32_t index, uint32_t count); };
void RefPtrArray_1401c88d0::ReleaseRange(uint32_t index, uint32_t count) { RefCounted_1401c88d0** p = data + index; for (uint32_t i = 0; i < count; i++) { RefCounted_1401c88d0* o = p[i]; if (o && _InterlockedDecrement(&o->refCount) == 0) o->DeleteThis(); } }
}   // namespace f4m_1401c88d0

// @f4 0x1401c8920
// NiObject::DynamicCast   niobject.h:152
namespace f4m_1401c8930 {
struct TypeInfo
{
    const char* name;
    const TypeInfo* base;
};

struct TypedObject
{
    virtual void slot0();
    virtual void slot1();
    virtual const TypeInfo* GetType() const;
    TypedObject* NiObject_DynamicCast(const TypeInfo* wanted);

    bool IsKindOfType(const TypeInfo* wanted) const
    {
        for (const TypeInfo* type = GetType(); type; type = type->base)
            if (type == wanted)
                return true;
        return false;
    }
};

// src: New Vegas Gamebryo RTTI chain test.
TypedObject* TypedObject::NiObject_DynamicCast(const TypeInfo* wanted)
{
    return IsKindOfType(wanted) ? this : 0;
}
}   // namespace f4m_1401c8930

// @f4 0x1401c8970
// NiObject::DynamicCast   niobject.h:152
namespace f4m_1401c8980 {
typedef uint64_t (*StoredCallback1)(uint64_t);

int64_t * NiObject_DynamicCast_2(int64_t argument1,int64_t *argument2)

{
  bool value1;
  int64_t value2;
  int64_t *value3;
  
  if (argument2 == (int64_t *)0x0) {
    return (int64_t *)0x0;
  }
  value2 = (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x10)))((uint64_t)(argument2));
  do {
    if (value2 == 0) {
      value1 = false;
finish:
      value3 = (int64_t *)0x0;
      if (value1) {
        value3 = argument2;
      }
      return value3;
    }
    if (value2 == argument1) {
      value1 = true;
      goto finish;
    }
    value2 = *(int64_t *)(value2 + 8);
  } while( true );
}
}   // namespace f4m_1401c8980

// @f4 0x1401c8ae0
// BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401c8af0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1401c8af0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1401c8af0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1401c8af0

// @f4 0x1401c8c00
// BGSTextureSet::QHasMaterial   bgstextureset.h:79
namespace f4m_1401c8c10 {
extern "C" {
    int32_t BSFixedString_QLength(void* param_rcx);
}

extern "C" bool BGSTextureSet_QHasMaterial(void* param_rcx)
{
    void* target = (void*)((uintptr_t)param_rcx + 0x78);
    int32_t result = BSFixedString_QLength(target);

    return (result != 0);
}
}   // namespace f4m_1401c8c10

// @f4 0x1401c8dc0
// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1401c8dd0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1401c8dd0

// @f4 0x1401c8e10
// NiAVObject::SetLocalTransform   niavobject.h:77
namespace f4m_1401c8e20 {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    unsigned int m_uiRefCount;
    const char* m_kName;
    void* m_spControllers;
    void* m_spExtraDataList;
};

class NiAVObject : public NiObjectNET
{
public:
    void SetLocalTransform(const NiTransform& arTrans);

    void* m_pkParent;
    NiTransform m_kLocal;
};

// src: PC_PDB_2019 0x1401c8e20
void NiAVObject::SetLocalTransform(const NiTransform& arTrans)
{
    m_kLocal = arTrans;
}
}   // namespace f4m_1401c8e20

// @f4 0x1401c8ea0
// BSSkin::Instance::SetRootParent   bsskininstance.h:142
namespace f4m_1401c8eb0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void BSSkin_Instance_SetRootParent(UnkObject* self, void* value) {
    self->unk48 = value;
}
}   // namespace f4m_1401c8eb0

// @f4 0x1401c8eb0
// NiCloningProcess::SetScale   nicloningprocess.h:163
namespace f4m_1401c8ec0 {
struct Object;

struct Object
{
	char pad00[0x68];
	float f68;
	float f6c;
	float f70;
};



void NiCloningProcess_SetScale(Object* apThis, float afArg1)
{
	apThis->f70 = afArg1;
	apThis->f6c = afArg1;
	apThis->f68 = afArg1;
}
}   // namespace f4m_1401c8ec0

// @f4 0x1401c8ec0
// BSModelDB::HandleListHead::Swap   bsmodeldb.h:403
namespace f4m_1401c8ed0 {
// src: REASONED exchanges the selected fields after reading both values.
void ExchangeQwordFieldsAt0And0(uint64_t* a, uint64_t* b) {
    const uint64_t first = a[0];
    const uint64_t second = b[0];
    b[0] = first;
    a[0] = second;
}
}   // namespace f4m_1401c8ed0

// @f4 0x1401c8ed0
// NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > >::UpdateSize   nitarray.inl:448
namespace f4m_1401c8ee0 {
struct Array
{
    void* vptr;
    void** base;
    unsigned short maxSize;
    unsigned short size;
    unsigned short elemSize;
    unsigned short growBy;
};

// src: PC_PDB_2019 0x1401c8ee0
void NiTArray_UpdateSize(Array* self)
{
    if (self->size <= 0) return;
    void** base = self->base;
    do {
        bool b = base[self->size - 1] != 0; if (b & b) return;
        --self->size;
    } while (self->size);
}
}   // namespace f4m_1401c8ee0

// @f4 0x1401c8f00
// TESRace::UseBipedObjectFor1stPerson   tesrace.h:586
namespace f4m_1401c8f10 {
// The interface held at 0x68 (virtual 0x38).
class FUN_1401c8f10_Interface
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();    virtual void Run();
};

// Reasoned: forwards to the interface member at 0x68.
struct FUN_1401c8f10_Owner
{
    void TESRace_UseBipedObjectFor1stPerson();

    uint8_t           unk00[0x68];
    FUN_1401c8f10_Interface part; // 0x68
};

void FUN_1401c8f10_Owner::TESRace_UseBipedObjectFor1stPerson()
{
    part.Run();
}
}   // namespace f4m_1401c8f10

// @f4 0x1401c8f10
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_1401c8f20 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401c8f20 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin(Owner_1401c8f20* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1401c8f20

// @f4 0x1401c8f30
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_1401c8f40 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_1401c8f40

// @f4 0x1401c8f60
// hkRefPtr<hclBSWorld>::val   hkrefptr.inl:127
namespace f4m_1401c8f70 {
// Returns the pointer stored in the given slot.
void* hkRefPtr_val(void* const* slot)
{
    return *slot;
}
}   // namespace f4m_1401c8f70

// @f4 0x1429af5b0
// `dynamic initializer for 'AmmoWornKeyword''   bipedanim.cpp:968
namespace f4m_1429af5c0 {
extern unsigned char AmmoWornKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_AmmoWornKeyword();

void init_AmmoWornKeyword()
{
    BGSDefaultObject_ctor(AmmoWornKeyword_f, "AmmoWornKeyword_DO", 4, "This ammo is worn on the actors body.");
    atexit_f(destroy_AmmoWornKeyword);
}
}   // namespace f4m_1429af5c0

// @f4 0x1429af5f0
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_1429af600 {
extern uint8_t BSAttachTechniques_destroy_AttachTechniqueM;
void* atexit_f(void*);

void* BSAttachTechniques_init_AttachTechniqueM(void) {
    return atexit_f(&BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_1429af600

// @f4 0x1429af600
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429af610 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429af610

// @f4 0x1429af620
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429af630 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429af630

// @f4 0x1429af640
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429af650 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429af650

// @f4 0x1429af650
// `dynamic initializer for 'SkipSegmentChecksKeyword''   bipedanim.cpp:1862
namespace f4m_1429af660 {
// Registers the global default object named "SkipSegmentChecksKeyword_DO" and
// installs its teardown callback.  src: string in the executable

extern char SkipSegmentChecksKeyword_f;              // storage of the global default object
extern const char DAT_142c5dbe0[];      // description text of that object
extern void destroy_SkipSegmentChecksKeyword();            // teardown callback for the global

void* BGSDefaultObject_ctor(void* storage, const char* name, unsigned char formType, const char* description);
int atexit_f(void (*function)());

void init_SkipSegmentChecksKeyword()
{
    BGSDefaultObject_ctor(&SkipSegmentChecksKeyword_f, "SkipSegmentChecksKeyword_DO", 4, DAT_142c5dbe0);
    atexit_f(destroy_SkipSegmentChecksKeyword);
}
}   // namespace f4m_1429af660

// @f4 0x1429af690
// `dynamic initializer for 'bLoadHelmetsInBackground''   bipedanim.cpp:116
namespace f4m_1429af6a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting bLoadHelmetsInBackground_f;   // INISetting "bLoadHelmetsInBackground:BackgroundLoad"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bLoadHelmetsInBackground();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bLoadHelmetsInBackground:BackgroundLoad": registers it with the INISettingCollection.
// src: STRING "bLoadHelmetsInBackground:BackgroundLoad" (the key of the setting at bLoadHelmetsInBackground_f)
void InitINISetting_bLoadHelmetsInBackground_BackgroundLoad()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bLoadHelmetsInBackground_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bLoadHelmetsInBackground);
}
}   // namespace f4m_1429af6a0

// @f4 0x1429af6f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429af700 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429af700

// @f4 0x1429af780
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429af790 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429af790

// @f4 0x1429af7a0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429af7b0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429af7b0

// @f4 0x1429af7c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429af7d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429af7d0

// @f4 0x1429af7e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429af7f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429af7f0

// @f4 0x1429af860
// `dynamic initializer for 'sPartsCriticalSection''   bipedanim.cpp:122
namespace f4m_1429af870 {
extern uint32_t DAT_1458d4b34;

void init_sPartsCriticalSection()
{
    DAT_1458d4b34 = 0;
}
}   // namespace f4m_1429af870

// @f4 0x1429af870
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429af880 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d4bc4;
extern "C" float DAT_1458d4bc8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d4bc4 = v;
    DAT_1458d4bc8 = v;
}
}   // namespace f4m_1429af880

// @f4 0x1429af8a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429af8b0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d4bb4;
extern "C" float DAT_1458d4bb8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d4bb4 = v;
    DAT_1458d4bb8 = v;
}
}   // namespace f4m_1429af8b0

// @f4 0x142b59980
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b59990 {
class BSHandleRefObject142b59990 {
public:
    virtual ~BSHandleRefObject142b59990();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b59990 {
    BSHandleRefObject142b59990* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b59990 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b59990()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b59990* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b59990* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b59990

// @f4 0x142b59a60
// `dynamic atexit destructor for 'AmmoWornKeyword''
namespace f4m_142b59a70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AmmoWornKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_AmmoWornKeyword() { BGSDefaultObject_dtor(&AmmoWornKeyword_f); }
}   // namespace f4m_142b59a70

// @f4 0x142b59a70
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142b59a80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d98b0;
void BSTScatterTableBase_dtor_3(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM_2() { BSTScatterTableBase_dtor_3(&DAT_1436d98b0); }
}   // namespace f4m_142b59a80

// @f4 0x142b59a80
// `dynamic atexit destructor for 'SkipSegmentChecksKeyword''
namespace f4m_142b59a90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SkipSegmentChecksKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_SkipSegmentChecksKeyword_2() { BGSDefaultObject_dtor(&SkipSegmentChecksKeyword_f); }
}   // namespace f4m_142b59a90

// @f4 0x142b59a90
// `dynamic atexit destructor for 'bLoadHelmetsInBackground''
namespace f4m_142b59aa0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bLoadHelmetsInBackground:BackgroundLoad".
extern SettingT<INISettingCollection> bLoadHelmetsInBackground_f;

// Exit-time destructor of the INI setting "bLoadHelmetsInBackground:BackgroundLoad".  src: STRING "bLoadHelmetsInBackground:BackgroundLoad" (the setting's key)
void DestroyINISetting_bLoadHelmetsInBackground_BackgroundLoad()
{
    bLoadHelmetsInBackground_f.~SettingT();
}
}   // namespace f4m_142b59aa0
