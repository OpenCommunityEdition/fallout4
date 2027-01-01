#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x14015aec0
// TESIcon::TESIcon   tesicon.cpp:20
namespace f4m_14015aed0 {
extern char DAT_142c59b68;

struct VtableObject {
    void* vtable;
};

void TESTexture_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESIcon_ctor(VtableObject* object)
{
    TESTexture_ctor(object);
    object->vtable = &DAT_142c59b68;
    return object;
}
}   // namespace f4m_14015aed0

// @f4 0x14015aef0
// TESIcon::GetDefaultPath   tesicon.cpp:27
namespace f4m_14015af00 {
class TESIcon;

// src: TESIcon vtable slot 9 and its default texture directory literal.
const char* GetIconDefaultPath(const TESIcon*)
{
    return "Textures";
}
}   // namespace f4m_14015af00

// @f4 0x14015af00
// TESIcon::`scalar deleting destructor'
namespace f4m_14015af10 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESTexture_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESIcon_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESTexture_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14015af10
