#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/scenedata/graph/hkxnode.h"
#include "havok/common/scenedata/scene/hkxscene.h"
#include "havok/common/scenedata/scene/hkxsceneutils.h"
#include "havok/common/scenedata/skin/hkxskinbinding.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/scenedata/attributes/hkxattributeholder.h"

extern hkClass hkxMeshClass;
namespace hkString { int strCmp(const char *, const char *); }

void hkxSceneUtils::transformNode(const hkxSceneUtils::TransformInfo &arTransformInfo, hkxNode &arHkxNode) {
    for (int i = 0; i < arHkxNode.m_children.getSize(); ++i)
        transformNode(arTransformInfo, *arHkxNode.m_children[i]);
    for (int j = 0; j < arHkxNode.m_keyFrames.getSize(); ++j)
        transformMatrix4(arTransformInfo, arHkxNode.m_keyFrames[j]);
    for (int k = 0; k < arHkxNode.m_attributeGroups.getSize(); ++k)
        transformAttributeGroup(arTransformInfo, arHkxNode.m_attributeGroups[k]);
}

void hkxSceneUtils::transformSkinBinding(const hkxSceneUtils::TransformInfo &arTransformInfo, hkxSkinBinding &arHkxSkinBinding) {
    for (int i = 0; i < arHkxSkinBinding.m_bindPose.getSize(); ++i)
        transformMatrix4(arTransformInfo, arHkxSkinBinding.m_bindPose[i]);
    transformMatrix4(arTransformInfo, arHkxSkinBinding.m_initSkinTransform);
}

hkxNode *hkxSceneUtils::findFirstMeshNode(hkxScene *apHkxScene) {
    hkxNode *pRootNode = apHkxScene->m_rootNode;
    for (int i = 0; i < pRootNode->m_children.getSize(); ++i) {
        hkxNode *pHkxNode = pRootNode->m_children[i];
        const hkClass *pClass = pHkxNode->m_object.getClass();
        if (pClass && hkString::strCmp(pClass->getName(), hkxMeshClass.getName()) == 0)
            return pHkxNode;
    }
    return 0;
}
