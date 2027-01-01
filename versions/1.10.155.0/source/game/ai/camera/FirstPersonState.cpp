#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <cstring>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <stdint.h>

// @f4 0x141242fe0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141242ff0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141242ff0

// @f4 0x141243030
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141243040 {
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
}   // namespace f4m_141243040

// @f4 0x1412430a0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1412430b0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1412430b0

// @f4 0x141243100
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_141243110 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_141243110;

class Checker_141243110 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_141243110* a_item);  // 20
};

struct Callback_141243110 {
    bool*              result;   // 00
    Checker_141243110* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_141243110* a_item);
};

uint32_t Callback_141243110::lambda_8070c6ed_op_call(void* a_key, Item_141243110* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_141243110

// @f4 0x141243140
// FirstPersonState::~FirstPersonState   firstpersonstate.cpp:94
namespace f4m_141243150 {
// src: RTTI
class BSInputEventUser
{
public:
    BSInputEventUser() {}
    virtual ~BSInputEventUser();

    void FirstPersonState_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSInputEventUser::FirstPersonState_dtor()
{
    this->BSInputEventUser::BSInputEventUser();
}
}   // namespace f4m_141243150

// @f4 0x141243160
// FirstPersonState::Begin   firstpersonstate.cpp:98
namespace f4m_141243170 {
struct Point3
{
    float x;
    float y;
    float z;
    void Set(const float& newX, const float& newY, const float& newZ)
    {
        x = newX;
        y = newY;
        z = newZ;
    }
};

struct Player
{
    uint8_t referenceState[0xd0];
    Point3 position;
};

struct CameraEffects;
extern CameraEffects* DAT_1458ceb28;
extern Player* pPlayer;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void PlayerCamera_RestoreCollidedActorFade(CameraEffects* effects);
void PlayerCharacter_Show1stPerson(Player* player, bool enabled);

struct FreeCameraState
{
    uint8_t cameraBase[0x28];
    Point3 position;
    Point3 rotation;
    uint8_t movementState[0x3c];
    float speedScale;
    bool moving;
    bool locked;

    void FirstPersonState_Begin();
};

void FreeCameraState::FirstPersonState_Begin()
{
    PlayerCamera_RestoreCollidedActorFade(DAT_1458ceb28);
    PlayerCharacter_Show1stPerson(pPlayer, true);
    locked = false;
    memcpy(&position, &pPlayer->position, sizeof(position));

    rotation.Set(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8);
    speedScale = 1.0f;
}
}   // namespace f4m_141243170

// @f4 0x1412431f0
// FirstPersonState::End   firstpersonstate.cpp:114
namespace f4m_141243200 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void PlayerCamera_SetFOVAdjust(unsigned __int64, float, float);

void FirstPersonState_End(Object* apThis)
{
	PlayerCamera_SetFOVAdjust(apThis->u18, 0.0f, 0.0f);
}
}   // namespace f4m_141243200

// @f4 0x141243ac0
// FirstPersonState::GetRotation   firstpersonstate.cpp:305
namespace f4m_141243ad0 {
// src: modding community (NiQuaternion: four floats)
struct CameraQuaternion {
    float w;
    float x;
    float y;
    float z;
};

// src: modding community (NiMatrix3: three rows of three floats)
struct CameraMatrix3 {
    float entry[3][3];
};

extern CameraQuaternion NiQuaternion_IDENTITY;  // the identity rotation
void NiMatrix3_ToEulerAnglesZXY(void* matrix, float* x, float* y, float* z) throw();                 // NiMatrix3::ToEulerAnglesXYZ (Gamebryo name)
void NiMatrix3_FromEulerAnglesZXY(CameraMatrix3* matrix, float x, float y, float z) throw();           // NiMatrix3::FromEulerAnglesXYZ (Gamebryo name)
void NiQuaternion_FromRotation(CameraQuaternion* rotation, const CameraMatrix3* matrix) throw();    // NiQuaternion::FromRotation (Gamebryo name)

// src: reasoned layout from this function: the first-person node (its rotation at +0x70)
struct FirstPersonNode {
    uint8_t unk00[0x70];
    uint8_t rotation[0x24];   // 70
};

// src: RTTI (.?AVFirstPersonState@@, a TESCameraState); fields from this function
struct FirstPersonStateRotationView {
    uint8_t unk00[0x50];
    FirstPersonNode* node;   // 50
    uint8_t unk58[8];
    float unk60;             // 60 (added to the first angle)
    float unk64;             // 64 (added to the second angle)
};

// src: RTTI (slot 12 of FirstPersonState's vtable); the function's name is not known. Gives the node's rotation with
// the state's two angle offsets added, or the identity rotation without a node.
void FirstPersonState_GetRotation(FirstPersonStateRotationView* state, CameraQuaternion* rotation)
{
    if (state->node) {
        float x;
        float y;
        float z;
        y = 0.0f;
        z = 0.0f;
        x = 0.0f;
        NiMatrix3_ToEulerAnglesZXY(state->node->rotation, &x, &y, &z);
        x += state->unk60;
        y += state->unk64;
        CameraMatrix3 matrix;
        NiMatrix3_FromEulerAnglesZXY(&matrix, x, y, z);
        NiQuaternion_FromRotation(rotation, &matrix);
    } else {
        *rotation = NiQuaternion_IDENTITY;
    }
}
}   // namespace f4m_141243ad0

// @f4 0x141243b90
// FirstPersonState::GetTranslation   firstpersonstate.cpp:369
namespace f4m_141243ba0 {
// FirstPersonState::GetTranslation: the first-person camera's position: the world position of its camera node minus
// the camera's current offset (FirstPersonState_GetGeometryOffset), or the origin when there is no camera node.
// src: modding community (CommonLibF4's TESCameraState virtual functions: this is the GetTranslation slot of
// FirstPersonState's vtable)

// A point or direction in world space.  src: modding community
struct NiPoint3 {
    NiPoint3& operator-=(const NiPoint3& a_other)
    {
        x -= a_other.x;
        y -= a_other.y;
        z -= a_other.z;
        return *this;
    }

    float x;  // 0
    float y;  // 4
    float z;  // 8
};

extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

// A scene graph object; only its world position is used here.  src: modding community (NiAVObject's world transform)
struct NiAVObject_141243ba0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    NiPoint3 worldTranslate;  // A0
};

// The first-person camera state.  src: RTTI
class FirstPersonState {
public:
    void FirstPersonState_GetGeometryOffset(NiPoint3& a_offset) const;  // the camera's current offset
    void GetTranslation(NiPoint3& a_translation) const;

    uint64_t              unk00;         // 00
    uint64_t              unk08;         // 08
    uint64_t              unk10;         // 10
    uint64_t              unk18;         // 18
    uint64_t              unk20;         // 20
    uint64_t              unk28;         // 28
    uint64_t              unk30;         // 30
    uint64_t              unk38;         // 38
    uint64_t              unk40;         // 40
    uint64_t              unk48;         // 48
    NiAVObject_141243ba0* cameraNode;    // 50
};

void FirstPersonState::GetTranslation(NiPoint3& a_translation) const
{
    if (cameraNode) {
        a_translation = cameraNode->worldTranslate;
        NiPoint3 offset;
        FirstPersonState_GetGeometryOffset(offset);
        a_translation -= offset;
    } else {
        a_translation.x = NiPoint3_ZERO.x;
        a_translation.y = NiPoint3_ZERO.y;
        a_translation.z = NiPoint3_ZERO.z;
    }
}
}   // namespace f4m_141243ba0

// @f4 0x141243c30
// FirstPersonState::Init3D   firstpersonstate.cpp:464
namespace f4m_141243c40 {
class NiNode;

// src: PC_PDB_2019 (NiRTTI: the class name and the base class's RTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PC_PDB_2019 (NiObject: GetRTTI and the IsNode pair follow the NiRefObject slots)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp)
        {
            if (pkTmp == pkRTTI)
                return true;
            pkTmp = pkTmp->GetBaseRTTI();
        }
        return false;
    }
    static bool IsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return false;
        return pkObject->IsKindOf(pkRTTI);
    }
    NiObject* DynamicCast(const NiRTTI* pkRTTI) const
    {
        if (!pkRTTI)
            return 0;
        return IsKindOf(pkRTTI) ? (NiObject*)this : 0;
    }
    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        return pkObject ? pkObject->DynamicCast(pkRTTI) : 0;
    }
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;   // 0x10
    void* m_spControllers;   // 0x18
    void* m_spExtraData;     // 0x20
};

// src: PC_PDB_2019 (NiMatrix3: three rows of four floats)
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arOther) { Set(arOther.x, arOther.y, arOther.z, arOther.w); return *this; }
    void Set(float afX, float afY, float afZ, float afW) { x = afX; y = afY; z = afZ; w = afW; }

    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiPoint4 m_aRows[3];
};

// src: PC_PDB_2019 (NiTransform: rotation, translation, scale)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;   // 0x00
    NiPoint3 m_Translate; // 0x30
    float m_fScale;       // 0x3c
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;     // 0x28
    NiTransform m_kLocal;   // 0x30
};

class NiCamera;

extern const NiMatrix3 NiMatrix3_IDENTITY;   // the identity rotation (no map name)
extern const NiRTTI NiCamera_ms_RTTI;      // the camera RTTI (no map name)
extern const BSFixedString FixedStrings_strCameraControlNode;   // the first-person FOV node's name (no map name)

// src: PC_PDB_2019 (NiNode: the child array NiTObjectArray<NiPointer<NiAVObject> > at 0x120)
class NiNode : public NiAVObject
{
public:
    unsigned int GetArrayCount() const { return m_usSize; }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    char cPad070[0xb0];
    void* m_kChildren_vtbl;     // 0x120
    NiAVObject** m_pBase;       // 0x128
    unsigned short m_usMaxSize; // 0x130
    unsigned short m_usSize;    // 0x132
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryShortName, bool abSearchChildren);
};

class TESCameraState
{
public:
    virtual ~TESCameraState();

    char cPad008[0x20];
};

class FirstPersonState : public TESCameraState
{
public:
    void Init3D(NiAVObject& ar3DRoot, NiAVObject* apCameraParent);

    NiPoint3 LastPosition;             // 0x28
    NiPoint3 LastFrameSpringVelocity;  // 0x34
    NiPoint3 DampeningOffset;          // 0x40
    NiAVObject* p1stPersonCameraObj;   // 0x50
    NiNode* p1stPersonFOVControl;      // 0x58
};

// src: PC_PDB_2019 0x141243c40
void FirstPersonState::Init3D(NiAVObject& ar3DRoot, NiAVObject* apCameraParent)
{
    NiAVObject* pFOVControl = BSUtilities::GetObjectByName(&ar3DRoot, FixedStrings_strCameraControlNode, true, true);
    p1stPersonFOVControl = pFOVControl ? pFOVControl->IsNode() : 0;

    NiNode* pNode;
    if (apCameraParent)
    {
        apCameraParent->m_kLocal.m_Rotate = NiMatrix3_IDENTITY;
        pNode = apCameraParent->IsNode();
    }
    else
    {
        pNode = 0;
    }

    NiAVObject* pCamera = 0;
    while (!pCamera && pNode)
    {
        NiAVObject* pChild;
        if (pNode->GetArrayCount() <= 0)
            pChild = 0;
        else
            pChild = pNode->GetAt(0);
        pCamera = (NiAVObject*)NiObject::DynamicCast(&NiCamera_ms_RTTI, pChild);
        if (!pCamera)
            pNode = pChild ? pChild->IsNode() : 0;
    }
    if (pCamera)
        p1stPersonCameraObj = pCamera;
    else
        p1stPersonCameraObj = apCameraParent;
}
}   // namespace f4m_141243c40

// @f4 0x141243dd0
// FirstPersonState::Clear3D   firstpersonstate.cpp:493
namespace f4m_141243de0 {
struct Record_141243de0 { unsigned char unknown[0x50]; void* first; void* last; };

void FirstPersonState_Clear3D(Record_141243de0* self)
{
    self->first = 0;
    self->last = 0;
}
}   // namespace f4m_141243de0

// @f4 0x141243df0
// FirstPersonState::ShouldHandleEvent   firstpersonstate.cpp:501
namespace f4m_141243e00 {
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
extern void* DAT_1459da218;
extern void* DAT_145a59220;
Object3* UserEvents_QZoomOut(void*);
unsigned char PlayerControls_QAllowChangePOV(void*, void*);
void* BSFixedString_ctor(void*, const char*);
void* atexit_f(void (*)());
void QTogglePOV_2_destroy_TogglePOVStr();

bool FirstPersonState_ShouldHandleEvent(void* apArg1, Object* apArg2)
{
    unsigned char result = PlayerControls_QAllowChangePOV(DAT_1459da218, apArg2);
    if (result != 0)
    {
        if ((DAT_145a59228 & 1) == 0)
        {
            DAT_145a59228 = DAT_145a59228 | 1;
            BSFixedString_ctor(&DAT_145a59220, "TogglePOV");
            atexit_f(QTogglePOV_2_destroy_TogglePOVStr);
        }
        Object2* result4 = (Object2*)apArg2->vf2();
        if ((void*)result4->m0 != (void*)DAT_145a59220)
        {
            Object3* result5 = (Object3*)UserEvents_QZoomOut(DAT_145a59220);
            Object2* result6 = (Object2*)apArg2->vf2();
            if ((void*)result6->m0 != (void*)result5->m0)
            {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141243e00

// @f4 0x1412441d0
// FirstPersonState::SaveGame   firstpersonstate.cpp:572
namespace f4m_1412441e0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Src_1412441e0 {
    uint8_t unk00[0x60];
    float f60;
    float f64;
    float f68;
    float f6c;
    uint8_t unk70[0x10];
    uint8_t b80;
    uint8_t b81;
    uint8_t b82;
};

struct Dst_1412441e0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FirstPersonState_SaveGame(Src_1412441e0* src, Dst_1412441e0* dst)
{
    uint32_t idx = dst->size + 4;
    float f = src->f60;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    idx += 4;
    f = src->f64;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    idx += 4;
    f = src->f68;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    idx += 4;
    f = src->f6c;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    uint8_t b0 = src->b80;
    idx += 1;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *(dst->data + dst->size) = b0;
    dst->size = idx;

    uint8_t b1 = src->b81;
    idx += 1;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *(dst->data + dst->size) = b1;
    dst->size = idx;

    uint8_t b2 = src->b82;
    idx += 1;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *(dst->data + dst->size) = b2;
    dst->size = idx;
}
}   // namespace f4m_1412441e0

// @f4 0x141244320
// FirstPersonState::LoadGame   firstpersonstate.cpp:585
namespace f4m_141244330 {
class FirstPersonStateLoadBuffer;
void BGSLoadGameBuffer_LoadDataEndian(FirstPersonStateLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);  // reads raw bytes

// src: RTTI (.?AVFirstPersonState@@, a camera state); fields from this function
struct FirstPersonStateLoadView {
    uint8_t unk00[0x60];
    uint32_t unk60;    // 60
    uint32_t unk64;    // 64
    uint32_t unk68;    // 68
    uint32_t unk6C;    // 6C
    uint8_t unk70[0x10];
    uint8_t unk80;     // 80
    uint8_t unk81;     // 81
    uint8_t unk82;     // 82
};

// src: RTTI (slot 15 of FirstPersonState's vtable); the function's name is not known. Reads the 4-byte fields at
// +0x60 to +0x6C and the bytes at +0x80, +0x81 and +0x82.
void FirstPersonState_LoadGame(FirstPersonStateLoadView* state, FirstPersonStateLoadBuffer* buffer)
{
    BGSLoadGameBuffer_LoadDataEndian(buffer, &state->unk60, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &state->unk64, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &state->unk68, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &state->unk6C, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &state->unk80, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &state->unk81, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &state->unk82, 1, 1);
}
}   // namespace f4m_141244330

// @f4 0x1412443e0
// FirstPersonState::Revert   firstpersonstate.cpp:597
namespace f4m_1412443f0 {
// FirstPersonState::Revert: puts the first-person camera's state back to its defaults (scales to 1, offsets to zero,
// the last position to "none yet" (FLT_MAX), the flags cleared, one flag set).
// src: modding community (CommonLibF4's TESCameraState virtual functions: this is the Revert slot of FirstPersonState's
// vtable)

struct BGSLoadFormBuffer;  // src: RTTI

// A point or direction in world space.  src: modding community
struct NiPoint3 {
    NiPoint3& operator-=(const NiPoint3& a_other)
    {
        x -= a_other.x;
        y -= a_other.y;
        z -= a_other.z;
        return *this;
    }

    float x;  // 0
    float y;  // 4
    float z;  // 8
};

extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

// Copies a point component by component.
inline void CopyPoint_1412443f0(NiPoint3& a_to, const NiPoint3& a_from)
{
    a_to.x = a_from.x;
    a_to.y = a_from.y;
    a_to.z = a_from.z;
}

// A scene graph object; only its world position is used here.  src: modding community (NiAVObject's world transform)
struct NiAVObject_141243ba0;

// The first-person camera state (the fields its GetTranslation and Revert use).  src: RTTI
class FirstPersonState {
public:
    void FirstPersonState_GetGeometryOffset(NiPoint3& a_offset) const;  // the camera's current offset
    void GetTranslation(NiPoint3& a_translation) const;
    void Revert(BGSLoadFormBuffer* a_buffer);

    uint64_t              unk00;         // 00
    uint64_t              unk08;         // 08
    uint64_t              unk10;         // 10
    uint64_t              unk18;         // 18
    uint64_t              unk20;         // 20
    NiPoint3              lastPosition;  // 28
    NiPoint3              offset;        // 34
    uint64_t              unk40;         // 40
    uint64_t              unk48;         // 48
    NiAVObject_141243ba0* cameraNode;    // 50
    uint64_t              unk58;         // 58
    uint64_t              unk60;         // 60
    float                 scale68;       // 68
    float                 scale6C;       // 6C
    uint32_t              unk70;         // 70
    uint32_t              unk74;         // 74
    uint32_t              unk78;         // 78
    float                 scale7C;       // 7C
    bool                  flag80;        // 80
    bool                  flag81;        // 81
    bool                  flag82;        // 82
};

void FirstPersonState::Revert(BGSLoadFormBuffer* a_buffer)
{
    scale68 = 1.0f;
    scale6C = 1.0f;
    unk70 = 0;
    unk60 = 0;
    unk74 = 0;
    CopyPoint_1412443f0(offset, NiPoint3_ZERO);
    scale7C = 1.0f;
    lastPosition.x = 3.402823466e+38f;
    lastPosition.y = 3.402823466e+38f;
    lastPosition.z = 3.402823466e+38f;
    flag80 = false;
    flag81 = false;
    flag82 = true;
}
}   // namespace f4m_1412443f0

// @f4 0x141244450
// FirstPersonState::GetGeometryOffset   firstpersonstate.cpp:389
namespace f4m_141244460 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float x, y, z;
};

class __declspec(align(16)) NiPoint3A {
public:
    union {
        struct { float x, y, z; };
        float data[4];
    };
};

class NiMatrix3 {
public:
    float entry[3][4];
};

class NiAVObject {
public:
    char object[0x70];
    NiMatrix3 worldRotate;
};

class BGSAimModel {
public:
    char form[0x2c];
    NiPoint3 geometryOffset;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class TESObjectWEAP {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        char weaponData[0x80];
        BGSAimModel* aimModel;
    };

    char weaponForm[0x228];
    BGSAimModel* aimModel;
};

template <class T>
class BGSObjectInstanceT {
public:
    ~BGSObjectInstanceT() {
        typename T::InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }

    T* object;
    typename T::InstanceData* instanceData;
};

class BGSEquipIndex {
public:
    uint32_t index;
};

class Actor {
public:
    enum WeaponState : int { kDrawn = 3 };

    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex index) const;
    WeaponState GetWeaponState() const { return static_cast<WeaponState>((actorStateFlags >> 1) & 7); }
    bool IsWeaponDrawn() const { return GetWeaponState() >= kDrawn; }

    char actor[0x134];
    uint32_t actorStateFlags;
};

class VATS {
public:
    char cameraData[0x40];
    int mode;
};

extern NiPoint3 NiPoint3_ZERO;
extern Actor* pPlayer;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern VATS* DAT_1458e2a30;
extern SettingT<GameSettingCollection> fVATS1stPersonOffset;

class FirstPersonState {
public:
    void GetGeometryOffset(NiPoint3& offset) const;

private:
    char cameraState[0x50];
    NiAVObject* cameraNode;
    char firstPersonData[0x20];
    float pitchOffsetMult;
};

// src: PC_PDB_2019 0x141244460
void FirstPersonState::GetGeometryOffset(NiPoint3& offset) const {
    offset = NiPoint3_ZERO;
    if (pPlayer->IsWeaponDrawn()) {
        const BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        if (weapon.object && cameraNode) {
            const BGSAimModel* aimModel = weapon.instanceData ? weapon.instanceData->aimModel : weapon.object->aimModel;
            if (aimModel) {
                NiPoint3A rotated;
                const NiPoint3& point = aimModel->geometryOffset;
                const NiMatrix3& rotate = cameraNode->worldRotate;
                rotated.x = point.x * rotate.entry[0][0] + point.y * rotate.entry[1][0] + point.z * rotate.entry[2][0];
                rotated.y = point.x * rotate.entry[0][1] + point.y * rotate.entry[1][1] + point.z * rotate.entry[2][1];
                rotated.z = point.x * rotate.entry[0][2] + point.y * rotate.entry[1][2] + point.z * rotate.entry[2][2];
                const __m128 scaled = _mm_mul_ps(_mm_set1_ps(-pitchOffsetMult), _mm_load_ps(rotated.data));
                offset.x = scaled.m128_f32[0];
                offset.y = scaled.m128_f32[1];
                offset.z = scaled.m128_f32[2];
            }
            if (DAT_1458e2a30->mode)
                offset.z = fVATS1stPersonOffset.uValue.f + offset.z;
        }
    }
}
}   // namespace f4m_141244460

// @f4 0x1412447b0
// FirstPersonState::Set3rdPersonSittingValues   firstpersonstate.cpp:614
namespace f4m_1412447c0 {
class NiAVObject;
class NiNode;

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
};

class FirstPersonState : public TESCameraState {
public:
    void Set3rdPersonSittingValues();

    NiPoint3 LastPosition;              // 0x28
    NiPoint3 LastFrameSpringVelocity;   // 0x34
    NiPoint3 DampeningOffset;           // 0x40
    NiAVObject* p1stPersonCameraObj;    // 0x50
    NiNode* p1stPersonFOVControl;       // 0x58
    float fSittingRotation;             // 0x60
    float fSittingPitch;                // 0x64
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

class PlayerCamera : public TESCamera {
public:
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    void SetSittingRotationPitch(float afRotation, float afPitch);
};

// vtable stand-ins for the player: only the slots this function calls are named
class TESObjectREFR {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual float GetHeading() const;   // slot 199 (+0x638)

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    uint64_t uiUnk28;   // 0x28
    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    uint64_t uiUnk60;   // 0x60
    uint64_t uiUnk68;   // 0x68
    uint64_t uiUnk70;   // 0x70
    uint64_t uiUnk78;   // 0x78
    uint64_t uiUnk80;   // 0x80
    uint64_t uiUnk88;   // 0x88
    uint64_t uiUnk90;   // 0x90
    uint64_t uiUnk98;   // 0x98
    uint64_t uiUnkA0;   // 0xa0
    uint64_t uiUnkA8;   // 0xa8
    uint64_t uiUnkB0;   // 0xb0
    uint64_t uiUnkB8;   // 0xb8
    uint64_t uiUnkC0;   // 0xc0
    uint64_t uiUnkC8;   // 0xc8
    uint64_t uiUnkD0;   // 0xd0
    uint64_t uiUnkD8;   // 0xd8
    uint64_t uiUnkE0;   // 0xe0
    uint64_t uiUnkE8;   // 0xe8
    uint64_t uiUnkF0;   // 0xf0
    uint64_t uiUnkF8;   // 0xf8
    uint64_t uiUnk100;   // 0x100
    uint64_t uiUnk108;   // 0x108
};

class MagicTarget {
public:
    virtual ~MagicTarget();

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
};

class ActorState {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual int GetSitSleepState() const;   // slot 36 (+0x120)
};

class PlayerCharacter : public TESObjectREFR, public MagicTarget, public ActorState {
public:
};

extern PlayerCharacter* pPlayer;   // PlayerCharacter singleton
extern PlayerCamera* DAT_1458ceb28;      // PlayerCamera singleton

// src: PC_PDB_2019 0x1412447c0
void FirstPersonState::Set3rdPersonSittingValues()
{
    if (pPlayer->GetSitSleepState() == 3) {
        PlayerCamera* pCamera = DAT_1458ceb28;
        if (pCamera->IsInThirdPerson()) {
            const float fRotation = pPlayer->GetHeading() + fSittingRotation;
            pCamera->SetSittingRotationPitch(fRotation, fSittingPitch);
        }
    }
    fSittingRotation = 0.0f;
    fSittingPitch = 0.0f;
}
}   // namespace f4m_1412447c0

// @f4 0x141244c00
// <lambda_e455e94a640f09b5716715899d289512>::operator()   aiprocess.h:1380
namespace f4m_141244c10 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_e455e94a_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_141244c10

// @f4 0x141244c30
// <lambda_f896ea49276813a0aed33c531d667dfe>::operator()   aiprocess.h:1395
namespace f4m_141244c40 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_f896ea49_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_141244c40

// @f4 0x141244c60
// <lambda_109f17f65b9b7e857d72f788a14699cc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141244c70 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_109f17f6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141244c70

// @f4 0x141244ce0
// <lambda_44772406a7b34a4acfa2181197bcef3b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141244cf0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_44772406_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141244cf0

// @f4 0x141244d60
// <lambda_3ec4664be5b8f30195b257985671a15e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141244d70 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3ec4664b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141244d70

// @f4 0x141244de0
// <lambda_8a686edc4f4eaca6e2aa7a9f34c0dc16>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141244df0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8a686edc_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141244df0

// @f4 0x141244e60
// <lambda_810e3d2a07cc5f2626f9df5c41b6b2af>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141244e70 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_810e3d2a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141244e70

// @f4 0x141244ef0
// <lambda_32235bafc2fce2ccc2eb9480532121e9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141244f00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_32235baf_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141244f00

// @f4 0x141244f10
// <lambda_32235bafc2fce2ccc2eb9480532121e9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141244f20 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_32235baf(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141244f20

// @f4 0x141244f60
// <lambda_8864f03b9b288cfeda7034c870c68e24>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141244f70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8864f03b_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141244f70

// @f4 0x141244fb0
// <lambda_8864f03b9b288cfeda7034c870c68e24>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141244fc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8864f03b(ManagedObject* const& object)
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
}   // namespace f4m_141244fc0

// @f4 0x141245030
// <lambda_a7d51d10c4a9a80be2e8f2fbcfd678e3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141245040 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a7d51d10_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141245040

// @f4 0x141245080
// <lambda_a7d51d10c4a9a80be2e8f2fbcfd678e3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141245090 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a7d51d10(ManagedObject* const& object)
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
}   // namespace f4m_141245090

// @f4 0x1412450e0
// <lambda_99b3be9290ffb67a74c2bcc5b9bd10ad>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412450f0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_99b3be92_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1412450f0

// @f4 0x141245100
// <lambda_99b3be9290ffb67a74c2bcc5b9bd10ad>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141245110 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* owner, void* entry);

bool lambda_99b3be92(void* entry)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_141245110

// @f4 0x141245130
// <lambda_739c62639e658829ec8e7e4c0ea93a23>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141245140 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_739c6263_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_141245140

// @f4 0x141245150
// <lambda_739c62639e658829ec8e7e4c0ea93a23>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141245160 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* owner, void* entry);

bool lambda_739c6263(void* entry)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, entry);
    return true;
}
}   // namespace f4m_141245160

// @f4 0x1412451a0
// <lambda_1d6788e16fbc96ef9bf7af3bf3868307>::operator()   aiprocess.h:1441
namespace f4m_1412451b0 {
struct EntryFilter1412451b0 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_1d6788e1_op_call(const EntryFilter1412451b0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1412451b0

// @f4 0x1412451e0
// <lambda_f0c2c85449d3001407f15d4ed792a3a8>::operator()   aiprocess.h:1453
namespace f4m_1412451f0 {
void BSTArray_Add_2(void* apArg1);

int lambda_f0c2c854_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1412451f0

// @f4 0x141245220
// <lambda_1f662d4598a641f462ac2587124034e6>::operator()   aiprocess.h:1441
namespace f4m_141245230 {
struct Form_141245230
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141245230
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_141245230** form);

struct Functor_141245230
{
    const uint8_t* formType;
    Collector_141245230** collector;

    uint32_t operator()(Form_141245230** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_1f662d45_op_call(Functor_141245230* self, Form_141245230** form)
{
    return (*self)(form);
}
}   // namespace f4m_141245230

// @f4 0x142ac2b50
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac2b60 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ac2b60

// @f4 0x142ac2b80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac2b90 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac2b90

// @f4 0x142ac2b90
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142ac2ba0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac2ba0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ac2ba0

// @f4 0x142ac2be0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac2bf0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac2bf0

// @f4 0x142ac2bf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac2c00 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac2c00

// @f4 0x142ac2c00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142ac2c10 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac2c10

// @f4 0x142ac2c10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ac2c20 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ac2c20

// @f4 0x142ac2c20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac2c30 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ac2c30

// @f4 0x142ac2c30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ac2c40 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142ac2c40

// @f4 0x142ac2c40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac2c50 {
extern float DEG_1_f;
extern float DEG_15_f;

void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ac2c50

// @f4 0x142ac2c60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac2c70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac2c70

// @f4 0x142ac2c80
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142ac2c90 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142ac2c90

// @f4 0x142ac2ca0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac2cb0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac2cb0

// @f4 0x142ac31f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac3200 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac3200

// @f4 0x142ac3280
// `dynamic initializer for 'fFirstPersonSittingAngleLimit_G''   firstpersonstate.cpp:48
namespace f4m_142ac3290 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* SettingT_pCollection;
extern __declspec(thread) int etMemContextS;
extern float DAT_143804768;
extern float DEG_90_f;
extern unsigned char fFirstPersonSittingAngleLimit_G_f[];
void SettingT_InitCollection(float);
void atexit_f(void (*)());
void destroy_fFirstPersonSittingAngleLimit_G();

void init_fFirstPersonSittingAngleLimit_G()
{
    DAT_143804768 = DEG_90_f;
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection(DEG_90_f);
    SettingT_pCollection->vf1(fFirstPersonSittingAngleLimit_G_f);
    etMemContextS = value;
    atexit_f(destroy_fFirstPersonSittingAngleLimit_G);
}
}   // namespace f4m_142ac3290

// @f4 0x142ac3450
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac3460 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac3460

// @f4 0x142ac3470
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ac3480 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ac3480

// @f4 0x142ac3490
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac34a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac34a0

// @f4 0x142ac34b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac34c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac34c0

// @f4 0x142ac3540
// `anonymous namespace'::`dynamic initializer for 'strPitchOffset''   firstpersonstate.cpp:89
namespace f4m_142ac3550 {
class BSFixedString;

extern BSFixedString strPitchOffset_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strPitchOffset();

// src: The initializer's string literal supplies the name.
void InitializePitchOffsetFixedString()
{
    BSFixedString_ctor(&strPitchOffset_f, "PitchOffset");
    atexit_f(destroy_strPitchOffset);
}
}   // namespace f4m_142ac3550

// @f4 0x142ac3570
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac3580 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adaf34;
extern float DAT_145adaf38;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adaf34 = fBS2HkScaleSC_f;
	DAT_145adaf38 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac3580

// @f4 0x142ac35a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac35b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adaf24;
extern float DAT_145adaf28;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adaf24 = fHk2BSScaleSC;
	DAT_145adaf28 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac35b0

// @f4 0x142bee660
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bee670 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bee670

// @f4 0x142bee6c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bee6d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bee6d0

// @f4 0x142bee6d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bee6e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bee6e0

// @f4 0x142bee6e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bee6f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bee6f0

// @f4 0x142bee6f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bee700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bee700

// @f4 0x142bee700
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bee710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bee710

// @f4 0x142bee710
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bee720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bee720

// @f4 0x142beea60
// `dynamic atexit destructor for 'fFirstPersonSittingAngleLimit_G''
namespace f4m_142beea70 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* fFirstPersonSittingAngleLimit_G_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fFirstPersonSittingAngleLimit:Camera" (the key of the setting at fFirstPersonSittingAngleLimit_G_f)
void DestroyINISetting_fFirstPersonSittingAngleLimit_Camera()
{
	fFirstPersonSittingAngleLimit_G_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&fFirstPersonSittingAngleLimit_G_f));
	Setting_dtor(&fFirstPersonSittingAngleLimit_G_f);
}
}   // namespace f4m_142beea70

// @f4 0x142beeba0
// `anonymous namespace'::`dynamic atexit destructor for 'strPitchOffset''
namespace f4m_142beebb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPitchOffset_f;
void BSFixedString_dtor(void *object);

void destroy_strPitchOffset() { BSFixedString_dtor(&strPitchOffset_f); }
}   // namespace f4m_142beebb0
