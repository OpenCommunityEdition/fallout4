#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419acf40
// hkbClipGeneratorUtils::blendInFloatSlots   hkbclipgeneratorutils.cpp:204
namespace f4m_1419acf50 {
class hkaAnimation;
class hkaAnimationBinding : public hkReferencedObject {
public:
  hkStringPtr m_originalSkeletonName;
  hkRefPtr<hkaAnimation> m_animation;
  hkArray<short> m_transformTrackToBoneIndices;
  hkArray<short> m_floatTrackToFloatSlotIndices;
};
class hkbClipGeneratorUtils {
public:
  static void blendInFloatSlots(int, float *, int, const hkaAnimationBinding &, float, float *);
};

// src: PC_PDB_2019 0x1419acf50
void hkbClipGeneratorUtils::blendInFloatSlots(int numFloatTracks, float *floatTracks, int numFloatSlots,
                                              const hkaAnimationBinding &binding, float weight,
                                              float *floatSlotsOut) {
  const bool identity = binding.m_floatTrackToFloatSlotIndices.getSize() == 0;
  for (int i = 0; i < numFloatTracks; ++i) {
    int slot = identity ? i : int(binding.m_floatTrackToFloatSlotIndices[i]);
    if (slot < numFloatSlots) {
      const float &value = floatSlotsOut[slot];
      hkUint8 slotWeight = value != 3.40282e38f;
      float previousWeight = float(slotWeight);
      if (previousWeight > 1.0f)
        previousWeight = 1.0f;
      floatSlotsOut[slot] = value * previousWeight + weight * floatTracks[i];
    }
  }
}
}   // namespace f4m_1419acf50
