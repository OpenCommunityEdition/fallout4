#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x142418900
// Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer::~Accelerometer   as3_obj_sensors_accelerometer.cpp:77
namespace f4m_142418910 {
struct Object;
struct Type1_40;
struct Type2_2d0;

struct Object
{
	char* p0;
	char pad08[0x38];
	Type1_40* p40;
	char pad48[0x10];
	unsigned int u58;
};

struct Type1_40
{
	char pad00[0x9];
	unsigned char u9;
	char pad0a[0x2c6];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern char DAT_142f19d70[];
void AS3_MovieRoot_RemoveFromAccelerometers(unsigned int, Object*);
void GFx_MovieImpl_UnregisterAccelerometer(unsigned __int64, unsigned int);
void fl_events_EventDispatcher_dtor(Object*);

void fl_sensors_Accelerometer_dtor_2(Object* apThis)
{
	Type1_40* v0 = apThis->p40;
	apThis->p0 = DAT_142f19d70;
	if (!v0->u9)
	{
	if (!v0->p2d0)
	{
	AS3_MovieRoot_RemoveFromAccelerometers(0, apThis);
	}
	unsigned __int64 v1 = v0->p2d0->u10;
	if (v1)
	{
	unsigned int v2 = apThis->u58;
	GFx_MovieImpl_UnregisterAccelerometer(v1, apThis->u58);
	}
	}
	fl_events_EventDispatcher_dtor(apThis);
}
}   // namespace f4m_142418910

// @f4 0x142418a50
// Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer::`scalar deleting destructor'
namespace f4m_142418a60 {
struct Object;
struct Type1_40;
struct Type2_2d0;
class Type_146577eb0;

struct Object
{
	char* p0;
	char pad08[0x38];
	Type1_40* p40;
	char pad48[0x10];
	unsigned int u58;
};

struct Type1_40
{
	char pad00[0x9];
	unsigned char u9;
	char pad0a[0x2c6];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char DAT_142f19d70[];
extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
void AS3_MovieRoot_RemoveFromAccelerometers(unsigned int, Object*);
void GFx_MovieImpl_UnregisterAccelerometer(unsigned __int64, unsigned int);
void fl_events_EventDispatcher_dtor(Object*);

Object* fl_sensors_Accelerometer_scalar_deleting_destructor_3(Object* apThis, unsigned int auiArg1)
{
	Type1_40* v0 = apThis->p40;
	apThis->p0 = DAT_142f19d70;
	if (!v0->u9)
	{
	if (!v0->p2d0)
	{
	AS3_MovieRoot_RemoveFromAccelerometers(0, apThis);
	}
	unsigned __int64 v1 = v0->p2d0->u10;
	if (v1)
	{
	GFx_MovieImpl_UnregisterAccelerometer(v1, apThis->u58);
	}
	}
	fl_events_EventDispatcher_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_142418a60

// @f4 0x142418c20
// Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer::addEventListener   as3_obj_sensors_accelerometer.cpp:92
namespace f4m_142418c30 {
struct DisplayObject;
struct DisplayObjectList;
struct ObjectClass;
struct ObjectInitData;

struct ClassReference
{
    ObjectClass* value;
};

struct MovieClasses
{
    unsigned char stateBeforeTrackedClass[0x1e0];
    ObjectClass* trackedClass;
};

struct MovieContext
{
    unsigned char stateBeforeClasses[0x10];
    MovieClasses* classes;
    unsigned char stateBeforeTracker[0x2b8];
    DisplayObjectList* trackedObjects;
};

struct DisplayObject
{
    unsigned char stateBeforeMovie[0x40];
    MovieContext* movie;

    void fl_sensors_Accelerometer_addEventListener(void* parent, const ClassReference& objectClass, ObjectInitData* init,
                       bool initialize, uint32_t flags, bool update);
};

void fl_events_EventDispatcher_addEventListener(DisplayObject* object, void* parent, const ClassReference& objectClass,
                   ObjectInitData* init, bool initialize, uint32_t flags, bool update);
void AS3_MovieRoot_AddToAccelerometers(DisplayObjectList* list, DisplayObject* object);

void DisplayObject::fl_sensors_Accelerometer_addEventListener(void* parent, const ClassReference& objectClass,
                                 ObjectInitData* init, bool initialize, uint32_t flags, bool update)
{
    fl_events_EventDispatcher_addEventListener(this, parent, objectClass, init, initialize, flags, update);
    if (movie->classes->trackedClass == objectClass.value)
        AS3_MovieRoot_AddToAccelerometers(movie->trackedObjects, this);
}
}   // namespace f4m_142418c30

// @f4 0x142418c80
// Scaleform::GFx::AS3::Classes::fl_sensors::Accelerometer::isSupportedGet   as3_obj_sensors_accelerometer.cpp:147
namespace f4m_142418c90 {
uint64_t GFx_MovieImpl_IsAccelerometerSupported(uint64_t);

uint64_t fl_sensors_Accelerometer_isSupportedGet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x80);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x2d0);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x10);
    const uint64_t callResult1 = GFx_MovieImpl_IsAccelerometerSupported(value4);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_142418c90

// @f4 0x142418cb0
// Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer::mutedGet   as3_obj_sensors_accelerometer.cpp:53
namespace f4m_142418cc0 {
struct Object;
struct Type1_40;
struct Type2_2d0;
struct Arg1;

struct Object
{
	char pad00[0x40];
	Type1_40* p40;
};

struct Type1_40
{
	char pad00[0x2d0];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg1
{
	unsigned char u0;
};

unsigned char GFx_MovieImpl_IsAccelerometerMuted(unsigned __int64);

void fl_sensors_Accelerometer_mutedGet(Object* apThis, Arg1* apArg1)
{
	Type1_40* v0 = apThis->p40;
	unsigned char r0 = GFx_MovieImpl_IsAccelerometerMuted(apThis->p40->p2d0->u10);
	unsigned __int64 v1 = r0;
	apArg1->u0 = (unsigned char)v1;
}
}   // namespace f4m_142418cc0

// @f4 0x142418ce0
// Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer::setRequestedUpdateInterval   as3_obj_sensors_accelerometer.cpp:60
namespace f4m_142418cf0 {
// The Scaleform value the conversion reads.  src: reasoned name (RTTI family)
struct LookupValue {
    int32_t type;      // +0x00
    uint32_t pad04;    // +0x04
    uint64_t payload;  // +0x08
    double number;     // +0x10
};

// Converts the value and reports the result.  src: traced callee
extern "C" bool* AS3_Value_Convert2Int32(LookupValue* value, bool* converted, int32_t* number);

// Releases the value's payload.  src: traced callee
extern "C" void AS3_Value_ReleaseWeakRef(LookupValue* value);
extern "C" void AS3_Value_ReleaseInternal(LookupValue* value);

// Forwards the converted number to the value sink.  src: traced callee
extern "C" void GFx_MovieImpl_SetAccelerometerInterval(void* sink, int32_t id, int32_t number);

// The object that owns the value sink.  src: reasoned name
struct ValueOwner {
    char pad00[0x40];
    void* field40;   // +0x40
    char pad48[0x10];
    int32_t field58; // +0x58
};

// Converts a double to the owner's number slot and forwards it.  src: reasoned name
void fl_sensors_Accelerometer_setRequestedUpdateInterval(ValueOwner* self, double unused, double number)
{
    LookupValue value;
    value.number = number;
    value.type = 4;
    value.payload = 0;

    bool converted;
    int32_t result;
    bool ok = *AS3_Value_Convert2Int32(&value, &converted, &result);

    if ((value.type & 0x1f) > 9) {
        // Bit 9 of the tag selects which release path the payload needs.
        uint8_t flags = (uint8_t)((uint32_t)value.type >> 9);
        if (flags & 1)
            AS3_Value_ReleaseWeakRef(&value);
        else
            AS3_Value_ReleaseInternal(&value);
    }

    if (ok) {
        void* manager = *reinterpret_cast<void**>(static_cast<char*>(self->field40) + 0x2d0);
        void* sink = *reinterpret_cast<void**>(static_cast<char*>(manager) + 0x10);
        GFx_MovieImpl_SetAccelerometerInterval(sink, self->field58, result);
    }
}
}   // namespace f4m_142418cf0

// @f4 0x142b37ce0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b37cf0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b37cf0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b37cf0
