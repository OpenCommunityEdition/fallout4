#include "havok/behavior/behavior/utils/hkblodutils.h"

void hkbLodUtils::clearWeights(int numWeightsBones, float *weightsInOut) {
    unsigned __int64 bytes = static_cast<unsigned __int64>(numWeightsBones) * 4;
    float *pData = weightsInOut;
    for (int n = static_cast<int>(bytes >> 2) - 1; n >= 0; --n)
        *pData++ = 0.0f;
}
