#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1419e8cd0
// cleanupLoadedObjecthkCustomAttributesAttribute   hkcustomattributesreflection.cpp:68
namespace f4m_1419e8ce0 {
// Nothing to unload for a custom attributes block.
// src: PC_PDB_2019 0x1419e8ce0
void cleanupLoadedObjecthkCustomAttributes()
{
}
}   // namespace f4m_1419e8ce0

// @f4 0x1419e8ce0
// cleanupLoadedObjecthkCustomAttributes   hkcustomattributesreflection.cpp:114
namespace f4m_1419e8cf0 {
class CustomAttributeCleanup {
public:
	virtual void cleanupLoadedObjecthkCustomAttributes();
};

// src: PC_PDB_2019 0x1419e8cf0
void CustomAttributeCleanup::cleanupLoadedObjecthkCustomAttributes() {}
}   // namespace f4m_1419e8cf0

// @f4 0x142ae68c0
// `dynamic initializer for 'hkCustomAttributesAttributeClass''   hkcustomattributesreflection.cpp:58
namespace f4m_142ae68d0 {
extern unsigned char hkCustomAttributes_AttributeClass_Members[];
extern unsigned char hkCustomAttributesAttributeClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkCustomAttributesAttributeClass()
{
    hkClass_ctor(hkCustomAttributesAttributeClass_f, "hkCustomAttributesAttribute", 0, 24, 0, 0, 0, 0, hkCustomAttributes_AttributeClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae68d0

// @f4 0x142ae6920
// `dynamic initializer for 'hkCustomAttributesClass''   hkcustomattributesreflection.cpp:104
namespace f4m_142ae6930 {
extern unsigned char hkCustomAttributes_Members[];
extern unsigned char hkCustomAttributesClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkCustomAttributesClass()
{
    hkClass_ctor(hkCustomAttributesClass_f, "hkCustomAttributes", 0, 16, 0, 0, 0, 0, hkCustomAttributes_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae6930
