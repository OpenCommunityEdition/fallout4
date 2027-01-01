#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14079b080
// AutoRegisterPathBuilderFactory<PathingRequestFlee,PathBuilderFlee::PathBuilderFleePath>::AutoRegisterPathBuilderFactory<PathingRequestFlee,PathBuilderFlee::PathBuilderFleePath>   bspathfind.h:553
namespace f4m_14079b090 {
class PathingRequestFlee;
class PathBuilderFlee
{
public:
    class PathBuilderFleePath;
};

char* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlee, PathBuilderFlee::PathBuilderFleePath>)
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

template AutoRegisterPathBuilderFactory<PathingRequestFlee, PathBuilderFlee::PathBuilderFleePath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_14079b090

// @f4 0x14079b1d0
// AutoRegisterPathBuilderFactory<PathingRequestFlee,PathBuilderFlee::PathBuilderFleePath>::`scalar deleting destructor'
namespace f4m_14079b1e0 {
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
}   // namespace f4m_14079b1e0

// @f4 0x14079b220
// BSPathingSolution::AddVirtualPathingNode   bspathingsolution.h:338
namespace f4m_14079b230 {
extern "C" void BSTArray_Add(void* self, float* value);

extern "C" void BSPathingSolution_AddVirtualPathingNode(void* self, float* value)
{
    float v[3];
    v[0] = value[0];
    v[1] = value[1];
    v[2] = value[2];
    BSTArray_Add(reinterpret_cast<uint8_t*>(self) + 8, v);
}
}   // namespace f4m_14079b230

// @f4 0x14079b260
// AutoRegisterPathBuilderFactory<PathingRequestFlee,PathBuilderFlee::PathBuilderFleePath>::BuildPath   bspathfind.h:563
namespace f4m_14079b270 {
// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
	void* vtable;
	long uiRefCount;
};

struct BSPathingRequest : BSIntrusiveRefCounted
{
};

struct PathingRequestFlee : BSPathingRequest
{
};

// BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointer_BSPathingRequest
{
	BSPathingRequest* pPtr;
};

// BSTSmartPointer<PathingRequestFlee,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointer_PathingRequestFlee
{
	PathingRequestFlee* pPtr;
};

// BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointer_BSPathingSolution
{
	void* pPtr;
};

struct BSPathingSolution
{
	long uiRefCount;
};

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

unsigned int PathingRequestFlee_GetClassType(); // PathingRequestFlee::GetClassType  // src: PDB 1.10.155
bool PathBuilderFlee_BuildFleePath(BSTSmartPointer_PathingRequestFlee* aspRequest, BSTSmartPointer_BSPathingSolution* aspRetSolution); // PathBuilderFlee::BuildFleePath  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* apManager, void* apMemory, unsigned int abAlignment); // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* apManager, unsigned int* apFence); // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void BSPathingSolution_dtor(void* apThis); // BSPathingSolution::~BSPathingSolution  // src: PDB 1.10.155

// AutoRegisterPathBuilderFactory<PathingRequestFlee,PathBuilderFlee::PathBuilderFleePath>::BuildPath  // src: PDB 1.10.155
bool AutoRegisterPathBuilderFactory_BuildPath(void* apThis, BSTSmartPointer_BSPathingRequest* aspRequest, BSTSmartPointer_BSPathingSolution* aspRetSolution)
{
	bool bResult;
	BSPathingRequest* pRequest = aspRequest->pPtr;
	if (pRequest != 0)
	{
		unsigned int uType = ((unsigned int (__fastcall*)(BSPathingRequest*))(*(void***)pRequest)[1])(pRequest);
		if (uType == PathingRequestFlee_GetClassType())
		{
			BSTSmartPointer_PathingRequestFlee spReq;
			PathingRequestFlee* pReq = (PathingRequestFlee*)aspRequest->pPtr;
			spReq.pPtr = pReq;
			if (pReq != 0)
			{
				_InterlockedIncrement(&pReq->uiRefCount);
			}
			bResult = PathBuilderFlee_BuildFleePath(&spReq, aspRetSolution);
			PathingRequestFlee* pLocal = spReq.pPtr;
			if (pLocal != 0)
			{
				if (_InterlockedDecrement(&pLocal->uiRefCount) == 0)
				{
					((void (__fastcall*)(PathingRequestFlee*, __int64))(*(void***)pLocal)[0])(pLocal, 1);
				}
			}
			goto release_solution;
		}
	}
	bResult = false;

release_solution:
	{
		BSPathingSolution* pSolution = (BSPathingSolution*)aspRetSolution->pPtr;
		if (pSolution != 0)
		{
			if (_InterlockedDecrement(&pSolution->uiRefCount) == 0)
			{
				BSPathingSolution_dtor(pSolution);
				if (DAT_1438cce00 != 2)
				{
					MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
				}
				MemoryManager_Deallocate(DAT_1438cc980, pSolution, 0);
			}
		}
	}
	return bResult;
}
}   // namespace f4m_14079b270

// @f4 0x142a66830
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a66840 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a66840

// @f4 0x142a66840
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a66850 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a66850

// @f4 0x142a66890
// PathBuilderFlee::`dynamic initializer for 'autoRegisterPathBuilderFleePath''   pathbuilderflee.cpp:39
namespace f4m_142a668a0 {
extern char PathBuilderFlee_autoRegisterPathBuilderFleePath;
int PathingRequestFlee_GetClassType();
void AutoRegisterPathBuilderFactory_ctor(void* apThis, int aiValue);
void PathBuilderFlee_destroy_autoRegisterPathBuilderFleePath();
int atexit_f(void (*apFunc)());

void PathBuilderFlee_init_autoRegisterPathBuilderFleePath()
{
	AutoRegisterPathBuilderFactory_ctor(&PathBuilderFlee_autoRegisterPathBuilderFleePath, PathingRequestFlee_GetClassType());
	atexit_f(PathBuilderFlee_destroy_autoRegisterPathBuilderFleePath);
}
}   // namespace f4m_142a668a0

// @f4 0x142a668c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a668d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a668d0

// @f4 0x142a668e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a668f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a668f0

// @f4 0x142a66900
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a66910 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a66910

// @f4 0x142bbe620
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbe630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbe630

// @f4 0x142bbe630
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbe640 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbe640

// @f4 0x142bbe640
// PathBuilderFlee::`dynamic atexit destructor for 'autoRegisterPathBuilderFleePath''
namespace f4m_142bbe650 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* PathBuilderFlee_autoRegisterPathBuilderFleePath;

void PathBuilderFlee_destroy_autoRegisterPathBuilderFleePath()
{
    PathBuilderFlee_autoRegisterPathBuilderFleePath = &DAT_142c69d00;
}
}   // namespace f4m_142bbe650
