#pragma once
#include "havok/animation/physicsbridge/ragdoll/controller/hknpragdollcontroller.h"
#include "havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpragdollkeyframehierarchyutility.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkQsTransformf;
class hknpRagdoll;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpBodyId;
template <class T> class hkArrayBase;
namespace hknpRagdollKeyFrameHierarchyUtility { struct ControlData; struct Output; struct WorkElem; }

class hknpRagdollKeyFrameHierarchyController : public hknpRagdollController {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpRagdollKeyFrameHierarchyController);
protected:
    hknpRagdollKeyFrameHierarchyController(hknpRagdoll *, hknpWorld *, bool);
public:
    hknpRagdollKeyFrameHierarchyController(hknpRagdoll *, hknpWorld *, const hkArrayBase<const hknpRagdollKeyFrameHierarchyUtility::ControlData> &, const int *);
    hknpRagdollKeyFrameHierarchyController(hknpRagdoll *, hknpWorld *, const hknpRagdollKeyFrameHierarchyUtility::ControlData &);
    const hknpRagdollKeyFrameHierarchyUtility::Output & getOutput(hknpBodyId) const;
    void updateControlData(const hkArrayBase<const hknpRagdollKeyFrameHierarchyUtility::ControlData> &, const int *);
    void updateControlData(const hknpRagdollKeyFrameHierarchyUtility::ControlData &);
    void reinitialize(int);
    void reinitialize();
    void update(const hkQsTransformf &arQsTransformf, float afValue) {
        m_keyFrameData.m_worldFromRoot = arQsTransformf;
        m_ragdollControl.m_deltaTime = afValue;
    }
    virtual void driveToPose();
private:
    void init(hknpRagdoll *, hknpWorld *, bool);
public:
    hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData, hkContainerHeapAllocator> m_controlDatas;  // 0x40
    hknpRagdollKeyFrameHierarchyUtility::RagdollControl m_ragdollControl;  // 0x50
    hknpRagdollKeyFrameHierarchyUtility::PoseData m_keyFrameData;  // 0x80
    hkArray<hknpRagdollKeyFrameHierarchyUtility::WorkElem, hkContainerHeapAllocator> m_buffer;  // 0xc0
    hkArray<hknpRagdollKeyFrameHierarchyUtility::Output, hkContainerHeapAllocator> m_latestOutput;  // 0xd0
};
