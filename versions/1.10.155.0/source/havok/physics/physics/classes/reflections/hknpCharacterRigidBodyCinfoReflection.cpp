#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x1419c81e0
// hknpCharacterRigidBodyCinfo::staticClass   hknpcharacterrigidbodycinforeflection.cpp:265
namespace f4m_1419c81f0 {
extern unsigned char hknpCharacterRigidBodyCinfoClass_f[];

void* hknpCharacterRigidBodyCinfo_staticClass()
{
    return hknpCharacterRigidBodyCinfoClass_f;
}
}   // namespace f4m_1419c81f0

// @f4 0x1419c81f0
// finishLoadedObjecthknpCharacterRigidBodyCinfo   hknpcharacterrigidbodycinforeflection.cpp:272
namespace f4m_1419c8200 {
extern uint8_t DAT_142dd1b40;

void finishLoadedObjecthknpCharacterRigidBodyCinfo_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dd1b40;
    }
}
}   // namespace f4m_1419c8200

// @f4 0x1419c8210
// cleanupLoadedObjecthknpCharacterRigidBodyCinfo   hknpcharacterrigidbodycinforeflection.cpp:278
namespace f4m_1419c8220 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpCharacterRigidBodyCinfo_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419c8220

// @f4 0x1419c8220
// getVtablehknpCharacterRigidBodyCinfo   hknpcharacterrigidbodycinforeflection.cpp:282
namespace f4m_1419c8230 {
extern unsigned char DAT_142dd1b40[];

void* getVtablehknpCharacterRigidBodyCinfo_f()
{
    return DAT_142dd1b40;
}
}   // namespace f4m_1419c8230

// @f4 0x1419c8230
// hkEnum<enum hknpWorld::AdditionMode,unsigned char>::hkEnum<enum hknpWorld::AdditionMode,unsigned char>   hkbasetypes.h:749
namespace f4m_1419c8240 {
// src: PC_PDB_2019 0x1419c8240  
struct hkEnum_ctor
{
    hkEnum_ctor();
};

hkEnum_ctor::hkEnum_ctor()
{
}
}   // namespace f4m_1419c8240

// @f4 0x1419c8240
// hknpCharacterRigidBodyCinfo::hknpCharacterRigidBodyCinfo   hknpcharacterrigidbodycinfo.h:31
namespace f4m_1419c8250 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd1b40[];

Object* hknpCharacterRigidBodyCinfo_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142dd1b40;
    return apArg1;
}
}   // namespace f4m_1419c8250

// @f4 0x1419c8250
// hknpCharacterRigidBodyCinfo::operator new   hknpcharacterrigidbodycinfo.h:24
namespace f4m_1419c8260 {
// src: PC_PDB_2019 0x1419c8260  static void* hknpCharacterRigidBodyCinfo::operator new(unsigned __int64, void* p)
void* hknpCharacterRigidBodyCinfo_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419c8260

// @f4 0x142ae5e60
// `dynamic initializer for 'hknpCharacterRigidBodyCinfoClass''   hknpcharacterrigidbodycinforeflection.cpp:262
namespace f4m_142ae5e70 {
extern unsigned char hknpCharacterRigidBodyCinfoClass_Members[];
extern unsigned char hknpCharacterRigidBodyCinfo_Default[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpCharacterRigidBodyCinfoClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hknpCharacterRigidBodyCinfoClass()
{
    hkClass_ctor(hknpCharacterRigidBodyCinfoClass_f, "hknpCharacterRigidBodyCinfo", hkReferencedObjectClass_f, 160, 0, 0, 0, 0, hknpCharacterRigidBodyCinfoClass_Members, 18, hknpCharacterRigidBodyCinfo_Default, 0, 0, 2);
}
}   // namespace f4m_142ae5e70

// @f4 0x142ae5ed0
// `dynamic initializer for 'hknpCharacterRigidBodyCinfoTypeInfo''   hknpcharacterrigidbodycinforeflection.cpp:304
namespace f4m_142ae5ee0 {
extern const char* hknpCharacterRigidBodyCinfoTypeInfo_f;
extern const char* DAT_145b09b18;
extern void* DAT_145b09b20;
extern void* DAT_145b09b28;
extern void* DAT_145b09b30;
extern unsigned __int64 DAT_145b09b38;
void* getVtablehknpCharacterRigidBodyCinfo_f();
void finishLoadedObjecthknpCharacterRigidBodyCinfo_f(void* apObject);
void cleanupLoadedObjecthknpCharacterRigidBodyCinfo_f(void* apObject);

void init_hknpCharacterRigidBodyCinfoTypeInfo()
{
	void* pType = getVtablehknpCharacterRigidBodyCinfo_f();
	hknpCharacterRigidBodyCinfoTypeInfo_f = "hknpCharacterRigidBodyCinfo";
	DAT_145b09b18 = "!hknpCharacterRigidBodyCinfo";
	DAT_145b09b20 = finishLoadedObjecthknpCharacterRigidBodyCinfo_f;
	DAT_145b09b28 = cleanupLoadedObjecthknpCharacterRigidBodyCinfo_f;
	DAT_145b09b30 = pType;
	DAT_145b09b38 = 0xa0;
}
}   // namespace f4m_142ae5ee0
