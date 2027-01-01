#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141dffae0
// hknpAction::staticClass   hknpactionreflection.cpp:76
namespace f4m_141dffaf0 {
extern char hknpActionClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hknpAction_staticClass() const;
};

const void* BGSProcedureRangeExecState::hknpAction_staticClass() const
{
    return &hknpActionClass_f;
}
}   // namespace f4m_141dffaf0

// @f4 0x141dffaf0
// hknpUnaryAction::staticClass   hknpactionreflection.cpp:170
namespace f4m_141dffb00 {
extern char hknpUnaryActionClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hknpUnaryAction_staticClass() const;
};

const void* BGSProcedureRangeExecState::hknpUnaryAction_staticClass() const
{
    return &hknpUnaryActionClass_f;
}
}   // namespace f4m_141dffb00

// @f4 0x141dffb00
// hknpBinaryAction::staticClass   hknpactionreflection.cpp:139
namespace f4m_141dffb10 {
extern char hknpBinaryActionClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hknpBinaryAction_staticClass() const;
};

const void* BGSProcedureRangeExecState::hknpBinaryAction_staticClass() const
{
    return &hknpBinaryActionClass_f;
}
}   // namespace f4m_141dffb10

// @f4 0x141dffb10
// hknpArrayAction::staticClass   hknpactionreflection.cpp:107
namespace f4m_141dffb20 {
extern char hknpArrayActionClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hknpArrayAction_staticClass() const;
};

const void* BGSProcedureRangeExecState::hknpArrayAction_staticClass() const
{
    return &hknpArrayActionClass_f;
}
}   // namespace f4m_141dffb20

// @f4 0x142b0d800
// `dynamic initializer for 'hknpActionClass''   hknpactionreflection.cpp:73
namespace f4m_142b0d810 {
extern unsigned char hknpActionEnums[];
extern unsigned char hknpActionClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpActionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpActionClass()
{
    hkClass_ctor(hknpActionClass_f, "hknpAction", hkReferencedObjectClass_f, 24, 0, 0, hknpActionEnums, 1, hknpActionClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0d810

// @f4 0x142b0d870
// `dynamic initializer for 'hknpArrayActionClass''   hknpactionreflection.cpp:104
namespace f4m_142b0d880 {
// Havok reflection descriptors.
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass hknpArrayActionClass_f;
extern hkClass hknpActionClass_f;
extern hkClassMember hknpArrayAction_Members;

hkClass* hkClass_ctor(hkClass* self, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                       const hkClass** implementedInterfaces, int numImplementedInterfaces,
                       const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                       int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, uint32_t describedVersion);

// Dynamic initializer: builds the reflection class for hknpArrayAction (one member, 0x28 bytes).
void init_hknpArrayActionClass()
{
    hkClass_ctor(&hknpArrayActionClass_f, "hknpArrayAction", &hknpActionClass_f, 0x28, 0, 0, 0, 0, &hknpArrayAction_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0d880

// @f4 0x142b0d8e0
// `dynamic initializer for 'hknpBinaryActionClass''   hknpactionreflection.cpp:136
namespace f4m_142b0d8f0 {
extern const char hknpBinaryActionClass_Members[];
extern unsigned char hknpBinaryActionClass_f[];
extern unsigned char hknpActionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpBinaryActionClass()
{
    hkClass_ctor(hknpBinaryActionClass_f, "hknpBinaryAction", hknpActionClass_f, 32, 0, 0, 0, 0, hknpBinaryActionClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0d8f0

// @f4 0x142b0d950
// `dynamic initializer for 'hknpUnaryActionClass''   hknpactionreflection.cpp:167
namespace f4m_142b0d960 {
extern unsigned char hknpUnaryActionClass_Members[];
extern unsigned char hknpActionClass_f[];
extern unsigned char hknpUnaryActionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpUnaryActionClass()
{
    hkClass_ctor(hknpUnaryActionClass_f, "hknpUnaryAction", hknpActionClass_f, 32, 0, 0, 0, 0, hknpUnaryActionClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b0d960
