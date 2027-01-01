#include "f4_common.h"


// @f4 0x141dfebe0
// cleanupLoadedObjecthkpVehicleFrictionDescriptionAxisDescription   hkpvehiclefrictionreflection.cpp:77
namespace f4m_141dfebf0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpVehicleFrictionDescriptionAxisDescription_f()
{
}
}   // namespace f4m_141dfebf0

// @f4 0x141dfebf0
// finishLoadedObjecthkpVehicleFrictionDescription   hkpvehiclefrictionreflection.cpp:127
namespace f4m_141dfec00 {
extern void* DAT_142e89f08[]; // ??_7hkpVehicleFrictionDescription@@6B@

// src: RTTI (hkpVehicleFrictionDescription, finished in place after loading: only the vtable is set)
struct hkpVehicleFrictionDescription_141dfec00
{
    void** vtable;
};

void finishLoadedObjecthkpVehicleFrictionDescription_f(hkpVehicleFrictionDescription_141dfec00* object)
{
    if (object)
        object->vtable = DAT_142e89f08;
}
}   // namespace f4m_141dfec00

// @f4 0x141dfec10
// cleanupLoadedObjecthkpVehicleFrictionDescription   hkpvehiclefrictionreflection.cpp:133
namespace f4m_141dfec20 {
struct Object_141dfec20
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthkpVehicleFrictionDescription_f();
};

// Calls virtual function 0 with 0.
void Object_141dfec20::cleanupLoadedObjecthkpVehicleFrictionDescription_f()
{
    Call(0);
}
}   // namespace f4m_141dfec20

// @f4 0x141dfec20
// getVtablehkpVehicleFrictionDescription   hkpvehiclefrictionreflection.cpp:137
namespace f4m_141dfec30 {
// src: reasoned name

extern unsigned char DAT_142e89f08[];

void* getVtablehkpVehicleFrictionDescription_f()
{
    return DAT_142e89f08;
}
}   // namespace f4m_141dfec30

// @f4 0x141dfec30
// finishLoadedObjecthkpVehicleFrictionStatusAxisStatus   hkpvehiclefrictionreflection.cpp:201
namespace f4m_141dfec40 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpVehicleFrictionStatusAxisStatus_f()
{
}
}   // namespace f4m_141dfec40

// @f4 0x141dfec40
// cleanupLoadedObjecthkpVehicleFrictionStatusAxisStatus   hkpvehiclefrictionreflection.cpp:207
namespace f4m_141dfec50 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpVehicleFrictionStatusAxisStatus_f()
{
}
}   // namespace f4m_141dfec50

// @f4 0x141dfec50
// finishLoadedObjecthkpVehicleFrictionStatus   hkpvehiclefrictionreflection.cpp:253
namespace f4m_141dfec60 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpVehicleFrictionStatus_f()
{
}
}   // namespace f4m_141dfec60

// @f4 0x141dfec60
// cleanupLoadedObjecthkpVehicleFrictionStatus   hkpvehiclefrictionreflection.cpp:259
namespace f4m_141dfec70 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpVehicleFrictionStatus_f()
{
}
}   // namespace f4m_141dfec70

// @f4 0x141dfec70
// hkpVehicleFrictionStatus::AxisStatus::AxisStatus   hkpvehiclefriction.h:137
namespace f4m_141dfec80 {
// Returns its argument unchanged.
void* hkpVehicleFrictionStatus_AxisStatus_ctor(void* object)
{
    return object;
}
}   // namespace f4m_141dfec80

// @f4 0x141dfec80
// hkpVehicleFrictionStatus::AxisStatus::AxisStatus   hkpvehiclefriction.h:136
namespace f4m_141dfec90 {
void* hkpVehicleFrictionStatus_AxisStatus_ctor_2(void* value)
{
    return value;
}
}   // namespace f4m_141dfec90

// @f4 0x141dfec90
// hkpVehicleFrictionDescription::hkpVehicleFrictionDescription   hkpvehiclefriction.h:121
namespace f4m_141dfeca0 {
struct DispatchObject141dfeca0 { const void* dispatch; };
extern const char DAT_142e89f08[];

DispatchObject141dfeca0* hkpVehicleFrictionDescription_ctor(DispatchObject141dfeca0* self)
{
    self->dispatch = DAT_142e89f08;
    return self;
}
}   // namespace f4m_141dfeca0

// @f4 0x141dfeca0
// hkpVehicleFrictionStatus::hkpVehicleFrictionStatus   hkpvehiclefriction.h:189
namespace f4m_141dfecb0 {
void* hkpVehicleFrictionStatus_ctor(void* value)
{
    return value;
}
}   // namespace f4m_141dfecb0

// @f4 0x141dfecc0
// hkpVehicleFrictionStatus::AxisStatus::operator new   hkpvehiclefriction.h:134
namespace f4m_141dfecd0 {
void* hkpVehicleFrictionStatus_AxisStatus_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141dfecd0

// @f4 0x142b0d200
// `dynamic initializer for 'hkpVehicleFrictionDescriptionAxisDescriptionClass''   hkpvehiclefrictionreflection.cpp:67
namespace f4m_142b0d210 {
extern unsigned char hkpVehicleFrictionDescription_AxisDescriptionClass_Members[];
extern unsigned char hkpVehicleFrictionDescriptionAxisDescriptionClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpVehicleFrictionDescriptionAxisDescriptionClass()
{
    hkClass_ctor(hkpVehicleFrictionDescriptionAxisDescriptionClass_f, "hkpVehicleFrictionDescriptionAxisDescription", 0, 100, 0, 0, 0, 0, hkpVehicleFrictionDescription_AxisDescriptionClass_Members, 10, 0, 0, 0, 0);
}
}   // namespace f4m_142b0d210

// @f4 0x142b0d260
// `dynamic initializer for 'hkpVehicleFrictionDescriptionClass''   hkpvehiclefrictionreflection.cpp:117
namespace f4m_142b0d270 {
class hkClass;
class hkClassMember;

extern hkClass hkpVehicleFrictionDescriptionClass_f;                 // hkpVehicleFrictionDescription's class
extern hkClass hkReferencedObjectClass_f;                 // its parent class
extern const hkClassMember hkpVehicleFrictionDescriptionClass_Members[];   // its declared members
// hkClass constructor
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const void* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, uint32_t describedVersion);

// src: STRING "hkpVehicleFrictionDescription" (dynamic initializer of the class's reflection data)
void InitHkpVehicleFrictionDescriptionClass()
{
    hkClass_ctor(&hkpVehicleFrictionDescriptionClass_f, "hkpVehicleFrictionDescription", &hkReferencedObjectClass_f, 0xe0, nullptr, 0, nullptr, 0,
                  hkpVehicleFrictionDescriptionClass_Members, 3, nullptr, nullptr, 0, 1);
}
}   // namespace f4m_142b0d270

// @f4 0x142b0d2d0
// `dynamic initializer for 'hkpVehicleFrictionDescriptionTypeInfo''   hkpvehiclefrictionreflection.cpp:159
namespace f4m_142b0d2e0 {
extern const void* hkpVehicleFrictionDescriptionTypeInfo_f;
extern const void* DAT_146572358;
extern void (*DAT_146572360)();
extern void (*DAT_146572368)();
extern void* DAT_146572370;
extern unsigned __int64 DAT_146572378;
extern char DAT_142e89f88[];
extern char DAT_142e89fa8[];
void* getVtablehkpVehicleFrictionDescription_f();
void finishLoadedObjecthkpVehicleFrictionDescription_f();
void cleanupLoadedObjecthkpVehicleFrictionDescription_f();

void init_hkpVehicleFrictionDescriptionTypeInfo()
{
	void* pResult = getVtablehkpVehicleFrictionDescription_f();
	hkpVehicleFrictionDescriptionTypeInfo_f = DAT_142e89f88;
	DAT_146572358 = DAT_142e89fa8;
	DAT_146572360 = finishLoadedObjecthkpVehicleFrictionDescription_f;
	DAT_146572368 = cleanupLoadedObjecthkpVehicleFrictionDescription_f;
	DAT_146572370 = pResult;
	DAT_146572378 = 0xe0;
}
}   // namespace f4m_142b0d2e0

// @f4 0x142b0d330
// `dynamic initializer for 'hkpVehicleFrictionStatusAxisStatusClass''   hkpvehiclefrictionreflection.cpp:191
namespace f4m_142b0d340 {
extern unsigned char hkpVehicleFrictionStatus_AxisStatusClass_Members[];
extern unsigned char hkpVehicleFrictionStatusAxisStatusClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpVehicleFrictionStatusAxisStatusClass()
{
    hkClass_ctor(hkpVehicleFrictionStatusAxisStatusClass_f, "hkpVehicleFrictionStatusAxisStatus", 0, 36, 0, 0, 0, 0, hkpVehicleFrictionStatus_AxisStatusClass_Members, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142b0d340

// @f4 0x142b0d390
// `dynamic initializer for 'hkpVehicleFrictionStatusClass''   hkpvehiclefrictionreflection.cpp:243
namespace f4m_142b0d3a0 {
extern unsigned char hkpVehicleFrictionStatusClass_Members[];
extern unsigned char hkpVehicleFrictionStatusClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpVehicleFrictionStatusClass()
{
    hkClass_ctor(hkpVehicleFrictionStatusClass_f, "hkpVehicleFrictionStatus", 0, 72, 0, 0, 0, 0, hkpVehicleFrictionStatusClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0d3a0
