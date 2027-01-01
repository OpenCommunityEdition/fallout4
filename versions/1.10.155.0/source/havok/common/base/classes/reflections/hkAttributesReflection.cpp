#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141994d60
// cleanupLoadedObjecthkArrayTypeAttribute   hkattributesreflection.cpp:86
namespace f4m_141994d70 {
void cleanupLoadedObjecthkArrayTypeAttribute_f()
{
}
}   // namespace f4m_141994d70

// @f4 0x141994d70
// cleanupLoadedObjecthkDataObjectTypeAttribute   hkattributesreflection.cpp:132
namespace f4m_141994d80 {
void cleanupLoadedObjecthkDataObjectTypeAttribute_f()
{
}
}   // namespace f4m_141994d80

// @f4 0x141994d80
// cleanupLoadedObjecthkDescriptionAttribute   hkattributesreflection.cpp:178
namespace f4m_141994d90 {
void cleanupLoadedObjecthkDescriptionAttribute_f()
{
}
}   // namespace f4m_141994d90

// @f4 0x141994d90
// cleanupLoadedObjecthkDocumentationAttribute   hkattributesreflection.cpp:224
namespace f4m_141994da0 {
void cleanupLoadedObjecthkDocumentationAttribute_f()
{
}
}   // namespace f4m_141994da0

// @f4 0x141994da0
// cleanupLoadedObjecthkGizmoAttribute   hkattributesreflection.cpp:287
namespace f4m_141994db0 {
// Nothing to unload for a modeller node type attribute.
// src: PC_PDB_2019 0x141994db0
void cleanupLoadedObjecthkModelerNodeTypeAttribute()
{
}
}   // namespace f4m_141994db0

// @f4 0x141994db0
// cleanupLoadedObjecthkLinkAttribute   hkattributesreflection.cpp:350
namespace f4m_141994dc0 {
// Nothing to unload for a link attribute.
// src: PC_PDB_2019 0x141994dc0
void cleanupLoadedObjecthkLinkAttribute()
{
}
}   // namespace f4m_141994dc0

// @f4 0x141994dc0
// cleanupLoadedObjecthkModelerNodeTypeAttribute   hkattributesreflection.cpp:409
namespace f4m_141994dd0 {
// Nothing to unload for an int32 range attribute.
// src: PC_PDB_2019 0x141994dd0
void cleanupLoadedObjecthkRangeInt32Attribute()
{
}
}   // namespace f4m_141994dd0

// @f4 0x141994dd0
// cleanupLoadedObjecthkPostFinishAttribute   hkattributesreflection.cpp:455
namespace f4m_141994de0 {
// Nothing to unload for a post-finish attribute.
// src: PC_PDB_2019 0x141994de0
void cleanupLoadedObjecthkPostFinishAttribute()
{
}
}   // namespace f4m_141994de0

// @f4 0x141994de0
// cleanupLoadedObjecthkRangeInt32Attribute   hkattributesreflection.cpp:504
namespace f4m_141994df0 {
void cleanupLoadedObjecthkRangeInt32Attribute_f()
{
}
}   // namespace f4m_141994df0

// @f4 0x141994df0
// cleanupLoadedObjecthkRangeRealAttribute   hkattributesreflection.cpp:553
namespace f4m_141994e00 {
void cleanupLoadedObjecthkRangeRealAttribute_f()
{
}
}   // namespace f4m_141994e00

// @f4 0x141994e00
// cleanupLoadedObjecthkScriptableAttribute   hkattributesreflection.cpp:595
namespace f4m_141994e10 {
void cleanupLoadedObjecthkScriptableAttribute_f()
{
}
}   // namespace f4m_141994e10

// @f4 0x141994e10
// cleanupLoadedObjecthkSemanticsAttribute   hkattributesreflection.cpp:658
namespace f4m_141994e20 {
// src: PC_PDB_2019 0x141994e20
class hkBaseObject { public: virtual void cleanupLoadedObjecthkSemanticsAttribute(); };

void hkBaseObject::cleanupLoadedObjecthkSemanticsAttribute() {}
}   // namespace f4m_141994e20

// @f4 0x141994e20
// cleanupLoadedObjecthkUiAttribute   hkattributesreflection.cpp:728
namespace f4m_141994e30 {
void cleanupLoadedObjecthkUiAttribute_f()
{
}
}   // namespace f4m_141994e30

// @f4 0x142ae3e70
// `dynamic initializer for 'hkArrayTypeAttributeClass''   hkattributesreflection.cpp:76
namespace f4m_142ae3e80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkArrayTypeAttributeEnums[];
extern unsigned char hkArrayTypeAttributeClass_Members_f[];
extern unsigned char hkArrayTypeAttributeClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkArrayTypeAttributeClass()
{
    hkClass_ctor(hkArrayTypeAttributeClass_f, "hkArrayTypeAttribute", 0, 1,
                  0, 0, hkArrayTypeAttributeEnums, 1, hkArrayTypeAttributeClass_Members_f, 1,
                  0, 0, 0, 0);
}
}   // namespace f4m_142ae3e80

// @f4 0x142ae3ee0
// `dynamic initializer for 'hkArrayTypeAttributeClass_Members''   hkattributesreflection.cpp:59
namespace f4m_142ae3ef0 {
extern uint64_t hkArrayTypeAttributeArrayTypeEnum;
extern uint64_t DAT_143838d10;

void init_hkArrayTypeAttributeClass_Members()
{
    DAT_143838d10 = hkArrayTypeAttributeArrayTypeEnum;
}
}   // namespace f4m_142ae3ef0

// @f4 0x142ae3ef0
// `dynamic initializer for 'hkDataObjectTypeAttributeClass''   hkattributesreflection.cpp:122
namespace f4m_142ae3f00 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern char hkDataObjectTypeAttributeClass_f[];             // hkDataObjectTypeAttributeClass
extern const hkClassMember hkDataObjectTypeAttributeClass_Members[]; // hkDataObjectTypeAttribute class members

void hkClass_ctor(void* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, int describedVersion);

// src: STRING "hkDataObjectTypeAttribute" (dynamic initializer of its hkClass reflection object)
void InitHkDataObjectTypeAttributeClass()
{
    hkClass_ctor(hkDataObjectTypeAttributeClass_f, "hkDataObjectTypeAttribute", 0, 8, 0, 0, 0, 0, hkDataObjectTypeAttributeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3f00

// @f4 0x142ae3f50
// `dynamic initializer for 'hkDescriptionAttributeClass''   hkattributesreflection.cpp:168
namespace f4m_142ae3f60 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkDescriptionAttributeClass_f;
extern hkClassMember const hkDescriptionAttributeClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkDescriptionAttribute"); named like the bound hkClassInit_ siblings
void hkClassInit_hkDescriptionAttribute()
{
    hkClass_ctor(&hkDescriptionAttributeClass_f, "hkDescriptionAttribute", 0, 8, 0, 0, 0, 0, hkDescriptionAttributeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3f60

// @f4 0x142ae3fb0
// `dynamic initializer for 'hkDocumentationAttributeClass''   hkattributesreflection.cpp:214
namespace f4m_142ae3fc0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkDocumentationAttributeClass_f;
extern hkClassMember const hkDocumentationAttributeClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkDocumentationAttribute"); named like the bound hkClassInit_ siblings
void hkClassInit_hkDocumentationAttribute()
{
    hkClass_ctor(&hkDocumentationAttributeClass_f, "hkDocumentationAttribute", 0, 8, 0, 0, 0, 0, hkDocumentationAttributeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3fc0

// @f4 0x142ae4010
// `dynamic initializer for 'hkGizmoAttributeClass''   hkattributesreflection.cpp:277
namespace f4m_142ae4020 {
extern unsigned char hkGizmoAttributeEnums[];
extern unsigned char hkGizmoAttributeClass_Members_f[];
extern unsigned char hkGizmoAttributeClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkGizmoAttributeClass()
{
    hkClass_ctor(hkGizmoAttributeClass_f, "hkGizmoAttribute", 0, 24, 0, 0, hkGizmoAttributeEnums, 1, hkGizmoAttributeClass_Members_f, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4020

// @f4 0x142ae4080
// `dynamic initializer for 'hkGizmoAttributeClass_Members''   hkattributesreflection.cpp:260
namespace f4m_142ae4090 {
extern uint64_t hkGizmoAttributeGizmoTypeEnum;
extern uint64_t DAT_143838e70;

void init_hkGizmoAttributeClass_Members()
{
    DAT_143838e70 = hkGizmoAttributeGizmoTypeEnum;
}
}   // namespace f4m_142ae4090

// @f4 0x142ae4090
// `dynamic initializer for 'hkLinkAttributeClass''   hkattributesreflection.cpp:340
namespace f4m_142ae40a0 {
extern unsigned char hkLinkAttributeEnums[];
extern unsigned char hkLinkAttributeClass_Members_f[];
extern unsigned char hkLinkAttributeClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkLinkAttributeClass()
{
    hkClass_ctor(hkLinkAttributeClass_f, "hkLinkAttribute", 0, 1, 0, 0, hkLinkAttributeEnums, 1, hkLinkAttributeClass_Members_f, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae40a0

// @f4 0x142ae4100
// `dynamic initializer for 'hkLinkAttributeClass_Members''   hkattributesreflection.cpp:323
namespace f4m_142ae4110 {
extern uint64_t hkLinkAttributeLinkEnum;
extern uint64_t DAT_143838df8;

void init_hkLinkAttributeClass_Members()
{
    DAT_143838df8 = hkLinkAttributeLinkEnum;
}
}   // namespace f4m_142ae4110

// @f4 0x142ae4110
// `dynamic initializer for 'hkModelerNodeTypeAttributeClass''   hkattributesreflection.cpp:399
namespace f4m_142ae4120 {
extern unsigned char hkModelerNodeTypeAttributeEnums[];
extern unsigned char hkModelerNodeTypeAttributeClass_Members_f[];
extern unsigned char hkModelerNodeTypeAttributeClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkModelerNodeTypeAttributeClass()
{
    hkClass_ctor(hkModelerNodeTypeAttributeClass_f, "hkModelerNodeTypeAttribute", 0, 1, 0, 0, hkModelerNodeTypeAttributeEnums, 1, hkModelerNodeTypeAttributeClass_Members_f, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4120

// @f4 0x142ae4180
// `dynamic initializer for 'hkModelerNodeTypeAttributeClass_Members''   hkattributesreflection.cpp:382
namespace f4m_142ae4190 {
extern uint64_t hkModelerNodeTypeAttributeModelerTypeEnum;
extern uint64_t DAT_143838ef8;

void init_hkModelerNodeTypeAttributeClass_Members()
{
    DAT_143838ef8 = hkModelerNodeTypeAttributeModelerTypeEnum;
}
}   // namespace f4m_142ae4190

// @f4 0x142ae4190
// `dynamic initializer for 'hkPostFinishAttributeClass''   hkattributesreflection.cpp:445
namespace f4m_142ae41a0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkPostFinishAttributeClass_f;
extern hkClassMember const hkPostFinishAttributeClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkPostFinishAttribute"); named like the bound hkClassInit_ siblings
void hkClassInit_hkPostFinishAttribute()
{
    hkClass_ctor(&hkPostFinishAttributeClass_f, "hkPostFinishAttribute", 0, 8, 0, 0, 0, 0, hkPostFinishAttributeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae41a0

// @f4 0x142ae41f0
// `dynamic initializer for 'hkRangeInt32AttributeClass''   hkattributesreflection.cpp:494
namespace f4m_142ae4200 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkRangeInt32AttributeClass_Members[];
extern unsigned char hkRangeInt32AttributeClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkRangeInt32AttributeClass()
{
    hkClass_ctor(hkRangeInt32AttributeClass_f, "hkRangeInt32Attribute", 0, 16,
                  0, 0, 0, 0, hkRangeInt32AttributeClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4200

// @f4 0x142ae4250
// `dynamic initializer for 'hkRangeRealAttributeClass''   hkattributesreflection.cpp:543
namespace f4m_142ae4260 {
extern "C" {
extern unsigned char hkRangeRealAttributeClass_f[];
extern unsigned char hkRangeRealAttributeClass_Members[];
void *hkClass_ctor(void *dst, const char *name, void *p3, int n4,
                    void *p5, int n6, void *p7, int n8, void *p9, int n10,
                    void *p11, void *p12, int n13, int n14);
}

void *init_hkRangeRealAttributeClass()
{
    return hkClass_ctor(hkRangeRealAttributeClass_f, "hkRangeRealAttribute", 0, 16,
                         0, 0, 0, 0, hkRangeRealAttributeClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4260

// @f4 0x142ae42b0
// `dynamic initializer for 'hkScriptableAttributeClass''   hkattributesreflection.cpp:585
namespace f4m_142ae42c0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkScriptableAttributeClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkScriptableAttributeClass()
{
    hkClass_ctor(hkScriptableAttributeClass_f, "hkScriptableAttribute", 0, 1,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae42c0

// @f4 0x142ae4310
// `dynamic initializer for 'hkSemanticsAttributeClass''   hkattributesreflection.cpp:648
namespace f4m_142ae4320 {
extern unsigned char hkSemanticsAttributeEnums[];
extern unsigned char hkSemanticsAttributeClass_Members_f[];
extern unsigned char hkSemanticsAttributeClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSemanticsAttributeClass()
{
    hkClass_ctor(hkSemanticsAttributeClass_f, "hkSemanticsAttribute", 0, 1, 0, 0, hkSemanticsAttributeEnums, 1, hkSemanticsAttributeClass_Members_f, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4320

// @f4 0x142ae4380
// `dynamic initializer for 'hkSemanticsAttributeClass_Members''   hkattributesreflection.cpp:631
namespace f4m_142ae4390 {
extern uint64_t hkSemanticsAttributeSemanticsEnum;
extern uint64_t DAT_143839010;

void init_hkSemanticsAttributeClass_Members()
{
    DAT_143839010 = hkSemanticsAttributeSemanticsEnum;
}
}   // namespace f4m_142ae4390

// @f4 0x142ae4390
// `dynamic initializer for 'hkUiAttributeClass''   hkattributesreflection.cpp:718
namespace f4m_142ae43a0 {
extern const char hkUiAttributeEnums[];
extern unsigned char hkUiAttributeClass_Members_f[];
extern unsigned char hkUiAttributeClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, const char*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkUiAttributeClass()
{
    hkClass_ctor(hkUiAttributeClass_f, "hkUiAttribute", 0, 40, 0, 0, hkUiAttributeEnums, 1, hkUiAttributeClass_Members_f, 9, 0, 0, 0, 4);
}
}   // namespace f4m_142ae43a0

// @f4 0x142ae4400
// `dynamic initializer for 'hkUiAttributeClass_Members''   hkattributesreflection.cpp:695
namespace f4m_142ae4410 {
extern uint64_t hkUiAttributeHideCriteriaEnum;
extern uint64_t DAT_1438390c0;

void init_hkUiAttributeClass_Members()
{
    DAT_1438390c0 = hkUiAttributeHideCriteriaEnum;
}
}   // namespace f4m_142ae4410
