#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x14171c1a0
// BShkVisibilityControllerForceRef   bshkvisibilitycontroller.cpp:76
namespace f4m_14171c1b0 {
// Does nothing (an empty override or callback).
void BShkVisibilityControllerForceRef()
{
}
}   // namespace f4m_14171c1b0

// @f4 0x14171c3d0
// BShkVisibilityController::`scalar deleting destructor'
namespace f4m_14171c3e0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	NiRefObject* p10;
};
extern void* DAT_142ce9a18[];

Object* BShkVisibilityController_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142ce9a18;
	if (NiRefObject* p10 = apThis->p10)
	{
		if (_InterlockedDecrement(&p10->m_uiRefCount) == 0)
			p10->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_14171c3e0

// @f4 0x14171c440
// BSTDerivedCreator<BShkVisibilityController,BShkNonTransformController>::Create   bstcreatefactory.h:110
namespace f4m_14171c450 {
// src: RTTI. BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, virtual slot 1: creates a new
// visibility controller (MemoryManager-allocated, fields cleared).

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

// src: RTTI (BShkNonTransformController)
class __declspec(novtable) BShkNonTransformController
{
public:
    BShkNonTransformController() : unk08(0), unk10(0) {}
    virtual ~BShkNonTransformController();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    uint32_t unk08;   // 08
    void* unk10;      // 10
};

// src: RTTI (BShkVisibilityController)
class BShkVisibilityController : public BShkNonTransformController
{
public:
    virtual ~BShkVisibilityController();
};

class BShkNonTransformControllerCreator
{
public:
    virtual ~BShkNonTransformControllerCreator();
    virtual BShkNonTransformController* Create() = 0;
};

// src: RTTI (BSTDerivedCreator<Derived, Base>)
template <class Derived, class Base>
class BSTDerivedCreator : public BShkNonTransformControllerCreator
{
public:
    virtual Base* Create();
};

template <class Derived, class Base>
Base* BSTDerivedCreator<Derived, Base>::Create()
{
    return new Derived;
}

template class BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>;
}   // namespace f4m_14171c450

// @f4 0x14171c4c0
// BShkVisibilityController::QAVObjectTarget   bshkvisibilitycontroller.cpp:42
namespace f4m_14171c4d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BShkVisibilityController_QAVObjectTarget(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_14171c4d0

// @f4 0x142ae1280
// `dynamic initializer for 'registerVisController''   bshkvisibilitycontroller.cpp:48
namespace f4m_142ae1290 {
struct Object_142ae1290;

struct Object_142ae1290
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern unsigned char DAT_142dc2110[];
extern unsigned char DAT_142dc2130[];
extern void* registerVisController_f;
Object_142ae1290* BSTSingletonImplicit_QInstance();
void* BSTScatterTableBase_SetAtImpl(void*, void*, void*);
void* BSFixedString_ctor(void*, const char*);
void* BSFixedString_dtor(void*);
void atexit_f(uint32_t* key);
void destroy_registerVisController();

void init_registerVisController()
{
    {
        __int64 tmp;
        void* tmp2;
        void* result = BSFixedString_ctor(&tmp, "hkVis");
        registerVisController_f = DAT_142dc2110;
        tmp2 = &registerVisController_f;
        Object_142ae1290* result2 = (Object_142ae1290*)BSTSingletonImplicit_QInstance();
        BSTScatterTableBase_SetAtImpl(&result2->m8, result, &tmp2);
        registerVisController_f = DAT_142dc2130;
        BSFixedString_dtor(&tmp);
    }
    atexit_f(reinterpret_cast<uint32_t*>(&destroy_registerVisController));
}
}   // namespace f4m_142ae1290

// @f4 0x142bfc9b0
// `dynamic atexit destructor for 'registerVisController''
namespace f4m_142bfc9c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ce9a90;
extern void* registerVisController_f;

void destroy_registerVisController()
{
    registerVisController_f = &DAT_142ce9a90;
}
}   // namespace f4m_142bfc9c0
