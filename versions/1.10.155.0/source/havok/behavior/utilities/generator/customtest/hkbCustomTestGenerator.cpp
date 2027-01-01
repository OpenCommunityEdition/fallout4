#include "havok/behavior/behavior/character/hkbboneweightarray.h"
#include "havok/behavior/behavior/utils/hkbcustomidselector.h"
#include "havok/behavior/utilities/generator/customtest/hkbcustomtestgenerator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/referencepose/hkbreferenceposegenerator.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"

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

hkbCustomTestGeneratorComplexTypes::hkbCustomTestGeneratorComplexTypes(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                                       hkbCustomTestGeneratorSimpleTypes(aFinishLoadedObjectFlag),
                                                                       m_complexTypeHkObjectPtr(aFinishLoadedObjectFlag) {}

hkbCustomTestGeneratorNestedTypesBase::hkbCustomTestGeneratorNestedTypesBase(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                                             hkbCustomTestGeneratorComplexTypes(aFinishLoadedObjectFlag),
                                                                             m_nestedTypeHkbGeneratorRefPtr(aFinishLoadedObjectFlag),
                                                                             m_nestedTypeHkbModifierRefPtr(aFinishLoadedObjectFlag),
                                                                             m_nestedTypeHkbCustomIdSelectorRefPtr(aFinishLoadedObjectFlag), m_nestedTypeArrayBool(aFinishLoadedObjectFlag), m_nestedTypeArrayHkBool(aFinishLoadedObjectFlag), m_nestedTypeArrayCString(aFinishLoadedObjectFlag), m_nestedTypeArrayHkStringPtr(aFinishLoadedObjectFlag), m_nestedTypeArrayHkInt8(aFinishLoadedObjectFlag), m_nestedTypeArrayHkInt16(aFinishLoadedObjectFlag), m_nestedTypeArrayHkInt32(aFinishLoadedObjectFlag), m_nestedTypeArrayHkUint8(aFinishLoadedObjectFlag), m_nestedTypeArrayHkUint16(aFinishLoadedObjectFlag), m_nestedTypeArrayHkUint32(aFinishLoadedObjectFlag), m_nestedTypeArrayHkReal(aFinishLoadedObjectFlag), m_nestedTypeArrayHkbGeneratorPtr(aFinishLoadedObjectFlag), m_nestedTypeArrayHkbGeneratorRefPtr(aFinishLoadedObjectFlag), m_nestedTypeArrayHkbModifierPtr(aFinishLoadedObjectFlag), m_nestedTypeArrayHkbModifierRefPtr(aFinishLoadedObjectFlag), m_nestedTypeArrayHkbCustomIdSelectorPtr(aFinishLoadedObjectFlag), m_nestedTypeArrayHkbCustomIdSelectorRefPtr(aFinishLoadedObjectFlag) {}

hkbCustomTestGeneratorNestedTypes::hkbCustomTestGeneratorNestedTypes(const hkbCustomTestGeneratorNestedTypes &gen) : hkbCustomTestGeneratorNestedTypesBase(gen) {
    m_nestedTypeStruct = gen.m_nestedTypeStruct;
    m_nestedTypeArrayStruct = gen.m_nestedTypeArrayStruct;
}

hkbCustomTestGeneratorNestedTypes::hkbCustomTestGeneratorNestedTypes(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                                     hkbCustomTestGeneratorNestedTypesBase(aFinishLoadedObjectFlag),
                                                                     m_nestedTypeStruct(aFinishLoadedObjectFlag),
                                                                     m_nestedTypeArrayStruct(aFinishLoadedObjectFlag) {}

hkbCustomTestGeneratorBoneTypes::hkbCustomTestGeneratorBoneTypes(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                                 hkbCustomTestGeneratorNestedTypes(aFinishLoadedObjectFlag),
                                                                 m_boneWeightArray(aFinishLoadedObjectFlag),
                                                                 m_boneIndexArray(aFinishLoadedObjectFlag) {}

hkbCustomTestGeneratorAnnotatedTypes::hkbCustomTestGeneratorAnnotatedTypes(const hkbCustomTestGeneratorAnnotatedTypes &arHkbCustomTestGeneratorAnnotatedTypes) : hkbCustomTestGeneratorBoneTypes(arHkbCustomTestGeneratorAnnotatedTypes), m_annotatedTypeCStringFilename(arHkbCustomTestGeneratorAnnotatedTypes.m_annotatedTypeCStringFilename), m_annotatedTypeHkStringPtrFilename(arHkbCustomTestGeneratorAnnotatedTypes.m_annotatedTypeHkStringPtrFilename), m_annotatedTypeCStringScript(arHkbCustomTestGeneratorAnnotatedTypes.m_annotatedTypeCStringScript), m_annotatedTypeHkStringPtrScript(arHkbCustomTestGeneratorAnnotatedTypes.m_annotatedTypeHkStringPtrScript), m_annotatedTypeCStringBoneAttachment(arHkbCustomTestGeneratorAnnotatedTypes.m_annotatedTypeCStringBoneAttachment), m_annotatedTypeHkStringPtrBoneAttachment(arHkbCustomTestGeneratorAnnotatedTypes.m_annotatedTypeHkStringPtrBoneAttachment), m_annotatedTypeCStringLocalFrame(arHkbCustomTestGeneratorAnnotatedTypes.m_annotatedTypeCStringLocalFrame), m_annotatedTypeHkStringPtrLocalFrame(arHkbCustomTestGeneratorAnnotatedTypes.m_annotatedTypeHkStringPtrLocalFrame) {
    hkString::memCpy(&m_annotatedHiddenTypeCopyStart, &arHkbCustomTestGeneratorAnnotatedTypes.m_annotatedHiddenTypeCopyStart, 121);
    m_annotatedHiddenTypeCString1 = arHkbCustomTestGeneratorAnnotatedTypes.m_annotatedHiddenTypeCString1;
    m_annotatedHiddenTypeHkStringPtr1 = arHkbCustomTestGeneratorAnnotatedTypes.m_annotatedHiddenTypeHkStringPtr1;
    m_annotatedHiddenTypeCString2 = arHkbCustomTestGeneratorAnnotatedTypes.m_annotatedHiddenTypeCString2;
    m_annotatedHiddenTypeHkStringPtr2 = arHkbCustomTestGeneratorAnnotatedTypes.m_annotatedHiddenTypeHkStringPtr2;
}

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

hkbNode *hkbCustomTestGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbCustomTestGenerator(*this);
}
