#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "Actor.h"
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"
#include <atomic>

// @f4 0x140c85110
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c85120 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c85120

// @f4 0x140c85160
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c85170 {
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
}   // namespace f4m_140c85170

// @f4 0x140c851b0
// SummonCreatureEffect::SummonCreatureEffect   summoncreatureeffect.cpp:399
namespace f4m_140c851c0 {
void ActiveEffect_ctor(char*);
extern char DAT_142d32b38[];
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* SummonCreatureEffect_ctor(char* arg0)
{
    ActiveEffect_ctor(arg0);
    *reinterpret_cast<char**>(arg0) = DAT_142d32b38;
    *reinterpret_cast<uint32_t*>((arg0 + 0xB0)) = 0;
    *reinterpret_cast<char**>((arg0 + 0xB8)) = 0;
    *reinterpret_cast<uint16_t*>((arg0 + 0xC0)) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint8_t*>((arg0 + 0xC2)) = static_cast<uint8_t>(0);
    float value2 = NiPoint3_ZERO;
    *reinterpret_cast<float*>((arg0 + 0x98)) = value2;
    float value3 = DAT_145c08da4;
    *reinterpret_cast<float*>((arg0 + 0x9C)) = value3;
    float value4 = DAT_145c08da8;
    *reinterpret_cast<float*>((arg0 + 0xA0)) = value4;
    float value5 = NiPoint3_ZERO;
    *reinterpret_cast<float*>((arg0 + 0xA4)) = value5;
    float value6 = DAT_145c08da4;
    *reinterpret_cast<float*>((arg0 + 0xA8)) = value6;
    float value7 = DAT_145c08da8;
    *reinterpret_cast<float*>((arg0 + 0xAC)) = value7;
    return arg0;
}
}   // namespace f4m_140c851c0

// @f4 0x140c85260
// SummonCreatureEffect::~SummonCreatureEffect   summoncreatureeffect.cpp:406
namespace f4m_140c85270 {
extern const unsigned char DAT_142d32b38[];

// SummonPlacementEffect: reference-counted effect object held by NiPointer.
struct SummonPlacementEffect
{
    virtual void Unk00();      // vtable slot 0
    virtual void DeleteThis(); // vtable slot 1
    volatile long m_uiRefCount; // +0x08
};

// ActiveEffect: reference-counted magic effect base class.
// src: PDB 1.10.155
struct ActiveEffect
{
    void *__vftable;                       // +0x00
    char m_pad08[0xB0];                    // +0x08
    SummonPlacementEffect *spSummonVisual; // +0xB8 (NiPointer object pointer)
};

void ActiveEffect_ClearTarget(ActiveEffect *self); // ActiveEffect::ClearTarget
void ActiveEffect_dtor(ActiveEffect *self); // ActiveEffect::~ActiveEffect

// src: PDB 1.10.155
void SummonCreatureEffect_dtor(ActiveEffect *self) // SummonCreatureEffect::~SummonCreatureEffect
{
    self->__vftable = (void *)DAT_142d32b38;
    ActiveEffect_ClearTarget(self);
    SummonPlacementEffect *pObject = self->spSummonVisual;
    if (pObject != nullptr &&
        _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
        pObject->DeleteThis();
    ActiveEffect_dtor(self);
}
}   // namespace f4m_140c85270

// @f4 0x140c852b0
// SummonCreatureEffect::ClearTargetImpl   summoncreatureeffect.cpp:412
namespace f4m_140c852c0 {
void ActiveEffect_ClearTargetImpl(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void SummonCreatureEffect_ClearTargetImpl(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xB8));
    if (value1 != 0) {
        *reinterpret_cast<char**>((value1 + 0x30)) = 0;
    }
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x58));
    if (value2 != 0) {
        char* value3 = *reinterpret_cast<char**>(value2);
        (*reinterpret_cast<void (***)(char*, char*)>(value2))[5](value2, arg0);
    }
    ActiveEffect_ClearTargetImpl(arg0);
}
}   // namespace f4m_140c852c0

// @f4 0x140c85300
// SummonCreatureEffect::Instantiate   summoncreatureeffect.cpp:430
namespace f4m_140c85310 {
// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The thread's current allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's allocation context for a scope.  src: reasoned name
struct AllocationContextScope {
    uint32_t saved;

    AllocationContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~AllocationContextScope() { etMemContextS = saved; }
};

// src: reasoned name
struct Owner;
// src: reasoned name
struct Source;
// src: reasoned name
struct Settings;
// The created object (0xc8 bytes).  src: reasoned name
struct Created;

Created* SummonCreatureEffect_ctor(void* memory, Owner* owner, Source* source, Settings* settings) throw();

// Creates the object in allocation context 0x5c.
Created* SummonCreatureEffect_Instantiate(Owner* owner, Source* source, Settings* settings)
{
    AllocationContextScope scope(0x5c);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xc8, 0, false);
    return memory ? SummonCreatureEffect_ctor(memory, owner, source, settings) : 0;
}
}   // namespace f4m_140c85310

// @f4 0x140c85710
// SummonCreatureEffect::Finish   summoncreatureeffect.cpp:505
namespace f4m_140c85720 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
};
struct vc1 {
    virtual void s0();
    virtual void* s1();
};

extern unsigned char DAT_1458d0888[];
extern unsigned char TaskQueueInterface_pInstance[];
__int64 BSPointerHandleManagerInterface_GetSmartPointer(__int64, __int64);
__int64 BGSDynamicPersistenceManager_DemoteReference(__int64, __int64, __int64, int);
__int64 MagicTarget_GetTargetAsActor(__int64);
void TaskQueueInterface_QueueSet3DNull(__int64, __int64);
void Actor_Kill(__int64, int, float, unsigned char, unsigned char);
int Actor_GetProcessLevel(__int64);
void Actor_CleanupCommandedActor(__int64, __int64);
void AIProcess_FadeAndDelete(__int64, __int64);

void SummonCreatureEffect_Finish(__int64 a0)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1010;
    __int64 v1019;
    unsigned int v1020;
    __int64 v1036;
    unsigned int v1037;
    unsigned int v1038;
    __int64 v1039;
    unsigned int v1044;
    __int64 v1053;
    unsigned int v1054;
    __int64 v1055;
    unsigned char v1060;
    float v1069;
    unsigned char v1070;
    unsigned int v1071;
    __int64 v1072;
    __int64 v1086;
    __int64 v1087;
    __int64 v1101;
    __int64 v1102;
    __int64 v1116;
    __int64 v1117;
    __int64 v1131;
    unsigned char v1132;
    __int64 v1133;
    __int64 v1147;
    __int64 v1148;
    __int64 v1162;
    unsigned int v1163;
    __int64 v1164;
    __int64 v1165;
    __int64 v1178;
    __int64 v1194;
    unsigned char t7;
    __int64 t37;
    unsigned int t39;
    int count;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 88));
    if (v1005 != (__int64)0) {
        v1010 = (__int64)MagicTarget_GetTargetAsActor((__int64)(v1005));
        v1019 = (__int64)(v1010);
    } else {
        v1019 = (unsigned int)((unsigned int)0);
    }
    v1020 = (unsigned int)(*(int*)((char*)(v1004) + 176));
    {
        int v_lh0;
        __int64 v_lh1;
        __int64 v1021;
        __int64 v1022;
        v1021 = (__int64)((__int64)&v_lh1);
        v1022 = (__int64)((__int64)&v_lh0);
        v_lh0 = (int)(v1020);
        v_lh1 = (__int64)((__int64)0);
        BSPointerHandleManagerInterface_GetSmartPointer((__int64)(v1022), (__int64)(v1021));
        v1036 = (__int64)(v_lh1);
    }
    if (v1036 != (__int64)0) {
        if (v1019 != (__int64)0) {
            v1037 = (unsigned int)(*(int*)((char*)(v1036) + 16));
            v1038 = (unsigned int)(v1037 >> (unsigned char)5);
            t7 = (unsigned char)((unsigned char)(v1038) & (unsigned char)1);
            if (t7 == (unsigned char)0) {
                if ((__int64)*(__int64*)((char*)(v1036) + 768) != (__int64)0) {
                    v1039 = (__int64)(v1036);
                    v1044 = (int)Actor_GetProcessLevel((__int64)(v1039));
                    if (v1044 == (unsigned int)0) {
                        v1053 = (__int64)(*(__int64*)((char*)(v1036)));
                        v1054 = (unsigned int)((unsigned int)0);
                        v1055 = (__int64)(v1036);
                        v1060 = (unsigned char)((unsigned char (*)(__int64, int))(*(__int64*)((char*)(v1053) + 1536)))((__int64)(v1055), (int)((int)(v1054)));
                        if (v1060 == (unsigned char)0) {
                            v1069 = (float)((float)0);
                            v1070 = (unsigned char)((unsigned char)1);
                            v1071 = (unsigned int)((unsigned int)0);
                            v1072 = (__int64)(v1036);
                            Actor_Kill((__int64)(v1072), (int)((int)(v1071)), (float)(v1069), (unsigned char)(v1070), (unsigned char)(v1060));
                        }
                        v1086 = (__int64)(*(__int64*)((char*)(v1036) + 768));
                        v1087 = (__int64)(v1036);
                        AIProcess_FadeAndDelete((__int64)(v1086), (__int64)(v1087));
                        v1101 = (__int64)(v1004);
                        v1102 = (__int64)(v1036);
                        Actor_CleanupCommandedActor((__int64)(v1102), (__int64)(v1101));
                        goto L140c8580f;
                    }
                }
                v1116 = (__int64)(v1004);
                v1117 = (__int64)(v1036);
                Actor_CleanupCommandedActor((__int64)(v1117), (__int64)(v1116));
                v1131 = (__int64)(*(__int64*)((char*)(v1036)));
                v1132 = (unsigned char)((unsigned char)1);
                v1133 = (__int64)(v1036);
                ((void (*)(__int64, unsigned char))(*(__int64*)((char*)(v1131) + 320)))((__int64)(v1133), (unsigned char)(v1132));
                v1147 = (__int64)((__int64)(*(__int64*)TaskQueueInterface_pInstance));
                v1148 = (__int64)(v1036);
                TaskQueueInterface_QueueSet3DNull((__int64)(v1147), (__int64)(v1148));
            }
            L140c8580f:;
            v1162 = (__int64)((__int64)(*(__int64*)DAT_1458d0888));
            v1163 = (unsigned int)((unsigned int)0);
            v1164 = (__int64)(v1019);
            v1165 = (__int64)(v1036);
            BGSDynamicPersistenceManager_DemoteReference((__int64)(v1162), (__int64)(v1165), (__int64)(v1164), (int)((int)(v1163)));
        }
    }
    v1178 = (__int64)(*(__int64*)((char*)(v1004) + 184));
    if (v1178 != (__int64)0) {
        ((vc0*)(v1178))->s42();
    }
    if (v1036 != (__int64)0) {
        v1194 = (__int64)(v1036 + (__int64)32);
        t37 = (__int64)((__int64)&*(int*)((char*)(v1194) + 8));
        count = _InterlockedDecrement((long*)(t37));
        t39 = (unsigned int)((unsigned int)(count) & (unsigned int)1023);
        if (t39 == (unsigned int)0) {
            ((void (*)(__int64))(*(void***)v1194)[1])(v1194);
        }
    }
}
}   // namespace f4m_140c85720

// @f4 0x140c85870
// SummonCreatureEffect::Update   summoncreatureeffect.cpp:556
namespace f4m_140c85880 {
class HandleManager;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  T* operator->() const { return ptr; }
  operator T*() const { return ptr; }
  NiPointer() throw() : ptr(0) {}

  void Release() throw() {
    T* old = ptr;
    ptr = 0;
    if (old) old->Release();
  }
  void Set(T *value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class Actor;
class ActiveEffect;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
class NiNode;
class TESObjectCELL { public: NiNode* Get3D() const throw(); };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
    char eventSources[0xb8 - 0x30];
public:
    TESObjectCELL* pParentCell;
    char referenceData[0x10a - 0xc0];
    unsigned char eModelState;
    bool IsDead(bool notEssential) throw() {
        struct Methods { void* earlierSlots[192]; bool (*IsDead)(TESObjectREFR*, bool) throw(); };
        return (*reinterpret_cast<Methods**>(this))->IsDead(this, notEssential);
    }
};
class AIProcess { public: void SetCommandingActor(ActorHandle, Actor*, ActiveEffect*) throw(); };
class Actor : public TESObjectREFR {
    char actorData[0x300 - sizeof(TESObjectREFR)];
public:
    AIProcess* pCurrentProcess;
    void UpdateCommandedActor(Actor*, ActiveEffect*) throw();
    bool IsBeingRidden() const throw();
    ActorHandle GetCommandingActor() const throw();
    ActorHandle GetActorHandle() throw();
    void StartBeingSummoned() throw();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // @f4-second-body 0x140023870
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;

class NiNode {
    char sceneGraphData[0x120];
public:
    struct ChildArray {
        void* vtable;
        NiNode** data;
        unsigned short capacity, size;
        NiNode* GetAt(unsigned short index) const { return index < size ? data[index] : 0; }
    } m_kChildren;
};
class SummonPlacementEffect : public NiRefObject {
    char referenceEffect[0x80 - sizeof(NiRefObject)];
public:
    class NiAVObject* spArtObject3D;
    void* LoadedDataSubBuffer;
    class BGSArtObjectCloneTask* spCloneTask;
    bool bAnimationComplete;
    void Release() throw() { DecRefCount(); }
};
extern void AttachPlacementVisual_f(SummonPlacementEffect*, NiNode*) throw();
extern float DAT_14372deb0;
class MagicTarget { public: Actor* GetTargetAsActor() throw(); };
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    char effectControllerAndSource[0x58 - 8];
    MagicTarget* pTarget;
    class TESBoundObject* pSource;
    void* pHitEffects;
    class MagicItem* pDisplacementSpell;
    float fElapsedSeconds, fDuration, fMagnitude;
    unsigned uiFlags, eConditionStatus;
    unsigned short usUniqueID;
    int eCastingSource;
    void Dispel(bool) throw();
    bool IsExpired() const throw();
};
class SummonCreatureEffect : public ActiveEffect {
    NiPoint3 AppearLocation, AppearRotation;
    ActorHandle hSummonedCreature;
    NiPointer<SummonPlacementEffect> spSummonVisual;
    bool bPlacement, bSummonStarted, bSummonVisualPlaced;
public:
    virtual void Update(float);
    void DoSummon() throw();
};
// src: PC_PDB_2019 0x140c85880
void SummonCreatureEffect::Update(float) {
    Actor* owner = pTarget ? pTarget->GetTargetAsActor() : 0;
    if (!spSummonVisual.ptr && !bSummonVisualPlaced) {
        Dispel(false);
        return;
    }
    if (spSummonVisual.ptr && !spSummonVisual.ptr->spArtObject3D && !bSummonVisualPlaced)
        return;
    if (!bSummonVisualPlaced) {
        bSummonVisualPlaced = true;
        NiNode* root = owner->pParentCell->Get3D();
        NiNode* parent = root ? root->m_kChildren.GetAt(4) : 0;
        AttachPlacementVisual_f(spSummonVisual.ptr, parent);
    } else if (spSummonVisual.ptr && spSummonVisual.ptr->bAnimationComplete) {
        spSummonVisual.Set(0);
    }

    NiPointer<Actor> spsummonedCreature;
    ActorManager::GetSmartPointer(ActorHandle(hSummonedCreature), spsummonedCreature);

    if (owner && (!bPlacement || (spsummonedCreature && !spsummonedCreature->IsDead(false)))) {
        if (!(fElapsedSeconds < DAT_14372deb0) && !bPlacement)
            DoSummon();
        if (spsummonedCreature && !spsummonedCreature->IsDead(false)) {
            if (bSummonStarted) {
                spsummonedCreature->UpdateCommandedActor(owner, this);
                if (spsummonedCreature->IsBeingRidden() && IsExpired())
                    fElapsedSeconds *= 0.9f;
            } else {
                if (spsummonedCreature->pCurrentProcess &&
                    spsummonedCreature->GetCommandingActor().value == BSUntypedPointerHandle_hNull.value) {
                    ActorHandle hownerActor = owner->GetActorHandle();
                    spsummonedCreature->pCurrentProcess->SetCommandingActor(
                        hownerActor, spsummonedCreature, this);
                }
                if (spsummonedCreature->eModelState == 2) {
                    spsummonedCreature->StartBeingSummoned();
                    bSummonStarted = true;
                }
            }
        }
    } else {
        Dispel(false);
    }
    spsummonedCreature.Release();
}
}   // namespace f4m_140c85880

// @f4 0x140c86740
// SummonCreatureEffect::FinishLoadGame   summoncreatureeffect.cpp:830
namespace f4m_140c86750 {
struct SummonCreatureEffect;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct SummonCreatureEffect
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x50];
    int mb0; // +0xb0
    uint8_t padb4[0x4];
    Object2* mb8; // +0xb8
    uint8_t padc0[0x2];
    unsigned char mc2; // +0xc2
};

struct Object2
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
    virtual void* vf50(void*);
};

struct Object3
{
    uint8_t pad0[0x300];
    void* m300; // +0x300
};

struct Object4
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object5
{
    uint8_t pad0[0x300];
    void* m300; // +0x300
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int BSUntypedPointerHandle_hNull;
extern void* DAT_1458cee98;
int BSPointerHandleManagerInterface_CreateHandle(void*, Object4*);
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* ActiveEffect_FinishLoadGame(void*, void*);
Object4* MagicTarget_GetTargetAsActor(void*);
void* Actor_InitCommandedActor(void*, Object4*, void*);
void* AIProcess_SetCommandingActor(void*, void*, void*, void*);
void* ProcessLists_AddTempEffect(void*, void*);

void SummonCreatureEffect_FinishLoadGame(SummonCreatureEffect* apThis, void* apLoadGameBuffer)
{
    Object3* tmp;
    int tmp2;
    int tmp3;
    Object6* value18;
    void* result;
    Object4* result2;
    int value5;
    void* result3;
    void* result4;
    void* result5;
    void* value9;
    int result6;
    void* result7;
    void* value14;
    void* result8;
    Object7* sub;
    long result9;
    void* result10;
    result = ActiveEffect_FinishLoadGame(apThis, apLoadGameBuffer);
    Object4* value4;
    if (apThis->m58 != 0)
    {
        result2 = (Object4*)MagicTarget_GetTargetAsActor(apThis->m58);
        value4 = result2;
    }
    else
    {
        value4 = 0;
    }
    tmp2 = apThis->mb0;
    value5 = apThis->mb0;
    tmp = 0;
    result3 = BSPointerHandleManagerInterface_GetSmartPointer(&tmp2, &tmp);
    void* value17;
    if (apThis->mb8 != 0)
    {
        result4 = apThis->mb8->vf50(apLoadGameBuffer);
        result5 = ProcessLists_AddTempEffect(DAT_1458cee98, apThis->mb8);
        if (value4 != 0)
        {
            apThis->mc2 = 0;
        }
        if (tmp == 0)
        {
            return;
        }
        if (tmp->m300 == 0)
        {
            value18 = (Object6*)tmp;
            goto L_ed;
        }
        Object5* value12;
        if (value4 != 0 && (value4->m28 & 0x3ff) == 0)
        {
            tmp3 = BSUntypedPointerHandle_hNull;
            value12 = (Object5*)tmp;
        }
        else
        {
            value9 = tmp;
            result6 = BSPointerHandleManagerInterface_CreateHandle(&tmp3, value4);
            value12 = (Object5*)value9;
        }
        result7 = AIProcess_SetCommandingActor(value12->m300, &tmp3, value12, apThis);
        value17 = value12;
    }
    else
    {
        if (tmp == 0)
        {
            return;
        }
        value14 = tmp;
        result8 = Actor_InitCommandedActor(tmp, value4, apThis);
        value17 = value14;
    }
    value18 = (Object6*)value17;
    L_ed: ;
    sub = (Object7*)&value18->m20;
    result9 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
    if (((result9 - 1) & 0x3ff) == 0)
    {
        result10 = sub->vf1();
    }
}
}   // namespace f4m_140c86750

// @f4 0x140c86860
// SummonCreatureEffect::HandleEvent   summoncreatureeffect.cpp:862
namespace f4m_140c86870 {
// Handles an animation event: summons when the event is the one held in a global string.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 BSFixedString.h (RTTI names it as a template argument); compared by its data pointer
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

extern BSFixedString PlaceActorTagC_f;   // the event that summons

// src: RTTI (SummonCreatureEffect)
class SummonCreatureEffect
{
public:
    virtual ~SummonCreatureEffect();
    void SummonCreatureEffect_HandleEvent(const BSFixedString& event);
    void SummonCreatureEffect_DoSummon();   // summons
};

void SummonCreatureEffect::SummonCreatureEffect_HandleEvent(const BSFixedString& event)
{
    if (event == PlaceActorTagC_f)
        SummonCreatureEffect_DoSummon();
}
}   // namespace f4m_140c86870

// @f4 0x140c86880
// <lambda_ea480e746b1ed3a7c1411d10f6429353>::<lambda_ea480e746b1ed3a7c1411d10f6429353>   aiprocess.h:1380
namespace f4m_140c86890 {
void* lambda_ea480e74_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140c86890

// @f4 0x140c86890
// <lambda_ea480e746b1ed3a7c1411d10f6429353>::operator()   aiprocess.h:1380
namespace f4m_140c868a0 {
void BSTArray_Add(void* object);

// Passes the object held in the slot to BSTArray_Add and reports success.
int lambda_ea480e74_op_call(void** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140c868a0

// @f4 0x140c868c0
// <lambda_be62b5371b5e163232bacb1e2087c557>::operator()   aiprocess.h:1395
namespace f4m_140c868d0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_be62b537_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140c868d0

// @f4 0x140c868e0
// SummonPlacementEffect::SummonPlacementEffect   summoncreatureeffect.cpp:141
namespace f4m_140c868f0 {
struct PlacementController;
struct WorldReference;

struct ControllerDispatch
{
    void* inheritedMethods[12];
    WorldReference* (*getReference)(PlacementController*);
};

struct PlacementController
{
    const ControllerDispatch* dispatch;
};

struct ReferenceEffect
{
    const void* dispatch;
    uint8_t effectState[0x28];
    PlacementController* controller;
    uint32_t handle;
    uint32_t allocationId;
    uint16_t flags;
};

struct AnimationGraphHolder
{
    const void* dispatch;
    void* graphManager;
    void* graphState;
};

ReferenceEffect* ReferenceEffect_ctor(ReferenceEffect* effect, PlacementController* controller);
AnimationGraphHolder* SimpleAnimationGraphManagerHolder_ctor(AnimationGraphHolder* holder);

extern const char DAT_142d32c28;
extern const char DAT_142d32e58;
extern const char DAT_142d32f38;

struct PlacementPoint
{
    float x;
    float y;
    float z;
};

struct SummonPlacementEffect
{
    ReferenceEffect effect;
    AnimationGraphHolder animation;
    const void* listenerDispatch;
    WorldReference* reference;
    PlacementPoint position;
    void* preview;
    void* placementNode;
    void* pendingRequest;
    bool isPlaced;

    __forceinline SummonPlacementEffect(const PlacementPoint& point, PlacementController* controller)
    {
        ReferenceEffect_ctor(&effect, controller);
        SimpleAnimationGraphManagerHolder_ctor(&animation);
        effect.dispatch = &DAT_142d32c28;
        animation.dispatch = &DAT_142d32e58;
        listenerDispatch = &DAT_142d32f38;
        position.x = point.x;
        position.y = point.y;
        position.z = point.z;
        preview = 0;
        placementNode = 0;
        pendingRequest = 0;
        isPlaced = false;
        reference = controller->dispatch->getReference(controller);
    }

    SummonPlacementEffect* SummonPlacementEffect_ctor(const PlacementPoint& point, PlacementController* controller);
};

SummonPlacementEffect* SummonPlacementEffect::SummonPlacementEffect_ctor(const PlacementPoint& point,
                                                          PlacementController* controller)
{
    this->SummonPlacementEffect::SummonPlacementEffect(point, controller);
    return this;
}
}   // namespace f4m_140c868f0

// @f4 0x140c86990
// SummonPlacementEffect::~SummonPlacementEffect   summoncreatureeffect.cpp:147
namespace f4m_140c869a0 {
struct SummonPlacementEffect;
struct Object2;
struct Object3;
struct Object4;

struct SummonPlacementEffect
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    unsigned char m48; // +0x48
    uint8_t pad49[0x17];
    void* m60; // +0x60
    uint8_t pad68[0x18];
    Object3* m80; // +0x80
    uint8_t pad88[0x8];
    Object4* m90; // +0x90
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
    uint8_t padc[0x1c];
    void* m28; // +0x28
};

struct Object4
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern unsigned char DAT_142c879f0[];
extern unsigned char DAT_142d32c28[];
extern unsigned char DAT_142d32e58[];
extern unsigned char DAT_142d32f38[];
extern void* TaskQueueInterface_pInstance;
extern void* pIOManager;
void* IAnimationGraphManagerHolder_ClearAnimationGraphManager(Object2*);
void* SimpleAnimationGraphManagerHolder_dtor(void*);
void ReferenceEffect_dtor(void*);
void* TaskQueueInterface_QueueNodeDetach(void*, void*);
void* IOManager_TryCancelTask(void*, void*, int);

void SummonPlacementEffect_dtor(SummonPlacementEffect* apThis)
{
    apThis->m0 = DAT_142d32c28;
    Object2* sub = (Object2*)&apThis->m48;
    sub->m0 = DAT_142d32e58;
    sub->m18 = DAT_142d32f38;
    IAnimationGraphManagerHolder_ClearAnimationGraphManager(sub);
    if (apThis->m80 != 0)
    {
        if (apThis->m80->m28 != 0)
        {
            TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, apThis->m80);
        }
        if (apThis->m80 != 0)
        {
            Object3* value4 = apThis->m80;
            apThis->m80 = 0;
            long count0 = _InterlockedDecrement((long*)&value4->m8);
            if (count0 == 0)
            {
                value4->vf1();
            }
        }
    }
    if (apThis->m90 != 0)
    {
        IOManager_TryCancelTask(pIOManager, apThis->m90, 0);
    }
    if (apThis->m90 != 0)
    {
        Object4* value7 = apThis->m90;
        apThis->m90 = 0;
        if (_InterlockedDecrement((long*)&value7->m30) == 0)
        {
            value7->vf0(1);
        }
    }
    if (apThis->m90 != 0)
    {
        Object4* value9 = apThis->m90;
        if (_InterlockedDecrement((long*)&apThis->m90->m30) == 0)
        {
            value9->vf0(1);
        }
    }
    if (apThis->m80 != 0)
    {
        Object3* value11 = apThis->m80;
        if (_InterlockedDecrement((long*)&apThis->m80->m8) == 0)
        {
            value11->vf1();
        }
    }
    apThis->m60 = DAT_142c879f0;
    SimpleAnimationGraphManagerHolder_dtor(&apThis->m48);
    ReferenceEffect_dtor(apThis);
}
}   // namespace f4m_140c869a0

// @f4 0x140c86ac0
// SummonPlacementEffect::Init   summoncreatureeffect.cpp:214
namespace f4m_140c86ad0 {
uint64_t BGSArtObjectCloneTask_Create(uint64_t, uint64_t);
uint64_t SummonPlacementEffect_CheckArtReady(uint64_t);
class DispatchInterface140c86ad0_15 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual float Invoke() = 0;
};
class DispatchInterface140c86ad0_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};

uint8_t SummonPlacementEffect_Init(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
        const float callResult1 = reinterpret_cast<DispatchInterface140c86ad0_15*>(value1)->Invoke();
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        *reinterpret_cast<float*>(arg1 + 0x20) = callResult1;
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value4);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface140c86ad0_24*>(value4)->Invoke();
        *reinterpret_cast<uint8_t*>(arg1 + 0x40) = static_cast<uint8_t>(static_cast<uint8_t>(callResult2) == 0);
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
        if (!(value9 == 0)) {
            BGSArtObjectCloneTask_Create(arg1 + 0x90, value9);
            SummonPlacementEffect_CheckArtReady(arg1);
            return 1;
        }
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value2 == 0)) {
        const uint64_t callResult1 = BGSArtObjectCloneTask_Create(arg1 + 0x90, value2);
        const uint64_t callResult2 = SummonPlacementEffect_CheckArtReady(arg1);
        return 1;
    }
    return 0;
}
}   // namespace f4m_140c86ad0

// @f4 0x140c86b30
// SummonPlacementEffect::Update   summoncreatureeffect.cpp:292
namespace f4m_140c86b40 {
// addr: 0x140c86b40
// src: Fallout 4 PC_PDB_2019 0x140c86b40 (SummonPlacementEffect::Update)

struct BSHandleRefObject_140c86b40 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_140c86b40 {
    char pad00[0x20];
    BSHandleRefObject_140c86b40 handleRef;
};

struct BSAnimationUpdateData_140c86b40 {
    float fTime;
    char pad04[4];
    uint32_t uiData0;
    uint32_t uiData1;
    uint32_t uiData2;
    uint32_t uiData3;
    bool bFlag0;
    bool bFlag1;
    bool bFlag2;
    bool bFlag3;
    bool bFlag4;
    bool bFlag5;
};

struct SummonPlacementEffect_140c86b40 {
    void* vtbl;
    char pad08[8];
    float fLifetime;
    char pad14[0xc];
    float fAge;
    char pad24[0xc];
    void* pTargetCell;
    uint32_t hTarget;
    char pad3c[0xc];
    char animHolder[0x18];
};

// SummonPlacementEffect::CheckArtReady
bool SummonPlacementEffect_CheckArtReady(SummonPlacementEffect_140c86b40* self) throw();
// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t& handle, TESObjectREFR_140c86b40*& out) throw();
// IAnimationGraphManagerHolder::UpdateAnimationGraphManager
bool IAnimationGraphManagerHolder_UpdateAnimationGraphManager(void* holder, const BSAnimationUpdateData_140c86b40& arUpdateData) throw();

// SummonPlacementEffect::Update
bool SummonPlacementEffect_Update(SummonPlacementEffect_140c86b40* self, float afTimeDelta) {
    bool result = true;
    if (SummonPlacementEffect_CheckArtReady(self)) {
        self->fAge += afTimeDelta;
        TESObjectREFR_140c86b40* sptarget = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_2(self->hTarget, sptarget);
        BSAnimationUpdateData_140c86b40 updateData;
        updateData.fTime = afTimeDelta;
        updateData.uiData0 = 0;
        updateData.uiData1 = 0;
        updateData.uiData2 = 0;
        updateData.uiData3 = 0;
        updateData.bFlag0 = false;
        updateData.bFlag1 = false;
        updateData.bFlag2 = false;
        updateData.bFlag3 = true;
        updateData.bFlag4 = true;
        updateData.bFlag5 = true;
        IAnimationGraphManagerHolder_UpdateAnimationGraphManager(self->animHolder, updateData);
        if (!self->pTargetCell || !(self->fLifetime + 2.0f >= self->fAge)) {
            result = false;
        }
        if (sptarget) {
            BSHandleRefObject_140c86b40* ref = &sptarget->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
    return result;
}
}   // namespace f4m_140c86b40

// @f4 0x140c86c10
// SummonPlacementEffect::SaveGame   summoncreatureeffect.cpp:316
namespace f4m_140c86c20 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019
class NiControllerManager;
class BGSSaveGameBuffer;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static void SaveControllerManager(NiControllerManager* apManager, BGSSaveGameBuffer* apSaveGameBuffer, float afTime);
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    uint8_t GetVersion() const;
    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiSize, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

class NiAVObject;
class NiObjectNET;
class BGSArtObject;

// src: PC_PDB_2019
class NiControllerManager
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
};

// src: PC_PDB_2019 (NiPointer<NiAVObject>)
struct NiAVObjectPointer
{
    NiAVObject* m_pObject;
};

// src: PC_PDB_2019
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019
class BGSSaveLoadGame
{
public:
    // src: reasoned name (flag bit 2 of the save/load manager)
    bool GetSaveAnimationGraphs() const { return (m_flags >> 2) & 1; }

    uint8_t pad000[0x360];
    uint32_t m_flags;       // 360
};

extern BGSSaveLoadGame* pSaveLoadGame;  // the save/load manager

// src: PC_PDB_2019
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite() {}
};

// src: PC_PDB_2019
class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    AnimationStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) : pSaveGameBuffer(apSaveGameBuffer) {}
    virtual ~AnimationStreamSaveGame();

    BGSSaveGameBuffer* pSaveGameBuffer;     // 08
};

// src: PC_PDB_2019
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();

    bool SaveAnimationGraphManager(IAnimationStreamWrite& arStream, bool abSaveAll) const;
};

// src: PC_PDB_2019
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    uint8_t pad08[0x18 - 0x08];
};

// src: PC_PDB_2019 (BSTEventSink<BSAnimationGraphEvent>)
class AnimationGraphEventSink
{
public:
    virtual ~AnimationGraphEventSink();
};

// src: PC_PDB_2019 (vtable slots from the code)
class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void vt01();
    virtual void vt02();
    virtual void vt03();
    virtual void vt04();
    virtual void vt05();
    virtual void vt06();
    virtual void vt07();
    virtual void vt08();
    virtual void vt09();
    virtual void vt10();
    virtual void vt11();
    virtual void vt12();
    virtual void vt13();
    virtual void vt14();
    virtual void vt15();
    virtual void vt16();
    virtual void vt17();
    virtual void vt18();
    virtual void vt19();
    virtual void vt20();
    virtual void vt21();
    virtual void vt22();
    virtual void vt23();
    virtual void vt24();
    virtual void vt25();
    virtual void vt26();
    virtual void vt27();
    virtual void vt28();
    virtual void vt29();
    virtual void vt30();
    virtual void vt31();
    virtual void vt32();
    virtual void vt33();
    virtual void vt34();
    virtual void vt35();
    virtual void vt36();
    virtual void vt37();
    virtual void vt38();
    virtual void vt39();
    virtual void vt40();
    virtual void vt41();
    virtual void vt42();
    virtual void vt43();
    virtual void vt44();
    virtual void vt45();
    virtual void vt46();
    virtual void vt47();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);    // slot 48

    uint8_t pad08[0x30 - 0x08];
};

// src: PC_PDB_2019
class ReferenceEffect : public BSTempEffect
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t pad30[0x48 - 0x30];
};

// src: PC_PDB_2019
class SummonPlacementEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public AnimationGraphEventSink
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    BGSArtObject* pArtObject;                   // 68
    NiPoint3 FixedLocation;                     // 70
    NiAVObjectPointer spArtObject3D;            // 80
    void* LoadedDataSubBuffer;                  // 88 BGSLoadGameSubBuffer
    void* spCloneTask;                          // 90 NiPointer<BGSArtObjectCloneTask>
    bool bAnimationComplete;                    // 98
};

// src: PC_PDB_2019 0x140c86c20
void SummonPlacementEffect::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    ReferenceEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID((const TESForm*)pArtObject, 0);
    apSaveGameBuffer->Write(bAnimationComplete);
    apSaveGameBuffer->Write(FixedLocation);
    {
        __declspec(align(8)) char saveStreamStorage[sizeof(AnimationStreamSaveGame)];
        AnimationStreamSaveGame* saveStream = new (saveStreamStorage) AnimationStreamSaveGame(apSaveGameBuffer);
        const uint8_t ucversion = apSaveGameBuffer->GetVersion();
        apSaveGameBuffer->Write(ucversion);
        const uint32_t uistart = apSaveGameBuffer->StartVariableSizedValue();
        const uint32_t uiposition = apSaveGameBuffer->m_size;
        SaveAnimationGraphManager(*saveStream, pSaveLoadGame->GetSaveAnimationGraphs());
        apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->m_size - uiposition, uistart);
        saveStream->AnimationStreamSaveGame::~AnimationStreamSaveGame();
    }
}
}   // namespace f4m_140c86c20

// @f4 0x140c86d70
// SummonPlacementEffect::LoadGame   summoncreatureeffect.cpp:334
namespace f4m_140c86d80 {
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer() throw();
    bool LoadFormID(uint32_t& formID) throw();
    void LoadDataEndian(void* data, uint32_t size, uint32_t endianSize) throw();

    uint8_t Buffer[24];
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

class BGSLoadGameSubBuffer {
public:
    void LoadGame(BGSLoadGameBuffer* buf) throw();
    void* pData;
};

class TESForm {
public:
    virtual ~TESForm() throw();
    static TESForm* GetFormByNumericID(uint32_t formID) throw();
};

class BGSArtObject : public TESForm {
public:
    virtual ~BGSArtObject() throw();
};

template <class T>
class NiPointer {
public:
    T* ptr;
};

class NiNode {};
class NiAVObject {};
class BGSArtObjectCloneTask {};

class TESModel {
public:
    virtual void v0() throw() {}
    virtual void v1() throw() {}
    virtual void v2() throw() {}
    virtual void v3() throw() {}
    virtual void v4() throw() {}
    virtual void v5() throw() {}
    virtual void v6() throw() {}
    virtual const char* GetModel() const throw();
};

class BaseObject {
public:
    uint8_t pad00[0x88];
    TESModel model;
};

class TargetRef {
public:
    virtual void v0() throw() {}
    virtual void v1() throw() {}
    virtual void v2() throw() {}
    virtual void v3() throw() {}
    virtual void v4() throw() {}
    virtual void v5() throw() {}
    virtual void v6() throw() {}
    virtual void v7() throw() {}
    virtual void v8() throw() {}
    virtual void v9() throw() {}
    virtual void v10() throw() {}
    virtual void v11() throw() {}
    virtual BaseObject* GetBaseObject() throw();
};

namespace BSResource {
enum ErrorCode {
    kNone = 0
};
struct EntryBase {};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* entry) throw();
};
template <class T, class CArgs>
class Entry : public EntryBase {};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

template <class Traits>
class EntryDB;

template <class EntryT, class DB>
class RHandleType;

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* entry) throw();
    uint8_t pad00[24];
};
}

namespace BSModelDB {
struct DBTraits {
    struct ArgsType {
        uint64_t unk00;
        uint8_t bit0 : 1;
        uint8_t bit1 : 1;
        uint8_t bit2 : 1;
        uint8_t bit3 : 1;
        uint8_t bit4 : 1;
        uint8_t bit5 : 1;
    };
};

typedef BSResource::EntryDB<DBTraits> DBType;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<DBTraits, DBType>::CArgs> EntryType;
typedef BSResource::RHandleType<EntryType, DBType> HandleType;

BSResource::ErrorCode Request(const char* name, HandleType& handle, const DBTraits::ArgsType& args, uint32_t priority) throw();
}

namespace BSResource {
template <class Traits>
class EntryDB {
public:
    void ReleaseEntry(BSModelDB::EntryType* entry) throw() {
        if (EntryDBBaseUtil::ReleaseEntryAction(entry)) {
            uint64_t s = static_cast<uint32_t>(queueIndex + 0x1ffu);
            queues[static_cast<size_t>(s) & 0x1ffu].Push(entry);
        }
    }

    uint8_t pad00[0x88700];
    EntryQueue<BSModelDB::EntryType> queues[512];
    volatile uint32_t queueIndex;
};
}

extern "C" BSModelDB::DBType* DAT_1458cd0a0;

namespace BSResource {
template <class EntryT, class DB>
class RHandleType {
public:
    RHandleType() : entry(0) {}
    ~RHandleType() throw() {
        if (entry != 0) {
            DAT_1458cd0a0->ReleaseEntry(entry);
        }
    }
    EntryT* entry;
};
}

class ReferenceEffect {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw();
    uint8_t pad08[0x28];
    TargetRef* target;
    uint8_t pad38[0x10];
};

class SimpleAnimationGraphManagerHolder {
public:
    uint8_t pad00[0x18];
};

class BSAnimationGraphEvent;
template <class T>
class BSTEventSink {
public:
    uint8_t pad00[8];
};

class SummonPlacementEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent> {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw();

    BGSArtObject* pArtObject;
    NiPoint3 FixedLocation;
    NiPointer<NiAVObject> spArtObject3D;
    BGSLoadGameSubBuffer LoadedDataSubBuffer;
    NiPointer<BGSArtObjectCloneTask> spCloneTask;
    bool bAnimationComplete;
};

// src: PC_PDB_2019 0x140c86d80
void SummonPlacementEffect::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw() {
    ReferenceEffect::LoadGame(apLoadGameBuffer);
    uint32_t formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    pArtObject = dynamic_cast<BGSArtObject*>(TESForm::GetFormByNumericID(formID));
    apLoadGameBuffer->LoadDataEndian(&bAnimationComplete, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&FixedLocation, 12, 4);
    LoadedDataSubBuffer.LoadGame(apLoadGameBuffer);

    if (target != 0) {
        BaseObject* base = target->GetBaseObject();
        if (base != 0) {
            if (base->model.GetModel() != 0) {
                BSModelDB::HandleType handle;
                BSModelDB::DBTraits::ArgsType args;
                args.unk00 = 0;
                args.bit0 = 1;
                args.bit1 = 0;
                args.bit2 = 1;
                args.bit3 = 1;
                args.bit4 = 0;
                args.bit5 = 1;
                BSModelDB::Request(base->model.GetModel(), handle, args, 1);
            }
        }
    }
}
}   // namespace f4m_140c86d80

// @f4 0x140c86ed0
// SummonPlacementEffect::FinishLoadGame   summoncreatureeffect.cpp:354
namespace f4m_140c86ee0 {
struct SummonPlacementEffect;
struct Object2;
struct Object3;

struct SummonPlacementEffect
{
    uint8_t pad0[0x48];
    unsigned char m48;
    uint8_t pad49[0x27];
    int m70;
    int m74;
    int m78;
    uint8_t pad7c[0x4];
    Object3* m80;
    unsigned char m88;
    uint8_t pad89[0x7];
    void* m90;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x60];
    int m60;
    int m64;
    int m68;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

struct LocalBuffer
{
    unsigned char data[0x50];
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c56c68[];
extern unsigned char DAT_142c897f8[];
extern unsigned char DAT_1438cc980[];
extern float DAT_142c4b1f0;

void ReferenceEffect_FinishLoadGame(void*, void*, void*, void*);
void* BGSLoadFormData_ctor(void*);
void* BGSLoadGameBuffer_ctor(void*);
void* BGSLoadGameBuffer_dtor(void*);
void* BGSLoadGameSubBuffer_CreateLoadFormData(Object2*, void*, int);
unsigned char IAnimationGraphManagerHolder_LoadAnimationGraphManager(void*, void*);
void* TESObjectREFR_LoadControllerManager(void*, void*, float);
void* AnimationStreamLoadGame_dtor(void*);
void* NiControllerManager_GetNiControllerManager(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void SummonPlacementEffect_FinishLoadGame(SummonPlacementEffect* apThis, void* apLoadGameBuffer, void* apArg1, void* apArg2)
{
    LocalBuffer lfb;
    StackObj20 loadStream;

    ReferenceEffect_FinishLoadGame(apThis, apLoadGameBuffer, apArg1, apArg2);
    if (((Object2*)((uint8_t*)apThis + 0x88))->m0 != 0)
    {
        Object2* sub = (Object2*)((uint8_t*)apThis + 0x88);
        BGSLoadGameBuffer_ctor(&lfb);
        BGSLoadFormData_ctor((uint8_t*)&lfb + 0x28);
        ((void**)&lfb)[0] = DAT_142c56c68;
        BGSLoadGameSubBuffer_CreateLoadFormData(sub, &lfb, 0);

        loadStream.m0 = DAT_142c897f8;
        loadStream.m8 = &lfb;
        if (!IAnimationGraphManagerHolder_LoadAnimationGraphManager((uint8_t*)apThis + 0x48, &loadStream))
        {
            Object3* artObject3D = apThis->m80;
            if (artObject3D != 0)
            {
                artObject3D->m60 = apThis->m70;
                artObject3D->m64 = apThis->m74;
                artObject3D->m68 = apThis->m78;
                void* controllerManager = NiControllerManager_GetNiControllerManager(apThis->m80);
                if (controllerManager != 0)
                {
                    TESObjectREFR_LoadControllerManager(controllerManager, &lfb, DAT_142c4b1f0);
                }
            }
        }
        AnimationStreamLoadGame_dtor(&loadStream);
        BGSLoadGameBuffer_dtor(&lfb);
    }

    Object2* sub = (Object2*)((uint8_t*)apThis + 0x88);
    void* buffer = sub->m0;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, buffer, 0);
    sub->m0 = 0;
}
}   // namespace f4m_140c86ee0

// @f4 0x140c87000
// SummonPlacementEffect::ProcessEvent   summoncreatureeffect.cpp:187
namespace f4m_140c87010 {
typedef uint64_t vfunc_t(...);

class BSAudioManager;
class BSSoundHandle;
class NiAVObject;
class NiPoint3;
namespace BSISoundDescriptor {
struct ExtraResolutionData;
}
namespace BGSAnimSoundStateManager { BSFixedString const & QStopTag(); }
uint32_t SummonPlacementEffect_ProcessEvent(uint8_t *self,uint8_t *a1, uint8_t *a2);
class BSAudioManager {
public:
    void GetSoundHandleByName(BSSoundHandle &, char const *, float, unsigned int, BSISoundDescriptor::ExtraResolutionData *);
    float GetListenerDistance(NiPoint3 const &) const;
};
class BSSoundHandle {
public:
    bool Play();
    void SetObjectToFollow(NiAVObject *);
};

extern int64_t FixedStrings_strEndAnim;

uint64_t BSAudioManager_QInstance();

struct SoundHandle {
    uint32_t id;
    uint8_t flag;
    uint8_t state;
    SoundHandle() : id(0xffffffff), flag(0), state(0) {}
};

uint32_t SummonPlacementEffect_ProcessEvent(uint8_t *self,uint8_t *a1, uint8_t *a2)
{
    int64_t *v1;
    int64_t v2;
    uint32_t v3;
    uint8_t *v4;
    uint8_t *v5;
    char *v6;
    float v7;

    v1 = *(int64_t **)(self + -0x30);
    if (v1 != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(*v1 + 8)))(v1,a1 + 8);
    }
    if (*(int64_t *)(a1 + 8) == FixedStrings_strEndAnim) {
        *(uint64_t *)(self + -0x30) = 0;
        self[0x38] = (uint8_t)0x1;
    }
    v4 = ((uint8_t *)&(BGSAnimSoundStateManager::QStopTag()));
    if (*(int64_t *)v4 == *(int64_t *)(a1 + 8)) {
        v3 = ((BSFixedString *)((uint8_t *)(a1 + 0x10)))->QLength();
        if (v3 != 0) {
            v2 = *(int64_t *)(self + 0x20);
            if (v2 != 0) {
                v5 = (uint8_t *)BSAudioManager_QInstance();
                v7 = ((BSAudioManager *)(v5))->GetListenerDistance(*(NiPoint3 const *)((uint8_t *)(v2 + 0xa0)));
            }
            else {
                v7 = 0.0f;
            }
            SoundHandle home_8;
            v6 = ((char *)(((BSFixedString *)((uint8_t *)(a1 + 0x10)))->QString()));
            v5 = (uint8_t *)BSAudioManager_QInstance();
            ((BSAudioManager *)(v5))->GetSoundHandleByName(*(BSSoundHandle *)((uint8_t *)&home_8), (char const *)(v6), v7, 0x10, (BSISoundDescriptor::ExtraResolutionData *)((uint8_t *)0x0));
            ((BSSoundHandle *)((uint8_t *)&home_8))->SetObjectToFollow((NiAVObject *)(*(uint8_t **)(self + 0x20)));
            ((BSSoundHandle *)((uint8_t *)&home_8))->Play();
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140c87010

// @f4 0x140c87130
// SummonPlacementEffect::CheckArtReady   summoncreatureeffect.cpp:241
namespace f4m_140c87140 {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 0 };

class NiAVObject : public NiRefObject {
public:
  char pad_0010[0x50];
  NiPoint3 kLocalTranslate;
};
class NiNode : public NiAVObject {};

template <class T> class NiPointer {
public:
  __forceinline NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

class BGSArtObjectCloneTask {
public:
  virtual ~BGSArtObjectCloneTask();
  bool PollAvailableState() const;
  char pad_0008[0x28];
  long uiRefCount;
  char pad_0034[0x8c];
  NiPointer<NiNode> spClone;
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
protected:
  void ClearAnimationGraphManager();
  bool SetAnimationGraphTargets(NiAVObject &arNodeToAnimate, bool abMapBonesC);
  void *pad_0008[2];
};
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
protected:
  bool CreateBackgroundSimpleManager(NiAVObject &ar3DForInfo, IO_TASK_PRIORITY aePriority);
  bool HasAnimationLoadingTask() const;
  bool IsAnimationLoadingComplete() const;
  void ClearAnimationLoadingTask();
};
class BSAnimationGraphEventSink {
public:
  virtual ~BSAnimationGraphEventSink();
};
class ReferenceEffect {
public:
  virtual ~ReferenceEffect();
  char pad_0008[0x40];
};

class SummonPlacementEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public BSAnimationGraphEventSink {
protected:
  bool CheckArtReady();
public:
  void *pArtObject;
  NiPoint3 FixedLocation;
  NiPointer<NiAVObject> spArtObject3D;
  void *LoadedDataSubBuffer;
  BGSArtObjectCloneTask *spCloneTask;
  bool bAnimationComplete;
};

// src: PC_PDB_2019 0x140c87140
bool SummonPlacementEffect::CheckArtReady() {
  bool bReady = !spCloneTask && spArtObject3D;
  if (spCloneTask && spCloneTask->PollAvailableState()) {
    if (!HasAnimationLoadingTask()) {
      if (spCloneTask->spClone) {
        ClearAnimationGraphManager();
        if (CreateBackgroundSimpleManager(*spCloneTask->spClone, IO_TASK_PRIORITY_DEFAULT))
          return bReady;
      } else {
        return bReady;
      }
    } else {
      if (!HasAnimationLoadingTask() || !IsAnimationLoadingComplete())
        return bReady;
      if (spCloneTask->spClone)
        SetAnimationGraphTargets(*spCloneTask->spClone, true);
    }
    spArtObject3D = spCloneTask->spClone;
    spArtObject3D->kLocalTranslate = FixedLocation;
    ClearAnimationLoadingTask();
    BGSArtObjectCloneTask *pTask = spCloneTask;
    if (pTask) {
      spCloneTask = 0;
      if (_InterlockedDecrement(&pTask->uiRefCount) == 0)
        delete pTask;
    }
    return true;
  }
  return bReady;
}
}   // namespace f4m_140c87140

// @f4 0x140c872c0
// SummonPlacementEffect::SetupAnimEventSinks   summoncreatureeffect.cpp:170
namespace f4m_140c872d0 {
struct BSAnimationGraphEvent;
template<class T> class BSTEventSink { public: virtual void ProcessEvent(const T&); };
template<class T> class BSTEventSource { public: void RegisterSink(BSTEventSink<T>* sink); };

struct BShkbAnimationGraph {
    char pad[0x68];
    BSTEventSource<BSAnimationGraphEvent> eventSource;
};
template<class T> struct BSTSmartPointer { T* pPtr; };

struct ReferenceEffect { virtual void r0(); char pad[0x40]; };
struct SimpleAnimationGraphManagerHolder {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8();
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& arspAnimGraph);
    char pad[0x10];
};

struct SummonPlacementEffect : ReferenceEffect, SimpleAnimationGraphManagerHolder, BSTEventSink<BSAnimationGraphEvent> {
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& arspAnimGraph);
};

// src: PC_PDB_2019 0x140c872d0
bool SummonPlacementEffect::SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& arspAnimGraph)
{
    BShkbAnimationGraph* graph = arspAnimGraph.pPtr;
    if (graph) {
        graph->eventSource.RegisterSink(this);
        return true;
    }
    return false;
}
}   // namespace f4m_140c872d0

// @f4 0x140c87310
// `anonymous namespace'::AttachPlacementVisual   summoncreatureeffect.cpp:118
namespace f4m_140c87320 {
// What an update pass hands to the scene graph.  src: modding community (NiUpdateData)
struct NiUpdateData {
    NiUpdateData() : time(0.0f), camera(0), unk10(0), flags(0) {}
    float time;
    void* camera;
    uint64_t unk10;
    uint32_t flags;
};

class NiAVObject;
void NiAVObject_Update(NiAVObject* object, NiUpdateData& data);
void TaskQueueInterface_QueueNodeAttach(void* manager, NiAVObject* object, void* target, bool first, bool second);

extern void* TaskQueueInterface_pInstance;

struct NodeOwner;

// Returns the scene node of owner.
inline NiAVObject* GetNode(NodeOwner* owner) {
    return *reinterpret_cast<NiAVObject**>(reinterpret_cast<char*>(owner) + 0x80);
}

// Updates owner's node, then hands it with target to the manager.
void AttachPlacementVisual_f(NodeOwner* owner, void* target) {
    if (owner && target) {
        NiUpdateData data;
        NiAVObject_Update(GetNode(owner), data);
        TaskQueueInterface_QueueNodeAttach(TaskQueueInterface_pInstance, GetNode(owner), target, true, false);
    }
}
}   // namespace f4m_140c87320

// @f4 0x140c873a0
// <lambda_b22b85ad67508725dd7b9886a5d62150>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c873b0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b22b85ad_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c873b0

// @f4 0x140c87420
// <lambda_edbebc450d4812c6f0871c7d26f80bb6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c87430 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_edbebc45_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c87430

// @f4 0x140c874a0
// <lambda_d42c98c68a4060ff0cbb9553f2ef32bd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c874b0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d42c98c6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c874b0

// @f4 0x140c87530
// <lambda_754e3c5e33bd25d8556473450ce95e17>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c87540 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_754e3c5e_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c87540

// @f4 0x140c87580
// <lambda_754e3c5e33bd25d8556473450ce95e17>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c87590 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_754e3c5e(ManagedObject* const& object)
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
}   // namespace f4m_140c87590

// @f4 0x140c87600
// <lambda_f69d61734d1f80fd191e2b1d624b1a33>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c87610 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f69d6173_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c87610

// @f4 0x140c87620
// <lambda_f69d61734d1f80fd191e2b1d624b1a33>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c87630 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_f69d6173(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c87630

// @f4 0x140c87650
// <lambda_716896673c890e863f930a28660baaa5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c87660 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_71689667_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c87660

// @f4 0x140c876a0
// <lambda_716896673c890e863f930a28660baaa5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c876b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_71689667(ManagedObject* const& object)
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
}   // namespace f4m_140c876b0

// @f4 0x140c87780
// <lambda_11ed4f80132bbdfd5b41dcd491b924cc>::operator()   aiprocess.h:1441
namespace f4m_140c87790 {
// BSTArray<EquippedItem, BSScrapArrayAllocator>::Add (callee of this comparer).
void BSTArray_Add(void* array, const void* item);

// An instance-data object begins with the array it belongs to.  // src: reasoned
struct EquippedInstanceData {
    void* pArray;
};

// The two fields of an equipped item this comparer reads.  // src: PDB 1.10.155
struct ComparableForm {
    unsigned char vtableLowByte;   // low byte of the form's vtable pointer
    unsigned char pad[0x19];
    unsigned char cFormType;       // offset 0x1a
};

struct ComparableItem {
    const ComparableForm* pObject;
    const EquippedInstanceData* pInstanceData;
};

// Form-type comparer for equipped items.  // src: PDB 1.10.155
__int64 lambda_11ed4f80_op_call(const ComparableItem* a1, const ComparableItem* a2)
{
    const ComparableForm* form1 = a1->pObject;
    const ComparableForm* form2 = a2->pObject;
    if (form2->cFormType == form1->vtableLowByte)
        BSTArray_Add(a1->pInstanceData->pArray, a2);
    return 1;
}
}   // namespace f4m_140c87790

// @f4 0x140c877c0
// <lambda_6909323b48462712a79472d9b28bb600>::operator()   aiprocess.h:1453
namespace f4m_140c877d0 {
void BSTArray_Add_2(void* apArg1);

int lambda_6909323b_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140c877d0

// @f4 0x140c87800
// <lambda_2a6320d0c2dfd2749997497168213c4d>::operator()   aiprocess.h:1441
namespace f4m_140c87810 {
struct Form_140c87810
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140c87810
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140c87810** form);

struct Functor_140c87810
{
    const uint8_t* formType;
    Collector_140c87810** collector;

    uint32_t operator()(Form_140c87810** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_2a6320d0_op_call(Functor_140c87810* self, Form_140c87810** form)
{
    return (*self)(form);
}
}   // namespace f4m_140c87810

// @f4 0x140c87840
// ConcreteTempEffectFactory<SummonPlacementEffect,11>::ConcreteTempEffectFactory<SummonPlacementEffect,11>   bstempeffect.h:89
namespace f4m_140c87850 {
void ITempEffectFactory_RegisterFactory(uint8_t kind, void* object);
extern char DAT_142d32f68[];

// src: reasoned name (a constructor body written out: stores the vtable DAT_142d32f68, then registers the object with
// ITempEffectFactory_RegisterFactory under kind 11).
void** ConcreteTempEffectFactory_ctor(void** object)
{
    object[0] = DAT_142d32f68;
    ITempEffectFactory_RegisterFactory(11, object);
    return object;
}
}   // namespace f4m_140c87850

// @f4 0x140c878b0
// SummonPlacementEffect::SummonPlacementEffect   summoncreatureeffect.cpp:74
namespace f4m_140c878c0 {
void SimpleAnimationGraphManagerHolder_ctor(char*);
void ReferenceEffect_ctor_2(char*);
extern char DAT_142d32c28[];
extern char DAT_142d32e58[];
extern char DAT_142d32f38[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* SummonPlacementEffect_ctor_2(char* arg0)
{
    ReferenceEffect_ctor_2(arg0);
    SimpleAnimationGraphManagerHolder_ctor((arg0 + 0x48));
    *reinterpret_cast<char**>(arg0) = DAT_142d32c28;
    *reinterpret_cast<char**>((arg0 + 0x48)) = DAT_142d32e58;
    *reinterpret_cast<char**>((arg0 + 0x60)) = DAT_142d32f38;
    *reinterpret_cast<char**>((arg0 + 0x68)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x80)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x88)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x90)) = 0;
    *reinterpret_cast<uint8_t*>((arg0 + 0x98)) = static_cast<uint8_t>(0);
    return arg0;
}
}   // namespace f4m_140c878c0

// @f4 0x140c87920
// ConcreteTempEffectFactory<SummonPlacementEffect,11>::~ConcreteTempEffectFactory<SummonPlacementEffect,11>   bstempeffect.h:96
namespace f4m_140c87930 {
uint64_t ITempEffectFactory_UnregisterFactory(uint8_t);

extern unsigned char DAT_142d32f68[];
extern unsigned char DAT_142c5afb8[];

uint64_t ConcreteTempEffectFactory_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d32f68);
    ITempEffectFactory_UnregisterFactory(11);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5afb8);
    return reinterpret_cast<uintptr_t>(DAT_142c5afb8);
}
}   // namespace f4m_140c87930

// @f4 0x140c87990
// NiPointer<SummonPlacementEffect>::operator=   nismartpointer.h:155
namespace f4m_140c879a0 {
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
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_140c879a0

// @f4 0x140c87a10
// ConcreteTempEffectFactory<SummonPlacementEffect,11>::`scalar deleting destructor'
namespace f4m_140c87a20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142d32f68[];
extern unsigned char DAT_1438cc980[];
void* ITempEffectFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteTempEffectFactory_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d32f68;
    ITempEffectFactory_UnregisterFactory(0xb, apArg2);
    apArg1->m0 = DAT_142c5afb8;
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
}   // namespace f4m_140c87a20

// @f4 0x140c87a80
// BSPathing::CheckLineOfSightFilter::`scalar deleting destructor'
namespace f4m_140c87a90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUCheckLineOfSightFilter@BSPathing@@)
class BSPathing {
public:
    struct CheckLineOfSightFilter {
    public:
        virtual ~CheckLineOfSightFilter() {}
    };
};

// src: RTTI (slot 0 of BSPathing::CheckLineOfSightFilter's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSPathing::CheckLineOfSightFilter* object, unsigned int flags)
{
    object->BSPathing::CheckLineOfSightFilter::~CheckLineOfSightFilter();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c87a90

// @f4 0x140c87ad0
// CheckLineOfSightFilterMisc::`scalar deleting destructor'
namespace f4m_140c87ae0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUCheckLineOfSightFilter@BSPathing@@)
class BSPathing {
public:
    struct CheckLineOfSightFilter {
    public:
        virtual ~CheckLineOfSightFilter() {}
    };
};

// src: RTTI (.?AUCheckLineOfSightFilterMisc@@)
struct CheckLineOfSightFilterMisc : public BSPathing::CheckLineOfSightFilter {
public:
    virtual ~CheckLineOfSightFilterMisc() {}
};

// src: RTTI (slot 0 of CheckLineOfSightFilterMisc's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CheckLineOfSightFilterMisc* object, unsigned int flags)
{
    object->CheckLineOfSightFilterMisc::~CheckLineOfSightFilterMisc();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c87ae0

// @f4 0x140c87b20
// SummonCreatureEffect::`scalar deleting destructor'
namespace f4m_140c87b30 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class RefObject_140c87b30
{
public:
    virtual ~RefObject_140c87b30();
    virtual void DeleteThis();

    uint32_t refCount;      // 0x08
};

class Handle_140c87b30
{
public:
    ~Handle_140c87b30() throw()
    {
        RefObject_140c87b30* p = object;
        if (p && _InterlockedDecrement((long*)&p->refCount) == 0)
            p->DeleteThis();
    }

    RefObject_140c87b30* object;
};

class Base_FUN_140c4e550
{
public:
    virtual ~Base_FUN_140c4e550() throw();

    char pad08[0xb8 - 0x8];
};

class SummonCreatureEffect : public Base_FUN_140c4e550
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    virtual ~SummonCreatureEffect() throw();
    void ActiveEffect_ClearTarget() throw();
    void* SummonCreatureEffect_scalar_deleting_destructor(uint32_t flags);

    Handle_140c87b30 object;    // 0xb8
};

inline SummonCreatureEffect::~SummonCreatureEffect() throw()
{
    ActiveEffect_ClearTarget();
}

void* SummonCreatureEffect::SummonCreatureEffect_scalar_deleting_destructor(uint32_t flags)
{
    this->SummonCreatureEffect::~SummonCreatureEffect();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140c87b30

// @f4 0x140c87ba0
// SummonPlacementEffect::`scalar deleting destructor'
namespace f4m_140c87bb0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class SummonPlacementEffect;

void SummonPlacementEffect_dtor(SummonPlacementEffect* object);  // SummonPlacementEffect's destructor

// src: RTTI (slot 0 of SummonPlacementEffect's vtable, .?AVSummonPlacementEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SummonPlacementEffect* object, unsigned int flags)
{
    SummonPlacementEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c87bb0

// @f4 0x140c87c10
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140c87c20 {
struct Data24 {
	uint32_t data0;
	uint32_t data4;
	uint32_t data8;
	uint32_t dataC;
	uint32_t data10;
	uint32_t data14;
	uint32_t data18;
	uint32_t data1C;
	uint32_t data20;
};

struct Array24 {
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;
};

uint32_t BSTArray_Add_3(Array24* array, Data24* element)
{
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
	uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 0x24);
	Data24* dest = (Data24*)array->allocator.data + index;
	if (dest) {
		*dest = *element;
	}
	return index;
}
}   // namespace f4m_140c87c20

// @f4 0x140c87ca0
// ConcreteTempEffectFactory<SummonPlacementEffect,11>::Create   bstempeffect.h:104
namespace f4m_140c87cb0 {
class MemoryManager;
class SummonPlacementEffect;
enum class TEMP_EFFECT_TYPE : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern SummonPlacementEffect* SummonPlacementEffect_ctor_2(void* storage);

template <class Effect, TEMP_EFFECT_TYPE Type>
class ConcreteTempEffectFactory;

template <>
class ConcreteTempEffectFactory<SummonPlacementEffect, static_cast<TEMP_EFFECT_TYPE>(11)> {
public:
    virtual ~ConcreteTempEffectFactory();
    virtual SummonPlacementEffect* Create();
};

// src: RTTI identifies the factory specialization. Create describes the guarded construction.
SummonPlacementEffect* ConcreteTempEffectFactory<SummonPlacementEffect, static_cast<TEMP_EFFECT_TYPE>(11)>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xa0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return SummonPlacementEffect_ctor_2(storage);
    }
    return nullptr;
}
}   // namespace f4m_140c87cb0

// @f4 0x140c87cf0
// SummonPlacementEffect::GetRTTI   summoncreatureeffect.cpp:71
namespace f4m_140c87d00 {
struct NiRTTI;
extern const NiRTTI SummonPlacementEffect_ms_RTTI;

class SummonPlacementEffect {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* SummonPlacementEffect::GetRTTI() const
{
    return &SummonPlacementEffect_ms_RTTI;
}
}   // namespace f4m_140c87d00

// @f4 0x140c87d00
// SummonPlacementEffect::GetType   summoncreatureeffect.cpp:81
namespace f4m_140c87d10 {
class SummonPlacementEffect;

unsigned int SummonPlacementEffect_GetType(const SummonPlacementEffect*)
{
    return 0xbu;
}
}   // namespace f4m_140c87d10

// @f4 0x140c87d10
// SummonPlacementEffect::QAnimationComplete   summoncreatureeffect.cpp:88
namespace f4m_140c87d20 {
struct Object_140c87d20
{
    uint8_t SummonPlacementEffect_QAnimationComplete() const;

    uint8_t unk00[0x98];
    uint8_t value; // 0x98
};

// Returns the field at 0x98.
uint8_t Object_140c87d20::SummonPlacementEffect_QAnimationComplete() const
{
    return value;
}
}   // namespace f4m_140c87d20

// @f4 0x140c87d20
// ActiveEffect::QHitEffectController   activeeffect.h:342
namespace f4m_140c87d30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* ActiveEffect_QHitEffectController(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_140c87d30

// @f4 0x140c87d30
// SummonPlacementEffect::QObject   summoncreatureeffect.cpp:87
namespace f4m_140c87d40 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* SummonPlacementEffect_QObject(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_140c87d40

// @f4 0x140c87d40
// SummonCreatureEffect::QSummonedCreature   summoncreatureeffect.h:57
namespace f4m_140c87d50 {
// SummonCreatureEffect_QSummonedCreature: returns the 32-bit handle at +0xB0 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140c87d50 {
    Handle_140c87d50(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140c87d50 {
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
    uint32_t handle;  // B0

    Handle_140c87d50 SummonCreatureEffect_QSummonedCreature();
};

Handle_140c87d50 Object_140c87d50::SummonCreatureEffect_QSummonedCreature()
{
    return Handle_140c87d50(handle);
}
}   // namespace f4m_140c87d50

// @f4 0x140c87d50
// NiPointer<SummonPlacementEffect>::Release   nismartpointer.h:82
namespace f4m_140c87d60 {
// NiPointer_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_140c87d60 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_140c87d60 {
    uint64_t unk00;  // 00

    void NiPointer_Release(Inner_140c87d60* a_object);
};

void Object_140c87d60::NiPointer_Release(Inner_140c87d60* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_140c87d60

// @f4 0x140c87d70
// SummonCreatureEffect::SetLocation   summoncreatureeffect.h:62
namespace f4m_140c87d80 {
// src: REASONED copies the observed fields in order.
void CopyDword0To98And4To9CAnd8ToA0(uint32_t* dest, const uint32_t* src) {
    dest[38] = src[0];
    dest[39] = src[1];
    dest[40] = src[2];
}
}   // namespace f4m_140c87d80

// @f4 0x142a98c60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a98c70 {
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
}   // namespace f4m_142a98c70

// @f4 0x142a98c90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a98ca0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a98ca0

// @f4 0x142a98ca0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a98cb0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a98cb0

// @f4 0x142a98cb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a98cc0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a98cc0

// @f4 0x142a98cc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a98cd0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a98cd0

// @f4 0x142a98cd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a98ce0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a98ce0

// @f4 0x142a98ce0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a98cf0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a98cf0

// @f4 0x142a98cf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a98d00 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a98d00

// @f4 0x142a98d00
// `dynamic initializer for 'SummonPlacementEffect::ms_RTTI''   summoncreatureeffect.cpp:107
namespace f4m_142a98d10 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t SummonPlacementEffect_ms_RTTI;
extern uint8_t ReferenceEffect_ms_RTTI;
}

// src: string SummonPlacementEffect; registers this Gamebryo type.
void RegisterType_SummonPlacementEffect()
{
    NiRTTI_ctor(&SummonPlacementEffect_ms_RTTI, "SummonPlacementEffect", &ReferenceEffect_ms_RTTI);
}
}   // namespace f4m_142a98d10

// @f4 0x142a98d20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a98d30 {
extern float DEG_1_f;
extern float DEG_15_f;

// Static initializer: DEG_15_f = DEG_1_f * 15.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a98d30

// @f4 0x142a98d40
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a98d50 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a98d50

// @f4 0x142a98d60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a98d70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a98d70

// @f4 0x142a98d70
// `dynamic initializer for 'PlaceActorTagC''   summoncreatureeffect.cpp:63
namespace f4m_142a98d80 {
class BSFixedString;

extern BSFixedString PlaceActorTagC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_PlaceActorTagC();

// src: The initializer's string literal supplies the name.
void InitializePlaceActorFixedString()
{
    BSFixedString_ctor(&PlaceActorTagC_f, "PlaceActor");
    atexit_f(destroy_PlaceActorTagC);
}
}   // namespace f4m_142a98d80

// @f4 0x142a98da0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a98db0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a98db0

// @f4 0x142a98dc0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a98dd0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a98dd0

// @f4 0x142a98de0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a98df0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a98df0

// @f4 0x142a98e00
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a98e10 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a98e10

// @f4 0x142a98e20
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a98e30 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a98e30

// @f4 0x142a98e40
// `anonymous namespace'::`dynamic initializer for 'sDefaultSummonEffectFactory''   summoncreatureeffect.cpp:112
namespace f4m_142a98e50 {
extern unsigned char sDefaultSummonEffectFactory_f[];
void ITempEffectFactory_RegisterFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sDefaultSummonEffectFactory();

void init_sDefaultSummonEffectFactory()
{
    ITempEffectFactory_RegisterFactory(0xb, sDefaultSummonEffectFactory_f);
    atexit_f(destroy_sDefaultSummonEffectFactory);
}
}   // namespace f4m_142a98e50

// @f4 0x142a98e70
// `anonymous namespace'::`dynamic initializer for 'summonCreatureRegistrar''   summoncreatureeffect.cpp:387
namespace f4m_142a98e80 {
extern unsigned char DAT_145a6af34[];

void ActiveEffect_CheckTargetActorsOnly();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void SummonCreatureEffect_Instantiate();

void init_summonCreatureRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6af34, 18, SummonCreatureEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a98e80

// @f4 0x142a98ea0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a98eb0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6af64;
extern float DAT_145a6af68;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6af64 = fBS2HkScaleSC_f;
	DAT_145a6af68 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a98eb0

// @f4 0x142a98ed0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a98ee0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6af54;
extern float DAT_145a6af58;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6af54 = fHk2BSScaleSC;
	DAT_145a6af58 = fHk2BSScaleSC;
}
}   // namespace f4m_142a98ee0

// @f4 0x142bd6220
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd6230 {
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
void DestroyNiPtrArray_142bd6230() {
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
}   // namespace f4m_142bd6230

// @f4 0x142bd6280
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd6290 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd6290

// @f4 0x142bd6290
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd62a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd62a0

// @f4 0x142bd62a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd62b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd62b0

// @f4 0x142bd62b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd62c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd62c0

// @f4 0x142bd62c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd62d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd62d0

// @f4 0x142bd62d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd62e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bd62e0

// @f4 0x142bd62e0
// `dynamic atexit destructor for 'PlaceActorTagC''
namespace f4m_142bd62f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlaceActorTagC_f;
void BSFixedString_dtor(void *object);

void destroy_PlaceActorTagC() { BSFixedString_dtor(&PlaceActorTagC_f); }
}   // namespace f4m_142bd62f0

// @f4 0x142bd62f0
// `anonymous namespace'::`dynamic atexit destructor for 'sDefaultSummonEffectFactory''
namespace f4m_142bd6300 {
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142d32f68[];
extern void* sDefaultSummonEffectFactory_f;
void ITempEffectFactory_UnregisterFactory(unsigned char);

void* destroy_sDefaultSummonEffectFactory()
{
    sDefaultSummonEffectFactory_f = DAT_142d32f68;
    ITempEffectFactory_UnregisterFactory(0xb);
    sDefaultSummonEffectFactory_f = DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142bd6300
