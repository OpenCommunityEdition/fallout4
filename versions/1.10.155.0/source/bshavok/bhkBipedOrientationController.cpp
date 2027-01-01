#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141dd5d20
// bhkBipedOrientationController::bhkBipedOrientationController   bhkbipedorientationcontroller.cpp:16
namespace f4m_141dd5d30 {
extern "C" void* DAT_142e42ae8;
extern "C" void* DAT_142e45458;
extern "C" void* DAT_1465434b0;

struct bhkICharOrientationController_141dd5d30 {
    void* vtable;
    uint64_t unk08;
};

extern "C" bhkICharOrientationController_141dd5d30* bhkBipedOrientationController_ctor(bhkICharOrientationController_141dd5d30* self)
{
    self->vtable = &DAT_142e42ae8;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        DAT_1465434b0 = p - 8;
    } else {
        DAT_1465434b0 = nullptr;
    }
    self->vtable = &DAT_142e45458;
    return self;
}
}   // namespace f4m_141dd5d30

// @f4 0x141dd5d70
// bhkBipedOrientationController::~bhkBipedOrientationController   bhkbipedorientationcontroller.cpp:19
namespace f4m_141dd5d80 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_1465434b0;
extern void* DAT_142e45458[];
void bhkICharOrientationController_dtor();

void bhkBipedOrientationController_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e45458;
	DAT_1465434b0 = 0;
	bhkICharOrientationController_dtor();
}
}   // namespace f4m_141dd5d80

// @f4 0x141dd5e20
// bhkBipedOrientationController::UpdateSupportQueryLocationsImpl   bhkbipedorientationcontroller.cpp:141
namespace f4m_141dd5e30 {
class bhkBipedOrientationController;

// src: RTTI (slot 2 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkBipedOrientationController_UpdateSupportQueryLocationsImpl(bhkBipedOrientationController* object)
{
}
}   // namespace f4m_141dd5e30

// @f4 0x141dd5e30
// bhkBipedOrientationController::AddToClosestSupportImpl   bhkbipedorientationcontroller.cpp:147
namespace f4m_141dd5e40 {
class bhkBipedOrientationController;

// src: RTTI (slot 3 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkBipedOrientationController_AddToClosestSupportImpl(bhkBipedOrientationController* object)
{
}
}   // namespace f4m_141dd5e40

// @f4 0x141dd5e40
// bhkBipedOrientationController::AdjustCastBasedOnSupportImpl   bhkbipedorientationcontroller.cpp:157
namespace f4m_141dd5e50 {
// Always returns -1.
int32_t bhkBipedOrientationController_AdjustCastBasedOnSupportImpl()
{
    return -1;
}
}   // namespace f4m_141dd5e50

// @f4 0x141dd5e50
// bhkBipedOrientationController::AdjustMovingBumpedObjectImpl   bhkbipedorientationcontroller.cpp:57
namespace f4m_141dd5e60 {
// src: PC_PDB_2019 0x141dd5e60 (function name, parameter names, the local pos)
// src: PDB 1.10.155 (class, member and virtual slot names and layouts of the stand-in types below); the vector code is
// the Havok 2014.1.0 SDK's hkVector4f (the shared prelude)

class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class bhkWorld;
class CFilter;
struct bhkCharacterControllerCinfo;

// src: PDB 1.10.155 (virtual slots 2 to 51, members OutVelocity and fHeight); the controller's bases and other
// members are not touched here
class bhkCharacterController : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;  // slot 2
    virtual NiNode* IsNode();  // slot 4
    virtual const NiNode* IsNode() const;  // slot 3
    virtual NiSwitchNode* IsSwitchNode();  // slot 5
    virtual BSFadeNode* IsFadeNode();  // slot 6
    virtual BSMultiBoundNode* IsMultiBoundNode();  // slot 7
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual NiTriStrips* IsTriStrips();  // slot 9
    virtual BSTriShape* IsTriShape();  // slot 10
    virtual BSDynamicTriShape* IsDynamicTriShape();  // slot 11
    virtual BSSegmentedTriShape* IsSegmentedTriShape();  // slot 12
    virtual BSSubIndexTriShape* IsSubIndexTriShape();  // slot 13
    virtual NiGeometry* IsNiGeometry();  // slot 14
    virtual NiTriBasedGeom* IsNiTriBasedGeom();  // slot 15
    virtual NiTriShape* IsNiTriShape();  // slot 16
    virtual NiParticles* IsParticlesGeom();  // slot 17
    virtual NiParticleSystem* IsParticleSystem();  // slot 18
    virtual BSLines* IsLinesGeom();  // slot 19
    virtual NiLight* IsLight();  // slot 20
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();  // slot 21
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();  // slot 22
    virtual bhkRigidBody* IsBhkRigidBody() const;  // slot 23
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();  // slot 24
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();  // slot 25
    virtual NiObject* CreateClone(NiCloningProcess&);  // slot 26
    virtual void LoadBinary(NiStream&);  // slot 27
    virtual void LinkObject(NiStream&);  // slot 28
    virtual bool RegisterStreamables(NiStream&);  // slot 29
    virtual void SaveBinary(NiStream&);  // slot 30
    virtual bool IsEqual(NiObject*);  // slot 31
    virtual void ProcessClone(NiCloningProcess&);  // slot 32
    virtual void PostLinkObject(NiStream&);  // slot 33
    virtual bool StreamCanSkip();  // slot 34
    virtual const NiRTTI* GetStreamableRTTI() const;  // slot 35
    virtual unsigned int GetBlockAllocationSize() const;  // slot 36
    virtual NiObjectGroup* GetGroup() const;  // slot 37
    virtual void SetGroup(NiObjectGroup*);  // slot 38
    virtual NiControllerManager* IsNiControllerManager();  // slot 39
    virtual void SetSceneGraphObject(NiAVObject*);  // slot 40
    virtual void UpdateWorldData(NiUpdateData&);  // slot 41
    virtual void Initialize(void*);  // slot 42
    virtual void Convert(unsigned int, void*);  // slot 43
    virtual void LockMotionImpl();  // slot 44
    virtual void CreateInstance(bhkWorld&);  // slot 45
    virtual void AddToWorld(bhkWorld&);  // slot 46
    virtual void RemoveFromWorld();  // slot 47
    virtual bool SetCollisionFilterInfo(CFilter);  // slot 48
    virtual float GetKeepDistanceImpl() const = 0;  // slot 49
    virtual void InitPhysicsSystemImpl(const bhkCharacterControllerCinfo&) = 0;  // slot 50
    virtual void GetPositionImpl(hkVector4f&, bool) const = 0;  // slot 51

    unsigned char unknown010[0x150];
    hkVector4f OutVelocity;
    unsigned char unknown170[0x204];
    float fHeight;
    unsigned char unknown378[0xD8];
};

// src: PDB 1.10.155 (class, the virtual AdjustMovingBumpedObjectImpl)
class bhkBipedOrientationController
{
private:
    virtual void AdjustMovingBumpedObjectImpl(bhkCharacterController& arCharCon, const hkVector4f& arPosC,
                                              float afImpulseMag, hkVector4f& arImpulse);
};

// a bumped object whose contact point lies more than nine tenths of the character's height above the character's
// position is pushed along the character's own direction of motion, with the impulse's magnitude
void bhkBipedOrientationController::AdjustMovingBumpedObjectImpl(bhkCharacterController& arCharCon,
                                                                 const hkVector4f& arPosC, float afImpulseMag,
                                                                 hkVector4f& arImpulse)
{
    hkVector4f pos;
    arCharCon.GetPositionImpl(pos, true);

    hkVector4f offset;
    offset.setSub(arPosC, pos);
    if (offset.getComponent<2>().getReal() > arCharCon.fHeight * 0.9f)
    {
        hkVector4f direction = arCharCon.OutVelocity;
        direction.normalize<3>();
        arImpulse.setMul(direction, afImpulseMag);
    }
}
}   // namespace f4m_141dd5e60

// @f4 0x141dd5f20
// bhkBipedOrientationController::ApplyRotationForBumpedCharacterImpl   bhkbipedorientationcontroller.cpp:168
namespace f4m_141dd5f30 {
class bhkBipedOrientationController;

// src: RTTI (slot 6 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkBipedOrientationController_ApplyRotationForBumpedCharacterImpl(bhkBipedOrientationController* object)
{
}
}   // namespace f4m_141dd5f30

// @f4 0x141dd5f30
// bhkBipedOrientationController::IsContactPointTooHighImpl   bhkbipedorientationcontroller.cpp:181
namespace f4m_141dd5f40 {
class bhkBipedOrientationController;

bool bhkBipedOrientationController_IsContactPointTooHighImpl(const bhkBipedOrientationController*)
{
    return true;
}
}   // namespace f4m_141dd5f40

// @f4 0x141dd60e0
// bhkBipedOrientationController::ResetSupportImpl   bhkbipedorientationcontroller.cpp:135
namespace f4m_141dd60f0 {
class bhkBipedOrientationController;

// src: RTTI (slot 9 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkBipedOrientationController_ResetSupportImpl(bhkBipedOrientationController* object)
{
}
}   // namespace f4m_141dd60f0

// @f4 0x141dd60f0
// bhkBipedOrientationController::IsReleasableImpl   bhkbipedorientationcontroller.cpp:130
namespace f4m_141dd6100 {
class bhkBipedOrientationController;

bool bhkBipedOrientationController_IsReleasableImpl(const bhkBipedOrientationController*)
{
    return false;
}
}   // namespace f4m_141dd6100

// @f4 0x141dd6100
// BSTSingletonSDM<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer>   bstsingleton.h:173
namespace f4m_141dd6110 {
struct Head_141dd6110 {
    char bytes[0x8];
};

struct Interface_141dd6110 {
    void* vtable;
};

struct Instance_141dd6110 : public Head_141dd6110, public Interface_141dd6110 {
};

extern Instance_141dd6110* DAT_1465434b0;  // the current instance

// Records the full object behind the interface pointer as the current instance (null for null) and returns the
// interface pointer.
Interface_141dd6110* BSTSingletonSDM_ctor(Interface_141dd6110* object)
{
    DAT_1465434b0 = static_cast<Instance_141dd6110*>(object);
    return object;
}
}   // namespace f4m_141dd6110

// @f4 0x141dd6130
// BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController> > >::BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController,BSTSingl   bstsingleton.h:85
namespace f4m_141dd6140 {
struct Head_141dd6110 {
    char bytes[0x8];
};

struct Interface_141dd6110 {
    void* vtable;
};

struct Instance_141dd6110 : public Head_141dd6110, public Interface_141dd6110 {
};

extern Instance_141dd6110* DAT_1465434b0;  // the current instance

// Records the full object behind the interface pointer as the current instance (null for null) and returns the
// interface pointer.
Interface_141dd6110* BSTSingletonSDMBase_ctor(Interface_141dd6110* object)
{
    DAT_1465434b0 = static_cast<Instance_141dd6110*>(object);
    return object;
}
}   // namespace f4m_141dd6140

// @f4 0x141dd6160
// BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>::BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>   bstsingleton.h:209
namespace f4m_141dd6170 {
void* BSTSingletonSDMOpStaticBuffer_ctor(void* value)
{
    return value;
}
}   // namespace f4m_141dd6170

// @f4 0x141dd6170
// bhkICharOrientationController::bhkICharOrientationController   bhkicharorientationcontroller.h:62
namespace f4m_141dd6180 {
struct DispatchObject141dd6180 { const void* dispatch; };
extern const char DAT_142e42ae8[];

DispatchObject141dd6180* bhkICharOrientationController_ctor(DispatchObject141dd6180* self)
{
    self->dispatch = DAT_142e42ae8;
    return self;
}
}   // namespace f4m_141dd6180

// @f4 0x141dd6180
// BSTSingletonSDM<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer>   bstsingleton.h:179
namespace f4m_141dd6190 {
extern void* DAT_1465434b0;

void BSTSingletonSDM_dtor()
{
    DAT_1465434b0 = 0;
}
}   // namespace f4m_141dd6190

// @f4 0x141dd6190
// BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController> > >::~BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController,BSTSing   bstsingleton.h:92
namespace f4m_141dd61a0 {
extern void* DAT_1465434b0;

void BSTSingletonSDMBase_dtor()
{
    DAT_1465434b0 = 0;
}
}   // namespace f4m_141dd61a0

// @f4 0x141dd61a0
// BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>::~BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>   bstsingleton.h:210
namespace f4m_141dd61b0 {
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_dtor()
{
}
}   // namespace f4m_141dd61b0

// @f4 0x141dd61b0
// bhkBipedOrientationController::`scalar deleting destructor'
namespace f4m_141dd61c0 {
extern void* DAT_1465434b0;
extern const void* const DAT_142e45458[];
void bhkICharOrientationController_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI bhkBipedOrientationController; REASONED; destroys the object and conditionally releases its storage.
void* DeletebhkBipedOrientationController(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e45458;
    DAT_1465434b0 = nullptr;
    bhkICharOrientationController_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141dd61c0
