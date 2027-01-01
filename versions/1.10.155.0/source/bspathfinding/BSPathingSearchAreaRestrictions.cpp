#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include <float.h>
#include <stdint.h>

// @f4 0x14256bc50
// BSPathingSearchAreaRestrictions::Write   bspathingsearcharearestrictions.cpp:24
namespace f4m_14256bc60 {
struct Cls_14256bc60 {
    float f00;
    float f04;
    float f08;
    float f0c;
};

struct Vtbl_14256bc60 {
    void* unk00;
    void (__fastcall* fn08)(void* self, float value);
};

extern "C" void BSPathingSearchAreaRestrictions_Write(Cls_14256bc60* self, void* obj)
{
    Vtbl_14256bc60* vtbl = *reinterpret_cast<Vtbl_14256bc60**>(obj);
    vtbl->fn08(obj, self->f00);
    vtbl = *reinterpret_cast<Vtbl_14256bc60**>(obj);
    vtbl->fn08(obj, self->f04);
    vtbl = *reinterpret_cast<Vtbl_14256bc60**>(obj);
    vtbl->fn08(obj, self->f08);
    vtbl = *reinterpret_cast<Vtbl_14256bc60**>(obj);
    vtbl->fn08(obj, self->f0c);
}
}   // namespace f4m_14256bc60

// @f4 0x14256bcb0
// BSPathingSearchAreaRestrictions::Read   bspathingsearcharearestrictions.cpp:33
namespace f4m_14256bcc0 {
class DispatchInterface14256bcc0_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14256bcc0_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14256bcc0_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14256bcc0_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t BSPathingSearchAreaRestrictions_Read(uint64_t arg1, uint64_t arg2)
{
    reinterpret_cast<DispatchInterface14256bcc0_19*>(arg2)->Invoke(arg1);
    reinterpret_cast<DispatchInterface14256bcc0_26*>(arg2)->Invoke(arg1 + 0x4);
    reinterpret_cast<DispatchInterface14256bcc0_33*>(arg2)->Invoke(arg1 + 0x8);
    return reinterpret_cast<DispatchInterface14256bcc0_4a*>(arg2)->Invoke(arg1 + 0xc);
}
}   // namespace f4m_14256bcc0
