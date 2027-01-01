#include "f4_common.h"
#include <intrin.h>

// @f4 0x141cd3640
// BSNoise1D::Noise   bsnoise1d.cpp:39
namespace f4m_141cd3650 {
extern bool bready;
extern int ipermutation[514];
extern float fg1_f[514];
extern int BSRandom_UnsignedInt(int limit);
extern float BSRandom_Float(float low, float high);

float BSNoise1D_Noise(float coordinate) {
    if (!bready) {
        int i;
        for (i = 0; i < 256; ++i) {
            ipermutation[i] = i;
            fg1_f[i] = BSRandom_Float(-1.0f, 1.0f);
        }
        while (--i) {
            int value = ipermutation[i];
            int j = BSRandom_UnsignedInt(256);
            ipermutation[i] = ipermutation[j];
            ipermutation[j] = value;
        }
        for (i = 0; i < 258; ++i) {
            ipermutation[256 + i] = ipermutation[i];
            fg1_f[256 + i] = fg1_f[i];
        }
        bready = true;
    }
    float t = coordinate + 4096.0f;
    int lattice = static_cast<int>(t);
    int left = lattice & 255;
    int right = (left + 1) & 255;
    t -= static_cast<float>(lattice);
    float a = t * fg1_f[ipermutation[left]];
    float b = (t - 1.0f) * fg1_f[ipermutation[right]];
    float cube = t*t*t;
    float fourth = cube*t;
    float blend = 6.0f*(fourth*t) - 15.0f*fourth + 10.0f*cube;
    return a + blend*(b-a);
}
}   // namespace f4m_141cd3650
