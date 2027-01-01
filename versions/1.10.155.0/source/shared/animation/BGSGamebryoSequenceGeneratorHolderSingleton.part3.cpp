#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x14080ae40
// BGSGamebryoSequenceGeneratorHolderSingleton::BGSGamebryoSequenceGeneratorHolderSingleton   bgsgamebryosequencegeneratorholdersingleton.cpp:28
namespace f4m_14080ae50 {
extern "C" void* DAT_142d05860;
extern "C" void* DAT_145a58618;

struct BGSGamebryoSequenceGeneratorHolderSingleton_14080ae50 {
    void* vtable;
    uint64_t unk08;
};

extern "C" BGSGamebryoSequenceGeneratorHolderSingleton_14080ae50* BGSGamebryoSequenceGeneratorHolderSingleton_ctor(BGSGamebryoSequenceGeneratorHolderSingleton_14080ae50* self)
{
    uint8_t* inner = reinterpret_cast<uint8_t*>(self) + 8;
    if (inner != nullptr) {
        DAT_145a58618 = inner - 8;
    } else {
        DAT_145a58618 = nullptr;
    }
    self->vtable = &DAT_142d05860;
    return self;
}
}   // namespace f4m_14080ae50

// @f4 0x14080ae90
// BGSGamebryoSequenceGeneratorHolderSingleton::~BGSGamebryoSequenceGeneratorHolderSingleton   bgsgamebryosequencegeneratorholdersingleton.cpp:33
namespace f4m_14080aea0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145a58618;
extern void* DAT_142d05838[];

void BGSGamebryoSequenceGeneratorHolderSingleton_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d05838;
	DAT_145a58618 = 0;
}
}   // namespace f4m_14080aea0

// @f4 0x14080aeb0
// BGSGamebryoSequenceGeneratorHolderSingleton::ActivateSequenceImpl   bgsgamebryosequencegeneratorholdersingleton.cpp:42
namespace f4m_14080aec0 {
extern "C" unsigned tls_index;                     // _tls_index
extern "C" __declspec(thread) int etMemContextS;       // per-thread traversal tag
extern "C" const unsigned char BSAnimationConstants_IgnorePrefixSC[];        // BSAnimationConstants::IgnorePrefixSC

class NiAVObject;                                      // src: PC_PDB_2019 0x14080aec0
class BShkbAnimationGraph;                             // src: PC_PDB_2019 0x14080aec0
class BGSGamebryoSequenceTrigger;                      // src: PC_PDB_2019 0x14080aec0
struct hkContainerHeapAllocator;                       // src: PC_PDB_2019 0x14080aec0
template<typename T, typename A> class hkArray;

// hkbBehaviorGraph, as far as this function reads it.  src: PC_PDB_2019 0x14080aec0
class hkbBehaviorGraph
{
public:
    char pad_00[0x30];                                 // +0x00 hkbGenerator part
    BShkbAnimationGraph* m_userData;                   // +0x30
};

// BGSGamebryoSequenceGenerator, as far as this function reads it.  src: PC_PDB_2019 0x14080aec0
class BGSGamebryoSequenceGenerator
{
public:
    char pad_00[0x88];                                 // +0x00 hkbGenerator part and settings
    char* m_pSequence;                                 // +0x88
};

typedef hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator> SequenceTriggerArray;

class BGSGamebryoSequenceGeneratorHolderSingleton
{
public:
    virtual bool ActivateSequenceImpl(const hkbBehaviorGraph& arRootGraph,
                                      BGSGamebryoSequenceGenerator& arGamebryoSequenceGenerator,
                                      float& arfSequenceLength,
                                      SequenceTriggerArray& arEventA);
};

// What the scenegraph traversal calls for each node.  src: PC_PDB_2019 0x14080aec0
struct SequenceVisitor
{
    BGSGamebryoSequenceGenerator* arGamebryoSequenceGenerator;               // +0x00
    BShkbAnimationGraph** panimGraph;                                       // +0x08
    float* arfSequenceLength;                                               // +0x10
    const BGSGamebryoSequenceGeneratorHolderSingleton* __this;              // +0x18
    SequenceTriggerArray* arEventA;                                         // +0x20
    bool* breturnVal;                                                       // +0x28
};

// Saves and restores the thread-local traversal tag.
struct TagGuard
{
    int saved;
    TagGuard() : saved(etMemContextS) { etMemContextS = 0x74; }
    ~TagGuard() { etMemContextS = saved; }
};

extern "C" BShkbAnimationGraph* BShkbAnimationGraph_GetTargetImpl(BShkbAnimationGraph* animGraph);   // BShkbAnimationGraph::GetTargetImpl  // src: PC_PDB_2019 0x14080aec0
extern "C" const char* BSFixedString_QString(const void* strFixed);                      // BSFixedString::QString  // src: PC_PDB_2019 0x14080aec0
extern "C" unsigned int BSFixedString_QLength(const void* strFixed);                     // BSFixedString::QLength  // src: PC_PDB_2019 0x14080aec0
extern "C" void BSVisit_TraverseScenegraphAVObjects(NiAVObject* target, const SequenceVisitor* visitor);   // BSVisit::TraverseScenegraphAVObjects<lambda>  // src: PC_PDB_2019 0x14080aec0

// BGSGamebryoSequenceGeneratorHolderSingleton::ActivateSequenceImpl  // src: PC_PDB_2019 0x14080aec0
bool BGSGamebryoSequenceGeneratorHolderSingleton::ActivateSequenceImpl(const hkbBehaviorGraph& arRootGraph,
                                                                       BGSGamebryoSequenceGenerator& arGamebryoSequenceGenerator,
                                                                       float& arfSequenceLength,
                                                                       SequenceTriggerArray& arEventA)
{
    bool breturnVal = false;
    TagGuard guard;

    BShkbAnimationGraph* pUserData = arRootGraph.m_userData;
    BShkbAnimationGraph* panimGraph = pUserData;
    if (pUserData != nullptr)
        pUserData = BShkbAnimationGraph_GetTargetImpl(pUserData);

    SequenceVisitor visitor;
    visitor.arGamebryoSequenceGenerator = &arGamebryoSequenceGenerator;
    visitor.panimGraph = &panimGraph;
    visitor.arfSequenceLength = &arfSequenceLength;
    visitor.arEventA = &arEventA;
    visitor.__this = this;
    visitor.breturnVal = &breturnVal;

    BSVisit_TraverseScenegraphAVObjects((NiAVObject*)pUserData, &visitor);

    bool result = breturnVal;
    if (!breturnVal)
    {
        // The sequence name has to carry the ignore prefix the animation system expects.
        const char* pPrefix = BSFixedString_QString(BSAnimationConstants_IgnorePrefixSC);
        unsigned int prefixLength = BSFixedString_QLength(BSAnimationConstants_IgnorePrefixSC);
        _strnicmp(arGamebryoSequenceGenerator.m_pSequence, pPrefix, prefixLength);
        result = breturnVal;
    }

    return result;
}
}   // namespace f4m_14080aec0

// @f4 0x14080afa0
// BGSGamebryoSequenceGeneratorHolderSingleton::DeactivateSequenceImpl   bgsgamebryosequencegeneratorholdersingleton.cpp:103
namespace f4m_14080afb0 {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiAVObject_14080afb0
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1
    virtual void unk02(); virtual void unk03(); virtual void unk04(); virtual void unk05(); virtual void unk06();
    virtual void unk07(); virtual void unk08(); virtual void unk09(); virtual void unk0A(); virtual void unk0B();
    virtual void unk0C(); virtual void unk0D(); virtual void unk0E(); virtual void unk0F(); virtual void unk10();
    virtual void unk11(); virtual void unk12(); virtual void unk13(); virtual void unk14(); virtual void unk15();
    virtual void unk16(); virtual void unk17(); virtual void unk18(); virtual void unk19(); virtual void unk1A();
    virtual void unk1B(); virtual void unk1C(); virtual void unk1D(); virtual void unk1E(); virtual void unk1F();
    virtual void unk20(); virtual void unk21(); virtual void unk22(); virtual void unk23(); virtual void unk24();
    virtual void unk25(); virtual void unk26(); virtual void unk27();
    virtual void Update(float time, void* data); // slot 40

    volatile long refCount; // 0x08
};

struct Holder_14080afb0
{
    uint8_t               unk00[0x30];
    NiAVObject_14080afb0* object; // 0x30
};

struct Visitor_14080afb0
{
    bool BGSGamebryoSequenceGeneratorHolderSingleton_DeactivateSequenceImpl(Holder_14080afb0* holder);
};

// Updates the holder's object and drops the reference it carried; false when there is none.
bool Visitor_14080afb0::BGSGamebryoSequenceGeneratorHolderSingleton_DeactivateSequenceImpl(Holder_14080afb0* holder)
{
    NiAVObject_14080afb0* object = holder->object;
    if (object)
    {
        object->Update(0.0f, NULL);
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->DeleteThis();
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14080afb0

// @f4 0x14080aff0
// BGSGamebryoSequenceGeneratorHolderSingleton::UpdateSequenceImpl   bgsgamebryosequencegeneratorholdersingleton.cpp:126
namespace f4m_14080b000 {
// The fade entity the alpha is applied to.  src: reasoned name
struct Entity {
    char pad00[0x30];
    float field30;    // +0x30
    char pad34[0x10];
    float field44;    // +0x44
    float field48;    // +0x48
    float field4c;    // +0x4c
};

// The fade state passed in.  src: RTTI (FadeState14171e100)
struct FadeState14171e100 {
    char pad00[0x30];
    Entity* field30;  // +0x30
    char pad38[0x78];
    float fieldb0;    // +0xb0
};

extern "C" void NiControllerSequence_Update(Entity* entity, float value, bool flag);

// The fade alpha accessor, bound in the shared symbol map.  src: RTTI
float GetFadeAlpha(const FadeState14171e100* state);

// Applies the fade alpha and reports the fade progress.  src: reasoned name
bool BGSGamebryoSequenceGeneratorHolderSingleton_UpdateSequenceImpl(void* self, const FadeState14171e100* state, float* progress)
{
    Entity* entity = state->field30;
    if (entity != NULL) {
        float alpha = GetFadeAlpha(state);
        entity->field30 = alpha;
        if (!(alpha >= 0.0f))
            entity->field30 = 0.0f;

        NiControllerSequence_Update(entity, state->fieldb0, true);

        *progress = (entity->field4c - entity->field48) / entity->field44;
        return true;
    }

    return false;
}
}   // namespace f4m_14080b000

// @f4 0x14080b760
// BSVisit::TraverseScenegraphAVObjects<<lambda_bbf62e761b8e92127c7df6217642ac47> >   bsnodevisitation.h:431
namespace f4m_14080b770 {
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

int lambda_bbf62e76_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_bbf62e76_op_call(visitor, node);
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
}   // namespace f4m_14080b770

// @f4 0x14080ba30
// BGSGamebryoSequenceGeneratorHolderSingleton::`scalar deleting destructor'
namespace f4m_14080ba40 {
extern "C" void* DAT_142d05838;
extern "C" void* DAT_145a58618;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

struct IGamebryoSequenceGeneratorHolderSingleton_14080ba40 {
    void* vtable;
};

extern "C" IGamebryoSequenceGeneratorHolderSingleton_14080ba40* BGSGamebryoSequenceGeneratorHolderSingleton_scalar_deleting_destructor(IGamebryoSequenceGeneratorHolderSingleton_14080ba40* self, uint32_t flags)
{
    self->vtable = &DAT_142d05838;
    DAT_145a58618 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14080ba40
