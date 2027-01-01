#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141247a90
// HorseCameraState::ProcessWeaponDrawnChange   horsecamerastate.cpp:237
namespace f4m_141247aa0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};


// src: PC_PDB_2019 (TESRace: the horse camera offset at 0x1f4; field name assumed)
class TESRace
{
public:
    char cRaceData[0x1f4];
    NiPoint3 kHorseCameraOffset;   // 0x1f4
};

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20, the race at 0x418)
class Actor
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cActorData[0x418 - 0x30];
    TESRace* pRace;                       // 0x418
};

extern SettingT<INISettingCollection> fOverShoulderHorsePosX_G;
extern SettingT<INISettingCollection> fOverShoulderHorsePosZ_G_f;   // fOverShoulderHorsePosZ (the map does not name it)
extern SettingT<INISettingCollection> fOverShoulderHorseAddY_G;
extern SettingT<GameSettingCollection> fOverShoulderRangedMountedPosX_G;
extern SettingT<GameSettingCollection> fOverShoulderRangedMountedPosZ_G;
extern SettingT<GameSettingCollection> fOverShoulderRangedMountedAddY_G;

// src: PC_PDB_2019 (ThirdPersonState: the camera position offsets at 0x60 and 0x6c; field names assumed)
class ThirdPersonState
{
public:
    virtual ~ThirdPersonState();
    virtual void ProcessWeaponDrawnChange(bool abDrawn);

    char cStateData[0x60 - 8];
    NiPoint3 kPosOffsetActual;          // 0x60
    NiPoint3 kPosOffsetExpected;        // 0x6c
    char cStateData2[0x138 - 0x78];
};

// src: PC_PDB_2019 (HorseCameraState, 328 bytes: hMount at 0x138)
class HorseCameraState : public ThirdPersonState
{
public:
    void Init();
    virtual void ProcessWeaponDrawnChange(bool abDrawn);

    BSPointerHandle<Actor> hMount;      // 0x138
    float fLastHorseHeading;            // 0x13c
    bool bAtMaxHorseAngle;              // 0x140
};

// Moves the camera over the shoulder for a drawn weapon, else back to the mount race's (or the default) offset.
// src: PC_PDB_2019 0x141247aa0
void HorseCameraState::ProcessWeaponDrawnChange(bool abDrawn)
{
    if (abDrawn)
    {
        const float fY = fOverShoulderRangedMountedAddY_G.uValue.f;
        const float fZ = fOverShoulderRangedMountedPosZ_G.uValue.f;
        kPosOffsetActual.x = fOverShoulderRangedMountedPosX_G.uValue.f;
        kPosOffsetActual.y = fY;
        kPosOffsetActual.z = fZ;
        return;
    }
    NiPointer<Actor> spmount;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMount, spmount);
    if (spmount && spmount->pRace)
        kPosOffsetActual = spmount->pRace->kHorseCameraOffset;
    else
    {
        const float fY = fOverShoulderHorseAddY_G.uValue.f;
        const float fZ = fOverShoulderHorsePosZ_G_f.uValue.f;
        kPosOffsetActual.x = fOverShoulderHorsePosX_G.uValue.f;
        kPosOffsetActual.y = fY;
        kPosOffsetActual.z = fZ;
    }
}
}   // namespace f4m_141247aa0

// @f4 0x141247b80
// HorseCameraState::Init   horsecamerastate.cpp:68
namespace f4m_141247b90 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};


// src: PC_PDB_2019 (TESRace: the horse camera offset at 0x1f4; field name assumed)
class TESRace
{
public:
    char cRaceData[0x1f4];
    NiPoint3 kHorseCameraOffset;   // 0x1f4
};

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20, the race at 0x418)
class Actor
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cActorData[0x418 - 0x30];
    TESRace* pRace;                       // 0x418
};

extern SettingT<INISettingCollection> fOverShoulderHorsePosX_G;
extern SettingT<INISettingCollection> fOverShoulderHorsePosZ_G_f;   // fOverShoulderHorsePosZ (the map does not name it)
extern SettingT<INISettingCollection> fOverShoulderHorseAddY_G;

// src: PC_PDB_2019 (ThirdPersonState: the camera position offsets at 0x60 and 0x6c; field names assumed)
class ThirdPersonState
{
public:
    char cStateData[0x60];
    NiPoint3 kPosOffsetActual;          // 0x60
    NiPoint3 kPosOffsetExpected;        // 0x6c
    char cStateData2[0x138 - 0x78];
};

// src: PC_PDB_2019 (HorseCameraState, 328 bytes: hMount at 0x138)
class HorseCameraState : public ThirdPersonState
{
public:
    void Init();

    BSPointerHandle<Actor> hMount;      // 0x138
    float fLastHorseHeading;            // 0x13c
    bool bAtMaxHorseAngle;              // 0x140
};

// Starts the camera at the mount race's camera offset, or at the default offset from the settings.
// src: PC_PDB_2019 0x141247b90
void HorseCameraState::Init()
{
    NiPointer<Actor> spmount;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMount, spmount);
    if (spmount && spmount->pRace)
        kPosOffsetExpected = spmount->pRace->kHorseCameraOffset;
    else
    {
        const float fY = fOverShoulderHorseAddY_G.uValue.f;
        const float fZ = fOverShoulderHorsePosZ_G_f.uValue.f;
        kPosOffsetExpected.x = fOverShoulderHorsePosX_G.uValue.f;
        kPosOffsetExpected.y = fY;
        kPosOffsetExpected.z = fZ;
    }
    kPosOffsetActual = kPosOffsetExpected;
}
}   // namespace f4m_141247b90

// @f4 0x142ac3f60
// `anonymous namespace'::`dynamic initializer for 'fHorseMaxAngleRadsC''   horsecamerastate.cpp:46
namespace f4m_142ac3f70 {
extern float DAT_143804b18;
extern float DEG_TO_RAD;
extern float fHorseMaxAngleRadsC_f;

// src: REASONED; Initializes the static value with the product.
void init_fHorseMaxAngleRadsC() {
    fHorseMaxAngleRadsC_f = DEG_TO_RAD * DAT_143804b18;
}
}   // namespace f4m_142ac3f70
