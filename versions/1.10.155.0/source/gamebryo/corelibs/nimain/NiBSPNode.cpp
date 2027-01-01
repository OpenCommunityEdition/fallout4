#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"
#include <xmmintrin.h>

// @f4 0x141bd05a0
// NiBSPNode::CreateClone   nibspnode.cpp:83
namespace f4m_141bd05b0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern const void* DAT_142e19b08[];

void MemoryManager_UpdateInitState(void* manager, unsigned* state);
void* MemoryManager_Allocate(void* manager, uint64_t size, unsigned alignment, bool inPlace);
void NiNode_ctor(void* node, int value);
void NiPlane_ctor(void* plane);
void NiTArray_SetSize(void* array, unsigned size);
void NiNode_CopyMembers(void* source, void* node, void* cloning);

struct NiPlane_141bd05b0 {
    float x;
    float y;
    float z;
    float w;

    NiPlane_141bd05b0& operator=(const NiPlane_141bd05b0& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
        return *this;
    }
};

struct NiBSPNode_141bd05b0 {
    const void* vtbl;                     // +0x000
    unsigned char niNodeFields[0x118];    // +0x008
    unsigned char children[0x16];         // +0x120
    uint16_t growBy;                      // +0x136
    unsigned char reserved[8];            // +0x138
    NiPlane_141bd05b0 modelPlane;         // +0x140
    NiPlane_141bd05b0 worldPlane;         // +0x150
};

struct SavedContext {
    uint32_t value;

    void restore() const { etMemContextS = value; }
};

// NiBSPNode::CreateClone  // src: PC_PDB_2019 0x141bd05b0
NiBSPNode_141bd05b0* NiBSPNode_CreateClone(NiBSPNode_141bd05b0* source, void* cloning)
{
    const bool initNeeded = DAT_1438cce00 != 2;
    const SavedContext saved = { etMemContextS };
    etMemContextS = 59;

    if (initNeeded)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* allocated = MemoryManager_Allocate(&DAT_1438cc980, 0x160, 0x10, true);
    NiBSPNode_141bd05b0* clone = (NiBSPNode_141bd05b0*)allocated;
    if (allocated) {
        NiNode_ctor(clone, 0);
        clone->vtbl = DAT_142e19b08;
        NiPlane_ctor(&clone->modelPlane);
        NiPlane_ctor(&clone->worldPlane);
        NiTArray_SetSize(&clone->children, 2);
        clone->growBy = 0;
    } else {
        clone = 0;
    }

    NiNode_CopyMembers(source, clone, cloning);
    clone->modelPlane = source->modelPlane;

    saved.restore();
    return clone;
}
}   // namespace f4m_141bd05b0

// @f4 0x141bd06e0
// NiBSPNode::CopyMembers   nibspnode.cpp:87
namespace f4m_141bd06f0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};

struct Arg1
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};

void NiNode_CopyMembers();

void NiBSPNode_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiNode_CopyMembers();
	apArg1->u140 = apThis->u140;
	apArg1->u144 = apThis->u144;
	apArg1->u148 = apThis->u148;
	unsigned int v0 = apThis->u14c;
	apArg1->u14c = v0;
}
}   // namespace f4m_141bd06f0

// @f4 0x141bd0740
// NiBSPNode::LoadBinary   nibspnode.cpp:100
namespace f4m_141bd0750 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x140.  src: reasoned name
struct Owner {
    char unknown000[0x140];
    Member member;

    void NiBSPNode_LoadBinary(Arg* arg);
};

void NiNode_LoadBinary(Owner* owner, Arg* arg);
void NiPlane_LoadBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::NiBSPNode_LoadBinary(Arg* arg)
{
    NiNode_LoadBinary(this, arg);
    NiPlane_LoadBinary(&member, arg);
}
}   // namespace f4m_141bd0750

// @f4 0x141bd0780
// NiBSPNode::LinkObject   nibspnode.cpp:106
namespace f4m_141bd0790 {
void NiNode_LinkObject();

void NiBSPNode_LinkObject(void)
{
    NiNode_LinkObject();
    return;
}
}   // namespace f4m_141bd0790

// @f4 0x141bd0790
// NiBSPNode::RegisterStreamables   nibspnode.cpp:111
namespace f4m_141bd07a0 {
void NiNode_RegisterStreamables();

void NiBSPNode_RegisterStreamables(void)
{
    NiNode_RegisterStreamables();
    return;
}
}   // namespace f4m_141bd07a0

// @f4 0x141bd07a0
// NiBSPNode::SaveBinary   nibspnode.cpp:116
namespace f4m_141bd07b0 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x140.  src: reasoned name
struct Owner {
    char unknown000[0x140];
    Member member;

    void NiBSPNode_SaveBinary(Arg* arg);
};

void NiNode_SaveBinary(Owner* owner, Arg* arg);
void NiPlane_SaveBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::NiBSPNode_SaveBinary(Arg* arg)
{
    NiNode_SaveBinary(this, arg);
    NiPlane_SaveBinary(&member, arg);
}
}   // namespace f4m_141bd07b0

// @f4 0x141bd0a70
// NiBSPNode::UpdateWorldData   nibspnode.cpp:46
namespace f4m_141bd0a80 {
void NiAVObject_UpdateWorldData(void*);
void NiBSPNode_UpdateWorldPlane(void*);

void NiBSPNode_UpdateWorldData(void* apArg1)
{
    NiAVObject_UpdateWorldData(apArg1);
    NiBSPNode_UpdateWorldPlane(apArg1);
}
}   // namespace f4m_141bd0a80

// @f4 0x141bd0aa0
// NiBSPNode::UpdateWorldPlane   nibspnode.cpp:26
namespace f4m_141bd0ab0 {
// Reference: FNV nibspnode.cpp; target uses scalar float precision.
struct Vector {float x,y,z;Vector(){}Vector& operator=(const Vector& v){x=v.x;y=v.y;z=v.z;return *this;}Vector(float a,float b,float c):x(a),y(b),z(c){}float Dot(const Vector& b)const{return x*b.x+y*b.y+z*b.z;}};
struct PlaneValue {Vector normal;float constant;PlaneValue(){}PlaneValue(const Vector& n,float c):normal(n),constant(c){}};
struct Matrix {Vector a;float padA;Vector b;float padB;Vector c;float padC;Vector operator*(const Vector& v)const{return Vector(a.x*v.x+b.x*v.y+c.x*v.z,a.y*v.x+b.y*v.y+c.y*v.z,a.z*v.x+b.z*v.y+c.z*v.z);}};
struct Plane {
unsigned int field0;
unsigned int field4;
unsigned int field8;
unsigned int fieldc;
unsigned int field10;
unsigned int field14;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
unsigned int field30;
unsigned int field34;
unsigned int field38;
unsigned int field3c;
unsigned int field40;
unsigned int field44;
unsigned int field48;
unsigned int field4c;
unsigned int field50;
unsigned int field54;
unsigned int field58;
unsigned int field5c;
unsigned int field60;
unsigned int field64;
unsigned int field68;
unsigned int field6c;
Matrix rotation;Vector translation;float scale;
unsigned int fieldb0;
unsigned int fieldb4;
unsigned int fieldb8;
unsigned int fieldbc;
unsigned int fieldc0;
unsigned int fieldc4;
unsigned int fieldc8;
unsigned int fieldcc;
unsigned int fieldd0;
unsigned int fieldd4;
unsigned int fieldd8;
unsigned int fielddc;
unsigned int fielde0;
unsigned int fielde4;
unsigned int fielde8;
unsigned int fieldec;
unsigned int fieldf0;
unsigned int fieldf4;
unsigned int fieldf8;
unsigned int fieldfc;
unsigned int field100;
unsigned int field104;
unsigned int field108;
unsigned int field10c;
unsigned int field110;
unsigned int field114;
unsigned int field118;
unsigned int field11c;
unsigned int field120;
unsigned int field124;
unsigned int field128;
unsigned int field12c;
unsigned int field130;
unsigned int field134;
unsigned int field138;
unsigned int field13c;
PlaneValue model,world;
 void NiBSPNode_UpdateWorldPlane();
};
void Plane::NiBSPNode_UpdateWorldPlane(){Vector normal=rotation*model.normal;float constant=translation.Dot(normal);world=PlaneValue(normal,constant+scale*model.constant);}
}   // namespace f4m_141bd0ab0

// @f4 0x141bd0bb0
// NiBSPNode::NiBSPNode   nibspnode.inl:18
namespace f4m_141bd0bc0 {
extern "C" void* DAT_142e19b08;
extern "C" void NiNode_ctor(void* self, uint32_t flags);
extern "C" void NiPlane_ctor(void* self);
extern "C" void NiTArray_SetSize(void* self, uint32_t value);

struct NiBSPNode_141bd0bc0 {
    void* vtable;
    uint8_t unk08[0x118];
    uint8_t unk120[0x16];
    uint16_t unk136;
    uint8_t unk138[0x08];
    uint8_t unk140[0x10];
    uint8_t unk150[0x08];
};

extern "C" NiBSPNode_141bd0bc0* NiBSPNode_ctor(NiBSPNode_141bd0bc0* self)
{
    NiNode_ctor(self, 0);
    self->vtable = &DAT_142e19b08;
    NiPlane_ctor(&self->unk140);
    NiPlane_ctor(&self->unk150);
    NiTArray_SetSize(&self->unk120, 2);
    self->unk136 = 0;
    return self;
}
}   // namespace f4m_141bd0bc0

// @f4 0x141bd0c90
// NiBSPNode::`scalar deleting destructor'
namespace f4m_141bd0ca0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiNode_dtor(void*, int);

void* NiBSPNode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bd0ca0

// @f4 0x141bd0cf0
// NiBSPNode::GetRTTI   nibspnode.h:33
namespace f4m_141bd0d00 {
struct NiRTTI;
extern const NiRTTI NiBSPNode_ms_RTTI;

class NiBSPNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSPNode::GetRTTI() const
{
    return &NiBSPNode_ms_RTTI;
}
}   // namespace f4m_141bd0d00

// @f4 0x141bd0d00
// NiPlane::SetNormal   niplane.inl:42
namespace f4m_141bd0d10 {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4And8To8_141bd0d10(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}
}   // namespace f4m_141bd0d10

// @f4 0x142aefe60
// `dynamic initializer for 'NiBSPNode::ms_RTTI''   nibspnode.cpp:22
namespace f4m_142aefe70 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSPNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSPNode type by name.  src: STRING "NiBSPNode"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBSPNode_ms_RTTI, "NiBSPNode", &NiNode_ms_RTTI);
}
}   // namespace f4m_142aefe70
