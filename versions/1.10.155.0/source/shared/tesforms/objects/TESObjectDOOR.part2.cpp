#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include <stddef.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x14033b130
// TESObjectDOOR::ClearData   tesobjectdoor.cpp:210
namespace f4m_14033b140 {
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear(bool release)
    {
        if (data) {
            if (release)
                Deallocate();
            size = 0;
        }
    }
};

class BSFixedStringCS {
public:
    BSFixedStringCS& operator=(const BSFixedStringCS&);
    BSStringPool::Entry* pData;
};

class BGSLocalizedString {
public:
    BGSLocalizedString(const char*);
    BSFixedStringCS StringData;
};

class TESObject : public TESForm {};
namespace BGSMod { namespace Template {
    class Items : public BaseFormComponent { BSTArray<void*> uiUnknown08; /* meaning unknown */ };
}}
class BGSTransform;
class BGSPreviewTransform : public BaseFormComponent { BGSTransform* uiUnknown08; /* meaning unknown */ };
class BGSSoundTagComponent : public BaseFormComponent {};
class TESBoundObject : public TESObject {
    struct BOUND_DATA {
        short uiUnknown00;  // meaning unknown
        short uiUnknown02;  // meaning unknown
        short uiUnknown04;  // meaning unknown
        short uiUnknown06;  // meaning unknown
        short uiUnknown08;  // meaning unknown
        short uiUnknown0A;  // meaning unknown
    } BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

class TESFullName : public BaseFormComponent { BGSLocalizedString uiUnknown08; /* meaning unknown */ };
namespace BSResource { struct ID; }
class TESModel : public BaseFormComponent {
    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned* pAddonsA;
    unsigned char uiNumTextures, uiNumTexturesSRGB, uiNumAddons, NumMaterials, cFlags;
};
class BGSMaterialSwap;
class BGSModelMaterialSwap : public TESModel {
    BGSMaterialSwap* uiUnknown30; /* meaning unknown */
    float uiUnknown38; /* meaning unknown */
};
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class BGSKeyword;
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
    BGSKeyword** pKeywordsA;
    unsigned uiNumKeywords;
};

class TESBoundAnimObject : public TESBoundObject {};
class TESMagicCasterForm {};
class TESMagicTargetForm {};
class DestructibleObjectData;
class BGSSoundDescriptorForm;
class BGSDestructibleObjectForm : public BaseFormComponent { DestructibleObjectData* pData; };
class BGSOpenCloseForm : public BaseFormComponent {};
class BGSNativeTerminalForm : public BaseFormComponent { uint64_t uiUnknown08; /* meaning unknown */ };

class TESObjectDOOR : public TESBoundAnimObject, public TESFullName, public BGSModelMaterialSwap,
                      public TESMagicCasterForm, public TESMagicTargetForm, public BGSDestructibleObjectForm,
                      public BGSOpenCloseForm, public BGSKeywordForm, public BGSNativeTerminalForm {
public:
    virtual void ClearData();
    BGSLocalizedString AltOpenText;
    BGSLocalizedString AltCloseText;
    BGSSoundDescriptorForm* pOpenSound;
    BGSSoundDescriptorForm* pCloseSound;
    BGSSoundDescriptorForm* pLoopSound;
    unsigned char cFlags;
    BSTArray<TESForm*> RandomTeleports;
};

extern __declspec(thread) unsigned int etMemContextS;
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

extern unsigned int DAT_1458d0698;
extern BGSLocalizedString DAT_1458d0690;  // empty
extern void QEmptyString_2_destroy_empty();  // destroys empty at exit

// src: PC_PDB_2019 0x14033b140
void TESObjectDOOR::ClearData()
{
    AutoMemContext doorContext(static_cast<MEM_CONTEXT>(98), false, 0, 0);
    {
        AutoMemContext arrayContext(static_cast<MEM_CONTEXT>(98), false, 0, 0);
        RandomTeleports.Clear(true);
    }

    if (!(DAT_1458d0698 & 1)) {
        DAT_1458d0698 |= 1;
        new (&DAT_1458d0690) BGSLocalizedString("");
        atexit(QEmptyString_2_destroy_empty);
    }
    AltOpenText = DAT_1458d0690;
    if (!(DAT_1458d0698 & 1)) {
        DAT_1458d0698 |= 1;
        new (&DAT_1458d0690) BGSLocalizedString("");
        atexit(QEmptyString_2_destroy_empty);
    }
    AltCloseText = DAT_1458d0690;
}
}   // namespace f4m_14033b140

// @f4 0x14033b710
// TESObjectDOOR::InitItemImpl   tesobjectdoor.cpp:239
namespace f4m_14033b720 {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };
struct Form_FUN_14033b720;
struct LinkFunctor_FUN_14033b720 { Form_FUN_14033b720* owner;unsigned* id; };
struct Container_FUN_1403409f0 { void BSTArray_ConditionalRemove(LinkFunctor_FUN_14033b720*,bool); };
void TESForm_AddCompileIndex(unsigned&,void*);void* BGSAudio_GetSoundDescriptor(unsigned);
struct Form_FUN_14033b720 { char first[16];unsigned flags;char rest[0x104];void* sound1;void* sound2;void* sound3;void* p130;Container_FUN_1403409f0 links;
 bool IsDeleted()const{return(flags>>3)&1;}void* TESForm_GetFile(int);void TESForm_SetInitialized(bool);void TESObjectDOOR_InitItemImpl(); };
void Form_FUN_14033b720::TESObjectDOOR_InitItemImpl(){Context context(0x62);if(!IsDeleted()){unsigned id=0;LinkFunctor_FUN_14033b720 linker={this,&id};links.BSTArray_ConditionalRemove(&linker,true);
 id=(unsigned)(size_t)sound1;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));sound1=BGSAudio_GetSoundDescriptor(id);}
 id=(unsigned)(size_t)sound2;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));sound2=BGSAudio_GetSoundDescriptor(id);}
 id=(unsigned)(size_t)sound3;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));sound3=BGSAudio_GetSoundDescriptor(id);}
 TESForm_SetInitialized(true);}}
}   // namespace f4m_14033b720

// @f4 0x14033d310
// TESObjectDOOR::HandleOpenFinish   tesobjectdoor.cpp:1353
namespace f4m_14033d320 {
// src: PC_PDB_2019 0x14033d320

extern __declspec(thread) uint32_t etMemContextS;
extern void* DAT_142c7dee0[];
extern void* DAT_142c7dee1[];
extern float DAT_1436e4a40;
extern float DAT_1436e4a58;
class TESObjectREFR;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
class TaskQueueInterface;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

void* AllocateDefaultAlignedBytes(uint64_t auiSize);
class TaskQueueInterface;
void TaskQueueInterface_QueueAlertActorsToDoorOpen(TaskQueueInterface* apQueue, TESObjectREFR* apRef);

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

template<int A, int B> class BSUntypedPointerHandle;

template<class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    BSPointerHandle() : uiHandle(0) {}
    BSPointerHandle(const BSPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& aRhs) { uiHandle = aRhs.uiHandle; return *this; }
    uint32_t uiHandle;
};

class NiAVObject;

class DoorTeleportData
{
public:
    void* pLinkedDoor;
    char pad08[0x24 - 0x08];
    uint8_t cFlags;
};

class TESForm
{
public:
    char pad00[0x10];
    uint32_t iFormFlags;
    uint32_t iFormID;
};

class TESObjectREFR
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v06a();
    virtual void v06b();
    virtual void v06c();
    virtual void v06d();
    virtual void v06e();
    virtual void v06f();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v07a();
    virtual void v07b();
    virtual void v07c();
    virtual void v07d();
    virtual void v07e();
    virtual void v07f();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v08a();
    virtual void v08b();
    virtual NiAVObject* Get3D() const;

    DoorTeleportData* GetTeleport() const;
    BSPointerHandle<TESObjectREFR> GetHandle();

    char pad08[0x14 - 0x08];
    uint32_t iFormID;
    char pad18[0xe0 - 0x18];
    TESForm* pObjectReference;
};

class TaskQueueInterface
{
public:
    void QueueAlertActorsToDoorOpen(TESObjectREFR* apDoor);
};

class IFadeDoneCallback;

namespace SendUIMessage
{
    void StartLoadingScreenFade(bool abFadeIn, float afFadeTime, IFadeDoneCallback* apCallback, float afDelay);
}

namespace BSPrecomputedVisibility
{
    namespace DoorStateData
    {
        void SetDoorIDOpen(uint32_t auiDoorID, bool abOpen);
    }
}

class BGSOpenCloseForm
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void HandleOpenFinish(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    static void HandleActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
};

class TESObjectDOORBase
{
public:
    virtual ~TESObjectDOORBase();
    char pad08[0xc8 - 0x08];
};

class TESObjectDOOR;

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

struct FadeVtable
{
    FadeVtable() {}
    void** pVtable;
};

class IFadeDoneCallback : public FadeVtable, public BSIntrusiveRefCounted
{
public:
    static void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }
    IFadeDoneCallback(void** apVtable) { pVtable = apVtable; }
};

class NormalDoorFadeCallback : public IFadeDoneCallback
{
public:
    NormalDoorFadeCallback(TESObjectDOOR* apDoor, const BSPointerHandle<TESObjectREFR>& ahRef) : IFadeDoneCallback(DAT_142c7dee0), pDoor(apDoor), hRef(ahRef) {}
    TESObjectDOOR* pDoor;
    BSPointerHandle<TESObjectREFR> hRef;
};

class TESObjectDOOR : public TESObjectDOORBase, public BGSOpenCloseForm
{
public:
    virtual void HandleOpenFinish(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    void HandlePlayerTeleport(BSPointerHandle<TESObjectREFR> ahRef);

    char padd0[0x130 - 0xd0];
    uint8_t cFlags;
};

inline bool IsFlagSet4(uint32_t auiFlags) { return (auiFlags >> 4) & 1; }

void TESObjectDOOR::HandleOpenFinish(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef)
{
    MemoryContextScope ctx(0x66);
    if (!apItemActivated)
        return;
    if (apItemActivated->GetTeleport() && !apItemActivated->GetTeleport()->pLinkedDoor) {
        BGSOpenCloseForm::HandleActivate(apItemActivated, apActionRef);
        if (apActionRef && apActionRef == TESObjectREFR_pPlayerRefr) {
            BSPointerHandle<TESObjectREFR> href = apItemActivated->GetHandle();
            if (!(cFlags & 2) && !(apItemActivated->GetTeleport()->cFlags & 2)) {
                SendUIMessage::StartLoadingScreenFade(true, DAT_1436e4a58, new NormalDoorFadeCallback(this, href), DAT_1436e4a40);
            } else {
                HandlePlayerTeleport(href);
            }
        } else if (apItemActivated->Get3D()) {
            TaskQueueInterface_QueueAlertActorsToDoorOpen(TaskQueueInterface_pInstance, apItemActivated);
        }
    }
    if (apItemActivated->Get3D() && !IsFlagSet4(apItemActivated->pObjectReference->iFormFlags))
        BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(apItemActivated->iFormID, true);
}
}   // namespace f4m_14033d320

// @f4 0x14033dba0
// TESObjectDOOR::PlayerPullFollower   tesobjectdoor.cpp:1749
namespace f4m_14033dbb0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class AIProcess {
public:
  void SetLastTimeProcessed(float afTime, bool aAffectMovement) throw();
};
class TESForm {
public:
  virtual ~TESForm();
  virtual void Unk1();
  virtual void Unk2();
  virtual void Unk3();
  virtual void Unk4();
  virtual void Unk5();
  virtual void Unk6();
  virtual void Unk7();
  virtual void Unk8();
  virtual void Unk9();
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
  virtual void Unk45();
  virtual void Unk46();
  virtual void Unk47();
  virtual void Unk48();
  virtual void Unk49();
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
  virtual void Unk190();
  virtual void Unk191();
  virtual void Unk192();
  virtual void Unk193();
  virtual void Unk194();
  virtual void Unk195();
  virtual void Unk196();
  virtual void Unk197();
  virtual void Unk198();
  virtual void Unk199();
  virtual void Unk200();
  virtual void Unk201();
  virtual void Unk202();
  virtual void Unk203();
  virtual void Unk204();
  virtual void Unk205();
  virtual void Unk206();
  virtual void Unk207();
  virtual void Unk208();
  virtual void Unk209();
  virtual void Unk210();
  virtual void Unk211();
  virtual void Unk212();
  virtual void Unk213();
  virtual void Unk214();
  virtual void Unk215();
  virtual void Unk216();
  virtual void Unk217();
  virtual void Unk218();
  virtual void Unk219();
  virtual void Unk220();
  virtual void Unk221();
  virtual void Unk222();
  virtual void Unk223();
  virtual void Unk224();
  virtual void Unk225();
  virtual void Unk226();
  virtual void Unk227();
  virtual void Unk228();
  virtual void Unk229();
  virtual void Unk230();
  virtual void Unk231();
  virtual void Unk232();
  virtual void Unk233();
  virtual void Unk234();
  virtual void Unk235();
  virtual void Unk236();
  virtual void Unk237();
  virtual void Unk238();
  virtual void Unk239();
  virtual void Unk240();
  virtual void Unk241();
  virtual void Unk242();
  virtual void Unk243();
  virtual void Unk244();
  virtual void Unk245();
  virtual void Unk246();
  virtual void Unk247();
  virtual void Unk248();
  virtual void Unk249();
  virtual void Unk250();
  virtual void Unk251();
  virtual void Unk252();
  virtual void Unk253();
  virtual bool IsInCombat() const;
  virtual void UpdateCombat();
  virtual void StopCombat();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refrData[0x300 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  AIProcess *currentProcess;
  void StopMoving(float afDecelerationMult) throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
  operator T *() const { return ptr; }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
class Calendar;
extern float Calendar_GetHour(const Calendar *self) throw();
class ProcessLists;
extern void ProcessLists_BuildFollowerListRecursive(ProcessLists *self, Actor *apActor, void *aReturnArray) throw();
extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator *) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *) throw();
extern ProcessLists *DAT_1458cee98;
extern Actor *pPlayer_f;
extern Calendar *DAT_1458d0ac0;
extern __declspec(thread) unsigned etMemContextS;

struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~ScopedMemoryContext() throw() { etMemContextS = previous; }
};

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() throw() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};
template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef BSTArrayIterator<T> Iterator;
  HeapArray() throw() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
  }
  ~HeapArray() throw() {
    if (data) {
      BSTArrayHeapAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  Iterator begin() const {
    T *first = static_cast<T *>(data);
    if (!size)
      first = nullptr;
    return Iterator(first);
  }
  Iterator end() const {
    T *last;
    if (!size)
      last = nullptr;
    else
      last = static_cast<T *>(data) + size;
    return Iterator(last);
  }
};

class TESObjectDOOR {
public:
  static void PlayerPullFollower();
};

// src: PC_PDB_2019 0x14033dbb0
void TESObjectDOOR::PlayerPullFollower() {
  ScopedMemoryContext context(102);
  HeapArray<BSPointerHandle<Actor> > followersA;
  ProcessLists_BuildFollowerListRecursive(DAT_1458cee98, pPlayer_f, &followersA);
  for (BSPointerHandle<Actor> it : followersA) {
    NiPointer<Actor> spfollower;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(it, spfollower);
    if (spfollower) {
      if (spfollower->IsInCombat())
        spfollower->StopCombat();
      spfollower->StopMoving(1.0f);
      AIProcess *process = spfollower->currentProcess;
      if (process)
        process->SetLastTimeProcessed(Calendar_GetHour(DAT_1458d0ac0) - 1.0f, true);
    }
  }
}
}   // namespace f4m_14033dbb0

// @f4 0x14033ed30
// TESObjectDOOR::Clone3D   tesobjectdoor.cpp:1787
namespace f4m_14033ed40 {
// src: PC_PDB_2019 0x14033ed40

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

void* op_new(size_t size);
class NiAVObject;
class TESObjectREFR;
class NiTimeController;
class NiRTTI;
class NiObjectNET;
class BSPlayerDistanceCheckController;
struct Handler_140341110;
class TESBoundObject;

template<class T>
class NiPointer
{
public:
    T* m_pObject;
};

class TESForm
{
public:
    uint8_t pad00[0x10];
    uint32_t flags;
    bool GetFlagBit23() const { return (flags >> 23) & 1; }
};

class TESObjectREFR : public TESForm
{
public:
    float GetScale() const;
};

class NiTimeController
{
public:
    virtual ~NiTimeController();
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
    virtual void Attach(NiAVObject* object);
};

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    NiTimeController* GetController(const NiRTTI* type) const;
    void RemoveController(NiTimeController* controller);
};

class BSPlayerDistanceCheckController : public NiTimeController
{
public:
    BSPlayerDistanceCheckController();
    void* operator new(size_t size) { return op_new(size); }
    void SetCheckDistance(float distance, unsigned int flag);
    uint8_t pad08[0x58];
};

class DispatchResult
{
public:
    uint8_t pad00[0x18];
    uint32_t flags;
};

class DispatchArg
{
public:
    uint64_t value;
};

struct Handler_140341110;
void* NiObjectNET_GetOrCreateExtraData(void* object, void* self, void* arg);

extern NiRTTI BSPlayerDistanceCheckController_ms_RTTI;
extern uint8_t BSXFlags_TagS;
extern float DAT_142c48d60;
extern float DAT_1436e49f8;
extern float DAT_1436e4a10;

void BSPlayerDistanceCheckController_SetCallback(BSPlayerDistanceCheckController* controller, void (*callback)(NiAVObject*, uint32_t, bool));

class TESBoundObject
{
public:
    virtual ~TESBoundObject();
    virtual void Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d);
};

class TESObjectDOOR : public TESBoundObject
{
public:
    virtual void Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d);
    static void AutoDoorCallback(NiAVObject* object, uint32_t type, bool flag);
};

void TESObjectDOOR::Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d)
{
    MemoryContextScope scope(0x64);

    TESBoundObject::Clone3D(apRequester, arsp3d);

    if (arsp3d.m_pObject)
    {
        float scale = apRequester ? apRequester->GetScale() : DAT_142c48d60;
        NiTimeController* controller = ((NiObjectNET*)arsp3d.m_pObject)->GetController(&BSPlayerDistanceCheckController_ms_RTTI);

        if ((*(uint8_t*)((uint8_t*)this + 0x130) & 2) != 0 &&
            (!apRequester || !apRequester->GetFlagBit23()))
        {
            if (!controller)
            {
                controller = new BSPlayerDistanceCheckController;
                BSPlayerDistanceCheckController* distanceController = (BSPlayerDistanceCheckController*)controller;
                distanceController->SetCheckDistance(DAT_1436e4a10 - DAT_1436e49f8 + DAT_1436e49f8 * scale, 0u);
                distanceController->SetCheckDistance(DAT_1436e49f8 * scale, 1u);
                BSPlayerDistanceCheckController_SetCallback(distanceController, &TESObjectDOOR::AutoDoorCallback);
                controller->Attach(arsp3d.m_pObject);
            }
            else
            {
                ((BSPlayerDistanceCheckController*)controller)->SetCheckDistance(DAT_1436e4a10 - DAT_1436e49f8 + DAT_1436e49f8 * scale, 0u);
                ((BSPlayerDistanceCheckController*)controller)->SetCheckDistance(DAT_1436e49f8 * scale, 1u);
            }

            DispatchArg arg;
            DispatchResult* result = (DispatchResult*)NiObjectNET_GetOrCreateExtraData(arsp3d.m_pObject, &BSXFlags_TagS, &arg);
            result->flags |= 1;
        }
        else if (controller)
        {
            ((NiObjectNET*)arsp3d.m_pObject)->RemoveController(controller);
        }
    }
}
}   // namespace f4m_14033ed40

// @f4 0x14033f030
// TESObjectDOOR::RemoveRandomTeleport   tesobjectdoor.cpp:1942
namespace f4m_14033f040 {
extern __declspec(thread) uint32_t etMemContextS;

// The memory context this thread files its allocations under.  src: PC_PDB_2019 (enum name)
enum MEM_CONTEXT
{
    MC_UNK_62 = 0x62
};

// Files the thread's allocations under one memory context for the life of the scope.  src: PC_PDB_2019 (class name)
class AutoMemContext
{
public:
    // src: PC_PDB_2019 0x1400078e0
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

// The form types.  src: PC_PDB_2019 (ENUM_FORM_ID; the enumerator names are reasoned)
enum ENUM_FORM_ID {
    kFormTypeCELL = 0x3F,
    kFormTypeWRLD = 0x4A
};

// src: RTTI
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// The base of every game object.  src: PC_PDB_2019 (layout)
class TESForm : public BaseFormComponent
{
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    uint64_t SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: RTTI
class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;
};

// src: PC_PDB_2019 (layout)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    // Cell flag bits.  src: reasoned
    enum {
        CF_INTERIOR = 1
    };

    bool IsInterior() const { return (sCellFlags & CF_INTERIOR) != 0; }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Returns the index of the first element equal to item, or 0xFFFFFFFF.
    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i) {
            if (static_cast<T*>(this->data)[i] == item) {
                found = i;
            }
        }
        return found;
    }

    // src: PC_PDB_2019 0x1400b4f40
    void RemoveFast(uint32_t index, uint32_t count);
};

// src: PC_PDB_2019 (layout)
class TESObjectDOOR
{
public:
    void RemoveRandomTeleport(TESForm* apSpace);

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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t AltOpenText;
    uint64_t AltCloseText;
    void* pOpenSound;
    void* pCloseSound;
    void* pLoopSound;
    uint8_t cFlags;
    BSTArray<TESForm*, BSTArrayHeapAllocator> RandomTeleports;
};

// Removes an interior cell or a worldspace from the door's random teleport destinations.
// src: PC_PDB_2019 0x14033f040
void TESObjectDOOR::RemoveRandomTeleport(TESForm* apSpace)
{
    AutoMemContext context(MC_UNK_62, false, 0, 0);

    if (apSpace) {
        switch (apSpace->GetFormType()) {
        case kFormTypeCELL:
            if (!static_cast<TESObjectCELL*>(apSpace)->IsInterior()) {
                break;
            }
        case kFormTypeWRLD:
            {
                uint32_t index = RandomTeleports.GetItemIndex(apSpace);
                if (index != 0xFFFFFFFF) {
                    RandomTeleports.RemoveFast(index, 1);
                }
            }
            break;
        }
    }
}
}   // namespace f4m_14033f040

// @f4 0x14033f1a0
// TESObjectDOOR::FindRandomTeleportTarget   tesobjectdoor.cpp:1999
namespace f4m_14033f1b0 {
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiCount, uint32_t auiItemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray(uint32_t auiCount)
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)pBuffer)[auiIndex]; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return ((T*)this->data)[auiIndex]; }
};

class TESForm
{
public:
    char pad00[0x20];
};

class TESWorldSpace;
class TESObjectREFR;

class TESObjectCELL : public TESForm
{
public:
    static TESObjectREFR* PickRandomTeleportDoorInSpace(TESForm* apDestination, TESForm* apSpace, TESObjectREFR** appBackup);

    char pad20[0x20];
    uint16_t cCellFlags;

    bool IsInterior() const { return (cCellFlags & 1) != 0; }
};

class TESObjectREFR : public TESForm
{
public:
    TESWorldSpace* GetWorldspace();

    char pad20[0xb8 - 0x20];
    TESObjectCELL* pParentCell;
};

class TESObjectDOOR;

class PlayerCharacter
{
public:
    unsigned char GetLastSpaceForDoor(TESObjectDOOR* apDoor);
    void SetLastSpaceForDoor(TESObjectDOOR* apDoor, unsigned char aucSpace);
};

extern "C" PlayerCharacter* pPlayer_f;

namespace BSRandom
{
    uint32_t UnsignedInt(uint32_t auiMax);
}

class TESObjectDOOR : public TESForm
{
public:
    TESObjectREFR* FindRandomTeleportTarget(TESObjectREFR* apStartDoor, TESObjectREFR*);

    char pad20[0x138 - 0x20];
    BSTArray<TESForm*, BSTArrayHeapAllocator> RandomTeleports;
};

// src: PC_PDB_2019 0x14033f1b0
TESObjectREFR* TESObjectDOOR::FindRandomTeleportTarget(TESObjectREFR* apStartDoor, TESObjectREFR*)
{
    TESObjectREFR* pTarget = 0;
    TESObjectREFR* pbackup = 0;
    if (apStartDoor)
    {
        TESForm* pSpace = (TESForm*)apStartDoor->GetWorldspace();
        if (!pSpace)
        {
            TESObjectCELL* pCell = apStartDoor->pParentCell;
            if (pCell && pCell->IsInterior())
                pSpace = pCell;
        }
        if (pSpace)
        {
            BSScrapArray<bool> checked(RandomTeleports.size);
            for (uint32_t i = 0; i < checked.size; ++i)
                checked[i] = false;
            uint32_t uiCount = RandomTeleports.size;
            uint32_t uiIndex = (uint32_t)-1;
            uint32_t uiTries = 0;
            uint32_t uiBackupIndex = (uint32_t)-1;
            uint32_t uiLastSpace = pPlayer_f->GetLastSpaceForDoor(this);
            while (uiTries < uiCount && !pTarget)
            {
                ++uiTries;
                uiIndex = BSRandom::UnsignedInt((uint32_t)-1) % uiCount;
                while (checked[uiIndex])
                    uiIndex = BSRandom::UnsignedInt((uint32_t)-1) % uiCount;
                pTarget = TESObjectCELL::PickRandomTeleportDoorInSpace(RandomTeleports[uiIndex], pSpace, &pbackup);
                if (pbackup && uiBackupIndex == (uint32_t)-1)
                    uiBackupIndex = uiIndex;
                if (pTarget && uiIndex == uiLastSpace)
                {
                    pbackup = pTarget;
                    uiBackupIndex = uiIndex;
                    pTarget = 0;
                }
                checked[uiIndex] = true;
            }
            if (uiIndex != (uint32_t)-1)
                pPlayer_f->SetLastSpaceForDoor(this, (unsigned char)uiIndex);
        }
    }
    return pTarget;
}
}   // namespace f4m_14033f1b0

// @f4 0x1403401e0
// <lambda_3b9fe944f3e7d7dbcf6f51c182a6dabc>::operator()   tesobjectdoor.cpp:808
namespace f4m_1403401f0 {
class NiUpdateData;

class NiObject : public NiRefObject {
public:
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
    NiObject* Clone();
};

class NiAVObject : public NiObject {
public:
    void Update(NiUpdateData& arData);
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58 (+0x1d0)
};

struct bhkIAddToWorld;

class bhkWorld {
public:
    bool AddObjects(NiAVObject* apObject, bool abRecurse, bool abForce, unsigned int auiGroup, bool abActivate,
                    const bhkIAddToWorld* apAddToWorld);
};

// Visits the geometry under a scene graph object with a functor.
struct GeometryFunctor {};
void BSVisit_TraverseScenegraphGeometries(NiAVObject* apObject, const GeometryFunctor& arFunctor);

struct DoorCloneVisitor {
    int lambda_3b9fe944_op_call(NiPointer<NiAVObject> aspRoot) const;

    bhkWorld* pWorld;
    NiNode* pParent;
    NiUpdateData* pUpdateData;
};

// src: PC_PDB_2019 0x1403401f0 (a lambda in TESObjectDOOR.cpp)
int DoorCloneVisitor::lambda_3b9fe944_op_call(NiPointer<NiAVObject> aspRoot) const {
    NiAVObject* pRoot = aspRoot;
    if (pRoot) {
        NiAVObject* pClone = static_cast<NiAVObject*>(pRoot->Clone());
        NiPointer<NiAVObject> spClone(pClone);
        pParent->AttachChild(pClone, true);
        spClone->Update(*pUpdateData);
        BSVisit_TraverseScenegraphGeometries(spClone, GeometryFunctor());
        pWorld->AddObjects(spClone, true, true, 0, true, 0);
    }
    return 1;
}
}   // namespace f4m_1403401f0

// @f4 0x140340ec0
// TESObjectCELL::ForEachReference<<lambda_789b5c97dff6c92b4b0561033d686ac1> >   tesobjectcell.h:780
namespace f4m_140340ed0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct Self140340ed0 {
    uint8_t unk0[0x70];
    void** arr;
    uint64_t unk78;
    uint32_t count;
    uint8_t unk84[0xc0 - 0x84];
    BSSpinLock lock;
};

struct Arg140340ed0 {
    void** p0;
    void* p8;
    void** p10;
};

extern void* TESObjectREFR_pPlayerRefr;
extern bool ShouldRefMoveWithTransCell(void* item);
extern bool TESObjectDOOR_IsRefInTransitionCell(void* item, void* a);
extern void MoveRefToLinkedCell(void* a, void* b, void* c, void* item);

int TESObjectCELL_ForEachReference(Self140340ed0* self, Arg140340ed0* arg2) {
    LockGuard guard(&self->lock);
    for (int64_t i = static_cast<int32_t>(self->count) - 1; i >= 0; --i) {
        void* item = self->arr[i];
        if (item && item != TESObjectREFR_pPlayerRefr && ShouldRefMoveWithTransCell(item) && TESObjectDOOR_IsRefInTransitionCell(item, *arg2->p0)) {
            MoveRefToLinkedCell(arg2->p8, *arg2->p0, *arg2->p10, item);
        }
    }
    return 1;
}
}   // namespace f4m_140340ed0

// @f4 0x140341040
// NiExtraDataContainer::GetOrCreate<<lambda_8cce195315b2bcb45c86e83a904e2ddb> >   niextradata.h:166
namespace f4m_140341050 {
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t threadID;      // 00
    volatile int32_t lockCount; // 04
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct BSAutoWriteLock_140341050
{
    BSReadWriteLock* lock;

    explicit BSAutoWriteLock_140341050(BSReadWriteLock* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock_140341050()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct Entry_1401cd540;
void* BSXFlags_ctor(void* memory);

struct Map_1401cd540_140341050
{
    Entry_1401cd540** entries;  // 00
    uint64_t capacity;          // 08
    uint32_t size;              // 10
    uint32_t flags;             // 14
    BSReadWriteLock lock;       // 18

    Entry_1401cd540* NiExtraDataContainer_GetOrCreate(const void* key);
};

int NiExtraDataContainer_FindIndex(Map_1401cd540_140341050* map, const void* key);
void BSTArray_Add(Map_1401cd540_140341050* map, Entry_1401cd540* entry);
void NiExtraDataContainer_CheckLargeSize(Map_1401cd540_140341050* map);

Entry_1401cd540* Map_1401cd540_140341050::NiExtraDataContainer_GetOrCreate(const void* key)
{
    BSAutoWriteLock_140341050 locker(&lock);
    Entry_1401cd540* result;
    int index = NiExtraDataContainer_FindIndex(this, key);
    if (index >= 0) {
        result = entries[(uint32_t)index];
    } else {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        result = memory ? (Entry_1401cd540*)BSXFlags_ctor(memory) : 0;
        if (result) {
            BSTArray_Add(this, result);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return result;
}
}   // namespace f4m_140341050

// @f4 0x140341c20
// ConcreteObjectFormFactory<TESObjectDOOR,32,4,3>::ConcreteObjectFormFactory<TESObjectDOOR,32,4,3>   tesform.h:231
namespace f4m_140341c30 {
// The constructor of ConcreteObjectFormFactory<TESObjectDOOR, 32, 4, 3>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 32 (0x20); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectDOOR;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_140341c30 {
public:
    IFormFactory_140341c30(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_140341c30();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_140341c30* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_140341c30 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_140341c30(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESObjectDOOR, 32, 4, 3>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_140341c30

// @f4 0x140341c60
// BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>::EventSource<AutoLoadDoorRolloverEvent>   bstglobalevent.h:112
namespace f4m_140341c70 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct AutoLoadDoorRolloverEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>* DAT_1458e3c58;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<AutoLoadDoorRolloverEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<AutoLoadDoorRolloverEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_1458e3c58 = static_cast<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140341c70

// @f4 0x140341d10
// BSTGlobalEvent::EventSource<ClearQuickContainerEvent>::EventSource<ClearQuickContainerEvent>   bstglobalevent.h:112
namespace f4m_140341d20 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct ClearQuickContainerEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ClearQuickContainerEvent>* DAT_1458e3c50;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<ClearQuickContainerEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ClearQuickContainerEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_1458e3c50 = static_cast<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ClearQuickContainerEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140341d20

// @f4 0x140342370
// ConcreteObjectFormFactory<TESObjectDOOR,32,4,3>::~ConcreteObjectFormFactory<TESObjectDOOR,32,4,3>
namespace f4m_140342380 {
// The destructor of ConcreteFormFactory<TESObjectDOOR, 32>: clears the factory slot of form type 32 (0x20), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140342380 {
public:
    virtual ~FormFactoryBase_140342380() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectDOOR;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140342380 {
public:
    void ConcreteObjectFormFactory_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectDOOR, 32>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_140342380

// @f4 0x140342c10
// BSTOptional<AutoLoadDoorRolloverData>::Create   bstoptional.h:348
namespace f4m_140342c20 {
extern void BSFixedStringCS_ctor(void *destination, const void *source);
struct CopiedPayload {
  uint32_t identifier;
  void *value;
  CopiedPayload(const CopiedPayload &source) : identifier(source.identifier) {
    BSFixedStringCS_ctor(&value, &source.value);
  }
};
struct PayloadResult {
  CopiedPayload payload;
  bool ready;
};
// src: reasoned — constructs a result payload in place and marks the result
// ready.
void CopyConstructPayloadResult(PayloadResult *destination,
                                const PayloadResult *source) {
  new (&destination->payload) CopiedPayload(source->payload);
  destination->ready = true;
}
}   // namespace f4m_140342c20

// @f4 0x140343830
// `anonymous namespace'::AutoDoorFadeCallback::OnFadeComplete   tesobjectdoor.cpp:1659
namespace f4m_140343840 {
class HandleManager;
class TESObjectREFR;
class Actor;

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }

    unsigned int QRefCount() const
    {
        return m_uiRefCount & 0x3ff;
    }
};

struct BSHandleEntry
{
    unsigned int uiHandleInfo;
    unsigned int pad04;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry BSPointerHandleManager_HandleEntries[];
extern unsigned int BSUntypedPointerHandle_hNull;

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
        {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <unsigned int ID_BITS, unsigned int COUNT_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(unsigned int auiHandle) : uiHandle(auiHandle) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle() : Handle() {}
    BSPointerHandle(unsigned int auiHandle) : Handle(auiHandle) {}

    NiPointer<T> get()
    {
        NiPointer<T> sp;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, sp);
        return sp;
    }

    NiPointer<T> get() const
    {
        NiPointer<T> sp;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, sp);
        return sp;
    }

    Handle Handle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void UnkSlot66();
    virtual void UnkSlot67();
    virtual void UnkSlot68();
    virtual void UnkSlot69();
    virtual void UnkSlot70();
    virtual void UnkSlot71();
    virtual void UnkSlot72();
    virtual void UnkSlot73();
    virtual void UnkSlot74();
    virtual void UnkSlot75();
    virtual void UnkSlot76();
    virtual void UnkSlot77();
    virtual void UnkSlot78();
    virtual void UnkSlot79();
    virtual void UnkSlot80();
    virtual void UnkSlot81();
    virtual void UnkSlot82();
    virtual void UnkSlot83();
    virtual void UnkSlot84();
    virtual void UnkSlot85();
    virtual void UnkSlot86();
    virtual void UnkSlot87();
    virtual void UnkSlot88();
    virtual void UnkSlot89();
    virtual void UnkSlot90();
    virtual void UnkSlot91();
    virtual void UnkSlot92();
    virtual void UnkSlot93();
    virtual void UnkSlot94();
    virtual void UnkSlot95();
    virtual void UnkSlot96();
    virtual void UnkSlot97();
    virtual void UnkSlot98();
    virtual void UnkSlot99();
    virtual void UnkSlot100();
    virtual void UnkSlot101();
    virtual void UnkSlot102();
    virtual void UnkSlot103();
    virtual void UnkSlot104();
    virtual void UnkSlot105();
    virtual void UnkSlot106();
    virtual void UnkSlot107();
    virtual void UnkSlot108();
    virtual void UnkSlot109();
    virtual void UnkSlot110();
    virtual void UnkSlot111();
    virtual void UnkSlot112();
    virtual void UnkSlot113();
    virtual void UnkSlot114();
    virtual void UnkSlot115();
    virtual void UnkSlot116();
    virtual void UnkSlot117();
    virtual void UnkSlot118();
    virtual void UnkSlot119();
    virtual void UnkSlot120();
    virtual void UnkSlot121();
    virtual void UnkSlot122();
    virtual void UnkSlot123();
    virtual void UnkSlot124();
    virtual void UnkSlot125();
    virtual void UnkSlot126();
    virtual void UnkSlot127();
    virtual void UnkSlot128();
    virtual void UnkSlot129();
    virtual void UnkSlot130();
    virtual void UnkSlot131();
    virtual void UnkSlot132();
    virtual void UnkSlot133();
    virtual void UnkSlot134();
    virtual void UnkSlot135();
    virtual void UnkSlot136();
    virtual void UnkSlot137();
    virtual void UnkSlot138();
    virtual void UnkSlot139();
    virtual void UnkSlot140();
    virtual void UnkSlot141();
    virtual void UnkSlot142();
    virtual void UnkSlot143();
    virtual void UnkSlot144();
    virtual void UnkSlot145();
    virtual void UnkSlot146();
    virtual void UnkSlot147();
    virtual void UnkSlot148();
    virtual void UnkSlot149();
    virtual void UnkSlot150();
    virtual void UnkSlot151();
    virtual void UnkSlot152();
    virtual void UnkSlot153();
    virtual void UnkSlot154();
    virtual void UnkSlot155();
    virtual void UnkSlot156();
    virtual void UnkSlot157();
    virtual void UnkSlot158();
    virtual void UnkSlot159();
    virtual void UnkSlot160();
    virtual void UnkSlot161();
    virtual void UnkSlot162();
    virtual void UnkSlot163();
    virtual void UnkSlot164();
    virtual void UnkSlot165();
    virtual void UnkSlot166();
    virtual void UnkSlot167();
    virtual void UnkSlot168();
    virtual void UnkSlot169();
    virtual void UnkSlot170();
    virtual void UnkSlot171();
    virtual void UnkSlot172();
    virtual void UnkSlot173();
    virtual void UnkSlot174();
    virtual void UnkSlot175();
    virtual void UnkSlot176();
    virtual void UnkSlot177();
    virtual void UnkSlot178();
    virtual void UnkSlot179();
    virtual void UnkSlot180();
    virtual void UnkSlot181();
    virtual void UnkSlot182();
    virtual void UnkSlot183();
    virtual void UnkSlot184();
    virtual void UnkSlot185();
    virtual void UnkSlot186();
    virtual void UnkSlot187();
    virtual void UnkSlot188();
    virtual void UnkSlot189();
    virtual void UnkSlot190();
    virtual void UnkSlot191();
    virtual void UnkSlot192();
    virtual void UnkSlot193();
    virtual void UnkSlot194();
    virtual void UnkSlot195();
    virtual void UnkSlot196();
    virtual void UnkSlot197();
    virtual void UnkSlot198();
    virtual void UnkSlot199();
    virtual void UnkSlot200();
    virtual void UnkSlot201();
    virtual void UnkSlot202();
    virtual void UnkSlot203();
    virtual void UnkSlot204();
    virtual void UnkSlot205();
    virtual void UnkSlot206();
    virtual void UnkSlot207();
    virtual void UnkSlot208();
    virtual void UnkSlot209();
    virtual void UnkSlot210();
    virtual void UnkSlot211();
    virtual void UnkSlot212();
    virtual void UnkSlot213();
    virtual void UnkSlot214();
    virtual void UnkSlot215();
    virtual void UnkSlot216();
    virtual void UnkSlot217();
    virtual void UnkSlot218();
    virtual void UnkSlot219();
    virtual void UnkSlot220();
    virtual void UnkSlot221();
    virtual void UnkSlot222();
    virtual void UnkSlot223();
    virtual void UnkSlot224();
    virtual void UnkSlot225();
    virtual void UnkSlot226();
    virtual void UnkSlot227();
    virtual void UnkSlot228();
    virtual void UnkSlot229();
    virtual void UnkSlot230();
    virtual void UnkSlot231();
    virtual void UnkSlot232();
    virtual void UnkSlot233();
    virtual void UnkSlot234();
    virtual void UnkSlot235();
    virtual void UnkSlot236();
    virtual void UnkSlot237();
    virtual void UnkSlot238();
    virtual void UnkSlot239();
    virtual void UnkSlot240();
    virtual void UnkSlot241();
    virtual void UnkSlot242();
    virtual void UnkSlot243();
    virtual void UnkSlot244();
    virtual void UnkSlot245();
    virtual void UnkSlot246();
    virtual void UnkSlot247();
    virtual void UnkSlot248();
    virtual void UnkSlot249();
    virtual void UnkSlot250();
    virtual void UnkSlot251();
    virtual void UnkSlot252();
    virtual void UnkSlot253();
    virtual void UnkSlot254();
    virtual void UnkSlot255();
    virtual void UnkSlot256();
    virtual void UnkSlot257();
    virtual void UnkSlot258();
    virtual void UnkSlot259();
    virtual void UnkSlot260();
    virtual void UnkSlot261();
    virtual void UnkSlot262();
    virtual void UnkSlot263();
    virtual void UnkSlot264();
    virtual void UnkSlot265();
    virtual void UnkSlot266();
    virtual void UnkSlot267();
    virtual void UnkSlot268();
    virtual void UnkSlot269();
    virtual void UnkSlot270();
    virtual void UnkSlot271();
    virtual void UnkSlot272();
    virtual void UnkSlot273();
    virtual void UnkSlot274();
    virtual void UnkSlot275();
    virtual void UnkSlot276();
    virtual const BSPointerHandle<Actor> GetMountHandle();

    BSPointerHandle<TESObjectREFR> CreateRefHandle()
    {
        if (QRefCount() == 0)
        {
            return BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle_hNull);
        }
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }
};

class Actor : public TESObjectREFR
{
public:
    bool PlaceMountAtClosestMountMarker(Actor* apMount);

    uint8_t unk030[0x100];
    uint32_t uiActorFlags;
    uint8_t unk134[0x924];
    BSPointerHandle<TESObjectREFR> hAutoDoor;
};

extern Actor* pPlayer_f;

// @f4-second-body 0x14000ab60
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arSmartPointer)
{
    unsigned int uiHandle = arHandle.Handle.uiHandle;
    if (uiHandle != 0)
    {
        unsigned int uiIndex = uiHandle & 0x1fffff;
        unsigned int uiAge = uiHandle & 0x3e00000;
        BSHandleEntry* pEntry = &BSPointerHandleManager_HandleEntries[uiIndex];
        BSHandleRefObject* pRef = pEntry->pObject;
        TESObjectREFR* pObj = pRef ? static_cast<TESObjectREFR*>(pRef) : 0;
        arSmartPointer = pObj;
        unsigned int uiInfo = pEntry->uiHandleInfo;
        if (((uiInfo >> 26) & 1) == 0 || (uiInfo & 0x3e00000) != uiAge || (arSmartPointer->m_uiRefCount >> 11) != uiIndex)
        {
            arHandle.Handle.uiHandle = 0;
            arSmartPointer = 0;
        }
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

// @f4-second-body 0x140023870
template <>
bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(const BSPointerHandle<Actor>& arHandle, NiPointer<Actor>& arSmartPointer)
{
    unsigned int uiHandle = arHandle.Handle.uiHandle;
    if (uiHandle != 0)
    {
        unsigned int uiIndex = uiHandle & 0x1fffff;
        unsigned int uiAge = uiHandle & 0x3e00000;
        BSHandleEntry* pEntry = &BSPointerHandleManager_HandleEntries[uiIndex];
        BSHandleRefObject* pRef = pEntry->pObject;
        Actor* pObj = pRef ? static_cast<Actor*>(pRef) : 0;
        arSmartPointer = pObj;
        unsigned int uiInfo = pEntry->uiHandleInfo;
        if (((uiInfo >> 26) & 1) == 0 || (uiInfo & 0x3e00000) != uiAge || (arSmartPointer->m_uiRefCount >> 11) != uiIndex)
        {
            arSmartPointer = 0;
        }
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

namespace
{
    class AutoDoorFadeCallback
    {
    public:
        virtual ~AutoDoorFadeCallback();
        virtual void OnFadeComplete();

        uint64_t unk08;
        BSPointerHandle<TESObjectREFR> hDoorRef;
    };

    // src: PC_PDB_2019 0x140343840
    void AutoDoorFadeCallback::OnFadeComplete()
    {
        NiPointer<TESObjectREFR> spdoorref = hDoorRef.get();
        if (spdoorref)
        {
            if ((pPlayer_f->uiActorFlags & 0x1e0000) == 0)
            {
                NiPointer<Actor> spmount = pPlayer_f->GetMountHandle().get();
                pPlayer_f->PlaceMountAtClosestMountMarker(spmount);
                Actor* pPlayer = pPlayer_f;
                pPlayer->hAutoDoor = spdoorref->CreateRefHandle();
            }
        }
    }
}
}   // namespace f4m_140343840

// @f4 0x1429c6020
// `dynamic initializer for 'fAutoDoorDisplayDistance''   tesobjectdoor.cpp:97
namespace f4m_1429c6030 {
// src: PC_PDB_2019 0x1429c6030: fAutoDoorDisplayDistance. One definition, two functions: its dynamic initializer 0x1429c6030 and its atexit
// destructor 0x142b653a0.
SettingT<GameSettingCollection> fAutoDoorDisplayDistance("fAutoDoorDisplayDistance", 700.0f);
}   // namespace f4m_1429c6030

// @f4 0x1429c6090
// `dynamic initializer for 'fAutoDoorFadeSecs''   tesobjectdoor.cpp:99
namespace f4m_1429c60a0 {
// src: PC_PDB_2019 0x1429c60a0: fAutoDoorFadeSecs. One definition, two functions: its dynamic initializer 0x1429c60a0 and its atexit
// destructor 0x142b653e0.
SettingT<INISettingCollection> fAutoDoorFadeSecs("fAutoDoorFadeSecs:General", 0.5f);
}   // namespace f4m_1429c60a0

// @f4 0x1429c6160
// `dynamic initializer for 'fNormalDoorFadeSecs''   tesobjectdoor.cpp:101
namespace f4m_1429c6170 {
// src: PC_PDB_2019 0x1429c6170: fNormalDoorFadeSecs. One definition, two functions: its dynamic initializer 0x1429c6170 and its atexit
// destructor 0x142b65420.
SettingT<INISettingCollection> fNormalDoorFadeSecs("fNormalDoorFadeSecs:General", 0.4f);
}   // namespace f4m_1429c6170

// @f4 0x1429c6240
// `dynamic initializer for 'fRandomDoorDistance''   tesobjectdoor.cpp:94
namespace f4m_1429c6250 {
// src: PC_PDB_2019 0x1429c6250: fRandomDoorDistance. One definition, two functions: its dynamic initializer 0x1429c6250 and its atexit
// destructor 0x142b654a0.
SettingT<GameSettingCollection> fRandomDoorDistance("fRandomDoorDistance", 150.0f);
}   // namespace f4m_1429c6250

// @f4 0x1429c6320
// `dynamic initializer for 'sRandomDoorTeleportFailureMessage''   tesobjectdoor.cpp:109
namespace f4m_1429c6330 {
// src: PC_PDB_2019 0x1429c6330: sRandomDoorTeleportFailureMessage. One definition, two functions: its dynamic initializer 0x1429c6330 and its atexit
// destructor 0x142b65510.
SettingT<GameSettingCollection> sRandomDoorTeleportFailureMessage("sRandomDoorTeleportFailureMessage", "This door leads nowhere.");
}   // namespace f4m_1429c6330

// @f4 0x142b65350
// `dynamic atexit destructor for 'fAutoDoorActivateDistance''
namespace f4m_142b65360 {
// src: PC_PDB_2019 0x1429c5fc0: fAutoDoorActivateDistance. One definition, two functions: its dynamic initializer 0x1429c5fc0 and its atexit
// destructor 0x142b65360.
SettingT<GameSettingCollection> fAutoDoorActivateDistance("fAutoDoorActivateDistance", 350.0f);
}   // namespace f4m_142b65360

// @f4 0x142b65390
// `dynamic atexit destructor for 'fAutoDoorDisplayDistance''
namespace f4m_142b653a0 {
// src: PC_PDB_2019 0x1429c6030: fAutoDoorDisplayDistance. One definition, two functions: its dynamic initializer 0x1429c6030 and its atexit
// destructor 0x142b653a0.
SettingT<GameSettingCollection> fAutoDoorDisplayDistance("fAutoDoorDisplayDistance", 700.0f);
}   // namespace f4m_142b653a0

// @f4 0x142b653d0
// `dynamic atexit destructor for 'fAutoDoorFadeSecs''
namespace f4m_142b653e0 {
// src: PC_PDB_2019 0x1429c60a0: fAutoDoorFadeSecs. One definition, two functions: its dynamic initializer 0x1429c60a0 and its atexit
// destructor 0x142b653e0.
SettingT<INISettingCollection> fAutoDoorFadeSecs("fAutoDoorFadeSecs:General", 0.5f);
}   // namespace f4m_142b653e0

// @f4 0x142b65410
// `dynamic atexit destructor for 'fNormalDoorFadeSecs''
namespace f4m_142b65420 {
// src: PC_PDB_2019 0x1429c6170: fNormalDoorFadeSecs. One definition, two functions: its dynamic initializer 0x1429c6170 and its atexit
// destructor 0x142b65420.
SettingT<INISettingCollection> fNormalDoorFadeSecs("fNormalDoorFadeSecs:General", 0.4f);
}   // namespace f4m_142b65420

// @f4 0x142b65490
// `dynamic atexit destructor for 'fRandomDoorDistance''
namespace f4m_142b654a0 {
// src: PC_PDB_2019 0x1429c6250: fRandomDoorDistance. One definition, two functions: its dynamic initializer 0x1429c6250 and its atexit
// destructor 0x142b654a0.
SettingT<GameSettingCollection> fRandomDoorDistance("fRandomDoorDistance", 150.0f);
}   // namespace f4m_142b654a0

// @f4 0x142b654d0
// `anonymous namespace'::`dynamic atexit destructor for 'sDoorFactory''
namespace f4m_142b654e0 {
// Destroys the global ConcreteFormFactory<TESObjectDOOR, 32>: clears the factory slot of form type 32 (0x20), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b654e0 {
public:
    virtual ~FormFactoryBase_142b654e0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectDOOR;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b654e0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectDOOR (form type 32).
extern ConcreteFormFactory<TESObjectDOOR, 32> sDoorFactory_f;

// Destroys the global factory at shutdown.
void destroy_sDoorFactory()
{
    sDoorFactory_f.ConcreteFormFactory<TESObjectDOOR, 32>::~ConcreteFormFactory();
}
}   // namespace f4m_142b654e0

// @f4 0x142b65500
// `dynamic atexit destructor for 'sRandomDoorTeleportFailureMessage''
namespace f4m_142b65510 {
// src: PC_PDB_2019 0x1429c6330: sRandomDoorTeleportFailureMessage. One definition, two functions: its dynamic initializer 0x1429c6330 and its atexit
// destructor 0x142b65510.
SettingT<GameSettingCollection> sRandomDoorTeleportFailureMessage("sRandomDoorTeleportFailureMessage", "This door leads nowhere.");
}   // namespace f4m_142b65510
