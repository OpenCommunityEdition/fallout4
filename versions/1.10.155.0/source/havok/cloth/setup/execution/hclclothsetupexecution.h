#pragma once
#include "havok/cloth/setup/setupmesh/hclsetupmesh.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"

class hclBufferSetupObject;
class hclClothSetupObject;
class hclClothStateSetupObject;
class hclOperatorSetupObject;
class hclSetupMeshSection;
class hclSimClothSetupObject;
class hclTransformSetSetupObject;
class hclUserSetupRuntimeDisplayData;
class hclUserSetupRuntimeSkeletonData;
class hkReferencedObject;
struct hclTriangleSelectionInput;
struct hclVertexFloatInput;
struct hclVertexSelectionInput;
struct hkContainerHeapAllocator;
struct hkResult;

class hclClothSetupExecutionReporter {
public:
    virtual void report(const char *);
    virtual ~hclClothSetupExecutionReporter();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclClothSetupExecutionReporter);
};

class hclClothSetupExecution {
public:
    struct Options {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Options);
        Options();
        hkEnum<hclClothData::Platform, unsigned int> m_targetPlatform;
        hclClothSetupExecutionReporter *m_reporter;
        hkBool m_forceVector4;
    };
    struct Dependency {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Dependency);
        bool operator==(const Dependency &) const;
        const hkReferencedObject *m_source;
        const hkReferencedObject *m_target;
        hkBool m_readOnly;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclClothSetupExecution);
    hclClothSetupExecution(const hclClothSetupObject &, const hclUserSetupRuntimeDisplayData &, const hclUserSetupRuntimeSkeletonData *, const Options &);
    ~hclClothSetupExecution();
    hclClothData *getClothData() const;
    unsigned int getNumberOfBufferIndices(const hclBufferSetupObject *);
    unsigned int getBufferIndex(const hclBufferSetupObject *, unsigned int);
    unsigned int getTransformSetIndex(const hclTransformSetSetupObject *);
    unsigned int getSimClothIndex(const hclSimClothSetupObject *);
    unsigned int getNumberOfOperatorIndices(const hclOperatorSetupObject *);
    unsigned int getOperatorIndex(const hclOperatorSetupObject *, unsigned int);
    unsigned int getClothStateIndex(const hclClothStateSetupObject *);
    unsigned int registerAndSolveDependency(const hkReferencedObject *, const hclClothStateSetupObject *, hkBool);
    unsigned int registerAndSolveDependency(const hkReferencedObject *, const hclOperatorSetupObject *, unsigned int, hkBool);
    unsigned int registerAndSolveDependency(const hkReferencedObject *, const hclSimClothSetupObject *, hkBool);
    unsigned int registerAndSolveDependency(const hkReferencedObject *, const hclTransformSetSetupObject *, hkBool);
    unsigned int registerAndSolveDependency(const hkReferencedObject *, const hclBufferSetupObject *, unsigned int, hkBool);
    void _invalidateExecution();
    hkBool isValid() const;
    hkResult _getDependencies(const hkReferencedObject *, hkArray<const hkReferencedObject *, hkContainerHeapAllocator> &);
    hkBool _isDependencyReadOnly(const hkReferencedObject *);
    hkResult _validateSelectionChannel(const char *, const hclTriangleSelectionInput &, const hclSetupMeshSection *, bool);
    hkResult _validateSelectionChannel(const char *, const hclVertexSelectionInput &, const hclSetupMeshSection *, bool);
    hkResult _validateFloatChannel(const char *, const hclVertexFloatInput &, const hclSetupMeshSection *, float, float, bool);
    hkResult _validateDistanceChannel(const char *, const hclVertexFloatInput &, const hclSetupMeshSection *, float, float, bool);
    hkResult _validateAngleChannel(const char *, const hclVertexFloatInput &, const hclSetupMeshSection *, float, float, bool);
    hkResult _validateFloatParameter(const char *, float, float, float, bool);
    hkResult _validateIntParameter(const char *, int, int, int, bool);
    bool _favourMxOptimizations();
    hclClothData::Platform _getTargetPlatform();
    const hclUserSetupRuntimeDisplayData &_getUserSetupRuntimeDisplayData() const;
protected:
    hkResult _validateVertexChannel(const char *, hclSetupMesh::VertexChannelType, const hclVertexFloatInput &, const hclSetupMeshSection *, float, float, bool);
    unsigned int _createBufferDefinitionsAndReturnFirstIndex(const hclBufferSetupObject *);
    unsigned int _createTransformSetDefinitionAndReturnIndex(const hclTransformSetSetupObject *);
    unsigned int _createSimClothDataAndReturnIndex(const hclSimClothSetupObject *);
    unsigned int _createOperatorsAndReturnFirstIndex(const hclOperatorSetupObject *);
    unsigned int _createClothStateAndReturnIndex(const hclClothStateSetupObject *);
    void _registerDependency(const hkReferencedObject *, const hkReferencedObject *, hkBool);
    void _addBufferConversionsToClothData();
    const hclUserSetupRuntimeDisplayData &m_userSetupRuntimeDisplayData;
    hclClothData *m_clothData;
    hkPointerMap<const hclBufferSetupObject *, unsigned int, hkContainerHeapAllocator> m_bufferStartIndex;
    hkPointerMap<const hclBufferSetupObject *, unsigned int, hkContainerHeapAllocator> m_meshNumberOfBuffers;
    hkPointerMap<const hclTransformSetSetupObject *, unsigned int, hkContainerHeapAllocator> m_transformSetIndex;
    hkPointerMap<const hclSimClothSetupObject *, unsigned int, hkContainerHeapAllocator> m_simClothIndex;
    hkPointerMap<const hclOperatorSetupObject *, unsigned int, hkContainerHeapAllocator> m_operatorStartIndex;
    hkPointerMap<const hclOperatorSetupObject *, unsigned int, hkContainerHeapAllocator> m_operatorNumberOfOperators;
    hkPointerMap<const hclClothStateSetupObject *, unsigned int, hkContainerHeapAllocator> m_clothStateIndex;
    hkBool m_executionValid;
    hkArray<Dependency, hkContainerHeapAllocator> m_registeredDependencies;
    Options m_options;
};
