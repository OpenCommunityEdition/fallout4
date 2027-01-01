#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1401ff350
// `anonymous namespace'::GetSnappedReference   workshop.cpp:1195
namespace f4m_1401ff360 {
struct WorkshopReference;
struct ConnectionPoint;
struct ConnectionFilter;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct FixedString
{
    const void* entry;
};

void BSFixedString_dtor(FixedString* string);

struct ConnectionNames
{
    long references;
    FixedString source;
    FixedString destination;
};

struct ConnectionResult
{
    uint32_t status;
    ConnectionNames* names;

    ConnectionResult() : status(4), names(0) {}

    void ReleaseNames()
    {
        ConnectionNames* previous = names;
        if (previous && _InterlockedDecrement(&previous->references) == 0)
        {
            BSFixedString_dtor(&previous->destination);
            BSFixedString_dtor(&previous->source);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, false);
        }
    }
};

WorkshopReference* GetSnappedReference_f(WorkshopReference* source, const ConnectionPoint& point,
                                const ConnectionFilter& filter, ConnectionResult& result, float radius);

WorkshopReference* GetSnappedReference_2(WorkshopReference* source, const ConnectionPoint& point,
                                const ConnectionFilter& filter, float radius)
{
    ConnectionResult result;
    WorkshopReference* target = GetSnappedReference_f(source, point, filter, result, radius);
    result.ReleaseNames();
    return target;
}
}   // namespace f4m_1401ff360
