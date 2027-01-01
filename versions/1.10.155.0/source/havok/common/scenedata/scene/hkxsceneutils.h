#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkmatrixdecomposition.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkMatrix4f;
class hkTransformf;
class hkxAnimatedFloat;
class hkxAnimatedMatrix;
class hkxAnimatedQuaternion;
class hkxAnimatedVector;
class hkxCamera;
class hkxEnvironment;
class hkxIndexBuffer;
class hkxLight;
class hkxMesh;
class hkxNode;
class hkxScene;
class hkxSkinBinding;
class hkxSpline;
class hkxVertexBuffer;
class hkxVertexFloatDataChannel;
struct hkContainerHeapAllocator;
struct hkxAttributeGroup;
template <class T, class U> class hkArray;
template <class T, class U> class hkStringMap;
template <class T> class hkRefPtr;

class hkxSceneUtils {
public:
    struct SceneTransformOptions {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SceneTransformOptions);
        hkBool m_applyToNodes;
        hkBool m_applyToBuffers;
        hkBool m_applyToFloatChannels;
        hkBool m_applyToLights;
        hkBool m_applyToCameras;
        hkBool m_flipWinding;
        hkMatrix3f m_transformMatrix;
    };
    struct GraphicsNode {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GraphicsNode);
        hkxNode *m_node;
        const char *m_name;
    };
    struct TransformInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TransformInfo);
        hkMatrix3f m_transform;
        hkMatrix3f m_inverse;
        hkMatrix3f m_inverseTranspose;
        hkMatrixDecompositionImpl<float>::Decomposition m_decomposition;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkxSceneUtils);
    static void transformScene(hkxScene &, const SceneTransformOptions &);
    static void fillEnvironmentFromScene(const hkxScene &, hkxEnvironment &);
    static void reorderNodesAlphabetically(hkxScene &);
    static hkxMesh *getMeshFromNode(const hkxNode *);
    static const hkxNode *findFirstNodeUsingMesh(const hkxNode *, const hkxMesh *);
    static hkxNode *findFirstMeshNode(hkxScene *);
    static void findAllGraphicsNodes(bool, bool, const hkStringMap<int, hkContainerHeapAllocator> &, hkxNode *, hkArray<GraphicsNode, hkContainerHeapAllocator> &);
    static void findAllNodes(hkxNode *, hkArray<hkRefPtr<hkxNode>, hkContainerHeapAllocator> &);
    static void findAllMeshNodes(hkxScene *, hkxNode *, hkArray<hkRefPtr<hkxNode>, hkContainerHeapAllocator> &, hkMatrix4f *, hkArray<hkMatrix4f, hkContainerHeapAllocator> *);
private:
    static void transformVertexBuffer(const TransformInfo &, hkxVertexBuffer &);
public:
    static void transformVertexBuffer(const hkTransformf &, hkxVertexBuffer &);
    static void mergeScenes(hkxScene *, hkxScene *);
    static void removeUnusedSkinBindings(hkxScene *);
    static void removeUnusedMeshes(hkxScene *);
    static void removeDuplicateMaterials(hkxScene *);
    static void removeUnusedMaterials(hkxScene *);
    static void removeDuplicateTextures(hkxScene *);
    static void removeUnusedTextures(hkxScene *);
    static void flipWinding(hkxIndexBuffer &);
private:
    static void transformNode(const TransformInfo &, hkxNode &);
    static void transformSkinBinding(const TransformInfo &, hkxSkinBinding &);
    static void transformFloatChannel(const TransformInfo &, hkxVertexFloatDataChannel &);
    static void transformLight(const TransformInfo &, hkxLight &);
    static void transformCamera(const TransformInfo &, hkxCamera &);
    static void transformSpline(const TransformInfo &, hkxSpline &);
    static void transformAttributeGroup(const TransformInfo &, hkxAttributeGroup &);
    static void transformAnimatedFloat(const TransformInfo &, hkxAnimatedFloat &);
    static void transformAnimatedQuaternion(const TransformInfo &, hkxAnimatedQuaternion &);
    static void transformAnimatedMatrix(const TransformInfo &, hkxAnimatedMatrix &);
    static void transformAnimatedVector(const TransformInfo &, hkxAnimatedVector &);
    static void transformMatrix4(const TransformInfo &, hkMatrix4f &);
};
