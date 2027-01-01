#include "havok/cloth/cloth/operator/skin/hclskinoperator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclSkinOperatorClass;
extern hkClass hclSkinOperatorBoneInfluenceClass;

const hkClass &hclSkinOperator::BoneInfluence::staticClass() {
    return hclSkinOperatorBoneInfluenceClass;
}

const hkClass &hclSkinOperator::staticClass() {
    return hclSkinOperatorClass;
}
