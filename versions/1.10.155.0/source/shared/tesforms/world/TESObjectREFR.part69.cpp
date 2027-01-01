#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "TESForm.h"
#include "BSExtraData.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <pshpack1.h>
#include <poppack.h>
#include <float.h>
#include <stddef.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include <cstdint>
#include <xmmintrin.h>
#include <atomic>
#include <math.h>
#include "NiObject.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include "BSScrapArray.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <new>
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BaseFormComponent.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <utility>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x1403eb210
// TESObjectREFR_Util::ExistInSameSpace   tesobjectrefr.cpp:9701
#pragma push_macro("F4_V")
#pragma push_macro("F4_V10")
namespace f4m_1403eb220 {
class TESWorldSpace
{
public:
    enum PARENT_USE_FLAG { PU_LAND = 0 };
    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeUseFlag) const;
};

// src: PC_PDB_2019 (TESObjectCELL; only the members used here)
class TESObjectCELL
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }
    // src: PC_PDB_2019 (TESObjectCELL::GetWorldSpace; this body compiles to its kept copy 0x140008880)
    TESWorldSpace* GetWorldSpace() const
    {
        return IsInterior() ? 0 : pWorldSpace;
    }

    unsigned char pad0[0x40];
    unsigned char cCellFlags;      // 0x40
    unsigned char pad41[0x87];
    TESWorldSpace* pWorldSpace;    // 0xc8
};

#define F4_V(n) virtual void vf##n() = 0;
#define F4_V10(a) F4_V(a##0) F4_V(a##1) F4_V(a##2) F4_V(a##3) F4_V(a##4) F4_V(a##5) F4_V(a##6) F4_V(a##7) F4_V(a##8) F4_V(a##9)

// src: PC_PDB_2019 (TESObjectREFR; only the parent cell and the virtual at slot 190 are used here)
class TESObjectREFR
{
public:
    F4_V10(0) F4_V10(1) F4_V10(2) F4_V10(3) F4_V10(4) F4_V10(5) F4_V10(6) F4_V10(7) F4_V10(8) F4_V10(9)
    F4_V10(10) F4_V10(11) F4_V10(12) F4_V10(13) F4_V10(14) F4_V10(15) F4_V10(16) F4_V10(17)
    F4_V(180) F4_V(181) F4_V(182) F4_V(183) F4_V(184) F4_V(185) F4_V(186) F4_V(187) F4_V(188) F4_V(189)
    virtual TESObjectCELL* GetSaveParentCell() const = 0;   // slot 190 (+0x5f0)

    TESObjectCELL* GetParentCell() const { return pParentCell; }
    // src: PC_PDB_2019 (TESObjectREFR::GetWorldspace; this body compiles to its kept copy 0x14040f290, which the map
    // lists without const; it is declared const here so the const references can use it)
    TESWorldSpace* GetWorldspace() const
    {
        TESWorldSpace* pWorld = 0;
        TESObjectCELL* pCell = pParentCell;
        if (!pCell)
            pCell = GetSaveParentCell();
        if (pCell)
            pWorld = pCell->GetWorldSpace();
        return pWorld;
    }

    unsigned char pad[0xb0];
    TESObjectCELL* pParentCell;    // 0xb8
};

class TESObjectREFR_Util
{
public:
    static bool ExistInSameSpace(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2, bool abSameIfSameLandData);
};

// src: PC_PDB_2019 0x1403eb220
// True when both references are in the same interior cell, or in the same worldspace (with abSameIfSameLandData,
// also when the worldspaces share their land parent).
bool TESObjectREFR_Util::ExistInSameSpace(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2, bool abSameIfSameLandData)
{
    TESObjectCELL* pCell1 = apRef1->GetParentCell();
    TESObjectCELL* pCell2 = apRef2->GetParentCell();
    bool bResult;
    if ((pCell1 && pCell1->IsInterior()) || (pCell2 && pCell2->IsInterior()))
        bResult = pCell1 == pCell2;
    else
    {
        TESWorldSpace* pWorld1 = pCell1 ? pCell1->GetWorldSpace() : apRef1->GetWorldspace();
        TESWorldSpace* pWorld2 = pCell2 ? pCell2->GetWorldSpace() : apRef2->GetWorldspace();
        // Q14: one exit, and the same-worldspace case written last (its mov al,1 block sits at the end of the game code)
        if (pWorld1 != pWorld2)
        {
            if (abSameIfSameLandData && pWorld1 && pWorld2)
            {
                TESWorldSpace* pParent = pWorld1->GetParentWorld(TESWorldSpace::PU_LAND);
                if (pParent)
                    pWorld1 = pParent;
                pParent = pWorld2->GetParentWorld(TESWorldSpace::PU_LAND);
                if (pParent)
                    pWorld2 = pParent;
                bResult = pWorld1 == pWorld2;
            }
            else
                bResult = false;
        }
        else
            bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1403eb220
#pragma pop_macro("F4_V")
#pragma pop_macro("F4_V10")

// @f4 0x1403eb350
// AttachMapManager::KillSDM   tesobjectrefr.cpp:15129
namespace f4m_1403eb360 {
extern "C" unsigned long long SAttach_QAttachMap(unsigned long long a, unsigned long long b, unsigned long long c, unsigned long long d);
extern "C" unsigned long long NiTMapBase_RemoveAll(unsigned long long a);

unsigned long long AttachMapManager_KillSDM(unsigned long long a, unsigned long long b, unsigned long long c, unsigned long long d)
{
    return NiTMapBase_RemoveAll(SAttach_QAttachMap(a, b, c, d));
}
}   // namespace f4m_1403eb360

// @f4 0x1403eb400
// TESObjectREFR::~TESObjectREFR   tesobjectrefr.cpp:612
namespace f4m_1403eb410 {
struct TESObjectREFR;
struct Object2;

struct TESObjectREFR
{
    void* m0;
    uint8_t pad8[0x8];
    uint32_t m10;
    uint32_t m14;
    unsigned char m18;
    uint8_t pad19[0x7];
    void* m20;
    uint32_t m28;
    uint8_t pad2c[0x4];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    unsigned char m60;
    uint8_t pad61[0x7f];
    void* me0;
    uint8_t pade8[0x18];
    Object2* m100;
    uint8_t pad108[0x3];
    unsigned char m10b;
};

struct Object2
{
    int m0;
};

extern int DAT_1438cce00;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142c879f0[];
extern unsigned char DAT_142c87a38[];
extern unsigned char DAT_142c87a98[];
extern unsigned char DAT_142c87ab0[];
extern unsigned char DAT_142c87ae8[];
extern unsigned char DAT_142c88120[];
extern unsigned char DAT_142c88138[];
extern unsigned char DAT_142c88150[];
extern unsigned char DAT_142c88168[];
extern unsigned char DAT_142c88188[];
extern unsigned char DAT_142c88260[];
extern unsigned char DAT_142c88288[];
extern unsigned char DAT_1438cc980[];
void* ExtraDataList_dtor(void*);
void* IKeywordFormBase_dtor(void*);
void TESForm_dtor(void*);
void* TESObjectREFR_Predestroy(void*);
void* TESObjectREFR_FreeLoadedData(void*);
void* BSTEventSource_dtor(void*);
void* TESObjectREFR_Events_SendFormDeleteEvent(uint32_t);
void* TESObjectREFR_CleanUpNewSpecialRef(void*);
void* IAnimationGraphManagerHolder_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void TESObjectREFR_dtor(TESObjectREFR* apThis)
{
    apThis->m0 = DAT_142c87ae8;
    apThis->m20 = DAT_142c88120;
    apThis->m30 = DAT_142c88138;
    apThis->m38 = DAT_142c88150;
    apThis->m40 = DAT_142c88168;
    apThis->m48 = DAT_142c88188;
    apThis->m50 = DAT_142c88260;
    apThis->m58 = DAT_142c88288;
    if (((uint8_t)(apThis->m10 >> 0xe) & 1) == 0 && (apThis->m18 & 1) != 0)
    {
        TESObjectREFR_Events_SendFormDeleteEvent(apThis->m14);
    }
    TESObjectREFR_CleanUpNewSpecialRef(apThis);
    if (apThis->m10b == 0 && apThis->me0 != 0)
    {
        TESObjectREFR_Predestroy(apThis);
    }
    TESObjectREFR_FreeLoadedData(apThis);
    Object2* value9 = apThis->m100;
    if (value9 != 0)
    {
        if (_InterlockedDecrement((long*)&value9->m0) == 0)
        {
            ExtraDataList_dtor(value9);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value9, 0);
        }
    }
    BSTEventSource_dtor(&apThis->m60);
    apThis->m58 = DAT_142c87a38;
    IKeywordFormBase_dtor(&apThis->m50);
    IAnimationGraphManagerHolder_dtor(&apThis->m48);
    (&apThis->m40)[0] = DAT_142c87ab0;
    (&apThis->m38)[0] = DAT_142c879f0;
    (&apThis->m30)[0] = DAT_142c87a98;
    apThis->m28 &= 0x3ff;
    apThis->m20 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    TESForm_dtor(apThis);
}
}   // namespace f4m_1403eb410

// @f4 0x1403ebd00
// TESObjectREFR::InitializeData   tesobjectrefr.cpp:799
namespace f4m_1403ebd10 {
extern void* pSaveLoadGame;
extern __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;

struct LOADED_REF_DATA {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    float unk18;
};

struct OBJ_REFR {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class TESObjectREFR {
public:
    virtual void InitializeData();

protected:
    void FreeLoadedData();

public:
    uint64_t unk08[23];
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList;
    uint16_t usRefScale;
};

// src: PC_PDB_2019 0x1403ebd10
void TESObjectREFR::InitializeData() {
    uint64_t saved = data.unk20;
    memset(&data, 0, sizeof(data));
    data.unk20 = saved;
    usRefScale = 100;
    if (pLoadedData) {
        pLoadedData->unk10 = 0;
        pLoadedData->unk18 = -3.4028234663852886e+38f;
    }
    if (!pSaveLoadGame || ((static_cast<uint8_t>(BGSSaveLoadGame_iThreadSpecificFlags >> 2) & 1) == 0)) {
        FreeLoadedData();
    }
}
}   // namespace f4m_1403ebd10

// @f4 0x1403ebda0
// TESObjectREFR::ClearData   tesobjectrefr.cpp:822
namespace f4m_1403ebdb0 {
class TESObjectCELL;
class TESActorBase;
class BSExtraData;
class TESBoundObject : public TESForm {};
class TESActorBase : public TESBoundObject {};
class BaseExtraList {
public:
  BSExtraData *pHead, **ppTail;
  unsigned char *pFlags;
  bool HasExtra(unsigned char) const throw();
  BSExtraData *UnlinkExtra(unsigned char) throw();
  BSExtraData *AddExtra(BSExtraData *) throw();
  void RemoveExtra(BSExtraData *, bool) throw();
  void RemoveAllDefault(bool) throw();
  void RemoveAll(bool) throw();
};
class BSReadWriteLock {
public:
  unsigned uiWriterThread, uiLock;
  void LockForWrite() throw();
  void UnlockWrite() throw();
};
template <class T> struct WritePolicy {
  static void Lock(T &lock) { lock.LockForWrite(); }
  static void Unlock(T &lock) { lock.UnlockWrite(); }
};
class ExtraDataList {
public:
  unsigned refCount;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  TESActorBase *GetLevCreaOriginalBase() const;
  TESObjectCELL *GetPersistentCell() const;
  void SetPersistentCell(TESObjectCELL *);
  BSExtraData *Detach(unsigned char type) {
    BSAutoLock<BSReadWriteLock, WritePolicy> lock(ExtraRWLock);
    return ExtraData.HasExtra(type) ? ExtraData.UnlinkExtra(type) : 0;
  }
  void Add(BSExtraData *extra) {
    BSAutoLock<BSReadWriteLock, WritePolicy> lock(ExtraRWLock);
    ExtraData.AddExtra(extra);
  }
  void Remove(BSExtraData *extra) {
    BSAutoLock<BSReadWriteLock, WritePolicy> lock(ExtraRWLock);
    ExtraData.RemoveExtra(extra, true);
  }
  void Clear(bool defaults) {
    BSAutoLock<BSReadWriteLock, WritePolicy> lock(ExtraRWLock);
    if (defaults)
      ExtraData.RemoveAllDefault(true);
    else
      ExtraData.RemoveAll(true);
  }
};
class TESDataHandler {
public:
  bool IsFormIDCreated(unsigned);
};
class TESObjectCELL {
public:
  void ClearPortalGraph();
};
class TES {
public:
  bool IsCellLoaded(TESObjectCELL *, bool);
};
extern TESDataHandler *DAT_1458cf080;
extern TES *tes_f;
extern void *pSaveLoadGame;
extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;
extern __declspec(thread) bool TESDataHandler_bHotLoading;
class NiAVObject;
struct OBJ_REFR {
  float Angle[4], Location[4];
  TESBoundObject *pObjectReference;
  unsigned char alignment[8];
};
class TESObjectREFR : public TESForm {
public:
  char referenceBases[0xb8 - sizeof(TESForm)];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  void *pLoadedData, *pInventoryList;
  ExtraDataList *spExtraList;
  struct Methods {
    void *formAndReferenceMethods[136];
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
    void *modelMethods[3];
    NiAVObject *(*Get3D)(const TESObjectREFR *);
    void *inventoryMethods[27];
    void (*DestroyInventoryList)(TESObjectREFR *);
  };
  Methods *methods() const { return *reinterpret_cast<Methods *const *>(this); }
  bool IsLeveledCreature() const;
  void RemoveLight(bool);
  virtual void ClearData();
};
static inline bool IsReverting() { return ((BGSSaveLoadGame_iThreadSpecificFlags >> 2) & 1) != 0; }
// src: PC_PDB_2019 0x1403ebdb0
void TESObjectREFR::ClearData() {
  if ((!pSaveLoadGame || !IsReverting()) && data.pObjectReference &&
      DAT_1458cf080 &&
      DAT_1458cf080->IsFormIDCreated(data.pObjectReference->iFormID) &&
      IsLeveledCreature()) {
    delete data.pObjectReference;
    data.pObjectReference = spExtraList->GetLevCreaOriginalBase();
  }
  if (TESDataHandler_bHotLoading && methods()->Get3D(this)) {
    unsigned id = data.pObjectReference->iFormID;
    if ((id == 0x15 || id == 0x1f || id == 0x20) &&
        tes_f->IsCellLoaded(pParentCell, false))
      pParentCell->ClearPortalGraph();
  }
  if (!IsReverting())
    RemoveLight(false);
  TESObjectCELL *persistentCell = spExtraList->GetPersistentCell();
  bool defaults = false;
  if (IsReverting())
    defaults = true;
  BSExtraData *saved3D = 0, *savedAnimation = 0;
  if (methods()->Get3D(this)) {
    saved3D = spExtraList->Detach(0x58);
    savedAnimation = spExtraList->Detach(0x6d);
  }
  spExtraList->Clear(defaults);
  if (saved3D)
    spExtraList->Add(saved3D);
  if (savedAnimation)
    spExtraList->Add(savedAnimation);
  if (persistentCell)
    spExtraList->SetPersistentCell(persistentCell);
  if (!IsReverting())
    methods()->Set3D(this, 0, true);
  if (saved3D)
    spExtraList->Remove(saved3D);
  methods()->DestroyInventoryList(this);
}
}   // namespace f4m_1403ebdb0

// @f4 0x1403ec0b0
// TESObjectREFR::CreateDuplicateForm   tesobjectrefr.cpp:1158
namespace f4m_1403ec0c0 {
// src: RTTI (TESObjectREFR, Extra* data types). Takes the linking extra data
// off the reference, makes a copy of it without its base object, then puts
// the extra data back and sets up the copy.

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSReadWriteLock_LockForWrite(void* lock);

class BSReadWriteLock
{
public:
    void UnlockWrite();
    uint64_t unk00;
};

class ExtraTeleport : public BSExtraData {};
class ExtraEnableStateParent : public BSExtraData {};
class ExtraRandomTeleportMarker : public BSExtraData {};
class ExtraLinkedRef : public BSExtraData {};
class ExtraActivateRef : public BSExtraData {};
class ExtraMultiBoundRef : public BSExtraData {};

struct BaseExtraList
{
    BSExtraData* head;
    BSExtraData* BaseExtraList_GetExtraData(uint8_t type) throw();
    void BaseExtraList_RemoveExtra(BSExtraData* data, bool free) throw();
    void BaseExtraList_AddExtra(BSExtraData* data) throw();
};

struct ReadLocker
{
    ReadLocker(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLocker() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    BSReadWriteLock* lock;
};

struct WriteLocker
{
    WriteLocker(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForWrite(lock); }
    ~WriteLocker() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};

struct ExtraDataList
{
    BSExtraData* GetByType(uint8_t type)
    {
        ReadLocker locker(&lock);
        return list.BaseExtraList_GetExtraData(type);
    }

    void Remove(BSExtraData* data)
    {
        WriteLocker locker(&lock);
        list.BaseExtraList_RemoveExtra(data, false);
    }

    void Add(BSExtraData* data)
    {
        WriteLocker locker(&lock);
        list.BaseExtraList_AddExtra(data);
    }

    void* unk00;
    BaseExtraList list;
    uint64_t pad10[2];
    BSReadWriteLock lock;
};

class TESObjectREFR;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual TESObjectREFR* TESObjectREFR_CreateDuplicateForm(void* unused, void* source);
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void SetDelete(bool value);
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void Unk136(void* a, bool b);
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual TESForm* GetUnk190();
    virtual void SetObjectReference(TESForm* object);
    uint64_t unk08[3];
};

struct RefCell
{
    uint64_t unk00[8];
    uint8_t  flags;              // +0x40
    uint8_t  pad41[0x87];
    void*    unkc8;              // +0xc8
};

class TESObjectREFR : public TESForm
{
public:
    uint64_t unk20[19];
    TESForm* objectReference;    // +0xb8
    uint64_t unkc0[8];
    ExtraDataList* extraList;    // +0x100

    virtual TESObjectREFR* TESObjectREFR_CreateDuplicateForm(void* unused, void* source);
};

TESForm* TESForm_CreateDuplicateForm(TESForm* form, void* unused, void* source);
void     TESForm_SetPersistentFlag(TESForm* form, uint32_t value);
bool     TESObjectCELL_GetPersistentCell(TESForm* cell);
void     TESWorldSpace_RemovePersistentRef(void* owner, TESObjectREFR* ref);

TESObjectREFR* TESObjectREFR::TESObjectREFR_CreateDuplicateForm(void* unused, void* source)
{
    ExtraTeleport* teleport = dynamic_cast<ExtraTeleport*>(extraList->GetByType(0x2b));
    if (teleport)
        extraList->Remove(teleport);
    ExtraEnableStateParent* enableParent = dynamic_cast<ExtraEnableStateParent*>(extraList->GetByType(0x36));
    if (enableParent)
        extraList->Remove(enableParent);
    ExtraRandomTeleportMarker* randomTeleport = dynamic_cast<ExtraRandomTeleportMarker*>(extraList->GetByType(0x3a));
    if (randomTeleport)
        extraList->Remove(randomTeleport);
    ExtraLinkedRef* linkedRef = dynamic_cast<ExtraLinkedRef*>(extraList->GetByType(0x50));
    if (linkedRef)
        extraList->Remove(linkedRef);
    ExtraActivateRef* activateRef = dynamic_cast<ExtraActivateRef*>(extraList->GetByType(0x50));
    if (activateRef)
        extraList->Remove(activateRef);
    ExtraMultiBoundRef* multiBound = dynamic_cast<ExtraMultiBoundRef*>(extraList->GetByType(0x60));
    if (multiBound)
        extraList->Remove(multiBound);

    TESForm* object = objectReference;
    SetObjectReference(0);
    TESObjectREFR* copy = dynamic_cast<TESObjectREFR*>(TESForm_CreateDuplicateForm(this, 0, source));

    if (teleport)
        extraList->Add(teleport);
    if (enableParent)
        extraList->Add(enableParent);
    if (randomTeleport)
        extraList->Add(randomTeleport);
    if (linkedRef)
        extraList->Add(linkedRef);
    if (activateRef)
        extraList->Add(activateRef);
    if (multiBound)
        extraList->Add(multiBound);

    SetObjectReference(object);
    copy->Unk136(0, true);
    TESForm* cell = copy->GetUnk190();
    TESForm_SetPersistentFlag(copy, 0);
    if (cell && TESObjectCELL_GetPersistentCell(cell)) {
        void* owner = 0;
        RefCell* c = (RefCell*)cell;
        if (!(c->flags & 1))
            owner = c->unkc8;
        TESWorldSpace_RemovePersistentRef(owner, copy);
        copy->SetDelete(true);
    }
    return copy;
}
}   // namespace f4m_1403ec0c0

// @f4 0x1403edaa0
// TESObjectREFR::CreateGroupData   tesobjectrefr.cpp:2244
namespace f4m_1403edab0 {
struct Thing {
    void* field00;
    void* field08;
    uint32_t field10;
    uint32_t value;
};

struct Owner {
    void** vtable;
    void* field08;
    uint32_t flags;
};

struct Request {
    void* field00;
    uint32_t key;
    uint32_t kind;
};

struct Result {
    uint32_t code;
    uint32_t zero;
    uint32_t key;
    uint32_t state;
    uint32_t extra;
};

extern uint32_t DAT_1436d6810;
extern bool TESObjectCELL_GetPersistentCell(Thing* t);
extern uint32_t TESObjectCELL_GetGroupSubBlockKey(Thing* t);

void TESObjectREFR_CreateGroupData(Owner* self, Result* out, Request* in)
{
    if (!out)
        return;
    out->code = 0;
    if (!in)
        return;
    Thing* t = ((Thing*(*)(Owner*))self->vtable[0x5f0 / 8])(self);
    uint32_t value = t->value;
    bool found = false;
    switch (in->kind) {
    case 1:
        if (TESObjectCELL_GetPersistentCell(t))
            found = true;
    case 3:
    case 5:
        if (in->key == TESObjectCELL_GetGroupSubBlockKey(t) || found) {
            uint32_t code = DAT_1436d6810;
            out->state = 6;
            out->extra = 0;
            out->code = code;
            out->key = value;
            out->zero = 0;
        }
        break;
    case 6:
        if (in->key == value) {
            out->code = DAT_1436d6810;
            uint32_t bit = (uint8_t)~(uint8_t)(self->flags >> 10);
            out->extra = 0;
            out->state = (bit & 1) | 8;
            out->key = value;
            out->zero = 0;
        }
        break;    }
}
}   // namespace f4m_1403edab0

// @f4 0x1403edb90
// TESObjectREFR::AddLockChange   tesobjectrefr.cpp:14036
namespace f4m_1403edba0 {
// TESObjectREFR_AddLockChange: 365 bytes.
// Real name (PC_PDB_2019): TESObjectREFR::AddLockChange
// Declaration: void TESObjectREFR::AddLockChange()
// Decorated: ?AddLockChange@TESObjectREFR@@QEAAXXZ
// Locals: spdoor
// Original source file: Shared/TESForms/World/TESObjectREFR.cpp
// Tag it: // src: PC_PDB_2019 0x1403edba0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1403edba0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 0x1403edba0 (name, declaration, local spdoor, TESObjectREFR layout)

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int QRefCount() const { return const_cast<const long&>(iRefCount) & 0x3ff; }

    volatile long iRefCount;  // 08
};

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& arHandle) throw() : handle(arHandle.handle) {}

    Handle handle;
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T>
class NiPointer
{
public:
    NiPointer() throw() : pObject(0) {}
    ~NiPointer() throw()
    {
        if (pObject)
            pObject->handleRef.DecRefCount();
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject) throw();
    static BSPointerHandle<T> CreateHandle(T* apObject) throw();
};

extern ObjectRefHandle BSUntypedPointerHandle_hNull;  // the invalid (null) reference handle

struct REFR_LOCK;

class DoorTeleportData
{
public:
    char _pad0[8];
    ObjectRefHandle linkedDoor;  // 08
};

class TESObjectREFR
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
    virtual void AddChange(uint32_t auiChangeFlags) throw();  // 13

    REFR_LOCK* GetMyLock() const throw();
    DoorTeleportData* GetTeleport() const throw();
    void AddLockChange() throw();

    ObjectRefHandle GetHandle()
    {
        if (handleRef.QRefCount() == 0)
            return BSUntypedPointerHandle_hNull;
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }

    char _pad8[0x18];
    BSHandleRefObject handleRef;  // 20
};

namespace TESObjectREFR_Events
{
    void SendLockChanged(const NiPointer<TESObjectREFR>& arspRef) throw();
}

void TESObjectREFR::AddLockChange() throw()
{
    if (GetMyLock())
    {
        AddChange(0x1000);
        ObjectRefHandle hRef = GetHandle();
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
        TESObjectREFR_Events::SendLockChanged(spRef);
    }
    else
    {
        DoorTeleportData* pTeleport = GetTeleport();
        if (pTeleport)
        {
            ObjectRefHandle hDoor = pTeleport->linkedDoor;
            NiPointer<TESObjectREFR> spdoor;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hDoor, spdoor);
            if (spdoor && spdoor->GetMyLock())
            {
                spdoor->AddChange(0x1000);
                ObjectRefHandle hRef = spdoor->GetHandle();
                NiPointer<TESObjectREFR> spRef;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
                TESObjectREFR_Events::SendLockChanged(spRef);
            }
        }
    }
}
}   // namespace f4m_1403edba0

// @f4 0x1403edf00
// TESObjectREFR::GetNoCollision   tesobjectrefr.cpp:2072
namespace f4m_1403edf10 {
struct FUN_1403edf10_Data
{
    uint8_t  unk00[0x20];
    uint16_t unkLow : 11; // 0x20
    uint16_t bit11 : 1;
    uint16_t unkHigh : 4;
    bool IsBit11() const { return bit11 ? true : false; }
};

// Reasoned: bit 11 of the data at 0xf0 (false without data).
struct FUN_1403edf10_Owner
{
    bool TESObjectREFR_GetNoCollision() const;

    uint8_t             unk00[0xf0];
    FUN_1403edf10_Data* data; // 0xf0
};

bool FUN_1403edf10_Owner::TESObjectREFR_GetNoCollision() const
{
    if (data)
        return data->IsBit11();
    return false;
}
}   // namespace f4m_1403edf10

// @f4 0x1403ee030
// TESObjectREFR::IsTalking   tesobjectrefr.cpp:15857
namespace f4m_1403ee040 {
class ExtraDataList; class BSExtraData;
BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list);
struct Info { uint8_t unk00[0x51]; bool flag; };
struct Ref { uint8_t unk00[0x100]; ExtraDataList* extraList; };
bool TESObjectREFR_IsTalking(Ref* self)
{
    Info* info = (Info*)GetSayToTopicInfoExtraData(self->extraList);
    bool r = false;
    if (info) r = !info->flag;
    return r;
}
}   // namespace f4m_1403ee040

// @f4 0x1403ee200
// TESObjectREFR::Update3DPosition   tesobjectrefr.cpp:2435
namespace f4m_1403ee210 {
class NiAVObject;
class __declspec(align(16)) NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &src) {
    Set(src.x, src.y, src.z, src.w);
    return *this;
  }
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiAVObject {
public:
  char objectData[0x30];
  NiTransform m_kLocal;
};
struct NiUpdateData {
  float fTime;
  void *pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
  NiUpdateData(float t, unsigned f)
      : fTime(t), pCamera(0), uiFlags(f), uiRenderObjects(0),
        uiFadeNodeDepth(0) {}
};
extern void ProcessForwardableRequest(void *, void *);
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  BSSoundHandle() : iSoundID(~0u), bAssumeSuccess(false), eState(0) {}
};
class ExtraDataList;
class TESWaterSystem;
class TESObjectREFR;
extern bool bhkWorld_UpdatePosition(NiAVObject *apObject, bool abRecurse, bool abForce);
extern void TESWaterSystem_MoveWater(TESWaterSystem *self, NiAVObject *apScene);
extern bool ExtraDataList_GetSound(const ExtraDataList *self, BSSoundHandle &arResult);
extern bool BSSoundHandle_IsValid(const BSSoundHandle *self);
extern bool BSSoundHandle_SetPosition(BSSoundHandle *self, const NiPoint3 &arPos);
extern TESWaterSystem *DAT_1458d0ab0;
extern bool TESForm_IsCreated(const TESObjectREFR *self);
struct GameSettingsFlags {
  char other[0x360];
  unsigned uiFlags;
  bool StoreAttachPos() const { return (uiFlags >> 1) & 1; }
};
extern GameSettingsFlags *pSaveLoadGame;
struct LOADED_REF_DATA {
  void *handleList;
  NiAVObject *data3D;
};
struct OBJ_REFR {
  NiPoint3 angle;
  float pad;
  NiPoint3 location;
};
extern __declspec(thread) TESObjectREFR *TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) NiAVObject *TESObjectREFR_pBackgroundLoading3D;
class TESObjectREFR {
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
  virtual bool IsInWater();
  char formData[0xb8];
  OBJ_REFR data;
  char pad2[0x14];
  LOADED_REF_DATA *pLoadedData;
  void *pInventoryList;
  ExtraDataList *spExtraList;
  NiAVObject *Get3D() const {
    if (this == TESObjectREFR_pBackgroundLoadingRef)
      return TESObjectREFR_pBackgroundLoading3D;
    return pLoadedData ? pLoadedData->data3D : 0;
  }
  void DetachFromParentRef3D();
  void AttachToParentRef3D();
  void StoreRefAttachNodeInitialPosition();
  NiMatrix3 &GetOrientation(NiMatrix3 &arRot) const;
  virtual void Update3DPosition(bool abWarp);
};
// src: PC_PDB_2019 0x1403ee210
void TESObjectREFR::Update3DPosition(bool abWarp) {
  NiAVObject *obj = Get3D();
  if (obj) {
    DetachFromParentRef3D();
    obj->m_kLocal.m_Translate = data.location;
    NiMatrix3 rot;
    obj->m_kLocal.m_Rotate = GetOrientation(rot);
    if (abWarp)
      bhkWorld_UpdatePosition(obj, true, false);
    NiUpdateData UpdateData(0.0f, abWarp ? 0 : 0x100);
    ProcessForwardableRequest(obj, &UpdateData);
    if (IsInWater())
      TESWaterSystem_MoveWater(DAT_1458d0ab0, obj);
    BSSoundHandle handle;
    if (ExtraDataList_GetSound(spExtraList, handle) && BSSoundHandle_IsValid(&handle))
      BSSoundHandle_SetPosition(&handle, data.location);
    if (TESForm_IsCreated(this) && pSaveLoadGame->StoreAttachPos())
      StoreRefAttachNodeInitialPosition();
    AttachToParentRef3D();
  }
}
}   // namespace f4m_1403ee210

// @f4 0x1403eef00
// TESObjectREFR::SayForceGoodbyeGreetingToPlayer   tesobjectrefr.cpp:15458
namespace f4m_1403eef10 {
class TESObjectREFR;
class TESTopic;
struct TESTopicInfo_1403eef10;
struct AIProcess_1403eef10;
struct DialogueItem_1403eef10;
struct BSFixedStringCS_1403eef10;
struct SubtitleManager_1403eef10;
struct Subobject_1403eef10;
struct LocalArg_1403eef10;

extern TESObjectREFR* pPlayer;
extern int hPlayer;
extern SubtitleManager_1403eef10* DAT_1458d0ae0;

void TESForm_SetHasSpokenFlag(TESObjectREFR* reference, bool flag);
void DialogueItem_ctor(DialogueItem_1403eef10* item);
void DialogueItem_dtor(DialogueItem_1403eef10* item);
bool DialogueItem_FirstResponse(DialogueItem_1403eef10* item);
void DialogueItem_RunResult(DialogueItem_1403eef10* item, int result, bool flag);
bool TESTopic_InitDialogueItem(TESTopic* topic, DialogueItem_1403eef10& item,
                   TESObjectREFR* speaker, TESObjectREFR* listener,
                   TESTopicInfo_1403eef10* info, TESTopic* topicPtr, void* list);
bool AIProcess_GetGreetingFlag(AIProcess_1403eef10* process);
void Actor_EndInterruptPackage(TESObjectREFR* actor, bool flag);
void AIProcess_CreateFollownoEscort(AIProcess_1403eef10* process, TESObjectREFR* actor, bool first, bool second);
bool AIProcess_ProcessGreet(AIProcess_1403eef10* process, TESObjectREFR* actor,
                   TESTopic* topic, TESTopicInfo_1403eef10* info,
                   bool a, bool b, bool c, bool d);
const BSFixedStringCS_1403eef10& AIProcess_GetSubtitleItem(AIProcess_1403eef10* process);
void SubtitleManager_ShowSubtitle(SubtitleManager_1403eef10* manager, TESObjectREFR* actor,
                   const BSFixedStringCS_1403eef10& subtitle, TESTopicInfo_1403eef10* info, bool flag);
void TESObjectREFR_SetSayToTopic(TESObjectREFR* reference, TESTopic* topic);
DialogueItem_1403eef10* TESTopic_CreateDialogueItem(TESTopic* topic, TESObjectREFR* reference,
                                      TESObjectREFR* speaker, TESTopicInfo_1403eef10* info,
                                      TESTopic* topicPtr, void* list);
void TESObjectREFR_SetSayToTopicInfo(TESObjectREFR* reference, DialogueItem_1403eef10* dialogue,
                   TESObjectREFR* speaker, TESTopicInfo_1403eef10* info);
void TESObjectREFR_VoiceSoundFunction(TESObjectREFR* reference, LocalArg_1403eef10* arg,
                   TESTopic* topic, TESObjectREFR* player, void* a, void* b);

struct Subobject_1403eef10 {
    virtual void unk000() {}
    virtual void unk008() {}
    virtual void unk010() {}
    virtual void unk018() {}
    virtual void unk020() {}
    virtual void unk028() {}
    virtual void unk030() {}
    virtual void unk038() {}
    virtual void unk040() {}
    virtual void unk048() {}
    virtual void unk050() {}
    virtual void unk058() {}
    virtual void unk060() {}
    virtual void unk068() {}
    virtual void unk070() {}
    virtual void unk078() {}
    virtual void unk080() {}
    virtual void unk088() {}
    virtual void unk090() {}
    virtual void unk098() {}
    virtual void unk0a0() {}
    virtual void unk0a8() {}
    virtual void unk0b0() {}
    virtual void unk0b8() {}
    virtual void unk0c0() {}
    virtual void unk0c8() {}
    virtual void unk0d0() {}
    virtual void unk0d8() {}
    virtual void unk0e0() {}
    virtual void unk0e8() {}
    virtual void unk0f0() {}
    virtual void unk0f8() {}
    virtual void unk100() {}
    virtual void unk108() {}
    virtual void unk110() {}
    virtual void unk118() {}
    virtual uint32_t unk120() { return 0; }
};

class TESObjectREFR {
public:
    virtual void unk000() {}
    virtual void unk008() {}
    virtual void unk010() {}
    virtual void unk018() {}
    virtual void unk020() {}
    virtual void unk028() {}
    virtual void unk030() {}
    virtual void unk038() {}
    virtual void unk040() {}
    virtual void unk048() {}
    virtual void unk050() {}
    virtual void unk058() {}
    virtual void unk060() {}
    virtual void unk068() {}
    virtual void unk070() {}
    virtual void unk078() {}
    virtual void unk080() {}
    virtual void unk088() {}
    virtual void unk090() {}
    virtual void unk098() {}
    virtual void unk0a0() {}
    virtual void unk0a8() {}
    virtual void unk0b0() {}
    virtual void unk0b8() {}
    virtual void unk0c0() {}
    virtual void unk0c8() {}
    virtual void unk0d0() {}
    virtual void unk0d8() {}
    virtual void unk0e0() {}
    virtual void unk0e8() {}
    virtual void unk0f0() {}
    virtual void unk0f8() {}
    virtual void unk100() {}
    virtual void unk108() {}
    virtual void unk110() {}
    virtual void unk118() {}
    virtual void unk120() {}
    virtual void unk128() {}
    virtual void unk130() {}
    virtual void unk138() {}
    virtual void unk140() {}
    virtual void unk148() {}
    virtual void unk150() {}
    virtual void unk158() {}
    virtual void unk160() {}
    virtual void unk168() {}
    virtual void unk170() {}
    virtual void unk178() {}
    virtual void unk180() {}
    virtual void unk188() {}
    virtual void unk190() {}
    virtual void unk198() {}
    virtual void unk1a0() {}
    virtual void unk1a8() {}
    virtual void unk1b0() {}
    virtual void unk1b8() {}
    virtual void unk1c0() {}
    virtual void unk1c8() {}
    virtual void unk1d0() {}
    virtual void unk1d8() {}
    virtual void unk1e0() {}
    virtual void unk1e8() {}
    virtual void unk1f0() {}
    virtual void unk1f8() {}
    virtual void unk200() {}
    virtual void unk208() {}
    virtual void unk210() {}
    virtual void unk218() {}
    virtual void unk220() {}
    virtual void unk228() {}
    virtual void unk230() {}
    virtual void unk238() {}
    virtual void unk240() {}
    virtual void unk248() {}
    virtual void unk250() {}
    virtual void unk258() {}
    virtual void unk260() {}
    virtual void unk268() {}
    virtual void unk270() {}
    virtual void unk278() {}
    virtual void unk280() {}
    virtual void unk288() {}
    virtual void unk290() {}
    virtual void unk298() {}
    virtual void unk2a0() {}
    virtual void unk2a8() {}
    virtual void unk2b0() {}
    virtual void unk2b8() {}
    virtual void unk2c0() {}
    virtual void unk2c8() {}
    virtual void unk2d0() {}
    virtual void unk2d8() {}
    virtual void unk2e0() {}
    virtual void unk2e8() {}
    virtual void unk2f0() {}
    virtual void unk2f8() {}
    virtual void unk300() {}
    virtual void unk308() {}
    virtual void unk310() {}
    virtual void unk318() {}
    virtual void unk320() {}
    virtual void unk328() {}
    virtual void unk330() {}
    virtual void unk338() {}
    virtual void unk340() {}
    virtual void unk348() {}
    virtual void unk350() {}
    virtual void unk358() {}
    virtual void unk360() {}
    virtual void unk368() {}
    virtual void unk370() {}
    virtual void unk378() {}
    virtual void unk380() {}
    virtual void unk388() {}
    virtual void unk390() {}
    virtual void unk398() {}
    virtual void unk3a0() {}
    virtual void unk3a8() {}
    virtual void unk3b0() {}
    virtual void unk3b8() {}
    virtual void unk3c0() {}
    virtual void unk3c8() {}
    virtual void unk3d0() {}
    virtual void unk3d8() {}
    virtual void unk3e0() {}
    virtual void unk3e8() {}
    virtual void unk3f0() {}
    virtual void unk3f8() {}
    virtual void unk400() {}
    virtual void unk408() {}
    virtual void unk410() {}
    virtual void unk418() {}
    virtual void unk420() {}
    virtual void unk428() {}
    virtual void unk430() {}
    virtual void unk438() {}
    virtual void unk440() {}
    virtual void unk448() {}
    virtual void unk450() {}
    virtual void unk458() {}
    virtual uint64_t unk460() { return 0; }
    virtual void unk468() {}
    virtual void unk470() {}
    virtual void unk478() {}
    virtual void unk480() {}
    virtual void unk488() {}
    virtual void unk490() {}
    virtual void unk498() {}
    virtual void unk4a0() {}
    virtual void unk4a8() {}
    virtual void unk4b0() {}
    virtual void unk4b8() {}
    virtual void unk4c0() {}
    virtual void unk4c8() {}
    virtual void unk4d0() {}
    virtual void unk4d8() {}
    virtual void unk4e0() {}
    virtual void unk4e8() {}
    virtual void unk4f0() {}
    virtual void unk4f8() {}
    virtual void unk500() {}
    virtual void unk508() {}
    virtual void unk510() {}
    virtual void unk518() {}
    virtual void unk520() {}
    virtual void unk528() {}
    virtual void unk530() {}
    virtual void unk538() {}
    virtual void unk540() {}
    virtual void unk548() {}
    virtual void unk550() {}
    virtual void unk558() {}
    virtual void unk560() {}
    virtual void unk568() {}
    virtual void unk570() {}
    virtual void unk578() {}
    virtual void unk580() {}
    virtual void unk588() {}
    virtual void unk590() {}
    virtual void unk598() {}
    virtual void unk5a0() {}
    virtual void unk5a8() {}
    virtual void unk5b0() {}
    virtual void unk5b8() {}
    virtual void unk5c0() {}
    virtual void unk5c8() {}
    virtual void unk5d0() {}
    virtual void unk5d8() {}
    virtual void unk5e0() {}
    virtual void unk5e8() {}
    virtual void unk5f0() {}
    virtual void unk5f8() {}
    virtual bool unk600(int arg) { return false; }

    uint8_t unk08[0x12];                    
    uint8_t formType;                       
    uint8_t unk1b[0x10d];                   
    Subobject_1403eef10 subobject;          
    uint8_t pad130[0x1a0];                  
    uint32_t flags;                         
    uint8_t unk2d4[0x2c];                   
    AIProcess_1403eef10* aiProcess;         
    uint8_t pad308[0x74];                   
    int unk37c;                             
    // src: PC_PDB_2019 0x1403eef10
    void SayForceGoodbyeGreetingToPlayer(TESTopic*, bool, bool);
};

struct DialogueItem_1403eef10 {
    uint8_t unk00[0x18];                    
    TESTopicInfo_1403eef10* unk18;
    uint8_t pad[0x18];
};

struct LocalArg_1403eef10 {
    int32_t unk00;                          
    uint16_t unk04;                         
};

void TESObjectREFR::SayForceGoodbyeGreetingToPlayer(TESTopic* topic, bool arg3, bool arg4) // src: PC_PDB_2019 0x1403eef10
{
    TESObjectREFR* actor = (this->formType == 0x41) ? this : 0;
    if (actor != 0)
    {
        if (actor->aiProcess != 0 && !actor->unk600(0))
        {
            DialogueItem_1403eef10 item;
            DialogueItem_ctor(&item);
            bool queued = TESTopic_InitDialogueItem(topic, item, actor, pPlayer, 0, 0, 0);
            actor->flags |= 0x80;
            actor->unk37c = hPlayer;
            if (actor->subobject.unk120() == 0 && AIProcess_GetGreetingFlag(actor->aiProcess))
            {
                Actor_EndInterruptPackage(actor, false);
                AIProcess_CreateFollownoEscort(actor->aiProcess, actor, true, false);
            }
            if (queued)
            {
                AIProcess_ProcessGreet(actor->aiProcess, actor, topic, item.unk18, arg3, true, true, false);
                DialogueItem_FirstResponse(&item);
                DialogueItem_RunResult(&item, 0, false);
                DialogueItem_RunResult(&item, 1, false);
            }
            if (AIProcess_GetGreetingFlag(actor->aiProcess))
            {
                SubtitleManager_1403eef10* manager = DAT_1458d0ae0;
                const BSFixedStringCS_1403eef10& subtitle = AIProcess_GetSubtitleItem(actor->aiProcess);
                SubtitleManager_ShowSubtitle(manager, actor, subtitle, 0, true);
            }
            DialogueItem_dtor(&item);
        }
    }
    else
    {
        uint64_t virtualResult = this->unk460();
        TESObjectREFR* actor2 = (this->formType == 0x41) ? this : 0;
        if (actor2 != 0 && virtualResult != 0)
        {
            TESObjectREFR_SetSayToTopic(this, topic);
            DialogueItem_1403eef10* dialogue = TESTopic_CreateDialogueItem(topic, this, 0, 0, 0, 0);
            if (dialogue != 0)
                TESObjectREFR_SetSayToTopicInfo(this, dialogue, 0, 0);
            LocalArg_1403eef10 local;
            local.unk00 = -1;
            local.unk04 = 0;
            TESObjectREFR_VoiceSoundFunction(this, &local, topic, pPlayer, 0, 0);
        }
    }
    TESForm_SetHasSpokenFlag(this, true);
}
}   // namespace f4m_1403eef10

// @f4 0x1403ef140
// TESObjectREFR::SetDialoguewithPlayer   tesobjectrefr.cpp:14262
namespace f4m_1403ef150 {
struct SceneRef
{
    void* dispatch;
    uint64_t formState;
    uint64_t formIdentity;
    uint64_t referenceState;
    void* referenceDispatch;
    uint32_t handleState;
};

struct ReferenceHandle { uint32_t id; ReferenceHandle() {} ReferenceHandle(uint32_t value) : id(value) {} };

struct CameraTarget
{
    void* dispatch;
    uint64_t formState;
    uint64_t formIdentity;
    uint64_t targetState;
    const void* baseForm;
};

struct Camera
{
    unsigned char state[0x37c];
    ReferenceHandle targetHandle;
};

struct CameraTransition
{
    int32_t mode;
    bool immediate; bool queued;
};

extern Camera* pPlayer;
extern uint32_t BSUntypedPointerHandle_hNull;

ReferenceHandle* BSPointerHandleManagerInterface_CreateHandle(ReferenceHandle* handle, SceneRef* reference);
CameraTarget* TESObjectREFR_GetTopicInfoForPlayerGreeting(SceneRef* reference);
void* TESTopicInfo_GetSoundOutputModel(CameraTarget* target);
void TESObjectREFR_VoiceSoundFunction(SceneRef* reference, const CameraTransition* transition,
    const void* baseForm, uint32_t flags, void* targetData, void* context);
float PlayerCharacter_GetPlayerAwareTimer(Camera* camera);
void PlayerCharacter_ModAwarePlayerTimer(Camera* camera, float value);

inline ReferenceHandle GetTargetHandle(SceneRef* reference)
{
    if (reference && !(reference->handleState & 0x3ff))
    {
        return BSUntypedPointerHandle_hNull;
    }
    ReferenceHandle handle;
    BSPointerHandleManagerInterface_CreateHandle(&handle, reference);
    return handle;
}

bool TESObjectREFR_SetDialoguewithPlayer(SceneRef* reference, bool setTarget, uint32_t, CameraTarget* target)
{
    if (setTarget)
    {
        pPlayer->targetHandle = GetTargetHandle(reference);
        if (!target)
        {
            target = TESObjectREFR_GetTopicInfoForPlayerGreeting(reference);
        }
        if (target)
        {
            const void* baseForm = target->baseForm;
            void* targetData = TESTopicInfo_GetSoundOutputModel(target);
            CameraTransition transition = { -1, false, false };
            TESObjectREFR_VoiceSoundFunction(reference, &transition, baseForm, 0, targetData, 0);
            return false;
        }
    }
    else
    {
        Camera* camera = pPlayer;
        PlayerCharacter_ModAwarePlayerTimer(camera, PlayerCharacter_GetPlayerAwareTimer(camera) * -1.0f);
    }
    return false;
}
}   // namespace f4m_1403ef150

// @f4 0x1403ef270
// TESObjectREFR::DamageObject   tesobjectrefr.cpp:14480
namespace f4m_1403ef280 {
struct ContextOwner_1403ef280;

struct ContextData_1403ef280 {
    uint8_t unk00[0xa8];
    void* unkA8;
};

ContextData_1403ef280* BSTSingletonImplicit_QInstance(void* owner);
void TESObjectREFR_DamageObject(void* self, void* context, float value, uint8_t flag);

void TESObjectREFR_DamageObject_2(void* self, float value, uint8_t flag)
{
    ContextData_1403ef280* context = BSTSingletonImplicit_QInstance(self);
    TESObjectREFR_DamageObject(self, context->unkA8, value, flag);
}
}   // namespace f4m_1403ef280

// @f4 0x1403ef2d0
// TESObjectREFR::DamageObject   tesobjectrefr.cpp:14498
namespace f4m_1403ef2e0 {
struct Object_1403ef2e0 {
    uint8_t unk00[0x10];
    uint32_t flags;          
    uint8_t unk14[0xcc];
    void* unkE0;             
};

void* BGSDestructibleObjectForm_GetDestructionForm(void* handle);
void BGSDestructibleObjectForm_DamageObject(void* object, Object_1403ef2e0* self, void* arg, float xmm3, uint8_t flag);

void TESObjectREFR_DamageObject(Object_1403ef2e0* self, void* arg, float value, uint8_t flag)
{
    uint32_t flags = self->flags;
    uint32_t high = flags;
    uint8_t bit24 = (uint8_t)(high >> 24);
    if (bit24 & 1)
    {
        uint8_t bit23 = (uint8_t)(flags >> 23);
        if (!(bit23 & 1) || flag)
        {
            void* object = BGSDestructibleObjectForm_GetDestructionForm(self->unkE0);
            if (object)
                BGSDestructibleObjectForm_DamageObject(object, self, arg, value, flag);
        }
    }
}
}   // namespace f4m_1403ef2e0

// @f4 0x1403f0380
// TESObjectREFR::SaveInventory   tesobjectrefr.cpp:3117
namespace f4m_1403f0390 {
extern "C" void* TESForm_GetFormComponent(void* self, uint32_t type);
extern "C" void BGSInventoryList_SaveGame(void* self, void* param);

struct FUN_1403f0390_Struct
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
};

extern "C" void TESObjectREFR_SaveInventory(FUN_1403f0390_Struct* self, void* param_rdx)
{
    if (self->unkF8 == 0)
    {
        void* obj = (void*)self->unkE0;
        if (obj != nullptr)
        {
            void* result = TESForm_GetFormComponent(obj, 0x544e4343);
            if (result != nullptr)
            {
                void** vtable = (void**)self->unk00;
                typedef void (*FUN_VTABLE_FUNC)(void*, void*);
                FUN_VTABLE_FUNC func = (FUN_VTABLE_FUNC)vtable[0xA7];
                func(self, result);
            }
        }
    }

    void* target = (void*)self->unkF8;
    if (target != nullptr)
    {
        BGSInventoryList_SaveGame(target, param_rdx);
    }
}
}   // namespace f4m_1403f0390

// @f4 0x1403f03f0
// TESObjectREFR::LoadInventory   tesobjectrefr.cpp:3125
namespace f4m_1403f0400 {
extern uint32_t BSUntypedPointerHandle_hNull;

void* TESForm_GetFormComponent(void* handle, uint32_t fourCC);
void BSPointerHandleManagerInterface_CreateHandle(uint32_t* value, void* object);
void BGSInventoryList_ctor(void* target, void* source, uint32_t* value);
void BGSInventoryList_LoadGame(void* target, void* arg);
void BGSInventoryList_dtor(void* target);

struct Target_1403f0400 {
    uint8_t unk00[0x80];
};

typedef void (*VTableEntry_1403f0400)(void* self, void* result);

struct Object_1403f0400 {
    VTableEntry_1403f0400* unk00;
    uint8_t unk08[0x20];
    uint32_t flags;
    uint8_t unk2c[0xb4];
    void* unkE0;
    uint8_t unkE8[0x10];
    void* unkF8;
};

void TESObjectREFR_LoadInventory(void* objectPtr, void* arg)
{
    Object_1403f0400* object = (Object_1403f0400*)objectPtr;

    if (object->unkF8 == 0 && object->unkE0 != 0) {
        void* match = TESForm_GetFormComponent(object->unkE0, 0x544e4343);
        if (match)
            object->unk00[167](object, match);
    }

    if (object->unkF8 != 0)
        BGSInventoryList_LoadGame(object->unkF8, arg);
    else {
        uint32_t value;
        if ((object->flags & 0x3ff) == 0) {
            value = BSUntypedPointerHandle_hNull;
        } else {
            BSPointerHandleManagerInterface_CreateHandle(&value, object);
        }

        void* source = 0;
        if (object->unkE0)
            source = TESForm_GetFormComponent(object->unkE0, 0x544e4343);

        Target_1403f0400 target;
        BGSInventoryList_ctor(&target, source, &value);
        BGSInventoryList_LoadGame(&target, arg);
        BGSInventoryList_dtor(&target);
    }
}
}   // namespace f4m_1403f0400

// @f4 0x1403f27f0
// TESObjectREFR::ResetAnimation   tesobjectrefr.cpp:3934
namespace f4m_1403f2800 {
class BSFixedString;
class IAnimationGraphManagerHolder;
class NiAVObject;
class NiControllerManager;
class NiControllerSequence;
class NiObjectNET;
class NiUpdateData;
class TES;
class TESObjectCELL;
class TESObjectREFR;
extern bool IAnimationGraphManagerHolder_HasAnimationGraphManager(IAnimationGraphManagerHolder const *self) throw();
extern bool BSUtilities_HasMorpherController(class NiObjectNET *apObj) throw();
extern bool TES_IsCellLoaded(TES *self, class TESObjectCELL *apCell,
                          bool abIgnorebuffered) throw();
extern void TESObjectCELL_AttachReference3D(TESObjectCELL *self, class TESObjectREFR *apRef,
                          bool abOnTop, bool abQueueAttach) throw();
extern class NiControllerManager *
NiControllerManager_GetNiControllerManager(class NiObjectNET const *apObject) throw();
extern bool BGSOpenCloseForm_HandleAnimEndHavok(class TESObjectREFR *apAnimRef,
                          class NiControllerSequence *apEndSeq) throw();
extern bool NiControllerSequence_Activate(NiControllerSequence *self, char cPriority,
                          bool bStartOver, float fWeight, float fEaseInTime,
                          class NiControllerSequence *pkTimeSyncSeq,
                          bool bTransition) throw();
extern void bhkNPCollisionObject_ResetSim(class NiAVObject *apObject, bool __formal) throw();
extern void NiAVObject_Update(NiAVObject *self, class NiUpdateData &arData) throw();
extern class NiControllerSequence *
NiControllerManager_GetSequenceByName(NiControllerManager *self,
              class BSFixedString const &kName) throw();
class NiUpdateData {
public:
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  explicit NiUpdateData(float t)
      : time(t), camera(0), flags(1), renderObjects(0), fadeNodeDepth(0) {}
};
class NiObjectNET {
public:
  virtual ~NiObjectNET();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (remaining == 0)
      DeleteThis();
  }
};
class NiAVObject : public NiObjectNET {
public:
  char objectData[0xf8];
  unsigned __int64 flags;
};
struct NiObjectPointer {
  NiAVObject *ptr;
  NiObjectPointer() : ptr(0) {}
  explicit NiObjectPointer(NiAVObject *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~NiObjectPointer() throw() {
    NiAVObject *old = ptr;
    if (old)
      old->Release();
  }
  void Set(NiAVObject *p) throw() {
    NiAVObject *old = ptr;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old)
        old->Release();
    }
  }
};
class BSFixedString {
public:
  const char *str;
  BSFixedString(const char *) throw();
  ~BSFixedString() throw();
};
class NiControllerSequence {
  struct Methods {
    void *methods[40];
    void (*Deactivate)(NiControllerSequence *, float, bool) throw();
  } *methods;

public:
  char sequenceData[0x40];
  float beginKeyTime;
  char timingData[0x1c];
  unsigned state;
  float offset;
  void Deactivate() throw() { methods->Deactivate(this, 0.0f, false); }
  __forceinline void Reset(NiAVObject *object, bool checkState) throw() {
    if (!checkState || !state)
      NiControllerSequence_Activate(this, 0, false, 1.0f, 0.0f, 0, false);
    offset = -FLT_MAX;
    bhkNPCollisionObject_ResetSim(object, true);
    NiUpdateData UpdateData(beginKeyTime);
    NiAVObject_Update(object, UpdateData);
  }
};
class NiControllerManager {
public:
  char controller[0x10];
  unsigned short flags;
  char timeControllerState[0x3e];
  NiControllerSequence **sequences;
  unsigned short sequenceCapacity, sequenceCount;
  NiControllerSequence **activeSequences;
  unsigned activeCapacity, activeCount;
  __forceinline void DeactivateAll() throw() {
    for (unsigned i = 0; i < activeCount; ++i)
      activeSequences[i]->Deactivate();
  }
};
extern __declspec(thread) TESObjectREFR *TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) NiAVObject *TESObjectREFR_pBackgroundLoading3D;
extern TES *tes_f;
extern const char *animGroupInfo, *DAT_1436e04d0;
class IAnimationGraphManagerHolder {
public:
  void *graphMethods;
};
struct LOADED_REF_DATA {
  void *loadedState;
  NiAVObject *data3D;
};
class TESBoundObject {
public:
  struct Methods {
    void *baseMethods[94];
    void (*Clone3D)(TESBoundObject *, TESObjectREFR *,
                    NiObjectPointer &) throw();
  } *methods;
};
class TESObjectREFR {
  struct Methods {
    void *refMethods[133];
    void (*InitHavok)(TESObjectREFR *) throw();
    void *loadMethods[2];
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool) throw();
  } *methods;
  char referenceBase[0x40];
  IAnimationGraphManagerHolder graphHolder;
  char handleData[0x68];
  TESObjectCELL *pParentCell;
  char transform[0x20];
  TESBoundObject *objectReference;
  void *refState;
  LOADED_REF_DATA *pLoadedData;

public:
  NiAVObject *Get3D() const {
    NiAVObject *object = 0;
    if (this == TESObjectREFR_pBackgroundLoadingRef)
      object = TESObjectREFR_pBackgroundLoading3D;
    else if (pLoadedData)
      object = pLoadedData->data3D;
    return object;
  }
  void ResetAnimation() throw();
};

// src: PC_PDB_2019 0x1403f2800
void TESObjectREFR::ResetAnimation() throw() {
  if (IAnimationGraphManagerHolder_HasAnimationGraphManager(&graphHolder))
    return;
  NiObjectPointer object(Get3D());
  bool replaced = false;
  if (object.ptr && BSUtilities_HasMorpherController(object.ptr)) {
    NiObjectPointer spnew3D;
    objectReference->methods->Clone3D(objectReference, this, spnew3D);
    methods->Set3D(this, spnew3D.ptr, true);
    methods->InitHavok(this);
    if (pParentCell && TES_IsCellLoaded(tes_f, pParentCell, false))
      TESObjectCELL_AttachReference3D(pParentCell, this, false, false);
    replaced = true;
  }
  object.Set(Get3D());
  NiControllerManager *manager = NiControllerManager_GetNiControllerManager(object.ptr);
  if (manager) {
    for (unsigned i = 0; i < manager->sequenceCount; ++i) {
      NiControllerSequence *sequence = manager->sequences[i];
      if (sequence && sequence->state)
        BGSOpenCloseForm_HandleAnimEndHavok(this, sequence);
    }
    manager->DeactivateAll();
    manager->flags |= 8;
    NiControllerSequence *first = manager->sequences[0];
    if (first)
      first->Reset(object.ptr, false);
    manager->DeactivateAll();
    manager->flags &= ~8;
    NiControllerSequence *idle =
        NiControllerManager_GetSequenceByName(manager, BSFixedString(animGroupInfo));
    NiControllerSequence *specialIdle =
        NiControllerManager_GetSequenceByName(manager, BSFixedString(DAT_1436e04d0));
    if (idle || specialIdle) {
      manager->flags |= 8;
      if (idle)
        idle->Reset(object.ptr, true);
      if (specialIdle)
        specialIdle->Reset(object.ptr, true);
    }
  }
  if (replaced)
    object.ptr->flags &= ~(1ULL << 30);
}
}   // namespace f4m_1403f2800

// @f4 0x1403f33e0
// TESObjectREFR::GetPreviousDynamicIdleCRCS   tesobjectrefr.cpp:2378
namespace f4m_1403f33f0 {
void TESObjectREFR_GetPreviousDynamicIdleCRCS(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg2 == 0)) {
        if (!(static_cast<uint32_t>(arg3) == 0)) {
            __stosd(reinterpret_cast<unsigned long*>(arg2), static_cast<unsigned long>(0), static_cast<uint64_t>(static_cast<uint32_t>(arg3)));
        }
    }
}
}   // namespace f4m_1403f33f0

// @f4 0x1403f3410
// TESObjectREFR::GetLightingObjectType   tesobjectrefr.cpp:4256
namespace f4m_1403f3420 {
class NiAVObject;

struct TESForm_1403f3420
{
    unsigned char pad[0x1a];
    unsigned char formType;
};

struct TESFormBase_1403f3420
{
    virtual ~TESFormBase_1403f3420();
    unsigned char pad[0x18];
};

struct HandleRefBase_1403f3420
{
    virtual void unk00();
    virtual void Release();
    long refCount;
};

struct TESFormPtr_1403f3420
{
    TESForm_1403f3420* form;
};

class TESObjectREFR : public TESFormBase_1403f3420, public HandleRefBase_1403f3420
{
public:
    unsigned char pad30[0xb0];
    TESFormPtr_1403f3420 typeInfo;

    static unsigned int GetLightingObjectType(NiAVObject* ap3D);
};

extern "C" TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject*);

// src: PC_PDB_2019 0x1403f3420
unsigned int TESObjectREFR::GetLightingObjectType(NiAVObject* ap3D)
{
    unsigned int result = 0;
    if (ap3D)
    {
        TESObjectREFR* ref = TESObjectREFR_FindReferenceFor3D(ap3D);
        if (ref)
        {
            _InterlockedIncrement(&ref->refCount);
            unsigned char formType = ref->typeInfo.form->formType;
            switch (formType)
            {
            case 0x1b:
            case 0x20:
            case 0x24:
            case 0x25:
                result = 1;
                break;
            case 0x1f:
            case 0x2a:
            case 0x37:
                result = 2;
                break;
            case 0x2d:
                result = 3;
                break;
            case 0x1d:
            case 0x2b:
            case 0x2c:
                result = 4;
                break;
            case 0x21:
            case 0x23:
            case 0x2f:
            case 0x8f:
                result = 5;
                break;
            default:
                result = 6;
                break;
            }

            HandleRefBase_1403f3420* handle = ref;
            long oldRefCount = _InterlockedExchangeAdd(&handle->refCount, -1) - 1;
            if ((oldRefCount & 0x3ff) == 0)
                handle->Release();
        }
    }
    return result;
}
}   // namespace f4m_1403f3420

// @f4 0x1403f3560
// TESObjectREFR::CreateReference   tesobjectrefr.cpp:4315
namespace f4m_1403f3570 {
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
    unsigned previous;
public:
    explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};

template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned iBits;
    BSUntypedPointerHandle() : iBits(0) {}
};
template<class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    template<class U> BSPointerHandle(const BSPointerHandle<U, Handle>& other) { this->iBits = other.iBits; }
};
class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apPtr) throw();
};

class TESObjectREFR {
public:
    static void* operator new(size_t blocksize) throw();
    static void operator delete(void*);
    TESObjectREFR() throw();
    static BSPointerHandle<TESObjectREFR> CreateReference(unsigned char aeType, bool abadd);
    char refrData[0x110];
};
class Actor : public TESObjectREFR {
public:
    Actor(bool abadd) throw();
    char actorData[0x490 - 0x110];
};
class MissileProjectile : public TESObjectREFR {
public:
    MissileProjectile() throw();
    char projectileData[0x2c0 - 0x110];
};
class ArrowProjectile : public TESObjectREFR {
public:
    ArrowProjectile() throw();
    char projectileData[0x2d0 - 0x110];
};
class GrenadeProjectile : public TESObjectREFR {
public:
    GrenadeProjectile() throw();
    char projectileData[0x280 - 0x110];
};
class BeamProjectile : public TESObjectREFR {
public:
    BeamProjectile() throw();
    char projectileData[0x380 - 0x110];
};
class FlameProjectile : public TESObjectREFR {
public:
    char projectileData[0x280 - 0x110];
};
extern FlameProjectile* FlameProjectile_ctor(void* self) throw();  // FlameProjectile::FlameProjectile
class ConeProjectile : public TESObjectREFR {
public:
    ConeProjectile() throw();
    char projectileData[0x2b0 - 0x110];
};
class BarrierProjectile : public TESObjectREFR {
public:
    BarrierProjectile() throw();
    char projectileData[0x290 - 0x110];
};
class Hazard : public TESObjectREFR {
public:
    Hazard() throw();
    char hazardData[0x150 - 0x110];
};
namespace Workshop {
    void InitWorkshopItem(TESObjectREFR& arRefr) throw();
}

// src: PC_PDB_2019 0x1403f3570
BSPointerHandle<TESObjectREFR> TESObjectREFR::CreateReference(unsigned char aeType, bool abadd) {
    MemoryContext scope(100);
    BSPointerHandle<TESObjectREFR> result;
    TESObjectREFR* ref = 0;
    switch (aeType) {
    case 0x40: ref = new TESObjectREFR; break;
    case 0x41: {
        Actor* actor = new Actor(abadd);
        ref = actor;
        result = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(actor);
        break;
    }
    case 0x42: ref = new MissileProjectile; break;
    case 0x43: ref = new ArrowProjectile; break;
    case 0x44: ref = new GrenadeProjectile; break;
    case 0x45: ref = new BeamProjectile; break;
    case 0x46: {
        void* memory = TESObjectREFR::operator new(sizeof(FlameProjectile));
        ref = memory ? FlameProjectile_ctor(memory) : 0;
        break;
    }
    case 0x47: ref = new ConeProjectile; break;
    case 0x48: ref = new BarrierProjectile; break;
    case 0x49: ref = new Hazard; break;
    }
    if (!result.iBits)
        result = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(ref);
    Workshop::InitWorkshopItem(*ref);
    return result;
}
}   // namespace f4m_1403f3570

// @f4 0x1403f3780
// TESObjectREFR::GetRefSavedFormTypeForBaseObject   tesobjectrefr.cpp:4384
namespace f4m_1403f3790 {
// Category codes; they continue from '@' (none).
enum ProjectileSourceCategory
{
    kCategory_None = 0x40,
    kCategory_Actor = 0x41,
    kCategory_Missile = 0x42,
    kCategory_Arrow = 0x43,
    kCategory_Lobber = 0x44,
    kCategory_Beam = 0x45,
    kCategory_Flame = 0x46,
    kCategory_Cone = 0x47,
    kCategory_Barrier = 0x48,
    kCategory_Hazard = 0x49
};

// Form types (TESForm::formType at +0x1A).
enum
{
    kFormType_NPC = 0x2D,
    kFormType_PROJ = 0x33,
    kFormType_HAZD = 0x34
};

// BGSProjectile data flags: the projectile type lives in bits 16-22.
enum
{
    kProjectileType_Mask = 0x7F0000,
    kProjectileType_Missile = 0x10000,
    kProjectileType_Lobber = 0x20000,
    kProjectileType_Beam = 0x40000,
    kProjectileType_Flame = 0x80000,
    kProjectileType_Cone = 0x100000,
    kProjectileType_Barrier = 0x200000,
    kProjectileType_Arrow = 0x400000
};

// Only the fields this function reads.
class TESForm
{
public:
    void* vtable;          // 00
    void* sourceFiles;     // 08
    uint32_t formFlags;    // 10
    uint32_t formID;       // 14
    uint16_t inGameFormFlags; // 18
    uint8_t formType;      // 1A
};

// BGSProjectile data flags (+0xC0).
inline int GetProjectileFlags(const TESForm* form)
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(form) + 0xc0);
}

// src: reasoned name: maps an actor, hazard or projectile (by its BGSProjectile type bits) to a
// category code; anything else (or no form) gives kCategory_None.
int GetProjectileSourceCategory(const TESForm* form)
{
    int category = kCategory_None;
    if (form) {
        switch (form->formType) {
        case kFormType_NPC:
            category = kCategory_Actor;
            break;
        case kFormType_PROJ:
            switch (GetProjectileFlags(form) & kProjectileType_Mask) {
            case kProjectileType_Missile: category = kCategory_Missile; break;
            case kProjectileType_Lobber: category = kCategory_Lobber; break;
            case kProjectileType_Beam: category = kCategory_Beam; break;
            case kProjectileType_Flame: category = kCategory_Flame; break;
            case kProjectileType_Cone: category = kCategory_Cone; break;
            case kProjectileType_Barrier: category = kCategory_Barrier; break;
            case kProjectileType_Arrow: category = kCategory_Arrow; break;
            }
            break;
        case kFormType_HAZD:
            category = kCategory_Hazard;
            break;
        }
    }
    return category;
}
}   // namespace f4m_1403f3790

// @f4 0x1403f3850
// TESObjectREFR::GetDroppedRef   tesobjectrefr.cpp:4929
namespace f4m_1403f3860 {
struct FUN_1403f3860_Form
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

// Reasoned: flag bit 8 (0x10), always false for form types 0x20 and 0x22.
struct FUN_1403f3860_Object
{
    bool TESObjectREFR_GetDroppedRef() const;
    bool IsFlag() const { return flag ? true : false; }

    uint8_t             unk00[0x10];
    uint32_t            unkLow : 8;
    uint32_t            flag   : 1;
    uint32_t            unkHigh : 23;
    uint8_t             unk14[0xcc];
    FUN_1403f3860_Form* form; // 0xe0
};

bool FUN_1403f3860_Object::TESObjectREFR_GetDroppedRef() const
{
    uint8_t type = form->formType;
    if (type == 0x20 || type == 0x22)
        return false;
    return IsFlag();
}
}   // namespace f4m_1403f3860

// @f4 0x1403f3880
// TESObjectREFR::SetDroppedRef   tesobjectrefr.cpp:4947
namespace f4m_1403f3890 {
struct Object
{
    uint8_t unknown000[0x10];
    uint32_t flags;
    uint8_t unknown014[0xcc];
    struct Field* field;
};

struct Field
{
    uint8_t unknown000[0x1a];
    uint8_t value;
};

void TESObjectREFR_SetDroppedRef(Object* object, bool enable)
{
    uint8_t value = object->field->value;
    value -= 0x20;
    if ((value & 0xfd) == 0)
        return;
    if (enable)
        object->flags |= 0x100;
    else
        object->flags &= 0xfffffeff;
}
}   // namespace f4m_1403f3890

// @f4 0x1403f38c0
// TESObjectREFR::GetCenterOnCreation   tesobjectrefr.cpp:4959
namespace f4m_1403f38d0 {
// Reasoned: false for actors (form type 0x41), else bit 20 of the flags at 0x10.
struct FUN_1403f38d0_Form
{
    bool TESObjectREFR_GetCenterOnCreation();
    bool IsBit20() const { return bit20 ? true : false; }

    uint8_t  unk00[0x10];
    uint32_t unkLow : 20; // 0x10
    uint32_t bit20 : 1;
    uint32_t unkHigh : 11;
    uint8_t  unk14[6];
    uint8_t  formType;    // 0x1a
};

inline FUN_1403f38d0_Form* FUN_1403f38d0_AsActor(FUN_1403f38d0_Form* form)
{
    return form->formType == 0x41 ? form : NULL;
}

bool FUN_1403f38d0_Form::TESObjectREFR_GetCenterOnCreation()
{
    if (FUN_1403f38d0_AsActor(this))
        return false;
    return IsBit20();
}
}   // namespace f4m_1403f38d0

// @f4 0x1403f38f0
// TESObjectREFR::SetCenterOnCreation   tesobjectrefr.cpp:4975
namespace f4m_1403f3900 {
struct Form1403f3900 {
    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[6];
    uint8_t formType;
};

// Sets or clears flag 0x100000, except on forms of type 0x41.
void TESObjectREFR_SetCenterOnCreation(Form1403f3900* form, bool set)
{
    Form1403f3900* typed = form->formType == 0x41 ? form : nullptr;
    if (typed)
        return;
    if (set)
        form->flags |= 0x100000;
    else
        form->flags &= ~0x100000;
}
}   // namespace f4m_1403f3900

// @f4 0x1403f3940
// TESObjectREFR::SetCastShadows   tesobjectrefr.cpp:4717
namespace f4m_1403f3950 {
// An object shared through a reference count; the second virtual function destroys it.
class NiRefObject {
public:
    virtual void Unk00() throw();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            DeleteThis();
        }
    }

    volatile long refCount;

private:
    static bool IsZero(const long& count) throw() { return count == 0; }
};

// Holds one reference to a counted object; starts out null.
struct NiPointer {
    NiPointer() throw() : object(0) {}
    ~NiPointer() throw()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    NiRefObject* object;
};

// The two objects the extra data hands out together.
struct ObjectPair {
    NiPointer first;
    NiPointer second;
    uint64_t unk10;
};

struct TESForm {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct ExtraDataList;
bool ExtraDataList_GetLight(ExtraDataList* list, ObjectPair* pair) throw();
void BSShaderManager_ClearAllShaderPassStages() throw();

struct TESObjectREFR {
    void TESObjectREFR_SetCastShadows(bool set) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    TESForm* baseForm;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    ExtraDataList* extraList;
};

// For references whose base form has type 0x22: sets or clears flag 0x200; clearing it while the extra data
// still has its pair of objects also calls BSShaderManager_ClearAllShaderPassStages.
void TESObjectREFR::TESObjectREFR_SetCastShadows(bool set) throw()
{
    if (baseForm->formType == 0x22) {
        ObjectPair pair;
        if (ExtraDataList_GetLight(extraList, &pair) && !set) {
            BSShaderManager_ClearAllShaderPassStages();
        }
        if (set) {
            flags |= 0x200;
        } else {
            flags &= ~0x200;
        }
    }
}
}   // namespace f4m_1403f3950

// @f4 0x1403f3a00
// TESObjectREFR::SetNeverFades   tesobjectrefr.cpp:4753
namespace f4m_1403f3a10 {
uint64_t TESObjectREFR_SetNeverFades(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(value2 != 0x22)) {
        if (!(static_cast<uint8_t>(arg2) == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) | 0x10000);
            return value1;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) & 0xfffeffffu);
        return value1;
    }
    return value1;
}
}   // namespace f4m_1403f3a10

// @f4 0x1403f3a50
// TESObjectREFR::SetVolumetric   tesobjectrefr.cpp:4781
namespace f4m_1403f3a60 {
uint64_t TESObjectREFR_SetVolumetric(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(value2 != 0x22)) {
        if (!(static_cast<uint8_t>(arg2) == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) | 0x40000);
            return value1;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) & 0xfffbffffu);
        return value1;
    }
    return value1;
}
}   // namespace f4m_1403f3a60

// @f4 0x1403f3aa0
// TESObjectREFR::SetMotionBlur   tesobjectrefr.cpp:4810
namespace f4m_1403f3ab0 {
uint64_t TESObjectREFR_SetMotionBlur(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(value2 != 0x26)) {
        if (!(static_cast<uint8_t>(arg2) == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) | 0x200);
            return value1;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) & 0xfffffdffu);
        return value1;
    }
    return value1;
}
}   // namespace f4m_1403f3ab0

// @f4 0x1403f3af0
// TESObjectREFR::SetEditorDead   tesobjectrefr.cpp:4831
namespace f4m_1403f3b00 {
// A form: flags at +0x10, form type at +0x1A.
struct Form_1403f3b00
{
	void* m_vtable;              // 00
	void* m_08;                  // 08
	unsigned int m_flags;        // 10
	unsigned int m_14;           // 14
	unsigned short m_18;         // 18
	unsigned char m_formType;    // 1A

	void TESObjectREFR_SetEditorDead(bool a_set);
};

// For a form of type 0x41: sets or clears flag 0x200.
void Form_1403f3b00::TESObjectREFR_SetEditorDead(bool a_set)
{
	Form_1403f3b00* form = m_formType == 0x41 ? this : 0;
	if (form)
	{
		if (a_set)
			m_flags |= 0x200;
		else
			m_flags &= ~0x200u;
	}
}
}   // namespace f4m_1403f3b00

// @f4 0x1403f3b20
// TESObjectREFR::GetEditorUnconscious   tesobjectrefr.cpp:4846
namespace f4m_1403f3b30 {
struct Form
{
    void* vtable;
    void* unk08;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

// True when the form is of type 0x41 and has flag bit 13 set.
bool TESObjectREFR_GetEditorUnconscious(Form* form)
{
    Form* typed = form->formType == 0x41 ? form : 0;
    bool result = false;
    if (typed != 0)
        result = (form->flags >> 13) & 1;
    return result;
}
}   // namespace f4m_1403f3b30

// @f4 0x1403f3b40
// TESObjectREFR::SetEditorUnconscious   tesobjectrefr.cpp:4839
namespace f4m_1403f3b50 {
// Reasoned: sets or clears flag 0x2000 (0x10) on forms of type 0x41.
struct FUN_1403f3b50_Form
{
    void TESObjectREFR_SetEditorUnconscious(bool set);
    FUN_1403f3b50_Form* AsType41() { return formType == 0x41 ? this : NULL; }

    uint8_t  unk00[0x10];
    uint32_t flags;    // 0x10
    uint8_t  unk14[6];
    uint8_t  formType; // 0x1a
};

void FUN_1403f3b50_Form::TESObjectREFR_SetEditorUnconscious(bool set)
{
    if (AsType41())
    {
        if (set)
            flags |= 0x2000;
        else
            flags &= ~0x2000;
    }
}
}   // namespace f4m_1403f3b50

// @f4 0x1403f3b70
// TESObjectREFR::GetFullLODRef   tesobjectrefr.cpp:4857
namespace f4m_1403f3b80 {
uint8_t TESObjectREFR_GetFullLODRef(uint64_t arg1)
{
    uint8_t result;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value71 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(value71)) != 0x22)) {
        const uint32_t value161 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
        result = (static_cast<uint8_t>((value161 >> 2)) & 1);
    } else {
        const uint8_t value271 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1a);
        if (!((value271 == 0x41) ? arg1 : static_cast<uint64_t>(0) != 0)) {
            if (!(static_cast<uint8_t>(static_cast<uint32_t>(value71)) == 0x1f)) {
                const uint8_t value451 = *reinterpret_cast<const uint8_t*>(arg1 + 0x12);
                result = (static_cast<uint8_t>(static_cast<uint32_t>(value451)) & 1);
            } else {
                result = 0;
            }
        } else {
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_1403f3b80

// @f4 0x1403f3bb0
// TESObjectREFR::SetFullLODRef   tesobjectrefr.cpp:4872
namespace f4m_1403f3bc0 {
struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct ExtraLight {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x87];
    void* light;
};

class TESObjectREFR {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00a();
    virtual void Unk00b();
    virtual void Unk00c();
    virtual void Unk00d();
    virtual void Unk00e();
    virtual void Unk00f();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01a();
    virtual void Unk01b();
    virtual void Unk01c();
    virtual void Unk01d();
    virtual void Unk01e();
    virtual void Unk01f();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02a();
    virtual void Unk02b();
    virtual void Unk02c();
    virtual void Unk02d();
    virtual void Unk02e();
    virtual void Unk02f();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03a();
    virtual void Unk03b();
    virtual void Unk03c();
    virtual void Unk03d();
    virtual void Unk03e();
    virtual void Unk03f();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04a();
    virtual void Unk04b();
    virtual void Unk04c();
    virtual void Unk04d();
    virtual void Unk04e();
    virtual void Unk04f();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05a();
    virtual void Unk05b();
    virtual void Unk05c();
    virtual void Unk05d();
    virtual void Unk05e();
    virtual void Unk05f();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06a();
    virtual void Unk06b();
    virtual void Unk06c();
    virtual void Unk06d();
    virtual void Unk06e();
    virtual void Unk06f();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07a();
    virtual void Unk07b();
    virtual void Unk07c();
    virtual void Unk07d();
    virtual void Unk07e();
    virtual void Unk07f();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08a();
    virtual void Unk08b();
    virtual void Unk08c();
    virtual void Unk08d();
    virtual void Unk08e();
    virtual void Unk08f();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09a();
    virtual void Unk09b();
    virtual void Unk09c();
    virtual void Unk09d();
    virtual void Unk09e();
    virtual void Unk09f();
    virtual void Unk0a0();
    virtual void Unk0a1();
    virtual void Unk0a2();
    virtual void Unk0a3();
    virtual void Unk0a4();
    virtual void Unk0a5();
    virtual void Unk0a6();
    virtual void Unk0a7();
    virtual void Unk0a8();
    virtual void Unk0a9();
    virtual void Unk0aa();
    virtual void Unk0ab();
    virtual void Unk0ac();
    virtual void Unk0ad();
    virtual void Unk0ae();
    virtual void Unk0af();
    virtual void Unk0b0();
    virtual void Unk0b1();
    virtual void Unk0b2();
    virtual void Unk0b3();
    virtual void Unk0b4();
    virtual void Unk0b5();
    virtual void Unk0b6();
    virtual void Unk0b7();
    virtual void Unk0b8();
    virtual void Unk0b9();
    virtual void Unk0ba();
    virtual void Unk0bb();
    virtual void Unk0bc();
    virtual void Unk0bd();
    virtual ExtraLight* GetLightData();

    uint8_t unk08[8];
    uint32_t flags;
    uint8_t unk14[6];
    uint8_t formType;
    uint8_t unk1b[0x9d];
    ExtraLight* lightData;
    uint8_t unkc0[0x20];
    TESForm* baseForm;
};

void TESObjectREFR_SetRefPersists(TESObjectREFR* ref, bool update);

// Turns the reference's light on or off.
void TESObjectREFR_SetFullLODRef(TESObjectREFR* ref, bool enable) {
    TESObjectREFR* actor = ref->formType == 0x41 ? ref : 0;
    if (actor) {
        return;
    }
    ExtraLight* light = ref->lightData;
    if (!light) {
        light = ref->GetLightData();
        if (!light) {
            return;
        }
    }
    if ((light->flags & 1) || !light->light) {
        return;
    }
    uint8_t type = ref->baseForm->formType;
    if (type == 0x1f) {
        return;
    }
    if (type == 0x22) {
        if (enable) {
            ref->flags |= 4;
            TESObjectREFR_SetRefPersists(ref, true);
        } else {
            ref->flags &= ~4u;
        }
    } else {
        if (enable) {
            ref->flags |= 0x10000;
            TESObjectREFR_SetRefPersists(ref, true);
        } else {
            ref->flags &= ~0x10000u;
        }
    }
}
}   // namespace f4m_1403f3bc0

// @f4 0x1403f4080
// TESObjectREFR::IsCurrentRecipient   tesobjectrefr.cpp:16446
namespace f4m_1403f4090 {
typedef uint64_t (*MemberCallback1403f4090_c)();
class DispatchInterface1403f4090_39 {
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
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t TESObjectREFR_IsCurrentRecipient(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult121 = (*reinterpret_cast<const MemberCallback1403f4090_c*>(value61 + 0x188))();
    if (!(static_cast<uint8_t>(callResult121) != 0)) {
        const uint64_t value221 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
        if (!(value221 == 0)) {
            const uint8_t value341 = *reinterpret_cast<const uint8_t*>(value221 + 0x1a);
            if (!(((static_cast<uint32_t>(value341) + 0xffffffdcu) & 0xfffffffdu) != 0)) {
                const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value221);
                return reinterpret_cast<DispatchInterface1403f4090_39*>(value221)->Invoke((static_cast<uint32_t>(value341) + 0xffffffdcu));
            } else {
                return callResult121;
            }
        } else {
            return callResult121;
        }
    } else {
        return callResult121;
    }
}
}   // namespace f4m_1403f4090

// @f4 0x1403f40d0
// TESObjectREFR::IsProceduralWater   tesobjectrefr.cpp:5508
namespace f4m_1403f40e0 {
class Object;
struct Type1_e0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual unsigned char V49();
	char pad08[0xd8];
	Type1_e0* pe0;
};

struct Type1_e0
{
	char pad00[0x140];
	unsigned short u140;
};



unsigned char TESObjectREFR_IsProceduralWater(Object* apThis)
{
	unsigned char r0 = apThis->V49();
	if ((unsigned char)r0)
	{
	return (unsigned char)((apThis->pe0->u140 >> 2) & 1);
	}
	return 0;
}
}   // namespace f4m_1403f40e0

// @f4 0x1403f4110
// TESObjectREFR::IsLODWater   tesobjectrefr.cpp:5521
namespace f4m_1403f4120 {
class Object;
struct Type1_e0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual unsigned char V49();
	char pad08[0xd8];
	Type1_e0* pe0;
};

struct Type1_e0
{
	char pad00[0x140];
	unsigned short u140;
};



unsigned char TESObjectREFR_IsLODWater(Object* apThis)
{
	unsigned char r0 = apThis->V49();
	if ((unsigned char)r0)
	{
	return (unsigned char)((apThis->pe0->u140 >> 3) & 1);
	}
	return 0;
}
}   // namespace f4m_1403f4120

// @f4 0x1403f4150
// TESObjectREFR::IsDecalRef   tesobjectrefr.cpp:16096
namespace f4m_1403f4160 {
class TESForm
{
public:
	uint8_t unk00[0x1A];
	uint8_t formType;  // 1A
};

class BGSTextureSet : public TESForm
{
};

class BGSProjectile : public TESForm
{
public:
	uint8_t unk1B[0x130 - 0x1B];
	void* decalData;  // 130
};

template <class T, uint8_t TYPE>
inline const T* FormCast(const TESForm* a_form)
{
	return (a_form && a_form->formType == TYPE) ? static_cast<const T*>(a_form) : 0;
}

class TESObjectREFR
{
public:
	bool IsDecalRef() const;

	uint8_t unk00[0xE0];
	TESForm* baseObject;  // E0
};

// src: PC_PDB_2019 0x1403f4160
bool TESObjectREFR::IsDecalRef() const
{
	const void* decal = FormCast<BGSTextureSet, 9>(baseObject);
	if (!decal) {
		const BGSProjectile* projectile = FormCast<BGSProjectile, 0x33>(baseObject);
		decal = projectile ? projectile->decalData : 0;
	}
	return decal != 0;
}
}   // namespace f4m_1403f4160

// @f4 0x1403f4190
// TESObjectREFR::GetDecalTextureSet   tesobjectrefr.cpp:16104
namespace f4m_1403f41a0 {
struct Target
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
    uint8_t unknown01b[0x115];
    void* unknown130;
};

struct Object
{
    uint8_t unknown000[0xe0];
    Target* unknown0e0;
};

void* TESObjectREFR_GetDecalTextureSet(Object* object)
{
    if (object->unknown0e0 != NULL && object->unknown0e0->unknown01a == 9)
        return object->unknown0e0;
    if (object->unknown0e0 != NULL && object->unknown0e0->unknown01a == 0x33)
        return object->unknown0e0->unknown130;
    return NULL;
}
}   // namespace f4m_1403f41a0

// @f4 0x1403f4a00
// TESObjectREFR::GetOnLocalMap   tesobjectrefr.cpp:15302
namespace f4m_1403f4a10 {
class Target_1403f4a10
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
    virtual bool Check();
};

class Ref_1403f4a10
{
public:
    bool TESObjectREFR_GetOnLocalMap();

    char pad[0x10];
    uint32_t flags;             // 0x10
    char pad14[0xe0 - 0x14];
    Target_1403f4a10* target;   // 0xe0
};

bool Ref_1403f4a10::TESObjectREFR_GetOnLocalMap()
{
    if ((uint8_t)(~(flags >> 9) & 1)) {
        if (target->Check())
            return true;
    }
    return false;
}
}   // namespace f4m_1403f4a10

// @f4 0x1403f4a40
// TESObjectREFR::SetOnLocalMap   tesobjectrefr.cpp:15310
namespace f4m_1403f4a50 {
// Shows or hides the reference on the local map, through TESForm's version, for activators, statics, static
// collections and trees only.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESForms.h (ENUM_FORM_ID values)
enum ENUM_FORM_ID
{
    kACTI = 0x1B,
    kSTAT = 0x24,
    kSCOL = 0x25,
    kTREE = 0x28
};

// src: RTTI (TESForm), members after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(formType); }   // src: CommonLibF4 TESForms.h
    void TESForm_SetOnLocalMap(bool value);   // TESForm::SetOnLocalMap (src: CommonLibF4 TESForms.h, TESForm slot 26)

    void* sourceFiles;          // 08 (TESFileContainer)
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1A (ENUM_FORM_ID)
};

class TESBoundObject : public TESForm
{
};

// src: RTTI (TESObjectREFR; TESForm first), objectReference after CommonLibF4 TESObjectREFRs.h (OBJ_REFR at +C0)
class TESObjectREFR : public TESForm
{
public:
    void SetOnLocalMap(bool value);   // src: CommonLibF4 TESForms.h (TESForm slot 26; vtable from the f4decomp symbol map)

    unsigned char unknown020[0xC0];
    TESBoundObject* objectReference;   // 0E0
};

void TESObjectREFR::SetOnLocalMap(bool value)
{
    switch (objectReference->GetFormType())
    {
    case kACTI:
    case kSTAT:
    case kSCOL:
    case kTREE:
        TESForm_SetOnLocalMap(value);
        break;
    }
}
}   // namespace f4m_1403f4a50

// @f4 0x1403f4aa0
// TESObjectREFR::SetInaccessible   tesobjectrefr.cpp:15334
namespace f4m_1403f4ab0 {
// src: reasoned
struct Form_1403f4ab0
{
    uint8_t unk00[0x1A];
    uint8_t formType; // 0x1A
};

// src: reasoned
struct Object_1403f4ab0
{
    void TESObjectREFR_SetInaccessible(bool set);

    uint8_t         unk000[0x10];
    uint32_t        flags; // 0x10
    uint8_t         unk014[0xCC];
    Form_1403f4ab0* form;  // 0xE0
};

// For form type 0x20, sets or clears flag 0x100.
void Object_1403f4ab0::TESObjectREFR_SetInaccessible(bool set)
{
    if (form->formType == 0x20)
    {
        if (set)
            flags |= 0x100;
        else
            flags &= ~0x100;
    }
}
}   // namespace f4m_1403f4ab0

// @f4 0x1403f4b00
// TESObjectREFR::SetIsHiddenDoor   tesobjectrefr.cpp:15359
namespace f4m_1403f4b10 {
uint64_t TESObjectREFR_SetIsHiddenDoor(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(value2 != 0x20)) {
        if (!(static_cast<uint8_t>(arg2) == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) | 0x40);
            return value1;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) & 0xffffffbfu);
        return value1;
    }
    return value1;
}
}   // namespace f4m_1403f4b10

// @f4 0x1403f4ba0
// TESObjectREFR::GetCanHaveOwner   tesobjectrefr.cpp:20590
namespace f4m_1403f4bb0 {
// src: PC_PDB_2019 0x1403f4bb0 (declaration types; members are read and written at byte offsets)

class TESForm1403f4bb0 {
public:
    enum FormType {
        kTXST = 0x09,    // texture set (decal)
        kDOOR = 0x20,
        kTREE = 0x28,
    };

    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A

    FormType GetFormType() const { return static_cast<FormType>(formType); }
};

class TESBoundObject1403f4bb0 : public TESForm1403f4bb0 {
};

class TESObjectDOOR : public TESBoundObject1403f4bb0 {
public:
    bool IsRandomDoor();
};

class TESObjectREFR {
public:
    bool GetCanHaveOwner() const;

    uint8_t unk000[0xe0];
    TESBoundObject1403f4bb0* objectReference;  // E0: base object

    TESBoundObject1403f4bb0* GetObjectReference() const { return objectReference; }
};

bool TESObjectREFR::GetCanHaveOwner() const
{
    bool result = true;
    TESBoundObject1403f4bb0* base = GetObjectReference();
    switch (base->GetFormType()) {
    case TESForm1403f4bb0::kTXST:
    case TESForm1403f4bb0::kTREE:
        result = false;
        break;
    case TESForm1403f4bb0::kDOOR:
        result = !static_cast<TESObjectDOOR*>(base)->IsRandomDoor();
        break;
    }
    return result;
}
}   // namespace f4m_1403f4bb0

// @f4 0x1403f4c20
// TESObjectREFR::GetBypassHavokSettleOnLoad   tesobjectrefr.cpp:5004
namespace f4m_1403f4c30 {
struct Object_1403f4c30
{
    uint32_t TESObjectREFR_GetBypassHavokSettleOnLoad() const;

    uint8_t unk00[0x10];
    uint32_t unkBits : 29; // 0x10
    uint32_t flag : 1;    // bit 29
};

// Returns flag bit 29.
uint32_t Object_1403f4c30::TESObjectREFR_GetBypassHavokSettleOnLoad() const
{
    return flag;
}
}   // namespace f4m_1403f4c30

// @f4 0x1403f4c30
// TESObjectREFR::SetBypassHavokSettleOnLoad   tesobjectrefr.cpp:5013
namespace f4m_1403f4c40 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask20000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x20000000;
    } else {
        fields[4] &= ~0x20000000;
    }
}
}   // namespace f4m_1403f4c40

// @f4 0x1403f4c50
// TESObjectREFR::MustBeVisibleDistant   tesobjectrefr.cpp:5021
namespace f4m_1403f4c60 {
struct FUN_1403f4c60_Form
{
    bool IsFlag() const { return flag ? true : false; }
    uint8_t  unk00[0x10];
    uint32_t unkLow : 15;
    uint32_t flag   : 1;
    uint32_t unkHigh : 16;
};

// Reasoned: whether the base form (0xe0) has flag bit 15 (0x10).
struct FUN_1403f4c60_Ref
{
    bool TESObjectREFR_MustBeVisibleDistant() const;

    uint8_t             unk00[0xe0];
    FUN_1403f4c60_Form* form; // 0xe0
};

bool FUN_1403f4c60_Ref::TESObjectREFR_MustBeVisibleDistant() const
{
    bool result = false;
    if (form)
    {
        if (form->IsFlag())
            result = true;
    }
    return result;
}
}   // namespace f4m_1403f4c60

// @f4 0x1403f4c80
// TESObjectREFR::GetVisibleDistant   tesobjectrefr.cpp:5034
namespace f4m_1403f4c90 {
struct Object;
struct Type1_e0;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xcc];
	Type1_e0* pe0;
};

struct Type1_e0
{
	char pad00[0x10];
	unsigned int u10;
};



unsigned char TESObjectREFR_GetVisibleDistant(Object* apThis)
{
	if ((apThis->u10 & 0x8000))
	{
	return 1;
	}
	Type1_e0* v0 = apThis->pe0;
	if (v0)
	{
	unsigned int v1 = v0->u10 >> 0xf;
	if (((unsigned char)(v1) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1403f4c90

// @f4 0x1403f4cb0
// TESObjectREFR::SetVisibleDistant   tesobjectrefr.cpp:5049
namespace f4m_1403f4cc0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask8000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x8000;
    } else {
        fields[4] &= ~0x8000;
    }
}
}   // namespace f4m_1403f4cc0

// @f4 0x1403f4cd0
// TESObjectREFR::GetMinUseDoor   tesobjectrefr.cpp:5056
namespace f4m_1403f4ce0 {
struct Object;
struct Type1_e0;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xcc];
	Type1_e0* pe0;
};

struct Type1_e0
{
	char pad00[0x1a];
	unsigned char u1a;
	char pad1b[0x115];
	unsigned char u130;
};



unsigned char TESObjectREFR_GetMinUseDoor(Object* apThis)
{
	Type1_e0* v0 = apThis->pe0;
	if (v0->u1a == 0x20)
	{
	unsigned int v1 = apThis->u10 >> 2;
	if (((unsigned char)(v1) & 1) || (v0->u130 & 8))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1403f4ce0

// @f4 0x1403f4d10
// TESObjectREFR::SetHasTemp3D   tesobjectrefr.cpp:5076
namespace f4m_1403f4d20 {
extern "C" void TESObjectREFR_SetHasTemp3D(void* rcx, uint8_t r8)
{
    uint32_t* target = (uint32_t*)((uint8_t*)rcx + 0x10);

    if (r8 != 0)
    {
        *target |= 0x80000;
    }
    else
    {
        *target &= 0xfff7ffff;
    }
}
}   // namespace f4m_1403f4d20

// @f4 0x1403f4db0
// TESObjectREFR::GetTemporarilyPersistent   tesobjectrefr.cpp:5593
namespace f4m_1403f4dc0 {
struct Object {
    uint8_t pad0[0x10];
    uint32_t flags1;
    uint32_t unk14;
    int8_t flags2;
};

static inline bool TestBit32(uint32_t val)
{
    return 1 & (val >> 10);
}

static inline bool TestBit8(uint64_t val)
{
    return (val >> 6) & 1;
}

bool TESObjectREFR_GetTemporarilyPersistent(const Object* __restrict obj)
{
    auto t1 = obj->flags2;
    return TestBit32((&obj->flags1)[0]) && !TestBit8((t1));
}
}   // namespace f4m_1403f4dc0

// @f4 0x1403f4ed0
// TESObjectREFR::MustRefPersist   tesobjectrefr.cpp:5087
namespace f4m_1403f4ee0 {
class BGSLocation;
class DoorTeleportData;
struct TESObjectCELL;
struct TESForm {
  virtual ~TESForm();
  virtual void VFunc1();
  virtual void VFunc2();
  virtual void VFunc3();
  virtual void VFunc4();
  virtual void VFunc5();
  virtual void VFunc6();
  virtual void VFunc7();
  virtual void VFunc8();
  virtual void VFunc9();
  virtual void VFunc10();
  virtual void VFunc11();
  virtual void VFunc12();
  virtual void VFunc13();
  virtual void VFunc14();
  virtual void VFunc15();
  virtual void VFunc16();
  virtual void VFunc17();
  virtual void VFunc18();
  virtual void VFunc19();
  virtual void VFunc20();
  virtual void VFunc21();
  virtual void VFunc22();
  virtual void VFunc23();
  virtual void VFunc24();
  virtual void VFunc25();
  virtual void VFunc26();
  virtual void VFunc27();
  virtual void VFunc28();
  virtual void VFunc29();
  virtual void VFunc30();
  virtual void VFunc31();
  virtual void VFunc32();
  virtual void VFunc33();
  virtual void VFunc34();
  virtual void VFunc35();
  virtual void VFunc36();
  virtual void VFunc37();
  virtual void VFunc38();
  virtual void VFunc39();
  virtual void VFunc40();
  virtual void VFunc41();
  virtual void VFunc42();
  virtual void VFunc43();
  virtual void VFunc44();
  virtual void VFunc45();
  virtual void VFunc46();
  virtual void VFunc47();
  virtual void VFunc48();
  virtual bool IsPersistentVirtual();
  virtual void VFunc50();
  virtual void VFunc51();
  virtual void VFunc52();
  virtual void VFunc53();
  virtual void VFunc54();
  virtual void VFunc55();
  virtual void VFunc56();
  virtual void VFunc57();
  virtual void VFunc58();
  virtual void VFunc59();
  virtual void VFunc60();
  virtual void VFunc61();
  virtual void VFunc62();
  virtual void VFunc63();
  virtual void VFunc64();
  virtual void VFunc65();
  virtual void VFunc66();
  virtual void VFunc67();
  virtual void VFunc68();
  virtual void VFunc69();
  virtual void VFunc70();
  virtual void VFunc71();
  virtual void VFunc72();
  virtual void VFunc73();
  virtual void VFunc74();
  virtual void VFunc75();
  virtual void VFunc76();
  virtual void VFunc77();
  virtual void VFunc78();
  virtual void VFunc79();
  virtual void VFunc80();
  virtual void VFunc81();
  virtual void VFunc82();
  virtual void VFunc83();
  virtual void VFunc84();
  virtual bool VFunc85();
  void* sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  unsigned char formTypePad;
  unsigned int formReserved;
};
struct BGSDefaultObjectManager {
  char reserved[0xd8];
  TESForm* defaultA;
  TESForm* defaultB;
};
struct ExtraDataList {
  BGSLocation* GetLocation() const;
};
struct TESObjectREFR : TESForm {
  bool MustRefPersist(bool abCheckUserList);
  bool IsPersistent() const { return (formFlags >> 8) & 1; }
  DoorTeleportData* GetTeleport() const;
  void* reservedBases[19];
  TESObjectCELL* pParentCell;
  void* dataHeader[4];
  TESForm* baseForm;
  void* dataTail[1];
  void* pLoadedData;
  void* pInventoryList;
  ExtraDataList* spExtraList;
};

BGSDefaultObjectManager* BSTSingletonImplicit_QInstance_2();
bool TESObjectDOOR_IsRandomDoor(const TESForm*);
extern TESForm* DAT_1459d70a8;
extern BGSLocation* DAT_1459d7120;

// src: PC_PDB_2019 0x1403f4ee0
bool TESObjectREFR::MustRefPersist(bool abCheckUserList) {
  TESForm* base = baseForm;
  if (base) {
    switch (base->formID) {
      default: {
        unsigned int type = base->formType;
        switch (type) {
          case 0x24:
            if (base == BSTSingletonImplicit_QInstance_2()->defaultA || base == BSTSingletonImplicit_QInstance_2()->defaultB) return true;
            break;
          case 0x20:
            if (TESObjectDOOR_IsRandomDoor(base)) return true;
            if (GetTeleport()) return true;
            break;
          case 0x1b:
            if (base->IsPersistentVirtual()) return true;
            break;
          case 9:
            return true;
        }
        break;
      }
      case 4:
      case 5:
      case 6:
      case 0x10:
      case 0x12:
      case 0x15:
      case 0x1f:
      case 0x34:
      case 0x3b:
        return true;
    }
    if (spExtraList->GetLocation()) {
      BGSLocation* persistLoc = DAT_1459d7120;
      if (spExtraList->GetLocation() == persistLoc) return true;
    }
  }
  if (VFunc85()) return true;
  if (DAT_1459d70a8 == baseForm) return true;
  if (baseForm && baseForm->formType == 0x24 && IsPersistent()) return true;
  return false;
}
}   // namespace f4m_1403f4ee0

// @f4 0x1403f5050
// TESObjectREFR::RemoveParentsFromPersistentChildren   tesobjectrefr.cpp:16522
namespace f4m_1403f5060 {
struct TESObjectREFR;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;
struct Object13;

struct TESObjectREFR
{
    uint8_t pad0[0x14];
    unsigned int m14; // +0x14
    uint8_t pad18[0xe8];
    void* m100; // +0x100
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
    uint8_t pad14[0xec];
    void* m100; // +0x100
};

struct Object4
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object5
{
    uint8_t pad0[0x4];
    float m4; // +0x4
};

struct Object6
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    unsigned int m30; // +0x30
};

struct Object7
{
    void* m0; // +0x0
};

struct Object8
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object9
{
    virtual void vf0();
    virtual void* vf1();
    unsigned int m8; // +0x8
};

struct Object10
{
    unsigned int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object11
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
    uint8_t pad14[0xec];
    void* m100; // +0x100
};

struct Object12
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object13
{
    virtual void vf0();
    virtual void* vf1();
    unsigned int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* BSPointerHandleManagerInterface_GetSmartPointer_2(void*, void*);
Object6* ExtraDataList_GetOrCreateMissingIDExtra(void*);
Object5* ExtraDataList_GetActivateData(void*, void*);
void* ExtraDataList_RemoveActivateParent(void*, void*);
void* ExtraDataList_GetActivateRefChildren(void*);
void* BSTArray_Add(void*, int, float);
void* TESObjectREFR_GetEnableStateChildList(void*);

void TESObjectREFR_RemoveParentsFromPersistentChildren(TESObjectREFR* apThis)
{
    Object3* tmp;
    Object11* tmp2;
    void* result;
    Object2* value20;
    Object2* cur;
    void* value3;
    void* result2;
    void* value12;
    void* value10;
    void* value11;
    Object4* value5;
    Object5* result3;
    Object6* result4;
    void* result5;
    void* result6;
    void* value19;
    Object9* sub2;
    void* value16;
    long result7;
    void* result8;
    void* result9;
    Object10* value34;
    Object10* cur2;
    void* result10;
    void* value27;
    void* value25;
    Object6* result11;
    void* value33;
    Object13* sub3;
    void* value30;
    long result12;
    void* result13;
    result = ExtraDataList_GetActivateRefChildren(apThis->m100);
    value20 = (Object2*)result;
    if (result != 0)
    {
        cur = (Object2*)result;
        Object7* sub;
        Object8* value13;
        do
        {
            if (!(cur->m8 != 0 || cur->m0 != 0))
            {
                goto L_d8;
            }
            value3 = cur->m0;
            tmp = 0;
            result2 = BSPointerHandleManagerInterface_GetSmartPointer(value3, &tmp);
            value12 = cur;
            value13 = (Object8*)tmp;
            if (tmp != 0)
            {
                value10 = cur;
                value11 = tmp;
                if ((((uint8_t)(tmp->m10 >> 10) & 1)) != 0)
                {
                    value5 = (Object4*)tmp;
                    result3 = (Object5*)(ExtraDataList_GetActivateData(tmp->m100, apThis));
                    if (result3 != 0)
                    {
                        result4 = (Object6*)ExtraDataList_GetOrCreateMissingIDExtra(value5->m100);
                        result5 = BSTArray_Add(&result4->m18, apThis->m14, result3->m4);
                    }
                    result6 = ExtraDataList_RemoveActivateParent(value5->m100, apThis);
                    value10 = result3;
                    value11 = value5;
                }
                value12 = value10;
                value13 = (Object8*)value11;
            }
            sub = (Object7*)((uint8_t*)cur + 8);
            value19 = sub->m0;
            if (value13 != 0)
            {
                sub2 = (Object9*)&value13->m20;
                value16 = sub->m0;
                result7 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
                if (((result7 - 1) & 0x3ff) == 0)
                {
                    result8 = sub2->vf1();
                }
                value19 = value16;
            }
            cur = (Object2*)value19;
        } while (cur != 0);
        value20 = cur;
    }
    L_d8: ;
    result9 = TESObjectREFR_GetEnableStateChildList(apThis);
    value34 = (Object10*)result9;
    if (result9 != 0)
    {
        cur2 = (Object10*)result9;
        Object12* value28;
        do
        {
            if (!(cur2->m8 != 0 || cur2->m0 != 0))
            {
                goto L_154;
            }
            tmp2 = 0;
            result10 = BSPointerHandleManagerInterface_GetSmartPointer_2(cur2, &tmp2);
            value28 = (Object12*)tmp2;
            if (tmp2 != 0)
            {
                value27 = tmp2;
                if ((((uint8_t)(tmp2->m10 >> 10) & 1)) != 0)
                {
                    value25 = tmp2;
                    result11 = (Object6*)ExtraDataList_GetOrCreateMissingIDExtra(tmp2->m100);
                    result11->m30 = apThis->m14;
                    value27 = value25;
                }
                value28 = (Object12*)value27;
            }
            value33 = cur2->m8;
            if (value28 != 0)
            {
                sub3 = (Object13*)&value28->m20;
                value30 = cur2->m8;
                result12 = _InterlockedExchangeAdd((long*)&sub3->m8, -1);
                if (((result12 - 1) & 0x3ff) == 0)
                {
                    result13 = sub3->vf1();
                }
                value33 = value30;
            }
            cur2 = (Object10*)value33;
        } while (cur2 != 0);
        value34 = cur2;
    }
    L_154: ;
}
}   // namespace f4m_1403f5060

// @f4 0x1403f5240
// TESObjectREFR::IsSelectableRef   tesobjectrefr.cpp:5279
namespace f4m_1403f5250 {
struct Form_1403f5250
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

struct Reference_1403f5250
{
    uint8_t         unk00[0x10];
    uint32_t        flags; // 0x10, bits 5 and 14
    uint8_t         unk14[0xcc];
    Form_1403f5250* base;  // 0xe0
};

// True for a live reference when a target is given, or when its base is not of type 0x28/0x29.
bool TESObjectREFR_IsSelectableRef(const Reference_1403f5250* ref, void* target)
{
    if (ref)
    {
        uint32_t f = ref->flags;
        if (!((uint8_t)(f >> 5) & 1) && !((uint8_t)(f >> 14) & 1))
        {
            if (target)
            {
                return true;
            }
            bool result = true;
            uint32_t type = ref->base->formType;
            switch (type)
            {
            case 0x28:
            case 0x29:
                result = false;
                break;
            }
            return result;
        }
    }
    return false;
}
}   // namespace f4m_1403f5250

// @f4 0x1403f52e0
// TESObjectREFR::IsRefInWorldspace   tesobjectrefr.cpp:5308
namespace f4m_1403f52f0 {
struct NativeObject_1403f52f0
{
    uint64_t unk00;         
    uint64_t unk08;         
    uint32_t flags;         
};

void* TESObjectREFR_GetWorldSpace(NativeObject_1403f52f0* source, void* target);

bool TESObjectREFR_IsRefInWorldspace(NativeObject_1403f52f0* source, void* target)
{
    bool result = false;
    if (source != nullptr)
    {
        uint32_t flags = source->flags;
        if (((uint8_t)(flags >> 5) & 1) == 0 && ((uint8_t)(flags >> 14) & 1) == 0 && target != nullptr)
        {
            void* assigned = TESObjectREFR_GetWorldSpace(source, target);
            if (assigned == target)
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_1403f52f0

// @f4 0x1403f5350
// TESObjectREFR::IsRefInExterior   tesobjectrefr.cpp:5325
namespace f4m_1403f5360 {
// addr: 0x1403f5360
// src: reasoned

struct Data1403f5360
{
    char unk00[0x40];
    uint8_t flags;   // 40
    char unk41[0xc8 - 0x41];
    void* node;      // c8
};

class Reference1403f5360
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual Data1403f5360* GetData();   // slot 190

    char unk08[0x10 - 0x08];
    uint32_t flags;          // 10
    char unk14[0xb8 - 0x14];
    Data1403f5360* data;     // b8
};

bool TESObjectREFR_IsRefInExterior(Reference1403f5360* reference)
{
    if (!reference || static_cast<bool>((reference->flags >> 5) & 1) || static_cast<bool>((reference->flags >> 14) & 1))
        return false;

    void* node = 0;
    Data1403f5360* loaded = reference->data;
    if (!loaded)
        loaded = reference->GetData();
    if (loaded && !(loaded->flags & 1))
        node = loaded->node;

    return node ? true : false;
}
}   // namespace f4m_1403f5360

// @f4 0x1403f53c0
// TESObjectREFR::CanBeActivateParent   tesobjectrefr.cpp:5343
namespace f4m_1403f53d0 {
struct FormData_1403f53d0 {
    uint8_t unk00[0x1a];         
    uint8_t type;                
};

struct Form_1403f53d0 {
    uint8_t unk00[0x10];         
    uint32_t flags;              
    uint32_t unk14;              
    uint8_t unk18[0xc8];         
    FormData_1403f53d0* data;    
};

struct Other_1403f53d0 {
    uint8_t unk00[0x14];         
    uint32_t unk14;              
    uint8_t unk18[0xe8];         
    void* unk100;                
};

void* ExtraDataList_GetActivateData(void* obj, Form_1403f53d0* form);
void ExtraDataList_AddActivateParent(void* obj, Form_1403f53d0* form);
bool TESObjectREFR_CheckActivateParentLoop(Other_1403f53d0* other);
void ExtraDataList_RemoveActivateParent(void* obj, Form_1403f53d0* form);

bool TESObjectREFR_CanBeActivateParent(Form_1403f53d0* form, Other_1403f53d0* other)
{
    if (!form)
        return false;

    uint32_t flags = form->flags;
    if (((uint8_t)(flags >> 5) & 1) || ((uint8_t)(flags >> 14) & 1))
        return false;

    uint32_t type = form->data->type;
    if (type == 0x28 || type == 0x29)
        return false;

    bool result = false;
    if (other) {
        if (form->unk14 != other->unk14) {
            if (!ExtraDataList_GetActivateData(other->unk100, form)) {
                ExtraDataList_AddActivateParent(other->unk100, form);
                if (TESObjectREFR_CheckActivateParentLoop(other))
                    result = true;
                ExtraDataList_RemoveActivateParent(other->unk100, form);
            } else {
                result = true;
            }
        }
    } else {
        result = true;
    }
    return result;
}
}   // namespace f4m_1403f53d0

// @f4 0x1403f54b0
// TESObjectREFR::CanBeEnableParent   tesobjectrefr.cpp:5389
namespace f4m_1403f54c0 {
struct BGSRefAlias;

struct TESForm {
    virtual ~TESForm();
    uint8_t formHeader[0x08];
    uint32_t formFlags;
    uint8_t formMid[0x06];
    uint8_t formType;
    uint8_t formTail[0x05];

    bool IsDeleted() const {
        return ((formFlags >> 5) & 1) != 0;
    }

    bool IsDisabled() const {
        return ((formFlags >> 14) & 1) != 0;
    }
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCountAndHandle;

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&refCountAndHandle, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    uint32_t GetRefCount() const {
        return static_cast<uint32_t>(refCountAndHandle) & 0x3FFu;
    }
};

struct TESObjectREFR : public TESForm, public BSHandleRefObject {
    uint8_t refData[0xE0 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
    TESForm* baseObject;
};

struct ObjectRefHandle;
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" void BSPointerHandleManagerInterface_CreateHandle(ObjectRefHandle* outHandle, TESObjectREFR* ref);
extern "C" ObjectRefHandle* TESObjectREFR_GetEnableStateParent(BGSRefAlias* alias, ObjectRefHandle* outHandle);
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_2(const ObjectRefHandle* handle, TESObjectREFR** outRef);
extern "C" void TESObjectREFR_SetEnableStateParent(BGSRefAlias* alias, const ObjectRefHandle* handle, bool flag);
extern "C" bool TESObjectREFR_CheckEnableParentLoop(BGSRefAlias* alias);

struct ObjectRefHandle {
    uint32_t value;

    ObjectRefHandle() {}

    __forceinline explicit ObjectRefHandle(TESObjectREFR* ref) {
        if (ref && ref->GetRefCount() == 0) {
            value = BSUntypedPointerHandle_hNull;
        } else {
            BSPointerHandleManagerInterface_CreateHandle(this, ref);
        }
    }
};

template <class T>
class NiPointer {
public:
    T* ptr;

    explicit NiPointer(T* adoptedPtr = nullptr) : ptr(adoptedPtr) {}

    ~NiPointer() {
        if (ptr) {
            ptr->DecRefCount();
        }
    }

    T* Get() const {
        return ptr;
    }
};

// CheckRefMatchesAlias  // src: reasoned
bool TESObjectREFR_CanBeEnableParent(TESObjectREFR* ref, BGSRefAlias* alias) {
    ObjectRefHandle refHandle;
    refHandle = ObjectRefHandle(ref);

    if (!ref) {
        return false;
    }
    if (ref->IsDeleted()) {
        return false;
    }
    if (ref->IsDisabled()) {
        return false;
    }
    uint32_t baseType = ref->baseObject->formType;
    if (baseType == 0x28 || baseType == 0x29) {
        return false;
    }

    bool matched = false;
    if (alias) {
        ObjectRefHandle prevHandleBuf;
        ObjectRefHandle* prevHandle = TESObjectREFR_GetEnableStateParent(alias, &prevHandleBuf);
        TESObjectREFR* prevRaw = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_2(prevHandle, &prevRaw);

        ObjectRefHandle tempHandle = refHandle;
        TESObjectREFR_SetEnableStateParent(alias, &tempHandle, false);
        if (TESObjectREFR_CheckEnableParentLoop(alias)) {
            matched = true;
        }

        NiPointer<TESObjectREFR> prevRef(prevRaw);
        ObjectRefHandle restoreHandle(prevRef.Get());
        TESObjectREFR_SetEnableStateParent(alias, &restoreHandle, false);
    }

    return matched;
}
}   // namespace f4m_1403f54c0

// @f4 0x1403f5700
// TESObjectREFR::IsInventoriedRef   tesobjectrefr.cpp:5259
namespace f4m_1403f5710 {
class TESBoundObject;

void* TESForm_GetFormComponent(TESBoundObject* object, uint32_t type);

class TESObjectREFR
{
public:
    static bool IsInventoriedRef(TESObjectREFR* ref, int64_t context);

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsTemporaryFlag() const { return (formFlags >> 14) & 1; }

    char pad00[0x10];
    uint32_t formFlags;  // 10
    char pad14[0xE0 - 0x14];
    TESBoundObject* baseObject;  // E0
};

// src: PC_PDB_2019 0x1403f5710
bool TESObjectREFR::IsInventoriedRef(TESObjectREFR* ref, int64_t context)
{
    bool result = false;
    if (ref && !ref->IsDeleted() && !ref->IsTemporaryFlag() && ref->baseObject) {
        if (TESForm_GetFormComponent(ref->baseObject, 0x544E4343)) {
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1403f5710

// @f4 0x1403f5800
// TESObjectREFR::IsWaterRef   tesobjectrefr.cpp:5534
namespace f4m_1403f5810 {
struct TESBoundObject
{
    void** vtable;
    void* unk08;
    unsigned int formFlags, formID;
    unsigned short unk18;
    unsigned char cFormType;
};

struct OBJ_REFR
{
    void* unk00;
    float angleX, angleY, angleZ;
    float positionX, positionY, positionZ;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
{
public:
    void** vtable;
    void* unk08;
    unsigned int iFormFlags;
    unsigned int formID;
    uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0;
    void* pParentCell;
    OBJ_REFR data;

    static bool IsWaterRef(TESObjectREFR* apRef, __int64);
};

// src: PC_PDB_2019 0x1403f5810
bool TESObjectREFR::IsWaterRef(TESObjectREFR* apRef, __int64)
{
    if (apRef != nullptr)
    {
        unsigned int iFormFlags = apRef->iFormFlags;
        unsigned char hasFormFlag20 = (unsigned char)((unsigned int)iFormFlags >> 5) & 1;
        if (hasFormFlag20 == 0)
        {
            unsigned char hasFormFlag4000 = (unsigned char)((unsigned int)iFormFlags >> 14) & 1;
            if (hasFormFlag4000 == 0)
            {
                TESBoundObject* pObjectReference = apRef->data.pObjectReference;
                int formType = pObjectReference->cFormType;
                if (formType != 40 && formType != 41)
                {
                    pObjectReference = apRef->data.pObjectReference;
                    if (pObjectReference != nullptr)
                    {
                        if (pObjectReference->cFormType == 27 &&
                            reinterpret_cast<void* (*)(TESBoundObject*)>(pObjectReference->vtable[75])(
                                pObjectReference) != nullptr)
                            return true;
                    }
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_1403f5810

// @f4 0x1403f5900
// TESObjectREFR::CheckAnimsNeedTransformUpdates   tesobjectrefr.cpp:5692
namespace f4m_1403f5910 {
struct FlagObject_1403f5910 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint32_t flags;              
};

struct SourceObject_1403f5910 {
    uint8_t unk00[0x48];         
    uint64_t unk48;              
};

extern uint8_t BSXFlags_TagS;

bool IAnimationGraphManagerHolder_HasAnimationGraphManager(void* state);
FlagObject_1403f5910* NiObjectNET_GetOrCreateExtraData(void* target, void* data, bool* changed);
FlagObject_1403f5910* BSXFlags_Find(void* target);
void BSVisit_TraverseScenegraphAVObjects(void* target, bool** changed);

void TESObjectREFR_CheckAnimsNeedTransformUpdates(SourceObject_1403f5910* source, void* target)
{
    bool changed;

    if (IAnimationGraphManagerHolder_HasAnimationGraphManager(&source->unk48))
    {
        NiObjectNET_GetOrCreateExtraData(target, &BSXFlags_TagS, &changed)->flags |= 0x100;
        return;
    }

    FlagObject_1403f5910* object = BSXFlags_Find(target);
    if (!object)
        return;

    uint32_t flags = object->flags;
    if ((uint8_t)(flags >> 6) & 1)
    {
        flags |= (1 << 8);
        object->flags = flags;
        return;
    }

    if (!(flags & 1))
        return;

    changed = false;
    bool* changedPtr = &changed;
    BSVisit_TraverseScenegraphAVObjects(target, &changedPtr);
    if (changed)
        object->flags |= 0x100;
}
}   // namespace f4m_1403f5910

// @f4 0x1403f5be0
// TESObjectREFR::HavokActivateCallback   tesobjectrefr.cpp:5831
namespace f4m_1403f5bf0 {
struct ParentCell;
struct ReferenceTarget;
struct CellAttachments;

// Reference-count block embedded in a reference; the low ten bits hold the count.
struct ReferenceHandle
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long referenceState;

    void IncrementReference() { _InterlockedIncrement(&referenceState); }
    void DecrementReference()
    {
        if (((_InterlockedExchangeAdd(&referenceState, -1) - 1) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct ObjectReference
{
    virtual void ReferenceVirtual000();
    virtual void ReferenceVirtual001();
    virtual void ReferenceVirtual002();
    virtual void ReferenceVirtual003();
    virtual void ReferenceVirtual004();
    virtual void ReferenceVirtual005();
    virtual void ReferenceVirtual006();
    virtual void ReferenceVirtual007();
    virtual void ReferenceVirtual008();
    virtual void ReferenceVirtual009();
    virtual void ReferenceVirtual010();
    virtual void ReferenceVirtual011();
    virtual void ReferenceVirtual012();
    virtual void ReferenceVirtual013();
    virtual void ReferenceVirtual014();
    virtual void ReferenceVirtual015();
    virtual void ReferenceVirtual016();
    virtual void ReferenceVirtual017();
    virtual void ReferenceVirtual018();
    virtual void ReferenceVirtual019();
    virtual void ReferenceVirtual020();
    virtual void ReferenceVirtual021();
    virtual void ReferenceVirtual022();
    virtual void ReferenceVirtual023();
    virtual void ReferenceVirtual024();
    virtual void ReferenceVirtual025();
    virtual void ReferenceVirtual026();
    virtual void ReferenceVirtual027();
    virtual void ReferenceVirtual028();
    virtual void ReferenceVirtual029();
    virtual void ReferenceVirtual030();
    virtual void ReferenceVirtual031();
    virtual void ReferenceVirtual032();
    virtual void ReferenceVirtual033();
    virtual void ReferenceVirtual034();
    virtual void ReferenceVirtual035();
    virtual void ReferenceVirtual036();
    virtual void ReferenceVirtual037();
    virtual void ReferenceVirtual038();
    virtual void ReferenceVirtual039();
    virtual void ReferenceVirtual040();
    virtual void ReferenceVirtual041();
    virtual void ReferenceVirtual042();
    virtual void ReferenceVirtual043();
    virtual void ReferenceVirtual044();
    virtual void ReferenceVirtual045();
    virtual void ReferenceVirtual046();
    virtual void ReferenceVirtual047();
    virtual void ReferenceVirtual048();
    virtual void ReferenceVirtual049();
    virtual void ReferenceVirtual050();
    virtual void ReferenceVirtual051();
    virtual void ReferenceVirtual052();
    virtual void ReferenceVirtual053();
    virtual void ReferenceVirtual054();
    virtual void ReferenceVirtual055();
    virtual void ReferenceVirtual056();
    virtual void ReferenceVirtual057();
    virtual void ReferenceVirtual058();
    virtual void ReferenceVirtual059();
    virtual void ReferenceVirtual060();
    virtual void ReferenceVirtual061();
    virtual void ReferenceVirtual062();
    virtual void ReferenceVirtual063();
    virtual void ReferenceVirtual064();
    virtual void ReferenceVirtual065();
    virtual void ReferenceVirtual066();
    virtual void ReferenceVirtual067();
    virtual void ReferenceVirtual068();
    virtual void ReferenceVirtual069();
    virtual void ReferenceVirtual070();
    virtual void ReferenceVirtual071();
    virtual void ReferenceVirtual072();
    virtual void ReferenceVirtual073();
    virtual void ReferenceVirtual074();
    virtual void ReferenceVirtual075();
    virtual void ReferenceVirtual076();
    virtual void ReferenceVirtual077();
    virtual void ReferenceVirtual078();
    virtual void ReferenceVirtual079();
    virtual void ReferenceVirtual080();
    virtual void ReferenceVirtual081();
    virtual void ReferenceVirtual082();
    virtual void ReferenceVirtual083();
    virtual void ReferenceVirtual084();
    virtual void ReferenceVirtual085();
    virtual void ReferenceVirtual086();
    virtual void ReferenceVirtual087();
    virtual void ReferenceVirtual088();
    virtual void ReferenceVirtual089();
    virtual void ReferenceVirtual090();
    virtual void ReferenceVirtual091();
    virtual void ReferenceVirtual092();
    virtual void ReferenceVirtual093();
    virtual void ReferenceVirtual094();
    virtual void ReferenceVirtual095();
    virtual void ReferenceVirtual096();
    virtual void ReferenceVirtual097();
    virtual void ReferenceVirtual098();
    virtual void ReferenceVirtual099();
    virtual void ReferenceVirtual100();
    virtual void ReferenceVirtual101();
    virtual void ReferenceVirtual102();
    virtual void ReferenceVirtual103();
    virtual void ReferenceVirtual104();
    virtual void ReferenceVirtual105();
    virtual void ReferenceVirtual106();
    virtual void ReferenceVirtual107();
    virtual void ReferenceVirtual108();
    virtual void ReferenceVirtual109();
    virtual void ReferenceVirtual110();
    virtual void ReferenceVirtual111();
    virtual void ReferenceVirtual112();
    virtual void ReferenceVirtual113();
    virtual void ReferenceVirtual114();
    virtual void ReferenceVirtual115();
    virtual void ReferenceVirtual116();
    virtual void ReferenceVirtual117();
    virtual void ReferenceVirtual118();
    virtual void ReferenceVirtual119();
    virtual void ReferenceVirtual120();
    virtual void ReferenceVirtual121();
    virtual void ReferenceVirtual122();
    virtual void ReferenceVirtual123();
    virtual void ReferenceVirtual124();
    virtual void ReferenceVirtual125();
    virtual void ReferenceVirtual126();
    virtual void ReferenceVirtual127();
    virtual void ReferenceVirtual128();
    virtual void ReferenceVirtual129();
    virtual void ReferenceVirtual130();
    virtual void ReferenceVirtual131();
    virtual void ReferenceVirtual132();
    virtual void ReferenceVirtual133();
    virtual void ReferenceVirtual134();
    virtual void ReferenceVirtual135();
    virtual void ReferenceVirtual136();
    virtual void ReferenceVirtual137();
    virtual void ReferenceVirtual138();
    virtual void ReferenceVirtual139();
    virtual ReferenceTarget* GetTarget();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    ReferenceHandle handle;
    uint64_t reserved30[17];
    ParentCell* parentCell;
};

// Object that is told about the reference's target.
struct AttachedController
{
    virtual void ControllerVirtual000();
    virtual void ControllerVirtual001();
    virtual void ControllerVirtual002();
    virtual void ControllerVirtual003();
    virtual void ControllerVirtual004();
    virtual void ControllerVirtual005();
    virtual void ControllerVirtual006();
    virtual void ControllerVirtual007();
    virtual void ControllerVirtual008();
    virtual void ControllerVirtual009();
    virtual void ControllerVirtual010();
    virtual void ControllerVirtual011();
    virtual void ControllerVirtual012();
    virtual void ControllerVirtual013();
    virtual void ControllerVirtual014();
    virtual void ControllerVirtual015();
    virtual void ControllerVirtual016();
    virtual void ControllerVirtual017();
    virtual void ControllerVirtual018();
    virtual void ControllerVirtual019();
    virtual void ControllerVirtual020();
    virtual void ControllerVirtual021();
    virtual void ControllerVirtual022();
    virtual void ControllerVirtual023();
    virtual void ControllerVirtual024();
    virtual void ControllerVirtual025();
    virtual void ControllerVirtual026();
    virtual void ControllerVirtual027();
    virtual void ControllerVirtual028();
    virtual void ControllerVirtual029();
    virtual void ControllerVirtual030();
    virtual void ControllerVirtual031();
    virtual void ControllerVirtual032();
    virtual void ControllerVirtual033();
    virtual void ControllerVirtual034();
    virtual void ControllerVirtual035();
    virtual void ControllerVirtual036();
    virtual void ControllerVirtual037();
    virtual void ControllerVirtual038();
    virtual void ControllerVirtual039();
    virtual void ControllerVirtual040();
    virtual void ControllerVirtual041();
    virtual void ControllerVirtual042();
    virtual void ControllerVirtual043();
    virtual void ControllerVirtual044();
    virtual void ControllerVirtual045();
    virtual void ControllerVirtual046();
    virtual void ControllerVirtual047();
    virtual void ControllerVirtual048();
    virtual void ControllerVirtual049();
    virtual void ControllerVirtual050();
    virtual void ControllerVirtual051();
    virtual void ControllerVirtual052();
    virtual void ControllerVirtual053();
    virtual void ControllerVirtual054();
    virtual void ControllerVirtual055();
    virtual void ControllerVirtual056();
    virtual void ControllerVirtual057();
    virtual void SetTarget(ReferenceTarget* target, bool immediately);
};

struct CellAttachments
{
    uint8_t reserved000[0x128];
    AttachedController** controllers;
    uint16_t capacity;
    uint16_t count;
};

ObjectReference* TESObjectREFR_FindReferenceFor3D(const uint32_t* handle);
CellAttachments* TESObjectCELL_Get3D(ParentCell* cell);

// Looks up the reference behind handle; for a reference that is not an actor and lies in a cell, hands its target to
// the cell's fifth attached controller.
void TESObjectREFR_HavokActivateCallback(const uint32_t* handle)
{
    ObjectReference* reference = TESObjectREFR_FindReferenceFor3D(handle);
    if (reference)
    {
        reference->handle.IncrementReference();
        ObjectReference* actor = reference->formType == 0x41 ? reference : 0;
        if (!actor && reference->parentCell)
        {
            ReferenceTarget* target = reference->GetTarget();
            CellAttachments* attachments = TESObjectCELL_Get3D(reference->parentCell);
            AttachedController* controller = 0;
            if (attachments && 4 < attachments->count)
            {
                controller = attachments->controllers[4];
            }
            if (target && controller)
            {
                controller->SetTarget(target, true);
            }
        }
        reference->handle.DecrementReference();
    }
}
}   // namespace f4m_1403f5bf0

// @f4 0x1403f5cb0
// TESObjectREFR::HavokDeactivateCallback   tesobjectrefr.cpp:5847
namespace f4m_1403f5cc0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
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
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void* vf140();
    uint8_t pad8[0x12];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x5];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
    uint8_t pad2c[0x8c];
    void* mb8; // +0xb8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void* TESObjectCELL_AttachReference3D(void*, Object*, int, int);
unsigned char TESObjectREFR_IsHavokStillActive(void*);
Object* TESObjectREFR_FindReferenceFor3D();

void TESObjectREFR_HavokDeactivateCallback()
{
    Object* result = (Object*)TESObjectREFR_FindReferenceFor3D();
    if (result != 0)
    {
        _InterlockedIncrement((long*)&result->m28);
        if ((result->m1a == 0x41 ? result : 0) == 0 && result->mb8 != (result->m1a == 0x41 ? result : 0))
        {
            void* result2 = result->vf140();
            unsigned char result3 = TESObjectREFR_IsHavokStillActive(result2);
            if (result3 == 0)
            {
                TESObjectCELL_AttachReference3D(result->mb8, result, 0, 0);
            }
        }
        Object2* sub = (Object2*)&result->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
            return;
        }
    }
}
}   // namespace f4m_1403f5cc0

// @f4 0x1403f5ef0
// TESObjectREFR::GetShieldObject   tesobjectrefr.cpp:16045
namespace f4m_1403f5f00 {
uint32_t TESObjectREFR_GetShieldObject(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    if (!(value1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
        if (!(value2 != 0x2d)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x1b8);
            if (!(value3 == 0)) {
                const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x1c0);
                return value4;
            }
            return (static_cast<uint32_t>(value1) | 0xffffffffu);
        }
        return (static_cast<uint32_t>(value1) | 0xffffffffu);
    }
    return (static_cast<uint32_t>(value1) | 0xffffffffu);
}
}   // namespace f4m_1403f5f00

// @f4 0x1403f5f20
// TESObjectREFR::GetPipboyObject   tesobjectrefr.cpp:16060
namespace f4m_1403f5f30 {
uint32_t TESObjectREFR_GetPipboyObject(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    if (!(value1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
        if (!(value2 != 0x2d)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x1b8);
            if (!(value3 == 0)) {
                const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x200);
                return value4;
            }
            return (static_cast<uint32_t>(value1) | 0xffffffffu);
        }
        return (static_cast<uint32_t>(value1) | 0xffffffffu);
    }
    return (static_cast<uint32_t>(value1) | 0xffffffffu);
}
}   // namespace f4m_1403f5f30

// @f4 0x1403f62e0
// TESObjectREFR::AddMasterParticleAddonNodes   tesobjectrefr.cpp:13549
namespace f4m_1403f62f0 {
class NiNode;
struct NiRTTI { const char* name; const NiRTTI* base; };
extern NiRTTI BSValueNode_ms_RTTI;
class NiAVObject;
struct SceneMethods {
    void* objectMethods[2];
    const NiRTTI* (*GetRTTI)(NiAVObject*);
    void* castObject;
    NiNode* (*AsNode)(NiAVObject*);
    void* sceneMethods[40];
    void (*SetAppCulled)(NiAVObject*,bool);
};
class NiAVObject { public: SceneMethods* methods; unsigned char sceneData[0x100]; unsigned flags; };
class NiNode : public NiAVObject { public:
    unsigned char nodeData[0x18]; NiAVObject** children;
    unsigned short capacity,count; unsigned char state[12];
};
class BSValueNode : public NiNode { public: unsigned char valueFlags; unsigned value; };
class BGSAddonNode { public:
    unsigned char formData[0xb8]; void* sound; unsigned short index; unsigned char flags;
    void AddMasterParticleSystemToManager(BSValueNode*);
};
class TESDataHandler { public: BGSAddonNode* GetAddonNode(unsigned); };
extern TESDataHandler* DAT_1458cf080;
struct ParticleVisitor {};
void BSVisit_TraverseScenegraphAVObjects_2(BSValueNode*,const ParticleVisitor&);
class TESObjectREFR { public: static bool AddMasterParticleAddonNodes(NiNode*,bool); };

// src: PC_PDB_2019 0x1403f62f0
bool TESObjectREFR::AddMasterParticleAddonNodes(NiNode* apNode,bool abUsePosAdjust)
{
    bool added=false;
    if (apNode) {
        for (const NiRTTI* type=apNode->methods->GetRTTI(apNode);type;type=type->base) {
            if (type!=&BSValueNode_ms_RTTI) continue;
            BSValueNode* node=static_cast<BSValueNode*>(apNode);
            BGSAddonNode* addon=DAT_1458cf080->GetAddonNode(node->value);
            if (addon && (addon->flags&1)) {
                if (abUsePosAdjust) node->valueFlags|=2;
                else node->valueFlags&=~2;
                addon->AddMasterParticleSystemToManager(node);
                node->methods->SetAppCulled(node,false);
                if (addon->sound) {
                    BSVisit_TraverseScenegraphAVObjects_2(node,ParticleVisitor());
                }
                added=true;
            }
            break;
        }
        if (!(apNode->flags&1)) {
            for (unsigned i=0;i<apNode->count;++i) {
                NiAVObject* child=apNode->children[i];
                if (child) {
                    NiNode* branch=child->methods->AsNode(child);
                    if (branch) added|=AddMasterParticleAddonNodes(branch,abUsePosAdjust);
                }
            }
        }
    }
    return added;
}
}   // namespace f4m_1403f62f0

// @f4 0x1403f6430
// TESObjectREFR::RemoveMasterParticleAddonNodes   tesobjectrefr.cpp:13619
namespace f4m_1403f6440 {
struct RTTIType_1403f6440
{
    void* pad00;
    RTTIType_1403f6440* parent;         // 0x08
};

struct Record_1403f6440
{
    char pad00[0xc2];
    uint8_t flags;                      // 0xc2
};

class Node_1403f6440;

class Child_1403f6440
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual Node_1403f6440* AsNode();                       // 0x20
};

class Node_1403f6440
{
public:
    virtual void v00();
    virtual void v01();
    virtual RTTIType_1403f6440* GetRTTI();                  // 0x10
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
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
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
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
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void SetFlag(bool flag);                        // 0x168

    char pad08[0x128 - 8];
    Child_1403f6440** children;         // 0x128
    char pad130[2];
    uint16_t childCount;                // 0x132
    char pad134[0x144 - 0x134];
    uint32_t formId;                    // 0x144
};

extern RTTIType_1403f6440 BSValueNode_ms_RTTI;
extern void* DAT_1458cf080;

Record_1403f6440* TESDataHandler_GetAddonNode(void* table, uint32_t id);

bool TESObjectREFR_RemoveMasterParticleAddonNodes(Node_1403f6440* node)
{
    if (!node)
        return false;
    bool result = false;
    for (RTTIType_1403f6440* type = node->GetRTTI(); type; type = type->parent)
    {
        if (type == &BSValueNode_ms_RTTI)
        {
            Record_1403f6440* record = TESDataHandler_GetAddonNode(DAT_1458cf080, node->formId);
            if (record && (record->flags & 1))
            {
                node->SetFlag(true);
                result = true;
            }
            break;
        }
    }
    for (uint32_t i = 0; i < node->childCount; ++i)
    {
        Child_1403f6440* child = node->children[i];
        if (child)
        {
            Node_1403f6440* sub = child->AsNode();
            if (sub)
                result |= TESObjectREFR_RemoveMasterParticleAddonNodes(sub);
        }
    }
    return result;
}
}   // namespace f4m_1403f6440

// @f4 0x1403f6630
// TESObjectREFR::DetachAddonNodes   tesobjectrefr.cpp:13757
namespace f4m_1403f6640 {
extern uint64_t BSValueNode_ms_RTTI;

struct ListNode {
  uint64_t unknown0;
  ListNode *next;
};

typedef void* (__fastcall *VFuncT)(void*);
typedef void (__fastcall *VFuncIT)(void*, int);

void TESObjectREFR_DetachAddonNodes(int64_t *a1)
{
  ListNode *p;
  int64_t *child;

  if (a1 == 0) return;
  for (uint32_t i = 0; i < (uint32_t)*(uint16_t*)((uint8_t*)a1 + 0x132); i++) {
     int64_t **arr = *(int64_t***)((uint8_t*)a1 + 0x128);
     int64_t *node = arr[i];
     if (node != 0) {
        child = (int64_t*)(*(VFuncT**)node)[4](node);
        if (child != 0) {
           for (p = (ListNode*)(*(VFuncT**)child)[2](child); p != 0; p = p->next) {
              if (p == (ListNode*)&BSValueNode_ms_RTTI) {
                 (*(VFuncIT**)a1)[0x3f](a1, (int)i);
                 i--;
                 goto next_iteration;
              }
           }
           TESObjectREFR_DetachAddonNodes(child);
        }
     }
  next_iteration:
     ;
  }
}
}   // namespace f4m_1403f6640

// @f4 0x1403f6870
// TESObjectREFR::HasAddonFlags   tesobjectrefr.cpp:13824
namespace f4m_1403f6880 {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSXFlags_Find();

unsigned char TESObjectREFR_HasAddonFlags()
{
	Result0* r0 = BSXFlags_Find();
	Result0* v0 = r0;
	if (v0)
	{
	unsigned int v1 = v0->u18 >> 4;
	if (((unsigned char)(v1) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1403f6880

// @f4 0x1403f68a0
// TESObjectREFR::RandomizeAddons   tesobjectrefr.cpp:13833
namespace f4m_1403f68b0 {
// Gives every time controller of a scene object, and of all objects below it, the phase the caller chose.
// Names from the PDB (src: PDB 1.10.155): RandomizeAddons, the controller list and its fields, the node's children
// array and its accessors, IsNode; the class names also from RTTI. The Ni types are private stand-ins until include/
// has them, with offset names for the ranges this function does not touch.

class NiNode;
class NiRTTI;

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (NiTObjectArray over NiTArray: member names and accessors)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

    T*       m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// src: RTTI; slots from PDB 1.10.155
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

// src: RTTI; members from PDB 1.10.155
class NiTimeController : public NiObject
{
public:
    uint8_t                     unknown010[0x8];
    float                       m_fPhase;   // 18
    uint8_t                     unknown01C[0x24];
    NiPointer<NiTimeController> m_spNext;   // 40
};

// src: RTTI; members from PDB 1.10.155
class NiObjectNET : public NiObject
{
public:
    uint8_t                     unknown010[0x8];
    NiPointer<NiTimeController> m_spControllers;   // 18
    uint8_t                     unknown020[0x8];
};

// src: RTTI
class NiAVObject : public NiObjectNET
{
public:
    uint8_t unknown028[0xF8];
};

// src: RTTI; members from PDB 1.10.155
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 120
};

// src: RTTI; function name from PDB 1.10.155
class TESObjectREFR
{
public:
    static void RandomizeAddons(NiAVObject* object, float phase);
};

void TESObjectREFR::RandomizeAddons(NiAVObject* object, float phase)
{
    if (!object)
        return;

    for (NiTimeController* controller = object->m_spControllers; controller; controller = controller->m_spNext)
        controller->m_fPhase = phase;

    NiNode* node = object->IsNode();
    if (node)
    {
        for (unsigned int i = 0; i < node->m_kChildren.GetSize(); ++i)
            RandomizeAddons(node->m_kChildren.GetAt(i), phase);
    }
}
}   // namespace f4m_1403f68b0

// @f4 0x1403f6b20
// TESObjectREFR::GetOriginalOpenByDefaultState   tesobjectrefr.cpp:2477
namespace f4m_1403f6b30 {
extern "C" void* pSaveLoadGame;
extern "C" bool BGSSaveLoadGame_GetChange(void* a, void* b, uint32_t c);
extern "C" bool ExtraDataList_GetAction(void* self, uint32_t flags);

struct Cls_1403f6b30 {
    uint8_t unk00[0x100];
    void* ptr100;
};

extern "C" bool TESObjectREFR_GetOriginalOpenByDefaultState(Cls_1403f6b30* self)
{
    bool ok = BGSSaveLoadGame_GetChange(pSaveLoadGame, self, 0x400000);
    if (ok) {
        return !ExtraDataList_GetAction(self->ptr100, 8);
    }
    return ExtraDataList_GetAction(self->ptr100, 8);
}
}   // namespace f4m_1403f6b30

// @f4 0x1403f7030
// TESObjectREFR::AddKeyword   tesobjectrefr.cpp:9501
namespace f4m_1403f7040 {
class BGSKeyword;
class TBO_InstanceData;

class ExtraDataList {
public:
    void AddKeywordOverride(const BGSKeyword& arKeyword, bool abAdd);
    void RemoveKeywordOverride(const BGSKeyword& arKeyword);
    bool GetKeywordOverride(const BGSKeyword& arKeyword, bool& arbAdded) const;
    // Inline in the game; the helper's name is assumed.
    bool HasRemovableKeywordOverride(const BGSKeyword& arKeyword) const {
        bool bAdded = false;
        return GetKeywordOverride(arKeyword, bAdded) && !bAdded;
    }
};

// TESForm and the bases of TESObjectREFR before IKeywordFormBase (0x50 bytes, primary vtable).
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void AddChange(unsigned int auiChangeFlags);   // 0x68

    char pad08[0x48];
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;   // 0x08
};

class TESObjectREFR : public TESForm, public IKeywordFormBase {
public:
    void AddKeyword(const BGSKeyword* apKeyword);
    void PostKeywordsModified();

    char pad58[0xa8];
    ExtraDataList* spExtraList;   // 0x100
};

// src: PC_PDB_2019 0x1403f7040
void TESObjectREFR::AddKeyword(const BGSKeyword* apKeyword)
{
    if (!apKeyword)
        return;
    if (!HasKeyword(apKeyword, 0)) {
        spExtraList->AddKeywordOverride(*apKeyword, true);
        AddChange(0x80000000);
        return PostKeywordsModified();
    }
    if (spExtraList->HasRemovableKeywordOverride(*apKeyword)) {
        spExtraList->RemoveKeywordOverride(*apKeyword);
        PostKeywordsModified();
    }
}
}   // namespace f4m_1403f7040

// @f4 0x1403f70d0
// TESObjectREFR::RemoveKeyword   tesobjectrefr.cpp:9532
namespace f4m_1403f70e0 {
// addr: 0x1403f70e0
// src: reasoned (keyword override toggle on a reference)

struct Keyword_1403f70e0;
struct ExtraList_1403f70e0;

struct KeywordSource_1403f70e0 {
    virtual void v00();
    virtual bool HasKeyword(const Keyword_1403f70e0* kw, void* extra);
};

struct Ref_1403f70e0 {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void MarkChanged(uint32_t flags);

    uint8_t pad08[0x48];
    KeywordSource_1403f70e0 src50;
    uint8_t pad58[0xa8];
    ExtraList_1403f70e0* extra100;
};

void ExtraDataList_AddKeywordOverride(ExtraList_1403f70e0* list, const Keyword_1403f70e0& kw, bool flag);
bool ExtraDataList_GetKeywordOverride(ExtraList_1403f70e0* list, const Keyword_1403f70e0& kw, bool& out);
void ExtraDataList_RemoveKeywordOverride(ExtraList_1403f70e0* list, const Keyword_1403f70e0& kw);
void TESObjectREFR_PostKeywordsModified(Ref_1403f70e0* ref);

void TESObjectREFR_RemoveKeyword(Ref_1403f70e0* self, const Keyword_1403f70e0* kw)
{
    if (kw) {
        if (self->src50.HasKeyword(kw, 0)) {
            ExtraDataList_AddKeywordOverride(self->extra100, *kw, false);
            self->MarkChanged(0x80000000);
        } else {
            bool v = false;
            if (!ExtraDataList_GetKeywordOverride(self->extra100, *kw, v) || !v)
                return;
            ExtraDataList_RemoveKeywordOverride(self->extra100, *kw);
        }
        TESObjectREFR_PostKeywordsModified(self);
    }
}
}   // namespace f4m_1403f70e0

// @f4 0x1403f7190
// TESObjectREFR::PostKeywordsModified   tesobjectrefr.cpp:9578
namespace f4m_1403f71a0 {
class Actor;
class TESFurniture;
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 0 };

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BaseExtraList
{
public:
    bool RemoveExtra(unsigned char aucType) throw();
    void* pHead;
    void* pTail;
    void* pFlags;
};

class ExtraDataList
{
public:
    bool RemoveExtra(unsigned char aucType)
    {
        BSAutoWriteLock lock(ExtraRWLock);
        return BaseList.RemoveExtra(aucType);
    }
    void CreateFurnitureEntryData(const IKeywordFormBase& arKeywords, IO_TASK_PRIORITY aePriority);

    uint64_t uiRefCount;
    BaseExtraList BaseList;
    BSReadWriteLock ExtraRWLock;
};

class RefBases20 { public: virtual ~RefBases20(); char pad[0x28]; };

class TESObjectREFR : public TESForm, public RefBases20, public IKeywordFormBase
{
public:
    void PostKeywordsModified();
    bool IsFurniture() const;
    char pad58[0xa8];
    ExtraDataList* spExtraList;
    char pad108[8];
};

class Actor : public TESObjectREFR
{
public:
    bool QFlag1() const { return (uiFlags >> 1) & 1; }
    char pad110[0x32c];
    uint32_t uiFlags;
};

class FurnitureBases { public: virtual ~FurnitureBases(); char pad[0xd0]; };
class TESFurniture : public FurnitureBases, public IKeywordFormBase {};

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
    TESFurniture* GetDefaultFrameFurniture();
}

// src: PC_PDB_2019 0x1403f71a0
// After a keyword change: drop the reference's furniture entry data when it is furniture, a flagged actor or an actor
// in power armor, rebuild it from the power armor frame's keywords or its own, then mark the form changed.
void TESObjectREFR::PostKeywordsModified()
{
    Actor* pActor = (cFormType == 0x41) ? static_cast<Actor*>(this) : 0;
    bool bPowerArmor = pActor && PowerArmor::QActorInPowerArmor(*pActor);
    if (IsFurniture() || (pActor && (pActor->QFlag1() || bPowerArmor)))
    {
        spExtraList->RemoveExtra(0xd4);
        const IKeywordFormBase* pKeywords = bPowerArmor ? static_cast<const IKeywordFormBase*>(PowerArmor::GetDefaultFrameFurniture()) : static_cast<const IKeywordFormBase*>(this);
        if (pKeywords)
            spExtraList->CreateFurnitureEntryData(*pKeywords, IO_TASK_PRIORITY_DEFAULT);
    }
    AddChange((int)0x80000000);
}
}   // namespace f4m_1403f71a0

// @f4 0x1403f7270
// TESObjectREFR::SetAttractionActive   tesobjectrefr.cpp:9599
namespace f4m_1403f7280 {
struct FUN_1403f7280_Part;
void ExtraDataList_RemoveIgnoredAttractionKeyword(FUN_1403f7280_Part* part, void* value);
void ExtraDataList_AddIgnoredAttractionKeyword(FUN_1403f7280_Part* part, void* value);

// Reasoned: one of two operations on the part at 0x100, chosen by the flag.
struct FUN_1403f7280_Owner
{
    void TESObjectREFR_SetAttractionActive(void* value, bool flag);

    uint8_t             unk000[0x100];
    FUN_1403f7280_Part* part; // 0x100
};

void FUN_1403f7280_Owner::TESObjectREFR_SetAttractionActive(void* value, bool flag)
{
    if (flag)
        ExtraDataList_RemoveIgnoredAttractionKeyword(part, value);
    else
        ExtraDataList_AddIgnoredAttractionKeyword(part, value);
}
}   // namespace f4m_1403f7280

// @f4 0x1403f7390
// TESObjectREFR::IsDragonLandMarker   tesobjectrefr.cpp:9658
namespace f4m_1403f73a0 {
uint64_t BSTSingletonImplicit_QInstance_2();

bool TESObjectREFR_IsDragonLandMarker(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance_2();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0xd8);
    return value1 == value3;
}
}   // namespace f4m_1403f73a0

// @f4 0x1403f73c0
// TESObjectREFR::IsDragonCrashMarker   tesobjectrefr.cpp:9664
namespace f4m_1403f73d0 {
uint64_t BSTSingletonImplicit_QInstance_2();

bool TESObjectREFR_IsDragonCrashMarker(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance_2();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0xe0);
    return value1 == value3;
}
}   // namespace f4m_1403f73d0

// @f4 0x1403f7490
// TESObjectREFR::GetInteraction   tesobjectrefr.cpp:16311
namespace f4m_1403f74a0 {
uint64_t ExtraDataList_GetInteraction(uint64_t);

bool TESObjectREFR_GetInteraction(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
    ExtraDataList_GetInteraction(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    return value3 != static_cast<uint64_t>(0);
}
}   // namespace f4m_1403f74a0

// @f4 0x1403f7780
// TESObjectREFR::RestoreRagDollData   tesobjectrefr.cpp:12994
namespace f4m_1403f7790 {
struct Node { void* f00; void* target; };
struct Object {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    void* f68;
    void* f70;
    void* f78;
    void* f80;
    void* f88;
    void* f90;
    void* f98;
    void* fA0;
    void* fA8;
    void* fB0;
    void* fB8;
    void* fC0;
    void* fC8;
    void* fD0;
    void* fD8;
    void* fE0;
    void* fE8;
    Node* node; void* fF8; void* component;
};
extern __declspec(thread) Object* TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) void* TESObjectREFR_pBackgroundLoading3D;
void* ExtraDataList_GetRagDollData(void*);
void RagDollData_UpdateReferenceFromData(void*, Object*);
void ExtraDataList_SetRagDollDataFromCopy(void*, void*);
void TESObjectREFR_RestoreRagDollData(Object* object, void* target)
{
    void* current = object == TESObjectREFR_pBackgroundLoadingRef ? TESObjectREFR_pBackgroundLoading3D : (object->node ? object->node->target : 0);
    if (current) {
        if (!target) target = ExtraDataList_GetRagDollData(object->component);
        if (target) RagDollData_UpdateReferenceFromData(target, object);
    } else if (target) {
        ExtraDataList_SetRagDollDataFromCopy(object->component, target);
    }
}
}   // namespace f4m_1403f7790

// @f4 0x1403f7990
// TESObjectREFR::SetCurrentScene   tesobjectrefr.cpp:16034
namespace f4m_1403f79a0 {
struct HandleRefObject_1403f79a0
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

class TESObjectREFR;
struct Ref_1403f79a0;
struct RefData_1403f79a0 { char pad[1]; };

bool BGSScene_QPlayerDialogueScene(RefData_1403f79a0* data);
void TESObjectREFR_Events_SendActorForOnPCDialogueTarget(TESObjectREFR** ref);
void ExtraDataList_SetSceneExtra(void* a, TESObjectREFR* b);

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
    virtual void TESObjectREFR_SetCurrentScene(TESObjectREFR* other);

    char pad08[0x20 - 0x08];
    HandleRefObject_1403f79a0 handleRef;   // 0x20
    char pad30[0xb0 - 0x30];
    RefData_1403f79a0* data;               // 0xb0
    uint32_t flags;                        // 0xb8
    char padbc[0x100 - 0xbc];
    void* owner;                           // 0x100
};

struct RefPtr_1403f79a0 { TESObjectREFR* ptr; };
void TESObjectREFR::TESObjectREFR_SetCurrentScene(TESObjectREFR* other)
{
    if (other)
    {
        bool ok;
        if (other->data)
            ok = BGSScene_QPlayerDialogueScene(other->data);
        else
            ok = (other->flags >> 5) & 1;
        if (ok)
        {
            RefPtr_1403f79a0 sp;
            sp.ptr = this;
            if (sp.ptr)
                _InterlockedIncrement(&sp.ptr->handleRef.refCount);
            TESObjectREFR_Events_SendActorForOnPCDialogueTarget(&sp.ptr);
            TESObjectREFR* p = sp.ptr;
            if (p)
            {
                HandleRefObject_1403f79a0* r = &p->handleRef;
                if ((_InterlockedDecrement(&r->refCount) & 0x3ff) == 0)
                    r->DeleteThis();
            }
        }
    }
    ExtraDataList_SetSceneExtra(owner, other);
}
}   // namespace f4m_1403f79a0

// @f4 0x1403f8210
// TESObjectREFR::StopCurrentDialogue   tesobjectrefr.cpp:15808
namespace f4m_1403f8220 {
class BSExtraData;
class ExtraDataList;
class DialogueItem;
class SubtitleManager;
class TESObjectREFR;
struct TopicInfo;

enum TOPIC_INFO_RESULT_SCRIPT { TIR_NONE = 0, TIR_YES = 1 };

class BSSoundHandle
{
    uint8_t pad0[0x30];
public:
    bool IsPlaying() const;
    bool Release(bool force);
};
class ExtraSayToTopicInfo
{
    uint8_t pad0[0x20];
public:
    DialogueItem* pDialogueItem;
    uint8_t pad28[8];
    BSSoundHandle sound;
};
struct TopicInfo
{
    uint8_t pad0[0xf4];
    union {
        uint8_t flagsF4;
        volatile uint8_t vflagsF4;
    };
    uint8_t padF5[0x1db];
    void* field2D0;
};
class DialogueItem
{
    uint8_t pad0[0x18];
public:
    void* field18;
    void* field20;
    TopicInfo* pTopicInfo;
    void RunStartSceneOnEndResult();
    void RunResult(TOPIC_INFO_RESULT_SCRIPT result, bool force);
};
struct NestedInfo
{
    uint8_t pad0[0x44];
    union {
        uint8_t flags44;
        volatile uint8_t vflags44;
    };
};
class ExtraDataList
{
    uint8_t pad0[0x100];
public:
    DialogueItem* GetExtraSayToTopicDialogueItem();
};
class SubtitleManager
{
public:
    void HideSubtitle(TESObjectREFR* refr);
};
struct TESForm
{
    uint8_t pad0[0x28];
    uint32_t flags28;
};

BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list);
bool BSSoundHandle_IsValid(BSSoundHandle* sound);
void BSSoundHandle_Stop(BSSoundHandle* sound);
TESForm* TESTopic_GetSceneforTopic(void* arg);
void TESObjectREFR_SetSayToTopic(TESObjectREFR* refr, unsigned int value);
void* TESObjectREFR_SetSayToTopicInfo(TESObjectREFR* refr, unsigned int a, unsigned int b, unsigned int c);

extern void* BSSoundHandle_NullHandle[];
extern void* DAT_1458d0ae0;

class TESObjectREFR
{
    uint8_t pad0[0xf8];
public:
    ExtraDataList* pExtraList;
    virtual void StopCurrentDialogue(bool aForce);
private:
    void TalkingSequenceStop();
};

struct REFRVTable
{
    uint8_t pad0[0x2e0];
    TESForm* (*GetDialogueTarget)(TESObjectREFR*);
};

// src: PC_PDB_2019 0x1403f8220
void TESObjectREFR::StopCurrentDialogue(bool aForce)
{
    ExtraSayToTopicInfo* extra = (ExtraSayToTopicInfo*)GetSayToTopicInfoExtraData(pExtraList);
    if (extra)
    {
        if (BSSoundHandle_IsValid(&extra->sound))
        {
            if (extra->sound.IsPlaying())
                BSSoundHandle_Stop(&extra->sound);
            extra->sound.Release(true);
            *(void**)&extra->sound = BSSoundHandle_NullHandle[0];
        }
        if (extra->pDialogueItem)
        {
            extra->pDialogueItem->RunStartSceneOnEndResult();
            ((SubtitleManager*)DAT_1458d0ae0)->HideSubtitle(this);
        }
        DialogueItem* item = pExtraList->GetExtraSayToTopicDialogueItem();
        if (item)
        {
            TopicInfo* topic = item->pTopicInfo;
            if (topic)
            {
                if ((topic->flagsF4 & 1) != 0)
                {
                    unsigned char hi = topic->vflagsF4 >> 7;
                    if (((hi & 1) == 0) && topic->field2D0 == 0)
                {
                    item->RunResult(TIR_YES, false);
                    NestedInfo* nested = (NestedInfo*)item->field18;
                    if (nested)
                    {
                        unsigned char n = nested->vflags44 >> 6;
                        if ((n & 1) != 0)
                        {
                            if ((((REFRVTable*)*(void**)this)->GetDialogueTarget)(this))
                            {
                                void* other = item->field20;
                                TESForm* form = (((REFRVTable*)*(void**)this)->GetDialogueTarget)(this);
                                if (form == TESTopic_GetSceneforTopic(other))
                                    (((REFRVTable*)*(void**)this)->GetDialogueTarget)(this)->flags28 |= 0x100000;
                            }
                        }
                    }
                    }
                }
            }
        }
        this->TalkingSequenceStop();
    }
    TESObjectREFR_SetSayToTopic(this, 0);
    TESObjectREFR_SetSayToTopicInfo(this, 0, 0, 0);
}
}   // namespace f4m_1403f8220

// @f4 0x1403f8380
// TESObjectREFR::FadeCurrentDialogue   tesobjectrefr.cpp:15779
namespace f4m_1403f8390 {
struct SoundHandle {
    bool BSSoundHandle_IsValid() const;
    bool BSSoundHandle_IsPlaying() const;
    bool BSSoundHandle_FadeOutAndRelease(unsigned short milliseconds);
};
struct DialogueItem {
    bool DialogueItem_QOnLastResponse() const;
    void DialogueItem_SetCurrentResponse(void* response);
};
struct TopicExtra {
    char extraHeader[0x20];
    DialogueItem* item;
    char responseInfo[8];
    SoundHandle sound;
    char playbackState[0x17];
    float fadeSeconds;
};
struct ExtraDataList {
    TopicExtra* ExtraDataList_GetSayToExtra() const;
};
struct ActorData {
    char actorState[0xb8];
    unsigned int flags;
};
struct TESObjectREFR;
struct ReferenceVTable {
    void* baseMethods[92];
    ActorData* (*getActorData)(TESObjectREFR*);
};
struct TESObjectREFR {
    ReferenceVTable* methods;
    char formAndReferenceData[0xf8];
    ExtraDataList* extraList;
    void FadeCurrentDialogue();
};
struct SubtitleManager { void SubtitleManager_HideSubtitle(TESObjectREFR* speaker); };
struct PlayerState { char characterData[0xe00]; unsigned char dialogueFlags; };
struct DialogueManager { char dialogueData[0x53]; bool finished; };
extern SubtitleManager* DAT_1458d0ae0;
extern PlayerState* pPlayer;
extern DialogueManager* DAT_1458ceb30;
extern int DAT_14371b5e8;

// src: PC_PDB_2019 0x1403f8390
void TESObjectREFR::FadeCurrentDialogue() {
    TopicExtra* extra = extraList->ExtraDataList_GetSayToExtra();
    if (extra && extra->sound.BSSoundHandle_IsValid() && extra->sound.BSSoundHandle_IsPlaying()) {
        extra->sound.BSSoundHandle_FadeOutAndRelease(static_cast<unsigned short>(DAT_14371b5e8));
        DAT_1458d0ae0->SubtitleManager_HideSubtitle(this);
        extra->fadeSeconds = DAT_14371b5e8 * 0.001f;
        if (extra->item->DialogueItem_QOnLastResponse()) {
            extra->item->DialogueItem_SetCurrentResponse(0);
            ActorData* actor = methods->getActorData(this);
            if (actor)
                actor->flags &= ~0x400u;
            pPlayer->dialogueFlags &= ~0x20;
            DAT_1458ceb30->finished = true;
        }
    }
}
}   // namespace f4m_1403f8390

// @f4 0x1403f88d0
// TESObjectREFR::EnsureStartingPosition   tesobjectrefr.cpp:10048
namespace f4m_1403f88e0 {
extern "C" void BSReadWriteLock_LockForRead(void* lock) throw();
extern "C" void BSReadWriteLock_UnlockRead(void* lock) throw();
extern "C" bool BaseExtraList_HasExtra(void* data, uint8_t type) throw();

struct BSReadWriteLock1403f88e0 {
    uint32_t owningThread;
    uint32_t lockCount;
};

struct BSReadLocker1403f88e0 {
    BSReadLocker1403f88e0(BSReadWriteLock1403f88e0* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSReadLocker1403f88e0()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
    BSReadWriteLock1403f88e0* lock;
};

struct BaseExtraList1403f88e0 {
    uint8_t unk00[8];
    uint8_t data;
    uint8_t pad09[0x17];
    BSReadWriteLock1403f88e0 lock;
};

class TESObjectREFR {
public:
    void EnsureStartingPosition();
    bool CanBeMoved();

    uint8_t unk20[0xE0];
    uint8_t pad100[0x20];
    BaseExtraList1403f88e0* spExtraList;
    uint8_t padF8[0x260];
};

extern "C" char NiPoint3_ZERO[];

// src: PC_PDB_2019 0x1403f88e0
void TESObjectREFR::EnsureStartingPosition()
{
    bool canMove = CanBeMoved() || (unk20[0x19] & 1) != 0;
    TESObjectREFR* starting = unk20[0x1A] == 0x41 ? this : nullptr;
    if (!starting && canMove) {
        BaseExtraList1403f88e0* extraList = spExtraList;
        uint8_t hasExtra;
        {
            BSReadLocker1403f88e0 locker(&extraList->lock);
            hasExtra = BaseExtraList_HasExtra(&extraList->data, 0xE);
        }
        if (!hasExtra) {
            typedef void (*MoveFn)(TESObjectREFR*, const char*);
            MoveFn fn = reinterpret_cast<MoveFn>(reinterpret_cast<uint64_t**>(this)[0][0x358 / 8]);
            fn(this, NiPoint3_ZERO);
        }
    }
}
}   // namespace f4m_1403f88e0

// @f4 0x1403f8970
// TESObjectREFR::CanBeMoved   tesobjectrefr.cpp:10063
namespace f4m_1403f8980 {
// src: PC_PDB_2019 0x1403f8980
// TESObjectREFR::CanBeMoved()

extern "C" void* PowerArmor_GetFurnitureKeyword();

struct TESDataHandler {
    bool IsFormIDCreated(unsigned int id);
};
extern TESDataHandler* DAT_1458cf080;

struct TESObjectREFR {
    bool IsMarker() const;
    bool CanBeMoved();
};

struct KeywordVTable {
    void* slot0;
    bool (*slot1)(void* self, void* kw, void* unused);
};

bool TESObjectREFR::CanBeMoved()
{
    if (DAT_1458cf080->IsFormIDCreated(*(unsigned int*)((char*)this + 0x14)))
        return true;

    int ft = *(unsigned char*)((char*)(*(void**)((char*)this + 0xe0)) + 0x1a);

    switch (ft) {
    case 0x25:
    case 0x28:
    case 0x29:
    case 0x37:
        return false;
    case 0x24:
        if (IsMarker())
            break;
        return false;
    case 0x2a: {
        void* kw = PowerArmor_GetFurnitureKeyword();
        KeywordVTable* vt = *(KeywordVTable**)((char*)this + 0x50);
        if (vt->slot1((char*)this + 0x50, kw, 0))
            break;
        return false;
    }
    default:
        break;
    }
    return true;
}
}   // namespace f4m_1403f8980

// @f4 0x1403f8a30
// TESObjectREFR::IsDynamic   tesobjectrefr.cpp:10094
namespace f4m_1403f8a40 {
class NiAVObject;
class BGSPrimitive;
class DoorTeleportData;
class hknpBody;

// src: PC_PDB_2019 (struct name)
struct hknpBodyId {
    uint32_t serialAndIndex;
};

// src: PC_PDB_2019 (class name)
class bhkNPCollisionObject {
public:
    // src: PC_PDB_2019 0x141d7f7c0
    hknpBodyId GetBodyId() const;
    // src: PC_PDB_2019 0x141d7f660
    const hknpBody* GetBody() const;
};

// src: PC_PDB_2019 (class name)
class hknpBody {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t flags;
};

namespace bhkUtilFunctions {
    // src: PC_PDB_2019 0x141d8ce70
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* object);
}

// src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    // src: PC_PDB_2019 0x140093a10
    BGSPrimitive* GetPrimitive() const;
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    uint64_t sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class Actor;

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm {
public:
    // src: PC_PDB_2019 0x140405e50
    virtual NiAVObject* Get3D() const;

    // src: PC_PDB_2019 0x14047fc20
    DoorTeleportData* GetTeleport() const;
    // src: PC_PDB_2019 0x1403f8a40
    bool IsDynamic() const;

    // src: reasoned name
    const Actor* AsActor() const;

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    TESForm* objectReference;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    ExtraDataList* extraList;
};

class Actor : public TESObjectREFR {
};

inline const Actor* TESObjectREFR::AsActor() const
{
    return formType == 0x41 ? static_cast<const Actor*>(this) : 0;
}

bool TESObjectREFR::IsDynamic() const
{
    bool dynamic = false;
    NiAVObject* object = Get3D();
    if (object) {
        if (objectReference->formType == 0x20) {
            dynamic = !GetTeleport() && !(objectReference->formType == 0x20 && (formFlags & 0x100));
        } else if (AsActor() || extraList->GetPrimitive()) {
            dynamic = true;
        } else {
            bhkNPCollisionObject* collision = bhkUtilFunctions::FindFirstCollisionObject(object);
            if (collision && collision->GetBodyId().serialAndIndex != 0x7FFFFFFF) {
                dynamic = (collision->GetBody()->flags & 5) == 0;
            }
        }
    }
    return dynamic;
}
}   // namespace f4m_1403f8a40

// @f4 0x1403f8b80
// TESObjectREFR::SetLight   tesobjectrefr.cpp:9830
namespace f4m_1403f8b90 {
// src: PC_PDB_2019 0x1403f8b90

extern "C" {
    extern const float DAT_142c48d60;
}

struct NiRefObject {
    void**        vptr;
    volatile long refCount;
};

static inline void addRef(void* p) throw()
{
    _InterlockedIncrement(&((NiRefObject*)p)->refCount);
}

static inline void releaseRef(void* p) throw()
{
    NiRefObject* rc = (NiRefObject*)p;
    long count0 = _InterlockedDecrement(&rc->refCount);
    if (count0 == 0)
        ((void (*)(NiRefObject*))rc->vptr[1])(rc);
}

class NiLight;
class BSLight;
struct ExtraLight;

template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() { if (m_pObject) releaseRef(m_pObject); }
    operator T*() const throw() { return m_pObject; }
};

struct REFR_LIGHT {
    NiPointer<NiLight> light;
    NiPointer<BSLight> bsLight;
    float              fDimmer;
};

struct ExtraDataList {
    ExtraLight* SetLight(const REFR_LIGHT&) throw();
};

class TESObjectREFR {
public:
    char pad0[0x100];
    ExtraDataList* spExtraList;
    void SetLight(NiLight* pLight, BSLight* pBSLight) throw();
};

void ExtraDataList_SetLight(ExtraDataList*, REFR_LIGHT*);

void TESObjectREFR::SetLight(NiLight* pLight, BSLight* pBSLight) throw()
{
    REFR_LIGHT l;

    if (pLight) {
        addRef(pLight);
        l.light.m_pObject = pLight;
    }

    BSLight* old = l.bsLight.m_pObject;
    if (old != pBSLight) {
        if (pBSLight) addRef(pBSLight);
        l.bsLight.m_pObject = pBSLight;
        if (old) releaseRef(old);
    }

    l.fDimmer = DAT_142c48d60;
    ExtraDataList_SetLight(spExtraList, &l);
}
}   // namespace f4m_1403f8b90

// @f4 0x1403f8d50
// TESObjectREFR::SetSpellEffectLight   tesobjectrefr.cpp:9882
namespace f4m_1403f8d60 {
// A reference-counted engine object whose second vtable slot destroys it.
// src: reasoned name (count at +8, second vtable slot).
struct RefObject {
    virtual void Unused00();
    virtual void DeleteThis();
    uint32_t refCount;      // +0x08
};

// Two references and a weight handed to the helper by address.
// src: reasoned name (the helper may replace either reference).
struct Refs {
    RefObject* first;       // +0x00
    RefObject* second;      // +0x08
    float weight;           // +0x10
};

// The object whose member at +0x100 is passed to the helper.  src: reasoned name.
struct Owner {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    RefObject* member;     // +0x100
};

extern "C" void ExtraDataList_SetSpellEffectLight(void* manager, Refs* refs);

// Adds the held reference to the owner's member at unit weight.  src: reasoned name (call site).
void AddWeightedReference(Owner* owner, RefObject* object)
{
    Refs refs;
    refs.first = nullptr;
    refs.second = nullptr;
    if (object)
    {
        _InterlockedIncrement((long*)&object->refCount);
        refs.first = object;
    }
    refs.weight = 1.0f;
    ExtraDataList_SetSpellEffectLight(owner->member, &refs);

    RefObject* second = refs.second;
    if (second)
    {
        if (_InterlockedDecrement((long*)&second->refCount) == 0)
            second->DeleteThis();
    }
    RefObject* first = refs.first;
    if (first)
    {
        if (_InterlockedDecrement((long*)&first->refCount) == 0)
            first->DeleteThis();
    }
}
}   // namespace f4m_1403f8d60

// @f4 0x1403f8dd0
// TESObjectREFR::UpdateRefLight   tesobjectrefr.cpp:9892
namespace f4m_1403f8de0 {
struct SceneNode_1403f8de0;
struct MainState_1403f8de0;
struct Object_1403f8de0;
struct SceneNodeHolder_1403f8de0;
struct LightForm_1403f8de0;

struct RefCounted_1403f8de0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount; 
};

struct LightData_1403f8de0
{
    RefCounted_1403f8de0* unk00; 
    RefCounted_1403f8de0* unk08; 
};

struct LightStorage_1403f8de0
{
    LightData_1403f8de0 data; 
    uint64_t unk10; 
    uint64_t unk18; 
};

struct SceneNodeHolder_1403f8de0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    SceneNode_1403f8de0* node; 
};

struct LightForm_1403f8de0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint16_t unk18; 
    uint8_t formType; 
};

struct RefrVTable_1403f8de0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;
    virtual void unk2f8() = 0;
    virtual void unk300() = 0;
    virtual void unk308() = 0;
    virtual void unk310() = 0;
    virtual void unk318() = 0;
    virtual void unk320() = 0;
    virtual void unk328() = 0;
    virtual void unk330() = 0;
    virtual void unk338() = 0;
    virtual void unk340() = 0;
    virtual void unk348() = 0;
    virtual void unk350() = 0;
    virtual void unk358() = 0;
    virtual void unk360() = 0;
    virtual void unk368() = 0;
    virtual void unk370() = 0;
    virtual void unk378() = 0;
    virtual void unk380() = 0;
    virtual void unk388() = 0;
    virtual void unk390() = 0;
    virtual void unk398() = 0;
    virtual void unk3a0() = 0;
    virtual void unk3a8() = 0;
    virtual void unk3b0() = 0;
    virtual void unk3b8() = 0;
    virtual void unk3c0() = 0;
    virtual void unk3c8() = 0;
    virtual void unk3d0() = 0;
    virtual void unk3d8() = 0;
    virtual void unk3e0() = 0;
    virtual void unk3e8() = 0;
    virtual void unk3f0() = 0;
    virtual void unk3f8() = 0;
    virtual void unk400() = 0;
    virtual void unk408() = 0;
    virtual void unk410() = 0;
    virtual void unk418() = 0;
    virtual void unk420() = 0;
    virtual void unk428() = 0;
    virtual void unk430() = 0;
    virtual void unk438() = 0;
    virtual void unk440() = 0;
    virtual void unk448() = 0;
    virtual void unk450() = 0;
    virtual void unk458() = 0;
    virtual SceneNodeHolder_1403f8de0* unk460() = 0;
};

struct RefrObject_1403f8de0 : RefrVTable_1403f8de0
{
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
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint64_t unk98; 
    uint64_t unka0; 
    uint64_t unka8; 
    uint64_t unkb0; 
    uint64_t unkb8; 
    uint64_t unkc0; 
    uint64_t unkc8; 
    uint64_t unkd0; 
    uint64_t unkd8; 
    LightForm_1403f8de0* lightForm; 
    uint64_t unke8; 
    uint64_t unkf0; 
    uint64_t unkf8; 
    Object_1403f8de0* extraList;
};

extern "C" MainState_1403f8de0* appMain;

bool Main_IsRoomVisible(MainState_1403f8de0* main, SceneNode_1403f8de0* node);
uint8_t ExtraDataList_GetSpellEffectLight(void* list, void* lightData);
void TESObjectLIGH_Update(LightForm_1403f8de0* light, const LightData_1403f8de0* lightData, RefrObject_1403f8de0* object, float delta);

// src: PC_PDB_2019 0x1403f8de0
void TESObjectREFR_UpdateRefLight(RefrObject_1403f8de0* object, float delta)
{
    SceneNodeHolder_1403f8de0* holder = object->unk460();
    if (!holder)
        return;

    if (!Main_IsRoomVisible(appMain, holder->node))
        return;

    LightForm_1403f8de0* form = object->lightForm;
    LightForm_1403f8de0* light = 0;
    if (form->formType == 0x22)
        light = form;

    LightStorage_1403f8de0 storage;
    storage.data.unk00 = 0;
    storage.data.unk08 = 0;

    if (light) {
        if (ExtraDataList_GetSpellEffectLight(object->extraList, &storage.data))
            TESObjectLIGH_Update(light, &storage.data, object, delta);
    }

    RefCounted_1403f8de0* first = storage.data.unk08;
    if (first) {
        long decremented = _InterlockedDecrement(&first->refCount);
        if (decremented == 0)
            first->unk08();
    }

    RefCounted_1403f8de0* second = storage.data.unk00;
    if (second) {
        long decremented = _InterlockedDecrement(&second->refCount);
        if (decremented == 0)
            second->unk08();
    }
}
}   // namespace f4m_1403f8de0

// @f4 0x1403f8ea0
// TESObjectREFR::AddLight   tesobjectrefr.cpp:9913
namespace f4m_1403f8eb0 {
struct NiObjectNET;
struct NiAVObject;
struct NiLight;
struct NiPointer_BSLight;
struct TESObjectLIGH;
struct TESObjectREFR;
struct ExtraDataList;

typedef NiAVObject* (__fastcall* GetNodeFn)(TESObjectREFR*);
struct RefrVTable { uint8_t pad00[0x460]; GetNodeFn getNode; };
struct TESForm
{
    RefrVTable* vtbl;
    uint8_t pad08[0x8];
    uint32_t flags10;
    uint8_t pad14[0xdc];
    NiAVObject* nodeF0;
};
struct TESObjectREFR : TESForm
{
    void AddLight();
};
struct BSXFlags { uint8_t pad00[0x18]; uint32_t flags; };
struct BSSimpleListRef { void* item; void* next; };

extern void* BSShaderManager_St;
extern TESObjectREFR* pPlayer;

extern "C" BSXFlags* BSXFlags_Find(NiObjectNET* object);
extern "C" void BSVisit_TraverseScenegraphAVObjects_7(NiAVObject* object, void** visitor);
extern "C" BSSimpleListRef* ExtraDataList_GetLitWaterRefs(ExtraDataList* extraList);
extern "C" NiLight* TESObjectLIGH_GenDynamic(TESObjectLIGH* light, TESObjectREFR* refr, NiAVObject* node, bool a4, bool a5, bool a6, NiPointer_BSLight* a7, float a8, bool a9);
extern "C" void TESObjectREFR_RegisterWithPrecomputedVisibility(const TESObjectREFR* refr);

static inline uint8_t getDynBit(NiAVObject* node) {
    uint16_t v = ((uint16_t*)((uint8_t*)node + 0x20))[0];
    uint8_t sh = (uint8_t)(v >> 0xe);
    return sh & 1;
}

// src: PC_PDB_2019 0x1403f8eb0
void TESObjectREFR::AddLight()
{
    TESObjectREFR* self = this;
    uint32_t formFlags = self->flags10;
    uint32_t shifted5 = formFlags >> 5;
    bool bit5 = (shifted5 & 1) != 0;
    if (bit5) return;
    uint32_t shiftedB = formFlags >> 0xb;
    bool bitB = (shiftedB & 1) != 0;
    if (bitB) return;
    uint8_t dynBit = 0;
    bool clearDynamicFlag = false;
    NiAVObject* node = self->nodeF0;
    if (node != nullptr && (dynBit = getDynBit(node)) != 0)
    {
        uint16_t* pf = (uint16_t*)((uint8_t*)node + 0x20);
        *pf = (uint16_t)(*pf & 0xbfff);
        clearDynamicFlag = dynBit != 0;
    }

    NiAVObject* root = self->vtbl->getNode(self);
    if (root != nullptr)
    {
        NiAVObject* flagsNode = self->vtbl->getNode(self);
        BSXFlags* flags = BSXFlags_Find((NiObjectNET*)flagsNode);
        uint32_t fv = 0;
        if (flags != nullptr) { fv = flags->flags; fv &= 0x800; }
        if (fv != 0 || clearDynamicFlag)
        {
            void* visitor0 = BSShaderManager_St;
            if (visitor0 != nullptr)
            {
                void* visitor1 = &visitor0;
                NiAVObject* traverseNode = self->vtbl->getNode(self);
                BSVisit_TraverseScenegraphAVObjects_7(traverseNode, &visitor1);
            }
        }
    }

    ExtraDataList* extraList = *(ExtraDataList**)((uint8_t*)self + 0xe0);
    if (extraList == nullptr || *(uint8_t*)((uint8_t*)extraList + 0x1a) != 0x22 || self == pPlayer)
        return;

    if (ExtraDataList_GetLitWaterRefs(*(ExtraDataList**)((uint8_t*)self + 0x100)) == nullptr)
        goto generate;
    if (ExtraDataList_GetLitWaterRefs(*(ExtraDataList**)((uint8_t*)self + 0x100)) == nullptr)
        return;
    BSSimpleListRef* refs = ExtraDataList_GetLitWaterRefs(*(ExtraDataList**)((uint8_t*)self + 0x100));
    if (refs->next != nullptr)
        return;
    if (refs->item != nullptr)
        return;

generate:
    NiAVObject* lightNode = self->vtbl->getNode(self);
    NiPointer_BSLight* lightPtr = nullptr;
    float brightness = 0.0f;
    TESObjectLIGH_GenDynamic((TESObjectLIGH*)extraList, self, lightNode, false, false, false, lightPtr, brightness, false);
    TESObjectREFR_RegisterWithPrecomputedVisibility(self);
}
}   // namespace f4m_1403f8eb0

// @f4 0x1403f9020
// TESObjectREFR::RemoveLight   tesobjectrefr.cpp:9971
namespace f4m_1403f9030 {
// src: PC_PDB_2019 (NiRefObject / NiPointer / REFR_LIGHT layouts)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

class NiAVObject;
class NiLight : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        T* p = m_pObject;
        if (p) {
            long r = _InterlockedDecrement(&p->m_uiRefCount);
            if (!r)
                p->DeleteThis();
        }
    }
    NiPointer& operator=(T* p) throw()
    {
        if (m_pObject != p) {
            T* old = m_pObject;
            m_pObject = p;
            if (old) {
                long r = _InterlockedDecrement(&old->m_uiRefCount);
                if (!r)
                    old->DeleteThis();
            }
        }
        return *this;
    }
    operator T*() const throw() { return m_pObject; }
};

// src: PC_PDB_2019 (REFR_LIGHT)
struct REFR_LIGHT {
    NiPointer<NiLight> spLight;
    NiPointer<NiRefObject> spOwner;
    unsigned char pad[8];
};

// src: PC_PDB_2019 0x14008fe20 / 0x14008ae40 / 0x140094820 / 0x140094810
class ExtraDataList {
public:
    bool GetSpellEffectLight(REFR_LIGHT& arLight) const throw();
    bool GetLight(REFR_LIGHT& arLight) const throw();
    void RemoveSpellEffectLightPtr() throw();
    void RemoveLightPtr() throw();
};

// src: PC_PDB_2019 0x142809820
namespace BSPreCulledObjects {
void RemoveVisibilityCallBackForObj(NiAVObject* apObject) throw();
}
// src: PC_PDB_2019 0x1427af590
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void UnregisterDynamicObject(NiAVObject* apObject) throw();
};
}
// src: PC_PDB_2019 0x14280fd90
class ShadowSceneNode {
public:
    void RemoveLight(NiLight* apLight) throw();
};
// src: PC_PDB_2019 0x1404233e0
struct RemoveLightVisitor { bool bRemove; };
void BSVisit_TraverseScenegraphAVObjects_8(NiAVObject* apRoot, const RemoveLightVisitor& arVisitor) throw();

extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;
extern ShadowSceneNode* BSShaderManager_St;

// src: PC_PDB_2019 (TESObjectREFR).  Virtual slots this unit does not call are placeholders.
class TESObjectREFR {
public:
    virtual void VF000(); virtual void VF008(); virtual void VF010(); virtual void VF018();
    virtual void VF020(); virtual void VF028(); virtual void VF030(); virtual void VF038();
    virtual void VF040(); virtual void VF048(); virtual void VF050(); virtual void VF058();
    virtual void VF060(); virtual void VF068(); virtual void VF070(); virtual void VF078();
    virtual void VF080(); virtual void VF088(); virtual void VF090(); virtual void VF098();
    virtual void VF0A0(); virtual void VF0A8(); virtual void VF0B0(); virtual void VF0B8();
    virtual void VF0C0(); virtual void VF0C8(); virtual void VF0D0(); virtual void VF0D8();
    virtual void VF0E0(); virtual void VF0E8(); virtual void VF0F0(); virtual void VF0F8();
    virtual void VF100(); virtual void VF108(); virtual void VF110(); virtual void VF118();
    virtual void VF120(); virtual void VF128(); virtual void VF130(); virtual void VF138();
    virtual void VF140(); virtual void VF148(); virtual void VF150(); virtual void VF158();
    virtual void VF160(); virtual void VF168(); virtual void VF170(); virtual void VF178();
    virtual void VF180(); virtual void VF188(); virtual void VF190(); virtual void VF198();
    virtual void VF1A0(); virtual void VF1A8(); virtual void VF1B0(); virtual void VF1B8();
    virtual void VF1C0(); virtual void VF1C8(); virtual void VF1D0(); virtual void VF1D8();
    virtual void VF1E0(); virtual void VF1E8(); virtual void VF1F0(); virtual void VF1F8();
    virtual void VF200(); virtual void VF208(); virtual void VF210(); virtual void VF218();
    virtual void VF220(); virtual void VF228(); virtual void VF230(); virtual void VF238();
    virtual void VF240(); virtual void VF248(); virtual void VF250(); virtual void VF258();
    virtual void VF260(); virtual void VF268(); virtual void VF270(); virtual void VF278();
    virtual void VF280(); virtual void VF288(); virtual void VF290(); virtual void VF298();
    virtual void VF2A0(); virtual void VF2A8(); virtual void VF2B0(); virtual void VF2B8();
    virtual void VF2C0(); virtual void VF2C8(); virtual void VF2D0(); virtual void VF2D8();
    virtual void VF2E0(); virtual void VF2E8(); virtual void VF2F0(); virtual void VF2F8();
    virtual void VF300(); virtual void VF308(); virtual void VF310(); virtual void VF318();
    virtual void VF320(); virtual void VF328(); virtual void VF330(); virtual void VF338();
    virtual void VF340(); virtual void VF348(); virtual void VF350(); virtual void VF358();
    virtual void VF360(); virtual void VF368(); virtual void VF370(); virtual void VF378();
    virtual void VF380(); virtual void VF388(); virtual void VF390(); virtual void VF398();
    virtual void VF3A0(); virtual void VF3A8(); virtual void VF3B0(); virtual void VF3B8();
    virtual void VF3C0(); virtual void VF3C8(); virtual void VF3D0(); virtual void VF3D8();
    virtual void VF3E0(); virtual void VF3E8(); virtual void VF3F0(); virtual void VF3F8();
    virtual void VF400(); virtual void VF408(); virtual void VF410(); virtual void VF418();
    virtual void VF420(); virtual void VF428(); virtual void VF430(); virtual void VF438();
    virtual void VF440(); virtual void VF448(); virtual void VF450(); virtual void VF458();
    virtual NiAVObject* Get3D() const throw();

    void RemoveLight(bool abMagic) throw();

    unsigned char unk008[0x100 - 8];
    ExtraDataList* pExtraList;
};

// src: PC_PDB_2019 0x1403f9030
void TESObjectREFR::RemoveLight(bool abMagic) throw()
{
    REFR_LIGHT lightData;
    bool ok = abMagic ? pExtraList->GetSpellEffectLight(lightData)
                      : pExtraList->GetLight(lightData);
    if (ok && lightData.spLight) {
        BSPreCulledObjects::RemoveVisibilityCallBackForObj((NiAVObject*)(NiLight*)lightData.spLight);
        DAT_1458d0aa8->UnregisterDynamicObject((NiAVObject*)(NiLight*)lightData.spLight);
        BSShaderManager_St->RemoveLight(lightData.spLight);
        if (abMagic) {
            pExtraList->RemoveSpellEffectLightPtr();
        } else {
            pExtraList->RemoveLightPtr();
        }
        lightData.spLight = 0;
        lightData.spOwner = 0;
    }
    RemoveLightVisitor visitor;
    memset(&visitor, 0, sizeof(visitor));
    BSVisit_TraverseScenegraphAVObjects_8(Get3D(), visitor);
}
}   // namespace f4m_1403f9030

// @f4 0x1403f91a0
// TESObjectREFR::SetAction   tesobjectrefr.cpp:10134
namespace f4m_1403f91b0 {
struct Sub_1403f91b0;
bool BGSSaveLoadGame_GetChange(void* table, void* obj, uint32_t mask);
bool ExtraDataList_GetAction(void* p, int id);
void ExtraDataList_SetAction(void* p, int id);
extern void* pSaveLoadGame;

class Obj_1403f91b0 {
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
    virtual void v13(uint32_t m);
    virtual void v14(uint32_t m);
    char pad[0x100 - 8];
    void* sub;

    void TESObjectREFR_SetAction(int id);
};

void Obj_1403f91b0::TESObjectREFR_SetAction(int id)
{
    if (id == 4) {
        bool flag = BGSSaveLoadGame_GetChange(pSaveLoadGame, this, 0x400000);
        bool r;
        if (flag)
            r = !ExtraDataList_GetAction(sub, id + 4);
        else
            r = ExtraDataList_GetAction(sub, id + 4);
        if (r)
            v14(0x800000);
        else
            v13(0x800000);
    }
    ExtraDataList_SetAction(sub, id);
}
}   // namespace f4m_1403f91b0

// @f4 0x1403f9220
// TESObjectREFR::ClearAction   tesobjectrefr.cpp:10149
namespace f4m_1403f9230 {
extern void* pSaveLoadGame;

struct GameObject_1403f9230
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68(uint32_t arg);
    virtual void unk70(uint32_t arg);
    uint8_t data08[0xf8];       
    void* unk100;               
};

bool BGSSaveLoadGame_GetChange(void* global, GameObject_1403f9230* object, uint32_t flags);
bool ExtraDataList_GetAction(void* field, uint32_t value);
void ExtraDataList_ClearAction(void* field, uint32_t value);

void TESObjectREFR_ClearAction(GameObject_1403f9230* object, uint32_t arg2)
{
    if (arg2 == 4)
    {
        bool valid = BGSSaveLoadGame_GetChange(pSaveLoadGame, object, 0x400000);
        bool apply;
        if (valid)
            apply = !ExtraDataList_GetAction(object->unk100, arg2 + 4);
        else
            apply = ExtraDataList_GetAction(object->unk100, arg2 + 4);

        if (apply)
            object->unk68(0x800000);
        else
            object->unk70(0x800000);
    }
    ExtraDataList_ClearAction(object->unk100, arg2);
}
}   // namespace f4m_1403f9230

// @f4 0x1403f92c0
// TESObjectREFR::SetActionAndRef   tesobjectrefr.cpp:10171
namespace f4m_1403f92d0 {
// TESObjectREFR_SetActionAndRef: value-change hook. For type 4 it recomputes flag 0x800000 from the type-8
// value, inverted when the manager reports flag 0x400000 for this object, then forwards the
// change to the object's data.

class ValueData;

bool ExtraDataList_GetAction(ValueData* a_data, unsigned int a_type);
void ExtraDataList_SetActionAndRef(ValueData* a_data, unsigned int a_type, void* a_value);

class FlagManager;
class HookedObject;

extern FlagManager* pSaveLoadGame;

bool BGSSaveLoadGame_GetChange(FlagManager* a_manager, HookedObject* a_object, unsigned int a_flag);

class HookedObject
{
public:
    virtual void Unk_00(); virtual void Unk_01(); virtual void Unk_02(); virtual void Unk_03();
    virtual void Unk_04(); virtual void Unk_05(); virtual void Unk_06(); virtual void Unk_07();
    virtual void Unk_08(); virtual void Unk_09(); virtual void Unk_0a(); virtual void Unk_0b();
    virtual void Unk_0c();
    virtual void ClearFlag(unsigned int a_flag);
    virtual void SetFlag(unsigned int a_flag);

    void TESObjectREFR_SetActionAndRef(unsigned int a_type, void* a_value);

    unsigned char pad008[0xf8];
    ValueData* data;
};

void HookedObject::TESObjectREFR_SetActionAndRef(unsigned int a_type, void* a_value)
{
    if (a_type == 4) {
        bool set;
        if (BGSSaveLoadGame_GetChange(pSaveLoadGame, this, 0x400000)) {
            set = !ExtraDataList_GetAction(data, a_type + 4);
        } else {
            set = ExtraDataList_GetAction(data, a_type + 4);
        }
        if (set) {
            SetFlag(0x800000);
        } else {
            ClearFlag(0x800000);
        }
    }
    ExtraDataList_SetActionAndRef(data, a_type, a_value);
}
}   // namespace f4m_1403f92d0

// @f4 0x1403f9370
// TESObjectREFR::AddReferenceItem   tesobjectrefr.cpp:11547
namespace f4m_1403f9380 {
// Moves a world reference into this container's inventory: unless the reference is persistent its extra
// data is copied into a fresh list, its health is carried over, persistent references record both handles,
// and the item is added; an NPC body also brings its outfit item.

struct MemoryManager;
class ExtraDataList;
struct ContainerComponent;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;  // 2 once the memory manager is initialised
extern uint32_t BSUntypedPointerHandle_hNull; // the invalid reference handle

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void* AllocateDefaultAlignedBytes(size_t size);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Reference-counted extra data attached to a reference or an inventory stack.
class ExtraDataList
{
public:
    volatile long refCount;
    uint32_t unk04;
    void* head;  // 08: first extra data record
};

void ExtraDataList_dtor(ExtraDataList* extra);
ExtraDataList* ExtraDataList_ctor(void* memory);

// Owning pointer to extra data.
struct ExtraDataPointer
{
    ExtraDataList* list;

    ExtraDataPointer(ExtraDataList* pointer = 0) : list(pointer)
    {
        if (list)
            _InterlockedIncrement(&list->refCount);
    }
    ExtraDataPointer(const ExtraDataPointer& other) : list(other.list)
    {
        if (list)
            _InterlockedIncrement(&list->refCount);
    }
    static void Release(ExtraDataList* current)
    {
        if (current && _InterlockedDecrement(&current->refCount) == 0)
        {
            ExtraDataList_dtor(current);
            FreeMemory(current);
        }
    }
    ExtraDataPointer& operator=(const ExtraDataPointer& other)
    {
        if (other.list != list)
        {
            ExtraDataList* previous = list;
            if (other.list)
                _InterlockedIncrement(&other.list->refCount);
            list = other.list;
            Release(previous);
        }
        return *this;
    }
    ExtraDataPointer& operator=(ExtraDataList* pointer)
    {
        if (pointer != list)
        {
            ExtraDataList* previous = list;
            if (pointer)
                _InterlockedIncrement(&pointer->refCount);
            list = pointer;
            Release(previous);
        }
        return *this;
    }
    void Release() { Release(list); }
};

struct TESForm
{
    void* vtable;
    uint8_t unk08[0x08];
    uint32_t flags;      // 10
    uint8_t unk14[0x06];
    uint8_t formType;    // 1a
};

struct OutfitItem
{
    uint8_t unk00[0x68];
    TESForm* item;       // 68
};

struct TESNPC : TESForm
{
    uint8_t unk20[0x1e0];
    TESForm* defaultItem;      // 200
    uint8_t unk208[0xc7];
    uint8_t category;          // 2cf

    inline TESForm* GetItem(ExtraDataList* extra);
};

struct UIState
{
    uint8_t unk000[0xd28];
    void* selectedReference;   // d28
};

extern UIState* pPlayer;
extern float DAT_142c4b198;  // 0.01: percent to fraction
void PlayerCharacter_SetCurrentCommandTarget(UIState* state, bool keep);

int32_t ExtraDataList_GetAmmoCount(ExtraDataList* extra);
void ExtraDataList_SetAmmoCount(ExtraDataList* extra, int32_t count);
bool RemoveCountExtraData(ExtraDataList* extra);
void ExtraDataList_DuplicateExtraListForContainer(ExtraDataList* extra, ExtraDataList* source);
bool ExtraDataList_GetExtraFlag(ExtraDataList* extra, uint32_t type);
void ExtraDataList_SetExtraFlag(ExtraDataList* extra, uint32_t type, bool value);
void ExtraDataList_ClearListFor(ExtraDataList* extra, int32_t mode);
void ExtraDataList_SetScale(ExtraDataList* extra, float health);
void ExtraDataList_CreateInstanceData(ExtraDataList* extra, TESForm* base, bool value);
void ExtraDataList_SetOriginalReferenceHandle(ExtraDataList* extra, uint32_t* handle);
void ExtraDataList_SetContainerReferenceHandle(ExtraDataList* extra, uint32_t* handle);
OutfitItem* ExtraDataList_GetInstanceData(ExtraDataList* extra);

// The item this NPC's body contributes: the one recorded in the extra data, else the default.
inline TESForm* TESNPC::GetItem(ExtraDataList* extra)
{
    OutfitItem* outfit = ExtraDataList_GetInstanceData(extra);
    return outfit ? outfit->item : defaultItem;
}

class ObjectReference;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, ObjectReference* reference);
ContainerComponent* TESForm_GetFormComponent(TESForm* base, uint32_t type);

class ObjectReference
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
    virtual void AddChange(uint32_t changeFlags);

    uint8_t unk08[0x08];
    uint32_t flags;               // 10
    uint8_t unk14[0x14];
    uint32_t handleRefCount;      // 28 (low 10 bits)
    uint8_t unk2c[0xb4];
    TESForm* baseObject;          // e0
    uint8_t unke8[0x18];
    ExtraDataList* extraList;     // 100
    uint16_t healthPercent;       // 108

    bool IsPersistent() const { return ((flags >> 10) & 1) != 0; }

    void TESObjectREFR_AddInventoryItem(TESForm* item, ExtraDataPointer extra, int32_t count, void* unused0, void* unused1,
                       ObjectReference* source);
    void TESObjectREFR_AddReferenceItem(ObjectReference* reference, int32_t count);
};

void ObjectReference::TESObjectREFR_AddReferenceItem(ObjectReference* reference, int32_t count)
{
    if (!baseObject || !TESForm_GetFormComponent(baseObject, 0x544e4343) || !reference)
        return;

    if (reference == pPlayer->selectedReference)
        PlayerCharacter_SetCurrentCommandTarget(pPlayer, false);

    int32_t extraCount = ExtraDataList_GetAmmoCount(reference->extraList);
    if (extraCount)
    {
        ExtraDataList_SetAmmoCount(reference->extraList, 0);
        reference->AddChange(0x800);
    }
    extraCount *= count;
    AddChange(0x20);

    ExtraDataPointer extra;
    extra = reference->extraList;
    RemoveCountExtraData(extra.list);
    bool persistent = reference->IsPersistent();
    TESNPC* npc = reference->baseObject->formType == 0x2b ? static_cast<TESNPC*>(reference->baseObject) : 0;
    if (extra.list->head)
    {
        if (!persistent)
        {
            void* memory = AllocateDefaultAlignedBytes(0x28);
            ExtraDataPointer copy(memory ? ExtraDataList_ctor(memory) : 0);
            ExtraDataList_DuplicateExtraListForContainer(copy.list, extra.list);
            if (ExtraDataList_GetExtraFlag(extra.list, 0x20))
                ExtraDataList_SetExtraFlag(copy.list, 0x20, true);
            extra = copy;
            ExtraDataList_ClearListFor(extra.list, 0);
            copy.Release();
        }
        if (reference->baseObject->formType != 0x2c && !(npc && (npc->category == 10 || npc->category == 11)))
            ExtraDataList_SetScale(extra.list, reference->healthPercent * DAT_142c4b198);
        ExtraDataList_CreateInstanceData(extra.list, reference->baseObject, true);
    }
    if (persistent)
    {
        uint32_t referenceHandle;
        if (!(reference->handleRefCount & 0x3ff))
            referenceHandle = BSUntypedPointerHandle_hNull;
        else
            BSPointerHandleManagerInterface_CreateHandle(&referenceHandle, reference);
        ExtraDataList_SetOriginalReferenceHandle(extra.list, &referenceHandle);
        uint32_t containerHandle;
        if (!(handleRefCount & 0x3ff))
            containerHandle = BSUntypedPointerHandle_hNull;
        else
            BSPointerHandleManagerInterface_CreateHandle(&containerHandle, this);
        ExtraDataList_SetContainerReferenceHandle(reference->extraList, &containerHandle);
        reference->AddChange(0x400);
    }

    TESObjectREFR_AddInventoryItem(reference->baseObject, extra, count, 0, 0, reference);
    if (extraCount && npc)
    {
        TESObjectREFR_AddInventoryItem(npc->GetItem(extra.list), ExtraDataPointer(), extraCount, 0, 0, 0);
    }
    extra.Release();
}
}   // namespace f4m_1403f9380

// @f4 0x1403f9740
// TESObjectREFR::AddBoundObjectItem   tesobjectrefr.cpp:11638
namespace f4m_1403f9750 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock) throw();

// A reference-counted object with the count first (BSIntrusiveRefCounted) and a non-virtual destructor.
// src: reasoned name
void ExtraDataList_dtor(void* object) throw();

struct RefCountedObject {
    ~RefCountedObject() throw() { ExtraDataList_dtor(this); }

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    volatile long refCount;
};

// BSTSmartPointer<T, BSTIntrusivePolicy>.  src: modding community
struct ObjectPointer {
    ObjectPointer(const ObjectPointer& other) throw() : object(other.object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~ObjectPointer() throw()
    {
        RefCountedObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
            delete released;
    }

    RefCountedObject* object;
};

void* TESForm_GetFormComponent(void* container, uint32_t type) throw();

struct Owner;
void TESObjectREFR_AddInventoryItem(Owner* owner, void* target, ObjectPointer object, uint32_t count, void* extra, void* first,
                   void* second) throw();

// The owner's layout before +0xE0 is not known yet.
struct Owner {
    void* GetData() const { return *(void* const*)((const char*)this + 0xE0); }
};

// Hands the object on only when the owner's data has a 'CCNT' (four-character code, bytes C C N T) entry.
void TESObjectREFR_AddBoundObjectItem(Owner* owner, void* target, ObjectPointer object, uint32_t count, void* extra)
{
    void* data = owner->GetData();
    if (data && TESForm_GetFormComponent(data, 'TNCC'))
        TESObjectREFR_AddInventoryItem(owner, target, object, count, extra, 0, 0);
}
}   // namespace f4m_1403f9750

// @f4 0x1403faf60
// TESObjectREFR::AddWornItem   tesobjectrefr.cpp:11526
namespace f4m_1403faf70 {
struct MemoryManager;
struct BoundObject;
struct InventoryList;
struct ContainerComponent;
struct Container;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Reference-counted extra data attached to an inventory stack.
struct ExtraDataList
{
    volatile long refCount;
};

void ExtraDataList_dtor(ExtraDataList* extra);

// Owning pointer to extra data.
struct ExtraDataPointer
{
    ExtraDataList* list;

    ExtraDataPointer(const ExtraDataPointer& other) : list(other.list)
    {
        if (list)
            _InterlockedIncrement(&list->refCount);
    }
    void Release()
    {
        ExtraDataList* current = list;
        if (current && _InterlockedExchangeAdd(&current->refCount, -1) - 1 == 0)
        {
            ExtraDataList_dtor(current);
            FreeMemory(current);
        }
    }
};

int32_t BGSInventoryList_GetCount(InventoryList* inventory, BoundObject* item);
ContainerComponent* TESForm_GetFormComponent(Container* container, uint32_t type);
int32_t TESContainer_GetObjectCount(ContainerComponent* component, BoundObject* item);
void BGSInventoryList_EquipItem(InventoryList* inventory, BoundObject* item, int32_t count, ExtraDataList* extra,
                   int32_t source, bool silent);

// Reference that owns an inventory or, before the inventory exists, a base container.
class ObjectReference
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
    virtual void Unk2E();
    virtual void Unk2F();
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
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void InitInventoryFromContainer(ContainerComponent* component);

    char unk08[0xd8];
    Container* baseContainer;
    char unke8[0x10];
    InventoryList* inventory;

    void TESObjectREFR_AddInventoryItem(BoundObject* item, ExtraDataPointer extra, int32_t count, void* unused0, void* unused1,
                       void* unused2);
    bool TESObjectREFR_AddWornItem(BoundObject* item, ExtraDataPointer extra, int32_t count, bool silent, int32_t source);
};

// Adds the item to the inventory; when the inventory is first created from the base container the items are
// added through it.
bool ObjectReference::TESObjectREFR_AddWornItem(BoundObject* item, ExtraDataPointer extra, int32_t count, bool silent,
                                    int32_t source)
{
    bool added = false;
    int32_t found = 0;
    if (item)
    {
        if (inventory)
        {
            found = BGSInventoryList_GetCount(inventory, item);
        }
        else if (baseContainer)
        {
            ContainerComponent* component = TESForm_GetFormComponent(baseContainer, 0x544e4343);
            if (component)
                found = TESContainer_GetObjectCount(component, item);
        }
    }
    if (!found)
        TESObjectREFR_AddInventoryItem(item, extra, count, 0, 0, 0);
    if (!inventory && baseContainer)
    {
        ContainerComponent* component = TESForm_GetFormComponent(baseContainer, 0x544e4343);
        if (component)
            InitInventoryFromContainer(component);
    }
    if (inventory)
    {
        BGSInventoryList_EquipItem(inventory, item, count, extra.list, source, silent);
        added = true;
    }
    extra.Release();
    return added;
}
}   // namespace f4m_1403faf70

// @f4 0x1403fb0f0
// TESObjectREFR::WearingObject   tesobjectrefr.cpp:19116
namespace f4m_1403fb100 {
struct Inner {
    uint8_t pad[1];
};

struct Query {
    void* key;
    int result;
    int extra;
};

struct Owner {
    uint8_t data[0xf8];
};

struct Holder {
    uint8_t pad[0x58];
    uint8_t member58[0x20];
    uint8_t lock78[1];
};

struct Object {
    uint8_t pad0[0xf8];
    Holder* holder;
    bool TESObjectREFR_WearingObject(void* key, uint32_t* out);
};

void BSReadWriteLock_LockForRead(void*);
void BSTArray_ForEach(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

bool Object::TESObjectREFR_WearingObject(void* key, uint32_t* out)
{
    Query q;
    q.result = -1;
    q.key = key;
    Holder* __restrict h = this->holder;
    (&q.extra)[0] = 0;
    if (h) {
        Query* qp;
        qp = &q;
        auto t1 = (uint8_t*)h;
        void* lock = (t1) + 0x78;
        BSReadWriteLock_LockForRead(lock);
        BSTArray_ForEach(((uint8_t*)h) + 0x58, &qp);
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
    uint32_t r;
    r = q.result;
    if (out) {
        if (r != -1) {
            *out = r;
        }
    }
    return r != -1;
}
}   // namespace f4m_1403fb100

// @f4 0x1403fb370
// TESObjectREFR::RegisterInventoryEventSink   tesobjectrefr.cpp:2665
namespace f4m_1403fb380 {
extern "C" void* TESForm_GetFormComponent(void* self, uint32_t type);
extern "C" void BSTEventSource_RegisterSink_2(void* self, void* param);

struct FUN_1403f0390_Struct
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
};

extern "C" void TESObjectREFR_RegisterInventoryEventSink(FUN_1403f0390_Struct* self, void* param_rdx)
{
    if (self->unkF8 == 0)
    {
        void* obj = (void*)self->unkE0;
        if (obj != nullptr)
        {
            void* result = TESForm_GetFormComponent(obj, 0x544e4343);
            if (result != nullptr)
            {
                void** vtable = (void**)self->unk00;
                typedef void (*FUN_VTABLE_FUNC)(void*, void*);
                FUN_VTABLE_FUNC func = (FUN_VTABLE_FUNC)vtable[0xA7];
                func(self, result);
            }
        }
    }

    void* target = (void*)self->unkF8;
    if (target != nullptr)
    {
        BSTEventSource_RegisterSink_2(target, param_rdx);
    }
}
}   // namespace f4m_1403fb380

// @f4 0x1403fb5e0
// TESObjectREFR::GetInventoryItemCount   tesobjectrefr.cpp:19706
namespace f4m_1403fb5f0 {
// Stand-in for the object whose 0x68 member is read.
struct SubObj68 {
    char pad[0x68];
    uint32_t value;
};

// Stand-in for the object whose 0x10 member is read.
struct SubObj10 {
    char pad[0x10];
    uint32_t value;
};

// Stand-in for the enclosing object with member pointers at 0xe0 and 0xf8.
struct OuterObj {
    char pad0[0xe0];
    void* field_e0;
    char pad1[0x10];
    void* field_f8;
};

extern "C" void* TESForm_GetFormComponent(void* obj, uint32_t key);

int TESObjectREFR_GetInventoryItemCount(OuterObj* obj) {
    SubObj68* first = (SubObj68*)obj->field_f8;
    if (first) {
        return (int)first->value;
    }
    void* second = obj->field_e0;
    if (second) {
        SubObj10* found = (SubObj10*)TESForm_GetFormComponent(second, 0x544e4343u);
        if (found) {
            return (int)found->value;
        }
    }
    return 0;
}
}   // namespace f4m_1403fb5f0

// @f4 0x1403fb630
// TESObjectREFR::CanUnequipObject   tesobjectrefr.cpp:18463
namespace f4m_1403fb640 {
// Intrusive reference-counted object: vtable at +0, reference count at +8.
struct RefCounted {
    void (**vtbl)(RefCounted*, int);
    long refCount;
};

// Temporary filled by the lookup helper: a counted reference plus a result and a success flag.
struct PendingRef {
    uint64_t reserved;
    RefCounted* ref;
    int32_t result;
    bool done;
};

bool TESContainer_ContainerCanHoldForm(RefCounted* ref);
int32_t BGSEquipType_GetEquipSlotIndex(RefCounted** slot, void* ctx);
void BGSObjectInstance_ctor(PendingRef* pending, RefCounted** slot);
void TESObjectREFR_ForEachEquippedItem(void* out, PendingRef* pending);

bool TESObjectREFR_CanUnequipObject(void* out, RefCounted** slot, void* ctx)
{
    RefCounted* ref = *slot;
    bool ok = ref != nullptr;
    if (ok && TESContainer_ContainerCanHoldForm(ref)) {
        int32_t result = BGSEquipType_GetEquipSlotIndex(slot, ctx);
        PendingRef pending;
        BGSObjectInstance_ctor(&pending, slot);
        pending.result = result;
        pending.done = true;
        TESObjectREFR_ForEachEquippedItem(out, &pending);

        ok = pending.done;
        RefCounted* held = pending.ref;
        if (held != nullptr && _InterlockedDecrement(&held->refCount) == 0)
            held->vtbl[0](held, 1);
    }
    return ok;
}
}   // namespace f4m_1403fb640

// @f4 0x1403fb6e0
// TESObjectREFR::IsObjectStackEquipped   tesobjectrefr.cpp:18506
namespace f4m_1403fb6f0 {
uint64_t TESObjectREFR_ForEachEquippedItem_2(uint64_t, uint64_t);

uint32_t TESObjectREFR_IsObjectStackEquipped(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint8_t value3;
    };
    LocalHelperState1 localState1;
    localState1.value1 = arg2;
    localState1.value2 = static_cast<uint32_t>(arg3);
    localState1.value3 = 0;
    TESObjectREFR_ForEachEquippedItem_2(arg1, reinterpret_cast<uintptr_t>(&localState1));
    const uint8_t value5 = localState1.value3;
    return static_cast<uint32_t>(value5);
}
}   // namespace f4m_1403fb6f0

// @f4 0x1403fb8a0
// TESObjectREFR::SendContainerChangedEvent   tesobjectrefr.cpp:18582
namespace f4m_1403fb8b0 {
extern "C" void ExtraDataList_GetUniqueID(void* self, uint16_t* id, uint32_t* count);
extern "C" uint64_t ExtraDataList_GetOriginalReferenceHandle(void* self, void* out);
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_2(uint64_t handle, void* out);

struct ResolvedSmartPtr {
    void* ptr;
    inline void* get() const { return ptr; }
};

struct BigVTable {
    char gap[0x398];
    void (*Send)(void* self, void* oldContainer, void* newContainer, void* base,
                 int count, uint32_t formId, uint16_t uniqueId);
};

// src: PC_PDB_2019 0x1403fb8b0
void TESObjectREFR_SendContainerChangedEvent(void* self, void* extra, void* oldContainer, void* newContainer,
                   void* base, int count)
{
    uint16_t uniqueId = 0;
    uint32_t extraCount;
    uint32_t handleOut;
    ResolvedSmartPtr resolved;
    uint32_t formId = 0;

    if (extra) {
        extraCount = 0;
        ExtraDataList_GetUniqueID(extra, &uniqueId, &extraCount);
        uint64_t handle = ExtraDataList_GetOriginalReferenceHandle(extra, &handleOut);
        resolved.ptr = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_2(handle, &resolved);
        void* originalRef = resolved.get();
        if (originalRef) {
            formId = *(uint32_t*)((char*)originalRef + 0x14);
            void* obj = (char*)originalRef + 0x20;
            long* counter = (long*)((char*)obj + 8);
            long previous = _InterlockedExchangeAdd(counter, -1);
            if (((previous - 1) & 0x3ff) == 0) {
                void** vt = *(void***)obj;
                ((void (__stdcall*)(void*))vt[1])(obj);
            }
        }
    }

    BigVTable* vt = *(BigVTable**)self;
    vt->Send(self, oldContainer, newContainer, base, count, formId, uniqueId);
}
}   // namespace f4m_1403fb8b0

// @f4 0x1403fb9e0
// TESObjectREFR::AddTemporaryInventoryItem   tesobjectrefr.cpp:18628
namespace f4m_1403fb9f0 {
class TESForm;
class TESContainer;
class BGSInventoryList;
class HandleManager;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : iBits(arRhs.iBits) {}

    unsigned int iBits;   // 0x0
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

extern ObjectRefHandle BSUntypedPointerHandle_hNull;   // the null handle

class BGSInventoryItem {
public:
    class StackDataCompareFunctor {
    public:
        virtual bool CompareData(const void* apStack);
    };

    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor(bool abShouldSplitStacks, bool abTransferEquipped) : bShouldSplitStacks(abShouldSplitStacks), bTransferEquippedToSplitStack(abTransferEquipped) {}
        virtual void WriteDataImpl(void* apStack);

        bool bShouldSplitStacks;              // 0x8
        bool bTransferEquippedToSplitStack;   // 0x9
    };

    class CheckStackIDFunctor : public StackDataCompareFunctor {
    public:
        CheckStackIDFunctor(unsigned int auiTargetIndex) : uiTargetIndex(auiTargetIndex) {}
        virtual bool CompareData(const void* apStack);

        unsigned int uiTargetIndex;   // 0x8
    };

    class SetFlagFunctor : public StackDataWriteFunctor {
    public:
        SetFlagFunctor(unsigned int auiFlag, bool abSet) : StackDataWriteFunctor(true, false), uiFlag(auiFlag), bSetFlag(abSet) {}
        virtual void WriteDataImpl(void* apStack);

        unsigned int uiFlag;   // 0x10
        bool bSetFlag;         // 0x14
    };

    bool FindAndWriteStackData(StackDataCompareFunctor& arCompare, StackDataWriteFunctor& arWrite, bool abSplit, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner);
};

class BGSInventoryList {
public:
    void AddItem(const BGSInventoryItem& arItem);
};

void* TESForm_GetFormComponent(TESForm* apForm, unsigned int auiType);   // TESForm::GetFormComponent

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void InitInventoryIfRequired(TESContainer* apContainer);   // slot 167 (+0x538)

    void AddTemporaryInventoryItem(BGSInventoryItem& arItem);
    bool HasHandle() const { return (uiHandleRefCount & 0x3ff) != 0; }
    ObjectRefHandle GetHandle()
    {
        if (!this || HasHandle()) {
            ObjectRefHandle hNew = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
            return hNew;
        }
        return BSUntypedPointerHandle_hNull;
    }

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    void* pHandleRefVtable;   // 0x20 (BSHandleRefObject)
    unsigned int uiHandleRefCount;   // 0x28
    unsigned int uiUnk2C;   // 0x2c
    uint64_t uiUnk30[22];   // 0x30
    TESForm* pBaseObject;   // 0xe0 (data.objectReference)
    uint64_t uiUnkE8;   // 0xe8
    uint64_t uiUnkF0;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;   // PlayerCharacter singleton

// src: PC_PDB_2019 0x1403fb9f0
void TESObjectREFR::AddTemporaryInventoryItem(BGSInventoryItem& arItem)
{
    BGSInventoryItem::CheckStackIDFunctor kCompare(0);
    BGSInventoryItem::SetFlagFunctor kWrite(5, true);
    arItem.FindAndWriteStackData(kCompare, kWrite, false, this == TESObjectREFR_pPlayerRefr ? GetHandle() : BSUntypedPointerHandle_hNull);
    if (!pInventoryList && pBaseObject) {
        TESContainer* pContainer = static_cast<TESContainer*>(TESForm_GetFormComponent(pBaseObject, 0x544e4343));
        if (pContainer)
            InitInventoryIfRequired(pContainer);
    }
    if (pInventoryList)
        pInventoryList->AddItem(arItem);
}
}   // namespace f4m_1403fb9f0

// @f4 0x1403fc9f0
// TESObjectREFR::CopyInventoryList   tesobjectrefr.cpp:18381
namespace f4m_1403fca00 {
struct BSReadWriteLock
{
    uint32_t writerThread;
    uint32_t lockValue;

    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

struct ReadLockScope
{
    BSReadWriteLock* lock;
};

struct InventoryItem
{
    void* object;
    void* stackData;

    bool BGSInventoryItem_IsEquipped(bool arg);
};

struct InventoryVisitor
{
    void BGSInventoryList_AddItem(InventoryItem* item);
};

struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        InventoryItem* ptr;

        iterator(InventoryItem* p) : ptr(p) {}
        InventoryItem& operator*() const { return *ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin()
    {
        InventoryItem* first = 0;
        if (size)
            first = static_cast<InventoryItem*>(data);
        return iterator(first);
    }
    iterator end()
    {
        InventoryItem* last = 0;
        if (size)
            last = static_cast<InventoryItem*>(data) + size;
        return iterator(last);
    }
};

struct InventoryList
{
    uint8_t unk00[0x58];
    InventoryItemArray items;
    uint64_t unk70;
    BSReadWriteLock lock;
};

struct VisitContext
{
    bool includeAll;
    InventoryVisitor* visitor;
};

struct ChangesVisit
{
    void* unk00;
    VisitContext* context;
};

void* BGSInventoryItem_GetScratchItem();

struct ContainerChanges
{
    void TESContainer_ForEachContainerObject_2(ChangesVisit& visit);
};

struct ExtraList
{
    ContainerChanges* TESForm_GetFormComponent(uint32_t type);
};

struct InventoryOwner
{
    uint8_t unk00[0xe0];
    ExtraList* extraList;
    uint8_t unkE8[0x10];
    InventoryList* inventory;

    void TESObjectREFR_CopyInventoryList(InventoryVisitor* visitor, bool includeAll);
};

void InventoryOwner::TESObjectREFR_CopyInventoryList(InventoryVisitor* visitor, bool includeAll)
{
    VisitContext context;
    context.visitor = visitor;
    context.includeAll = includeAll;
    InventoryList* list = inventory;
    if (list)
    {
        ReadLockScope scope = { &list->lock };
        scope.lock->BSReadWriteLock_LockForRead();
        for (InventoryItem& item : list->items)
        {
            if (context.includeAll || !item.BGSInventoryItem_IsEquipped(false))
                context.visitor->BGSInventoryList_AddItem(&item);
        }
        if (scope.lock)
            scope.lock->BSReadWriteLock_UnlockRead();
    }
    else if (extraList)
    {
        ContainerChanges* changes = extraList->TESForm_GetFormComponent(0x544e4343);
        if (changes)
        {
            ChangesVisit visit = { BGSInventoryItem_GetScratchItem(), &context };
            changes->TESContainer_ForEachContainerObject_2(visit);
        }
    }
}
}   // namespace f4m_1403fca00

// @f4 0x1403fcaf0
// TESObjectREFR::CopyInventoryList   tesobjectrefr.cpp:18393
namespace f4m_1403fcb00 {
extern "C" void* TESForm_GetFormComponent(void* self, uint32_t type);
extern "C" void BGSInventoryList_Clear(void* self);
extern "C" void TESObjectREFR_CopyInventoryList(void* self, void* a, uint8_t b);

struct Cls_1403fcb00 {
    uint8_t unk00[0xe0];
    void* unk_e0;
    uint8_t unk_e8[0x10];
    void* unk_f8;
};

extern "C" void TESObjectREFR_CopyInventoryList_2(void* self, Cls_1403fcb00* obj, uint8_t a, uint8_t b)
{
    if (obj == nullptr) {
        return;
    }
    if (obj->unk_f8 == nullptr && obj->unk_e0 != nullptr) {
        void* r = TESForm_GetFormComponent(obj->unk_e0, 0x544e4343U);
        if (r != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xa7])(obj, r);
        }
    }
    void* p = obj->unk_f8;
    if (p != nullptr) {
        if (a != 0) {
            BGSInventoryList_Clear(p);
        }
        TESObjectREFR_CopyInventoryList(self, obj->unk_f8, b);
    }
}
}   // namespace f4m_1403fcb00

// @f4 0x1403fcba0
// TESObjectREFR::AddCalcedObjectsToInventory   tesobjectrefr.cpp:16847
namespace f4m_1403fcbb0 {
struct CALCED_OBJECT
{
    uint8_t unknown000[0x58];
};

namespace BSContainer
{
    enum ForEachResult
    {
    };
}

struct AddCalcedObjectToInventoryFunctor
{
    BSContainer::ForEachResult operator()(const CALCED_OBJECT& object);

    void* unknown000;
    void* unknown008;
    uint8_t unknown010;
};

struct ObjectList
{
    uint8_t unknown000[0x8];
    CALCED_OBJECT* objects;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void TESObjectREFR_AddCalcedObjectsToInventory(void* data, const ObjectList* list, uint8_t flag, void* context)
{
    AddCalcedObjectToInventoryFunctor functor;
    uint32_t count = list->count;
    CALCED_OBJECT* ending = 0;
    functor.unknown000 = data;
    functor.unknown008 = context;
    functor.unknown010 = flag;
    CALCED_OBJECT* beginning = 0;
    if (count != 0)
    {
        beginning = list->objects;
        ending = beginning + count;
    }
    for (CALCED_OBJECT* object = beginning; object != ending; ++object)
    {
        if (functor(*object) != (BSContainer::ForEachResult)1)
            break;
    }
}
}   // namespace f4m_1403fcbb0

// @f4 0x1403fd7b0
// TESObjectREFR::InitInventoryIfRequired   tesobjectrefr.cpp:17352
namespace f4m_1403fd7c0 {
class BGSKeyword;
class TESNPC;
class TBO_InstanceData;
class BGSInventoryList;
class LOADED_REF_DATA;
class TESBoundObject;
class TESContainer;

enum ENUM_FORM_ID {
    kFORM_ID_MISC = 0x1d
};

template <class T> class BSScrapArray;

// A component's keyword list: the count is all this function reads.
struct BGSKeywordForm {
    void* vtbl;           // +0x00
    void* pad08;          // +0x08
    BGSKeyword** pKeywords; // +0x10
    uint32_t uiNumKeywords; // +0x18
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:

    void* pSourceFiles;   // +0x08
    uint32_t iFormFlags;  // +0x10
    uint32_t iFormID;     // +0x14
    uint16_t sInGameFormFlags; // +0x18
    uint8_t cFormType;    // +0x1a
};

struct ContainerObject {
    int32_t iCount;           // +0x00
    TESBoundObject* pObj;     // +0x08
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectA; // +0x08
    uint32_t uiNumContainerObjects;      // +0x10
};

// TESForm::GetFormComponent (not in the shared symbol map yet)
BaseFormComponent* TESForm_GetFormComponent(const TESForm* apForm, uint32_t auiComponentType);

class TESBoundObject : public TESForm {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    void* pTemplateData;      // +0x1f8 (weapon/armor object template)
};

struct TBO_InstanceData_Keywords {
    void* vtbl;               // +0x00
    void* pad08;              // +0x08
    uint32_t uiNumKeywords;   // +0x10
};

class TBO_InstanceData {
public:
    void* vtbl;                         // +0x00
    void* pad08;                        // +0x08
    TBO_InstanceData_Keywords* pKeywordData; // +0x10
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
    class TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abAllowSelf) const;
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};
struct BSTSmartPointerIntrusiveRefCount;

enum CELL_STATE {
    CS_NOT_LOADED = 0
};

class TESObjectCELL {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    CELL_STATE GetCellState() const { return (CELL_STATE)cCellState; }

    uint8_t cCellState;   // +0x44
};

__declspec(align(16)) struct NiPoint3A { float x, y, z, w; };

struct OBJ_REFR {
    NiPoint3A Angle;               // +0x00
    NiPoint3A Location;            // +0x10
    TESBoundObject* pObjectReference; // +0x20
};

class TESObjectREFR : public TESForm {
public:
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void Unk_8C();
    virtual void Unk_8D();
    virtual void Unk_8E();
    virtual void Unk_8F();
    virtual void Unk_90();
    virtual void Unk_91();
    virtual void Unk_92();
    virtual void Unk_93();
    virtual void Unk_94();
    virtual void Unk_95();
    virtual void Unk_96();
    virtual void Unk_97();
    virtual void Unk_98();
    virtual void Unk_99();
    virtual void Unk_9A();
    virtual void Unk_9B();
    virtual void Unk_9C();
    virtual void Unk_9D();
    virtual void Unk_9E();
    virtual void Unk_9F();
    virtual void Unk_A0();
    virtual void Unk_A1();
    virtual void Unk_A2();
    virtual void Unk_A3();
    virtual void Unk_A4();
    virtual void Unk_A5();
    virtual void Unk_A6();
    virtual void ResetInventory(TESContainer* apContainer); // slot 0xa7

    bool InitInventoryIfRequired(bool abIgnoreContainerExtraData);
    void RemoveAllOutfitItems();
    void InitLeveledItems();
    void InitFromContainerExtra();
    void InitScripts();
    uint32_t GetKeywordItemCount(const BGSKeyword* apKeyword, ENUM_FORM_ID aeType, bool abIncludeEquipped, BSScrapArray<TESForm*>* apList) const;

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    TESObjectCELL* pParentCell;    // +0xb8
    OBJ_REFR data;                 // +0xc0
    LOADED_REF_DATA* pLoadedData;  // +0xf0
    BGSInventoryList* pInventoryList; // +0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // +0x100
    uint16_t usRefScale;  // +0x108
    uint8_t eModelState;  // +0x10a
    bool bPredestroyed;   // +0x10b
};

class Actor : public TESObjectREFR {
public:
    TESNPC* GetNPC() const;

    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    bool GetBoolBit12() const { return (uiBoolBits >> 12) & 1; }

    uint32_t uiBoolBits;  // +0x440
};

class TESNPC {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    void* pPowerArmorFurniture; // +0x2a8
};

// PowerArmor::GetFrameKeyword and PowerArmor::GetBatteryKeyword (not in the shared symbol map yet)
BGSKeyword* PowerArmor_GetFrameKeyword();
BGSKeyword* PowerArmor_GetLinkedFurnitureKeyword();

namespace PowerArmor {
    void SwitchToPowerArmor(Actor& arActor, TESObjectREFR* apFurniture, bool abAnimate);
}

// src: PC_PDB_2019 0x1403fd7c0
bool TESObjectREFR::InitInventoryIfRequired(bool abIgnoreContainerExtraData)
{
    bool bInit = false;
    TESContainer* pContainer = 0;
    if (data.pObjectReference)
        pContainer = (TESContainer*)TESForm_GetFormComponent(data.pObjectReference, 0x544e4343);
    Actor* pActor = cFormType == 0x41 ? (Actor*)this : 0;
    if (pContainer) {
        ContainerObject** pEntries = pContainer->pContainerObjectA;
        uint32_t uiCount = pContainer->uiNumContainerObjects;
        // A qualifying entry ends the scan by moving the index past the end.
        for (uint32_t i = 0; i < uiCount; ++i) {
            ContainerObject* pEntry = pEntries[i];
            if (pEntry && pEntry->pObj) {
                BGSKeywordForm* pKeywords;
                if (pEntry->pObj->cFormType == 0x38) {
                    bInit = true;
                    i = uiCount;
                } else if ((pKeywords = (BGSKeywordForm*)TESForm_GetFormComponent(pEntry->pObj, 0x544a424f)) != 0 && pKeywords->uiNumKeywords) {
                    bInit = true;
                    i = uiCount;
                } else if (!bInit && pEntry->pObj->cFormType == 0x2b) {
                    bInit = pEntry->pObj->pTemplateData != 0;
                }
            }
        }

        if (pActor) {
            if (!pActor->GetBoolBit12()) {
                RemoveAllOutfitItems();
                bool bAttached = false;
                if (pParentCell) {
                    switch (pParentCell->GetCellState()) {
                    case 2: case 3: case 4: case 7: case 8:
                        bAttached = true;
                        break;
                    }
                }
                if (bAttached) {
                    bInit = true;
                } else if (!bInit) {
                    TBO_InstanceData* pInstance = spExtraList->GetInstanceData();
                    if (pInstance)
                        bInit = pInstance->pKeywordData && pInstance->pKeywordData->uiNumKeywords;
                }
            }
        }

        if (bInit) {
            if (!pInventoryList && data.pObjectReference) {
                TESContainer* pBaseContainer = (TESContainer*)TESForm_GetFormComponent(data.pObjectReference, 0x544e4343);
                if (pBaseContainer)
                    ResetInventory(pBaseContainer);
            }
            InitLeveledItems();
            if (!abIgnoreContainerExtraData)
                InitFromContainerExtra();
            InitScripts();
        }

        if (pActor && pActor->GetNPC() && pActor->GetNPC()->pPowerArmorFurniture) {
            if (!GetKeywordItemCount(PowerArmor_GetFrameKeyword(), kFORM_ID_MISC, true, 0) &&
                !spExtraList->GetLinkedRef(PowerArmor_GetLinkedFurnitureKeyword(), true))
                PowerArmor::SwitchToPowerArmor(*pActor, 0, false);
        }
    }
    return bInit;
}
}   // namespace f4m_1403fd7c0

// @f4 0x1403fdab0
// TESObjectREFR::InitWorn   tesobjectrefr.cpp:18341
namespace f4m_1403fdac0 {
struct InventoryVisitorState {
    void* reference;
    void* callbackContext;
    uint32_t itemFlags;
    uint32_t formType;
    void* currentForm;
    bool matched;
    bool handled;
};

struct BaseContainerVisitor {
    void* entry;
    InventoryVisitorState* state;
};

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
bool BSTArray_ForEach_3(void* entries, InventoryVisitorState* state);
void* TESForm_GetFormComponent(void* baseForm, uint32_t componentId);
void* BGSInventoryItem_GetScratchItem();
bool TESContainer_ForEachContainerObject_3(void* container, BaseContainerVisitor* visitor);

// src: REASONED visits live inventory entries or falls back to the base container.
void VisitReferenceInventoryEntries(unsigned char* reference, void* callbackContext) {
    unsigned char* inventory = *reinterpret_cast<unsigned char**>(reference + 0xF8);
    InventoryVisitorState state = {reference, callbackContext, 0, 0, nullptr, false, false};
    if (inventory) {
        BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(inventory + 0x78);
        BSReadWriteLock_LockForRead(lock);
        BSTArray_ForEach_3(inventory + 0x58, &state);
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    } else {
        void* baseForm = *reinterpret_cast<void**>(reference + 0xE0);
        if (baseForm) {
            const uint32_t containerComponent = 0x544E4343;  // CCNT
            void* container = TESForm_GetFormComponent(baseForm, containerComponent);
            if (container) {
                BaseContainerVisitor visitor = {BGSInventoryItem_GetScratchItem(), &state};
                TESContainer_ForEachContainerObject_3(container, &visitor);
            }
        }
    }
}
}   // namespace f4m_1403fdac0

// @f4 0x1403fdb70
// TESObjectREFR::InitFavorites   tesobjectrefr.cpp:18352
namespace f4m_1403fdb80 {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct EntryVisitor
{
	void* owner;
	void* target;
	uint32_t flags;
	uint32_t formType;
	void* current;
	bool active;
	bool handled;
};

struct EntryList
{
	uint8_t unk00[0x58];
	uint8_t entries[0x20];
	uint8_t lock[0x8];
};

struct ComponentContext
{
	void* data;
	EntryVisitor* visitor;
};

struct EntryOwner
{
	uint8_t unk00[0xe0];
	void* container;
	uint8_t unk08[0x10];
	EntryList* extraList;
};

uint32_t BSTArray_ForEach_3(void* entries, EntryVisitor* visitor);
void* TESForm_GetFormComponent(void* container, uint32_t signature);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_3(void* component, ComponentContext* context);

// Visits the owner's entries: from its extra list under the list's lock, or from its container component.
void TESObjectREFR_InitFavorites(EntryOwner* owner, void* target, uint32_t flags)
{
	EntryVisitor visitor = { owner, target, flags, 0, NULL, true, false };
	EntryList* list = owner->extraList;
	if (list)
	{
		void* lock = list->lock;
		BSReadWriteLock_LockForRead(lock);
		BSTArray_ForEach_3(list->entries, &visitor);
		if (lock)
			BSReadWriteLock_UnlockRead(lock);
		return;
	}
	if (!owner->container)
		return;
	void* component = TESForm_GetFormComponent(owner->container, 'TNCC');
	if (!component)
		return;
	ComponentContext context = { BGSInventoryItem_GetScratchItem(), &visitor };
	TESContainer_ForEachContainerObject_3(component, &context);
}
}   // namespace f4m_1403fdb80

// @f4 0x1403fdc30
// TESObjectREFR::GetCalcLevel   tesobjectrefr.cpp:16990
namespace f4m_1403fdc40 {
struct TESObjectREFR;
struct Object2;

struct TESObjectREFR
{
    bool pad0[0x1a];
    int8_t m1a; // +0x1a
    uint8_t pad1b[0xc5];
    void* me0; // +0xe0
    TESObjectREFR(const TESObjectREFR& rhs_) : m1a((&rhs_.m1a)[0]) { memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad1b, (&rhs_.pad1b)[0], sizeof(pad1b)); }
    TESObjectREFR() {}
};

struct Object2
{
    uint32_t pad0[0x1a];
    unsigned char m68; // +0x68
};

void TESActorBaseData_GetLevel(void*, void*, void*);
void TESObjectREFR_GetCalcLevel(void*, unsigned char);

template<class T> inline T QLoad(const T& v) { return v;
}

void TESObjectREFR_GetCalcLevel_2(TESObjectREFR* apThis, void* apArg1)
{
    Object2* value = (((&apThis->m1a)[0] == 0x41 ? apThis : 0) != 0) ? ((Object2*)QLoad(apThis->me0)) : 0;
    if (value != 0)
    {
        TESActorBaseData_GetLevel(&value->m68, apArg1, apThis);
        return;
    }
    TESObjectREFR_GetCalcLevel(apThis, 1);
}
}   // namespace f4m_1403fdc40

// @f4 0x1403fdf30
// TESObjectREFR::GetInventoryItemAt   tesobjectrefr.cpp:17263
namespace f4m_1403fdf40 {
uint64_t TESObjectREFR_GetInventoryItemAt(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf8);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x68);
        if (!(static_cast<uint32_t>(arg2) >= value2)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x58);
            return ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) << 4) + value3);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1403fdf40

// @f4 0x1403fdf60
// TESObjectREFR::GetInventoryItem   tesobjectrefr.cpp:17271
namespace f4m_1403fdf70 {
extern "C" uint32_t BGSInventoryList_FindItemIndex(void* container);

// One 16-byte entry of the container's array.  src: reasoned name
struct Entry
{
    uint64_t m_uiA;  // 0x00
    uint64_t m_uiB;  // 0x08
};

// The container that owns the entry array.  src: reasoned name
struct Container
{
    uint8_t m_auGap00[0x58];
    Entry* m_pEntries;   // 0x58
    uint8_t m_auGap60[8];
    uint32_t m_uiCount;  // 0x68
};

// The object that refers to the container.  src: reasoned name
struct Owner
{
    uint8_t m_auGap00[0xf8];
    Container* m_pContainer;  // 0xf8
};

// src: reasoned name — resolves an index and returns the matching entry.
Entry* TESObjectREFR_GetInventoryItem(Owner* self)
{
    if (self->m_pContainer != NULL)
    {
        uint32_t index = BGSInventoryList_FindItemIndex(self->m_pContainer);
        if (index < self->m_pContainer->m_uiCount)
            return &self->m_pContainer->m_pEntries[index];
    }

    return NULL;
}
}   // namespace f4m_1403fdf70

// @f4 0x1403fdfb0
// TESObjectREFR::GetInventoryItemStack   tesobjectrefr.cpp:17279
namespace f4m_1403fdfc0 {
extern "C" int BGSInventoryList_FindItemIndex(void* self, void* arg);
extern "C" int BGSInventoryItem_GetInstanceDataStack(void* self, void* arg);

struct Cls_1403fdfc0 {
    uint8_t unk00[0xf8];
    void* unk_f8;
};

struct Vtbl_1403fdfc0 {
    uint8_t unk00[0x170];
    bool (*fn170)(void*);
};

struct Cls_1403fdfc0_b {
    uint8_t unk00[0x58];
    void* unk58;
    uint8_t unk60[8];
    uint32_t unk68;
};

extern "C" int TESObjectREFR_GetInventoryItemStack(Cls_1403fdfc0* self, void** arg)
{
    void* rcx = arg[0];
    if (rcx != nullptr) {
        Vtbl_1403fdfc0* vtbl = *reinterpret_cast<Vtbl_1403fdfc0**>(rcx);
        if (vtbl->fn170(rcx)) {
            void* p = self->unk_f8;
            if (p != nullptr) {
                int idx = BGSInventoryList_FindItemIndex(p, arg[0]);
                Cls_1403fdfc0_b* b = static_cast<Cls_1403fdfc0_b*>(self->unk_f8);
                if (static_cast<uint32_t>(idx) < b->unk68) {
                    void* slot = reinterpret_cast<uint8_t*>(b->unk58) + (static_cast<uint64_t>(static_cast<uint32_t>(idx)) << 4);
                    if (slot != nullptr) {
                        return BGSInventoryItem_GetInstanceDataStack(slot, arg[1]);
                    }
                }
            }
        }
    }
    return -1;
}
}   // namespace f4m_1403fdfc0

// @f4 0x1403fe030
// TESObjectREFR::HasInventoryItem   tesobjectrefr.cpp:17293
namespace f4m_1403fe040 {
// src: RTTI
class TESForm;
// src: RTTI
class TESObject;

// src: PC_PDB_2019 0x14014eff0
class TESContainer
{
public:
    bool HasObject(TESObject* object) const;  // src: PC_PDB_2019 0x14014eff0
};

TESContainer* TESForm_GetFormComponent(TESForm*, unsigned int);

// src: PC_PDB_2019 BGSObjectInstance
class BGSObjectInstance
{
public:
    TESForm* pObject;
    void* spInstanceData;
};

// src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR
{
    char pad_0[0x20];
    TESForm* pObjectReference;
    char pad_28[8];
};

// src: PC_PDB_2019 0x1403fdfc0
class TESObjectREFR
{
public:
    unsigned int GetInventoryItemStack(const BGSObjectInstance& arObject) const;  // src: PC_PDB_2019 0x1403fdfc0
    bool HasInventoryItem(const BGSObjectInstance& arObject) const;

    char pad_0[0xc0];
    OBJ_REFR data;
    char pad_f0[8];
    void* pInventoryList;
};

inline TESContainer* GetContainer_1403fe040(TESForm* form)
{
    TESContainer* container = 0;
    if (form)
        container = TESForm_GetFormComponent(form, 'TNCC');
    return container;
}

inline bool BaseContainerHasObject_1403fe040(const TESContainer* container, const BGSObjectInstance& object)
{
    return container && !object.spInstanceData ? container->HasObject(reinterpret_cast<TESObject*>(object.pObject)) : false;
}

// src: PC_PDB_2019 0x1403fe040
bool TESObjectREFR::HasInventoryItem(const BGSObjectInstance& arObject) const
{
    TESContainer* container = GetContainer_1403fe040(data.pObjectReference);

    return pInventoryList ? GetInventoryItemStack(arObject) != 0xffffffff : BaseContainerHasObject_1403fe040(container, arObject);
}
}   // namespace f4m_1403fe040

// @f4 0x1403fe0d0
// TESObjectREFR::GetInventoryItemInstanceData   tesobjectrefr.cpp:17304
namespace f4m_1403fe0e0 {
// A 16-byte slot of the table.
struct TableSlot
{
    void* unk00;
    void* unk08;
};

// BSTArray<TableSlot, BSTArrayHeapAllocator>.
struct TableSlotArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TableSlot* items() const { return static_cast<TableSlot*>(data); }
};

// Keyed table: slots array at 0x58.
struct SlotTable
{
    uint8_t unk00[0x58];
    TableSlotArray slots;  // 0x58
};

uint32_t BGSInventoryList_FindItemIndex(SlotTable* table, void* key);
uint32_t BGSInventoryItem_GetInstanceData(TableSlot* slot, uint32_t value);

// Owner of a slot table at 0xf8.
struct SlotTableOwner
{
    uint8_t unk00[0xf8];
    SlotTable* table;  // 0xf8
};

// Looks up the slot for key and applies value to it; returns 0 when there is no slot.
uint32_t TESObjectREFR_GetInventoryItemInstanceData(SlotTableOwner* owner, void* key, uint32_t value)
{
    if (owner->table) {
        uint32_t index = BGSInventoryList_FindItemIndex(owner->table, key);
        SlotTable* table = owner->table;
        if (index < table->slots.size) {
            TableSlot* slot = &table->slots.items()[index];
            if (slot)
                return BGSInventoryItem_GetInstanceData(slot, value);
        }
    }
    return 0;
}
}   // namespace f4m_1403fe0e0

// @f4 0x1403fe4e0
// TESObjectREFR::GetEquipSlot   tesobjectrefr.cpp:17515
namespace f4m_1403fe4f0 {
// A 32-bit index passed by value.
struct Index_1403fe4f0
{
    uint32_t value;
};

// A 16-byte entry.
struct Entry_1403fe4f0
{
    void* object;
    void* unk08;
};

struct Data_1403fe4f0
{
    uint8_t          unk000[0x5d8];
    Entry_1403fe4f0* entries; // 0x5d8
    uint8_t          unk5E0[8];
    uint32_t         count;   // 0x5e8
};

struct Object_1403fe4f0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk2A();
    virtual void unk2B();
    virtual void unk2C();
    virtual void unk2D();
    virtual void unk2E();
    virtual void unk2F();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk3A();
    virtual void unk3B();
    virtual void unk3C();
    virtual void unk3D();
    virtual void unk3E();
    virtual void unk3F();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk4A();
    virtual void unk4B();
    virtual void unk4C();
    virtual void unk4D();
    virtual void unk4E();
    virtual void unk4F();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52();
    virtual void unk53();
    virtual void unk54();
    virtual void unk55();
    virtual void unk56();
    virtual void unk57();
    virtual void unk58();
    virtual void unk59();
    virtual void unk5A();
    virtual void unk5B();
    virtual void unk5C();
    virtual void unk5D();
    virtual void unk5E();
    virtual void unk5F();
    virtual void unk60();
    virtual void unk61();
    virtual void unk62();
    virtual void unk63();
    virtual void unk64();
    virtual void unk65();
    virtual void unk66();
    virtual void unk67();
    virtual void unk68();
    virtual void unk69();
    virtual void unk6A();
    virtual void unk6B();
    virtual void unk6C();
    virtual void unk6D();
    virtual void unk6E();
    virtual void unk6F();
    virtual void unk70();
    virtual void unk71();
    virtual void unk72();
    virtual void unk73();
    virtual void unk74();
    virtual void unk75();
    virtual void unk76();
    virtual void unk77();
    virtual void unk78();
    virtual void unk79();
    virtual void unk7A();
    virtual void unk7B();
    virtual void unk7C();
    virtual void unk7D();
    virtual void unk7E();
    virtual void unk7F();
    virtual void unk80();
    virtual void unk81();
    virtual void unk82();
    virtual void unk83();
    virtual void unk84();
    virtual void unk85();
    virtual void unk86();
    virtual void unk87();
    virtual void unk88();
    virtual void unk89();
    virtual void unk8A();
    virtual void unk8B();
    virtual void unk8C();
    virtual void unk8D();
    virtual void unk8E();
    virtual void unk8F();
    virtual void unk90();
    virtual Data_1403fe4f0* GetData(); // slot 145

    void* TESObjectREFR_GetEquipSlot(Index_1403fe4f0 index);
};

void* Object_1403fe4f0::TESObjectREFR_GetEquipSlot(Index_1403fe4f0 index)
{
    Data_1403fe4f0* data = GetData();
    if (data && index.value < data->count)
    {
        return data->entries[index.value].object;
    }
    return NULL;
}
}   // namespace f4m_1403fe4f0

// @f4 0x1403fe6c0
// TESObjectREFR::RemoveAllItems   tesobjectrefr.cpp:17912
namespace f4m_1403fe6d0 {
enum ITEM_REMOVE_REASON : int {};
struct TESObjectREFR;
struct Item;
struct Object;
struct Removal;

struct ObjectMethods {
    void* prior[29];
    bool (*canRemove)(Object*, void*);
};
struct Object {
    ObjectMethods* methods;
    char formHeader[18];
    unsigned char type;
};
struct Item {
    Object* object;
    void* stacks;
};
struct WriteLock { uint32_t state[2]; };
void BSReadWriteLock_LockForWrite(WriteLock*);
void BSReadWriteLock_UnlockWrite(WriteLock*);
struct ScopedWrite {
    WriteLock* held;
    void Enter(WriteLock& lock) { held = &lock; BSReadWriteLock_LockForWrite(held); }
    void Leave() { if (held) BSReadWriteLock_UnlockWrite(held); }
};
struct Inventory {
    char eventSource[0x58];
    Item* entries;
    uint64_t capacity;
    uint32_t count;
    char metadata[12];
    WriteLock lock;
};
struct RefMethods {
    void* formMethods[109];
    void (*remove)(TESObjectREFR*, uint32_t*, Removal*);
    void* inventoryMethods[57];
    void (*populate)(TESObjectREFR*, void*);
};
struct TESObjectREFR {
    void RemoveAllItems(TESObjectREFR* destination, ITEM_REMOVE_REASON reason);
    RefMethods* methods;
    char formAndTransform[0xd8];
    Object* base;
    char loadedState[16];
    Inventory* inventory;
};
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
void* TESForm_GetFormComponent(Object*, uint32_t);
void* BGSInventoryItem_GetInstanceData(Item*, uint32_t);
bool BGSInventoryItem_IsQuestObject(Item*, uint32_t);
void BGSInventoryList_Clear(Inventory*);
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
struct StackSelection {
    unsigned capacity : 31;
    unsigned local : 1;
    union { void* external; uint32_t internal[4]; };
    BSTArrayBase array;
};
void BSTSmallArrayHeapAllocatorCore_Deallocate(StackSelection*);
struct Removal {
    StackSelection selection;
    Object* item;
    int count;
    int reason;
    TESObjectREFR* destination;
    void* position;
    void* rotation;
    Removal(Object* object, int why, TESObjectREFR* other) {
        selection.capacity = 0;
        selection.local = 1;
        BSTArrayBase_ctor(&selection.array);
        item = object;
        count = 0x7fffffff;
        reason = why;
        destination = other;
        position = 0;
        rotation = 0;
    }
};

// src: PC_PDB_2019 0x1403fe6d0
void TESObjectREFR::RemoveAllItems(TESObjectREFR* destination, ITEM_REMOVE_REASON reason)
{
    TESObjectREFR* source = this;
    if (source == destination) return;
    if (!source->inventory && source->base) {
        void* container = TESForm_GetFormComponent(source->base, 'TNCC');
        if (container) source->methods->populate(source, container);
    }
    Inventory* inventory = source->inventory;
    if (!inventory) return;
    if (!destination && reason != 3) {
        BGSInventoryList_Clear(inventory);
        return;
    }
    ScopedWrite guard;
    guard.Enter(inventory->lock);
    uint32_t index = 0;
    for (;;) {
        Item* entry = index < source->inventory->count ? source->inventory->entries + index : 0;
        if (!entry) break;
        Object* form = entry->object;
        if (!form->methods->canRemove(form, BGSInventoryItem_GetInstanceData(entry, 0)) ||
            (source == TESObjectREFR_pPlayerRefr && (BGSInventoryItem_IsQuestObject(entry, 0) || entry->object->type == 47))) {
            ++index;
            continue;
        }
        Removal rem(entry->object, reason, destination);
        uint32_t removed;
        source->methods->remove(source, &removed, &rem);
        if (rem.selection.local || rem.selection.external) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&rem.selection);
            rem.selection.array.size = 0;
        }
        BSTArrayBase_dtor(&rem.selection.array);
    }
    guard.Leave();
}
}   // namespace f4m_1403fe6d0

// @f4 0x140400590
// TESObjectREFR::GetActorValue   tesobjectrefr.cpp:22596
namespace f4m_1404005a0 {
// addr: 0x1404005a0
// src: FUN

struct ExtraData_1404005a0
{
    uint8_t unk00[0x18];
    uint8_t storage[0x08];
};

struct ExtraDataList_1404005a0
{
    uint8_t unk00[0x08];
    uint8_t baseExtraList[0x18];
    uint8_t readWriteLock[0x08];
};

struct Owner_1404005a0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual float getBase(const void* avInfo) const = 0;
    uint8_t unk08_pad[0xa0];
    ExtraDataList_1404005a0* extraList;
};

void BSReadWriteLock_LockForRead(void* lock);
ExtraData_1404005a0* BaseExtraList_GetExtraData(const void* baseExtraList, uint8_t type);
void BSReadWriteLock_UnlockRead(void* lock);
const float* ActorValueStorage_GetModifiers(const void* storage, const void* avInfo);
float Modifiers_GetSum(const float* modifiers);

struct BSAutoReadLock_1404005a0
{
    void* lock;
};

float TESObjectREFR_GetActorValue(const Owner_1404005a0* owner, const void* avInfo)
{
    float value = owner->getBase(avInfo);
    ExtraDataList_1404005a0* extraList = owner->extraList;
    ExtraData_1404005a0* extra;
    {
        BSAutoReadLock_1404005a0 guard = { &extraList->readWriteLock };
        BSReadWriteLock_LockForRead(guard.lock);
        extra = BaseExtraList_GetExtraData(&extraList->baseExtraList, 0xc2);
        if (guard.lock)
            BSReadWriteLock_UnlockRead(guard.lock);
    }
    if (extra)
    {
        void* storage = &extra->storage;
        if (storage)
        {
            const float* modifiers = ActorValueStorage_GetModifiers(storage, avInfo);
            value += modifiers ? Modifiers_GetSum(modifiers) : 0.0f;
        }
    }
    return value;
}
}   // namespace f4m_1404005a0

// @f4 0x1404009c0
// TESObjectREFR::RestoreActorValue   tesobjectrefr.cpp:22770
namespace f4m_1404009d0 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class ExtraDataList
{
public:
    uint64_t unk00;
    BaseExtraList baseExtraList;
    BSReadWriteLock lock;
};

struct LockHolder
{
    BSReadWriteLock* pLock;
};

class ActorValueInfo
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint32_t unk168;
    uint32_t uFlags;
};

struct Modifiers
{
    uint32_t unk00;
    uint32_t unk04;
    float unk08;
};

class ActorValueStorage
{
public:
    const Modifiers* GetModifiers(const ActorValueInfo& arInfo) const;
};

class ExtraActorValueStorage : public BSExtraData
{
public:
    ActorValueStorage storage;
};

class TESObjectREFR
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void ModifyActorValue(unsigned int aeType, const ActorValueInfo& arInfo, float afAmount);
    virtual void unk38();
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afAmount);

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    ExtraDataList* unkA8;
};

// src: PC_PDB_2019 0x1404009d0
void TESObjectREFR::RestoreActorValue(const ActorValueInfo& arInfo, float afAmount)
{
    ExtraDataList* pExtraList = unkA8;
    LockHolder holder;
    holder.pLock = &pExtraList->lock;
    holder.pLock->LockForRead();
    BSExtraData* pExtra = pExtraList->baseExtraList.GetExtraData(0xC2);
    if (holder.pLock)
        holder.pLock->UnlockRead();
    if (!pExtra)
        return;
    ActorValueStorage* pStorage = &static_cast<ExtraActorValueStorage*>(pExtra)->storage;
    if (!pStorage)
        return;
    const Modifiers* pMods = pStorage->GetModifiers(arInfo);
    if (!pMods)
        return;
    if (afAmount > 0.0f && pMods->unk08 < 0.0f)
    {
    }
    else
    {
        uint8_t uBits = (uint8_t)(arInfo.uFlags >> 26);
        if ((uBits & 1) != 0 && afAmount > 0.0f)
            afAmount = -afAmount;
        else
            return;
    }
    ModifyActorValue(2, arInfo, afAmount);
}
}   // namespace f4m_1404009d0

// @f4 0x140400b20
// TESObjectREFR::FindRefFunctor::operator()   tesobjectrefr.cpp:18906
namespace f4m_140400b30 {
namespace BSContainer
{
enum ForEachResult
{
    kContinue = 0,
    kAbort = 1
};
}

struct TESObjectREFR;
struct ExtraDataList;

struct RefHolder
{
    uint8_t pad[0x28];
    unsigned refCount;
};

struct UIntHandle
{
    unsigned bits;
};

extern unsigned BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, RefHolder* ref);
UIntHandle* ExtraDataList_GetOriginalReferenceHandle(const ExtraDataList* extra, uint32_t* out);

struct TESObjectREFR
{
    struct FindRefFunctor
    {
        RefHolder* ref;    // src: PDB 1.10.155
        uint8_t found;     // src: PDB 1.10.155
        uint32_t stackId;  // src: PDB 1.10.155

        BSContainer::ForEachResult operator()(const ExtraDataList& arExtra);  // src: PC_PDB_2019 0x140400b30
    };
};

BSContainer::ForEachResult TESObjectREFR::FindRefFunctor::operator()(const ExtraDataList& arExtra)
{
    UIntHandle h;
    RefHolder* ref = this->ref;
    if (ref != nullptr && (ref->refCount & 0x3ff) == 0)
        h.bits = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, ref);
        h.bits = resolved;
    }
    unsigned bits = h.bits;

    uint32_t out;
    UIntHandle* handle = ExtraDataList_GetOriginalReferenceHandle(&arExtra, &out);
    if (handle->bits == bits)
    {
        this->found = 1;
        return BSContainer::kContinue;
    }
    ++this->stackId;
    return BSContainer::kAbort;
}
}   // namespace f4m_140400b30

// @f4 0x140400bb0
// TESObjectREFR::FindRefFunctor::operator()   tesobjectrefr.cpp:18922
namespace f4m_140400bc0 {
struct CallbackTableOwner {
  const void *const *vtable;
};
extern void BGSInventoryItem_ForEachExtraList(void *expected, CallbackTableOwner *owner);
// src: reasoned dispatch when the expected callback matches virtual slot 28.
uint32_t VisitMatchingCallback(CallbackTableOwner *owner, const void **expected) {
  if (*expected == owner->vtable[28]) {
    BGSInventoryItem_ForEachExtraList(expected, owner);
    return 0;
  }
  return 1;
}
}   // namespace f4m_140400bc0

// @f4 0x140400fa0
// TESObjectREFR::HandleOutfitItemsFunctor::operator()   tesobjectrefr.cpp:16653
namespace f4m_140400fb0 {
struct Entry_140400fb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t count;
    uint32_t unk24;
    void* data;
};

void BGSInventoryItem_ForEachExtraList_2(Entry_140400fb0* source, Entry_140400fb0* entry);

int TESObjectREFR_HandleOutfitItemsFunctor_op_call(Entry_140400fb0* entry, Entry_140400fb0* source)
{
    void* data = *reinterpret_cast<void**>(&source->unk00);

    entry->count = 0;
    entry->data = data;

    BGSInventoryItem_ForEachExtraList_2(source, entry);

    return 1;
}
}   // namespace f4m_140400fb0

// @f4 0x140400fd0
// TESObjectREFR::HandleOutfitItemsFunctor::operator()   tesobjectrefr.cpp:16662
namespace f4m_140400fe0 {
// src: PC_PDB_2019 0x140400fe0

class BSExtraData140400fe0 {
public:
    void* vtable;
    BSExtraData140400fe0* next;
    uint8_t unk10[8];
};

class ExtraOutfitItem : public BSExtraData140400fe0 {
public:
    uint32_t unk18;
};

class ExtraDataList {
public:
    ExtraOutfitItem* GetOutfitItem() const;
};

class TESBoundObject;
class BGSInventoryItem;

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct OutfitArray140400fe0 : BSTArrayHeapAllocator, BSTArrayBase {
};

union SecondData140400fe0 {
    uint64_t value;
    void* ptr;
};

uint32_t BSTArray_Add_2(OutfitArray140400fe0* array, TESBoundObject* object, SecondData140400fe0 data);

// src: PC_PDB_2019 0x140400fe0
class TESObjectREFR {
public:
    class HandleOutfitItemsFunctor {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& item);
        BSContainer::ForEachResult operator()(const ExtraDataList& list);

        OutfitArray140400fe0 items;
        uint32_t index;
        uint32_t outfitID;
        TESBoundObject* object;
        TESObjectREFR* ref;
        void (*setSecondData)(ExtraDataList& list, uint32_t index, SecondData140400fe0& data);
    };
};

// src: PC_PDB_2019 0x140400fe0
BSContainer::ForEachResult TESObjectREFR::HandleOutfitItemsFunctor::operator()(const ExtraDataList& list)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    ExtraOutfitItem* extra = list.GetOutfitItem();
    if (extra && extra->unk18 == outfitID) {
        SecondData140400fe0 data;
        setSecondData(const_cast<ExtraDataList&>(list), index, data);
        BSTArray_Add_2(&items, object, data);
        result = BSContainer::kStop;
    } else {
        ++index;
    }
    return result;
}
}   // namespace f4m_140400fe0

// @f4 0x1404010a0
// TESObjectREFR::IsObjectStackEquippedFunctor::operator()   tesobjectrefr.cpp:18493
namespace f4m_1404010b0 {
// A keyed list walk: verify the key, then step the list while a counter drains.  src: reasoned name
struct Node {
    char unknown000[0x10];
    Node* next;
    char unknown018[0x0c];
    unsigned mask;
};

struct Holder {
    void* key;
    int count;
    bool flag;
};

struct Entry {
    void* key;
    Node* node;
};

int TESObjectREFR_IsObjectStackEquippedFunctor_op_call_2(Holder* a_holder, Entry* a_entry)
{
    if (a_entry->key == a_holder->key)
    {
        Node* node = a_entry->node;
        int keep = 1;
        do
        {
            if (!node)
                return 0;
            int count = a_holder->count;
            bool atEnd = (count == -1);
            keep = 1;
            if (atEnd || count == 0)
            {
                bool set = (node->mask & 7) != 0;
                a_holder->flag = set;
                if (set || !atEnd)
                    keep = 0;
            }
            else
            {
                a_holder->count = count - 1;
            }
            node = node->next;
        } while (keep == 1);
        return 0;
    }
    return 1;
}
}   // namespace f4m_1404010b0

// @f4 0x140401170
// TESObjectREFR::FindLeveledItemObjectFunctor::operator()   tesobjectrefr.cpp:17024
namespace f4m_140401180 {
extern "C" void BGSInventoryItem_ForEachStack(void* self, void* param);

struct FUN_140401180_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" uint32_t TESObjectREFR_FindLeveledItemObjectFunctor_op_call_2(FUN_140401180_Struct* self, void* param)
{
    uint32_t result;
    self->unk10 = (uint64_t)param;
    self->unk18 = 0;
    BGSInventoryItem_ForEachStack(param, self);
    result = (self->unk08 == 0) ? 1 : 0;
    return result;
}
}   // namespace f4m_140401180

// @f4 0x140401200
// TESObjectREFR::AddAliasContainerToInventory   tesobjectrefr.cpp:19990
namespace f4m_140401210 {
struct EntryRecord {
    uint32_t type;
    void* key;
    void* value;
};

struct EntryRecordList {
    void* unk00;
    EntryRecord** data;
    uint32_t size;
};

struct EntryVisitContext {
    void* owner;
    void* userData;
    uint32_t flags;
};

void AddAliasContainerListFunctor_AddAliasContainerObject(EntryVisitContext* context, void* key, uint32_t type, void* value, void* userData, uint32_t flags,
                   void* extra);

// src: reasoned name (visits every record of a list with the same context)
void EntryRecordList_VisitAll(void* owner, EntryRecordList* list, void* userData, uint32_t flags) {
    if (list) {
        EntryVisitContext context = {owner, userData, flags};
        for (uint32_t i = 0; i < list->size; ++i) {
            EntryRecord* record = list->data[i];
            AddAliasContainerListFunctor_AddAliasContainerObject(&context, record->key, record->type, record->value, context.userData, context.flags, 0);
        }
    }
}
}   // namespace f4m_140401210

// @f4 0x140401b80
// TESObjectREFR::AddObjecttoContainer   tesobjectrefr.cpp:12188
namespace f4m_140401b90 {
class TESBoundObject;
class TESForm;
class ExtraDataList { public: long references; };
struct ExtraPointer {
    ExtraDataList* ptr;
    ExtraPointer(const ExtraPointer& other) : ptr(other.ptr) {
        if (ptr) _InterlockedIncrement(&ptr->references);
    }
    void Release();
};
class HandleRef {
public:
    virtual ~HandleRef();
    virtual void DeleteThis();
    long count;
    void Release() { if (!(_InterlockedDecrement(&count) & 0x3ff)) DeleteThis(); }
};
class TESObjectREFR {
public:
    char formData[0x14];
    unsigned formID;
    void* formState;
    HandleRef handle;
    void IncRefCount() { _InterlockedIncrement(&handle.count); }
    void DecRefCount() { handle.Release(); }
    char referenceData[0xd0];
    ExtraDataList* extraList;
    void TESObjectREFR_AddObjecttoContainer(TESBoundObject* object, ExtraPointer& extra, int count, TESObjectREFR* previous, int reason);
};
class Actor : public TESObjectREFR {};
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = m_pObject;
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

template <int BITS, int GEN>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;
};

struct BSHandleEntry {
    uint32_t uiHandleBits;
    uint32_t uiPad;
    HandleRef* pObject;
};

extern BSHandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer)
    {
        const uint32_t uiBits = arHandle.handle.uiHandle;
        if (uiBits) {
            const uint32_t uiIndex = uiBits & 0x1fffff;
            BSHandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            arPointer = rEntry.pObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(rEntry.pObject) - 0x20) : 0;
            if ((rEntry.uiHandleBits & 0x4000000) == 0 || (rEntry.uiHandleBits & 0x3e00000) != (uiBits & 0x3e00000)
                || (static_cast<uint32_t>(arPointer.m_pObject->handle.count) >> 11) != uiIndex)
                arPointer = 0;
        } else {
            arPointer = 0;
        }
        return arPointer.m_pObject != 0;
    }
};


struct Handle { unsigned bits; };
struct ScrapAllocator {
    void* heap;
    Handle* data;
    unsigned capacity;
};
struct ScrapArray : ScrapAllocator {
    BSTArrayBase base;
};
extern TESForm* ExtraDataList_GetOwner(ExtraDataList*);
extern TESForm* TESObjectREFR_GetOwner(TESObjectREFR*);
extern bool ExtraDataList_RemoveOwnership(ExtraDataList*);
typedef BSPointerHandle<TESObjectREFR> RefHandle;
extern RefHandle* ExtraDataList_GetOriginalReferenceHandle(ExtraDataList*, RefHandle*);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_2(const Handle*, TESObjectREFR**);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSScrapArrayAllocator_Deallocate(ScrapArray*);
extern void* DAT_1458cee98;
extern void ProcessLists_GetActorTargetinganObject(void*, unsigned, TESObjectREFR*, ScrapArray*);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_3(Handle*, Actor**);
extern Handle* Actor_GetCurrentPackageTarget(Actor*, Handle*);
extern void Actor_SetCurrentTarget(Actor*, TESObjectREFR*);
extern unsigned BSUntypedPointerHandle_hNull;
extern Handle* BSPointerHandleManagerInterface_CreateHandle(Handle*, TESObjectREFR*);
extern void ExtraDataList_SetContainerReferenceHandle(ExtraDataList*, Handle*);
extern void TESObjectREFR_AddBoundObjectItem(TESObjectREFR*, TESBoundObject*, ExtraPointer&, int, TESObjectREFR*);
extern void ExtraDataList_dtor(ExtraDataList*);
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void MemoryManager_Deallocate(char*, void*, bool);

inline void ExtraPointer::Release() {
    ExtraDataList* released = ptr;
    if (released && !_InterlockedDecrement(&released->references)) {
        ExtraDataList_dtor(released);
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, released, false);
    }
}

// src: PC_PDB_2019
void TESObjectREFR::TESObjectREFR_AddObjecttoContainer(TESBoundObject* object, ExtraPointer& extra, int count, TESObjectREFR* previous, int reason) {
    if (extra.ptr) {
        if (ExtraDataList_GetOwner(extra.ptr) && ExtraDataList_GetOwner(extra.ptr) == TESObjectREFR_GetOwner(this))
            ExtraDataList_RemoveOwnership(extra.ptr);
        RefHandle originalHandle;
        const RefHandle* handleValue = ExtraDataList_GetOriginalReferenceHandle(extra.ptr, &originalHandle);
        NiPointer<TESObjectREFR> original;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(*handleValue, original);
        if (original) {
            unsigned id = original->formID;
            ScrapArray targets;
            targets.heap = 0;
            targets.data = 0;
            targets.capacity = 0;
            BSTArrayBase_ctor(&targets.base);
            ProcessLists_GetActorTargetinganObject(DAT_1458cee98, id, this, &targets);
            const unsigned size = targets.base.size;
            for (unsigned i = 0; i < size; ++i) {
                Actor* actor = 0;
                BSPointerHandleManagerInterface_GetSmartPointer_3(&targets.data[i], &actor);
                Actor* resolved = actor;
                Handle target;
                Actor_SetCurrentTarget(resolved, resolved && Actor_GetCurrentPackageTarget(resolved, &target)->bits ? this : 0);
                if (resolved) resolved->handle.Release();
            }
            Handle container;
            if (this && !(handle.count & 0x3ff)) container.bits = BSUntypedPointerHandle_hNull;
            else BSPointerHandleManagerInterface_CreateHandle(&container, this);
            TESObjectREFR* reference = original;
            ExtraDataList_SetContainerReferenceHandle(reference->extraList, &container);
            if (targets.data) {
                BSScrapArrayAllocator_Deallocate(&targets);
                targets.base.size = 0;
            }
            BSTArrayBase_dtor(&targets.base);
            reference->handle.Release();
        }
    }
    ExtraPointer copy(extra);
    TESObjectREFR_AddBoundObjectItem(this, object, copy, count, previous);
    extra.Release();
}
}   // namespace f4m_140401b90

// @f4 0x140402280
// TESObjectREFR::QuickRelease   tesobjectrefr.cpp:12158
namespace f4m_140402290 {
extern "C" void* TaskQueueInterface_pInstance;
extern "C" void TaskQueueInterface_QueueQuickRelease(void* self, void* a, void* b);

extern "C" void TESObjectREFR_QuickRelease_2(void* a, void* b, void* c, void* d)
{
    struct Local {
        void* p20;
        void* p28;
        void* p30;
        uint64_t q38;
        uint32_t d40;
        uint8_t b44;
    } local;
    local.p20 = b;
    local.p28 = c;
    local.q38 = 0;
    local.d40 = 0;
    local.b44 = 0;
    local.p30 = d;
    TaskQueueInterface_QueueQuickRelease(TaskQueueInterface_pInstance, a, &local);
}
}   // namespace f4m_140402290

// @f4 0x1404022d0
// TESObjectREFR::GetVATStarget   tesobjectrefr.cpp:12166
namespace f4m_1404022e0 {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    struct {
        uint32_t : 24;
        uint32_t destructible : 1;
        uint32_t : 1;
        uint32_t invertVATSTarget : 1;
    } flags;
    bool InvertsVATSTarget() const { return flags.invertVATSTarget != 0; }
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};
class DestructibleObjectData {
public:
    uint32_t health;
    uint8_t stageCount;
    uint8_t flags;
};
class BGSDestructibleObjectForm {
public:
    virtual ~BGSDestructibleObjectForm();
    DestructibleObjectData* data;
    static BGSDestructibleObjectForm* GetDestructionForm(TESForm*);
};
class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm {
public:
    TESBoundObject* BaseObject() const {
        return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const char*>(this) + 0xe0);
    }
    bool GetVATStarget();
};

// src: PC_PDB_2019 0x1404022e0
bool TESObjectREFR::GetVATStarget()
{
    bool targetable = false;
    if (flags.destructible) {
        BGSDestructibleObjectForm* destructible = BGSDestructibleObjectForm::GetDestructionForm(BaseObject());
        if (destructible)
            targetable = destructible->data && (destructible->data->flags & 1) > 0;
        if (InvertsVATSTarget())
            targetable = !targetable;
    }
    return targetable;
}
}   // namespace f4m_1404022e0

// @f4 0x140402510
// TESObjectREFR::DetachHavok   tesobjectrefr.cpp:12345
namespace f4m_140402520 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
};

// Holds a read lock for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData;
class NiAVObject;
class TESObjectCELL;

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const throw();

    void* pHead;
    void* ppTail;
    void* pPresence;
};

// src: PC_PDB_2019 (ExtraDataList: the base list at 0x8, its lock at 0x20)
class ExtraDataList;

namespace BGSWaterCollisionManager
{
    class BGSWaterUpdateI;
}

class ExtraDataList
{
public:
    virtual ~ExtraDataList();

    BGSWaterCollisionManager::BGSWaterUpdateI* GetWater() const;
    void SetWater(BGSWaterCollisionManager::BGSWaterUpdateI* apWater);

    BaseExtraList kList;                    // 0x08
    mutable BSReadWriteLock kExtraRWLock;   // 0x20
};

class TESObjectREFR;

// A listener told when the reference's physics goes away (names assumed).
class HavokDetachListener
{
public:
    virtual ~HavokDetachListener();
    virtual void unresolved_vfunc_1();
    virtual void OnDetachHavok(TESObjectREFR* apRef);   // slot 2 (+0x10)

    HavokDetachListener* pNext;   // 0x08
};

// The extra data of type 0x16: its listeners at 0x18 (names assumed).
class ExtraHavokDetachListeners
{
public:
    char cExtraData[0x18];
    HavokDetachListener* pListeners;   // 0x18
};

enum
{
    EXTRA_HAVOK_DETACH_LISTENERS = 0x16,
    FORM_TYPE_ACOUSTIC_SPACE = 0x13
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    void RemoveWaterObject(BGSWaterCollisionManager::BGSWaterUpdateI& arWater);
};

// src: PC_PDB_2019 (TESForm: its form type at 0x1a)
class TESForm
{
public:
    char cData00[0x1a];
    unsigned char ucFormType;   // 0x1a
};

// src: PC_PDB_2019 (LOADED_REF_DATA: its flags at 0x20)
struct LOADED_REF_DATA
{
    char cData00[0x20];
    unsigned short usFlags;   // 0x20: bit 0 = the physics is attached (name assumed)
};

namespace TESAudio
{
    void ExitAcousticSpaceBound(TESObjectREFR& arRef);
}

namespace BGSAcousticSpaceListener
{
    void Evict(TESObjectREFR& arRef);
}

// The visitor (a lambda in the game) that detaches the physics of each object of the scene graph.
struct DetachHavokVisitor
{
    bool bUnused;
};

bool BSVisit_TraverseScenegraphAVObjects_10(NiAVObject* apRoot, DetachHavokVisitor& arVisitor);   // BSVisit::TraverseScenegraphAVObjects<lambda>

// src: PC_PDB_2019 (TESObjectREFR: Get3D in vtable slot 140; the parent cell at 0xb8, the base object at 0xe0, the
// loaded data at 0xf0, the extra data list at 0x100)
class TESObjectREFR
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)
    virtual bool DetachHavok(NiAVObject* ap3d);

    bool GeneratePhysicsSaveExtra();
    void ReleaseTriggers();

    // The detach listeners kept in the extra data, read under the list's lock.
    ExtraHavokDetachListeners* GetHavokDetachListeners() const
    {
        ExtraDataList* pList = spExtraList;
        BSAutoReadLock kLock(&pList->kExtraRWLock);
        return reinterpret_cast<ExtraHavokDetachListeners*>(pList->kList.GetExtraData(EXTRA_HAVOK_DETACH_LISTENERS));
    }

    char cRefData[0xb8 - 0x08];
    TESObjectCELL* pParentCell;          // 0xb8
    char cRefDataC0[0xe0 - 0xc0];
    TESForm* pObjectReference;           // 0xe0
    char cRefDataE8[0xf0 - 0xe8];
    LOADED_REF_DATA* pLoadedData;        // 0xf0
    char cRefDataF8[0x100 - 0xf8];
    ExtraDataList* spExtraList;          // 0x100
};

// Detaches the reference's physics: unless another object than its own 3D is given, it saves the physics state and
// releases what depends on it first.
// src: PC_PDB_2019 0x140402520
bool TESObjectREFR::DetachHavok(NiAVObject* ap3d)
{
    NiAVObject* pCurrent3D = Get3D();
    const bool bOther3D = ap3d && pCurrent3D && pCurrent3D != ap3d;
    NiAVObject* p3D = ap3d ? ap3d : pCurrent3D;
    if (!bOther3D)
    {
        GeneratePhysicsSaveExtra();
        if (pObjectReference && pObjectReference->ucFormType == FORM_TYPE_ACOUSTIC_SPACE)
        {
            TESAudio::ExitAcousticSpaceBound(*this);
            BGSAcousticSpaceListener::Evict(*this);
        }
        ReleaseTriggers();
        BGSWaterCollisionManager::BGSWaterUpdateI* pWater = spExtraList->GetWater();
        if (pWater)
        {
            if (pParentCell)
                pParentCell->RemoveWaterObject(*pWater);
            spExtraList->SetWater(0);
        }
        ExtraHavokDetachListeners* pListeners = GetHavokDetachListeners();
        if (pListeners)
        {
            for (HavokDetachListener* pListener = pListeners->pListeners; pListener; pListener = pListener->pNext)
                pListener->OnDetachHavok(this);
        }
        if (pLoadedData)
            pLoadedData->usFlags &= ~1;
    }
    if (p3D)
    {
        DetachHavokVisitor kVisitor = {};
        BSVisit_TraverseScenegraphAVObjects_10(p3D, kVisitor);
        return true;
    }
    return false;
}
}   // namespace f4m_140402520

// @f4 0x140403290
// TESObjectREFR::ReleaseTriggers   tesobjectrefr.cpp:12424
namespace f4m_1404032a0 {
// src: PC_PDB_2019 0x1404032a0
struct BGSPrimitive; struct ZoneEntry; struct TESTrapListener;
extern BGSPrimitive* ExtraDataList_GetPrimitive(void* extraList);
extern TESTrapListener* TESTrapListener_GetListener(void* self);
extern void BGSZoneTargetListener_RemoveZoneEntry(TESTrapListener* l, ZoneEntry* e);
extern void ActiveTriggers_ClearCurrentRefs(void* handle);
extern unsigned int BSUntypedPointerHandle_hNull;
struct Handle { unsigned int value; };
extern void BSPointerHandleManagerInterface_CreateHandle(Handle* out, void* ref);
struct Obj {
    char pad[0x28]; unsigned int flags;
    char pad2[0xd4]; void* extraList;
    void ReleaseTriggers();
};
void Obj::ReleaseTriggers() {

    if (!ExtraDataList_GetPrimitive(extraList)) return;
    TESTrapListener* l = TESTrapListener_GetListener(this);
    if (!l) return;
    Handle hhandle;
    unsigned int h;
    if (!(flags & 0x3ff)) h = BSUntypedPointerHandle_hNull;
    else { BSPointerHandleManagerInterface_CreateHandle(&hhandle, this); h = hhandle.value; }
    ZoneEntry* e = *(ZoneEntry**)((char*)l + 8);
    while (e && *(unsigned int*)((char*)e + 0x1c) != h)
        e = *(ZoneEntry**)((char*)e + 0x10);
    BGSZoneTargetListener_RemoveZoneEntry(l, e);
    hhandle.value = h; ActiveTriggers_ClearCurrentRefs(&hhandle);
}
}   // namespace f4m_1404032a0

// @f4 0x140403330
// TESObjectREFR::GetObjectsInZone   tesobjectrefr.cpp:12447
namespace f4m_140403340 {
uint64_t TESTrapListener_GetListener();
uint64_t BSPointerHandleManagerInterface_CreateHandle(uint64_t, uint64_t);
uint64_t ActiveTriggers_GetNumRefsInTrigger(uint64_t);

extern uint32_t BSUntypedPointerHandle_hNull;

uint64_t TESObjectREFR_GetObjectsInZone(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint64_t callResult91 = TESTrapListener_GetListener();
    if (!(callResult91 == 0)) {
        if ((!(arg1 == 0)) && (!(((*reinterpret_cast<const uint32_t*>(arg1 + 0x28)) & 0x3ff) != 0))) {
            const uint32_t value331 = BSUntypedPointerHandle_hNull;
            outputValue1 = value331;
            const uint64_t callResult481 = ActiveTriggers_GetNumRefsInTrigger(reinterpret_cast<uintptr_t>(&outputValue1));
            return callResult481;
        } else {
            BSPointerHandleManagerInterface_CreateHandle(reinterpret_cast<uintptr_t>(&outputValue1), arg1);
            const uint64_t callResult771 = ActiveTriggers_GetNumRefsInTrigger(reinterpret_cast<uintptr_t>(&outputValue1));
            return callResult771;
        }
    } else {
        return callResult91;
    }
}
}   // namespace f4m_140403340

// @f4 0x1404033b0
// TESObjectREFR::Is3DHighPriority   tesobjectrefr.cpp:6199
namespace f4m_1404033c0 {
// addr: 0x1404033c0
// src: reasoned from field offsets and the bound-size callee

class Ref_1404033c0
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
    virtual bool Check();

    char pad08[8];
    uint32_t flags;             // 0x10

    bool IsFlag15() const { return (flags >> 15) & 1; }
};

struct Object_1404033c0
{
    bool TESObjectREFR_Is3DHighPriority();

    char pad00[0x10];
    uint32_t flags;             // 0x10
    char pad14[6];
    uint8_t type;               // 0x1a
    char pad1b[0xe0 - 0x1b];
    Ref_1404033c0* ref;         // 0xe0
};

extern float DAT_142c89540;
float TESBoundObject_GetBoundSize(Ref_1404033c0* ref) throw();

bool Object_1404033c0::TESObjectREFR_Is3DHighPriority()
{
    bool result = false;
    if ((flags & 0x8000) || (ref && ref->IsFlag15()))
        result = true;
    if (!result && !(type == 0x41 ? this : 0) && !(ref && ref->Check()))
    {
        if (TESBoundObject_GetBoundSize(ref) > DAT_142c89540)
            result = true;
    }
    return result;
}
}   // namespace f4m_1404033c0

// @f4 0x140404310
// TESObjectREFR::QueueEmbeddedWeapons   tesobjectrefr.cpp:6900
namespace f4m_140404320 {
class NiAVObject;

namespace TESModelDB
{
    class TESQueuedHandles;
}

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType;
    };
}

namespace BGSMod
{
    namespace Attachment
    {
        // src: PC_PDB_2019 (BGSMod::Attachment::Mod)
        class Mod
        {
        public:
            unsigned int Queue(TESModelDB::TESQueuedHandles& arQueue, BSModelDB::DBTraits::ArgsType& arArgs, bool abSkipModels) const throw();
        };
    }
}

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
};

// Holds a read lock for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (TESForm: its type at 0x1a)
class TESForm
{
public:
    virtual void unresolved_vfunc_000();

    char cFormData[0x1a - 0x08];
    unsigned char cFormType;   // 0x1a
};

// src: PC_PDB_2019 (TESObjectWEAP: its flags at 0x2a8 (bit 19 = embedded weapon), the embedded weapon mod at 0x2e0)
class TESObjectWEAP : public TESForm
{
public:
    bool IsEmbeddedWeapon() const { return (uiWeaponFlags >> 19) & 1; }

    char cWeaponData[0x2a8 - sizeof(TESForm)];
    unsigned int uiWeaponFlags;                     // 0x2a8
    char cWeaponData2[0x2e0 - 0x2ac];
    const BGSMod::Attachment::Mod* pEmbeddedWeaponMod;   // 0x2e0
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes: the object first)
struct BGSInventoryItem
{
    TESForm* pObject;
    void* pStackData;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        const T& operator*() const { return *pCurrent; }
        const T* operator->() const { return pCurrent; }

        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }
};

// src: PC_PDB_2019 (BGSInventoryList: the items at 0x58, the lock at 0x78)
class BGSInventoryList
{
public:
    char cListData[0x58];
    BSTArray<BGSInventoryItem> kData;      // 0x58
    char cListData2[0x78 - 0x70];
    mutable BSReadWriteLock kRWLock;       // 0x78
};

// src: PC_PDB_2019 (TESObjectREFR: Get3D in vtable slot 140, the inventory list at 0xf8)
class TESObjectREFR : public TESForm
{
public:
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    bool MakeInventoryChanges() throw();
    void QueueEmbeddedWeapons(TESModelDB::TESQueuedHandles& arQueue, BSModelDB::DBTraits::ArgsType& arArgs);

    char cRefData[0xf8 - sizeof(TESForm)];
    BGSInventoryList* pInventoryList;    // 0xf8
};

// Queues the models of the embedded weapons an actor carries in its inventory.
// src: PC_PDB_2019 0x140404320
void TESObjectREFR::QueueEmbeddedWeapons(TESModelDB::TESQueuedHandles& arQueue, BSModelDB::DBTraits::ArgsType& arArgs)
{
    TESObjectREFR* pActor = cFormType == 0x41 ? this : 0;
    if (pActor && Get3D() && MakeInventoryChanges())
    {
        BGSInventoryList* pList = pInventoryList;
        BSAutoReadLock kLock(&pList->kRWLock);
        BSTArray<BGSInventoryItem>::const_iterator it = pList->kData.begin();
        const BSTArray<BGSInventoryItem>::const_iterator itEnd = pList->kData.end();
        for (; it != itEnd; ++it)
        {
            TESForm* pObject = it->pObject;
            if (pObject->cFormType == 0x2b)
            {
                const TESObjectWEAP* pWeapon = static_cast<const TESObjectWEAP*>(pObject);
                if (pWeapon->IsEmbeddedWeapon() && pWeapon->pEmbeddedWeaponMod)
                    pWeapon->pEmbeddedWeaponMod->Queue(arQueue, arArgs, false);
            }
        }
    }
}
}   // namespace f4m_140404320

// @f4 0x140404700
// TESObjectREFR::Release3DRelatedData   tesobjectrefr.cpp:8061
namespace f4m_140404710 {
class AnimationObjects;
class BGSDecalGroup;
class BSMultiBoundRoom;
class BSOcclusionShape;
class BSPortal;
class BSPortalGraph;
class BaseExtraList;
class TES;
class TESForm;
class TESObjectREFR;

class RefHandle {
public:
    unsigned int uiHandle;
    RefHandle() {}
    RefHandle(unsigned int h) : uiHandle(h) {}
    RefHandle(const RefHandle& h) : uiHandle(h.uiHandle) {}
};
extern const RefHandle BSUntypedPointerHandle_hNull;

class BSReadWriteLock {
public:
    char pad00[8];
};

class ExtraDataList {
public:
    char pad00[8];
    char kBase[0x18];
    BSReadWriteLock kLock;
};

class PortalLinkedRefData {
public:
    unsigned int handles[2];
};

struct PortalNode {
    PortalNode* pNext;
    void* pad08;
    BSPortal* pData;
};

class BSMultiBoundRoomView {
public:
    char pad00[0x150];
    PortalNode* pPortalHead;
};

class TESObjectCELL {
public:
    char pad00[0x44];
    unsigned char cCellState;
};

class TESForm {
public:
    void* vtbl;
    char pad08[8];
    unsigned int uiFormFlags;
    char pad14[6];
    unsigned char cFormType;
    char pad1b[5];
};

class BSPortalView {
public:
    char pad00[0x130];
    void* pLink0;
    void* pLink1;
};

class TESBoundObject {
public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void Unk318(void* ap3D);
};
struct BaseVT {
    char pad[0x318];
    void (*pUnk318)(TESBoundObject*, void*);
};

extern void TES_DecrementPlaceableWaterCount(TES* self) throw();
extern RefHandle& BSPointerHandleManagerInterface_CreateHandle(RefHandle& out, TESObjectREFR* apPtr) throw();
extern void AnimationObjects_ReleaseAnimationObjectForRef(AnimationObjects* self, RefHandle ahRef) throw();
extern bool TESObjectREFR_IsFurniture(TESObjectREFR const* self) throw();
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock* self) throw();
extern bool BaseExtraList_RemoveExtra_2(BaseExtraList* self, unsigned char acType) throw();
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock* self) throw();
extern bool TESForm_IsCreated(TESForm const* self) throw();
extern void BGSDecalGroup_RemoveAllDecals(BGSDecalGroup* self) throw();
extern void ExtraDataList_SetDecalGroup(ExtraDataList* self, BGSDecalGroup* apGroup) throw();
extern void TESObjectCELL_RemoveDecalRef(TESObjectCELL* self, RefHandle ahRef) throw();
extern void TESAudio_ExitAcousticSpaceBound(TESObjectREFR& arSpaceRef) throw();
extern void BGSAcousticSpaceListener_Evict(TESObjectREFR& arRef) throw();
extern void TESObjectCELL_RemoveFlightAvoidArea(TESObjectCELL* self, RefHandle ahRef) throw();
extern void TESObjectREFR_RemoveWaterRefFromWaterSystem(TESObjectREFR* self) throw();
extern void TESObjectCELL_RemoveAnimatedRef(TESObjectCELL* self, RefHandle ahRef, TESObjectREFR& arRef, bool abCheckQueue) throw();
extern void TESObjectCELL_RemoveEmittanceRef(TESObjectCELL* self, RefHandle ahRef) throw();
extern void TESObjectCELL_RemoveWaterRef(TESObjectCELL* self, RefHandle ahRef) throw();
extern BSPortalGraph* TESObjectCELL_GetPortalGraph(TESObjectCELL const* self) throw();
extern BSMultiBoundRoom* ExtraDataList_GetRoom(ExtraDataList* self) throw();
extern void BSPortalGraph_RemoveRoom(BSPortalGraph* self, BSMultiBoundRoom* apRoom) throw();
extern BSOcclusionShape* ExtraDataList_GetOcclusionShape(ExtraDataList* self) throw();
extern TESObjectREFR* ExtraDataList_GetMultiBoundRef(ExtraDataList const* self) throw();
extern void BSMultiBoundRoom_RemoveOccluder(BSMultiBoundRoom* self, BSOcclusionShape* apOccluder) throw();
extern void BSPortalGraph_RemoveOccluder(BSPortalGraph* self, BSOcclusionShape* apOccluder) throw();
extern BSPortal* ExtraDataList_GetPortal(ExtraDataList* self) throw();
extern PortalLinkedRefData* ExtraDataList_GetPortalLinkedRefData(ExtraDataList* self) throw();
extern BSMultiBoundRoomView* TESObjectREFR_GetMultiBoundRoom(RefHandle ahRef) throw();
extern BSPortal* NiTPointerListBase_RemovePos(void* self, void*& kPos) throw();
extern void BSPortalGraph_RemovePortal(BSPortalGraph* self, BSPortal* apPortal) throw();

extern TES* tes_f;
extern AnimationObjects* DAT_1459d75c0;
extern TESForm* DAT_1459d70a8;
extern TESForm* pRoomMarker;
extern TESForm* pPlaneMarker;
extern TESForm* pPortalMarker;

struct WriteLockGuard {
    BSReadWriteLock* pLock;
    WriteLockGuard(BSReadWriteLock* p) : pLock(p) { BSReadWriteLock_LockForWrite(pLock); }
    ~WriteLockGuard() { if (pLock) BSReadWriteLock_UnlockWrite(pLock); }
};

class TESObjectREFR : public TESForm {
public:
    char pad20[8];
    unsigned int uiHandleCount;
    char pad2c[0x8c];
    TESObjectCELL* pParentCell;
    char padB8[0x20];
    TESForm* pObjectReference;
    char padE8[0x18];
    ExtraDataList* spExtraList;

    void* Get3D() { return (*(void* (***)(TESObjectREFR*))this)[0x460 / 8](this); }
    bool IsWaterRef() { return (*(bool (***)(TESObjectREFR*))this)[0x188 / 8](this); }
    BGSDecalGroup* GetDecalGroup() { return (*(BGSDecalGroup* (***)(TESObjectREFR*))this)[0x618 / 8](this); }
    __forceinline RefHandle GetHandle()
    {
        if (!(uiHandleCount & 0x3ff))
            return BSUntypedPointerHandle_hNull;
        RefHandle h;
        BSPointerHandleManagerInterface_CreateHandle(h, this);
        return h;
    }
    void Release3DRelatedData();
};

class TESFormB : public TESForm {
public:
    char pad20[0x110];
    TESForm* pLinked;
    TESForm* GetLinked() const { return pLinked; }
};

class TESObjectREFR;
static inline TESForm* ResolveDecalForm(TESObjectREFR* r);

static inline BSPortal*& GetNext(PortalNode*& pos)
{
    BSPortal*& r = pos->pData;
    pos = pos->pNext;
    return r;
}

static inline PortalNode* FindPortalNode(PortalNode* pHead, BSPortal* pPortal)
{
    PortalNode* pos = pHead;
    while (pos) {
        PortalNode* cur = pos;
        if (pPortal == GetNext(pos))
            return cur;
    }
    return 0;
}

static inline TESForm* ResolveDecalForm(TESObjectREFR* r)
{
    TESForm* a = (r->pObjectReference && r->pObjectReference->cFormType == 9) ? r->pObjectReference : 0;
    if (a)
        return a;
    TESFormB* b = (r->pObjectReference && r->pObjectReference->cFormType == 0x33) ? (TESFormB*)r->pObjectReference : 0;
    return b ? b->GetLinked() : 0;
}

// src: PC_PDB_2019 0x140404710
void TESObjectREFR::Release3DRelatedData()
{
    if (!Get3D())
        return;
    bool bWater = IsWaterRef();
    if (bWater)
        TES_DecrementPlaceableWaterCount(tes_f);
    RefHandle hRef = GetHandle();
    if (DAT_1459d75c0)
        AnimationObjects_ReleaseAnimationObjectForRef(DAT_1459d75c0, hRef);
    if (TESObjectREFR_IsFurniture(this)) {
        ExtraDataList* pExtra = spExtraList;
        WriteLockGuard kGuard(&pExtra->kLock);
        BaseExtraList_RemoveExtra_2((BaseExtraList*)pExtra->kBase, 0xd4);
    }
    if (ResolveDecalForm(this) && !TESForm_IsCreated(this)) {
        BGSDecalGroup* pGroup = GetDecalGroup();
        if (pGroup) {
            BGSDecalGroup_RemoveAllDecals(pGroup);
            ExtraDataList_SetDecalGroup(spExtraList, 0);
        }
        if (pParentCell && pParentCell->cCellState != 1)
            TESObjectCELL_RemoveDecalRef(pParentCell, hRef);
    }
    if (pObjectReference && pObjectReference->cFormType == 0x13 && pParentCell) {
        TESAudio_ExitAcousticSpaceBound(*this);
        BGSAcousticSpaceListener_Evict(*this);
    }
    if (!pParentCell)
        return;
    if (DAT_1459d70a8 == pObjectReference)
        TESObjectCELL_RemoveFlightAvoidArea(pParentCell, hRef);
    if (bWater)
        TESObjectREFR_RemoveWaterRefFromWaterSystem(this);
    if (pParentCell->cCellState != 1) {
        TESObjectCELL_RemoveAnimatedRef(pParentCell, hRef, *this, true);
        TESObjectCELL_RemoveEmittanceRef(pParentCell, hRef);
        if (bWater)
            TESObjectCELL_RemoveWaterRef(pParentCell, hRef);
    }
    if (pObjectReference)
        {
        TESBoundObject* pBase = (TESBoundObject*)pObjectReference;
        BaseVT* pVt = *(BaseVT**)pBase;
        pVt->pUnk318(pBase, Get3D());
    }
    BSPortalGraph* pGraph = TESObjectCELL_GetPortalGraph(pParentCell);
    if (!pGraph || !pObjectReference)
        return;
    if (pObjectReference == pRoomMarker) {
        if (!(unsigned char)((uiFormFlags >> 14) & 1)) {
            BSMultiBoundRoom* pRoom = ExtraDataList_GetRoom(spExtraList);
            if (pRoom)
                BSPortalGraph_RemoveRoom(pGraph, pRoom);
        }
    } else if (pObjectReference == pPlaneMarker) {
        BSOcclusionShape* pShape = ExtraDataList_GetOcclusionShape(spExtraList);
        if (pShape) {
            if (ExtraDataList_GetMultiBoundRef(spExtraList)) {
                TESObjectREFR* pBound = ExtraDataList_GetMultiBoundRef(spExtraList);
                BSMultiBoundRoom* pRoom = ExtraDataList_GetRoom(pBound->spExtraList);
                if (pRoom)
                    BSMultiBoundRoom_RemoveOccluder(pRoom, pShape);
                else
                    BSPortalGraph_RemoveOccluder(pGraph, pShape);
            } else {
                BSPortalGraph_RemoveOccluder(pGraph, pShape);
            }
        }
    } else if (pObjectReference == pPortalMarker) {
        BSPortal* pPortal = ExtraDataList_GetPortal(spExtraList);
        if (pPortal) {
            for (int i = 0; i < 2; i++) {
                PortalLinkedRefData* pData = ExtraDataList_GetPortalLinkedRefData(spExtraList);
                if (pData && pData->handles[i]) {
                    if (TESObjectREFR_GetMultiBoundRoom(RefHandle(pData->handles[i]))) {
                        BSMultiBoundRoomView* pRoom = TESObjectREFR_GetMultiBoundRoom(RefHandle(pData->handles[i]));
                        void* pPos = FindPortalNode(pRoom->pPortalHead, pPortal);
                        if (pPos)
                            NiTPointerListBase_RemovePos(&pRoom->pPortalHead, pPos);
                        if (i == 0)
                            ((BSPortalView*)pPortal)->pLink0 = 0;
                        else
                            ((BSPortalView*)pPortal)->pLink1 = 0;
                    }
                } else {
                    BSPortalGraph_RemovePortal(pGraph, pPortal);
                }
            }
        }
    }
}
}   // namespace f4m_140404710

// @f4 0x140405a60
// TESObjectREFR::Set3DVerySimple   tesobjectrefr.cpp:8859
namespace f4m_140405a70 {

struct CountedObject
{
    virtual void Slot00();
    virtual void Destroy();
    uint32_t refCount;
};

struct Slot
{
    uint64_t unk00;
    CountedObject* object;
};

struct Detail
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint32_t unk040;
    uint8_t kind;
};

struct Owner
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual bool IsLocked();
    uint64_t unk08;
    uint32_t flags;
    uint32_t id;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    Detail* detail;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    Slot* slot;
};

void BSPreCulledObjects_UpdateIDto3DMap(uint32_t id, CountedObject* object);
void TESObjectREFR_UnregisterFromPrecomputedVisibility(Owner* owner);
void TESObjectREFR_CreateLoadedData(Owner* owner);
void TESObjectREFR_RegisterWithPrecomputedVisibility(Owner* owner);
bool TESObjectREFR_TracksLoadEvents(Owner* owner);
void TESObjectREFR_Events_SendObjectLoaded(uint32_t id, bool flag);
void NiObjectGarbage_Add(CountedObject** object);
void TESObjectREFR_FreeLoadedData(Owner* owner);

void TESObjectREFR_Set3DVerySimple(Owner* owner, CountedObject* replacement)
{
    if (!(bool)((owner->flags >> 14) & 1) && !owner->IsLocked())
        BSPreCulledObjects_UpdateIDto3DMap(owner->id, replacement);
    if (owner->slot && owner->slot->object)
        TESObjectREFR_UnregisterFromPrecomputedVisibility(owner);
    if (replacement)
    {
        TESObjectREFR_CreateLoadedData(owner);
        Slot* slot = owner->slot;
        CountedObject* old = slot->object;
        if (old != replacement)
        {
            _InterlockedIncrement((long*)&replacement->refCount);
            slot->object = replacement;
            if (old)
            {
                uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
                if (remaining == 0)
                    old->Destroy();
            }
        }
        TESObjectREFR_RegisterWithPrecomputedVisibility(owner);
        if (TESObjectREFR_TracksLoadEvents(owner) && owner->detail && owner->detail->kind == 8)
            TESObjectREFR_Events_SendObjectLoaded(owner->id, true);
    }
    else if (owner->slot)
    {
        CountedObject* current = owner->slot->object;
        if (current)
            _InterlockedIncrement((long*)&current->refCount);
        NiObjectGarbage_Add(&current);
        CountedObject* held = current;
        if (held)
        {
            uint32_t remaining = _InterlockedDecrement((long*)&held->refCount);
            if (remaining == 0)
                held->Destroy();
        }
        TESObjectREFR_FreeLoadedData(owner);
    }
}
}   // namespace f4m_140405a70

// @f4 0x140405b80
// TESObjectREFR::TracksLoadEvents   tesobjectrefr.cpp:8956
namespace f4m_140405b90 {
// TESObjectREFR_TracksLoadEvents: unless the object or its base form has flag bit 22 set, requires flag 0x88 on
// the shared data (checked under the data's read lock). Then reports whether the data lacks
// state 4.

struct ReadWriteLock
{
    volatile long writerThread;
    volatile long lockValue;
};

void BSReadWriteLock_LockForRead(ReadWriteLock* a_lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* a_lock) throw();

struct ScopedReadLock
{
    explicit ScopedReadLock(ReadWriteLock* a_lock) throw() : lock(a_lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedReadLock() throw()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    ReadWriteLock* lock;
};

struct FlagSet
{
    unsigned char pad00[0x18];
};

bool BaseExtraList_HasExtra(FlagSet* a_flags, unsigned char a_flag) throw();

struct SharedData
{
    void* unk00;
    FlagSet flags;
    ReadWriteLock lock;
};

bool ExtraDataList_GetExtraFlag(SharedData* a_data, unsigned int a_state) throw();

struct BaseForm
{
    unsigned char pad00[0x10];
    unsigned int formFlags;
};

struct FlaggedObject
{
    bool TESObjectREFR_TracksLoadEvents();

    unsigned char pad000[0x10];
    unsigned int formFlags;
    unsigned char pad014[0xcc];
    BaseForm* baseForm;
    unsigned char pad0e8[0x18];
    SharedData* data;
};

inline bool HasFlag88(SharedData* a_data) throw()
{
    ScopedReadLock locker(&a_data->lock);
    return BaseExtraList_HasExtra(&a_data->flags, 0x88);
}

bool FlaggedObject::TESObjectREFR_TracksLoadEvents()
{
    if (((static_cast<unsigned char>(formFlags >> 22) & 1) ||
         (static_cast<unsigned char>(baseForm->formFlags >> 22) & 1) || HasFlag88(data)) &&
        !ExtraDataList_GetExtraFlag(data, 4)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140405b90

// @f4 0x1404081c0
// TESObjectREFR::UpdateReference3DStencilRef   tesobjectrefr.cpp:7756
namespace f4m_1404081d0 {
// Finds the object currently tied to a reference (the thread's current one when it is the same
// reference), asks it for its target and, when that target is flagged, runs an update on it.

extern __declspec(thread) void* TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) void* TESObjectREFR_pBackgroundLoading3D;

class Handle;

class Owner {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual Handle* GetTarget();  // +0x20
};

struct Slot {
    uint64_t unk00;
    Owner* owner;  // +0x08
};

struct Reference {
    uint8_t unk00[0xf0];
    Slot* slot;  // +0xf0
};

struct Info {
    uint8_t unk00[0x18];
    uint32_t flags;  // +0x18
};

Info* BSXFlags_Find(Owner* owner);
void BSVisit_TraverseScenegraphNodes_3(Handle* target, uint8_t** result);

void TESObjectREFR_UpdateReference3DStencilRef(Reference* ref)
{
    Owner* owner;
    if ((void*)ref == TESObjectREFR_pBackgroundLoadingRef) {
        owner = (Owner*)TESObjectREFR_pBackgroundLoading3D;
    } else {
        owner = 0;
        if (ref->slot)
            owner = ref->slot->owner;
    }
    if (owner) {
        Handle* target = owner->GetTarget();
        if (target) {
            Info* info = BSXFlags_Find(owner);
            uint32_t bit = info ? (info->flags & 2) : 0;
            if (bit) {
                uint8_t flag = 0;
                uint8_t* flagPtr = &flag;
                BSVisit_TraverseScenegraphNodes_3(target, &flagPtr);
            }
        }
    }
}
}   // namespace f4m_1404081d0

// @f4 0x140408260
// TESObjectREFR::ReplaceModel   tesobjectrefr.cpp:9016
namespace f4m_140408270 {
extern "C" void TESNPC_ReplaceRefModel(void* a, void* b);

struct Cls_140408270 {
    void** vtable;
    uint8_t unk08[0xd8];
    void* unk_e0;
};

struct Cls_140408270_e0 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" bool TESObjectREFR_ReplaceModel(Cls_140408270* self)
{
    void** vtbl = self->vtable;
    void* rdi = self->unk_e0;
    void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x510 / 8])(self);
    Cls_140408270_e0* rcx = static_cast<Cls_140408270_e0*>(self->unk_e0);
    if (rcx->unk1a == 0x2d) {
        if (*reinterpret_cast<void**>(rax) != nullptr) {
            TESNPC_ReplaceRefModel(rdi, self);
            void** vtbl2 = self->vtable;
            reinterpret_cast<void(*)(void*)>(vtbl2[0x500 / 8])(self);
        }
        return true;
    }
    void** vtbl3 = *reinterpret_cast<void***>(rcx);
    return reinterpret_cast<bool(*)(void*)>(vtbl3[0x290 / 8])(rcx);
}
}   // namespace f4m_140408270

// @f4 0x1404082d0
// TESObjectREFR::GetHasMandatoryAnimUpdate   tesobjectrefr.cpp:16291
namespace f4m_1404082e0 {
class DispatchInterface1404082e0_c {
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
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual uint64_t Invoke() = 0;
};

uint8_t TESObjectREFR_GetHasMandatoryAnimUpdate(uint64_t arg1)
{
    uint8_t result;
    const uint64_t callResult121 = reinterpret_cast<DispatchInterface1404082e0_c*>(arg1)->Invoke();
    if (!(static_cast<uint8_t>(callResult121) == 0)) {
        result = 1;
    } else {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
        const uint8_t value371 = *reinterpret_cast<const uint8_t*>(value301 + 0x1a);
        if (!(value371 != 0x20)) {
            const uint8_t value431 = *reinterpret_cast<const uint8_t*>(value301 + 0x130);
            result = ((static_cast<uint8_t>(static_cast<uint32_t>(value431)) >> 1) & 1);
        } else {
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_1404082e0

// @f4 0x140408350
// TESObjectREFR::GetModel   tesobjectrefr.cpp:9055
namespace f4m_140408360 {
struct B {
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void* target();
};

struct A {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void d61();
    virtual void d62();
    virtual void d63();
    virtual void d64();
    virtual void d65();
    virtual void d66();
    virtual void d67();
    virtual void d68();
    virtual void d69();
    virtual void d70();
    virtual void d71();
    virtual void d72();
    virtual void d73();
    virtual void d74();
    virtual void d75();
    virtual void d76();
    virtual void d77();
    virtual void d78();
    virtual void d79();
    virtual void d80();
    virtual void d81();
    virtual void d82();
    virtual void d83();
    virtual void d84();
    virtual void d85();
    virtual void d86();
    virtual void d87();
    virtual void d88();
    virtual void d89();
    virtual void d90();
    virtual void d91();
    virtual void d92();
    virtual void d93();
    virtual void d94();
    virtual void d95();
    virtual void d96();
    virtual void d97();
    virtual void d98();
    virtual void d99();
    virtual void d100();
    virtual void d101();
    virtual void d102();
    virtual void d103();
    virtual void d104();
    virtual void d105();
    virtual void d106();
    virtual void d107();
    virtual void d108();
    virtual void d109();
    virtual void d110();
    virtual void d111();
    virtual void d112();
    virtual void d113();
    virtual void d114();
    virtual void d115();
    virtual void d116();
    virtual void d117();
    virtual void d118();
    virtual void d119();
    virtual void d120();
    virtual void d121();
    virtual void d122();
    virtual void d123();
    virtual void d124();
    virtual void d125();
    virtual void d126();
    virtual void d127();
    virtual void d128();
    virtual void d129();
    virtual void d130();
    virtual void d131();
    virtual void d132();
    virtual void d133();
    virtual void d134();
    virtual void d135();
    virtual void d136();
    virtual void d137();
    virtual void d138();
    virtual void d139();
    virtual void d140();
    virtual void d141();
    virtual void d142();
    virtual void d143();
    virtual B* getB();
};

void* TESObjectREFR_GetModel(A* self) {
    void* r = 0;
    B* p = self->getB();
    if (p) r = p->target();
    return r;
}
}   // namespace f4m_140408360

// @f4 0x1404083c0
// TESObjectREFR::GetModelBoundHeight   tesobjectrefr.cpp:9092
namespace f4m_1404083d0 {
class Bound_1404083d0
{
public:
    NiPoint3 TESBoundObject_GetBoundMax() const;     // maximum corner
    NiPoint3 TESBoundObject_GetBoundMin() const;     // minimum corner
};

extern float DAT_142c48d60;             // 1.0

class Reference_1404083d0
{
public:
    float TESObjectREFR_GetModelBoundHeight() const;

    char pad000[0xE0];
    Bound_1404083d0* bound;             // 0xE0
};

// Height of the bound (max z - min z), 1.0 without one.
float Reference_1404083d0::TESObjectREFR_GetModelBoundHeight() const
{
    Bound_1404083d0* box = bound;
    if (box)
        return box->TESBoundObject_GetBoundMax().z - box->TESBoundObject_GetBoundMin().z;
    return DAT_142c48d60;
}
}   // namespace f4m_1404083d0

// @f4 0x140408420
// TESObjectREFR::GetTESModel   tesobjectrefr.cpp:9099
namespace f4m_140408430 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;

class TESForm : public BaseFormComponent {
public:
    enum FormType { kNPC = 0x2d };
    FormType GetFormType() const { return static_cast<FormType>(cFormType); }

private:
    const TESFileArray* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESBoundObject : public TESForm {};

namespace BSResource {
struct ID;
}

class TESModel : public BaseFormComponent {
public:
    bool HasModel() const { return model.QLength() != 0; }

private:
    BSFixedString model;
    BSResource::ID* textures;
    BSResource::ID* materials;
    uint32_t* addons;
    uint8_t textureCount, alternateTextureCount, addonCount, materialCount;
    uint8_t flags;
};

class BGSMaterialSwap;
class BGSModelMaterialSwap : public TESModel {
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;
};

enum SEX { kMale, kFemale };

class TESNPC : public TESBoundObject {
public:
    SEX GetSex();
};

class TESRace : public TESForm {
public:
    char raceComponents[0xa0];
    TESModel pSkeletonModel[2];
};

class ExtraDataList {
public:
    TESModel* GetModelSwap() const;
};

class TESBipedModelForm {
public:
    BGSModelMaterialSwap* GetWorldTESModel(SEX sex);
};

struct ArmorFormView14014d840;
void* GetArmorComponentFromForm(ArmorFormView14014d840* form);

class TESObjectREFR : public TESForm {
public:
    virtual TESModel* GetTESModel() const;
    TESForm* GetOwner() const;

private:
    TESRace* GetRace() const
    {
        struct RaceVTable {
            const void* precedingMethods[145];
            TESRace* (*getRace)(const TESObjectREFR*);
        };
        return (*reinterpret_cast<const RaceVTable* const*>(this))->getRace(this);
    }

    char referenceFields[0xc0];
    TESBoundObject* objectReference;
    char beforeExtraList[0x18];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x140408430
TESModel* TESObjectREFR::GetTESModel() const
{
    TESModel* model = spExtraList->GetModelSwap();
    if (model)
        return model;

    TESBoundObject* base = objectReference;
    SEX sex = kMale;
    if (base) {
        if (base->GetFormType() != TESForm::kNPC) {
            model = dynamic_cast<TESModel*>(base);
        } else if (TESRace* race = GetRace()) {
            model = &race->pSkeletonModel[static_cast<TESNPC*>(base)->GetSex()];
            if (!model->HasModel())
                model = &race->pSkeletonModel[kMale];
        } else {
            model = nullptr;
        }
        if (model)
            return model;
    }
    TESBipedModelForm* armorModel = static_cast<TESBipedModelForm*>(
        GetArmorComponentFromForm(reinterpret_cast<ArmorFormView14014d840*>(objectReference)));
    if (armorModel) {
        TESForm* owner = GetOwner();
        if (owner && owner->GetFormType() == TESForm::kNPC)
            sex = static_cast<TESNPC*>(owner)->GetSex();
        return armorModel->GetWorldTESModel(sex);
    }
    return model;
}
}   // namespace f4m_140408430

// @f4 0x140408650
// TESObjectREFR::ShouldAttachLightsFor3D   tesobjectrefr.cpp:23679
namespace f4m_140408660 {
extern "C" void* TESObjectREFR_FindReferenceFor3D();
extern "C" bool TES_IsCellLoaded(void* a, void* b, bool c);
extern "C" void* tes_f;

struct Cls_140408660 {
    uint8_t unk00[0x20];
    uint8_t unk20[8];
    volatile long refCount;
    uint8_t unk2c[0x8c];
    void* unk_b8;
    uint8_t unk_c0[0x30];
    void* unk_f0;
};

struct RefCounted_140408660 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool TESObjectREFR_ShouldAttachLightsFor3D()
{
    bool result = false;
    void* ptr = TESObjectREFR_FindReferenceFor3D();
    if (ptr != nullptr) {
        Cls_140408660* obj = static_cast<Cls_140408660*>(ptr);
        _InterlockedIncrement(&obj->refCount);
        void** vtbl = *reinterpret_cast<void***>(obj);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(obj);
        if (r != nullptr) {
            void* rdx = obj->unk_b8;
            if (rdx != nullptr) {
                if (TES_IsCellLoaded(tes_f, rdx, true)) {
                    result = true;
                } else {
                    void* rax = obj->unk_f0;
                    if (rax != nullptr) {
                        *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rax) + 0x20) |= 0x4000;
                    }
                }
            } else {
                void* rax = obj->unk_f0;
                if (rax != nullptr) {
                    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rax) + 0x20) |= 0x4000;
                }
            }
        }
        RefCounted_140408660* rc = reinterpret_cast<RefCounted_140408660*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
    return result;
}
}   // namespace f4m_140408660

// @f4 0x1404088e0
// TESObjectREFR::GetBoundMin   tesobjectrefr.cpp:7972
namespace f4m_1404088f0 {
class BSFixedString_1404089d0;
class NiExtraData_1404089d0;

class NiPoint3_1404089d0
{
public:
    NiPoint3_1404089d0() {}
    NiPoint3_1404089d0(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3_1404089d0(const NiPoint3_1404089d0& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    NiPoint3_1404089d0 operator-(const NiPoint3_1404089d0& kPt) const
    {
        NiPoint3_1404089d0 kDiff(*this);
        kDiff.x -= kPt.x;
        kDiff.y -= kPt.y;
        kDiff.z -= kPt.z;
        return kDiff;
    }

    float x;
    float y;
    float z;
};

class NiObjectNET_1404089d0
{
public:
    virtual ~NiObjectNET_1404089d0();
    virtual void DeleteThis();

    NiExtraData_1404089d0* NiObjectNET_GetExtraData(const BSFixedString_1404089d0& kKey) const;

    long m_uiRefCount;
};

class NiAVObject_1404089d0 : public NiObjectNET_1404089d0
{
};

class BSBound_1404089d0
{
public:
    char pad00[0x18];
    NiPoint3_1404089d0 kCenter;
    NiPoint3_1404089d0 kExtents;
};

template <class T>
class NiPointer_1404089d0
{
public:
    NiPointer_1404089d0(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer_1404089d0()
    {
        if (m_pObject) {
            long lCount = _InterlockedDecrement(&m_pObject->m_uiRefCount);
            if (lCount == 0)
                m_pObject->DeleteThis();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESBoundObject_1404089d0
{
public:
    NiPoint3_1404089d0 TESBoundObject_GetBoundMin() const;
};

class TESObjectREFR_1404089d0;

struct LOADED_REF_DATA_1404089d0
{
    char pad00[0x8];
    NiAVObject_1404089d0* data3D;
};

extern __declspec(thread) NiAVObject_1404089d0* TESObjectREFR_pBackgroundLoading3D;
extern __declspec(thread) TESObjectREFR_1404089d0* TESObjectREFR_pBackgroundLoadingRef;

extern BSFixedString_1404089d0 BSBound_TagS;

class TESObjectREFR_1404089d0
{
public:
    virtual NiPoint3_1404089d0 TESObjectREFR_GetBoundMin() const throw();

    NiAVObject_1404089d0* Get3D() const
    {
        NiAVObject_1404089d0* p3D = 0;
        if (this == TESObjectREFR_pBackgroundLoadingRef)
            p3D = TESObjectREFR_pBackgroundLoading3D;
        else if (loadedData)
            p3D = loadedData->data3D;
        return p3D;
    }

    char pad008[0xd8];
    TESBoundObject_1404089d0* pObjectReference;
    char pad0E8[0x8];
    LOADED_REF_DATA_1404089d0* loadedData;
};

NiPoint3_1404089d0 TESObjectREFR_1404089d0::TESObjectREFR_GetBoundMin() const throw()
{
    NiPointer_1404089d0<NiAVObject_1404089d0> sp3D(Get3D());
    if (sp3D) {
        BSBound_1404089d0* pBound = (BSBound_1404089d0*)sp3D->NiObjectNET_GetExtraData(BSBound_TagS);
        if (pBound) {
            NiPoint3_1404089d0 kMin = pBound->kCenter - pBound->kExtents;
            return kMin;
        }
    }
    return pObjectReference->TESBoundObject_GetBoundMin();
}
}   // namespace f4m_1404088f0

// @f4 0x1404089c0
// TESObjectREFR::GetBoundMax   tesobjectrefr.cpp:7995
namespace f4m_1404089d0 {
// addr: 0x1404089d0
// src: PC_PDB_2019 0x1404089d0
// src: reasoned from the reference layout and bound extra data
// TESObjectREFR::GetBoundMax: the maximum corner of the reference's bounds, from the loaded 3D's bound extra data
// (center + extents) when there is one, else from the base object.

class BSFixedString_1404089d0;
class NiExtraData_1404089d0;

// src: PC_PDB_2019 (NiPoint3_1404089d0)
class NiPoint3_1404089d0
{
public:
    NiPoint3_1404089d0() {}
    NiPoint3_1404089d0(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    NiPoint3_1404089d0 operator+(const NiPoint3_1404089d0& kPt) const
    {
        NiPoint3_1404089d0 kSum(*this);
        kSum.x += kPt.x;
        kSum.y += kPt.y;
        kSum.z += kPt.z;
        return kSum;
    }
    NiPoint3_1404089d0(const NiPoint3_1404089d0& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 (NiRefObject + NiObjectNET_1404089d0, only what this function uses)
class NiObjectNET_1404089d0
{
public:
    virtual ~NiObjectNET_1404089d0();
    virtual void DeleteThis();

    // NiObjectNET::GetExtraData
    NiExtraData_1404089d0* NiObjectNET_GetExtraData(const BSFixedString_1404089d0& kKey) const;

    long m_uiRefCount;  // 08
};

class NiAVObject_1404089d0 : public NiObjectNET_1404089d0
{
};

// src: PC_PDB_2019 (BSBound_1404089d0 extra data: a box as center + half extents)
class BSBound_1404089d0
{
public:
    char pad00[0x18];
    NiPoint3_1404089d0 kCenter;   // 18
    NiPoint3_1404089d0 kExtents;  // 24
};

// src: Gamebryo NiPointer_1404089d0
template <class T>
class NiPointer_1404089d0
{
public:
    NiPointer_1404089d0(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer_1404089d0()
    {
        if (m_pObject) {
            long lCount = _InterlockedDecrement(&m_pObject->m_uiRefCount);
            if (lCount == 0)
                m_pObject->DeleteThis();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


// src: PC_PDB_2019
class TESBoundObject_1404089d0
{
public:
    NiPoint3_1404089d0 TESBoundObject_GetBoundMax() const;  // TESBoundObject_1404089d0::GetBoundMax (not in the symbol map yet)
};

class TESObjectREFR_1404089d0;

// src: PC_PDB_2019 (TESObjectREFR_1404089d0::LoadedData, only what this function uses)
struct LOADED_REF_DATA_1404089d0
{
    char pad00[0x8];
    NiAVObject_1404089d0* data3D;  // 08
};

extern __declspec(thread) TESObjectREFR_1404089d0* TESObjectREFR_pBackgroundLoadingRef;  // this thread's player-in-first-person reference
extern __declspec(thread) NiAVObject_1404089d0* TESObjectREFR_pBackgroundLoading3D;     // its first-person 3D
extern BSFixedString_1404089d0 BSBound_TagS;                      // "BBX" (the bound extra data's name)

// src: PC_PDB_2019 (TESObjectREFR_1404089d0, only what this function uses)
class TESObjectREFR_1404089d0
{
public:
    virtual NiPoint3_1404089d0 TESObjectREFR_GetBoundMax() const throw();

    NiAVObject_1404089d0* Get3D() const
    {
        NiAVObject_1404089d0* p3D = 0;
        if (this == TESObjectREFR_pBackgroundLoadingRef)
            p3D = TESObjectREFR_pBackgroundLoading3D;
        else if (loadedData)
            p3D = loadedData->data3D;
        return p3D;
    }

    char pad008[0xd8];
    TESBoundObject_1404089d0* pObjectReference;  // 0e0
    char pad0E8[0x8];
    LOADED_REF_DATA_1404089d0* loadedData;       // 0f0
};

NiPoint3_1404089d0 TESObjectREFR_1404089d0::TESObjectREFR_GetBoundMax() const throw()
{
    NiPointer_1404089d0<NiAVObject_1404089d0> sp3D(Get3D());
    if (sp3D) {
        BSBound_1404089d0* pBound = (BSBound_1404089d0*)sp3D->NiObjectNET_GetExtraData(BSBound_TagS);
        if (pBound) {
            NiPoint3_1404089d0 kMax = pBound->kCenter + pBound->kExtents;
            return kMax;
        }
    }
    return pObjectReference->TESBoundObject_GetBoundMax();
}
}   // namespace f4m_1404089d0

// @f4 0x140408aa0
// TESObjectREFR::GetBoundMax   tesobjectrefr.cpp:8019
namespace f4m_140408ab0 {
// Type descriptor passed to the cast/lookup NiObjectNET_GetExtraData.
extern char BSBound_TagS;
// Default position (three consecutive floats), also used by MovementPlannerAgentReturnDataSmallDelta_ctor.
extern const float NiPoint3_ZERO;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

struct Vec3_140408ab0
{
    float x, y, z;

    Vec3_140408ab0() {}
    Vec3_140408ab0(float px, float py, float pz) : x(px), y(py), z(pz) {}

    Vec3_140408ab0 operator+(const Vec3_140408ab0& other) const
    {
        Vec3_140408ab0 sum;
        sum.x = x + other.x;
        sum.y = y + other.y;
        sum.z = z + other.z;
        return sum;
    }
};

struct Bound_140408ab0
{
    char pad00[0x18];
    Vec3_140408ab0 origin;   // 0x18
    Vec3_140408ab0 offset;   // 0x24
};

Bound_140408ab0* NiObjectNET_GetExtraData(void* object, void* type) throw();

// Returns origin + offset of the object's bound, or the default position when the object has none.
Vec3_140408ab0 TESObjectREFR_GetBoundMax_2(void* object)
{
    Bound_140408ab0* bound = object ? NiObjectNET_GetExtraData(object, &BSBound_TagS) : 0;
    if (bound)
    {
        Vec3_140408ab0 origin = bound->origin;
        return origin + bound->offset;
    }
    return Vec3_140408ab0(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8);
}
}   // namespace f4m_140408ab0

// @f4 0x140408b30
// TESObjectREFR::GetBoundCenter   tesobjectrefr.cpp:8041
namespace f4m_140408b40 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& o) { y = o.y; z = o.z; x = o.x; return *this; }
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator+(const NiPoint3& o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
};

class TESObjectREFR {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void vfn68();
    virtual void vfn69();
    virtual void vfn70();
    virtual void vfn71();
    virtual void vfn72();
    virtual void vfn73();
    virtual void vfn74();
    virtual void vfn75();
    virtual void vfn76();
    virtual void vfn77();
    virtual void vfn78();
    virtual void vfn79();
    virtual void vfn80();
    virtual void vfn81();
    virtual void vfn82();
    virtual void vfn83();
    virtual void vfn84();
    virtual void vfn85();
    virtual void vfn86();
    virtual void vfn87();
    virtual void vfn88();
    virtual void vfn89();
    virtual void vfn90();
    virtual void vfn91();
    virtual void vfn92();
    virtual void vfn93();
    virtual void vfn94();
    virtual void vfn95();
    virtual void vfn96();
    virtual void vfn97();
    virtual void vfn98();
    virtual void vfn99();
    virtual void vfn100();
    virtual void vfn101();
    virtual void vfn102();
    virtual void vfn103();
    virtual void vfn104();
    virtual void vfn105();
    virtual void vfn106();
    virtual void vfn107();
    virtual void vfn108();
    virtual void vfn109();
    virtual void vfn110();
    virtual void vfn111();
    virtual void vfn112();
    virtual void vfn113();
    virtual void vfn114();
    virtual void vfn115();
    virtual void vfn116();
    virtual void vfn117();
    virtual void vfn118();
    virtual void vfn119();
    virtual void vfn120();
    virtual void vfn121();
    virtual void vfn122();
    virtual void vfn123();
    virtual void vfn124();
    virtual void vfn125();
    virtual void vfn126();
    virtual void vfn127();
    virtual void vfn128();
    virtual void vfn129();
    virtual void vfn130();
    virtual void vfn131();
    virtual void vfn132();
    virtual void vfn133();
    virtual void vfn134();
    virtual void vfn135();
    virtual void vfn136();
    virtual void vfn137();
    virtual void vfn138();
    virtual void vfn139();
    virtual void vfn140();
    virtual void vfn141();
    virtual void vfn142();
    virtual void vfn143();
    virtual void vfn144();
    virtual void vfn145();
    virtual void vfn146();
    virtual NiPoint3& GetBoundMax(NiPoint3& r) const;
    virtual NiPoint3& GetBoundMin(NiPoint3& r) const;
    NiPoint3& GetBoundCenter(NiPoint3& arBoundCenter) const;
};

// src: PC_PDB_2019 0x140408b40
NiPoint3& TESObjectREFR::GetBoundCenter(NiPoint3& arBoundCenter) const
{
    NiPoint3 pts[2];
    arBoundCenter = (GetBoundMin(pts[1]) + GetBoundMax(pts[0])) * 0.5f;
    return arBoundCenter;
}
}   // namespace f4m_140408b40

// @f4 0x140408bc0
// TESObjectREFR::GetObjectCenter   tesobjectrefr.cpp:8050
namespace f4m_140408bd0 {
// src: PC_PDB_2019 0x140408bd0 (function name, parameter name, local name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; NiPoint3A and NiMatrix3::operator* as brief
//      023's proven forms have them)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, constructors, assignment, operator+, operator*)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(x * fScalar, y * fScalar, z * fScalar); }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator+); a point held in one SSE
// register, 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(pt, *this)); }
};

// src: PDB 1.10.155 (members)
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PDB 1.10.155 (member, operator*); column i is entry i
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        return NiPoint3A(m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z,
                         m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z,
                         m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t unknown020[0x10];
};

// src: PDB 1.10.155 (the destructor in slot 0, GetBoundMin / GetBoundMax in slots 147 / 148, GetOrientation,
// GetObjectCenter, member); the other slots by their offset
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;

    NiMatrix3& GetOrientation(NiMatrix3& arRot) const;
    NiPoint3& GetObjectCenter(NiPoint3& arObjectCenter) const;

    uint8_t unknown008[0xB8];
    OBJ_REFR data;  // C0
};

// The centre of the reference's bound box in the world: the box's middle, turned by the reference's orientation and
// moved to its location.
NiPoint3& TESObjectREFR::GetObjectCenter(NiPoint3& arObjectCenter) const
{
    NiMatrix3 orientation;
    arObjectCenter = data.Location + GetOrientation(orientation) * ((GetBoundMax() + GetBoundMin()) * 0.5f);
    return arObjectCenter;
}
}   // namespace f4m_140408bd0

// @f4 0x140408d10
// TESObjectREFR::ProcessEvent   tesobjectrefr.cpp:16334
namespace f4m_140408d20 {
// An inventory object as far as this handler looks at it.
struct BoundObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    void* unk2E0;
};

// What changed in an inventory: the kind of change and the object it affected.
struct InventoryEvent {
    uint16_t changeType;
    BoundObject* object;
};

struct Biped;

// The part of a reference that comes before its inventory event sink.
class ReferenceBase {
public:
    virtual void Unknown000();
    virtual void Unknown001();
    virtual void Unknown002();
    virtual void Unknown003();
    virtual void Unknown004();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void Unknown007();
    virtual void Unknown008();
    virtual void Unknown009();
    virtual void Unknown010();
    virtual void Unknown011();
    virtual void Unknown012();
    virtual void Unknown013();
    virtual void Unknown014();
    virtual void Unknown015();
    virtual void Unknown016();
    virtual void Unknown017();
    virtual void Unknown018();
    virtual void Unknown019();
    virtual void Unknown020();
    virtual void Unknown021();
    virtual void Unknown022();
    virtual void Unknown023();
    virtual void Unknown024();
    virtual void Unknown025();
    virtual void Unknown026();
    virtual void Unknown027();
    virtual void Unknown028();
    virtual void Unknown029();
    virtual void Unknown030();
    virtual void Unknown031();
    virtual void Unknown032();
    virtual void Unknown033();
    virtual void Unknown034();
    virtual void Unknown035();
    virtual void Unknown036();
    virtual void Unknown037();
    virtual void Unknown038();
    virtual void Unknown039();
    virtual void Unknown040();
    virtual void Unknown041();
    virtual void Unknown042();
    virtual void Unknown043();
    virtual void Unknown044();
    virtual void Unknown045();
    virtual void Unknown046();
    virtual void Unknown047();
    virtual void Unknown048();
    virtual void Unknown049();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void Unknown052();
    virtual void Unknown053();
    virtual void Unknown054();
    virtual void Unknown055();
    virtual void Unknown056();
    virtual void Unknown057();
    virtual void Unknown058();
    virtual void Unknown059();
    virtual void Unknown060();
    virtual void Unknown061();
    virtual void Unknown062();
    virtual void Unknown063();
    virtual void Unknown064();
    virtual void Unknown065();
    virtual void Unknown066();
    virtual void Unknown067();
    virtual void Unknown068();
    virtual void Unknown069();
    virtual void Unknown070();
    virtual void Unknown071();
    virtual void Unknown072();
    virtual void Unknown073();
    virtual void Unknown074();
    virtual void Unknown075();
    virtual void Unknown076();
    virtual void Unknown077();
    virtual void Unknown078();
    virtual void Unknown079();
    virtual void Unknown080();
    virtual void Unknown081();
    virtual void Unknown082();
    virtual void Unknown083();
    virtual void Unknown084();
    virtual void Unknown085();
    virtual void Unknown086();
    virtual void Unknown087();
    virtual void Unknown088();
    virtual void Unknown089();
    virtual void Unknown090();
    virtual void Unknown091();
    virtual void Unknown092();
    virtual void Unknown093();
    virtual void Unknown094();
    virtual void Unknown095();
    virtual void Unknown096();
    virtual void Unknown097();
    virtual void Unknown098();
    virtual void Unknown099();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Unknown110();
    virtual void Unknown111();
    virtual void Unknown112();
    virtual void Unknown113();
    virtual void Unknown114();
    virtual void Unknown115();
    virtual void Unknown116();
    virtual void Unknown117();
    virtual void Unknown118();
    virtual void Unknown119();
    virtual void Unknown120();
    virtual void Unknown121();
    virtual void Unknown122();
    virtual void Unknown123();
    virtual void Unknown124();
    virtual void Unknown125();
    virtual void Unknown126();
    virtual void Unknown127();
    virtual void Unknown128();
    virtual void Unknown129();
    virtual void Unknown130();
    virtual void Unknown131();
    virtual void Unknown132();
    virtual void Unknown133();
    virtual void Unknown134();
    virtual void Unknown135();
    virtual void Unknown136();
    virtual void Unknown137();
    virtual void Unknown138();
    virtual void Unknown139();
    virtual Biped* GetBiped();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// Receives inventory events.  src: modding community (BSTEventSink, ProcessEvent in slot 1)
class InventoryEventSink {
public:
    virtual void Unknown0();
    virtual uint32_t ProcessEvent(const InventoryEvent& event, void* source);
};

class TESObjectREFR;
void TESObjectREFR_AttachEmbeddedWeapon(TESObjectREFR* reference, BoundObject* object, Biped* biped);
void TESObjectREFR_DetachEmbeddedWeapon(TESObjectREFR* reference, BoundObject* object, Biped* biped);

// A placed object in the world.  src: RTTI (the class owning this virtual function)
class TESObjectREFR : public ReferenceBase, public InventoryEventSink {
public:
    virtual uint32_t ProcessEvent(const InventoryEvent& event, void* source);

    // Reacts to a change of kind 2 to an object.
    void OnObjectChange2(BoundObject* object)
    {
        if (ShowsObject(object)) {
            TESObjectREFR_AttachEmbeddedWeapon(this, object, GetBiped());
        }
    }

    // Reacts to a change of kind 3 to an object.
    void OnObjectChange3(BoundObject* object)
    {
        if (ShowsObject(object)) {
            TESObjectREFR_DetachEmbeddedWeapon(this, object, GetBiped());
        }
    }

    // Whether a change to the object concerns what this reference shows: a weapon (form type 0x2B) with data at
    // 0x2E0, while the reference has data at 0xF0.
    bool ShowsObject(const BoundObject* object) const { return object->formType == 0x2B && object->unk2E0 && unkF0; }

    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    void* unkF0;
};

// Handles an inventory event: changes of kind 2 and 3 to a shown weapon update the reference through the two
// routines. Always lets the event continue (0).
// src: modding community (BSTEventSink virtual function 1, ProcessEvent)
uint32_t TESObjectREFR::ProcessEvent(const InventoryEvent& event, void* source)
{
    if (event.changeType == 2) {
        OnObjectChange2(event.object);
    } else if (event.changeType == 3) {
        OnObjectChange3(event.object);
    }
    return 0;
}
}   // namespace f4m_140408d20

// @f4 0x140409470
// TESObjectREFR::TalkingSequenceStart   tesobjectrefr.cpp:23540
namespace f4m_140409480 {
struct NiObjectNET;
struct TESObjectREFR;

// Thread-local talking state.  // src: PDB 1.10.155
extern "C" __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;
extern "C" __declspec(thread) NiObjectNET* TESObjectREFR_pBackgroundLoading3D;

extern "C" const float DAT_142c48d60;

struct NiControllerSequence;
struct NiControllerManager;
struct ExtraDataList;

// src: PDB 1.10.155
struct TESForm {
    char pad[0x1a];
    unsigned char cFormType;
};

// src: PDB 1.10.155
struct LOADED_REF_DATA {
    char pad[8];
    NiObjectNET* m_pObject;
};

// src: PDB 1.10.155
struct ExtraSayToTopicInfo {
    char pad[0x58];
    NiControllerSequence* pTalkingSequence;
};

// src: PDB 1.10.155
struct TESObjectREFR {
    char pad0[0xe0];
    TESForm* pObjectReference;
    char pad1[8];
    LOADED_REF_DATA* pLoadedData;
    char pad2[8];
    ExtraDataList* spExtraList;
};

// src: PDB 1.10.155
struct BSFixedString {
    char* m_pString;
};

// GetSayToTopicInfoExtraData  // src: PDB 1.10.155
extern "C" ExtraSayToTopicInfo* ExtraDataList_GetSayToExtra(const ExtraDataList* aList);
// NiControllerManager::GetNiControllerManager  // src: PDB 1.10.155
extern "C" NiControllerManager* NiControllerManager_GetNiControllerManager(NiObjectNET* aObject);
// NiControllerManager::GetSequenceByName  // src: PDB 1.10.155
extern "C" NiControllerSequence* NiControllerManager_GetSequenceByName(NiControllerManager* aManager, const BSFixedString* aName);
// BSFixedString::BSFixedString  // src: PDB 1.10.155
extern "C" BSFixedString* BSFixedString_ctor(BSFixedString* aString, const char* aText);
// BSFixedString::~BSFixedString  // src: PDB 1.10.155
extern "C" void BSFixedString_dtor(BSFixedString* aString);
// NiControllerSequence::Activate  // src: PDB 1.10.155
extern "C" void NiControllerSequence_Activate(NiControllerSequence* aSequence, bool aFlags, bool aImmediate,
                              float aTime, float aEase, void* aPartner, bool aOverwrite);
// NiControllerSequence::Update  // src: PDB 1.10.155
extern "C" void NiControllerSequence_Update(NiControllerSequence* aSequence, float aTime, bool aImmediate);

// TESObjectREFR::TalkingSequenceStart  // src: PDB 1.10.155
void TESObjectREFR_TalkingSequenceStart(TESObjectREFR* aThis)
{
    NiObjectNET* pObject = nullptr;
    if (aThis == TESObjectREFR_pBackgroundLoadingRef) {
        pObject = TESObjectREFR_pBackgroundLoading3D;
    } else {
        LOADED_REF_DATA* pLoadedData = aThis->pLoadedData;
        if (pLoadedData != nullptr)
            pObject = pLoadedData->m_pObject;
    }

    ExtraSayToTopicInfo* pSayTo = ExtraDataList_GetSayToExtra(aThis->spExtraList);
    if (pSayTo == nullptr)
        return;
    if (aThis->pObjectReference->cFormType != 28)
        return;
    if (pObject == nullptr)
        return;

    NiControllerManager* pManager = NiControllerManager_GetNiControllerManager(pObject);
    if (pManager == nullptr)
        return;

    BSFixedString name;
    pSayTo->pTalkingSequence = NiControllerManager_GetSequenceByName(pManager, BSFixedString_ctor(&name, "Talking"));
    BSFixedString_dtor(&name);

    NiControllerSequence* pSequence = pSayTo->pTalkingSequence;
    if (pSequence == nullptr)
        return;

    const bool immediate = true;
    NiControllerSequence_Activate(pSequence, immediate, immediate, DAT_142c48d60, 0.0f, nullptr, false);
    NiControllerSequence_Update(pSayTo->pTalkingSequence, 0.0f, true);
}
}   // namespace f4m_140409480

// @f4 0x140409590
// TESObjectREFR::TalkingSequenceUpdate   tesobjectrefr.cpp:23563
namespace f4m_1404095a0 {
// src: PC_PDB_2019 0x1404095a0
// TESObjectREFR::TalkingSequenceUpdate (Shared/TESForms/World/TESObjectREFR.cpp): drives the talking animation
// sequence of a speaking reference, from the lip-sync phonemes of the playing line when its lip file is loaded,
// otherwise by sweeping the sequence back and forth.

enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

class ExtraDataList;

// src: PC_PDB_2019 (BSSoundHandle, reduced)
class BSSoundHandle
{
public:
    unsigned int GetPlaybackPosition() const;

    unsigned int uiSoundID;     // 00
    bool bAssumeSuccess;        // 04
    int eState;                 // 08
};

// src: PC_PDB_2019 (NiControllerSequence, reduced)
class NiControllerSequence
{
public:
    void Update(float fTime, bool bUpdateInterpolators);

    char m_unk00[0x44];
    float m_fFrequency;         // 44
    float m_fBeginKeyTime;      // 48
    float m_fEndKeyTime;        // 4c
    float m_fLastTime;          // 50
    char m_unk54[0x14];
    int m_eState;               // 68
};

// src: PC_PDB_2019 (LipSynchAnim, reduced)
class LipSynchAnim
{
public:
    bool GetPhonemesForTime(float fTime, float* pPhonemes, unsigned int uiNumPhonemes, SEX eSex);

    void* pVTable;              // 00
    unsigned int uiNumPhonemes; // 08
};

// src: PC_PDB_2019 (BSResource entry holding a lip-sync animation, reduced)
struct LipSynchAnimEntry
{
    char m_unk00[0xc];
    volatile unsigned int uiCtrl;   // 0c
    char m_unk10[0x10];
    LipSynchAnim* pData;        // 20

    // Loaded or loaded-and-in-use: the animation can be read.
    bool IsLoaded() const
    {
        unsigned int uiState = uiCtrl & 0x70000000;
        return uiState == 0x30000000 || uiState == 0x40000000;
    }
};

// src: PC_PDB_2019 (ExtraSayToTopicInfo, reduced)
class ExtraSayToTopicInfo
{
public:
    char m_unk00[0x30];
    BSSoundHandle SoundHandle;              // 30
    char m_unk3c[0x1c];
    NiControllerSequence* pSequence;        // 58
    LipSynchAnimEntry* pLipEntry;           // 60
};

BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* apList);

extern float DAT_145b5b6d0;         // seconds since the last frame
extern const float DAT_142c4b194;   // 0.001f, milliseconds to seconds
extern bool bdirectionUp_f;          // bdirectionUp

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    void TalkingSequenceUpdate();

    char m_unk00[0x100];
    ExtraDataList* spExtraList;     // 100
};

void TESObjectREFR::TalkingSequenceUpdate()
{
    ExtraDataList* pList = spExtraList;
    ExtraSayToTopicInfo* pSayTo = (ExtraSayToTopicInfo*)GetSayToTopicInfoExtraData(pList);
    if (pSayTo && pSayTo->pSequence && pSayTo->pSequence->m_eState != 0)
    {
        float fDelta = DAT_145b5b6d0;
        float fTime = 0.0f;
        float fLength = (pSayTo->pSequence->m_fEndKeyTime - pSayTo->pSequence->m_fBeginKeyTime) / pSayTo->pSequence->m_fFrequency;
        if (pSayTo->pLipEntry)
        {
            if (pSayTo->pLipEntry->IsLoaded())
            {
                LipSynchAnim* pLip = pSayTo->pLipEntry->pData;
                float fPosition = pSayTo->SoundHandle.GetPlaybackPosition() * DAT_142c4b194;
                unsigned int uiCount = pLip->uiNumPhonemes;
                if (fPosition >= 0.0f)
                {
                    float fphoneme[44];
                    pLip->GetPhonemesForTime(fPosition, fphoneme, uiCount, SEX_MALE);
                    for (unsigned int i = 0; i < uiCount; ++i)
                    {
                        if (fphoneme[i] > fTime)
                            fTime = fphoneme[i];
                    }
                    fTime *= fLength;
                }
            }
        }
        else
        {
            fTime = pSayTo->pSequence->m_fLastTime;
            if (bdirectionUp_f)
            {
                fTime += fDelta;
                if (fTime >= fLength)
                {
                    fTime = fLength;
                    bdirectionUp_f = false;
                }
            }
            else
            {
                fTime -= fDelta;
                if (!(fTime >= 0.0f))
                {
                    fTime = 0.0f;
                    bdirectionUp_f = true;
                }
            }
        }
        pSayTo->pSequence->Update(fTime, true);
    }
}
}   // namespace f4m_1404095a0

// @f4 0x1404097a0
// TESObjectREFR::TalkingSequenceStop   tesobjectrefr.cpp:23635
namespace f4m_1404097b0 {
struct TESObjectREFR;
struct Object2;
struct Object3;
struct Object4;

struct TESObjectREFR
{
    uint8_t pad0[0xf0];
    Object3* pLoadedData; // +0xf0
    uint8_t padf8[0x8];
    void* m100; // +0x100
};

struct Object2
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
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
    virtual void* vf40(float, int);
};

struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    __int64 m10; // +0x10
    int m18; // +0x18
};

extern __declspec(thread) void* TESObjectREFR_pBackgroundLoading3D;
extern __declspec(thread) void* TESObjectREFR_pBackgroundLoadingRef;
Object2* ExtraDataList_GetSayToExtra(void*);
void* NiAVObject_UpdateSelected(void*, void*);
void* NiControllerSequence_Update(void*, float, unsigned char);

void TESObjectREFR_TalkingSequenceStop(TESObjectREFR* apThis)
{
    StackObj20 tmp;
    Object2* result;
    void* result2;
    void* result3;
    void* result4;
    result = (Object2*)ExtraDataList_GetSayToExtra(apThis->m100);
    if (result != 0 && result->m58 != 0)
    {
        result2 = NiControllerSequence_Update(result->m58, 0.0f, 1);
        void* value3;
        if ((void*)apThis == (void*)TESObjectREFR_pBackgroundLoadingRef)
        {
            value3 = TESObjectREFR_pBackgroundLoading3D;
        }
        else
        {
            if (apThis->pLoadedData == 0)
            {
                goto L_a2;
            }
            value3 = apThis->pLoadedData->m8;
        }
        if (value3 != 0)
        {
            tmp.m0 = 0;
            tmp.m8 = 0;
            tmp.m10 = 3;
            tmp.m18 = 0;
            result3 = NiAVObject_UpdateSelected(value3, &tmp);
        }
        L_a2: ;
        result4 = result->m58->vf40(0.0f, 0);
        result->m58 = 0;
    }
}
}   // namespace f4m_1404097b0

// @f4 0x140409870
// TESObjectREFR::GetBiped   tesobjectrefr.cpp:10291
namespace f4m_140409880 {
extern int DAT_1459d7578;
extern void* spanim_f;
void atexit_f(void (*)());
void GetBiped_2_destroy_spanim();

void* TESObjectREFR_GetBiped()
{
    if ((DAT_1459d7578 & 1) == 0)
    {
        spanim_f = 0;
        DAT_1459d7578 = DAT_1459d7578 | 1;
        atexit_f(GetBiped_2_destroy_spanim);
    }
    return &spanim_f;
}
}   // namespace f4m_140409880

// @f4 0x1404099c0
// TESObjectREFR::GetDismembered   tesobjectrefr.cpp:10221
namespace f4m_1404099d0 {
extern "C" void* ExtraDataList_GetDismembermentExtra(const void* extraDataList);

struct ExtraData_1404099d0 {
    uint8_t unk00[0x18];
    uint16_t flags;
    uint8_t unk1a[0x16];
    uint32_t unk30;
};

extern "C" bool TESObjectREFR_GetDismembered(void* self, uint32_t index)
{
    ExtraData_1404099d0* data = static_cast<ExtraData_1404099d0*>(ExtraDataList_GetDismembermentExtra(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x100)));
    if (data == nullptr) {
        return false;
    }
    if (index == 0x1A) {
        return data->unk30 != 0;
    }
    return (data->flags & (1U << index)) != 0;
}
}   // namespace f4m_1404099d0

// @f4 0x140409a50
// TESObjectREFR::GetDismembermentAppliedTo3D   tesobjectrefr.cpp:10243
namespace f4m_140409a60 {
struct Owner { char pad00[0x100]; void* extraData; };
struct LimbFlags { char pad00[0x1a]; uint16_t bits; char pad1c[0x14]; int32_t field30; };
extern "C" void* ExtraDataList_GetDismembermentExtra(void* extraDataList);
bool TESObjectREFR_GetDismembermentAppliedTo3D(Owner* self, int32_t part)
{
    LimbFlags* data = (LimbFlags*)ExtraDataList_GetDismembermentExtra(self->extraData);
    if (data == NULL)
        return false;

    if (part == 0x1a)
        return data->field30 != 0;

    return (data->bits & (1u << part)) != 0;
}
}   // namespace f4m_140409a60

// @f4 0x140409b30
// TESObjectREFR::AttachWeapon   tesobjectrefr.cpp:9155
namespace f4m_140409b40 {
// src: PC_PDB_2019 0x140409b40

struct TESObjectREFR;
struct BipedAnim;

extern unsigned int _tls_index;
extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) BipedAnim* TESObjectREFR_pBackgroundLoading3D;

class TESForm
{
public:
    virtual ~TESForm();
};

struct BipedAnim
{
    unsigned int refCount;
};

struct BipedHolder
{
    BipedAnim* ptr;
};

struct LoadedData
{
    uint8_t pad[8];
    BipedAnim* biped;
};

struct ObjectVTable
{
    void* pad[161];
    BipedHolder* (*slot161)(TESForm* self, bool value);
    BipedHolder* (*slot162)(TESForm* self);
};

struct BGSEquipIndex
{
    unsigned int value;
};

struct WeaponInstance
{
    uint8_t pad[8];
    TESForm* form;
};

struct TESObjectREFR : public TESForm
{
    uint8_t pad[0xe8];
    LoadedData* loadedData;
    uint8_t rest[0x180];

    void AttachWeapon(const WeaponInstance& weapon, BGSEquipIndex index);
};

extern "C" void PlayerCharacter_RemovePlayerLights(void* player);
extern "C" void BipedAnim_AttachBipedWeapon(BipedAnim* biped, const WeaponInstance& weapon, BGSEquipIndex index);
extern "C" void BipedAnim_dtor(BipedAnim* biped);
extern "C" void MemoryManager_Deallocate(void* buffer, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* buffer, void* fence);
extern "C" unsigned int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* pPlayer;

void TESObjectREFR::AttachWeapon(const WeaponInstance& weapon, BGSEquipIndex index)
{
    TESObjectREFR* self = this;
    BipedAnim* biped = nullptr;
    if (self == TESObjectREFR_pBackgroundLoadingRef)
    {
        biped = TESObjectREFR_pBackgroundLoading3D;
    }
    else
    {
        LoadedData* data = self->loadedData;
        if (!data)
            return;
        biped = data->biped;
    }
    if (!biped)
        return;

    BipedAnim* current = nullptr;
    if (self == TESObjectREFR_pPlayerRefr)
    {
        PlayerCharacter_RemovePlayerLights(pPlayer);
        BipedHolder* holder = ((ObjectVTable*)*(void**)self)->slot161(self, true);
        BipedAnim* raw = holder->ptr;
        if (raw)
        {
            current = raw;
            _InterlockedIncrement((long*)&raw->refCount);
            BipedAnim_AttachBipedWeapon(raw, weapon, index);
        }
        BipedHolder* secondHolder = ((ObjectVTable*)*(void**)self)->slot161(self, false);
        BipedAnim* second = secondHolder->ptr;
        if (second != current)
        {
            BipedAnim* old = current;
            current = second;
            if (second)
                _InterlockedIncrement((long*)&second->refCount);
            if (old)
            {
                if (_InterlockedDecrement((long*)&old->refCount) == 0)
                {
                    BipedAnim_dtor(old);
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(DAT_1438cc980, old, false);
                }
            }
        }
        biped = current;
    }
    else
    {
        BipedHolder* holder = ((ObjectVTable*)*(void**)self)->slot162(self);
        BipedAnim* first = holder->ptr;
        if (!first)
            return;
        _InterlockedIncrement((long*)&first->refCount);
        biped = first;
    }

    if (!biped)
        return;
    BipedAnim_AttachBipedWeapon(biped, weapon, index);
    if (_InterlockedDecrement((long*)&biped->refCount) == 0)
    {
        BipedAnim_dtor(biped);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, biped, false);
    }
}
}   // namespace f4m_140409b40

// @f4 0x14040a360
// TESObjectREFR::CreateInventoryList   tesobjectrefr.cpp:1237
namespace f4m_14040a370 {
extern int DAT_1438cce00;
extern int BSUntypedPointerHandle_hNull;
extern unsigned char DAT_1438cc980[];
void* BSPointerHandleManagerInterface_CreateHandle(void*, void*);
void* BGSInventoryList_ctor(void*, void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void BSTEventSource_RegisterSink_2(void*, void*);

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
    uint8_t pad41[0xb7];
    void* mf8;
};

void TESObjectREFR_CreateInventoryList(Object* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 0x80, 0, 0);
    void* value7;
    if (result != 0)
    {
        int tmp;
        if (!(apArg1 != 0 && ((*(int*)((uint8_t*)apArg1 + 0x28)) & 0x3ff) == 0))
        {
            BSPointerHandleManagerInterface_CreateHandle(&tmp, apArg1);
            void* result5 = BGSInventoryList_ctor(result, apArg2, &tmp);
            value7 = result5;
        }
        else
        {
            tmp = BSUntypedPointerHandle_hNull;
            void* result3 = BGSInventoryList_ctor(result, apArg2, &tmp);
            value7 = result3;
        }
    }
    else
    {
        value7 = result;
    }
    apArg1->mf8 = value7;
    BSTEventSource_RegisterSink_2(apArg1->mf8, &apArg1->m40);
}
}   // namespace f4m_14040a370

// @f4 0x14040a4b0
// TESObjectREFR::UpdateMultiBoundPrimitive   tesobjectrefr.cpp:15074
namespace f4m_14040a4c0 {
struct TESObjectREFR;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct NiMatrix3;

struct TESObjectREFR
{
    uint8_t pad0[0xc0];
    unsigned char mc0;
    uint8_t padc1[0xf];
    int md0;
    int md4;
    int md8;
    uint8_t paddc[0x24];
    void* m100;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object3* vf4(void*);
    int m8;
};

struct __declspec(align(16)) NiPoint4
{
    float m0;
    float m4;
    float m8;
    float mc;
    void Set(float a, float b, float c, float d) { m0 = a; m4 = b; m8 = c; mc = d; }
    NiPoint4& operator=(const NiPoint4& other) { Set(other.m0, other.m4, other.m8, other.mc); return *this; }
};

struct NiMatrix3
{
    NiPoint4 mRow[3];
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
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
    virtual int vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void* vf48(void*);
    int m8;
    uint8_t padc[0x34];
    NiMatrix3 m40; // +0x40
};

struct Object4
{
    int m0;
    float m4;
    float m8;
    float mc;
    int m10;
    float m14;
    float m18;
    float m1c;
    int m20;
    float m24;
    float m28;
    float m2c;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
    uint8_t padc[0xc];
    Object7* m18;
};

struct Object6
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object8
{
    uint8_t pad0[0x10];
    int m10;
    int m14;
    int m18;
    uint8_t pad1c[0x4];
    int m20;
    float m24;
    float m28;
    float m2c;
    int m30;
    float m34;
    float m38;
    float m3c;
    int m40;
    float m44;
    float m48;
    float m4c;
    uint8_t pad50[0x4];
    unsigned char m54;
};

extern "C" void* op_new(int);
extern "C" Object5* ExtraDataList_GetMultiBound(void*);
extern "C" void* ExtraDataList_SetMultiBound(void*, void*);
extern "C" Object8* ExtraDataList_GetOcclusionShape(void*);
extern "C" Object2* ExtraDataList_GetPrimitive(void*);
extern "C" NiMatrix3* TESObjectREFR_GetOrientation(void*, void*);
extern "C" Object6* BSMultiBound_ctor(void*);

void TESObjectREFR_UpdateMultiBoundPrimitive(TESObjectREFR* apThis)
{
    NiMatrix3 rot;
    NiMatrix3 rot2;
    Object2* primitive = (Object2*)ExtraDataList_GetPrimitive(apThis->m100);
    Object5* multibound = (Object5*)primitive;
    if (primitive != 0)
    {
        Object5* result = (Object5*)ExtraDataList_GetMultiBound(apThis->m100);
        Object5* value30 = (Object5*)primitive;
        if (result != 0 && primitive->m8 != 2)
        {
            ExtraDataList_SetMultiBound(apThis->m100, 0);
            Object3* shape = (Object3*)primitive->vf4((uint8_t*)apThis + 0xc0);
            shape->vf48((uint8_t*)apThis + 0xd0);
            int kind = shape->vf40();
            if (kind == 2)
            {
                NiMatrix3& orientation = *TESObjectREFR_GetOrientation(apThis, &rot);
                shape->m40 = orientation;
            }
            Object5* newMultiBound = (Object5*)ExtraDataList_GetMultiBound(apThis->m100);
            Object5* value26;
            if (newMultiBound != 0)
            {
                _InterlockedIncrement((long*)&newMultiBound->m8);
                value26 = newMultiBound;
            }
            else
            {
                void* memory = op_new(0x20);
                if (memory != 0)
                {
                    Object6* created = (Object6*)BSMultiBound_ctor(memory);
                    if (created != 0)
                    {
                        _InterlockedIncrement((long*)&created->m8);
                        newMultiBound = (Object5*)created;
                    }
                }
                ExtraDataList_SetMultiBound(apThis->m100, newMultiBound);
                value26 = newMultiBound;
            }
            if ((void*)value26->m18 != (void*)shape)
            {
                Object7* oldShape = value26->m18;
                _InterlockedIncrement((long*)&shape->m8);
                value26->m18 = (Object7*)shape;
                if (oldShape != 0)
                {
                    long oldCount = _InterlockedDecrement((long*)&oldShape->m8);
                    if (oldCount == 0)
                    {
                        oldShape->vf1();
                    }
                }
            }
            long newCount = _InterlockedDecrement((long*)&value26->m8);
            if (newCount == 0)
            {
                value26->vf1();
            }
            value30 = value26;
        }
        multibound = value30;
    }
    Object8* occlusion = (Object8*)ExtraDataList_GetOcclusionShape(apThis->m100);
    if (occlusion != 0)
    {
        occlusion->m10 = apThis->md0;
        occlusion->m14 = apThis->md4;
        occlusion->m18 = apThis->md8;
        (&occlusion->m54)[0] = 1;
        NiMatrix3& orientation2 = *TESObjectREFR_GetOrientation(apThis, &rot2);
        *(NiMatrix3*)&occlusion->m20 = orientation2;
        (&occlusion->m54)[0] = 1;
    }
}
}   // namespace f4m_14040a4c0

// @f4 0x14040b5a0
// TESObjectREFR::GetFormDetailedString   tesobjectrefr.cpp:1425
namespace f4m_14040b5b0 {
// src: PC_PDB_2019 0x14040b5b0
// TESObjectREFR::GetFormDetailedString: "<type> Form '<editor id>' (<form id>) to <base> in Cell <cell>".

// src: modding community (form type table: one entry per ENUM_FORM_ID, the type name at +8)
struct FORM_ENUM_STRING
{
    unsigned int uiFormType;    // 00
    const char* pFormString;    // 08
    unsigned int uiChunkID;     // 10
};
extern FORM_ENUM_STRING formEnumString[];
extern const char DAT_142c4bb83[];   // ""

// src: PC_PDB_2019 (TESForm vtable slot 26 is GetFormDetailedString, slot 58 GetFormEditorID)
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
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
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
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual const char* GetFormEditorID() const;

    void* pSourceFiles;             // 08
    unsigned int iFormFlags;        // 10
    unsigned int iFormID;           // 14
    unsigned short sInGameFormFlags; // 18
    unsigned char cFormType;        // 1a
};

// src: PC_PDB_2019 (TESObjectCELL, fields this function uses)
class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    char cellBases[0x40 - 0x20];    // 20 TESFullName
    unsigned char cCellFlags;       // 40
    char cellData[0xc8 - 0x41];     // 41
    TESForm* pWorldSpace;           // c8
};

// src: PC_PDB_2019 (OBJ_REFR, only the base object is used)
struct OBJ_REFR
{
    float fAngle[4];                // 00
    float fLocation[4];             // 10
    TESForm* pObjectReference;      // 20
};

// src: PC_PDB_2019 (TESObjectREFR: TESForm at 0, then BSHandleRefObject, event sinks and interfaces)
class TESObjectREFR : public TESForm
{
public:
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    // slot 190: the cell this reference is saved in (reasoned name)
    virtual TESObjectCELL* GetSaveParentCell() const;

    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;

    char refBases[0xb8 - 0x20];     // 20 BSHandleRefObject, event sinks, interfaces
    TESObjectCELL* pParentCell;     // b8
    OBJ_REFR data;                  // c0
};

// src: PC_PDB_2019 0x1400431d0
int FormatTextBuffer(char* apDest, size_t auiSize, const char* apFormat, ...);

// src: PC_PDB_2019 0x14040b5b0
void TESObjectREFR::GetFormDetailedString(char* apDest, unsigned int auiSize) const
{
    char pbasestring[260];
    pbasestring[0] = 0;
    TESForm* pBase = data.pObjectReference;
    if (pBase)
    {
        unsigned int uiFormID = pBase->iFormID;
        const char* pTypeName = formEnumString[pBase->cFormType].pFormString;
        FormatTextBuffer(pbasestring, 260, " to %s form '%s' (%08X)", pTypeName, pBase->GetFormEditorID(), uiFormID);
    }

    char pworldstring[260];
    pworldstring[0] = 0;
    TESObjectCELL* pCell = pParentCell ? pParentCell : GetSaveParentCell();
    if (pCell && !pCell->IsInterior() && pCell->pWorldSpace)
    {
        TESForm* pWorld = pCell->pWorldSpace;
        unsigned int uiWorldID = pWorld->iFormID;
        FormatTextBuffer(pworldstring, 260, " in WorldSpace '%s' (%08X)", pWorld->GetFormEditorID(), uiWorldID);
    }

    char cellString[512];
    cellString[0] = 0;
    if (pParentCell)
    {
        pParentCell->GetFormDetailedString(cellString, 512);
    }

    FormatTextBuffer(apDest, auiSize, "%s Form '%s' (%08X)%s in Cell %s", formEnumString[cFormType].pFormString,
                     DAT_142c4bb83, iFormID, pbasestring, cellString);
}
}   // namespace f4m_14040b5b0

// @f4 0x14040b720
// TESObjectREFR::SetTextData   tesobjectrefr.cpp:1307
namespace f4m_14040b730 {
extern "C" {
    void ExtraDataList_SetTextData(void* param1);
}

struct TargetObject {
    void* vtable;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint16_t unk_field_31; 
    void* unk_field_0x100;
};

void TESObjectREFR_SetTextData(TargetObject* self) {
    void* arg_rcx = self->unk_field_0x100;
    ExtraDataList_SetTextData(arg_rcx);

    void* vtable = self->vtable;
    int32_t arg_edx = 0x80000000;

    typedef void (*VirtualFuncPtr)(TargetObject*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(self, arg_edx);
}
}   // namespace f4m_14040b730

// @f4 0x14040ba90
// TESObjectREFR::HasDisplayFullName   tesobjectrefr.cpp:1388
namespace f4m_14040baa0 {
// A lock taken and released through the two routines.
struct DataLock {
    void BSReadWriteLock_LockForRead() throw();
    void BSReadWriteLock_UnlockRead() throw();
};

// Holds a lock for the length of a scope.
struct DataLockGuard {
    DataLockGuard(DataLock& target) throw() : lock(&target) { lock->BSReadWriteLock_LockForRead(); }
    ~DataLockGuard() throw()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    DataLock* lock;
};

struct ExtraDataTable {
    bool BaseExtraList_HasExtra(uint8_t type) const throw();
};

// The extra data attached to a reference, guarded by its lock.
struct ExtraDataList {
    // Whether the list has data of the given type.
    bool HasType(uint8_t type) throw()
    {
        DataLockGuard guard(lock);
        return table.BaseExtraList_HasExtra(type);
    }

    uint64_t unk00;
    ExtraDataTable table;
    uint8_t unk09;
    uint16_t unk0A;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    DataLock lock;
};

struct BaseForm;
const char* TESFullName_GetFullName(BaseForm* form) throw();

struct Reference {
    bool TESObjectREFR_HasDisplayFullName();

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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    BaseForm* baseForm;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    ExtraDataList* extraList;
};

// Whether the reference has extra data of type 0x99 or, failing that, its base form has a non-empty text.
bool Reference::TESObjectREFR_HasDisplayFullName()
{
    if (!extraList->HasType(0x99)) {
        const char* text = TESFullName_GetFullName(baseForm);
        if (!text || *text == 0) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14040baa0

// @f4 0x14040bca0
// TESObjectREFR::GetWorldLocation   tesobjectrefr.cpp:11677
namespace f4m_14040bcb0 {
// src: reasoned (stand-in layout)
class TESForm { public: char pad[0x40]; };
class TESObjectCELL : public TESForm { public: char pad2[0x88]; TESForm* pWorld;
    TESForm* GetWorldSpace() { if (*(uint8_t*)((char*)this + 0x40) & 1) return 0; return pWorld; } };
class ExtraDataList { public: TESObjectCELL* GetPersistentCell() const; };
class BGSWorldLocation { public: float x, y, z; TESForm* pSpace; };
class TESObjectREFR {
public:
    char pad[0xb8];
    TESObjectCELL* pParentCell;
    char pad2[0x10];
    float px, py, pz;
    char pad3[0x24];
    ExtraDataList* spExtraList;
    BGSWorldLocation GetWorldLocation() const;
};
static_assert(sizeof(TESForm) == 0x40, "");

// src: PC_PDB_2019 0x14040bcb0
BGSWorldLocation TESObjectREFR::GetWorldLocation() const {
    TESForm* space;
    TESObjectCELL* cell = pParentCell;
    if (cell) {
        space = cell->GetWorldSpace();
        if (!space) space = cell;
    } else {
        TESObjectCELL* pc = spExtraList->GetPersistentCell();
        space = pc ? pc->GetWorldSpace() : 0;
    }
    BGSWorldLocation r;
    r.x = px; r.y = py; r.z = pz; r.pSpace = space;
    return r;
}
}   // namespace f4m_14040bcb0

// @f4 0x14040c1c0
// TESObjectREFR::SetLocationOnReferenceX   tesobjectrefr.cpp:11835
namespace f4m_14040c1d0 {
extern "C" void TESObjectREFR_SetLocationOnReference(void* self, void* vec);

struct Cls_14040c1d0 {
    uint8_t unk00[0xd0];
    float field_d0;
    float field_d4;
    float field_d8;
};

extern "C" void TESObjectREFR_SetLocationOnReferenceX(Cls_14040c1d0* self, float value)
{
    self->field_d0 = value;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    float y = self->field_d4;
    float z = self->field_d8;
    float vec[4];
    vec[1] = y;
    vec[2] = z;
    vec[0] = value;
    TESObjectREFR_SetLocationOnReference(self, vec);
}
}   // namespace f4m_14040c1d0

// @f4 0x14040c210
// TESObjectREFR::SetLocationOnReferenceY   tesobjectrefr.cpp:11845
namespace f4m_14040c220 {
struct NiPoint3
{
    volatile float x;
    volatile float y;
    volatile float z;
};

struct OBJ_REFR
{
    uint8_t pad0[0x10];
    NiPoint3 loc;
};

struct TESObjectREFR
{
    uint8_t pad0[0xc0];
    OBJ_REFR data;
    void TESObjectREFR_SetLocationOnReferenceY(float afY);
};

extern "C" void TESObjectREFR_SetLocationOnReference(TESObjectREFR*, const NiPoint3&);

void TESObjectREFR::TESObjectREFR_SetLocationOnReferenceY(float afY)
{
    data.loc.y = afY;
    float xValue = data.loc.x;
    float zValue = data.loc.z;
    NiPoint3 loc;
    loc.x = xValue;
    loc.z = zValue;
    loc.y = afY;
    TESObjectREFR_SetLocationOnReference(this, loc);
}
}   // namespace f4m_14040c220

// @f4 0x14040c6c0
// TESObjectREFR::IsActivationBlocked   tesobjectrefr.cpp:23439
namespace f4m_14040c6d0 {
class BGSKeyword;
class TBO_InstanceData;
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
enum EXTRA_FLAGS_ENUM { kBlockActivation = 1 };
class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
    bool GetExtraFlag(EXTRA_FLAGS_ENUM) const;
};
extern "C" BGSKeyword* DAT_1459d74b8;
class TESObjectREFR {
public:
    const IKeywordFormBase& KeywordForm() const { return *reinterpret_cast<const IKeywordFormBase*>(reinterpret_cast<const char*>(this) + 0x50); }
    const ExtraDataList* ExtraData() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
    bool IsActivationBlocked() const;
};

// src: PC_PDB_2019 0x14040c6d0
bool TESObjectREFR::IsActivationBlocked() const
{
    const BGSKeyword* keyword = DAT_1459d74b8;
    bool blockedByKeyword;
    if (keyword) {
        const TBO_InstanceData* instance = ExtraData()->GetInstanceData();
        blockedByKeyword = KeywordForm().HasKeyword(keyword, instance);
    } else {
        blockedByKeyword = false;
    }
    return ExtraData()->GetExtraFlag(kBlockActivation) || blockedByKeyword;
}
}   // namespace f4m_14040c6d0

// @f4 0x14040ec50
// TESObjectREFR::GetRefRespawns   tesobjectrefr.cpp:6171
namespace f4m_14040ec60 {
// False when TESForm_IsCreated holds; otherwise asks the base object (+0xe0) by its form type: type 0x1f answers with
// bit 1 of its byte at +0x149, type 0x2d with bit 3 of +0x70, anything else is true unless bit 30 of this
// reference's flags (+0x10) is set. Real names unknown.

struct BaseObject14040ec60
{
    uint32_t GetFormType() const { return formType; }
    bool IsFlag70Bit3() const { return (flags70 >> 3) & 1; }
    bool IsFlag149Bit1() const { return ((uint32_t)flags149 >> 1) & 1; }

    char unk000[0x1a];
    uint8_t formType;     // 1a
    char unk01b[0x70 - 0x1b];
    uint32_t flags70;     // 70
    char unk074[0x149 - 0x74];
    int8_t flags149;      // 149
};

struct Reference14040ec60
{
    bool TESObjectREFR_GetRefRespawns();
    bool TESForm_IsCreated();
    bool IsFlagBit30() const { return (formFlags >> 30) & 1; }

    char unk000[0x10];
    uint32_t formFlags;          // 10
    char unk014[0xe0 - 0x14];
    BaseObject14040ec60* base;   // e0
};

bool Reference14040ec60::TESObjectREFR_GetRefRespawns()
{
    if (!TESForm_IsCreated()) {
        BaseObject14040ec60* object = base;
        bool result;
        switch (object->GetFormType()) {
        case 0x1f:
            result = object->IsFlag149Bit1();
            break;
        case 0x2d:
            result = object->IsFlag70Bit3();
            break;
        default:
            result = !IsFlagBit30();
            break;
        }
        return result;
    }
    return false;
}
}   // namespace f4m_14040ec60

// @f4 0x14040efe0
// TESObjectREFR::GetCurrentLocation   tesobjectrefr.cpp:11916
namespace f4m_14040eff0 {
// The location a reference is in: the player's current location for the player; otherwise the location of its
// parent cell, or, for an exterior cell found through slot BE, the world space's location at the reference's
// position, or else the location its extra data holds.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 (TESObjectREFRs.h, TESForms.h,
// PlayerCharacter.h); virtual slots CommonLibF4 does not name here are named by their offsets.
class BGSLocation;     // src: RTTI
class ExtraDataList;   // src: RTTI
class TESWorldSpace;   // src: RTTI

// src: CommonLibF4 NiPoint3.h (a NiPoint3 aligned to 16 bytes)
struct __declspec(align(16)) NiPoint3A : NiPoint3
{
};

class TESBoundObject;   // src: RTTI

// src: CommonLibF4 TESObjectREFRs.h
struct OBJ_REFR
{
    NiPoint3A angle;                   // 00
    NiPoint3A location;                // 10
    TESBoundObject* objectReference;   // 20
};

// src: RTTI (TESObjectCELL); fields after CommonLibF4 TESForms.h
class TESObjectCELL
{
public:
    uint8_t unknown000[0x40];
    uint16_t cellFlags;          // 40 (bit 0: interior)
    uint8_t unknown042[0x86];
    TESWorldSpace* worldSpace;   // C8
};

// src: RTTI (PlayerCharacter); currentLocation after CommonLibF4 PlayerCharacter.h
class PlayerCharacter
{
public:
    uint8_t unknown000[0xCC8];
    BGSLocation* currentLocation;   // CC8
};

// PlayerCharacter::singleton (src: CommonLibF4 PlayerCharacter.h id 303410; F4SE 0.6.23 g_player)
extern PlayerCharacter* pPlayer;

// src: RTTI (TESObjectREFR); fields and slot BE after CommonLibF4 TESObjectREFRs.h and TESForms.h (TESForm formID)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknownVirtual018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknownVirtual0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual TESObjectCELL* GetSaveParentCell() const;   // BE

    BGSLocation* TESObjectREFR_GetCurrentLocation() const;

    uint8_t unknown008[0xC];
    uint32_t formID;                // 14
    uint8_t unknown018[0xA0];
    TESObjectCELL* parentCell;      // B8
    OBJ_REFR data;                  // C0
    uint8_t unknown0F0[0x10];
    ExtraDataList* extraList;       // 100 (a BSTSmartPointer in CommonLibF4)
};

BGSLocation* TESObjectCELL_GetLocation(TESObjectCELL* cell);                                   // the cell's location
BGSLocation* TESWorldSpace_GetLocationForWorldCoord(TESWorldSpace* worldSpace, const NiPoint3& position);   // the location at a position
BGSLocation* ExtraDataList_GetLocation(ExtraDataList* extraList);                              // the location the extra data holds

BGSLocation* TESObjectREFR::TESObjectREFR_GetCurrentLocation() const
{
    if (formID == 0x14) {
        return pPlayer->currentLocation;
    }
    if (parentCell) {
        return TESObjectCELL_GetLocation(parentCell);
    }
    TESObjectCELL* cell = GetSaveParentCell();
    if (cell && !(cell->cellFlags & 1) && cell->worldSpace) {
        return TESWorldSpace_GetLocationForWorldCoord(cell->worldSpace, data.location);
    }
    return ExtraDataList_GetLocation(extraList);
}
}   // namespace f4m_14040eff0

// @f4 0x14040f1c0
// TESObjectREFR::GetSpace   tesobjectrefr.cpp:11902
namespace f4m_14040f1d0 {
uint64_t ExtraDataList_GetPersistentCell(uint64_t);

int64_t TESObjectREFR_GetSpace(int64_t argument1)



{

  int64_t value1;

  int64_t value2;

  

  value1 = *(int64_t *)(argument1 + 0xb8);

  if (value1 != 0) {

    if (((*(uint8_t *)(value1 + 0x40) & 1) != 0) ||

       (value2 = *(int64_t *)(value1 + 200), *(int64_t *)(value1 + 200) == 0)) {

      value2 = value1;

    }

    return value2;

  }

  value1 = ExtraDataList_GetPersistentCell((uint64_t)(*(uint64_t *)(argument1 + 0x100)));

  if ((value1 != 0) && ((*(uint8_t *)(value1 + 0x40) & 1) == 0)) {

    return *(int64_t *)(value1 + 200);

  }

  return 0;

}
}   // namespace f4m_14040f1d0

// @f4 0x14040f220
// TESObjectREFR::GetInterior   tesobjectrefr.cpp:12038
namespace f4m_14040f230 {
struct ReferenceState
{
    uint8_t stateHeader[0x40];
    uint8_t flags;
    uint8_t stateData[0x87];
    void* attachment;
};

struct ObjectReference;

struct ReferenceDispatch
{
    void* earlierMethods[190];
    ReferenceState* (*GetFallbackState)(ObjectReference* reference);
};

struct ObjectReference
{
    ReferenceDispatch* dispatch;
    uint8_t referenceData[0xb0];
    ReferenceState* state;

    uint8_t TESObjectREFR_GetInterior();
};

uint8_t ObjectReference::TESObjectREFR_GetInterior()
{
    uint8_t allowed = 1;
    if (state)
    {
        allowed &= state->flags;
    }
    else
    {
        ReferenceState* fallback = dispatch->GetFallbackState(this);
        if (fallback && !(fallback->flags & 1))
            allowed = fallback->attachment ? 0 : allowed;
    }
    return allowed;
}
}   // namespace f4m_14040f230

// @f4 0x14040f280
// TESObjectREFR::GetWorldSpace   tesobjectrefr.cpp:12059
namespace f4m_14040f290 {
class TESObjectREFR;
class TESWorldSpace;

// A cell: bit 0 of its flags marks an interior, and an exterior cell knows its worldspace.  src: F4SE 0.6.23 (GameForms.h)
class TESObjectCELL {
public:
    char unk00[0x40];
    uint32_t flags;
    char unk44[0xc8 - 0x44];
    TESWorldSpace* worldSpace;
};

struct TESObjectREFR_vtbl {
    void* unk000[190];
    TESObjectCELL* (*GetSaveParentCell)(TESObjectREFR* self);
};

class TESObjectREFR {
public:
    TESObjectREFR_vtbl* vtbl;
    char unk08[0xb8 - 0x08];
    TESObjectCELL* parentCell;

    TESWorldSpace* GetWorldspace();
};

// The worldspace the reference stands in; none in an interior.  src: F4SE 0.6.23 (GameReferences.h)
TESWorldSpace* TESObjectREFR::GetWorldspace()
{
    TESObjectCELL* cell = parentCell;
    if (!cell) {
        cell = vtbl->GetSaveParentCell(this);
        if (!cell)
            return nullptr;
    }
    return (cell->flags & 1) ? nullptr : cell->worldSpace;
}
}   // namespace f4m_14040f290

// @f4 0x14040f2c0
// TESObjectREFR::GetSaveParentCell   tesobjectrefr.cpp:12076
namespace f4m_14040f2d0 {
uint64_t ExtraDataList_GetPersistentCell(uint64_t, uint32_t, uint32_t, uint64_t);

uint64_t TESObjectREFR_GetSaveParentCell(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0xb8);
    if ((static_cast<uint8_t>((value1 >> 10)) & 1) != 0) {
        if (value2 == 0) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
            return ExtraDataList_GetPersistentCell(value3, (value1 >> 10), value1, arg4);
        }
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x40);
        if ((value3 & 1) != 0) {
            return value2;
        }
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
        return ExtraDataList_GetPersistentCell(value4, (value1 >> 10), value1, arg4);
    }
    if ((static_cast<uint8_t>((value1 >> 14)) & 1) == 0) {
        return value2;
    }
    if (value2 == 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
        return ExtraDataList_GetPersistentCell(value3, (value1 >> 10), (value1 >> 14), arg4);
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x40);
    if ((value3 & 1) != 0) {
        return value2;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
    return ExtraDataList_GetPersistentCell(value4, (value1 >> 10), (value1 >> 14), arg4);
}
}   // namespace f4m_14040f2d0

// @f4 0x14040f300
// TESObjectREFR::SetParentCell   tesobjectrefr.cpp:11860
namespace f4m_14040f310 {
class NiNode;
class TESObjectREFR;
class TESBoundObject;
class TESFileArray;
class ModelLoader {
public:
    bool IsReferenceQueued(const TESObjectREFR* reference) const;
};
extern const ModelLoader* DAT_1458cee90;
extern const float DAT_142c4b1f4;

class TESForm {
public:
    virtual ~TESForm();

    enum { kVisibleWhenDistant = 0x8000, kActorReference = 0x41 };

    bool IsVisibleWhenDistant() const { return (formFlags >> 15) & 1; }

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectCELL : public TESForm {
public:
    NiNode* Get3D() const;
    void DecQueuedRefCount();
    void DecCriticalQueuedRefCount();
    void DecQueuedDistantRefCount(TESObjectREFR* reference);
    void IncQueuedRefCount();
    void IncCriticalQueuedRefCount();
    void IncQueuedDistantRefCount(TESObjectREFR* reference);
    float GetExteriorWaterHeight();
    bool HasWater() const { return (cellFlags >> 1) & 1; }

    char cellComponents[0x20];
    uint16_t cellFlags;
};

class TESBoundObject : public TESForm {};
class Actor;

struct LoadedRefData {
    char precedingData[0x18];
    float waterHeight;
    char waterReferences[6];
    uint16_t waterRefCount;
};

class TESObjectREFR : public TESForm {
public:
    virtual void SetParentCell(TESObjectCELL* cell);

private:
    Actor* AsActor() { return formType == kActorReference ? reinterpret_cast<Actor*>(this) : nullptr; }
    bool UsesDistant3D() const
    {
        return (formFlags & kVisibleWhenDistant) || (baseObject && baseObject->IsVisibleWhenDistant());
    }

    char referenceComponents[0x98];
    TESObjectCELL* parentCell;
    char rotationAndPosition[0x20];
    TESBoundObject* baseObject;
    void* referenceRuntime;
    LoadedRefData* loadedData;
};

// src: PC_PDB_2019 0x14040f310
void TESObjectREFR::SetParentCell(TESObjectCELL* cell)
{
    if (DAT_1458cee90->IsReferenceQueued(this)) {
        if (parentCell && parentCell->Get3D()) {
            parentCell->DecQueuedRefCount();
            if (!AsActor()) {
                parentCell->DecCriticalQueuedRefCount();
            }
            if (UsesDistant3D()) {
                parentCell->DecQueuedDistantRefCount(this);
            }
        }
        if (!cell) {
            goto setParentCell;
        }
        if (cell->Get3D()) {
            cell->IncQueuedRefCount();
            if (!AsActor()) {
                cell->IncCriticalQueuedRefCount();
            }
            if (UsesDistant3D()) {
                cell->IncQueuedDistantRefCount(this);
            }
        }
    }

    if (cell && loadedData && loadedData->waterRefCount == 0) {
        float waterHeight;
        if (cell->HasWater()) {
            waterHeight = cell->GetExteriorWaterHeight();
        } else {
            waterHeight = DAT_142c4b1f4;
        }
        loadedData->waterHeight = waterHeight;
    }
setParentCell:
    parentCell = cell;
}
}   // namespace f4m_14040f310

// @f4 0x14040f460
// TESObjectREFR::UpdateParentCell   tesobjectrefr.cpp:11893
namespace f4m_14040f470 {
extern "C" void* TESDataHandler_SelectCell(void* a, float* pos, void* out, uint32_t flags);
extern "C" void BSPointerHandleManagerInterface_CreateHandle(void* out, void* self);
extern "C" void TESObjectCELL_AddReference(void* self, void* handle, uint32_t flags);
extern "C" void* DAT_1458cf080;
extern "C" uint32_t BSUntypedPointerHandle_hNull;

struct Cls_14040f470 {
    uint8_t unk00[0x28];
    uint32_t unk28;
    uint8_t unk2c[0x8c];
    void* unk_b8;
    uint8_t unk_c0[0x10];
    float unk_d0;
    float unk_d4;
    float unk_d8;
};

extern "C" void TESObjectREFR_UpdateParentCell(Cls_14040f470* self)
{
    float pos[3];
    pos[0] = self->unk_d0;
    pos[1] = self->unk_d4;
    pos[2] = self->unk_d8;
    uint8_t out = 0;
    void* handle = TESDataHandler_SelectCell(DAT_1458cf080, pos, &out, 0);
    if (handle != nullptr && handle != self->unk_b8) {
        uint32_t token;
        if ((self->unk28 & 0x3ff) == 0) {
            token = BSUntypedPointerHandle_hNull;
        } else {
            BSPointerHandleManagerInterface_CreateHandle(&token, self);
        }
        TESObjectCELL_AddReference(handle, &token, 0);
    }
}
}   // namespace f4m_14040f470

// @f4 0x14040f510
// TESObjectREFR::IsDead   tesobjectrefr.cpp:9375
namespace f4m_14040f520 {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    struct {
        uint32_t : 9;
        uint32_t editorDead : 1;
        uint32_t : 13;
        uint32_t destroyed : 1;
    } flags;
    bool IsDestroyed() const { return flags.destroyed != 0; }
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};
class TESObjectREFR : public TESForm {
public:
    virtual bool IsDead(bool notEssential) const;
};
class Actor : public TESObjectREFR {};

// src: PC_PDB_2019 0x14040f520
bool TESObjectREFR::IsDead(bool) const
{
    bool dead = false;
    const Actor* actor = formType == 0x41 ? static_cast<const Actor*>(this) : 0;
    if (actor && formID != 7)
        dead = flags.editorDead != 0;
    else if (IsDestroyed())
        dead = true;
    return dead;
}
}   // namespace f4m_14040f520

// @f4 0x14040f5a0
// TESObjectREFR::GetDistanceSqFromPoint   tesobjectrefr.cpp:9689
namespace f4m_14040f5b0 {
union Vec4
{
    __m128 m;
    float f[4];
};

class TESObjectREFR
{
public:
    float GetDistanceSqFromPoint(const NiPoint3& aPt) const;

    char pad0[0xd0];
    NiPoint3 kPosition;
};

// src: PC_PDB_2019 0x14040f5b0
float TESObjectREFR::GetDistanceSqFromPoint(const NiPoint3& aPt) const
{
    Vec4 kDiff;
    kDiff.f[0] = aPt.x - kPosition.x;
    kDiff.f[1] = aPt.y - kPosition.y;
    kDiff.f[2] = aPt.z - kPosition.z;
    __m128 sq = _mm_mul_ps(kDiff.m, kDiff.m);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    return _mm_cvtss_f32(sq);
}
}   // namespace f4m_14040f5b0

// @f4 0x14040f6e0
// TESObjectREFR::GetDistanceSqFromReference   tesobjectrefr.cpp:9769
namespace f4m_14040f6f0 {
// addr: 0x14040f6f0
// src: public symbol name, PC_PDB_2019 0x14040f6f0
// TESObjectREFR::GetDistanceSqFromReference(apRef, abDisabled, abSameSpace, abDiffZHeight)

extern const float DAT_142c48d68;

struct TESObjectREFR_14040f6f0
{
    char padFlags[0x10];
    unsigned int formFlags;
    char padPosition[0xd0 - 0x14];
    __m128 position;
    char padTail[272 - 0xe0];
};

// TESObjectREFR_Util::ExistInSameSpace
bool TESObjectREFR_Util_ExistInSameSpace(const TESObjectREFR_14040f6f0* apA, const TESObjectREFR_14040f6f0* apB, bool aCheckSpace);

float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR_14040f6f0* self, const TESObjectREFR_14040f6f0* apRef,
                    bool abDisabled, bool abSameSpace, bool abDiffZHeight)
{
    float result = DAT_142c48d68;

    if (apRef != 0) {
        do {
            unsigned int flags = apRef->formFlags;
            bool bDisabled = (flags >> 11) & 1;
            if (bDisabled && !abDisabled)
                break;
            {
                unsigned int flags2 = apRef->formFlags;
                bool bDeleted = (flags2 >> 5) & 1;
                if (bDeleted)
                    break;
            }
            if (!abSameSpace && !TESObjectREFR_Util_ExistInSameSpace(self, apRef, true))
                break;

            __m128 vDot;
            __m128 vTemp;
            __m128 vDiff;
            __m128 vSq;
            result = abDiffZHeight
                ? (vDot = _mm_sub_ps(apRef->position, self->position),
                   vDot = _mm_mul_ps(vDot, vDot),
                   vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1)),
                   vDot = _mm_add_ss(vDot, vTemp),
                   vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1)),
                   vDot = _mm_add_ss(vDot, vTemp),
                   _mm_cvtss_f32(_mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(0, 0, 0, 0))))
                : (vDiff = _mm_sub_ps(apRef->position, self->position),
                   vSq = _mm_mul_ss(vDiff, vDiff),
                   vDiff = _mm_shuffle_ps(vDiff, vDiff, _MM_SHUFFLE(1, 1, 1, 1)),
                   _mm_cvtss_f32(_mm_add_ss(vSq, _mm_mul_ss(vDiff, vDiff))));
        } while (0);
    }
    return result;
}
}   // namespace f4m_14040f6f0

// @f4 0x14040f7d0
// TESObjectREFR::GetDeltaForAngle   tesobjectrefr.cpp:9791
namespace f4m_14040f7e0 {
namespace DirectX {
    typedef __m128 XMVECTOR;
    // Left out of line by the game build.
    void XMScalarSinCos(float* pSin, float* pCos, float Value);

    struct XMMATRIX {
        XMVECTOR r[4];
    };

    struct XMVECTORF32 {
        union {
            float f[4];
            XMVECTOR v;
        };
        operator XMVECTOR() const { return v; }
    };

    extern const XMVECTORF32 DirectX_g_XMNegateX;     // DirectX_g_XMNegateX (-1, 1, 1, 1)
    extern const XMVECTORF32 DirectX_g_XMIdentityR2;  // DirectX_g_XMIdentityR2 (0, 0, 1, 0)
    extern const XMVECTORF32 DirectX_g_XMInfinity;    // DirectX_g_XMInfinity

    inline XMMATRIX XMMatrixRotationZ(float Angle)
    {
        float fSinAngle;
        float fCosAngle;
        XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

        XMVECTOR vSin = _mm_set_ss(fSinAngle);
        XMVECTOR vCos = _mm_set_ss(fCosAngle);
        vCos = _mm_unpacklo_ps(vCos, vSin);
        XMMATRIX M;
        M.r[0] = vCos;
        vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
        vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
        M.r[1] = vCos;
        M.r[2] = DirectX_g_XMIdentityR2;
        return M;
    }

    inline XMVECTOR XMVector3TransformNormal(XMVECTOR V, const XMMATRIX& M)
    {
        XMVECTOR vX = _mm_shuffle_ps(V, V, _MM_SHUFFLE(0, 0, 0, 0));
        XMVECTOR vY = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
        XMVECTOR vZ = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
        XMVECTOR vResult = _mm_add_ps(_mm_add_ps(_mm_mul_ps(vX, M.r[0]), _mm_mul_ps(vY, M.r[1])), _mm_mul_ps(vZ, M.r[2]));
        return vResult;
    }

    inline XMVECTOR XMVector3Normalize(XMVECTOR V)
    {
        XMVECTOR vLengthSq = _mm_mul_ps(V, V);
        XMVECTOR vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
        vLengthSq = _mm_add_ss(vLengthSq, vTemp);
        vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
        vLengthSq = _mm_add_ss(vLengthSq, vTemp);
        vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
        XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);
        XMVECTOR vZeroMask = _mm_setzero_ps();
        vZeroMask = _mm_cmpneq_ps(vResult, vZeroMask);
        XMVECTOR vInfMask = _mm_cmpneq_ps(vResult, DirectX_g_XMInfinity);
        vResult = _mm_div_ps(V, vResult);
        vResult = _mm_and_ps(vResult, vZeroMask);
        vResult = _mm_and_ps(vResult, vInfMask);
        return vResult;
    }
}

class NiPoint3A : public NiPoint3 {
public:
    float fPad;
};

struct OBJ_REFR {
    NiPoint3A Angle;       // +0x00
    NiPoint3A Location;    // +0x10
    void* pObjectReference;
};

// DEG_360: 360 degrees (bss, runtime-initialized).
extern const float DEG_360_f;

class TESObjectREFR {
public:
    NiPoint3 GetDeltaForAngle(float afAngle);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    OBJ_REFR data;    // +0xc0
};

// src: PC_PDB_2019 0x14040f7e0
NiPoint3 TESObjectREFR::GetDeltaForAngle(float afAngle)
{
    float fAngle = fmodf(afAngle + data.Angle.z, DEG_360_f);
    if (!(fAngle >= 0.0f)) {
        fAngle += DEG_360_f;
    }
    DirectX::XMVECTORF32 kForward;
    kForward.f[0] = 0.0f;
    kForward.f[1] = 1.0f;
    kForward.f[2] = 0.0f;
    DirectX::XMVECTOR delta = DirectX::XMVector3Normalize(
        DirectX::XMVector3TransformNormal(kForward, DirectX::XMMatrixRotationZ(-fAngle)));
    NiPoint3 kResult;
    kResult.x = delta.m128_f32[0];
    kResult.y = delta.m128_f32[1];
    kResult.z = delta.m128_f32[2];
    return kResult;
}
}   // namespace f4m_14040f7e0

// @f4 0x14040f930
// TESObjectREFR::FinishDeferredTransChangeCallback   tesobjectrefr.cpp:13091
namespace f4m_14040f940 {
struct PendingCall_14040f940
{
    void* object;                   // 0x00
    uint32_t value;                 // 0x08
};

struct PendingList_14040f940
{
    void* unknown00;                // 0x00
    PendingCall_14040f940* data;    // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    uint32_t size;                  // 0x18

    PendingCall_14040f940* begin() { return size == 0 ? 0 : data; }
    PendingCall_14040f940* end() { return size == 0 ? 0 : data + size; }
};

extern __declspec(thread) PendingList_14040f940* DeferTransChange_pCallbackCmdA;

void TESObjectREFR_TransChangeCallback(void* object, uint32_t value);

// Takes the thread's pending list and runs TESObjectREFR_TransChangeCallback for each entry.
void TESObjectREFR_FinishDeferredTransChangeCallback()
{
    PendingList_14040f940* list = DeferTransChange_pCallbackCmdA;
    DeferTransChange_pCallbackCmdA = 0;
    for (PendingCall_14040f940* it = list->begin(), *last = list->end(); it != last; ++it)
        TESObjectREFR_TransChangeCallback(it->object, it->value);
}
}   // namespace f4m_14040f940

// @f4 0x140410420
// TESObjectREFR::AttachSound   tesobjectrefr.cpp:14872
namespace f4m_140410430 {
class TESFileArray;
class NiRTTI;
class TESObjectCELL;
class BGSInventoryList;
class BGSSoundOutput;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
};

class NiAVObject : public NiObject
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for TESForm virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168(), UnknownVirtual170(), UnknownVirtual178(), UnknownVirtual180();
    virtual void UnknownVirtual188(), UnknownVirtual190(), UnknownVirtual198(), UnknownVirtual1A0(), UnknownVirtual1A8(), UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(), UnknownVirtual1C0(), UnknownVirtual1C8(), UnknownVirtual1D0(), UnknownVirtual1D8(), UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(), UnknownVirtual1F0(), UnknownVirtual1F8(), UnknownVirtual200(), UnknownVirtual208(), UnknownVirtual210();
    virtual void UnknownVirtual218(), UnknownVirtual220(), UnknownVirtual228(), UnknownVirtual230(), UnknownVirtual238(), UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class TESBoundObject : public TESForm
{
};

struct OBJ_REFR
{
    uint64_t uiUnknown00;               // meaning unknown
    uint64_t uiUnknown08;               // meaning unknown
    uint64_t uiUnknown10;               // meaning unknown
    uint64_t uiUnknown18;               // meaning unknown
    TESBoundObject* pUnknown20;         // +20 the base object (name unknown)
    uint64_t uiUnknown28;               // meaning unknown
};

class LOADED_REF_DATA
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    NiAVObject* p3D;        // +08 name is a guess
    uint64_t uiUnknown10;   // meaning unknown
    float fUnknown18;       // meaning unknown
    float fUnknown1C;       // meaning unknown
    uint16_t usFlags;       // name is a guess
};

class TESObjectREFR;
class Actor;

class ExtraDataList
{
public:
    void EndCreatureAwakeSound();
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:


    T* pPtr;
};

namespace TESObjectACTIDefs
{
    struct RadioReceiverData
    {
        RadioReceiverData() : pOutputOverride(0), fFrequency(0.0f), fVolume(1.0f), bActive(true), NoStatic(false) {}

        BGSSoundOutput* pOutputOverride;    // +00
        float fFrequency;                   // +08
        float fVolume;                      // +0C
        bool bActive;                       // +10
        bool NoStatic;                      // +11
    };
}

// Per-thread: the reference whose 3D this thread is building, and that 3D (names are guesses).
extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;
extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328(), UnknownVirtual330(), UnknownVirtual338();
    virtual void UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360(), UnknownVirtual368();
    virtual void UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390(), UnknownVirtual398();
    virtual void UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0(), UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0(), UnknownVirtual3F8();
    virtual void UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420(), UnknownVirtual428();
    virtual void UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450();
    // MSVC places the later-declared overload first: Get3D(bool) at 0x458, Get3D() at 0x460.
    virtual NiAVObject* Get3D() const
    {
        if (this == TESObjectREFR_pBackgroundLoadingRef)
            return TESObjectREFR_pBackgroundLoading3D;
        return pLoadedData ? pLoadedData->p3D : 0;
    }
    virtual NiAVObject* Get3D(bool abBackground) const;
    virtual void UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480(), UnknownVirtual488(), UnknownVirtual490();
    virtual void UnknownVirtual498(), UnknownVirtual4A0(), UnknownVirtual4A8(), UnknownVirtual4B0(), UnknownVirtual4B8(), UnknownVirtual4C0();
    virtual void UnknownVirtual4C8(), UnknownVirtual4D0(), UnknownVirtual4D8(), UnknownVirtual4E0(), UnknownVirtual4E8(), UnknownVirtual4F0();
    virtual void UnknownVirtual4F8(), UnknownVirtual500(), UnknownVirtual508(), UnknownVirtual510(), UnknownVirtual518(), UnknownVirtual520();
    virtual void UnknownVirtual528(), UnknownVirtual530(), UnknownVirtual538(), UnknownVirtual540(), UnknownVirtual548(), UnknownVirtual550();
    virtual void UnknownVirtual558(), UnknownVirtual560(), UnknownVirtual568(), UnknownVirtual570(), UnknownVirtual578(), UnknownVirtual580();
    virtual void UnknownVirtual588(), UnknownVirtual590(), UnknownVirtual598(), UnknownVirtual5A0(), UnknownVirtual5A8(), UnknownVirtual5B0();
    virtual void UnknownVirtual5B8(), UnknownVirtual5C0(), UnknownVirtual5C8(), UnknownVirtual5D0(), UnknownVirtual5D8(), UnknownVirtual5E0();
    virtual void UnknownVirtual5E8(), UnknownVirtual5F0(), UnknownVirtual5F8();
    virtual bool IsDead(bool abNotEssential) const;

    void AttachSound(bool abAttach);
    void StartSavedAnimSounds();
    bool GetCurrentReceiverData(TESObjectACTIDefs::RadioReceiverData& arData) const;
    void UpdateAddonNodeSounds(bool abDetach)
    {
        NiAVObject* p3D = TESObjectREFR::Get3D();
        if (p3D)
        {
            bool bFlag1 = pLoadedData ? ((pLoadedData->usFlags >> 1) & 1) != 0 : false;   // flag meaning unknown
            if (bFlag1)
                UpdateAddonNodeSoundsRecursive(p3D, abDetach);
        }
    }
    void UpdateAddonNodeSoundsRecursive(NiAVObject* apObject, bool abDetach);

protected:
    void ReleaseAllAnimSounds();

public:
    TESObjectCELL* pParentCell;                     // +B8
    OBJ_REFR data;                                  // +C0
    LOADED_REF_DATA* pLoadedData;                   // +F0
    BGSInventoryList* pInventoryList;               // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;     // +100
    unsigned short usRefScale;                      // +108
    unsigned char eModelState;                      // +10A
    bool bPredestroyed;                             // +10B
};

class Actor : public TESObjectREFR
{
};

namespace TESAudio
{
    bool HandleParentedSoundMarkers(TESObjectREFR& arRef, bool abAttach);
    void RegisterRepeaterRef(TESObjectREFR& arRef);
    void UnregisterRepeaterRef(TESObjectREFR& arRef);
}

namespace RefrAudioUtils
{
    void InitRefrLoopingSound(TESObjectREFR& arRef);
    void KillRefrLoopingSound(TESObjectREFR& arRef);
}

namespace RadioManager
{
    void RegisterRadioReceiver(TESObjectREFR& arRef, const TESObjectACTIDefs::RadioReceiverData& arData);
    void UnregisterRadioReceiver(TESObjectREFR& arRef);
}

namespace ActorSounds
{
    void UpdateAwakeSound(Actor& arActor);
    void StopAllLoopingFireSounds(const Actor& arActor);
    void ReleaseAllWeaponIdleSounds(const Actor& arActor, bool abImmediate);
}

// src: PC_PDB_2019 0x140410430
void TESObjectREFR::AttachSound(bool abAttach)
{
    if (!data.pUnknown20)
        return;

    bool bDisabled = ((iFormFlags >> 11) & 1) != 0;   // name is a guess
    bool bFlag23 = ((iFormFlags >> 23) & 1) != 0;       // flag meaning unknown
    bool bAttach = abAttach && !bDisabled && !bFlag23 && !IsDead(false);
    bool bHandled = TESAudio::HandleParentedSoundMarkers(*this, bAttach);
    if (bAttach)
    {
        if (!bHandled)
        {
            RefrAudioUtils::InitRefrLoopingSound(*this);
            StartSavedAnimSounds();
            TESAudio::RegisterRepeaterRef(*this);

            TESObjectACTIDefs::RadioReceiverData receiverData;
            if (GetCurrentReceiverData(receiverData))
                RadioManager::RegisterRadioReceiver(*this, receiverData);

            Actor* pActor = cFormType == 0x41 ? static_cast<Actor*>(this) : 0;
            if (pActor)
                ActorSounds::UpdateAwakeSound(*pActor);
        }
    }
    else
    {
        // Base forms that carry a looping sound.
        switch (data.pUnknown20->cFormType)
        {
        case 0x12:
        case 0x1B:
        case 0x20:
        case 0x22:
        case 0x26:
        case 0x37:
            RefrAudioUtils::KillRefrLoopingSound(*this);
            break;
        }
        TESAudio::UnregisterRepeaterRef(*this);

        TESObjectACTIDefs::RadioReceiverData receiverData;
        if (GetCurrentReceiverData(receiverData))
            RadioManager::UnregisterRadioReceiver(*this);

        Actor* pActor = cFormType == 0x41 ? static_cast<Actor*>(this) : 0;
        if (pActor)
        {
            spExtraList.pPtr->EndCreatureAwakeSound();
            ActorSounds::StopAllLoopingFireSounds(*pActor);
            ActorSounds::ReleaseAllWeaponIdleSounds(*pActor, true);
        }
        ReleaseAllAnimSounds();
    }

    if (TESObjectREFR::Get3D())
        UpdateAddonNodeSounds(!bAttach);
}
}   // namespace f4m_140410430

// @f4 0x140410690
// TESObjectREFR::ShouldPlaySound   tesobjectrefr.cpp:14954
namespace f4m_1404106a0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};



unsigned char TESObjectREFR_ShouldPlaySound(Object* apThis)
{
	unsigned int v0 = apThis->u10;
	if (!((unsigned char)(v0 >> 0xb) & 1))
	{
	if (!((unsigned char)(v0 >> 5) & 1))
	{
	if (!((unsigned char)(v0 >> 0x17) & 1))
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1404106a0

// @f4 0x1404106c0
// TESObjectREFR::UpdateAddonNodeSounds   tesobjectrefr.cpp:14963
namespace f4m_1404106d0 {
// src: PC_PDB_2019 0x1404106d0

extern "C" __declspec(thread) void* TESObjectREFR_pBackgroundLoading3D;
extern "C" __declspec(thread) void* TESObjectREFR_pBackgroundLoadingRef;

class NiAVObject;

struct LOADED_REF_DATA {
    void* unk00;
    NiAVObject* pAddonNode;
    unsigned char pad[0x10];
    unsigned char flags;
};

class TESObjectREFR {
public:
    unsigned char pad[0xf0];
    LOADED_REF_DATA* pLoadedData;
    void UpdateAddonNodeSounds(bool abDetachAll);
    void UpdateAddonNodeSoundsRecursive(NiAVObject* node, bool abDetachAll);
};

void TESObjectREFR::UpdateAddonNodeSounds(bool abDetachAll)
{
    NiAVObject* node;
    if (this == TESObjectREFR_pBackgroundLoadingRef)
        node = (NiAVObject*)TESObjectREFR_pBackgroundLoading3D;
    else {
        LOADED_REF_DATA* data = pLoadedData;
        if (!data) return;
        node = data->pAddonNode;
    }
    if (!node) return;

    LOADED_REF_DATA* data = pLoadedData;
    if (!data) return;

    unsigned char f = data->flags;
    unsigned char bit = (unsigned char)((f >> 1) & 1);
    if (bit == 0) return;
    if (bit != 1) return;

    UpdateAddonNodeSoundsRecursive(node, abDetachAll);
}
}   // namespace f4m_1404106d0

// @f4 0x140410890
// TESObjectREFR::PlayOneShotSoundAtRef   tesobjectrefr.cpp:15018
namespace f4m_1404108a0 {
class NiAVObject
{
public:
    virtual void vf000();
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    NiPoint3 kWorldTranslate;
};

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual void vf000();
};

class TESForm
{
public:
    virtual void vf000();
    uint64_t unk08, unk10, unk18;
};

class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
public:
};

class BSSoundHandle
{
public:
    bool SetPosition(const NiPoint3& akPos);
    bool Play();

    uint32_t uiSoundID;
    uint8_t bAssumeSuccess;
    uint8_t eState;
};

class BSAudioManager
{
public:
    float GetListenerDistance(const NiPoint3& akPos) const;
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apData);
};

class TESObjectREFR;

namespace TESAudio
{
bool SoundDistanceTest(const BGSSoundDescriptorForm& arSound, const TESObjectREFR& arRef, const NiPoint3* apPos);
}

BSAudioManager* BSAudioManager_QInstance();

class TESObjectREFR
{
public:
    virtual void vf000();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual NiAVObject* Get3D();

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8, unkc0, unkc8;
    NiPoint3 kLocation;

    void PlayOneShotSoundAtRef(BGSSoundDescriptorForm& arSound);
};

// src: PC_PDB_2019 0x1404108a0
void TESObjectREFR::PlayOneShotSoundAtRef(BGSSoundDescriptorForm& arSound)
{
    NiAVObject* node = Get3D();
    NiPoint3* pos = &node->kWorldTranslate;
    if (node == 0)
        pos = &kLocation;

    if (!TESAudio::SoundDistanceTest(arSound, *this, pos))
        return;

    BSSoundHandle handle;
    handle.uiSoundID = 0xffffffff;
    handle.bAssumeSuccess = 0;
    handle.eState = 0;

    float distance = BSAudioManager_QInstance()->GetListenerDistance(*pos);
    BSISoundDescriptor* descriptor = &arSound;
    BSAudioManager_QInstance()->GetSoundHandle(handle, *descriptor, distance, 0x10, 0);
    handle.SetPosition(*pos);
    handle.Play();
}
}   // namespace f4m_1404108a0

// @f4 0x140410bb0
// TESObjectREFR::ProcessInWater   tesobjectrefr.cpp:16355
namespace f4m_140410bc0 {
struct TESObjectCELL;

struct SoundId140410bc0 {
    uint32_t value;
};

struct CellRuntimeData140410bc0 {
    char unk00[0x60];
    void* world;
};

struct TESObjectREFR140410bc0 {
    char unk00[0xb8];
    TESObjectCELL* parentCell;
};

CellRuntimeData140410bc0* TESObjectCELL_GetbhkWorld(TESObjectCELL* cell);
bool BGSWaterCollisionManager_ShouldProcessBody(SoundId140410bc0 id, void* world, float first);
uint32_t BGSWaterCollisionManager_ProcessBody(SoundId140410bc0 id, void* world, float second, float first);

// src: reasoned name (TESObjectREFR virtual slot 193; tests the id against the parent cell's world)
bool TESObjectREFR_ProcessInWater(TESObjectREFR140410bc0* ref, SoundId140410bc0 id, float first, float second) {
    void* world;
    if (ref->parentCell)
        world = TESObjectCELL_GetbhkWorld(ref->parentCell)->world;
    else
        world = 0;
    bool result = false;
    if (BGSWaterCollisionManager_ShouldProcessBody(id, world, first)) {
        uint32_t state = BGSWaterCollisionManager_ProcessBody(id, world, second, first);
        result = state == 2 || state == 3;
    }
    return result;
}
}   // namespace f4m_140410bc0

// @f4 0x140410c50
// TESObjectREFR::QUnderwater   tesobjectrefr.cpp:15276
namespace f4m_140410c60 {
struct FUN_140410c60_Data
{
    uint8_t unk00[0x22];
    int16_t count; // 0x22
};

// Reasoned: whether the data at 0xf0 has a positive count.
struct FUN_140410c60_Owner
{
    bool TESObjectREFR_QUnderwater() const;

    uint8_t             unk00[0xf0];
    FUN_140410c60_Data* data; // 0xf0
};

bool FUN_140410c60_Owner::TESObjectREFR_QUnderwater() const
{
    return data ? data->count > 0 : false;
}
}   // namespace f4m_140410c60

// @f4 0x140411600
// TESObjectREFR::AttachStaticAvoidNode   tesobjectrefr.cpp:8784
namespace f4m_140411610 {
struct Source_140411610 {
    uint8_t unk00[0x10];
    uint32_t flags;      
};

struct Event_140411610 {
    uint8_t unk00[0x30];
};

struct Sink_140411610 {
    virtual void unk00();
    virtual void unk08(Event_140411610* event, float value, int flag);
    virtual void unk10(Event_140411610* event, float value, int flag);
};

extern void* DAT_1458cd038;
extern Sink_140411610* DAT_1459d75b8;

void Pathing_MakePathingLocation(void* source, Event_140411610* out, Source_140411610* self);
void BSPathingLocation_ResolveNavMeshLocation(Event_140411610* event);
void BSPathingLocation_dtor(Event_140411610* event);

void TESObjectREFR_AttachStaticAvoidNode(Source_140411610* self, bool condition, float value)
{
    if (condition) {
        uint32_t flags = self->flags;
        if ((uint8_t)(flags >> 0xB) & 1)
            return;
        Event_140411610 event;
        Pathing_MakePathingLocation(DAT_1458cd038, &event, self);
        BSPathingLocation_ResolveNavMeshLocation(&event);
        DAT_1459d75b8->unk08(&event, value, 1);
        BSPathingLocation_dtor(&event);
    } else {
        Event_140411610 event;
        Pathing_MakePathingLocation(DAT_1458cd038, &event, self);
        BSPathingLocation_ResolveNavMeshLocation(&event);
        DAT_1459d75b8->unk10(&event, value, 1);
        BSPathingLocation_dtor(&event);
    }
}
}   // namespace f4m_140411610

// @f4 0x1404116e0
// TESObjectREFR::IsSkyStaticRef   tesobjectrefr.cpp:16465
namespace f4m_1404116f0 {
extern "C" bool TESObjectSTAT_QIsSkyObject(void* self);

struct FUN_1404116f0_Struct {
    uint8_t unk00[0xE0];
    void* unkE0;
};

extern "C" bool TESObjectREFR_IsSkyStaticRef(FUN_1404116f0_Struct* self)
{
    void* p = self->unkE0;
    if (p != nullptr) {
        void* r = (reinterpret_cast<uint8_t*>(p)[0x1A] == 0x24) ? p : nullptr;
        if (r != nullptr) {
            if (TESObjectSTAT_QIsSkyObject(r)) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_1404116f0

// @f4 0x140411800
// TESObjectREFR::NotifyObstacleManagerOn3DChange   tesobjectrefr.cpp:8664
namespace f4m_140411810 {
extern "C" void* DAT_1458d0af8;
extern "C" void NavMeshObstacleManager_AddObstacleForReference(void* self, void* obj);
extern "C" void NavMeshObstacleManager_RemoveObstacleForReference(void* self, void* obj);
extern "C" void NavMeshObstacleManager_OnDoorRemove(void* self, void* obj);

struct Cls_140411810 {
    uint8_t unk00[0xe0];
    uint8_t* unk_e0;
};

extern "C" void TESObjectREFR_NotifyObstacleManagerOn3DChange(Cls_140411810* self, void* obj)
{
    if (DAT_1458d0af8 == nullptr) {
        return;
    }
    if (self->unk_e0 == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef bool (*Fn_110)(Cls_140411810*);
    bool al = reinterpret_cast<Fn_110>(vtbl[0x110 / 8])(self);
    if (al) {
        if (obj != nullptr) {
            NavMeshObstacleManager_AddObstacleForReference(DAT_1458d0af8, self);
        } else {
            NavMeshObstacleManager_RemoveObstacleForReference(DAT_1458d0af8, self);
        }
    }
    if (obj != nullptr) {
        return;
    }
    uint8_t* p = self->unk_e0;
    if (p[0x1a] != 0x20) {
        return;
    }
    NavMeshObstacleManager_OnDoorRemove(DAT_1458d0af8, self);
}
}   // namespace f4m_140411810

// @f4 0x140411b90
// TESObjectREFR::AddMoveChangeFlag   tesobjectrefr.cpp:11712
namespace f4m_140411ba0 {
struct Data_140411ba0
{
    char pad[0x20];
    union
    {
        uint16_t flags;
        struct { uint16_t low:4; uint16_t bit4:1; } bits;
    };
    bool IsSet() const { return bits.bit4; }
};

class Obj_140411ba0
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
    virtual bool Process(uint32_t mode);

    void TESObjectREFR_AddMoveChangeFlag();

    char pad[0xf0 - 8];
    Data_140411ba0* data;
};

void Obj_140411ba0::TESObjectREFR_AddMoveChangeFlag()
{
    if (!data) { Process(2); return; }
    if (!data->IsSet()) { if (Process(2)) data->flags |= 0x10; }
}
}   // namespace f4m_140411ba0

// @f4 0x1404120a0
// TESObjectREFR::HasKeywordHelper   tesobjectrefr.cpp:9425
namespace f4m_1404120b0 {
extern "C" void* ExtraDataList_GetInstanceData(void* self);
extern "C" void* BGSKeywordForm_GetFormAsKeywordForm(void* self);
extern "C" void ExtraDataList_HasKeyWordOnAlias(void* self, void* a);

struct Cls_1404120b0 {
    uint8_t unk00[0xe0];
    void* unk_e0;
    uint8_t unk_e8[0x18];
    void* unk_100;
};

extern "C" void TESObjectREFR_HasKeywordHelper(Cls_1404120b0* self, void* a, void* b)
{
    void* rdi = b;
    void* rsi = a;
    if (rdi == nullptr) {
        rdi = ExtraDataList_GetInstanceData(self->unk_100);
    }
    void* rax = BGSKeywordForm_GetFormAsKeywordForm(self->unk_e0);
    if (rax != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(rax) + 8);
        typedef bool (*Fn)(void*, void*, void*);
        bool ok = reinterpret_cast<Fn>(vtbl[1])(reinterpret_cast<uint8_t*>(rax) + 8, rsi, rdi);
        if (ok) {
            return;
        }
    }
    ExtraDataList_HasKeyWordOnAlias(self->unk_100, rsi);
}
}   // namespace f4m_1404120b0

// @f4 0x140412230
// TESObjectREFR::FreeLoadedData   tesobjectrefr.cpp:15620
namespace f4m_140412240 {
// src: PC_PDB_2019 0x140412240 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* ExtraDataList_GetSayToExtra(uint8_t*);
void BSModelDB_HandleListHead_Clear(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

void TESObjectREFR_FreeLoadedData(uint8_t* self)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint8_t* r4;
    t0 = *(uint64_t*)(self + 0xf0);
    if ((t0 != (uint64_t)0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8);
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
        BSModelDB_HandleListHead_Clear((uint8_t*)t0);
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t0, false);
        *(uint64_t*)(self + 0xf0) = (uint64_t)0;
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    t3 = *(uint64_t*)(self + 0x100);
    r4 = ExtraDataList_GetSayToExtra((uint8_t*)t3);
    if (((uint64_t)r4 != (uint64_t)0)) {
        ((void (*)(uint8_t*, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x308))(self, (uint8_t)0x1);
    }
}
}   // namespace f4m_140412240

// @f4 0x1404122d0
// TESObjectREFR::SpeakSoundHelper   tesobjectrefr.cpp:14325
namespace f4m_1404122e0 {
class NiAVObject;
class BGSScene;
class TESTopic;

class BSISoundOutputModel {
public:
    virtual ~BSISoundOutputModel();
};

class BGSSoundOutput : public TESForm, public BSISoundOutputModel {
};

namespace BSResource {
    // A resource path split into directory, file and extension.
    struct ID {
        ID(const char* apName);
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };
    const char* PrepareName(char* apBuffer, unsigned int auiBufferSize, const char* apName, const char* apPrefix);
}

class BSSoundHandle {
public:
    bool Play();
    void SetPriority(unsigned char aucPriority);
    void SetOutputModel(const BSISoundOutputModel* apModel);
    void SetObjectToFollow(NiAVObject* apObject);

    uint32_t uiID;
    bool bAssumeSuccess;
    int8_t cState;
};

class BSAudioManager {
public:
    void GetSoundHandleByFile(BSSoundHandle& arHandle, const BSResource::ID& arID, unsigned int auiFlags, unsigned char aucPriority, const char* apName);
};

// BSAudioManager::QPlatformInstance
BSAudioManager* BSAudioManager_QInstance();

class BGSDefaultObjectManager {
public:
    uint8_t pad00[0x620];
    BGSSoundOutput* pDefaultSoundOutput;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class TESObjectREFR : public TESForm {
public:
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual BGSScene* GetCurrentScene() const;   // slot 92
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual NiAVObject* Get3D() const;   // slot 140

private:
    void SpeakSoundHelper(const char* apSoundFile, BSSoundHandle& arSoundHand, BGSSoundOutput* apOutputType, TESTopic* apTopic);
};

namespace TESAudio {
    void CategorizeVoice(TESObjectREFR& arRef, BSSoundHandle& arHandle, BGSScene* apScene, TESTopic* apTopic, const BGSSoundOutput* apOutput);
}

extern const char DAT_142c5fa3c[7];   // "sound\\"

// src: PC_PDB_2019 0x1404122e0
void TESObjectREFR::SpeakSoundHelper(const char* apSoundFile, BSSoundHandle& arSoundHand, BGSSoundOutput* apOutputType, TESTopic* apTopic)
{
    if (apSoundFile) {
        if (!apOutputType)
            apOutputType = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pDefaultSoundOutput;
        struct {
            char acBuffer[0x104];
            const char* pName;
        } path;
        path.pName = BSResource::PrepareName(path.acBuffer, 0x104, apSoundFile, DAT_142c5fa3c);
        BSResource::ID tmpID(path.pName);
        BSAudioManager_QInstance()->GetSoundHandleByFile(arSoundHand, tmpID, 0x91, 0x80, apSoundFile);
        arSoundHand.SetPriority(0x40);
        arSoundHand.SetOutputModel(apOutputType);
        arSoundHand.SetObjectToFollow(Get3D());
        TESAudio::CategorizeVoice(*this, arSoundHand, GetCurrentScene(), apTopic, apOutputType);
        arSoundHand.Play();
    }
}
}   // namespace f4m_1404122e0

// @f4 0x140412500
// AnimationUtils::SetBipTransform   tesobjectrefr.cpp:15705
namespace f4m_140412510 {
// src: PC_PDB_2019 NiPoint3 layout
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& point)
    {
        x -= point.x;
        y -= point.y;
        z -= point.z;
        return *this;
    }
};

// src: reasoned from the four-component rotation rows
class NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;

    NiPoint4& operator=(const NiPoint4& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        w = point.w;
        return *this;
    }
};

// src: reasoned from the rotation layout
class NiMatrix3
{
public:
    NiPoint4 m_akEntry[3];

    NiMatrix3& operator=(const NiMatrix3& matrix)
    {
        for (unsigned int row = 0; row < 3; ++row) {
            m_akEntry[row] = matrix.m_akEntry[row];
        }
        return *this;
    }
};

// src: reasoned from the transform layout
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiNode;
class NiTimeController;
class NiExtraData;

// src: reasoned from the initialized update data
struct NiUpdateData
{
    float time;
    void* updateContext;
    void* controllerContext;
    unsigned int flags;

    NiUpdateData() : time(0.0f), updateContext(nullptr), controllerContext(nullptr), flags(0) {}
};

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
private:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtraData;
};

// src: PC_PDB_2019 NiAVObject layout
class NiAVObject : public NiObjectNET
{
public:
    // src: reasoned names for unresolved virtual slots preceding UpdateWorldData
    virtual void UnresolvedVirtual02();
    virtual void UnresolvedVirtual03();
    virtual void UnresolvedVirtual04();
    virtual void UnresolvedVirtual05();
    virtual void UnresolvedVirtual06();
    virtual void UnresolvedVirtual07();
    virtual void UnresolvedVirtual08();
    virtual void UnresolvedVirtual09();
    virtual void UnresolvedVirtual10();
    virtual void UnresolvedVirtual11();
    virtual void UnresolvedVirtual12();
    virtual void UnresolvedVirtual13();
    virtual void UnresolvedVirtual14();
    virtual void UnresolvedVirtual15();
    virtual void UnresolvedVirtual16();
    virtual void UnresolvedVirtual17();
    virtual void UnresolvedVirtual18();
    virtual void UnresolvedVirtual19();
    virtual void UnresolvedVirtual20();
    virtual void UnresolvedVirtual21();
    virtual void UnresolvedVirtual22();
    virtual void UnresolvedVirtual23();
    virtual void UnresolvedVirtual24();
    virtual void UnresolvedVirtual25();
    virtual void UnresolvedVirtual26();
    virtual void UnresolvedVirtual27();
    virtual void UnresolvedVirtual28();
    virtual void UnresolvedVirtual29();
    virtual void UnresolvedVirtual30();
    virtual void UnresolvedVirtual31();
    virtual void UnresolvedVirtual32();
    virtual void UnresolvedVirtual33();
    virtual void UnresolvedVirtual34();
    virtual void UnresolvedVirtual35();
    virtual void UnresolvedVirtual36();
    virtual void UnresolvedVirtual37();
    virtual void UnresolvedVirtual38();
    virtual void UnresolvedVirtual39();
    virtual void UnresolvedVirtual40();
    virtual void UnresolvedVirtual41();
    virtual void UnresolvedVirtual42();
    virtual void UnresolvedVirtual43();
    virtual void UnresolvedVirtual44();
    virtual void UnresolvedVirtual45();
    virtual void UnresolvedVirtual46();
    virtual void UnresolvedVirtual47();
    virtual void UnresolvedVirtual48();
    virtual void UnresolvedVirtual49();
    virtual void UnresolvedVirtual50();
    virtual void UnresolvedVirtual51();

    // src: PC_PDB_2019 0x141ba40f0
    virtual void UpdateWorldData(NiUpdateData* updateData);

    // src: reasoned from the local and world transform fields
    const NiTransform& GetWorldTransform() const { return m_kWorld; }
    const NiPoint3& GetLocalTranslate() const { return m_kLocal.m_Translate; }
    void SetLocalTranslate(const NiPoint3& translation) { m_kLocal.m_Translate = translation; }
    void SetLocalRotate(const NiMatrix3& rotation) { m_kLocal.m_Rotate = rotation; }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

// src: PC_PDB_2019 0x141d7f370
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* object);
};

namespace AnimationUtils
{
// src: PC_PDB_2019 0x140412510
void SetBipTransform(NiAVObject* apObject, NiAVObject* apObjectNonAccum, NiPoint3& arDelta, bool abZeroZ)
{
    if (apObject && apObjectNonAccum && bhkNPCollisionObject::GetbhkNPCollisionObject(apObjectNonAccum)) {
        NiTransform transform;
        transform.m_Rotate = apObjectNonAccum->GetWorldTransform().m_Rotate;
        transform.m_Translate = apObjectNonAccum->GetWorldTransform().m_Translate;
        if (abZeroZ) {
            transform.m_Translate.z = apObject->GetLocalTranslate().z;
        }

        arDelta = transform.m_Translate;
        arDelta -= apObject->GetLocalTranslate();
        apObject->SetLocalTranslate(transform.m_Translate);
        apObject->SetLocalRotate(transform.m_Rotate);

        if (abZeroZ) {
            apObject->UpdateWorldData(nullptr);
            NiUpdateData UpdateData;
            apObject->UpdateWorldData(&UpdateData);
        }
    }
}
}
}   // namespace f4m_140412510

// @f4 0x140413330
// `anonymous namespace'::hknpClosestPointFuncs::convexVsConvex   hknpcollisionquerydispatcher.inl:450
namespace f4m_140413340 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_140060f60 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x140413340
void convexVsConvex_140413340(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_140060f60
}   // namespace f4m_140413340

// @f4 0x140413d90
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_140413da0 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_140413da0
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct ChildCollection_140413da0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape_140413da0
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_140413da0* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_140413da0
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_140413da0
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context_140413da0
{
    Context_140413da0(const Context_140413da0& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_140413da0 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_140413da0
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_140413da0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_140413da0* shape,
                         unsigned int key, ChildShape_140413da0* child, void** queryData);
};

struct Walker_140413da0
{
    void* dispatcher;                       // 0x00
    ChildListener_140413da0* listener;      // 0x08
    ChildShape_140413da0* childShape;       // 0x10
};

struct ChildData_140413da0
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_140413da0
{
    ChildData_140413da0 lower;
    ChildData_140413da0 upper;
};

void hknpTriangleShape_setVertices(ChildShape_140413da0* child, ChildData_140413da0* data, ChildData_140413da0* out0,
                   ChildData_140413da0* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_140413da0* walker, Query_140413da0* query, Context_140413da0* context,
                   const Filter_140413da0* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_140413da0* walker, const Query_140413da0* query, const Context_140413da0* context,
                   const Filter_140413da0* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_140413da0* shape = (Shape_140413da0*)query->shape;
    ChildCollection_140413da0* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_140413da0 data;
        children->GetChild(i, &data);
        ChildShape_140413da0* child = walker->childShape;
        ChildBounds_140413da0 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_140413da0 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_140413da0 childQuery = *query;
        childQuery.shape = child;

        if (walker->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            walker->listener->OnChild(childKey, 4, context->unk00, context->unk08, shape, childContext.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(walker->dispatcher, walker, &childQuery, &childContext, filter, arg5, arg6, arg7, arg8, arg9);
    }
}
}   // namespace f4m_140413da0

// @f4 0x140413fd0
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_140413fe0 {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransform& a, const hkTransform& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransform& out, const hkTransform& aTb, const hkTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 DAT_143828480;   // (1, 1, 1, 1)
extern const hkVector4 DAT_143828680;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransform instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, DAT_143828480.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, DAT_143828680.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceInfo.m_shapeScale.m_quad = scale;
            instanceInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget instanceTarget = target;
        instanceTarget.m_shape = childShape;
        if (context->m_shapeTagCodec)
            context->m_shapeTagCodec->decode(instance.m_shapeTag, 4, targetInfo.m_body, targetInfo.m_rootShape, shape,
                instanceInfo.m_shapeKeyPath.m_key, childShape, &instanceTarget.m_filterData);

        context->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(context, instanceTarget, instanceInfo, query, queryInfo, queryFilterData,
            queryToInstance, swapped, collector);
    }
}
}   // namespace f4m_140413fe0

// @f4 0x140414310
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_140414320 {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void hknpClosestPointFuncs_getClosestPointsFlipped(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace f4m_140414320

// @f4 0x140414fb0
// `anonymous namespace'::GetWorldAABB   tesobjectrefr.cpp:349
namespace f4m_140414fc0 {
// src: PC_PDB_2019 0x140414fc0

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator=(const NiPoint3& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; return *this; }
    NiPoint3 operator+(const NiPoint3& arRhs) const { return NiPoint3(x + arRhs.x, y + arRhs.y, z + arRhs.z); }
    NiPoint3 operator-(const NiPoint3& arRhs) const { return NiPoint3(x - arRhs.x, y - arRhs.y, z - arRhs.z); }
};

struct NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;
};

struct WorldBoundData
{
    uint8_t pad00[0xd0];
    NiPoint3 m_kCenter;
    uint8_t padDC[0x460];
    float m_fRadius;
};

struct NiAVObject
{
    uint8_t pad00[0xb0];
    NiBound m_kWorldBound;
};

struct TESObjectREFR
{
    void** vtbl;
};

typedef WorldBoundData* (*GetWorldBoundFn)(const TESObjectREFR* self);
typedef NiAVObject* (*Get3DFn)(const TESObjectREFR* self);

// src: PC_PDB_2019 0x140414fc0
void GetWorldAABB(const TESObjectREFR* apRef, NiPoint3& arOutWorldAABBMin, NiPoint3& arOutWorldAABBMax)
{
    if (!apRef)
        return;

    WorldBoundData* pBound = ((GetWorldBoundFn)apRef->vtbl[0xb3])(apRef);
    if (pBound)
    {
        float r = pBound->m_fRadius;
        NiPoint3 kExt(r, r, r);
        arOutWorldAABBMin = pBound->m_kCenter - kExt;
        arOutWorldAABBMax = pBound->m_kCenter + kExt;
    }
    else if (((Get3DFn)apRef->vtbl[0x8c])(apRef))
    {
        const NiBound& rBound = ((Get3DFn)apRef->vtbl[0x8c])(apRef)->m_kWorldBound;
        float r = rBound.m_fRadius;
        NiPoint3 kExt(r, r, r);
        arOutWorldAABBMin = rBound.m_kCenter - kExt;
        arOutWorldAABBMax = rBound.m_kCenter + kExt;
    }
}
}   // namespace f4m_140414fc0

// @f4 0x1404150d0
// Activation::`anonymous namespace'::QEventSource   tesobjectrefr.cpp:391
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404150e0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState evtSource_f;
extern uint32_t DAT_1459d7548;
extern void QEventSource_2_destroy_evtSource();
extern int atexit_f(void (*cleanup)());

EventSourceState* Activation_QEventSource()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7548 & initialized) == 0) {
        DAT_1459d7548 |= initialized;
        evtSource_f.Initialize();
        atexit_f(&QEventSource_2_destroy_evtSource);
    }
    return &evtSource_f;
}
}   // namespace f4m_1404150e0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140415170
// Activation::NotifyOfActivation   tesobjectrefr.cpp:408
namespace f4m_140415180 {
uint64_t Activation_QEventSource();
void BSTEventSource_Notify_2(uint64_t object, uint64_t* values);

void Activation_NotifyOfActivation(uint64_t first, uint64_t second)
{
    uint64_t values[2] = { first, second };
    uint64_t object = Activation_QEventSource();
    BSTEventSource_Notify_2(object, values);
}
}   // namespace f4m_140415180

// @f4 0x140415200
// <lambda_5e79b1553a45c1fa9891383d6d7f80ee>::operator()   tesobjectrefr.cpp:2775
namespace f4m_140415210 {
// Reference-counted base of the scene graph objects: vtable, then the count.
class NiRefObject
{
public:
    virtual void Unused();      // 00
    virtual void DeleteThis();  // 08

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    long DecRefCount() { return _InterlockedDecrement(&refCount); }

    long refCount;  // 08
};

struct NiExtraDataContainer;

// Shared header of the scene graph objects.
class NiObjectNET : public NiRefObject
{
public:
    void* name;                       // 10
    NiRefObject* controller;          // 18
    NiExtraDataContainer* extraData;  // 20
};

class NiAVObject : public NiObjectNET
{
public:
    NiAVObject* parent;  // 28
};

struct BIPOBJECT
{
    unsigned char pad00[0x30];
    NiAVObject* partClone;  // 30
};

struct BIPED_OBJECT;

// Growable arena of scene-graph pointers, N elements per page.
class BSTObjectArena
{
public:
    struct Page
    {
        NiAVObject* buffer[32];  // 000
        Page* pNext;             // 100

        char* Begin() { return reinterpret_cast<char*>(buffer); }
        char* End() { return reinterpret_cast<char*>(&pNext); }
    };

    struct Iterator
    {
        NiAVObject** pCurrPos;  // 00
        Page* pCurrPage;        // 08

        Iterator() : pCurrPos(nullptr), pCurrPage(nullptr) {}
        Iterator(NiAVObject** a_pos, Page* a_page) : pCurrPos(a_pos), pCurrPage(a_page) {}
    };

    // A position that leaves the current page is moved onto the next page.
    static char* NormalizePos(Page* pPage, char* pPos)
    {
        if (pPage != nullptr && pPos >= pPage->End()) {
            Page* pNext = pPage->pNext;
            if (pNext != nullptr)
                pPos = pNext->Begin();
        }
        return pPos;
    }

    // An empty arena has nothing to walk, so it yields the end position.
    Iterator Begin()
    {
        return pCurrHeadPos == pCurrAddPos
                   ? Iterator(reinterpret_cast<NiAVObject**>(NormalizePos(pCurr, pCurrAddPos)), nullptr)
                   : Iterator(pHead != nullptr ? reinterpret_cast<NiAVObject**>(pCurrHeadPos) : nullptr, pHead);
    }

    Iterator End()
    {
        return Iterator(reinterpret_cast<NiAVObject**>(NormalizePos(pCurr, pCurrAddPos)), nullptr);
    }

    // Index of the first slot that holds the object, -1 when it is not in the arena.
    __forceinline int FindIndex(NiAVObject* a_object)
    {
        int index = 0;
        Iterator it = Begin();
        Iterator itEnd = End();
        for (; it.pCurrPos != itEnd.pCurrPos;) {
            if (*it.pCurrPos == a_object)
                return index;
            ++it.pCurrPos;
            ++index;
            if (it.pCurrPos >= reinterpret_cast<NiAVObject**>(it.pCurrPage->End())) {
                it.pCurrPage = it.pCurrPage->pNext;
                if (it.pCurrPage != nullptr)
                    it.pCurrPos = reinterpret_cast<NiAVObject**>(it.pCurrPage->Begin());
            }
        }
        return -1;
    }

    void* scrapHeap;         // 00
    Page* pHead;             // 08
    Page** ppTail;           // 10
    Page* pCurr;             // 18
    Page* pAvail;            // 20
    char* pCurrAddPos;       // 28
    char* pCurrHeadPos;      // 30
    unsigned int Size;       // 38
};

NiAVObject** BSTObjectArena_Reserve(BSTObjectArena* pArena);

// Adds the parent node of a part clone to the arena unless it is already in it.
// src: PC_PDB_2019 0x140415210
char lambda_5e79b155_op_call(const BSTObjectArena** a_arenaRef, const BIPED_OBJECT* a_biped, const BIPOBJECT* arObject)
{
    NiAVObject* pPart = arObject->partClone;
    if (pPart == nullptr)
        return 1;

    NiAVObject* pNode = pPart->parent;
    if (pNode == nullptr)
        return 1;
    pNode->IncRefCount();

    BSTObjectArena* pArena = const_cast<BSTObjectArena*>(*a_arenaRef);
    int index = pArena->FindIndex(pNode);

    if (index == -1) {
        NiAVObject** pSlot = BSTObjectArena_Reserve(pArena);
        if (pSlot != nullptr) {
            *pSlot = pNode;
            pNode->IncRefCount();
            *pSlot = pNode;
        }
    }

    if (pNode->DecRefCount() == 0)
        pNode->DeleteThis();
    return 1;
}
}   // namespace f4m_140415210

// @f4 0x140415330
// <lambda_df62b8daee058e0c57e5eefbdca2bed3>::operator()   tesobjectrefr.cpp:2919
namespace f4m_140415340 {
extern uint8_t IAnimationGraphManagerHolder_HasAnimationGraphManager(void *component);
// src: reasoned — stores an object's component query result and returns its
// truth value.
uint32_t StoreComponentQueryResult(uint8_t **output, void *object) {
  **output = IAnimationGraphManagerHolder_HasAnimationGraphManager(static_cast<uint8_t *>(object) + 0x48);
  return **output != 0;
}
}   // namespace f4m_140415340

// @f4 0x140415380
// <lambda_175eca6de8f83e14656579dd074fd04c>::operator()   tesobjectrefr.cpp:2934
namespace f4m_140415390 {
typedef uint64_t (*MemberCallback140415390_19)(uint64_t);
uint64_t bhkNPCollisionObject_ResetSim(uint64_t, uint8_t);
uint64_t NiAVObject_Update(uint64_t, uint64_t);

uint32_t lambda_175eca6d_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(arg2 == value91)) {
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult251 = (*reinterpret_cast<const MemberCallback140415390_19*>(value141 + 0x460))(arg2);
        if (!(callResult251 == 0)) {
            bhkNPCollisionObject_ResetSim(callResult251, 1);
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            NiAVObject_Update(callResult251, value491);
        }
    }
    return 0;
}
}   // namespace f4m_140415390

// @f4 0x140415650
// `anonymous namespace'::SequenceSaveGame   tesobjectrefr.cpp:4082
namespace f4m_140415660 {
// src: PDB 1.10.155 (the function's name, in the comment above it, and its parameter and local names)
// src: PDB 1.10.155 (class, member and enumeration names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for float 0x1400088c0 and for unsigned char 0x140043f00, SaveSimpleData<float> 0x1400086d0 and
// <unsigned char> 0x1400419d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned char* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned char), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (members, the enumeration's name; the size of the part used here)
class NiControllerSequence
{
public:
    enum AnimState
    {
    };

    uint8_t unknown000[0x50];
    float m_fLastTime;
    float m_fWeightedLastTime;
    uint8_t unknown058[0x10];
    AnimState m_eState;
    float m_fOffset;
    uint8_t unknown070[0x8];
    float m_fDestFrame;
};

void SequenceSaveGame_f(const NiControllerSequence& arSequence, BGSSaveGameBuffer* apSaveGameBuffer, float afTime);

// `anonymous namespace'::SequenceSaveGame (src: PDB 1.10.155), a function of TESObjectREFR.cpp's anonymous namespace:
// its decorated name is unique to that file, so it keeps its placeholder name here (ruling 27.1).
// Saves a playing sequence: its offset moved by the given time, its state, the last time and weighted last time it
// ran, and the frame it heads for. The metadata argument is unused by these writes and the game's code shows no value
// for it: written 0.
void SequenceSaveGame_f(const NiControllerSequence& arSequence, BGSSaveGameBuffer* apSaveGameBuffer, float afTime)
{
    float foffset = afTime + arSequence.m_fOffset;
    apSaveGameBuffer->SaveData(&foffset, sizeof(foffset), 0);
    unsigned char cstate = static_cast<unsigned char>(arSequence.m_eState);
    apSaveGameBuffer->SaveData(&cstate, sizeof(cstate), 0);
    float fsave = arSequence.m_fLastTime;
    apSaveGameBuffer->SaveData(&fsave, sizeof(fsave), 0);
    fsave = arSequence.m_fWeightedLastTime;
    apSaveGameBuffer->SaveData(&fsave, sizeof(fsave), 0);
    fsave = arSequence.m_fDestFrame;
    apSaveGameBuffer->SaveData(&fsave, sizeof(fsave), 0);
}
}   // namespace f4m_140415660

// @f4 0x140415a20
// <lambda_d871e1726d5b949c64f3930ddd3c393a>::operator()   tesobjectrefr.cpp:5715
namespace f4m_140415a30 {
struct NiRTTI;

extern NiRTTI NiBillboardNode_ms_RTTI;
extern NiRTTI NiMultiTargetTransformController_ms_RTTI;

struct NiTimeController
{
    virtual void v0();
    virtual void v1();
    virtual const NiRTTI* GetRTTI() const; // +0x10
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
    virtual bool IsRelevant() const; // +0x160

    uint8_t unk08[0x38];
    NiTimeController* next; // +0x40
};

struct NiAVObject
{
    virtual void v0();
    virtual void v1();
    virtual const NiRTTI* GetRTTI() const; // +0x10

    uint64_t unk08;
    uint64_t unk10;
    NiTimeController* controllers; // +0x18
};

struct CheckAnimatedFunctor
{
    bool* found;

    uint32_t lambda_d871e172_op_call(NiAVObject* ap3D) const;
};

uint32_t CheckAnimatedFunctor::lambda_d871e172_op_call(NiAVObject* ap3D) const
{
    if (ap3D && ap3D->GetRTTI() == &NiBillboardNode_ms_RTTI)
    {
        *found = true;
    }
    else
    {
        for (NiTimeController* ctrl = ap3D->controllers; ctrl && !*found; ctrl = ctrl->next)
        {
            *found = ctrl->IsRelevant() || ctrl->GetRTTI() == &NiMultiTargetTransformController_ms_RTTI;
        }
    }
    return *found ? 1u : 0u;
}
}   // namespace f4m_140415a30

// @f4 0x140415b00
// <lambda_1f41b6ff4112f9235db35298d703d734>::operator()   tesobjectrefr.cpp:6904
namespace f4m_140415b10 {
// The state word that carries the forwarding flag.  src: reasoned name
struct StateFlags {
    uint32_t low : 19;      // bits 0..18
    uint32_t forward : 1;   // bit 19
    uint32_t high : 12;     // bits 20..31
};

// The object whose state decides whether the notification is forwarded.  src: reasoned name
struct StateObject {
    char pad00[0x1a];
    uint8_t kind;      // +0x1a
    char pad1b[0x2a8 - 0x1b];
    StateFlags flags;  // +0x2a8
    char pad2ac[0x2e0 - 0x2ac];
    void* handler;     // +0x2e0
};

// The two values handed to the handler.  src: reasoned name
struct CallContext {
    void* first;     // +0x00
    void* second;    // +0x08
};

extern "C" void Attachment_Mod_Queue(void* handler, void* first, void* second, int zero);

// Forwards the notification carried by the object, if it is the kind that has one.
int lambda_1f41b6ff_op_call(CallContext* ctx, StateObject** pObject)
{
    StateObject* object = *pObject;
    bool forward = object->flags.forward;
    if (object->kind == 0x2b
        && forward
        && object->handler != NULL)
    {
        Attachment_Mod_Queue(object->handler, ctx->first, ctx->second, 0);
    }

    return 1;
}
}   // namespace f4m_140415b10

// @f4 0x140415d90
// <lambda_4a6cf03ddac61ebc18057a83d9773920>::operator()   tesobjectrefr.cpp:7502
namespace f4m_140415da0 {
struct MemoryManager;
struct SceneNode;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);
SceneNode* BSXFlags_ctor(void* storage, uint32_t type);

SceneNode* lambda_4a6cf03d_op_call()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
    if (storage)
        return BSXFlags_ctor(storage, 2);
    return 0;
}
}   // namespace f4m_140415da0

// @f4 0x140415df0
// <lambda_4a6cf03ddac61ebc18057a83d9773920>::<helper_func_cdecl>   tesobjectrefr.cpp:7504
namespace f4m_140415e00 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void* BSXFlags_ctor(void* object, uint32_t kind);

// Allocates a 0x20-byte object from the memory manager and constructs it with kind 2.
void* lambda_4a6cf03d()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
	if (memory)
		return BSXFlags_ctor(memory, 2);
	return NULL;
}
}   // namespace f4m_140415e00

// @f4 0x140415e70
// <lambda_6afb665bd2adc4fdbb2983f6c43a0686>::operator()   tesobjectrefr.cpp:7765
namespace f4m_140415e80 {
struct Object_140415e80;
struct Inner_140415e80;

Inner_140415e80* bhkNPCollisionObject_GetbhkNPCollisionObject(Object_140415e80* object);
bool bhkNPCollisionObject_IsBodyStatic(Inner_140415e80* inner);
void BSVisit_TraverseScenegraphGeometries(Object_140415e80* object, uint8_t* out);

class Functor_140415e80
{
public:
    int lambda_6afb665b_op_call(Object_140415e80* object);

    bool* flag;
};

int Functor_140415e80::lambda_6afb665b_op_call(Object_140415e80* object)
{
    Inner_140415e80* inner = bhkNPCollisionObject_GetbhkNPCollisionObject(object);
    *flag = inner && !bhkNPCollisionObject_IsBodyStatic(inner);
    if (*flag)
    {
        uint8_t out[1] = {};
        BSVisit_TraverseScenegraphGeometries(object, out);
    }
    return *flag ? 2 : 0;
}
}   // namespace f4m_140415e80

// @f4 0x140415ee0
// <lambda_428baf660f1d2842650811ae5ea501a1>::operator()   tesobjectrefr.cpp:7777
namespace f4m_140415ef0 {
extern uint8_t BSLightingShaderProperty_ms_RTTI;

struct TypeQuery_140415ef0
{
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
};

struct HandlerHost_140415ef0
{
    uint8_t unk00[0x138];
    TypeQuery_140415ef0* handler;
};

struct HandlerTarget_140415ef0
{
    uint8_t unk00[0xe2];
    uint16_t flag;
};

int lambda_428baf66_op_call(HandlerHost_140415ef0* unused, HandlerTarget_140415ef0* host)
{
    HandlerHost_140415ef0* owner = reinterpret_cast<HandlerHost_140415ef0*>(host);
    TypeQuery_140415ef0* query = owner->handler;
    if (query != 0)
    {
        void* typeInfo = query->unk10();
        if (typeInfo == &BSLightingShaderProperty_ms_RTTI)
        {
            HandlerTarget_140415ef0* target = reinterpret_cast<HandlerTarget_140415ef0*>(owner->handler);
            target->flag = 1;
        }
    }
    return 0;
}
}   // namespace f4m_140415ef0

// @f4 0x140415f30
// <lambda_428baf660f1d2842650811ae5ea501a1>::<helper_func_cdecl>   tesobjectrefr.cpp:7777
namespace f4m_140415f40 {
extern "C" void* BSLightingShaderProperty_ms_RTTI;

struct Cls_140415f40 {
    uint8_t unk00[0x138];
    void* ptr138;
};

extern "C" uint32_t lambda_428baf66(Cls_140415f40* self)
{
    void* p = self->ptr138;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        typedef void* (__fastcall *Fn)(void*);
        void* result = reinterpret_cast<Fn>(vtbl[2])(p);
        if (result == &BSLightingShaderProperty_ms_RTTI) {
            void* q = self->ptr138;
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(q) + 0xE2) = 1;
        }
    }
    return 0;
}
}   // namespace f4m_140415f40

// @f4 0x140416130
// <lambda_6436565b7883ff176c77bf483b1e3a58>::operator()   tesobjectrefr.cpp:9998
namespace f4m_140416140 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
extern uint8_t BSValueNode_ms_RTTI[];
extern uint64_t BSShaderManager_St;
void ShadowSceneNode_RemoveLight(uint64_t, uint64_t);

uint64_t lambda_6436565b_op_call(uint64_t argument1,int64_t *argument2)



{

  int64_t value1;

  

  if (argument2 != (int64_t *)0x0) {

    for (value1 = (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x10)))((uint64_t)(argument2)); value1 != 0;

        value1 = *(int64_t *)(value1 + 8)) {

      if (value1 == reinterpret_cast<uintptr_t>(BSValueNode_ms_RTTI)) {

        return 2;

      }

    }

    value1 = (*reinterpret_cast<const StoredCallback2*>((*argument2 + 0xa0)))((uint64_t)(argument2));

    if (value1 != 0) {

      ShadowSceneNode_RemoveLight((uint64_t)(BSShaderManager_St),(uint64_t)(value1));

    }

  }

  return 0;

}
}   // namespace f4m_140416140

// @f4 0x1404161a0
// <lambda_6436565b7883ff176c77bf483b1e3a58>::<helper_func_cdecl>   tesobjectrefr.cpp:10013
namespace f4m_1404161b0 {
extern char BSValueNode_ms_RTTI;
extern void* BSShaderManager_St;

void ShadowSceneNode_RemoveLight(void* owner, void* value);

// A node in the list returned by IThing::getFirstNode().
struct ListNode {
    void* unk00;
    ListNode* next;   // +0x08
};

// Interface whose third virtual slot yields the list head and whose twenty-first
// virtual slot yields the value handed to the notification routine.
struct IThing {
    virtual void slot00() = 0;
    virtual void slot08() = 0;
    virtual ListNode* getFirstNode() = 0;   // vtable +0x10
    virtual void slot18() = 0;
    virtual void slot20() = 0;
    virtual void slot28() = 0;
    virtual void slot30() = 0;
    virtual void slot38() = 0;
    virtual void slot40() = 0;
    virtual void slot48() = 0;
    virtual void slot50() = 0;
    virtual void slot58() = 0;
    virtual void slot60() = 0;
    virtual void slot68() = 0;
    virtual void slot70() = 0;
    virtual void slot78() = 0;
    virtual void slot80() = 0;
    virtual void slot88() = 0;
    virtual void slot90() = 0;
    virtual void slot98() = 0;
    virtual void* getValue() = 0;           // vtable +0xa0
};

extern "C" int lambda_6436565b(IThing* thing)
{
    if (!thing)
        return 0;

    ListNode* node = thing->getFirstNode();
    while (node) {
        if (node == (ListNode*)&BSValueNode_ms_RTTI)
            return 2;
        node = node->next;
    }

    void* value = thing->getValue();
    if (value)
        ShadowSceneNode_RemoveLight(BSShaderManager_St, value);
    return 0;
}
}   // namespace f4m_1404161b0

// @f4 0x140416250
// <lambda_a0a352cca0451a95145e210aadc543fc>::operator()   tesobjectrefr.cpp:10742
namespace f4m_140416260 {
class DispatchInterface140416260_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t TaskQueueInterface_QueueNodeDetach(uint64_t, uint64_t);
uint64_t Actor_GetBodyPartData(uint64_t);
uint64_t AIProcess_StoreNodes(uint64_t, uint64_t, uint64_t);

extern uint64_t FixedStrings_strLimbNodeName;
extern uint64_t TaskQueueInterface_pInstance;

uint32_t lambda_a0a352cc_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140416260_16*>(arg2)->Invoke();
    if (!(callResult1 == 0)) {
        const uint64_t value3 = FixedStrings_strLimbNodeName;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        if (!(value4 != value3)) {
            const uint64_t value5 = TaskQueueInterface_pInstance;
            TaskQueueInterface_QueueNodeDetach(value5, arg2);
            const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value7);
            if (!(value8 == 0)) {
                const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8 + 0x300);
                if (!(value9 == 0)) {
                    const uint64_t callResult3 = Actor_GetBodyPartData(value8);
                    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value11);
                    AIProcess_StoreNodes(value9, value12, callResult3);
                    return 0;
                }
                return 0;
            }
            return 0;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140416260

// @f4 0x1404162e0
// <lambda_e7c7916477054213e7e76d0bb7abff9e>::operator()   tesobjectrefr.cpp:12399
namespace f4m_1404162f0 {
struct NiAVObject;
struct BSClothExtraData;

// bhkNPCollisionObject; flag word at +0x18  // src: PDB 1.10.155
struct bhkNPCollisionObject
{
    char Reserved[0x18];
    unsigned short m_uFlags_Flags;
};

extern unsigned char BSClothExtraData_ExtraDataStr[];

// bhkNPCollisionObject::GetbhkNPCollisionObject  // src: PDB 1.10.155
bhkNPCollisionObject* bhkNPCollisionObject_GetbhkNPCollisionObject(NiAVObject* apObj);

// bhkNPCollisionObject::ReleaseSystemInstance  // src: PDB 1.10.155
void bhkNPCollisionObject_ReleaseSystemInstance(bhkNPCollisionObject* apObj);

// NiObjectNET::GetExtraData  // src: PDB 1.10.155
BSClothExtraData* NiObjectNET_GetExtraData(NiAVObject* apObj, const unsigned char* arType);

// BSClothExtraData::SetWorld  // src: PDB 1.10.155
void BSClothExtraData_SetWorld(BSClothExtraData* apExtraData, void* apWorld);

__int64 lambda_e7c79164_op_call(void* aThis, NiAVObject* apObj)
{
    bhkNPCollisionObject* collision = bhkNPCollisionObject_GetbhkNPCollisionObject(apObj);
    if (collision != nullptr)
    {
        bhkNPCollisionObject_ReleaseSystemInstance(collision);
        collision->m_uFlags_Flags |= 0x80;
    }
    BSClothExtraData* extraData = NiObjectNET_GetExtraData(apObj, BSClothExtraData_ExtraDataStr);
    if (extraData != nullptr)
        BSClothExtraData_SetWorld(extraData, nullptr);
    return 0;
}
}   // namespace f4m_1404162f0

// @f4 0x140416340
// <lambda_e7c7916477054213e7e76d0bb7abff9e>::<helper_func_cdecl>   tesobjectrefr.cpp:12412
namespace f4m_140416350 {
extern "C" void* bhkNPCollisionObject_GetbhkNPCollisionObject(void* self);
extern "C" void bhkNPCollisionObject_ReleaseSystemInstance(void* self);
extern "C" void* NiObjectNET_GetExtraData(void* self, void* name);
extern "C" void BSClothExtraData_SetWorld(void* self, uint32_t flags);
extern "C" void* BSClothExtraData_ExtraDataStr;

struct Cls_140416350 {
    uint8_t unk00[0x18];
    uint16_t flags18;
};

extern "C" uint32_t lambda_e7c79164(void* self)
{
    void* obj = bhkNPCollisionObject_GetbhkNPCollisionObject(self);
    if (obj != nullptr) {
        bhkNPCollisionObject_ReleaseSystemInstance(obj);
        reinterpret_cast<Cls_140416350*>(obj)->flags18 |= 0x80;
    }
    void* found = NiObjectNET_GetExtraData(self, &BSClothExtraData_ExtraDataStr);
    if (found != nullptr) {
        BSClothExtraData_SetWorld(found, 0);
    }
    return 0;
}
}   // namespace f4m_140416350

// @f4 0x140416520
// <lambda_a848c772d79f1f32af1e037d5a1098fe>::operator()   tesobjectrefr.cpp:12533
namespace f4m_140416530 {
extern "C" uint32_t lambda_a848c772_op_call(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void** slot = *reinterpret_cast<void***>(p);
    if (*slot == nullptr) {
        *slot = arg;
    }
    uint32_t* counter = *reinterpret_cast<uint32_t**>(p + 8);
    ++(*counter);
    void** vtable = *reinterpret_cast<void***>(arg);
    void* ctx = **reinterpret_cast<void***>(p + 0x10);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(vtable[0x168 / 8]);
    fn(arg, ctx);
    return 0;
}
}   // namespace f4m_140416530

// @f4 0x140416580
// <lambda_4bdac7d4077d31b242249be4ceeb4aa1>::operator()   tesobjectrefr.cpp:12550
namespace f4m_140416590 {
// src: PC_PDB_2019 0x140416590

class bhkWorld;
class NiAVObject {
public:
    char pad00[0x28];
    NiAVObject* m_next;
    char pad30[0xd0];
    void* m_body;
};

struct EntryHolder {
    char pad00[0x10];
    NiAVObject* m_instance;
};

class bhkNPCollisionObject : public EntryHolder {
public:
    bool IsCompoundBody() const;
};

namespace bhkUtilFunctions {
    void SyncInstanceTo3d(NiAVObject&, bhkWorld*);
}

bool HasWantedEntry(EntryHolder*);

typedef struct : BSScrapArrayAllocator, BSTArrayBase {
} ScrapArray;

typedef struct {
    bhkWorld* world;
} WorldHolder;

typedef struct {
    WorldHolder* worldHolder;
    BSSimpleList<bhkNPCollisionObject*>* first;
    BSSimpleList<NiAVObject*>* stop;
    ScrapArray* array;
} Callback;

typedef struct {
    void* result;
    bhkNPCollisionObject* object;
} ArrayEntry;

extern "C" int lambda_4bdac7d4_op_call(Callback* self, bhkNPCollisionObject* apColObj)
{
    bhkWorld* world = self->worldHolder->world;
    bhkUtilFunctions::SyncInstanceTo3d(*apColObj->m_instance, world);

    if (apColObj != self->first->m_item && !HasWantedEntry(apColObj) && !apColObj->IsCompoundBody()) {
    void* result = 0;
    NiAVObject* current = apColObj->m_instance->m_next;
    while (current) {
        if (current == self->stop->m_item->m_next)
            break;
        if (result)
            break;
        void* body = current->m_body;
        if (body) {
            void** vtable = *(void***)body;
            result = ((void* (*)(void*))vtable[25])(body);
        }
        current = current->m_next;
    }
    if (!result)
        result = self->first->m_item;

    {
        ScrapArray* array = self->array;
        uint32_t index = ((BSTArrayBase*)((char*)array + 0x18))->AddUninitialized(
            (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(
                static_cast<BSScrapArrayAllocator*>(array))), array->capacity, 0x10);
        ArrayEntry* item = (ArrayEntry*)array->data + index;
        if (item) {
            item->result = result;
            item->object = apColObj;
        }
    }
    }
    return false;
}
}   // namespace f4m_140416590

// @f4 0x140416700
// <lambda_d7f8d49df29616310808c2aa553cf3c1>::operator()   tesobjectrefr.cpp:13495
namespace f4m_140416710 {
// src: PC_PDB_2019 0x140416710 (declaration types; members are read and written at byte offsets)

extern uint64_t BSShaderManager_St;
bool TESObjectREFR_ShouldAttachLightsFor3D(uint8_t*);
uint8_t* ShadowSceneNode_AddLight(uint8_t*, uint8_t*, bool);

uint32_t lambda_d7f8d49d_op_call(uint64_t a0, uint8_t* a1)
{
    uint8_t* v0;
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    bool r3;
    uint64_t t4;
    uint8_t* r5;
    if (((uint64_t)a1 != (uint64_t)0)) {
        t0 = *(uint64_t*)(a1);
        r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0xa0))(a1);
        t2 = *(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0xa0);
        if ((r1 != (uint64_t)0)) {
            if (((uint8_t)(*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0)) + 0xc2) & (uint8_t)0x1) != (uint8_t)0x0)) {
                ((uint64_t (*)(uint64_t, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)r1) + 0x168))(r1, (uint8_t)0x1);
                return 0;
            } else {
                r3 = TESObjectREFR_ShouldAttachLightsFor3D(a1);
                if (((uint8_t)r3 != (uint8_t)0x0)) {
                    t4 = BSShaderManager_St;
                    r5 = ShadowSceneNode_AddLight((uint8_t*)t4, (uint8_t*)r1, true);
                    v0 = r5;
                } else {
                    v0 = 0;
                }
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace f4m_140416710

// @f4 0x1404167a0
// <lambda_5c5ea8f4b4e495b90d7b76c17b4d9798>::operator()   tesobjectrefr.cpp:13570
namespace f4m_1404167b0 {
class Inner_1404167b0 {
public:
    virtual void B0();
    virtual void B1();
    virtual void B2();
    virtual void B3();
    virtual void B4();
    virtual void B5();
    virtual void B6();
    virtual void B7();
    virtual void B8();
    virtual void B9();
    virtual void B10();
    virtual void B11();
    virtual void B12();
    virtual void B13();
    virtual void B14();
    virtual void B15();
    virtual void B16();
    virtual void B17();
    virtual void B18();
    virtual void B19();
    virtual void B20();
    virtual void B21();
    virtual void B22();
    virtual void B23();
    virtual void B24();
    virtual void B25();
    virtual void B26();
    virtual void B27();
    virtual void B28();
    virtual void B29();
    virtual void B30();
    virtual void B31();
    virtual void B32();
    virtual void B33();
    virtual void B34();
    virtual void B35();
    virtual void B36();
    virtual void B37();
    virtual void B38();
    virtual void B39();
    virtual void B40();
    virtual void B41();
    virtual void B42();
    virtual void B43();
    virtual void B44();
    virtual void Apply(int value);          // 0x168
};

class Outer_1404167b0 {
public:
    virtual void A0();
    virtual void A1();
    virtual void A2();
    virtual void A3();
    virtual void A4();
    virtual void A5();
    virtual void A6();
    virtual void A7();
    virtual void A8();
    virtual void A9();
    virtual void A10();
    virtual void A11();
    virtual void A12();
    virtual void A13();
    virtual void A14();
    virtual void A15();
    virtual void A16();
    virtual void A17();
    virtual void A18();
    virtual void A19();
    virtual Inner_1404167b0* GetInner();    // 0xa0
};

struct Manager_1404167b0;
extern Manager_1404167b0* BSShaderManager_St;

void ShadowSceneNode_AddLight(Manager_1404167b0* manager, Inner_1404167b0* inner, bool flag);

struct Handler_1404167b0 {
    int lambda_5c5ea8f4_op_call(Outer_1404167b0* outer);
};

int Handler_1404167b0::lambda_5c5ea8f4_op_call(Outer_1404167b0* outer)
{
    if (outer) {
        Inner_1404167b0* inner = outer->GetInner();
        if (inner) {
            inner->Apply(0);
            ShadowSceneNode_AddLight(BSShaderManager_St, inner, true);
        }
    }
    return 0;
}
}   // namespace f4m_1404167b0

// @f4 0x140416800
// <lambda_5c5ea8f4b4e495b90d7b76c17b4d9798>::<helper_func_cdecl>   tesobjectrefr.cpp:13580
namespace f4m_140416810 {
struct Part;

// The owning object's virtual interface: slot 0x14 returns its part.  src: reasoned name
struct OwnerVtable {
    void* unused00[0x14];
    Part* (*getPart)(void* self);  // +0xa0
};

// An object that hands out its part.  src: reasoned name
struct Owner {
    OwnerVtable* vtable;  // +0x00
};

// The part's virtual interface: slot 0x2d configures it.  src: reasoned name
struct PartVtable {
    void* unused00[0x2d];
    void (*configure)(Part* self, uint32_t value);  // +0x168
};

// A part owned by another object.  src: reasoned name
struct Part {
    PartVtable* vtable;  // +0x00
};

extern "C" void* BSShaderManager_St;
extern "C" void ShadowSceneNode_AddLight(void* manager, Part* part, bool flag);

// Resets the owner's part and reports it to the manager.  src: reasoned name
int ResetPart(Owner* owner)
{
    if (owner != NULL) {
        Part* part = owner->vtable->getPart(owner);
        if (part != NULL) {
            part->vtable->configure(part, 0);
            ShadowSceneNode_AddLight(BSShaderManager_St, part, true);
        }
    }
    return 0;
}
}   // namespace f4m_140416810

// @f4 0x140416b40
// `anonymous namespace'::StartLoopingSoundOnRefr   tesobjectrefr.cpp:14657
namespace f4m_140416b50 {
class ActorValueInfo;
class NiAVObject;
class TESObjectCELL;
class BGSInventoryList;

// Only the TESForm base is used here.
class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
};
struct LOADED_REF_DATA;


// src: PC_PDB_2019 (NiPoint3A: a 16-byte aligned NiPoint3)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float w;
};

// src: PC_PDB_2019 (OBJ_REFR)
struct __declspec(align(16)) OBJ_REFR
{
    NiPoint3A Angle;                     // 0x00
    NiPoint3A Location;                  // 0x10
    TESBoundObject* pObjectReference;    // 0x20
};

class BSSoundHandle
{
public:
    BSSoundHandle() : uiID((unsigned int)-1), bAssumeSuccess(false), eState(0) {}

    bool BSSoundHandle_IsValid() const;   // BSSoundHandle::GetSoundType (no map name)
    bool IsPlaying() const;
    bool IsPaused() const;
    bool Release(bool abWaitForStop);
    bool SetPosition(const NiPoint3& arPos);
    bool SetBeamEnd(const NiPoint3& arPos);
    void SetObjectToFollow(NiAVObject* apObject);
    bool FadeInPlay(unsigned short ausFadeMS);

    unsigned int uiID;      // 0x0
    bool bAssumeSuccess;    // 0x4
    char eState;            // 0x5
};

class ExtraDataList
{
public:
    bool GetSound(BSSoundHandle& arHandle) const;
    void SetSound(const BSSoundHandle& arHandle);
};

// src: PC_PDB_2019 (BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

// Only the sound descriptor base at +0x20 is modelled.
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

class BSAudioManager
{
public:
    static BSAudioManager& BSAudioManager_QInstance();   // BSAudioManager::QPlatformInstance (no map name)
    float GetListenerDistance(const NiPoint3& arPos) const;
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apData);
};

// src: PC_PDB_2019 vtable bases of TESObjectREFR
class BSHandleRefObject : public NiRefObject {};
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

// src: PC_PDB_2019 inheritance and vtable size, with unresolved slots retained
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void UnresolvedSlot74();
    virtual void UnresolvedSlot75();
    virtual void UnresolvedSlot76();
    virtual void UnresolvedSlot77();
    virtual void UnresolvedSlot78();
    virtual void UnresolvedSlot79();
    virtual void UnresolvedSlot80();
    virtual void UnresolvedSlot81();
    virtual void UnresolvedSlot82();
    virtual void UnresolvedSlot83();
    virtual void UnresolvedSlot84();
    virtual void UnresolvedSlot85();
    virtual void UnresolvedSlot86();
    virtual void UnresolvedSlot87();
    virtual void UnresolvedSlot88();
    virtual void UnresolvedSlot89();
    virtual bool IsDismembermentExempt() const; // src: reasoned from the dismemberment exclusion
    virtual void UnresolvedSlot91();
    virtual void UnresolvedSlot92();
    virtual void UnresolvedSlot93();
    virtual void UnresolvedSlot94();
    virtual void UnresolvedSlot95();
    virtual void UnresolvedSlot96();
    virtual void UnresolvedSlot97();
    virtual void UnresolvedSlot98();
    virtual void UnresolvedSlot99();
    virtual void UnresolvedSlot100();
    virtual void UnresolvedSlot101();
    virtual void UnresolvedSlot102();
    virtual void UnresolvedSlot103();
    virtual void UnresolvedSlot104();
    virtual void UnresolvedSlot105();
    virtual void UnresolvedSlot106();
    virtual void UnresolvedSlot107();
    virtual void UnresolvedSlot108();
    virtual void UnresolvedSlot109();
    virtual void UnresolvedSlot110();
    virtual void UnresolvedSlot111();
    virtual void UnresolvedSlot112();
    virtual void UnresolvedSlot113();
    virtual void UnresolvedSlot114();
    virtual void UnresolvedSlot115();
    virtual void UnresolvedSlot116();
    virtual void UnresolvedSlot117();
    virtual void UnresolvedSlot118();
    virtual void UnresolvedSlot119();
    virtual void UnresolvedSlot120();
    virtual void UnresolvedSlot121();
    virtual void UnresolvedSlot122();
    virtual void UnresolvedSlot123();
    virtual void UnresolvedSlot124();
    virtual void UnresolvedSlot125();
    virtual void UnresolvedSlot126();
    virtual void UnresolvedSlot127();
    virtual void UnresolvedSlot128();
    virtual void UnresolvedSlot129();
    virtual void UnresolvedSlot130();
    virtual void UnresolvedSlot131();
    virtual void UnresolvedSlot132();
    virtual void UnresolvedSlot133();
    virtual void UnresolvedSlot134();
    virtual void UnresolvedSlot135();
    virtual void UnresolvedSlot136();
    virtual void UnresolvedSlot137();
    virtual void UnresolvedSlot138();
    virtual void UnresolvedSlot139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460), reasoned name
    virtual void UnresolvedSlot141();
    virtual void UnresolvedSlot142();
    virtual void UnresolvedSlot143();
    virtual void UnresolvedSlot144();
    virtual void UnresolvedSlot145();
    virtual void UnresolvedSlot146();
    virtual void UnresolvedSlot147();
    virtual void UnresolvedSlot148();
    virtual void UnresolvedSlot149();
    virtual void UnresolvedSlot150();
    virtual void UnresolvedSlot151();
    virtual void UnresolvedSlot152();
    virtual void UnresolvedSlot153();
    virtual void UnresolvedSlot154();
    virtual void UnresolvedSlot155();
    virtual void UnresolvedSlot156();
    virtual void UnresolvedSlot157();
    virtual void UnresolvedSlot158();
    virtual void UnresolvedSlot159();
    virtual void UnresolvedSlot160();
    virtual void UnresolvedSlot161();
    virtual void UnresolvedSlot162();
    virtual void UnresolvedSlot163();
    virtual void UnresolvedSlot164();
    virtual void UnresolvedSlot165();
    virtual void UnresolvedSlot166();
    virtual void UnresolvedSlot167();
    virtual void UnresolvedSlot168();
    virtual void UnresolvedSlot169();
    virtual void UnresolvedSlot170();
    virtual void UnresolvedSlot171();
    virtual void UnresolvedSlot172();
    virtual void UnresolvedSlot173();
    virtual void UnresolvedSlot174();
    virtual void UnresolvedSlot175();
    virtual void UnresolvedSlot176();
    virtual void UnresolvedSlot177();
    virtual void UnresolvedSlot178();
    virtual void UnresolvedSlot179();
    virtual void UnresolvedSlot180();
    virtual void UnresolvedSlot181();
    virtual void UnresolvedSlot182();
    virtual void UnresolvedSlot183();
    virtual void UnresolvedSlot184();
    virtual void UnresolvedSlot185();
    virtual void UnresolvedSlot186();
    virtual void UnresolvedSlot187();
    virtual void UnresolvedSlot188();
    virtual void UnresolvedSlot189();
    virtual void UnresolvedSlot190();
    virtual void UnresolvedSlot191();
    virtual bool IsDead(bool countEssentialDown) const; // src: PC_PDB_2019 0x14040f520
    virtual void UnresolvedSlot193();
    virtual void UnresolvedSlot194();
    virtual void UnresolvedSlot195();
    virtual void UnresolvedSlot196();
    virtual void UnresolvedSlot197();

public:
    TESObjectCELL* pParentCell;                   // 0xb8
    OBJ_REFR data;                                // 0xc0
    LOADED_REF_DATA* pLoadedData;                 // 0xf0
    BGSInventoryList* pInventoryList;             // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList;   // 0x100
    unsigned short usRefScale;                    // 0x108
    unsigned char eModelState;                    // 0x10a
    bool bPredestroyed;                           // 0x10b
};

class TESSound
{
public:
    static bool CalcBeamData(const TESObjectREFR& arRef, NiPoint3A& arStart, NiPoint3A& arEnd);
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO (no map name)

const BGSSoundDescriptorForm* GetSoundForBaseObj_f(const TESObjectREFR& arRef);   // `anonymous namespace'::GetSoundForBaseObj

namespace
{
// src: PC_PDB_2019 0x140416b50
void StartLoopingSoundOnRefr(TESObjectREFR& arRef, unsigned short aFadeMS)
{
    BSSoundHandle hcurrSound;
    if (arRef.spExtraList->GetSound(hcurrSound) && hcurrSound.BSSoundHandle_IsValid() && (hcurrSound.IsPlaying() || hcurrSound.IsPaused()))
        return;

    const BGSSoundDescriptorForm* pSound = GetSoundForBaseObj_f(arRef);
    if (pSound)
    {
        hcurrSound.Release(true);
        float offset = BSAudioManager::BSAudioManager_QInstance().GetListenerDistance(arRef.data.Location);
        const ENUM_FORM_ID eBaseType = (ENUM_FORM_ID)arRef.data.pObjectReference->cFormType;
        BSAudioManager::BSAudioManager_QInstance().GetSoundHandle(hcurrSound, *pSound, offset, 0, 0);

        NiPoint3A beamPos[2];
        beamPos[0] = NiPoint3_ZERO;
        beamPos[1] = NiPoint3_ZERO;
        hcurrSound.bAssumeSuccess = true;
        if (TESSound::CalcBeamData(arRef, beamPos[0], beamPos[1]))
        {
            hcurrSound.SetPosition(beamPos[0]);
            hcurrSound.SetBeamEnd(beamPos[1]);
        }
        else
        {
            hcurrSound.SetPosition(arRef.data.Location);
        }
        if (eBaseType == 0x22)   // a light (LIGH) follows its reference's 3D
            hcurrSound.SetObjectToFollow(arRef.Get3D());
        hcurrSound.FadeInPlay(aFadeMS);
        arRef.spExtraList->SetSound(hcurrSound);
    }
}
}
}   // namespace f4m_140416b50

// @f4 0x140417310
// <lambda_6ec201c2adb406eeed91e54e5ad0562b>::operator()   tesobjectrefr.cpp:17096
namespace f4m_140417320 {
struct Form140417320 {
    uint8_t unk000[0x1a];
    uint8_t formType;
    uint8_t unk01B[0x1dd];
    Form140417320* linkedForm;
};

struct ExtraData140417320 {
    uint8_t unk00[0x60];
    Form140417320* form;
};

struct InventoryItem140417320 {
    Form140417320* form;
    void* stacks;
};

struct InventoryList140417320 {
    uint8_t unk00[0x58];
    InventoryItem140417320* items;
    uint8_t unk60[0x8];
    uint32_t itemCount;
};

struct Reference140417320 {
    uint8_t unk000[0xf8];
    InventoryList140417320* inventory;
};

struct FormList140417320;

struct Context140417320 {
    FormList140417320* list;
    Reference140417320* reference;
};

bool TESContainer_ContainerCanHoldForm(Form140417320* form);
uint32_t BGSInventoryList_FindItemIndex(InventoryList140417320* inventory, Form140417320* form);
void TESObjectREFR_AddInventoryItem(Reference140417320* reference, Form140417320* form, void** extra, uint32_t count,
                   void* arg5, void* arg6, void* arg7);
InventoryItem140417320* TESObjectREFR_GetInventoryItem(Reference140417320* reference, Form140417320* form);
ExtraData140417320* BGSInventoryItem_GetInstanceData(InventoryItem140417320* item, uint32_t index);
void lambda_f5aeb87c_op_call(FormList140417320* list, Form140417320* form);

// Adds a form to the list; for other kinds the reference gets one first, and type 0x2B adds its linked form.
uint32_t lambda_6ec201c2_op_call(Context140417320* context, Form140417320* form)
{
    if (form && TESContainer_ContainerCanHoldForm(form)) {
        if (form->formType == 0x38) {
            lambda_f5aeb87c_op_call(context->list, form);
        } else {
            Reference140417320* reference = context->reference;
            InventoryItem140417320* item = nullptr;
            if (reference->inventory) {
                uint32_t index = BGSInventoryList_FindItemIndex(reference->inventory, form);
                InventoryList140417320* inventory = reference->inventory;
                if (index < inventory->itemCount)
                    item = &inventory->items[index];
            }
            if (!item) {
                void* extra = nullptr;
                TESObjectREFR_AddInventoryItem(context->reference, form, &extra, 1, nullptr, nullptr, nullptr);
                item = TESObjectREFR_GetInventoryItem(context->reference, form);
            }
            if (form->formType == 0x2b) {
                ExtraData140417320* extra;
                if (item && (extra = BGSInventoryItem_GetInstanceData(item, 0)) != nullptr)
                    lambda_f5aeb87c_op_call(context->list, extra->form);
                else
                    lambda_f5aeb87c_op_call(context->list, form->linkedForm);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140417320

// @f4 0x140417460
// <lambda_aa46ac5a19399fc874b078246864fa45>::operator()   tesobjectrefr.cpp:17860
namespace f4m_140417470 {
extern "C" void* BGSKeywordForm_GetFormAsKeywordForm(void* self);
extern "C" void BGSInventoryItem_ForEachStack_2(void* self, void* a);

struct Cls_140417470 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Ctx_140417470 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

extern "C" int lambda_aa46ac5a_op_call(Cls_140417470* self, void** arg)
{
    void* rcx = *arg;
    uint32_t flag = 0;
    void* r = BGSKeywordForm_GetFormAsKeywordForm(rcx);
    Ctx_140417470 ctx;
    ctx.unk00 = arg;
    ctx.unk08 = *reinterpret_cast<void**>(self);
    ctx.unk10 = &r;
    ctx.unk18 = reinterpret_cast<void*>(self->unk08);
    ctx.unk20 = reinterpret_cast<void*>(self->unk10);
    ctx.unk28 = reinterpret_cast<void*>(self->unk18);
    ctx.unk30 = &flag;
    BGSInventoryItem_ForEachStack_2(arg, &ctx);
    return 1;
}
}   // namespace f4m_140417470

// @f4 0x140417530
// <lambda_aac15f3f0eb51315cf55832b00da3185>::operator()   tesobjectrefr.cpp:17864
namespace f4m_140417540 {
// src: PC_PDB_2019 0x140417540 (declaration types; members are read and written at byte offsets)

bool ExtraDataList_HasQuestObjectAlias(uint8_t*);
int32_t BGSInventoryItemUtils_GetInventoryValue(uint8_t*, uint8_t*);
uint32_t BSTArray_Add_5(uint8_t*, uint8_t*);
uint8_t* ExtraDataList_GetInstanceData(uint8_t*);
void BSTArray_ForEach_6(uint64_t, uint8_t*);
void BSScrapArrayAllocator_Deallocate(uint8_t*);

uint32_t lambda_aac15f3f_op_call(uint64_t a0, uint8_t* a1)
{
    uint64_t l28[4];
    uint8_t h8;
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* v7;
    uint8_t* v8;
    uint8_t* v9;
    uint8_t* v10;
    uint8_t* v11;
    uint8_t* v12;
    uint8_t* v13;
    uint8_t* v14;
    uint8_t* v15;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t r5;
    uint64_t t6;
    bool r7;
    uint64_t t8;
    uint64_t t9;
    uint64_t t10;
    uint64_t t11;
    uint64_t t12;
    uint64_t r13;
    uint64_t t14;
    uint64_t t15;
    uint64_t t16;
    int32_t r17;
    uint64_t t18;
    uint64_t t19;
    uint64_t t20;
    uint64_t t21;
    uint64_t t22;
    uint64_t t23;
    uint64_t t24;
    int32_t r25;
    uint64_t t26;
    uint64_t t27;
    uint64_t t28;
    uint64_t t29;
    uint64_t t30;
    uint64_t t31;
    uint64_t t32;
    int32_t r33;
    uint64_t t34;
    uint64_t t35;
    uint64_t t36;
    uint64_t t37;
    t0 = *(uint64_t*)(a1 + 0x18);
    r1 = ExtraDataList_GetInstanceData((uint8_t*)t0);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
    r5 = ((uint64_t (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0xe8))(t3, r1);
    if (((uint8_t)r5 != (uint8_t)0x0)) {
        t6 = *(uint64_t*)(a1 + 0x18);
        r7 = ExtraDataList_HasQuestObjectAlias((uint8_t*)t6);
        if (((uint8_t)r7 == (uint8_t)0x0)) {
            t8 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x8);
            t9 = *(uint64_t*)((uint8_t*)(uint8_t*)t8);
            if ((t9 != (uint64_t)0)) {
                t10 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x10);
                t11 = *(uint64_t*)((uint8_t*)(uint8_t*)t10);
                if ((t11 != (uint64_t)0)) {
                    t12 = *(uint64_t*)((uint8_t*)(uint8_t*)t11 + 0x8);
                    r13 = ((uint64_t (*)(uint64_t, uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t12 + 0x8))((t11 + (uint64_t)8), t9, r1);
                    if (((uint8_t)r13 == (uint8_t)0x0)) {
                        t14 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                        t15 = *(uint64_t*)(a1 + 0x18);
                        t16 = *(uint64_t*)((uint8_t*)(uint8_t*)t14);
                        r17 = BGSInventoryItemUtils_GetInventoryValue((uint8_t*)t16, (uint8_t*)t15);
                        if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) != (uint64_t)0)) {
                            if (((int32_t)r17 <= (int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                                if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) == *(uint64_t*)((uint8_t*)(uint8_t*)a0))) {
                                    if (((uint32_t)r17 == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                                        t18 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                                        *(uint64_t*)((uint8_t*)l28) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                                        *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)(uint8_t*)&h8;
                                        h8 = (uint8_t)0x1;
                                        *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)a1;
                                        BSTArray_ForEach_6(t18, ((uint8_t*)l28));
                                        if ((h8 != (uint8_t)0x0)) {
                                            BSTArray_Add_5((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                                        }
                                    }
                                }
                                v0 = a1;
                            } else {
                                t19 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                                if ((*(uint64_t*)((uint8_t*)(uint8_t*)t19 + 0x8) != (uint64_t)0)) {
                                    BSScrapArrayAllocator_Deallocate((uint8_t*)t19);
                                    *(uint32_t*)((uint8_t*)(uint8_t*)t19 + 0x18) = 0;
                                }
                                *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                                BSTArray_Add_5((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                                *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r17;
                                v0 = (uint8_t*)t19;
                            }
                            v1 = v0;
                        } else {
                            t20 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                            t21 = *(uint64_t*)((uint8_t*)(uint8_t*)t20 + 0x8);
                            if ((t21 != (uint64_t)0)) {
                                BSScrapArrayAllocator_Deallocate((uint8_t*)t20);
                                *(uint32_t*)((uint8_t*)(uint8_t*)t20 + 0x18) = 0;
                            }
                            *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                            BSTArray_Add_5((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                            *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r17;
                            v1 = (uint8_t*)t20;
                        }
                        v2 = (uint8_t*)r17;
                        v3 = v1;
                    } else {
                        v2 = r1;
                        v3 = a1;
                    }
                    v6 = v2;
                    v7 = v3;
                } else {
                    t22 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                    t23 = *(uint64_t*)(a1 + 0x18);
                    t24 = *(uint64_t*)((uint8_t*)(uint8_t*)t22);
                    r25 = BGSInventoryItemUtils_GetInventoryValue((uint8_t*)t24, (uint8_t*)t23);
                    if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) != (uint64_t)0)) {
                        if (((int32_t)r25 <= (int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                            if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) == *(uint64_t*)((uint8_t*)(uint8_t*)a0))) {
                                if (((uint32_t)r25 == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                                    t26 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                                    *(uint64_t*)((uint8_t*)l28) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                                    *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)(uint8_t*)&h8;
                                    h8 = (uint8_t)0x1;
                                    *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)a1;
                                    BSTArray_ForEach_6(t26, ((uint8_t*)l28));
                                    if ((h8 != (uint8_t)0x0)) {
                                        BSTArray_Add_5((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                                    }
                                }
                            }
                            v4 = a1;
                        } else {
                            t27 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                            if ((*(uint64_t*)((uint8_t*)(uint8_t*)t27 + 0x8) != (uint64_t)0)) {
                                BSScrapArrayAllocator_Deallocate((uint8_t*)t27);
                                *(uint32_t*)((uint8_t*)(uint8_t*)t27 + 0x18) = 0;
                            }
                            *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                            BSTArray_Add_5((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                            *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r25;
                            v4 = (uint8_t*)t27;
                        }
                        v5 = v4;
                    } else {
                        t28 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                        t29 = *(uint64_t*)((uint8_t*)(uint8_t*)t28 + 0x8);
                        if ((t29 != (uint64_t)0)) {
                            BSScrapArrayAllocator_Deallocate((uint8_t*)t28);
                            *(uint32_t*)((uint8_t*)(uint8_t*)t28 + 0x18) = 0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                        BSTArray_Add_5((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                        *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r25;
                        v5 = (uint8_t*)t28;
                    }
                    v6 = (uint8_t*)r25;
                    v7 = v5;
                }
                v10 = v6;
                v11 = v7;
            } else {
                t30 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                t31 = *(uint64_t*)(a1 + 0x18);
                t32 = *(uint64_t*)((uint8_t*)(uint8_t*)t30);
                r33 = BGSInventoryItemUtils_GetInventoryValue((uint8_t*)t32, (uint8_t*)t31);
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) != (uint64_t)0)) {
                    if (((int32_t)r33 <= (int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                        if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) == *(uint64_t*)((uint8_t*)(uint8_t*)a0))) {
                            if (((uint32_t)r33 == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                                t34 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                                *(uint64_t*)((uint8_t*)l28) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                                *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)(uint8_t*)&h8;
                                h8 = (uint8_t)0x1;
                                *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)a1;
                                BSTArray_ForEach_6(t34, ((uint8_t*)l28));
                                if ((h8 != (uint8_t)0x0)) {
                                    BSTArray_Add_5((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                                }
                            }
                        }
                        v8 = a1;
                    } else {
                        t35 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t35 + 0x8) != (uint64_t)0)) {
                            BSScrapArrayAllocator_Deallocate((uint8_t*)t35);
                            *(uint32_t*)((uint8_t*)(uint8_t*)t35 + 0x18) = 0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                        BSTArray_Add_5((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                        *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r33;
                        v8 = (uint8_t*)t35;
                    }
                    v9 = v8;
                } else {
                    t36 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                    t37 = *(uint64_t*)((uint8_t*)(uint8_t*)t36 + 0x8);
                    if ((t37 != (uint64_t)0)) {
                        BSScrapArrayAllocator_Deallocate((uint8_t*)t36);
                        *(uint32_t*)((uint8_t*)(uint8_t*)t36 + 0x18) = 0;
                    }
                    *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                    BSTArray_Add_5((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r33;
                    v9 = (uint8_t*)t36;
                }
                v10 = (uint8_t*)r33;
                v11 = v9;
            }
            v12 = v10;
            v13 = v11;
        } else {
            v12 = r1;
            v13 = a1;
        }
        v14 = v12;
        v15 = v13;
    } else {
        v14 = r1;
        v15 = a1;
    }
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30)) = (*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30)) + 1);
    return 1;
}
}   // namespace f4m_140417540

// @f4 0x1404176a0
// <lambda_ba60dd45fae09928755640c7d2f56c60>::operator()   tesobjectrefr.cpp:17881
namespace f4m_1404176b0 {
struct Object;

struct Flag
{
    uint8_t value;
};

struct Capture
{
    void* m0;
    Flag* volatile m8;
    int64_t m10;
    uint8_t pad8[0x8];

    uint32_t lambda_ba60dd45_op_call(uint32_t stackIndex);
};

Object* BGSInventoryItem_GetStackAt(void*, uint32_t) throw();
uint64_t ExtraDataList_CompareListForUI(int64_t firstArg, int64_t secondArg) throw();

uint32_t Capture::lambda_ba60dd45_op_call(uint32_t stackIndex)
{
    char compareResult;
    Object* stack;
    uint32_t result;
    uint64_t listBase;
    int64_t firstArg;
    int64_t secondArg;

    stack = BGSInventoryItem_GetStackAt(m0, stackIndex);
    if (0 == stack)
        goto noStack;

    listBase = m10;
    secondArg = (int64_t)*(uint64_t*)((uint8_t*)stack + 0x18);
    auto t1 = *(uint64_t*)(listBase + 0x18);
    firstArg = (int64_t)t1;
    compareResult = (uint8_t)ExtraDataList_CompareListForUI(firstArg, secondArg);
    if (compareResult == '\0')
    {
        result = 1u;
        goto storeResult;
    }

noStack:
    result = 0;

storeResult:
    m8->value = (uint8_t)result;
    return (&m8->value)[0] != 0;
}
}   // namespace f4m_1404176b0

// @f4 0x140417700
// <lambda_d3abe23051958bae3ba0fe91e2b7b304>::operator()   tesobjectrefr.cpp:18089
namespace f4m_140417710 {
extern "C" void BSGeometrySegmentData_EnableAllSegments(void* self);

extern "C" int lambda_d3abe230_op_call(void* self, void* obj)
{
    void* r = (*(void*(**)(void*))(*(uintptr_t*)obj + 0x40))(obj);
    if (r != nullptr) {
        void* r2 = (*(void*(**)(void*))(*(uintptr_t*)r + 0x1d8))(r);
        if (r2 != nullptr) {
            BSGeometrySegmentData_EnableAllSegments(r2);
        }
    }
    return 1;
}
}   // namespace f4m_140417710

// @f4 0x140417740
// <lambda_d3abe23051958bae3ba0fe91e2b7b304>::<helper_func_cdecl>   tesobjectrefr.cpp:18101
namespace f4m_140417750 {
struct ObjectResource;
struct ResourceOwner;
struct ResourceOwnerTable {
  const void *unknown[8];
  ObjectResource *(*GetObject)(ResourceOwner *owner);
};
struct ResourceOwner {
  const ResourceOwnerTable *vtable;
};
struct ObjectResourceTable {
  const void *unknown[59];
  void *(*GetResource)(ObjectResource *object);
};
struct ObjectResource {
  const ObjectResourceTable *vtable;
};
extern void BSGeometrySegmentData_EnableAllSegments(void *resource);
// src: reasoned release of a resource obtained through two optional interfaces.
uint32_t ReleaseOptionalObjectResource(ResourceOwner *owner) {
  ObjectResource *object = owner->vtable->GetObject(owner);
  if (object) {
    void *resource = object->vtable->GetResource(object);
    if (resource)
      BSGeometrySegmentData_EnableAllSegments(resource);
  }
  return 1;
}
}   // namespace f4m_140417750

// @f4 0x140417c50
// <lambda_7f190115afd2b238b8f037e066b1602c>::operator()   tesobjectrefr.cpp:19227
namespace f4m_140417c60 {
extern "C" bool BGSInventoryItem_Stack_IsUIEqual(void* self, void* other);

struct FUN_140417c60_Struct {
    void** unk00;
    uint8_t* unk08;
};

extern "C" bool lambda_7f190115_op_call(FUN_140417c60_Struct* self, void* other)
{
    void* inner = *self->unk00;
    if (inner != other && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(other) + 0x20) != 0) {
        if (BGSInventoryItem_Stack_IsUIEqual(inner, other)) {
            *self->unk08 = 0;
        }
    }
    return *self->unk08 != 0;
}
}   // namespace f4m_140417c60

// @f4 0x140417cc0
// <lambda_2deb309577e47bbd6a3be5828542d92b>::operator()   tesobjectrefr.cpp:19246
namespace f4m_140417cd0 {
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
	unsigned int u0;
};

unsigned char BGSInventoryItem_Stack_op_equals(unsigned __int64, unsigned __int64);

unsigned int lambda_2deb3095_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned char r0 = BGSInventoryItem_Stack_op_equals(auiArg1, apThis->p0->u0);
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	return 0;
	}
	++apThis->p8->u0;
	return 1;
}
}   // namespace f4m_140417cd0

// @f4 0x1404180d0
// `anonymous namespace'::GetActorValueStorage   tesobjectrefr.cpp:22565
namespace f4m_1404180e0 {
// src: PC_PDB_2019 0x1404180e0
// `anonymous namespace'::GetActorValueStorage

class ActorValueStorage {
public:
    char data[8];
};

class BSExtraData {
public:
    void* vtable;
    void* field08;
    void* field10;
    ActorValueStorage storage;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t readers;
};

struct LockRef {
    BSReadWriteLock* pLock;
    void ReadLock() const { pLock->LockForRead(); }
    void ReadUnlock() const { if (pLock) pLock->UnlockRead(); }
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    char entries[0x18];
};

class ExtraDataList {
public:
    void* vtable;
    BaseExtraList base;
    BSReadWriteLock lock;
};

class TESObjectREFR {
public:
    char earlierFields[0x100];
    ExtraDataList* spExtraList;
};

ActorValueStorage* GetActorValueStorage_f(const TESObjectREFR& arReference)
{
    ExtraDataList* pExtraList = arReference.spExtraList;
    LockRef ref = { &pExtraList->lock };
    ref.ReadLock();
    BSExtraData* pExtra = pExtraList->base.GetExtraData(0xc2);
    ref.ReadUnlock();
    return pExtra ? &pExtra->storage : nullptr;
}
}   // namespace f4m_1404180e0

// @f4 0x140418850
// <lambda_a4709694b2496f8d24cf186ca1be25a3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140418860 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a4709694_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140418860

// @f4 0x140418b60
// <lambda_705518d7b99404696485b20219be43e3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140418b70 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_705518d7_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140418b70

// @f4 0x140418da0
// <lambda_d1d17f161c97745e232a76a5e02a0f6e>::operator()   tesobjectrefr.h:1015
namespace f4m_140418db0 {
struct InventoryItem;
struct InventoryCandidate
{
    uint32_t quantity;
    InventoryItem* item;
};

struct InventoryCriteria
{
    void* filter;
    InventoryCriteria* next;
    void* fallbackFilter;
    void* owner;
    uint32_t quantity;
};

struct InventorySearch
{
    InventoryItem* item;
    InventoryCriteria* criteria;
};

struct InventoryResult
{
    void* reference;
    void* match;
    uint32_t status;
};

struct InventoryVisitor
{
    InventorySearch* search;
    InventoryResult* result;
};

void BGSInventoryItem_ForEachExtraList_3(InventorySearch* search, InventoryResult* result);

uint32_t lambda_d1d17f16_op_call(InventoryVisitor* visitor, const InventoryCandidate* candidate)
{
    uint32_t status = 1;
    if (candidate)
    {
        InventorySearch* search = visitor->search;
        InventoryItem* item = candidate->item;
        const uint32_t quantity = candidate->quantity;
        search->item = item;
        InventoryCriteria* criteria = search->criteria;
        if (criteria)
            criteria->quantity = quantity < status ? status : quantity;

        InventoryResult* result = visitor->result;
        BGSInventoryItem_ForEachExtraList_3(visitor->search, result);
        status = result->status;
    }
    return status;
}
}   // namespace f4m_140418db0

// @f4 0x140418e70
// <lambda_be24b7a490a1a42e2f5160351d55356f>::operator()   niobjectnet.h:127
namespace f4m_140418e80 {
struct MemoryManager;
struct BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BSXFlags* BSXFlags_ctor_2(void* storage);

BSXFlags* lambda_be24b7a4_op_call()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
    return storage ? BSXFlags_ctor_2(storage) : 0;
}
}   // namespace f4m_140418e80

// @f4 0x140418ed0
// <lambda_be24b7a490a1a42e2f5160351d55356f>::<helper_func_cdecl>   niobjectnet.h:127
namespace f4m_140418ee0 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor_2(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_be24b7a4()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor_2(storage);
    }
    return nullptr;
}
}   // namespace f4m_140418ee0

// @f4 0x140418f60
// <lambda_78193e8b5be37364e6f477ea2835835e>::operator()   tesobjectrefr.h:1015
namespace f4m_140418f70 {
extern "C" uint8_t BGSInventoryItem_ForEachExtraList_4(int64_t a1, int64_t *a2);

static inline void Help_1(uint64_t * slot, uint64_t form, uint32_t count, uint32_t result)
{
    int64_t node;
        *slot = form;
        node = (int64_t)slot[1];
        if (node != 0) {
            if (count < result)
                count = result;
            *(uint32_t *)(node + 0x20) = count;
        }
}

uint32_t lambda_78193e8b_op_call(int64_t *a1, int *a2)
{
    uint32_t result = 1;
    if (a2 != (int *)0x0) {
        {
          uint64_t form = *(uint64_t *)(a2 + 2);
          uint64_t *slot = (uint64_t *)*a1;
          {
            uint32_t count = (uint32_t)*a2;
            
            Help_1(slot, form, count, result);
          }
        }
        int64_t *item = (int64_t *)*a1;
        int64_t owner = a1[1];
        if (*((int64_t *)((int64_t *)(owner + 8))) == 0 || *((int64_t *)((int64_t *)(owner + 8))) == *item) {
            BGSInventoryItem_ForEachExtraList_4((int64_t)item, (((int64_t *)owner)));
        }
        result = (*(uint8_t *)(owner + 0x10) == 0);
    }
    return result;
}
}   // namespace f4m_140418f70

// @f4 0x140419000
// <lambda_d0eca7524bd4f51b826874015cd14ae7>::operator()   tesobjectrefr.h:1015
namespace f4m_140419010 {
struct StreamState {
    uint8_t unk00[0x20];
    uint32_t windowBits;
};

struct StreamHeader {
    void* buffer;
    StreamState* state;
};

struct StreamSource {
    uint32_t windowBits;
    uint32_t pad04;
    void* buffer;
};

struct StreamEngine {
    uint64_t unk00;
    uint64_t pending;
    StreamHeader* header;
    uint32_t used;
};

void BGSInventoryItem_ForEachStack(StreamHeader* header, StreamEngine* engine);

struct StreamPair {
    int32_t lambda_d0eca752_op_call(const StreamSource* source);

    StreamHeader* header;
    StreamEngine* engine;
};

// Resets the stream from source; returns whether nothing is pending.
int32_t StreamPair::lambda_d0eca752_op_call(const StreamSource* source) {
    int32_t result = 1;
    if (source) {
        StreamHeader* current = header;
        void* buffer = source->buffer;
        uint32_t bits = source->windowBits;
        current->buffer = buffer;
        if (current->state) {
            current->state->windowBits = bits < 1 ? 1 : bits;
        }
        StreamHeader* h = header;
        StreamEngine* e = engine;
        e->header = h;
        e->used = 0;
        BGSInventoryItem_ForEachStack(h, e);
        result = e->pending == 0;
    }
    return result;
}
}   // namespace f4m_140419010

// @f4 0x1404191d0
// <lambda_6f174649e5f7c0a9e480a86072962782>::operator()   tesobjectrefr.h:1015
namespace f4m_1404191e0 {
struct Form {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70();
    virtual uint32_t GetFlags();

    uint8_t pad8[0x12];
    uint8_t type;
};

struct Node {
    uint8_t pad0[0x20];
    uint32_t count;
};

struct Slot {
    Form* form;
    Node* node;
};

struct Src {
    uint32_t count;
    uint8_t pad4[0x4];
    Form* form;
};

struct Ctx {
    Slot* slot;
    uint32_t* out;
};

bool BGSInventoryItem_IsEquipped(Slot* a, int b);

uint32_t lambda_6f174649_op_call(Ctx* ctx, Src* src)
{
    if (src) {
        Slot* slot = ctx->slot;
        uint32_t count = src->count;
        slot->form = src->form;
        Node* node = slot->node;
        if (node) {
            if (count < 1)
                count = 1;
            node->count = count;
        }
        Slot* s = ctx->slot;
        uint32_t* out = ctx->out;
        if (s->form) {
            if (BGSInventoryItem_IsEquipped(s, 0)) {
                Form* form = s->form;
                uint32_t type = form->type;
                if (type != 0x22 && (uint32_t)(type - 0x2b) > 1) {
                    *out |= form->GetFlags();
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_1404191e0

// @f4 0x140419300
// <lambda_ee2581b69d6353af11fb82c26bec9ea8>::operator()   tesobjectrefr.h:1015
namespace f4m_140419310 {
struct ItemForm;
struct Inventory;
struct StackData;

struct ItemStack
{
    void* vtable;
    StackData* extraData;
    ItemStack* next;
    uint32_t stackId;
    uint32_t stackFlags;
    uint32_t count;
};

struct InventoryItem
{
    ItemForm* form;
    ItemStack* stack;

    void Set(ItemForm* itemForm, uint32_t count)
    {
        form = itemForm;
        if (stack)
        {
            stack->count = count < 1 ? 1 : count;
        }
    }
};

struct InventoryTarget
{
    bool includeFlaggedStacks;
    Inventory* inventory;
};

struct ItemVisitor
{
    InventoryItem* item;
    InventoryTarget* target;
};

struct ItemRecord
{
    uint32_t count;
    ItemForm* form;
};

bool BGSInventoryItem_IsEquipped(InventoryItem* item, uint32_t stackIndex);
void BGSInventoryList_AddItem(Inventory* inventory, InventoryItem* item);

uint32_t lambda_ee2581b6_op_call(ItemVisitor* visitor, const ItemRecord* record)
{
    if (record)
    {
        visitor->item->Set(record->form, record->count);
        InventoryTarget* target = visitor->target;
        InventoryItem* item = visitor->item;
        if (target->includeFlaggedStacks || !BGSInventoryItem_IsEquipped(item, 0))
        {
            BGSInventoryList_AddItem(target->inventory, item);
        }
    }
    return 1;
}
}   // namespace f4m_140419310

// @f4 0x140419400
// <lambda_e6747353a9bb301b928970f4b7bc34b8>::operator()   tesobjectrefr.h:1062
namespace f4m_140419410 {
// Linked entry with three type bits at +0x24.
struct ListNode {
    void* unk00;
    void* unk08;
    ListNode* next;  // +0x10
    void* unk18;
    uint32_t unk20;
    uint8_t flags;   // +0x24
};

// Keyed item holding a list of entries.
struct KeyedItem {
    void* key;
    ListNode* entries;  // +0x08
};

bool BGSInventoryItem_IsEquipped(KeyedItem* item, bool strict);

// Search state: the key, how many entries to skip (-1 = any) and whether a typed entry was found.
struct EntrySearch {
    void* key;
    int32_t skip;
    bool found;  // +0x0C
};

struct EntrySearchVisitor {
    EntrySearch* search;

    int lambda_e6747353_op_call(KeyedItem* item);
};

// Visits an item: for the searched key, walks its entries counting down skip, then records whether the entry is typed.
int EntrySearchVisitor::lambda_e6747353_op_call(KeyedItem* item) {
    if (BGSInventoryItem_IsEquipped(item, false)) {
        EntrySearch* state = search;
        int result = 1;
        if (item->key == state->key) {
            ListNode* node = item->entries;
            int last;
            do {
                if (!node)
                    break;
                int visit = 1;
                bool any = state->skip == -1;
                if (!any && state->skip != 0) {
                    --state->skip;
                } else {
                    state->found = (node->flags & 7) != 0;
                    if (state->found || !any)
                        visit = 0;
                }
                last = visit;
                node = node->next;
            } while (last == 1);
            result = 0;
        }
        return result;
    }
    return 1;
}
}   // namespace f4m_140419410

// @f4 0x1404194c0
// <lambda_3b7d2ebb9d0eeff36912ddcdb3bd6946>::operator()   tesobjectrefr.h:1015
namespace f4m_1404194d0 {
struct Arg1;
struct Object;
struct Type2_0;
struct Type3_8;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

struct Object
{
	Type2_0* p0;
	unsigned __int64 u8;
};

struct Type2_0
{
	unsigned __int64 u0;
	Type3_8* p8;
};

struct Type3_8
{
	char pad00[0x20];
	unsigned int u20;
};

void BGSInventoryItem_ForEachExtraList_5(Type2_0*, unsigned __int64, Type2_0*, unsigned int);

unsigned int lambda_3b7d2ebb_op_call(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	Type2_0* v0 = apThis->p0;
	unsigned int v1 = apArg1->u0;
	apThis->p0->u0 = apArg1->u8;
	Type3_8* v2 = v0->p8;
	unsigned int v3;
	v3 = v1;
	if (v2)
	{
	v2->u20 = v1 < 1 ? 1 : v1;
	v3 = v1 < 1 ? 1 : v1;
	}
	BGSInventoryItem_ForEachExtraList_5(apThis->p0, apThis->u8, v0, v3);
	return 1;
	}
	return 1;
}
}   // namespace f4m_1404194d0

// @f4 0x140419540
// <lambda_63fc9b834b1d800de286947d5b4937f8>::operator()   tesobjectrefr.h:1015
namespace f4m_140419550 {
// Real name: <lambda_63fc9b834b1d800de286947d5b4937f8>::operator()  // src: PC_PDB_2019 0x140419550
// Field and parameter names from the PDB 1.10.155 decompilation of TESObjectREFR.cpp.
// Copies the referenced form into the inventory item, clamps the stack count to at
// least one, and walks the item's extra lists when the two forms are identical.

struct StackData_140419550
{
    uint8_t pad[0x20];
    uint32_t uiCount;
};

struct InventoryItem_140419550
{
    void* pObject;
    StackData_140419550* spStackData;
};

struct FindRefFunctor_140419550
{
    struct RefData_140419550
    {
        uint8_t pad[0xe0];
        void* pObjectReference;
    }* rRef;
};

struct FindRefLambda_140419550
{
    InventoryItem_140419550* ritem;
    FindRefFunctor_140419550* arFunctor;
};

struct ContainerObject_140419550
{
    uint32_t i_count;
    uint8_t pad[4];
    void* pObj;
};

void BGSInventoryItem_ForEachExtraList(InventoryItem_140419550* item, FindRefFunctor_140419550* functor);

uint32_t lambda_63fc9b83_op_call(FindRefLambda_140419550* closure, ContainerObject_140419550* container)
{
    uint32_t result = 1;
    do
    {
        if (container == nullptr)
            break;

        InventoryItem_140419550* ritem = closure->ritem;
        void* form = container->pObj;
        uint32_t i_count = container->i_count;
        ritem->pObject = form;

        StackData_140419550* pPtr = ritem->spStackData;
        if (pPtr != nullptr)
        {
            if (i_count < 1)
                i_count = 1;
            pPtr->uiCount = i_count;
        }

        InventoryItem_140419550* current = closure->ritem;
        if (current->pObject == closure->arFunctor->rRef->pObjectReference)
        {
            BGSInventoryItem_ForEachExtraList(current, closure->arFunctor);
            result = 0;
        }
    } while (0);
    return result;
}
}   // namespace f4m_140419550

// @f4 0x1404196b0
// <lambda_4f4978655a72825868d3f85335258ba1>::operator()   tesobjectrefr.h:1062
namespace f4m_1404196c0 {
bool HasIndexedStackActivity(const void* stack, uint32_t index);

struct Node_1404196c0
{
    char pad00[0x10];
    Node_1404196c0* next;       // 0x10
    char pad18[0x24 - 0x18];
    uint32_t flags;             // 0x24
};

struct Entry_1404196c0
{
    void* key;                  // 0x00
    Node_1404196c0* node;       // 0x08
};

struct Search_1404196c0
{
    void* key;                  // 0x00
    uint32_t index;             // 0x08
    uint32_t counter;           // 0x0c
};

struct Visitor_1404196c0
{
    Search_1404196c0* search;   // 0x00

    int lambda_4f497865_op_call(Entry_1404196c0* entry);
};

int Visitor_1404196c0::lambda_4f497865_op_call(Entry_1404196c0* entry)
{
    if (HasIndexedStackActivity(entry, 0)) {
        Search_1404196c0* s = search;
        int result = 1;
        if (entry->key == s->key) {
            Node_1404196c0* node = entry->node;
            do {
                if (!node) break;
                if (node->flags & 7)
                    s->index = s->counter;
                else
                    ++s->counter;
                node = node->next;
            } while (s->index == 0xffffffff);
            result = 0;
        }
        return result;
    }
    return 1;
}
}   // namespace f4m_1404196c0

// @f4 0x14041ab40
// BSTArray<unsigned int,BSScrapArrayAllocator>::CopyTo<unsigned int,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:166
namespace f4m_14041ab50 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t QCapacity() const { return uiFlags & 0x7fffffff; }
    void* QBuffer() { return (uiFlags & 0x80000000) ? static_cast<void*>(LocalBuffer) : pHeapBuffer; }

    uint32_t uiFlags;                  // +00, capacity in bits 0-30, bit 31: the local buffer is in use
    union
    {
        void* pHeapBuffer;
        char LocalBuffer[N];
    };                                 // +08
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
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

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14041ab50
template <>
template <>
bool BSTArray<unsigned int, BSScrapArrayAllocator>::CopyTo<unsigned int, BSTSmallArrayHeapAllocator<16> >(BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(&arDestArray), uiCapacity, size, sizeof(unsigned int))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this) {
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
}   // namespace f4m_14041ab50

// @f4 0x14041b540
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_1f41b6ff4112f9235db35298d703d734> >   bstarray.h:712
namespace f4m_14041b550 {
struct Inner_14041b550;

struct Form_14041b550
{
    char pad00[0x1a];
    uint8_t formType;                 // 0x1a
    char pad1b[0x2a8 - 0x1b];
    uint32_t flags;                   // 0x2a8
    char pad2ac[0x2e0 - 0x2ac];
    Inner_14041b550* inner;           // 0x2e0

    bool IsFlagged() const { return (flags >> 19) & 1; }
};

struct Args_14041b550
{
    void* a;                          // 0x00
    void* b;                          // 0x08
};

void Attachment_Mod_Queue(Inner_14041b550* inner, void* a, void* b, uint32_t c);

struct Entry_14041b550
{
    Form_14041b550* form;             // 0x00
    void* extra;                      // 0x08
};

struct Holder_14041b550
{
    Entry_14041b550* data;            // 0x00
    char pad08[8];
    uint32_t size;                    // 0x10

    Entry_14041b550* begin() const { return size == 0 ? 0 : data; }
    Entry_14041b550* end() const { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_12(Args_14041b550* args);
};

int Holder_14041b550::BSTArray_ForEach_12(Args_14041b550* args)
{
    Entry_14041b550* it = begin();
    Entry_14041b550* last = end();
    for (; it != last; ++it)
    {
        Form_14041b550* form = it->form;
        if (form->formType == 0x2b && form->IsFlagged() && form->inner)
            Attachment_Mod_Queue(form->inner, args->a, args->b, 0);
    }
    return 1;
}
}   // namespace f4m_14041b550

// @f4 0x14041b920
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_4f4978655a72825868d3f85335258ba1> >   bstarray.h:712
namespace f4m_14041b930 {
class TESBoundObject;

// One stack of an inventory item.  src: modding community (BGSInventoryItem::Stack layout)
struct InventoryStack {
    enum { EquipStateMask = 7 };

    bool IsEquipped() const { return (flags & EquipStateMask) != 0; }

    uint64_t unk00;
    uint64_t unk08;
    InventoryStack* nextStack;
    uint64_t unk18;
    uint32_t count;
    uint32_t flags;
};

// An object in an inventory with its stacks.  src: modding community
struct BGSInventoryItem {
    bool BGSInventoryItem_IsEquipped(uint32_t unk) const;

    TESBoundObject* object;
    InventoryStack* stackData;
};

// What the search looks for and what it has found so far.
struct EquippedStackSearch {
    TESBoundObject* object;
    int32_t equippedIndex;
    int32_t stackIndex;
};

// Finds the first equipped stack of the searched object and stops the walk at that object.
struct FindEquippedStack {
    uint32_t operator()(const BGSInventoryItem& item) const
    {
        if (!item.BGSInventoryItem_IsEquipped(0)) {
            return 1;
        }
        EquippedStackSearch& state = *search;
        uint32_t result = 1;
        if (item.object == state.object) {
            InventoryStack* stack = item.stackData;
            do {
                if (!stack) {
                    break;
                }
                if (stack->IsEquipped()) {
                    state.equippedIndex = state.stackIndex;
                } else {
                    ++state.stackIndex;
                }
                stack = stack->nextStack;
            } while (state.equippedIndex == -1);
            result = 0;
        }
        return result;
    }

    EquippedStackSearch* search;
};

// The items of an inventory, laid out as the engine's dynamic array.
struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    BGSInventoryItem* begin() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data); }
    BGSInventoryItem* end() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data) + size; }

    uint32_t BSTArray_ForEach(FindEquippedStack& functor);
};

// Calls the functor for each item until it answers something other than 1 (go on); returns the last answer.
uint32_t InventoryItemArray::BSTArray_ForEach(FindEquippedStack& functor)
{
    uint32_t result = 1;
    BGSInventoryItem* item = begin();
    BGSInventoryItem* last = end();
    for (; item != last; ++item) {
        result = functor(*item);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14041b930

// @f4 0x14041ba30
// BSTArray<TESBoundObject *,BSTArrayHeapAllocator>::ForEach<<lambda_6ec201c2adb406eeed91e54e5ad0562b> >   bstarray.h:700
namespace f4m_14041ba40 {
struct Item;
struct Context;

uint32_t lambda_6ec201c2_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_16(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_6ec201c2_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_14041ba40

// @f4 0x14041bee0
// BGSInventoryList::ForEach<<lambda_a78055089c67cdf6e0f079eb229689cc> >   bgsinventorylist.h:151
namespace f4m_14041bfc0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041bfc0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock14041bfc0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock14041bfc0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041bfc0 {
    explicit ReadLockGuard14041bfc0(ReadWriteLock14041bfc0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard14041bfc0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock14041bfc0* lock;
};

struct Collection14041bfc0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041bfc0 lock;  // 78

    void BGSInventoryList_ForEach_8(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_18(void* items, void* argument) throw();

// Run BSTArray_ForEach_18 on the items under the read lock.
void Collection14041bfc0::BGSInventoryList_ForEach_8(void* argument)
{
    ReadLockGuard14041bfc0 guard(&lock);
    BSTArray_ForEach_18(items, argument);
}
}   // namespace f4m_14041bfc0

// @f4 0x14041bf30
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_aa46ac5a19399fc874b078246864fa45> >   bstarray.h:712
namespace f4m_14041c010 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESBoundObject : public TESForm {};
class BGSKeyword;
class BGSKeywordForm {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm*);
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

class BGSInventoryItem {
public:
    class Stack;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class BSScrapArrayAllocator;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* entry) : pEntry(entry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
    private:
        const T* pEntry;
    };

    const_iterator begin() const {
        if (!size) return const_iterator(0);
        return const_iterator(static_cast<const T*>(this->data));
    }
    const_iterator end() const {
        if (!size) return const_iterator(0);
        return const_iterator(static_cast<const T*>(this->data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

typedef BSTArray<unsigned int, BSScrapArrayAllocator> StackIndices;

// Capture names inferred from the stack visitor's keyword and inventory value checks.
struct lambda_aac15f3f0eb51315cf55832b00da3185 {
    const BGSInventoryItem& item;
    const BGSKeyword*& excludedKeyword;
    BGSKeywordForm*& keywordForm;
    const BGSInventoryItem*& bestItem;
    int& bestValue;
    StackIndices& indices;
    unsigned int& stackIndex;
};

BSContainer::ForEachResult BGSInventoryItem_ForEachStack_2(const BGSInventoryItem* item,
    const lambda_aac15f3f0eb51315cf55832b00da3185& functor);

struct lambda_aa46ac5a19399fc874b078246864fa45 {
    const BGSKeyword*& excludedKeyword;
    const BGSInventoryItem*& bestItem;
    int& bestValue;
    StackIndices& indices;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) const {
        unsigned int stackIndex = 0;
        BGSKeywordForm* keywordForm = BGSKeywordForm::GetFormAsKeywordForm(item.pObject);
        lambda_aac15f3f0eb51315cf55832b00da3185 visit = {
            item, excludedKeyword, keywordForm, bestItem, bestValue, indices, stackIndex
        };
        BGSInventoryItem_ForEachStack_2(&item, visit);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x14041c010
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor) const {
    const_iterator item = begin();
    const_iterator last = end();
    for (; item != last; ++item) {
        if (functor(*item) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult
BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(const lambda_aa46ac5a19399fc874b078246864fa45&) const;
}   // namespace f4m_14041c010

// @f4 0x14041bff0
// BGSInventoryList::ForEach<<lambda_aa46ac5a19399fc874b078246864fa45> >   bgsinventorylist.h:151
namespace f4m_14041c0d0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041c0d0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock14041c0d0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock14041c0d0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041c0d0 {
    explicit ReadLockGuard14041c0d0(ReadWriteLock14041c0d0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard14041c0d0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock14041c0d0* lock;
};

struct Collection14041c0d0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041c0d0 lock;  // 78

    void BGSInventoryList_ForEach_9(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_19(void* items, void* argument) throw();

// Run BSTArray_ForEach_19 on the items under the read lock.
void Collection14041c0d0::BGSInventoryList_ForEach_9(void* argument)
{
    ReadLockGuard14041c0d0 guard(&lock);
    BSTArray_ForEach_19(items, argument);
}
}   // namespace f4m_14041c0d0

// @f4 0x14041c040
// BSTArray<unsigned int,BSScrapArrayAllocator>::ForEach<<lambda_ba60dd45fae09928755640c7d2f56c60> >   bstarray.h:700
namespace f4m_14041c120 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class ExtraDataList {
public:
    bool CompareListForUI(const ExtraDataList& arOther) const;
};

template <class T>
class BSTSmartPointer {
public:
    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        BSTSmartPointer<ExtraDataList> spExtra;   // 18
    };
    const Stack* GetStackAt(uint32_t auiIndex) const;
};

class ScrapHeap;

class BSScrapArrayAllocator {
public:
    ScrapHeap* pHeap;        // 00
    void* pBuffer;           // 08
    uint32_t uiBufferSize;   // 10
};

// The functor of the stack search: flags whether the stack at an index differs from the reference stack.
struct FindDifferentStackFunctor {
    BSContainer::ForEachResult operator()(const uint32_t& auiIndex) const {
        const BGSInventoryItem::Stack* pStack = pItem->GetStackAt(auiIndex);
        *pbDifferent = pStack && !pReference->spExtra->CompareListForUI(*pStack->spExtra);
        return *pbDifferent ? BSContainer::kContinue : BSContainer::kStop;
    }
    const BGSInventoryItem* pItem;             // 00
    bool* pbDifferent;                         // 08
    const BGSInventoryItem::Stack* pReference; // 10
};

class ScrapIndexArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    class iterator {
    public:
        explicit iterator(uint32_t* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        uint32_t& operator*() const { return *pItem; }
        uint32_t* pItem;
    };
    iterator begin() const { return iterator(size == 0 ? 0 : static_cast<uint32_t*>(pBuffer)); }
    iterator end() const { return iterator(size == 0 ? 0 : static_cast<uint32_t*>(pBuffer) + size); }

    BSContainer::ForEachResult BSTArray_ForEach_6(const FindDifferentStackFunctor& arFunctor) const;
};

BSContainer::ForEachResult ScrapIndexArray::BSTArray_ForEach_6(const FindDifferentStackFunctor& arFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        eResult = arFunctor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_14041c120

// @f4 0x14041c180
// BGSInventoryList::ForEach<<lambda_c68653e89c518e8054d2831584be46f5> >   bgsinventorylist.h:151
namespace f4m_14041c260 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041c260 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock14041c260* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock14041c260* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041c260 {
    explicit ReadLockGuard14041c260(ReadWriteLock14041c260* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard14041c260() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock14041c260* lock;
};

struct Collection14041c260 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041c260 lock;  // 78

    void BGSInventoryList_ForEach_10(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_20(void* items, void* argument) throw();

// Run BSTArray_ForEach_20 on the items under the read lock.
void Collection14041c260::BGSInventoryList_ForEach_10(void* argument)
{
    ReadLockGuard14041c260 guard(&lock);
    BSTArray_ForEach_20(items, argument);
}
}   // namespace f4m_14041c260

// @f4 0x14041c350
// BGSInventoryList::ForEach<<lambda_dbe25038ca64033784a5dbde539d0820> >   bgsinventorylist.h:151
namespace f4m_14041c430 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041c430 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock14041c430* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock14041c430* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041c430 {
    explicit ReadLockGuard14041c430(ReadWriteLock14041c430* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard14041c430() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock14041c430* lock;
};

struct Collection14041c430 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041c430 lock;  // 78

    void BGSInventoryList_ForEach_11(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_21(void* items, void* argument) throw();

// Run BSTArray_ForEach_21 on the items under the read lock.
void Collection14041c430::BGSInventoryList_ForEach_11(void* argument)
{
    ReadLockGuard14041c430 guard(&lock);
    BSTArray_ForEach_21(items, argument);
}
}   // namespace f4m_14041c430

// @f4 0x14041c430
// BGSInventoryList::ForEach<<lambda_e2729010aaf88e36bab4f5dd67046651> >   bgsinventorylist.h:151
namespace f4m_14041c510 {
struct ReadWriteLock
{
    uint32_t writerThread;
    uint32_t state;
};

struct RegistryArray
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;
    void* allocator;
};

struct Registry
{
    RegistryArray active;
    RegistryArray pending;
    void* context;
    void* owner;
    uint64_t generation;
    RegistryArray records;
    ReadWriteLock recordsLock;
};

struct Visitor;

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);
int BSTArray_ForEach_22(RegistryArray* records, Visitor* visitor);

struct ReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* readLock)
    {
        lock = readLock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

void BGSInventoryList_ForEach_12(Registry* registry, Visitor* visitor)
{
    ReadScope scope;
    scope.Enter(&registry->recordsLock);
    BSTArray_ForEach_22(&registry->records, visitor);
    scope.Leave();
}
}   // namespace f4m_14041c510

// @f4 0x14041c5d0
// BGSInventoryList::ForEach<<lambda_e4ebf25ccb70606ab187f0b48d386081> >   bgsinventorylist.h:151
namespace f4m_14041c5e0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041c5e0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock14041c5e0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock14041c5e0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041c5e0 {
    explicit ReadLockGuard14041c5e0(ReadWriteLock14041c5e0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard14041c5e0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock14041c5e0* lock;
};

struct Collection14041c5e0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041c5e0 lock;  // 78

    void BGSInventoryList_ForEach_13(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_23(void* items, void* argument) throw();

// Run BSTArray_ForEach_23 on the items under the read lock.
void Collection14041c5e0::BGSInventoryList_ForEach_13(void* argument)
{
    ReadLockGuard14041c5e0 guard(&lock);
    BSTArray_ForEach_23(items, argument);
}
}   // namespace f4m_14041c5e0

// @f4 0x14041c620
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_e6747353a9bb301b928970f4b7bc34b8> >   bstarray.h:712
namespace f4m_14041c630 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t lambda_e6747353_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_24(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_e6747353_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14041c630

// @f4 0x14041c690
// BGSInventoryList::ForEach<<lambda_e6747353a9bb301b928970f4b7bc34b8> >   bgsinventorylist.h:151
namespace f4m_14041c6a0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041c6a0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock14041c6a0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock14041c6a0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041c6a0 {
    explicit ReadLockGuard14041c6a0(ReadWriteLock14041c6a0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard14041c6a0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock14041c6a0* lock;
};

struct Collection14041c6a0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041c6a0 lock;  // 78

    void BGSInventoryList_ForEach_14(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_24(void* items, void* argument) throw();

// Run BSTArray_ForEach_24 on the items under the read lock.
void Collection14041c6a0::BGSInventoryList_ForEach_14(void* argument)
{
    ReadLockGuard14041c6a0 guard(&lock);
    BSTArray_ForEach_24(items, argument);
}
}   // namespace f4m_14041c6a0

// @f4 0x14041c7c0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<CollectUsedUniqueIDsVisitor>   bstarray.h:688
namespace f4m_14041c7d0 {
// One 0x10-byte element of the array.  src: reasoned name
struct Element {
    uint8_t m_pad00[0x10];
};

// The array: the data pointer at +0x00 and the count at +0x10.
// src: reasoned name
struct ElementArray {
    Element* m_pData;      // +0x00
    uint8_t m_pad08[0x08]; // +0x08
    uint32_t m_uiCount;    // +0x10
};

// Applies the visitor to one element.  src: reasoned name
extern "C" void BGSInventoryItem_ForEachExtraList_5(Element* pElement, void* pArg);

// Visits every element and returns true.  src: reasoned name
int32_t BSTArray_ForEach_27(ElementArray* pArray, void* pArg)
{
    Element* pEnd = NULL;
    Element* pBegin = NULL;

    if (pArray->m_uiCount != 0)
        pBegin = pArray->m_pData;
    if (pArray->m_uiCount != 0)
        pEnd = pArray->m_pData + pArray->m_uiCount;

    for (Element* p = pBegin; p != pEnd; ++p)
        BGSInventoryItem_ForEachExtraList_5(p, pArg);

    return true;
}
}   // namespace f4m_14041c7d0

// @f4 0x14041c8b0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<CopyToListFunctor>   bstarray.h:688
namespace f4m_14041c8c0 {
// One entry of the list.
struct Entry {
    uint64_t storage[2];
};

struct Collector;
bool BGSInventoryItem_IsEquipped(Entry* entry, uint32_t flags);
void BGSInventoryList_AddItem(Collector* collector, Entry* entry);

// What decides which entries are collected, and where they go.
struct CollectRequest {
    bool includeAll;
    Collector* collector;
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    Entry* begin()
    {
        Entry* result = 0;
        if (size) {
            result = static_cast<Entry*>(data);
        }
        return result;
    }
    Entry* end()
    {
        Entry* result = 0;
        if (size) {
            result = static_cast<Entry*>(data) + size;
        }
        return result;
    }

    uint32_t BSTArray_ForEach_28(CollectRequest* request);
};

// Gives the collector every entry, or only those BGSInventoryItem_IsEquipped rejects when not all are asked for.
uint32_t EntryArray::BSTArray_ForEach_28(CollectRequest* request)
{
    Entry* entry = begin();
    Entry* last = end();
    for (; entry != last; ++entry) {
        if (request->includeAll || !BGSInventoryItem_IsEquipped(entry, 0)) {
            BGSInventoryList_AddItem(request->collector, entry);
        }
    }
    return 1;
}
}   // namespace f4m_14041c8c0

// @f4 0x14041cb80
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<TESObjectREFR::FindLeveledItemObjectFunctor>   bstarray.h:688
namespace f4m_14041cb90 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

class TESBoundObject;
class ExtraDataList;

// src: PC_PDB_2019 (class and member names).  Reasoned layout of a stack.
class BGSInventoryItem {
public:
    class Stack {
    public:
        enum {
            kFlag_EquippedMask = 7
        };

        bool IsEquippedInSlot(unsigned int auiSlot) const { return (usFlags & (1 << auiSlot)) != 0; }

        uint8_t unk00[0x10];
        Stack* pNextStack;
        ExtraDataList* pExtra;
        unsigned int uiCount;
        uint16_t usFlags;
    };

    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    unsigned int GetExtraLevelItemFormID() const;
};

class TESObjectREFR {
public:
    // src: PC_PDB_2019 (class and field names)
    class FindLeveledItemObjectFunctor {
    public:
        BSContainer::ForEachResult VisitStack(const BGSInventoryItem::Stack& arStack)
        {
            if (arStack.pExtra->GetExtraLevelItemFormID() == iLevItemFormID) {
                pFoundObj = pCurrentItem->pObject;
                uiCount = arStack.uiCount;
                return BSContainer::Stop;
            }
            ++uiStackID;
            pFoundObj = nullptr;
            uiCount = 0;
            return BSContainer::Continue;
        }

        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
        {
            pCurrentItem = &arItem;
            uiStackID = 0;
            BSContainer::ForEachResult eStackResult = BSContainer::Continue;
            BGSInventoryItem::Stack* pStack = arItem.pStackData;
            while (eStackResult == BSContainer::Continue) {
                if (!pStack) {
                    break;
                }
                eStackResult = VisitStack(*pStack);
                pStack = pStack->pNextStack;
            }
            return pFoundObj ? BSContainer::Stop : BSContainer::Continue;
        }

        unsigned int iLevItemFormID;
        TESBoundObject* pFoundObj;
        const BGSInventoryItem* pCurrentItem;
        unsigned int uiStackID;
        unsigned int uiCount;
    };
};

// src: PC_PDB_2019 0x14041cb90
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    auto current = begin();
    const auto last = end();
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
        ++current;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(TESObjectREFR::FindLeveledItemObjectFunctor&) const;
}   // namespace f4m_14041cb90

// @f4 0x14041cca0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<FindOutfitFunctor>   bstarray.h:688
namespace f4m_14041ccb0 {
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

// A form.  src: RTTI
class TESForm;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<FindOutfitFunctor>  // src: modding community (Buffout 4 PDB)
    void BGSInventoryItem_ForEachExtraList_4(struct FindOutfitFunctor& functor);

    TESForm* object;
    void* stacks;
};

// Finds an outfit item in the extra data of the items (of one object when one is given).  src: modding community
// (Buffout 4 PDB, name); layout src: reasoned
struct FindOutfitFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if (!object || object == item.object) {
            item.BGSInventoryItem_ForEachExtraList_4(*this);
        }
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    uint8_t pad00[0x8];
    TESForm* object;  // src: reasoned (+0x8)
    bool found;       // src: reasoned (+0x10)
};


// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindOutfitFunctor>(FindOutfitFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14041ccb0

// @f4 0x14041cd80
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<TESObjectREFR::FindRefFunctor>   bstarray.h:688
namespace f4m_14041cd90 {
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

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t formID;  // src: modding community (TESForm, +0x14)
};

// A reference.  src: RTTI
class TESObjectREFR {
public:
    struct FindRefFunctor;

    uint8_t pad000[0xe0];
    TESForm* baseObject;  // src: modding community (TESObjectREFR, +0xe0)
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<TESObjectREFR::FindRefFunctor>  // src: modding community (Buffout 4 PDB)
    void BGSInventoryItem_ForEachExtraList(TESObjectREFR::FindRefFunctor& functor);

    TESForm* object;
    void* stacks;
};

// Finds the inventory item of a reference's base object, and looks in its extra data.  src: modding community (Buffout
// 4 PDB, name); layout src: reasoned
struct TESObjectREFR::FindRefFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (item.object == ref->baseObject) {
            item.BGSInventoryItem_ForEachExtraList(*this);
            result = BSContainer::kStop;
        }
        return result;
    }

    TESObjectREFR* ref;
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<TESObjectREFR::FindRefFunctor>(TESObjectREFR::FindRefFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14041cd90

// @f4 0x14041ce70
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<FindTextDataFunctor>   bstarray.h:688
namespace f4m_14041ce80 {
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

// A form.  src: RTTI
class TESForm;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<FindTextDataFunctor>  // src: modding community (Buffout 4 PDB)
    void BGSInventoryItem_ForEachExtraList_3(struct FindTextDataFunctor& functor);

    TESForm* object;
    void* stacks;
};

// Finds the text data of an item in its extra data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct FindTextDataFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        item.BGSInventoryItem_ForEachExtraList_3(*this);
        return result;
    }

    uint8_t pad00[0x10];
    BSContainer::ForEachResult result;  // src: reasoned (+0x10)
};


// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindTextDataFunctor>(FindTextDataFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14041ce80

// @f4 0x14041d300
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<GetWornMaskVisitor>   bstarray.h:688
namespace f4m_14041d310 {
struct Form;
struct InventoryStack;

typedef uint32_t (*GetSlotMask)(const Form* form);

struct Form
{
    const GetSlotMask* virtualMethods;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t inGameFlags;
    uint8_t type;

    uint32_t GetFilledSlots() const
    {
        const size_t getFilledSlotsIndex = 0x47;
        return virtualMethods[getFilledSlotsIndex](this);
    }
};

struct InventoryItem
{
    Form* form;
    InventoryStack* stacks;
};

struct InventoryItems
{
    InventoryItem* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    InventoryItem* At(uint32_t index) const
    {
        InventoryItem* item = 0;
        if (count)
            item = entries + index;
        return item;
    }
};

bool BGSInventoryItem_IsEquipped(const InventoryItem* item, uint32_t stackIndex);

uint32_t BSTArray_ForEach_39(const InventoryItems* inventory, uint32_t* slotMask)
{
    const uint8_t light = 0x22;
    const uint8_t weapon = 0x2B;
    const uint8_t ammo = 0x2C;

    InventoryItem* item = inventory->At(0);
    InventoryItem* end = inventory->At(inventory->count);
    for (; item != end; ++item)
    {
        if (!item->form || !BGSInventoryItem_IsEquipped(item, 0))
            continue;

        Form* form = item->form;
        const uint32_t type = form->type;
        if (type != light && type - weapon > ammo - weapon)
            *slotMask |= form->GetFilledSlots();
    }
    return 1;
}
}   // namespace f4m_14041d310

// @f4 0x14041d540
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<HasQuestObjectFunctor>   bstarray.h:688
namespace f4m_14041d550 {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

class TESBoundObject;
class ExtraDataList {
public:
    bool HasQuestObjectAlias() const;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        uint8_t storage[0x10];
        Stack* nextStack;
        ExtraDataList* extra;
    };

    TESBoundObject* object;
    Stack* stackData;
};

class HasQuestObjectFunctor {
public:
    bool bFound;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& item)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        const BGSInventoryItem::Stack* stack = item.stackData;
        while (result == BSContainer::Continue && stack) {
            result = BSContainer::Continue;
            if (stack->extra->HasQuestObjectAlias()) {
                bFound = true;
                result = BSContainer::Stop;
            }
            stack = stack->nextStack;
        }
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }
};

template<class T> class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* p) : current(p) {}
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
private:
    T* current;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    template<class F> BSContainer::ForEachResult ForEach(F& functor) const;
};

// src: PC_PDB_2019 0x14041d550
template<class T, class Allocator> template<class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(HasQuestObjectFunctor&) const;
}   // namespace f4m_14041d550

// @f4 0x14041d650
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<InitWornFunctor>   bstarray.h:688
namespace f4m_14041d660 {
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

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;  // src: modding community (TESForm, +0x1a)
};

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject : public TESForm {
};

// src: RTTI
class TESAmmo : public TESBoundObject {
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kARMO = 0x1d,
    kLIGH = 0x22,
    kWEAP = 0x2b,
    kAMMO = 0x2c
};

struct InitWornFunctor;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachStack<InitWornFunctor>  // src: modding community (Buffout 4 PDB)
    void BGSInventoryItem_ForEachStack_4(InitWornFunctor& functor);

    TESBoundObject* object;
    void* stacks;
};

// The parts an actor wears.  src: RTTI
class BipedAnim {
public:
    // BipedAnim::SetBipedAmmo  // src: modding community (Buffout 4 PDB)
    void BipedAnim_SetBipedAmmo(TESAmmo* ammo);
};

// Sets up the worn items of an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct InitWornFunctor {
    // InitWornFunctor::ItemQualifies  // src: modding community (Buffout 4 PDB)
    bool InitWornFunctor_ItemQualifies(BGSInventoryItem& item);

    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if (InitWornFunctor_ItemQualifies(item)) {
            ammoSet = false;
            object = item.object;
            if (object) {
                switch (object->formType) {
                case kARMO:
                case kLIGH:
                case kWEAP:
                    formType = object->formType;
                    item.BGSInventoryItem_ForEachStack_4(*this);
                    break;
                case kAMMO:
                    (*biped)->BipedAnim_SetBipedAmmo(static_cast<TESAmmo*>(object));
                    ammoSet = true;
                    break;
                }
            }
        }
        return BSContainer::kContinue;
    }

    uint8_t pad00[0x8];
    BipedAnim** biped;        // src: reasoned (+0x8)
    uint8_t pad10[0x4];
    uint32_t formType;        // src: reasoned (+0x14)
    TESBoundObject* object;   // src: reasoned (+0x18)
    uint8_t pad20[0x1];
    bool ammoSet;             // src: reasoned (+0x21)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<InitWornFunctor>(InitWornFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14041d660

// @f4 0x14041db90
// BipedAnim::ForEachBipedObject<<lambda_5e79b1553a45c1fa9891383d6d7f80ee> >   bipedanim.h:189
namespace f4m_14041dba0 {
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> class BSTSmartPointer {
public:
    T* pPtr;
};
template <class TObject>
class NiPointer
{
public:
    NiPointer(TObject& object) : m_pObject(&object) { m_pObject = Acquire(object); }
    static TObject* Acquire(TObject& object)
    {
        object.IncRefCount();
        return &object;
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
private:
    TObject* m_pObject;
};

class TESForm;
class NiTimeController;
class NiExtraDataContainer;

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiNode;

class NiAVObject : public NiObjectNET
{
public:
    NiNode* GetParent() { return m_pkParent; }
    const NiNode* GetParent() const { return m_pkParent; }

    NiNode* m_pkParent;

};

class NiNode : public NiAVObject
{
};

class TBO_InstanceData;
class WeaponAnimationGraphManagerHolder;
class ModelReferenceEffect;
class BGSObjectInstanceExtra;
class TESObjectARMA;
class TESModel;
class BGSTextureSet;

class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

namespace BSModelDB
{
    class HandleList;

    class HandleListHead
    {
    public:
        HandleList* pHead;
    };
}

struct BIPOBJECT
{
    BGSObjectInstance Parent;
    BGSObjectInstanceExtra* pModExtra;
    TESObjectARMA* pArmorAddon;
    TESModel* pPart;
    BGSTextureSet* pSkinTexture;
    NiPointer<NiAVObject> spPartClone;
    BSModelDB::HandleListHead HandleList;
    BSTSmartPointer<WeaponAnimationGraphManagerHolder, BSTSmartPointerIntrusiveRefCount> spObjectGraphManager;
    NiPointer<ModelReferenceEffect> spHitEffect;
    bool bSkinned;
};

typedef NiPointer<NiAVObject> ParentBonePointer;

struct ObjectPage
{
    ParentBonePointer entries[32];
    ObjectPage* next;
};

struct ObjectIterator
{
    ParentBonePointer* position;
    ObjectPage* page;

};

struct ParentBoneArena
{
    class ScrapHeap* allocator;
    ObjectPage* firstPage;
    ObjectPage** tailLink;
    ObjectPage* lastPage;
    ObjectPage* freePages;
    ParentBonePointer* end;
    ParentBonePointer* begin;
    uint32_t size;

    ParentBonePointer* EndPosition() const
    {
        ParentBonePointer* position = end;
        if (lastPage && position >= lastPage->entries + 32 && lastPage->next)
            position = lastPage->next->entries;
        return position;
    }

};

void* BSTObjectArena_Reserve(ParentBoneArena* arena);

struct CullBoneHelperVisit {
    ParentBoneArena& parentBones;
};

class TESObjectREFR;
class BipedAnim : public BSIntrusiveRefCounted {
public:
    void BipedAnim_ForEachBipedObject(const CullBoneHelperVisit& visitor) const;
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hActorRef;
};

void BipedAnim::BipedAnim_ForEachBipedObject(const CullBoneHelperVisit& visitor) const
{
    for (unsigned int i = 0; i < 44; ++i)
    {
        const BIPOBJECT& slot = object[i];
        if (slot.spPartClone.getPtr() && slot.spPartClone->GetParent())
        {
            NiAVObject* parent = slot.spPartClone->GetParent();
            parent->IncRefCount();
            ParentBoneArena& parents = visitor.parentBones;
            int foundIndex = -1;
            int index = 0;
            ObjectIterator front;
            ObjectIterator back;
            const ObjectIterator* first;
            if (parents.begin == parents.end)
            {
                back.position = parents.EndPosition();
                back.page = 0;
                first = &back;
            }
            else
            {
                ObjectPage* page = parents.firstPage;
                front.position = page ? parents.begin : 0;
                front.page = page;
                first = &front;
            }
            ParentBonePointer* position = first->position;
            ObjectPage* page = first->page;
            ParentBonePointer* limit = parents.EndPosition();
            while (position != limit)
            {
                if (position->getPtr() == parent)
                {
                    foundIndex = index;
                    break;
                }
                ParentBonePointer* pageEnd = page->entries + 32;
                ++position;
                ++index;
                if (position >= pageEnd)
                {
                    page = page->next;
                    if (page)
                        position = page->entries;
                }
            }
            if (foundIndex == -1)
            {
                void* storage = BSTObjectArena_Reserve(&parents);
                if (storage)
                    new (storage) NiPointer<NiAVObject>(*parent);
            }
            parent->DecRefCount();
        }
    }
}
}   // namespace f4m_14041dba0

// @f4 0x14041e1c0
// TESContainer::ForEachContainerObject<<lambda_3b7d2ebb9d0eeff36912ddcdb3bd6946> >   tescontainer.h:183
namespace f4m_14041e260 {
extern "C" void BGSInventoryItem_ForEachExtraList_5(void* a, void* b);

struct Cls_14041e260 {
    uint8_t unk00[8];
    void** data;
    uint32_t count;
    uint32_t unk14;
};

struct Node_14041e260 {
    uint32_t unk00;
    uint8_t unk04[4];
    void* unk08;
};

struct List_14041e260 {
    void* head;
    void* unk08;
};

struct Item_14041e260 {
    uint8_t unk00[0x20];
    uint32_t unk20;
};

extern "C" uint32_t TESContainer_ForEachContainerObject_6(Cls_14041e260* self, List_14041e260* list)
{
    uint32_t ebx = 0;
    uint32_t ebp = 1;
    if (self->count > ebx) {
        do {
            Node_14041e260* node = static_cast<Node_14041e260*>(self->data[ebx]);
            if (node != nullptr) {
                void* rcx = list->head;
                uint32_t edx = node->unk00;
                void* rax = node->unk08;
                void* r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 8);
                *reinterpret_cast<void**>(rcx) = rax;
                if (r8 != nullptr) {
                    if (edx < ebp) {
                        edx = ebp;
                    }
                    reinterpret_cast<Item_14041e260*>(r8)->unk20 = edx;
                }
                BGSInventoryItem_ForEachExtraList_5(list->head, list->unk08);
            }
            ++ebx;
        } while (ebx < self->count);
        return ebp;
    }
    return 1;
}
}   // namespace f4m_14041e260

// @f4 0x14041e250
// TESContainer::ForEachContainerObject<<lambda_63fc9b834b1d800de286947d5b4937f8> >   tescontainer.h:183
namespace f4m_14041e2f0 {
namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP = 0,
        FOR_EACH_CONTINUE = 1
    };
}

struct ContainerObject_14041e2f0
{
    uint32_t count;
    uint32_t pad04;
    void* item;
};

struct BGSInventoryStack_14041e2f0
{
    uint8_t unk00[0x20];
    uint32_t count;
};

struct BGSInventoryItem_14041e2f0
{
    void* object;
    BGSInventoryStack_14041e2f0* stackData;
};

struct TESBoundObject_14041e2f0
{
    uint8_t unk00[0xe0];
    void* form;
};

struct FindRefFunctor_14041e2f0
{
    TESBoundObject_14041e2f0* ref;
};

BSContainer::ForEachResult BGSInventoryItem_ForEachExtraList(BGSInventoryItem_14041e2f0* item, FindRefFunctor_14041e2f0* functor);

struct Lambda_63fc9b834b1d800de286947d5b4937f8
{
    BGSInventoryItem_14041e2f0* item;
    FindRefFunctor_14041e2f0* functor;

    BSContainer::ForEachResult operator()(ContainerObject_14041e2f0* entry) const
    {
        BSContainer::ForEachResult result = BSContainer::FOR_EACH_CONTINUE;
        if (entry)
        {
            uint32_t count = entry->count;
            BGSInventoryItem_14041e2f0* curItem = item;
            curItem->object = entry->item;
            BGSInventoryStack_14041e2f0* stack = curItem->stackData;
            if (stack)
            {
                if (count < 1)
                {
                    count = 1;
                }
                stack->count = count;
            }
            result = BSContainer::FOR_EACH_CONTINUE;
            if (item->object == functor->ref->form)
            {
                BGSInventoryItem_ForEachExtraList(item, functor);
                result = BSContainer::FOR_EACH_STOP;
            }
        }
        return result;
    }
};

class TESContainer_14041e2f0
{
public:
    void* vtable;
    ContainerObject_14041e2f0** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    BSContainer::ForEachResult TESContainer_ForEachContainerObject_7(Lambda_63fc9b834b1d800de286947d5b4937f8 const& arFunc);
};

// src: PC_PDB_2019 0x14041e2f0
BSContainer::ForEachResult TESContainer_14041e2f0::TESContainer_ForEachContainerObject_7(Lambda_63fc9b834b1d800de286947d5b4937f8 const& arFunc)
{
    BSContainer::ForEachResult result = BSContainer::FOR_EACH_CONTINUE;
    for (uint32_t index = 0; index < uiNumContainerObjects; ++index)
    {
        result = arFunc(pContainerObjectsA[index]);
        if (result != BSContainer::FOR_EACH_CONTINUE)
        {
            index = uiNumContainerObjects;
        }
    }
    return result;
}
}   // namespace f4m_14041e2f0

// @f4 0x14041e3b0
// TESContainer::ForEachContainerObject<<lambda_6f174649e5f7c0a9e480a86072962782> >   tescontainer.h:183
namespace f4m_14041e450 {
struct Form_14041e450
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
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
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual uint32_t unk238();

    uint64_t field08;                              
    uint64_t field10;                              
    uint16_t field18;                              
    uint8_t kind;                                
};

struct Weight_14041e450
{
    uint64_t unk00;                              
    uint64_t field08;                              
    uint64_t field10;                              
    uint64_t field18;                              
    uint32_t unk20;                              
};

struct ContainerObject_14041e450
{
    uint32_t count;                              
    uint32_t unk04;                              
    Form_14041e450* form;                        
};

struct Capture_14041e450
{
    Form_14041e450* form;                        
    Weight_14041e450* weight;                    
};

struct ArFunc_14041e450
{
    Capture_14041e450* capture;                  
    uint32_t* flags;                             
};

struct Container_14041e450
{
    void* unk00;                                 
    ContainerObject_14041e450** objects;         
    uint32_t count;                              
    uint32_t unk14;                              
};

bool BGSInventoryItem_IsEquipped(const void* object, uint32_t index);

// src: PC_PDB_2019 0x14041e450
uint32_t TESContainer_ForEachContainerObject_8(Container_14041e450* container, ArFunc_14041e450* arFunc)
{
    uint32_t index = 0;

    for (; index < container->count; ++index)
    {
        ContainerObject_14041e450* object = container->objects[index];
        if (object == 0)
            continue;

        uint32_t objectCount = object->count;
        Capture_14041e450* captureForStore = arFunc->capture;
        Form_14041e450* form = object->form;
        captureForStore->form = form;

        Weight_14041e450* weight = captureForStore->weight;
        if (weight != 0)
        {
            if (objectCount < 1u)
                objectCount = 1u;
            weight->unk20 = objectCount;
        }

        Capture_14041e450* capture = arFunc->capture;
        uint32_t* flags = arFunc->flags;
        if (capture->form == 0)
            continue;

        if (!BGSInventoryItem_IsEquipped(capture, 0))
            continue;

        Form_14041e450* currentForm = capture->form;
        uint32_t kind = currentForm->kind;
        if (kind == 0x22)
            continue;

        uint32_t code = kind - 0x2b;
        if (code <= 1u)
            continue;

        *flags |= currentForm->unk238();
    }

    return 1u;
}
}   // namespace f4m_14041e450

// @f4 0x14041e480
// TESContainer::ForEachContainerObject<<lambda_78193e8b5be37364e6f477ea2835835e> >   tescontainer.h:183
namespace f4m_14041e520 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESBoundObject {};
class ExtraDataList;

class BGSInventoryItem {
public:
    class Stack {
    public:
        unsigned int uiUnknown0;   // meaning unknown
        unsigned int uiUnknown4;   // meaning unknown
        unsigned int uiUnknown8;   // meaning unknown
        unsigned int uiUnknownC;   // meaning unknown
        unsigned int uiUnknown10;  // meaning unknown
        unsigned int uiUnknown14;  // meaning unknown
        unsigned int uiUnknown18;  // meaning unknown
        unsigned int uiUnknown1C;  // meaning unknown
        unsigned int uiCount;
    };

    TESBoundObject* pObject;
    Stack* pStackData;

    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& arFunc) const;
};

// Layout guessed from the one use site.
class FindOutfitFunctor {
public:
    void* pUnknown0;               // meaning unknown
    TESBoundObject* pFilterObject;  // guess
    bool bFound;                    // guess

    BSContainer::ForEachResult operator()(const BGSInventoryItem& current)
    {
        if (!pFilterObject || pFilterObject == current.pObject)
            current.ForEachExtraList(*this);
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class ContainerObject {
public:
    unsigned int uiCount;
    TESBoundObject* pObject;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;

    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);
};

struct lambda_78193e8b5be37364e6f477ea2835835e {
    BGSInventoryItem& item;
    FindOutfitFunctor& functor;

    BSContainer::ForEachResult operator()(const ContainerObject* entry) const {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (entry) {
            unsigned int count = entry->uiCount;
            BGSInventoryItem& current = item;
            current.pObject = entry->pObject;
            if (current.pStackData)
                current.pStackData->uiCount = count < 1 ? 1 : count;
            result = functor(item);
        }
        return result;
    }
};

// src: PC_PDB_2019 0x14041e520
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    using namespace BSContainer;
    ForEachResult result = kContinue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        result = arFunc(pContainerObjectsA[i]);
        if (result != kContinue)
            i = uiNumContainerObjects;
    }
    return result;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject(const lambda_78193e8b5be37364e6f477ea2835835e&);
}   // namespace f4m_14041e520

// @f4 0x14041e650
// TESContainer::ForEachContainerObject<<lambda_94c0e5cecaa303383492393e23f8b9a4> >   tescontainer.h:183
namespace f4m_14041e660 {
bool ExtraDataList_HasQuestObjectAlias(void* item);

// A list node; the head node also carries a use count.
struct Node_14041e660
{
    char pad00[0x10];
    Node_14041e660* next;       // 0x10
    void* item;                 // 0x18
    uint32_t useCount;          // 0x20
};

struct Context_14041e660
{
    uint64_t value;
    Node_14041e660* list;       // 0x08
};

struct Entry_14041e660
{
    uint32_t useCount;
    uint64_t value;             // 0x08
};

// Stores an entry into the context, then looks for a list item that passes ExtraDataList_HasQuestObjectAlias.
struct Visitor_14041e660
{
    Context_14041e660* context;
    bool* found;                // 0x08

    int operator()(Entry_14041e660* entry)
    {
        Context_14041e660* target = context;
        uint32_t useCount = entry->useCount;
        target->value = entry->value;
        if (Node_14041e660* head = target->list)
            head->useCount = useCount < 1 ? 1 : useCount;
        bool* result = found;
        int status = 1;
        for (Node_14041e660* node = context->list; status == 1 && node; node = node->next)
        {
            status = 1;
            if (ExtraDataList_HasQuestObjectAlias(node->item))
            {
                *result = true;
                status = 0;
            }
        }
        return *result == false;
    }
};

struct EntryArray_14041e660
{
    void* allocator;
    Entry_14041e660** entries;  // 0x08
    uint32_t count;             // 0x10
};

// Visits every non-null entry until the visitor stops; returns 1 when all were visited, 0 when stopped.
int TESContainer_ForEachContainerObject_10(EntryArray_14041e660* array, Visitor_14041e660& visitor)
{
    int result = 1;
    for (uint32_t i = 0; i < array->count; ++i)
    {
        Entry_14041e660* entry = array->entries[i];
        int status = 1;
        if (entry)
            status = visitor(entry);
        result = status;
        if (status != 1)
            i = array->count;
    }
    return result;
}
}   // namespace f4m_14041e660

// @f4 0x14041e740
// TESContainer::ForEachContainerObject<<lambda_9b7a32b3c9f513a223ff25d8e8e2e98c> >   tescontainer.h:183
namespace f4m_14041e750 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t InventoryScoringFunctor_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = InventoryScoringFunctor_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_11(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14041e750

// @f4 0x14041e940
// TESContainer::ForEachContainerObject<<lambda_ac7e0394e53ab6bdf14cc7667ee2b62c> >   tescontainer.h:183
namespace f4m_14041e950 {
// src: PC_PDB_2019 0x14041e950 (Shared/TESForms/World/TESObjectREFR.cpp)
// BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda>(const lambda& arFunc), instantiated for the
// worn-item initialisation lambda: each container object is loaded into a scratch inventory item (count at least 1)
// and handed to an InitWornFunctor, whose call operator is inlined. The lambda type is compiler-named and cannot be
// bound, so the instantiation is written as a FUN_ member taking an equivalent named functor.

namespace BSContainer
{
// src: PC_PDB_2019
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class TESAmmo;

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    enum FORM_TYPE
    {
        kARMO = 29,
        kBOOK = 34,
        kLIGH = 43,
        kAMMO = 44
    };

    virtual ~TESForm();

    void* pSourceFiles;               // 08
    unsigned int iFormFlags;          // 10
    unsigned int iFormID;             // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;          // 1a
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (BipedAnim)
class BipedAnim
{
public:
    void SetBipedAmmo(TESAmmo* apAmmo);
};

class InitWornFunctor;

// src: PC_PDB_2019 (BGSInventoryItem, reduced)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack, reduced)
    class Stack
    {
    public:
        virtual ~Stack();

        void* pNextStack;           // 08
        void* pExtra;               // 10
        void* pReserved;            // 18
        unsigned int iCount;        // 20
    };

    template <class T>
    BSContainer::ForEachResult ForEachStack(T& arFunctor) const;

    // Reasoned name: points a scratch item at an object and gives its stack the count (at least one).
    void SetObject(TESBoundObject* apObject, unsigned int aiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->iCount = aiCount < 1 ? 1 : aiCount;
    }

    TESBoundObject* pObject;        // 00
    Stack* pStackData;              // 08
};

// src: PC_PDB_2019 (InitWornFunctor, reduced)
class InitWornFunctor
{
public:
    virtual ~InitWornFunctor();

    bool ItemQualifies(const BGSInventoryItem& arItem);

    __forceinline void operator()(const BGSInventoryItem& arItem)
    {
        if (ItemQualifies(arItem))
        {
            bAmmoEquipped = false;
            pItemForm = arItem.pObject;
            if (pItemForm)
            {
                switch (pItemForm->cFormType)
                {
                case TESForm::kARMO:
                case TESForm::kBOOK:
                case TESForm::kLIGH:
                    eItemType = pItemForm->cFormType;
                    arItem.ForEachStack(*this);
                    break;
                case TESForm::kAMMO:
                    (*ppBiped)->SetBipedAmmo((TESAmmo*)pItemForm);
                    bAmmoEquipped = true;
                    break;
                }
            }
        }
    }

    BipedAnim** ppBiped;            // 08
    unsigned int uiSlotMask;        // 10
    unsigned int eItemType;         // 14
    TESBoundObject* pItemForm;      // 18
    bool bFirstPerson;              // 20
    bool bAmmoEquipped;             // 21
};

// src: PC_PDB_2019 (TESContainer::ContainerObject, reduced)
struct ContainerObject
{
    unsigned int iCount;            // 00
    TESBoundObject* pObj;           // 08
};

// The worn-item lambda: its captures, by reference.
struct InitWornContainerObject
{
    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        rItem.SetObject(apObject->pObj, apObject->iCount);
        rFunctor(rItem);
        return BSContainer::kContinue;
    }

    BGSInventoryItem& rItem;
    InitWornFunctor& rFunctor;
};

// src: PC_PDB_2019 (TESContainer, reduced)
class TESContainer
{
public:
    virtual ~TESContainer();

    BSContainer::ForEachResult TESContainer_ForEachContainerObject_3(const InitWornContainerObject& arFunc);

    ContainerObject** pContainerObjectsA;   // 08
    unsigned int uiNumContainerObjects;     // 10
};

BSContainer::ForEachResult TESContainer::TESContainer_ForEachContainerObject_3(const InitWornContainerObject& arFunc)
{
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        if (pObject)
        {
            if (arFunc(pObject) == BSContainer::kStop)
                return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14041e950

// @f4 0x14041ea40
// TESContainer::ForEachContainerObject<<lambda_b3ff782096726d80099996f2d57b842a> >   tescontainer.h:183
namespace f4m_14041ea50 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t InventoryScoringFunctor_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = InventoryScoringFunctor_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_12(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14041ea50

// @f4 0x14041eca0
// TESContainer::ForEachContainerObject<<lambda_d0eca7524bd4f51b826874015cd14ae7> >   tescontainer.h:183
namespace f4m_14041ecb0 {
// Result of one visit in a for-each walk: stop the walk or go on to the next element.
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct ExtraDataList;

// Reads a 32-bit value from one kind of extra data in the list (0 when the list has none).
uint32_t ExtraDataList_GetExtraLevelItemFormID(ExtraDataList* extra);

// One stack of an inventory item: a singly linked list of stacks, each with its own extra data and count.
struct InventoryStack {
    void* unk00;            // 00
    void* unk08;            // 08
    InventoryStack* next;   // 10
    ExtraDataList* extra;   // 18
    uint32_t count;         // 20
};

// An inventory item: the object and its first stack.
struct InventoryItem {
    void* object;               // 00
    InventoryStack* firstStack;  // 08
};

// One entry of a container: how many of which object.
struct ContainerEntry {
    uint32_t count;  // 00
    void* object;    // 08
};

// Finds the stack whose extra data value equals the key.
struct StackSearch {
    uint32_t key;          // 00
    void* foundObject;     // 08
    InventoryItem* item;   // 10
    uint32_t stackIndex;   // 18
    uint32_t stackCount;   // 1C
};

// What each container entry is visited with: a scratch item to fill and the search to run on it.
struct EntryVisitor {
    InventoryItem* item;   // 00
    StackSearch* search;   // 08
};

// A container's entry list.
struct ContainerEntries {
    void* unk00;               // 00
    ContainerEntry** entries;  // 08
    uint32_t entryCount;       // 10
};

// Loads each container entry into the visitor's item (at least one in its first stack) and runs the stack search
// on it; the walk stops at the first entry for which the search finds a stack.
ForEachResult TESContainer_ForEachContainerObject_13(ContainerEntries* container, EntryVisitor* visitor)
{
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < container->entryCount; ++i) {
        ContainerEntry* entry = container->entries[i];
        ForEachResult visit = kContinue;
        if (entry) {
            uint32_t count = entry->count;
            InventoryItem* item = visitor->item;
            item->object = entry->object;
            if (item->firstStack) {
                item->firstStack->count = count < 1 ? 1 : count;
            }
            StackSearch* search = visitor->search;
            search->item = visitor->item;
            search->stackIndex = 0;
            ForEachResult step = kContinue;
            InventoryStack* stack = search->item->firstStack;
            while (step == kContinue && stack) {
                if (ExtraDataList_GetExtraLevelItemFormID(stack->extra) == search->key) {
                    search->foundObject = search->item->object;
                    search->stackCount = stack->count;
                    step = kStop;
                } else {
                    ++search->stackIndex;
                    search->foundObject = NULL;
                    search->stackCount = 0;
                    step = kContinue;
                }
                stack = stack->next;
            }
            visit = search->foundObject == NULL ? kContinue : kStop;
        }
        result = visit;
        if (result != kContinue) {
            i = container->entryCount;
        }
    }
    return result;
}
}   // namespace f4m_14041ecb0

// @f4 0x14041edb0
// TESContainer::ForEachContainerObject<<lambda_d1d17f161c97745e232a76a5e02a0f6e> >   tescontainer.h:183
namespace f4m_14041edc0 {
struct ListEntry
{
    uint32_t quantity;
    void* object;
};

struct EntryDisplay
{
    void* vtable;
    void* owner;
    void* object;
    void* extraData;
    uint32_t quantity;
};

struct EntrySelection
{
    void* object;
    EntryDisplay* display;

    void SetEntry(void* newObject, uint32_t quantity)
    {
        object = newObject;
        if (display)
        {
            display->quantity = quantity < 1 ? 1 : quantity;
        }
    }
};

struct EntryProcessor
{
    void* vtable;
    void* context;
    uint32_t result;
};

void BGSInventoryItem_ForEachExtraList_3(EntrySelection* selection, EntryProcessor* processor);

struct EntryVisitor
{
    EntrySelection* selection;
    EntryProcessor* processor;

    uint32_t Visit(const ListEntry* entry)
    {
        uint32_t result = 1;
        if (entry)
        {
            selection->SetEntry(entry->object, entry->quantity);
            EntryProcessor* currentProcessor = processor;
            BGSInventoryItem_ForEachExtraList_3(selection, currentProcessor);
            result = currentProcessor->result;
        }
        return result;
    }
};

struct EntryList
{
    void* owner;
    ListEntry** entries;
    uint32_t count;
};

uint32_t TESContainer_ForEachContainerObject_14(const EntryList* list, EntryVisitor& visitor)
{
    const uint32_t continueVisiting = 1;
    uint32_t result = continueVisiting;
    for (uint32_t index = 0; index < list->count; ++index)
    {
        result = visitor.Visit(list->entries[index]);
        if (result != continueVisiting)
        {
            index = list->count;
        }
    }
    return result;
}
}   // namespace f4m_14041edc0

// @f4 0x14041ef40
// TESContainer::ForEachContainerObject<<lambda_d70e6a837d77f8159a43624dc81fa49f> >   tescontainer.h:183
namespace f4m_14041ef50 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_a7805508_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_a7805508_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_15(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14041ef50

// @f4 0x14041efd0
// TESContainer::ForEachContainerObject<<lambda_de77710defd435b0c1efb2958a224376> >   tescontainer.h:183
namespace f4m_14041efe0 {
struct ItemEntry
{
	uint32_t count;
	void* item;
};

struct ItemExtra
{
	uint8_t unk00[0x20];
	uint32_t count;
};

struct ItemCursor
{
	void* item;
	ItemExtra* extra;
};

class ItemFunctor
{
public:
	virtual ~ItemFunctor();
	virtual uint32_t Visit(ItemCursor* cursor);
};

struct ItemVisitor
{
	ItemCursor* cursor;
	ItemFunctor* functor;
};

struct ItemEntryArray
{
	void* unk00;
	ItemEntry** entries;
	uint32_t size;
};

// Visits every entry, stopping as soon as the functor does not ask to continue (1).
uint32_t TESContainer_ForEachContainerObject_16(ItemEntryArray* entries, ItemVisitor* visitor)
{
	uint32_t result = 1;
	for (uint32_t i = 0; i < entries->size; ++i)
	{
		uint32_t visit = 1;
		ItemEntry* entry = entries->entries[i];
		if (entry)
		{
			uint32_t count = entry->count;
			ItemCursor* cursor = visitor->cursor;
			cursor->item = entry->item;
			if (cursor->extra)
				cursor->extra->count = count < 1 ? 1 : count;
			visit = visitor->functor->Visit(visitor->cursor);
		}
		result = visit;
		if (result != 1)
			i = entries->size;
	}
	return result;
}
}   // namespace f4m_14041efe0

// @f4 0x14041f150
// TESContainer::ForEachContainerObject<<lambda_ee2581b69d6353af11fb82c26bec9ea8> >   tescontainer.h:183
namespace f4m_14041f160 {
// src: PC_PDB_2019 0x14041f160 (TESContainer::ForEachContainerObject<lambda>, Shared/TESForms/World/TESObjectREFR.cpp)
// Walks the container's objects. The lambda (modelled as a named functor; the real one is an anonymous lambda)
// fills a temporary inventory item from each object and adds it to an inventory list, skipping equipped items
// unless they are wanted too.

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    char unk00[0x14];
    uint32_t formID;   // 14
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (ContainerObject)
struct ContainerObject
{
    int32_t count;              // 00
    TESBoundObject* pObject;    // 08
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack)
    class Stack
    {
    public:
        char unk00[0x20];
        uint32_t uiCount;   // 20
    };

    bool IsEquipped(uint32_t auiStackIndex) const;

    void SetFromContainerObject(TESBoundObject* apObject, uint32_t auiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->uiCount = auiCount < 1 ? 1 : auiCount;
    }

    TESBoundObject* pObject;   // 00
    Stack* pStackData;         // 08
};

// src: modding community (BGSInventoryList)
class BGSInventoryList
{
public:
    void AddItem(const BGSInventoryItem& arItem);
};

// The owner of the lambda (captured as this): whether equipped items are copied too, and the list to fill.
struct InventoryListFiller
{
    bool bIncludeEquipped;          // 00
    BGSInventoryList* pList;        // 08
};

// The lambda of the caller: captures the temporary item by reference and its owner.  Reasoned name.
struct ForEachContainerObjectAddToList
{
    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (apObject)
        {
            rItem.SetFromContainerObject(apObject->pObject, apObject->count);
            const InventoryListFiller* pFiller = pOwner;
            const BGSInventoryItem& rObjectItem = rItem;
            if (pFiller->bIncludeEquipped || !rObjectItem.IsEquipped(0))
                pFiller->pList->AddItem(rObjectItem);
        }
        return eResult;
    }

    BGSInventoryItem& rItem;
    const InventoryListFiller* pOwner;
};

// src: PC_PDB_2019 (TESContainer)
class TESContainer
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachContainerObject(const T& arFunc);

    void* vtable;                           // 00 BaseFormComponent
    ContainerObject** pContainerObjectsA;   // 08
    uint32_t uiNumContainerObjects;         // 10
};

template <class T>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const T& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        eResult = arFunc(pObject);
        if (eResult != BSContainer::kContinue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<ForEachContainerObjectAddToList>(const ForEachContainerObjectAddToList&);
}   // namespace f4m_14041f160

// @f4 0x14041f210
// TESContainer::ForEachContainerObject<<lambda_fe945bdb76f616b9bd259706bc389797> >   tescontainer.h:183
namespace f4m_14041f220 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t InventoryScoringFunctor_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = InventoryScoringFunctor_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_18(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14041f220

// @f4 0x14041f2a0
// TESContainer::ForEachContainerObject<AddAliasContainerListFunctor>   tescontainer.h:158
namespace f4m_14041f2b0 {
struct Form;
struct ExtraData;
struct InventoryEntry
{
    int32_t quantity;
    Form* item;
    ExtraData* extras;
};

struct InventoryTransfer
{
    Form* owner;
    InventoryEntry** entries;
    uint32_t count;
};

void AddAliasContainerListFunctor_AddAliasContainerObject(InventoryTransfer* destination, Form* item, int32_t quantity,
                   ExtraData* extras, InventoryEntry** existing, uint32_t existingCount,
                   void* filter);

uint32_t TESContainer_ForEachContainerObject_19(const InventoryTransfer* source, InventoryTransfer* destination)
{
    for (uint32_t index = 0; index < source->count; ++index)
    {
        const InventoryEntry* entry = source->entries[index];
        AddAliasContainerListFunctor_AddAliasContainerObject(destination, entry->item, entry->quantity, entry->extras,
                       destination->entries, destination->count, 0);
    }
    return 1;
}
}   // namespace f4m_14041f2b0

// @f4 0x14041f810
// TESObjectREFR::ForEachEquippedItem<FindEquippedObjFunctor>   tesobjectrefr.h:1058
namespace f4m_14041f820 {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSTArray_ForEach(void* self, void* param);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

struct FUN_14041f820_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void TESObjectREFR_ForEachEquippedItem_3(FUN_14041f820_Struct* self, void* param)
{
    void* p = self->unkf8;
    if (p != nullptr)
    {
        void* rbx = (uint8_t*)p + 0x78;
        void* local = param;
        BSReadWriteLock_LockForRead(rbx);
        BSTArray_ForEach((uint8_t*)p + 0x58, &local);
        if (rbx != nullptr)
        {
            BSReadWriteLock_UnlockRead(rbx);
        }
    }
}
}   // namespace f4m_14041f820

// @f4 0x14041f910
// TESObjectREFR::ForEachEquippedItem<TESObjectREFR::IsObjectStackEquippedFunctor>   tesobjectrefr.h:1058
namespace f4m_14041f920 {
class TESBoundObject;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        explicit const_iterator(const T* apCur) : pCur(apCur) {}
        bool operator!=(const const_iterator& arOther) const { return pCur != arOther.pCur; }
        const_iterator& operator++() { ++pCur; return *this; }
        const T& operator*() const { return *pCur; }
        const T* operator->() const { return pCur; }

        const T* pCur;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

struct BGSInventoryItem
{
    struct Stack
    {
        void* pVtable;
        uint32_t uiRefCount;
        uint32_t uiPad0C;
        Stack* pNextStack;
        void* pExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    bool IsEquipped(uint32_t auiStackID) const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

extern "C" bool BGSInventoryItem_IsEquipped(const BGSInventoryItem* apItem, uint32_t auiStackID);

struct BGSInventoryListEventSource
{
    void* pVtable;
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
};

class BGSInventoryList
{
public:
    BGSInventoryListEventSource kEventSource;
    BSTArray<BGSInventoryItem> aData;
    uint32_t uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

struct TESObjectREFRBase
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
};

class TESObjectREFR
{
public:
    class IsObjectStackEquippedFunctor
    {
    public:
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack* apStack)
        {
            BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
            bool bAnyStack = uiStackID == (unsigned int)-1;
            if (!bAnyStack && uiStackID)
            {
                --uiStackID;
            }
            else
            {
                bEquipped = (apStack->usFlags & 7) != 0;
                if (bEquipped || !bAnyStack)
                    eResult = BSContainer::FER_STOP;
            }
            return eResult;
        }

        TESBoundObject* pObject;
        unsigned int uiStackID;
        bool bEquipped;
    };

    template <class T>
    void ForEachEquippedItem(T& arFunctor) const;

    TESObjectREFRBase kBase;
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 0x14041f920
template <class T>
void TESObjectREFR::ForEachEquippedItem(T& arFunctor) const
{
    BGSInventoryList* pList = pInventoryList;
    if (!pList)
        return;

    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(pList->rwLock);
    BSTArray<BGSInventoryItem>::const_iterator it = pList->aData.begin();
    BSTArray<BGSInventoryItem>::const_iterator itEnd = pList->aData.end();
    for (; it != itEnd; ++it)
    {
        if (BGSInventoryItem_IsEquipped(&*it, 0) && it->pObject == arFunctor.pObject)
        {
            BGSInventoryItem::Stack* pStack = it->pStackData;
            BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
            for (; eResult == BSContainer::FER_CONTINUE && pStack; pStack = pStack->pNextStack)
                eResult = arFunctor(pStack);
            break;
        }
    }
}

template void TESObjectREFR::ForEachEquippedItem<TESObjectREFR::IsObjectStackEquippedFunctor>(TESObjectREFR::IsObjectStackEquippedFunctor&) const;
}   // namespace f4m_14041f920

// @f4 0x14041fa20
// BGSInventoryItem::ForEachExtraList<CollectUsedUniqueIDsVisitor>   bgsinventoryitem.h:274
namespace f4m_14041fa30 {
class ExtraDataList {
public:
    void GetUniqueID(unsigned short& arID, unsigned int& arBaseID) const;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int aData, unsigned int aSeed);
}

struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry;

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel;

template <class Traits>
struct BSTScatterTableBase {
    typedef typename Traits::entry_type entry_type;
    uint32_t unk08;
    uint32_t uiSize0C;
    uint32_t uiFree10;
    uint32_t uiLastFree14;
    void* pSentinel18;
    uint64_t unk20;
    entry_type* pEntries28;
private:
    void Rehash();
    friend struct BSTScatterTableKernel<Traits>;
};

template <class Traits>
struct BSTScatterTableKernel : public BSTScatterTableBase<Traits> {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int aHash, const key_type& aKey, const value_type& aValue, F& arFunctor);

    static unsigned int CalcHash(const key_type& aKey) { unsigned int h; BSCRC32::GenerateCRC(h, aKey, 0); return h; }

    void Insert(const key_type& aKey, const value_type& aValue) {
        unsigned int hash = CalcHash(aKey);
        NoOpPreviousValueFunctor f;
        while (!SetAt(this->pEntries28, hash, aKey, aValue, f))
            this->Rehash();
    }
};

typedef BSTScatterTableTraits<unsigned short, bool, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned short>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, BSTScatterTableDefaultKVStorage> >, 8> UsedIDTraits;

struct BSTHashMap_U16Bool {
    uint64_t unk00;
    BSTScatterTableKernel<UsedIDTraits> kTable;
};

class CollectUsedUniqueIDsVisitor {
public:
    BSTHashMap_U16Bool UsedIDMap;

    bool operator()(const ExtraDataList* apList) {
        unsigned int baseID = 0;
        unsigned short id = 0;
        apList->GetUniqueID(id, baseID);
        if (id != 0)
            UsedIDMap.kTable.Insert(id, true);
        return true;
    }
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESBoundObject;

class BGSInventoryItem {
public:
    struct Stack {
        void* vtbl00;
        uint32_t uiRefCount08;
        uint32_t unk0C;
        Stack* pNextStack;
        ExtraDataList* pExtra;
    };
    TESBoundObject* pObject;
    Stack* spStackData;

    template <class T>
    BSContainer::ForEachResult ForEachExtraList(T& arFunctor) const;
};

// src: PC_PDB_2019 0x14041fa30
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<CollectUsedUniqueIDsVisitor>(CollectUsedUniqueIDsVisitor& arFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const Stack* pStack = spStackData;
    while (eResult == BSContainer::kContinue && pStack) {
        eResult = arFunctor(pStack->pExtra) ? BSContainer::kContinue : BSContainer::kStop;
        pStack = pStack->pNextStack;
    }
    return eResult;
}
}   // namespace f4m_14041fa30

// @f4 0x14041fbc0
// BGSInventoryItem::ForEachExtraList<FindOutfitFunctor>   bgsinventoryitem.h:274
namespace f4m_14041fbd0 {
namespace BSContainer { enum ForEachResult { kContinue = 0, kStop = 1 }; }
class BSReadWriteLock { public: unsigned int a; unsigned int b; void LockForRead() throw(); void UnlockRead() throw(); };
class BSExtraData { public: char unk00[0x18]; unsigned int iID; };
class BaseExtraList { public: char unk00[0x18]; bool HasExtra(unsigned char aeType) const throw(); };
class ExtraDataList { public: char unk00[8]; BaseExtraList extraData; BSReadWriteLock extraRWLock; };
struct BGSOutfit { char unk00[0x14]; unsigned int iFormID; };
struct FindOutfitFunctor { const BGSOutfit* rOutfit; void* pTargetObj; unsigned char bFound; };
struct Stack { char unk00[0x10]; Stack* spNext; ExtraDataList* spExtra; };
BSExtraData* GetOutfitItemExtraData(const ExtraDataList* apList) throw();
class BGSInventoryItem
{
public:
    void* pObject;
    Stack* spStackData;
    template <class F> BSContainer::ForEachResult ForEachExtraList(F& arFunctor) const;
};
// src: PC_PDB_2019 0x14041fbd0
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<FindOutfitFunctor>(FindOutfitFunctor& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kStop;
    Stack* pStack = spStackData;
    while (pStack)
    {
        ExtraDataList* pExtra = pStack->spExtra;
        BSReadWriteLock* pLock = &pExtra->extraRWLock;
        pLock->LockForRead();
        bool bHas = pExtra->extraData.HasExtra(0x8e);
        if (pLock)
            pLock->UnlockRead();
        int bFound;
        unsigned int uiID;
        if (bHas && (uiID = arFunctor.rOutfit->iFormID, GetOutfitItemExtraData(pExtra)->iID == uiID))
            bFound = true;
        else
            bFound = false;
        arFunctor.bFound = (unsigned char)bFound;
        pStack = pStack->spNext;
        eResult = ((unsigned char)bFound != 0) ? BSContainer::kContinue : BSContainer::kStop;
        if (eResult == BSContainer::kStop)
            continue;
        break;
    }
    return eResult;
}
}   // namespace f4m_14041fbd0

// @f4 0x14041fc70
// BGSInventoryItem::ForEachExtraList<TESObjectREFR::FindRefFunctor>   bgsinventoryitem.h:274
namespace f4m_14041fc80 {
class TESObjectREFR;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    bool operator==(BSUntypedPointerHandle arOther) const { return iHandle == arOther.iHandle; }
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    explicit BSPointerHandle(T* apPtr);
};

extern "C" BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPtr);
};

class TESObjectREFR
{
public:
    class FindRefFunctor;

    uint8_t pad00[0x28];
    uint32_t uiRefCount;   // +0x28
};

inline BSPointerHandle<TESObjectREFR> MakeRefHandle(TESObjectREFR* apPtr)
{
    if (apPtr && (apPtr->uiRefCount & 0x3FF) == 0)
        return BSUntypedPointerHandle_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apPtr);
}

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

class TESObjectREFR::FindRefFunctor
{
public:
    BSContainer::ForEachResult operator()(ExtraDataList* apList)
    {
        BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
        if (apList->GetOriginalReferenceHandle() == MakeRefHandle(&rRef))
        {
            bFound = true;
            eResult = BSContainer::FER_STOP;
        }
        else
        {
            ++uiStackID;
        }
        return eResult;
    }

    TESObjectREFR& rRef;
    bool bFound;
    unsigned int uiStackID;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t pad00[0x10];
        Stack* pNextStack;            // +0x10
        ExtraDataList* pExtra;        // +0x18
    };

    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& arFunctor) const;

    void* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 0x14041fc80
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<TESObjectREFR::FindRefFunctor>(TESObjectREFR::FindRefFunctor& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (Stack* pStack = pStackData; eResult == BSContainer::FER_CONTINUE && pStack; pStack = pStack->pNextStack)
        eResult = arFunctor(pStack->pExtra);
    return eResult;
}
}   // namespace f4m_14041fc80

// @f4 0x14041fdb0
// BGSInventoryItem::ForEachExtraList<TESObjectREFR::HandleOutfitItemsFunctor>   bgsinventoryitem.h:274
namespace f4m_14041fdc0 {
class TESBoundObject;
class TESObjectREFR;
class ExtraDataList;

// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14041fdc0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// An extra data entry.  src: PC_PDB_2019 BSExtraData
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint32_t unk10;
};

// The outfit an item was equipped by.  src: PC_PDB_2019 ExtraOutfitItem
class ExtraOutfitItem : public BSExtraData {
public:
    uint32_t iID;
};

// src: f4decomp_symbols.json (GetOutfitItemExtraData)
BSExtraData* GetOutfitItemExtraData(const ExtraDataList* apList);

// A pair of values.  src: PC_PDB_2019 BSTTuple
template <class T1, class T2>
class BSTTuple {
public:
    BSTTuple(const T1& first, const T2& second) : first(first), second(second) {}

    T1 first;
    T2 second;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 TESObjectREFR::HandleOutfitItemsFunctor (field type)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class A0, class A1>
    void Add(A0 a0, A1 a1)
    {
        Unknown14041fdc0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(a0, a1);
        }
    }
};

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR {
public:
    // Collects the items of one outfit with their stack.  src: PC_PDB_2019 TESObjectREFR::HandleOutfitItemsFunctor
    class HandleOutfitItemsFunctor {
    public:
        // src: PC_PDB_2019 TESObjectREFR::HandleOutfitItemsFunctor::SecondData
        union SecondData {
            ExtraDataList* pExtra;
            uint32_t uiStackID;
        };

        virtual ~HandleOutfitItemsFunctor();

        BSContainer::ForEachResult operator()(ExtraDataList* apList)
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            BSExtraData* pExtra = GetOutfitItemExtraData(apList);
            if (pExtra && static_cast<ExtraOutfitItem*>(pExtra)->iID == uiOutfitID) {
                SecondData kData;
                SetSecondDataFn(apList, uiStackIndex, kData);
                OutfitObjectCollectionA.Add(pCurrentObject, kData);
                result = BSContainer::kStop;
            } else {
                ++uiStackIndex;
            }
            return result;
        }

        BSTArray<BSTTuple<TESBoundObject*, SecondData> > OutfitObjectCollectionA;
        uint32_t uiStackIndex;
        uint32_t uiOutfitID;
        TESBoundObject* pCurrentObject;
        TESObjectREFR& rInventoryOwner;
        void (*SetSecondDataFn)(ExtraDataList* apList, uint32_t auiStackIndex, SecondData& arData);
    };
};

// An item in an inventory.  src: PC_PDB_2019 BGSInventoryItem
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack {
    public:
        virtual ~Stack();

        uint32_t uiRefCount;
        Stack* spNextStack;
        ExtraDataList* spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    // Visits the extra list of every stack.  src: PC_PDB_2019 0x14041fdc0
    BSContainer::ForEachResult BGSInventoryItem_ForEachExtraList_2(TESObjectREFR::HandleOutfitItemsFunctor& arFunctor) const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachExtraList_2(TESObjectREFR::HandleOutfitItemsFunctor& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Stack* pStack = spStackData; result == BSContainer::kContinue && pStack; pStack = pStack->spNextStack) {
        result = arFunctor(pStack->spExtra);
    }
    return result;
}
}   // namespace f4m_14041fdc0

// @f4 0x14041fe90
// BGSInventoryItem::ForEachExtraList<HasQuestObjectFunctor>   bgsinventoryitem.h:274
namespace f4m_14041fea0 {
uint64_t ExtraDataList_HasQuestObjectAlias(uint64_t);

uint32_t BGSInventoryItem_ForEachExtraList_7(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    uint64_t loopValue9_1 = value151;
    uint32_t loopValue9_2 = 1;
    while (!(loopValue9_1 == 0)) {
        const uint64_t value371 = *reinterpret_cast<const uint64_t*>(loopValue9_1 + 0x18);
        loopValue9_2 = 1;
        const uint64_t callResult461 = ExtraDataList_HasQuestObjectAlias(value371);
        if (!(static_cast<uint8_t>(callResult461) == 0)) {
            *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(loopValue9_2);
            loopValue9_2 = 0;
        }
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(loopValue9_1 + 0x10);
        loopValue9_1 = value601;
        if (loopValue9_2 == 1) {
            continue;
        } else {
            return loopValue9_2;
        }
    }
    return loopValue9_2;
}
}   // namespace f4m_14041fea0

// @f4 0x1404204d0
// TESObjectREFR::ForEachInventoryItem<CollectUsedUniqueIDsVisitor>   tesobjectrefr.h:1004
namespace f4m_1404204e0 {
struct Object
{
    uint8_t pad0[0xe0]; // +0x0
    void* me0; // +0xe0
    uint8_t pade8[0x10]; // +0xe8
    void* mf8; // +0xf8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern "C" void BGSInventoryList_ForEach_32(void*, void*);
extern "C" void* TESForm_GetFormComponent(void*, int);
void* BGSInventoryItem_GetScratchItem() throw();
extern "C" void TESContainer_ForEachContainerObject_6(void*, void*);

static inline void ProcessOriginal(void* container, void* functor)
{
    void* result = TESForm_GetFormComponent(container, 0x544e4343);
    if (result != 0)
    {
        StackObj20 tmp;
        tmp.m0 = BGSInventoryItem_GetScratchItem();
        tmp.m8 = functor;
        TESContainer_ForEachContainerObject_6(result, &tmp);
    }
}

void TESObjectREFR_ForEachInventoryItem_8(Object* apArg1, void* apArg2, bool abSkipIfOriginalContainer)
{
    void* inventoryList = apArg1->mf8;
    if (inventoryList != 0)
    {
        BGSInventoryList_ForEach_32(inventoryList, apArg2);
    }
    else if (!abSkipIfOriginalContainer && apArg1->me0 != 0)
    {
        ProcessOriginal(apArg1->me0, apArg2);
    }
}
}   // namespace f4m_1404204e0

// @f4 0x140420550
// TESObjectREFR::ForEachInventoryItem<CopyToListFunctor>   tesobjectrefr.h:1004
namespace f4m_140420560 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_28(void* target, void* arg);
void* TESForm_GetFormComponent(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_2(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_9(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_9(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_28(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_2(p, &tmp);
        }
    }
}
}   // namespace f4m_140420560

// @f4 0x140420760
// TESObjectREFR::ForEachInventoryItem<TESObjectREFR::FindLeveledItemObjectFunctor>   tesobjectrefr.h:1004
namespace f4m_140420770 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_30(void* target, void* arg);
void* TESForm_GetFormComponent(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_13(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_12(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_12(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_30(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_13(p, &tmp);
        }
    }
}
}   // namespace f4m_140420770

// @f4 0x140420810
// TESObjectREFR::ForEachInventoryItem<FindOutfitFunctor>   tesobjectrefr.h:1004
namespace f4m_140420820 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_31(void* target, void* arg);
void* TESForm_GetFormComponent(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_24(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_13(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_13(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_31(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_24(p, &tmp);
        }
    }
}
}   // namespace f4m_140420820

// @f4 0x1404208c0
// TESObjectREFR::ForEachInventoryItem<TESObjectREFR::FindRefFunctor>   tesobjectrefr.h:1004
namespace f4m_1404208d0 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_32(void* target, void* arg);
void* TESForm_GetFormComponent(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_7(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_14(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_14(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_32(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_7(p, &tmp);
        }
    }
}
}   // namespace f4m_1404208d0

// @f4 0x140420970
// TESObjectREFR::ForEachInventoryItem<FindTextDataFunctor>   tesobjectrefr.h:1004
namespace f4m_140420980 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_33(void* target, void* arg);
void* TESForm_GetFormComponent(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_14(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_15(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_15(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_33(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_14(p, &tmp);
        }
    }
}
}   // namespace f4m_140420980

// @f4 0x140420a20
// TESObjectREFR::ForEachInventoryItem<GetBestAmmoFunctor>   tesobjectrefr.h:1004
namespace f4m_140420a30 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_34(void* target, void* arg);
void* TESForm_GetFormComponent(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_9(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_16(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_16(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_34(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_9(p, &tmp);
        }
    }
}
}   // namespace f4m_140420a30

// @f4 0x140420ad0
// TESObjectREFR::ForEachInventoryItem<GetBestArmorFunctor>   tesobjectrefr.h:1004
namespace f4m_140420ae0 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_35(void* target, void* arg);
void* TESForm_GetFormComponent(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_12(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_17(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_17(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_35(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_12(p, &tmp);
        }
    }
}
}   // namespace f4m_140420ae0

// @f4 0x140420b80
// TESObjectREFR::ForEachInventoryItem<GetBestLightFunctor>   tesobjectrefr.h:1004
namespace f4m_140420b90 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_36(void* target, void* arg);
void* TESForm_GetFormComponent(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_18(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_18(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_18(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_36(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_18(p, &tmp);
        }
    }
}
}   // namespace f4m_140420b90

// @f4 0x140420c30
// TESObjectREFR::ForEachInventoryItem<GetBestWeaponFunctor>   tesobjectrefr.h:1004
namespace f4m_140420c40 {
// BSReadWriteLock (write side used here).
struct BSReadWriteLock_140420c40
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Holds the write lock for its scope.
struct BSAutoWriteLock_140420c40
{
    explicit BSAutoWriteLock_140420c40(BSReadWriteLock_140420c40* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock_140420c40() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_140420c40* lock;
};

struct Item_140420c40;

struct ItemList_140420c40
{
    void BSTArray_ForEach_37(Item_140420c40* item) throw();
};

struct RuntimeData_140420c40
{
    char pad00[0x58];
    ItemList_140420c40 items;           // 0x58
    char pad59[0x78 - 0x59];
    BSReadWriteLock_140420c40 lock;     // 0x78
};

struct PendingItem_140420c40
{
    void* owner;
    Item_140420c40* item;
};

struct Component_140420c40
{
    void TESContainer_ForEachContainerObject_11(PendingItem_140420c40* pending);
};

Component_140420c40* TESForm_GetFormComponent(void* form, uint32_t type);    // finds a component by type
void* BGSInventoryItem_GetScratchItem();

class Reference_140420c40
{
public:
    void TESObjectREFR_ForEachInventoryItem_19(Item_140420c40* item, bool runtimeOnly);

    char pad00[0xE0];
    void* baseForm;                     // 0xE0
    char padE8[0xF8 - 0xE8];
    RuntimeData_140420c40* runtime;     // 0xF8
};

// Adds the item to the runtime list under its lock; without runtime data, queues it on the base form's 'CCNT' component.
void Reference_140420c40::TESObjectREFR_ForEachInventoryItem_19(Item_140420c40* item, bool runtimeOnly)
{
    RuntimeData_140420c40* data = runtime;
    if (data)
    {
        BSAutoWriteLock_140420c40 guard(&data->lock);
        data->items.BSTArray_ForEach_37(item);
    }
    else if (!runtimeOnly && baseForm)
    {
        Component_140420c40* component = TESForm_GetFormComponent(baseForm, 'TNCC');
        if (component)
        {
            PendingItem_140420c40 pending = { BGSInventoryItem_GetScratchItem(), item };
            component->TESContainer_ForEachContainerObject_11(&pending);
        }
    }
}
}   // namespace f4m_140420c40

// @f4 0x140420d90
// TESObjectREFR::ForEachInventoryItem<GetWornMaskVisitor>   tesobjectrefr.h:1004
namespace f4m_140420da0 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_39(void* target, void* arg);
void* TESForm_GetFormComponent(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_8(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_21(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_21(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_39(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_8(p, &tmp);
        }
    }
}
}   // namespace f4m_140420da0

// @f4 0x140420ef0
// TESObjectREFR::ForEachInventoryItem<HasQuestObjectFunctor>   tesobjectrefr.h:1004
namespace f4m_140420f00 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_41(void* target, void* arg);
void* TESForm_GetFormComponent(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_10(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_23(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_23(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_41(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_10(p, &tmp);
        }
    }
}
}   // namespace f4m_140420f00

// @f4 0x140420fa0
// TESObjectREFR::ForEachInventoryItem<InitWornFunctor>   tesobjectrefr.h:1004
namespace f4m_140420fb0 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_3(void* target, void* arg);
void* TESForm_GetFormComponent(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_3(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_24(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_24(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_3(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_3(p, &tmp);
        }
    }
}
}   // namespace f4m_140420fb0

// @f4 0x140421050
// TESObjectREFR::ForEachInventoryItem<RemoveOutfitItemsFunctor>   tesobjectrefr.h:1004
namespace f4m_140421060 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_42(void* target, void* arg);
void* TESForm_GetFormComponent(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_16(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_25(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_25(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_42(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_16(p, &tmp);
        }
    }
}
}   // namespace f4m_140421060

// @f4 0x140421330
// BGSInventoryItem::ForEachStack<<lambda_2deb309577e47bbd6a3be5828542d92b> >   bgsinventoryitem.h:265
namespace f4m_140421340 {
// The stack state.  src: PC_PDB_2019
class InventoryStackState
{
public:
    char pad000[0x10];
};

// One inventory stack.  src: PC_PDB_2019
class Stack : public InventoryStackState
{
public:
    Stack* m_pNext;   // 0x10
};

// The inventory item.  src: PC_PDB_2019
class BGSInventoryItem
{
public:
    void* pObject;       // 0x00
    Stack* spStackData;  // 0x08
};

// The lambda's captures.  src: reasoned
struct Functor
{
    InventoryStackState const** m_ppState;   // 0x00
    int* m_pCounter;                         // 0x08
};

// Compares two stack states.  src: PC_PDB_2019
extern "C" bool BGSInventoryItem_Stack_op_equals(InventoryStackState const* a1, InventoryStackState const* a2);

// Visits every stack.  src: PC_PDB_2019 0x140421340
int BGSInventoryItem_ForEachStack_5(BGSInventoryItem const* self, Functor const* arFunctor)
{
    int result = 1;
    Stack* p = self->spStackData;
    while (p != NULL)
    {
        if (BGSInventoryItem_Stack_op_equals(p, *arFunctor->m_ppState))
            result = 0;
        else
        {
            ++(*arFunctor->m_pCounter);
            result = 1;
        }
        p = p->m_pNext;
        if (result == 1)
            continue;
        break;
    }
    return result;
}
}   // namespace f4m_140421340

// @f4 0x140421490
// BGSInventoryItem::ForEachStack<<lambda_7f190115afd2b238b8f037e066b1602c> >   bgsinventoryitem.h:265
namespace f4m_1404214a0 {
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

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_7f190115afd2b238b8f037e066b1602c_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack_6(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_7f190115afd2b238b8f037e066b1602c_: finds out whether no other stack has the same data as one stack (its type
// has no name in C++).
struct UniqueStack7f190115 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        if (self != &stack && stack.count != 0 && self->HaveEquivalentStackData(&stack)) {
            unique = false;
        }
        return unique ? BSContainer::kContinue : BSContainer::kStop;
    }

    const InventoryStackState*& self;
    bool& unique;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack_6<UniqueStack7f190115>(UniqueStack7f190115& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_1404214a0

// @f4 0x140421920
// BGSInventoryItem::ForEachStack<TESObjectREFR::FindLeveledItemObjectFunctor>   bgsinventoryitem.h:256
namespace f4m_140421930 {
// src: reasoned
struct SearchNode {
    uint64_t unknown00;
    uint64_t unknown08;
    SearchNode* next;
    void* form;
    uint32_t value;
};

// src: reasoned
struct SearchList {
    uint64_t unknown00;
    SearchNode* head;
};

// What the search is looking for, and what it found.  src: reasoned
struct SearchState {
    uint32_t id;
    uint32_t unknown04;
    void* found;
    void** source;
    uint32_t misses;
    uint32_t value;
};

uint32_t ExtraDataList_GetExtraLevelItemFormID(void* form);

int BGSInventoryItem_ForEachStack(SearchList* list, SearchState* state)
{
    int result = 1;
    SearchNode* node = list->head;
    do {
        if (!node)
            break;
        if (ExtraDataList_GetExtraLevelItemFormID(node->form) == state->id) {
            state->found = *state->source;
            state->value = node->value;
            result = 0;
        } else {
            ++state->misses;
            state->found = 0;
            state->value = 0;
            result = 1;
        }
        node = node->next;
    } while (result == 1);
    return result;
}
}   // namespace f4m_140421930

// @f4 0x140421ef0
// NiObjectNET::GetOrCreateExtraData<<lambda_4a6cf03ddac61ebc18057a83d9773920> >   niobjectnet.h:107
namespace f4m_140421f00 {
struct SubMap_140421f00 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap_140421f00* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_dtor(SubMap_140421f00* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate(SubMap_140421f00* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr_140421f00() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_140421f00 {
    void* lock;
    AutoWriteLock_140421f00(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock_140421f00() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag_140421f00 {
    uint32_t prev;
    AutoTag_140421f00(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_140421f00() {
        etMemContextS = prev;
    }
};

struct Handler_140421f00 {
    uint64_t unk00[4];
    SubMap_140421f00* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler_140421f00::Dispatch(void* a2, void* a3) {
    AutoTag_140421f00 tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr_140421f00(), sizeof(SubMap_140421f00), 0, false);
        SubMap_140421f00* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock_140421f00 guard(&created->lock);
            }
            BSTArray_dtor(created);
            MemoryManager_Deallocate(GetMemMgr_140421f00(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate(subMap, a2, a3);
}
}   // namespace f4m_140421f00

// @f4 0x140422030
// NiObjectNET::GetOrCreateExtraData<<lambda_be24b7a490a1a42e2f5160351d55356f> >   niobjectnet.h:107
namespace f4m_140422040 {
struct SubMap_140422040 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap_140422040* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_dtor(SubMap_140422040* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_2(SubMap_140422040* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr_140422040() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_140422040 {
    void* lock;
    AutoWriteLock_140422040(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock_140422040() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag_140422040 {
    uint32_t prev;
    AutoTag_140422040(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag_140422040() { etMemContextS = prev; }
};

struct Handler_140422040 {
    uint64_t unk00[4];
    SubMap_140422040* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler_140422040::Dispatch(void* a2, void* a3) {
    AutoTag_140422040 tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr_140422040(), sizeof(SubMap_140422040), 0, false);
        SubMap_140422040* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock_140422040 guard(&created->lock);
            }
            BSTArray_dtor(created);
            MemoryManager_Deallocate(GetMemMgr_140422040(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_2(subMap, a2, a3);
}
}   // namespace f4m_140422040

// @f4 0x140422fb0
// `anonymous namespace'::TraverseAttachReferences<<lambda_df62b8daee058e0c57e5eefbdca2bed3> >   tesobjectrefr.cpp:2726
namespace f4m_140422fc0 {
// src: PDB 1.10.155 -- TESObjectREFR::FinishLoadGame traversal lambda
enum BSVisitControl140422fc0 {
    kVisitContinue = 0,
    kVisitStop = 1,
    kVisitSkip = 2
};

class HandleRef140422fc0 {
public:
    virtual void Unknown0();
    virtual void DeleteThis();

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

class ChildEntry140422fc0 {
public:
    virtual void Unknown0();
    ChildEntry140422fc0* next;
};

class SceneNode140422fc0 {
public:
    virtual void Unknown0();
    char pad08[0x18];
    HandleRef140422fc0 handleRef;
    char pad30[0x18];
    char graphHolder[0xb8];
    void* extraList;
};

struct VisitVisitor140422fc0 {
    unsigned char* active;
};

struct SmartPtr140422fc0 {
    SceneNode140422fc0* m_pObject;
};

bool IAnimationGraphManagerHolder_HasAnimationGraphManager(void* graphHolder);
ChildEntry140422fc0* ExtraDataList_GetAttachRefChildren(void* extraList);
void BSPointerHandleManagerInterface_GetSmartPointer_2(ChildEntry140422fc0* entry, SmartPtr140422fc0* child);

// Walks a node and its attached children depth first until the visitor stops.
int TraverseAttachReferences_f(SceneNode140422fc0* node, VisitVisitor140422fc0* visitor)
{
    if (node != nullptr) {
        SceneNode140422fc0* child;
        ChildEntry140422fc0* link;
        SmartPtr140422fc0 spattachChild;
        unsigned int active = IAnimationGraphManagerHolder_HasAnimationGraphManager(node->graphHolder);
        *visitor->active = static_cast<unsigned char>(active);
        int result = *visitor->active != 0;
        if (result == kVisitSkip)
            return 0;

        link = ExtraDataList_GetAttachRefChildren(node->extraList);
        while (link != nullptr) {
            if (result == kVisitStop)
                break;
            spattachChild.m_pObject = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_2(link, &spattachChild);

            // The smart-pointer copy is sequenced before reading its object.
            SmartPtr140422fc0 resolved = spattachChild;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            child = resolved.m_pObject;

            if (child != nullptr)
                result = TraverseAttachReferences_f(child, visitor);
            link = link->next;
            if (child != nullptr)
                child->handleRef.DecRef();
        }
        return result;
    }
    return 0;
}
}   // namespace f4m_140422fc0

// @f4 0x140423170
// BSVisit::TraverseScenegraphAVObjects<<lambda_4ae5afbdce13099843f47c910b7fd7c7> >   bsnodevisitation.h:431
namespace f4m_140423180 {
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

int lambda_4ae5afbd_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_7(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_4ae5afbd_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_7(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140423180

// @f4 0x140423240
// BSVisit::TraverseScenegraphAVObjects<<lambda_5c5ea8f4b4e495b90d7b76c17b4d9798> >   bsnodevisitation.h:431
namespace f4m_140423250 {
struct Node_140423250;
struct Leaf_140423250;

class Object_140423250 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_140423250* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual Leaf_140423250* unka0();
};

struct Leaf_140423250 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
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
    virtual void unk168(int arg);
};

struct Node_140423250 {
    uint8_t unk00[0x128];
    Object_140423250** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

extern void* BSShaderManager_St;

void ShadowSceneNode_AddLight(void* manager, Leaf_140423250* leaf, bool flag);

int BSVisit_TraverseScenegraphAVObjects_2(Object_140423250* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140423250* leaf = object->unka0()) {
            leaf->unk168(0);
            ShadowSceneNode_AddLight(BSShaderManager_St, leaf, true);
        }
        if (Node_140423250* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140423250* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_2(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140423250

// @f4 0x1404233d0
// BSVisit::TraverseScenegraphAVObjects<<lambda_6436565b7883ff176c77bf483b1e3a58> >   bsnodevisitation.h:431
namespace f4m_1404233e0 {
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

int lambda_6436565b_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_8(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_6436565b_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_8(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1404233e0

// @f4 0x140423700
// BSVisit::TraverseScenegraphAVObjects<<lambda_d7f8d49df29616310808c2aa553cf3c1> >   bsnodevisitation.h:431
namespace f4m_140423710 {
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

int lambda_d7f8d49d_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_12(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_d7f8d49d_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_12(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140423710

// @f4 0x1404237d0
// BSVisit::TraverseScenegraphAVObjects<<lambda_d871e1726d5b949c64f3930ddd3c393a> >   bsnodevisitation.h:431
namespace f4m_1404237e0 {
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

int lambda_d871e172_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_d871e172_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1404237e0

// @f4 0x1404238a0
// BSVisit::TraverseScenegraphAVObjects<<lambda_e7c7916477054213e7e76d0bb7abff9e> >   bsnodevisitation.h:431
namespace f4m_1404238b0 {
struct FlagHolder {
    char pad00[0x18];
    uint16_t flags;
};

struct EntryNode {
    char pad00[0x128];
    EntryNode **children;
    char pad130[2];
    uint16_t childCount;
};

struct EntryVtbl {
    char pad00[0x20];
    EntryNode *(__fastcall *getNode)(void *self);
};

struct EntryObj {
    EntryVtbl *vptr;
};

extern FlagHolder *bhkNPCollisionObject_GetbhkNPCollisionObject(void *self);
extern void bhkNPCollisionObject_ReleaseSystemInstance(FlagHolder *holder);
extern void *NiObjectNET_GetExtraData(void *self, const char *name);
extern void BSClothExtraData_SetWorld(void *target, int value);
extern char BSClothExtraData_ExtraDataStr;

int BSVisit_TraverseScenegraphAVObjects_10(void *self, void *context);

int BSVisit_TraverseScenegraphAVObjects_10(void *self, void *context)
{
    int result = 0;

    if (self) {
        FlagHolder *holder = bhkNPCollisionObject_GetbhkNPCollisionObject(self);
        if (holder) {
            bhkNPCollisionObject_ReleaseSystemInstance(holder);
            holder->flags |= 0x80;
        }

        void *found = NiObjectNET_GetExtraData(self, &BSClothExtraData_ExtraDataStr);
        if (found)
            BSClothExtraData_SetWorld(found, 0);

        EntryNode *node = ((EntryObj *)self)->vptr->getNode(self);
        if (node) {
            unsigned int count = node->childCount;
            unsigned int i = 0;
            while (i < count && result != 1) {
                EntryNode *child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_10(child, context);
                ++i;
            }
        }
    }

    return result;
}
}   // namespace f4m_1404238b0

// @f4 0x140423b10
// BSVisit::TraverseScenegraphGeometries<<lambda_428baf660f1d2842650811ae5ea501a1> >   bsnodevisitation.h:165
namespace f4m_140423b20 {
extern char BSLightingShaderProperty_ms_RTTI;

enum BSVisitControl_140423b20
{
    kContinue_140423b20 = 0,
    kStop_140423b20 = 1
};

struct Property_140423b20
{
    virtual void unk00();
    virtual void unk08();
    virtual const void* unk10();

    char field08[0xda];
    unsigned short unkE2;
};

struct Geometry_140423b20
{
    char unk000[0x138];
    Property_140423b20* mpProperty;
};

struct Node_140423b20;

struct SceneObject_140423b20
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_140423b20* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Geometry_140423b20* unk40();
};

struct ChildPointer_140423b20
{
    operator SceneObject_140423b20*() const { return mpObject; }

    SceneObject_140423b20* mpObject;
};

struct ChildArray_140423b20
{
    const ChildPointer_140423b20& operator[](unsigned int auiIndex) const { return mpBase[auiIndex]; }

    ChildPointer_140423b20* mpBase;
    unsigned short musCapacity;
    unsigned short musSize;
};

struct Node_140423b20
{
    char unk000[0x128];
    ChildArray_140423b20 mChildren;
};

struct Visitor_140423b20
{
    BSVisitControl_140423b20 operator()(Geometry_140423b20* apGeometry) const
    {
        if (apGeometry->mpProperty && apGeometry->mpProperty->unk10() == &BSLightingShaderProperty_ms_RTTI)
        {
            apGeometry->mpProperty->unkE2 = 1;
        }
        return kContinue_140423b20;
    }
};

// src: PC_PDB_2019 0x140423b20
BSVisitControl_140423b20 BSVisit_TraverseScenegraphGeometries(SceneObject_140423b20* apAVObject, const Visitor_140423b20& arVisitor)
{
    BSVisitControl_140423b20 result = kContinue_140423b20;
    if (apAVObject)
    {
        Geometry_140423b20* geometry = apAVObject->unk40();
        if (geometry)
        {
            result = arVisitor(geometry);
        }
        else
        {
            Node_140423b20* node = apAVObject->unk20();
            if (node)
            {
                const unsigned int size = node->mChildren.musSize;
                for (unsigned int i = 0; i < size; ++i)
                {
                    if (result == kStop_140423b20)
                    {
                        break;
                    }
                    result = BSVisit_TraverseScenegraphGeometries(node->mChildren[i], arVisitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140423b20

// @f4 0x140423c00
// BSVisit::TraverseScenegraphNPCollision<<lambda_4bdac7d4077d31b242249be4ceeb4aa1> >   bsnodevisitation.h:241
namespace f4m_140423c10 {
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

int lambda_4bdac7d4_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_2(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_4bdac7d4_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_2(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140423c10

// @f4 0x140423ce0
// BSVisit::TraverseScenegraphNPCollision<<lambda_65fa405ff1e127ed01a7f425d32bd201> >   bsnodevisitation.h:241
namespace f4m_140423cf0 {
// Whether a scene graph walk goes on or stops.
enum BSVisitControl_140423cf0 {
    kContinue_140423cf0 = 0,
    kStop_140423cf0 = 1
};

// The physics data a collision object points at; the walk marks it.
struct CollisionData_140423cf0 {
    uint8_t pad00[0x20];
    bool bMarked;
};

class CollisionObject_140423cf0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void* unkc8();

    uint8_t pad08[0x18];
    CollisionData_140423cf0* pData;
};

class Node_140423cf0;

class AVObject_140423cf0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_140423cf0* unk20();

    uint8_t pad08[0x100 - 0x08];
    CollisionObject_140423cf0* m_spCollisionObject;
    uint8_t pad108[0x120 - 0x108];
};

class Node_140423cf0 : public AVObject_140423cf0 {
public:
    void* childrenVtable;
    AVObject_140423cf0** children;
    uint16_t capacity;
    uint16_t size;
};

// The visitor: marks the physics data of each collision object it reaches.
struct Visitor_140423cf0 {
    BSVisitControl_140423cf0 operator()(CollisionObject_140423cf0* collision) const
    {
        if (collision->unkc8() && collision->pData)
            collision->pData->bMarked = true;
        return kContinue_140423cf0;
    }
};

// src: PC_PDB_2019 0x140423cf0
BSVisitControl_140423cf0 BSVisit_TraverseScenegraphNPCollision_3(AVObject_140423cf0* apAVObject, const Visitor_140423cf0& visitor)
{
    BSVisitControl_140423cf0 result = kContinue_140423cf0;
    if (apAVObject) {
        CollisionObject_140423cf0* collision = apAVObject->m_spCollisionObject;
        if (collision)
            result = visitor(collision);
        Node_140423cf0* node = apAVObject->unk20();
        if (node) {
            uint32_t count = node->size;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == kStop_140423cf0)
                    break;
                AVObject_140423cf0* child = node->children[i];
                result = BSVisit_TraverseScenegraphNPCollision_3(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140423cf0

// @f4 0x140423da0
// BSVisit::TraverseScenegraphNPCollision<<lambda_a848c772d79f1f32af1e037d5a1098fe> >   bsnodevisitation.h:241
namespace f4m_140423e80 {
int BSVisit_TraverseScenegraphNPCollision_4(__int64, __int64);

int BSVisit_TraverseScenegraphNPCollision_4(__int64 a0, __int64 a1)
{
    uint32_t v1005;
    __int64 v1006;
    int v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;

    __int64 v1024;

    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1044;
    __int64 v1045;
    __int64 v1050;
    __int64 v_lh2;
    unsigned int v1059;
    int v_lh0;
    __int64 v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    __int64 v1064;
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(a0));
    v1007 = (int)(v1005);
    __int64 v1015;
    if ((__int64)(a0) != (__int64)0) {
        __int64 v1025;
        v1008 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 256));
        if (v1008 != (__int64)0) {
            v1009 = (__int64)(*(__int64*)((char*)(v1008)));
            v1010 = (__int64)(v1008);
            v1015 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1009) + 200)))((__int64)(v1010));
            if (v1015 != (__int64)0) {
                v1024 = (__int64)((__int64)(a1));
                v1025 = (__int64)(*(__int64*)((char*)(v1024)));
                if ((__int64)*(__int64*)((char*)(v1025)) == (__int64)(v1007)) {
                    *(__int64*)((char*)(v1025)) = (__int64)(v1008);
                }
                v1026 = (__int64)(*(__int64*)((char*)(v1024) + 8));
                *(int*)((char*)(v1026)) += (int)1;
                v1027 = (__int64)(*(__int64*)((char*)(v1024) + 16));
                v1028 = (__int64)(*(__int64*)((char*)(v1008)));
                v1029 = (__int64)(*(__int64*)((char*)(v1027)));
                v1030 = (__int64)(v1008);
                ((void (*)(__int64, __int64))(*(__int64*)((char*)(v1028) + 360)))((__int64)(v1030), (__int64)(v1029));
            }
        }
        v1044 = (__int64)(*(__int64*)((char*)(v1006)));
        v1045 = (__int64)(v1006);
        v1050 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1044) + 32)))((__int64)(v1045));
        v_lh2 = (__int64)(v1050);
        if (v1050 != (__int64)0) {
            v1059 = (unsigned int)(*(unsigned short*)((char*)(v1050) + 306));
            v_lh0 = (int)(v1059);
            if (v1059 != (unsigned int)0) {
                v1060 = (__int64)((__int64)(a1));
                v1061 = (__int64)(v1005);
                L140423f12:;
                if (v1007 != (int)1) {
                    v1062 = (__int64)(*(__int64*)((char*)(v1050) + 296));
                    v1063 = (__int64)(v1060);
                    v1064 = (__int64)(*(__int64*)((char*)(v1061) + v1062));
                    v1007 = (int)(BSVisit_TraverseScenegraphNPCollision_4((__int64)(v1064), (__int64)(v1063)));
                    v1005 = v1005 + (uint32_t)1;
                    v1061 = (__int64)(v1061 + (__int64)8);
                    v1050 = (__int64)(v_lh2);
                    if (v1005 < (uint32_t)(v_lh0)) goto L140423f12;
                }
            }
        }
    }
    return v1007;
}
}   // namespace f4m_140423e80

// @f4 0x140423e80
// BSVisit::TraverseScenegraphNPCollision<<lambda_c4262e3a1fba1b06db7bff1348c050af> >   bsnodevisitation.h:241
namespace f4m_140423f60 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace BSVisit
{
enum BSVisitControl
{
    kContinue = 0,
    kStop = 1,
    kSkipChildren = 2
};
}

class NiNode;
class bhkNPCollisionObject;

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void CollisionReserved00();
    virtual void CollisionReserved01();
    virtual void CollisionReserved02();
    virtual void CollisionReserved03();
    virtual void CollisionReserved04();
    virtual void CollisionReserved05();
    virtual void CollisionReserved06();
    virtual void CollisionReserved07();
    virtual void CollisionReserved08();
    virtual void CollisionReserved09();
    virtual void CollisionReserved10();
    virtual void CollisionReserved11();
    virtual void CollisionReserved12();
    virtual void CollisionReserved13();
    virtual void CollisionReserved14();
    virtual void CollisionReserved15();
    virtual void CollisionReserved16();
    virtual void CollisionReserved17();
    virtual void CollisionReserved18();
    virtual void CollisionReserved19();
    virtual void CollisionReserved20();
    virtual void CollisionReserved21();
    virtual void CollisionReserved22();
    virtual void CollisionReserved23();
    virtual bhkNPCollisionObject* AsbhkNPCollisionObject();
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void ObjectReserved01();
    virtual void ObjectReserved02();
    virtual void ObjectReserved03();
    virtual NiNode* IsNode();

    uint8_t ucObjectData[0xF8];
    NiCollisionObject* m_spCollisionObject;
};

class NiTObjectArray
{
public:
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;

    uint16_t GetSize() const { return m_usSize; }
    NiAVObject* GetAt(uint32_t uiIndex) const { return m_pBase[uiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    uint8_t ucNodeData[0x20];
    NiTObjectArray m_children;
};

// Visitor that records the first collision object it is shown and stops the traversal there.
struct FindNPCollisionVisitor
{
    NiCollisionObject** ppCollisionObject;

    BSVisit::BSVisitControl operator()(NiCollisionObject* apCollisionObject) const
    {
        *ppCollisionObject = apCollisionObject;
        return *ppCollisionObject != 0 ? BSVisit::kStop : BSVisit::kContinue;
    }
};

// src: PC_PDB_2019 0x140424040
// BSVisit::TraverseScenegraphNPCollision<<lambda_cdd2bb87b239c9bcd6ebe5cfff6b9008> > in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): BSVisit::TraverseScenegraphNPCollision<<lambda_cdd2bb87b239c9bcd6ebe5cfff6)
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_5(NiAVObject* apAVObject, const FindNPCollisionVisitor& visitor)
{
    BSVisit::BSVisitControl eResult = BSVisit::kContinue;
    if (apAVObject)
    {
        NiCollisionObject* pCollisionObject = apAVObject->m_spCollisionObject;
        if (pCollisionObject && pCollisionObject->AsbhkNPCollisionObject())
        {
            eResult = visitor(pCollisionObject);
        }
        if (eResult == BSVisit::kSkipChildren)
        {
            eResult = BSVisit::kContinue;
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                uint32_t uiCount = pNode->m_children.GetSize();
                for (uint32_t i = 0; i < uiCount && eResult != BSVisit::kStop; ++i)
                {
                    eResult = BSVisit_TraverseScenegraphNPCollision_5(pNode->m_children.GetAt(i), visitor);
                }
            }
        }
    }
    return eResult;
}
}   // namespace f4m_140423f60

// @f4 0x140424030
// BSVisit::TraverseScenegraphNPCollision<<lambda_cdd2bb87b239c9bcd6ebe5cfff6b9008> >   bsnodevisitation.h:241
namespace f4m_140424040 {
namespace BSVisit
{
enum BSVisitControl
{
    kContinue = 0,
    kStop = 1,
    kSkipChildren = 2
};
}

class NiNode;
class bhkNPCollisionObject;

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void CollisionReserved00();
    virtual void CollisionReserved01();
    virtual void CollisionReserved02();
    virtual void CollisionReserved03();
    virtual void CollisionReserved04();
    virtual void CollisionReserved05();
    virtual void CollisionReserved06();
    virtual void CollisionReserved07();
    virtual void CollisionReserved08();
    virtual void CollisionReserved09();
    virtual void CollisionReserved10();
    virtual void CollisionReserved11();
    virtual void CollisionReserved12();
    virtual void CollisionReserved13();
    virtual void CollisionReserved14();
    virtual void CollisionReserved15();
    virtual void CollisionReserved16();
    virtual void CollisionReserved17();
    virtual void CollisionReserved18();
    virtual void CollisionReserved19();
    virtual void CollisionReserved20();
    virtual void CollisionReserved21();
    virtual void CollisionReserved22();
    virtual void CollisionReserved23();
    virtual bhkNPCollisionObject* AsbhkNPCollisionObject();
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void ObjectReserved01();
    virtual void ObjectReserved02();
    virtual void ObjectReserved03();
    virtual NiNode* IsNode();

    uint8_t ucObjectData[0xF8];
    NiCollisionObject* m_spCollisionObject;
};

class NiTObjectArray
{
public:
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;

    uint16_t GetSize() const { return m_usSize; }
    NiAVObject* GetAt(uint32_t uiIndex) const { return m_pBase[uiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    uint8_t ucNodeData[0x20];
    NiTObjectArray m_children;
};

// Visitor that records the first collision object it is shown and stops the traversal there.
struct FindNPCollisionVisitor
{
    NiCollisionObject** ppCollisionObject;

    BSVisit::BSVisitControl operator()(NiCollisionObject* apCollisionObject) const
    {
        *ppCollisionObject = apCollisionObject;
        return *ppCollisionObject != 0 ? BSVisit::kStop : BSVisit::kContinue;
    }
};

// src: PC_PDB_2019 0x140424040
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_6(NiAVObject* apAVObject, const FindNPCollisionVisitor& visitor)
{
    BSVisit::BSVisitControl eResult = BSVisit::kContinue;
    if (apAVObject)
    {
        NiCollisionObject* pCollisionObject = apAVObject->m_spCollisionObject;
        if (pCollisionObject && pCollisionObject->AsbhkNPCollisionObject())
        {
            eResult = visitor(pCollisionObject);
        }
        if (eResult == BSVisit::kSkipChildren)
        {
            eResult = BSVisit::kContinue;
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                uint32_t uiCount = pNode->m_children.GetSize();
                for (uint32_t i = 0; i < uiCount && eResult != BSVisit::kStop; ++i)
                {
                    eResult = BSVisit_TraverseScenegraphNPCollision_6(pNode->m_children.GetAt(i), visitor);
                }
            }
        }
    }
    return eResult;
}
}   // namespace f4m_140424040

// @f4 0x140424110
// BSVisit::TraverseScenegraphNodes<<lambda_6afb665bd2adc4fdbb2983f6c43a0686> >   bsnodevisitation.h:92
namespace f4m_140424120 {
// BSVisit_TraverseScenegraphNodes_3: walks a scene graph depth first. Each node is handed to lambda_6afb665b_op_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_6afb665b_op_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_3(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_6afb665b_op_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_3(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140424120

// @f4 0x140424550
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_140424560 {
struct hkVector4_140424560
{
    __m128 m_quad;
};

struct hkTransform_140424560
{
    hkVector4_140424560 m_col0;
    hkVector4_140424560 m_col1;
    hkVector4_140424560 m_col2;
    hkVector4_140424560 m_translation;
};

struct QueryFilterData_140424560
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_140424560 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_140424560 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_140424560 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_140424560* queryFilterData, void* targetShape, hkTransform_140424560* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_140424560* targetFilterData, void* queryInfo, const hkTransform_140424560* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_140424560 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_140424560

// @f4 0x1404247e0
// BGSObjectInstanceT<TESObjectARMO>::BGSObjectInstanceT<TESObjectARMO>
namespace f4m_1404247f0 {
void BGSObjectInstance_ctor(void* apThis);

void* BGSObjectInstanceT_ctor(void* apThis)
{
	BGSObjectInstance_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1404247f0

// @f4 0x140425620
// `anonymous namespace'::BGSHavokSaveData::BGSHavokSaveData   tesobjectrefr.cpp:3145
namespace f4m_140425630 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* __restrict m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    uint32_t m38; // +0x38
    char pad3c[0x4];
    void* m40; // +0x40
    void* m48; // +0x48
    void* __restrict m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    char m70; // +0x70
};

void BSTObjectArenaScrapAllocBase_ctor(void*) throw();
void* BGSHavokSaveData_ctor(Object* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    apArg1->m8 = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m28)[0] = 0;
    (&apArg1->m30)[0] = 0;
    (&apArg1->m38)[0] = 0;
    (&apArg1->m10)[0] = &apArg1->m8;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    return apArg1;
}
}   // namespace f4m_140425630

// @f4 0x140425ae0
// GetBestAmmoFunctor::GetBestAmmoFunctor   tesobjectrefr.cpp:20140
namespace f4m_140425af0 {
// vftables bound by the shared symbol map (src: RTTI).
extern char DAT_142c893a8;
extern char DAT_142c893d8;

void BGSObjectInstance_ctor_2(void* object, void* first, void* second);

// src: RTTI (GetBestAmmoFunctor vftable reference in this function).
struct GetBestAmmoFunctor {
    void* vftable;
    void* source;
    void* boundObject;
    void* handle;
    int index;
    float bestScore;

    GetBestAmmoFunctor(void* source);
};

GetBestAmmoFunctor::GetBestAmmoFunctor(void* source) {
    this->source = source;
    this->vftable = &DAT_142c893a8;
    BGSObjectInstance_ctor_2(&this->boundObject, 0, 0);
    this->index = 0;
    this->vftable = &DAT_142c893d8;
    this->bestScore = -3.4028234663852886e38f;
}
}   // namespace f4m_140425af0

// @f4 0x140425b30
// GetBestArmorFunctor::GetBestArmorFunctor   tesobjectrefr.cpp:20155
namespace f4m_140425b40 {
// src: PC_PDB_2019 0x140425b40 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class TBO_InstanceData;
class TESForm;

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance();

    uint8_t data[0x10];
};

class InventoryScoringFunctor
{
public:
    InventoryScoringFunctor(void* aunk08) : unk08(aunk08), unk20(0), unk24((uint32_t)0xff7fffff), m10(0, 0) {}
    virtual ~InventoryScoringFunctor();

    void* unk08;   // 08
    BGSObjectInstance m10;   // 10
    uint32_t unk20;   // 20
    uint32_t unk24;   // 24
};

enum BIPED_OBJECT {};

class GetBestArmorFunctor : public InventoryScoringFunctor
{
public:
    GetBestArmorFunctor(TESForm const*, BIPED_OBJECT, bool);

    BIPED_OBJECT eBipedObject;   // 28 BIPED_OBJECT
    bool bUseCannotWear;   // 2C
};

GetBestArmorFunctor::GetBestArmorFunctor(TESForm const* apUser, BIPED_OBJECT aeBipedObject, bool abUseCannotWear)
    : InventoryScoringFunctor((void*)apUser), eBipedObject((BIPED_OBJECT)(uint32_t)aeBipedObject), bUseCannotWear(abUseCannotWear)
{
}
}   // namespace f4m_140425b40

// @f4 0x140425ba0
// GetBestLightFunctor::GetBestLightFunctor   tesobjectrefr.cpp:20188
namespace f4m_140425bb0 {
extern "C" void* DAT_142c893a8;
extern "C" void* DAT_142c89408;
extern "C" void BGSObjectInstance_ctor_2(void* self, uint64_t a, uint64_t b);

struct FUN_140425bb0_Struct {
    void* vtable;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" FUN_140425bb0_Struct* GetBestLightFunctor_ctor(FUN_140425bb0_Struct* self, void* arg)
{
    self->unk08 = arg;
    self->vtable = &DAT_142c893a8;
    BGSObjectInstance_ctor_2(reinterpret_cast<uint8_t*>(self) + 0x10, 0, 0);
    self->unk20 = 0;
    self->vtable = &DAT_142c89408;
    self->unk24 = 0xFF7FFFFF;
    return self;
}
}   // namespace f4m_140425bb0

// @f4 0x140425bf0
// GetBestWeaponFunctor::GetBestWeaponFunctor   tesobjectrefr.cpp:20082
namespace f4m_140425c00 {
// InventoryScoringFunctor vftable, then GetBestWeaponFunctor vftable.
extern const unsigned char DAT_142c893a8[];
extern const unsigned char DAT_142c893c0[];
// BIPED_OBJECT values indexed by WEAPON_TYPE.
extern const int weaponToBipedObject[];

extern "C" void BGSObjectInstance_ctor_2(void* pInstance, void* pArg2, void* pArg3);

struct TESForm;

struct BGSObjectInstance {
    char storage[0x10];
};

// GetBestWeaponFunctor  // src: PDB 1.10.155
struct GetBestWeaponFunctor {
    const unsigned char* __vftable;
    const TESForm* pUser;
    BGSObjectInstance BestCandidate;
    unsigned int uiBestCandidateCount;
    float fBestScore;
    int eCombatWeaponType;
    int eWeaponType;
    int eBipedObject;
};

// GetBestWeaponFunctor::GetBestWeaponFunctor  // src: PDB 1.10.155
GetBestWeaponFunctor* GetBestWeaponFunctor_ctor(GetBestWeaponFunctor* pThis,
                                    const TESForm* apUser,
                                    int aeCWType,
                                    int aeWType,
                                    bool abUseCannotWear)
{
    pThis->pUser = apUser;
    pThis->__vftable = DAT_142c893a8;
    BGSObjectInstance_ctor_2(&pThis->BestCandidate, nullptr, nullptr);
    pThis->__vftable = DAT_142c893c0;
    pThis->uiBestCandidateCount = 0;
    pThis->fBestScore = -3.402823466e38f;
    pThis->eCombatWeaponType = aeCWType;
    pThis->eWeaponType = aeWType;
    pThis->eBipedObject = -1;
    if (abUseCannotWear) {
        pThis->eBipedObject = (static_cast<unsigned int>(aeWType) <= 0xB)
                                 ? weaponToBipedObject[aeWType]
                                 : 0x20;
    }
    return pThis;
}
}   // namespace f4m_140425c00

// @f4 0x140426040
// `anonymous namespace'::TESObjectREFRFactory::TESObjectREFRFactory   tesobjectrefr.cpp:331
namespace f4m_140426050 {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char DAT_142c884e8[];

uint64_t TESObjectREFRFactory_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c884e8);
    IFormFactory_RegisterFormFactory(0x40, arg1);
    return arg1;
}
}   // namespace f4m_140426050

// @f4 0x140426070
// bhkPickData::bhkPickData   bhkworld.h:748
namespace f4m_140426080 {
// The startup initializer computes this translation unit's fBS2HkScaleSC.
extern float fHk2BSScaleSC;
static const float fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;

class CFilter
{
public:
    unsigned int uiFilter;
};

// src: PC_PDB_2019 0x14005b300 and 0x14027bd40 (world base classes)
class hknpWorld : public hkReferencedObject
{
};

class hknpBSWorld : public hknpWorld
{
};
class hknpCollisionQueryCollector;

// src: PC_PDB_2019 0x1415e8300 (ray fields)
struct hkcdRay
{
    void setOriginDirection(const hkVector4f& origin, const hkVector4f& direction, const hkSimdFloat32& fraction);

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// @f4-second-body 0x14042fcf0
inline void hkcdRay::setOriginDirection(const hkVector4f& origin, const hkVector4f& direction,
    const hkSimdFloat32& fraction)
{
    hkVector4f rayDirection;
    rayDirection.setXYZ_W(direction, fraction);
    rayDirection.zeroIfTrue(rayDirection.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(rayDirection);
    invDirection.setInt24W(rayDirection.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    m_direction = rayDirection;
    m_invDirection = invDirection;
    m_origin = origin;
}

// Material handle type and tag are named in the PC PDB.
struct hknpMaterialIdBaseDiscriminant;

struct hknpMaterialId : hkHandle<uint16_t, 0xffff, hknpMaterialIdBaseDiscriminant>
{
    using hkHandle<uint16_t, 0xffff, hknpMaterialIdBaseDiscriminant>::operator=;
};

// src: PC_PDB_2019 0x140828ed0
struct hknpQueryFilterData
{
    hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};

struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        uiUnknown00 = 0;
        ucUnknown18 = 0;
    }

    uint64_t uiUnknown00;  // meaning unknown
    hknpQueryFilterData filterData;  // name is a guess, from its type
    uint8_t ucUnknown18;   // meaning unknown
};

struct hkcdRayQueryFlags
{
    enum Enum {};
};

// src: PC_PDB_2019 0x1415227b0
struct hknpRayCastQuery : hknpCollisionQuery
{
    hknpRayCastQuery()
    {
        m_flags.clear();
    }

    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        kUnknown0 = 0  // name is a guess
    };
};

// src: PC_PDB_2019 0x14062f7a0
struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    using hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>::operator=;
};

// src: PC_PDB_2019 0x1402515c0 (result fields)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId uiUnknown00;  // meaning unknown
        hknpMaterialId uiUnknown04;  // meaning unknown
        uint32_t uiUnknown08;  // meaning unknown
        uint32_t uiUnknown0C;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
    };

    hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = hknpCollisionQueryType::kUnknown0;
        m_hitResult = 0;
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.uiUnknown00 = hknpBodyId::invalid();
        m_queryBodyInfo.uiUnknown08 = 0xffffffff;
        m_queryBodyInfo.uiUnknown04 = hknpMaterialId::invalid();
        m_queryBodyInfo.uiUnknown0C = 0;
        m_queryBodyInfo.uiUnknown10 = 0;
        m_hitBodyInfo.uiUnknown00 = hknpBodyId::invalid();
        m_hitBodyInfo.uiUnknown08 = 0xffffffff;
        m_hitBodyInfo.uiUnknown04 = hknpMaterialId::invalid();
        m_hitBodyInfo.uiUnknown0C = 0;
        m_hitBodyInfo.uiUnknown10 = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<uint32_t> m_hitResult;
};

struct hknpRayCastQueryResult : hknpCollisionResult
{
};

class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        kUnknown3 = 3  // name is a guess
    };

    bhkPickData(CFilter aiFilter, const NiPoint3& arStart, const NiPoint3& arDir, float afLen);

    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

// src: PC_PDB_2019 0x140426080
bhkPickData::bhkPickData(CFilter aiFilter, const NiPoint3& arStart, const NiPoint3& arDir, float afLen)
    : CustomCollideLayers(0), pnpCollector(0), eCollectorType(kUnknown3),
      IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false)
{
    hkVector4f start;
    start(0) = arStart.x * fBS2HkScaleSC_f;
    start(1) = arStart.y * fBS2HkScaleSC_f;
    start(2) = arStart.z * fBS2HkScaleSC_f;
    start(3) = 0.0f;

    hkVector4f dir;
    dir(0) = arDir.x;
    dir(1) = arDir.y;
    dir(2) = arDir.z;
    dir(3) = 0.0f;

    npCastQuery.m_ray.setOriginDirection(start, dir, hkSimdFloat32(afLen * fBS2HkScaleSC_f));
    npCastQuery.filterData.m_collisionFilterInfo = aiFilter.uiFilter;
}
}   // namespace f4m_140426080

// @f4 0x140426280
// BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *>::~BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *>
namespace f4m_140426290 {
struct BSTEventSourceBSAnimationGraphEvent;  // BSTEventSource<BSAnimationGraphEvent>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTEventSource<BSAnimationGraphEvent>*, BSScrapArrayAllocator>
struct BSTEventSourceBSAnimationGraphEventPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTEventSourceBSAnimationGraphEventPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140426290

// @f4 0x140426310
// BSScrapArray<BSTTuple<bhkNPCollisionObject *,bhkNPCollisionObject *> >::~BSScrapArray<BSTTuple<bhkNPCollisionObject *,bhkNPCollisionObject *> >
namespace f4m_140426320 {
struct BSTTupleBhkNPCollisionObjectBhkNPCollisionObject;  // BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>, BSScrapArrayAllocator>
struct BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_4();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap::BSScrapArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140426320

// @f4 0x140426340
// BSScrapArray<`anonymous namespace'::ColObjSaveLoad>::~BSScrapArray<`anonymous namespace'::ColObjSaveLoad>
namespace f4m_140426350 {
struct Anonymous_namespace_ColObjSaveLoad;  // `anonymous_namespace'::ColObjSaveLoad
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::ColObjSaveLoad, BSScrapArrayAllocator>
struct Anonymous_namespace_ColObjSaveLoadArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_5();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_ColObjSaveLoadArrayScrap::BSScrapArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140426350

// @f4 0x140426370
// BSScrapArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >::~BSScrapArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >
namespace f4m_140426380 {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_6();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap::BSScrapArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140426380

// @f4 0x1404263a0
// BSScrapArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount> >::~BSScrapArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount> >
namespace f4m_1404263b0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_dtor_7(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_1404263b0

// @f4 0x140426820
// BSTEventSource<ActorValueEvents::ActorValueChangedEvent>::~BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
namespace f4m_140426830 {
struct ActorValueEvents_ActorValueChangedEventSink;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct ActorValueEvents_ActorValueChangedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
struct ActorValueEvents_ActorValueChangedEventSource {
    BSSpinLock lock;
    ActorValueEvents_ActorValueChangedEventSinkPtrArray sinks;
    ActorValueEvents_ActorValueChangedEventSinkPtrArray pendingRegisters;
    ActorValueEvents_ActorValueChangedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void ActorValueEvents_ActorValueChangedEventSource::BSTEventSource_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140426830

// @f4 0x1404268c0
// BSTEventSource<Activation::Event>::~BSTEventSource<Activation::Event>
namespace f4m_1404268d0 {
struct Activation_EventSink;  // BSTEventSink<Activation::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct Activation_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Activation::Event>
struct Activation_EventSource {
    BSSpinLock lock;
    Activation_EventSinkPtrArray sinks;
    Activation_EventSinkPtrArray pendingRegisters;
    Activation_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_2();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Activation_EventSource::BSTEventSource_dtor_2()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1404268d0

// @f4 0x140426f70
// `anonymous namespace'::CurrentPlaneCollector::~CurrentPlaneCollector
namespace f4m_140426f80 {
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct FUN_140426f80_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    void* unk20;
};

extern "C" void CurrentPlaneCollector_dtor(FUN_140426f80_Struct* self)
{
    void* ref = self->unk20;
    if (ref != nullptr) {
        long* counter = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8);
        if (_InterlockedDecrement(counter) == 0) {
            void** vtable = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(void*)>(vtable[1])(ref);
        }
    }
    if (self->unk08 != 0) {
        BSScrapArrayAllocator_Deallocate(self);
        self->unk18 = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x18);
}
}   // namespace f4m_140426f80

// @f4 0x1404270d0
// LOADED_REF_DATA::~LOADED_REF_DATA
namespace f4m_1404270e0 {
extern "C" {
    void BSModelDB_HandleListHead_Clear(void* param);
}

struct RefCountedObject {
    void* vtable;
    uint32_t refCount;
};

struct TargetContainer {
    void* unk_field_0;
    RefCountedObject* obj;
};

void LOADED_REF_DATA_dtor(TargetContainer* self) {
    RefCountedObject* obj = self->obj;

    if (obj != nullptr) {
        if (_InterlockedDecrement((long*)&obj->refCount) == 0) {
            void** vtable_ptr = (void**)obj->vtable;
            typedef void (*DestructorFn)(void*);
            DestructorFn destructor = (DestructorFn)vtable_ptr[1];
            destructor(obj);
        }
    }

    BSModelDB_HandleListHead_Clear(self);
}
}   // namespace f4m_1404270e0

// @f4 0x140427140
// RemoveOutfitItemsFunctor::~RemoveOutfitItemsFunctor
namespace f4m_140427150 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void RemoveOutfitItemsFunctor_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace f4m_140427150

// @f4 0x140427180
// `anonymous namespace'::TESObjectREFRFactory::~TESObjectREFRFactory   tesobjectrefr.cpp:332
namespace f4m_140427190 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142c884e8[];
void IFormFactory_UnregisterFormFactory(unsigned char);
void IFormFactory_dtor(Object*);

void TESObjectREFRFactory_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c884e8;
	IFormFactory_UnregisterFormFactory(0x40);
	IFormFactory_dtor(apThis);
}
}   // namespace f4m_140427190

// @f4 0x1404271e0
// BGSWaterCollisionManager::AutoWater::operator new   bgswatercollisionmanager.h:208
namespace f4m_1404271f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BGSWaterCollisionManager_AutoWater_op_new(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_1404271f0

// @f4 0x140427270
// TESObjectREFR::operator delete   tesobjectrefr.h:389
namespace f4m_140427280 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void TESObjectREFR_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_140427280

// @f4 0x140427e30
// CollectUsedUniqueIDsVisitor::operator()   tesobjectrefr.cpp:18537
namespace f4m_140427e40 {
void BGSInventoryItem_ForEachExtraList_5(void*, void*);

int CollectUsedUniqueIDsVisitor_op_call(void* apArg1, void* apArg2)
{
    BGSInventoryItem_ForEachExtraList_5(apArg2, apArg1);
    return 1;
}
}   // namespace f4m_140427e40

// @f4 0x140427e50
// CollectUsedUniqueIDsVisitor::operator()   tesobjectrefr.cpp:18524
namespace f4m_140427e60 {
struct CollectUsedUniqueIDsVisitor;
struct Object2;

struct CollectUsedUniqueIDsVisitor
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20;
};

void ExtraDataList_GetUniqueID(void*, void*, void*);
unsigned char BSTScatterTableKernel_SetAt(Object2*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash(Object2*);
void BSCRC32_GenerateCRC(void*, int, int);

int CollectUsedUniqueIDsVisitor_op_call_2(CollectUsedUniqueIDsVisitor* apThis, void* arExtra)
{
    int tmp;
    unsigned short tmp2;
    int tmp3;
    unsigned char tmp4;
    char tmp5;
    tmp = 0;
    tmp2 = 0;
    ExtraDataList_GetUniqueID(arExtra, &tmp2, &tmp);
    if (tmp2 != 0)
    {
        tmp4 = 1;
        Object2* sub = (Object2*)&apThis->m8;
        BSCRC32_GenerateCRC(&tmp3, tmp2, 0);
        int value2 = tmp3;
        void* field = sub->m20;
        void* scratch = &tmp5;
        (&scratch)[0] = &tmp5;
        unsigned char result = BSTScatterTableKernel_SetAt(sub, field, tmp3, &tmp2, &tmp4, scratch);
        if (result == 0)
        {
            do
            {
                BSTScatterTableBase_Rehash(sub);
                field = sub->m20;
                void* scratch2 = &tmp5;
                (&scratch2)[0] = &tmp5;
                result = BSTScatterTableKernel_SetAt(sub, field, value2, &tmp2, &tmp4, scratch2);
            } while (result == 0);
        }
    }
    return 1;
}
}   // namespace f4m_140427e60

// @f4 0x140428350
// FindOutfitFunctor::operator()   tesobjectrefr.cpp:16860
namespace f4m_140428360 {
extern "C" void BGSInventoryItem_ForEachExtraList_4(void* self, void* arg);

struct Obj_140428360 {
    uint64_t unk00;
    void* unk08;
    uint8_t unk10;
};

extern "C" bool FindOutfitFunctor_op_call(Obj_140428360* self, void** arg)
{
    void* p = self->unk08;
    if (p == nullptr || p == *arg) {
        BGSInventoryItem_ForEachExtraList_4(arg, self);
    }
    return self->unk10 == 0;
}
}   // namespace f4m_140428360

// @f4 0x140428670
// HasQuestObjectFunctor::operator()   tesobjectrefr.cpp:19838
namespace f4m_140428680 {
struct Object;
struct Object2;
struct HasQuestObjectFunctor;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    void* m18;
};

struct HasQuestObjectFunctor
{
    unsigned char m0;
};

unsigned char ExtraDataList_HasQuestObjectAlias(void*);

int HasQuestObjectFunctor_op_call(HasQuestObjectFunctor* apThis, Object* arItem)
{
    unsigned int result = 0;
    void* value;
    Object2* cur;
    value = arItem->m8;
    cur = (Object2*)value;
    int value3;
    do
    {
        if (cur == 0)
        {
            goto L_45;
        }
        value3 = 1;
        if (ExtraDataList_HasQuestObjectAlias(cur->m18) != 0)
        {
            apThis->m0 = 1;
            value3 = result;
        }
        cur = (Object2*)cur->m10;
    } while (value3 == 1);
    L_45: ;
    result = (apThis->m0 == result);
    return result != 0;
}
}   // namespace f4m_140428680

// @f4 0x1404289d0
// RemoveOutfitItemsFunctor::operator()   tesobjectrefr.cpp:16693
namespace f4m_1404289e0 {
// src: PC_PDB_2019 0x1404289e0

// The block of inline elements and capacity of a small dynamic array; the top bit of the
// capacity word says the elements live in the inline block instead of a heap block.
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacity : 31;   // 0x00
    uint32_t isInline : 1;    // 0x00
    union {
        void* data;           // 0x08 heap block
        int inlineItems[4];   // 0x08 inline elements
    };
};

template <unsigned N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
};

// The array base's constructor and destructor, bound to their addresses in the shared map.
void BSTArrayBase_ctor(BSTArrayBase* self);
void BSTArrayBase_dtor(BSTArrayBase* self);

// A dynamic array: the allocator block first, then the element count.
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        allocator.capacity = 0;
        allocator.isInline = 1;
        BSTArrayBase_ctor(&base);
    }

    void Add(T const& arValue) {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != 0xFFFFFFFFu) {
            T* items = allocator.isInline != 0 ? reinterpret_cast<T*>(allocator.inlineItems) : static_cast<T*>(allocator.data);
            T* slot = items + index;
            if (slot != 0) {
                *slot = arValue;
            }
        }
    }

    void Release() {
        if (allocator.isInline != 0 || allocator.data != 0) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

namespace BSContainer {
enum ForEachResult {
    kContinue = 1
};
}

class TESBoundObject;
class TESObjectREFR;
class NiPoint3;

// A handle that refers to a reference; it is returned by value through a caller buffer.
template <class T>
class BSPointerHandle {
public:
    BSPointerHandle(BSPointerHandle const& arOther);
    uint32_t handle;
};

// What a reference drops: the item, how many, why, and where it goes.
class TESObjectREFR {
public:
    typedef BSTArray<int, BSTSmallArrayHeapAllocator<16> > StackIndexArray;

    class RemoveItemData {
    public:
        RemoveItemData(TESBoundObject* apObject, int aCount, int aReason, uint32_t aStackIndex,
                       TESObjectREFR* apMoveTo, NiPoint3 const* apPos, NiPoint3 const* apRot)
            : m_stacks(), m_object(apObject), m_count(aCount), m_reason(aReason),
              m_moveTo(apMoveTo), m_pos(apPos), m_rot(apRot)
        {
            if (aStackIndex != 0xFFFFFFFFu) {
                m_stacks.Add(static_cast<int>(aStackIndex));
            }
        }

        ~RemoveItemData() {}   // the stack list frees itself through the array's own cleanup

        StackIndexArray m_stacks;      // 0x00 the inventory stacks the item is taken from
        TESBoundObject* m_object;      // 0x20
        int m_count;                   // 0x28
        int m_reason;                  // 0x2C
        TESObjectREFR* m_moveTo;       // 0x30
        NiPoint3 const* m_pos;         // 0x38
        NiPoint3 const* m_rot;         // 0x40
    };

    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091();
    virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108();
    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& arData);

    // The reference whose outfit items are being walked, and one outfit slot of its inventory.
    class HandleOutfitItemsFunctor {
    public:
        typedef int SecondData;

        char pad00[0x28];      // 0x08
        TESObjectREFR* refr;   // 0x30
        char pad38[8];         // 0x38
    };
};

// The pair the outfit walk yields: the item and the inventory stack it sits in.
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class RemoveOutfitItemsFunctor : public TESObjectREFR::HandleOutfitItemsFunctor {
public:
    virtual BSContainer::ForEachResult operator()(BSTTuple<TESBoundObject*, SecondData> const& arTuple);
};

BSContainer::ForEachResult RemoveOutfitItemsFunctor::operator()(BSTTuple<TESBoundObject*, SecondData> const& arTuple)
{
    TESObjectREFR::RemoveItemData data(arTuple.first, 1, 0, static_cast<uint32_t>(arTuple.second), 0, 0, 0);
    BSPointerHandle<TESObjectREFR> dropped = refr->RemoveItem(data);
    (void)dropped;
    data.m_stacks.Release();
    return BSContainer::kContinue;
}
}   // namespace f4m_1404289e0

// @f4 0x140428ad0
// RemoveOutfitItemsFunctor::operator()   tesobjectrefr.cpp:16700
namespace f4m_140428ae0 {
struct Entry_140428ae0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t count;
    uint32_t unk24;
    void* data;
};

void BGSInventoryItem_ForEachExtraList_2(Entry_140428ae0* source, Entry_140428ae0* entry);

int RemoveOutfitItemsFunctor_op_call(Entry_140428ae0* entry, Entry_140428ae0* source)
{
    void* data = *reinterpret_cast<void**>(&source->unk00);

    entry->count = 0;
    entry->data = data;

    BGSInventoryItem_ForEachExtraList_2(source, entry);

    return 1;
}
}   // namespace f4m_140428ae0

// @f4 0x140429120
// LOADED_REF_DATA::`scalar deleting destructor'
namespace f4m_140429130 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSModelDB_HandleListHead_Clear(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* LOADED_REF_DATA_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    BSModelDB_HandleListHead_Clear(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140429130

// @f4 0x140429250
// TESObjectREFR::`scalar deleting destructor'
namespace f4m_140429260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void TESObjectREFR_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* TESObjectREFR_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    TESObjectREFR_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_140429260

// @f4 0x1404292b0
// `anonymous namespace'::TESObjectREFRFactory::`scalar deleting destructor'
namespace f4m_1404292c0 {
struct ReferenceFactory
{
    const void* vtable;
};
struct MemoryManager;

extern const void* const DAT_142c884e8[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(ReferenceFactory* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

ReferenceFactory* TESObjectREFRFactory_scalar_deleting_destructor(ReferenceFactory* factory, uint32_t deleteFlags)
{
    factory->vtable = DAT_142c884e8;
    IFormFactory_UnregisterFormFactory(0x40);
    IFormFactory_dtor(factory);

    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1404292c0

// @f4 0x140429890
// AddAliasContainerListFunctor::AddAliasContainerObject   tesobjectrefr.cpp:19933
namespace f4m_1404298a0 {
// src: PC_PDB_2019 0x1404298a0
class TESQuest;
class TESGlobal;
class TESObjectCELL;
class BGSKeyword;
class BGSPreviewTransformData;
class ScrapHeap;
class BSExtraData;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

enum FormType : unsigned char {
    kLeveledItem = 0x38,
    kActorReference = 0x41
};  // src: modding community

// src: modding community
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFlags;
    FormType formType;
};

// src: modding community
class TESObject : public TESForm {};

// src: RTTI
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

namespace BGSMod {
namespace Template {
class Items : public BaseFormComponent {
    BSTArrayHeapAllocator itemAllocator;
    BSTArrayBase items;
};
}
}

// src: RTTI
class BGSPreviewTransform : public BaseFormComponent {
    BGSPreviewTransformData* transform;
};

// The tag set is indexed separately from the form component.
// src: PC_PDB_2019 0x140055080
class BGSSoundTagComponent : public BaseFormComponent {};

// src: PC_PDB_2019 0x1404298a0
class TESBoundObject : public TESObject {
public:
    struct BOUND_DATA {
        short minX, minY, minZ;
        short maxX, maxY, maxZ;
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

// src: modding community
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    long refCount;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class BGSInventoryListEvent {
public:
    struct Event;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: modding community
template <class Event>
class BSTEventSource {
    struct SinkArray {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community
struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
};

// src: modding community
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};

class Actor;
class ExtraDataList;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) {
        if (ptr)
            ptr->IncRef();
    }
    ~BSTSmartPointer() {
        if (ptr)
            ptr->DecRef();
    }
    BSTSmartPointer& operator=(T* value) {
        if (value != ptr) {
            if (value)
                value->IncRef();
            if (ptr)
                ptr->DecRef();
            ptr = value;
        }
        return *this;
    }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};  // src: PC_PDB_2019 0x1403fbb00

struct INSTANCE_FILTER;

// src: modding community
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    Actor* AsActor();
    TESBoundObject* GetObjectReference() const { return data.objectReference; }
    unsigned short GetCalcLevel(bool) const throw();  // src: PC_PDB_2019 0x14047f570
    void AddInventoryItem(TESBoundObject*, BSTSmartPointer<ExtraDataList>, unsigned int,
        TESObjectREFR*, const INSTANCE_FILTER*, const TESObjectREFR*) throw();  // src: PC_PDB_2019 0x1403fbb00

    TESObjectCELL* parentCell;
    OBJ_REFR data;
};

class Actor : public TESObjectREFR {};  // src: modding community

inline Actor* TESObjectREFR::AsActor() {
    return formType == kActorReference ? static_cast<Actor*>(this) : 0;
}  // src: reasoned name from the actor form type

class TESActorBaseData : public BaseFormComponent {
public:
    unsigned short GetLevel() const throw();  // src: PC_PDB_2019 0x1401497f0
};

class TESActorBase : public TESBoundObject, public TESActorBaseData {};  // src: RTTI

static_assert(sizeof(TESBoundObject) == 0x68, "TESBoundObject layout");
static_assert(offsetof(TESObjectREFR, data) + offsetof(OBJ_REFR, objectReference) == 0xe0,
    "Reference base object layout");

class MemoryManager;
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager&>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();
    void Deallocate(void* block, bool aligned) throw();

protected:
    static void UpdateInitState(char*, unsigned int*) throw();
};

// src: RTTI
struct BSIntrusiveRefCounted {
    long refCount;
};

// src: PC_PDB_2019 0x140080410
class BaseExtraList {
    BSExtraData* head;
    BSExtraData** tail;
    void* presence;
};

// src: PC_PDB_2019 0x141b10910
class BSReadWriteLock {
    unsigned int writerThread;
    unsigned int lockState;
};

// src: PC_PDB_2019 0x140080750
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    ExtraDataList() throw();
    ~ExtraDataList() throw();
    void SetFromAlias(TESQuest*, unsigned int) throw();  // src: PC_PDB_2019 0x14008a750

    void IncRef() { _InterlockedIncrement(&refCount); }

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }

    static void* operator new(size_t size) throw() { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) throw() { MemoryManager::GetSingleton().Deallocate(block, false); }

private:
    BaseExtraList extraData;
    BSReadWriteLock lock;
};

static_assert(sizeof(ExtraDataList) == 0x28, "ExtraDataList layout");

// src: PC_PDB_2019 0x1404298a0
class ContainerItemExtra {
public:
    ~ContainerItemExtra() throw();
    bool IsDefault() const throw();
    void AddToExtraDataList(BSTSmartPointer<ExtraDataList>, TESBoundObject*) const throw();

    TESForm* pOwnerForm;
    union {
        TESGlobal* pOwnerGlobal;
        int iOwnerRank;
        void* pUnion;
    };
    float fHealthMult;
};

// src: PC_PDB_2019 0x141b114b0
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate() throw();

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

void BSTArrayBase_ctor(BSTArrayBase*) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned int, unsigned int) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();

// src: PC_PDB_2019 0x14015bdb0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(unsigned int reserve) {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        BSTArrayBase_InitialReserve(this, allocator, reserve, sizeof(T));
    }

    ~BSTArray() {
        if (this->data) {
            const unsigned int count = size;
            T* items = static_cast<T*>(this->data);
            for (unsigned int index = 0; count > index; ++index)
                items[index].~T();
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned int reserve) : BSTArray<T, BSScrapArrayAllocator>(reserve) {}
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};  // src: PC_PDB_2019 0x1404298a0

struct INSTANCE_FILTER {
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};

struct CALCED_OBJECT {
    TESBoundObject* object;
    TESForm* source;
    int count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;
};  // src: reasoned names from the calculated object passed to inventory

static_assert(sizeof(CALCED_OBJECT) == 0x58, "CALCED_OBJECT layout");

enum LeveledListAllBelowForce {
    kUseListFlags
};  // src: reasoned name from the default leveled-list calculation

class TESLeveledList : public BaseFormComponent {
public:
    void CalculateCurrentFormList(unsigned short, unsigned short, BSScrapArray<CALCED_OBJECT>&,
        LeveledListAllBelowForce, bool, INSTANCE_FILTER*, const char*) throw();  // src: PC_PDB_2019 0x14015bdb0
};

class TESLevItem : public TESBoundObject, public TESLeveledList {};  // src: RTTI

class AddAliasContainerListFunctor {
public:
    void AddAliasContainerObject(TESBoundObject* apObject, int aiCount, ContainerItemExtra* apItemExtra,
        TESQuest* apQuest, unsigned int auiAliasID, const INSTANCE_FILTER* apInstanceFilter) throw();

    TESObjectREFR& rRef;
    TESQuest* pQuest;
    unsigned int uiAliasID;
};

// src: PC_PDB_2019 0x1404298a0
void AddAliasContainerListFunctor::AddAliasContainerObject(TESBoundObject* apObject, int aiCount,
    ContainerItemExtra* apItemExtra, TESQuest* apQuest, unsigned int auiAliasID,
    const INSTANCE_FILTER* apInstanceFilter) throw() {
    if (!apObject)
        return;

    if (apObject->formType == kLeveledItem) {
        BSScrapArray<CALCED_OBJECT> calcobjA(16);
        TESObjectREFR* ref = &rRef;
        Actor* actor = ref->AsActor();
        TESActorBase* actorBase = actor ? static_cast<TESActorBase*>(ref->GetObjectReference()) : 0;
        unsigned short level = actorBase ? actorBase->GetLevel() : ref->GetCalcLevel(true);
        static_cast<TESLevItem*>(apObject)->CalculateCurrentFormList(
            level, static_cast<unsigned short>(abs(aiCount)), calcobjA, kUseListFlags, true, 0, 0);

        unsigned int index = 0;
        if (calcobjA.size) {
            do {
                CALCED_OBJECT& entry = calcobjA[index];
                AddAliasContainerObject(entry.object, entry.count, &entry.itemExtra, apQuest, auiAliasID,
                    &entry.instanceFilter);
            } while (++index < calcobjA.size);
        }
    } else {
        if (apItemExtra && apItemExtra->IsDefault())
            apItemExtra = 0;

        BSTSmartPointer<ExtraDataList> extraList;
        if (apItemExtra || apQuest) {
            extraList = new ExtraDataList;
            if (apItemExtra)
                apItemExtra->AddToExtraDataList(extraList, apObject);
            if (apQuest)
                extraList->SetFromAlias(apQuest, auiAliasID);
        }
        rRef.AddInventoryItem(apObject, extraList, aiCount, 0, apInstanceFilter, 0);
    }
}
}   // namespace f4m_1404298a0

// @f4 0x140429b90
// TESObjectREFR::AddDynamicIdleCRC   tesobjectrefr.h:479
namespace f4m_140429ba0 {
// Does nothing (an empty override or callback).
void TESObjectREFR_AddDynamicIdleCRC()
{
}
}   // namespace f4m_140429ba0

// @f4 0x14042a0a0
// TESObjectREFR::CheckForCurrentAliasPackage   tesobjectrefr.h:825
namespace f4m_14042a0b0 {
class TESObjectREFR;

int TESObjectREFR_CheckForCurrentAliasPackage(const TESObjectREFR*)
{
    return 0;
}
}   // namespace f4m_14042a0b0

// @f4 0x14042a500
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14042a510 {
struct PagePool;
struct QueueRecord
{
    void* recipient;
    void* callback;
    void* context;
    const void* data;
    size_t dataSize;
    uint64_t sequence;
    uint64_t flags;
};

struct QueuePage
{
    QueueRecord records[32];
    QueuePage* next;
};

struct PagedQueue
{
    PagePool* pool;
    QueuePage* firstPage;
    QueuePage** appendLink;
    QueuePage* lastPage;
    QueuePage* freePages;
    QueueRecord* writeCursor;
    QueueRecord* readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

void BSTObjectArena_ClearFront(PagedQueue* queue, bool releasePage)
{
    ++queue->readCursor;
    QueuePage*& head = queue->firstPage;
    QueuePage* page = head;
    if (queue->readCursor >= page->records + 32)
    {
        QueuePage* next = page->next;
        if (page == queue->lastPage)
        {
            queue->appendLink = &head;
            queue->writeCursor = 0;
            queue->readCursor = 0;
            queue->lastPage = 0;
        }
        else
        {
            queue->readCursor = next->records;
        }

        if (releasePage)
            BSTObjectArenaScrapAlloc_Deallocate(queue, page);
        else
        {
            page->next = queue->freePages;
            queue->freePages = head;
        }
        head = next;
    }
    --queue->count;
}
}   // namespace f4m_14042a510

// @f4 0x14042a5f0
// TESObjectREFR::CollectPickNodes   tesobjectrefr.h:1675
namespace f4m_14042a600 {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::CollectPickNodes, slot 0xA0.
extern "C" void TESObjectREFR_CollectPickNodes(TESObjectREFR*)
{
}
}   // namespace f4m_14042a600

// @f4 0x14042a660
// TESObjectREFR::ConvertScale   tesobjectrefr.h:902
namespace f4m_14042a670 {
// Factor that turns an incoming scale into the game's scaled units, and the
// fractional part at or above which the scaled value is rounded up.
extern float DAT_142c4b7a8;
extern float DAT_142c4b1a0;

// Holder for the converted scale. The scale is a 16-bit value, so the rounding
// addition is carried out in 16 bits and wraps there.
struct ScaleField
{
    unsigned short uValue : 16;
};

class TESObjectREFR
{
public:
    unsigned short ConvertScale(float afScale) const;
};

// src: PC_PDB_2019 0x14042a670
unsigned short TESObjectREFR::ConvertScale(float afScale) const
{
    afScale *= DAT_142c4b7a8;

    int iScaled = (int)afScale;
    int iRound = afScale - (float)iScaled >= DAT_142c4b1a0 ? 1 : 0;

    ScaleField scaled;
    scaled.uValue = (unsigned short)(iRound + (unsigned short)iScaled);

    return scaled.uValue;
}
}   // namespace f4m_14042a670

// @f4 0x14042a6e0
// `anonymous namespace'::TESObjectREFRFactory::Create   tesobjectrefr.cpp:335
namespace f4m_14042a6f0 {
struct MemoryManager;
struct ObjectReference;
struct ReferenceHandle {
    uint32_t value;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, size_t, bool);
ObjectReference* TESObjectREFR_ctor(void*);
void BSPointerHandleManagerInterface_CreateHandle(ReferenceHandle*, ObjectReference*);

struct ObjectReferenceFactory {
    ObjectReference* TESObjectREFRFactory_Create();
};

ObjectReference* ObjectReferenceFactory::TESObjectREFRFactory_Create()
{
    const size_t referenceSize = 0x110;
    const size_t referenceAlignment = 16;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, referenceSize, referenceAlignment, true);
    ObjectReference* reference = storage ? TESObjectREFR_ctor(storage) : 0;
    ReferenceHandle handle;
    BSPointerHandleManagerInterface_CreateHandle(&handle, reference);
    return reference;
}
}   // namespace f4m_14042a6f0

// @f4 0x14042aab0
// TESObjectREFR::DoMoveToHigh   tesobjectrefr.h:1943
namespace f4m_14042aac0 {
// Does nothing (an empty override or callback).
void TESObjectREFR_DoMoveToHigh()
{
}
}   // namespace f4m_14042aac0

// @f4 0x14042ace0
// CollectUsedUniqueIDsVisitor::FindUnusedID   tesobjectrefr.cpp:18545
namespace f4m_14042acf0 {
struct Entry_14042acf0
{
    uint16_t key;                     // 0x00
    char pad02[6];
    Entry_14042acf0* next;            // 0x08: null when the slot is empty
};

struct Owner_14042acf0
{
    char pad00[0xc];
    uint32_t capacity;                // 0x0c: power of two
    char pad10[8];
    Entry_14042acf0* sentinel;        // 0x18
    char pad20[8];
    Entry_14042acf0* entries;         // 0x28

    uint16_t CollectUsedUniqueIDsVisitor_FindUnusedID();
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

static inline Entry_14042acf0* Find_14042acf0(Owner_14042acf0* table, Entry_14042acf0* entries, uint32_t hash, uint16_t key)
{
    Entry_14042acf0* result = 0;
    if (entries)
    {
        Entry_14042acf0* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

uint16_t Owner_14042acf0::CollectUsedUniqueIDsVisitor_FindUnusedID()
{
    uint16_t result = 0;
    uint16_t id = result;
    do
    {
        if (id >= 0xffff)
            break;
        ++id;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, id, 0);
        if (!Find_14042acf0(this, entries, hash, id))
            result = id;
    } while (result == 0);
    return result;
}
}   // namespace f4m_14042acf0

// @f4 0x14042ad80
// TESObjectREFR::Get3D   tesobjectrefr.h:1520
namespace f4m_14042ad90 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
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
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
};


void TESObjectREFR_Get3D_3(Object* apArg1)
{
    apArg1->vf140();
}
}   // namespace f4m_14042ad90

// @f4 0x14042b030
// TESObjectREFR::GetBiped   tesobjectrefr.h:1678
namespace f4m_14042b040 {
class BipedAnim;
template <class T> class BSTSmartPointer;

class TESObjectREFR
{
public:
    const BSTSmartPointer<BipedAnim>& TESObjectREFR_GetBiped_2(bool firstPerson) const;

private:
    typedef const BSTSmartPointer<BipedAnim>& (*BipedGetter)(const TESObjectREFR*);
    const BipedGetter* virtualMethods;
};

const BSTSmartPointer<BipedAnim>& TESObjectREFR::TESObjectREFR_GetBiped_2(bool firstPerson) const
{
    // The base reference uses the same biped for either perspective.
    const size_t getBipedSlot = 0xA2;
    return virtualMethods[getBipedSlot](this);
}
}   // namespace f4m_14042b040

// @f4 0x14042b090
// TESObjectREFR::GetCurrent3D   tesobjectrefr.h:1934
namespace f4m_14042b0a0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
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
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
};


void TESObjectREFR_GetCurrent3D(Object* apArg1)
{
    apArg1->vf140();
}
}   // namespace f4m_14042b0a0

// @f4 0x14042b260
// TESObjectREFR::GetFaceNode   tesobjectrefr.h:1459
namespace f4m_14042b270 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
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
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
};


void TESObjectREFR_GetFaceNode(Object* apArg1)
{
    apArg1->vf129();
}
}   // namespace f4m_14042b270

// @f4 0x14042b270
// TESObjectREFR::GetFaceNodeSkinned   tesobjectrefr.h:1458
namespace f4m_14042b280 {
class TESObjectREFR;

int TESObjectREFR_GetFaceNodeSkinned(const TESObjectREFR*)
{
    return 0;
}
}   // namespace f4m_14042b280

// @f4 0x14042b380
// TESObjectREFR::GetMustUpdate   tesobjectrefr.h:556
namespace f4m_14042b390 {
// TESObjectREFR_GetMustUpdate: calls virtual function 37 of the object held at +0xE0.
// src: reasoned (name unknown)
class Inner_14042b390 {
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
    virtual void Unk25();  // 128
};

struct Object_14042b390 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    Inner_14042b390* inner;  // E0

    void TESObjectREFR_GetMustUpdate();
};

void Object_14042b390::TESObjectREFR_GetMustUpdate()
{
    inner->Unk25();
}
}   // namespace f4m_14042b390

// @f4 0x14042b6a0
// TESObjectREFR::GetTemplateActorBase   tesobjectrefr.h:1454
namespace f4m_14042b6b0 {
class TESObjectREFR;
class TESActorBase;

// src: RTTI and CommonLibF4, TESObjectREFR::GetTemplateActorBase, slot 0x7F.
extern "C" TESActorBase* TESObjectREFR_GetTemplateActorBase(TESObjectREFR*)
{
    return nullptr;
}
}   // namespace f4m_14042b6b0

// @f4 0x14042b720
// BGSZoneTargetListener::GetZoneEntry   bgszonetargetlistener.h:187
namespace f4m_14042b730 {
struct BGSZoneTargetListener;
struct Object2;
struct Object3;

struct BGSZoneTargetListener
{
    uint8_t pad0[0x8];
    void* pZones;
};

struct Object2
{
    int m0;
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x4];
    int m1c;
};

void* BGSZoneTargetListener_GetZoneEntry(BGSZoneTargetListener* apThis, Object2* ahZone)
{
    if (apThis->pZones != 0)
    {
        int value = ahZone->m0;
        Object3* cur = (Object3*)apThis->pZones;
        while (cur != 0 && cur->m1c != value)
        {
            cur = (Object3*)cur->m10;
        }
        return cur;
    }
    return 0;
}
}   // namespace f4m_14042b730

// @f4 0x14042b750
// ZoneEntry::GetZoneEntry   bgszonetargetlistener.h:139
namespace f4m_14042b760 {
struct TargetHandle_14042b760
{
    uint32_t handle;
};

struct TargetEntry_14042b760
{
    uint64_t unk00, unk08;
    TargetEntry_14042b760* next;
    uint32_t unk18;
    uint32_t handle;
};

TargetEntry_14042b760* ZoneEntry_GetZoneEntry(TargetEntry_14042b760* entry, TargetHandle_14042b760* ahTarget)
{
    TargetHandle_14042b760 target = *ahTarget;
    TargetEntry_14042b760* result = entry;
    while (result != 0 && result->handle != target.handle)
        result = result->next;
    return result;
}
}   // namespace f4m_14042b760

// @f4 0x14042b9b0
// TESObjectREFR::Is3rdPersonVisible   tesobjectrefr.h:1523
namespace f4m_14042b9c0 {
class TESObjectREFR;

bool TESObjectREFR_Is3rdPersonVisible(const TESObjectREFR*)
{
    return true;
}
}   // namespace f4m_14042b9c0

// @f4 0x14042ba00
// TESObjectREFR::IsExplosion   tesobjectrefr.h:1936
namespace f4m_14042ba10 {
class TESObjectREFR;

int TESObjectREFR_IsExplosion(const TESObjectREFR*)
{
    return 0;
}
}   // namespace f4m_14042ba10

// @f4 0x14042ba10
// TESObjectREFR::IsExplosion   tesobjectrefr.h:1939
namespace f4m_14042ba20 {
class TESObjectREFR;

int TESObjectREFR_IsExplosion_2(const TESObjectREFR*)
{
    return 0;
}
}   // namespace f4m_14042ba20

// @f4 0x14042bb10
// TESObjectREFR::IsProjectile   tesobjectrefr.h:1937
namespace f4m_14042bb20 {
class TESObjectREFR;

int TESObjectREFR_IsProjectile(const TESObjectREFR*)
{
    return 0;
}
}   // namespace f4m_14042bb20

// @f4 0x14042bb20
// TESObjectREFR::IsProjectile   tesobjectrefr.h:1940
namespace f4m_14042bb30 {
class TESObjectREFR;

int TESObjectREFR_IsProjectile_2(const TESObjectREFR*)
{
    return 0;
}
}   // namespace f4m_14042bb30

// @f4 0x14042bb30
// TESObjectREFR::IsReference   tesobjectrefr.h:642
namespace f4m_14042bb40 {
class TESObjectREFR;

TESObjectREFR* TESObjectREFR_IsReference(TESObjectREFR* self)
{
    return self;
}
}   // namespace f4m_14042bb40

// @f4 0x14042bb40
// TESObjectREFR::IsReference   tesobjectrefr.h:643
namespace f4m_14042bb50 {
class TESObjectREFR;

TESObjectREFR* TESObjectREFR_IsReference_2(TESObjectREFR* self)
{
    return self;
}
}   // namespace f4m_14042bb50

// @f4 0x14042bb90
// GetBestArmorFunctor::ItemQualifies   tesobjectrefr.cpp:20174
namespace f4m_14042bba0 {
// src: RTTI (GetBestArmorFunctor, BGSBipedObjectForm); name from the reconstructed 1.10.984 PDB (modding community), paired by vtable slot
class BGSBipedObjectForm
{
public:
    virtual ~BGSBipedObjectForm();
    virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6();
    virtual bool HasSlot(uint32_t slot);
};

struct TESForm
{
    unsigned char unknown000[0x1a];
    uint8_t formType;                       // 1a
    unsigned char unknown01b[0x1c5];
    BGSBipedObjectForm bipedObject;         // 1e0
};

class GetBestArmorFunctor
{
public:
    virtual ~GetBestArmorFunctor();
    virtual bool ItemQualifies(TESForm** item);

    unsigned char unknown008[0x20];
    uint32_t slot;                          // 28
};

bool GetBestArmorFunctor::ItemQualifies(TESForm** item)
{
    TESForm* form = *item;
    if (form && form->formType == 0x1d)
    {
        if (slot == 0xFFFFFFFF || form->bipedObject.HasSlot(slot))
            return true;
    }
    return false;
}
}   // namespace f4m_14042bba0

// @f4 0x14042cca0
// `anonymous namespace'::SAttach::QAttachMap   tesobjectrefr.cpp:15120
namespace f4m_14042ccb0 {
// src: PC_PDB_2019 0x14042ccb0

extern "C" __declspec(thread) unsigned int etMemContextS;
extern "C" unsigned int DAT_1459d7588;
extern "C" char DAT_1459d7580[];
extern "C" void* DAT_1459d7590;
extern "C" unsigned int DAT_1459d7598;
extern "C" unsigned int DAT_1459d75a0;
extern "C" void* NiMalloc(unsigned __int64 size);
extern "C" void QAttachMap_2_destroy_AttachMap();

extern "C" char DAT_142c892f8[];
extern "C" char DAT_142c89338[];

namespace { typedef struct { static char* QAttachMap(); } SAttach; }

char* SAttach::QAttachMap() // src: PC_PDB_2019 0x14042ccb0
{
    typedef struct { unsigned int v; } Saved;
    Saved saved;
    saved.v = etMemContextS;
    etMemContextS = 100;

    unsigned int flags = DAT_1459d75a0;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_1459d7588 = 0x25;
        DAT_1459d75a0 = flags;
        *(void**)DAT_1459d7580 = DAT_142c892f8;
        DAT_1459d7598 = 0;
        void* mem = NiMalloc(0x128);
        DAT_1459d7590 = mem;
        memset(mem, 0, (unsigned __int64)DAT_1459d7588 << 3);
        *(void**)DAT_1459d7580 = DAT_142c89338;
        atexit(&QAttachMap_2_destroy_AttachMap);
    }

    etMemContextS = saved.v;
    return DAT_1459d7580;
}
}   // namespace f4m_14042ccb0

// @f4 0x14042ce40
// TESObjectREFR::QCanUpdateSync   tesobjectrefr.h:563
namespace f4m_14042ce50 {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::QCanUpdateSync, slot 0x58.
extern "C" bool TESObjectREFR_QCanUpdateSync(const TESObjectREFR*)
{
    return true;
}
}   // namespace f4m_14042ce50

// @f4 0x14042de90
// NiTPointerListBase<NiTPointerAllocator<unsigned __int64>,BSPortal *>::Remove   nitpointerlistbase.inl:323
namespace f4m_14042dea0 {
class BSPortal;

typedef void* NiTListIterator;

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;      // 0x00
    NiTListItem* m_pkPrev;      // 0x08
    T m_element;                // 0x10
};

template <class T> class NiTPointerAllocator {};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
    T Remove(const T& element);
    T RemovePos(NiTListIterator& kPos);

    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListIterator& kPos) const
    {
        T& element = ((NiTListItem<T>*)kPos)->m_element;
        kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
        return element;
    }
    NiTListIterator FindPos(const T& element, NiTListIterator kStart = 0) const
    {
        if (kStart == 0)
            kStart = GetHeadPos();
        while (kStart)
        {
            NiTListIterator kPos = kStart;
            if (element == GetNext(kStart))
                return kPos;
        }
        return 0;
    }

    NiTListItem<T>* m_pkHead;
};

typedef NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal*> PortalList;

// src: PC_PDB_2019 0x14042dea0
template <>
BSPortal* PortalList::Remove(BSPortal* const& element)
{
    NiTListIterator kPos = FindPos(element);
    return kPos ? RemovePos(kPos) : element;
}
}   // namespace f4m_14042dea0

// @f4 0x14042e5d0
// `anonymous namespace'::CurrentPlaneCollector::Run   tesobjectrefr.cpp:7192
namespace f4m_14042e5e0 {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
};

void BSVisit_TraverseScenegraphAVObjects_13(unsigned __int64, Object*);

void CurrentPlaneCollector_Run(Object* apThis)
{
	BSVisit_TraverseScenegraphAVObjects_13(apThis->u20, apThis);
}
}   // namespace f4m_14042e5e0

// @f4 0x14042e810
// TESObjectREFR::SetActionComplete   tesobjectrefr.h:1915
namespace f4m_14042e820 {
// Does nothing (an empty override or callback).
void TESObjectREFR_SetActionComplete()
{
}
}   // namespace f4m_14042e820

// @f4 0x14042ee00
// TESObjectREFR::SetDisplayGeometry   tesobjectrefr.h:1946
namespace f4m_14042ee10 {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::SetDisplayGeometry, slot 0xBB.
extern "C" void TESObjectREFR_SetDisplayGeometry(TESObjectREFR*, bool)
{
}
}   // namespace f4m_14042ee10

// @f4 0x14042ef10
// TESObjectREFR::SetMovementComplete   tesobjectrefr.h:1916
namespace f4m_14042ef20 {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::SetMovementComplete, slot 0xAF.
extern "C" void TESObjectREFR_SetMovementComplete(TESObjectREFR*, bool)
{
}
}   // namespace f4m_14042ef20

// @f4 0x14042ef80
// TESObjectREFR::SetRunsInLow   tesobjectrefr.h:1855
namespace f4m_14042ef90 {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::SetRunsInLow, slot 0xA9.
extern "C" void TESObjectREFR_SetRunsInLow(TESObjectREFR*, bool)
{
}
}   // namespace f4m_14042ef90

// @f4 0x14042f120
// TESObjectREFR::SetTemplateActorBase   tesobjectrefr.h:1455
namespace f4m_14042f130 {
// Does nothing (an empty override or callback).
void TESObjectREFR_SetTemplateActorBase()
{
}
}   // namespace f4m_14042f130

// @f4 0x14042f290
// BipedUtils::ToMask   bipedanimdef.h:45
namespace f4m_14042f2a0 {
uint32_t BipedUtils_ToMask(uint32_t n) {
    if (n <= 31) return 1u << n;
    return 0;
}
}   // namespace f4m_14042f2a0

// @f4 0x14042f2a0
// TESObjectREFR::TryChangeSkyCellActorsProcessLevel   tesobjectrefr.h:1945
namespace f4m_14042f2b0 {
class TESObjectREFR;

bool TESObjectREFR_TryChangeSkyCellActorsProcessLevel(const TESObjectREFR*)
{
    return false;
}
}   // namespace f4m_14042f2b0

// @f4 0x14042f2b0
// TESObjectREFR::TryMoveToMiddleLow   tesobjectrefr.h:1944
namespace f4m_14042f2c0 {
// Does nothing (an empty override or callback).
void TESObjectREFR_TryMoveToMiddleLow()
{
}
}   // namespace f4m_14042f2c0

// @f4 0x14042f2c0
// TESObjectREFR::TryUpdateActorLastSeenTime   tesobjectrefr.h:1947
namespace f4m_14042f2d0 {
// Does nothing (an empty override or callback).
void TESObjectREFR_TryUpdateActorLastSeenTime()
{
}
}   // namespace f4m_14042f2d0

// @f4 0x1429cce00
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_1429cce10 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429cce10()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_1429cce10

// @f4 0x1429cceb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429ccec0 {
void destroy_MaxKeyValue_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_1429ccec0

// @f4 0x1429ccec0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429cced0 {
void destroy_MaxKeyValue_8();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_8()
{
    atexit_f(destroy_MaxKeyValue_8);
}
}   // namespace f4m_1429cced0

// @f4 0x1429ccf30
// `dynamic initializer for '`anonymous namespace'::CurrentPlaneCollector::cCurrentPlaneID''   tesobjectrefr.cpp:7222
namespace f4m_1429ccf40 {
class BSFixedString;

extern BSFixedString DAT_1459d7480;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_cCurrentPlaneID();
extern int atexit_f(void (*cleanup)());

void init_cCurrentPlaneID()
{
    BSFixedString_ctor(&DAT_1459d7480, "CurrentPlane");
    atexit_f(destroy_cCurrentPlaneID);
}
}   // namespace f4m_1429ccf40

// @f4 0x1429ccf60
// `dynamic initializer for 'ActivationBlockedKeywordObject''   tesobjectrefr.cpp:23433
namespace f4m_1429ccf70 {
extern unsigned char ActivationBlockedKeywordObject_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActivationBlockedKeywordObject();

void init_ActivationBlockedKeywordObject()
{
    BGSDefaultObject_ctor(ActivationBlockedKeywordObject_f, "ActivationBlockedKeywordObject", 4, "Activation is blocked if the reference has this keyword.");
    atexit_f(destroy_ActivationBlockedKeywordObject);
}
}   // namespace f4m_1429ccf70

// @f4 0x1429ccfa0
// `dynamic initializer for 'BobbleheadKeyword_DO''   tesobjectrefr.cpp:323
namespace f4m_1429ccfb0 {
extern unsigned char BobbleheadKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_BobbleheadKeyword_DO();

void init_BobbleheadKeyword_DO()
{
    BGSDefaultObject_ctor(BobbleheadKeyword_DO_f, "BobbleheadKeyword_DO", 4, "Keyword designating a bobblehead");
    atexit_f(destroy_BobbleheadKeyword_DO);
}
}   // namespace f4m_1429ccfb0

// @f4 0x1429cd040
// `dynamic initializer for 'DogmeatCanNotCarryKeyword''   tesobjectrefr.cpp:508
namespace f4m_1429cd050 {
extern unsigned char DogmeatCanNotCarryKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_DogmeatCanNotCarryKeyword();

void init_DogmeatCanNotCarryKeyword()
{
    BGSDefaultObject_ctor(DogmeatCanNotCarryKeyword_f, "DogmeatCanNotCarryKeyword_DO", 4, "Don't let Dogmeat carry this object.");
    atexit_f(destroy_DogmeatCanNotCarryKeyword);
}
}   // namespace f4m_1429cd050

// @f4 0x1429cd080
// `dynamic initializer for 'DogmeatCanNotRetrieveKeyword''   tesobjectrefr.cpp:509
namespace f4m_1429cd090 {
extern unsigned char DogmeatCanNotRetrieveKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_DogmeatCanNotRetrieveKeyword();

void init_DogmeatCanNotRetrieveKeyword()
{
    BGSDefaultObject_ctor(DogmeatCanNotRetrieveKeyword_f, "DogmeatCanNotRetrieveKeyword_DO", 4, "Don't let Dogmeat retrieve this object.");
    atexit_f(destroy_DogmeatCanNotRetrieveKeyword);
}
}   // namespace f4m_1429cd090

// @f4 0x1429cd0c0
// `dynamic initializer for 'DogmeatKeyword''   tesobjectrefr.cpp:507
namespace f4m_1429cd0d0 {
extern unsigned char DogmeatKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_DogmeatKeyword();

void init_DogmeatKeyword()
{
    BGSDefaultObject_ctor(DogmeatKeyword_f, "DogmeatKeyword_DO", 4, "This actor is Dogmeat.");
    atexit_f(destroy_DogmeatKeyword);
}
}   // namespace f4m_1429cd0d0

// @f4 0x1429cd110
// `dynamic initializer for 'FeaturedItem_DO''   tesobjectrefr.cpp:522
namespace f4m_1429cd120 {
extern unsigned char FeaturedItem_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_FeaturedItem_DO();

void init_FeaturedItem_DO()
{
    BGSDefaultObject_ctor(FeaturedItem_DO_f, "FeaturedItem_DO", 4, "Keyword to indicate a reference is a featured item, triggering the inspect menu the first time the player activates it.");
    atexit_f(destroy_FeaturedItem_DO);
}
}   // namespace f4m_1429cd120

// @f4 0x1429cd150
// `dynamic initializer for 'FlightAvoidAreaObjDO''   tesobjectrefr.cpp:324
namespace f4m_1429cd160 {
extern unsigned char FlightAvoidAreaObjDO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_FlightAvoidAreaObjDO();

void init_FlightAvoidAreaObjDO()
{
    BGSDefaultObject_ctor(FlightAvoidAreaObjDO_f, "FlightAvoidAreaObj_DO", 0x1b, "Activator whose primitive should be used as a flight avoidance area.");
    atexit_f(destroy_FlightAvoidAreaObjDO);
}
}   // namespace f4m_1429cd160

// @f4 0x1429cd190
// `dynamic initializer for 'IsAshPile_DO''   tesobjectrefr.cpp:524
namespace f4m_1429cd1a0 {
extern unsigned char IsAshPile_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IsAshPile_DO();

void init_IsAshPile_DO()
{
    BGSDefaultObject_ctor(IsAshPile_DO_f, "IsAshPile_DO", 4, "Keyword on base object to indicate a reference is an AshPile.");
    atexit_f(destroy_IsAshPile_DO);
}
}   // namespace f4m_1429cd1a0

// @f4 0x1429cd1d0
// `dynamic initializer for 'LODLinkDO''   tesobjectrefr.cpp:322
namespace f4m_1429cd1e0 {
extern unsigned char LODLinkDO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_LODLinkDO();

void init_LODLinkDO()
{
    BGSDefaultObject_ctor(LODLinkDO_f, "LODLinkDO", 4, "Multiref LOD Object");
    atexit_f(destroy_LODLinkDO);
}
}   // namespace f4m_1429cd1e0

// @f4 0x1429cd210
// `dynamic initializer for 'LegendaryNPCKeyword''   tesobjectrefr.cpp:504
namespace f4m_1429cd220 {
extern unsigned char LegendaryNPCKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_LegendaryNPCKeyword();

void init_LegendaryNPCKeyword()
{
    BGSDefaultObject_ctor(LegendaryNPCKeyword_f, "LegendaryNPCKeyword_DO", 4, "This NPC is Legendary.");
    atexit_f(destroy_LegendaryNPCKeyword);
}
}   // namespace f4m_1429cd220

// @f4 0x1429cd250
// `dynamic initializer for 'MustPersistKeyword''   tesobjectrefr.cpp:510
namespace f4m_1429cd260 {
extern unsigned char MustPersistKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_MustPersistKeyword();

void init_MustPersistKeyword()
{
    BGSDefaultObject_ctor(MustPersistKeyword_f, "MustPersistKeyword_DO", 4, "Refs to base objects with this keyword will be forced to persist.");
    atexit_f(destroy_MustPersistKeyword);
}
}   // namespace f4m_1429cd260

// @f4 0x1429cd290
// `dynamic initializer for 'NoLiveDismemberKeyword''   tesobjectrefr.cpp:511
namespace f4m_1429cd2a0 {
extern unsigned char NoLiveDismemberKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_NoLiveDismemberKeyword();

void init_NoLiveDismemberKeyword()
{
    BGSDefaultObject_ctor(NoLiveDismemberKeyword_f, "NoLiveDismemberKeyword_DO", 4, "This actor cannot be dismembered while alive regardless of race setting.");
    atexit_f(destroy_NoLiveDismemberKeyword);
}
}   // namespace f4m_1429cd2a0

// @f4 0x1429cd2d0
// `dynamic initializer for 'PersistAllLocation''   tesobjectrefr.cpp:505
namespace f4m_1429cd2e0 {
extern unsigned char PersistAllLocation_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PersistAllLocation();

void init_PersistAllLocation()
{
    BGSDefaultObject_ctor(PersistAllLocation_f, "PersistAllLocation_DO", 0x6b, "All actors tagged to persist in this location will be flagged as persistent and thus persist in all locations. Should be used only for actors that travle from one location to another.");
    atexit_f(destroy_PersistAllLocation);
}
}   // namespace f4m_1429cd2e0

// @f4 0x1429cd310
// `anonymous namespace'::`dynamic initializer for 'RefActivateLock''   tesobjectrefr.cpp:10404
namespace f4m_1429cd320 {
extern int DAT_1459d748c;

void init_RefActivateLock()
{
    DAT_1459d748c = 0;
}
}   // namespace f4m_1429cd320

// @f4 0x1429cd320
// RefrAudioUtils::`dynamic initializer for 'RefrLoopLock''   tesobjectrefr.cpp:14767
namespace f4m_1429cd330 {
extern int DAT_1459d7494;

void RefrAudioUtils_init_RefrLoopLock()
{
    DAT_1459d7494 = 0;
}
}   // namespace f4m_1429cd330

// @f4 0x1429cd330
// RefrAudioUtils::`dynamic initializer for 'RefrLoopingSoundMap''   tesobjectrefr.cpp:14768
namespace f4m_1429cd340 {
void RefrAudioUtils_destroy_RefrLoopingSoundMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void RefrAudioUtils_init_RefrLoopingSoundMap()
{
    atexit_f(RefrAudioUtils_destroy_RefrLoopingSoundMap);
}
}   // namespace f4m_1429cd340

// @f4 0x1429cd340
// `dynamic initializer for 'VirtualLocation''   tesobjectrefr.cpp:506
namespace f4m_1429cd350 {
extern unsigned char VirtualLocation_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_VirtualLocation();

void init_VirtualLocation()
{
    BGSDefaultObject_ctor(VirtualLocation_f, "VirtualLocation_DO", 0x6b, "Actors tagged to this location do not need to actually be inside it in the editor. Should be used for actors we need to be able to find for radiant story but which do not otherwise have a specific location.");
    atexit_f(destroy_VirtualLocation);
}
}   // namespace f4m_1429cd350

// @f4 0x1429cd380
// `dynamic initializer for 'WNPC_Caravan_KW''   tesobjectrefr.cpp:515
namespace f4m_1429cd390 {
extern unsigned char WNPC_Caravan_KW_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WNPC_Caravan_KW();

void init_WNPC_Caravan_KW()
{
    BGSDefaultObject_ctor(WNPC_Caravan_KW_f, "WNPC_Caravan_KW", 4, "This actor is may be told to lead a caravan during workshop mode.");
    atexit_f(destroy_WNPC_Caravan_KW);
}
}   // namespace f4m_1429cd390

// @f4 0x1429cd3c0
// `dynamic initializer for 'WNPC_Command_KW''   tesobjectrefr.cpp:514
namespace f4m_1429cd3d0 {
extern unsigned char WNPC_Command_KW_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WNPC_Command_KW();

void init_WNPC_Command_KW()
{
    BGSDefaultObject_ctor(WNPC_Command_KW_f, "WNPC_Command_DO", 4, "This actor is may be commanded during workshop mode.");
    atexit_f(destroy_WNPC_Command_KW);
}
}   // namespace f4m_1429cd3d0

// @f4 0x1429cd400
// `dynamic initializer for 'WNPC_Move_KW''   tesobjectrefr.cpp:516
namespace f4m_1429cd410 {
extern unsigned char WNPC_Move_KW_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WNPC_Move_KW();

void init_WNPC_Move_KW()
{
    BGSDefaultObject_ctor(WNPC_Move_KW_f, "WNPC_Move_KW", 4, "This actor is may be told to move between settlements during workshop mode.");
    atexit_f(destroy_WNPC_Move_KW);
}
}   // namespace f4m_1429cd410

// @f4 0x1429cd440
// `dynamic initializer for 'WorkShopObject_DO''   tesobjectrefr.cpp:513
namespace f4m_1429cd450 {
extern unsigned char WorkShopObject_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkShopObject_DO();

void init_WorkShopObject_DO()
{
    BGSDefaultObject_ctor(WorkShopObject_DO_f, "WorkShopObject_DO", 4, "Keyword used to flag a ref that an actor can use in workshop command mode");
    atexit_f(destroy_WorkShopObject_DO);
}
}   // namespace f4m_1429cd450

// @f4 0x1429cd480
// `dynamic initializer for 'WorkshopAssignCaravan_DO''   tesobjectrefr.cpp:517
namespace f4m_1429cd490 {
extern unsigned char WorkshopAssignCaravan_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopAssignCaravan_DO();

void init_WorkshopAssignCaravan_DO()
{
    BGSDefaultObject_ctor(WorkshopAssignCaravan_DO_f, "WorkshopAssignCaravan_DO", 4, "Keyword passed to script to signify that we want to assign a caravan to a location.");
    atexit_f(destroy_WorkshopAssignCaravan_DO);
}
}   // namespace f4m_1429cd490

// @f4 0x1429cd4c0
// `dynamic initializer for 'WorkshopAssignHome_DO''   tesobjectrefr.cpp:518
namespace f4m_1429cd4d0 {
extern unsigned char WorkshopAssignHome_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopAssignHome_DO();

void init_WorkshopAssignHome_DO()
{
    BGSDefaultObject_ctor(WorkshopAssignHome_DO_f, "WorkshopAssignHome_DO", 4, "Keyword passed to script to signify that we want to set a new home for a WNPC to a location.");
    atexit_f(destroy_WorkshopAssignHome_DO);
}
}   // namespace f4m_1429cd4d0

// @f4 0x1429cd500
// `dynamic initializer for 'WorkshopLocalLeaderPerk_DO''   tesobjectrefr.cpp:520
namespace f4m_1429cd510 {
extern unsigned char WorkshopLocalLeaderPerk_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopLocalLeaderPerk_DO();

void init_WorkshopLocalLeaderPerk_DO()
{
    BGSDefaultObject_ctor(WorkshopLocalLeaderPerk_DO_f, "WorkshopLocalLeaderPerk_DO", 0x5f, "Perk that enables/disables certain workshop functionalities.");
    atexit_f(destroy_WorkshopLocalLeaderPerk_DO);
}
}   // namespace f4m_1429cd510

// @f4 0x1429cd6c0
// `anonymous namespace'::`dynamic initializer for 'cWaterfallCollisionNodeName''   tesobjectrefr.cpp:382
namespace f4m_1429cd6d0 {
class BSFixedString;

extern BSFixedString DAT_1459d70c0;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_cWaterfallCollisionNodeName();
extern int atexit_f(void (*cleanup)());

void init_cWaterfallCollisionNodeName()
{
    BSFixedString_ctor(&DAT_1459d70c0, "WaterfallCollisionNode");
    atexit_f(destroy_cWaterfallCollisionNodeName);
}
}   // namespace f4m_1429cd6d0

// @f4 0x1429cdf00
// `anonymous namespace'::`dynamic initializer for 'sReferenceFactory''   tesobjectrefr.cpp:380
namespace f4m_1429cdf10 {
class TESObjectREFRFactory;
extern TESObjectREFRFactory sReferenceFactory_f;

void IFormFactory_RegisterFormFactory(uint8_t formType, TESObjectREFRFactory* factory);
void destroy_sReferenceFactory();
int atexit_f(void (*callback)());

// src: RTTI (factory type identified by its cleanup routine); reasoned registration name.
void RegisterReferenceFormFactory()
{
    const uint8_t referenceFormType = 0x40;
    IFormFactory_RegisterFormFactory(referenceFormType, &sReferenceFactory_f);
    atexit_f(destroy_sReferenceFactory);
}
}   // namespace f4m_1429cdf10

// @f4 0x142b69980
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b69990 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b69990

// @f4 0x142b69990
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142b699a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b699a0

// @f4 0x142b699e0
// `dynamic atexit destructor for '`anonymous namespace'::CurrentPlaneCollector::cCurrentPlaneID''
namespace f4m_142b699f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7480;
void BSFixedString_dtor(void *object);

void destroy_cCurrentPlaneID() { BSFixedString_dtor(&DAT_1459d7480); }
}   // namespace f4m_142b699f0

// @f4 0x142b699f0
// `dynamic atexit destructor for 'ActivationBlockedKeywordObject''
namespace f4m_142b69a00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActivationBlockedKeywordObject_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ActivationBlockedKeywordObject() { BGSDefaultObject_dtor(&ActivationBlockedKeywordObject_f); }
}   // namespace f4m_142b69a00

// @f4 0x142b69a00
// ``anonymous namespace'::SAttach::QAttachMap'::`2'::`dynamic atexit destructor for 'AttachMap''
namespace f4m_142b69a10 {
extern "C" void* DAT_142c89338;
extern "C" void* DAT_142c892f8;
extern "C" void* DAT_1459d7580;
extern "C" void* DAT_1459d7590;
extern "C" void NiTMapBase_RemoveAll(void* self);
extern "C" void NiFree_f(void* self);

extern "C" void QAttachMap_2_destroy_AttachMap()
{
    DAT_1459d7580 = &DAT_142c89338;
    NiTMapBase_RemoveAll(&DAT_1459d7580);
    DAT_1459d7580 = &DAT_142c892f8;
    NiTMapBase_RemoveAll(&DAT_1459d7580);
    NiFree_f(DAT_1459d7590);
}
}   // namespace f4m_142b69a10

// @f4 0x142b69a50
// `dynamic atexit destructor for 'BobbleheadKeyword_DO''
namespace f4m_142b69a60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BobbleheadKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_BobbleheadKeyword_DO() { BGSDefaultObject_dtor(&BobbleheadKeyword_DO_f); }
}   // namespace f4m_142b69a60

// @f4 0x142b69a60
// `dynamic atexit destructor for 'DogmeatCanNotCarryKeyword''
namespace f4m_142b69a70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DogmeatCanNotCarryKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_DogmeatCanNotCarryKeyword() { BGSDefaultObject_dtor(&DogmeatCanNotCarryKeyword_f); }
}   // namespace f4m_142b69a70

// @f4 0x142b69a70
// `dynamic atexit destructor for 'DogmeatCanNotRetrieveKeyword''
namespace f4m_142b69a80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DogmeatCanNotRetrieveKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_DogmeatCanNotRetrieveKeyword() { BGSDefaultObject_dtor(&DogmeatCanNotRetrieveKeyword_f); }
}   // namespace f4m_142b69a80

// @f4 0x142b69a80
// `dynamic atexit destructor for 'DogmeatKeyword''
namespace f4m_142b69a90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DogmeatKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_DogmeatKeyword() { BGSDefaultObject_dtor(&DogmeatKeyword_f); }
}   // namespace f4m_142b69a90

// @f4 0x142b69a90
// `dynamic atexit destructor for 'FeaturedItem_DO''
namespace f4m_142b69aa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FeaturedItem_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_FeaturedItem_DO() { BGSDefaultObject_dtor(&FeaturedItem_DO_f); }
}   // namespace f4m_142b69aa0

// @f4 0x142b69aa0
// `dynamic atexit destructor for 'FlightAvoidAreaObjDO''
namespace f4m_142b69ab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FlightAvoidAreaObjDO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_FlightAvoidAreaObjDO() { BGSDefaultObject_dtor(&FlightAvoidAreaObjDO_f); }
}   // namespace f4m_142b69ab0

// @f4 0x142b69ab0
// `TESObjectREFR::Load3D'::`87'::`dynamic atexit destructor for 'GOBO''
namespace f4m_142b69ac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GOBO_f;
void BSFixedString_dtor(void *object);

void Load3D_87_destroy_GOBO() { BSFixedString_dtor(&GOBO_f); }
}   // namespace f4m_142b69ac0

// @f4 0x142b69ac0
// `dynamic atexit destructor for 'IsAshPile_DO''
namespace f4m_142b69ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IsAshPile_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IsAshPile_DO() { BGSDefaultObject_dtor(&IsAshPile_DO_f); }
}   // namespace f4m_142b69ad0

// @f4 0x142b69ad0
// `dynamic atexit destructor for 'LODLinkDO''
namespace f4m_142b69ae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LODLinkDO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_LODLinkDO() { BGSDefaultObject_dtor(&LODLinkDO_f); }
}   // namespace f4m_142b69ae0

// @f4 0x142b69ae0
// `dynamic atexit destructor for 'LegendaryNPCKeyword''
namespace f4m_142b69af0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LegendaryNPCKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_LegendaryNPCKeyword() { BGSDefaultObject_dtor(&LegendaryNPCKeyword_f); }
}   // namespace f4m_142b69af0

// @f4 0x142b69af0
// `dynamic atexit destructor for 'MustPersistKeyword''
namespace f4m_142b69b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MustPersistKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_MustPersistKeyword() { BGSDefaultObject_dtor(&MustPersistKeyword_f); }
}   // namespace f4m_142b69b00

// @f4 0x142b69b00
// `dynamic atexit destructor for 'NoLiveDismemberKeyword''
namespace f4m_142b69b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoLiveDismemberKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_NoLiveDismemberKeyword() { BGSDefaultObject_dtor(&NoLiveDismemberKeyword_f); }
}   // namespace f4m_142b69b10

// @f4 0x142b69b10
// `dynamic atexit destructor for 'PersistAllLocation''
namespace f4m_142b69b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PersistAllLocation_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PersistAllLocation() { BGSDefaultObject_dtor(&PersistAllLocation_f); }
}   // namespace f4m_142b69b20

// @f4 0x142b69b20
// RefrAudioUtils::`dynamic atexit destructor for 'RefrLoopingSoundMap''
namespace f4m_142b69b30 {
extern unsigned char DAT_1436ea3f0[];
void BSTScatterTableBase_KillTable_3(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor(void*);
void BSTScatterTableKernel_NoOpFunctor_2();

void RefrAudioUtils_destroy_RefrLoopingSoundMap()
{
    BSTScatterTableBase_KillTable_3(DAT_1436ea3f0, BSTScatterTableKernel_NoOpFunctor_2, 1);
    BSTScatterTableKernel_dtor(DAT_1436ea3f0);
}
}   // namespace f4m_142b69b30

// @f4 0x142b69b50
// `dynamic atexit destructor for 'VirtualLocation''
namespace f4m_142b69b60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VirtualLocation_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VirtualLocation() { BGSDefaultObject_dtor(&VirtualLocation_f); }
}   // namespace f4m_142b69b60

// @f4 0x142b69b60
// `dynamic atexit destructor for 'WNPC_Caravan_KW''
namespace f4m_142b69b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WNPC_Caravan_KW_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WNPC_Caravan_KW() { BGSDefaultObject_dtor(&WNPC_Caravan_KW_f); }
}   // namespace f4m_142b69b70

// @f4 0x142b69b70
// `dynamic atexit destructor for 'WNPC_Command_KW''
namespace f4m_142b69b80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WNPC_Command_KW_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WNPC_Command_KW() { BGSDefaultObject_dtor(&WNPC_Command_KW_f); }
}   // namespace f4m_142b69b80

// @f4 0x142b69b80
// `dynamic atexit destructor for 'WNPC_Move_KW''
namespace f4m_142b69b90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WNPC_Move_KW_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WNPC_Move_KW() { BGSDefaultObject_dtor(&WNPC_Move_KW_f); }
}   // namespace f4m_142b69b90

// @f4 0x142b69b90
// `dynamic atexit destructor for 'WorkShopObject_DO''
namespace f4m_142b69ba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkShopObject_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkShopObject_DO() { BGSDefaultObject_dtor(&WorkShopObject_DO_f); }
}   // namespace f4m_142b69ba0

// @f4 0x142b69ba0
// `dynamic atexit destructor for 'WorkshopAssignCaravan_DO''
namespace f4m_142b69bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopAssignCaravan_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopAssignCaravan_DO() { BGSDefaultObject_dtor(&WorkshopAssignCaravan_DO_f); }
}   // namespace f4m_142b69bb0

// @f4 0x142b69bb0
// `dynamic atexit destructor for 'WorkshopAssignHome_DO''
namespace f4m_142b69bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopAssignHome_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopAssignHome_DO() { BGSDefaultObject_dtor(&WorkshopAssignHome_DO_f); }
}   // namespace f4m_142b69bc0

// @f4 0x142b69bc0
// `dynamic atexit destructor for 'WorkshopLocalLeaderPerk_DO''
namespace f4m_142b69bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopLocalLeaderPerk_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopLocalLeaderPerk_DO() { BGSDefaultObject_dtor(&WorkshopLocalLeaderPerk_DO_f); }
}   // namespace f4m_142b69bd0

// @f4 0x142b69cd0
// `anonymous namespace'::`dynamic atexit destructor for 'cWaterfallCollisionNodeName''
namespace f4m_142b69ce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d70c0;
void BSFixedString_dtor(void *object);

void destroy_cWaterfallCollisionNodeName() { BSFixedString_dtor(&DAT_1459d70c0); }
}   // namespace f4m_142b69ce0

// @f4 0x142b69ce0
// `Activation::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142b69cf0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1459d7528;
extern ElementArray DAT_1459d7510;
extern ElementArray DAT_1459d74f8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_1459d7528);
    DestroyArray(&DAT_1459d7510);
    DestroyArray(&DAT_1459d74f8);
}
}   // namespace f4m_142b69cf0

// @f4 0x142b6a210
// `anonymous namespace'::`dynamic atexit destructor for 'sReferenceFactory''
namespace f4m_142b6a220 {
extern const unsigned char DAT_142c884e8[];
extern unsigned __int64 sReferenceFactory_f;

void __cdecl IFormFactory_UnregisterFormFactory(unsigned __int8 flag);
void __fastcall IFormFactory_dtor(unsigned __int64* obj);

// Dynamic atexit destructor for sReferenceFactory // src: PDB 1.10.155
void __cdecl destroy_sReferenceFactory(void)
{
	sReferenceFactory_f = (unsigned __int64)DAT_142c884e8;
	IFormFactory_UnregisterFormFactory(0x40);
	IFormFactory_dtor(&sReferenceFactory_f);
}
}   // namespace f4m_142b6a220

// @f4 0x142b6a240
// `TESObjectREFR::GetBiped'::`2'::`dynamic atexit destructor for 'spanim''
namespace f4m_142b6a250 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed
struct Shared_142b6a250 {
    long references;  // 00
};
extern Shared_142b6a250* spanim_f;
void BipedAnim_dtor(Shared_142b6a250* object);

// Drops the reference held at 0x1459d7570; on the last one destroys the object (BipedAnim_dtor) and frees it on the engine heap.
void GetBiped_2_destroy_spanim()
{
    Shared_142b6a250* object = spanim_f;
    if (object && _InterlockedDecrement(&object->references) == 0) {
        BipedAnim_dtor(object);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
}
}   // namespace f4m_142b6a250

// @f4 0x142b6a2a0
// `TESObjectREFR::LoadControllerManager'::`41'::`dynamic atexit destructor for 'tempNameSC''
namespace f4m_142b6a2b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char tempNameSC_f;
void BSFixedString_dtor(void *object);

void LoadControllerManager_41_destroy_tempNameSC() { BSFixedString_dtor(&tempNameSC_f); }
}   // namespace f4m_142b6a2b0
