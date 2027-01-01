#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x141b67290
// BSSearchPath::GetBSSearchPath   bssearchpath.cpp:72
namespace f4m_141b672a0 {
struct MemoryManager;

struct SearchPath
{
    const void* vtable;
    uint32_t flags;
    char directory[260];
    char filename[260];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142e105e0;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);
SearchPath* NiSearchPath_ctor(SearchPath* path);

SearchPath* BSSearchPath_GetBSSearchPath()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    SearchPath* path = static_cast<SearchPath*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(SearchPath), 0, false));
    if (path)
    {
        NiSearchPath_ctor(path);
        path->vtable = &DAT_142e105e0;
        return path;
    }
    return 0;
}
}   // namespace f4m_141b672a0

// @f4 0x141b67300
// BSSearchPath::BSSearchPath   bssearchpath.h:46
namespace f4m_141b67310 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void NiSearchPath_ctor(ConstructedObject* object);

extern const char DAT_142e105e0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSSearchPath_ctor(ConstructedObject* object)
{
    NiSearchPath_ctor(object);
    object->vtable = &DAT_142e105e0;
    return object;
}
}   // namespace f4m_141b67310

// @f4 0x141b67340
// BSSearchPath::`scalar deleting destructor'
namespace f4m_141b67350 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSSearchPath;

void NiSearchPath_dtor(BSSearchPath* object);  // BSSearchPath's destructor

// src: RTTI (slot 0 of BSSearchPath's vtable, .?AVBSSearchPath@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSearchPath* object, unsigned int flags)
{
    NiSearchPath_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b67350
