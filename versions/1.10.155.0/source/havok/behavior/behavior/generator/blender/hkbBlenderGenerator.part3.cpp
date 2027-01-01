#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418cb9f0
// hkbBlenderGenerator::update   hkbblendergenerator.cpp:318
namespace f4m_1418cba00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
struct TimerRecord {
    const char* name;
    unsigned ticks;
};
struct Monitor {
    void* start;
    char* end;
    void* capacity;
    char* limit;
    void timer(const char* name) { timerAt(name,end,limit); }
    void timerAt(const char* name, char* cursor, char* cap) {
        TimerRecord* command = reinterpret_cast<TimerRecord*>(cursor);
        if (cursor < cap) {
            command->name = name;
            command->ticks = static_cast<unsigned>(__rdtsc());
            end = reinterpret_cast<char*>(command + 1);
        }
    }
};

class hkbContext;
class hkbGeneratorSyncInfo {
public:
    hkbGeneratorSyncInfo() throw();
    static void* operator new(size_t n) throw() {
        return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
    }
    char m_syncPoints[0x80];
    float m_duration;
    float m_localTime;
    float m_playbackSpeed;
    char m_rest[0x1c];
};
class hkbNode;
class hkbBehaviorGraph {
public:
    void requestUpdateActiveNodes(const hkbContext&,hkbNode*,bool);
};
class hkbCharacter { public: char state[128]; hkbBehaviorGraph* m_behaviorGraph; };
class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* getRootBehavior() const {
        return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
    }
};
class hkbNode { public: virtual void update(const hkbContext&, float); };
class hkbBlenderGenerator : public hkbNode {
public:
    char nodeData[0x70];
    hkbGeneratorSyncInfo* m_syncInfo;
    virtual void update(const hkbContext&, float);
private:
    bool updateChildrenActiveFlags();
};

// src: PC_PDB_2019 0x1418cba00
void hkbBlenderGenerator::update(const hkbContext& context, float timestep)
{
    static_cast<Monitor*>(TlsGetValue(hkMonitorStream_m_instance))->timer("TthkbBlenderGenerator::update");
    if (!m_syncInfo)
    {
        m_syncInfo = new hkbGeneratorSyncInfo();
    }
    hkbGeneratorSyncInfo& sync = *m_syncInfo;
    sync.m_localTime += timestep;
    if (sync.m_duration != 0.0f && sync.m_localTime > sync.m_duration)
    {
        sync.m_localTime -= static_cast<float>(static_cast<int>(sync.m_localTime / sync.m_duration)) * sync.m_duration;
    }
    if (updateChildrenActiveFlags())
    {
        context.getRootBehavior()->requestUpdateActiveNodes(context, this, true);
    }
    static_cast<Monitor*>(TlsGetValue(hkMonitorStream_m_instance))->timer(DAT_142c630d0);
}
}   // namespace f4m_1418cba00

// @f4 0x1418cce50
// hkbBlenderGenerator::setBoneWeight   hkbblendergenerator.cpp:495
namespace f4m_1418cce60 {
class hkbVariableBindingSet : public hkReferencedObject
{
};

class hkbBindable : public hkReferencedObject
{
public:
    __forceinline hkbBindable() : m_areBindablesCached(false), m_hasEnableChanged(false) {}
    virtual void collectBindables(void* collector);
    virtual hkBool32 copyVariablesToMembers(void* setup, void* graph, bool reverse);
    virtual void copyVariableToEnable(void* setup, void* graph);

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbBoneWeightArray : public hkbBindable
{
public:
    __forceinline hkbBoneWeightArray() {}
    hkArray<hkReal> m_boneWeights;
};

class hkbGenerator;

class hkbBlenderGeneratorChild : public hkbBindable
{
public:
    hkbGenerator* m_generator;
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;
};

class hkbBlenderGenerator
{
public:
    void setBoneWeight(int generatorIndex, int boneIndex, hkReal boneWeight);

    char m_generatorState[0x88];
    float m_referencePoseWeightThreshold, m_blendParameter, m_minCyclicBlendParameter, m_maxCyclicBlendParameter;
    short m_indexOfSyncMasterChild, m_flags;
    hkBool m_subtractLastChild;
    hkArray<hkbBlenderGeneratorChild*> m_children;
};

// src: PC_PDB_2019 0x1418cce60
void hkbBlenderGenerator::setBoneWeight(int generatorIndex, int boneIndex, hkReal boneWeight)
{
    hkbBlenderGeneratorChild* child = m_children[generatorIndex];
    if (!child->m_boneWeights.val())
    {
        child->m_boneWeights.setAndDontIncrementRefCount(new hkbBoneWeightArray());
    }
    hkArray<hkReal>& weights = child->m_boneWeights->m_boneWeights;
    if (weights.getSize() <= boneIndex)
    {
        weights.setSize(boneIndex + 1, 1.0f);
    }
    weights[boneIndex] = hkMath::min2(1.0f, hkMath::max2(0.0f, boneWeight));

    int last = weights.getSize() - 1;
    while (last >= 0 && weights[last] == 1.0f)
    {
        --last;
    }
    weights.setSize(last + 1);
}
}   // namespace f4m_1418cce60

// @f4 0x1418cd0c0
// hkbBlenderGenerator::updateChildrenActiveFlags   hkbblendergenerator.cpp:535
namespace f4m_1418cd0d0 {
// hkbBlenderGenerator::updateChildrenActiveFlags  // src: PDB 1.10.155
// Recomputes each child's active flag from its generator weight and counts the active ones.

class hkbBlenderGenerator;

struct hkbBlenderGeneratorUtils
{
    static float getGeneratorWeight(const hkbBlenderGenerator& generator, int index);
};

struct hkbChildActiveState
{
    unsigned char active;        // +0
    unsigned char newlyActive;   // +1
};

class hkbBlenderGenerator
{
public:
    bool hkbBlenderGenerator_updateChildrenActiveFlags();

private:
    void computeEndInterval();

    unsigned char unk_00[0x98];             // +0x00
    short m_syncChildIndex;                 // +0x98
    unsigned char m_flags;                  // +0x9a
    unsigned char unk_9b[0x0d];             // +0x9b
    int m_numChildren;                      // +0xa8
    unsigned char unk_ac[0x04];             // +0xac
    hkbChildActiveState* m_childStates;     // +0xb0
    unsigned char unk_b8[0x1c];             // +0xb8
    int m_numActiveChildren;                // +0xd4
};

bool hkbBlenderGenerator::hkbBlenderGenerator_updateChildrenActiveFlags()
{
    int numChildren = m_numChildren;
    bool changed = false;

    m_numActiveChildren = 0;

    if (m_flags & 0x10)
    {
        computeEndInterval();
    }

    for (int i = 0; i < numChildren; ++i)
    {
        hkbChildActiveState* child = &m_childStates[i];

        if (m_flags & 0x08)
        {
            child->active = 1;
        }
        else if (i == m_syncChildIndex)
        {
            child->active = 1;
            child->newlyActive = 0;
        }
        else
        {
            float weight = hkbBlenderGeneratorUtils::getGeneratorWeight(*this, i);
            bool wasActive = child->active != 0;
            bool active = weight != 0.0f;

            child->active = active;
            bool newlyActive = !wasActive && active;
            child->newlyActive = newlyActive;
            changed = changed || (wasActive != active);
        }

        m_numActiveChildren += child->active != 0 ? 1 : 0;
    }

    return changed;
}
}   // namespace f4m_1418cd0d0
