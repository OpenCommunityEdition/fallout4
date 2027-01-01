#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fb2c40
// hclObjectSpaceDeformer::_buildCompositeMatricesCpu   hclobjectspacedeformer.cpp:129
namespace f4m_141fb2c50 {
// src: PC_PDB_2019 0x141fb2c50

class hclObjectSpaceDeformer {
public:
    static void __cdecl _buildCompositeMatricesCpu(
        const hkMatrix4f& meshFromWorld,
        const hkMatrix4f* __restrict transforms,
        const hkMatrix4f* __restrict bindPoseInverseTransforms,
        hkUint32 numInputTransforms,
        hkMatrix4f* __restrict compositeOut);
};

void __cdecl hclObjectSpaceDeformer::_buildCompositeMatricesCpu(
    const hkMatrix4f& meshFromWorld,
    const hkMatrix4f* __restrict transforms,
    const hkMatrix4f* __restrict bindPoseInverseTransforms,
    hkUint32 numInputTransforms,
    hkMatrix4f* __restrict compositeOut)
{
    const int numBlocks = static_cast<hkUint16>(numInputTransforms >> 4);
    for (hkUint16 i = 0; i < numBlocks; ++i) {
        hkMath::prefetch128(transforms + 16);
        hkMath::prefetch128(transforms + 18);
        hkMath::prefetch128(transforms + 20);
        hkMath::prefetch128(transforms + 22);
        hkMath::prefetch128(transforms + 24);
        hkMath::prefetch128(transforms + 26);
        hkMath::prefetch128(transforms + 28);
        hkMath::prefetch128(transforms + 30);
        hkMath::prefetch128(bindPoseInverseTransforms + 16);
        hkMath::prefetch128(bindPoseInverseTransforms + 18);
        hkMath::prefetch128(bindPoseInverseTransforms + 20);
        hkMath::prefetch128(bindPoseInverseTransforms + 22);
        hkMath::prefetch128(bindPoseInverseTransforms + 24);
        hkMath::prefetch128(bindPoseInverseTransforms + 26);
        hkMath::prefetch128(bindPoseInverseTransforms + 28);
        hkMath::prefetch128(bindPoseInverseTransforms + 30);
        hkMath::prefetch128(compositeOut + 16);
        hkMath::prefetch128(compositeOut + 18);
        hkMath::prefetch128(compositeOut + 20);
        hkMath::prefetch128(compositeOut + 22);
        hkMath::prefetch128(compositeOut + 24);
        hkMath::prefetch128(compositeOut + 26);
        hkMath::prefetch128(compositeOut + 28);
        hkMath::prefetch128(compositeOut + 30);

        hkMatrix4f temp1, temp2, temp3, temp4, temp5, temp6, temp7, temp8, temp9, temp10, temp11, temp12, temp13, temp14, temp15, temp16;
        temp1.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp2.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp3.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp4.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp5.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp6.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp7.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp8.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp9.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp10.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp11.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp12.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp13.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp14.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp15.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp16.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        

        (compositeOut++)->setMulAffine(meshFromWorld, temp1);
        (compositeOut++)->setMulAffine(meshFromWorld, temp2);
        (compositeOut++)->setMulAffine(meshFromWorld, temp3);
        (compositeOut++)->setMulAffine(meshFromWorld, temp4);
        (compositeOut++)->setMulAffine(meshFromWorld, temp5);
        (compositeOut++)->setMulAffine(meshFromWorld, temp6);
        (compositeOut++)->setMulAffine(meshFromWorld, temp7);
        (compositeOut++)->setMulAffine(meshFromWorld, temp8);
        (compositeOut++)->setMulAffine(meshFromWorld, temp9);
        (compositeOut++)->setMulAffine(meshFromWorld, temp10);
        (compositeOut++)->setMulAffine(meshFromWorld, temp11);
        (compositeOut++)->setMulAffine(meshFromWorld, temp12);
        (compositeOut++)->setMulAffine(meshFromWorld, temp13);
        (compositeOut++)->setMulAffine(meshFromWorld, temp14);
        (compositeOut++)->setMulAffine(meshFromWorld, temp15);
        (compositeOut++)->setMulAffine(meshFromWorld, temp16);
        
    }

    const int rem = static_cast<int>(numInputTransforms & 0xf);
    for (int i = 0; i < rem; ++i) {
        hkMath::prefetch128(transforms + 1);
        hkMath::prefetch128(bindPoseInverseTransforms + 1);
        hkMatrix4f temp;
        temp.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        (compositeOut++)->setMulAffine(meshFromWorld, temp);
    }
}
}   // namespace f4m_141fb2c50

// @f4 0x141fb4c90
// hclObjectSpaceDeformer::_buildCompositeMatricesSubsetCpu   hclobjectspacedeformer.cpp:210
namespace f4m_141fb4ca0 {
// src: PC_PDB_2019 0x141fb4ca0

class hclObjectSpaceDeformer {
public:
    static void __cdecl _buildCompositeMatricesSubsetCpu(
        const hkMatrix4f& meshFromWorld,
        const hkMatrix4f* __restrict transforms,
        const hkUint16* __restrict transformSetIndices,
        const hkMatrix4f* __restrict bindPoseInverseTransforms,
        hkUint32 numInputSubsetTransforms,
        hkMatrix4f* __restrict compositeOut);
};

void __cdecl hclObjectSpaceDeformer::_buildCompositeMatricesSubsetCpu(
    const hkMatrix4f& meshFromWorld,
    const hkMatrix4f* __restrict transforms,
    const hkUint16* __restrict transformSetIndices,
    const hkMatrix4f* __restrict bindPoseInverseTransforms,
    hkUint32 numInputSubsetTransforms,
    hkMatrix4f* __restrict compositeOut)
{
    const hkUint16 numBlocks = static_cast<hkUint16>(numInputSubsetTransforms >> 4);
    for (hkUint16 i = 0; i < numBlocks; ++i) {
        hkMath::prefetch128(bindPoseInverseTransforms + 16);
        hkMath::prefetch128(bindPoseInverseTransforms + 18);
        hkMath::prefetch128(bindPoseInverseTransforms + 20);
        hkMath::prefetch128(bindPoseInverseTransforms + 22);
        hkMath::prefetch128(bindPoseInverseTransforms + 24);
        hkMath::prefetch128(bindPoseInverseTransforms + 26);
        hkMath::prefetch128(bindPoseInverseTransforms + 28);
        hkMath::prefetch128(bindPoseInverseTransforms + 30);
        hkMath::prefetch128(compositeOut + 16);
        hkMath::prefetch128(compositeOut + 18);
        hkMath::prefetch128(compositeOut + 20);
        hkMath::prefetch128(compositeOut + 22);
        hkMath::prefetch128(compositeOut + 24);
        hkMath::prefetch128(compositeOut + 26);
        hkMath::prefetch128(compositeOut + 28);
        hkMath::prefetch128(compositeOut + 30);

        hkMatrix4f temp1, temp2, temp3, temp4, temp5, temp6, temp7, temp8, temp9, temp10, temp11, temp12, temp13, temp14, temp15, temp16;
        temp1.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp2.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp3.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp4.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp5.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp6.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp7.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp8.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp9.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp10.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp11.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp12.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp13.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp14.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp15.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp16.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);

        (compositeOut++)->setMulAffine(meshFromWorld, temp1);
        (compositeOut++)->setMulAffine(meshFromWorld, temp2);
        (compositeOut++)->setMulAffine(meshFromWorld, temp3);
        (compositeOut++)->setMulAffine(meshFromWorld, temp4);
        (compositeOut++)->setMulAffine(meshFromWorld, temp5);
        (compositeOut++)->setMulAffine(meshFromWorld, temp6);
        (compositeOut++)->setMulAffine(meshFromWorld, temp7);
        (compositeOut++)->setMulAffine(meshFromWorld, temp8);
        (compositeOut++)->setMulAffine(meshFromWorld, temp9);
        (compositeOut++)->setMulAffine(meshFromWorld, temp10);
        (compositeOut++)->setMulAffine(meshFromWorld, temp11);
        (compositeOut++)->setMulAffine(meshFromWorld, temp12);
        (compositeOut++)->setMulAffine(meshFromWorld, temp13);
        (compositeOut++)->setMulAffine(meshFromWorld, temp14);
        (compositeOut++)->setMulAffine(meshFromWorld, temp15);
        (compositeOut++)->setMulAffine(meshFromWorld, temp16);
    }

    const int rem = static_cast<int>(numInputSubsetTransforms & 0xf);
    for (int i = 0; i < rem; ++i) {
        hkMath::prefetch128(bindPoseInverseTransforms + 1);
        hkMatrix4f temp;
        temp.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        (compositeOut++)->setMulAffine(meshFromWorld, temp);
    }
}
}   // namespace f4m_141fb4ca0
