#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1417b9d80
// hkRefCountedProperties::staticClass   hkrefcountedpropertiesreflection.cpp:128
namespace f4m_1417b9d90 {
extern unsigned char hkRefCountedPropertiesClass_f[];

void* hkRefCountedProperties_staticClass()
{
    return hkRefCountedPropertiesClass_f;
}
}   // namespace f4m_1417b9d90

// @f4 0x1417b9d90
// hkRefCountedProperties::Entry::staticClass   hkrefcountedpropertiesreflection.cpp:76
namespace f4m_1417b9da0 {
extern unsigned char hkRefCountedPropertiesEntryClass_f[];

void* hkRefCountedProperties_Entry_staticClass()
{
    return hkRefCountedPropertiesEntryClass_f;
}
}   // namespace f4m_1417b9da0

// @f4 0x1417b9da0
// finishLoadedObjecthkRefCountedPropertiesEntry   hkrefcountedpropertiesreflection.cpp:83
namespace f4m_1417b9db0 {
// src: PC_PDB_2019 0x1417b9db0
extern "C" void finishLoadedObjecthkRefCountedPropertiesEntry_f(void* p, bool finishing)
{
}
}   // namespace f4m_1417b9db0

// @f4 0x1417b9db0
// cleanupLoadedObjecthkRefCountedPropertiesEntry   hkrefcountedpropertiesreflection.cpp:89
namespace f4m_1417b9dc0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1417b9dc0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1417b9dc0();
};

hkRefPtr_1417b9dc0::~hkRefPtr_1417b9dc0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1417b9dc0

// @f4 0x1417b9e20
// finishLoadedObjecthkRefCountedProperties   hkrefcountedpropertiesreflection.cpp:135
namespace f4m_1417b9e30 {
void hkRefCountedProperties_ctor(void* param);

void finishLoadedObjecthkRefCountedProperties_f(void* param)
{
    if (param != nullptr)
    {
        hkRefCountedProperties_ctor(param);
    }
}
}   // namespace f4m_1417b9e30

// @f4 0x1417b9e40
// cleanupLoadedObjecthkRefCountedProperties   hkrefcountedpropertiesreflection.cpp:141
namespace f4m_1417b9e50 {
void hkRefCountedProperties_dtor();

void cleanupLoadedObjecthkRefCountedProperties_f(void)
{
    hkRefCountedProperties_dtor();
    return;
}
}   // namespace f4m_1417b9e50

// @f4 0x1417b9e50
// hkRefCountedProperties::Entry::Entry   hkrefcountedproperties.h:58
namespace f4m_1417b9e60 {
// src: PC_PDB_2019 0x1417b9e60  
struct hkRefCountedProperties_Entry_ctor
{
    hkRefCountedProperties_Entry_ctor();
};

hkRefCountedProperties_Entry_ctor::hkRefCountedProperties_Entry_ctor()
{
}
}   // namespace f4m_1417b9e60

// @f4 0x1417b9e60
// hkRefCountedProperties::Entry::operator new   hkrefcountedproperties.h:36
namespace f4m_1417b9e70 {
// src: PC_PDB_2019 0x1417b9e70  static void* hkRefCountedProperties::Entry::operator new(unsigned __int64, void* p)
void* hkRefCountedProperties_Entry_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1417b9e70

// @f4 0x1417b9e70
// hkRefCountedProperties::operator new   hkrefcountedproperties.h:24
namespace f4m_1417b9e80 {
// src: PC_PDB_2019 0x1417b9e80  static void* hkRefCountedProperties::operator new(unsigned __int64, void* p)
void* hkRefCountedProperties_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1417b9e80

// @f4 0x142ae1ba0
// `dynamic initializer for 'hkRefCountedPropertiesClass''   hkrefcountedpropertiesreflection.cpp:125
namespace f4m_142ae1bb0 {
extern unsigned char hkRefCountedProperties_Members[];
extern unsigned char hkRefCountedPropertiesEnums[];
extern unsigned char hkRefCountedPropertiesClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkRefCountedPropertiesClass()
{
    hkClass_ctor(hkRefCountedPropertiesClass_f, "hkRefCountedProperties", 0, 16, 0, 0, hkRefCountedPropertiesEnums, 1, hkRefCountedProperties_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142ae1bb0

// @f4 0x142ae1c10
// `dynamic initializer for 'hkRefCountedPropertiesEntryClass''   hkrefcountedpropertiesreflection.cpp:73
namespace f4m_142ae1c20 {
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

class hkClass
{
public:
    hkClass* hkClass_ctor(const char* name, const hkClass* parent, int size, const hkClass** interfaces,
                           int interfaceCount, const hkClassEnum* enums, int enumCount,
                           const hkClassMember* members, int memberCount, const void* defaults,
                           const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);
};

extern hkClass hkRefCountedPropertiesEntryClass_f;
extern const hkClassMember hkRefCountedProperties_EntryClass_Members[];

// Builds the reflection class for hkRefCountedPropertiesEntry: 16 bytes, three members, no parent.
void init_hkRefCountedPropertiesEntryClass()
{
    hkRefCountedPropertiesEntryClass_f.hkClass_ctor("hkRefCountedPropertiesEntry", 0, 16, 0, 0, 0, 0, hkRefCountedProperties_EntryClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae1c20
