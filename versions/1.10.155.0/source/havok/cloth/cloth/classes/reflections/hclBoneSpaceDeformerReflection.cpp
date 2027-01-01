#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclBoneSpaceDeformerClass;
extern hkClass hclBoneSpaceDeformerFourBlendEntryBlockClass;
extern hkClass hclBoneSpaceDeformerThreeBlendEntryBlockClass;
extern hkClass hclBoneSpaceDeformerTwoBlendEntryBlockClass;
extern hkClass hclBoneSpaceDeformerOneBlendEntryBlockClass;
extern hkClass hclBoneSpaceDeformerLocalBlockPClass;
extern hkClass hclBoneSpaceDeformerLocalBlockPNClass;
extern hkClass hclBoneSpaceDeformerLocalBlockPNTClass;
extern hkClass hclBoneSpaceDeformerLocalBlockPNTBClass;
extern hkClass hclBoneSpaceDeformerLocalBlockUnpackedPClass;
extern hkClass hclBoneSpaceDeformerLocalBlockUnpackedPNClass;
extern hkClass hclBoneSpaceDeformerLocalBlockUnpackedPNTClass;
extern hkClass hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass;

const hkClass &hclBoneSpaceDeformer::FourBlendEntryBlock::staticClass() {
    return hclBoneSpaceDeformerFourBlendEntryBlockClass;
}

const hkClass &hclBoneSpaceDeformer::ThreeBlendEntryBlock::staticClass() {
    return hclBoneSpaceDeformerThreeBlendEntryBlockClass;
}

const hkClass &hclBoneSpaceDeformer::TwoBlendEntryBlock::staticClass() {
    return hclBoneSpaceDeformerTwoBlendEntryBlockClass;
}

const hkClass &hclBoneSpaceDeformer::OneBlendEntryBlock::staticClass() {
    return hclBoneSpaceDeformerOneBlendEntryBlockClass;
}

const hkClass &hclBoneSpaceDeformer::LocalBlockP::staticClass() {
    return hclBoneSpaceDeformerLocalBlockPClass;
}

const hkClass &hclBoneSpaceDeformer::LocalBlockPN::staticClass() {
    return hclBoneSpaceDeformerLocalBlockPNClass;
}

const hkClass &hclBoneSpaceDeformer::LocalBlockPNT::staticClass() {
    return hclBoneSpaceDeformerLocalBlockPNTClass;
}

const hkClass &hclBoneSpaceDeformer::LocalBlockPNTB::staticClass() {
    return hclBoneSpaceDeformerLocalBlockPNTBClass;
}

const hkClass &hclBoneSpaceDeformer::LocalBlockUnpackedP::staticClass() {
    return hclBoneSpaceDeformerLocalBlockUnpackedPClass;
}

const hkClass &hclBoneSpaceDeformer::LocalBlockUnpackedPN::staticClass() {
    return hclBoneSpaceDeformerLocalBlockUnpackedPNClass;
}

const hkClass &hclBoneSpaceDeformer::LocalBlockUnpackedPNT::staticClass() {
    return hclBoneSpaceDeformerLocalBlockUnpackedPNTClass;
}

const hkClass &hclBoneSpaceDeformer::LocalBlockUnpackedPNTB::staticClass() {
    return hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass;
}

const hkClass &hclBoneSpaceDeformer::staticClass() {
    return hclBoneSpaceDeformerClass;
}
