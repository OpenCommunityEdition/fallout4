#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c62c80
// NiPSysEmitter::CopyMembers   nipsysemitter.cpp:187
namespace f4m_141c62c90 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x34];
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

struct Arg1
{
	char pad00[0x34];
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

void NiPSysModifier_CopyMembers();

void NiPSysEmitter_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysModifier_CopyMembers();
	apArg1->u34 = apThis->u34;
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = apThis->u40;
	apArg1->u44 = apThis->u44;
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	apArg1->u50 = apThis->u50;
	apArg1->u54 = apThis->u54;
	apArg1->u58 = apThis->u58;
	apArg1->u5c = apThis->u5c;
	apArg1->u64 = apThis->u64;
	apArg1->u68 = apThis->u68;
	unsigned int v0 = apThis->u60;
	apArg1->u60 = v0;
}
}   // namespace f4m_141c62c90

// @f4 0x141c62d00
// NiPSysEmitter::LoadBinary   nipsysemitter.cpp:208
namespace f4m_141c62d10 {
// NiPSysEmitter::LoadBinary (vtable slot 27): loads the base modifier data,
// the speed, declination, planar angle and color values, the radius and the
// life span values (radius variation from 10.3.0.2).

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiColorA
{
	float r, g, b, a;
};

struct NiPSysEmitter
{
	char pad00[0x34];
	float speed;                // +0x34
	float speedVar;             // +0x38
	float declination;          // +0x3C
	float declinationVar;       // +0x40
	float planarAngle;          // +0x44
	float planarAngleVar;       // +0x48
	NiColorA initialColor;      // +0x4C
	float initialRadius;        // +0x5C
	float radiusVar;            // +0x60
	float lifeSpan;             // +0x64
	float lifeSpanVar;          // +0x68
};

void NiPSysModifier_LoadBinary(NiPSysEmitter* self, NiStream* stream);
void NiColorA_LoadBinary(NiColorA* color, NiStream* stream);

void NiPSysEmitter_LoadBinary(NiPSysEmitter* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	StreamRead(stream, &self->speed, 4);
	StreamRead(stream, &self->speedVar, 4);
	StreamRead(stream, &self->declination, 4);
	StreamRead(stream, &self->declinationVar, 4);
	StreamRead(stream, &self->planarAngle, 4);
	StreamRead(stream, &self->planarAngleVar, 4);
	NiColorA_LoadBinary(&self->initialColor, stream);
	StreamRead(stream, &self->initialRadius, 4);
	if (stream->fileVersion >= 0x0A030002)
		StreamRead(stream, &self->radiusVar, 4);
	StreamRead(stream, &self->lifeSpan, 4);
	StreamRead(stream, &self->lifeSpanVar, 4);
}
}   // namespace f4m_141c62d10

// @f4 0x141c62e80
// NiPSysEmitter::LinkObject   nipsysemitter.cpp:228
namespace f4m_141c62e90 {
void NiPSysModifier_LinkObject();

void NiPSysEmitter_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}
}   // namespace f4m_141c62e90

// @f4 0x141c62e90
// NiPSysEmitter::RegisterStreamables   nipsysemitter.cpp:233
namespace f4m_141c62ea0 {
void NiPSysModifier_RegisterStreamables();

void NiPSysEmitter_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace f4m_141c62ea0

// @f4 0x141c62ea0
// NiPSysEmitter::SaveBinary   nipsysemitter.cpp:238
namespace f4m_141c62eb0 {
uint64_t NiPSysModifier_SaveBinary();
class DispatchInterface141c62eb0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c62eb0_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c62eb0_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c62eb0_8b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c62eb0_a9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c62eb0_c7 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t NiColorA_SaveBinary(uint64_t, uint64_t);
class DispatchInterface141c62eb0_f1 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c62eb0_10f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c62eb0_12d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c62eb0_14b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiPSysEmitter_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiPSysModifier_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c62eb0_31*>(value2)->Invoke(arg1 + 0x34, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c62eb0_4f*>(value6)->Invoke(arg1 + 0x38, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c62eb0_6d*>(value10)->Invoke(arg1 + 0x3c, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c62eb0_8b*>(value14)->Invoke(arg1 + 0x40, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141c62eb0_a9*>(value18)->Invoke(arg1 + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult6);
    const uint64_t value22 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface141c62eb0_c7*>(value22)->Invoke(arg1 + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value22 + 0x8) = (*reinterpret_cast<const uint64_t*>(value22 + 0x8) + callResult7);
    NiColorA_SaveBinary(arg1 + 0x4c, arg2);
    const uint64_t value27 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult9 = reinterpret_cast<DispatchInterface141c62eb0_f1*>(value27)->Invoke(arg1 + 0x5c, 4);
    *reinterpret_cast<uint64_t*>(value27 + 0x8) = (*reinterpret_cast<const uint64_t*>(value27 + 0x8) + callResult9);
    const uint64_t value31 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult10 = reinterpret_cast<DispatchInterface141c62eb0_10f*>(value31)->Invoke(arg1 + 0x60, 4);
    *reinterpret_cast<uint64_t*>(value31 + 0x8) = (*reinterpret_cast<const uint64_t*>(value31 + 0x8) + callResult10);
    const uint64_t value35 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult11 = reinterpret_cast<DispatchInterface141c62eb0_12d*>(value35)->Invoke(arg1 + 0x64, 4);
    *reinterpret_cast<uint64_t*>(value35 + 0x8) = (*reinterpret_cast<const uint64_t*>(value35 + 0x8) + callResult11);
    const uint64_t value39 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult12 = reinterpret_cast<DispatchInterface141c62eb0_14b*>(value39)->Invoke(arg1 + 0x68, 4);
    *reinterpret_cast<uint64_t*>(value39 + 0x8) = (*reinterpret_cast<const uint64_t*>(value39 + 0x8) + callResult12);
    return callResult12;
}
}   // namespace f4m_141c62eb0

// @f4 0x141c630d0
// NiPSysEmitter::Update   nipsysemitter.cpp:71
namespace f4m_141c630e0 {
class FUN_141c630e0_Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual uint16_t unknown148();
};

bool NiPSysEmitter_Update(void* source, void* target, FUN_141c630e0_Object* object)
{
    return object->unknown148() != 0;
}
}   // namespace f4m_141c630e0

// @f4 0x141c63530
// NiPSysEmitter::NiPSysEmitter   nipsysemitter.cpp:42
namespace f4m_141c63540 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad8[0x28];
    void* m0;
    int m30;
    float m34;
    float m38;
    float m3c;
    float m40;
    float m48;
    float m44;
    int m4c;
    int m50;
    int32_t m54;
    int m58;
    float m5c;
    float m60;
    float m64;
    float m68;
    int32_t m6c;
};

struct Object2
{
    unsigned int m0;
    int m4;
    unsigned int m8;
    int mc;
};

struct StackObj40
{
    char data[8];
};

extern "C" int8_t DAT_142e27348[];
extern "C" void* BSFixedString_ctor(void*, const char*);
extern "C" void BSFixedString_dtor(void* object);
extern "C" void* NiPSysModifier_ctor(void* __restrict self, void* name, uint32_t order);

void* NiPSysEmitter_ctor(Object* apArg1, const char* apArg2, uint32_t apArg3, float apArg4, float apArg5, float apArg6, float apArg7, float apArg8, float apArg9, Object2* apArg10, float apArg11, float apArg12, float apArg13, float apArg14)
{
    StackObj40 tmp;
    NiPSysModifier_ctor(apArg1, (BSFixedString_ctor(&tmp, apArg2)), apArg3);
    BSFixedString_dtor(&tmp);
    (&apArg1->m34)[0] = apArg4;
    apArg1->m30 = 1056964608;
    apArg1->m38 = apArg5;
    apArg1->m3c = apArg6;
    ((void**)apArg1)[0] = DAT_142e27348;
    apArg1->m40 = apArg7;
    apArg1->m48 = apArg8;
    apArg1->m44 = apArg9;
    apArg1->m4c = apArg10->m0;
    apArg1->m50 = apArg10->m4;
    apArg1->m54 = apArg10->m8;
    int value4;
    value4 = apArg10->mc;
    apArg1->m6c = 0x3f800000;
    apArg1->m5c = apArg11;
    apArg1->m60 = apArg14;
    apArg1->m58 = value4;
    apArg1->m64 = apArg12;
    apArg1->m68 = apArg13;
    return apArg1;
}
}   // namespace f4m_141c63540

// @f4 0x141c63640
// NiPSysEmitter::NiPSysEmitter   nipsysemitter.cpp:60
namespace f4m_141c63650 {
extern uint32_t NiColorA_WHITE;
extern uint32_t DAT_143848ca4;
extern uint32_t DAT_143848ca8;
extern uint32_t DAT_143848cac;

class ModifierBase_FUN_141c65180
{
public:
    ModifierBase_FUN_141c65180() throw();
    virtual ~ModifierBase_FUN_141c65180();
    char pad08[0x30 - 0x8];
};

#pragma pack(push, 4)
class EmitterMid_141c63650 : public ModifierBase_FUN_141c65180
{
public:
    EmitterMid_141c63650() throw() : a(0.5f), b(0.0f), c(0), d(0), e(0) {}
    virtual ~EmitterMid_141c63650();

    float a;        // 0x30
    float b;        // 0x34
    uint64_t c;     // 0x38
    uint64_t d;     // 0x40
    uint32_t e;     // 0x48
};

class NiPSysEmitter : public EmitterMid_141c63650
{
public:
    NiPSysEmitter() throw();
    virtual ~NiPSysEmitter();

    uint32_t f0;    // 0x4c
    uint32_t f1;    // 0x50
    uint32_t f2;    // 0x54
    uint32_t f3;    // 0x58
    float g0;       // 0x5c
    float g1;       // 0x60
    uint32_t h0;    // 0x64
    uint32_t h1;    // 0x68
    float i;        // 0x6c
};

#pragma pack(pop)

// src: RTTI (vtable ??_7NiPSysEmitter@@6B@)
NiPSysEmitter::NiPSysEmitter() throw() :
    f0(NiColorA_WHITE), f1(DAT_143848ca4), f2(DAT_143848ca8), f3(DAT_143848cac),
    g0(1.0f), g1(0.0f), h0(0), h1(0), i(1.0f)
{
}
}   // namespace f4m_141c63650

// @f4 0x141c636b0
// NiPSysEmitter::`scalar deleting destructor'
namespace f4m_141c636c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysEmitter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c636c0

// @f4 0x142af27f0
// `dynamic initializer for 'NiPSysEmitter::ms_RTTI''   nipsysemitter.cpp:20
namespace f4m_142af2800 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitter_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitter type by name.  src: STRING "NiPSysEmitter"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitter_ms_RTTI, "NiPSysEmitter", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af2800
