#include "f4_common.h"
#include <utility>
#include <stdint.h>
#include <new>
#include "TESForm.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14144e9a0
// GameScript::`anonymous namespace'::mem_Topic_Add   bgstestopicbindings.cpp:25
namespace f4m_14144e9b0 {
struct Data_14144e9b0 { unsigned char unknown[0x20]; unsigned flags; };
struct Owner_14144e9b0 { unsigned char unknown[0x38]; Data_14144e9b0* data; };

void GameScript_mem_Topic_Add(void*, void*, Owner_14144e9b0* self)
{
    self->data->flags |= 1;
}
}   // namespace f4m_14144e9b0
