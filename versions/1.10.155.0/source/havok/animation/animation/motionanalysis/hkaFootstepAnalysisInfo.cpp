#include "havok/animation/animation/motionanalysis/hkafootstepanalysisinfo.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

hkaFootstepAnalysisInfoContainer::hkaFootstepAnalysisInfoContainer() {}

hkaFootstepAnalysisInfoContainer::~hkaFootstepAnalysisInfoContainer() {
}

hkaFootstepAnalysisInfo::hkaFootstepAnalysisInfo(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                 hkReferencedObject(aFinishLoadedObjectFlag), m_name(aFinishLoadedObjectFlag),
                                                 m_nameStrike(aFinishLoadedObjectFlag), m_nameLift(aFinishLoadedObjectFlag),
                                                 m_nameLock(aFinishLoadedObjectFlag), m_nameUnlock(aFinishLoadedObjectFlag),
                                                 m_minPos(aFinishLoadedObjectFlag), m_maxPos(aFinishLoadedObjectFlag),
                                                 m_minVel(aFinishLoadedObjectFlag), m_maxVel(aFinishLoadedObjectFlag),
                                                 m_allBonesDown(aFinishLoadedObjectFlag), m_anyBonesDown(aFinishLoadedObjectFlag) {}

hkaFootstepAnalysisInfo::~hkaFootstepAnalysisInfo() {
}

hkaFootstepAnalysisInfo *hkaFootstepAnalysisInfoContainer::newPreviewInfo(int numFrames, float duration, float posTol, float velTol,
    const char *name, const char *nameStrike, const char *nameLift, const char *nameLock, const char *nameUnlock) {
    hkRefPtr<hkaFootstepAnalysisInfo> info(new hkaFootstepAnalysisInfo(numFrames, duration, posTol, velTol, name, nameStrike, nameLift,
        nameLock, nameUnlock));
    m_previewInfo.pushBack(info);
    info->removeReference();
    return m_previewInfo[m_previewInfo.getSize() - 1].val();
}
