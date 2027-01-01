#include "f4_common.h"
#include <cstring>
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include <type_traits>
#include "BSFixedString.h"
#include "NiExtraData.h"

// @f4 0x140171210
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140171220 {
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
}   // namespace f4m_140171220

// @f4 0x140171260
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140171270 {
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
}   // namespace f4m_140171270

// @f4 0x1401712d0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1401712e0 {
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
}   // namespace f4m_1401712e0

// @f4 0x140171330
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140171340 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140171340

// @f4 0x140171370
// RefAttachTechniqueInput::Clear   bgsattachtechniques.cpp:312
namespace f4m_140171380 {
struct SceneObject;

struct FixedString
{
    const char* text;
};

struct RefAttachTechniqueInput
{
    const void* methods;
    SceneObject* source;
    SceneObject* target;
    uint32_t state;
    void* attachment;
    void* attachmentNode;
    void* attachmentState;
    uint32_t attachmentFlags;
    FixedString attachPoint;
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void BSFixedString_ctor(FixedString* target, const char* text);
void BSFixedString_op_assign(FixedString* target, const FixedString* source);
void BSAttachTechniques_AttachTechniqueInput_Clear(RefAttachTechniqueInput* input);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*cleanup)());

void RefAttachTechniqueInput_Clear(RefAttachTechniqueInput* input)
{
    input->attachment = 0;
    input->attachmentNode = 0;
    input->attachmentState = 0;
    input->attachmentFlags = 0;

    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty);
    }

    BSFixedString_op_assign(&input->attachPoint, &DAT_1458d4170);
    BSAttachTechniques_AttachTechniqueInput_Clear(input);
}
}   // namespace f4m_140171380

// @f4 0x1401713e0
// BGSAttachTechniques::InitSDM   bgsattachtechniques.cpp:1204
namespace f4m_1401713f0 {
// The thread-local dword at TLS offset 0x9C0; the slot the guard swaps.
// src: reasoned name (etMemContextS is the .tls template slot)
extern "C" __declspec(thread) uint32_t etMemContextS;

// Saves the thread marker and replaces it for the object's lifetime.
// src: reasoned name (the engine's scoped thread value)
struct ScopedThreadValue {
    uint32_t saved;  // 0x00

    explicit ScopedThreadValue(uint32_t value)
    {
        uint32_t* address = &etMemContextS;
        saved = *address;
        *address = value;
    }

    ~ScopedThreadValue()
    {
        etMemContextS = saved;
    }
};

// The four class-family registrations, bound by address.
// src: traced callees (each installs a vtable and a factory)
extern "C" void BGSParticleArrayAttach_Instantiate();
extern "C" void BGSHavokGeometryAttach_Instantiate();
extern "C" void BGSNamedNodeAttach_Instantiate();
extern "C" void BGSMultiTechniqueAttach_Instantiate();

// Runs the four registrations under thread marker 0x5C.
// src: reasoned name (bootstrap of the particle/geometry/node/technique classes)
void BGSAttachTechniques_InitSDM()
{
    ScopedThreadValue guard(0x5c);

    BGSParticleArrayAttach_Instantiate();
    BGSHavokGeometryAttach_Instantiate();
    BGSNamedNodeAttach_Instantiate();
    BGSMultiTechniqueAttach_Instantiate();
}
}   // namespace f4m_1401713f0

// @f4 0x140171440
// BGSAttachTechniques::KillSDM   bgsattachtechniques.cpp:1214
namespace f4m_140171450 {
// src: reasoned name

void BGSMultiTechniqueAttach_Shutdown();
void* BSAttachTechniques_KillAll();

void* BGSAttachTechniques_KillSDM()
{
    BGSMultiTechniqueAttach_Shutdown();
    return BSAttachTechniques_KillAll();
}
}   // namespace f4m_140171450

// @f4 0x140171540
// BGSAttachTechniques::DetachItem   bgsattachtechniques.cpp:421
namespace f4m_140171550 {
extern "C" bool BGSAttachTechniquesUtil_ProcessAttachTechniques(void* input, void* functor);
extern "C" void ShadowSceneNode_RemoveObject(void* scene, void* node, bool b1, bool b2);
extern "C" bool BSFadeNode_AtomicUpdateGeomArray(void* node, bool force);

extern "C" char DAT_142c5a9b0;
extern "C" void* BSShaderManager_St;

struct Node
{
    void* vptr;
    char gap08[0x20];
    void* f28;
    char gap30[0xd4];
    unsigned __int64 flags108;
};

struct Holder
{
    char gap00[8];
    Node* f08;
    Node* f10;
};

struct IObj
{
    void** vptr;
};

inline void Call1e8(IObj* obj, void* arg)
{
    typedef void (__cdecl* Fn)(IObj*, void*);
    ((Fn)obj->vptr[0x1e8 / 8])(obj, arg);
}

inline void* Call30(IObj* obj)
{
    typedef void* (__cdecl* Fn)(IObj*);
    return ((Fn)obj->vptr[0x30 / 8])(obj);
}

inline bool Beam(Node* node)
{
    unsigned char low = (unsigned char)(node->flags108 >> 0xe);
    return (low & 1) != 0;
}

bool BGSAttachTechniques_DetachItem(Holder* holder)
{
    struct Functor { void* vptr; } functor;
    functor.vptr = &DAT_142c5a9b0;
    BGSAttachTechniquesUtil_ProcessAttachTechniques(holder, &functor);

    if (holder->f08 && holder->f10 && holder->f10->f28)
        Call1e8((IObj*)holder->f08, holder->f10);

    void* fade = (holder->f10 && Beam(holder->f10)) ? Call30((IObj*)holder->f10) : 0;

    void* scene = BSShaderManager_St;
    if (scene && fade)
        ShadowSceneNode_RemoveObject(scene, fade, true, true);

    if (holder->f08 && Beam(holder->f08))
    {
        void* node = Call30((IObj*)holder->f08);
        if (node)
            BSFadeNode_AtomicUpdateGeomArray(node, false);
    }
    return true;
}
}   // namespace f4m_140171550

// @f4 0x140171600
// BGSAttachTechniques::AddLightsAndAddonNodes   bgsattachtechniques.cpp:358
namespace f4m_140171610 {
extern unsigned __int64 BSShaderManager_St;

struct BSXFlags;
struct NiNode;
struct ShadowSceneNode;

extern "C" BSXFlags* BSXFlags_Find(void* apObject);
extern "C" bool TESObjectREFR_ShouldAttachLightsFor3D(void* apObject);
extern "C" void BSVisit_TraverseScenegraphAVObjects(void* apObject, void* apVisitor);
extern "C" void TESObjectREFR_AddAddonNodes(NiNode* apNode);
extern "C" void TESObjectREFR_AddMasterParticleAddonNodes(NiNode* apNode, bool aMaster);

// NiAVObject vtable: IsNode_2 is the fifth virtual (src: reasoned).
struct NiAVObject {
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual NiNode* IsNode_2() { return nullptr; }
};

struct BSXFlags {
    char pad0[0x18];
    int m_iValue;
};

struct AttachLightsVisitor {
    ShadowSceneNode** ppssn;
};

// BGSAttachTechniques::AddLightsAndAddonNodes  // src: PDB 1.10.155
void BGSAttachTechniques_AddLightsAndAddonNodes(NiAVObject* apAttaching)
{
    if (apAttaching == nullptr)
        return;

    bool bAddNodes = true;
    bool bAttachLights = true;
    BSXFlags* pFlags = BSXFlags_Find(apAttaching);
    if (pFlags != nullptr)
    {
        unsigned int value = (unsigned int)pFlags->m_iValue;
        bAttachLights = ((unsigned char)(value >> 0xb) & 1) != 0;
        bAddNodes = ((unsigned char)(value >> 4) & 1) != 0;
    }
    if (bAttachLights)
    {
        if (TESObjectREFR_ShouldAttachLightsFor3D(apAttaching))
        {
            ShadowSceneNode* pssn = (ShadowSceneNode*)BSShaderManager_St;
            if (pssn != nullptr)
            {
                AttachLightsVisitor visitor;
                visitor.ppssn = &pssn;
                BSVisit_TraverseScenegraphAVObjects(apAttaching, &visitor);
            }
        }
    }
    if (bAddNodes)
    {
        NiNode* pNode = apAttaching->IsNode_2();
        if (pNode != nullptr)
        {
            TESObjectREFR_AddAddonNodes(pNode);
            TESObjectREFR_AddMasterParticleAddonNodes(pNode, false);
        }
    }
}
}   // namespace f4m_140171610

// @f4 0x1401716b0
// BGSAttachTechniquesUtil::ConvertSpecialCharacters   bgsattachtechniques.cpp:58
namespace f4m_1401716c0 {
// src: PC_PDB_2019 0x1401716c0
namespace BGSAttachTechniquesUtil
{
void ConvertSpecialCharacters(const char* apInput, char* apOutput)
{
    size_t len = strlen(apInput);
    unsigned int outIdx = 0;
    for (unsigned int i = 0; i < len; ++i)
    {
        switch (apInput[i])
        {
        case ' ':
            apOutput[outIdx++] = '%';
            apOutput[outIdx++] = 'S';
            apOutput[outIdx++] = 'P';
            apOutput[outIdx++] = 'C';
            apOutput[outIdx++] = '%';
            break;
        case '[':
            apOutput[outIdx++] = '%';
            apOutput[outIdx++] = 'L';
            apOutput[outIdx++] = 'B';
            apOutput[outIdx++] = 'R';
            apOutput[outIdx++] = '%';
            break;
        case ']':
            apOutput[outIdx++] = '%';
            apOutput[outIdx++] = 'R';
            apOutput[outIdx++] = 'B';
            apOutput[outIdx++] = 'R';
            apOutput[outIdx++] = '%';
            break;
        default:
            apOutput[outIdx++] = apInput[i];
            break;
        }
    }
    apOutput[outIdx] = '\0';
}
}
}   // namespace f4m_1401716c0

// @f4 0x140171d10
// BGSParticleArrayAttach::Detach   bgsattachtechniques.cpp:664
namespace f4m_140171d20 {
// src: RTTI
class BGSParticleArrayAttach {
public:
    class ClearEmitterPolicy {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual void Finish();
    };
};

struct ParticleAttachmentContext {
    char base[0x10];
    void* emitterArray;
};

extern void BSVisit_TraverseScenegraphAVObjects_2(void*, BGSParticleArrayAttach::ClearEmitterPolicy**);

bool BGSParticleArrayAttach_Detach(BGSParticleArrayAttach*, ParticleAttachmentContext* context)
{
    BGSParticleArrayAttach::ClearEmitterPolicy policy;
    BGSParticleArrayAttach::ClearEmitterPolicy* active = &policy;
    BSVisit_TraverseScenegraphAVObjects_2(context->emitterArray, &active);
    active->Finish();
    return true;
}
}   // namespace f4m_140171d20

// @f4 0x140171f20
// BGSParticleArrayAttach::Instantiate   bgsattachtechniques.cpp:625
namespace f4m_140171f30 {
extern "C" void atexit_f(void* self);
extern "C" void BSFixedString_ctor(void* self, const char* str);
extern "C" void BSAttachTechniques_Register(void* a, void* b);

extern "C" uint32_t DAT_1458d44f8;
extern "C" void* technique_f;
extern "C" uint8_t tag_f;
extern "C" uint8_t Instantiate_2_destroy_technique;
extern "C" uint8_t Instantiate_2_destroy_tag;
extern "C" uint8_t DAT_142c5aa28;

extern "C" void BGSParticleArrayAttach_Instantiate()
{
    uint32_t flags = DAT_1458d44f8;
    if ((flags & 1) == 0) {
        DAT_1458d44f8 = flags | 1;
        technique_f = &DAT_142c5aa28;
        atexit_f(&Instantiate_2_destroy_technique);
        flags = DAT_1458d44f8;
    }
    if ((flags & 2) == 0) {
        DAT_1458d44f8 = flags | 2;
        BSFixedString_ctor(&tag_f, "PArrayOnHand");
        atexit_f(&Instantiate_2_destroy_tag);
    }
    BSAttachTechniques_Register(&tag_f, &technique_f);
}
}   // namespace f4m_140171f30

// @f4 0x140171fa0
// BGSHavokGeometryAttach::Attach   bgsattachtechniques.cpp:774
namespace f4m_140171fb0 {
namespace BGSHavokGeometryAttach
{
    struct AttachPolicy
    {
        virtual void unknown000();
    };
}

extern "C" void (*DAT_142c5aac0)(BGSHavokGeometryAttach::AttachPolicy* object);

void BGSHavokGeometryAttach_Attach(void* context)
{
    BGSHavokGeometryAttach::AttachPolicy policy;
    DAT_142c5aac0(&policy);
}
}   // namespace f4m_140171fb0

// @f4 0x140171fd0
// BGSHavokGeometryAttach::Detach   bgsattachtechniques.cpp:783
namespace f4m_140171fe0 {
extern const void* const DAT_142c5aad0[];
struct DetachPolicy_140171fe0 { const void* const* vtable; };
extern void (*DAT_142c5aad8)(DetachPolicy_140171fe0* p);
void RunDetachPolicy_140171fe0(void* self) { DetachPolicy_140171fe0 p; p.vtable = DAT_142c5aad0; DAT_142c5aad8(&p); }
}   // namespace f4m_140171fe0

// @f4 0x140172000
// BGSHavokGeometryAttach::Instantiate   bgsattachtechniques.cpp:745
namespace f4m_140172010 {
extern int DAT_1458d4510;
extern unsigned char DAT_142c5aae8[];
extern unsigned char tag_2[];
extern void* technique_2;
void* BSFixedString_ctor(void*, const char*);
void BSAttachTechniques_Register(void*, void*);
void* atexit_f(void (*)());
void Instantiate_2_destroy_tag_2();
void Instantiate_2_destroy_technique_2();

void BGSHavokGeometryAttach_Instantiate()
{
    if ((DAT_1458d4510 & 1) == 0)
    {
        DAT_1458d4510 = DAT_1458d4510 | 1;
        technique_2 = DAT_142c5aae8;
        atexit_f(Instantiate_2_destroy_technique_2);
    }
    if ((DAT_1458d4510 & 2) == 0)
    {
        DAT_1458d4510 = DAT_1458d4510 | 2;
        BSFixedString_ctor(tag_2, "HavokGeometry");
        atexit_f(Instantiate_2_destroy_tag_2);
    }
    BSAttachTechniques_Register(tag_2, &technique_2);
}
}   // namespace f4m_140172010

// @f4 0x140172090
// BGSNamedNodeAttach::Attach   bgsattachtechniques.cpp:927
namespace f4m_1401720a0 {
// src: RTTI
class BGSNamedNodeAttach
{
public:
    // src: RTTI
    class AttachPolicy
    {
    public:
        AttachPolicy() {}
        virtual void Unk00();
    };

    bool BGSNamedNodeAttach_Attach();
};

extern bool (*DAT_142c5ab40)(BGSNamedNodeAttach::AttachPolicy* policy); // runs the attach with the policy

// Virtual slot 1: runs the attach with the default policy.
bool BGSNamedNodeAttach::BGSNamedNodeAttach_Attach()
{
    AttachPolicy policy;
    return DAT_142c5ab40(&policy);
}
}   // namespace f4m_1401720a0

// @f4 0x1401720c0
// BGSNamedNodeAttach::Detach   bgsattachtechniques.cpp:936
namespace f4m_1401720d0 {
extern const void* const DAT_142c5ab50[];
struct DetachPolicy_1401720d0 { const void* const* vtable; };
extern void (*DAT_142c5ab58)(DetachPolicy_1401720d0* p);
void RunDetachPolicy_1401720d0(void* self) { DetachPolicy_1401720d0 p; p.vtable = DAT_142c5ab50; DAT_142c5ab58(&p); }
}   // namespace f4m_1401720d0

// @f4 0x1401720f0
// BGSNamedNodeAttach::Instantiate   bgsattachtechniques.cpp:900
namespace f4m_140172100 {
struct FixedString
{
    const char* data;
};

class BGSNamedNodeAttach
{
public:
    BGSNamedNodeAttach() {}
    virtual ~BGSNamedNodeAttach();
};

extern unsigned int DAT_1458d4528;
extern BGSNamedNodeAttach technique_3;
extern FixedString tag_3;

void Instantiate_2_destroy_technique_3();
void Instantiate_2_destroy_tag_3();
int atexit_f(void (*cleanup)());
void BSFixedString_ctor(FixedString* string, const char* text);
bool BSAttachTechniques_Register(const FixedString* name, BGSNamedNodeAttach* attachment);

bool BGSNamedNodeAttach_Instantiate()
{
    const unsigned int attachmentInitialized = 1;
    const unsigned int nameInitialized = 2;
    if (!(DAT_1458d4528 & attachmentInitialized))
    {
        DAT_1458d4528 |= attachmentInitialized;
        new (&technique_3) BGSNamedNodeAttach;
        atexit_f(Instantiate_2_destroy_technique_3);
    }

    if (!(DAT_1458d4528 & nameInitialized))
    {
        DAT_1458d4528 |= nameInitialized;
        BSFixedString_ctor(&tag_3, "NamedNode");
        atexit_f(Instantiate_2_destroy_tag_3);
    }

    return BSAttachTechniques_Register(&tag_3, &technique_3);
}
}   // namespace f4m_140172100

// @f4 0x140172180
// BGSMultiTechniqueAttach::Attach   bgsattachtechniques.cpp:1161
namespace f4m_140172190 {
// BGSMultiTechniqueAttach_Attach: BGSMultiTechniqueAttach, virtual function slot 1.
// Looks up the attach target through a policy object; when one is found, keeps stepping the
// technique list until BSTScatterTableKernel_SetAt accepts the target.

struct AttachArgs
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct AttachKey
{
    unsigned int value;
};

class BGSMultiTechniqueAttach
{
public:
    class AttachPolicy
    {
    public:
        virtual void Unk_00();

        void* unk08;
    };

    virtual void Unk_00();
    virtual bool BGSMultiTechniqueAttach_Attach(AttachArgs* a_args);

    void* unk08;
    struct TechniqueList
    {
        unsigned char pad00[0x20];
        void* unk20;
    } techniques;
};

extern void (*DAT_142c5abd0)(BGSMultiTechniqueAttach::AttachPolicy* a_policy, void** a_result, AttachArgs* a_args);
void BSCRC32_GenerateCRC(AttachKey* a_out, void* a_source, int a_flags);
bool BSTScatterTableKernel_SetAt(BGSMultiTechniqueAttach::TechniqueList* a_list, void* a_entry, unsigned int a_key,
                   void** a_source, void** a_result, bool* a_found);
void BSTScatterTableBase_Rehash(BGSMultiTechniqueAttach::TechniqueList* a_list);

bool BGSMultiTechniqueAttach::BGSMultiTechniqueAttach_Attach(AttachArgs* a_args)
{
    AttachArgs* args = a_args;
    AttachPolicy policy;
    void* result = 0;
    DAT_142c5abd0(&policy, &result, args);
    if (result != 0) {
        TechniqueList* list = &techniques;
        AttachKey key;
        BSCRC32_GenerateCRC(&key, args->unk10, 0);
        unsigned int keyValue = key.value;
        bool found;
        while (!BSTScatterTableKernel_SetAt(list, list->unk20, keyValue, &args->unk10, &result, &found)) {
            BSTScatterTableBase_Rehash(list);
        }
    }
    return result != 0;
}
}   // namespace f4m_140172190

// @f4 0x140172260
// BGSMultiTechniqueAttach::Detach   bgsattachtechniques.cpp:1178
namespace f4m_140172270 {
class NiAVObject {
public:
  void **methods;
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    long count = _InterlockedDecrement(&m_uiRefCount);
    if (count == 0) {
      typedef void (*DeleteFn)(NiAVObject *);
      reinterpret_cast<DeleteFn>(methods[1])(this);
    }
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  ~BSTArray();
  static void operator delete(void *apMem) {
    MemoryManager::Instance().Deallocate(apMem, false);
  }
};

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

namespace BSAttachTechniques {
struct AttachTechniqueInput {
  virtual ~AttachTechniqueInput();
  virtual void Clear();
  void *spRoot;
  NiPointer<NiAVObject> spAttaching;
  unsigned int uiAttachPoint;
};
class BSAttachTechnique {
public:
  virtual ~BSAttachTechnique();
};
} // namespace BSAttachTechniques

struct RefAttachTechniqueInput : public BSAttachTechniques::AttachTechniqueInput {
  virtual ~RefAttachTechniqueInput();
  virtual void Clear();
  void *pObject;
};

typedef BSTArray<NiPointer<NiAVObject> > AttachObjArray;

struct AttachObjKernel {
  struct Entry {
    NiPointer<NiAVObject> key;
    AttachObjArray *value;
    Entry *next;
  };
  struct AlwaysMatchFunctor {};
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  bool GetAt(const NiPointer<NiAVObject> &key, AttachObjArray *&value) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.m_pObject), 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key.m_pObject == key.m_pObject) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
struct AttachObjMapType {
  void *pad;
  AttachObjKernel kernel;
};
extern bool BSTScatterTableKernel_ConditionalRemoveAt(AttachObjKernel *self, AttachObjKernel::Entry *apTable, unsigned int auiHashValue,
                          const NiPointer<NiAVObject> &arKey, AttachObjKernel::AlwaysMatchFunctor &arFunctor);

class BGSMultiTechniqueAttach : public BSAttachTechniques::BSAttachTechnique {
public:
  struct __declspec(novtable) ActionPolicy {
    virtual ~ActionPolicy() {}
    virtual bool Process(AttachObjArray *&arpAttachObjsA, RefAttachTechniqueInput &arData) = 0;
  };
  struct DetachPolicy : ActionPolicy {
    virtual bool Process(AttachObjArray *&arpAttachObjsA, RefAttachTechniqueInput &arData);
  };
  virtual bool Detach(const BSAttachTechniques::AttachTechniqueInput &arData);
  AttachObjMapType AttachObjMap;
};

// src: PC_PDB_2019 0x140172270
bool BGSMultiTechniqueAttach::Detach(const BSAttachTechniques::AttachTechniqueInput &arData) {
  DetachPolicy policy;
  AttachObjArray *pattachObjsA = 0;
  AttachObjKernel &kernel = AttachObjMap.kernel;
  if (!kernel.GetAt(arData.spAttaching, pattachObjsA))
    return false;
  ActionPolicy &rPolicy = policy;
  bool bResult = rPolicy.Process(pattachObjsA, const_cast<RefAttachTechniqueInput &>(static_cast<const RefAttachTechniqueInput &>(arData)));
  if (bResult) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(arData.spAttaching.m_pObject), 0);
    AttachObjKernel::AlwaysMatchFunctor kFunctor;
    BSTScatterTableKernel_ConditionalRemoveAt(&kernel, kernel.entries, hash, arData.spAttaching, kFunctor);
  }
  delete pattachObjsA;
  return bResult;
}
}   // namespace f4m_140172270

// @f4 0x140172540
// <lambda_216db81f82f36cad4cb9d1061960c943>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140172550 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_216db81f_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140172550

// @f4 0x1401725c0
// <lambda_08eebf0ad63513cc9c2e7bd4b2b570fe>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401725d0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_08eebf0a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401725d0

// @f4 0x140172650
// <lambda_337daa4602a554b46d7caa0a5b723e78>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140172660 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_337daa46_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140172660

// @f4 0x1401726a0
// <lambda_337daa4602a554b46d7caa0a5b723e78>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401726b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_337daa46(ManagedObject* const& object)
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
}   // namespace f4m_1401726b0

// @f4 0x140172720
// <lambda_e5f51dd177207b3286d6514c857eec1b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140172730 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_e5f51dd1_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140172730

// @f4 0x140172740
// <lambda_e5f51dd177207b3286d6514c857eec1b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140172750 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e5f51dd1(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140172750

// @f4 0x140172820
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiA   bstscattertable.h:606
namespace f4m_140172830 {
// addr: 0x140172830
// src: public symbol name, PC_PDB_2019 0x140172830

class NiAVObject_140172830 {
public:
    virtual ~NiAVObject_140172830();
    virtual void DeleteThis();

    void DecRefCount() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class NiPointer_140172830 {
public:
    ~NiPointer_140172830() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiAVObject_140172830* m_pObject;
};

struct BSTArray_140172830;

struct ScatterEntry_140172830 {
    NiPointer_140172830 key;
    BSTArray_140172830* value;
    ScatterEntry_140172830* next;
};

struct AlwaysMatchFunctor_140172830 {
    bool operator()() { return true; }
};

struct ScatterKernel_140172830 {
    unsigned int pad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry_140172830* pTerminator;

    bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterEntry_140172830* apTable, unsigned int auiHashValue,
                       const NiPointer_140172830& arKey, AlwaysMatchFunctor_140172830& arFunctor);
};

// src: PC_PDB_2019 0x140172830
bool ScatterKernel_140172830::BSTScatterTableKernel_ConditionalRemoveAt(ScatterEntry_140172830* apTable,
                                            unsigned int auiHashValue,
                                            const NiPointer_140172830& arKey,
                                            AlwaysMatchFunctor_140172830& arFunctor)
{
    bool bRemoved = false;
    if (apTable) {
        ScatterEntry_140172830* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->next) {
            ScatterEntry_140172830* pPrev = 0;
            do {
                if (pEntry->key.m_pObject == arKey.m_pObject) {
                    bRemoved = arFunctor();
                    if (bRemoved) {
                        ScatterEntry_140172830* pNext = pEntry->next;
                        if (pNext == pTerminator) {
                            if (pPrev)
                                pPrev->next = pTerminator;
                            NiAVObject_140172830* pKeyObject = pEntry->key.m_pObject;
                            pEntry->next = 0;
                            if (pKeyObject) {
                                long count = _InterlockedDecrement(&pKeyObject->m_uiRefCount);
                                if (count == 0)
                                    pKeyObject->DeleteThis();
                            }
                        } else {
                            pEntry->next = 0;
                            pEntry->key.~NiPointer_140172830();
                            memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                            pNext->next = 0;
                        }
                        ++uiFree;
                    }
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->next;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}
}   // namespace f4m_140172830

// @f4 0x140172a50
// BGSKeywordForm::ForEachKeyword<BGSAttachTechniquesUtil::AttachTechniqueKeywordFinder>   bgskeywordform.h:64
namespace f4m_140172a60 {
extern "C" __declspec(dllimport) int __cdecl strncmp(const char*, const char*, size_t);

struct Cls_140172a60 {
    uint8_t unk00[0x10];
    void** unk10;
    uint32_t unk18;
};

struct Arg_140172a60 {
    uint8_t unk00[0x100];
    void* unk100;
    uint32_t unk108;
};

extern "C" void BGSKeywordForm_ForEachKeyword(Cls_140172a60* self, Arg_140172a60* arg)
{
    uint32_t i = 0;
    if (self->unk18 > 0) {
        do {
            void* item = self->unk10[i];
            void** vtbl = *reinterpret_cast<void***>(item);
            void* name = reinterpret_cast<void*(*)(void*)>(vtbl[0x3a])(item);
            if (name != nullptr) {
                if (strncmp(reinterpret_cast<const char*>(name), reinterpret_cast<const char*>(arg), arg->unk108) == 0) {
                    arg->unk100 = name;
                    i = self->unk18;
                }
            }
            ++i;
        } while (i < self->unk18);
    }
    void** vtbl2 = *reinterpret_cast<void***>(self);
    void* found = reinterpret_cast<void*(*)(void*)>(vtbl2[7])(self);
    if (found != nullptr) {
        void** vtbl3 = *reinterpret_cast<void***>(found);
        void* name2 = reinterpret_cast<void*(*)(void*)>(vtbl3[0x3a])(found);
        if (name2 != nullptr) {
            if (strncmp(reinterpret_cast<const char*>(name2), reinterpret_cast<const char*>(arg), arg->unk108) == 0) {
                arg->unk100 = name2;
            }
        }
    }
}
}   // namespace f4m_140172a60

// @f4 0x140172b80
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiAVO   bstscattertable.h:962
#pragma push_macro("MemoryManager_140172b90")
namespace f4m_140172b90 {
// addr: 0x140172b90
// src: reasoned from PC_PDB_2019 0x140172b90

#define MemoryManager_140172b90 MemoryManager

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager_140172b90 {
public:
    static MemoryManager_140172b90& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager_140172b90*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

class NiRefObject_140172b90 {
public:
    virtual ~NiRefObject_140172b90();
    virtual void DeleteThis();

    long DecRefCount() throw() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
        return count;
    }

    volatile long m_uiRefCount;
};

class NiAVObject_140172b90 : public NiRefObject_140172b90 {
};

template <class T>
class NiPointer_140172b90 {
public:
    ~NiPointer_140172b90() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

class BSTArrayNiAVObject_140172b90;

struct BSTScatterTableEntry_140172b90 {
    NiPointer_140172b90<NiAVObject_140172b90> key;
    BSTArrayNiAVObject_140172b90* value;
    BSTScatterTableEntry_140172b90* pNext;
};

class BSTScatterTableBase_140172b90 {
public:
    void BSTScatterTableBase_KillTable(void (*aFunctor)(const NiPointer_140172b90<NiAVObject_140172b90>&, BSTArrayNiAVObject_140172b90* const&), bool abFreeMemory);

    uint32_t pad00;                              // +0x00
    uint32_t uiSize;                             // +0x04
    uint32_t uiFree;                             // +0x08
    uint32_t uiLastFree;                         // +0x0c
    BSTScatterTableEntry_140172b90* pSentinel;   // +0x10
    uint64_t pad18;                              // +0x18
    BSTScatterTableEntry_140172b90* pTable;      // +0x20
};

// KillTable
void BSTScatterTableBase_140172b90::BSTScatterTableBase_KillTable(void (*aFunctor)(const NiPointer_140172b90<NiAVObject_140172b90>&, BSTArrayNiAVObject_140172b90* const&), bool abFreeMemory)
{
    BSTScatterTableEntry_140172b90* pEntry = pTable;
    if (pEntry) {
        uint32_t uiCount = uiSize;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                aFunctor(pEntry->key, pEntry->value);
                NiAVObject_140172b90* pObject = pEntry->key.m_pObject;
                pEntry->pNext = nullptr;
                if (pObject)
                    pObject->DecRefCount();
            }
            ++pEntry;
        }
        if (abFreeMemory) {
            BSTScatterTableEntry_140172b90* pOld = pTable;
            MemoryManager_140172b90::GetSingleton().Deallocate(pOld, false);
            uiSize = 0;
            pTable = nullptr;
        }
    } else {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace f4m_140172b90
#pragma pop_macro("MemoryManager_140172b90")

// @f4 0x140172d10
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiA   bstscattertable.h:438
namespace f4m_140172d20 {
struct RefTarget {
    void* vt;
    volatile long refCount;
};
struct ScatterKey {
    RefTarget* ptr;
    __forceinline ScatterKey(const ScatterKey& o) {
        ptr = o.ptr;
        RefTarget* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};
typedef void* ScatterVal;
struct ScatterEntry {
    ScatterKey key;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const ScatterKey& k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall BSTScatterTableKernel_GetNewEntry(void* table, ScatterEntry* entries);
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140172d20
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key.ptr == key.ptr) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, reinterpret_cast<uint64_t>(slot->key.ptr), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140172d20

// @f4 0x140172eb0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiAVO   bstscattertable.h:1058
namespace f4m_140172ec0 {
// BSTScatterTableBase_SetAtImpl: inserts a key/value pair into a lazily allocated pointer-keyed hash map.
// The key's pointer value is hashed (BSCRC32_GenerateCRC, seed 0), then BSTScatterTableKernel_SetAt stores the
// (ref-counted) key and the value cell into the bucket array at map+0x20; while the insert
// reports the table missing, BSTScatterTableBase_Rehash (re)allocates and rehashes the table and the
// insert is retried. The sixth insert argument is reserved and never read by the callee.

// Hash map owner: bucket capacity/counts live below +0x20, the bucket array at +0x20.
struct HashMapOwner
{
    char reserved[0x20];
    void* entries; // bucket array, grown in place by BSTScatterTableBase_Rehash
};

void BSCRC32_GenerateCRC(unsigned int* out, void* value, unsigned int seed);
bool BSTScatterTableKernel_SetAt(HashMapOwner* map, void* entries, unsigned int hash, void** key, void** valueCell, void* reserved);
void BSTScatterTableBase_Rehash(HashMapOwner* map);

bool BSTScatterTableBase_SetAtImpl(HashMapOwner* map, void** key, void** valueCell, void* reserved)
{
    unsigned int hashRaw;
    BSCRC32_GenerateCRC(&hashRaw, *key, 0);
    unsigned int hash = hashRaw;
    bool ok = BSTScatterTableKernel_SetAt(map, map->entries, hash, key, valueCell, reserved);
    while (!ok)
    {
        BSTScatterTableBase_Rehash(map);
        ok = BSTScatterTableKernel_SetAt(map, map->entries, hash, key, valueCell, reserved);
    }
    return ok;
}
}   // namespace f4m_140172ec0

// @f4 0x1401731f0
// BSVisit::TraverseScenegraphAVObjects<<lambda_588fdbb5bb064797202acd47243c5d9e> >   bsnodevisitation.h:431
namespace f4m_140173200 {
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

int lambda_588fdbb5_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_588fdbb5_op_call(visitor, node);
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
}   // namespace f4m_140173200

// @f4 0x1401732c0
// BSVisit::TraverseScenegraphAVObjects<BGSParticleArrayAttach::AttachNodeVisitor>   bsnodevisitation.h:394
namespace f4m_1401732d0 {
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

int BGSParticleArrayAttach_AttachNodeVisitor_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_3(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = BGSParticleArrayAttach_AttachNodeVisitor_op_call(visitor, node);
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
}   // namespace f4m_1401732d0

// @f4 0x140173390
// BSVisit::TraverseScenegraphAVObjects<BGSParticleArrayAttach::EmitterVisitor>   bsnodevisitation.h:394
namespace f4m_1401733a0 {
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

int BGSParticleArrayAttach_EmitterVisitor_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_2(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = BGSParticleArrayAttach_EmitterVisitor_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_2(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401733a0

// @f4 0x140173750
// BGSAttachTechniquesUtil::AttachTechniqueKeywordFinder::AttachTechniqueKeywordFinder   bgsattachtechniques.cpp:110
namespace f4m_140173760 {
void BGSAttachTechniquesUtil_AttachTechniqueKeywordFinder_SetName(void* apThis);

void* BGSAttachTechniquesUtil_AttachTechniqueKeywordFinder_ctor(void* apThis)
{
	BGSAttachTechniquesUtil_AttachTechniqueKeywordFinder_SetName(apThis);
	return apThis;
}
}   // namespace f4m_140173760

// @f4 0x140173800
// BGSParticleArrayAttach::CollectEmitterPolicy::CollectEmitterPolicy
namespace f4m_140173810 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BGSParticleArrayAttach {
// Collects the particle emitters of an attached array.  src: RTTI (vtable name); layout src: reasoned
class CollectEmitterPolicy {
public:
    CollectEmitterPolicy();
    virtual ~CollectEmitterPolicy();

    BSTArray emitters;
};

// src: RTTI (vtable name)
CollectEmitterPolicy::CollectEmitterPolicy()
{
}
}
}   // namespace f4m_140173810

// @f4 0x140173cf0
// BGSMultiTechniqueAttach::~BGSMultiTechniqueAttach
namespace f4m_140173d00 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BGSMultiTechniqueAttach_dtor();
};

void BSTScatterTableBase_dtor(Member* member);
void BSAttachTechniques_BSAttachTechnique_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BGSMultiTechniqueAttach_dtor()
{
    BSTScatterTableBase_dtor(&member);
    BSAttachTechniques_BSAttachTechnique_dtor(this);
}
}   // namespace f4m_140173d00

// @f4 0x140173f30
// BGSParticleArrayAttach::AttachNodeVisitor::operator()   bgsattachtechniques.cpp:591
namespace f4m_140173f40 {
namespace BSVisit {
enum BSVisitControl {
    BSVisitControl_Continue = 0,
    BSVisitControl_Stop = 1
};
}

class NiAVObject {
public:
    uint64_t vtable;
    uint64_t unk08;
    uint64_t name;
};

class BSPSysArrayEmitter;
void* BSPSysArrayEmitter_Add(BSPSysArrayEmitter* emitter, NiAVObject* obj);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Find(const T& item) const {
        uint32_t count = size;
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < count && found == 0xFFFFFFFFu; ++i) {
            if (static_cast<const T*>(data)[i] == item) {
                found = i;
            }
        }
        return found;
    }

    T& operator[](uint32_t index) {
        return static_cast<T*>(data)[index];
    }
};

extern BSTArray<uint64_t, BSTArrayHeapAllocator> BGSParticleArrayAttach_ExcludeListA;

class BGSParticleArrayAttach {
public:
    struct CollectEmitterPolicy {
        uint64_t unk00;
        BSTArray<BSPSysArrayEmitter*, BSTArrayHeapAllocator> emitters;
    };

    class AttachNodeVisitor {
    public:
        CollectEmitterPolicy* pPolicy;

        BSVisit::BSVisitControl operator()(NiAVObject* apObject);
    };
};

// src: PC_PDB_2019 0x140173f40
BSVisit::BSVisitControl BGSParticleArrayAttach::AttachNodeVisitor::operator()(NiAVObject* apObject) {
    if (apObject) {
        uint32_t index = BGSParticleArrayAttach_ExcludeListA.Find(apObject->name);
        if (index >= BGSParticleArrayAttach_ExcludeListA.size) {
            for (uint32_t i = 0; i < pPolicy->emitters.size; ++i) {
                BSPSysArrayEmitter_Add(pPolicy->emitters[i], apObject);
            }
        }
    }
    return BSVisit::BSVisitControl_Continue;
}
}   // namespace f4m_140173f40

// @f4 0x140173fd0
// BGSAttachTechniquesUtil::AttachTechniqueKeywordFinder::operator()   bgsattachtechniques.cpp:144
namespace f4m_140173fe0 {
typedef uint64_t (*MemberCallback140173fe0_13)(uint64_t);

uint32_t BGSAttachTechniquesUtil_AttachTechniqueKeywordFinder_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult191 = (*reinterpret_cast<const MemberCallback140173fe0_13*>(value101 + 0x1d0))(arg2);
    if (!(callResult191 == 0)) {
        const uint32_t value331 = *reinterpret_cast<const uint32_t*>(arg1 + 0x108);
        const uint32_t callResult461 = static_cast<uint32_t>(strncmp(reinterpret_cast<const char*>(callResult191), reinterpret_cast<const char*>(arg1), static_cast<size_t>(value331)));
        if (!(callResult461 != 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x100) = callResult191;
            return callResult461;
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace f4m_140173fe0

// @f4 0x140174030
// BGSAttachTechniquesUtil::AttachTechniquesFunctor::operator()   bgsattachtechniques.cpp:184
namespace f4m_140174040 {
// The object asked; only the slot called here is named.
class Target_140174040
{
public:
	virtual void Slot00();  // 00
	virtual bool Slot01();  // 08
};

// Stand-in for BGSAttachTechniquesUtil::AttachTechniquesFunctor (the pack names this function as its virtual slot 1).
class AttachTechniquesFunctor_140174040
{
public:
	bool BGSAttachTechniquesUtil_AttachTechniquesFunctor_op_call(void* a_first, Target_140174040* a_target);
};

// Asks the target's slot 1, false when there is none.
bool AttachTechniquesFunctor_140174040::BGSAttachTechniquesUtil_AttachTechniquesFunctor_op_call(void* a_first, Target_140174040* a_target)
{
	if (a_target)
		return a_target->Slot01();
	return false;
}
}   // namespace f4m_140174040

// @f4 0x140174050
// BGSAttachTechniquesUtil::DetachTechniquesFunctor::operator()   bgsattachtechniques.cpp:204
namespace f4m_140174060 {
// The object asked; only the slot called here is named.
class Target_140174060
{
public:
	virtual void Slot00();  // 00
	virtual void Slot01();  // 08
	virtual bool Slot02();  // 10
};

// Stand-in for BGSAttachTechniquesUtil::DetachTechniquesFunctor (the pack names this function as its virtual slot 1).
class DetachTechniquesFunctor_140174060
{
public:
	bool BGSAttachTechniquesUtil_DetachTechniquesFunctor_op_call(void* a_first, Target_140174060* a_target);
};

// Asks the target's slot 2, false when there is none.
bool DetachTechniquesFunctor_140174060::BGSAttachTechniquesUtil_DetachTechniquesFunctor_op_call(void* a_first, Target_140174060* a_target)
{
	if (a_target)
		return a_target->Slot02();
	return false;
}
}   // namespace f4m_140174060

// @f4 0x140174070
// BGSParticleArrayAttach::EmitterVisitor::operator()   bgsattachtechniques.cpp:555
namespace f4m_140174080 {
struct NiRTTI { const char* name; const NiRTTI* parent; };
extern NiRTTI NiParticleSystem_ms_RTTI;
extern NiRTTI BSPSysArrayEmitter_ms_RTTI;
struct NiAVObject
{
    virtual void v0();
    virtual void v1();
    virtual const NiRTTI* GetRTTI() const;
    char unk08[0x168];
    struct Node { Node* next; void* unk08; NiAVObject* obj; };
    Node* m_list;
};
struct EmitterPolicy
{
    virtual void v0();
    virtual void Attach(NiAVObject* o);
};
struct EmitterVisitor
{
    EmitterPolicy* pPolicy;
    int BGSParticleArrayAttach_EmitterVisitor_op_call(NiAVObject* apObject);
};
// src: PC_PDB_2019 0x140174080
int EmitterVisitor::BGSParticleArrayAttach_EmitterVisitor_op_call(NiAVObject* apObject)
{
    if (apObject)
    {
        for (const NiRTTI* r = apObject->GetRTTI(); r; r = r->parent)
        {
            if (r == &NiParticleSystem_ms_RTTI)
            {
                for (NiAVObject::Node* n = apObject->m_list; n;)
                {
                    NiAVObject** pp = &n->obj;
                    n = n->next;
                    NiAVObject* o = *pp;
                    if (o)
                    {
                        for (const NiRTTI* q = o->GetRTTI(); q; q = q->parent)
                        {
                            if (q == &BSPSysArrayEmitter_ms_RTTI)
                            {
                                pPolicy->Attach(o);
                                break;
                            }
                        }
                    }
                }
                return 0;
            }
        }
    }
    return 0;
}
}   // namespace f4m_140174080

// @f4 0x140174140
// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_140174150 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTArray_dtor_2(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSTArray_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSTArray_dtor_2(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140174150

// @f4 0x1401741a0
// BSTScatterTableEntry<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1401741b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	NiRefObject* p0;
	char pad08[0x8];
	unsigned __int64 u10;
};


Object* BSTScatterTableEntry_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->u10 = 0;
	if (NiRefObject* p0 = apThis->p0)
	{
		if (_InterlockedDecrement(&p0->m_uiRefCount) == 0)
			p0->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1401741b0

// @f4 0x140174270
// NiPointer<NiAVObject>::`scalar deleting destructor'
namespace f4m_140174280 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140174280

// @f4 0x1401742e0
// BGSHavokGeometryAttach::ActionPolicy::`scalar deleting destructor'
namespace f4m_1401742f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5aaa0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSHavokGeometryAttach_ActionPolicy_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5aaa0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401742f0

// @f4 0x140174330
// BGSMultiTechniqueAttach::ActionPolicy::`scalar deleting destructor'
namespace f4m_140174340 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5abb0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSMultiTechniqueAttach_ActionPolicy_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5abb0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140174340

// @f4 0x140174380
// BGSNamedNodeAttach::ActionPolicy::`scalar deleting destructor'
namespace f4m_140174390 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5ab20;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSNamedNodeAttach_ActionPolicy_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5ab20;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140174390

// @f4 0x1401743d0
// BGSHavokGeometryAttach::AttachPolicy::`scalar deleting destructor'
namespace f4m_1401743e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5aaa0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSHavokGeometryAttach_AttachPolicy_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5aaa0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401743e0

// @f4 0x140174420
// BGSMultiTechniqueAttach::AttachPolicy::`scalar deleting destructor'
namespace f4m_140174430 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

namespace BGSMultiTechniqueAttach
{
    class ActionPolicy
    {
    public:
        virtual ~ActionPolicy() {}
        ActionPolicy* BGSMultiTechniqueAttach_AttachPolicy_scalar_deleting_destructor(uint32_t deleteFlags);
    };
}

BGSMultiTechniqueAttach::ActionPolicy* BGSMultiTechniqueAttach::ActionPolicy::BGSMultiTechniqueAttach_AttachPolicy_scalar_deleting_destructor(uint32_t deleteFlags)
{
    this->ActionPolicy::~ActionPolicy();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140174430

// @f4 0x140174470
// BGSNamedNodeAttach::AttachPolicy::`scalar deleting destructor'
namespace f4m_140174480 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5ab20;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSNamedNodeAttach_AttachPolicy_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5ab20;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140174480

// @f4 0x1401744c0
// BGSAttachTechniquesUtil::AttachTechniquesFunctor::`scalar deleting destructor'
namespace f4m_1401744d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class BGSAttachTechniquesUtil
{
public:
    class ProcessTechniquesFunctor
    {
    public:
        virtual ~ProcessTechniquesFunctor() {}
        virtual bool Process();
    };

    class AttachTechniquesFunctor : public ProcessTechniquesFunctor
    {
    };
};

BGSAttachTechniquesUtil::AttachTechniquesFunctor* BGSAttachTechniquesUtil_AttachTechniquesFunctor_scalar_deleting_destructor(
    BGSAttachTechniquesUtil::AttachTechniquesFunctor* functor, unsigned int flags)
{
    functor->BGSAttachTechniquesUtil::ProcessTechniquesFunctor::~ProcessTechniquesFunctor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, functor, false);
    }
    return functor;
}
}   // namespace f4m_1401744d0

// @f4 0x140174510
// BGSHavokGeometryAttach::`scalar deleting destructor'
namespace f4m_140174520 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSAttachTechniques_BSAttachTechnique_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSHavokGeometryAttach_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSAttachTechniques_BSAttachTechnique_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140174520

// @f4 0x140174570
// BGSMultiTechniqueAttach::`scalar deleting destructor'
namespace f4m_140174580 {
extern "C" void BSTScatterTableBase_dtor(void *holder);
extern "C" void BSAttachTechniques_BSAttachTechnique_dtor(void *self);
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *item, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

// Stand-in for the object this unit builds: its two parts are set up by the calls below, so no table of its own here.
// src: reasoned name - it registers itself with the same pool and the same mode bit as BSExtraData does.
struct ExtraDataStub
{
    ExtraDataStub(unsigned int mode);
};

// Builds the object and its two parts; mode bit 0 also registers it with the pool.
ExtraDataStub::ExtraDataStub(unsigned int mode)
{
    BSTScatterTableBase_dtor((char *)this + 0x10);
    BSAttachTechniques_BSAttachTechnique_dtor(this);

    if (mode & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_140174580

// @f4 0x1401745e0
// BGSNamedNodeAttach::`scalar deleting destructor'
namespace f4m_1401745f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSAttachTechniques_BSAttachTechnique_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSNamedNodeAttach_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSAttachTechniques_BSAttachTechnique_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401745f0

// @f4 0x140174640
// BGSParticleArrayAttach::`scalar deleting destructor'
namespace f4m_140174650 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSAttachTechniques_BSAttachTechnique_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSParticleArrayAttach_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSAttachTechniques_BSAttachTechnique_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140174650

// @f4 0x1401746a0
// BSAttachTechniques::BSAttachTechnique::`scalar deleting destructor'
namespace f4m_1401746b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSAttachTechniques_BSAttachTechnique_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSAttachTechniques_BSAttachTechnique_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSAttachTechniques_BSAttachTechnique_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401746b0

// @f4 0x140174700
// BGSParticleArrayAttach::ClearEmitterPolicy::`scalar deleting destructor'
namespace f4m_140174710 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5a9c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSParticleArrayAttach_ClearEmitterPolicy_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5a9c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140174710

// @f4 0x140174750
// BGSParticleArrayAttach::CollectEmitterPolicy::`scalar deleting destructor'
namespace f4m_140174760 {
namespace CollectEmitterPolicy
{
    class BGSParticleArrayAttach;
}

struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BGSParticleArrayAttach_CollectEmitterPolicy_dtor(CollectEmitterPolicy::BGSParticleArrayAttach* attachment);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CollectEmitterPolicy::BGSParticleArrayAttach* BGSParticleArrayAttach_CollectEmitterPolicy_scalar_deleting_destructor(
    CollectEmitterPolicy::BGSParticleArrayAttach* attachment, uint32_t deleteFlags)
{
    BGSParticleArrayAttach_CollectEmitterPolicy_dtor(attachment);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, attachment, false);
    }
    return attachment;
}
}   // namespace f4m_140174760

// @f4 0x1401747b0
// BGSHavokGeometryAttach::DetachPolicy::`scalar deleting destructor'
namespace f4m_1401747c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5aaa0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSHavokGeometryAttach_DetachPolicy_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5aaa0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401747c0

// @f4 0x140174800
// BGSMultiTechniqueAttach::DetachPolicy::`scalar deleting destructor'
namespace f4m_140174810 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5abb0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSMultiTechniqueAttach_DetachPolicy_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5abb0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140174810

// @f4 0x140174850
// BGSNamedNodeAttach::DetachPolicy::`scalar deleting destructor'
namespace f4m_140174860 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5ab20;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSNamedNodeAttach_DetachPolicy_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5ab20;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140174860

// @f4 0x1401748a0
// BGSAttachTechniquesUtil::DetachTechniquesFunctor::`scalar deleting destructor'
namespace f4m_1401748b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5a980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSAttachTechniquesUtil_DetachTechniquesFunctor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5a980;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401748b0

// @f4 0x1401748f0
// BGSParticleArrayAttach::EmitterPolicy::`scalar deleting destructor'
namespace f4m_140174900 {
struct MemoryManager;

struct EmitterPolicy
{
    const void* dispatch;
};

extern const void* const DAT_142c5a9c8[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

EmitterPolicy* BGSParticleArrayAttach_EmitterPolicy_scalar_deleting_destructor(EmitterPolicy* policy, uint32_t deletionFlags)
{
    policy->dispatch = DAT_142c5a9c8;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, policy, false);
    }
    return policy;
}
}   // namespace f4m_140174900

// @f4 0x140174940
// BGSAttachTechniquesUtil::ProcessTechniquesFunctor::`scalar deleting destructor'
namespace f4m_140174950 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5a980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSAttachTechniquesUtil_ProcessTechniquesFunctor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5a980;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140174950

// @f4 0x140174bc0
// BGSMultiTechniqueAttach::AttachUnmoved   bgsattachtechniques.cpp:1027
namespace f4m_140174bd0 {
struct Element
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
};

class VirtualObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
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
    virtual void unknown1d0(Element* element, bool flag);
};

struct SearchContext
{
    uint8_t unknown000[0x8];
    VirtualObject* object;
    uint64_t unknown010;
};

struct ElementArray
{
    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BGSMultiTechniqueAttach_AttachUnmoved(ElementArray* object, SearchContext* context)
{
    Element** current = object->count == 0 ? 0 : object->items;
    Element** end = object->count == 0 ? 0 : object->items + object->count;
    for (; current != end; ++current)
    {
        Element* element = *current;
        if (element != 0)
        {
            if (element->unknown028 == context->unknown010)
            {
                context->object->unknown1d0(element, true);
            }
        }
    }
}
}   // namespace f4m_140174bd0

// @f4 0x140175050
// BGSNamedNodeAttach::GetNodeFromSuffix   bgsattachtechniques.cpp:807
namespace f4m_140175060 {
// Tells whether the sub-object holds a resolvable resource.  src: reasoned name
extern "C" int32_t BSFixedString_QLength(void* resource);
// Finds the object for the resource.  src: reasoned name
extern "C" void* BSUtilities_GetObjectByName(void* owner, void* resource, bool lookup, bool create);

// The resource state carried at 0x40.  src: reasoned name
struct ResourceState {
    uint8_t bytes[0x10];
};

struct Object;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct ObjectVTable {
    void* pad000[0x20 / 8];
    void* (*acquire)(Object*);  // 0x20
};

// The object returned by the lookup.  src: reasoned name
struct Object {
    ObjectVTable* vtable;  // 0x00
};

// The owner of the resource.  src: reasoned name
struct Owner {
    uint8_t pad000[0x08];
    void* resourceOwner;  // 0x08
    uint8_t pad010[0x30];
    ResourceState state;  // 0x40
};

// Resolves the object for the owner's state and acquires it.  src: reasoned name
void* BGSNamedNodeAttach_GetNodeFromSuffix(Owner* self)
{
    if (BSFixedString_QLength(&self->state) != 0) {
        bool flag = true;
        Object* object = (Object*)BSUtilities_GetObjectByName(self->resourceOwner, &self->state, flag, flag);
        if (object != NULL)
            return object->vtable->acquire(object);
        return self->resourceOwner;
    }

    return NULL;
}
}   // namespace f4m_140175060

// @f4 0x1401750d0
// BSFlattenedBoneRef::GetWorldTransform   bsflattenedbonetree.h:799
namespace f4m_1401750e0 {
extern "C" char NiTransform_IDENTITY;

struct Entry
{
    char pad000[0x88];
    void* m_p88;
};

struct Owner
{
    char pad000[0x148];
    char* m_pTable;
};

struct Self
{
    Owner* m_p0;
    int m_iIndex;
};

char* BSFlattenedBoneRef_GetWorldTransform(Self* self)
{
    Owner* p = self->m_p0;
    if (p != NULL)
    {
        int index = self->m_iIndex;
        if (index >= 0)
        {
            Entry* e = (Entry*)(p->m_pTable + (long long)index * 0xA0);
            return e->m_p88 != NULL ? (char*)e->m_p88 + 0x70 : (char*)e + 0x40;
        }
        return (char*)p + 0x70;
    }
    return &NiTransform_IDENTITY;
}
}   // namespace f4m_1401750e0

// @f4 0x1401751b0
// BGSMultiTechniqueAttach::Instantiate   bgsattachtechniques.cpp:955
namespace f4m_1401751c0 {
extern int DAT_1458d4554;
extern int DAT_1458d4570;
extern unsigned char DAT_142c5abf8[];
extern unsigned char DAT_1436d8054[];
extern unsigned char kBGSMultiTechniqueAttachTag_f[];
extern void* DAT_1458d4538;
extern void* DAT_1458d454c;
extern void* DAT_1458d4558;
extern void* DAT_1458d4568;
void BSAttachTechniques_Register(void*, void*);
void* atexit_f(void (*)());
void Instantiate_2_destroy_technique_4();

void BGSMultiTechniqueAttach_Instantiate()
{
    if ((DAT_1458d4570 & 1) == 0)
    {
        DAT_1458d4570 = DAT_1458d4570 | 1;
        DAT_1458d454c = 0;
        DAT_1458d4538 = DAT_142c5abf8;
        DAT_1458d4554 = 0;
        DAT_1458d4568 = 0;
        DAT_1458d4558 = DAT_1436d8054;
        atexit_f(Instantiate_2_destroy_technique_4);
    }
    BSAttachTechniques_Register(kBGSMultiTechniqueAttachTag_f, &DAT_1458d4538);
}
}   // namespace f4m_1401751c0

// @f4 0x140175220
// BGSMultiTechniqueAttach::IsValidMultiAttach   bgsattachtechniques.cpp:979
namespace f4m_140175230 {
// src: PC_PDB_2019 0x140175230
// BGSMultiTechniqueAttach::IsValidMultiAttach
//
// A multi attach is valid when the parent node of the object being attached
// carries the attach tag with value 1 and every child under that parent also
// carries the tag.

class BSFixedString;
class NiNode;

class NiObjectNET {
public:
    virtual void unk00();
    virtual void unk08();
    NiExtraData* GetExtraData(const BSFixedString& arName) const;
};

class NiAVObject : public NiObjectNET {
public:
    virtual void unk10();
    virtual void unk18();
    virtual NiNode* GetNiNode();   // +0x20
};

class NiIntegerExtraData : public NiExtraData {
public:
    int value;   // +0x18
};

class NiNode : public NiAVObject {
public:
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    NiNode* parent;      // +0x28
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    NiAVObject** children;   // +0x128
    uint16_t maxChildren;    // +0x130
    uint16_t childCount;     // +0x132
};

struct RefAttachTechniqueInput {
    void* unk00;             // +0x00
    void* unk08;             // +0x08
    NiAVObject* object;      // +0x10
    uint32_t attach;         // +0x18
    uint32_t unk1c;          // +0x1c
};

extern BSFixedString attachTag_f;

class BGSMultiTechniqueAttach {
public:
    static bool IsValidMultiAttach(RefAttachTechniqueInput& arData);
};

bool BGSMultiTechniqueAttach::IsValidMultiAttach(RefAttachTechniqueInput& arData)
{
    NiAVObject* pObject = arData.object;
    NiNode* pParent = pObject ? pObject->GetNiNode() : nullptr;
    bool bValid = pParent != nullptr;
    if (pParent)
    {
        NiIntegerExtraData* pExtra = (NiIntegerExtraData*)pParent->GetExtraData(attachTag_f);
        if (pExtra->value != 1)
            bValid = false;
        for (uint32_t i = 0; bValid && i < pParent->childCount; ++i)
        {
            NiAVObject* pChild = pParent->children[i];
            if (pChild)
            {
                if (!pChild->GetExtraData(attachTag_f))
                    bValid = false;
            }
        }
    }
    return bValid;
}
}   // namespace f4m_140175230

// @f4 0x140175610
// BGSHavokGeometryAttach::AttachPolicy::Process   bgsattachtechniques.cpp:704
namespace f4m_140175620 {
uint64_t bhkWorld_AddObjects(uint64_t, uint64_t, uint8_t, uint32_t, uint32_t, uint8_t, uint64_t);

uint8_t BGSHavokGeometryAttach_AttachPolicy_Process(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        bhkWorld_AddObjects(value1, value3, 1, 0, value2, 0, 0);
        return 1;
    }
    return 0;
}
}   // namespace f4m_140175620

// @f4 0x140175650
// BGSMultiTechniqueAttach::AttachPolicy::Process   bgsattachtechniques.cpp:1084
namespace f4m_140175660 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct OwnerInfo;
struct OwnerObj {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual OwnerInfo* GetInfo();
};
struct SourceT { void* f0; void* f8; OwnerObj* owner; };

bool BGSMultiTechniqueAttach_IsValidMultiAttach(void* src);
void BSTArrayHeapAllocator_ctor(void* p);
void BSTArrayBase_ctor(void* p);
void BGSMultiTechniqueAttach_PerformMultiAttach(void* obj, void* src);
void BGSMultiTechniqueAttach_AttachUnmoved(void* obj, void* src);

bool BGSMultiTechniqueAttach_AttachPolicy_Process(void* ctx, void** out, SourceT* src)
{
    if (BGSMultiTechniqueAttach_IsValidMultiAttach(src)) {
        void* obj = HeapAllocate(0x18);
        if (obj) {
            BSTArrayHeapAllocator_ctor(obj);
            BSTArrayBase_ctor((char*)obj + 0x10);
        } else {
            obj = 0;
        }
        *out = obj;
        BGSMultiTechniqueAttach_PerformMultiAttach(obj, src);
        BGSMultiTechniqueAttach_AttachUnmoved(*out, src);
    }
    OwnerInfo* info = src->owner->GetInfo();
    return *(uint16_t*)((char*)info + 0x134) == 0;
}
}   // namespace f4m_140175660

// @f4 0x140175710
// BGSNamedNodeAttach::AttachPolicy::Process   bgsattachtechniques.cpp:851
namespace f4m_140175720 {
struct NiAVObject {  // src: RTTI
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual NiAVObject* IsNode() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void AttachChild(NiAVObject* child, bool firstAvail) = 0;
};

uint32_t BSFixedString_QLength(const BSFixedString* str);
NiAVObject* BSUtilities_GetObjectByName(NiAVObject* root, const BSFixedString* name, bool recursive, bool check);
void BSShaderUtil_InvalidateRenderPasses(NiAVObject* obj);

struct AttachContext {  // src: reasoned
    uint64_t unk00;
    NiAVObject* rootNode;
    NiAVObject* childNode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSFixedString nodeName;
};

namespace AttachPolicy {
    class BGSNamedNodeAttach {  // src: RTTI
    public:
        virtual void v00() {}
        virtual bool BGSNamedNodeAttach_AttachPolicy_Process(const AttachContext& ctx);  // src: RTTI
    };

    bool BGSNamedNodeAttach::BGSNamedNodeAttach_AttachPolicy_Process(const AttachContext& ctx) {
        if (BSFixedString_QLength(&ctx.nodeName)) {
            NiAVObject* found = BSUtilities_GetObjectByName(ctx.rootNode, &ctx.nodeName, true, true);
            NiAVObject* targetNode = found ? found->IsNode() : ctx.rootNode;
            if (targetNode) {
                NiAVObject* child = ctx.childNode;
                targetNode->AttachChild(child, true);
                BSShaderUtil_InvalidateRenderPasses(child);
                return true;
            }
        }
        return false;
    }
}
}   // namespace f4m_140175720

// @f4 0x140175790
// BGSParticleArrayAttach::ClearEmitterPolicy::Process   bgsattachtechniques.cpp:529
namespace f4m_1401757a0 {
void BSPSysArrayEmitter_ClearAll(void*, void*);

void BGSParticleArrayAttach_ClearEmitterPolicy_Process(void* first, void* second)
{
    BSPSysArrayEmitter_ClearAll(second, second);
}
}   // namespace f4m_1401757a0

// @f4 0x1401757a0
// BGSParticleArrayAttach::CollectEmitterPolicy::Process   bgsattachtechniques.cpp:514
namespace f4m_1401757b0 {
struct ParticleEmitter;

template <class T>
struct EmitterArray_1401757b0 : public BSTArrayHeapAllocator
{
    uint32_t push_back(const T& value)
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xffffffff)
            new ((T*)data + index) T(value);
        return index;
    }

    BSTArrayBase base;      // 0x10
};

// BGSParticleArrayAttach::CollectEmitterPolicy, virtual function slot 1 (src: vtable).
struct CollectEmitterPolicy_1401757b0
{
    void* vtable;                                       // 0x00
    EmitterArray_1401757b0<ParticleEmitter*> emitters;  // 0x08
};

void BGSParticleArrayAttach_CollectEmitterPolicy_Process(CollectEmitterPolicy_1401757b0* policy, ParticleEmitter* emitter)
{
    policy->emitters.push_back(emitter);
}
}   // namespace f4m_1401757b0

// @f4 0x140175800
// BGSHavokGeometryAttach::DetachPolicy::Process   bgsattachtechniques.cpp:726
namespace f4m_140175810 {
struct Attached_140175810
{
    char pad00[0x10];
    void* node;             // 0x10
    char pad18[0x30 - 0x18];
    void* geometry;         // 0x30
};

void bhkWorld_RemoveObjects(void* node, bool flag, void* extra) throw();

namespace BGSHavokGeometryAttach
{
    class DetachPolicy
    {
    public:
        virtual void v0();
        virtual bool BGSHavokGeometryAttach_DetachPolicy_Process(Attached_140175810* object);
    };

    bool DetachPolicy::BGSHavokGeometryAttach_DetachPolicy_Process(Attached_140175810* object)
    {
        if (object->geometry)
        {
            bhkWorld_RemoveObjects(object->node, true, 0);
            return true;
        }
        return false;
    }
}
}   // namespace f4m_140175810

// @f4 0x140175a30
// BGSNamedNodeAttach::DetachPolicy::Process   bgsattachtechniques.cpp:878
namespace f4m_140175a40 {
class NiNode;

class NiAVObject
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode* GetAsNiNode();
};

class NiNode;

class AttachTarget
{
public:
    virtual void w00();
    virtual void w01();
    virtual void w02();
    virtual void w03();
    virtual void w04();
    virtual void w05();
    virtual void w06();
    virtual void w07();
    virtual void w08();
    virtual void w09();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void w23();
    virtual void w24();
    virtual void w25();
    virtual void w26();
    virtual void w27();
    virtual void w28();
    virtual void w29();
    virtual void w30();
    virtual void w31();
    virtual void w32();
    virtual void w33();
    virtual void w34();
    virtual void w35();
    virtual void w36();
    virtual void w37();
    virtual void w38();
    virtual void w39();
    virtual void w40();
    virtual void w41();
    virtual void w42();
    virtual void w43();
    virtual void w44();
    virtual void w45();
    virtual void w46();
    virtual void w47();
    virtual void w48();
    virtual void w49();
    virtual void w50();
    virtual void w51();
    virtual void w52();
    virtual void w53();
    virtual void w54();
    virtual void w55();
    virtual void w56();
    virtual void w57();
    virtual void w58();
    virtual void w59();
    virtual void w60();
    virtual void Attach(void* arg);       // slot 61
};

namespace BSUtilitiesNs {}
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool a, bool b) throw();
};

struct AttachTechniqueInput
{
    void* vptr;
    AttachTarget* pRoot;        // 0x08
    void* pArg;                 // 0x10
    char pad18[0x40 - 0x18];
};

struct RefAttachTechniqueInput : public AttachTechniqueInput
{
    BSFixedString TechniqueSuffix;      // 0x40
};

class ActionPolicy
{
public:
    virtual bool Process0(RefAttachTechniqueInput& arData);
    virtual bool Process(RefAttachTechniqueInput& arData);
};

class BGSNamedNodeAttach
{
public:
    class DetachPolicy : public ActionPolicy
    {
    public:
        virtual bool Process(RefAttachTechniqueInput& arData);
    };
};

// src: PC_PDB_2019 0x140175a40
bool BGSNamedNodeAttach::DetachPolicy::Process(RefAttachTechniqueInput& arData)
{
    bool result = false;
    if (arData.TechniqueSuffix.QLength() != 0)
    {
        NiAVObject* node = BSUtilities::GetObjectByName((NiAVObject*)arData.pRoot, arData.TechniqueSuffix, true, true);
        AttachTarget* target = node ? (AttachTarget*)node->GetAsNiNode() : arData.pRoot;
        if (target)
        {
            target->Attach(arData.pArg);
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140175a40

// @f4 0x140175e00
// BGSParticleArrayAttach::CollectEmitterPolicy::Reset   bgsattachtechniques.cpp:493
namespace f4m_140175e10 {
// src: PC_PDB_2019 0x140175e10
// void BGSParticleArrayAttach::CollectEmitterPolicy::Reset() (Shared/Misc/BGSAttachTechniques.cpp), virtual slot 2:
// forgets every collected emitter and frees the list.

class BSPSysArrayEmitter;

// The collected emitters (BSTArray<BSPSysArrayEmitter*, BSTArrayHeapAllocator>).
struct EmitterArray140175e10 : BSTArrayHeapAllocator, BSTArrayBase
{
    BSPSysArrayEmitter*& operator[](uint32_t auiIndex) { return ((BSPSysArrayEmitter**)data)[auiIndex]; }

    void Clear(bool abFreeMemory)
    {
        if (data) {
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 (BGSParticleArrayAttach)
class BGSParticleArrayAttach
{
public:
    // src: PC_PDB_2019 (BGSParticleArrayAttach::EmitterPolicy)
    class EmitterPolicy
    {
    public:
        virtual ~EmitterPolicy();
        virtual void Collect(BSPSysArrayEmitter* apEmitter);
        virtual void Reset();   // slot 2
    };

    // src: PC_PDB_2019 (BGSParticleArrayAttach::CollectEmitterPolicy)
    class CollectEmitterPolicy : public EmitterPolicy
    {
    public:
        virtual void Reset();

        EmitterArray140175e10 EmittersA;   // 08
    };
};

void BGSParticleArrayAttach::CollectEmitterPolicy::Reset()
{
    for (uint32_t i = 0; i < EmittersA.size; ++i)
        EmittersA[i] = 0;
    EmittersA.Clear(true);
}
}   // namespace f4m_140175e10

// @f4 0x140175e60
// BGSParticleArrayAttach::EmitterPolicy::Reset   bgsattachtechniques.cpp:477
namespace f4m_140175e70 {
// Does nothing (an empty override or callback).
void BGSParticleArrayAttach_EmitterPolicy_Reset()
{
}
}   // namespace f4m_140175e70

// @f4 0x140176060
// BSAttachTechniques::AttachTechniqueInput::SetAttaching   bsattachtechniques.h:56
namespace f4m_140176070 {
// addr: 0x140176070
// src: reasoned
class RefObj_140176070
{
public:
    virtual ~RefObj_140176070();
    virtual void DeleteThis();

    volatile long refCount;
};

class Holder_140176070
{
public:
    void* unk00;
    void* unk08;
    RefObj_140176070* obj;
};

void BSAttachTechniques_AttachTechniqueInput_SetAttaching(Holder_140176070* self, RefObj_140176070* nextObj)
{
    if (nextObj != NULL)
        _InterlockedIncrement(&nextObj->refCount);

    RefObj_140176070* prevObj = self->obj;
    if (prevObj != nextObj)
    {
        if (nextObj != NULL)
            _InterlockedIncrement(&nextObj->refCount);
        self->obj = nextObj;
        if (prevObj != NULL)
        {
            uint32_t newCount = _InterlockedDecrement(&prevObj->refCount);
            if (newCount == 0)
                prevObj->DeleteThis();
        }
    }

    if (nextObj != NULL)
    {
        uint32_t newCount = _InterlockedDecrement(&nextObj->refCount);
        if (newCount == 0)
            nextObj->DeleteThis();
    }
}
}   // namespace f4m_140176070

// @f4 0x140176100
// BGSAttachTechniquesUtil::AttachTechniqueKeywordFinder::SetName   bgsattachtechniques.cpp:118
namespace f4m_140176110 {
struct FixedString;

struct NameBuffer
{
    char text[256];
    char* heapBuffer;
    uint32_t length;
};

extern FixedString AttachPrefix_f;
const char* BSFixedString_QString(const FixedString& text);
void BGSAttachTechniquesUtil_ConvertSpecialCharacters(const char* name, char* escapedName);

void BGSAttachTechniquesUtil_AttachTechniqueKeywordFinder_SetName(NameBuffer* buffer, const char* name)
{
    strcpy_s(buffer->text, sizeof(buffer->text), BSFixedString_QString(AttachPrefix_f));
    buffer->length = static_cast<uint32_t>(strlen(buffer->text));
    buffer->text[buffer->length] = '_';
    ++buffer->length;
    buffer->text[buffer->length] = '\0';

    char escapedName[256];
    BGSAttachTechniquesUtil_ConvertSpecialCharacters(name, escapedName);
    strcat_s(buffer->text, sizeof(buffer->text), escapedName);
    buffer->length = static_cast<uint32_t>(strlen(buffer->text));
    buffer->heapBuffer = 0;
}
}   // namespace f4m_140176110

// @f4 0x140176220
// BGSMultiTechniqueAttach::Shutdown   bgsattachtechniques.cpp:964
namespace f4m_140176230 {
class BSFixedString;
extern BSFixedString kBGSMultiTechniqueAttachTag_f; // kBGSMultiTechniqueAttachTag

namespace BSAttachTechniques
{
    class BSAttachTechnique
    {
    public:
        virtual ~BSAttachTechnique();
    };

    BSAttachTechnique* GetTechnique(BSFixedString& arTag);
}

extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

class NiAVObject : public NiRefObject {};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* pOld = m_pObject;
        if (pOld)
            pOld->DecRefCount();
    }
    T* m_pObject;
};

template <class T, class Allocator> class BSTArray;

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

typedef NiPointer<NiAVObject> ObjectPtr;
typedef BSTArray<ObjectPtr, BSTArrayHeapAllocator>* ObjectArrayPtr;
void BSTScatterTableKernel_NoOpFunctor(ObjectPtr& arKey, ObjectArrayPtr& arValue);

class BGSMultiTechniqueAttach : public BSAttachTechniques::BSAttachTechnique
{
public:
    static void Shutdown();
    BSTHashMap<ObjectPtr, ObjectArrayPtr> AttachObjMap;
};

// src: PC_PDB_2019 0x140176230
void BGSMultiTechniqueAttach::Shutdown()
{
    BGSMultiTechniqueAttach* pTechnique = static_cast<BGSMultiTechniqueAttach*>(
        BSAttachTechniques::GetTechnique(kBGSMultiTechniqueAttachTag_f));
    if (!pTechnique)
        return;

    BSTHashMap<ObjectPtr, ObjectArrayPtr>& table = pTechnique->AttachObjMap;
    BSTScatterTableEntry<ObjectPtr, ObjectArrayPtr>* pEntry = table.pTable;
    if (pEntry)
    {
        for (unsigned remaining = table.uiSize; remaining--; ++pEntry)
        {
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor(pEntry->key, pEntry->value);
                pEntry->pNext = 0;
                pEntry->~BSTScatterTableEntry();
            }
        }
        void* pMemory = table.pTable;
        MemoryManager::GetSingleton().Deallocate(pMemory, false);
        table.uiSize = 0;
        table.pTable = 0;
    }
    else
        table.uiSize = 0;
    table.uiFree = table.uiLastFree = 0;
}
}   // namespace f4m_140176230

// @f4 0x1429ad3c0
// `dynamic initializer for 'BGSParticleArrayAttach::ExcludeListA''   bgsattachtechniques.cpp:615
namespace f4m_1429ad3d0 {
extern unsigned char BGSParticleArrayAttach_ExcludeListA[];
extern unsigned char DAT_1458d44c0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_ExcludeListA();

void init_ExcludeListA()
{
    BSTArrayHeapAllocator_ctor(BGSParticleArrayAttach_ExcludeListA);
    BSTArrayBase_ctor(DAT_1458d44c0);
    atexit_f(destroy_ExcludeListA);
}
}   // namespace f4m_1429ad3d0

// @f4 0x1429ad420
// `dynamic initializer for 'BGSParticleArrayAttach::sParticleArrayAttachExcludeList''   bgsattachtechniques.cpp:614
namespace f4m_1429ad430 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char BGSParticleArrayAttach_sParticleArrayAttachExcludeList[];
void SettingT_InitCollection();
void destroy_sParticleArrayAttachExcludeList();
int atexit_f(void (*callback)());

// src: string sParticleArrayAttachExcludeList; registers the game setting and its exit handler.
int RegisterSParticleArrayAttachExcludeList() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(BGSParticleArrayAttach_sParticleArrayAttachExcludeList);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sParticleArrayAttachExcludeList);
}
}   // namespace f4m_1429ad430

// @f4 0x1429ad480
// BGSAttachTechniquesUtil::`dynamic initializer for 'AttachPrefix''   bgsattachtechniques.cpp:102
namespace f4m_1429ad490 {
struct BSFixedString;
extern BSFixedString AttachPrefix_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BGSAttachTechniquesUtil_destroy_AttachPrefix();
int atexit_f(void (*function)());

// Builds the global "AtT" string and schedules its release.  src: STRING "AtT"
int BGSAttachTechniquesUtil_init_AttachPrefix()
{
    BSFixedString_ctor(&AttachPrefix_f, "AtT");
    return atexit_f(BGSAttachTechniquesUtil_destroy_AttachPrefix);
}
}   // namespace f4m_1429ad490

// @f4 0x1429ad4b0
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_1429ad4c0 {
extern uint8_t BSAttachTechniques_destroy_AttachTechniqueM;
void* atexit_f(void*);

void* BSAttachTechniques_init_AttachTechniqueM(void) {
    return atexit_f(&BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_1429ad4c0

// @f4 0x1429ad500
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429ad510 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429ad510

// @f4 0x1429ad510
// BGSAttachTechniquesUtil::`dynamic initializer for 'attachTag''   bgsattachtechniques.cpp:51
namespace f4m_1429ad520 {
struct BSFixedString;
extern BSFixedString attachTag_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BGSAttachTechniquesUtil_destroy_attachTag();
int atexit_f(void (*function)());

// Builds the global "AttachT" string and schedules its release.  src: STRING "AttachT"
int BGSAttachTechniquesUtil_init_attachTag()
{
    BSFixedString_ctor(&attachTag_f, "AttachT");
    return atexit_f(BGSAttachTechniquesUtil_destroy_attachTag);
}
}   // namespace f4m_1429ad520

// @f4 0x1429ad540
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429ad550 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429ad550

// @f4 0x1429ad560
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429ad570 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429ad570

// @f4 0x1429ad580
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429ad590 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429ad590

// @f4 0x1429ad5a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429ad5b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429ad5b0

// @f4 0x1429ad5c0
// `dynamic initializer for 'kBGSMultiTechniqueAttachTag''   bgsattachtechniques.cpp:942
namespace f4m_1429ad5d0 {
struct BSFixedString;
extern BSFixedString kBGSMultiTechniqueAttachTag_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_kBGSMultiTechniqueAttachTag();
int atexit_f(void (*function)());

// Builds the global "MultiTechnique" string and schedules its release.  src: STRING "MultiTechnique"
int init_kBGSMultiTechniqueAttachTag()
{
    BSFixedString_ctor(&kBGSMultiTechniqueAttachTag_f, "MultiTechnique");
    return atexit_f(destroy_kBGSMultiTechniqueAttachTag);
}
}   // namespace f4m_1429ad5d0

// @f4 0x1429ad5f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429ad600 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d44e4;
extern "C" float DAT_1458d44e8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d44e4 = v;
    DAT_1458d44e8 = v;
}
}   // namespace f4m_1429ad600

// @f4 0x1429ad620
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429ad630 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d44d4;
extern "C" float DAT_1458d44d8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d44d4 = v;
    DAT_1458d44d8 = v;
}
}   // namespace f4m_1429ad630

// @f4 0x142b586d0
// `dynamic atexit destructor for 'BGSParticleArrayAttach::ExcludeListA''
namespace f4m_142b586e0 {
extern BSTArrayHeapAllocator BGSParticleArrayAttach_ExcludeListA;
extern BSTArrayBase DAT_1458d44c0;
void BSFixedString_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458d44b0: its items (BSFixedString_dtor), its block, then the base and allocator.
void destroy_ExcludeListA()
{
    char* item = static_cast<char*>(BGSParticleArrayAttach_ExcludeListA.data);
    if (item) {
        uint32_t count = DAT_1458d44c0.size;
        if (count) {
            size_t n = count;
            do {
                BSFixedString_dtor(item);
                item += 8;
            } while (--n);
        }
        BGSParticleArrayAttach_ExcludeListA.Deallocate();
        DAT_1458d44c0.size = 0;
    }
    BSTArrayBase_dtor(&DAT_1458d44c0);
    BSTArrayHeapAllocator_dtor(&BGSParticleArrayAttach_ExcludeListA);
}
}   // namespace f4m_142b586e0

// @f4 0x142b58770
// `dynamic atexit destructor for 'BGSParticleArrayAttach::sParticleArrayAttachExcludeList''
namespace f4m_142b58780 {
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

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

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

// The game setting "sParticleArrayAttachExcludeList".
extern SettingT<GameSettingCollection> BGSParticleArrayAttach_sParticleArrayAttachExcludeList;

// Exit-time destructor of the game setting "sParticleArrayAttachExcludeList".  src: STRING "sParticleArrayAttachExcludeList" (the setting's key)
void DestroyGameSetting_sParticleArrayAttachExcludeList()
{
    BGSParticleArrayAttach_sParticleArrayAttachExcludeList.~SettingT();
}
}   // namespace f4m_142b58780

// @f4 0x142b587b0
// BGSAttachTechniquesUtil::`dynamic atexit destructor for 'AttachPrefix''
namespace f4m_142b587c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachPrefix_f;
void BSFixedString_dtor(void *object);

void BGSAttachTechniquesUtil_destroy_AttachPrefix() { BSFixedString_dtor(&AttachPrefix_f); }
}   // namespace f4m_142b587c0

// @f4 0x142b587c0
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142b587d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d7fd8;
void BSTScatterTableBase_dtor_2(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM_2() { BSTScatterTableBase_dtor_2(&DAT_1436d7fd8); }
}   // namespace f4m_142b587d0

// @f4 0x142b587d0
// BGSAttachTechniquesUtil::`dynamic atexit destructor for 'attachTag''
namespace f4m_142b587e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char attachTag_f;
void BSFixedString_dtor(void *object);

void BGSAttachTechniquesUtil_destroy_attachTag() { BSFixedString_dtor(&attachTag_f); }
}   // namespace f4m_142b587e0

// @f4 0x142b587e0
// `dynamic atexit destructor for 'kBGSMultiTechniqueAttachTag''
namespace f4m_142b587f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kBGSMultiTechniqueAttachTag_f;
void BSFixedString_dtor(void *object);

void destroy_kBGSMultiTechniqueAttachTag() { BSFixedString_dtor(&kBGSMultiTechniqueAttachTag_f); }
}   // namespace f4m_142b587f0

// @f4 0x142b587f0
// `BGSHavokGeometryAttach::Instantiate'::`2'::`dynamic atexit destructor for 'tag''
namespace f4m_142b58800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char tag_2;
void BSFixedString_dtor(void *object);

void Instantiate_2_destroy_tag_2() { BSFixedString_dtor(&tag_2); }
}   // namespace f4m_142b58800

// @f4 0x142b58800
// `BGSNamedNodeAttach::Instantiate'::`2'::`dynamic atexit destructor for 'tag''
namespace f4m_142b58810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char tag_3;
void BSFixedString_dtor(void *object);

void Instantiate_2_destroy_tag_3() { BSFixedString_dtor(&tag_3); }
}   // namespace f4m_142b58810

// @f4 0x142b58810
// `BGSParticleArrayAttach::Instantiate'::`2'::`dynamic atexit destructor for 'tag''
namespace f4m_142b58820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char tag_f;
void BSFixedString_dtor(void *object);

void Instantiate_2_destroy_tag_4() { BSFixedString_dtor(&tag_f); }
}   // namespace f4m_142b58820

// @f4 0x142b58820
// `BGSHavokGeometryAttach::Instantiate'::`2'::`dynamic atexit destructor for 'technique''
namespace f4m_142b58830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char technique_2;
void BSAttachTechniques_BSAttachTechnique_dtor(void *object);

void Instantiate_2_destroy_technique_2() { BSAttachTechniques_BSAttachTechnique_dtor(&technique_2); }
}   // namespace f4m_142b58830

// @f4 0x142b58830
// `BGSMultiTechniqueAttach::Instantiate'::`2'::`dynamic atexit destructor for 'technique''
namespace f4m_142b58840 {
struct GlobalObject;
extern GlobalObject DAT_1458d4548;
void BSTScatterTableBase_dtor(GlobalObject* object);
void FUN_1458d4538();
int BSAttachTechniques_BSAttachTechnique_dtor(void (*function)());

// Constructs a global object and schedules its destruction.
int Instantiate_2_destroy_technique_4()
{
    BSTScatterTableBase_dtor(&DAT_1458d4548);
    return BSAttachTechniques_BSAttachTechnique_dtor(FUN_1458d4538);
}
}   // namespace f4m_142b58840

// @f4 0x142b58850
// `BGSNamedNodeAttach::Instantiate'::`2'::`dynamic atexit destructor for 'technique''
namespace f4m_142b58860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char technique_3;
void BSAttachTechniques_BSAttachTechnique_dtor(void *object);

void Instantiate_2_destroy_technique_3() { BSAttachTechniques_BSAttachTechnique_dtor(&technique_3); }
}   // namespace f4m_142b58860

// @f4 0x142b58860
// `BGSParticleArrayAttach::Instantiate'::`2'::`dynamic atexit destructor for 'technique''
namespace f4m_142b58870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char technique_f;
void BSAttachTechniques_BSAttachTechnique_dtor(void *object);

void Instantiate_2_destroy_technique_5() { BSAttachTechniques_BSAttachTechnique_dtor(&technique_f); }
}   // namespace f4m_142b58870
