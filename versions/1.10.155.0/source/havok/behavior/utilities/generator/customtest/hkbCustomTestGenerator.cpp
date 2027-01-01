#include "havok/behavior/behavior/character/hkbboneweightarray.h"
#include "havok/behavior/utilities/generator/customtest/hkbcustomtestgenerator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/behavior/behavior/generator/referencepose/hkbreferenceposegenerator.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"

namespace hkString { void memCpy(void *, const void *, int); }

hkbCustomTestGeneratorHiddenTypes::hkbCustomTestGeneratorHiddenTypes(const hkbCustomTestGeneratorHiddenTypes &arHkbCustomTestGeneratorHiddenTypes) : hkbReferencePoseGenerator(arHkbCustomTestGeneratorHiddenTypes) {}

hkbCustomTestGeneratorHiddenTypes::hkbCustomTestGeneratorHiddenTypes(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                                     hkbReferencePoseGenerator(aFinishLoadedObjectFlag) {}

hkbCustomTestGeneratorSimpleTypes::hkbCustomTestGeneratorSimpleTypes(const hkbCustomTestGeneratorSimpleTypes &arHkbCustomTestGeneratorSimpleTypes) : hkbCustomTestGeneratorHiddenTypes(arHkbCustomTestGeneratorSimpleTypes) {
    hkString::memCpy(&m_simpleHiddenTypeCopyStart, &arHkbCustomTestGeneratorSimpleTypes.m_simpleHiddenTypeCopyStart, 85);
    m_simpleTypeCString = arHkbCustomTestGeneratorSimpleTypes.m_simpleTypeCString;
    m_simpleTypeHkStringPtr = arHkbCustomTestGeneratorSimpleTypes.m_simpleTypeHkStringPtr;
}

hkbCustomTestGeneratorSimpleTypes::hkbCustomTestGeneratorSimpleTypes(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                                     hkbCustomTestGeneratorHiddenTypes(aFinishLoadedObjectFlag),
                                                                     m_simpleTypeHkStringPtr(aFinishLoadedObjectFlag) {}

hkbCustomTestGeneratorAnnotatedTypes::hkbCustomTestGeneratorAnnotatedTypes(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                                           hkbCustomTestGeneratorBoneTypes(aFinishLoadedObjectFlag),
                                                                           m_annotatedTypeHkStringPtrFilename(aFinishLoadedObjectFlag),
                                                                           m_annotatedTypeHkStringPtrScript(aFinishLoadedObjectFlag),
                                                                           m_annotatedTypeHkStringPtrBoneAttachment(aFinishLoadedObjectFlag), m_annotatedTypeHkStringPtrLocalFrame(aFinishLoadedObjectFlag), m_annotatedHiddenTypeHkStringPtr1(aFinishLoadedObjectFlag), m_annotatedHiddenTypeHkStringPtr2(aFinishLoadedObjectFlag) {}

hkbCustomTestGenerator::hkbCustomTestGenerator(const hkbCustomTestGenerator &arHkbCustomTestGenerator) :
                                               hkbCustomTestGeneratorAnnotatedTypes(arHkbCustomTestGenerator) {}

hkbCustomTestGenerator::hkbCustomTestGenerator(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                               hkbCustomTestGeneratorAnnotatedTypes(aFinishLoadedObjectFlag) {}

void hkbCustomTestGenerator::collectBindables(hkbBindableCollector &arHkbBindableCollector) {
    arHkbBindableCollector.collectBindable(this);
    if (m_boneIndexArray)
        m_boneIndexArray->collectBindables(arHkbBindableCollector);
    if (m_boneWeightArray)
        m_boneWeightArray->collectBindables(arHkbBindableCollector);
}
