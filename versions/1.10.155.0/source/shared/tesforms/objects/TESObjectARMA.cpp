#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <string.h>
#include <new>
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"

// @f4 0x14032dd00
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14032dd10 {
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
}   // namespace f4m_14032dd10

// @f4 0x14032dd20
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14032dd30 {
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
}   // namespace f4m_14032dd30

// @f4 0x14032dd60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14032dd70 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14032dd70

// @f4 0x14032dd70
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14032dd80 {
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
}   // namespace f4m_14032dd80

// @f4 0x14032ddc0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14032ddd0 {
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
}   // namespace f4m_14032ddd0

// @f4 0x14032de10
// TESObjectARMA::TESObjectARMA   tesobjectarma.cpp:49
namespace f4m_14032de20 {
class BGSTextureSet;
class BGSListForm;
class BGSFootstepSet;
class BGSArtObject;
class TESRace;

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

class TESObject {
public:
    TESObject();
    virtual void InitializeData();

    uint64_t formFlags;
    uint64_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t pad1b;
    uint32_t pad1c;
};

class TESRaceForm {
public:
    TESRaceForm();
    virtual void ClearRace();

    TESRace* formRace;
};

class BGSBipedObjectForm {
public:
    BGSBipedObjectForm();
    virtual void ClearBiped();

    uint64_t bipedObjectData;
};

struct OBJ_ARMA {
    OBJ_ARMA()
        : malePriority(0)
        , femalePriority(0)
        , weightSliderMale(0)
        , weightSliderFemale(0)
        , unknown04(0)
        , detectionSoundValue(0)
        , pad06(0)
        , weaponAdjust(0.0f)
    {
    }

    int8_t malePriority;
    int8_t femalePriority;
    uint8_t weightSliderMale;
    uint8_t weightSliderFemale;
    uint8_t unknown04;
    uint8_t detectionSoundValue;
    uint8_t pad06;
    uint8_t pad07;
    float weaponAdjust;
    uint32_t pad0c;
};

class BGSModelMaterialSwap {
public:
    BGSModelMaterialSwap();

    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
};

class TESObjectARMA : public TESObject, public TESRaceForm, public BGSBipedObjectForm {
public:
    TESObjectARMA();
    virtual void InitializeData();

    OBJ_ARMA data;
    BGSModelMaterialSwap bipedModel[2];
    BGSModelMaterialSwap bipedModelFacebones[2];
    BGSModelMaterialSwap bipedModel1stPerson[2];
    BGSTextureSet* pSkinTexturesA[2];
    BGSListForm* pSkinTextureSwapListsA[2];
    BSTArrayHeapAllocator additionalRacesAlloc;
    BSTArrayBase additionalRacesBase;
    BGSFootstepSet* pFootstepSet;
    BGSArtObject* pArtObject;
    void* pScaleModifiers[2];
};

// src: PC_PDB_2019 0x14032de20
TESObjectARMA::TESObjectARMA()
{
    BSTArrayHeapAllocator_ctor(&additionalRacesAlloc);
    BSTArrayBase_ctor(&additionalRacesBase);
    formType = 0x69;
    InitializeData();
}
}   // namespace f4m_14032de20

// @f4 0x14032e070
// TESObjectARMA::InitializeData   tesobjectarma.cpp:65
namespace f4m_14032e080 {
class TESRace;
class BGSTextureSet;
class BGSListForm;
class BGSFootstepSet;
class BGSArtObject;
class BSScaleModifierMap;

// Field names are guesses; this function only clears the whole record.
struct OBJ_ARMA {
    uint8_t ucMalePriority;
    uint8_t ucFemalePriority;
    uint8_t ucMaleWeaponAdjust;
    uint8_t ucFemaleWeaponAdjust;
    uint16_t usDetectionSoundValue;
    uint8_t ucFlags;
    uint8_t ucPad07;
    float fWeaponAdjust;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void clear() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BGSModelMaterialSwap {
public:
    virtual ~BGSModelMaterialSwap();
    virtual void Unused08();
    virtual void InitializeData();

    char pad08[0x38];
};

class TESObjectARMA {
public:
    virtual ~TESObjectARMA();
    void InitializeData();

    char pad08[0x38];                                    // TESObject, TESRaceForm and BGSBipedObjectForm bases
    OBJ_ARMA data;                                       // 0x40
    BGSModelMaterialSwap bipedModel[2];                  // 0x50
    BGSModelMaterialSwap bipedModelFacebones[2];         // 0xd0
    BGSModelMaterialSwap bipedModel1stPerson[2];         // 0x150
    BGSTextureSet* pSkinTexturesA[2];                    // 0x1d0
    BGSListForm* pSkinTextureSwapListsA[2];              // 0x1e0
    BSTArray<TESRace*, BSTArrayHeapAllocator> AdditionalRaces;   // 0x1f0
    BGSFootstepSet* pFootstepSet;                        // 0x208
    BGSArtObject* pArtObject;                            // 0x210
    BSScaleModifierMap* pScaleModifiers[2];              // 0x218
};

// src: PC_PDB_2019 0x14032e080
void TESObjectARMA::InitializeData()
{
    memset(&data, 0, sizeof(data));
    bipedModel[0].InitializeData();
    bipedModel[1].InitializeData();
    bipedModelFacebones[0].InitializeData();
    bipedModelFacebones[1].InitializeData();
    bipedModel1stPerson[0].InitializeData();
    bipedModel1stPerson[1].InitializeData();
    pSkinTexturesA[0] = 0;
    pSkinTexturesA[1] = 0;
    pSkinTextureSwapListsA[0] = 0;
    pSkinTextureSwapListsA[1] = 0;
    pScaleModifiers[1] = 0;
    pScaleModifiers[0] = 0;
    AdditionalRaces.clear();
    pFootstepSet = 0;
    pArtObject = 0;
}
}   // namespace f4m_14032e080

// @f4 0x14032e150
// TESObjectARMA::ClearData   tesobjectarma.cpp:87
namespace f4m_14032e160 {
typedef uint64_t (*MemberCallback14032e160_11)(uint64_t);
class DispatchInterface14032e160_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14032e160_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14032e160_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14032e160_45 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14032e160_57 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t TESObjectARMA_ClearData(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    (*reinterpret_cast<const MemberCallback14032e160_11*>(value61 + 0x18))((arg1 + 0x50));
    reinterpret_cast<DispatchInterface14032e160_1e*>(arg1 + 0x90)->Invoke();
    reinterpret_cast<DispatchInterface14032e160_2b*>(arg1 + 0xd0)->Invoke();
    reinterpret_cast<DispatchInterface14032e160_38*>(arg1 + 0x110)->Invoke();
    reinterpret_cast<DispatchInterface14032e160_45*>(arg1 + 0x150)->Invoke();
    return reinterpret_cast<DispatchInterface14032e160_57*>(arg1 + 0x190)->Invoke();
}
}   // namespace f4m_14032e160

// @f4 0x14032eaf0
// TESObjectARMA::UseModel   tesobjectarma.cpp:657
namespace f4m_14032eb00 {
class TESRace {
public:
    unsigned char pad00[0x608];
    TESRace* pArmorParentRace;
};

struct RaceArray14032eb00 {
    TESRace** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

class TESObjectARMA {
public:
    unsigned char pad00[0x28];
    TESRace* pRace;
    unsigned char pad30[0x1c0];
    RaceArray14032eb00 AdditionalRaces;
    bool UseModel(TESRace* apRace);
};

// src: PC_PDB_2019 0x14032eb00
bool TESObjectARMA::UseModel(TESRace* apRace)
{
    if (pRace == apRace)
        return true;

    uint32_t index = 0;
    if (AdditionalRaces.size != 0) {
        TESRace** race = AdditionalRaces.data;
        do {
            if (*race == apRace)
                return true;
            ++index;
            ++race;
        } while (index < AdditionalRaces.size);
    }

    bool result = false;
    if (apRace && apRace->pArmorParentRace)
        result = UseModel(apRace->pArmorParentRace);
    return result;
}
}   // namespace f4m_14032eb00

// @f4 0x14032eb50
// TESObjectARMA::InitItemImpl   tesobjectarma.cpp:100
namespace f4m_14032eb60 {
class TESFile;
class TESForm {
public:
  virtual void InitItemImpl();
  void *sourceFiles;
  unsigned formFlags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  bool initialized() const { return ((formFlags >> 3) & 1) != 0; }
  TESFile *GetFile(int);
  static void AddCompileIndex(unsigned &, TESFile *);
};
class TESRace : public TESForm {};
class BGSTextureSet : public TESForm {};
class BGSListForm : public TESForm {};
class BGSArtObject : public TESForm {};
class BGSFootstepSet : public TESForm {};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern void SetDwordBitAt10Mask8(unsigned *, bool);

struct BGSModelMaterialSwap {
  virtual void Destroy();
  virtual void Initialize();
  virtual void Clear();
  virtual void Copy(const BGSModelMaterialSwap *);
  virtual void InitItem(TESForm *);
  char modelData[56];
};
struct RaceArray : BSTArrayHeapAllocator, BSTArrayBase {
  TESRace **items() { return static_cast<TESRace **>(data); }
  void removeAt(unsigned index) {
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(data, index, size - moved, moved, sizeof(TESRace *));
    --size;
  }
};
class TESObjectARMA : public TESForm {
public:
  void *raceComponent[2], *bipedComponent[2];
  char data[16];
  BGSModelMaterialSwap bipedModel[2], bipedModelFacebones[2],
      bipedModel1stPerson[2];
  BGSTextureSet *pSkinTexturesA[2];
  BGSListForm *pSkinTextureSwapListsA[2];
  RaceArray AdditionalRaces;
  BGSFootstepSet *pFootstepSet;
  BGSArtObject *pArtObject;
  virtual void InitItemImpl();
};

// src: PC_PDB_2019 0x14032eb60
void TESObjectARMA::InitItemImpl() {
  unsigned uiID;
  if (initialized())
    return;
  for (unsigned i = 0; i < 2; ++i) {
    bipedModel[i].InitItem(this);
    bipedModel1stPerson[i].InitItem(this);
    {
      unsigned uiid =
          static_cast<unsigned>(reinterpret_cast<uintptr_t>(pSkinTexturesA[i]));
      if (uiid) {
        AddCompileIndex(uiid, GetFile(-1));
        pSkinTexturesA[i] = dynamic_cast<BGSTextureSet *>(TESForm_GetFormByNumericID(uiid));
      }
    }
    {
      unsigned uiid = static_cast<unsigned>(
          reinterpret_cast<uintptr_t>(pSkinTextureSwapListsA[i]));
      if (uiid) {
        AddCompileIndex(uiid, GetFile(-1));
        pSkinTextureSwapListsA[i] =
            dynamic_cast<BGSListForm *>(TESForm_GetFormByNumericID(uiid));
      }
    }
  }
  for (unsigned i = 0; i < AdditionalRaces.size; ++i) {
    unsigned uitempint = static_cast<unsigned>(
        reinterpret_cast<uintptr_t>(AdditionalRaces.items()[i]));
    AddCompileIndex(uitempint, GetFile(-1));
    TESForm *race = TESForm_GetFormByNumericID(uitempint);
    if (race && race->formType == 0x11)
      AdditionalRaces.items()[i] = static_cast<TESRace *>(race);
    else
      AdditionalRaces.removeAt(i--);
  }
  if (pFootstepSet) {
    unsigned itmpID =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(pFootstepSet));
    AddCompileIndex(itmpID, GetFile(-1));
    TESForm *set = TESForm_GetFormByNumericID(itmpID);
    if (set && set->formType == 0x73)
      pFootstepSet = static_cast<BGSFootstepSet *>(set);
  }
  {
    uiID = static_cast<unsigned>(reinterpret_cast<uintptr_t>(pArtObject));
    if (uiID) {
      AddCompileIndex(uiID, GetFile(-1));
      pArtObject = dynamic_cast<BGSArtObject *>(TESForm_GetFormByNumericID(uiID));
    }
  }
  SetDwordBitAt10Mask8(reinterpret_cast<unsigned *>(this), true);
}
}   // namespace f4m_14032eb60

// @f4 0x14032ee00
// TESObjectARMA::AddToBiped   tesobjectarma.cpp:390
namespace f4m_14032ee10 {
enum SEX { MALE, FEMALE };

class BSFixedString {
public:
    unsigned int QLength() const throw();
    const char *pString;
};

class TESForm {
public:
    virtual ~TESForm() throw();
    void *sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class BGSTextureSet;

class TESModel {
public:
    virtual ~TESModel() throw();
    BSFixedString model;
    char modelData[0x38 - 0x10];
};

class BGSModelMaterialSwap : public TESModel {
public:
    char swapData[0x40 - 0x38];
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();

    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class Actor;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    Actor *AsActor() throw() { return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0; }
    char refrData[0x440 - 0x30];
};

class Actor : public TESObjectREFR {
public:
    bool GetFlag5() const throw() { return ((uiFlags440 >> 5) & 1) != 0; }
    unsigned int uiFlags440;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) throw() : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const throw() { return m_pObject; }
    operator T*() const throw() { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) throw() : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
template <class T> class BGSObjectInstanceT;
class TESObjectARMO;
class TESObjectARMA;

class BipedAnim {
public:
    void SetBipedPart(const BGSObjectInstanceT<TESObjectARMO> &arArmor, TESObjectARMA *apArma, TESModel *apModel, BGSTextureSet *apSkinTexture) throw();
    char bipedData[0x1e50];
    ObjectRefHandle ActorRef;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T *operator->() const throw() { return pObject; }
    T *get() const throw() { return pObject; }
    bool operator==(const BSTSmartPointer &arRhs) const throw() { return pObject == arRhs.pObject; }
    T *pObject;
};

class PlayerCharacter {
public:
    virtual void Unk00() throw();
    virtual void Unk01() throw();
    virtual void Unk02() throw();
    virtual void Unk03() throw();
    virtual void Unk04() throw();
    virtual void Unk05() throw();
    virtual void Unk06() throw();
    virtual void Unk07() throw();
    virtual void Unk08() throw();
    virtual void Unk09() throw();
    virtual void Unk0A() throw();
    virtual void Unk0B() throw();
    virtual void Unk0C() throw();
    virtual void Unk0D() throw();
    virtual void Unk0E() throw();
    virtual void Unk0F() throw();
    virtual void Unk10() throw();
    virtual void Unk11() throw();
    virtual void Unk12() throw();
    virtual void Unk13() throw();
    virtual void Unk14() throw();
    virtual void Unk15() throw();
    virtual void Unk16() throw();
    virtual void Unk17() throw();
    virtual void Unk18() throw();
    virtual void Unk19() throw();
    virtual void Unk1A() throw();
    virtual void Unk1B() throw();
    virtual void Unk1C() throw();
    virtual void Unk1D() throw();
    virtual void Unk1E() throw();
    virtual void Unk1F() throw();
    virtual void Unk20() throw();
    virtual void Unk21() throw();
    virtual void Unk22() throw();
    virtual void Unk23() throw();
    virtual void Unk24() throw();
    virtual void Unk25() throw();
    virtual void Unk26() throw();
    virtual void Unk27() throw();
    virtual void Unk28() throw();
    virtual void Unk29() throw();
    virtual void Unk2A() throw();
    virtual void Unk2B() throw();
    virtual void Unk2C() throw();
    virtual void Unk2D() throw();
    virtual void Unk2E() throw();
    virtual void Unk2F() throw();
    virtual void Unk30() throw();
    virtual void Unk31() throw();
    virtual void Unk32() throw();
    virtual void Unk33() throw();
    virtual void Unk34() throw();
    virtual void Unk35() throw();
    virtual void Unk36() throw();
    virtual void Unk37() throw();
    virtual void Unk38() throw();
    virtual void Unk39() throw();
    virtual void Unk3A() throw();
    virtual void Unk3B() throw();
    virtual void Unk3C() throw();
    virtual void Unk3D() throw();
    virtual void Unk3E() throw();
    virtual void Unk3F() throw();
    virtual void Unk40() throw();
    virtual void Unk41() throw();
    virtual void Unk42() throw();
    virtual void Unk43() throw();
    virtual void Unk44() throw();
    virtual void Unk45() throw();
    virtual void Unk46() throw();
    virtual void Unk47() throw();
    virtual void Unk48() throw();
    virtual void Unk49() throw();
    virtual void Unk4A() throw();
    virtual void Unk4B() throw();
    virtual void Unk4C() throw();
    virtual void Unk4D() throw();
    virtual void Unk4E() throw();
    virtual void Unk4F() throw();
    virtual void Unk50() throw();
    virtual void Unk51() throw();
    virtual void Unk52() throw();
    virtual void Unk53() throw();
    virtual void Unk54() throw();
    virtual void Unk55() throw();
    virtual void Unk56() throw();
    virtual void Unk57() throw();
    virtual void Unk58() throw();
    virtual void Unk59() throw();
    virtual void Unk5A() throw();
    virtual void Unk5B() throw();
    virtual void Unk5C() throw();
    virtual void Unk5D() throw();
    virtual void Unk5E() throw();
    virtual void Unk5F() throw();
    virtual void Unk60() throw();
    virtual void Unk61() throw();
    virtual void Unk62() throw();
    virtual void Unk63() throw();
    virtual void Unk64() throw();
    virtual void Unk65() throw();
    virtual void Unk66() throw();
    virtual void Unk67() throw();
    virtual void Unk68() throw();
    virtual void Unk69() throw();
    virtual void Unk6A() throw();
    virtual void Unk6B() throw();
    virtual void Unk6C() throw();
    virtual void Unk6D() throw();
    virtual void Unk6E() throw();
    virtual void Unk6F() throw();
    virtual void Unk70() throw();
    virtual void Unk71() throw();
    virtual void Unk72() throw();
    virtual void Unk73() throw();
    virtual void Unk74() throw();
    virtual void Unk75() throw();
    virtual void Unk76() throw();
    virtual void Unk77() throw();
    virtual void Unk78() throw();
    virtual void Unk79() throw();
    virtual void Unk7A() throw();
    virtual void Unk7B() throw();
    virtual void Unk7C() throw();
    virtual void Unk7D() throw();
    virtual void Unk7E() throw();
    virtual void Unk7F() throw();
    virtual void Unk80() throw();
    virtual void Unk81() throw();
    virtual void Unk82() throw();
    virtual void Unk83() throw();
    virtual void Unk84() throw();
    virtual void Unk85() throw();
    virtual void Unk86() throw();
    virtual void Unk87() throw();
    virtual void Unk88() throw();
    virtual void Unk89() throw();
    virtual void Unk8A() throw();
    virtual void Unk8B() throw();
    virtual void Unk8C() throw();
    virtual void Unk8D() throw();
    virtual void Unk8E() throw();
    virtual void Unk8F() throw();
    virtual void Unk90() throw();
    virtual void Unk91() throw();
    virtual void Unk92() throw();
    virtual void Unk93() throw();
    virtual void Unk94() throw();
    virtual void Unk95() throw();
    virtual void Unk96() throw();
    virtual void Unk97() throw();
    virtual void Unk98() throw();
    virtual void Unk99() throw();
    virtual void Unk9A() throw();
    virtual void Unk9B() throw();
    virtual void Unk9C() throw();
    virtual void Unk9D() throw();
    virtual void Unk9E() throw();
    virtual void Unk9F() throw();
    virtual void UnkA0() throw();
    virtual const BSTSmartPointer<BipedAnim> &GetBiped(bool abFirstPerson) throw();
};
extern PlayerCharacter *pPlayer;

class TESObjectARMA : public TESForm {
public:
    void AddToBiped(const BGSObjectInstanceT<TESObjectARMO> &arArmor, const BSTSmartPointer<BipedAnim> &aspBiped, SEX aeSex);

    void *raceComponent[2];
    void *bipedComponent[2];
    char data[0x10];
    BGSModelMaterialSwap bipedModel[2];
    BGSModelMaterialSwap bipedModelFacebones[2];
    BGSModelMaterialSwap bipedModel1stPerson[2];
    BGSTextureSet *pSkinTexturesA[2];
};

// src: PC_PDB_2019 0x14032ee10
void TESObjectARMA::AddToBiped(const BGSObjectInstanceT<TESObjectARMO> &arArmor, const BSTSmartPointer<BipedAnim> &aspBiped, SEX aeSex) {
    bool bFirstPerson = aspBiped == pPlayer->GetBiped(true);
    if (aeSex == FEMALE) {
        if (bFirstPerson && !bipedModel1stPerson[FEMALE].model.QLength()) {
            if (bipedModel1stPerson[MALE].model.QLength())
                aeSex = MALE;
            else
                bFirstPerson = false;
        }
        if (!bFirstPerson && !bipedModel[FEMALE].model.QLength())
            aeSex = MALE;
    }
    if (bFirstPerson && aeSex == MALE && !bipedModel1stPerson[MALE].model.QLength())
        bFirstPerson = false;

    bool bFacebones = false;
    BGSTextureSet *pSkinTexture = pSkinTexturesA[aeSex];
    TESModel *pModel;
    if (!bFirstPerson) {
        {
            ObjectRefHandle hrequester = aspBiped->ActorRef;
            NiPointer<TESObjectREFR> sprequester;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hrequester, sprequester);
            if (sprequester) {
                if (sprequester->AsActor())
                    bFacebones = static_cast<Actor *>(sprequester.m_pObject)->GetFlag5() && bipedModelFacebones[aeSex].model.QLength();
            }
        }
        if (bFacebones)
            pModel = &bipedModelFacebones[aeSex];
        else
            pModel = &bipedModel[aeSex];
    } else {
        pModel = &bipedModel1stPerson[aeSex];
    }
    aspBiped->SetBipedPart(arArmor, this, pModel, pSkinTexture);
}
}   // namespace f4m_14032ee10

// @f4 0x14032ef90
// TESObjectARMA::GetBipedTESModel   tesobjectarma.cpp:458
namespace f4m_14032efa0 {
class TESModel {
public:
    virtual ~TESModel();
    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    uint32_t* pAddonsA;
    uint8_t uiNumTextures;
    uint8_t uiNumTexturesSRGB;
    uint8_t uiNumAddons;
    uint8_t NumMaterials;
    uint8_t cFlags;
    uint8_t ucPad2D[3];
};

class BGSModelMaterialSwap : public TESModel {
public:
    void* pSwapForm;
    float fColorRemappingIndex;
    uint32_t uiPad3C;
};

class TESObjectREFR : public TESForm {
public:
    uint8_t ucRefrData[0x420];
    uint32_t uiFlagsLow : 5;
    uint32_t bFacebones : 1;
    uint32_t uiFlagsHigh : 26;

    bool IsFacebones() const {
        return bFacebones != 0;
    }
};

class TESNPC;

TESNPC* TESObjectREFR_GetOwnerAsNPC(TESObjectREFR* apRef);
int32_t TESActorBase_GetSex(TESNPC* apNPC);
uint32_t BSFixedString_QLength(BSFixedString* apStr);

// src: PC_PDB_2019 0x14032efa0
class TESObjectARMA : public TESForm {
public:
    uint8_t ucArmaBase[0x30];
    BGSModelMaterialSwap bipedModel[2];

    static TESModel* GetBipedTESModel(TESForm* apObj, TESObjectREFR* apRef);
};

TESModel* TESObjectARMA_GetFacebonesTESModel(TESObjectARMA* apArma, int32_t aeSex);

TESModel* TESObjectARMA::GetBipedTESModel(TESForm* apObj, TESObjectREFR* apRef) {
    TESObjectARMA* pArma = dynamic_cast<TESObjectARMA*>(apObj);
    if (!pArma) {
        return 0;
    }

    if (!apRef) {
        return &pArma->bipedModel[0];
    }

    TESNPC* pNPC = TESObjectREFR_GetOwnerAsNPC(apRef);
    int32_t eSex = pNPC ? TESActorBase_GetSex(pNPC) : 0;

    TESObjectREFR* pActor = (apRef->cFormType == 0x41) ? apRef : 0;
    if (pActor && apRef->IsFacebones()) {
        TESModel* pModel = TESObjectARMA_GetFacebonesTESModel(pArma, eSex);
        if (pModel) {
            return pModel;
        }
    }

    if (eSex == 1 && !BSFixedString_QLength(&pArma->bipedModel[1].cModel)) {
        eSex = 0;
    }

    return &pArma->bipedModel[eSex];
}
}   // namespace f4m_14032efa0

// @f4 0x14032f080
// TESObjectARMA::GetBipedTESModel   tesobjectarma.cpp:492
namespace f4m_14032f090 {
int BSFixedString_QLength(void* candidate);

// Selects one of the two 64-byte records behind the header; request 1 falls
// back to the first record when its candidate is unavailable.
void* TESObjectARMA_GetBipedTESModel(char* self, int which)
{
    int index = which;

    if (index == 1) {
        if (BSFixedString_QLength(self + 0x98) == 0) {
            index = 0;
        }
    }

    return self + 0x50 + static_cast<long long>(index) * 64;
}
}   // namespace f4m_14032f090

// @f4 0x14032f0d0
// TESObjectARMA::GetBipedTESModel1stPerson   tesobjectarma.cpp:507
namespace f4m_14032f0e0 {
struct ModelName {
    const char* text;
};

struct ModelSlot {
    const void* dispatch;
    ModelName name;
    uint64_t modelData[6];
};

uint32_t BSFixedString_QLength(const ModelName*);

struct ModelOwner {
    uint8_t formData[0x150];
    ModelSlot models[2];

    ModelSlot* TESObjectARMA_GetBipedTESModel1stPerson(int32_t index);
};

ModelSlot* ModelOwner::TESObjectARMA_GetBipedTESModel1stPerson(int32_t index)
{
    if (index == 1 && !BSFixedString_QLength(&models[1].name)) {
        index = 0;
    }
    return &models[index];
}
}   // namespace f4m_14032f0e0

// @f4 0x14032f120
// TESObjectARMA::GetBipedModel   tesobjectarma.cpp:522
namespace f4m_14032f130 {
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

extern "C" uint32_t BSFixedString_QLength(const void* str);
extern const char DAT_142c4bb83[];

struct BGSModelMaterialSwapVtbl
{
    char pad00[0x38];
    const char* (*getModel)(void*);
};

struct BGSModelMaterialSwap
{
    BGSModelMaterialSwapVtbl* vtbl;
    char pad08[0x38];
};

struct TESObject
{
    char pad00[0x20];
};

struct TESRaceForm
{
    char pad00[0x10];
};

struct BGSBipedObjectForm
{
    char pad00[0x10];
};

struct TESObjectARMA : TESObject, TESRaceForm, BGSBipedObjectForm
{
    char pad40[0x10];
    BGSModelMaterialSwap bipedModel[3];

    const char* GetBipedModel(SEX aeSex);
};

// src: PC_PDB_2019 0x14032f130
const char* TESObjectARMA::GetBipedModel(SEX aeSex)
{
    int index = (int)aeSex;
    if (aeSex == SEX_FEMALE)
    {
        uint32_t length = BSFixedString_QLength((const uint8_t*)this + 0x98);
        if (length == 0)
            index = 0;
    }

    BGSModelMaterialSwap* model = (BGSModelMaterialSwap*)((uint8_t*)this + 0x50 + ((uint64_t)index << 6));
    if (model != 0)
        return model->vtbl->getModel(model);
    return DAT_142c4bb83;
}
}   // namespace f4m_14032f130

// @f4 0x14032f180
// TESObjectARMA::GetFacebonesTESModel   tesobjectarma.cpp:532
namespace f4m_14032f190 {
int BSFixedString_QLength(void* entry);

void* TESObjectARMA_GetFacebonesTESModel(uint8_t* base, int index)
{
    int slot = index;
    int zero = 0;
    void* result = 0;

    if (index == 1)
    {
        if (!BSFixedString_QLength(base + 0x118))
            slot = zero;
    }

    int64_t offset = (int64_t)slot << 6;
    if (BSFixedString_QLength(base + 0xd8 + offset))
        result = base + 0xd0 + offset;

    return result;
}
}   // namespace f4m_14032f190

// @f4 0x14032f200
// TESObjectARMA::SetBipedModel   tesobjectarma.cpp:553
namespace f4m_14032f210 {
// The element's vtable; slot 8 is at +0x40.  src: reasoned name
struct ElementVtbl {
    void* m_pad000[8];
    void (*Apply)(void* pSelf, void* pArg);   // +0x40
};

// One 64-byte element.  src: reasoned name
struct Element {
    ElementVtbl* m_pVTable;   // +0x00
    uint8_t m_pad008[0x38];
};

// The object holding the element array at +0x50.  src: reasoned name
struct ElementOwner {
    uint8_t m_pad000[0x50];
    Element m_elements[1];
};

// The follow-up call.  src: traced callee
extern "C" void TESObjectARMA_UpdateBipedFacebonesModel(void* pSelf, int index, bool bFlag);

// Applies the element handler and then the follow-up.  src: reasoned name
void TESObjectARMA_SetBipedModel(ElementOwner* self, int index, void* pArg)
{
    Element* pElement = &self->m_elements[index];
    pElement->m_pVTable->Apply(pElement, pArg);
    TESObjectARMA_UpdateBipedFacebonesModel(self, index, true);
}
}   // namespace f4m_14032f210

// @f4 0x14032f250
// TESObjectARMA::UpdateBipedFacebonesModel   tesobjectarma.cpp:562
namespace f4m_14032f260 {
// 260-character formatting buffer. FormatFixedString260 writes the formatted
// text into it and leaves the resulting character pointer in "text".
class FixedStringBuffer260
{
public:
    FixedStringBuffer260() : text(0), length(0) {}
    char buffer[260];   // +0x000
    char* text;         // +0x108
    uint32_t length;    // +0x110
};

namespace BSResource
{
    struct ID
    {
        ID(const char* name);
        int8_t unk_00[0x10];
    };

    class IEntryDB
    {
    public:
        bool ExistsIn(const ID& id) const;
    };
}

class TESNPC
{
public:
    static void GetChargenModelName(char* buffer, unsigned int size, const char* model, bool unk);
};

int FormatFixedString260(FixedStringBuffer260* out, const char* format, ...);

extern BSResource::IEntryDB* DAT_1458cd0a0;

// Model data stored once per gender slot.
class TESModel
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual const char* GetModelName();
    uint8_t unk_08[0x24];
    uint8_t flags;      // +0x2c
    uint8_t unk_2d[0x13];
};

// Model swap slot paired with each model, also one per gender.
class TESModelSwap
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_18();
    virtual void Unk_10();
    virtual void Unk_20() throw();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void SetModelName(const char* name);
    uint8_t unk_08[0x38];
};

class TESObjectARMA
{
public:
    uint8_t unk_00[0x50];
    TESModel models[2];       // +0x50
    TESModelSwap swaps[2];    // +0xd0
};

void TESObjectARMA_UpdateBipedFacebonesModel(TESObjectARMA* self, int index, bool useChargen)
{
    TESModel* model = &self->models[index];
    const char* source = model->GetModelName();
    if (!source || !*source)
        return;

    char name[260] = {0};
    bool exists = model->flags & 1;
    if (useChargen)
    {
        FixedStringBuffer260 path;
        if (name[0] == 0)
            TESNPC::GetChargenModelName(name, 260, source, false);
        FormatFixedString260(&path, "Meshes\\%s", name);
        const char* pathText = path.text;
        if (pathText == 0) pathText = "";
        BSResource::IEntryDB* db = DAT_1458cd0a0;
        exists = db->ExistsIn(BSResource::ID(pathText));
    }

    if (exists != false)
    {
        if (!name[0])
            TESNPC::GetChargenModelName(name, 260, source, false);
        self->swaps[index].SetModelName(name);
        model->flags |= 1;
    }
    else
    {
        self->swaps[index].SetModelName("");
        model->flags &= ~1;
    }
}
}   // namespace f4m_14032f260

// @f4 0x14032f3a0
// TESObjectARMA::ImportBoneScaleModifiers   tesobjectarma.cpp:610
namespace f4m_14032f3b0 {
class BSFixedString {
public:
  const void *pData;
  BSFixedString(const char *) throw();
  ~BSFixedString() throw();
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A(float a, float b, float c) {
    x = a;
    y = b;
    z = c;
  }
  explicit NiPoint3A(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  bool nearlyEqual(const NiPoint3A &other) const {
    __m128 difference = _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
    __m128 magnitude =
        _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), difference), difference);
    return (_mm_movemask_ps(_mm_cmple_ps(magnitude, _mm_set1_ps(0.0001f))) &
            7) == 7;
  }
};
extern NiPoint3 NiPoint3_ZERO;
extern const char DAT_142c4bb83[];
template <int N> class BSStaticStringT {
public:
  char storage[N];
  char *pString;
  unsigned short sLen, sMaxLen;
  BSStaticStringT() : pString(0), sLen(0), sMaxLen(0) {}
  const char *c_str() const { return pString ? pString : DAT_142c4bb83; }
};
namespace BSResource {
class NameContext {
public:
  char cBuff[260];
  const char *pName;
};
} // namespace BSResource
namespace BSModelDB {
class NameContext : public BSResource::NameContext {
public:
  NameContext(const char *) throw();
  ~NameContext() throw();
};
} // namespace BSModelDB
namespace Json {
enum ValueType { nullValue };
class Value {
public:
  void *value_;
  unsigned type_;
  void *comments_;
  size_t start_, limit_;
  Value(ValueType) throw();
  ~Value() throw();
  unsigned size() const throw();
  Value &operator[](unsigned) throw();
  const Value &operator[](const char *) const throw();
  const char *asCString() const throw();
  float asFloat() const throw();
};
} // namespace Json
bool ReadJSONFile(const char *, Json::Value &) throw();
int FormatTextBuffer(char *, size_t, const char *, ...) throw();
extern bool FilePathUtilities_SplitExt(const char *, BSStaticStringT<260> &,
                          BSStaticStringT<260> &) throw();
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool) throw();
static inline MemoryManager *memoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
extern char DAT_1436e408c;
struct ScaleKernel;
struct NoOpPreviousValue {};
extern void BSTScatterTableBase_dtor(ScaleKernel *) throw();
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned) throw();
extern bool BSTScatterTableKernel_SetAt(ScaleKernel *, void *, unsigned,
                          const BSFixedString &, const NiPoint3 &,
                          NoOpPreviousValue &) throw();
extern void BSTScatterTableBase_Rehash(ScaleKernel *) throw();
struct ScaleKernel {
  unsigned allocatorState, capacity, freeCount, freeOffset;
  void *sentinel, *allocator, *entries;
  ScaleKernel()
      : capacity(0), freeCount(0), freeOffset(0), sentinel(&DAT_1436e408c),
        entries(0) {}
  void Set(const BSFixedString &key, const NiPoint3 &point) {
    unsigned hash;
    NoOpPreviousValue previous;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
    unsigned bucketHash = hash;
    while (!BSTScatterTableKernel_SetAt(this, entries, bucketHash, key, point, previous))
      BSTScatterTableBase_Rehash(this);
  }
};
class ScaleMap {
public:
  void *policy;
  ScaleKernel kernel;
  __forceinline void *operator new(size_t n) throw() {
    return MemoryManager_Allocate(memoryManager(), n, 0, false);
  }
  void operator delete(void *p) throw() {
    MemoryManager_Deallocate(memoryManager(), p, false);
  }
  ~ScaleMap() { BSTScatterTableBase_dtor(&kernel); }
};
class BGSModelMaterialSwap {
public:
  struct Methods {
    void *base[7];
    const char *(*GetModel)(BGSModelMaterialSwap *);
  } *methods;
  char modelData[56];
};
enum SEX { male, female };
class TESObjectARMA {
public:
  char formData[80];
  BGSModelMaterialSwap bipedModel[2];
  char otherModels[328];
  ScaleMap *pScaleModifiers[2];
  bool ImportBoneScaleModifiers(SEX, bool);
};
// src: PC_PDB_2019 0x14032f3b0
bool TESObjectARMA::ImportBoneScaleModifiers(SEX aeSex, bool aClearIfNotFound) {
  if (aClearIfNotFound && pScaleModifiers[aeSex]) {
    delete pScaleModifiers[aeSex];
    pScaleModifiers[aeSex] = 0;
  }
  bool imported = false;
  BGSModelMaterialSwap &model = bipedModel[aeSex];
  const char *name = model.methods->GetModel(&model);
  if (name && *name) {
    BSStaticStringT<260> cbuf, cext;
    FilePathUtilities_SplitExt(name, cbuf, cext);
    BSModelDB::NameContext ctx(cbuf.c_str());
    char cpath[260];
    FormatTextBuffer(cpath, sizeof(cpath), "%s.sclp", ctx.pName);
    Json::Value kroot(Json::nullValue);
    if (ReadJSONFile(cpath, kroot) && kroot.size()) {
      delete pScaleModifiers[aeSex];
      pScaleModifiers[aeSex] = new ScaleMap;
      unsigned count = kroot.size();
      for (unsigned i = 0; i < count; ++i) {
        const Json::Value &entry = kroot[i];
        BSFixedString cbone(entry["Name"].asCString());
        const Json::Value &scale = entry["Scale"];
        NiPoint3A kvec(scale["x"].asFloat() - 1.0f, scale["y"].asFloat() - 1.0f,
                       scale["z"].asFloat() - 1.0f);
        if (!kvec.nearlyEqual(NiPoint3A(NiPoint3_ZERO)))
          pScaleModifiers[aeSex]->kernel.Set(cbone, kvec);
        imported = true;
      }
    }
  }
  return imported;
}
}   // namespace f4m_14032f3b0

// @f4 0x14032f800
// TESObjectARMA::UpdateRangeValues   tesobjectarma.cpp:694
namespace f4m_14032f810 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
bool TESModelDB_ExistsIn(const char* path);

struct Slot_14032f810 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual const char* GetName();
    char pad[0x38];
};

struct Owner_14032f810 {
    char pad0[0x42];
    uint8_t counts[2];
    char pad1[0x50 - 0x44];
    Slot_14032f810 slots[2];

    void TESObjectARMA_UpdateRangeValues();
};

void Owner_14032f810::TESObjectARMA_UpdateRangeValues()
{
    for (int i = 0; i < 2; ++i) {
        int idx = i & 1;
        uint8_t count = 0;
        const char* name = slots[idx].GetName();
        if (name && *name) {
            size_t len = strlen(name);
            if (name[len - 6] == '_') {
                char buf[260];
                FormatTextBuffer(buf, 260, "%s\\%s", "Meshes", name);
                size_t n = strlen(buf);
                for (count = 0; count <= 9; ++count) {
                    buf[n - 5] = (char)('0' + count);
                    if (!TESModelDB_ExistsIn(buf))
                        break;
                }
            }
        }
        counts[idx] = count;
    }
}
}   // namespace f4m_14032f810

// @f4 0x14032f900
// TESObjectARMA::GetTextureCount   tesobjectarma.cpp:739
namespace f4m_14032f910 {
void* BGSListForm_QSizeOfArray(void* entry);

class Owner {
public:
    void* TESObjectARMA_GetTextureCount(int index);
};

void* Owner::TESObjectARMA_GetTextureCount(int index)
{
    void* entry = ((void**)((uint8_t*)this + 0x1e0))[index];
    if (entry != nullptr)
    {
        return BGSListForm_QSizeOfArray(entry);
    }
    return nullptr;
}
}   // namespace f4m_14032f910

// @f4 0x14032f920
// <lambda_5bbfc2ca2213cd11744c5fe683b51275>::<lambda_5bbfc2ca2213cd11744c5fe683b51275>   tesobjectarma.cpp:582
namespace f4m_14032f930 {
struct Object;
struct Arg2;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Arg2
{
	unsigned __int64 u0;
};



Object* lambda_5bbfc2ca_ctor(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	apThis->u0 = auiArg1;
	apThis->u8 = apArg2->u0;
	return apThis;
}
}   // namespace f4m_14032f930

// @f4 0x14032f940
// <lambda_5bbfc2ca2213cd11744c5fe683b51275>::operator()   tesobjectarma.cpp:576
namespace f4m_14032f950 {
// TESNPC::GetChargenModelName  // src: PDB 1.10.155
void TESNPC_GetChargenModelName(char* nameBuffer, unsigned int bufferSize, char* modelName, bool useDefault);

// <lambda_5bbfc2ca2213cd11744c5fe683b51275>::operator()  // src: PDB 1.10.155
// Fills the chargen model name buffer when it is empty and returns it.
char* lambda_5bbfc2ca_op_call(char** capture)
{
    char* nameBuffer = capture[0];
    if (*nameBuffer == 0)
        TESNPC_GetChargenModelName(nameBuffer, 0x104u, capture[1], false);
    return capture[0];
}
}   // namespace f4m_14032f950

// @f4 0x14032f990
// <lambda_23ff41c2ecb450d22d830da2deb9dfdd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14032f9a0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_23ff41c2_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14032f9a0

// @f4 0x14032fa10
// <lambda_682205f36eb84dde348bf75ee7d94516>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14032fa20 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_682205f3_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14032fa20

// @f4 0x14032fa90
// <lambda_3145ecc941c8cbacf5f53000d0128f16>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14032faa0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3145ecc9_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14032faa0

// @f4 0x14032fb20
// <lambda_23f25ee9509e5c2550d8d93a50e8be3f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14032fb30 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_23f25ee9_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14032fb30

// @f4 0x14032fb40
// <lambda_23f25ee9509e5c2550d8d93a50e8be3f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14032fb50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_23f25ee9(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14032fb50

// @f4 0x14032fbb0
// <lambda_2b61371ff904f4598ea590b891cc5850>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14032fbc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2b61371f_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14032fbc0

// @f4 0x14032fc00
// <lambda_2b61371ff904f4598ea590b891cc5850>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14032fc10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2b61371f(ManagedObject* const& object)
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
}   // namespace f4m_14032fc10

// @f4 0x14032fc60
// <lambda_1e444ad6cac71d58f53b2d45dac8745a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14032fc70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1e444ad6_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14032fc70

// @f4 0x14032fcb0
// <lambda_1e444ad6cac71d58f53b2d45dac8745a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14032fcc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1e444ad6(ManagedObject* const& object)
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
}   // namespace f4m_14032fcc0

// @f4 0x14032feb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:1058
namespace f4m_14032fec0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_14032fec0

// @f4 0x14032ff50
// BSTArray<TESRace *,BSTArrayHeapAllocator>::BSTArray<TESRace *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14032ff60 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14032ff60

// @f4 0x140330010
// BSTScatterTableDefaultKVStorage<BSFixedString,NiPoint3>::BSTScatterTableDefaultKVStorage<BSFixedString,NiPoint3>   bstscattertable.h:1611
namespace f4m_140330020 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_140330020 {
    void* data;
};

struct Result_140330020 {
    BSFixedString_140330020 str;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" Result_140330020* BSTScatterTableDefaultKVStorage_ctor(Result_140330020* self, const void* other, const uint32_t* src)
{
    BSFixedString_ctor(&self->str, other);
    self->unk08 = src[0];
    self->unk0c = src[1];
    self->unk10 = src[2];
    return self;
}
}   // namespace f4m_140330020

// @f4 0x140330050
// BSTScatterTableEntry<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_140330060 {
// src: reasoned
struct FixedName {
    const char* text;
};

// src: reasoned
extern FixedName* BSFixedString_ctor(FixedName* self, const char* text);

// src: reasoned
struct NamedPointEntry {
    FixedName name;
    NiPoint3 position;
    void* owner;
};

// src: reasoned
NamedPointEntry* BSTScatterTableEntry_ctor(NamedPointEntry* self,
                               void* owner,
                               const char* nameText,
                               const NiPoint3* position) {
    BSFixedString_ctor(&self->name, nameText);
    self->position = *position;
    self->owner = owner;
    return self;
}
}   // namespace f4m_140330060

// @f4 0x1403300d0
// ConcreteFormFactory<TESObjectARMA,105>::ConcreteFormFactory<TESObjectARMA,105>   tesform.h:206
namespace f4m_1403300e0 {
class TESForm;
class TESObjectARMA;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectARMA, 105>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(105, this);
}
}   // namespace f4m_1403300e0

// @f4 0x1403301a0
// BSTArray<TESRace *,BSTArrayHeapAllocator>::~BSTArray<TESRace *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1403301b0 {
struct TESRace;  // TESRace
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESRace*, BSTArrayHeapAllocator>
struct TESRacePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESRacePtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1403301b0

// @f4 0x1403301e0
// ConcreteFormFactory<TESObjectARMA,105>::~ConcreteFormFactory<TESObjectARMA,105>   tesform.h:207
namespace f4m_1403301f0 {
class TESForm;
class TESObjectARMA;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectARMA, 105>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(105);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1403301f0

// @f4 0x140330280
// ConcreteFormFactory<TESObjectARMA,105>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140330290 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectARMA;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectARMA, 105>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectARMA, 105>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectARMA, 105>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140330290
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403302f0
// ConcreteObjectFormFactory<TESObjectARMA,105,57,1>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140330300 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectARMA;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectARMA, 105>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectARMA, 105>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectARMA, 105>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140330300
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140330360
// TESObjectARMA::`scalar deleting destructor'
namespace f4m_140330370 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESObjectARMA_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectARMA_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESObjectARMA_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140330370

// @f4 0x1403303c0
// BSTArray<TESRace *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1403303d0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_1403303d0

// @f4 0x140330420
// BSTArray<TESRace *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140330430 {
struct TESRace;  // TESRace

// BSTArray<TESRace*, BSTArrayHeapAllocator>
struct TESRacePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESRacePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESRace*));
}
}   // namespace f4m_140330430

// @f4 0x140330460
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140330470 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, static_cast<uint64_t>(count) * 32, 0, false);
}
}   // namespace f4m_140330470

// @f4 0x1403304b0
// BSTArray<TESRace *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403304c0 {
struct TESRace;  // TESRace

// BSTArray<TESRace*, BSTArrayHeapAllocator>
struct TESRacePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESRacePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403304c0

// @f4 0x140330530
// ConcreteFormFactory<TESObjectARMA,105>::Create   tesform.h:210
namespace f4m_140330540 {
class MemoryManager;
class TESObjectARMA;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectARMA* TESObjectARMA_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectARMA, static_cast<ENUM_FORM_ID>(105)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectARMA* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectARMA* ConcreteFormFactory<TESObjectARMA, static_cast<ENUM_FORM_ID>(105)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x228;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESObjectARMA_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140330540

// @f4 0x140330590
// ConcreteFormFactory<TESObjectARMA,105>::GetFormID   tesform.h:219
namespace f4m_1403305a0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectARMA factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectARMAFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x69);
}
}   // namespace f4m_1403305a0

// @f4 0x1403305a0
// ConcreteFormFactory<TESObjectARMA,105>::GetFormName   tesform.h:215
namespace f4m_1403305b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403305b0

// @f4 0x1403305b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:236
namespace f4m_1403305c0 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_1403305c0

// @f4 0x140330600
// ConcreteObjectFormFactory<TESObjectARMA,105,57,1>::GetObjectCategory   tesform.h:235
namespace f4m_140330610 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectARMA factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectARMAFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_140330610

// @f4 0x140330610
// ConcreteObjectFormFactory<TESObjectARMA,105,57,1>::GetObjectName   tesform.h:233
namespace f4m_140330620 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140330620

// @f4 0x140330620
// ConcreteObjectFormFactory<TESObjectARMA,105,57,1>::GetObjectType   tesform.h:234
namespace f4m_140330630 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESObjectARMA factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(57);
}
}   // namespace f4m_140330630

// @f4 0x140330630
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:217
namespace f4m_140330640 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_140330640

// @f4 0x140330650
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:213
namespace f4m_140330660 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140330660

// @f4 0x140330660
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:701
namespace f4m_140330670 {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace f4m_140330670

// @f4 0x140330680
// BSTArray<TESRace *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140330690 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_140330690

// @f4 0x1403306d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403306e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 24> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1403306e0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403307e0
// BSTArray<TESRace *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1403307f0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1403307f0

// @f4 0x140330850
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:370
namespace f4m_140330860 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140330860

// @f4 0x1403309f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:1077
namespace f4m_140330a00 {
struct HashMap_140330a00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140330a00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140330a00* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140330a00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140330a00

// @f4 0x1429c4ef0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c4f00 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c4f00

// @f4 0x1429c4f10
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c4f20 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c4f20

// @f4 0x1429c4f30
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c4f40 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c4f40

// @f4 0x1429c5000
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c5010 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c5010

// @f4 0x1429c5020
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c5030 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c5030

// @f4 0x1429c5040
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c5050 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c5050

// @f4 0x1429c5060
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c5070 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c5070

// @f4 0x1429c5080
// `anonymous namespace'::`dynamic initializer for 'sArmorAddOnFactory''   tesobjectarma.cpp:44
namespace f4m_1429c5090 {
extern void* sArmorAddOnFactory_f;
extern void* DAT_142c7b678[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sArmorAddOnFactory();
int atexit_f(void (*apFunc)());

void init_sArmorAddOnFactory()
{
	IFormFactory_RegisterFormFactory(0x69, &sArmorAddOnFactory_f);
	sArmorAddOnFactory_f = DAT_142c7b678;
	atexit_f(destroy_sArmorAddOnFactory);
}
}   // namespace f4m_1429c5090

// @f4 0x1429c50b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c50c0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e3914;
extern "C" float DAT_1458e3918;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e3914 = v;
    DAT_1458e3918 = v;
}
}   // namespace f4m_1429c50c0

// @f4 0x1429c50e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c50f0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e3904;
extern "C" float DAT_1458e3908;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e3904 = v;
    DAT_1458e3908 = v;
}
}   // namespace f4m_1429c50f0

// @f4 0x142b64920
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b64930 {
// src: RTTI (BSHandleRefObject); the low 10 bits of the reference count are the strong references
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// one slot of a table of 0x200000 handle entries (16 bytes each)
struct HandleTableEntry {
    BSHandleRefObject* object;
    uint64_t bits;
};

extern HandleTableEntry DAT_1438cd038[0x200000];

// src: reasoned name (drops the reference of every slot in the table, last slot first)
void ReleaseHandleTableEntries()
{
    int count = 0x200000 - 1;
    HandleTableEntry* entry = DAT_1438cd038 + 0x200000;
    do {
        --entry;
        if (entry->object)
            entry->object->DecRefCount();
    } while (--count >= 0);
}
}   // namespace f4m_142b64930
