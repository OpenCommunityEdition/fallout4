#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include <DirectXMath.h>
#include <intrin.h>

// @f4 0x142548480
// MovementHandlerAgentDirectionPassThrough::MovementHandlerAgentDirectionPassThrough   movementhandleragentdirectionpassthrough.cpp:23
namespace f4m_142548490 {
// src: RTTI (vtable symbol ??_7MovementHandlerAgentDirectionPassThrough@@6B@ at 0x1430349d8)
// Constructor of MovementHandlerAgentDirectionPassThrough: runs the base constructor, installs the
// class vtable in the first slot and stores the address of a second static table at offset 0x18.

void MovementHandlerAgent_ctor(void* self);

extern char DAT_1430349d8;
extern char DAT_143034a50;

void* MovementHandlerAgentDirectionPassThrough_ctor(void* self)
{
    MovementHandlerAgent_ctor(self);
    *(void**)self = (void*)&DAT_1430349d8;
    *(void**)((char*)self + 0x18) = (void*)&DAT_143034a50;
    return self;
}
}   // namespace f4m_142548490

// @f4 0x1425484c0
// MovementHandlerAgentDirectionPassThrough::GetAgentType   movementhandleragentdirectionpassthrough.cpp:30
namespace f4m_1425484d0 {
extern int DAT_146594e20;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentDirectionPassThrough_GetAgentType()
{
    if ((DAT_146594e20 & 1) == 0)
    {
        DAT_146594e20 = DAT_146594e20 | 1;
        BSFixedString_ctor(typeString_f, "Direction Pass Through");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_1425484d0

// @f4 0x142548520
// MovementHandlerAgentDirectionPassThrough::QClassAgentType   movementhandleragentdirectionpassthrough.cpp:38
namespace f4m_142548530 {
extern int DAT_146594e20;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentDirectionPassThrough_QClassAgentType()
{
    if ((DAT_146594e20 & 1) == 0)
    {
        DAT_146594e20 = DAT_146594e20 | 1;
        BSFixedString_ctor(typeString_f, "Direction Pass Through");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_142548530

// @f4 0x142548580
// MovementHandlerAgentDirectionPassThrough::GetAgentSaveType   movementhandleragentdirectionpassthrough.cpp:47
namespace f4m_142548590 {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentDirectionPassThrough_GetAgentSaveType() { return 5; }
}   // namespace f4m_142548590

// @f4 0x142548590
// MovementHandlerAgentDirectionPassThrough::QClassAgentSaveType   movementhandleragentdirectionpassthrough.cpp:55
namespace f4m_1425485a0 {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentDirectionPassThrough_QClassAgentSaveType() { return 5; }
}   // namespace f4m_1425485a0

// @f4 0x1425485a0
// MovementHandlerAgentDirectionPassThrough::UpdateSmallDelta   movementhandleragentdirectionpassthrough.cpp:64
namespace f4m_1425485b0 {
struct IMovementState {
    void GetRotation(NiMatrix3& arRotation) const;
};

class ScrapHeap;
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pHeap;
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator {
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int uiSize;
};

namespace VelocityObstacle {
    class ObstacleMovingSphere;
    class ObstaclePolygon;
}

class __declspec(align(16)) MovementVector {
public:
    NiPoint3A EulerAngles;
    float fSpeed;
};

struct MovementHandlerUpdateDataSmallDelta {
    BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32> MovingSphereObstacles;
    BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32> PolygonObstacles;
    MovementVector Translation;
    NiPoint3 Angle;
};

class __declspec(align(16)) MovementData {
public:
    NiPoint3A MovementRotation;
    NiPoint3A RotationSpeed;
    float fMovementSpeed;
};

struct MovementHandlerOutputDataSmallDelta : MovementData {
    float fTimeDelta;
};

struct MovementHandlerAgentUpdateDataSmallDelta {
    MovementHandlerUpdateDataSmallDelta& rUpdateData;
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    unsigned int uiUnknown08;
    const IMovementState* pMovementState;
};

class BSFixedString;

struct IMovementHandlerAgent {
    virtual ~IMovementHandlerAgent();
    virtual const BSFixedString& GetAgentType() const = 0;
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta&) = 0;
};

class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {};

class MovementHandlerAgentDirectionPassThrough : public MovementHandlerAgent {
public:
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);
};

namespace MovementUtils {
    void ComputeRotationFromEulerAngles(float afZ, float afX, float afY, NiMatrix3& arResult);
}

// Q14: inline body of NiMatrix3::Transpose() (0x14013f260)
static inline NiMatrix3 TransposeNiMatrix3(const NiMatrix3& arMat)
{
    __m128 r0 = *reinterpret_cast<const __m128*>(&arMat.m_pEntry[0]);
    __m128 r1 = *reinterpret_cast<const __m128*>(&arMat.m_pEntry[1]);
    __m128 r2 = *reinterpret_cast<const __m128*>(&arMat.m_pEntry[2]);
    __m128 r3 = DirectX::g_XMIdentityR3;
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    NiMatrix3 result;
    *reinterpret_cast<__m128*>(&result.m_pEntry[0]) = r0;
    *reinterpret_cast<__m128*>(&result.m_pEntry[1]) = r1;
    *reinterpret_cast<__m128*>(&result.m_pEntry[2]) = r2;
    return result;
}

// Q14: inline body of NiMatrix3::operator*(const NiMatrix3&) (0x14013e380),
// shaped with row-load staging for register coloring and addps operand tie-breaking
static inline NiMatrix3 MultiplyNiMatrix3(const NiMatrix3& arLhs, const NiMatrix3& arRhs)
{
    NiMatrix3 result;
    __m128 a0 = _mm_load_ps(arLhs.m_pEntry[0].m_pt);
    __m128 b0 = _mm_load_ps(arRhs.m_pEntry[0].m_pt);
    __m128 b1 = _mm_load_ps(arRhs.m_pEntry[1].m_pt);
    _mm_store_ps(result.m_pEntry[0].m_pt,
        _mm_add_ps(
            _mm_add_ps(
                _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x00), a0),
                _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x55), _mm_load_ps(arLhs.m_pEntry[1].m_pt))),
            _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0xAA), _mm_load_ps(arLhs.m_pEntry[2].m_pt))));
    __m128 b2 = _mm_load_ps(arRhs.m_pEntry[2].m_pt);
    _mm_store_ps(result.m_pEntry[1].m_pt,
        _mm_add_ps(
            _mm_add_ps(
                _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x00), a0),
                _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x55), _mm_load_ps(arLhs.m_pEntry[1].m_pt))),
            _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0xAA), _mm_load_ps(arLhs.m_pEntry[2].m_pt))));
    __m128 a1 = _mm_load_ps(arLhs.m_pEntry[1].m_pt);
    _mm_store_ps(result.m_pEntry[2].m_pt,
        _mm_add_ps(
            _mm_add_ps(
                _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x55), a1),
                _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x00), _mm_load_ps(arLhs.m_pEntry[0].m_pt))),
            _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0xAA), _mm_load_ps(arLhs.m_pEntry[2].m_pt))));
    return result;
}

// src: PC_PDB_2019 0x1425485b0
void MovementHandlerAgentDirectionPassThrough::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData)
{
    NiMatrix3 targetRot;
    NiMatrix3 currentRot;
    pMovementState->GetRotation(currentRot);
    const NiPoint3 angles = arUpdateData.rUpdateData.Translation.EulerAngles; // Q14: stages euler loads with transpose
    NiMatrix3 invCurrentRot = TransposeNiMatrix3(currentRot);

    MovementUtils::ComputeRotationFromEulerAngles(angles.z, angles.x, angles.y, targetRot);

    NiMatrix3 deltaRot = MultiplyNiMatrix3(invCurrentRot, targetRot);
    deltaRot.ToEulerAnglesZXY(
        arUpdateData.rOutputDataSoFar.MovementRotation.z,
        arUpdateData.rOutputDataSoFar.MovementRotation.x,
        arUpdateData.rOutputDataSoFar.MovementRotation.y);
}
}   // namespace f4m_1425485b0

// @f4 0x142548700
// MovementHandlerAgentDirectionPassThrough::UpdateLargeDelta   movementhandleragentdirectionpassthrough.cpp:81
namespace f4m_142548710 {
class MovementHandlerAgentDirectionPassThrough;

void MovementHandlerAgentDirectionPassThrough_UpdateLargeDelta(MovementHandlerAgentDirectionPassThrough*)
{
}
}   // namespace f4m_142548710

// @f4 0x142548710
// AutoRegisterCreator<MovementHandlerAgentDirectionPassThrough,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementHandlerAgentDirectionPassThrough,BSTCreateFactoryMan   bstcreatefactory.h:124
namespace f4m_142548720 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentDirectionPassThrough;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementHandlerAgentDirectionPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentDirectionPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_142548720

// @f4 0x142548760
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementH   bstfactory.h:205
namespace f4m_142548770 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentDirectionPassThrough;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_142548770

// @f4 0x1425487b0
// AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectionPassThrough>::AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectionPassThrough>   movementagent.h:166
namespace f4m_1425487c0 {
// Vtables stored into the object during construction.
extern void* DAT_143034a98;
extern void* DAT_143034ad8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_143034a98;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_143034ad8;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_1425487c0

// @f4 0x142548890
// AutoRegisterCreator<MovementHandlerAgentDirectionPassThrough,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_1425488a0 {
class MovementAgent;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementHandlerAgentDirectionPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentDirectionPassThrough_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1425488a0

// @f4 0x1425488e0
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_1425488f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425488f0

// @f4 0x142548930
// AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectionPassThrough>::`scalar deleting destructor'
namespace f4m_142548940 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142548940

// @f4 0x142548980
// BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough,MovementAgent>::`scalar deleting destructor'
namespace f4m_142548990 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentDirectionPassThrough_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_142548990

// @f4 0x1425489d0
// MovementHandlerAgentDirectionPassThrough::`scalar deleting destructor'
namespace f4m_1425489e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementHandlerAgent_dtor(void*, int);

void* MovementHandlerAgentDirectionPassThrough_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementHandlerAgent_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1425489e0

// @f4 0x142548a30
// BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_142548a40 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentDirectionPassThrough@@6B@
extern const void* const DAT_1430349d8[];
// src: RTTI vtable ??_7MovementHandlerAgentDirectionPassThrough@@6BIMovementHandlerAgent@@@
extern const void* const DAT_143034a50[];

// MovementHandlerAgentDirectionPassThrough (src: RTTI), 0x20 bytes
struct MovementHandlerAgentDirectionPassThrough {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentDirectionPassThrough* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentDirectionPassThrough)
MovementHandlerAgentDirectionPassThrough* CreateMovementHandlerAgentDirectionPassThrough()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentDirectionPassThrough* object = static_cast<MovementHandlerAgentDirectionPassThrough*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(MovementHandlerAgentDirectionPassThrough), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = DAT_1430349d8;
        object->vtableIMovementHandlerAgent = DAT_143034a50;
        return object;
    }
    return 0;
}
}   // namespace f4m_142548a40

// @f4 0x142548aa0
// BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142548ab0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142548ab0
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3e530
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3e540 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3e540

// @f4 0x142b3e550
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3e560 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3e560

// @f4 0x142b3e690
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3e6a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3e6a0

// @f4 0x142b3e6b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3e6c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3e6c0

// @f4 0x142b3e6d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3e6e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3e6e0

// @f4 0x142c03a10
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentDirectionPassThrough''
namespace f4m_142c03a20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594e10;

void destroy_autoRegisterMovementHandlerAgentDirectionPassThrough()
{
    DAT_146594e10 = &DAT_142c69048;
}
}   // namespace f4m_142c03a20

// @f4 0x142c03a20
// `MovementHandlerAgentDirectionPassThrough::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c03a30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c03a30
