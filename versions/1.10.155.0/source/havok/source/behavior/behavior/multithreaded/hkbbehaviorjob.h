#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/behavior/behavior/variables/hkbvariablebindingsetutils.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriver.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkaMirroredSkeleton;
class hkaSkeleton;
class hkbCharacter;
class hkbContext;
class hkbModifier;
class hkbNode;
struct hkbGenerateNodesJobNodeSetup;

class hkbBehaviorJob : public hkJob {
public:
    enum JobSubType {
        BEHAVIOR_JOB_GENERATE_BEHAVIOR_GRAPH,
        BEHAVIOR_JOB_GENERATE_NODES,
        BEHAVIOR_JOB_UPDATE_CHARACTER,
        BEHAVIOR_JOB_END,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbBehaviorJob);
protected:
    hkbBehaviorJob(hkbBehaviorJob::JobSubType subType, unsigned short size, hkJobSpuType spuType)
        : hkJob(HK_JOB_TYPE_BEHAVIOR, subType, size, spuType), m_behaviorGenerateData(0) {}
public:
    __declspec(align(16)) hkbBehaviorGraph::GenerateWorkingData * m_behaviorGenerateData;  // 0x10
};

class hkbGenerateBehaviorGraphJob : public hkbBehaviorJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbGenerateBehaviorGraphJob);
    hkbGenerateBehaviorGraphJob()
        : hkbBehaviorJob(BEHAVIOR_JOB_GENERATE_BEHAVIOR_GRAPH, sizeof(hkbGenerateBehaviorGraphJob), HK_JOB_SPU_TYPE_DISABLED) {}
};

struct hkbModifierInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbModifierInfo);
    hkbModifier * m_modifier;  // 0x0
    hkEnum<hkbNodeType, int> m_modifierType;  // 0x8
};

struct hkbGenerateNodesJobNodeSetup {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbGenerateNodesJobNodeSetup);
    hkbNode * m_node;  // 0x0
    void * m_data;  // 0x8
    hkbGeneratorOutput::Tracks * m_tracks;  // 0x10
    int m_trackSizeBytes;  // 0x18
    int m_dataSizeBytes;  // 0x1c
    int m_firstChildIndex;  // 0x20
    int m_numChildren;  // 0x24
    hkEnum<hkbNodeType, int> m_nodeType;  // 0x28
    int m_spuOutputIndex;  // 0x2c
    int m_cpuOutputIndex;  // 0x30
    int m_trackReadWriteFlags;  // 0x34
    signed char m_variableAndAttributeSetupIndex;  // 0x38
};

class hkbGenerateNodesJob : public hkbBehaviorJob {
public:
    struct CharacterInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CharacterInfo);
        hkQsTransformf m_initialWorldFromModel;  // 0x0
        hkVector4f m_modelUpMS;  // 0x30
        hkVector4f m_modelForwardMS;  // 0x40
        hkVector4f m_modelRightMS;  // 0x50
        hkVector4f m_worldUpWS;  // 0x60
        hkaSkeleton * m_animationSkeleton;  // 0x70
        hkaMirroredSkeleton * m_mirroredSkeleton;  // 0x78
        hkbFootIkDriver::InternalLegData * m_internalLegData;  // 0x80
        hkQsTransformf * m_lastCharacterPose;  // 0x88
        int m_numInternalLegData;  // 0x90
        float m_scale;  // 0x94
    };
    struct VariableAndAttributeSetup {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(VariableAndAttributeSetup);
        hkbSyncVariableSetup m_syncVariableSetup;  // 0x0
        const int * m_attributeIdMap;  // 0x50
        int m_numAttributeIds;  // 0x58
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbGenerateNodesJob);
    hkbGenerateNodesJob() : hkbBehaviorJob(BEHAVIOR_JOB_GENERATE_NODES, sizeof(hkbGenerateNodesJob), HK_JOB_SPU_TYPE_ENABLED) {}
    hkbGenerateNodesJob::CharacterInfo * m_characterInfo;  // 0x20
    hkbGenerateNodesJobNodeSetup * m_nodeSetups;  // 0x28
    hkbGeneratorOutput::Tracks * m_tracksTemplate;  // 0x30
    hkbGenerateNodesJob::VariableAndAttributeSetup * m_variableAndAttributeSetups;  // 0x38
    hkVector4f * m_intermediateOutputTracksBufferCpu;  // 0x40
    short * m_intermediateOutputSizesSpu;  // 0x48
    unsigned int * m_intermediateOutputTracksBufferOffsetCpu;  // 0x50
    int * m_childrenIndices;  // 0x58
    float * m_attributes;  // 0x60
    unsigned int m_intermediateOutputTotalTracksBufferSizeSpu;  // 0x68
    unsigned int m_numIntermediateOutputsCpu;  // 0x6c
    unsigned short m_tracksTemplateSizeBytes;  // 0x70
    short m_childrenIndicesSizeBytes;  // 0x72
    short m_numVariableAndAttributeSetups;  // 0x74
    unsigned short m_numAttributes;  // 0x76
    unsigned char m_numNodes;  // 0x78
    unsigned char m_numIntermediateOutputsSpu;  // 0x79
    signed char m_nodeSetupIndexOfRootNode;  // 0x7a
};

class hkbUpdateCharacterJob : public hkbBehaviorJob {
public:

    hkbUpdateCharacterJob(hkbCharacter &character, hkbContext &context, float deltaTime)
        : hkbBehaviorJob(BEHAVIOR_JOB_UPDATE_CHARACTER, sizeof(hkbUpdateCharacterJob), HK_JOB_SPU_TYPE_DISABLED), m_character(character),
          m_context(context), m_deltaTime(deltaTime) {}

    hkbCharacter & m_character;  // 0x20
    hkbContext & m_context;  // 0x28
    float m_deltaTime;  // 0x30
};
