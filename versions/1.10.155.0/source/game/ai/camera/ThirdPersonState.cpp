#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <float.h>
#include "Setting.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <atomic>

// @f4 0x141250990
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1412509a0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1412509a0

// @f4 0x1412509b0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1412509c0 {
extern char BSTSmartPointerPrivate_IfHelperDummy[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool lambda_3763db3e_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = value2 == 0 ? 0 : BSTSmartPointerPrivate_IfHelperDummy;
    char* value4 = *reinterpret_cast<char**>(arg1);
    char* value5 = value4 == 0 ? 0 : BSTSmartPointerPrivate_IfHelperDummy;
    if (value5 == value3) {
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<char**>(value6) = arg1;
    }
    char* value8 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value9 = *reinterpret_cast<char**>(value8);
    bool value10 = value9 == 0;
    return value10;
}
}   // namespace f4m_1412509c0

// @f4 0x1412509f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_141250a00 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141250a00

// @f4 0x141250a00
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141250a10 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141250a10

// @f4 0x141250a50
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141250a60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141250a60

// @f4 0x141250aa0
// ThirdPersonState::ThirdPersonState   thirdpersonstate.cpp:167
namespace f4m_141250ab0 {
struct TESCamera;

struct NiQuaternion {
    float w;
    float x;
    float y;
    float z;
};

struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    void Set(float xVal, float yVal, float zVal) {
        x = xVal;
        y = yVal;
        z = zVal;
    }
};

struct NiPoint2 {
    float x;
    float y;
};

struct BSFixedString;
extern "C" BSFixedString* BSFixedString_ctor(BSFixedString* str);

struct BSFixedString {
    const char* data;

    BSFixedString() {
        BSFixedString_ctor(this);
    }
};

extern "C" const NiQuaternion NiQuaternion_IDENTITY;
extern "C" const NiPoint3 NiPoint3_ZERO;
extern "C" const NiPoint2 NiPoint2_ZERO;
extern "C" float DAT_143805208;
extern "C" float DAT_143805220;

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

class BSInputEventUser {
public:
    BSInputEventUser() : inputEventHandlingEnabled(true) {}
    virtual ~BSInputEventUser() {}

    bool inputEventHandlingEnabled;
};

class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser {
public:
    TESCameraState(TESCamera* cameraPtr, uint32_t stateId)
        : camera(cameraPtr), id(stateId) {}

    TESCamera* camera;
    uint32_t id;
};

// ThirdPersonState::ThirdPersonState  // src: RTTI
class ThirdPersonState : public TESCameraState {
public:
    ThirdPersonState(TESCamera* cameraPtr, uint32_t stateId);

    NiQuaternion rotation;
    NiQuaternion prevRotation;
    NiPoint3 translation;
    NiPoint3 targetPos;
    NiPoint3 overShoulderOffset;
    NiPoint3 posOffsetExpected;
    NiPoint3 posOffsetActual;
    NiPoint3 targetOffset;
    NiPoint3 dampedPos;
    NiPoint3 shoulderOffset;
    NiPoint3 cameraVelocity;
    NiPoint3 lookOffset;
    NiPoint2 freeRotation;
    BSFixedString animatedBoneName;
    void* thirdPersonNode;
    void* cameraNode;
    void* collisionNode;
    void* controllerPtr;
    void* boneNode;
    void* targetNode;
    float savedZoom;
    float f104;
    float f108;
    float f10C;
    float f110;
    float f114;
    float f118;
    float f11C;
    float f120;
    float f124;
    bool b128;
    bool b129;
    bool b12A;
    bool b12B;
    bool b12C;
    bool b12D;
    bool b12E;
    bool b12F;
    bool b130;
};

ThirdPersonState::ThirdPersonState(TESCamera* cameraPtr, uint32_t stateId)
    : TESCameraState(cameraPtr, stateId),
      rotation(NiQuaternion_IDENTITY),
      prevRotation(NiQuaternion_IDENTITY),
      translation(NiPoint3_ZERO),
      targetPos(NiPoint3_ZERO),
      posOffsetExpected(NiPoint3_ZERO),
      posOffsetActual(NiPoint3_ZERO),
      targetOffset(NiPoint3_ZERO),
      dampedPos(NiPoint3_ZERO),
      shoulderOffset(NiPoint3_ZERO),
      cameraVelocity(NiPoint3_ZERO),
      lookOffset(NiPoint3_ZERO),
      freeRotation(NiPoint2_ZERO),
      animatedBoneName(),
      thirdPersonNode(nullptr),
      cameraNode(nullptr),
      collisionNode(nullptr),
      controllerPtr(nullptr),
      boneNode(nullptr),
      targetNode(nullptr),
      savedZoom(0.0f),
      f104(FLT_MAX),
      f108(FLT_MAX),
      f10C(FLT_MAX),
      f110(FLT_MAX),
      f114(0.0f),
      f118(0.0f),
      f11C(1.0f),
      f120(0.0f),
      f124(0.0f),
      b128(true),
      b129(false),
      b12A(false),
      b12B(false),
      b12C(false),
      b12D(true),
      b12E(false),
      b12F(false),
      b130(false) {
    overShoulderOffset.Set(DAT_143805208, 0.0f, DAT_143805220);
}
}   // namespace f4m_141250ab0

// @f4 0x141251cb0
// ThirdPersonState::GetRotation   thirdpersonstate.cpp:975
namespace f4m_141251cc0 {
// src: REASONED copies the observed fields in order.
void CopyDword28To0And2CTo4And30To8And34ToC(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[10];
    dest[1] = src[11];
    dest[2] = src[12];
    dest[3] = src[13];
}
}   // namespace f4m_141251cc0

// @f4 0x141251cd0
// ThirdPersonState::GetTranslation   thirdpersonstate.cpp:983
namespace f4m_141251ce0 {
// src: REASONED copies the observed fields in order.
void CopyDword48To0And4CTo4And50To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[18];
    dest[1] = src[19];
    dest[2] = src[20];
}
}   // namespace f4m_141251ce0

// @f4 0x141251cf0
// ThirdPersonState::Init3D   thirdpersonstate.cpp:991
namespace f4m_141251d00 {
struct Owner_141251d00
{
    uint8_t unk000[0xd0];
    void* unkD0;
    void* unkD8;
};

struct VTableObj_141251d00
{
    virtual void* unk00() = 0;
    virtual void* unk08() = 0;
    virtual void* unk10() = 0;
    virtual void* unk18() = 0;
    virtual void* unk20() = 0;
};

extern void* pPlayer;
extern uint8_t FixedStrings_strCameraControlNode;

void* ActorUtils_GetBodyPart3D(void* allocator, void* arg, uint32_t* local, uint32_t zero);
VTableObj_141251d00* BSUtilities_GetObjectByName(void* arg, void* data, bool flag1, bool flag2);

void ThirdPersonState_Init3D(Owner_141251d00* owner, void* arg)
{
    uint32_t local = 0x15;
    void* created = ActorUtils_GetBodyPart3D(pPlayer, arg, &local, 0);
    owner->unkD0 = created;

    bool enabled = true;
    VTableObj_141251d00* found = BSUtilities_GetObjectByName(arg, &FixedStrings_strCameraControlNode, enabled, enabled);
    if (found != 0)
        owner->unkD8 = found->unk20();
    else
        owner->unkD8 = 0;
}
}   // namespace f4m_141251d00

// @f4 0x141251d80
// ThirdPersonState::InitTransition   thirdpersonstate.cpp:237
namespace f4m_141251d90 {
extern float DAT_143805130;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ThirdPersonState_InitTransition(char* arg0, uint8_t arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x60));
    *reinterpret_cast<uint32_t*>((arg0 + 0x6C)) = value1;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x64));
    *reinterpret_cast<uint32_t*>((arg0 + 0x70)) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x68));
    *reinterpret_cast<uint32_t*>((arg0 + 0x74)) = value3;
    uint32_t value4 = *reinterpret_cast<uint32_t*>((arg0 + 0xFC));
    *reinterpret_cast<uint32_t*>((arg0 + 0xE8)) = value4;
    float value5 = DAT_143805130;
    *reinterpret_cast<float*>((arg0 + 0xEC)) = value5;
    if (arg1 == 0) {
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 + 0xEC));
        *reinterpret_cast<uint32_t*>((arg0 + 0xE8)) = value6;
    }
}
}   // namespace f4m_141251d90

// @f4 0x141251dd0
// ThirdPersonState::ProcessWeaponDrawnChange   thirdpersonstate.cpp:1226
namespace f4m_141251de0 {
class BGSEquipIndex { public: uint32_t index; };
struct TBO_InstanceData { virtual ~TBO_InstanceData(); volatile long refCount; };
class TESObjectWEAP { public: uint8_t pad00[0x2cf]; uint8_t animType; };

template <class T>
class BGSObjectInstanceT {
public:
    T* object;
    TBO_InstanceData* instanceData;
    ~BGSObjectInstanceT() {
        TBO_InstanceData* p = instanceData;
        if (p && _InterlockedDecrement(&p->refCount) == 0) delete p;
    }
};

class Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex idx) const;
};

extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern Actor* pPlayer;
extern Setting fOverShoulderPosX_G;
extern Setting fOverShoulderPosZ_G;
extern Setting fOverShoulderCombatPosX_G;
extern Setting fOverShoulderCombatPosZ_G;
extern Setting fOverShoulderCombatAddY_G;
extern Setting fOverShoulderMeleeCombatPosX_G;
extern Setting fOverShoulderMeleeCombatPosZ_G;
extern Setting fOverShoulderMeleeCombatAddY_G;struct NiPoint3 {
    float x; float y; float z;
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
class ThirdPersonState {
public:
    virtual void ProcessWeaponDrawnChange(bool abDrawn);
    uint8_t pad08[0x58];
    NiPoint3 TargetShoulderOffset;
};
// src: PC_PDB_2019 0x141251de0
void ThirdPersonState::ProcessWeaponDrawnChange(bool abDrawn) {
    if (abDrawn) {
        BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        TESObjectWEAP* weap = weapon.object;
        if (weap && weap->animType >= 7 && weap->animType <= 9) {
            TargetShoulderOffset = NiPoint3(fOverShoulderCombatPosX_G.uValue.f, fOverShoulderCombatAddY_G.uValue.f, fOverShoulderCombatPosZ_G.uValue.f);
        } else {
            TargetShoulderOffset = NiPoint3(fOverShoulderMeleeCombatPosX_G.uValue.f, fOverShoulderMeleeCombatAddY_G.uValue.f, fOverShoulderMeleeCombatPosZ_G.uValue.f);
        }
    } else {
        TargetShoulderOffset = NiPoint3(fOverShoulderPosX_G.uValue.f, 0.0f, fOverShoulderPosZ_G.uValue.f);
    }
}
}   // namespace f4m_141251de0

// @f4 0x141251ea0
// ThirdPersonState::UpdateTranslation   thirdpersonstate.cpp:463
namespace f4m_141251eb0 {
struct NiQuaternion
{
    float w;
    float x;
    float y;
    float z;
    void NiQuaternion_ToRotation(struct NiMatrix3& rotation) const;
};

struct NiMatrix3
{
    float entry[3][4];
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class RotationController
{
public:
    virtual ~RotationController();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void GetRotation(NiQuaternion& rotation);

    void ThirdPersonState_UpdateTranslation();
    void ThirdPersonState_UpdateTranslation_2(const NiMatrix3& rotation, bool immediate);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    NiPoint3 angularVelocity;
};

void RotationController::ThirdPersonState_UpdateTranslation()
{
    NiQuaternion rotation;
    GetRotation(rotation);
    NiMatrix3 matrix;
    rotation.NiQuaternion_ToRotation(matrix);
    angularVelocity.x = NiPoint3_ZERO;
    angularVelocity.y = DAT_145c08da4;
    angularVelocity.z = DAT_145c08da8;
    ThirdPersonState_UpdateTranslation_2(matrix, false);
}
}   // namespace f4m_141251eb0

// @f4 0x141251f10
// ThirdPersonState::GetShoulderOffset   thirdpersonstate.cpp:896
namespace f4m_141251f20 {
// src: PC_PDB_2019 0x141251f20 (ThirdPersonState::GetShoulderOffset, Game/AI/Camera/ThirdPersonState.cpp)
// Rotates the current shoulder offset by the camera rotation; abIgnoreY drops the forward component first.

// src: modding community (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator=(const NiPoint3& rkPt) { x = rkPt.x; y = rkPt.y; z = rkPt.z; return *this; }

    float x;
    float y;
    float z;
};

// src: modding community (NiMatrix3, rows padded to four floats in Fallout 4)
class NiMatrix3
{
public:
    float entry[3][4];
};

// v * M: the offset is transformed by the transposed rotation
inline NiPoint3 operator*(const NiPoint3& rkPt, const NiMatrix3& rkMat)
{
    return NiPoint3(rkPt.x * rkMat.entry[0][0] + rkPt.y * rkMat.entry[1][0] + rkPt.z * rkMat.entry[2][0],
                    rkPt.x * rkMat.entry[0][1] + rkPt.y * rkMat.entry[1][1] + rkPt.z * rkMat.entry[2][1],
                    rkPt.x * rkMat.entry[0][2] + rkPt.y * rkMat.entry[1][2] + rkPt.z * rkMat.entry[2][2]);
}

// src: modding community (NiQuaternion)
class NiQuaternion
{
public:
    void ToRotation(NiMatrix3& rkRot) const;

    float w;
    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 (TESCameraState; slot 12 reads the camera rotation)
class TESCameraState
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void GetRotation(NiQuaternion& arRotation);

    char stateData[0x20];   // 08
};

class ThirdPersonState : public TESCameraState
{
public:
    void GetShoulderOffset(NiPoint3& arOffset, bool abIgnoreY);

    NiQuaternion Rotation;                 // 28
    NiQuaternion AnimationRotation;        // 38
    NiPoint3 Translation;                  // 48
    NiPoint3 PreCollisionTranslation;      // 54
    NiPoint3 TargetShoulderOffset;         // 60
    NiPoint3 CurrentShoulderOffset;        // 6C
};

void ThirdPersonState::GetShoulderOffset(NiPoint3& arOffset, bool abIgnoreY)
{
    NiQuaternion rotation;
    GetRotation(rotation);
    NiMatrix3 rotMatrix;
    rotation.ToRotation(rotMatrix);
    if (abIgnoreY)
        arOffset = NiPoint3(CurrentShoulderOffset.x, 0.0f, CurrentShoulderOffset.z) * rotMatrix;
    else
        arOffset = CurrentShoulderOffset * rotMatrix;
}
}   // namespace f4m_141251f20

// @f4 0x141252080
// ThirdPersonState::GetRootOffset   thirdpersonstate.cpp:912
namespace f4m_141252090 {
struct Record_141252090 { unsigned char unknown[0x90]; unsigned values[3]; };

void ThirdPersonState_GetRootOffset(const Record_141252090* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_141252090

// @f4 0x1412520b0
// ThirdPersonState::GetFreeRotationMode   thirdpersonstate.cpp:228
namespace f4m_1412520c0 {
// Whether the third-person camera rotates freely: in animator mode, with free rotation enabled, or while the player toggles the point of view.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// PlayerControlsData after CommonLibF4 PlayerControls.h (the members before togglePOV as one block).
struct PlayerControlsData
{
    unsigned char unknown00[0x46];
    bool togglePOV;   // 46
};

// src: RTTI (PlayerControls); data after CommonLibF4 PlayerControls.h
class PlayerControls
{
public:
    virtual ~PlayerControls();

    unsigned char unknown008[0x3C];
    PlayerControlsData data;   // 044
};

extern PlayerControls* DAT_1459da218;   // PlayerControls::singleton (src: CommonLibF4 PlayerControls.h id 544871; F4SE GameInput.cpp)

// src: RTTI (ThirdPersonState); members after CommonLibF4 TESCamera.h
class ThirdPersonState
{
public:
    virtual ~ThirdPersonState();
    bool ThirdPersonState_GetFreeRotationMode() const;   // ThirdPersonState's GetFreeRotationMode (src: CommonLibF4 TESCamera.h, slot 12)

    unsigned char unknown008[0x120];
    bool freeRotationEnabled;   // 128
    bool zoomingInto1st;        // 129
    bool show3rdPersonModel;    // 12A
    bool preserveRotation;      // 12B
    bool animatorMode;          // 12C
};

bool ThirdPersonState::ThirdPersonState_GetFreeRotationMode() const
{
    return animatorMode || freeRotationEnabled || DAT_1459da218->data.togglePOV;
}
}   // namespace f4m_1412520c0

// @f4 0x1412520e0
// ThirdPersonState::SetFreeRotationMode   thirdpersonstate.cpp:1004
namespace f4m_1412520f0 {
class Actor;

struct RefBase {            // BSHandleRefObject-like at Actor+0x20
    virtual void r0() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
    __forceinline void DecRefCount() throw() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class Actor {
public:
    virtual void s0() throw();
    virtual void s1() throw();
    virtual void s2() throw();
    virtual void s3() throw();
    virtual void s4() throw();
    virtual void s5() throw();
    virtual void s6() throw();
    virtual void s7() throw();
    virtual void s8() throw();
    virtual void s9() throw();
    virtual void s10() throw();
    virtual void s11() throw();
    virtual void s12() throw();
    virtual void s13() throw();
    virtual void s14() throw();
    virtual void s15() throw();
    virtual void s16() throw();
    virtual void s17() throw();
    virtual void s18() throw();
    virtual void s19() throw();
    virtual void s20() throw();
    virtual void s21() throw();
    virtual void s22() throw();
    virtual void s23() throw();
    virtual void s24() throw();
    virtual void s25() throw();
    virtual void s26() throw();
    virtual void s27() throw();
    virtual void s28() throw();
    virtual void s29() throw();
    virtual void s30() throw();
    virtual void s31() throw();
    virtual void s32() throw();
    virtual void s33() throw();
    virtual void s34() throw();
    virtual void s35() throw();
    virtual void s36() throw();
    virtual void s37() throw();
    virtual void s38() throw();
    virtual void s39() throw();
    virtual void s40() throw();
    virtual void s41() throw();
    virtual void s42() throw();
    virtual void s43() throw();
    virtual void s44() throw();
    virtual void s45() throw();
    virtual void s46() throw();
    virtual void s47() throw();
    virtual void s48() throw();
    virtual void s49() throw();
    virtual void s50() throw();
    virtual void s51() throw();
    virtual void s52() throw();
    virtual void s53() throw();
    virtual void s54() throw();
    virtual void s55() throw();
    virtual void s56() throw();
    virtual void s57() throw();
    virtual void s58() throw();
    virtual void s59() throw();
    virtual void s60() throw();
    virtual void s61() throw();
    virtual void s62() throw();
    virtual void s63() throw();
    virtual void s64() throw();
    virtual void s65() throw();
    virtual void s66() throw();
    virtual void s67() throw();
    virtual void s68() throw();
    virtual void s69() throw();
    virtual void s70() throw();
    virtual void s71() throw();
    virtual void s72() throw();
    virtual void s73() throw();
    virtual void s74() throw();
    virtual void s75() throw();
    virtual void s76() throw();
    virtual void s77() throw();
    virtual void s78() throw();
    virtual void s79() throw();
    virtual void s80() throw();
    virtual void s81() throw();
    virtual void s82() throw();
    virtual void s83() throw();
    virtual void s84() throw();
    virtual void s85() throw();
    virtual void s86() throw();
    virtual void s87() throw();
    virtual void s88() throw();
    virtual void s89() throw();
    virtual void s90() throw();
    virtual void s91() throw();
    virtual void s92() throw();
    virtual void s93() throw();
    virtual void s94() throw();
    virtual void s95() throw();
    virtual void s96() throw();
    virtual void s97() throw();
    virtual void s98() throw();
    virtual void s99() throw();
    virtual void s100() throw();
    virtual void s101() throw();
    virtual void s102() throw();
    virtual void s103() throw();
    virtual void s104() throw();
    virtual void s105() throw();
    virtual void s106() throw();
    virtual void s107() throw();
    virtual void s108() throw();
    virtual void s109() throw();
    virtual void s110() throw();
    virtual void s111() throw();
    virtual void s112() throw();
    virtual void s113() throw();
    virtual void s114() throw();
    virtual void s115() throw();
    virtual void s116() throw();
    virtual void s117() throw();
    virtual void s118() throw();
    virtual void s119() throw();
    virtual void s120() throw();
    virtual void s121() throw();
    virtual void s122() throw();
    virtual void s123() throw();
    virtual void s124() throw();
    virtual void s125() throw();
    virtual void s126() throw();
    virtual void s127() throw();
    virtual void s128() throw();
    virtual void s129() throw();
    virtual void s130() throw();
    virtual void s131() throw();
    virtual void s132() throw();
    virtual void s133() throw();
    virtual void s134() throw();
    virtual void s135() throw();
    virtual void s136() throw();
    virtual void s137() throw();
    virtual void s138() throw();
    virtual void s139() throw();
    virtual void s140() throw();
    virtual void s141() throw();
    virtual void s142() throw();
    virtual void s143() throw();
    virtual void s144() throw();
    virtual void s145() throw();
    virtual void s146() throw();
    virtual void s147() throw();
    virtual void s148() throw();
    virtual void s149() throw();
    virtual void s150() throw();
    virtual void s151() throw();
    virtual void s152() throw();
    virtual void s153() throw();
    virtual void s154() throw();
    virtual void s155() throw();
    virtual void s156() throw();
    virtual void s157() throw();
    virtual void s158() throw();
    virtual void s159() throw();
    virtual void s160() throw();
    virtual void s161() throw();
    virtual void s162() throw();
    virtual void s163() throw();
    virtual void s164() throw();
    virtual void s165() throw();
    virtual void s166() throw();
    virtual void s167() throw();
    virtual void s168() throw();
    virtual void s169() throw();
    virtual void s170() throw();
    virtual void s171() throw();
    virtual void s172() throw();
    virtual void s173() throw();
    virtual void s174() throw();
    virtual void s175() throw();
    virtual void s176() throw();
    virtual void s177() throw();
    virtual void s178() throw();
    virtual void s179() throw();
    virtual void s180() throw();
    virtual void s181() throw();
    virtual void s182() throw();
    virtual void s183() throw();
    virtual void s184() throw();
    virtual void s185() throw();
    virtual void s186() throw();
    virtual void s187() throw();
    virtual void s188() throw();
    virtual void s189() throw();
    virtual void s190() throw();
    virtual void s191() throw();
    virtual void s192() throw();
    virtual void s193() throw();
    virtual void s194() throw();
    virtual void s195() throw();
    virtual void s196() throw();
    virtual void s197() throw();
    virtual void s198() throw();
    virtual float GetYaw199() throw();
    virtual void s200() throw();
    virtual void s201() throw();
    virtual void s202() throw();
    virtual void s203() throw();
    virtual void s204() throw();
    virtual void s205() throw();
    virtual void s206() throw();
    virtual void s207() throw();
    virtual void s208() throw();
    virtual void s209() throw();
    virtual void s210() throw();
    virtual void s211() throw();
    virtual void s212() throw();
    virtual void s213() throw();
    virtual void s214() throw();
    virtual void s215() throw();
    virtual void s216() throw();
    virtual void s217() throw();
    virtual void s218() throw();
    virtual void s219() throw();
    virtual void s220() throw();
    virtual void s221() throw();
    virtual void s222() throw();
    virtual void s223() throw();
    virtual void s224() throw();
    virtual void s225() throw();
    virtual void s226() throw();
    virtual void s227() throw();
    virtual void s228() throw();
    virtual void s229() throw();
    virtual void s230() throw();
    virtual void s231() throw();
    virtual void s232() throw();
    virtual void s233() throw();
    virtual void s234() throw();
    virtual void s235() throw();
    virtual void s236() throw();
    virtual void s237() throw();
    virtual void s238() throw();
    virtual void s239() throw();
    virtual void s240() throw();
    virtual void s241() throw();
    virtual void s242() throw();
    virtual void s243() throw();
    virtual void s244() throw();
    virtual void s245() throw();
    virtual void s246() throw();
    virtual void s247() throw();
    virtual void s248() throw();
    virtual void s249() throw();
    virtual void s250() throw();
    virtual void s251() throw();
    virtual void s252() throw();
    virtual void s253() throw();
    virtual void s254() throw();
    virtual void s255() throw();
    virtual void s256() throw();
    virtual void s257() throw();
    virtual void s258() throw();
    virtual void s259() throw();
    virtual void s260() throw();
    virtual void s261() throw();
    virtual void s262() throw();
    virtual void s263() throw();
    virtual void s264() throw();
    virtual void s265() throw();
    virtual void s266() throw();
    virtual void s267() throw();
    virtual void s268() throw();
    virtual void s269() throw();
    virtual void s270() throw();
    virtual void s271() throw();
    virtual void s272() throw();
    virtual void s273() throw();
    virtual void s274() throw();
    virtual void s275() throw();
    virtual void s276() throw();
    virtual bool Check277() throw();
    char pad8[0x18];
    RefBase ref;            // +0x20
    char pad30[0x100];
    unsigned int flags130;  // +0x130
};

template<class T> class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() throw() : m_pObject(0) {}
    __forceinline ~NiPointer() throw() { if (m_pObject) m_pObject->ref.DecRefCount(); }
    __forceinline T* operator->() const throw() { return m_pObject; }
    __forceinline operator T*() const throw() { return m_pObject; }
};

struct NiPoint2 { float x, y; };

struct CamSub { char pad[0x20]; unsigned int uiState; };

class TESCamera {
public:
    char pad[0x28];
    CamSub* pSub;   // +0x28
    __forceinline bool InVanity() const throw() { return pSub ? pSub->uiState >= 8 : false; }
    bool PlayerCamera_GetCameraTarget(NiPointer<Actor>& rTarget) throw();   // PlayerCamera_GetCameraTarget
};

struct UIGlobal { char pad[0x8a]; bool b8a; };

extern void* DAT_1458ceb28;
extern UIGlobal* DAT_1459da218;
extern Actor* TESObjectREFR_pPlayerRefr;
extern NiPoint2 NiPoint2_ZERO;

__declspec(noalias) bool Actor_UseScreenSpaceMovement(Actor*) throw();
float Actor_GetDesiredSpeed(Actor*) throw();
__declspec(noalias) bool PlayerCamera_QCameraEquals(void*, int) throw();
void Actor_ModHeading(Actor*, float) throw();
void Actor_ModLooking(Actor*, float) throw();

class ThirdPersonState {
public:
    virtual ~ThirdPersonState();
    char pad8[0x10];
    TESCamera* rCamera;          // +0x18
    char pad20[0xa0];
    NiPoint2 FreeRotation;       // +0xc0
    char padc8[0x60];
    bool bFreeRotationEnabled;   // +0x128
    bool bZoomingInto1st;
    bool bShow3rdPersonModel;
    bool bPreserveRotation;
    bool bAnimatorMode;          // +0x12c
    bool bApplyOffsets;
    bool bTogglePOVPressRegistered;
    bool bWasUsingScreenSpaceLastFrame; // +0x12f
    void ThirdPersonState_SetFreeRotationMode(bool abCameraEnable, bool abModifyRotation) throw();
};

void ThirdPersonState::ThirdPersonState_SetFreeRotationMode(bool abCameraEnable, bool abModifyRotation) throw()
{
    NiPointer<Actor> sptarget;
    if (rCamera->PlayerCamera_GetCameraTarget(sptarget)) {
        bool bVanity = Actor_UseScreenSpaceMovement(sptarget) && rCamera->InVanity();
        bool bMoving = Actor_GetDesiredSpeed(sptarget) > 0.0f || (sptarget->flags130 & 0x1e0000) == 0x100000;
        bool bEnable = (abCameraEnable && (!bMoving || bVanity)) || sptarget->Check277();
        bEnable = PlayerCamera_QCameraEquals(DAT_1458ceb28, 12) ? true : bEnable;
        if (bFreeRotationEnabled != bEnable && !DAT_1459da218->b8a && !bAnimatorMode) {
            if (abModifyRotation && !bWasUsingScreenSpaceLastFrame && (bMoving || !abCameraEnable) && sptarget == TESObjectREFR_pPlayerRefr) {
                Actor_ModHeading(sptarget, FreeRotation.x);
                Actor_ModLooking(sptarget, -FreeRotation.y);
            }
            if (bVanity) {
                FreeRotation.x = sptarget->GetYaw199();
            } else {
                FreeRotation = NiPoint2_ZERO;
            }
            bFreeRotationEnabled = bEnable;
        }
        bWasUsingScreenSpaceLastFrame = bVanity;
    }
}
}   // namespace f4m_1412520f0

// @f4 0x1412522f0
// ThirdPersonState::ShouldHandleEvent   thirdpersonstate.cpp:1048
namespace f4m_141252300 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

extern int DAT_145a59228;
extern int DAT_145a673a8;
extern void* DAT_145a59220;
extern void* DAT_145a673a0;
Object3* UserEvents_QZoomOut(void*);
unsigned char lambda_e67d1fa2_op_call(void*);
void* BSFixedString_ctor_2(void*, const char*);
void* atexit_f(void (*)());
void QTogglePOV_2_destroy_TogglePOVStr();
void QZoomIn_2_destroy_ZoomInStr();

bool ThirdPersonState_ShouldHandleEvent(void* apArg1, Object* apArg2)
{
    int tmp;
    if ((DAT_145a59228 & 1) == 0)
    {
        DAT_145a59228 = DAT_145a59228 | 1;
        BSFixedString_ctor_2(&DAT_145a59220, "TogglePOV");
        atexit_f(QTogglePOV_2_destroy_TogglePOVStr);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 != (void*)DAT_145a59220)
    {
        if ((DAT_145a673a8 & 1) == 0)
        {
            DAT_145a673a8 = DAT_145a673a8 | 1;
            BSFixedString_ctor_2(&DAT_145a673a0, "ZoomIn");
            atexit_f(QZoomIn_2_destroy_ZoomInStr);
        }
        Object2* result6 = (Object2*)apArg2->vf2();
        if ((void*)result6->m0 != (void*)DAT_145a673a0)
        {
            Object3* result7 = (Object3*)UserEvents_QZoomOut(DAT_145a673a0);
            Object2* result8 = (Object2*)apArg2->vf2();
            if ((void*)result8->m0 != (void*)result7->m0)
            {
                goto tail_p2;
            }
        }
    }
    unsigned char result9 = lambda_e67d1fa2_op_call(&tmp);
    if (result9 == 0)
    {
        return true;
    }
    tail_p2:
    return false;
}
}   // namespace f4m_141252300

// @f4 0x141252700
// ThirdPersonState::SetAnimatedBone   thirdpersonstate.cpp:1303
namespace f4m_141252710 {
struct Object_141252710 {
    uint64_t unk00;               
    uint64_t unk08;               
};

struct RefObject_141252710 {
    virtual void unk00() = 0;     
    virtual void unk08() = 0;   
    long refCount;                
    Object_141252710 name;   
};

struct Host_141252710 {
    uint8_t unk00[0xc8];          
    void* unkc8;                  
    uint8_t unkd0[0x10];          
    RefObject_141252710* object;  
    uint8_t unke8[0x30];          
    float value118;               
    float value11C;               
};

extern Object_141252710 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern char QEmptyString_2_destroy_empty;
extern const float DAT_142c48d60;
extern const float DAT_142c4b1f0;

void BSFixedString_ctor_2(Object_141252710* name, const char* text);
void atexit_f(void* arg);
void BSFixedString_op_assign(void* target, const Object_141252710* name);

void ThirdPersonState_SetAnimatedBone(Host_141252710* self, RefObject_141252710* incoming, bool flag)
{
    RefObject_141252710* previous = self->object;
    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        self->object = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }

    RefObject_141252710* current = self->object;
    const Object_141252710* name;
    if (current != 0)
    {
        name = &current->name;
    }
    else
    {
        uint32_t initFlags = DAT_1458d4178;
        name = &DAT_1458d4170;
        if ((initFlags & 1) == 0)
        {
            DAT_1458d4178 = initFlags | 1;
            BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty);
        }
    }
    BSFixedString_op_assign(&self->unkc8, name);

    current = self->object;
    float one = DAT_142c48d60;
    self->value11C = (current != 0) ? one : DAT_142c4b1f0;
    if (!flag)
    {
        self->value118 = (current != 0) ? one : 0.0f;
    }
    else if (current != 0)
    {
        self->value118 = 0.0f;
    }
}
}   // namespace f4m_141252710

// @f4 0x141252810
// ThirdPersonState::SaveGame   thirdpersonstate.cpp:1244
namespace f4m_141252820 {
class TESForm;
class NiAVObject;
class NiNode;

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: PC_PDB_2019 (NiPoint2)
struct NiPoint2
{
    float x;
    float y;
};

// src: PC_PDB_2019 (NiQuaternion)
struct NiQuaternion
{
    float w, x, y, z;
};

// src: RTTI (TESCameraState)
class TESCameraState
{
public:
    virtual ~TESCameraState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad08[0x28 - 0x08];
};

// src: PC_PDB_2019 (ThirdPersonState)
class ThirdPersonState : public TESCameraState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    NiQuaternion Rotation;                  // 28
    NiQuaternion AnimationRotation;         // 38
    NiPoint3 Translation;                   // 48
    NiPoint3 PreCollisionTranslation;       // 54
    NiPoint3 TargetShoulderOffset;          // 60
    NiPoint3 CurrentShoulderOffset;         // 6c
    NiPoint3 AnimationTranslation;          // 78
    NiPoint3 LastTranslation;               // 84
    NiPoint3 RootOffset;                    // 90
    NiPoint3 SideOffsetCollisionBlend;      // 9c
    NiPoint3 NearestHit;                    // a8
    NiPoint3 NearestHitDir;                 // b4
    NiPoint2 FreeRotation;                  // c0
    BSFixedString AnimatedBoneName;         // c8
    NiAVObject* p3rdPersonCameraObj;        // d0
    NiNode* p3rdPersonFOVControl;           // d8
    NiAVObject* spAnimatedBone;             // e0
    float fTargetZoomOffset;                // e8
    float fCurrentZoomOffset;               // ec
    float fTargetYaw;                       // f0
    float fCurrentYaw;                      // f4
    float fCameraHeightAdjust;              // f8
    float fSavedZoomOffset;                 // fc
    float fPitchZoomOffset;                 // 100
    float fZoomChange;                      // 104
    NiPoint2 _StartTogglePOVFreeRot;        // 108
    float fCollisionRecoveryFactor;         // 110
    float fSavedCollisionPercent;           // 114
    float fAnimationBlend;                  // 118
    float fAnimationBlendDirection;         // 11c
    float fSearchDistanceBlend;             // 120
    float fSearchLastCameraYaw;             // 124
    bool bFreeRotationEnabled;              // 128
    bool bZoomingInto1st;                   // 129
    bool bShow3rdPersonModel;               // 12a
    bool bPreserveRotation;                 // 12b
    bool bAnimatorMode;                     // 12c
    bool bApplyOffsets;                     // 12d
    bool bTogglePOVPressRegistered;         // 12e
    bool bWasUsingScreenSpaceLastFrame;     // 12f
    bool bIronSights;                       // 130
};

// src: PC_PDB_2019 0x141252820
void ThirdPersonState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(TargetShoulderOffset);
    apSaveGameBuffer->Write(fTargetZoomOffset);
    apSaveGameBuffer->Write(FreeRotation);
    apSaveGameBuffer->Write(bFreeRotationEnabled);
    apSaveGameBuffer->Write(fSavedZoomOffset);
    apSaveGameBuffer->SaveString(AnimatedBoneName.QString(), 0);
    apSaveGameBuffer->Write(bWasUsingScreenSpaceLastFrame);
}
}   // namespace f4m_141252820

// @f4 0x141252990
// ThirdPersonState::LoadGame   thirdpersonstate.cpp:1257
namespace f4m_1412529a0 {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BGSLoadGameBuffer_LoadStringA(uint64_t, uint64_t);

uint64_t ThirdPersonState_LoadGame(uint64_t arg1, uint64_t arg2)
{
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x60, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x60);
    *reinterpret_cast<uint32_t*>(arg1 + 0x6c) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x64);
    *reinterpret_cast<uint32_t*>(arg1 + 0x70) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x68);
    *reinterpret_cast<uint32_t*>(arg1 + 0x74) = value6;
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0xe8, 4, 4);
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg1 + 0xe8);
    *reinterpret_cast<uint32_t*>(arg1 + 0xec) = value9;
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0xc0, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x4), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x128, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0xfc, 4, 4);
    BGSLoadGameBuffer_LoadStringA(arg2, arg1 + 0xc8);
    return BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x12f, 1, 1);
}
}   // namespace f4m_1412529a0

// @f4 0x141252a80
// ThirdPersonState::Revert   thirdpersonstate.cpp:1273
namespace f4m_141252a90 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern int NiQuaternion_IDENTITY;
extern int DAT_143848c04;
extern int DAT_143848c08;
extern int DAT_143848c0c;
extern int DAT_1458d4178;
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char QEmptyString_2_destroy_empty[];
extern unsigned char NiPoint2_ZERO[];

void BSFixedString_ctor_2(void*, const char*);
void BSFixedString_op_assign(void*, void*);
extern "C" int atexit(void (*)());

struct Point3
{
    float x;
    float y;
    float z;
};

struct ShoulderGroup
{
    Point3 target;
    Point3 current;
};

void ThirdPersonState_Revert(__int64 a0)
{
    uint32_t startRot[2];
    uint64_t zero = 0;

    startRot[0] = 0x7f7fffff;
    *(float*)((uint8_t*)a0 + 0x48) = NiPoint3_ZERO;
    startRot[1] = 0x7f7fffff;
    __int64 self = a0;
    *(float*)((uint8_t*)a0 + 0x4c) = DAT_145c08da4;
    *(float*)((uint8_t*)a0 + 0x50) = DAT_145c08da8;

    *(uint32_t*)((uint8_t*)a0 + 0x28) = (uint32_t)NiQuaternion_IDENTITY;
    *(uint32_t*)((uint8_t*)a0 + 0x2c) = (uint32_t)DAT_143848c04;
    *(uint32_t*)((uint8_t*)a0 + 0x30) = (uint32_t)DAT_143848c08;
    *(uint32_t*)((uint8_t*)a0 + 0x34) = (uint32_t)DAT_143848c0c;

    ShoulderGroup* sh = (ShoulderGroup*)((uint8_t*)a0 + 0x60);
    sh->target.x = NiPoint3_ZERO;
    sh->target.y = DAT_145c08da4;
    sh->target.z = DAT_145c08da8;
    ((uint32_t*)&sh->current.x)[0] = ((uint32_t*)&sh->target.x)[0];
    ((uint32_t*)&sh->current.y)[0] = ((uint32_t*)&sh->target.y)[0];
    ((uint32_t*)&sh->current.z)[0] = ((uint32_t*)&sh->target.z)[0];

    uint64_t rotPair = *(uint64_t*)startRot;
    *(uint32_t*)((uint8_t*)a0 + 0x100) = (uint32_t)zero;
    *(uint64_t*)((uint8_t*)a0 + 0xe8) = zero;
    *(uint32_t*)((uint8_t*)a0 + 0x104) = 0x7f7fffff;
    *(uint64_t*)((uint8_t*)a0 + 0x108) = rotPair;

    uint64_t freeRot = *(uint64_t*)NiPoint2_ZERO;
    *(uint32_t*)((uint8_t*)a0 + 0x128) = 1;
    *(uint32_t*)((uint8_t*)a0 + 0xfc) = (uint32_t)zero;
    *(uint64_t*)((uint8_t*)a0 + 0xc0) = freeRot;
    *(uint8_t*)((uint8_t*)a0 + 0x12c) = (uint8_t)zero;

    void* bone = *(void**)((uint8_t*)a0 + 0xe0);
    if (bone)
    {
        *(uint64_t*)((uint8_t*)self + 0xe0) = zero;
        if (_InterlockedDecrement((long*)((uint8_t*)bone + 8)) == 0)
        {
            void** vtable = *(void***)bone;
            ((void (*)())vtable[1])();
        }
    }

    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(DAT_1458d4170, (const char*)DAT_142c4bb83);
        atexit((void (*)())(void*)QEmptyString_2_destroy_empty);
    }

    BSFixedString_op_assign((uint8_t*)self + 0xc8, DAT_1458d4170);

    *(uint32_t*)((uint8_t*)self + 0x38) = (uint32_t)NiQuaternion_IDENTITY;
    *(uint32_t*)((uint8_t*)self + 0x3c) = (uint32_t)DAT_143848c04;
    *(uint32_t*)((uint8_t*)self + 0x40) = (uint32_t)DAT_143848c08;
    *(uint32_t*)((uint8_t*)self + 0x44) = (uint32_t)DAT_143848c0c;
    ((float*)((uint8_t*)self + 0x78))[0] = NiPoint3_ZERO;
    ((float*)((uint8_t*)self + 0x7c))[0] = DAT_145c08da4;
    ((float*)((uint8_t*)self + 0x80))[0] = DAT_145c08da8;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *(uint32_t*)((uint8_t*)self + 0x118) = (uint32_t)zero;
    *(uint32_t*)((uint8_t*)self + 0x11c) = 0x3f800000;
    *(uint8_t*)((uint8_t*)self + 0x12f) = (uint8_t)zero;
    *(uint64_t*)((uint8_t*)self + 0x110) = 0x7f7fffff;
    ((float*)((uint8_t*)self + 0x54))[0] = NiPoint3_ZERO;
    ((float*)((uint8_t*)self + 0x58))[0] = DAT_145c08da4;
    ((float*)((uint8_t*)self + 0x5c))[0] = DAT_145c08da8;
}
}   // namespace f4m_141252a90

// @f4 0x141253580
// ThirdPersonState::HandleLookInput   thirdpersonstate.cpp:1073
namespace f4m_141253590 {
struct HandleBase;
struct HandleMethods {
  void *destructor;
  void (*release)(HandleBase *);
};
struct HandleBase {
  HandleMethods *methods;
  long references;
  void release() {
    if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0)
      methods->release(this);
  }
};
struct CameraActor;
struct ActorMethods {
  void *beforeCameraCheck[277];
  bool (*shouldPivotToFaceCamera)(CameraActor *);
};
struct CameraActor {
  ActorMethods *methods;
  char formState[24];
  HandleBase handle;
};
struct Camera;
extern CameraActor *TESObjectREFR_pPlayerRefr;
extern float DAT_143805190, DAT_143805178, DAT_145b5b6d4, DAT_143792ac0,
    DEG_TO_RAD, DAT_143792aa8, DAT_143805340;
bool PlayerCamera_GetCameraTarget(Camera *, CameraActor **);
bool PlayerCamera_QCameraEquals(Camera *, unsigned);
void BSWrap(float *, float, float);
float Actor_GetLooking(CameraActor *);
void Actor_ModLooking(CameraActor *, float);
struct NiPoint2 {
  float x, y;
  NiPoint2(float a, float b) : x(a), y(b) {}
  NiPoint2 operator*(float factor) const {
    NiPoint2 result(*this);
    result.x *= factor;
    result.y *= factor;
    return result;
  }
  void operator+=(const NiPoint2 &other) {
    x += other.x;
    y += other.y;
  }
};
struct ThirdPersonState {
  char stateHeader[0x18];
  Camera *camera;
  char targetState[0xa0];
  NiPoint2 freeRotation;
  char distanceState[0x38];
  float pitchZoomOffset;
  char interpolation[0x24];
  bool freeRotationEnabled;
  void HandleLookInput(const NiPoint2 &input);
};
// src: ThirdPersonState RTTI slot 21 and public modding headers
void ThirdPersonState::HandleLookInput(const NiPoint2 &input) {
  const float pi = 3.141592654f;
  CameraActor *actor = 0;
  if (PlayerCamera_GetCameraTarget(camera, &actor)) {
    if (freeRotationEnabled) {
      if (actor->methods->shouldPivotToFaceCamera(actor))
        freeRotation.x = 0;
      if (actor == TESObjectREFR_pPlayerRefr) {
        if (PlayerCamera_QCameraEquals(camera, 12)) {
          freeRotation +=
              NiPoint2(input.x, -input.y) * DAT_143805190 * DAT_145b5b6d4;
        } else {
          freeRotation += input * DAT_143805178 * DAT_145b5b6d4;
          BSWrap(&freeRotation.x, -pi, pi);
          float base = Actor_GetLooking(actor);
          float high = base + pi * 0.5f, low = base - pi * 0.5f;
          if (freeRotation.y > high)
            freeRotation.y = high;
          else if (!(freeRotation.y >= low))
            freeRotation.y = low;
          Actor_ModLooking(actor, -freeRotation.y);
          freeRotation.y = 0;
        }
      } else {
        freeRotation +=
            NiPoint2(input.x, -input.y) * DAT_143805178 * DAT_145b5b6d4;
        float high = -(DEG_TO_RAD * DAT_143792ac0),
              low = -(DEG_TO_RAD * DAT_143792aa8);
        if (freeRotation.y > high)
          freeRotation.y = high;
        else if (!(freeRotation.y >= low))
          freeRotation.y = low;
      }
    }
    float pitch = -Actor_GetLooking(actor);
    if (actor != TESObjectREFR_pPlayerRefr)
      pitch = freeRotation.y;
    if (!(pitch >= 0))
      pitchZoomOffset = pitch * (-2.0f / pi) * DAT_143805340;
  }
  if (actor)
    actor->handle.release();
}
}   // namespace f4m_141253590

// @f4 0x1412538d0
// ThirdPersonState::HandleFreeRotationInput   thirdpersonstate.cpp:1135
namespace f4m_1412538e0 {
// ThirdPersonState_HandleFreeRotationInput: applies a look/zoom input to a camera state.

struct Input_1412538e0
{
    float x;
    float y;
};

struct Settings_1412538e0
{
    char pad00[0x8a];
    bool enabled;           // 0x8a
};

struct State_1412538e0
{
    char pad00[0xc0];
    float yaw;              // 0xc0
    char pad0c4[0xe8 - 0xc4];
    float zoom;             // 0xe8
    float lastZoom;         // 0xec
    char pad0f0[0x104 - 0xf0];
    float zoomTravel;       // 0x104

    void ThirdPersonState_HandleFreeRotationInput(const Input_1412538e0* input);
};

extern Settings_1412538e0* DAT_1459da218;
extern bool DAT_14379a678;
extern float DAT_1438051a8;
extern float DAT_143805130;
extern float DAT_143805178;
extern float DAT_145b5b6d4;

void State_1412538e0::ThirdPersonState_HandleFreeRotationInput(const Input_1412538e0* input)
{
    if (DAT_1459da218->enabled) {
        float delta = DAT_1438051a8 * input->y;
        if (DAT_14379a678)
            delta *= -1.0f;
        zoom -= delta;
        if (zoom > 1.0f)
            zoom = 1.0f;
        else if (!(zoom >= DAT_143805130))
            zoom = DAT_143805130;
        float change = zoom - lastZoom;
        zoomTravel += change < 0.0f ? -change : change;
        lastZoom = zoom;
    }
    yaw += DAT_143805178 * input->x * DAT_145b5b6d4;
}
}   // namespace f4m_1412538e0

// @f4 0x1412539a0
// ThirdPersonState::Set1stPersonSittingValues   thirdpersonstate.cpp:1382
namespace f4m_1412539b0 {
typedef int (*GetPlayerMode)(void* component);
typedef float (*GetPlayerAngle)(void* player);

extern unsigned char* pPlayer;
extern void* DAT_1458ceb28;
extern float DEG_360_f;
extern float DEG_180_f;

float Actor_GetLooking(void* player);
void Actor_SetLooking(void* player, float angle);
void PlayerCamera_SetSittingRotationPitch(void* camera, float relativeAngle, float otherAngle);
bool PlayerCamera_QCameraEquals(void* camera, uint32_t state);

// src: REASONED wraps the relative player angle before applying it to the current camera state.
void ApplyWrappedPlayerCameraAngle(const unsigned char* state) {
    void* modeComponent = pPlayer + 0x128;
    auto modeMethods = *static_cast<GetPlayerMode**>(modeComponent);
    if (modeMethods[36](modeComponent) != 3 || !PlayerCamera_QCameraEquals(DAT_1458ceb28, 0)) {
        return;
    }
    auto playerMethods = *reinterpret_cast<GetPlayerAngle**>(pPlayer);
    const float playerAngle = playerMethods[199](pPlayer);
    float relativeAngle = *reinterpret_cast<const float*>(state + 0xC0) - playerAngle;
    const float otherAngle = Actor_GetLooking(pPlayer);
    const float limit = DEG_180_f;
    if (relativeAngle > limit) {
        relativeAngle -= DEG_360_f;
    } else if (!(relativeAngle >= -limit)) {
        relativeAngle += DEG_360_f;
    }
    PlayerCamera_SetSittingRotationPitch(DAT_1458ceb28, relativeAngle, otherAngle);
    Actor_SetLooking(pPlayer, 0.0f);
}
}   // namespace f4m_1412539b0

// @f4 0x141254700
// ThirdPersonState::CameraParentUpdate   thirdpersonstate.cpp:253
namespace f4m_141254710 {
extern "C" void* pPlayer;

struct Cls_141254710_a {
    uint8_t unk00[0x28];
    void* ptr28;
};

struct Cls_141254710_b {
    uint8_t unk00[0x1a0];
};

struct Cls_141254710_c {
    float f00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
    uint32_t unk18;
};

extern "C" bool ThirdPersonState_CameraParentUpdate(Cls_141254710_a* self, Cls_141254710_b* obj);

bool ThirdPersonState_CameraParentUpdate(Cls_141254710_a* self, Cls_141254710_b* obj)
{
    void* v = reinterpret_cast<Cls_141254710_a*>(obj)->ptr28;
    if (v != nullptr) {
        void* p = pPlayer;
        void* r = reinterpret_cast<void* (*)(void*)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(
                *reinterpret_cast<void**>(p)) + 0x460))(p);
        if (obj != static_cast<Cls_141254710_b*>(r)) {
            ThirdPersonState_CameraParentUpdate(self, reinterpret_cast<Cls_141254710_b*>(v));
        }
        Cls_141254710_c local;
        local.f00 = 0.0f;
        local.unk08 = nullptr;
        local.unk10 = nullptr;
        local.unk18 = 0;
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void (*)(Cls_141254710_b*, Cls_141254710_c*)>(
            vtbl[0x1a0 / 8])(obj, &local);
    }
    return true;
}
}   // namespace f4m_141254710

// @f4 0x1412555c0
// ThirdPersonState::GetTargetYawHelper   thirdpersonstate.cpp:1403
namespace f4m_1412555d0 {
extern "C" bool Actor_UseScreenSpaceMovement(void* self);

struct Cls_1412555d0 {
    uint8_t unk00[0x20];
    uint32_t unk20;
    uint8_t unk24[0xd0];
    float unk_f4;
};

struct Vtbl_1412555d0 {
    uint8_t unk00[0x638];
    void* unk638;
    uint8_t unk640[0x268];
    bool (*unk8a8)(void* self);
};

extern "C" float ThirdPersonState_GetTargetYawHelper(Cls_1412555d0* self, void** param)
{
    void* obj = *param;
    Vtbl_1412555d0* vtbl = *reinterpret_cast<Vtbl_1412555d0**>(obj);
    if (vtbl->unk8a8(obj)) {
        return self->unk_f4;
    }
    if (Actor_UseScreenSpaceMovement(*param) && self->unk20 != 5) {
        return 0.0f;
    }
    void* obj2 = *param;
    Vtbl_1412555d0* vtbl2 = *reinterpret_cast<Vtbl_1412555d0**>(obj2);
    return reinterpret_cast<float(*)(void*)>(vtbl2->unk638)(obj2);
}
}   // namespace f4m_1412555d0

// @f4 0x141255640
// <lambda_7aaf493566b9323572b13d9e22aabc5e>::operator()   aiprocess.h:1380
namespace f4m_141255650 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_7aaf4935_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_141255650

// @f4 0x141255670
// <lambda_2d1a2323f914394bc008b7acba147990>::operator()   aiprocess.h:1395
namespace f4m_141255680 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_2d1a2323_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_141255680

// @f4 0x141255980
// <lambda_d0e9b8da559890e9a61b71bcfcd1c5c1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141255990 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d0e9b8da_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141255990

// @f4 0x141255a00
// <lambda_a873896eab471694ab8f3bb73aee487f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141255a10 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a873896e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141255a10

// @f4 0x141255ab0
// <lambda_bf8da27417ea51e5230ed529839b24ae>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141255ac0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_bf8da274_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141255ac0

// @f4 0x141255ad0
// <lambda_bf8da27417ea51e5230ed529839b24ae>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141255ae0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_bf8da274(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141255ae0

// @f4 0x141255b20
// <lambda_9929b121c3c3510bc7311386b10ce5c4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141255b30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9929b121_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141255b30

// @f4 0x141255b70
// <lambda_9929b121c3c3510bc7311386b10ce5c4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141255b80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9929b121(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141255b80

// @f4 0x141255c30
// <lambda_993b9039876586520606714482357e66>::operator()   aiprocess.h:1441
namespace f4m_141255c40 {
struct EntryFilter141255c40 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_993b9039_op_call(const EntryFilter141255c40* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_141255c40

// @f4 0x141255c70
// <lambda_b0d80f7f88e100204e595f6261f96c28>::operator()   aiprocess.h:1453
namespace f4m_141255c80 {
void BSTArray_Add_2(void* apArg1);

int lambda_b0d80f7f_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_141255c80

// @f4 0x141255cb0
// <lambda_885f0b06111ee56dd55f4ec25629bc05>::operator()   aiprocess.h:1441
namespace f4m_141255cc0 {
struct Form_141255cc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141255cc0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_141255cc0** form);

struct Functor_141255cc0
{
    const uint8_t* formType;
    Collector_141255cc0** collector;

    uint32_t operator()(Form_141255cc0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_885f0b06_op_call(Functor_141255cc0* self, Form_141255cc0** form)
{
    return (*self)(form);
}
}   // namespace f4m_141255cc0

// @f4 0x142ac4eb0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac4ec0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void destroy_HandleEntries();
void atexit_f(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void init_HandleEntries()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ac4ec0

// @f4 0x142ac4ee0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac4ef0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac4ef0

// @f4 0x142ac4ef0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac4f00 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac4f00

// @f4 0x142ac4f00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142ac4f10 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac4f10

// @f4 0x142ac4f10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac4f20 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac4f20

// @f4 0x142ac4f20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ac4f30 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ac4f30

// @f4 0x142ac4f30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ac4f40 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ac4f40

// @f4 0x142ac4f40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac4f50 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142ac4f50

// @f4 0x142ac4f50
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac4f60 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac4f60

// @f4 0x142ac4f70
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142ac4f80 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142ac4f80

// @f4 0x142ac4f90
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac4fa0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac4fa0

// @f4 0x142ac4fb0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142ac4fc0 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142ac4fc0

// @f4 0x142ac4fd0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142ac4fe0 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142ac4fe0

// @f4 0x142ac4ff0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac5000 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac5000

// @f4 0x142ac52f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac5300 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac5300

// @f4 0x142ac55b0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac55c0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac55c0

// @f4 0x142ac55d0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ac55e0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ac55e0

// @f4 0x142ac5c80
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac5c90 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac5c90

// @f4 0x142ac5ca0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac5cb0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac5cb0

// @f4 0x142ac5ef0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac5f00 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adb104;
extern float DAT_145adb108;

// Copies one float setting into three consecutive globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float value = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = value;
    DAT_145adb104 = value;
    DAT_145adb108 = value;
}
}   // namespace f4m_142ac5f00

// @f4 0x142ac5f20
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac5f30 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adb0f4;
extern float DAT_145adb0f8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adb0f4 = fHk2BSScaleSC;
	DAT_145adb0f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac5f30

// @f4 0x142bef800
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bef810 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bef810() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bef810

// @f4 0x142bef860
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bef870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bef870

// @f4 0x142bef870
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bef880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bef880

// @f4 0x142bef880
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bef890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bef890

// @f4 0x142bef890
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bef8a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bef8a0

// @f4 0x142bef8a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bef8b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bef8b0

// @f4 0x142bef8b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bef8c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bef8c0

// @f4 0x142bef940
// `ThirdPersonState::Update'::`10'::`dynamic atexit destructor for 'camTarget''
namespace f4m_142bef950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char camTarget_f;
void BSFixedString_dtor(void *object);

void Update_10_destroy_camTarget() { BSFixedString_dtor(&camTarget_f); }
}   // namespace f4m_142bef950
