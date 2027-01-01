#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cfd050
// BSMultiBoundCapsule::CreateClone   bsmultiboundcapsule.cpp:42
namespace f4m_141cfd060 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-in for the shape base class; its constructor is BSMultiBoundShape_ctor.
class BSMultiBoundShape_FUN_141cc2c50
{
public:
    BSMultiBoundShape_FUN_141cc2c50() throw();
    virtual ~BSMultiBoundShape_FUN_141cc2c50();

    char pad08[0x18 - 0x8];
};

void BSMultiBoundShape_CopyMembers(void* source, void* clone, void* arg) throw();   // copies the base part

struct NiPoint3_141cfd060
{
    float x, y, z;
    NiPoint3_141cfd060& operator=(const NiPoint3_141cfd060& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

// src: RTTI (class name)
class BSMultiBoundCapsule : public BSMultiBoundShape_FUN_141cc2c50
{
public:
    BSMultiBoundCapsule() throw() {}
    virtual ~BSMultiBoundCapsule();
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual BSMultiBoundCapsule* Clone(void* arg);      // slot 26

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    NiPoint3_141cfd060 pointA;   // 0x18
    NiPoint3_141cfd060 pointB;   // 0x24
    float radius;                // 0x30
};

BSMultiBoundCapsule* BSMultiBoundCapsule::Clone(void* arg)
{
    BSMultiBoundCapsule* clone = new BSMultiBoundCapsule();
    BSMultiBoundShape_CopyMembers(this, clone, arg);
    clone->pointA = pointA;
    clone->pointB = pointB;
    clone->radius = radius;
    return clone;
}
}   // namespace f4m_141cfd060

// @f4 0x141cfd1d0
// BSMultiBoundCapsule::RegisterStreamables   bsmultiboundcapsule.cpp:96
namespace f4m_141cfd1e0 {
unsigned char BSMultiBoundShape_RegisterStreamables();

bool BSMultiBoundCapsule_RegisterStreamables()
{
    unsigned char result = BSMultiBoundShape_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141cfd1e0

// @f4 0x141cfd2e0
// BSMultiBoundCapsule::CreateObject   bsmultiboundcapsule.cpp:143
namespace f4m_141cfd2f0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e34368[];
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundShape_ctor(Result1*);

Result1* BSMultiBoundCapsule_CreateObject()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	BSMultiBoundShape_ctor(r1);
	r1->pVtable = DAT_142e34368;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cfd2f0

// @f4 0x141cfd3f0
// CreateNS_BSMultiBoundCapsule::Create   bsmultiboundcapsule.cpp:146
namespace f4m_141cfd400 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e34368[];
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundShape_ctor(Result1*);

Result1* CreateNS_BSMultiBoundCapsule_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	BSMultiBoundShape_ctor(r1);
	r1->pVtable = DAT_142e34368;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cfd400

// @f4 0x142af5950
// `dynamic initializer for 'BSMultiBoundCapsule::ms_RTTI''   bsmultiboundcapsule.cpp:25
namespace f4m_142af5960 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundCapsule_ms_RTTI;
extern TypeInfo BSMultiBoundShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundCapsule type by name.  src: STRING "BSMultiBoundCapsule"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundCapsule_ms_RTTI, "BSMultiBoundCapsule", &BSMultiBoundShape_ms_RTTI);
}
}   // namespace f4m_142af5960
