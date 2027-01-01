#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include <type_traits>
#include <string.h>
#include <atomic>
#include "havok_base.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x14172cff0
// BShkbUtils::SavedStateMachineData::SavedStateMachineData   bshkbsaveloadutils.cpp:129
namespace f4m_14172d000 {
struct TextureRegion
{
    const char* name;
    void* texture;
    uint32_t flags;
    uint16_t left;
    uint16_t top;
    uint16_t right;
    uint16_t bottom;
};

void BSFixedString_ctor(const char** name, const char* text);

TextureRegion* BShkbUtils_SavedStateMachineData_ctor(TextureRegion* region, const char* name, void* const* texture,
                             uint32_t flags, uint16_t left, uint16_t top,
                             uint16_t right, uint16_t bottom)
{
    BSFixedString_ctor(&region->name, name);
    region->texture = *texture;
    region->flags = flags;
    region->left = left;
    region->top = top;
    region->right = right;
    region->bottom = bottom;
    return region;
}
}   // namespace f4m_14172d000

// @f4 0x14172f2e0
// BShkbUtils::RestoreSaveInformation   bshkbsaveloadutils.cpp:929
namespace f4m_14172f2f0 {
// src: PDB 1.10.155
struct hkbBehaviorGraph;
struct hkRefPtrBehaviorGraph
{
    hkbBehaviorGraph* m_pntr;
};

// src: PDB 1.10.155
struct hkbCharacter
{
    char m_base[0x10];
    char m_nearbyCharacters[0x10];
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    char m_pad2c[4];
    void* m_generatorOutput;
    void* m_name;
    void* m_ragdollDriver;
    void* m_ragdollInterface;
    void* m_characterControllerDriver;
    void* m_footIkDriver;
    void* m_handIkDriver;
    void* m_dockingDriver;
    void* m_aiControlDriver;
    void* m_setup;
    hkRefPtrBehaviorGraph m_behaviorGraph;
};

// src: PDB 1.10.155
struct GraphInspectionConfiguration
{
    float fOffsetTime;
    bool bCheckClips;
    bool bCheckStateMachines;
    bool bUpdateBehavior;
    bool bRecurseAllBlenderChildren;
    bool bCheckModifiers;
    bool bInitiallyInactive;
    bool bCheckAllMSGChildren;
    bool bActivateWhileRecursing;
    bool bRestoring;
};

// src: PDB 1.10.155
struct SaveDataRestoreFunctor
{
    const unsigned char* __vftable;
    const void* rDataToLoadC;
    const void* rEventToIDC;
    unsigned char SaveVersionC;
};

extern const unsigned char DAT_142dc2808[];

extern void BShkbUtils_GraphInspection(GraphInspectionConfiguration* aConfig,
                          hkbCharacter* aCharacter,
                          SaveDataRestoreFunctor* aFunctor);

// Restores saved behavior data when the character has a behavior graph.
// src: PDB 1.10.155 BShkbUtils::RestoreSaveInformation
void BShkbUtils_RestoreSaveInformation(hkbCharacter* arCharacter, const void* arLoadData,
                   const void* arEventToID, unsigned char aSaveVersionC)
{
    if (arCharacter->m_behaviorGraph.m_pntr == nullptr)
        return;

    GraphInspectionConfiguration config;
    SaveDataRestoreFunctor setupFunctor;

    setupFunctor.rDataToLoadC = arLoadData;
    config.fOffsetTime = 0.0f;
    config.bCheckClips = true;
    config.bCheckStateMachines = true;
    config.bUpdateBehavior = true;
    config.bRecurseAllBlenderChildren = false;
    config.bInitiallyInactive = false;
    config.bCheckAllMSGChildren = false;
    config.bActivateWhileRecursing = false;
    config.bRestoring = true;
    config.bCheckModifiers = true;
    setupFunctor.__vftable = DAT_142dc2808;
    setupFunctor.rEventToIDC = arEventToID;
    setupFunctor.SaveVersionC = aSaveVersionC;

    BShkbUtils_GraphInspection(&config, arCharacter, &setupFunctor);
}
}   // namespace f4m_14172f2f0

// @f4 0x14172f350
// BShkbUtils::GetActiveDynamicIdlesForCharacter   bshkbsaveloadutils.cpp:943
namespace f4m_14172f360 {
// src: PC_PDB_2019 0x14172f360
class BSFixedString {
public:
    BSFixedString(const char* s) throw();
    ~BSFixedString() throw();
    const char* p;
};
struct BSTObjectArenaScrapAlloc {};
template<class T, class A, unsigned N> class BSTObjectArena { public: char pad[16]; };
template<class T, class A, unsigned N>
unsigned int AddUnique(BSTObjectArena<T, A, N>& arr, const T& v) throw();

class hkReferencedObject {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void deleteThisInternal();
    long m_refDword;
    void addReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur + 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
        }
    }
    void removeReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
            if ((short)nxt == 0)
                deleteThisInternal();
        }
    }
};
struct IdleNode { char pad0[0x30]; unsigned char flags; char pad1[0x43 - 0x31]; unsigned char type; char pad2[0x90 - 0x44]; unsigned long long name; };
struct IdleEntry { void* pad; IdleNode* node; };
struct IdleArray { IdleEntry** data; int size; };
struct hkbCharacter_sub : public hkReferencedObject { char pad[0xe0 - 0x10]; IdleArray* idles; char pad2[0x1aa - 0xe8]; char active; };
class hkbCharacter { public: char pad[0x80]; hkbCharacter_sub* sub; };
bool BShkbUtils_GetActiveDynamicIdlesForCharacter(const hkbCharacter& arCharacterC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arIdleFilenameA)
{
    bool added = false;
    hkbCharacter_sub* s = arCharacterC.sub;
    if (s) {
        s->addReference();
        if (s->active) {
            IdleEntry** it = s->idles->data;
            IdleEntry** end = it + s->idles->size;
            for (; it != end; ++it) {
                IdleEntry* e = *it;
                if (e && e->node) {
                    IdleNode* n = e->node;
                    if (n->type == 4 && (n->flags & 8)) {
                        AddUnique(arIdleFilenameA, BSFixedString((const char*)(n->name & ~1ULL)));
                        added = true;
                    }
                }
            }
        }
        s->removeReference();
    }
    return added;
}
}   // namespace f4m_14172f360

// @f4 0x14172f470
// `anonymous namespace'::GetStateNameByIndex   bshkbsaveloadutils.cpp:963
namespace f4m_14172f480 {
// Copies the name of entry index (its tagged text pointer at +0x60, low bit masked off) into the caller's string and
// reports whether the result is non-empty. Real name unknown.

// src: symbol map (BSFixedString(const char*) and ~BSFixedString are bound)
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString() throw();

    const char* data;
};

void BSFixedString_op_assign(BSFixedString* string, const BSFixedString& rhs) throw();   // BSFixedString assignment
uint32_t BSFixedString_QLength(const BSFixedString* string);                   // length

struct NamedEntry14172f480
{
    char unk00[0x60];
    uintptr_t nameBits;   // 60 (low bit is a flag)
};

struct NamedEntries14172f480
{
    bool GetName(int32_t index, BSFixedString& name) const;

    char unk00[0xd0];
    NamedEntry14172f480** entries;   // d0
    int32_t count;                   // d8
};

bool NamedEntries14172f480::GetName(int32_t index, BSFixedString& name) const
{
    if (index >= 0 && index < count)
        BSFixedString_op_assign(&name, BSFixedString((const char*)(entries[index]->nameBits & ~(uintptr_t)1)));
    return BSFixedString_QLength(&name) != 0;
}
}   // namespace f4m_14172f480

// @f4 0x14172f4e0
// `anonymous namespace'::GetStateNameByID   bshkbsaveloadutils.cpp:976
namespace f4m_14172f4f0 {
extern "C" int hkbStateMachine_getStateIndex(void* self);
extern "C" void* BSFixedString_ctor(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSFixedString_op_assign(void* self, void* other);
extern "C" int BSFixedString_QLength(void* self);

struct Cls_14172f4f0 {
    uint8_t unk00[0xd0];
    void** unk_d0;
    int unk_d8;
};

extern "C" bool GetStateNameByID_f(Cls_14172f4f0* self, void* a2, void* out)
{
    int idx = hkbStateMachine_getStateIndex(self);
    if (idx >= 0 && idx < self->unk_d8) {
        void* entry = self->unk_d0[idx];
        const char* str = reinterpret_cast<const char*>(
            reinterpret_cast<uintptr_t>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 0x60)) & ~1ULL);
        uint8_t tmp[8];
        void* r = BSFixedString_ctor(tmp, str);
        BSFixedString_op_assign(out, r);
        BSFixedString_dtor(tmp);
    }
    return BSFixedString_QLength(out) != 0;
}
}   // namespace f4m_14172f4f0

// @f4 0x14172f560
// `anonymous namespace'::FindStateIDByName   bshkbsaveloadutils.cpp:984
namespace f4m_14172f570 {
struct NameKey;

bool op_equals(const NameKey* name, uintptr_t other);

// A named entry; bit 0 of the name pointer is a flag.
struct NamedSlot
{
    uint8_t pad00[0x60];
    uintptr_t taggedName;  // 0x60
    int32_t id;            // 0x68
};

struct SlotTable
{
    uint8_t pad00[0xd0];
    NamedSlot** slots;  // 0xd0
    int32_t count;      // 0xd8

    int32_t FindStateIDByName_f(const NameKey* name);
};

// Returns the ID of the first slot whose name matches, or -1.
int32_t SlotTable::FindStateIDByName_f(const NameKey* name)
{
    int32_t id = -1;
    for (int32_t i = 0; i < count && id == -1; ++i)
    {
        NamedSlot* slot = slots[i];
        if (op_equals(name, slot->taggedName & ~(uintptr_t)1))
            id = slot->id;
    }
    return id;
}
}   // namespace f4m_14172f570

// @f4 0x14172f600
// `anonymous namespace'::GetIDFromIDAndName   bshkbsaveloadutils.cpp:1004
namespace f4m_14172f610 {
namespace BSStringPool
{
class Entry;
}

bool operator==(const BSFixedString& string, const char* text);
bool operator!=(const BSFixedString& string, const char* text);

class hkbEventPayload;
class hkbVariableBindingSet;
class hkbStateListener;
class hkbCustomIdSelector;
class hkbGenerator;

// src: StateInfo and generator layouts in the behavior graph and PC_PDB_2019
class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
};

// src: PC_PDB_2019, base extent inferred from the first hkbStateMachine member
class hkbGenerator
{
    std::aligned_storage<0x88, 8>::type m_generatorState;
};

// src: Havok behavior event data
class hkbEvent
{
    int m_id;
    hkbEventPayload* m_payload;
    const hkbGenerator* m_sender;
};

// src: PC_PDB_2019 0x14172f610 and the StateInfo constructor symbols
class hkbStateMachine : public hkbGenerator
{
public:
    class TransitionInfoArray;
    class EventPropertyArray;

    class StateInfo : public hkbBindable
    {
        hkArray<hkbStateListener*> m_listeners;
        hkRefPtr<EventPropertyArray> m_enterNotifyEvents;
        hkRefPtr<EventPropertyArray> m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;

    public:
        hkStringPtr m_name;
        int m_stateId;
    };

    int getStateIndex(int stateId) const;

private:
    enum StartStateMode { START_STATE_MODE_DEFAULT };
    enum StateMachineSelfTransitionMode { SELF_TRANSITION_MODE_DEFAULT };

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    hkEnum<StartStateMode, signed char> m_startStateMode;
    hkEnum<StateMachineSelfTransitionMode, signed char> m_selfTransitionMode;
    hkBool m_isActive;

public:
    hkArray<StateInfo*, hkContainerHeapAllocator> m_states;
};

namespace
{
// src: PC_PDB_2019 0x14172f610
int GetIDFromIDAndName(const hkbStateMachine& arStateMachine, int aiStateID, const BSFixedString& arStateName)
{
    const int stateIndex = arStateMachine.getStateIndex(aiStateID);
    const int stateID = stateIndex != -1 ? aiStateID : -1;
    int foundID = -1;

    if (arStateName.QLength() != 0)
    {
        if (stateID != -1)
        {
            const int index = arStateMachine.getStateIndex(aiStateID);
            const hkbStateMachine::StateInfo& state = *arStateMachine.m_states[index];
            if (!(arStateName != state.m_name.cString()))
                return stateID;
        }

        int index = 0;
        if (index < arStateMachine.m_states.getSize())
        {
            // Q14: Test the matched ID before visiting the next state.
            do
            {
                if (foundID != -1)
                    break;
                const hkbStateMachine::StateInfo& state = *arStateMachine.m_states[index];
                if (arStateName == state.m_name.cString())
                    foundID = state.m_stateId;
                ++index;
            } while (index < arStateMachine.m_states.getSize());

            if (foundID == -1)
                return stateID;
            return foundID;
        }
    }

    return stateID;
}
}
}   // namespace f4m_14172f610

// @f4 0x14172f6f0
// `anonymous namespace'::GetIDFromIdentifier   bshkbsaveloadutils.cpp:1031
namespace f4m_14172f700 {
class BSBehaviorGraphSwapSingleton;
class BShkbAnimationGraph;
struct SubgraphIdentifier;
class hkbBehaviorGraph;
namespace BShkbAnimationGraphHelpers { BShkbAnimationGraph * GetGraphFromRootBehavior(hkbBehaviorGraph const &); }
int GetIDFromIdentifier_f(uint8_t *a1,int64_t a2,int64_t *a3, uint8_t *a4);
class BSBehaviorGraphSwapSingleton {
public:
    bool GetSubGraphID(BShkbAnimationGraph &, unsigned __int64, SubgraphIdentifier &);
};

extern uint8_t * DAT_145a58600;
uint8_t SubgraphIdentifier_ctor(int64_t *);

bool op_equals(uint8_t *, char *);

int GetIDFromIdentifier_f(uint8_t *a1,int64_t a2,int64_t *a3, uint8_t *a4)
{
    int64_t v1;
    bool v2;
    uint8_t *v3;
    int64_t v4;
    int v5;
    int v6;
    int v7;
    int64_t v8;
    int64_t home_10;
    int64_t *home_18;
    uint8_t *home_20;

    v7 = -1;
    v5 = 1;
    v6 = -1;
    if (1 < *(int *)(a2 + 0xd8)) {
        v8 = 8;
        home_18 = a3;
        home_20 = a4;
        do {
            if (v7 != -1) break;
            v3 = ((uint8_t *)(BShkbAnimationGraphHelpers::GetGraphFromRootBehavior(*(hkbBehaviorGraph const *)(a1))));
            v1 = *(int64_t *)(v8 + *(int64_t *)(a2 + 0xd0));
            v4 = *(int64_t *)(v1 + 0x58);
            if ((v4 == 0) || (*(char *)(v4 + 0x43) != '\x01')) {
                v4 = 0;
            }
            SubgraphIdentifier_ctor(&home_10);
            if (!((((v3 == (uint8_t *)0x0) || (v4 == 0)) || (v2 = ((BSBehaviorGraphSwapSingleton *)(DAT_145a58600))->GetSubGraphID(*(BShkbAnimationGraph *)(v3), *(uint64_t *)(v4 + 0x30), *(SubgraphIdentifier *)((uint8_t *)&home_10)), !v2)) || (home_10 != *home_18))) {
                v7 = *(int *)(v1 + 0x68);
            }
            else {
                if ((v6 == -1) && (v2 = op_equals(home_20, (char *)(*(uint64_t *)(v1 + 0x60) & 0xfffffffffffffffe)), v2)) {
                    v6 = *(int *)(v1 + 0x68);
                }
            }
            v5 = v5 + 1;
            v8 = v8 + 8;
        } while (v5 < *(int *)(a2 + 0xd8));
    }
    return (v7 != -1 ? v7 : v6);
}
}   // namespace f4m_14172f700

// @f4 0x14172f830
// `anonymous namespace'::GetSubgraphNodeIDPrefix   bshkbsaveloadutils.cpp:1052
namespace f4m_14172f840 {
// Private minimal layouts: the shared headers do not define these yet.
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

void SubgraphIdentifier_ctor(SubgraphIdentifier* self); // SubgraphIdentifier::SubgraphIdentifier

class BShkbAnimationGraph;
class hkbNode {
public:
    char pad0[0xd0];
};

struct SubgraphExtra {
    char pad0[0x40];
    uint16_t flags;
};

struct SubgraphNode {
    char pad0[0x30];
    uint64_t subgraphKey;
    char pad1[0x0b];
    uint8_t nodeKind;
    char pad2[0x7c];
    SubgraphExtra* extra;
};

struct hkbStateMachineStateInfo {
    char pad0[0x58];
    SubgraphNode* node;
};

struct StateArray {
    hkbStateMachineStateInfo** data;
    int size;
    hkbStateMachineStateInfo* operator[](int index) const { return data[index]; }
};

class hkbStateMachine : public hkbNode {
public:
    StateArray states;
};

class hkbBehaviorGraph {
public:
    hkbNode* getNodeClone(hkbNode* templateNode) const;
};

class BSBehaviorGraphSwapSingleton {
public:
    bool GetSubGraphID(BShkbAnimationGraph& graph, uint64_t key, SubgraphIdentifier& out);
};

namespace BShkbAnimationGraphHelpers {
BShkbAnimationGraph* GetGraphFromRootBehavior(const hkbBehaviorGraph& root);
}
namespace BSBehaviorGraphSwapUtils {
hkbStateMachine& GetTemplateStateMachine();
}
extern BSBehaviorGraphSwapSingleton* DAT_145a58600;

namespace {
// src: PC_PDB_2019 0x14172f840
unsigned short GetSubgraphNodeIDPrefix(const hkbBehaviorGraph& arRootBehavior, const SubgraphIdentifier& arIdentifierC)
{
    short prefix = 0;
    hkbStateMachine* machine = static_cast<hkbStateMachine*>(arRootBehavior.getNodeClone(&BSBehaviorGraphSwapUtils::GetTemplateStateMachine()));
    int i = 1;
    do {
        if (!machine || i >= machine->states.size)
            break;
        BShkbAnimationGraph* graph = BShkbAnimationGraphHelpers::GetGraphFromRootBehavior(arRootBehavior);
        hkbStateMachineStateInfo* state = machine->states[i];
        SubgraphNode* node = (state->node && state->node->nodeKind == 1) ? state->node : 0;
        SubgraphIdentifier identifierToTest;
        SubgraphIdentifier_ctor(&identifierToTest);
        if (graph && node && DAT_145a58600->GetSubGraphID(*graph, node->subgraphKey, identifierToTest)
            && identifierToTest.ulIdentifier == arIdentifierC.ulIdentifier) {
            prefix = node->extra ? (node->extra->flags & ~0x1ff) : 0;
        }
        ++i;
    } while (prefix == 0);
    return prefix;
}
}
}   // namespace f4m_14172f840

// @f4 0x14172f940
// `anonymous namespace'::ValidateFromStateMachineID   bshkbsaveloadutils.cpp:1071
namespace f4m_14172f950 {
// src: PC_PDB_2019 0x14172f950 `anonymous namespace'::ValidateFromStateMachineID
class BSFixedString;
bool operator==(const BSFixedString& a, const char* b);
bool operator!=(const BSFixedString& a, const char* b);
struct SM14172f950 { char pad[0x38]; unsigned __int64 name; unsigned short id; }; // src: reasoned
struct SMInfo14172f950 { SM14172f950* sm; char pad[0x28]; }; // src: reasoned
class hkbBehaviorGraph { public:
class GlobalTransitionData : public hkReferencedObject { // src: reasoned
public:
    SMInfo14172f950* infos; int count; char pad[0x34];
    hkMapBase<hkUlong, hkUlong> map;
};
    const GlobalTransitionData* getGlobalTransitionData() const; };

void ValidateFromStateMachineID_f(const hkbBehaviorGraph& arRootBehaviorC, const BSFixedString& arNameC, short& arStateMachineID)
{
    const hkbBehaviorGraph::GlobalTransitionData* data = arRootBehaviorC.getGlobalTransitionData();
    if (data) {
        data->addReference();
        const SM14172f950* sm = (const SM14172f950*)data->map.getWithDefault((unsigned short)arStateMachineID, 0);
        if (!sm || arNameC != (const char*)(sm->name & ~1ULL)) {
            bool found = false;
            for (short i = 0; i < data->count; ++i) {
                if (found) break;
                const SM14172f950* e = data->infos[i].sm;
                if (e && ((e->id ^ (unsigned short)arStateMachineID) & 0xfe00) == 0 && arNameC == (const char*)(e->name & ~1ULL)) {
                    arStateMachineID = e->id;
                    found = true;
                }
            }
        }
        data->removeReference();
    }
}
}   // namespace f4m_14172f950

// @f4 0x14172fc70
// `anonymous namespace'::CreateIntervalSaveInformation   bshkbsaveloadutils.cpp:1167
namespace f4m_14172fc80 {
struct Head_14172fc80
{
    char data[0x10];
};

struct Sub_14172fc80
{
    char pad00[8];
    uint32_t count;     // 0x08
};

struct Holder_14172fc80 : public Head_14172fc80, public Sub_14172fc80
{
};

struct Entry_14172fc80
{
    char pad00[0x50];
    Holder_14172fc80* holder;   // 0x50
};

struct Owner_14172fc80
{
    char pad00[0x68];
    void* handler;              // 0x68
};

struct Object_14172fc80
{
    char pad00[0xc0];
    int key;                    // 0xc0
    char pad0c4[0xc];
    Entry_14172fc80** entries;  // 0xd0
    char pad0d8[8];
    Holder_14172fc80* extra;    // 0xe0
    char pad0e8[0x18];
    char first[0x10];           // 0x100
    char second[0x10];          // 0x110
};

struct Context_14172fc80
{
    char pad00[0xc8];
    Owner_14172fc80* owner;     // 0xc8
};

int hkbStateMachine_getStateIndex(Object_14172fc80* object, int key);
int CreateIntervalSaveInformationHelper_f(void* handler, Object_14172fc80* object, Sub_14172fc80* list, void* slot, bool flag, void* out);

int CreateIntervalSaveInformation_f(Context_14172fc80* context, Object_14172fc80* object, void* out)
{
    int result = 0;
    if (context->owner && context->owner->handler)
    {
        void* handler = context->owner->handler;
        int index = hkbStateMachine_getStateIndex(object, object->key);
        Holder_14172fc80* holder = object->entries[index]->holder;
        if (holder && holder->count)
            result = CreateIntervalSaveInformationHelper_f(handler, object, holder, object->first, false, out);
        Holder_14172fc80* extra = object->extra;
        if (extra)
        {
            Sub_14172fc80* list = extra;
            if (list && list->count)
                result += CreateIntervalSaveInformationHelper_f(handler, object, list, object->second, true, out);
        }
    }
    return result;
}
}   // namespace f4m_14172fc80

// @f4 0x14172fd50
// `anonymous namespace'::ApplyIntervalSaveInformation   bshkbsaveloadutils.cpp:1197
namespace f4m_14172fd60 {
// src: PC_PDB_2019 0x14172fd60 (`anonymous namespace'::ApplyIntervalSaveInformation, BSAnimation/BShkbSaveLoadUtils.cpp)

bool operator==(const BSFixedString& lhs, const char* rhs);   // 0x141b42020

// src: PC_PDB_2019 (hkbStateMachine::TransitionInfo, 0x48 bytes)
struct hkbTransitionInfo {
    char pad00[0x30];
    int m_eventId;          // 0x30
    int m_toStateId;        // 0x34
    char pad38[0x0a];
    short m_flags;          // 0x42
    char pad44[4];
};

// src: PC_PDB_2019 (hkbStateMachine::TransitionInfoArray: hkReferencedObject + m_transitions)
struct hkbTransitionInfoArray : public hkReferencedObject {
    hkArray<hkbTransitionInfo> m_transitions;   // 0x10
};

// src: PC_PDB_2019 (hkbStateMachine::StateInfo)
struct hkbStateInfo {
    char pad00[0x50];
    hkbTransitionInfoArray* m_transitions;      // 0x50
    char pad58[8];
    unsigned __int64 m_name;                    // 0x60 (hkStringPtr)
};

// src: PC_PDB_2019 (layout of the used fields)
class hkbStateMachine {
public:
    int getStateIndex(int stateId) const;       // 0x14189bb90
    char pad00[0xc0];
    int m_currentStateId;                       // 0xc0
    char padc4[0x0c];
    hkArray<hkbStateInfo*> m_states;            // 0xd0
    hkbTransitionInfoArray* m_wildcardTransitions;   // 0xe0
    char pade8[0x18];
    hkArray<unsigned char> m_transitionFlags;   // 0x100
    hkArray<unsigned char> m_wildcardTransitionFlags;   // 0x110
};

// src: PC_PDB_2019 (hkbBehaviorGraphStringData)
struct hkbBehaviorGraphStringData {
    char pad00[0x10];
    hkArray<unsigned __int64> m_eventNames;     // 0x10 (hkStringPtr)
};

// src: PC_PDB_2019 (hkbBehaviorGraphData)
struct hkbBehaviorGraphData {
    char pad00[0x68];
    hkbBehaviorGraphStringData* m_stringData;   // 0x68
};

// src: PC_PDB_2019 (hkbBehaviorGraph)
class hkbBehaviorGraph {
public:
    char pad00[0xc8];
    hkbBehaviorGraphData* m_data;               // 0xc8
};

namespace BShkbUtils {
    // src: reasoned (24 bytes: two names and three flags)
    struct SavedIntervalTransitionInfo {
        BSFixedString kStateName;
        BSFixedString kEventName;
        bool bWildcard;
        bool bUseTriggerInterval;
        bool bUseInitiateInterval;
    };
}

// src: reasoned (BSScrapArray<BShkbUtils::SavedIntervalTransitionInfo>: scrap heap, buffer, capacity, size)
struct SavedIntervalArray {
    void* heap;
    BShkbUtils::SavedIntervalTransitionInfo* data;
    unsigned int capacity;
    unsigned int pad14;
    unsigned int size;      // 0x18 (BSTArrayBase after the 24-byte allocator)
};

void ApplyIntervalSaveInformation_f(const hkbBehaviorGraph& arLocalBehavior, hkbStateMachine& arStateMachine,
                   const SavedIntervalArray& arIntervalDataA, unsigned short usStartIndex, unsigned short usNumDataToUse)
{
    if (arLocalBehavior.m_data == 0)
        return;
    const hkbBehaviorGraphStringData* pStringData = arLocalBehavior.m_data->m_stringData;
    if (pStringData == 0)
        return;

    const hkbStateInfo* pState = arStateMachine.m_states[arStateMachine.getStateIndex(arStateMachine.m_currentStateId)];
    const hkArray<hkbTransitionInfo>* pStateTransitions = pState->m_transitions ? &pState->m_transitions->m_transitions : 0;
    hkArray<unsigned char>* pStateFlags = &arStateMachine.m_transitionFlags;
    const hkArray<hkbTransitionInfo>* pWildcardTransitions = !arStateMachine.m_wildcardTransitions ? 0 : &arStateMachine.m_wildcardTransitions->m_transitions;
    hkArray<unsigned char>* pWildcardFlags = &arStateMachine.m_wildcardTransitionFlags;

    unsigned int uiEnd = arIntervalDataA.size;
    if ((unsigned int)(usStartIndex + usNumDataToUse) < uiEnd)
        uiEnd = usStartIndex + usNumDataToUse;

    for (unsigned int i = usStartIndex; i < uiEnd; ++i) {
        const BShkbUtils::SavedIntervalTransitionInfo& rData = arIntervalDataA.data[i];
        const hkArray<hkbTransitionInfo>* pTransitions = rData.bWildcard ? pWildcardTransitions : pStateTransitions;
        hkArray<unsigned char>* pFlags = rData.bWildcard ? pWildcardFlags : pStateFlags;

        bool bFound = false;
        for (int j = 0; !bFound && pTransitions && j < pTransitions->getSize(); ++j) {
            const hkbTransitionInfo& rTransition = (*pTransitions)[j];
            if (!(rTransition.m_flags & 0x20) && ((rTransition.m_flags & 1) || (rTransition.m_flags & 2))) {
                int iToStateIndex = arStateMachine.getStateIndex(rTransition.m_toStateId);
                if (iToStateIndex >= 0 && iToStateIndex < arStateMachine.m_states.getSize() &&
                    rTransition.m_eventId >= 0 && rTransition.m_eventId <= pStringData->m_eventNames.getSize()) {
                    if (rData.kStateName == (const char*)(arStateMachine.m_states[iToStateIndex]->m_name & ~1ULL)) {
                        if (rData.kEventName == (const char*)(pStringData->m_eventNames[rTransition.m_eventId] & ~1ULL)) {
                            (*pFlags)[j] = rData.bUseTriggerInterval ? ((*pFlags)[j] | 2) : ((*pFlags)[j] & ~2);
                            (*pFlags)[j] = rData.bUseInitiateInterval ? ((*pFlags)[j] | 1) : ((*pFlags)[j] & ~1);
                            bFound = true;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14172fd60

// @f4 0x141730120
// `anonymous namespace'::ApplyLoadedGamebryoSequenceGenertorData   bshkbsaveloadutils.cpp:1268
namespace f4m_141730130 {
// (anonymous namespace)::ApplyLoadedGamebryoSequenceGenertorData (0x141730130): hands a sequence generator the value
// loaded for it, when there is one.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    __forceinline bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
__forceinline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                        public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                           BSTScatterTableDefaultHashPolicy<Key>,
                                                                           BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                           8> >
{
};

class hkbContext;

class BGSGamebryoSequenceGenerator
{
public:
    virtual ~BGSGamebryoSequenceGenerator();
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
    virtual void VA0();
    virtual void VA8();
    virtual void VB0();
    virtual void VB8();
    virtual void VC0();
    virtual void VC8();
    virtual void SetLoadedValue(const hkbContext& arContext, float afValue);    // d0
};

namespace
{
    void ApplyLoadedGamebryoSequenceGenertorData(const hkbContext& arContext, const BSFixedString& arPrependedGeneratorName,
                                                 const BSTScrapHashMap<BSFixedString, float>& arSequenceGeneratorData,
                                                 BGSGamebryoSequenceGenerator& arSequenceGeneratorToLoad);

    // src: PC_PDB_2019 0x141730130
    void ApplyLoadedGamebryoSequenceGenertorData(const hkbContext& arContext, const BSFixedString& arPrependedGeneratorName,
                                                 const BSTScrapHashMap<BSFixedString, float>& arSequenceGeneratorData,
                                                 BGSGamebryoSequenceGenerator& arSequenceGeneratorToLoad)
    {
        const BSFixedString* const& rpName = &arPrependedGeneratorName;
        float fValue;
        if (arSequenceGeneratorData.GetValue(*rpName, fValue))
            arSequenceGeneratorToLoad.SetLoadedValue(arContext, fValue);
    }
}

// Keeps the anonymous-namespace function emitted.
void (*const FUN_141730130_ref)(const hkbContext&, const BSFixedString&, const BSTScrapHashMap<BSFixedString, float>&,
                                BGSGamebryoSequenceGenerator&) = ApplyLoadedGamebryoSequenceGenertorData;
}   // namespace f4m_141730130

// @f4 0x1417301e0
// `anonymous namespace'::ApplyLoadedLayerGeneratorData   bshkbsaveloadutils.cpp:1311
namespace f4m_1417301f0 {
extern "C" const float DAT_142c48d60;             // 1.0f // src: PDB 1.10.155
extern "C" int FindAppropriateLayerIndex_f(void* layers, int index, const void* name); // FindAppropriateLayerIndex // src: PDB 1.10.155

struct SavedLayerGeneratorData
{
    int m_layerStartIndex;          // 0x00
    unsigned int m_numberOfLayers;  // 0x04
};

struct SavedLayerData
{
    char pad0[8];
    float m_onFraction;         // 0x08
    signed char m_fadingState;  // 0x0c
    char padD[3];
};

struct SavedLayerDataArray
{
    char pad0[8];
    SavedLayerData* pBuffer;    // 0x08
};

struct hkbLayer
{
    char pad0[0x48];
    float m_fadeInDuration;     // 0x48
    float m_fadeOutDuration;    // 0x4c
};

struct LayerInternalState
{
    float m_weight;             // 0x00
    float m_timeElapsed;        // 0x04
    float m_onFraction;         // 0x08
    signed char m_fadingState;  // 0x0c
    char padD[3];
};

struct LayerArray
{
    hkbLayer** m_data;          // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

struct InternalStateArray
{
    LayerInternalState* m_data; // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

struct hkbContext;

struct hkbLayerGenerator
{
    virtual void vf0() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void vf3() {}
    virtual void vf4() {}
    virtual void vf5() {}
    virtual void vf6() {}
    virtual void vf7() {}
    virtual int update(const hkbContext* arContext, float arDeltaTime) { return 0; }   // slot 8 // src: PDB 1.10.155

    char pad8[0x80];                            // 0x08
    LayerArray m_layers;                        // 0x88
    short m_indexOfSyncMasterChild;             // 0x98
    unsigned short m_flags;                     // 0x9a
    int m_numActiveLayers;                      // 0x9c
    InternalStateArray m_layerInternalStates;   // 0xa0
};

// ApplyLoadedLayerGeneratorData // src: PDB 1.10.155
void ApplyLoadedLayerGeneratorData_f(const hkbContext* arContext, hkbLayerGenerator* arLayerGenerator,
                   const SavedLayerGeneratorData* arLayerGeneratorData,
                   const SavedLayerDataArray* arLayerData)
{
    unsigned int i = 0;
    if (i < arLayerGeneratorData->m_numberOfLayers)
    {
        const float one = DAT_142c48d60;
        do
        {
            const SavedLayerData* layerData =
                &arLayerData->pBuffer[arLayerGeneratorData->m_layerStartIndex + i];

            const int index = FindAppropriateLayerIndex_f(&arLayerGenerator->m_layers, i, layerData);

            hkbLayer* layer;
            if (index != -1)
                layer = arLayerGenerator->m_layers.m_data[index];
            else
                layer = nullptr;

            std::atomic_signal_fence(std::memory_order_seq_cst);

            LayerInternalState* state;
            if (index == -1)
                state = nullptr;
            else if (index < 0 || index >= arLayerGenerator->m_layerInternalStates.m_size)
                state = nullptr;
            else
                state = &arLayerGenerator->m_layerInternalStates.m_data[index];

            if (layer != nullptr && state != nullptr)
            {
                const signed char fadeState = layerData->m_fadingState;
                state->m_fadingState = fadeState;
                const float onFraction = layerData->m_onFraction;
                state->m_onFraction = onFraction;

                switch (fadeState)
                {
                case 1: // FADING_STATE_IN // src: PDB 1.10.155
                    state->m_timeElapsed = onFraction * layer->m_fadeInDuration;
                    break;
                case 2: // FADING_STATE_OUT // src: PDB 1.10.155
                    state->m_timeElapsed = (one - onFraction) * layer->m_fadeOutDuration;
                    break;
                }
            }
            ++i;
        } while (i < arLayerGeneratorData->m_numberOfLayers);
    }

    if (arLayerGeneratorData->m_numberOfLayers > 0)
        arLayerGenerator->update(arContext, 0.0f);
}
}   // namespace f4m_1417301f0

// @f4 0x141730320
// `anonymous namespace'::ApplyManualSelectorGeneratorData   bshkbsaveloadutils.cpp:1344
namespace f4m_141730330 {
class hkbBehaviorGraph;
class hkbNode;
class hkbGenerator;
class hkbTransitionEffect;

struct hkbCharacter {
    hkUint8 m_pad0[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;

    __forceinline hkbBehaviorGraph* getBehavior() const {
        return m_behavior ? m_behavior : m_character->m_behaviorGraph;
    }
};

class hkbBehaviorGraph {
public:
    hkUint16 getUniqueIdForTransitionEffect();
    void requestUpdateActiveNodes(const hkbContext& ctx, hkbNode* node, bool force);
};

class hkbTransitionEffect {
public:
    virtual ~hkbTransitionEffect();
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
    virtual hkbTransitionEffect* clone(hkbBehaviorGraph* behavior);

    hkUint8 m_pad8[0x38];
    hkUint16 m_id;
    hkUint8 m_pad42[0x56];
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

class hkbStateMachine {
public:
    struct ActiveTransitionInfo {
        struct NestedInfo {
            hkInt16 m_a;
            hkInt16 m_b;
            hkInt16 m_c;
            NestedInfo() : m_a(-2), m_b(-1), m_c(-1) {}
        };
        hkbTransitionEffect* m_transitionEffect;
        void* m_transitionEffectInternalStateInfo;
        NestedInfo m_n1;
        NestedInfo m_n2;
        int m_fromStateIndex;
        int m_toStateIndex;
        int m_pad24;

        ActiveTransitionInfo()
            : m_transitionEffectInternalStateInfo(0)
        {}

        ~ActiveTransitionInfo();
    };

    hkUint8 m_pad0[0x88];
    hkArray<hkbGenerator*> m_states;
    hkUint8 m_pad98[0x10];
    hkBool m_echoNextUpdate;
    hkUint8 m_padA9[7];
    hkbTransitionEffect* m_wildcardTransition;
    hkInt16 m_currentStateIndex;
    hkInt16 m_previousStateIndex;
    hkUint8 m_padBC[4];
    hkArray<ActiveTransitionInfo> m_activeTransitions;
};

struct StateSnapshot {
    hkUint8 m_pad0[8];
    hkInt16 m_currentStateId;
    hkUint16 m_startTransitionIndex;
    hkUint16 m_numTransitions;
};

struct TransitionEntry {
    hkUint8 m_pad0[8];
    hkUint8 m_fromStateInfo[0x10];
    hkUint8 m_toStateInfo[0x20];
    int m_toStateId;
    hkUint8 m_pad3C[8];
    hkInt16 m_fromStateId;
    hkUint8 m_pad46[2];
};

struct TransitionStorage {
    hkUint8 m_pad0[8];
    TransitionEntry* m_data;
    hkUint8 m_pad10[8];
    hkUint32 m_size;
};

extern "C" int GetManualSelectorIndexFromIndexAndName_f(hkbStateMachine* sm, int stateId, const void* info);

void restoreStateMachineTransitions(
    const hkbContext& ctx,
    hkbStateMachine* sm,
    const StateSnapshot* snapshot,
    const TransitionStorage* storage)
{
    hkUint32 endIdx = (hkUint32)snapshot->m_startTransitionIndex + (hkUint32)snapshot->m_numTransitions;
    hkUint32 maxEnd = storage->m_size;
    if (endIdx < maxEnd) {
        maxEnd = endIdx;
    }

    hkArray<hkbStateMachine::ActiveTransitionInfo>& activeTransitions = sm->m_activeTransitions;
    bool changed = false;
    if (activeTransitions.getSize() > 0) {
        activeTransitions.clear();
        changed = true;
    }

    int stateIdx = GetManualSelectorIndexFromIndexAndName_f(sm, (int)snapshot->m_currentStateId, snapshot);
    if ((hkUint32)stateIdx <= (hkUint32)sm->m_states.getSize()) {
        changed = (sm->m_currentStateIndex != (hkInt16)stateIdx) || changed;
        sm->m_currentStateIndex = (hkInt16)stateIdx;
        if (!sm->m_echoNextUpdate) {
            sm->m_previousStateIndex = (hkInt16)stateIdx;
        }
    }

    for (hkUint32 i = snapshot->m_startTransitionIndex; sm->m_wildcardTransition && ctx.getBehavior() && i < maxEnd; ++i) {
        const TransitionEntry& entry = storage->m_data[i];
        int toIdx = GetManualSelectorIndexFromIndexAndName_f(sm, entry.m_toStateId, &entry.m_toStateInfo);
        int fromIdx = (entry.m_fromStateId >= 0)
            ? GetManualSelectorIndexFromIndexAndName_f(sm, entry.m_fromStateId, &entry.m_fromStateInfo)
            : (int)entry.m_fromStateId;

        hkbGenerator* fromGen;
        if (fromIdx >= 0) {
            fromGen = sm->m_states[fromIdx];
        } else if (activeTransitions.getSize() > 0) {
            fromGen = (hkbGenerator*)activeTransitions.back().m_transitionEffect;
        } else {
            fromGen = 0;
        }

        hkbGenerator* toGen = ((hkUint32)toIdx < (hkUint32)sm->m_states.getSize()) ? sm->m_states[toIdx] : 0;
        if (fromGen && toGen) {
            hkbTransitionEffect* te = sm->m_wildcardTransition->clone(ctx.getBehavior());
            te->m_fromGenerator = fromGen;
            te->m_toGenerator = toGen;
            te->m_id = ctx.getBehavior()->getUniqueIdForTransitionEffect();
            hkbStateMachine::ActiveTransitionInfo& info = activeTransitions.expandOne();
            info.m_fromStateIndex = fromIdx;
            info.m_toStateIndex = toIdx;
            info.m_transitionEffect = te;
        }
    }

    if ((changed || snapshot->m_numTransitions > 0) && ctx.getBehavior()) {
        ctx.getBehavior()->requestUpdateActiveNodes(ctx, (hkbNode*)sm, true);
    }
}
}   // namespace f4m_141730330

// @f4 0x141730640
// `anonymous namespace'::CopyToLookAtModifierBoneData   bshkbsaveloadutils.cpp:66
namespace f4m_141730650 {
// Sixteen and forty-eight bytes of floats, copied whole.
struct FloatBlock16
{
	float m_f00, m_f04, m_f08, m_f0C;
};

struct FloatBlock48
{
	float m_f00, m_f04, m_f08, m_f0C, m_f10, m_f14, m_f18, m_f1C, m_f20, m_f24, m_f28, m_f2C;
};

// The destination: the parts written by CopyToLookAtModifierBoneData_f at their offsets.
struct StateTarget
{
	uint64_t     unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;  // 000-03F
	uint64_t     unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;  // 040-07F
	uint64_t     unk080, unk088;                                                  // 080-08F
	FloatBlock16 m_block090;  // 090
	FloatBlock16 m_block0A0;  // 0A0
	uint32_t     m_value0B0;  // 0B0
	uint32_t     unk0B4;      // 0B4
	uint64_t     unk0B8, unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0;  // 0B8-0F7
	uint64_t     unk0F8, unk100, unk108, unk110, unk118;                          // 0F8-11F
	uint32_t     m_value120;  // 120
	uint32_t     m_value124;  // 124
	uint64_t     unk128;      // 128
	FloatBlock48 m_block130;  // 130
	FloatBlock48 m_block160;  // 160
	uint32_t     m_value190;  // 190
	uint32_t     m_value194;  // 194
	uint64_t     unk198;      // 198
	FloatBlock48 m_block1A0;  // 1A0
	FloatBlock48 m_block1D0;  // 1D0
	uint32_t     m_value200;  // 200
	uint32_t     m_value204;  // 204
};

// The packed source state.
struct PackedState
{
	FloatBlock16 m_block00;  // 00
	FloatBlock16 m_block10;  // 10
	uint32_t     m_value20;  // 20
	uint32_t     m_value24;  // 24
	uint32_t     m_value28;  // 28
	FloatBlock48 m_block2C;  // 2C
	FloatBlock48 m_block5C;  // 5C
	uint32_t     m_value8C;  // 8C
	uint32_t     m_value90;  // 90
	FloatBlock48 m_block94;  // 94
	FloatBlock48 m_blockC4;  // C4
	uint32_t     m_valueF4;  // F4
	uint32_t     m_valueF8;  // F8

	void CopyToLookAtModifierBoneData_f(StateTarget* a_target);
};

void PackedState::CopyToLookAtModifierBoneData_f(StateTarget* a_target)
{
	memcpy_s(&a_target->m_block090, sizeof(FloatBlock16), &m_block00, sizeof(FloatBlock16));
	memcpy_s(&a_target->m_block0A0, sizeof(FloatBlock16), &m_block10, sizeof(FloatBlock16));
	a_target->m_value0B0 = m_value20;
	a_target->m_value120 = m_value24;
	a_target->m_value124 = m_value28;
	memcpy_s(&a_target->m_block130, sizeof(FloatBlock48), &m_block2C, sizeof(FloatBlock48));
	memcpy_s(&a_target->m_block160, sizeof(FloatBlock48), &m_block5C, sizeof(FloatBlock48));
	a_target->m_value190 = m_value8C;
	a_target->m_value194 = m_value90;
	memcpy_s(&a_target->m_block1A0, sizeof(FloatBlock48), &m_block94, sizeof(FloatBlock48));
	memcpy_s(&a_target->m_block1D0, sizeof(FloatBlock48), &m_blockC4, sizeof(FloatBlock48));
	a_target->m_value200 = m_valueF4;
	a_target->m_value204 = m_valueF8;
}
}   // namespace f4m_141730650

// @f4 0x141730750
// `anonymous namespace'::GetIdentifierForStateIndex   bshkbsaveloadutils.cpp:88
namespace f4m_141730760 {
struct Inner_141730760 {
    char pad0[0x30];
    void* field30;
    char pad38[0x0b];
    uint8_t kind;
};

struct Entry_141730760 {
    char pad[0x58];
    Inner_141730760* inner;
};

struct Owner_141730760 {
    char pad[0xd0];
    Entry_141730760** entries;
    int count;
};

extern void* DAT_145a58600;
void* BShkbAnimationGraphHelpers_GetGraphFromRootBehavior(void* self);
bool BSBehaviorGraphSwapSingleton_GetSubGraphID(void* a, void* b, void* c, void* d);

static Inner_141730760* GetInner(Owner_141730760* o, int i)
{
    Inner_141730760* p = o->entries[i]->inner;
    return p && p->kind == 1 ? p : 0;
}
bool GetIdentifierForStateIndex_f(void* self, Owner_141730760* owner, int index, void* arg)
{
    bool result = false;
    if (index > 0 && index < owner->count) {
        void* target = BShkbAnimationGraphHelpers_GetGraphFromRootBehavior(self);
        Inner_141730760* inner = GetInner(owner, index);
        if (target && inner)
            result = BSBehaviorGraphSwapSingleton_GetSubGraphID(DAT_145a58600, target, inner->field30, arg);
    }
    return result;
}
}   // namespace f4m_141730760

// @f4 0x1417307e0
// `anonymous namespace'::GetIdentifierForStateID   bshkbsaveloadutils.cpp:106
namespace f4m_1417307f0 {
extern "C" uint32_t hkbStateMachine_getStateIndex(void* self, uint32_t value);
extern "C" void GetIdentifierForStateIndex_f(void* self, void* ptr, uint32_t value, void* arg);

extern "C" void GetIdentifierForStateID_f(void* self, void* ptr, uint32_t value, void* arg)
{
    uint32_t result = hkbStateMachine_getStateIndex(ptr, value);
    GetIdentifierForStateIndex_f(self, ptr, result, arg);
}
}   // namespace f4m_1417307f0

// @f4 0x141730830
// `anonymous namespace'::CreateIntervalSaveInformationHelper   bshkbsaveloadutils.cpp:1135
namespace f4m_141730840 {
// CreateIntervalSaveInformationHelper  // src: PC_PDB_2019 0x141730840

// A string handle whose storage is interned. // src: PDB 1.10.155
struct BSFixedString
{
    const char* m_handle;
};

extern "C" void BSFixedString_ctor_2(BSFixedString* self); // BSFixedString::BSFixedString
extern "C" void BSFixedString_ctor_3(BSFixedString* self, const BSFixedString* source); // copy ctor
extern "C" BSFixedString* BSFixedString_op_shift_left(BSFixedString* self, const char* text); // operator<<
extern "C" void BSFixedString_dtor(BSFixedString* self); // BSFixedString::~BSFixedString
extern "C" int hkbStateMachine_getStateIndex(const void* stateMachine, int stateId); // hkbStateMachine::getStateIndex
extern "C" void* BSTObjectArena_Reserve(void* arena); // BSTObjectArena::Reserve

// src: PDB 1.10.155
struct hkbStateMachine
{
    struct TransitionInfo
    {
        char pad0[0x30];
        int m_eventId;      // 0x30
        int m_toStateId;    // 0x34
        char pad38[0x0a];
        unsigned short m_flagsStorage; // 0x42
        char pad44[0x04];
    };

    struct StateInfo
    {
        char pad0[0x60];
        hkStringPtr m_name; // 0x60
    };

    char pad0[0xd0];
    hkArray<StateInfo*, hkContainerHeapAllocator> m_states; // 0xd0
};

// src: PDB 1.10.155
struct hkbBehaviorGraphStringData
{
    char pad0[0x10];
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_eventNames; // 0x10
};

// src: PDB 1.10.155
struct BSTObjectArenaStub
{
    char pad[0x40];
};

namespace BShkbUtils
{
// src: PDB 1.10.155
struct SavedIntervalTransitionInfo
{
    BSFixedString ToStateName;    // 0x00
    BSFixedString EventName;      // 0x08
    bool bWildcardTransition;     // 0x10
    bool bInsideInitiateInterval; // 0x11
    bool bInsideTriggerInterval;  // 0x12
};
} // namespace BShkbUtils

unsigned int CreateIntervalSaveInformationHelper_f(
    const hkbBehaviorGraphStringData& arStringData,
    const hkbStateMachine& arStateMachine,
    const hkArray<hkbStateMachine::TransitionInfo, hkContainerHeapAllocator>& arTransitionA,
    const hkArray<unsigned char, hkContainerHeapAllocator>& arTransitionFlagA,
    bool abForWildcardC,
    BSTObjectArenaStub& arIntervalDataA)
{
    unsigned int savedCount = 0;

    for (int i = 0; i < arTransitionA.getSize(); ++i)
    {
        const hkbStateMachine::TransitionInfo& transition = arTransitionA[i];
        unsigned short flags = transition.m_flagsStorage;
        if ((flags & 0x20) == 0 && ((flags & 1) != 0 || (flags & 2) != 0))
        {
            int stateIndex = hkbStateMachine_getStateIndex(&arStateMachine, transition.m_toStateId);
            if (stateIndex >= 0 && stateIndex < arStateMachine.m_states.getSize())
            {
                if (transition.m_eventId >= 0 &&
                    transition.m_eventId <= arStringData.m_eventNames.getSize())
                {
                    BShkbUtils::SavedIntervalTransitionInfo info;
                    BSFixedString_ctor_2(&info.ToStateName);
                    BSFixedString_ctor_2(&info.EventName);
                    BSFixedString_op_shift_left(&info.ToStateName,
                                  arStateMachine.m_states[stateIndex]->m_name.cString());
                    BSFixedString_op_shift_left(&info.EventName,
                                  arStringData.m_eventNames[transition.m_eventId].cString());
                    info.bWildcardTransition = abForWildcardC;
                    info.bInsideInitiateInterval = (arTransitionFlagA[i] & 2) != 0;
                    info.bInsideTriggerInterval = (arTransitionFlagA[i] & 1) != 0;

                    void* storage = BSTObjectArena_Reserve(&arIntervalDataA);
                    if (storage != nullptr)
                    {
                        BShkbUtils::SavedIntervalTransitionInfo* saved =
                            static_cast<BShkbUtils::SavedIntervalTransitionInfo*>(storage);
                        BSFixedString_ctor_3(&saved->ToStateName, &info.ToStateName);
                        BSFixedString_ctor_3(&saved->EventName, &info.EventName);
                        saved->bWildcardTransition = info.bWildcardTransition;
                        saved->bInsideInitiateInterval = info.bInsideInitiateInterval;
                        saved->bInsideTriggerInterval = info.bInsideTriggerInterval;
                    }
                    ++savedCount;
                    BSFixedString_dtor(&info.EventName);
                    BSFixedString_dtor(&info.ToStateName);
                }
            }
        }
    }
    return savedCount;
}
}   // namespace f4m_141730840

// @f4 0x1417309f0
// `anonymous namespace'::FindAppropriateLayerIndex   bshkbsaveloadutils.cpp:1280
namespace f4m_141730a00 {
// src: PC_PDB_2019 0x141730a00 (BSAnimation/BShkbSaveLoadUtils.cpp)
// `anonymous namespace'::FindAppropriateLayerIndex: keeps the saved layer index when that layer's generator still has
// the saved name, otherwise searches the layers for the first generator with that name (-1 when none).

bool operator==(const BSFixedString& arLHS, const char* apRHS);

// src: Havok (hkStringPtr: the low bit of the pointer flags an owned copy)
class hkStringPtr
{
public:
    enum
    {
        OWNED_FLAG = 0x1
    };

    const char* cString() const { return (const char*)((unsigned __int64)m_stringAndFlag & ~(unsigned __int64)OWNED_FLAG); }

    const char* m_stringAndFlag;
};

// src: Havok (hkbGenerator, reduced: hkbNode::m_name at +0x38)
class hkbGenerator
{
public:
    const char* getName() const { return m_name.cString(); }

    char unk00[0x38];
    hkStringPtr m_name;   // +0x38
};

// src: Havok (hkbLayer, reduced)
class hkbLayer
{
public:
    char unk00[0x30];
    hkbGenerator* m_generator;   // +0x30
};

struct hkContainerHeapAllocator
{
};

// src: Havok (hkArray, reduced)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace
{
    bool IsLayerNamed(const hkbLayer* apLayer, const BSFixedString& arName)
    {
        return apLayer && apLayer->m_generator && arName == apLayer->m_generator->getName();
    }

    unsigned int FindAppropriateLayerIndex(const hkArray<hkbLayer*, hkContainerHeapAllocator>& arLayers,
                                           unsigned int aIndex, const BSFixedString& arLayersGeneratorName)
    {
        const unsigned int uiNumLayers = arLayers.getSize();
        unsigned int uiIndex = aIndex;
        if (!(aIndex < uiNumLayers && IsLayerNamed(arLayers[aIndex], arLayersGeneratorName)))
            uiIndex = (unsigned int)-1;

        for (unsigned int i = 0; uiIndex == (unsigned int)-1 && i < uiNumLayers; ++i)
        {
            if (IsLayerNamed(arLayers[i], arLayersGeneratorName))
                uiIndex = i;
        }
        return uiIndex;
    }
}
}   // namespace f4m_141730a00

// @f4 0x141730ab0
// `anonymous namespace'::GetManualSelectorIndexFromIndexAndName   bshkbsaveloadutils.cpp:1295
namespace f4m_141730ac0 {
class BSFixedString {const char* pData;};
extern bool operator==(const BSFixedString&,const char*);
class GeneratorNameStorage {const char* m_stringAndFlag;public:const char* cString() const {return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_stringAndFlag)&~static_cast<uintptr_t>(1));}};
class hkbGenerator
{
    unsigned char nodeLayout[56];
    GeneratorNameStorage m_name;
    unsigned char generatorLayout[72];
public:
    const char* getName() const {return m_name.cString();}
};
class hkbManualSelectorGenerator : public hkbGenerator {public: hkArray<hkbGenerator*> m_generators;};
inline bool GeneratorMatchesName(const hkbManualSelectorGenerator& selector,unsigned int index,const BSFixedString& name)
{
    if(index>=static_cast<unsigned int>(selector.m_generators.getSize())) return false;
    const hkbGenerator* generator=selector.m_generators[static_cast<int>(index)];
    return generator && name==generator->getName();
}
// src: PC_PDB_2019 0x141730ac0
unsigned int GetManualSelectorIndexFromIndexAndName(const hkbManualSelectorGenerator& arManualSelector,unsigned int aIndex,const BSFixedString& arGeneratorName)
{
    const unsigned int count=arManualSelector.m_generators.getSize();
    unsigned int result=aIndex;
    if(!GeneratorMatchesName(arManualSelector,aIndex,arGeneratorName)) result=0xffffffff;
    unsigned int index=0;
    if(result==0xffffffff) {
        while(result==0xffffffff) {
            if(index>=count) break;
            const hkbGenerator* generator=arManualSelector.m_generators[static_cast<int>(index)];
            if(generator && arGeneratorName==generator->getName()) result=index;
            ++index;
        }
    }
    return result;
}
}   // namespace f4m_141730ac0

// @f4 0x141730b80
// <lambda_3007bda638766d45481b1c6ed7ecf7ee>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141730b90 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3007bda6_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141730b90

// @f4 0x141730c10
// <lambda_b2285848f3cf9cd9bf309976657783ab>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141730c20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b2285848_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141730c20

// @f4 0x141730c60
// <lambda_b2285848f3cf9cd9bf309976657783ab>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141730c70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b2285848(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141730c70

// @f4 0x141730cc0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLayerGeneratorData>,BSTObjectArenaScrapAlloc,32>::Add<BSFixedString const &,BShkbUtils::SavedLayerGeneratorData const &>   bstobjectarena.h:207
namespace f4m_141730cd0 {
extern "C" void* BSTObjectArena_Reserve_2(void* self);
extern "C" void BSFixedString_ctor_3(void* self, void* src);

struct Cls_141730cd0 {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add(Cls_141730cd0* self, void* src, void** value)
{
    void* obj = BSTObjectArena_Reserve_2(self);
    if (obj != nullptr) {
        BSFixedString_ctor_3(obj, src);
        *reinterpret_cast<void**>(static_cast<uint8_t*>(obj) + 8) = *value;
    }
    return self->count - 1;
}
}   // namespace f4m_141730cd0

// @f4 0x141730d20
// BSTObjectArena<BSTTuple<BSFixedString,short>,BSTObjectArenaScrapAlloc,32>::Add<BSFixedString const &,short>   bstobjectarena.h:207
namespace f4m_141730d30 {
extern "C" void* BSTObjectArena_Reserve_3(void* self);
extern "C" void BSFixedString_ctor_3(void* self, void* src);

struct Cls_141730d30 {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add_2(Cls_141730d30* self, void* src, uint16_t value)
{
    void* node = BSTObjectArena_Reserve_3(self);
    if (node != nullptr) {
        BSFixedString_ctor_3(node, src);
        *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(node) + 8) = value;
    }
    return self->count - 1;
}
}   // namespace f4m_141730d30

// @f4 0x141730d80
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>,BSTObjectArenaScrapAlloc,32>::Add<BSFixedString const &,BShkbUtils::SavedManualSelectorGeneratorData>   bstobjectarena.h:207
namespace f4m_141730d90 {
extern uint64_t BSTObjectArena_Reserve_4(void);
extern void BSFixedString_ctor_3(uint64_t, uint64_t);
extern void BSFixedString_dtor(uint64_t);

static inline void CopyWords(uint16_t *dst, const uint16_t *src)
{
  uint16_t *d = dst;
  const uint16_t *s = src;
  *d++ = *s++;
  *d++ = *s++;
  *d = *s;
}

int BSTObjectArena_Add_3(int64_t argument1,uint64_t argument2,int64_t argument3)
{
  int value1;
  uint64_t value2;

  value2 = BSTObjectArena_Reserve_4();
  if (value2 != 0) {
    BSFixedString_ctor_3((uint64_t)(value2), (uint64_t)(argument2));
    BSFixedString_ctor_3((uint64_t)(value2 + 8), (uint64_t)(argument3));
    CopyWords((uint16_t *)(value2 + 0x10), (const uint16_t *)(argument3 + 8));
  }
  value1 = *(int *)(argument1 + 0x38);
  BSFixedString_dtor((uint64_t)(argument3));
  return value1 + -1;
}
}   // namespace f4m_141730d90

// @f4 0x141730e00
// BSTObjectArena<BShkbUtils::SavedLayerData,BSTObjectArenaScrapAlloc,32>::Add<BSFixedString,float,unsigned char>   bstobjectarena.h:220
namespace f4m_141730e10 {
extern "C" void* BSTObjectArena_Reserve_5(void* self, void* a, float b);
extern "C" void BSFixedString_ctor_3(void* self, const void* other);
extern "C" void BSFixedString_dtor(void* self);

struct Cls_141730e10 {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct Node_141730e10 {
    uint8_t unk00[8];
    float unk08;
    uint8_t unk0c;
};

extern "C" uint32_t BSTObjectArena_Add_4(Cls_141730e10* self, void* str, float f, uint8_t flag)
{
    void* node = BSTObjectArena_Reserve_5(self, str, f);
    if (node != nullptr) {
        BSFixedString_ctor_3(node, str);
        static_cast<Node_141730e10*>(node)->unk0c = flag;
        static_cast<Node_141730e10*>(node)->unk08 = f;
    }
    uint32_t count = self->unk38;
    BSFixedString_dtor(str);
    return count - 1;
}
}   // namespace f4m_141730e10

// @f4 0x141730e70
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:342
namespace f4m_141730e80 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

struct LookupTable
{
    uint32_t freeCount;
    uint32_t capacity;
    Entry* entries;
    const Entry* chainEnd;

    Entry* Find(Entry* buckets, uint32_t hash, const void* const& key) const
    {
        Entry* found = 0;
        if (buckets)
        {
            const size_t index = size_t(capacity - 1) & size_t(hash);
            Entry* entry = buckets + index;
            if (entry && entry->next)
            {
                const void* searchKey = key;
                do
                {
                    if (entry->key == searchKey)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }

    bool BSTScatterTableKernel_GetAt(Entry* buckets, uint32_t hash, const void* const& key, void*& value) const;
};

bool LookupTable::BSTScatterTableKernel_GetAt(Entry* buckets, uint32_t hash, const void* const& key, void*& value) const
{
    Entry* entry = Find(buckets, hash, key);
    const bool found = entry ? true : false;
    if (found)
    {
        value = entry->value;
    }
    return found;
}
}   // namespace f4m_141730e80

// @f4 0x141730ee0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableSc   bstscattertable.h:342
namespace f4m_141730ef0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& other);
    bool operator==(const BSFixedString& o) const { return pData == o.pData; }
    const void* pData;
};

namespace BShkbUtils {
struct SavedManualSelectorGeneratorData
{
    BSFixedString CurrentGeneratorName;            // 0x00
    short CurrentGeneratorIndex;                   // 0x08
    unsigned short ActiveTransitionInfoArrayIndex; // 0x0a
    unsigned short NumActiveTransitions;           // 0x0c
};
}

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;                                         // 0x00
    V value;                                       // 0x08
    BSTScatterTableEntry* pNext;                   // 0x18
};
template <class E> class BSTScatterTableScrapAllocator {};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    template <class T>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, T& aValue) const;

    unsigned int pad00;
    unsigned int uiSize;                           // 0x04
    unsigned int uiFree;                           // 0x08
    unsigned int uiLastFree;                       // 0x0c
    entry_type* pTerminator;                       // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage> >, 8> SelectorTraits;

// src: PC_PDB_2019 0x141730ef0
template <>
template <>
bool BSTScatterTableKernel<SelectorTraits>::GetAt<BShkbUtils::SavedManualSelectorGeneratorData>(const entry_type* apTable, unsigned int auiHashValue, const BSFixedString& aKey, BShkbUtils::SavedManualSelectorGeneratorData& aValue) const
{
    const entry_type* found = 0;
    if (apTable)
    {
        const entry_type* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != pTerminator);
        }
    }
    bool result = found != 0;
    if (result)
    {
        aValue.CurrentGeneratorName = found->value.CurrentGeneratorName;
        aValue.CurrentGeneratorIndex = found->value.CurrentGeneratorIndex;
        aValue.ActiveTransitionInfoArrayIndex = found->value.ActiveTransitionInfoArrayIndex;
        aValue.NumActiveTransitions = found->value.NumActiveTransitions;
    }
    return result;
}
}   // namespace f4m_141730ef0

// @f4 0x141730fd0
// hkArrayUtil::destruct<hkbStateMachine::ActiveTransitionInfo>   hkarrayutil.inl:66
namespace f4m_141730fe0 {
// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// src: RTTI (class key)
class hkbStateMachine {
public:
    // class key unknown (no RTTI)
    struct ActiveTransitionInfo {
    public:
        // hkbStateMachine::ActiveTransitionInfo::~ActiveTransitionInfo  // src: modding community (Buffout 4 PDB)
        void hkbStateMachine_ActiveTransitionInfo_dtor();
    
        uint8_t data[0x28];  // src: reasoned (the loop step)
    };
};

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor);
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<hkbStateMachine::ActiveTransitionInfo>(hkbStateMachine::ActiveTransitionInfo* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].hkbStateMachine_ActiveTransitionInfo_dtor();
    }
}
}   // namespace f4m_141730fe0

// @f4 0x141731010
// BSScrapArray<BShkbUtils::SavedLookAtModifierBoneData>::BSScrapArray<BShkbUtils::SavedLookAtModifierBoneData>   bsscraparray.inl:35
namespace f4m_141731020 {
// BSScrapArray_ctor: initialises an empty scrap-heap array and reserves room for a_count
// 252-byte elements.

void BSTArrayBase_ctor(BSTArrayBase* a_base);
void BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count,
                   uint32_t a_itemSize);

struct ScrapEntryArray
{
    ScrapEntryArray* BSScrapArray_ctor(uint32_t a_count);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

ScrapEntryArray* ScrapEntryArray::BSScrapArray_ctor(uint32_t a_count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 0xfc);
    return this;
}
}   // namespace f4m_141731020

// @f4 0x141731080
// BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>::BSTArray<BShkbUtils::SavedLookAtModifierBoneData,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_141731090 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>
class BShkbUtils_SavedLookAtModifierBoneDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BShkbUtils_SavedLookAtModifierBoneDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BShkbUtils_SavedLookAtModifierBoneDataScrapBSTArray* BShkbUtils_SavedLookAtModifierBoneDataScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 252  /* sizeof(BShkbUtils::SavedLookAtModifierBoneData) */);
    return this;
}
}   // namespace f4m_141731090

// @f4 0x1417310f0
// BSTTuple<BSFixedString,short>::BSTTuple<BSFixedString,short>   bsttuple.h:30
namespace f4m_141731100 {
void BSFixedString_ctor_3(void* object, void* source);

struct Object_141731100 {
    void* unk00;          // 00
    unsigned short value; // 08
};

// src: reasoned; copies the base part (BSFixedString_ctor_3), then the 16-bit value; returns the object. Name unknown.
Object_141731100* BSTTuple_ctor(Object_141731100* object, void* source, const unsigned short* value)
{
    BSFixedString_ctor_3(object, source);
    object->value = *value;
    return object;
}
}   // namespace f4m_141731100

// @f4 0x141731120
// BSTTuple<BSFixedString,float>::BSTTuple<BSFixedString,float>   bsttuple.h:31
namespace f4m_141731130 {
void BSFixedString_ctor_3(void*, void*);

void* BSTTuple_ctor_2(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_3(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_141731130

// @f4 0x141731150
// BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>::BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>   bsttuple.h:31
namespace f4m_141731160 {
// The engine's fixed-size string handle; only its copy constructor matters here.
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);

    unsigned char m_pad_0000[8];            // +0x00
};

namespace BShkbUtils
{
struct ClipGeneratorSaveData
{
    BSFixedString m_name;                   // +0x00
    int m_value;                            // +0x08
};
}

template <class A, class B>
struct BSTTuple
{
    A First;                                // +0x00
    B Second;                               // +0x08

    BSTTuple(const BSTTuple& arOtherPair)
        : First(arOtherPair.First), Second(arOtherPair.Second)
    {
    }
};

template struct BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>;
}   // namespace f4m_141731160

// @f4 0x141731190
// BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>::BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>   bsttuple.h:30
namespace f4m_1417311a0 {
// Initializes a name/value entry: copies a_name into +0x00, and a_source's string and 32-bit value into +0x08/+0x10.

struct BSFixedString
{
	void BSFixedString_ctor_3(const BSFixedString& a_source);

	const char* data;  // 00
};

struct NamedValue
{
	void Copy(const NamedValue& a_source)
	{
		name.BSFixedString_ctor_3(a_source.name);
		value = a_source.value;
	}

	BSFixedString name;  // 00
	uint32_t value;      // 08
};

struct NamedEntry
{
	NamedEntry* BSTTuple_ctor_3(const BSFixedString& a_name, const NamedValue& a_source);

	BSFixedString name;  // 00
	NamedValue value;    // 08
};

NamedEntry* NamedEntry::BSTTuple_ctor_3(const BSFixedString& a_name, const NamedValue& a_source)
{
	name.BSFixedString_ctor_3(a_name);
	value.Copy(a_source);
	return this;
}
}   // namespace f4m_1417311a0

// @f4 0x1417311d0
// BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>::BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>   bsttuple.h:31
namespace f4m_1417311e0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);

    const char* pData;
};

struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

namespace BShkbUtils
{
// Saved direct-at modifier state, copied as a plain 0x88-byte value.
struct SavedDirectAtModifierData
{
    NiPoint4 kTargetPosition;
    NiPoint4 kSourcePosition;
    NiPoint4 kUpAxis;
    NiPoint4 kForwardAxis;
    NiPoint4 kRightAxis;
    NiPoint4 kCurrentHeadDirection;
    NiPoint4 kCurrentEyeDirection;
    NiPoint4 kSmoothedTarget;
    uint32_t uiTargetHandle;
    float fGain;
};
}

template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;

    BSTTuple(const BSTTuple& arOtherPair);
};

// src: PC_PDB_2019 0x1417311e0
template <>
BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>::BSTTuple(const BSTTuple& arOtherPair)
    : First(arOtherPair.First), Second(arOtherPair.Second)
{
}
}   // namespace f4m_1417311e0

// @f4 0x141731280
// BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>::BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>   bsttuple.h:30
namespace f4m_141731290 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& arString);
	~BSFixedString();

	void* pData;
};

namespace BShkbUtils
{
	struct SavedHavokVectorData
	{
		float fData[4];
	};

	struct SavedHavokQsTransformData
	{
		SavedHavokVectorData Translation;
		SavedHavokVectorData Rotation;
		SavedHavokVectorData Scale;
	};

	struct SavedDirectAtModifierData
	{
		bool bFirstModify;
		float fHeadingOffset;
		float fPitchOffset;
		bool bUseSourceBonePoseCapture;
		float fSourceBonePoseGain;
		SavedHavokQsTransformData SourceBonePoseCapture;
		SavedHavokQsTransformData SourceBonePose;
		SavedHavokVectorData SourceBoneDirWS;
		bool SnapToTarget;
	};
}

template <class T1, class T2>
class BSTTuple
{
public:
	BSTTuple(const T1& arFirst, const T2& arSecond);

	T1 First;
	T2 Second;
};

// src: PC_PDB_2019 0x141731290
template <class T1, class T2>
BSTTuple<T1, T2>::BSTTuple(const T1& arFirst, const T2& arSecond) :
	First(arFirst),
	Second(arSecond)
{
}

template class BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>;
}   // namespace f4m_141731290

// @f4 0x141731340
// BSTTuple<BSFixedString,BShkbUtils::SavedLayerGeneratorData>::BSTTuple<BSFixedString,BShkbUtils::SavedLayerGeneratorData>   bsttuple.h:30
namespace f4m_141731350 {
void BSFixedString_ctor_3(void*, void*, void*);

void* BSTTuple_ctor_4(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_3(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141731350

// @f4 0x141731370
// BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>::BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>   bsttuple.h:31
namespace f4m_141731380 {
uint64_t BSFixedString_ctor_3();
uint64_t BSTArray_ctor(uint64_t, uint64_t);

uint64_t BSTTuple_ctor_5(uint64_t arg1, uint64_t arg2)
{
    BSFixedString_ctor_3();
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x9);
    *reinterpret_cast<uint8_t*>(arg1 + 0x9) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arg2 + 0xa);
    *reinterpret_cast<uint8_t*>(arg1 + 0xa) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value8;
    const uint8_t value10 = *reinterpret_cast<const uint8_t*>(arg2 + 0x10);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value10));
    BSTArray_ctor(arg1 + 0x18, arg2 + 0x18);
    BSTArray_ctor(arg1 + 0x38, arg2 + 0x38);
    return arg1;
}
}   // namespace f4m_141731380

// @f4 0x1417313d0
// BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>::BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>   bsttuple.h:30
namespace f4m_1417313e0 {
extern "C" void BSFixedString_ctor_3(void* self);
extern "C" void BSTArray_ctor(void* dst, void* src);

struct Cls_1417313e0 {
    uint8_t unk00[8];
    uint8_t b08;
    uint8_t b09;
    uint8_t b0a;
    uint8_t pad0b;
    uint32_t d0c;
    uint8_t b10;
    uint8_t unk_field_1[7];
    uint8_t unk18[0x20];
    uint8_t unk38[0x20];
};

struct Src_1417313e0 {
    uint8_t b00;
    uint8_t b01;
    uint8_t b02;
    uint8_t pad03;
    uint32_t d04;
    uint8_t b08;
    uint8_t unk_field_2[7];
    uint8_t unk10[0x20];
    uint8_t unk30[0x20];
};

extern "C" Cls_1417313e0* BSTTuple_ctor_6(Cls_1417313e0* self, void* a2, Src_1417313e0* src)
{
    BSFixedString_ctor_3(self);
    self->b08 = src->b00;
    self->b09 = src->b01;
    self->b0a = src->b02;
    self->d0c = src->d04;
    self->b10 = src->b08;
    BSTArray_ctor(self->unk18, src->unk10);
    BSTArray_ctor(self->unk38, src->unk30);
    return self;
}
}   // namespace f4m_1417313e0

// @f4 0x141731430
// BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>::BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>   bsttuple.h:30
namespace f4m_141731440 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    void* pData;
};

namespace BShkbUtils {
struct SavedManualSelectorGeneratorData
{
    BSFixedString CurrentGeneratorName;
    short CurrentGeneratorIndex;
    uint16_t ActiveTransitionInfoArrayIndex;
    uint16_t NumActiveTransitions;
};
}

template <class T, class U>
struct BSTTuple
{
    BSTTuple(const T& arFirst, const U& arSecond);
    T First;
    U Second;
};

// src: PC_PDB_2019 0x141731440
BSTTuple<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>::BSTTuple(
    const BSFixedString& arFirst,
    const BShkbUtils::SavedManualSelectorGeneratorData& arSecond)
    : First(arFirst), Second(arSecond)
{
}
}   // namespace f4m_141731440

// @f4 0x141731490
// BSTTuple<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>::BSTTuple<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>   bsttuple.h:31
namespace f4m_1417314a0 {
// src: PDB 1.10.155
struct SavedPoseMatchingGenData
{
    int iCurrentMatch;
    int iBestMatch;
    float fTimeSinceBetterMatch;
    float fError;
    __int16 sMode;
    bool bResetCurrentMatchLocalTime;
};

// src: PDB 1.10.155
struct BSTTuple_BSFixedString_SavedPoseMatchingGenData
{
    BSFixedString First;
    SavedPoseMatchingGenData Second;
};

// src: PDB 1.10.155 (BSFixedString::BSFixedString(const BSFixedString&))
void BSFixedString_ctor_3(BSFixedString* apThis, const BSFixedString* apOther);

typedef BSTTuple_BSFixedString_SavedPoseMatchingGenData Tuple;

Tuple* BSTTuple_ctor_7(Tuple* apThis, const Tuple* apOtherPair)
{
    BSFixedString_ctor_3(&apThis->First, &apOtherPair->First);
    apThis->Second = apOtherPair->Second;
    return apThis;
}
}   // namespace f4m_1417314a0

// @f4 0x1417314e0
// BSTTuple<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>::BSTTuple<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>   bsttuple.h:30
namespace f4m_1417314f0 {
extern "C" void BSFixedString_ctor_3(void* self, const void* other);

struct BSFixedString_141631770 {
    void* data;
};

struct Struct_141631770 {
    BSFixedString_141631770 name;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" Struct_141631770* BSTTuple_ctor_8(Struct_141631770* self, const BSFixedString_141631770* name, const uint32_t* src)
{
    BSFixedString_ctor_3(&self->name, name);
    self->unk08 = src[0];
    self->unk0c = src[1];
    self->unk10 = src[2];
    self->unk14 = src[3];
    self->unk18 = src[4];
    return self;
}
}   // namespace f4m_1417314f0

// @f4 0x141731520
// BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>::BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>   bsttuple.h:31
namespace f4m_141731530 {
// The engine's pooled string.  src: RTTI
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    const char* data;
};

namespace BShkbUtils {
struct SavedStateMachineData {
    BSFixedString Name;
    void* pData;
    uint32_t uiValue;
    uint16_t usA;
    uint16_t usB;
    uint16_t usC;
    uint16_t usD;
};
}

template <class A, class B>
struct BSTTuple {
    A First;
    B Second;
    BSTTuple(const BSTTuple& arOtherPair);
};

// src: PC_PDB_2019 0x141731530
template <class A, class B>
BSTTuple<A, B>::BSTTuple(const BSTTuple& arOtherPair) : First(arOtherPair.First), Second(arOtherPair.Second) {}

template BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData>::BSTTuple(const BSTTuple&);
}   // namespace f4m_141731530

// @f4 0x141731590
// BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>::BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>   bsttuple.h:30
namespace f4m_1417315a0 {
// The engine's pooled string.  src: RTTI
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    const char* data;
};

namespace BShkbUtils {
struct SavedStateMachineData {
    BSFixedString Name;
    void* pData;
    uint32_t uiValue;
    uint16_t usA;
    uint16_t usB;
    uint16_t usC;
    uint16_t usD;
};
}

template <class A, class B>
struct BSTTuple {
    A First;
    B Second;
    BSTTuple(const A& arFirst, const B& arSecond);
};

// src: PC_PDB_2019 0x1417315a0
template <class A, class B>
BSTTuple<A, B>::BSTTuple(const A& arFirst, const B& arSecond) : First(arFirst), Second(arSecond) {}

template BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData>::BSTTuple(const BSFixedString&, const BShkbUtils::SavedStateMachineData&);
}   // namespace f4m_1417315a0

// @f4 0x141731600
// BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>::BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>   bsttuple.h:31
namespace f4m_141731610 {
struct Object_141731610 {
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    void BSFixedString_ctor_3(Object_141731610*);
    Object_141731610* BSTTuple_ctor_9(Object_141731610*);
};
Object_141731610* Object_141731610::BSTTuple_ctor_9(Object_141731610* other) {
    BSFixedString_ctor_3(other);
    unk08 = other->unk08;
    unk0c = other->unk0c;
    unk10 = other->unk10;
    unk14 = other->unk14;
    unk18 = other->unk18;
    unk1c = other->unk1c;
    unk20 = other->unk20;
    unk24 = other->unk24;
    unk28 = other->unk28;
    unk2c = other->unk2c;
    unk30 = other->unk30;
    unk34 = other->unk34;
    unk38 = other->unk38;
    unk3c = other->unk3c;
    unk40 = other->unk40;
    unk44 = other->unk44;
    unk48 = other->unk48;
    unk4c = other->unk4c;
    unk50 = other->unk50;
    unk54 = other->unk54;
    unk58 = other->unk58;
    unk5c = other->unk5c;
    unk60 = other->unk60;
    unk64 = other->unk64;
    unk68 = other->unk68;
    unk6c = other->unk6c;
    return this;
}
}   // namespace f4m_141731610

// @f4 0x1417316c0
// BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>::BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>   bsttuple.h:30
namespace f4m_1417316d0 {
struct Source_1417316d0 {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
};
struct Object_1417316d0 {
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    void BSFixedString_ctor_3(void*);
    Object_1417316d0* BSTTuple_ctor_10(void*, Source_1417316d0*);
};
Object_1417316d0* Object_1417316d0::BSTTuple_ctor_10(void* base, Source_1417316d0* source) {
    BSFixedString_ctor_3(base);
    unk08 = source->unk00;
    unk0c = source->unk04;
    unk10 = source->unk08;
    unk14 = source->unk0c;
    unk18 = source->unk10;
    unk1c = source->unk14;
    unk20 = source->unk18;
    unk24 = source->unk1c;
    unk28 = source->unk20;
    unk2c = source->unk24;
    unk30 = source->unk28;
    unk34 = source->unk2c;
    unk38 = source->unk30;
    unk3c = source->unk34;
    unk40 = source->unk38;
    unk44 = source->unk3c;
    unk48 = source->unk40;
    unk4c = source->unk44;
    unk50 = source->unk48;
    unk54 = source->unk4c;
    unk58 = source->unk50;
    unk5c = source->unk54;
    unk60 = source->unk58;
    unk64 = source->unk5c;
    unk68 = source->unk60;
    unk6c = source->unk64;
    return this;
}
}   // namespace f4m_1417316d0

// @f4 0x141731800
// BShkbUtils::ClipGeneratorSaveData::ClipGeneratorSaveData   bshkbsaveloadutils.h:81
namespace f4m_141731810 {
uint64_t BSFixedString_ctor_3();

uint64_t BShkbUtils_ClipGeneratorSaveData_ctor(uint64_t arg1, uint64_t arg2, float arg3)
{
    BSFixedString_ctor_3();
    *reinterpret_cast<float*>(arg1 + 0x8) = arg3;
    return arg1;
}
}   // namespace f4m_141731810

// @f4 0x141731a20
// BShkbUtils::SavedActiveTransitionInfo::SavedActiveTransitionInfo
namespace f4m_141731a30 {
uint64_t BSFixedString_ctor_3(uint64_t, uint64_t);

uint64_t BShkbUtils_SavedActiveTransitionInfo_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    BSFixedString_ctor_3((arg1 + 8), (arg2 + 8));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value4;
    BSFixedString_ctor_3(arg1 + 0x18, arg2 + 0x18);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value7;
    BSFixedString_ctor_3(arg1 + 0x28, arg2 + 0x28);
    BSFixedString_ctor_3(arg1 + 0x30, arg2 + 0x30);
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value13;
    const uint16_t value15 = *reinterpret_cast<const uint16_t*>(arg2 + 0x40);
    *reinterpret_cast<uint16_t*>(arg1 + 0x40) = static_cast<uint16_t>(static_cast<uint32_t>(value15));
    const uint16_t value17 = *reinterpret_cast<const uint16_t*>(arg2 + 0x42);
    *reinterpret_cast<uint16_t*>(arg1 + 0x42) = static_cast<uint16_t>(static_cast<uint32_t>(value17));
    const uint16_t value19 = *reinterpret_cast<const uint16_t*>(arg2 + 0x44);
    *reinterpret_cast<uint16_t*>(arg1 + 0x44) = static_cast<uint16_t>(static_cast<uint32_t>(value19));
    const uint8_t value21 = *reinterpret_cast<const uint8_t*>(arg2 + 0x46);
    *reinterpret_cast<uint8_t*>(arg1 + 0x46) = static_cast<uint8_t>(static_cast<uint32_t>(value21));
    const uint8_t value23 = *reinterpret_cast<const uint8_t*>(arg2 + 0x47);
    *reinterpret_cast<uint8_t*>(arg1 + 0x47) = static_cast<uint8_t>(static_cast<uint32_t>(value23));
    return arg1;
}
}   // namespace f4m_141731a30

// @f4 0x141731ac0
// BShkbUtils::SavedDirectAtModifierData::SavedDirectAtModifierData   bshkbsaveloadutils.h:258
namespace f4m_141731ad0 {
// BShkbUtils_SavedDirectAtModifierData_ctor: constructor-style initializer that copies nine arguments into
// a fixed object layout. The three array blocks are copied with memcpy_s.
struct BShkbUtils_SavedDirectAtModifierData_ctor {
    char flag;
    float first;
    float second;
    char mode;
    float third;
    char blockA[0x30];
    char blockB[0x30];
    char blockC[0x10];
    char tail;

    BShkbUtils_SavedDirectAtModifierData_ctor(char aFlag, float aFirst, float aSecond,
                  char aMode, float aThird,
                  const void* aBlockA, const void* aBlockB,
                  const void* aBlockC, char aTail);
};

BShkbUtils_SavedDirectAtModifierData_ctor::BShkbUtils_SavedDirectAtModifierData_ctor(char aFlag, float aFirst, float aSecond,
                             char aMode, float aThird,
                             const void* aBlockA, const void* aBlockB,
                             const void* aBlockC, char aTail)
{
    flag = aFlag;
    first = aFirst;
    second = aSecond;
    mode = aMode;
    third = aThird;
    memcpy_s(blockA, 0x30, aBlockA, 0x30);
    memcpy_s(blockB, 0x30, aBlockB, 0x30);
    memcpy_s(blockC, 0x10, aBlockC, 0x10);
    tail = aTail;
}
}   // namespace f4m_141731ad0

// @f4 0x141731b50
// BShkbUtils::SavedHavokQsTransformData::SavedHavokQsTransformData   bshkbsaveloadutils.h:124
namespace f4m_141731b60 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 48-byte value block
struct Block_141731b60 {
    char data[48];
};

// src: CRT import (memcpy_s); copies the block (a copy constructor) and returns the destination. Name unknown.
Block_141731b60* BShkbUtils_SavedHavokQsTransformData_ctor(Block_141731b60* destination, const Block_141731b60* source)
{
    memcpy_s(destination, 48, source, 48);
    return destination;
}
}   // namespace f4m_141731b60

// @f4 0x141731b80
// BShkbUtils::SavedHavokQuaternionData::SavedHavokQuaternionData   bshkbsaveloadutils.h:106
namespace f4m_141731b90 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block_141731b90 {
    char data[16];
};

// src: CRT import (memcpy_s); copies the block (a copy constructor) and returns the destination. Name unknown.
Block_141731b90* BShkbUtils_SavedHavokQuaternionData_ctor(Block_141731b90* destination, const Block_141731b90* source)
{
    memcpy_s(destination, 16, source, 16);
    return destination;
}
}   // namespace f4m_141731b90

// @f4 0x141731bb0
// BShkbUtils::SavedHavokVectorData::SavedHavokVectorData   bshkbsaveloadutils.h:88
namespace f4m_141731bc0 {
// A 16-byte value copied byte for byte (a copy assignment written through memcpy_s).
struct Block16
{
	unsigned int m_word00;
	unsigned int m_word04;
	unsigned int m_word08;
	unsigned int m_word0C;

	Block16* BShkbUtils_SavedHavokVectorData_ctor(const Block16* a_source);
};

Block16* Block16::BShkbUtils_SavedHavokVectorData_ctor(const Block16* a_source)
{
	memcpy_s(this, sizeof(Block16), a_source, sizeof(Block16));
	return this;
}
}   // namespace f4m_141731bc0

// @f4 0x141731be0
// BShkbUtils::SavedIntervalTransitionInfo::SavedIntervalTransitionInfo
namespace f4m_141731bf0 {
uint64_t BSFixedString_ctor_3(uint64_t, uint64_t);

uint64_t BShkbUtils_SavedIntervalTransitionInfo_ctor(uint64_t arg1, uint64_t arg2)
{
    BSFixedString_ctor_3(arg1, arg2);
    BSFixedString_ctor_3(arg1 + 0x8, arg2 + 0x8);
    const uint8_t value341 = *reinterpret_cast<const uint8_t*>(arg2 + 0x10);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value341));
    const uint8_t value411 = *reinterpret_cast<const uint8_t*>(arg2 + 0x11);
    *reinterpret_cast<uint8_t*>(arg1 + 0x11) = static_cast<uint8_t>(static_cast<uint32_t>(value411));
    const uint8_t value481 = *reinterpret_cast<const uint8_t*>(arg2 + 0x12);
    *reinterpret_cast<uint8_t*>(arg1 + 0x12) = static_cast<uint8_t>(static_cast<uint32_t>(value481));
    return arg1;
}
}   // namespace f4m_141731bf0

// @f4 0x141731c30
// BShkbUtils::SavedLayerData::SavedLayerData   bshkbsaveloadutils.h:279
namespace f4m_141731c40 {
extern "C" void BSFixedString_ctor_3(void* self, const void* other);

struct Cls_141731c40 {
    void* unk00;
    float unk08;
    uint8_t unk0c;
};

extern "C" Cls_141731c40* BShkbUtils_SavedLayerData_ctor(Cls_141731c40* self, const void* src, float value, uint8_t flag)
{
    BSFixedString_ctor_3(self, src);
    self->unk0c = flag;
    self->unk08 = value;
    return self;
}
}   // namespace f4m_141731c40

// @f4 0x141731c80
// BShkbUtils::SavedLookAtModifierBoneData::SavedLookAtModifierBoneData   bshkbsaveloadutils.h:152
namespace f4m_141731c90 {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Member2c_Object
{
	char data[0x30];
};

struct Member5c_Object
{
	char data[0x30];
};

struct Member94_Object
{
	char data[0x30];
};

struct Memberc4_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	float f20;
	float f24;
	float f28;
	Member2c_Object k2c;
	Member5c_Object k5c;
	float f8c;
	float f90;
	Member94_Object k94;
	Memberc4_Object kc4;
	float ff4;
	float ff8;
};

extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

Object* BShkbUtils_SavedLookAtModifierBoneData_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, float afArg3, float afArg4, float afArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7, float afArg8, float afArg9, unsigned __int64 auiArg10, unsigned __int64 auiArg11, float afArg12, float afArg13)
{
	memcpy_s(apThis, 0x10, (const void*)auiArg1, 0x10);
	memcpy_s(&apThis->k10, 0x10, (const void*)auiArg2, 0x10);
	apThis->f20 = afArg3;
	apThis->f24 = afArg4;
	apThis->f28 = afArg5;
	memcpy_s(&apThis->k2c, 0x30, (const void*)auiArg6, 0x30);
	memcpy_s(&apThis->k5c, 0x30, (const void*)auiArg7, 0x30);
	apThis->f8c = afArg8;
	apThis->f90 = afArg9;
	memcpy_s(&apThis->k94, 0x30, (const void*)auiArg10, 0x30);
	memcpy_s(&apThis->kc4, 0x30, (const void*)auiArg11, 0x30);
	apThis->ff4 = afArg12;
	apThis->ff8 = afArg13;
	return apThis;
}
}   // namespace f4m_141731c90

// @f4 0x141731da0
// BShkbUtils::SavedLookAtModifierData::SavedLookAtModifierData   bshkbsaveloadutils.h:172
namespace f4m_141731db0 {
struct Sub_141731db0 { char data[0x20]; };

struct Obj_141731db0
{
    uint8_t a;          // 0x00
    uint8_t b;          // 0x01
    uint8_t c;          // 0x02
    char pad03;
    float f;            // 0x04
    uint8_t d;          // 0x08
    char pad09[7];
    Sub_141731db0 s1;   // 0x10
    Sub_141731db0 s2;   // 0x30
};

void BSTArray_ctor(Sub_141731db0* self, void* arg) throw();

Obj_141731db0* BShkbUtils_SavedLookAtModifierData_ctor(Obj_141731db0* self, uint8_t a, uint8_t b, uint8_t c, float f, uint8_t d, void* p1, void* p2)
{
    self->a = a;
    self->b = b;
    self->f = f;
    self->d = d;
    self->c = c;
    BSTArray_ctor(&self->s1, p1);
    BSTArray_ctor(&self->s2, p2);
    return self;
}
}   // namespace f4m_141731db0

// @f4 0x141731df0
// BShkbUtils::SavedManualSelectorGeneratorData::SavedManualSelectorGeneratorData   bshkbsaveloadutils.h:309
namespace f4m_141731e00 {
// src: PC_PDB_2019 0x141731e00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BSFixedString
{
public:
    BSFixedString(BSFixedString const&);
    ~BSFixedString();

    uint8_t data[0x8];
};

namespace BShkbUtils {
class SavedManualSelectorGeneratorData
{
public:
    SavedManualSelectorGeneratorData(BSFixedString const&, short, unsigned int, unsigned int);

    BSFixedString CurrentGeneratorName;   // 00
    short CurrentGeneratorIndex;   // 08
    unsigned short ActiveTransitionInfoArrayIndex;   // 0A
    unsigned short NumActiveTransitions;   // 0C
};
}


BShkbUtils::SavedManualSelectorGeneratorData::SavedManualSelectorGeneratorData(BSFixedString const& arCurrentGeneratorName, short aCurrentGeneratorIndex, unsigned int aActiveTransitionInfoArrayIndex, unsigned int aNumActiveTransitions)
    : CurrentGeneratorName(arCurrentGeneratorName), CurrentGeneratorIndex((short)aCurrentGeneratorIndex), ActiveTransitionInfoArrayIndex((unsigned short)aActiveTransitionInfoArrayIndex), NumActiveTransitions((unsigned short)aNumActiveTransitions)
{
}
}   // namespace f4m_141731e00

// @f4 0x141731eb0
// hkRefPtr<hkbBehaviorGraph::GlobalTransitionData const >::~hkRefPtr<hkbBehaviorGraph::GlobalTransitionData const >   hkrefptr.inl:61
namespace f4m_141731ec0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141731ec0

// @f4 0x141731f30
// hkbStateMachine::ActiveTransitionInfo::operator delete   hkbstatemachine.h:370
namespace f4m_141731f40 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkbStateMachine_ActiveTransitionInfo_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace f4m_141731f40

// @f4 0x141731f70
// hkbPoseMatchingGeneratorInternalState::operator delete   hkbposematchinggeneratorinternalstate.h:24
namespace f4m_141731f80 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbPoseMatchingGeneratorInternalState_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141731f80

// @f4 0x141733740
// hkbStateMachine::ActiveTransitionInfo::`scalar deleting destructor'
namespace f4m_141733750 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbStateMachine_ActiveTransitionInfo_dtor(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hkbStateMachine_ActiveTransitionInfo_scalar_deleting_destructor(void* p, uint32_t flags) {
    hkbStateMachine_ActiveTransitionInfo_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x28);
    }
    return p;
}
}   // namespace f4m_141733750

// @f4 0x141733790
// `anonymous namespace'::SaveDataRestoreFunctor::`scalar deleting destructor'
namespace f4m_1417337a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVSaveDataRestoreFunctor@?A0x0be10260@@; in an anonymous namespace in the original)
class SaveDataRestoreFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    virtual ~SaveDataRestoreFunctor() {}
};

// src: RTTI (slot 0 of SaveDataRestoreFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SaveDataRestoreFunctor* object, unsigned int flags)
{
    object->SaveDataRestoreFunctor::~SaveDataRestoreFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1417337a0

// @f4 0x1417337e0
// hkbPoseMatchingGeneratorInternalState::`scalar deleting destructor'
namespace f4m_1417337f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1417337f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417337f0

// @f4 0x1417338f0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_141733900 {
extern void BSTTuple_ctor_11(uint64_t, uint64_t);
extern uint64_t BSTObjectArena_Reserve_6(void);

int BSTObjectArena_Add_5(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = BSTObjectArena_Reserve_6();
  if (value1 != 0) {
    BSTTuple_ctor_11((uint64_t)(value1), (uint64_t)(argument2));
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace f4m_141733900

// @f4 0x141733a20
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_141733a30 {
extern void BSTTuple_ctor_12(uint64_t, uint64_t);
extern uint64_t BSTObjectArena_Reserve_7(void);

int BSTObjectArena_Add_6(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = BSTObjectArena_Reserve_7();
  if (value1 != 0) {
    BSTTuple_ctor_12((uint64_t)(value1), (uint64_t)(argument2));
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace f4m_141733a30

// @f4 0x141733a60
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_141733a70 {
extern void BSTTuple_ctor_9(uint64_t, uint64_t);
extern uint64_t BSTObjectArena_Reserve_8(void);

int BSTObjectArena_Add_7(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = BSTObjectArena_Reserve_8();
  if (value1 != 0) {
    BSTTuple_ctor_9((uint64_t)(value1), (uint64_t)(argument2));
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace f4m_141733a70

// @f4 0x141733af0
// BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_141733b00 {
extern void BShkbUtils_SavedActiveTransitionInfo_ctor(uint64_t, uint64_t);
extern uint64_t BSTObjectArena_Reserve_9(void);

int BSTObjectArena_Add_8(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = BSTObjectArena_Reserve_9();
  if (value1 != 0) {
    BShkbUtils_SavedActiveTransitionInfo_ctor((uint64_t)(value1), (uint64_t)(argument2));
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace f4m_141733b00

// @f4 0x141733b30
// BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_141733b40 {
class BSFixedString {
public:
    const char* pData;
    BSFixedString(const BSFixedString& other);
};

namespace BShkbUtils {
struct SavedIntervalTransitionInfo {
    BSFixedString ToStateName;
    BSFixedString EventName;
    bool bWildcardTransition;
    bool bInsideInitiateInterval;
    bool bInsideTriggerInterval;
};
}  // namespace BShkbUtils

struct BSTObjectArena {
    char pad0[0x38];
    unsigned int Size;
};

extern "C" void* BSTObjectArena_Reserve(BSTObjectArena* arena);

extern "C" unsigned int BSTObjectArena_Add_9(BSTObjectArena* arena,
                                      const BShkbUtils::SavedIntervalTransitionInfo& arElem) {
    BShkbUtils::SavedIntervalTransitionInfo* slot =
        (BShkbUtils::SavedIntervalTransitionInfo*)BSTObjectArena_Reserve(arena);
    if (slot) {
        slot->ToStateName.BSFixedString::BSFixedString(arElem.ToStateName);
        slot->EventName.BSFixedString::BSFixedString(arElem.EventName);
        slot->bWildcardTransition = arElem.bWildcardTransition;
        slot->bInsideInitiateInterval = arElem.bInsideInitiateInterval;
        slot->bInsideTriggerInterval = arElem.bInsideTriggerInterval;
    }
    return arena->Size - 1;
}
}   // namespace f4m_141733b40

// @f4 0x141733ba0
// IAnimationClipLoaderSingleton::CheckLoadingClip   ianimationcliploadersingleton.h:59
namespace f4m_141733bb0 {
struct QueryResult_141733bb0
{
    QueryResult_141733bb0() {}
    uint8_t flag;
};

struct Manager_141733bb0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual QueryResult_141733bb0 unk20(void* arg2, void* arg3);
};

extern Manager_141733bb0* IAnimationClipLoaderSingleton_pInstance;

QueryResult_141733bb0 IAnimationClipLoaderSingleton_CheckLoadingClip(void* arg2, void* arg3)
{
    QueryResult_141733bb0 result;
    Manager_141733bb0* manager = IAnimationClipLoaderSingleton_pInstance;
    if (manager != 0 && manager->unk20(arg2, arg3).flag == 0)
        result.flag = 0;
    else
        result.flag = 1;
    return result;
}
}   // namespace f4m_141733bb0

// @f4 0x141733c00
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTDefaultScrapScatterTable<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData> > >::GetAt   bsthashmap.h:211
namespace f4m_141733c10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void BSTScatterTableKernel_GetAt_2(Object3*, void*, int, void*, void*);
void BSCRC32_GenerateCRC(void*, void*, int);

void BSTHashMapBase_GetAt(Object2* apArg1, Object* apArg2, void* apArg3)
{
    int tmp;
    Object3* sub = (Object3*)&apArg1->m8;
    BSCRC32_GenerateCRC(&tmp, apArg2->m0, 0);
    BSTScatterTableKernel_GetAt_2(sub, sub->m20, tmp, apArg2, apArg3);
}
}   // namespace f4m_141733c10

// @f4 0x141733c60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:301
namespace f4m_141733c70 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_3(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_141733c70

// @f4 0x141733d10
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLayerGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1133
namespace f4m_141733d20 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_141733d20

// @f4 0x141733db0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScra   bstscattertable.h:1133
namespace f4m_141733dc0 {
extern void BSTScatterTableKernel_GetAt_2(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void BSCRC32_GenerateCRC(uint64_t, uint64_t, uint64_t);

void BSTScatterTableBase_GetAtImpl_2(int64_t argument1,uint64_t *argument2,uint64_t argument3)
{
  uint32_t buffer8 [2];

  BSCRC32_GenerateCRC((uint64_t)(buffer8), (uint64_t)(*argument2), (uint64_t)(0));
  BSTScatterTableKernel_GetAt_2((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(buffer8[0]), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_141733dc0

// @f4 0x141733ef0
// BSTObjectArena<BSTTuple<BSFixedString,short>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141733f00 {
// src: PC_PDB_2019 0x141733f00

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_3(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0x200;
    const uint32_t elem = 0x10;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace f4m_141733f00

// @f4 0x141733f80
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::ClipGeneratorSaveData>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141733f90 {
namespace BShkbUtils {
struct ClipGeneratorSaveData
{
    char data[0x10];
};
}

template <class K, class V>
struct BSTTuple
{
    K first;
    V second;
};

class BSTObjectArenaScrapAlloc
{
public:
    void* pHeap;
    void* Allocate(unsigned int aSize) const;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x141733f90
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>, BSTObjectArenaScrapAlloc, 32>;
}   // namespace f4m_141733f90

// @f4 0x141734010
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedDirectAtModifierData>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141734020 {
struct PoolBlock_141734020 {
    uint8_t unk0000[0x90];
};

struct PoolChunk_141734020 {
    uint8_t unk0000[0x1200];
    PoolChunk_141734020* next;
};

struct Pool_141734020 {
    uint8_t unk00[0x10];
    PoolChunk_141734020** tailSlot;
    PoolChunk_141734020* currentChunk;
    PoolChunk_141734020* freeChunk;
    PoolChunk_141734020* nextBlock;
    PoolChunk_141734020* lastChunk;
    uint32_t unk38;
};

void* BSTObjectArenaScrapAlloc_Allocate(Pool_141734020* pool, uint32_t size);

PoolBlock_141734020* BSTObjectArena_Reserve_6(Pool_141734020* pool)
{
    PoolChunk_141734020* chunk = pool->currentChunk;
    if (chunk != 0 && pool->nextBlock != (PoolChunk_141734020*)((uint8_t*)chunk + 0x1200))
    {
    }
    else
    {
        PoolChunk_141734020* freeChunk = pool->freeChunk;
        if (freeChunk != 0)
        {
            pool->freeChunk = freeChunk->next;
            chunk = freeChunk;
        }
        else
        {
            chunk = (PoolChunk_141734020*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x1208);
        }

        if (chunk != 0)
        {
            PoolChunk_141734020** link = &chunk->next;
            *link = 0;
            *pool->tailSlot = chunk;
            pool->tailSlot = link;
        }

        pool->currentChunk = chunk;
        pool->nextBlock = chunk;
        if (pool->lastChunk == 0)
            pool->lastChunk = chunk;
    }

    PoolBlock_141734020* block = (PoolBlock_141734020*)pool->nextBlock;
    ++pool->unk38;
    pool->nextBlock = (PoolChunk_141734020*)((uint8_t*)block + 0x90);
    return block;
}
}   // namespace f4m_141734020

// @f4 0x1417340a0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLayerGeneratorData>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1417340b0 {
// src: PC_PDB_2019 0x1417340b0

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_2(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0x200;
    const uint32_t elem = 0x10;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace f4m_1417340b0

// @f4 0x141734130
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141734140 {
// src: PC_PDB_2019 0x141734140

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_10(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0xb00;
    const uint32_t elem = 0x58;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace f4m_141734140

// @f4 0x1417341c0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedManualSelectorGeneratorData>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1417341d0 {
namespace BShkbUtils
{
    struct SavedManualSelectorGeneratorData
    {
        char data[0x10];
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int aSize) const throw();

    void* pHeap;
};

template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x1417341d0
template <class T, class Allocator, int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>, BSTObjectArenaScrapAlloc, 32>;
}   // namespace f4m_1417341d0

// @f4 0x141734250
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedPoseMatchingGenData>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141734260 {
// src: PC_PDB_2019 0x141734260

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_11(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0x400;
    const uint32_t elem = 0x20;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace f4m_141734260

// @f4 0x1417342e0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedStateMachineData>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1417342f0 {
// src: PC_PDB_2019 0x1417342f0

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_7(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0x500;
    const uint32_t elem = 0x28;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace f4m_1417342f0

// @f4 0x141734370
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedTweenerModifierData>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141734380 {
// src: PC_PDB_2019 0x141734380

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_8(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0xe00;
    const uint32_t elem = 0x70;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace f4m_141734380

// @f4 0x141734400
// BSTObjectArena<BSTTuple<BSFixedString,bool>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141734410 {
struct ArenaItem {
    BSFixedString first;
    bool second;
};

struct ArenaPage {
    ArenaItem items[32];
    ArenaPage* next;
};

struct BSTObjectArenaScrapAlloc {
    uint8_t allocData[0x10];
};

extern void* BSTObjectArenaScrapAlloc_Allocate(const BSTObjectArenaScrapAlloc* alloc, uint32_t size);

struct ObjectArena : BSTObjectArenaScrapAlloc {
    ArenaPage** tailNext;
    ArenaPage* currentPage;
    ArenaPage* freePages;
    ArenaItem* nextItem;
    ArenaPage* headPage;
    uint32_t count;

    void* BSTObjectArena_Reserve_12();
};

void* ObjectArena::BSTObjectArena_Reserve_12()
{
    if (!currentPage || nextItem == currentPage->items + 32) {
        ArenaPage* page = freePages;
        if (page) {
            freePages = page->next;
        } else {
            page = static_cast<ArenaPage*>(BSTObjectArenaScrapAlloc_Allocate(this, sizeof(ArenaPage)));
        }
        if (page) {
            page->next = 0;
            *tailNext = page;
            tailNext = &page->next;
        }
        currentPage = page;
        nextItem = page->items;
        if (!headPage) {
            headPage = page;
        }
    }
    ArenaItem* result = nextItem;
    ++count;
    nextItem = result + 1;
    return result;
}
}   // namespace f4m_141734410

// @f4 0x141734490
// BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1417344a0 {
namespace BShkbUtils
{
    struct SavedActiveTransitionInfo
    {
        char data[0x48];
    };
}

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(unsigned int aSize) const;

    void* pHeap;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x1417344a0
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo, BSTObjectArenaScrapAlloc, 32>;
}   // namespace f4m_1417344a0

// @f4 0x141734520
// BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141734530 {
namespace BShkbUtils
{
    struct SavedIntervalTransitionInfo
    {
        char data[0x18];
    };
}

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(unsigned int auiSize) const;
    void* pHeap;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x141734530
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo, BSTObjectArenaScrapAlloc, 32>;
}   // namespace f4m_141734530

// @f4 0x1417345b0
// BSTObjectArena<BShkbUtils::SavedLayerData,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1417345c0 {
class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(unsigned int aSize) const;

    void* pHeap;
};

namespace BShkbUtils
{
struct SavedLayerData
{
    char data[16];
};
}

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x1417345c0
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BShkbUtils::SavedLayerData, BSTObjectArenaScrapAlloc, 32>;
}   // namespace f4m_1417345c0

// @f4 0x141734690
// hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::_expandOne   hkarray.inl:361
namespace f4m_1417346a0 {
class hkMemoryAllocator;
class hkbTransitionEffect;
class hkbNodeInternalStateInfo;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

class hkbStateMachine {
public:
    struct TransitionInfoReference {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        int16_t m_fromStateIndex;   // 0
        int16_t m_transitionIndex;  // 2
        int16_t m_stateMachineId;   // 4
    };

    struct ActiveTransitionInfo {
        ActiveTransitionInfo() : m_transitionEffectInternalStateInfo(0) {}

        hkbTransitionEffect* m_transitionEffect;                            // 00
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;      // 08
        TransitionInfoReference m_transitionInfoReference;                  // 10
        TransitionInfoReference m_transitionInfoReferenceForTE;             // 16
        int m_fromStateId;                                                  // 1C
        int m_toStateId;                                                    // 20
        bool m_isReturnToPreviousState;                                     // 24
    };
};

template <class T>
class hkArrayBase {
public:
    T& _expandOne(hkMemoryAllocator& alloc);

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: PC_PDB_2019 0x1417346a0
template <>
hkbStateMachine::ActiveTransitionInfo& hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkbStateMachine::ActiveTransitionInfo));
    }
    new (m_data + m_size) hkbStateMachine::ActiveTransitionInfo();
    return m_data[m_size++];
}
}   // namespace f4m_1417346a0

// @f4 0x141734770
// hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::clear   hkarray.inl:90
namespace f4m_141734780 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl, Common/Base/Types/Traits/hkTraitIsPod.h
// src: PC_PDB_2019 0x141734780 (hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::clear), 0x14189a230
// (ActiveTransitionInfo's destructor)
// src: PDB 1.10.155 (the size of ActiveTransitionInfo)
class hkbStateMachine
{
public:
    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        uint8_t unknown000[0x28];
    };
};

namespace hkTrait
{
    template <bool B>
    struct TraitBool
    {
    };

    typedef TraitBool<false> TypeIsClass;
}

struct hkArrayUtil
{
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, hkTrait::TypeIsClass());
        m_size = 0;
    }

    T* m_data;
    int m_size;
};

template void hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::clear();
}   // namespace f4m_141734780

// @f4 0x1417347d0
// hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1417347e0 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbTransitionEffect;
class hkbNodeInternalStateInfo;

struct hkBool
{
    char m_bool;
};

class hkbStateMachine
{
public:
    struct TransitionInfoReference
    {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        short m_fromStateIndex;
        short m_transitionIndex;
        short m_stateMachineId;
    };

    struct ActiveTransitionInfo
    {
        ActiveTransitionInfo() : m_transitionEffectInternalStateInfo(0) {}

        hkbTransitionEffect*      m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;
        TransitionInfoReference   m_transitionInfoReference;
        TransitionInfoReference   m_transitionInfoReferenceForTE;
        int                       m_fromStateId;
        int                       m_toStateId;
        hkBool                    m_isReturnToPreviousState;
    };
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417347e0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkbStateMachine::ActiveTransitionInfo& hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_1417347e0

// @f4 0x1417348b0
// hkbStateMachine::getStateInfoById   hkbstatemachine.inl:258
namespace f4m_1417348c0 {
extern uint64_t hkbStateMachine_getStateIndex(void);

uint64_t hkbStateMachine_getStateInfoById(int64_t argument1)
{
  int value1;

  value1 = (int)hkbStateMachine_getStateIndex();
  return *(uint64_t *)(*(int64_t *)(argument1 + 0xd0) + (int64_t)value1 * 8);
}
}   // namespace f4m_1417348c0

// @f4 0x141734910
// hkbStateMachine::publicBeginTransition   hkbstatemachine.h:623
namespace f4m_141734920 {
// src: PC_PDB_2019 0x141734920

class hkbContext;

class hkbStateMachine
{
public:
    struct ProspectiveTransitionInfo;

    void publicBeginTransition(const hkbContext& context, ProspectiveTransitionInfo& info, int something);

private:
    void beginTransition(const hkbContext& context, ProspectiveTransitionInfo& info, bool a, bool b);
};

void hkbStateMachine::publicBeginTransition(const hkbContext& context, ProspectiveTransitionInfo& info,
                                            int something)
{
    beginTransition(context, info, false, false);
}
}   // namespace f4m_141734920

// @f4 0x141734960
// hkbClipGenerator::resetInternalStateAfterLoad   hkbclipgenerator.h:250
namespace f4m_141734970 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xd0];
    Object2* __restrict m_animationControl;
    uint8_t pad_d8[0x68];
    unsigned int m_localTime;
    uint8_t pad144[0xc];
    uint8_t m_atEnd;
    uint8_t m_ignoreStartTime;
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned int m10;
};

extern "C" void hkbClipGenerator_computeBeginAndEndLocalTime(void*, float, void*, void*, void*, void*, void*);

void hkbClipGenerator_resetInternalStateAfterLoad(Object* apArg1)
{
    uint8_t btemp;
    int32_t iloops;
    float ftemp;
    if (0 != apArg1->m_animationControl)
    {
        apArg1->m_animationControl->m10 = apArg1->m_localTime;
        apArg1->m_atEnd = 0;
        apArg1->m_ignoreStartTime = 1;
        ftemp = 0.0f;
        iloops = 0;
        btemp = 0;
        hkbClipGenerator_computeBeginAndEndLocalTime(apArg1, 0.0f, &ftemp, &ftemp, &ftemp, &iloops, &btemp);
        apArg1->m_atEnd = btemp;
    }
}
}   // namespace f4m_141734970

// @f4 0x142ae13a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ae13b0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ae13b0

// @f4 0x142ae13b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ae13c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor_2(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor_2(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ae13c0

// @f4 0x142bfca20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bfca30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfca30
