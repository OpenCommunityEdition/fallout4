#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141e086f0
// finishLoadedObjecthknpVehicleDefaultEngine   hknpvehicledefaultenginereflection.cpp:76
namespace f4m_141e08700 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e93800;

void finishLoadedObjecthknpVehicleDefaultEngine_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e93800;
    }
}
}   // namespace f4m_141e08700

// @f4 0x141e08710
// cleanupLoadedObjecthknpVehicleDefaultEngine   hknpvehicledefaultenginereflection.cpp:82
namespace f4m_141e08720 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultEngine_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e08720

// @f4 0x141e08720
// getVtablehknpVehicleDefaultEngine   hknpvehicledefaultenginereflection.cpp:86
namespace f4m_141e08730 {
extern unsigned char DAT_142e93800[];

void* getVtablehknpVehicleDefaultEngine_f()
{
    return DAT_142e93800;
}
}   // namespace f4m_141e08730

// @f4 0x141e08730
// hknpVehicleDefaultEngine::hknpVehicleDefaultEngine   hknpvehicledefaultengine.h:31
namespace f4m_141e08740 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e93800[];

Object* hknpVehicleDefaultEngine_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e93800;
    return apArg1;
}
}   // namespace f4m_141e08740

// @f4 0x141e08740
// hknpVehicleEngine::hknpVehicleEngine   hknpvehicleengine.h:44
namespace f4m_141e08750 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e937d0[];

Object* hknpVehicleEngine_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e937d0;
    return apArg1;
}
}   // namespace f4m_141e08750

// @f4 0x142b12220
// `dynamic initializer for 'hknpVehicleDefaultEngineClass''   hknpvehicledefaultenginereflection.cpp:66
namespace f4m_142b12230 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

extern hkClass hknpVehicleDefaultEngineClass_f;                // hknpVehicleDefaultEngineClass
extern hkClass hknpVehicleEngineClass;                // its parent class
extern const hkClassMember hknpVehicleDefaultEngineClass_Members[]; // its member table

// src: STRING "hknpVehicleDefaultEngine" (static construction of its reflection class)
void InitHknpVehicleDefaultEngineClass()
{
    hkClass_ctor(&hknpVehicleDefaultEngineClass_f, "hknpVehicleDefaultEngine", &hknpVehicleEngineClass, 0x38, 0, 0, 0, 0, hknpVehicleDefaultEngineClass_Members, 10, 0, 0,
                  0, 0);
}
}   // namespace f4m_142b12230

// @f4 0x142b12290
// `dynamic initializer for 'hknpVehicleDefaultEngineTypeInfo''   hknpvehicledefaultenginereflection.cpp:108
namespace f4m_142b122a0 {
extern const void* hknpVehicleDefaultEngineTypeInfo_f;
extern const void* DAT_146575988;
extern void (*DAT_146575990)();
extern void (*DAT_146575998)();
extern void* DAT_1465759a0;
extern unsigned __int64 DAT_1465759a8;
extern char DAT_142e93828[];
extern char DAT_142e93848[];
void* getVtablehknpVehicleDefaultEngine_f();
void finishLoadedObjecthknpVehicleDefaultEngine_f();
void cleanupLoadedObjecthknpVehicleDefaultEngine_f();

void init_hknpVehicleDefaultEngineTypeInfo()
{
	void* pResult = getVtablehknpVehicleDefaultEngine_f();
	hknpVehicleDefaultEngineTypeInfo_f = DAT_142e93828;
	DAT_146575988 = DAT_142e93848;
	DAT_146575990 = finishLoadedObjecthknpVehicleDefaultEngine_f;
	DAT_146575998 = cleanupLoadedObjecthknpVehicleDefaultEngine_f;
	DAT_1465759a0 = pResult;
	DAT_1465759a8 = 0x38;
}
}   // namespace f4m_142b122a0
