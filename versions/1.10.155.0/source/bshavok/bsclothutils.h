#pragma once
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/cloth/cloth/transformset/hcltransformset.h"
#include "havok/source/cloth/cloth/utilities/instantiation/hclinstantiationutil.h"

class BSDynamicTriShape;
class BSFixedString;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiNode;
class NiPoint3;
class NiTransform;
class hclBuffer;
class hclBufferDefinition;
class hclClothInstance;
class hkaSkeleton;
struct BSTObjectArenaScrapAlloc;
struct hclInstantiationOutput;
struct hclTransformSetUsage;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, template <class> class HashPolicy> class BSTSet;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class hkRefPtr;
template <class T> struct BSTScatterTableDefaultHashPolicy;
namespace BSClothUtils { class BSInstantiationUtil; struct BSInstantiationInput; }

namespace BSClothUtils {

struct BSInstantiationInput : public hclInstantiationInput {
private:
    BSInstantiationInput(const BSClothUtils::BSInstantiationInput &);
public:
    BSInstantiationInput(NiAVObject *apRoot3d, const BSTSet<hkRefPtr<hkaSkeleton>, BSTScatterTableDefaultHashPolicy> &arSkeletonSet, hclClothInstance *apClothInstance, const NiTransform &arInitialTransform);
private:
    BSClothUtils::BSInstantiationInput &operator=(const BSClothUtils::BSInstantiationInput &);
public:
    NiAVObject *pRoot3d;
    const BSTSet<hkRefPtr<hkaSkeleton>, BSTScatterTableDefaultHashPolicy> &rSkeletonSet;
    NiTransform InitialTransform;
};

class BSInstantiationUtil : public hclInstantiationUtil {
public:
    struct Mesh {
        char *pName;
        BSScrapArray<BSDynamicTriShape *> SectionA;
    };
private:
    BSInstantiationUtil(const BSClothUtils::BSInstantiationUtil &);
public:
    BSInstantiationUtil(NiAVObject *apCloth3d, BSClothUtils::BSInstantiationInput &arInput, hclInstantiationOutput &arOutput);
    virtual hclBuffer *getUserDisplayBuffer(const hclBufferDefinition *apBufferDefinition);
    virtual hclBuffer *getUserStaticBuffer(const hclBufferDefinition *apBufferDefinition);
    void instantiate();
private:
    void instantiateTransformSet();
    hclBuffer *instantiateBSTriShapeBuffer(const hclBufferDefinition *apBufferDefinition);
    BSClothUtils::BSInstantiationUtil &operator=(const BSClothUtils::BSInstantiationUtil &);
    NiAVObject *pCloth3d;
    BSTObjectArena<Mesh, BSTObjectArenaScrapAlloc, 32> MeshA;
};

enum BSClothLODLevel : unsigned int {
    LOD_ANIMATED,
    LOD_SIMULATED,
};

class BSTransformSet : public hclTransformSet {
public:
    struct DeformationBone {
        DeformationBone(unsigned int auiBoneIndex);
        hkQsTransformf PreviousStepTransform;
        unsigned int uiBoneIndex;
    };
    BSTransformSet(NiAVObject &arRoot3d, const hkaSkeleton &arSkeleton, const hkArray<unsigned short, hkContainerHeapAllocator> &arDeformedBoneIdxA, const char *apClothName, hclClothInstance *apCloth, const NiTransform &arRootTransf, const BSFixedString &arClothAssetPath);
    virtual ~BSTransformSet();
    void Teleport(const hkQsTransformf &arWorldDelta, const hkBitField *apTransformsToUpdate);
    void BeginFrame(float afPreviousFrameRemainder, float afCurrentFrameReminder, float afFrameDelta, float afStepLength, unsigned int auiNumSteps);
    void ScaleSkinBones(const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> &arBoneScaleMap, const hkBitField &arTransformScaleInterested);
    void TransformUnparentedBones(const hkQsTransformf &arTransform);
    void ResetPrediction();
    virtual hkResult notifyBeginAccess(const hclTransformSetUsage &);
    virtual hkResult notifyEndAccess();
    virtual void getDebugDisplayTransform(hkQsTransformf &arTransformOut) const;
    const NiPoint3A &QSimulationOffset() const { return SimulationOffset; }
    void SetSimulationOffset(const NiPoint3A &arSimOffset) { SimulationOffset = arSimOffset; }
    const NiTransform &GetRootTransform() const;
    const hkaSkeleton &QSkeleton() const { return *spSkeleton; }
    const BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> &QBoneMap() const { return BoneMap; }
    unsigned int QRootIdx() const { return uiRootIdx; }
    BSClothUtils::BSClothLODLevel QTargetLODLevel() const { return eTargetLodLevel; }
    void SetTargetLODLevel(BSClothUtils::BSClothLODLevel aeTargetLodLevel) { eTargetLodLevel = aeTargetLodLevel; }
    void SetFirstStepInSimulate() { bFirstStepInSimulate = true; }
    int QTransitionToSimulateStage() const { return TransitionToSimulateStage; }
    void SetTransitionToSimulateStage(int aTransitionToSimulateStage) { TransitionToSimulateStage = aTransitionToSimulateStage; }
    bool QClothSupportsLOD() const;
    bool QSettleOnTransitionToSim() const { return bSettleOnTransitionToSim; }
    void SetSettleOnTransitionToSim(bool aSettle) { bSettleOnTransitionToSim = aSettle; }
    bool QFirstFrame() const { return bFirstFrame; }
    bool QFirstStep() const { return bFirstStep; }
    int QSimulateStateIndex() const { return SimulateStateIndex; }
    int QAnimateStateIndex() const { return AnimateStateIndex; }
    void GatherDeformationBones(BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32> &arClothDeformedBones);
private:
    hkRefPtr<const hkaSkeleton> spSkeleton;
    NiPointer<NiNode> spUnparentedClothNode;
    hkBitField TransformsWritten;
    hkBitField TransformsNeededForScaling;
    hkBitField TransformsToPredict;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> BoneMap;
    BSTArray<NiPoint3A, BSTArrayHeapAllocator> SkinBoneScales;
    BSTArray<unsigned short, BSTArrayHeapAllocator> SkinBoneScalesIndices;
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> DeformationBoneChainA;
    BSTArray<DeformationBone, BSTArrayHeapAllocator> DeformationBoneA;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> ReferencePoseFromRoot;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> FrameTransforms;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> LastClothUpdateResultTransforms;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> ScaleFixupTransformsCache;
    hkQsTransformf PreviousRootTransform;
    NiPoint3A SimulationOffset;
    hclClothInstance *pCloth;
    unsigned int uiRootIdx;
    unsigned int uiNumSteps;
    unsigned int uiStepCounter;
    BSClothUtils::BSClothLODLevel eTargetLodLevel;
    int AnimateStateIndex;
    int SimulateStateIndex;
    int TransitionToSimulateStage;
    float fFrameDelta;
    float fStepLength;
    float fPreviousFrameRemainder;
    float fCurrentFrameRemainder;
    bool bFirstFrame;
    bool bFirstStep;
    bool bFirstStepInSimulate;
    bool bSettleOnTransitionToSim;
#ifdef BETAVERSION
    hkArray<hkVector4f, hkContainerHeapAllocator> DebugPreStepParticleHistoryA[4];
    hkArray<hkVector4f, hkContainerHeapAllocator> DebugPostStepParticleHistoryA[4];
    unsigned int uiDebugParticleHistoryIndex;
#endif
};

}  // namespace BSClothUtils
