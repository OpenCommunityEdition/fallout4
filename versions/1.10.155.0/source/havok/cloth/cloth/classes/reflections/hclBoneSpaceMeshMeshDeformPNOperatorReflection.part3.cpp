#include "f4_common.h"
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141df5e70
// cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator   hclbonespacemeshmeshdeformpnoperatorreflection.cpp:78
namespace f4m_141df5e80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df5e80

// @f4 0x141df5ff0
// hclBoneSpaceMeshMeshDeformOperator::hclBoneSpaceMeshMeshDeformOperator   hclbonespacemeshmeshdeformoperator.h:102
namespace f4m_141df6000 {
// The default constructor of hclBoneSpaceMeshMeshDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (0).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df6000 {
    NameString_141df6000() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df6000   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformOperator();
    virtual ~hclBoneSpaceMeshMeshDeformOperator();
};

hclBoneSpaceMeshMeshDeformOperator::hclBoneSpaceMeshMeshDeformOperator()
{
    type = 0;
}
}   // namespace f4m_141df6000

// @f4 0x141df6030
// hclBoneSpaceMeshMeshDeformPNOperator::hclBoneSpaceMeshMeshDeformPNOperator   hclbonespacemeshmeshdeformpnoperator.h:65
namespace f4m_141df6040 {
// The default constructor of hclBoneSpaceMeshMeshDeformPNOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (27).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df6040 {
    NameString_141df6040() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df6040   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPNOperator();
};

hclBoneSpaceMeshMeshDeformPNOperator::hclBoneSpaceMeshMeshDeformPNOperator()
{
    type = 27;
}
}   // namespace f4m_141df6040

// @f4 0x142b0b3d0
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPNOperatorClass''   hclbonespacemeshmeshdeformpnoperatorreflection.cpp:62
namespace f4m_142b0b3e0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hclBoneSpaceMeshMeshDeformPNOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclBoneSpaceMeshMeshDeformPNOperatorClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hclBoneSpaceMeshMeshDeformPNOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformPNOperatorClass_f, "hclBoneSpaceMeshMeshDeformPNOperator", hclBoneSpaceMeshMeshDeformOperatorClass, 0xb8,
                  0, 0, 0, 0, hclBoneSpaceMeshMeshDeformPNOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b3e0

// @f4 0x142b0b440
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo''   hclbonespacemeshmeshdeformpnoperatorreflection.cpp:104
namespace f4m_142b0b450 {
extern const void* hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_f;
extern const void* DAT_146571088;
extern void (*DAT_146571090)();
extern void (*DAT_146571098)();
extern void* DAT_1465710a0;
extern unsigned __int64 DAT_1465710a8;
extern char DAT_142e85d10[];
extern char DAT_142e85d38[];
void* getVtablehclBoneSpaceMeshMeshDeformPNOperator();
void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator();
void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator_f();

void init_hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceMeshMeshDeformPNOperator();
	hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_f = DAT_142e85d10;
	DAT_146571088 = DAT_142e85d38;
	DAT_146571090 = finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator;
	DAT_146571098 = cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator_f;
	DAT_1465710a0 = pResult;
	DAT_1465710a8 = 0xb8;
}
}   // namespace f4m_142b0b450
