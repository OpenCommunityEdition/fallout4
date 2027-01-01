#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclObjectSpaceDeformerClass;
extern hkClass hclObjectSpaceDeformerFourBlendEntryBlockClass;
extern hkClass hclObjectSpaceDeformerThreeBlendEntryBlockClass;
extern hkClass hclObjectSpaceDeformerTwoBlendEntryBlockClass;
extern hkClass hclObjectSpaceDeformerOneBlendEntryBlockClass;
extern hkClass hclObjectSpaceDeformerLocalBlockPClass;
extern hkClass hclObjectSpaceDeformerLocalBlockPNClass;
extern hkClass hclObjectSpaceDeformerLocalBlockPNTClass;
extern hkClass hclObjectSpaceDeformerLocalBlockPNTBClass;
extern hkClass hclObjectSpaceDeformerLocalBlockUnpackedPClass;
extern hkClass hclObjectSpaceDeformerLocalBlockUnpackedPNClass;
extern hkClass hclObjectSpaceDeformerLocalBlockUnpackedPNTClass;
extern hkClass hclObjectSpaceDeformerLocalBlockUnpackedPNTBClass;

const hkClass &hclObjectSpaceDeformer::FourBlendEntryBlock::staticClass() {
    return hclObjectSpaceDeformerFourBlendEntryBlockClass;
}

const hkClass &hclObjectSpaceDeformer::ThreeBlendEntryBlock::staticClass() {
    return hclObjectSpaceDeformerThreeBlendEntryBlockClass;
}

const hkClass &hclObjectSpaceDeformer::TwoBlendEntryBlock::staticClass() {
    return hclObjectSpaceDeformerTwoBlendEntryBlockClass;
}

const hkClass &hclObjectSpaceDeformer::OneBlendEntryBlock::staticClass() {
    return hclObjectSpaceDeformerOneBlendEntryBlockClass;
}

const hkClass &hclObjectSpaceDeformer::LocalBlockP::staticClass() {
    return hclObjectSpaceDeformerLocalBlockPClass;
}

const hkClass &hclObjectSpaceDeformer::LocalBlockPN::staticClass() {
    return hclObjectSpaceDeformerLocalBlockPNClass;
}

const hkClass &hclObjectSpaceDeformer::LocalBlockPNT::staticClass() {
    return hclObjectSpaceDeformerLocalBlockPNTClass;
}

const hkClass &hclObjectSpaceDeformer::LocalBlockPNTB::staticClass() {
    return hclObjectSpaceDeformerLocalBlockPNTBClass;
}

const hkClass &hclObjectSpaceDeformer::LocalBlockUnpackedP::staticClass() {
    return hclObjectSpaceDeformerLocalBlockUnpackedPClass;
}

const hkClass &hclObjectSpaceDeformer::LocalBlockUnpackedPN::staticClass() {
    return hclObjectSpaceDeformerLocalBlockUnpackedPNClass;
}

const hkClass &hclObjectSpaceDeformer::LocalBlockUnpackedPNT::staticClass() {
    return hclObjectSpaceDeformerLocalBlockUnpackedPNTClass;
}

const hkClass &hclObjectSpaceDeformer::LocalBlockUnpackedPNTB::staticClass() {
    return hclObjectSpaceDeformerLocalBlockUnpackedPNTBClass;
}

const hkClass &hclObjectSpaceDeformer::staticClass() {
    return hclObjectSpaceDeformerClass;
}
