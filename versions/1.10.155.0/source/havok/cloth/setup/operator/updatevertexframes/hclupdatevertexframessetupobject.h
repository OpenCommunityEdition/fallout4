#pragma once
#include "havok/cloth/setup/buffer/hclbuffersetupobject.h"
#include "havok/cloth/setup/operator/hcloperatorsetupobject.h"
#include "havok/cloth/setup/types/hclvertexselectioninput.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"

class hclClothSetupExecution;
class hclOperator;
class hclSetupMeshSection;
class hclUpdateAllVertexFramesOperator;
class hclUpdateSomeVertexFramesOperator;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;

class hclUpdateVertexFramesSetupObject : public hclOperatorSetupObject {
public:
    struct VertexNeighbourhood {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(VertexNeighbourhood);
        VertexNeighbourhood(const VertexNeighbourhood &);
        VertexNeighbourhood(unsigned int);
        VertexNeighbourhood &operator=(const VertexNeighbourhood &);
        void _addVertex(unsigned int);
        void _addTriangle(unsigned int, unsigned int, unsigned int, unsigned int);
        unsigned int m_vertexIndex;
        hkArray<unsigned int, hkContainerHeapAllocator> m_neighbouringVertices;
        hkArray<unsigned int, hkContainerHeapAllocator> m_parentTriangles;
    };
    struct SubSelection {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SubSelection);
        SubSelection(const SubSelection &);
        SubSelection();
        SubSelection &operator=(const SubSelection &);
        hkArray<unsigned int, hkContainerHeapAllocator> m_vertices;
        int m_numVertices;
    };
    struct MeshInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MeshInfo);
        const hclSetupMeshSection *m_setupMeshSection;
        hkArray<unsigned int, hkContainerHeapAllocator> m_vertexSelection;
        hkArray<hkBool, hkContainerHeapAllocator> m_perVertexSelection;
        hkArray<unsigned short, hkContainerHeapAllocator> m_normalIDs;
        int m_bufferIndex;
        hkArray<VertexNeighbourhood, hkContainerHeapAllocator> m_geometricVertexNeighbourhoods;
        hkArray<VertexNeighbourhood, hkContainerHeapAllocator> m_augmentedVertexNeighbourhoods;
        bool m_doNormals;
        bool m_doTangents;
        bool m_doBiTangents;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclUpdateVertexFramesSetupObject);
    static const hkClass &staticClass();
    hclUpdateVertexFramesSetupObject(hkFinishLoadedObjectFlag flag) :
        hclOperatorSetupObject(flag),
        m_name(flag),
        m_buffer(flag),
        m_vertexSelection(flag) {
    }
    hclUpdateVertexFramesSetupObject(const hclBufferSetupObject *);
    virtual ~hclUpdateVertexFramesSetupObject();
    virtual const hkClass *getClassType() const;
    virtual const char *getName() const;
    virtual hkResult _createOperators(hclClothSetupExecution &, hkArray<hclOperator *, hkContainerHeapAllocator> &) const;
protected:
    void setupAllNormalUpdate(hclUpdateAllVertexFramesOperator *, const MeshInfo &) const;
    void setupSomeNormalUpdate(hclUpdateSomeVertexFramesOperator *, const hkArray<unsigned int, hkContainerHeapAllocator> &, const MeshInfo &) const;
    void setupInvolvedVertsAndTris(hclUpdateSomeVertexFramesOperator *, const hkArray<unsigned int, hkContainerHeapAllocator> &, const MeshInfo &) const;
    bool constructSpuOps(int, MeshInfo &, hkArray<hclOperator *, hkContainerHeapAllocator> &) const;
    void generateSingleOp(MeshInfo &, hkArray<hclOperator *, hkContainerHeapAllocator> &) const;
    void generateMultipleNormalOps(int, const MeshInfo &, hkArray<hclOperator *, hkContainerHeapAllocator> &) const;
    void generateMultipleTangentOps(int, const MeshInfo &, hkArray<hclOperator *, hkContainerHeapAllocator> &) const;
public:
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefPtr<const hclBufferSetupObject> m_buffer;
    hclVertexSelectionInput m_vertexSelection;
    hkBool m_updateNormals;
    hkBool m_updateTangents;
    hkBool m_updateBiTangents;
};
