#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <string.h>
#include <new>
#include "BSSimpleList.h"
#include <type_traits>
#include <Windows.h>

// @f4 0x14213e720
// Scaleform::Render::ContextImpl::EntryData::~EntryData   render_context.cpp:306
namespace f4m_14213e730 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eafc40[];

void* ContextImpl_EntryData_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142eafc40;
    return DAT_142eafc40;
}
}   // namespace f4m_14213e730
