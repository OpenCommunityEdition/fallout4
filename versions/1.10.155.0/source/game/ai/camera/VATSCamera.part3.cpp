#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "Actor.h"
#include <string.h>
#include <math.h>
#include "BSTArray.h"
#include <new>

// @f4 0x14083dc70
// VATSCamera::BaseCamera::InitCameraRoot   vatscamera.cpp:129
namespace f4m_14083dc80 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int uiNewRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& ptr)
    {
        return operator=(ptr.m_pObject);
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiNode : public NiRefObject
{
};

class VATSCamera
{
public:
    struct StateOutput
    {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
    };

    class BaseState;
    class IStateTransitionCallback;

    class BaseCamera
    {
    public:
        void InitCameraRoot(const NiPointer<NiNode>& aspRoot, const NiPoint3& arInitialPosition,
                            const NiMatrix3& arInitialRotation, float afInitialFOV);

        StateOutput CurrentStateData;
        StateOutput PrevStateData;
        BaseState* pCurrentState;
        IStateTransitionCallback* pStateTransitionCallback;
        NiPointer<NiNode> spRoot;
    };
};

// src: PC_PDB_2019 0x14083dc80
void VATSCamera::BaseCamera::InitCameraRoot(const NiPointer<NiNode>& aspRoot, const NiPoint3& arInitialPosition,
                                            const NiMatrix3& arInitialRotation, float afInitialFOV)
{
    spRoot = aspRoot;
    CurrentStateData.Translation = arInitialPosition;
    CurrentStateData.Rotation = arInitialRotation;
    CurrentStateData.fFOV = afInitialFOV;
    PrevStateData = CurrentStateData;
}
}   // namespace f4m_14083dc80

// @f4 0x14083dde0
// VATSCamera::BaseCamera::SetCurrentState   vatscamera.cpp:143
namespace f4m_14083ddf0 {
// addr: 0x14083ddf0
// src: public symbol name, PC_PDB_2019 0x14083ddf0

class BaseState_14083ddf0;
struct NiPoint3_14083ddf0 {
    float x, y, z;
    NiPoint3_14083ddf0(const NiPoint3_14083ddf0& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3_14083ddf0& operator=(const NiPoint3_14083ddf0& rhs) { x = rhs.x; y = rhs.y; z = rhs.z; return *this; }
};
struct CameraVector_14083ddf0 {
    unsigned type;
    NiPoint3_14083ddf0 value;
    CameraVector_14083ddf0& operator=(CameraVector_14083ddf0 src) { type = src.type; value = src.value; return *this; }
};
struct PosPoint_14083ddf0 {
    float x, y, z;
    PosPoint_14083ddf0(const PosPoint_14083ddf0& r) { y = r.y; x = r.x; z = r.z; }
    PosPoint_14083ddf0& operator=(const PosPoint_14083ddf0& r) { x = r.x; y = r.y; z = r.z; return *this; }
};
struct PosVec_14083ddf0 {
    unsigned type;
    PosPoint_14083ddf0 value;
    PosVec_14083ddf0& operator=(PosVec_14083ddf0 s) { value.x = s.value.x; value.y = s.value.y; type = s.type; value.z = s.value.z; return *this; }
};
struct StateOutput_14083ddf0 {
    PosVec_14083ddf0 position;
    CameraVector_14083ddf0 target, rotation;
    float fieldOfView, roll, blend, distance;
};
struct IStateTransitionCallback_14083ddf0 {
    virtual ~IStateTransitionCallback_14083ddf0();
    virtual void OnTransition();
};
class BaseCamera_14083ddf0 {
    StateOutput_14083ddf0 CurrentStateData, PrevStateData;
    BaseState_14083ddf0* pCurrentState;
    IStateTransitionCallback_14083ddf0* pStateTransitionCallback;
    void* spRoot;
    float fTransitionDurationSec, fTransitionElapsedSec;
    bool bApplyTransform, bStateFirstUpdate;
public:
    void VATSCamera_BaseCamera_SetCurrentState(BaseState_14083ddf0* apState, float afTransitionSec);
};

void BaseCamera_14083ddf0::VATSCamera_BaseCamera_SetCurrentState(BaseState_14083ddf0* apState, float afTransitionSec) {
    if (pCurrentState) {
        PrevStateData = CurrentStateData;
        if (pStateTransitionCallback) pStateTransitionCallback->OnTransition();
    }
    fTransitionDurationSec = afTransitionSec;
    fTransitionElapsedSec = 0;
    pCurrentState = apState;
    bStateFirstUpdate = true;
}
}   // namespace f4m_14083ddf0

// @f4 0x14083dee0
// VATSCamera::BaseCamera::BaseCamera   vatscamera.cpp:40
namespace f4m_14083def0 {
// src: reasoned layout for the three aligned rows of the rotation matrix
struct __declspec(align(16)) CameraRotation
{
    float rows[3][4];
};

extern const CameraRotation NiMatrix3_IDENTITY;
extern const NiPoint3 NiPoint3_ZERO;

class NiNode;

template <class T>
class NiPointer
{
public:
    NiPointer() : object(nullptr) {}

private:
    T* object; // src: reasoned name for the stored pointer
};

namespace VATSCamera
{
class BaseState;
class IStateTransitionCallback;

// src: PC_PDB_2019, BaseCamera field types
struct StateOutput
{
    // src: reasoned names from the three aligned rotation rows and three position coordinates
    CameraRotation rotation;
    NiPoint3 position;
    uint32_t flags; // src: reasoned name for the zero-initialized camera output word

    StateOutput()
    {
        _mm_store_ps(rotation.rows[0], _mm_load_ps(NiMatrix3_IDENTITY.rows[0]));
        _mm_store_ps(rotation.rows[1], _mm_load_ps(NiMatrix3_IDENTITY.rows[1]));
        _mm_store_ps(rotation.rows[2], _mm_load_ps(NiMatrix3_IDENTITY.rows[2]));
        _mm_store_ss(&position.x, _mm_load_ss(&NiPoint3_ZERO.x));
        _mm_store_ss(&position.y, _mm_load_ss(&NiPoint3_ZERO.y));
        _mm_store_ss(&position.z, _mm_load_ss(&NiPoint3_ZERO.z));
        flags = 0;
    }
};

// src: PC_PDB_2019, BaseCamera layout
class BaseCamera
{
protected:
    BaseCamera();

    StateOutput CurrentStateData;
    StateOutput PrevStateData;
    BaseState* pCurrentState;
    IStateTransitionCallback* pStateTransitionCallback;
    NiPointer<NiNode> spRoot;
    float fTransitionDurationSec;
    float fTransitionElapsedSec;
    bool bApplyTransform;
    bool bStateFirstUpdate;
};
}

// src: PC_PDB_2019 0x14083def0
VATSCamera::BaseCamera::BaseCamera()
    : pCurrentState(nullptr),
      pStateTransitionCallback(nullptr),
      fTransitionDurationSec(0.0f),
      fTransitionElapsedSec(0.0f),
      bApplyTransform(true),
      bStateFirstUpdate(false)
{
}
}   // namespace f4m_14083def0

// @f4 0x14083dfb0
// VATSCamera::BaseCamera::~BaseCamera   vatscamera.cpp:44
namespace f4m_14083dfc0 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedAt90 {
public:
    virtual ~CountedAt90();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object holding a counted reference at +0x90.
struct HolderAt90 {
    char unk00[0x90];
    CountedAt90* object;  // 90
};

// src: reasoned name (a member release, written out). Releases the counted reference at +0x90.
void VATSCamera_BaseCamera_dtor(HolderAt90* holder)
{
    CountedAt90* held = holder->object;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        held->DeleteThis();
    }
}
}   // namespace f4m_14083dfc0

// @f4 0x14083dfe0
// VATSCamera::Camera::Camera   vatscamera.cpp:174
namespace f4m_14083dff0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void VATSCamera_BaseCamera_ctor();
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void VATSCamera_LookAtCameraState_ctor(uint64_t);
void VATSCamera_StationaryCameraState_ctor(uint64_t);
void VATSCamera_ActorLookCameraState_ctor(uint64_t);

int64_t VATSCamera_Camera_ctor(int64_t argument1)

{
  int64_t value1;
  
  VATSCamera_BaseCamera_ctor();
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  value1 = MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(0x250),(uint64_t)(0),(uint64_t)(0));
  if (value1 != 0) {
    VATSCamera_LookAtCameraState_ctor((uint64_t)(value1));
    VATSCamera_StationaryCameraState_ctor((uint64_t)(value1 + 0x140));
    VATSCamera_ActorLookCameraState_ctor((uint64_t)(value1 + 0x1b0));
    *(int64_t *)(argument1 + 0xb0) = value1;
    return argument1;
  }
  *(uint64_t *)(argument1 + 0xb0) = 0;
  return argument1;
}
}   // namespace f4m_14083dff0

// @f4 0x14083e090
// VATSCamera::Camera::~Camera   vatscamera.cpp:180
namespace f4m_14083e0a0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct CameraRefObject
{
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;
};

namespace VATSCamera {

class LookAtCameraState
{
public:
    virtual ~LookAtCameraState() throw();
    char pad08[0x138];
};

class BaseState
{
public:
    virtual ~BaseState() throw();
    char pad08[0x68];
};

class ActorLookCameraState
{
public:
    virtual ~ActorLookCameraState() throw();
    char pad08[0x68];
};

struct CameraData
{
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    LookAtCameraState lookAt;           // 0x000
    BaseState base;                     // 0x140
    ActorLookCameraState actorLook;     // 0x1b0
};

class BaseCamera
{
public:
    char pad00[0x90];
    CameraRefObject* spRef;             // 0x90
    char pad98[0x18];
};

class Camera : public BaseCamera
{
public:
    ~Camera() throw();

    CameraData* pData;                  // 0xb0
};

// src: PC_PDB_2019 0x14083e0a0
Camera::~Camera() throw()
{
    delete pData;
    pData = 0;
    CameraRefObject* ref = spRef;
    if (ref && AtomicDecrement(&ref->refCount) == 0)
        ref->DeleteThis();
}

}
}   // namespace f4m_14083e0a0

// @f4 0x14083e130
// VATSCamera::Camera::GetState<VATSCamera::LookAtCameraState>   vatscamera.cpp:186
namespace f4m_14083e140 {
// src: reasoned name. An object with a void* field at +0xb0.
struct FieldHolder_ptr_b0 {
    char unk00[0xb0];
    void* field;  // b0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* VATSCamera_Camera_GetState(const FieldHolder_ptr_b0* holder)
{
    return holder->field;
}
}   // namespace f4m_14083e140

// @f4 0x14083e140
// VATSCamera::Camera::GetState<VATSCamera::StationaryCameraState>   vatscamera.cpp:187
namespace f4m_14083e150 {
// VATSCamera_Camera_GetState_2: returns the address of the part at +0x140 of the object held at +0xB0.
// src: reasoned (name unknown)
struct Part_14083e150 {
    uint64_t unk00;  // 00
};

struct Inner_14083e150 {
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
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    Part_14083e150 part;  // 140
};

struct Object_14083e150 {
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
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    Inner_14083e150* inner;  // B0

    Part_14083e150* VATSCamera_Camera_GetState_2();
};

Part_14083e150* Object_14083e150::VATSCamera_Camera_GetState_2()
{
    return &inner->part;
}
}   // namespace f4m_14083e150

// @f4 0x14083e160
// VATSCamera::Camera::GetState<VATSCamera::ActorLookCameraState>   vatscamera.cpp:188
namespace f4m_14083e170 {
// VATSCamera_Camera_GetState_3: returns the address of the part at +0x1B0 of the object held at +0xB0.
// src: reasoned (name unknown)
struct Part_14083e170 {
    uint64_t unk00;  // 00
};

struct Inner_14083e170 {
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
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    Part_14083e170 part;  // 1B0
};

struct Object_14083e170 {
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
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    Inner_14083e170* inner;  // B0

    Part_14083e170* VATSCamera_Camera_GetState_3();
};

Part_14083e170* Object_14083e170::VATSCamera_Camera_GetState_3()
{
    return &inner->part;
}
}   // namespace f4m_14083e170

// @f4 0x14083e170
// VATSCamera::CameraData::CameraData
namespace f4m_14083e180 {
// src: reasoned name. A record of three parts.
struct ThreePartRecord_0_140_1b0 {
    void* part0;  // 0
    char unk8[0x138];
    void* part140;  // 140
    char unk148[0x68];
    void* part1b0;  // 1b0
};

void VATSCamera_StationaryCameraState_ctor(void* part);  // constructs one part
void VATSCamera_LookAtCameraState_ctor(void* part);  // constructs one part
void VATSCamera_ActorLookCameraState_ctor(void* part);  // constructs one part

// src: reasoned name (one instance of a constructor, written out as a free function). Constructs the three parts and returns the record.
ThreePartRecord_0_140_1b0* VATSCamera_CameraData_ctor(ThreePartRecord_0_140_1b0* record)
{
    VATSCamera_LookAtCameraState_ctor(&record->part0);
    VATSCamera_StationaryCameraState_ctor(&record->part140);
    VATSCamera_ActorLookCameraState_ctor(&record->part1b0);
    return record;
}
}   // namespace f4m_14083e180

// @f4 0x14083e240
// VATSCamera::CameraData::~CameraData
namespace f4m_14083e250 {
// src: reasoned name. A record of three parts.
struct ThreePartRecord_0_140_1b0 {
    void* part0;  // 0
    char unk8[0x138];
    void* part140;  // 140
    char unk148[0x68];
    void* part1b0;  // 1b0
};

void VATSCamera_BaseState_dtor(void* part);  // destroys one part
void VATSCamera_LookAtCameraState_dtor(void* part);  // destroys one part
void VATSCamera_ActorLookCameraState_dtor(void* part);  // destroys one part

// src: reasoned name (one instance of a destructor, written out as a free function). Destroys the three parts, last first.
void VATSCamera_CameraData_dtor(ThreePartRecord_0_140_1b0* record)
{
    VATSCamera_ActorLookCameraState_dtor(&record->part1b0);
    VATSCamera_BaseState_dtor(&record->part140);
    VATSCamera_LookAtCameraState_dtor(&record->part0);
}
}   // namespace f4m_14083e250

// @f4 0x14083e280
// VATSCamera::StateOutput::operator=
namespace f4m_14083e290 {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class VATSCamera
{
public:
    struct StateOutput
    {
        StateOutput& operator=(const StateOutput& __that);

        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
    };
};

// src: PC_PDB_2019 0x14083e290
VATSCamera::StateOutput& VATSCamera::StateOutput::operator=(const StateOutput& __that)
{
    Rotation = __that.Rotation;
    Translation = __that.Translation;
    fFOV = __that.fFOV;
    return *this;
}
}   // namespace f4m_14083e290

// @f4 0x14083e310
// VATSCamera::CameraData::`scalar deleting destructor'
namespace f4m_14083e320 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void VATSCamera_ActorLookCameraState_dtor(void* member) throw(); // destroys the member at 0x1B0
void VATSCamera_BaseState_dtor(void* member) throw(); // destroys the member at 0x140

// src: reasoned
struct Object_14083e320
{
    Object_14083e320* VATSCamera_CameraData_scalar_deleting_destructor(uint32_t flags);

    uint8_t base[0x140];      // 0x000, the base class part
    uint8_t member140[0x70];  // 0x140
    uint8_t member1B0[0x10];  // 0x1B0
};

void VATSCamera_LookAtCameraState_dtor(Object_14083e320* object) throw(); // base class destructor

// Scalar deleting destructor: destroys the members and the base part, then frees the block when asked.
Object_14083e320* Object_14083e320::VATSCamera_CameraData_scalar_deleting_destructor(uint32_t flags)
{
    VATSCamera_ActorLookCameraState_dtor(member1B0);
    VATSCamera_BaseState_dtor(member140);
    VATSCamera_LookAtCameraState_dtor(this);
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_14083e320

// @f4 0x142a6f670
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a6f680 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a6f680

// @f4 0x142a6f690
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a6f6a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a6f6a0

// @f4 0x142a6f6b0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a6f6c0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a6f6c0

// @f4 0x142a6f6d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a6f6e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a6f6e0

// @f4 0x142a6f6f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a6f700 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a6f700
