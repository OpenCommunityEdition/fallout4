#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1407a6380
// AutoRegisterPathBuilderFactory<PathingRequestOptimalLocation,PathBuilderOptimalLocation::PathBuilderOptimalLocationPath>::AutoRegisterPathBuilderFactory<PathingRequestOptimalLocation,PathBuilderOptima   bspathfind.h:553
namespace f4m_1407a6390 {
class PathingRequestOptimalLocation;
class PathBuilderOptimalLocation
{
public:
    class PathBuilderOptimalLocationPath;
};

char* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestOptimalLocation, PathBuilderOptimalLocation::PathBuilderOptimalLocationPath>)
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

template AutoRegisterPathBuilderFactory<PathingRequestOptimalLocation, PathBuilderOptimalLocation::PathBuilderOptimalLocationPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a6390

// @f4 0x1407a64b0
// AutoRegisterPathBuilderFactory<PathingRequestOptimalLocation,PathBuilderOptimalLocation::PathBuilderOptimalLocationPath>::`scalar deleting destructor'
namespace f4m_1407a64c0 {
// Deleting destructor of the auto-registering path builder factory for optimal-location pathing requests: resets the
// object to the base factory and frees it when asked to.

class PathingRequestOptimalLocation;  // src: RTTI

class PathBuilderOptimalLocation  // src: RTTI
{
public:
	class PathBuilderOptimalLocationPath;
};

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

class IPathBuilderFactoryBase  // src: RTTI
{
public:
	virtual ~IPathBuilderFactoryBase() {}
};

template <class Request, class Builder>
class AutoRegisterPathBuilderFactory : public IPathBuilderFactoryBase  // src: RTTI
{
public:
	AutoRegisterPathBuilderFactory() {}

	static void operator delete(void* a_memory)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(a_memory, false);
	}
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template AutoRegisterPathBuilderFactory<PathingRequestOptimalLocation,
                                       PathBuilderOptimalLocation::PathBuilderOptimalLocationPath>::
	AutoRegisterPathBuilderFactory();
}   // namespace f4m_1407a64c0

// @f4 0x142a66ee0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a66ef0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a66ef0

// @f4 0x142a66f00
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a66f10 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a66f10

// @f4 0x142a66f20
// PathBuilderOptimalLocation::`dynamic initializer for 'autoRegisterPathBuilderOptimalLocationPath''   pathbuilderoptimallocation.cpp:36
namespace f4m_142a66f30 {
extern char PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath;
int PathingRequestOptimalLocation_GetClassType();
void AutoRegisterPathBuilderFactory_ctor(void* apThis, int aiValue);
void PathBuilderOptimalLocation_destroy_autoRegisterPathBuilderOptimalLocationPath();
int atexit_f(void (*apFunc)());

void PathBuilderOptimalLocation_init_autoRegisterPathBuilderOptimalLocationPath()
{
	AutoRegisterPathBuilderFactory_ctor(&PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath, PathingRequestOptimalLocation_GetClassType());
	atexit_f(PathBuilderOptimalLocation_destroy_autoRegisterPathBuilderOptimalLocationPath);
}
}   // namespace f4m_142a66f30

// @f4 0x142a66f50
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a66f60 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a66f60

// @f4 0x142a66f70
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a66f80 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a66f80

// @f4 0x142a66f90
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a66fa0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a66fa0

// @f4 0x142bbe7f0
// PathBuilderOptimalLocation::`dynamic atexit destructor for 'autoRegisterPathBuilderOptimalLocationPath''
namespace f4m_142bbe800 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath;

void PathBuilderOptimalLocation_destroy_autoRegisterPathBuilderOptimalLocationPath()
{
    PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath = &DAT_142c69d00;
}
}   // namespace f4m_142bbe800
