#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <limits.h>
#include <math.h>
#include <string.h>
#include <stddef.h>

// @f4 0x1423e9390
// Scaleform::ArrayLH<Scaleform::Render::Text::LineBuffer::Line *,2,Scaleform::ArrayDefaultPolicy>::~ArrayLH<Scaleform::Render::Text::LineBuffer::Line *,2,Scaleform::ArrayDefaultPolicy>
namespace f4m_1423e93a0 {
class VirtualObject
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
    virtual void unknown060(uint64_t value);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayLH_dtor(const uint64_t& source)
{
    uint64_t value = source;
    Scaleform_Memory_pGlobalHeap->unknown060(value);
}
}   // namespace f4m_1423e93a0
