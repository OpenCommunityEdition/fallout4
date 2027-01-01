#include "f4_common.h"
#include <math.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x14255ab10
// Movement::MaxSpeeds::Write   movementdefines.cpp:63
namespace f4m_14255ab20 {
class FloatSink_14255ab20 {
public:
    virtual void unk00();
    virtual void unk08(float value);
};

void Movement_MaxSpeeds_Write(const float* values, FloatSink_14255ab20* sink)
{
    for (uint64_t outer = 7; outer != 0; --outer) {
        for (uint64_t inner = 4; inner != 0; --inner) {
            sink->unk08(*values);
            values += 1;
        }
    }
}
}   // namespace f4m_14255ab20

// @f4 0x14255ab80
// Movement::MaxSpeeds::Read   movementdefines.cpp:77
namespace f4m_14255ab90 {
class Source_14255ab90;

class Source_14255ab90
{
public:
    virtual void unk00();
    virtual void unk08(void* dest);
};

void Movement_MaxSpeeds_Read(void* dest, Source_14255ab90* source)
{
    uint32_t* out = (uint32_t*)dest;
    for (int i = 0; i < 7; ++i)
    {
        for (int j = 0; j < 4; ++j)
            source->unk08(&out[j]);
        out += 4;
    }
}
}   // namespace f4m_14255ab90

// @f4 0x14255abf0
// Movement::TypeData::Write   movementdefines.cpp:152
namespace f4m_14255ac00 {
struct Cls_14255ac00 {
    uint8_t unk00[8];
    float unk08[28];
    float unk78;
    float unk7c;
};

struct Vtbl_14255ac00 {
    void (*unk00)(void* self, void* arg);
    void (*unk08)(void* self, float value);
};

extern "C" void Movement_TypeData_Write(Cls_14255ac00* self, Vtbl_14255ac00** obj)
{
    Vtbl_14255ac00* v = *obj;
    v->unk00(obj, self);
    float* p = self->unk08;
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            Vtbl_14255ac00* v2 = *obj;
            v2->unk08(obj, *p);
            ++p;
        }
    }
    Vtbl_14255ac00* v3 = *obj;
    v3->unk08(obj, self->unk78);
    Vtbl_14255ac00* v4 = *obj;
    v4->unk08(obj, self->unk7c);
}
}   // namespace f4m_14255ac00

// @f4 0x14255aca0
// Movement::TypeData::Read   movementdefines.cpp:163
namespace f4m_14255acb0 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef void (*StoredCallback3)(uint64_t, uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);

void Movement_TypeData_Read(int64_t argument1,int64_t *argument2)



{

  int64_t value1;

  int64_t value2;

  int64_t value3;

  

  (*reinterpret_cast<const StoredCallback1*>(*argument2))((uint64_t)(argument2), (uint64_t)(argument1));

  value1 = argument1 + 8;

  value2 = 7;

  do {

    value3 = 4;

    do {

      (*reinterpret_cast<const StoredCallback2*>((*argument2 + 8)))((uint64_t)(argument2), (uint64_t)(value1));

      value1 = value1 + 4;

      value3 = value3 + -1;

    } while (value3 != 0);

    value2 = value2 + -1;

  } while (value2 != 0);

  (*reinterpret_cast<const StoredCallback3*>((*argument2 + 8)))((uint64_t)(argument2), (uint64_t)(argument1 + 0x78));

                    

                    

  (*reinterpret_cast<const StoredCallback4*>((*argument2 + 8)))((uint64_t)(argument2), (uint64_t)(argument1 + 0x7c));

  return;

}
}   // namespace f4m_14255acb0

// @f4 0x14255ad50
// `anonymous namespace'::IdleThresholds::Write   movementdefines.cpp:131
namespace f4m_14255ad60 {
struct FUN_14255ad60_Struct {
    float unk00;
    float unk04;
    float unk08;
};

struct FUN_14255ad60_VTable {
    void* unk00;
    void (*unk08)(void* self, float value);
};

struct FUN_14255ad60_Target {
    FUN_14255ad60_VTable* vtable;
};

extern "C" void IdleThresholds_Write(FUN_14255ad60_Struct* self, FUN_14255ad60_Target* target)
{
    FUN_14255ad60_VTable* vtable = target->vtable;
    vtable->unk08(target, self->unk00);
    vtable = target->vtable;
    vtable->unk08(target, self->unk04);
    vtable = target->vtable;
    vtable->unk08(target, self->unk08);
}
}   // namespace f4m_14255ad60

// @f4 0x14255ada0
// `anonymous namespace'::IdleThresholds::Read   movementdefines.cpp:141
namespace f4m_14255adb0 {
struct Stream_14255adb0 {
    virtual void Unused0();
    virtual void Transfer(void* value);
};

// Passes the record's three 32-bit values through the stream's second virtual function, one after the other.
void IdleThresholds_Read(uint32_t* values, Stream_14255adb0* stream)
{
    stream->Transfer(values);
    stream->Transfer(values + 1);
    stream->Transfer(values + 2);
}
}   // namespace f4m_14255adb0

// @f4 0x14255adf0
// BSPathingStreamRead::Read<Movement::MaxSpeeds>   bspathingstream.h:122
namespace f4m_14255ae00 {
// Virtual-slot interface used by the walk below. The call site reads the
// vfptr at +0 and dispatches through slot 1 (offset +8) with the element
// pointer in the second argument.
class ElementVisitor {
public:
    virtual void v00();
    virtual void v01(int* element);
};

// Walks seven groups of four consecutive 32-bit elements and offers each
// element to the visitor. Always reports success.
bool BSPathingStreamRead_Read(ElementVisitor* self, int* p) {
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            self->v01(p);
            ++p;
        }
    }
    return true;
}
}   // namespace f4m_14255ae00

// @f4 0x14255ae60
// BSPathingStreamWrite::Write<Movement::MaxSpeeds>   bspathingstream.h:215
namespace f4m_14255ae70 {
struct Cls_14255ae70 {
    void** vtable;
};

extern "C" bool BSPathingStreamWrite_Write(Cls_14255ae70* self, float* values)
{
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            void** vtbl = *reinterpret_cast<void***>(self);
            float v = *values;
            typedef void (*Fn)(Cls_14255ae70*, float);
            reinterpret_cast<Fn>(vtbl[1])(self, v);
            ++values;
        }
    }
    return true;
}
}   // namespace f4m_14255ae70

// @f4 0x14255aed0
// BSPathingStream::Trait<Movement::MaxSpeeds>::Read   bspathingstream.h:69
namespace f4m_14255aee0 {
struct Cls_14255aee0 {
    virtual bool FUN_0000(uint32_t* value);
};

extern "C" bool BSPathingStream_Trait_Read(Cls_14255aee0* self, uint32_t* data)
{
    uint32_t* rbx = data;
    uint64_t ebp = 7;
    do {
        uint64_t edi = 4;
        do {
            void** vtable = *reinterpret_cast<void***>(self);
            typedef bool (*Fn)(Cls_14255aee0*, uint32_t*);
            Fn fn = reinterpret_cast<Fn>(vtable[1]);
            fn(self, rbx);
            rbx += 1;
            --edi;
        } while (edi != 0);
        --ebp;
    } while (ebp != 0);
    return true;
}
}   // namespace f4m_14255aee0

// @f4 0x14255af40
// BSPathingStream::Trait<Movement::MaxSpeeds>::Write   bspathingstream.h:64
namespace f4m_14255af50 {
struct Cls_14255ae70 {
    void** vtable;
};

extern "C" bool BSPathingStream_Trait_Write(Cls_14255ae70* self, float* values)
{
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            void** vtbl = *reinterpret_cast<void***>(self);
            float v = *values;
            typedef void (*Fn)(Cls_14255ae70*, float);
            reinterpret_cast<Fn>(vtbl[1])(self, v);
            ++values;
        }
    }
    return true;
}
}   // namespace f4m_14255af50

// @f4 0x142b401c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b401d0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142b401d0

// @f4 0x142b401e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b401f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b401f0

// @f4 0x142b40200
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b40210 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b40210

// @f4 0x142b40220
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b40230 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b40230

// @f4 0x142b40240
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b40250 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b40250
