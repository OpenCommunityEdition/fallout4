#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/custom/generator/bsistatetagging/bsistatetagginggenerator.h"
#include "havok/source/behavior/custom/generator/bsistatetagging/iistatetagginglistenersingleton.h"

IiStateTaggingListenerSingleton::~IiStateTaggingListenerSingleton() {}

BSiStateTaggingGenerator::BSiStateTaggingGenerator() : hkbGenerator(static_cast<hkbNodeType>(20)) {
    m_userData |= FLAG_ACTIVE_ONLY;
    m_pDefaultGenerator = 0;
    m_iStateToSetAs = 0;
    m_iPriority = 0;
}

BSiStateTaggingGenerator::BSiStateTaggingGenerator(const BSiStateTaggingGenerator &arBSiStateTaggingGenerator) :
                                                   hkbGenerator(arBSiStateTaggingGenerator),
                                                   m_pDefaultGenerator(arBSiStateTaggingGenerator.m_pDefaultGenerator),
                                                   m_iStateToSetAs(arBSiStateTaggingGenerator.m_iStateToSetAs) {
    int iPriority = arBSiStateTaggingGenerator.m_iPriority;
    m_userData |= FLAG_ACTIVE_ONLY;
    m_iPriority = iPriority;
}

hkbNode *BSiStateTaggingGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSiStateTaggingGenerator(*this);
}

int BSiStateTaggingGenerator::getMaxNumChildren(int aiValue) {
    return m_pDefaultGenerator ? 1 : 0;
}

bool BSiStateTaggingGenerator::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (!m_pDefaultGenerator)
        arStringPtr = "Default Generator not set.";
    return arStringPtr.getLength() == 0;
}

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
