#include "havok/animation/animation/motionanalysis/hkafootstepanalysisinfo.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkaFootstepAnalysisInfoContainer::hkaFootstepAnalysisInfoContainer() {}

hkaFootstepAnalysisInfo::hkaFootstepAnalysisInfo(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                 hkReferencedObject(aFinishLoadedObjectFlag), m_name(aFinishLoadedObjectFlag),
                                                 m_nameStrike(aFinishLoadedObjectFlag), m_nameLift(aFinishLoadedObjectFlag),
                                                 m_nameLock(aFinishLoadedObjectFlag), m_nameUnlock(aFinishLoadedObjectFlag),
                                                 m_minPos(aFinishLoadedObjectFlag), m_maxPos(aFinishLoadedObjectFlag),
                                                 m_minVel(aFinishLoadedObjectFlag), m_maxVel(aFinishLoadedObjectFlag),
                                                 m_allBonesDown(aFinishLoadedObjectFlag), m_anyBonesDown(aFinishLoadedObjectFlag) {}
