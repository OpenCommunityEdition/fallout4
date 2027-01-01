#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141af5570
// BSXAudio2AudioListener::BSXAudio2AudioListener   bsxaudio2audiolistener.cpp:18
namespace f4m_141af5580 {
extern "C" void BSAudioListener_ctor(void* self);
extern "C" void* DAT_142e09d60;

struct BSXAudio2AudioListener_141af5580 {
    void* vtable;
    uint64_t unk08[8];
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    uint32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
};

extern "C" BSXAudio2AudioListener_141af5580* BSXAudio2AudioListener_ctor(BSXAudio2AudioListener_141af5580* self)
{
    BSAudioListener_ctor(self);
    self->vtable = &DAT_142e09d60;
    self->unk48 = 0x3F800000ULL;
    self->unk78 = 0;
    self->unk60 = 0;
    self->unk68 = 0;
    self->unk50 = 0;
    self->unk58 = 0x3F800000ULL;
    return self;
}
}   // namespace f4m_141af5580

// @f4 0x141af56d0
// BSXAudio2AudioListener::SetOrientation   bsxaudio2audiolistener.cpp:69
namespace f4m_141af56e0 {
struct Arg1;
struct Object;
struct Arg2;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	char pad2c[0x1c];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



void BSXAudio2AudioListener_SetOrientation(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apThis->u14 = apArg1->u0;
	apThis->u18 = apArg1->u4;
	apThis->u1c = apArg1->u8;
	apThis->u20 = apArg2->u0;
	apThis->u24 = apArg2->u4;
	apThis->u28 = apArg2->u8;
	apThis->u48 = apArg1->u0;
	apThis->u4c = apArg1->u8;
	apThis->u50 = apArg1->u4;
	apThis->u54 = apArg2->u0;
	apThis->u58 = apArg2->u8;
	unsigned int v0 = apArg2->u4;
	apThis->u5c = v0;
}
}   // namespace f4m_141af56e0

// @f4 0x141af5720
// D3DXVECTOR3::D3DXVECTOR3   d3dx9math.inl:303
namespace f4m_141af5730 {
// src: reasoned; three floats
struct Point_141af5730 {
    float x;
    float y;
    float z;
};

// src: reasoned; sets the three coordinates and returns the point. Name unknown.
Point_141af5730* D3DXVECTOR3_ctor(Point_141af5730* point, float x, float y, float z)
{
    point->x = x;
    point->y = y;
    point->z = z;
    return point;
}
}   // namespace f4m_141af5730

// @f4 0x141af5740
// D3DXVECTOR3::operator-=   d3dx9math.inl:336
namespace f4m_141af5750 {
struct Vector3 { float x,y,z; Vector3& D3DXVECTOR3_op_subtract(const Vector3& other); };
Vector3& Vector3::D3DXVECTOR3_op_subtract(const Vector3& other) { x -= other.x; y -= other.y; z -= other.z; return *this; }
}   // namespace f4m_141af5750

// @f4 0x141af5770
// D3DXVECTOR3::operator/=   d3dx9math.inl:354
namespace f4m_141af5780 {
struct Point3 { float x,y,z; Point3& D3DXVECTOR3_op_divide(float divisor); };
// Scales each component by the reciprocal divisor.
Point3& Point3::D3DXVECTOR3_op_divide(float divisor) { float reciprocal=1.0f/divisor; x*=reciprocal; y*=reciprocal; z*=reciprocal; return *this; }
}   // namespace f4m_141af5780

// @f4 0x141af57b0
// BSXAudio2AudioListener::`scalar deleting destructor'
namespace f4m_141af57c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSAudioListener@@)
class BSAudioListener {
public:
    virtual ~BSAudioListener() {}
};

// src: RTTI (.?AVBSXAudio2AudioListener@@)
class BSXAudio2AudioListener : public BSAudioListener {
public:
    virtual ~BSXAudio2AudioListener() {}
};

// src: RTTI (slot 0 of BSXAudio2AudioListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSXAudio2AudioListener* object, unsigned int flags)
{
    object->BSXAudio2AudioListener::~BSXAudio2AudioListener();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af57c0
