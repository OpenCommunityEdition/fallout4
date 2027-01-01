#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141a78970
// finishLoadedObjecthkbBindable   hkbbindablereflection.cpp:72
namespace f4m_141a78980 {
struct hkEmptyArray
{
    hkEmptyArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    void* m_data;               // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};
class hkbBindable : public hkReferencedObject
{
public:
    explicit hkbBindable(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    virtual ~hkbBindable();

    void* m_variableBindingSet;         // 0x10
    hkEmptyArray m_cachedBindables;     // 0x18
};

// src: STRING "!hkbBindable" (type registry entry: runs the constructor for an object that was loaded from a file)
void finishLoadedObjecthkbBindable(void* object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkbBindable(flag);
}
}   // namespace f4m_141a78980

// @f4 0x141a789a0
// cleanupLoadedObjecthkbBindable   hkbbindablereflection.cpp:78
namespace f4m_141a789b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBindable_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a789b0

// @f4 0x141a789b0
// getVtablehkbBindable   hkbbindablereflection.cpp:82
namespace f4m_141a789c0 {
extern unsigned char DAT_142dcd838[];

void* getVtablehkbBindable_f()
{
    return DAT_142dcd838;
}
}   // namespace f4m_141a789c0

// @f4 0x141a789c0
// hkbBindable::operator new   hkbbindable.h:35
namespace f4m_141a789d0 {
// src: PC_PDB_2019 0x141a789d0  static void* hkbBindable::operator new(unsigned __int64, void* p)
void* hkbBindable_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141a789d0

// @f4 0x142ae8630
// `dynamic initializer for 'hkbBindableClass''   hkbbindablereflection.cpp:62
namespace f4m_142ae8640 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbBindableClass_f;
extern const hkClass hkReferencedObjectClass_f;
extern hkClassMember const hkbBindable_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbBindable"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbBindable()
{
    hkClass_ctor(&hkbBindableClass_f, "hkbBindable", &hkReferencedObjectClass_f, 0x30, 0, 0, 0, 0, hkbBindable_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8640
