#include "havok/behavior/behavior/generator/clip/hkbclipgeneratorutils.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkbClipGeneratorUtils::generateWeightedFloatSlots(int numFloatSlots, float *floatSlotValues, int numCharacterFloatSlots,
    const hkaAnimationBinding &binding, float weight, float *characterFloatSlotValues) {
    bool useIdentity = !binding.m_floatTrackToFloatSlotIndices.getSize();
    for (int i = 0; i < numFloatSlots; ++i) {
        int slotIdx = useIdentity ? i : binding.m_floatTrackToFloatSlotIndices[i];
        if (slotIdx < numCharacterFloatSlots)
            characterFloatSlotValues[slotIdx] = weight * floatSlotValues[i];
    }
}
