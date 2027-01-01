#pragma once
#include "havok/common/scenedata/material/hkxtextureinplace.h"
#include "havok/common/scenedata/material/hkxtexturefile.h"
#include "havok/common/scenedata/spline/hkxspline.h"
#include "havok/common/scenedata/skin/hkxskinbinding.h"
#include "havok/common/scenedata/selection/hkxnodeselectionset.h"
#include "havok/common/scenedata/mesh/hkxmesh.h"
#include "havok/common/scenedata/material/hkxmaterial.h"
#include "havok/common/scenedata/light/hkxlight.h"
#include "havok/common/scenedata/camera/hkxcamera.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/scenedata/graph/hkxnode.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
class hkxCamera;
class hkxLight;
class hkxMaterial;
class hkxMesh;
class hkxNodeSelectionSet;
class hkxSkinBinding;
class hkxSpline;
class hkxTextureFile;
class hkxTextureInplace;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;

class hkxScene : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxScene);
    static const hkClass &staticClass();
    hkxScene(hkFinishLoadedObjectFlag flag) :
        hkReferencedObject(flag),
        m_modeller(flag),
        m_asset(flag),
        m_rootNode(flag),
        m_selectionSets(flag),
        m_cameras(flag),
        m_lights(flag),
        m_meshes(flag),
        m_materials(flag),
        m_inplaceTextures(flag),
        m_externalTextures(flag),
        m_skinBindings(flag),
        m_splines(flag) {
    }
    hkxScene();
    virtual ~hkxScene();
    hkxNode *findNodeByName(const char *) const;
    hkResult getFullPathToNode(const hkxNode *, hkArray<const hkxNode *, hkContainerHeapAllocator> &) const;
    hkResult getWorldFromNodeTransform(const hkxNode *, hkMatrix4f &, int) const;
    static const hkInternalClassMember Members[];
    hkStringPtr m_modeller;
    hkStringPtr m_asset;
    float m_sceneLength;
    unsigned int m_numFrames;
    hkRefPtr<hkxNode> m_rootNode;
    hkArray<hkRefPtr<hkxNodeSelectionSet>, hkContainerHeapAllocator> m_selectionSets;
    hkArray<hkRefPtr<hkxCamera>, hkContainerHeapAllocator> m_cameras;
    hkArray<hkRefPtr<hkxLight>, hkContainerHeapAllocator> m_lights;
    hkArray<hkRefPtr<hkxMesh>, hkContainerHeapAllocator> m_meshes;
    hkArray<hkRefPtr<hkxMaterial>, hkContainerHeapAllocator> m_materials;
    hkArray<hkRefPtr<hkxTextureInplace>, hkContainerHeapAllocator> m_inplaceTextures;
    hkArray<hkRefPtr<hkxTextureFile>, hkContainerHeapAllocator> m_externalTextures;
    hkArray<hkRefPtr<hkxSkinBinding>, hkContainerHeapAllocator> m_skinBindings;
    hkArray<hkRefPtr<hkxSpline>, hkContainerHeapAllocator> m_splines;
    hkMatrix3f m_appliedTransform;
};
