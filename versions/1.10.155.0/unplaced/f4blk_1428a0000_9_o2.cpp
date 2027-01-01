#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>


// 1.10.163: 0x1428a9f50
namespace f4m_1428a9f50 {
namespace Umbra
{

template <class T> inline const T& max2(const T& a, const T& b) { return (a >= b) ? a : b; }
template <class T> inline const T& min2(const T& a, const T& b) { return (a <= b) ? a : b; }

class Vector3
{
public:
    float x;
    float y;
    float z;
};

class ReceiverMask
{
    uint8_t unknown000[0x30];

public:
    uint16_t cells[128 * 128];

    bool addAABB(const Vector3& minCorner, const Vector3& maxCorner);
};

bool ReceiverMask::addAABB(const Vector3& minCorner, const Vector3& maxCorner) // src: PDB 1.10.155 (function name)
{
    int startX = (int)((minCorner.x + 1.0f) * 0.5f * 128.0f);
    startX = max2(startX, 0);
    int startY = (int)((minCorner.y + 1.0f) * 0.5f * 128.0f);
    startY = max2(startY, 0);
    int endX = 1 - (int)((maxCorner.x + 1.0f) * -0.5f * 128.0f);
    endX = min2(endX, 128);
    int endY = 1 - (int)((maxCorner.y + 1.0f) * -0.5f * 128.0f);
    endY = min2(endY, 128);
    if (startX >= endX || startY >= endY || maxCorner.z < 0.0f)
        return false;

    int depth = min2(1 - (int)(maxCorner.z * -65534.0f), 65535);
    int alignedEndX = endX - ((endX - startX) & 3);
    for (int y = startY; y < endY; ++y)
    {
        for (int x = startX; x < alignedEndX; x += 4)
        {
            uint16_t* cell = &cells[y * 128 + x];
            uint16_t v0 = cell[0];
            uint16_t v1 = cell[1];
            uint16_t v2 = cell[2];
            uint16_t v3 = cell[3];
            cell[0] = max2(v0, (uint16_t)depth);
            cell[1] = max2(v1, (uint16_t)depth);
            cell[2] = max2(v2, (uint16_t)depth);
            cell[3] = max2(v3, (uint16_t)depth);
        }
        for (int x = alignedEndX; x < endX; ++x)
        {
            uint16_t* cell = &cells[y * 128 + x];
            uint16_t v = cell[0];
            cell[0] = max2(v, (uint16_t)depth);
        }
    }
    return true;
}

} // namespace Umbra
}   // namespace f4m_1428a9f50
