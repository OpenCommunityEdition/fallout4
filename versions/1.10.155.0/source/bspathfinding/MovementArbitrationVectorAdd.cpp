#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x14256a2d0
// MovementArbitrationVectorAdd::MovementArbitrationVectorAdd   movementarbitrationvectoradd.cpp:24
namespace f4m_14256a2e0 {
extern void* DAT_1430369f8[];

void** MovementArbitrationVectorAdd_ctor(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = DAT_1430369f8;
	return apThis;
}
}   // namespace f4m_14256a2e0

// @f4 0x14256a2f0
// MovementArbitrationVectorAdd::~MovementArbitrationVectorAdd   movementarbitrationvectoradd.cpp:29
namespace f4m_14256a300 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430369e0[];
}

void MovementArbitrationVectorAdd_dtor(void* self)
{
    *(void**)self = DAT_1430369e0;
}
}   // namespace f4m_14256a300

// @f4 0x14256a510
// MovementArbitrationScheme<MovementVector>::`scalar deleting destructor'
namespace f4m_14256a520 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementVector;

// src: RTTI (MovementArbitrationScheme<MovementVector>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* MovementArbitrationScheme_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<MovementVector>::MovementArbitrationScheme_scalar_deleting_destructor(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14256a520

// @f4 0x14256a560
// MovementArbitrationVectorAdd::`scalar deleting destructor'
namespace f4m_14256a570 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementVector;

// src: RTTI (MovementArbitrationScheme<MovementVector>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* MovementArbitrationVectorAdd_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<MovementVector>::MovementArbitrationVectorAdd_scalar_deleting_destructor(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14256a570

// @f4 0x14256a5b0
// MovementArbitrationMaxWeight<MovementVector>::DoArbitrate   movementarbitrationmaxweight.h:73
namespace f4m_14256a5c0 {
extern NiPoint3 NiPoint3_ZERO;

class __declspec(align(16)) NiPoint3A {
public:
    float x, y, z, w;
    NiPoint3A() {}
    NiPoint3A& operator=(const NiPoint3A& r) { _mm_store_ps(&x, _mm_load_ps(&r.x)); return *this; }
    NiPoint3A(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

class MovementVector {
public:
    NiPoint3A EulerAngles;
    float fSpeed;
    MovementVector() : EulerAngles(NiPoint3_ZERO), fSpeed(0.0f) {}
    MovementVector& operator=(const MovementVector& r) { EulerAngles = r.EulerAngles; fSpeed = r.fSpeed; return *this; }
};

template <class T> class WeightedModifierVisitor {
public:
    struct Modifier {
        float fWeight;
        T Value;
        Modifier() : fWeight(0.0f) {}
    };
    virtual ~WeightedModifierVisitor();
    virtual bool GetFirst(Modifier& arModifier) = 0;
    virtual bool GetNext(Modifier& arModifier) = 0;
};

template <class T> class MovementArbitrationScheme {
public:
    virtual ~MovementArbitrationScheme();
    char pad8[8];
};

template <class T> class MovementArbitrationMaxWeight : public MovementArbitrationScheme<T> {
public:
    static bool DoArbitrate(WeightedModifierVisitor<T>& arVisitor, T& arRetValue);
};

// src: PC_PDB_2019 0x14256a5c0
template <class T>
bool MovementArbitrationMaxWeight<T>::DoArbitrate(WeightedModifierVisitor<T>& arVisitor, T& arRetValue)
{
    typename WeightedModifierVisitor<T>::Modifier modifier;
    if (arVisitor.GetFirst(modifier)) {
        arRetValue = modifier.Value;
        float fMax = modifier.fWeight;
        while (arVisitor.GetNext(modifier)) {
            if (modifier.fWeight > fMax) {
                fMax = modifier.fWeight;
                arRetValue = modifier.Value;
            }
        }
        return (fMax > 0.0f) ? true : false;
    }
    return false;
}

template bool MovementArbitrationMaxWeight<MovementVector>::DoArbitrate(WeightedModifierVisitor<MovementVector>&, MovementVector&);
}   // namespace f4m_14256a5c0

// @f4 0x142b40b30
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b40b40 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142b40b40

// @f4 0x142b40b50
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b40b60 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b40b60

// @f4 0x142b40b70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b40b80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b40b80

// @f4 0x142b40b90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b40ba0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b40ba0

// @f4 0x142b40bb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b40bc0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b40bc0
