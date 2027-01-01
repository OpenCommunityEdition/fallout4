#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1407a4cc0
// AutoRegisterPathBuilderFactory<PathingRequestHide,PathBuilderHide::PathBuilderHidePath>::AutoRegisterPathBuilderFactory<PathingRequestHide,PathBuilderHide::PathBuilderHidePath>   bspathfind.h:553
namespace f4m_1407a4cd0 {
class PathingRequestHide;
class PathBuilderHide
{
public:
    class PathBuilderHidePath;
};

char* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestHide, PathBuilderHide::PathBuilderHidePath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestHide, PathBuilderHide::PathBuilderHidePath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a4cd0

// @f4 0x1407a4df0
// AutoRegisterPathBuilderFactory<PathingRequestHide,PathBuilderHide::PathBuilderHidePath>::`scalar deleting destructor'
namespace f4m_1407a4e00 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1407a4e00

// @f4 0x142a66d40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a66d50 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a66d50

// @f4 0x142a66d60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a66d70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a66d70

// @f4 0x142a66d80
// PathBuilderHide::`dynamic initializer for 'autoRegisterPathBuilderHidePath''   pathbuilderhide.cpp:37
namespace f4m_142a66d90 {
extern char PathBuilderHide_autoRegisterPathBuilderHidePath;
int PathingRequestHide_GetClassType();
void AutoRegisterPathBuilderFactory_ctor(void* apThis, int aiValue);
void PathBuilderHide_destroy_autoRegisterPathBuilderHidePath();
int atexit_f(void (*apFunc)());

void PathBuilderHide_init_autoRegisterPathBuilderHidePath()
{
	AutoRegisterPathBuilderFactory_ctor(&PathBuilderHide_autoRegisterPathBuilderHidePath, PathingRequestHide_GetClassType());
	atexit_f(PathBuilderHide_destroy_autoRegisterPathBuilderHidePath);
}
}   // namespace f4m_142a66d90

// @f4 0x142a66db0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a66dc0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a66dc0

// @f4 0x142a66dd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a66de0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a66de0

// @f4 0x142a66df0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a66e00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a66e00

// @f4 0x142bbe7d0
// PathBuilderHide::`dynamic atexit destructor for 'autoRegisterPathBuilderHidePath''
namespace f4m_142bbe7e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* PathBuilderHide_autoRegisterPathBuilderHidePath;

void PathBuilderHide_destroy_autoRegisterPathBuilderHidePath()
{
    PathBuilderHide_autoRegisterPathBuilderHidePath = &DAT_142c69d00;
}
}   // namespace f4m_142bbe7e0
