#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>


// 1.10.163: 0x14290f2f0
namespace f4m_14290f2f0 {
namespace Umbra
{
    // src: PDB 1.10.155 (ClusterPathNode is returned through a hidden pointer, so it has a constructor)
    struct ClusterPathNode
    {
        ClusterPathNode() : cluster(0), parent(0) {}
        int cluster;  // src: reasoned (bit index into the reached mask)
        int parent;   // src: reasoned (second word of the path node)
    };

    // src: PDB 1.10.155 Umbra::ConnectTraversal<T>; a binary min-heap of nodes keyed by float cost
    template <class T>
    class ConnectTraversal
    {
    public:
        T removeFirst(float& cost);  // src: PDB 1.10.155

        void* m_query;           // src: reasoned (+0x00)
        void* m_tome;            // src: reasoned (+0x08)
        unsigned int* m_reached; // src: reasoned (+0x10, one bit per cluster)
        int m_capacity;          // src: reasoned (+0x18)
        int m_count;             // src: reasoned (+0x1c)
        float m_keys[2000];      // src: reasoned (+0x20)
        T m_nodes[2000];         // src: reasoned (+0x1f60)
    };

    // src: PDB 1.10.155 ?removeFirst@?$ConnectTraversal@UClusterPathNode@Umbra@@@Umbra@@QEAA?AUClusterPathNode@2@AEAM@Z
    template <class T>
    T ConnectTraversal<T>::removeFirst(float& cost)
    {
        cost = m_keys[0];
        T first = m_nodes[0];

        if (--m_count != 0)
        {
            int count = m_count;  // Q14: count is read back inside the block (sets the register order of the sift loop)
            float lastKey = m_keys[count];
            T lastNode = m_nodes[count];

            float* keys = m_keys;  // Q14: local keys pointer declared next to the loop (sets the register order of the sift loop)
            int hole = 0;
            int child = 1;
            while (child < count)
            {
                if (child + 1 < count && keys[child] >= keys[child + 1])
                    child++;
                if (keys[child] >= lastKey)
                    break;
                keys[hole] = keys[child];
                m_nodes[hole] = m_nodes[child];
                hole = child;
                child = 2 * child + 1;
            }
            keys[hole] = lastKey;
            m_nodes[hole] = lastNode;
        }

        unsigned int* reached = m_reached;  // Q14: local pointer for the bit set (matches the shift-count load order)
        reached[first.cluster >> 5] |= 1 << (first.cluster & 31);
        return first;
    }

    template class ConnectTraversal<ClusterPathNode>;
}
}   // namespace f4m_14290f2f0

// 1.10.163: 0x14290f400
namespace f4m_14290f400 {
struct HeapItem
{
    int32_t first;
    int32_t second;
};

class MinHeap
{
public:
    void FUN_14290f400();

    int32_t m_count;
    float m_keys[2000];
    HeapItem m_values[2000];
};

void MinHeap::FUN_14290f400()
{
    if (--m_count == 0)
    {
        return;
    }

    int32_t lastIndex = m_count;
    float* keys = m_keys;
    HeapItem* values = m_values;
    float lastKey = keys[lastIndex];
    HeapItem lastValue = values[lastIndex];
    int32_t holeIndex = 0;

    for (int32_t childIndex = 1; childIndex < lastIndex; childIndex = childIndex * 2 + 1)
    {
        if (childIndex + 1 < lastIndex && keys[childIndex] >= keys[childIndex + 1])
        {
            ++childIndex;
        }
        if (keys[childIndex] >= lastKey)
        {
            break;
        }
        keys[holeIndex] = keys[childIndex];
        values[holeIndex] = values[childIndex];
        holeIndex = childIndex;
    }

    keys[holeIndex] = lastKey;
    values[holeIndex] = lastValue;
}
}   // namespace f4m_14290f400

// 1.10.163: 0x14290f4e0
namespace f4m_14290f4e0 {
struct FreeListOwner {
    uint8_t unk0000[0x5EC8];
    uint16_t* links;
    uint8_t unk5ED0[2];
    uint16_t head;
};

void FUN_14290f4e0(FreeListOwner* owner)
{
    uint16_t current = owner->head;
    uint16_t next = owner->links[current];

    if (next != 0xFFFF) {
        do {
            uint16_t link = owner->links[next];
            owner->links[next] = current;
            current = next;
            next = link;
        } while (next != 0xFFFF);
    }

    owner->links[owner->head] = 0xFFFF;
}
}   // namespace f4m_14290f4e0

// 1.10.163: 0x14290f550
namespace f4m_14290f550 {
// Sets bit index in the bit array.
void FUN_14290f550(uint32_t* bits, int32_t index)
{
    bits[index >> 5] |= 1 << (index & 0x1F);
}
}   // namespace f4m_14290f550

// 1.10.163: 0x14290f570
namespace f4m_14290f570 {
struct TrianglePoint
{
    float x, y, z;

    TrianglePoint(float px, float py, float pz) : x(px), y(py), z(pz) {}

    TrianglePoint operator-(const TrianglePoint& rhs) const
    {
        return TrianglePoint(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    float dot(const TrianglePoint& rhs) const
    {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

float FUN_14290f570(const TrianglePoint& point, const TrianglePoint& origin,
                    const TrianglePoint& vertex1, const TrianglePoint& vertex2)
{
    const TrianglePoint offset = origin - point;
    const TrianglePoint edge0 = vertex1 - origin;
    const TrianglePoint edge1 = vertex2 - origin;
    const float edge0Sq = edge0.dot(edge0);
    const float edgeDot = edge0.dot(edge1);
    const float edge1Sq = edge1.dot(edge1);
    const float offset0 = edge0.dot(offset);
    const float offset1 = edge1.dot(offset);
    const float offsetSq = offset.dot(offset);
    const float det = fabsf(edge0Sq * edge1Sq - edgeDot * edgeDot);
    float s = edgeDot * offset1 - edge1Sq * offset0;
    float t = edgeDot * offset0 - edge0Sq * offset1;
    // A nearly degenerate triangle has no usable barycentric basis.
    if (det < 0.0001f)
        return FLT_MAX;

    float distanceSq;
    if (s + t <= det) {
        if (s < 0.0f) {
            if (t < 0.0f) {
                if (offset0 < 0.0f) {
                    if (-offset0 >= edge0Sq)
                        distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
                    else {
                        s = -offset0 / edge0Sq;
                        distanceSq = offset0 * s + offsetSq;
                    }
                } else if (offset1 >= 0.0f) {
                    distanceSq = offsetSq;
                } else if (-offset1 >= edge1Sq) {
                    distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
                } else {
                    t = -offset1 / edge1Sq;
                    distanceSq = offset1 * t + offsetSq;
                }
            } else if (offset1 >= 0.0f) {
                distanceSq = offsetSq;
            } else if (-offset1 >= edge1Sq) {
                distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
            } else {
                t = -offset1 / edge1Sq;
                distanceSq = offset1 * t + offsetSq;
            }
        } else if (t < 0.0f) {
            if (offset0 >= 0.0f)
                distanceSq = offsetSq;
            else if (-offset0 >= edge0Sq)
                distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
            else {
                s = -offset0 / edge0Sq;
                distanceSq = offset0 * s + offsetSq;
            }
        } else {
            const float invDet = 1.0f / det;
            s *= invDet;
            t *= invDet;
            distanceSq = s * (edge0Sq * s + edgeDot * t + 2.0f * offset0)
                       + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq;
        }
    } else if (s < 0.0f) {
        const float start = edgeDot + offset0;
        const float end = edge1Sq + offset1;
        if (end > start) {
            const float num = end - start;
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom)
                distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
            else {
                s = num / denom;
                t = 1.0f - s;
                distanceSq = s * (edge0Sq * s + edgeDot * t + 2.0f * offset0)
                           + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq;
            }
        } else if (end <= 0.0f) {
            distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
        } else if (offset1 >= 0.0f) {
            distanceSq = offsetSq;
        } else {
            t = -offset1 / edge1Sq;
            distanceSq = offset1 * t + offsetSq;
        }
    } else if (t < 0.0f) {
        const float start = edgeDot + offset1;
        const float end = edge0Sq + offset0;
        if (end > start) {
            const float num = end - start;
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom)
                distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
            else {
                t = num / denom;
                s = 1.0f - t;
                distanceSq = s * (edge0Sq * s + edgeDot * t + 2.0f * offset0)
                           + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq;
            }
        } else if (end <= 0.0f) {
            distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
        } else if (offset0 >= 0.0f) {
            distanceSq = offsetSq;
        } else {
            s = -offset0 / edge0Sq;
            distanceSq = offset0 * s + offsetSq;
        }
    } else {
        const float num = edge1Sq + offset1 - edgeDot - offset0;
        if (num <= 0.0f)
            distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
        else {
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom)
                distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
            else {
                s = num / denom;
                t = 1.0f - s;
                distanceSq = s * (edge0Sq * s + edgeDot * t + 2.0f * offset0)
                           + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq;
            }
        }
    }
    return fabsf(distanceSq);
}
}   // namespace f4m_14290f570

// 1.10.163: 0x14290fb80
namespace f4m_14290fb80 {
// The count bits starting at bit index of the word array (the field may span two words).
uint32_t FUN_14290fb80(const uint32_t* words, int index, uint32_t count)
{
    uint32_t word = index >> 5;
    uint32_t shift = index & 0x1F;
    return ((~((1 << (0x1F - shift)) - 1) & (words[word + 1] << (0x20 - shift))) | (words[word] >> shift)) & ((1 << count) - 1);
}
}   // namespace f4m_14290fb80
