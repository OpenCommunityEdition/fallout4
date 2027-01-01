#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae6980
// `dynamic initializer for 'hkClassMemberVersion3::Members''   hkclassversion1class.cpp:571
namespace f4m_142ae6990 {
extern void* hkClassMemberVersion3TypeEnum;
extern void* hkClassMemberVersion3FlagValuesEnum;
extern void* DAT_14383b1f8;
extern void* DAT_14383b220;
extern void* DAT_14383b270;

void* init_Members()
{
    DAT_14383b1f8 = hkClassMemberVersion3TypeEnum;
    DAT_14383b220 = hkClassMemberVersion3TypeEnum;
    DAT_14383b270 = hkClassMemberVersion3FlagValuesEnum;
    return hkClassMemberVersion3FlagValuesEnum;
}
}   // namespace f4m_142ae6990

// @f4 0x142ae69b0
// `dynamic initializer for 'hkClassVersion3::Members''   hkclassversion1class.cpp:706
namespace f4m_142ae69c0 {
extern uint64_t hkClassVersion3FlagValuesEnum;
extern uint64_t DAT_14383b430;

void init_Members_2()
{
    DAT_14383b430 = hkClassVersion3FlagValuesEnum;
}
}   // namespace f4m_142ae69c0

// @f4 0x142ae69c0
// `dynamic initializer for 'hkClassEnumItemVersion1Class''   hkclassversion1class.cpp:326
namespace f4m_142ae69d0 {
extern unsigned char hkClassEnumVersion1_Item_Members[];
extern unsigned char hkClassEnumItemVersion1Class_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkClassEnumItemVersion1Class()
{
    hkClass_ctor(hkClassEnumItemVersion1Class_f, "hkClassEnumItem", 0, 16, 0, 0, 0, 0, hkClassEnumVersion1_Item_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae69d0

// @f4 0x142ae6a20
// `dynamic initializer for 'hkClassEnumVersion1Class''   hkclassversion1class.cpp:343
namespace f4m_142ae6a30 {
extern unsigned char hkClassEnumVersion1_Members[];
extern unsigned char hkClassEnumVersion1Class_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkClassEnumVersion1Class()
{
    hkClass_ctor(hkClassEnumVersion1Class_f, "hkClassEnum", 0, 24, 0, 0, 0, 0, hkClassEnumVersion1_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae6a30

// @f4 0x142ae6a80
// `dynamic initializer for 'hkClassMemberVersion1Class''   hkclassversion1class.cpp:308
namespace f4m_142ae6a90 {
extern unsigned char hkClassMemberVersion1Enums[];
extern unsigned char hkClassMemberVersion1Class_Members_f[];
extern unsigned char hkClassMemberVersion1Class_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkClassMemberVersion1Class()
{
    hkClass_ctor(hkClassMemberVersion1Class_f, "hkClassMember", 0, 32, 0, 0, hkClassMemberVersion1Enums, 3, hkClassMemberVersion1Class_Members_f, 8, 0, 0, 0, 0);
}
}   // namespace f4m_142ae6a90

// @f4 0x142ae6af0
// `dynamic initializer for 'hkClassMemberVersion1Class_Members''   hkclassversion1class.cpp:290
namespace f4m_142ae6b00 {
extern void* hkClassMemberVersion1TypeEnum;
extern void* DAT_14383b0b8;
extern void* DAT_14383b0e0;

void* init_hkClassMemberVersion1Class_Members()
{
    DAT_14383b0b8 = hkClassMemberVersion1TypeEnum;
    DAT_14383b0e0 = hkClassMemberVersion1TypeEnum;
    return hkClassMemberVersion1TypeEnum;
}
}   // namespace f4m_142ae6b00

// @f4 0x142ae6b10
// `dynamic initializer for 'hkClassMemberVersion3Class''   hkclassversion1class.cpp:593
namespace f4m_142ae6b20 {
extern unsigned char hkClassMemberVersion3Enums[];
extern unsigned char hkClassMemberVersion3_Members[];
extern unsigned char hkClassMemberVersion3Class_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkClassMemberVersion3Class()
{
    hkClass_ctor(hkClassMemberVersion3Class_f, "hkClassMember", 0, 40, 0, 0, hkClassMemberVersion3Enums, 3, hkClassMemberVersion3_Members, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142ae6b20

// @f4 0x142ae6b80
// `dynamic initializer for 'hkClassVersion1Class''   hkclassversion1class.cpp:195
namespace f4m_142ae6b90 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkClassVersion1Class_f;
extern hkClassMember const hkClassVersion1_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkClass"); named like the bound hkClassInit_ siblings
void hkClassInit_hkClass()
{
    hkClass_ctor(&hkClassVersion1Class_f, "hkClass", 0, 0x40, 0, 0, 0, 0, hkClassVersion1_Members, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142ae6b90

// @f4 0x142ae6be0
// `dynamic initializer for 'hkClassVersion2Class''   hkclassversion1class.cpp:218
namespace f4m_142ae6bf0 {
// Havok reflection types used by the hkClass constructor (forward declarations only).
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern const char DAT_142dc7788[];       // "hkClass"
extern const unsigned char hkClassVersion2_Members[];
extern unsigned char hkClassVersion2Class_f[];

// hkClass::hkClass  // src: PDB 1.10.155
extern "C" hkClass* hkClass_ctor(
    hkClass* pThis,
    const char* className,
    const hkClass* parentClass,
    int objectSizeInBytes,
    const hkClass** implementedInterfaces,
    int numImplementedInterfaces,
    const hkClassEnum* declaredEnums,
    int numDeclaredEnums,
    const hkClassMember* declaredMembers,
    int numDeclaredMembers,
    const void* defaults,
    const hkCustomAttributes* attributes,
    unsigned int flags,
    unsigned int version);

// Dynamic initializer for hkClassVersion2Class  // src: PDB 1.10.155
void init_hkClassVersion2Class()
{
    hkClass_ctor(
        (hkClass*)hkClassVersion2Class_f,
        DAT_142dc7788,
        nullptr,
        64,
        nullptr,
        0,
        nullptr,
        0,
        (const hkClassMember*)hkClassVersion2_Members,
        7,
        nullptr,
        nullptr,
        0u,
        0u);
}
}   // namespace f4m_142ae6bf0

// @f4 0x142ae6c40
// `dynamic initializer for 'hkClassVersion3Class''   hkclassversion1class.cpp:723
namespace f4m_142ae6c50 {
extern unsigned char hkClassVersion3Enums[];
extern unsigned char hkClassVersion3_Members[];
extern unsigned char hkClassVersion3Class_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkClassVersion3Class()
{
    hkClass_ctor(hkClassVersion3Class_f, "hkClass", 0, 80, 0, 0, hkClassVersion3Enums, 2, hkClassVersion3_Members, 10, 0, 0, 0, 0);
}
}   // namespace f4m_142ae6c50
