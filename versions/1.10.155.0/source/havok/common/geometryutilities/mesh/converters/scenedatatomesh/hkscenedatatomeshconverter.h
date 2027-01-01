#pragma once
#include "havok/common/base/math/matrix/hkmatrixdecomposition.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/scenedata/mesh/hkxvertexdescription.h"

class hkMatrix4f;
class hkMeshMaterial;
class hkMeshSectionBuilder;
class hkMeshShape;
class hkMeshSystem;
class hkMeshVertexBuffer;
class hkVector4f;
class hkxMaterial;
class hkxMesh;
class hkxMeshSection;
class hkxNode;
class hkxScene;
class hkxVertexBuffer;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkArray;

class hkSceneDataToMeshConverter {
public:
    enum Space {
        SPACE_ONLY_USING_SCALE_SKEW,
        SPACE_TO_WORLD_SPACE,
        SPACE_LOCAL,
    };
    static hkMeshMaterial *convert(hkMeshSystem *, hkxMaterial *, bool);
    static hkMeshShape *convert(hkMeshSystem *, hkMeshMaterial *, const hkMatrix4f &, hkxMesh *, bool);
    static hkMeshShape *convert(hkMeshSystem *, hkMeshMaterial *, const hkxScene *, const hkxNode *, Space, bool);
    static hkMeshVertexBuffer *convertVertexBuffer(hkMeshSystem *, hkMatrixDecompositionImpl<float>::Decomposition &, hkxVertexBuffer *);
    static hkVertexFormat::ComponentUsage convertUsage(hkxVertexDescription::DataUsage);
    static void convertToElement(const hkxVertexDescription::ElementDecl *, hkVertexFormat::Element &);
    static hkResult convertIndices(const hkxMeshSection &, hkMeshSectionBuilder &, hkMeshVertexBuffer *, hkMeshMaterial *);
    static void collectVertexPositions(const hkMeshShape *, hkArray<hkVector4f, hkContainerHeapAllocator> &);
};
