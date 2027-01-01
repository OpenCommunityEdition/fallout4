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

// @f4 0x141cfd160
// BSMultiBoundCapsule::LoadBinary   bsmultiboundcapsule.cpp:71
namespace f4m_141cfd170 {
extern "C" void BSMultiBoundShape_LoadBinary(void* self);
extern "C" void NiPoint3_LoadBinary(void* self, void* src);

struct Cls_141cfd170 {
    uint8_t unk00[0x18];
    uint8_t unk18[0xc];
    uint8_t unk24[0xc];
    uint8_t unk30[0x8];
};

struct Cls_141cfd170_arg {
    uint8_t unk00[0x398];
    void* ptr398;
};

extern "C" void BSMultiBoundCapsule_LoadBinary(Cls_141cfd170* self, Cls_141cfd170_arg* arg)
{
    BSMultiBoundShape_LoadBinary(self);
    NiPoint3_LoadBinary(self->unk18, arg);
    NiPoint3_LoadBinary(self->unk24, arg);
    void* p = arg->ptr398;
    void** vtbl = *reinterpret_cast<void***>(p);
    uint64_t r = reinterpret_cast<uint64_t (__fastcall*)(void*, void*, uint32_t)>(vtbl[5])(p, self->unk30, 4);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(p) + 8) += r;
}
}   // namespace f4m_141cfd170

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

// @f4 0x141cfd1f0
// BSMultiBoundCapsule::SaveBinary   bsmultiboundcapsule.cpp:110
namespace f4m_141cfd200 {
uint64_t BSMultiBoundShape_SaveBinary();
uint64_t NiPoint3_SaveBinary(uint64_t, uint64_t);
class DispatchInterface141cfd200_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSMultiBoundCapsule_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    BSMultiBoundShape_SaveBinary();
    NiPoint3_SaveBinary(arg1 + 0x18, arg2);
    NiPoint3_SaveBinary(arg1 + 0x24, arg2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141cfd200_44*>(value4)->Invoke(arg1 + 0x30, 4);
    *reinterpret_cast<uint64_t*>(value4 + 0x8) = (*reinterpret_cast<const uint64_t*>(value4 + 0x8) + callResult4);
    return callResult4;
}
}   // namespace f4m_141cfd200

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
