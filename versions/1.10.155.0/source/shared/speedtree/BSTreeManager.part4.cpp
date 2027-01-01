#include "f4_common.h"
#include "BSTArray.h"
#include <utility>

// @f4 0x140695b40
// BSTreeManager::Update   bstreemanager.cpp:128
namespace f4m_140695b50 {
// The updater: two enable flags, a pending task, the scale and the time the last update took.
struct U5B50Updater {
    bool unk00;               // 00
    bool enabled;             // 01
    bool active;              // 02
    char unk03[0x35];         // 03
    void* pending;            // 38
    char unk40[0x08];         // 40
    uint32_t pendingCount;    // 48
    char unk4C[0x2C];         // 4C
    float scale;              // 78
    float lastUpdateTime;     // 7C
};

extern float DAT_145b5b6d0;      // the frame time in seconds
extern float DAT_143734380;      // the most time an update may take
extern uint32_t Main_iSceneIsComplex;   // whether updates get no time
extern float BSPrecisionTimer_fFrequencyMS;      // timer ticks per millisecond
extern float BSPrecisionTimer_fFrequencyMSRecip;      // milliseconds per timer tick
extern float DAT_146721bac;      // the update scale factor
extern int64_t BSTreeNodeUtils_kTreeAnimationTimer;    // when the update started (timer ticks)
extern int64_t DAT_145a012f0;    // the update's time budget (timer ticks)
extern float BSLeafAnimNode_fWindNoise;      // the computed update weight

int64_t BSPrecisionTimer_GetTimer();                                    // the timer
float GetWindNoise(float value, uint32_t unk);             // the update weight
void BSTreeManager_UpdateTreeVisibility(U5B50Updater* updater, void* source);    // takes the source in
void BSTreeManager_UpdateTreeAnimations(U5B50Updater* updater, float frameTime); // runs the update

// src: reasoned name (a time-budgeted update; the real name is not known yet).
// Unless skipped or disabled: gives the update what is left of a 35 ms frame (clamped to the maximum, none when
// updates get no time), runs it and records how long it took.
void BSTreeManager_Update(U5B50Updater* updater, void* source, bool skip)
{
    if (skip || !updater->enabled || !updater->active) {
        return;
    }
    const float frameTime = DAT_145b5b6d0;
    float budget = 35.0f - (frameTime * 1000.0f - updater->lastUpdateTime);
    if (!(budget > 0.0f)) {
        budget = 0.0f;
    }
    if (!(budget < DAT_143734380)) {
        budget = DAT_143734380;
    }
    if (Main_iSceneIsComplex) {
        budget = 0.0f;
    }
    BSTreeNodeUtils_kTreeAnimationTimer = BSPrecisionTimer_GetTimer();
    DAT_145a012f0 = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * budget);
    BSLeafAnimNode_fWindNoise = GetWindNoise(DAT_146721bac * updater->scale, 3);
    if (source) {
        BSTreeManager_UpdateTreeVisibility(updater, source);
    }
    BSTreeManager_UpdateTreeAnimations(updater, frameTime);
    if (updater->pending) {
        updater->pendingCount = 0;
    }
    updater->lastUpdateTime = static_cast<float>(BSPrecisionTimer_GetTimer() - BSTreeNodeUtils_kTreeAnimationTimer) * BSPrecisionTimer_fFrequencyMSRecip;
}
}   // namespace f4m_140695b50

// @f4 0x140696150
// BSTreeManager::SetWindMagnitude   bstreemanager.cpp:714
namespace f4m_140696160 {
// BSTreeManager::SetWindMagnitude  // src: PDB 1.10.155

struct BSTreeManager {
    char _pad0[0x78];
    float fWindStrength;    // src: PDB 1.10.155
    float fLastUpdateTime;  // src: PDB 1.10.155
    float fLodDistSqr;      // src: PDB 1.10.155
};

struct ShadowSceneNode {
    char _pad0[0x328];
    float fWindMagnitude;   // src: PDB 1.10.155
};

extern ShadowSceneNode *BSShaderManager_St;

void BSTreeManager_SetWindMagnitude(BSTreeManager *treeManager, float afWindStrength)
{
    float windMagnitude = afWindStrength * 0.1f * 0.1f;
    float clamped = windMagnitude > 0.1f ? 0.1f : windMagnitude;
    treeManager->fWindStrength = clamped < 0.0f ? 0.0f : clamped;
    BSShaderManager_St->fWindMagnitude = afWindStrength;
}
}   // namespace f4m_140696160

// @f4 0x1406972d0
// ArrayPartitionRecursive<BSTreeNode *,DoSortTrees,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_1406972e0 {
class BSTreeNode {
public:
    char fadeNode[0x1c0];
    float sortDistance;
};

class DoSortTrees {
public:
    int operator()(const BSTreeNode* tree, const BSTreeNode* pivot) const {
        const float difference = tree->sortDistance - pivot->sortDistance;
        if (difference < 0.0f)
            return -1;
        if (difference > 0.0f)
            return 1;
        return 0;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

template <class T, class Order, class Allocator>
unsigned ArrayPartitionRecursive(BSTArray<T, Allocator>&, const Order&, unsigned, unsigned);

template <>
// src: PC_PDB_2019 0x1406972e0
unsigned ArrayPartitionRecursive(BSTArray<BSTreeNode*, BSTArrayHeapAllocator>& arArray,
                                 const DoSortTrees& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    BSTreeNode* const& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            std::swap(arArray[left], arArray[last]);
    }
    std::swap(arArray[aiLowIndex], arArray[last]);
    return last;
}
}   // namespace f4m_1406972e0
