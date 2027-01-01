#pragma once
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/cloth/cloth/transformset/hcltransformset.h"
#include "havok/source/cloth/cloth/utilities/instantiation/hclinstantiationutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/types/hkrefptr.h"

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
template <class T, class U> class BSTSet;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class hkRefPtr;
template <class T> struct BSTScatterTableDefaultHashPolicy;
namespace BSClothUtils { class BSInstantiationUtil; struct BSInstantiationInput; }

namespace BSClothUtils {

struct BSInstantiationInput : public hclInstantiationInput {
private:
    BSInstantiationInput(const BSClothUtils::BSInstantiationInput &);
public:
    BSInstantiationInput(NiAVObject * apRoot3d, const BSTSet<hkRefPtr<hkaSkeleton>, BSTScatterTableDefaultHashPolicy> & arSkeletonSet, hclClothInstance * apClothInstance, const NiTransform & arInitialTransform);
private:
    BSClothUtils::BSInstantiationInput & operator=(const BSClothUtils::BSInstantiationInput &);
public:
    NiAVObject * pRoot3d;  // 0x8
    const BSTSet<hkRefPtr<hkaSkeleton>, BSTScatterTableDefaultHashPolicy> & rSkeletonSet;  // 0x10
    NiTransform InitialTransform;  // 0x20
};

class BSInstantiationUtil : public hclInstantiationUtil {
public:
    struct Mesh {
        char * pName;  // 0x0
        BSScrapArray<BSDynamicTriShape *> SectionA;  // 0x8
    };
private:
    BSInstantiationUtil(const BSClothUtils::BSInstantiationUtil &);
public:
    BSInstantiationUtil(NiAVObject * apCloth3d, BSClothUtils::BSInstantiationInput & arInput, hclInstantiationOutput & arOutput);
    virtual hclBuffer * getUserDisplayBuffer(const hclBufferDefinition * apBufferDefinition);
    virtual hclBuffer * getUserStaticBuffer(const hclBufferDefinition * apBufferDefinition);
    void instantiate();
private:
    void instantiateTransformSet();
    hclBuffer * instantiateBSTriShapeBuffer(const hclBufferDefinition * apBufferDefinition);
    BSClothUtils::BSInstantiationUtil & operator=(const BSClothUtils::BSInstantiationUtil &);
    NiAVObject * pCloth3d;  // 0x20
    BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32> MeshA;  // 0x28
};

enum BSClothLODLevel : unsigned int {
    LOD_ANIMATED,
    LOD_SIMULATED,
};

class BSTransformSet : public hclTransformSet {
public:
    struct DeformationBone {
        DeformationBone(unsigned int auiBoneIndex);
        hkQsTransformf PreviousStepTransform;  // 0x0
        unsigned int uiBoneIndex;  // 0x30
    };
    BSTransformSet(NiAVObject & arRoot3d, const hkaSkeleton & arSkeleton, const hkArray<unsigned short, hkContainerHeapAllocator> & arDeformedBoneIdxA, const char * apClothName, hclClothInstance * apCloth, const NiTransform & arRootTransf, const BSFixedString & arClothAssetPath);
    virtual ~BSTransformSet();
    void Teleport(const hkQsTransformf & arWorldDelta, const hkBitField * apTransformsToUpdate);
    void BeginFrame(float afPreviousFrameRemainder, float afCurrentFrameReminder, float afFrameDelta, float afStepLength, unsigned int auiNumSteps);
    void ScaleSkinBones(const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> & arBoneScaleMap, const hkBitField & arTransformScaleInterested);
    void TransformUnparentedBones(const hkQsTransformf & arTransform);
    void ResetPrediction();
    virtual hkResult notifyBeginAccess(const hclTransformSetUsage &);
    virtual hkResult notifyEndAccess();
    virtual void getDebugDisplayTransform(hkQsTransformf & arTransformOut) const;
    const NiPoint3A & QSimulationOffset() const;
    void SetSimulationOffset(const NiPoint3A & arSimOffset);
    const NiTransform & GetRootTransform() const;
    const hkaSkeleton & QSkeleton() const;
    const BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> & QBoneMap() const;
    unsigned int QRootIdx() const;
    BSClothUtils::BSClothLODLevel QTargetLODLevel() const;
    void SetTargetLODLevel(BSClothUtils::BSClothLODLevel aeTargetLodLevel);
    void SetFirstStepInSimulate();
    int QTransitionToSimulateStage() const;
    void SetTransitionToSimulateStage(int aTransitionToSimulateStage);
    bool QClothSupportsLOD() const;
    bool QSettleOnTransitionToSim() const;
    void SetSettleOnTransitionToSim(bool aSettle);
    bool QFirstFrame() const;
    bool QFirstStep() const;
    int QSimulateStateIndex() const;
    int QAnimateStateIndex() const;
    void GatherDeformationBones(BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32> & arClothDeformedBones);
private:
    hkRefPtr<const hkaSkeleton> spSkeleton;  // 0x30
    NiPointer<NiNode> spUnparentedClothNode;  // 0x38
    hkBitField TransformsWritten;  // 0x40
    hkBitField TransformsNeededForScaling;  // 0x58
    hkBitField TransformsToPredict;  // 0x70
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> BoneMap;  // 0x88
    BSTArray<NiPoint3A, BSTArrayHeapAllocator> SkinBoneScales;  // 0xa0
    BSTArray<unsigned short, BSTArrayHeapAllocator> SkinBoneScalesIndices;  // 0xb8
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> DeformationBoneChainA;  // 0xd0
    BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator> DeformationBoneA;  // 0xe8
    hkArray<hkQsTransformf, hkContainerHeapAllocator> ReferencePoseFromRoot;  // 0x100
    hkArray<hkQsTransformf, hkContainerHeapAllocator> FrameTransforms;  // 0x110
    hkArray<hkQsTransformf, hkContainerHeapAllocator> LastClothUpdateResultTransforms;  // 0x120
    hkArray<hkQsTransformf, hkContainerHeapAllocator> ScaleFixupTransformsCache;  // 0x130
    hkQsTransformf PreviousRootTransform;  // 0x140
    NiPoint3A SimulationOffset;  // 0x170
    hclClothInstance * pCloth;  // 0x180
    unsigned int uiRootIdx;  // 0x188
    unsigned int uiNumSteps;  // 0x18c
    unsigned int uiStepCounter;  // 0x190
    BSClothUtils::BSClothLODLevel eTargetLodLevel;  // 0x194
    int AnimateStateIndex;  // 0x198
    int SimulateStateIndex;  // 0x19c
    int TransitionToSimulateStage;  // 0x1a0
    float fFrameDelta;  // 0x1a4
    float fStepLength;  // 0x1a8
    float fPreviousFrameRemainder;  // 0x1ac
    float fCurrentFrameRemainder;  // 0x1b0
    bool bFirstFrame;  // 0x1b4
    bool bFirstStep;  // 0x1b5
    bool bFirstStepInSimulate;  // 0x1b6
    bool bSettleOnTransitionToSim;  // 0x1b7
};

}  // namespace BSClothUtils
