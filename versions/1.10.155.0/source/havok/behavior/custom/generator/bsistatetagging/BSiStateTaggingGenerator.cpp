#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/generator/bsistatetagging/bsistatetagginggenerator.h"
#include "havok/source/behavior/custom/generator/bsistatetagging/iistatetagginglistenersingleton.h"

IiStateTaggingListenerSingleton::~IiStateTaggingListenerSingleton() {}

bool BSiStateTaggingGenerator::canRecycleOutput() const {
    return true;
}

BSiStateTaggingStateListener::BSiStateTaggingStateListener(int aiValue, int aiValue2) : m_iStateToSetAs(aiValue), m_iPriority(aiValue2) {}

BSiStateTaggingStateListener::BSiStateTaggingStateListener(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                           hkbStateListener(aFinishLoadedObjectFlag) {}

BSiStateTaggingStateListener::BSiStateTaggingStateListener(const BSiStateTaggingStateListener &arBSiStateTaggingStateListener) :
                                                           m_iStateToSetAs(arBSiStateTaggingStateListener.m_iStateToSetAs),
                                                           m_iPriority(arBSiStateTaggingStateListener.m_iPriority) {}

BSiStateTaggingStateListener &BSiStateTaggingStateListener::operator=(const BSiStateTaggingStateListener &arBSiStateTaggingStateListener) {
    m_iStateToSetAs = arBSiStateTaggingStateListener.m_iStateToSetAs;
    m_iPriority = arBSiStateTaggingStateListener.m_iPriority;
    return *this;
}

const hkClass *BSiStateTaggingStateListener::getClassType() const {
    return &staticClass();
}

hkbStateListener *BSiStateTaggingStateListener::clone() {
    return 0;
}
