#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1412452a0
// FreeCameraState::~FreeCameraState   freecamerastate.cpp:53
namespace f4m_1412452b0 {
// src: RTTI
class BSInputEventUser
{
public:
    BSInputEventUser() {}
    virtual ~BSInputEventUser();

    void FreeCameraState_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSInputEventUser::FreeCameraState_dtor()
{
    this->BSInputEventUser::BSInputEventUser();
}
}   // namespace f4m_1412452b0

// @f4 0x1412452c0
// FreeCameraState::Begin   freecamerastate.cpp:58
namespace f4m_1412452d0 {
// src: modding community (Setting: a game setting, its value at +8)
struct FreeCameraSetting {
    void* vtable;
    float value;   // 08
    uint32_t pad0C;
    const char* name;  // 10
};

// src: modding community (NiPoint2)
struct FreeCameraPoint2 {
    float x;
    float y;
};

extern FreeCameraSetting fTriggerDeadzone_G;  // the first setting the free camera overrides
extern FreeCameraSetting fMovementAxisDeadzone_G;  // the second one
extern float DAT_143804938;              // the first setting's free-camera value
extern float DAT_145adaf40;              // the saved values, restored when the camera ends
extern float DAT_145adaf44;
extern FreeCameraPoint2 BSTPoint2_ZERO;   // NiPoint2::ZERO
extern void* DAT_1458d0780;              // the player controls

void SettingHandlerMap_SettingUpdated(FreeCameraSetting* setting);              // reports a changed setting
void BSInputEnableManager_ForceUserEventEnabled(void* controls, int context, bool enable);  // switches the input context

// src: RTTI (.?AVFreeCameraState@@, a TESCameraState); fields from this function
struct FreeCameraStateView {
    uint8_t unk00[0x3c];
    FreeCameraPoint2 rotation;  // 3C
    uint8_t unk44[0x10];
    uint16_t unk54;             // 54
};

// src: modding community (TESCameraState::Begin, slot 9, overridden by FreeCameraState) and RTTI. Saves and overrides
// two camera settings, resets the state's rotation, and switches to input context 3.
void Begin(FreeCameraStateView* state)
{
    DAT_145adaf40 = fTriggerDeadzone_G.value;
    fTriggerDeadzone_G.value = DAT_143804938;
    SettingHandlerMap_SettingUpdated(&fTriggerDeadzone_G);
    DAT_145adaf44 = fMovementAxisDeadzone_G.value;
    fMovementAxisDeadzone_G.value = 0.0f;
    SettingHandlerMap_SettingUpdated(&fMovementAxisDeadzone_G);
    state->unk54 = 0;
    state->rotation.x = BSTPoint2_ZERO.x;
    state->rotation.y = BSTPoint2_ZERO.y;
    BSInputEnableManager_ForceUserEventEnabled(DAT_1458d0780, 3, true);
}
}   // namespace f4m_1412452d0

// @f4 0x141245360
// FreeCameraState::End   freecamerastate.cpp:73
namespace f4m_141245370 {
extern unsigned char fMovementAxisDeadzone_G[];
extern float DAT_14379a5d0;
extern unsigned char fTriggerDeadzone_G[];
extern float DAT_143846570;
extern void* DAT_1458d0780;
extern float DAT_145adaf40;
extern float DAT_145adaf44;

void BSInputEnableManager_ClearForcedState(void*);
void SettingHandlerMap_SettingUpdated(void*);

void FreeCameraState_End()
{
    DAT_143846570 = DAT_145adaf40;
    SettingHandlerMap_SettingUpdated(fTriggerDeadzone_G);
    DAT_14379a5d0 = DAT_145adaf44;
    SettingHandlerMap_SettingUpdated(fMovementAxisDeadzone_G);
    BSInputEnableManager_ClearForcedState(DAT_1458d0780);
}
}   // namespace f4m_141245370

// @f4 0x141245550
// FreeCameraState::GetRotation   freecamerastate.cpp:184
namespace f4m_141245560 {
// src: modding community (NiMatrix3)
struct NiMatrix3
{
    float entry[3][3];
};

void NiMatrix3_FromEulerAnglesZXY(NiMatrix3* matrix, float x, float y, float z); // FromEulerAnglesXYZ
void NiQuaternion_FromRotation(void* rotation, const NiMatrix3* matrix);      // NiQuaternion::FromRotation

// src: RTTI
class FreeCameraState
{
public:
    void FreeCameraState_GetRotation(void* rotation);

    uint8_t unk00[0x34];
    float   yaw;   // 0x34
    float   pitch; // 0x38
};

// Virtual slot 12: the camera rotation from its pitch and yaw.
void FreeCameraState::FreeCameraState_GetRotation(void* rotation)
{
    NiMatrix3 matrix;
    NiMatrix3_FromEulerAnglesZXY(&matrix, pitch, yaw, 0.0f);
    NiQuaternion_FromRotation(rotation, &matrix);
}
}   // namespace f4m_141245560

// @f4 0x141245590
// FreeCameraState::GetTranslation   freecamerastate.cpp:207
namespace f4m_1412455a0 {
// src: REASONED copies the observed fields in order.
void CopyDword28To0And2CTo4And30To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[10];
    dest[1] = src[11];
    dest[2] = src[12];
}
}   // namespace f4m_1412455a0

// @f4 0x1412455b0
// FreeCameraState::SetRotation   freecamerastate.cpp:195
namespace f4m_1412455c0 {
struct Localm38;
struct Object;
struct Local8;

struct Localm38
{
	char pad00[0x30];
};

struct Member34_Object
{
	char data[0x4];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x34];
	Member34_Object k34;
	Member38_Object k38;
};

struct Local8
{
	char pad00[0x8];
};

void NiQuaternion_ToRotation(unsigned __int64, void*);
void NiMatrix3_ToEulerAnglesZXY(void*, void*, void*, void*);

void FreeCameraState_SetRotation(Object* apThis, unsigned __int64 auiArg1)
{
	Localm38 kLocalm38;
	Local8 kLocal8;
	NiQuaternion_ToRotation(auiArg1, &kLocalm38);
	NiMatrix3_ToEulerAnglesZXY(&kLocalm38, &apThis->k38, &apThis->k34, &kLocal8);
}
}   // namespace f4m_1412455c0

// @f4 0x1412455f0
// FreeCameraState::ShouldHandleEvent   freecamerastate.cpp:215
namespace f4m_141245600 {
struct GlobalState_141245600
{
    uint8_t unk00[0x1aa];                     
    uint8_t flag;                             
};

extern GlobalState_141245600* DAT_1458ceb28;
extern uint8_t DAT_143846358;
extern uint32_t DAT_145ad4308;
extern uint64_t DAT_145ad4300;
extern uint64_t strCameraZUp_f;
extern uint64_t strCameraZDown_f;
extern uint64_t strWorldZUp_f;
extern uint64_t strWorldZDown_f;
extern uint64_t strLockToZPlane_f;
extern const char DAT_142cec3c4[];
extern uint8_t QRun_2_destroy_RunStr[];

void BSFixedString_ctor(uint64_t* storage, const char* text);
void atexit_f(void* target);

struct Object_141245600;

struct ResultObject_141245600
{
    uint64_t name;                            
};

struct ObjectVtable_141245600
{
    void* unk00;                              
    void* unk08;                              
    ResultObject_141245600* (*unk10)(Object_141245600* self);  
};

struct Object_141245600
{
    ObjectVtable_141245600* vtable;           
    uint8_t unk08[4];                         
    uint32_t flags;                           
};

bool FreeCameraState_ShouldHandleEvent(void* unused, Object_141245600* object)
{
    if (DAT_1458ceb28->flag != 0 && DAT_143846358 != 0 && object->flags == 1)
        return true;

    ResultObject_141245600* result = object->vtable->unk10(object);

    uint32_t flags = DAT_145ad4308;
    if ((flags & 1) == 0)
    {
        DAT_145ad4308 = flags | 1;
        BSFixedString_ctor(&DAT_145ad4300, DAT_142cec3c4);
        atexit_f(QRun_2_destroy_RunStr);
    }

    uint64_t name = result->name;
    return name == DAT_145ad4300 ||
           name == strCameraZUp_f ||
           name == strCameraZDown_f ||
           name == strWorldZUp_f ||
           name == strWorldZDown_f ||
           name == strLockToZPlane_f;
}
}   // namespace f4m_141245600

// @f4 0x141245860
// FreeCameraState::HandleEvent   freecamerastate.cpp:280
namespace f4m_141245870 {
class PlayerCamera {
private:
    char cameraState[0x1aa];

public:
    bool useGamepadForFreeCamera;
};

extern PlayerCamera* DAT_1458ceb28;

class ThumbstickEvent {
private:
    char inputEventData[0x30];

public:
    enum THUMBSTICK_ID {
        kLeft = 0xB,
        kRight = 0xC,
    };

    THUMBSTICK_ID thumbstick;
    bool handled;
    float x;
    float y;
};

class FreeCameraState {
public:
    virtual void HandleEvent(const ThumbstickEvent* event);

private:
    struct NiPoint2 {
        NiPoint2(float xValue, float yValue) : x(xValue), y(yValue) {}
        NiPoint2& operator=(const NiPoint2& point) {
            x = point.x;
            y = point.y;
            return *this;
        }

        float x;
        float y;
    };

    char cameraState[0x3c];
    NiPoint2 moveInput;
    NiPoint2 lookInput;
};

// src: PC_PDB_2019 0x141245870
void FreeCameraState::HandleEvent(const ThumbstickEvent* event) {
    if (DAT_1458ceb28->useGamepadForFreeCamera) {
        switch (event->thumbstick) {
        case ThumbstickEvent::kLeft:
            moveInput = NiPoint2(event->x, event->y);
            break;
        case ThumbstickEvent::kRight:
            lookInput = NiPoint2(event->x, event->y);
            break;
        }
    }
}
}   // namespace f4m_141245870

// @f4 0x1412458b0
// FreeCameraState::SaveGame   freecamerastate.cpp:300
namespace f4m_1412458c0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* self, const void* src, uint32_t a, uint32_t b, uint32_t c);

struct Src_1412458c0 {
    uint8_t unk00[0x28];
    float f28;
    float f2c;
    float f30;
    uint8_t unk34[8];
    uint8_t unk3c[0x18];
    uint16_t u54;
    uint8_t u56;
    uint8_t u57;
};

struct Dst_1412458c0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FreeCameraState_SaveGame(Src_1412458c0* src, Dst_1412458c0* dst)
{
    uint32_t idx = dst->size + 0xc;
    float f28 = src->f28;
    float f2c = src->f2c;
    float f30 = src->f30;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    uint8_t* p = dst->data + dst->size;
    *reinterpret_cast<float*>(p) = f28;
    *reinterpret_cast<float*>(p + 4) = f2c;
    *reinterpret_cast<float*>(p + 8) = f30;
    dst->size = idx;

    BGSSaveGameBuffer_SaveDataEndian(dst, &src->unk34, 8, 4, 0);
    BGSSaveGameBuffer_SaveDataEndian(dst, &src->unk3c, 8, 4, 0);

    uint32_t idx2 = dst->size + 2;
    uint16_t v54 = src->u54;
    if (idx2 > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx2);
    }
    *reinterpret_cast<uint16_t*>(dst->data + dst->size) = v54;
    dst->size = idx2;

    uint32_t idx3 = idx2 + 1;
    uint8_t v56 = src->u56;
    if (idx3 > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx3);
    }
    *(dst->data + dst->size) = v56;
    dst->size = idx3;

    uint32_t idx4 = idx3 + 1;
    uint8_t v57 = src->u57;
    if (idx4 > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx4);
    }
    *(dst->data + dst->size) = v57;
    dst->size = idx4;
}
}   // namespace f4m_1412458c0

// @f4 0x1412459f0
// FreeCameraState::LoadGame   freecamerastate.cpp:312
namespace f4m_141245a00 {
extern unsigned __int64 DAT_1458ceb28;

// src: PDB 1.10.155 - BSTPoint2<float, BSTPointDefaultOps<float> >
struct BSTPoint2Float
{
    float x;
    float y;
};

// src: PDB 1.10.155 - FreeCameraState layout (TESCameraState base is 0x28 bytes)
struct FreeCameraState
{
    char base[0x28];
    NiPoint3 Translation;       // 0x28
    BSTPoint2Float Rotation;    // 0x34
    BSTPoint2Float UpDown;      // 0x3c
    BSTPoint2Float LeftThumbstick;  // 0x44
    BSTPoint2Float RightThumbstick; // 0x4c
    short iWorldZDirection;     // 0x54
    bool bRunInput;             // 0x56
    bool bLockToZPlane;         // 0x57

    void LoadGame(void* apLoadGameBuffer);  // src: PDB 1.10.155
};

extern "C" bool PlayerCamera_QCameraEquals(unsigned __int64 camera, unsigned int cameraId);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* buffer, void* data, unsigned int size, unsigned int elemSize);

// src: PDB 1.10.155 - FreeCameraState::LoadGame
void FreeCameraState::LoadGame(void* apLoadGameBuffer)
{
    NiPoint3 tempPosition;
    char tempData;
    bool* pLastData;

    if (!PlayerCamera_QCameraEquals(DAT_1458ceb28, 3))
    {
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->Translation, sizeof(this->Translation), sizeof(float));
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->Rotation, 8, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->UpDown, 8, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->iWorldZDirection, 2, 2);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->bRunInput, 1, 1);
        pLastData = &this->bLockToZPlane;
    }
    else
    {
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &tempPosition, sizeof(tempPosition), sizeof(float));
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &tempData, 8, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &tempData, 8, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &tempData, 2, 2);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &tempData, 1, 1);
        pLastData = (bool*)&tempData;
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, pLastData, 1, 1);
}
}   // namespace f4m_141245a00

// @f4 0x141245b20
// FreeCameraState::Revert   freecamerastate.cpp:337
namespace f4m_141245b30 {
// src: PC_PDB_2019 0x141245b30 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and static names, bases, slots, layouts)

class BGSSaveFormBuffer;

// src: PDB 1.10.155 (the virtual destructor; the size, 0x28)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

private:
    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (member, GetRevertOnly; the flag's bit from the game's own copy of GetRevertOnly, 0x14042b580;
// the size, 0x28)
class BGSLoadFormData
{
public:
    bool GetRevertOnly() { return ((usFlags >> 2) & 1) != 0; }

private:
    uint8_t unknown000[0x20];
    unsigned short usFlags;
    uint8_t unknown022[0x6];
};

// src: PDB 1.10.155 (bases)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: PDB 1.10.155 (members, the copy assignment it declares, with its parameter)
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, the copy assignment it declares, with its parameter)
template <class T>
class BSTPoint2Base
{
public:
    BSTPoint2Base& operator=(const BSTPoint2Base& arPointBase)
    {
        x = arPointBase.x;
        y = arPointBase.y;
        return *this;
    }

    T x;
    T y;
};

// src: PDB 1.10.155
template <class T>
class BSTPointDefaultOps
{
};

// src: PDB 1.10.155 (bases)
template <class T, class Ops>
class BSTPoint2 : public BSTPoint2Base<T>, private Ops
{
};

// NiPoint3::ZERO (src: PDB 1.10.155), not named in the shared map
extern const NiPoint3 NiPoint3_ZERO;
// BSTPoint2<float, BSTPointDefaultOps<float> >::ZERO (src: PDB 1.10.155), the one instance this unit reads, not named
// in the shared map
extern const BSTPoint2<float, BSTPointDefaultOps<float> > BSTPoint2_ZERO;

// src: PDB 1.10.155 (the virtual destructor, SaveGame, LoadGame and Revert in slots 14 to 16; the size, 0x28)
class TESCameraState
{
public:
    virtual ~TESCameraState();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (base, members, Revert; the size, 0x58)
class FreeCameraState : public TESCameraState
{
public:
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    NiPoint3 Translation;
    BSTPoint2<float, BSTPointDefaultOps<float> > Rotation;
    BSTPoint2<float, BSTPointDefaultOps<float> > UpDown;
    uint8_t unknown044[0x10];
    short iWorldZDirection;
    bool bRunInput;
    bool bLockToZPlane;
};

// On a revert-only load, puts the camera back at the origin with no rotation or vertical movement and clears its
// direction and input flags.
void FreeCameraState::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer->GetRevertOnly())
    {
        Translation = NiPoint3_ZERO;
        Rotation = BSTPoint2_ZERO;
        UpDown = BSTPoint2_ZERO;
        iWorldZDirection = 0;
        bRunInput = false;
        bLockToZPlane = false;
    }
}
}   // namespace f4m_141245b30

// @f4 0x141245f70
// BGSSaveGameBuffer::SaveData<float>   bgssavegamebuffer.h:102
namespace f4m_141245f80 {
void BGSSaveGameBuffer_SaveDataEndian(void*, void*, void*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveGameBuffer_SaveData(void* p0, void* p1, void* p2, uint32_t p3)
{
    BGSSaveGameBuffer_SaveDataEndian(p0, p1, p2, 4, p3);
}
}   // namespace f4m_141245f80

// @f4 0x142ac35d0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstscattertable.h:163
namespace f4m_142ac35e0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac35e0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ac35e0

// @f4 0x142ac37e0
// `anonymous namespace'::`dynamic initializer for 'strCameraZDown''   freecamerastate.cpp:46
namespace f4m_142ac37f0 {
class BSFixedString;

extern BSFixedString strCameraZDown_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strCameraZDown();

// src: The initializer's string literal supplies the name.
void InitializeCameraZDownFixedString()
{
    BSFixedString_ctor(&strCameraZDown_f, "CameraZDown");
    atexit_f(destroy_strCameraZDown);
}
}   // namespace f4m_142ac37f0

// @f4 0x142ac3810
// `anonymous namespace'::`dynamic initializer for 'strCameraZUp''   freecamerastate.cpp:45
namespace f4m_142ac3820 {
class BSFixedString;

extern BSFixedString strCameraZUp_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strCameraZUp();

// src: The initializer's string literal supplies the name.
void InitializeCameraZUpFixedString()
{
    BSFixedString_ctor(&strCameraZUp_f, "CameraZUp");
    atexit_f(destroy_strCameraZUp);
}
}   // namespace f4m_142ac3820

// @f4 0x142ac3840
// `anonymous namespace'::`dynamic initializer for 'strLockToZPlane''   freecamerastate.cpp:49
namespace f4m_142ac3850 {
class BSFixedString;

extern BSFixedString strLockToZPlane_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strLockToZPlane();

// src: The initializer's string literal supplies the name.
void InitializeLockToZPlaneFixedString()
{
    BSFixedString_ctor(&strLockToZPlane_f, "LockToZPlane");
    atexit_f(destroy_strLockToZPlane);
}
}   // namespace f4m_142ac3850

// @f4 0x142ac3870
// `anonymous namespace'::`dynamic initializer for 'strWorldZDown''   freecamerastate.cpp:48
namespace f4m_142ac3880 {
class BSFixedString;

extern BSFixedString strWorldZDown_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_strWorldZDown();
extern int atexit_f(void (*cleanup)());

void init_strWorldZDown()
{
    BSFixedString_ctor(&strWorldZDown_f, "WorldZDown");
    atexit_f(destroy_strWorldZDown);
}
}   // namespace f4m_142ac3880

// @f4 0x142ac38a0
// `anonymous namespace'::`dynamic initializer for 'strWorldZUp''   freecamerastate.cpp:47
namespace f4m_142ac38b0 {
class BSFixedString;

extern BSFixedString strWorldZUp_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_strWorldZUp();
extern int atexit_f(void (*cleanup)());

void init_strWorldZUp()
{
    BSFixedString_ctor(&strWorldZUp_f, "WorldZUp");
    atexit_f(destroy_strWorldZUp);
}
}   // namespace f4m_142ac38b0

// @f4 0x142beecb0
// `anonymous namespace'::`dynamic atexit destructor for 'strCameraZDown''
namespace f4m_142beecc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCameraZDown_f;
void BSFixedString_dtor(void *object);

void destroy_strCameraZDown() { BSFixedString_dtor(&strCameraZDown_f); }
}   // namespace f4m_142beecc0

// @f4 0x142beecc0
// `anonymous namespace'::`dynamic atexit destructor for 'strCameraZUp''
namespace f4m_142beecd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCameraZUp_f;
void BSFixedString_dtor(void *object);

void destroy_strCameraZUp() { BSFixedString_dtor(&strCameraZUp_f); }
}   // namespace f4m_142beecd0

// @f4 0x142beecd0
// `anonymous namespace'::`dynamic atexit destructor for 'strLockToZPlane''
namespace f4m_142beece0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strLockToZPlane_f;
void BSFixedString_dtor(void *object);

void destroy_strLockToZPlane() { BSFixedString_dtor(&strLockToZPlane_f); }
}   // namespace f4m_142beece0

// @f4 0x142beece0
// `anonymous namespace'::`dynamic atexit destructor for 'strWorldZDown''
namespace f4m_142beecf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strWorldZDown_f;
void BSFixedString_dtor(void *object);

void destroy_strWorldZDown() { BSFixedString_dtor(&strWorldZDown_f); }
}   // namespace f4m_142beecf0

// @f4 0x142beecf0
// `anonymous namespace'::`dynamic atexit destructor for 'strWorldZUp''
namespace f4m_142beed00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strWorldZUp_f;
void BSFixedString_dtor(void *object);

void destroy_strWorldZUp() { BSFixedString_dtor(&strWorldZUp_f); }
}   // namespace f4m_142beed00
