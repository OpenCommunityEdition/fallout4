#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <cstdint>
#include "havok_base.h"
#include <stdint.h>

// @f4 0x1419bda60
// finishLoadedObjecthkbBlenderGeneratorChildInternalState   hkbblendergeneratorreflection.cpp:87
namespace f4m_1419bda70 {
void finishLoadedObjecthkbBlenderGeneratorChildInternalState_f()
{
}
}   // namespace f4m_1419bda70

// @f4 0x1419bda70
// cleanupLoadedObjecthkbBlenderGeneratorChildInternalState   hkbblendergeneratorreflection.cpp:93
namespace f4m_1419bda80 {
void cleanupLoadedObjecthkbBlenderGeneratorChildInternalState_f()
{
}
}   // namespace f4m_1419bda80

// @f4 0x1419bda80
// finishLoadedObjecthkbBlenderGenerator   hkbblendergeneratorreflection.cpp:234
namespace f4m_1419bda90 {
void hkbBlenderGenerator_ctor(void* object);

void finishLoadedObjecthkbBlenderGenerator_f(void* object)
{
    if (object != 0)
        hkbBlenderGenerator_ctor(object);
}
}   // namespace f4m_1419bda90

// @f4 0x1419bdaa0
// cleanupLoadedObjecthkbBlenderGenerator   hkbblendergeneratorreflection.cpp:240
namespace f4m_1419bdab0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbBlenderGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419bdab0

// @f4 0x1419bdab0
// getVtablehkbBlenderGenerator   hkbblendergeneratorreflection.cpp:244
namespace f4m_1419bdac0 {
// src: PC_PDB_2019 0x1419bdac0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbBlenderGenerator
{
public:
    hkbBlenderGenerator(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xE0];
};

void* getVtablehkbBlenderGenerator()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbBlenderGenerator shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_1419bdac0

// @f4 0x142ae5a50
// `dynamic initializer for 'hkbBlenderGeneratorChildInternalStateClass''   hkbblendergeneratorreflection.cpp:77
namespace f4m_142ae5a60 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbBlenderGeneratorChildInternalStateClass_f;
extern hkClassMember const hkbBlenderGenerator_ChildInternalStateClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbBlenderGeneratorChildInternalState"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbBlenderGeneratorChildInternalState()
{
    hkClass_ctor(&hkbBlenderGeneratorChildInternalStateClass_f, "hkbBlenderGeneratorChildInternalState", 0, 2, 0, 0,
                  0, 0, hkbBlenderGenerator_ChildInternalStateClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae5a60

// @f4 0x142ae5ab0
// `dynamic initializer for 'hkbBlenderGeneratorClass''   hkbblendergeneratorreflection.cpp:224
namespace f4m_142ae5ac0 {
extern unsigned char hkbBlenderGenerator_Members[];
extern unsigned char hkbBlenderGeneratorEnums[];
extern unsigned char hkbBlenderGenerator_Default[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbBlenderGeneratorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbBlenderGeneratorClass()
{
    hkClass_ctor(hkbBlenderGeneratorClass_f, "hkbBlenderGenerator", hkbGeneratorClass, 224, 0, 0, hkbBlenderGeneratorEnums, 1, hkbBlenderGenerator_Members, 16, hkbBlenderGenerator_Default, 0, 0, 1);
}
}   // namespace f4m_142ae5ac0

// @f4 0x142ae5b30
// `dynamic initializer for 'hkbBlenderGeneratorTypeInfo''   hkbblendergeneratorreflection.cpp:266
namespace f4m_142ae5b40 {
extern const char* hkbBlenderGeneratorTypeInfo_f;
extern const char* DAT_145b098c8;
extern void* DAT_145b098d0;
extern void* DAT_145b098d8;
extern void* DAT_145b098e0;
extern unsigned __int64 DAT_145b098e8;
void* getVtablehkbBlenderGenerator_f();
void finishLoadedObjecthkbBlenderGenerator_f(void* apObject);
void cleanupLoadedObjecthkbBlenderGenerator_f(void* apObject);

void init_hkbBlenderGeneratorTypeInfo()
{
	void* pType = getVtablehkbBlenderGenerator_f();
	hkbBlenderGeneratorTypeInfo_f = "hkbBlenderGenerator";
	DAT_145b098c8 = "!hkbBlenderGenerator";
	DAT_145b098d0 = finishLoadedObjecthkbBlenderGenerator_f;
	DAT_145b098d8 = cleanupLoadedObjecthkbBlenderGenerator_f;
	DAT_145b098e0 = pType;
	DAT_145b098e8 = 0xe0;
}
}   // namespace f4m_142ae5b40
