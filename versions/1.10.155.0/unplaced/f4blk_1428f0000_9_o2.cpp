#include "f4_common.h"
#include <math.h>


// 1.10.163: 0x1428f98f0
namespace f4m_1428f98f0 {
// src: reasoned name (Umbra visibility library): sets a row-major 4x4 float matrix to identity.
void UmbraMatrix4x4SetIdentity(float* m)
{
    m[0] = 1.0f;  m[1] = 0.0f;  m[2] = 0.0f;  m[3] = 0.0f;
    m[4] = 0.0f;  m[5] = 1.0f;  m[6] = 0.0f;  m[7] = 0.0f;
    m[8] = 0.0f;  m[9] = 0.0f;  m[10] = 1.0f; m[11] = 0.0f;
    m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
}
}   // namespace f4m_1428f98f0
