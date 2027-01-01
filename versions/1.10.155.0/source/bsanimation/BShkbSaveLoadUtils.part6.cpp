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

// @f4 0x142bfca20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bfca30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfca30
