#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1409c3c40
// MovementParametersFixed::MovementParametersFixed   movementparametersfixed.cpp:29
namespace f4m_1409c3c50 {
// src: PC_PDB_2019 0x1409c3c50 (class layout from the same build)
extern char DAT_142d10ad8[];   // MovementParametersFixed's vtable

class MovementParametersFixed
{
public:
    MovementParametersFixed();

    void* vtable;                    // 00 (IMovementParameters)
    uint32_t unk08;                  // 08 (IMovementParameters)
    uint32_t pad0C;                  // 0C
    NiPoint3 MaxRotationSpeedMult;   // 10
    float fMaxSpeed;                 // 1C
    float fAcceleration;             // 20
    float fDeceleration;             // 24
    float fAngleAcceleration;        // 28
    uint32_t hActor;                 // 2C
};

MovementParametersFixed::MovementParametersFixed()
{
    unk08 = 0;
    ((void**)this)[0] = (void*)DAT_142d10ad8;
    MaxRotationSpeedMult.x = -1.0f;
    MaxRotationSpeedMult.y = -1.0f;
    MaxRotationSpeedMult.z = -1.0f;
    fMaxSpeed = -1.0f;
    fAcceleration = -1.0f;
    fDeceleration = -1.0f;
    fAngleAcceleration = -1.0f;
    hActor = 0;
}
}   // namespace f4m_1409c3c50

// @f4 0x1409c3d10
// MovementParametersFixed::GetMaxSpeed   movementparametersfixed.cpp:64
namespace f4m_1409c3d20 {
// Looks the form up by its id and stores it in the out pointer.  src: reasoned name
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* key, void** object);

// Measures the target sub-object at the given parameter.  src: reasoned name
extern "C" float IMovementState_NormalizeSpeed(void* target, float parameter);

// The value reported when the form is missing.  src: reasoned name
extern "C" const float DAT_142c48d60;

// The reference header every form carries at +0x20: the deleting virtual and the
// reference count.  src: reasoned name (shared release code)
struct FormHandleHeader {
    virtual void Unknown00();
    virtual void DeleteThis();
    long handleAndCount;  // +0x08

    inline void Release()
    {
        if ((_InterlockedDecrement(&handleAndCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// A form as the handle resolver returns it.  src: reasoned name
struct FormRef {
    char pad00[0x20];
    FormHandleHeader header;  // +0x20
    char pad30[0x128 - 0x30];
    char target;              // +0x128
};

// The holder: the lookup key and the parameter handed to the measurement.
struct Holder {
    char pad1c[0x1c];
    float parameter;  // +0x1c
    char pad20[0x2c - 0x20];
    uint32_t key;     // +0x2c
};

// Measures the found form and drops the temporary reference.
float MovementParametersFixed_GetMaxSpeed(Holder* self)
{
    FormRef* resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&self->key, (void**)&resolved);

    FormRef* form = resolved;

    if (form != 0) {
        float value = IMovementState_NormalizeSpeed(&form->target, self->parameter);
        form->header.Release();
        return value;
    }

    return DAT_142c48d60;
}
}   // namespace f4m_1409c3d20

// @f4 0x1409c3de0
// MovementParametersFixed::GetAngleAcceleration   movementparametersfixed.cpp:90
namespace f4m_1409c3df0 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);
extern "C" float IMovementState_NormalizeAngleAcceleration(void* self, float a);
extern "C" float DAT_142c48d60;

struct Cls_1409c3df0 {
    uint8_t unk00[0x28];
    float unk28;
    uint8_t unk2c[0x4];
};

struct RefCounted_1409c3df0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" float MovementParametersFixed_GetAngleAcceleration(Cls_1409c3df0* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&self->unk2c, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        float r = IMovementState_NormalizeAngleAcceleration(reinterpret_cast<uint8_t*>(ptr) + 0x128, self->unk28);
        RefCounted_1409c3df0* rc = reinterpret_cast<RefCounted_1409c3df0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return r;
    }
    return DAT_142c48d60;
}
}   // namespace f4m_1409c3df0

// @f4 0x1409c3e80
// MovementParametersFixed::GetType   movementparametersfixed.cpp:109
namespace f4m_1409c3e90 {
extern int DAT_145a5e400;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementParametersFixed_GetType()
{
    if (DAT_145a5e400 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_145a5e400, "MovementParametersFixed", 0, 0);
    }
    return DAT_145a5e400;
}
}   // namespace f4m_1409c3e90

// @f4 0x1409c3ec0
// MovementParametersFixed::Write   movementparametersfixed.cpp:115
namespace f4m_1409c3ed0 {
// The fixed movement parameters written out to a stream.  src: RTTI
struct MovementParametersFixed {
    char pad00[0x10];
    float f10;   // +0x10
    float f14;   // +0x14
    float f18;   // +0x18
    float f1c;   // +0x1c
    float f20;   // +0x20
    float f24;   // +0x24
    float f28;   // +0x28
};

// The stream the parameters are written to.  src: reasoned name
class MovementWriter {
public:
    virtual void Unused();
    virtual void Write(float value);
};

// Writes the movement parameters in their on-disk order.  src: reasoned name
void MovementParametersFixed_Write(MovementParametersFixed* self, MovementWriter* writer)
{
    writer->Write(self->f1c);
    writer->Write(self->f20);
    writer->Write(self->f24);
    writer->Write(self->f10);
    writer->Write(self->f14);
    writer->Write(self->f18);
    writer->Write(self->f28);
}
}   // namespace f4m_1409c3ed0
