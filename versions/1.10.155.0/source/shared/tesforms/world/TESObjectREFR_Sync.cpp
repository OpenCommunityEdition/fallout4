#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include <stdlib.h>

// @f4 0x1404872a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404872b0 {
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
}   // namespace f4m_1404872b0

// @f4 0x1404872f0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140487300 {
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

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140487300

// @f4 0x140487340
// TESObjectREFRSync::Add   tesobjectrefr_sync.cpp:353
namespace f4m_140487350 {
struct HandleBase_140487350
{
    virtual ~HandleBase_140487350() throw();
    virtual void deleteThis() throw();
    long refs;                  // 0x08
    void release()
    {
        if (!(_InterlockedDecrement(&refs) & 0x3ff))
            deleteThis();
    }
};

class Named_140487350
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void* GetName();    // slot 4 (+0x20)
};

class Target_140487350
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual void Dummy70();
    virtual void Dummy71();
    virtual void Dummy72();
    virtual void Dummy73();
    virtual void Dummy74();
    virtual void Dummy75();
    virtual void Dummy76();
    virtual void Dummy77();
    virtual void Dummy78();
    virtual void Dummy79();
    virtual void Dummy80();
    virtual void Dummy81();
    virtual void Dummy82();
    virtual void Dummy83();
    virtual void Dummy84();
    virtual void Dummy85();
    virtual void Dummy86();
    virtual void Dummy87();
    virtual void Dummy88();
    virtual void Dummy89();
    virtual void Dummy90();
    virtual void Dummy91();
    virtual void Dummy92();
    virtual void Dummy93();
    virtual void Dummy94();
    virtual void Dummy95();
    virtual void Dummy96();
    virtual void Dummy97();
    virtual void Dummy98();
    virtual void Dummy99();
    virtual void Dummy100();
    virtual void Dummy101();
    virtual void Dummy102();
    virtual void Dummy103();
    virtual void Dummy104();
    virtual void Dummy105();
    virtual void Dummy106();
    virtual void Dummy107();
    virtual void Dummy108();
    virtual void Dummy109();
    virtual void Dummy110();
    virtual void Dummy111();
    virtual void Dummy112();
    virtual void Dummy113();
    virtual void Dummy114();
    virtual void Dummy115();
    virtual void Dummy116();
    virtual void Dummy117();
    virtual void Dummy118();
    virtual void Dummy119();
    virtual void Dummy120();
    virtual void Dummy121();
    virtual void Dummy122();
    virtual void Dummy123();
    virtual void Dummy124();
    virtual void Dummy125();
    virtual void Dummy126();
    virtual void Dummy127();
    virtual void Dummy128();
    virtual void Dummy129();
    virtual void Dummy130();
    virtual void Dummy131();
    virtual void Dummy132();
    virtual void Dummy133();
    virtual void Dummy134();
    virtual void Dummy135();
    virtual void Dummy136();
    virtual void Dummy137();
    virtual void Dummy138();
    virtual void Dummy139();
    virtual Named_140487350* GetNamed();
    char pad08[0x18];
    HandleBase_140487350 handle;
};

extern const char NiTransform_IDENTITY[];

void BSPointerHandleManagerInterface_GetSmartPointer(void* handle, Target_140487350** out) throw();

struct Owner_140487350
{
    void TESObjectREFRSync_Add(void* handle, Named_140487350* named);
    void TESObjectREFRSync_Add_2(Target_140487350* target, void* name, const char* text, bool flag);
};

void Owner_140487350::TESObjectREFRSync_Add(void* handle, Named_140487350* named)
{
    void* name = 0;
    Target_140487350* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, &found);
    Target_140487350* target = found;
    Named_140487350* source = named;
    if (!source && target)
        source = target->GetNamed();
    if (source)
        name = source->GetName();
    TESObjectREFRSync_Add_2(target, name, NiTransform_IDENTITY, named == 0);
    if (target)
        target->handle.release();
}
}   // namespace f4m_140487350

// @f4 0x140487400
// TESObjectREFRSync::Add   tesobjectrefr_sync.cpp:316
namespace f4m_140487410 {
class NiAVObject;
class NiTransform;

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}

    unsigned int m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) { this->m_uiHandle = arOther.m_uiHandle; }
};

// Only Get3D is used; the earlier slots are placeholders that keep the vtable offsets.
// MSVC places the later-declared overload first, so Get3D(bool) lands at 0x458 and Get3D() at 0x460.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void UnknownVirtual8(); virtual void UnknownVirtual10(); virtual void UnknownVirtual18();
    virtual void UnknownVirtual20(); virtual void UnknownVirtual28(); virtual void UnknownVirtual30();
    virtual void UnknownVirtual38(); virtual void UnknownVirtual40(); virtual void UnknownVirtual48();
    virtual void UnknownVirtual50(); virtual void UnknownVirtual58(); virtual void UnknownVirtual60();
    virtual void UnknownVirtual68(); virtual void UnknownVirtual70(); virtual void UnknownVirtual78();
    virtual void UnknownVirtual80(); virtual void UnknownVirtual88(); virtual void UnknownVirtual90();
    virtual void UnknownVirtual98(); virtual void UnknownVirtualA0(); virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0(); virtual void UnknownVirtualB8(); virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8(); virtual void UnknownVirtualD0(); virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0(); virtual void UnknownVirtualE8(); virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8(); virtual void UnknownVirtual100(); virtual void UnknownVirtual108();
    virtual void UnknownVirtual110(); virtual void UnknownVirtual118(); virtual void UnknownVirtual120();
    virtual void UnknownVirtual128(); virtual void UnknownVirtual130(); virtual void UnknownVirtual138();
    virtual void UnknownVirtual140(); virtual void UnknownVirtual148(); virtual void UnknownVirtual150();
    virtual void UnknownVirtual158(); virtual void UnknownVirtual160(); virtual void UnknownVirtual168();
    virtual void UnknownVirtual170(); virtual void UnknownVirtual178(); virtual void UnknownVirtual180();
    virtual void UnknownVirtual188(); virtual void UnknownVirtual190(); virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0(); virtual void UnknownVirtual1A8(); virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(); virtual void UnknownVirtual1C0(); virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0(); virtual void UnknownVirtual1D8(); virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(); virtual void UnknownVirtual1F0(); virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200(); virtual void UnknownVirtual208(); virtual void UnknownVirtual210();
    virtual void UnknownVirtual218(); virtual void UnknownVirtual220(); virtual void UnknownVirtual228();
    virtual void UnknownVirtual230(); virtual void UnknownVirtual238(); virtual void UnknownVirtual240();
    virtual void UnknownVirtual248(); virtual void UnknownVirtual250(); virtual void UnknownVirtual258();
    virtual void UnknownVirtual260(); virtual void UnknownVirtual268(); virtual void UnknownVirtual270();
    virtual void UnknownVirtual278(); virtual void UnknownVirtual280(); virtual void UnknownVirtual288();
    virtual void UnknownVirtual290(); virtual void UnknownVirtual298(); virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8(); virtual void UnknownVirtual2B0(); virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0(); virtual void UnknownVirtual2C8(); virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8(); virtual void UnknownVirtual2E0(); virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0(); virtual void UnknownVirtual2F8(); virtual void UnknownVirtual300();
    virtual void UnknownVirtual308(); virtual void UnknownVirtual310(); virtual void UnknownVirtual318();
    virtual void UnknownVirtual320(); virtual void UnknownVirtual328(); virtual void UnknownVirtual330();
    virtual void UnknownVirtual338(); virtual void UnknownVirtual340(); virtual void UnknownVirtual348();
    virtual void UnknownVirtual350(); virtual void UnknownVirtual358(); virtual void UnknownVirtual360();
    virtual void UnknownVirtual368(); virtual void UnknownVirtual370(); virtual void UnknownVirtual378();
    virtual void UnknownVirtual380(); virtual void UnknownVirtual388(); virtual void UnknownVirtual390();
    virtual void UnknownVirtual398(); virtual void UnknownVirtual3A0(); virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0(); virtual void UnknownVirtual3B8(); virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8(); virtual void UnknownVirtual3D0(); virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0(); virtual void UnknownVirtual3E8(); virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8(); virtual void UnknownVirtual400(); virtual void UnknownVirtual408();
    virtual void UnknownVirtual410(); virtual void UnknownVirtual418(); virtual void UnknownVirtual420();
    virtual void UnknownVirtual428(); virtual void UnknownVirtual430(); virtual void UnknownVirtual438();
    virtual void UnknownVirtual440(); virtual void UnknownVirtual448(); virtual void UnknownVirtual450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // parameter name is a guess

    BSPointerHandle<TESObjectREFR> GetHandle();
};

namespace TESObjectREFRSync {

class REFRSyncController {
public:
    // The last flag is passed on to the controller constructor; its meaning is unknown.
    static REFRSyncController* Add(BSPointerHandle<TESObjectREFR> aTarget, NiAVObject* apTarget3D,
                                   BSPointerHandle<TESObjectREFR> aSource, NiAVObject* apSourceObject,
                                   const NiTransform& arOffsetC, bool abSyncWithRigidBody, bool abUnknown);
};

bool Add(TESObjectREFR* apTarget, TESObjectREFR* apSource, NiAVObject* apSourceObject, const NiTransform& arOffsetC, bool abSyncWithRigidBody);

// src: PC_PDB_2019 0x140487410
// Syncs the target's 3D to the source object; when the target has a separate first-person 3D, that is synced too.
bool Add(TESObjectREFR* apTarget, TESObjectREFR* apSource, NiAVObject* apSourceObject, const NiTransform& arOffsetC, bool abSyncWithRigidBody)
{
    if (!apSource || !apTarget)
        return false;

    NiAVObject* pTarget3D = apTarget->Get3D(false);
    if (pTarget3D) {
        bool bAdded = REFRSyncController::Add(apTarget->GetHandle(), pTarget3D, apSource->GetHandle(), apSourceObject,
                                              arOffsetC, abSyncWithRigidBody, true) != 0;

        NiAVObject* pFirstPerson3D = apTarget->Get3D(true);
        if (pFirstPerson3D && pFirstPerson3D != pTarget3D) {
            if (bAdded && REFRSyncController::Add(apTarget->GetHandle(), pFirstPerson3D, apSource->GetHandle(),
                                                  apSourceObject, arOffsetC, abSyncWithRigidBody, false))
                return true;
            return false;
        }

        return bAdded;
    }

    return false;
}

}  // namespace TESObjectREFRSync
}   // namespace f4m_140487410

// @f4 0x140487560
// TESObjectREFRSync::Remove   tesobjectrefr_sync.cpp:367
namespace f4m_140487570 {
class NiRTTI;
class NiTimeController;

class NiAVObject
{
public:
    NiTimeController* NiObjectNET_GetController(const NiRTTI* type);  // first controller of the given type
    void NiObjectNET_RemoveController(NiTimeController* controller);    // detaches a controller
};

extern NiRTTI TESObjectREFRSync_REFRSyncController_ms_RTTI;

static inline void RemoveController(NiAVObject* root)
{
    if (root)
    {
        NiTimeController* controller = root->NiObjectNET_GetController(&TESObjectREFRSync_REFRSyncController_ms_RTTI);
        if (controller)
            root->NiObjectNET_RemoveController(controller);
    }
}

class TESObjectREFR
{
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
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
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
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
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
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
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
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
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
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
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
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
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
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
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
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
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
    virtual void Unk08A();
    virtual NiAVObject* Get3D(bool firstPerson);

    void TESObjectREFRSync_Remove();
};

// Removes the controller of that type from both the third- and first-person 3D of the reference.
void TESObjectREFR::TESObjectREFRSync_Remove()
{
    RemoveController(Get3D(false));
    RemoveController(Get3D(true));
}
}   // namespace f4m_140487570

// @f4 0x1404875f0
// TESObjectREFRSync::ClearSyncControllerFrom3D   tesobjectrefr_sync.cpp:380
namespace f4m_140487600 {
void ClearSyncControllerFrom3DFunctor_f();
void BSVisit_TraverseScenegraphAVObjects(void*, void (*)());

void TESObjectREFRSync_ClearSyncControllerFrom3D(void* apArg1)
{
    BSVisit_TraverseScenegraphAVObjects(apArg1, ClearSyncControllerFrom3DFunctor_f);
}
}   // namespace f4m_140487600

// @f4 0x140487610
// `anonymous namespace'::ClearSyncControllerFrom3DFunctor   tesobjectrefr_sync.cpp:392
namespace f4m_140487620 {
extern char TESObjectREFRSync_REFRSyncController_ms_RTTI;
extern void* NiObjectNET_GetController(void*, void*);
extern void NiObjectNET_RemoveController(void*, void*);
int ClearSyncControllerFrom3DFunctor_f(void* p1)
{
    bool ok = false;
    if (p1 != 0) {
        void* r = NiObjectNET_GetController(p1, &TESObjectREFRSync_REFRSyncController_ms_RTTI);
        if (r != 0) {
            ok = true;
            NiObjectNET_RemoveController(p1, r);
        }
    }
    return ok != false;
}
}   // namespace f4m_140487620

// @f4 0x140487750
// TESObjectREFRSync::REFRSyncController::CopyMembers   tesobjectrefr_sync.cpp:194
namespace f4m_140487760 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void NiTimeController_CopyMembers(void* a, void* b, void* c) throw();

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_140487760
{
    explicit ScopedMemoryContext_140487760(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140487760() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void TESObjectREFRSync_REFRSyncController_CopyMembers(void* a, void* b, void* c)
{
    ScopedMemoryContext_140487760 context(0x74);
    NiTimeController_CopyMembers(a, b, c);
}
}   // namespace f4m_140487760

// @f4 0x140487c30
// TESObjectREFRSync::REFRSyncController::Add   tesobjectrefr_sync.cpp:244
namespace f4m_140487c40 {
class TESObjectREFR;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle(const BSUntypedPointerHandle &rhs) throw()
      : iBits(rhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
};
class bhkNPCollisionObject {
public:
  hknpBodyId GetBodyId() const throw();
  bool IsTrigger() const throw();
};
class NiRTTI;
class NiTimeController;
class NiObjectNET {
public:
  NiTimeController *GetController(const NiRTTI *pkRTTI) const throw();
  void RemoveController(NiTimeController *pkControl) throw();
};
class NiAVObject : public NiObjectNET {};
class NiTimeController : public NiRefObject {
public:
  unsigned short m_uFlags;
  float m_fFrequency, m_fPhase, m_fLoKeyTime, m_fHiKeyTime;
  float m_fStartTime, m_fLastTime, m_fWeightedLastTime, m_fScaledTime;
  NiObjectNET *m_pkTarget;
  NiTimeController *m_spNext;
};
class NiTransform {
public:
  float m_Rotate[3][4];
  NiPoint3 m_Translate;
  float m_fScale;
};
inline void *AllocateDefaultAlignedBytes(size_t size) throw() {
  return MemoryManager::Instance().Allocate(size, 0, false);
}
extern NiRTTI TESObjectREFRSync_REFRSyncController_ms_RTTI;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned context) throw() : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContext() throw() { etMemContextS = previous; }
};
namespace bhkUtilFunctions {
bhkNPCollisionObject *FindFirstCollisionObject(NiAVObject *) throw();
}
namespace TESObjectREFRSync {
class __declspec(align(16)) REFRSyncController : public NiTimeController {
public:
  REFRSyncController(RefHandle ahSource, NiAVObject *apSourceObject,
                     bhkNPCollisionObject *apSource, RefHandle ahTarget,
                     NiAVObject *apTarget, const NiTransform &arTrans,
                     bool abSyncTranslation) throw();
  static bool Remove(NiAVObject *apTarget) throw() {
    if (apTarget) {
      NiTimeController *controller = apTarget->GetController(&TESObjectREFRSync_REFRSyncController_ms_RTTI);
      if (controller) {
        apTarget->RemoveController(controller);
        return true;
      }
    }
    return false;
  }
  static REFRSyncController *Add(RefHandle ahTarget, NiAVObject *apTarget,
                                 RefHandle ahSource, NiAVObject *apSource,
                                 const NiTransform &arOffsetC,
                                 bool abSyncRigidBody, bool abSyncTranslation);
  RefHandle hTarget, hSource;
  NiAVObject *spSourceObject;
  bhkNPCollisionObject *spSource;
  NiTransform ExtraTrans;
  bool bSyncTranslation;
};
} // namespace TESObjectREFRSync
// src: PC_PDB_2019 0x140487c40
TESObjectREFRSync::REFRSyncController *
TESObjectREFRSync::REFRSyncController::Add(
    RefHandle ahTarget, NiAVObject *apTarget, RefHandle ahSource,
    NiAVObject *apSource, const NiTransform &arOffsetC, bool abSyncRigidBody,
    bool abSyncTranslation) {
  REFRSyncController *result = 0;
  if (apSource) {
    if (abSyncRigidBody) {
      bhkNPCollisionObject *collision =
          bhkUtilFunctions::FindFirstCollisionObject(apSource);
      if (collision &&
          collision->GetBodyId().m_value != hknpBodyId::InvalidValue &&
          !collision->IsTrigger()) {
        MemoryContext scope(116);
        Remove(apTarget);
        result = new (AllocateDefaultAlignedBytes(sizeof(REFRSyncController)))
            REFRSyncController(ahSource, apSource, collision, ahTarget,
                               apTarget, arOffsetC, abSyncTranslation);
      }
    } else {
      MemoryContext scope(116);
      Remove(apTarget);
      result = new (AllocateDefaultAlignedBytes(sizeof(REFRSyncController)))
          REFRSyncController(ahSource, apSource, 0, ahTarget, apTarget,
                             arOffsetC, abSyncTranslation);
    }
  }
  return result;
}
}   // namespace f4m_140487c40

// @f4 0x140487e70
// TESObjectREFRSync::REFRSyncController::Remove   tesobjectrefr_sync.cpp:292
namespace f4m_140487e80 {
extern unsigned char TESObjectREFRSync_REFRSyncController_ms_RTTI[];

void NiObjectNET_RemoveController(void*, void*);
void* NiObjectNET_GetController(void*, void*);

bool TESObjectREFRSync_REFRSyncController_Remove(void* object)
{
    if (object != 0) {
        void* result = NiObjectNET_GetController(object, TESObjectREFRSync_REFRSyncController_ms_RTTI);
        if (result != 0) {
            NiObjectNET_RemoveController(object, result);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140487e80

// @f4 0x140487ec0
// <lambda_0c641690a8c9a9391f96c8215004d4b9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140487ed0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_0c641690_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140487ed0

// @f4 0x140487f40
// <lambda_a163fb4f08fbf7b1672c7df624ef7c02>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140487f50 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a163fb4f_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140487f50

// @f4 0x140487fd0
// <lambda_73c503c43765be8b5bcf080d9a473bbf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140487fe0 {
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

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_73c503c4_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140487fe0

// @f4 0x140488020
// <lambda_73c503c43765be8b5bcf080d9a473bbf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140488030 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_73c503c4(ManagedObject* const& object)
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
}   // namespace f4m_140488030

// @f4 0x1404880a0
// <lambda_ffa5d329fcb01d02570f2d7b75cc9397>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404880b0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_ffa5d329_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404880b0

// @f4 0x1404880c0
// <lambda_ffa5d329fcb01d02570f2d7b75cc9397>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404880d0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_ffa5d329(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404880d0

// @f4 0x1404880f0
// BSVisit::TraverseScenegraphAVObjects<enum BSVisit::BSVisitControl __cdecl(NiAVObject *)>   bsnodevisitation.h:431
namespace f4m_140488100 {
// src: PC_PDB_2019 class layout and scene graph type names
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
struct NiRTTI;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiAVObject* IsAVObject();
    virtual NiNode* IsNode();
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtra;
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
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

// src: RTTI for the child array type, Gamebryo array layout
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usEffectiveSize;
    uint16_t m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

namespace BSVisit
{
    // src: PC_PDB_2019 enum name, reasoned enumerator names
    enum BSVisitControl
    {
        Continue,
        Stop,
        SkipChildren
    };

    template <class Visitor>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apAVObject, Visitor& visitor);

    // src: PC_PDB_2019 0x140488100
    template <>
    BSVisitControl TraverseScenegraphAVObjects<BSVisitControl(NiAVObject*)>(
        NiAVObject* apAVObject, BSVisitControl (&visitor)(NiAVObject*))
    {
        BSVisitControl result = Continue;
        unsigned int index = 0;
        if (apAVObject) {
            result = visitor(apAVObject);
            if (result == SkipChildren) {
                result = Continue;
            } else if (NiNode* node = apAVObject->IsNode()) {
                const unsigned int childCount = node->m_kChildren.m_usSize;
                for (; index < childCount; ++index) {
                    if (result == Stop)
                        break;

                    NiAVObject* child = node->m_kChildren.m_pBase[index].m_pObject;
                    result = TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
        return result;
    }
}
}   // namespace f4m_140488100

// @f4 0x1404881b0
// TESObjectREFRSync::REFRSyncController::REFRSyncController   tesobjectrefr_sync.cpp:105
namespace f4m_1404881c0 {
struct NiMatrix3
{
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
};

struct NiTransform
{
    NiPoint3 m_Translate;
    NiMatrix3 m_Rotate;
    float m_fScale;
};

struct REFRSyncController
{
    void* vftable;
    uint64_t base0;
    uint64_t base1;
    uint64_t base2;
    uint64_t base3;
    uint64_t base4;
    uint64_t base5;
    uint64_t base6;
    uint64_t base7;
    uint32_t hTarget;
    uint32_t hSource;
    void* spSourceObject;
    void* spSource;
    NiTransform ExtraTrans;
    bool bSyncTranslation;
};

extern "C" unsigned char DAT_142c89da8[];
extern "C" void NiTimeController_ctor(void*);

void* TESObjectREFRSync_REFRSyncController_ctor(REFRSyncController* obj)
{
    NiTimeController_ctor(obj);
    obj->vftable = DAT_142c89da8;
    obj->hTarget = 0;
    obj->hSource = 0;
    (&obj->spSourceObject)[0] = 0;
    obj->spSource = 0;
    obj->ExtraTrans.m_fScale = 1.0f;
    return obj;
}
}   // namespace f4m_1404881c0

// @f4 0x1404881f0
// TESObjectREFRSync::REFRSyncController::REFRSyncController   tesobjectrefr_sync.cpp:78
namespace f4m_140488200 {
// addr: 0x140488200
// src: PC_PDB_2019 0x140488200
// src: public symbol name, reasoned constructor sequence
// TESObjectREFRSync::REFRSyncController::REFRSyncController: keeps the source and target handles,
// the counted source objects and the offset transform, then attaches to the target object.

struct NiObjectNET_140488200;
struct NiTimeControllerBase_140488200;

// NiTimeController::NiTimeController
extern void NiTimeController_ctor(NiTimeControllerBase_140488200* self) throw();
// NiTimeController::SetTarget
extern void NiTimeController_SetTarget(NiTimeControllerBase_140488200* self, NiObjectNET_140488200* apTarget) throw();
// TESObjectREFRSync::REFRSyncController vftable
extern void* DAT_142c89da8[];

// The NiTimeController part, built by its own constructor and then given the controller's table.
struct NiTimeControllerBase_140488200
{
    NiTimeControllerBase_140488200()
    {
        NiTimeController_ctor(this);
        vtable = DAT_142c89da8;
    }

    void* vtable;
    uint8_t unk08[0x48 - 0x08];
};

struct Handle_140488200
{
    Handle_140488200(const Handle_140488200& rhs) : iHandle(rhs.iHandle) {}

    uint32_t iHandle;
};

struct NiRefObject_140488200
{
    void* vtable;
    long m_uiRefCount;
};

struct NiPointer_140488200
{
    NiPointer_140488200(NiRefObject_140488200* p) : m_pObject(p)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }

    NiRefObject_140488200* m_pObject;
};

// Rotation rows, then translation with the scale in the last lane.
struct NiTransform_140488200
{
    NiTransform_140488200(const NiTransform_140488200& o)
    {
        _mm_store_ps((float*)&m_Rotate[0], _mm_load_ps((const float*)&o.m_Rotate[0]));
        _mm_store_ps((float*)&m_Rotate[1], _mm_load_ps((const float*)&o.m_Rotate[1]));
        _mm_store_ps((float*)&m_Rotate[2], _mm_load_ps((const float*)&o.m_Rotate[2]));
        m_Translate.m128_f32[3] = 1.0f;
        _mm_store_ps((float*)&m_Translate, _mm_load_ps((const float*)&o.m_Translate));
    }

    __m128 m_Rotate[3];
    __m128 m_Translate;
};

struct REFRSyncController_140488200
{
    REFRSyncController_140488200(Handle_140488200 ahSource, NiRefObject_140488200* apSourceObject,
                                 NiRefObject_140488200* apSource, Handle_140488200 ahTarget,
                                 NiObjectNET_140488200* apTarget, const NiTransform_140488200& arTrans,
                                 bool abSyncTranslation);

    NiTimeControllerBase_140488200 kController;
    Handle_140488200 hTarget;
    Handle_140488200 hSource;
    NiPointer_140488200 spSourceObject;
    NiPointer_140488200 spSource;
    NiTransform_140488200 ExtraTrans;
    bool bSyncTranslation;
};

REFRSyncController_140488200::REFRSyncController_140488200(Handle_140488200 ahSource,
                                                           NiRefObject_140488200* apSourceObject,
                                                           NiRefObject_140488200* apSource,
                                                           Handle_140488200 ahTarget,
                                                           NiObjectNET_140488200* apTarget,
                                                           const NiTransform_140488200& arTrans,
                                                           bool abSyncTranslation)
    : hTarget(ahTarget), hSource(ahSource), spSourceObject(apSourceObject), spSource(apSource),
      ExtraTrans(arTrans)
{
    bSyncTranslation = abSyncTranslation;
    NiTimeController_SetTarget(&kController, apTarget);
}
}   // namespace f4m_140488200

// @f4 0x1404882b0
// TESObjectREFRSync::REFRSyncController::~REFRSyncController   tesobjectrefr_sync.cpp:82
namespace f4m_1404882c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    Object3* m50; // +0x50
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142c89da8[];
void NiTimeController_dtor(void*);

void TESObjectREFRSync_REFRSyncController_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c89da8;
    if (apArg1->m58 != 0)
    {
        Object2* value = apArg1->m58;
        long count0 = _InterlockedDecrement((long*)&apArg1->m58->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m50 != 0)
    {
        Object3* value3 = apArg1->m50;
        if (_InterlockedDecrement((long*)&apArg1->m50->m8) == 0)
        {
            value3->vf1();
        }
    }
    NiTimeController_dtor(apArg1);
}
}   // namespace f4m_1404882c0

// @f4 0x140488310
// TESObjectREFRSync::REFRSyncController::`scalar deleting destructor'
namespace f4m_140488320 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    Object3* m50; // +0x50
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c89da8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiTimeController_dtor(void*);

void* TESObjectREFRSync_REFRSyncController_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c89da8;
    if (apArg1->m58 != 0)
    {
        Object2* value = apArg1->m58;
        long count0 = _InterlockedDecrement((long*)&apArg1->m58->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m50 != 0)
    {
        Object3* value3 = apArg1->m50;
        if (_InterlockedDecrement((long*)&apArg1->m50->m8) == 0)
        {
            value3->vf1();
        }
    }
    NiTimeController_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140488320

// @f4 0x1404883c0
// TESObjectREFRSync::REFRSyncController::GetRTTI   tesobjectrefr_sync.cpp:63
namespace f4m_1404883d0 {
// src: reasoned name

extern unsigned char TESObjectREFRSync_REFRSyncController_ms_RTTI[];

void* TESObjectREFRSync_REFRSyncController_GetRTTI()
{
    return TESObjectREFRSync_REFRSyncController_ms_RTTI;
}
}   // namespace f4m_1404883d0

// @f4 0x1404883d0
// TESObjectREFRSync::REFRSyncController::TargetIsRequiredType   tesobjectrefr_sync.cpp:88
namespace f4m_1404883e0 {
class NiTimeController;

// src: RTTI slot 0x31. The REFRSyncController override accepts every target type.
extern "C" bool TESObjectREFRSync_REFRSyncController_TargetIsRequiredType(const NiTimeController*)
{
    return true;
}
}   // namespace f4m_1404883e0

// @f4 0x1429ce660
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429ce670 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429ce670

// @f4 0x1429ce690
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429ce6a0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429ce6a0

// @f4 0x1429ce6a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429ce6b0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429ce6b0

// @f4 0x1429ce6b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429ce6c0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429ce6c0

// @f4 0x1429ce6c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429ce6d0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429ce6d0

// @f4 0x1429ce6d0
// `dynamic initializer for 'TESObjectREFRSync::REFRSyncController::ms_RTTI''   tesobjectrefr_sync.cpp:108
namespace f4m_1429ce6e0 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t TESObjectREFRSync_REFRSyncController_ms_RTTI;
extern uint8_t NiTimeController_ms_RTTI;
}

// src: string REFRSyncController; registers this Gamebryo type.
void RegisterType_REFRSyncController()
{
    NiRTTI_ctor(&TESObjectREFRSync_REFRSyncController_ms_RTTI, "REFRSyncController", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_1429ce6e0

// @f4 0x1429ce6f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429ce700 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429ce700

// @f4 0x1429ce710
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429ce720 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429ce720

// @f4 0x1429ce730
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429ce740 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429ce740

// @f4 0x1429ce740
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429ce750 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429ce750

// @f4 0x1429ce760
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429ce770 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429ce770

// @f4 0x1429ce780
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429ce790 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429ce790

// @f4 0x1429ce7a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429ce7b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429ce7b0

// @f4 0x1429ce7c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429ce7d0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1459d9684;
extern "C" float DAT_1459d9688;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1459d9684 = v;
    DAT_1459d9688 = v;
}
}   // namespace f4m_1429ce7d0

// @f4 0x1429ce7f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429ce800 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1459d9674;
extern "C" float DAT_1459d9678;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1459d9674 = v;
    DAT_1459d9678 = v;
}
}   // namespace f4m_1429ce800

// @f4 0x142b6ab50
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6ab60 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b6ab60() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b6ab60

// @f4 0x142b6abb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6abc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b6abc0

// @f4 0x142b6abc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6abd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b6abd0

// @f4 0x142b6abd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6abe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b6abe0
