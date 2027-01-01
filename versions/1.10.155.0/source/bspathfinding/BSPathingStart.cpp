#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x142562090
// BSPathingStart::Write   bspathingstart.cpp:24
namespace f4m_1425620a0 {
void BSPathingLocation_Write(void* object, void* target);

struct Target_1425620a0 {
    virtual void Unused0();
    virtual void Apply(float value);
};

// Runs BSPathingLocation_Write for the object and the target, then hands the object's float at +0x30 to the target's second
// virtual function.
void BSPathingStart_Write(char* object, Target_1425620a0* target)
{
    BSPathingLocation_Write(object, target);
    target->Apply(*reinterpret_cast<float*>(object + 0x30));
}
}   // namespace f4m_1425620a0

// @f4 0x1425620d0
// BSPathingStart::Read   bspathingstart.cpp:33
namespace f4m_1425620e0 {
void BSPathingLocation_Read(void* object, void* target);

struct Target_1425620e0 {
    virtual void Unused0();
    virtual void Apply(void* member);
};

// Runs BSPathingLocation_Read for the object and the target, then hands the object's member at +0x30 to the target's second
// virtual function.
void BSPathingStart_Read(char* object, Target_1425620e0* target)
{
    BSPathingLocation_Read(object, target);
    target->Apply(object + 0x30);
}
}   // namespace f4m_1425620e0
