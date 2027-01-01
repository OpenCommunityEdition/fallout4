#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x141aaba30
// hkDisplayBox::getWireframeGeometry   hkdisplaybox.cpp:85
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141aaba40 {
// src: rebuilt from the listing and PDB layouts; declarations per Havok 2014 SDK headers (no body in SDK)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkDisplayBox;
class hkDisplayGeometry;
struct hkGeometry;
enum hkDisplayGeometryType {};   // enumerators are not in the PDB facts
class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkGeometry* m_geometry;   // 0x10
    hkTransformf m_transform;   // 0x20
    hkDisplayGeometryType m_type;   // 0x60
};
class hkDisplayBox : public hkDisplayGeometry
{
public:
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> & lines, hkMemoryAllocator & a);   // the target
    hkVector4f m_halfExtents;   // 0x70
};
struct hkGeometry : public hkReferencedObject
{
    struct Triangle;
    struct Triangle
    {
        int m_a;   // 0x0
        int m_b;   // 0x4
        int m_c;   // 0x8
        int m_material;   // 0xc
    };
    hkArray<hkVector4f,hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle,hkContainerHeapAllocator> m_triangles;   // 0x20
};

void hkDisplayBox::getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a)
{
    lines._setSize(a, 24);

    hkVector4f points[8];

    {
        for (int i = 0; i < 8; i++)
        {
            hkVector4f v = m_halfExtents;
            if (i & 1) v(0) *= -1.0f;
            if (i & 2) v(1) *= -1.0f;
            if (i & 4) v(2) *= -1.0f;
            points[i] = v;
        }
    }

    {
        int k = 0;
        for (int i = 0; i < 8; i++)
        {
            for (int bit = 1; bit < 8; bit <<= 1)
            {
                int j = i ^ bit;

                if (i < j)
                {
                    lines[k++] = points[i];
                    lines[k++] = points[j];
                }
            }
        }
    }
}
}   // namespace f4m_141aaba40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
