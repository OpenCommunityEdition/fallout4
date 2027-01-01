#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141247700
// HorseCameraState::Begin   horsecamerastate.cpp:80
namespace f4m_141247710 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HorseHandleRefObject {
public:
    virtual ~HorseHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HorseReference {
    uint8_t unk00[0x20];
    HorseHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct HorseReferencePointer {
    HorseReference* object;

};

// src: modding community (the reference's handle reference released)
inline void ReleaseHorse(HorseReference* horse) throw()
{
    if (horse) {
        HorseHandleRefObject* ref = &horse->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, HorseReferencePointer& reference) throw();  // looks the handle up (modding community: LookupREFRByHandle)

// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class CameraTargetHandleRefObject {
public:
    virtual ~CameraTargetHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: vtable slot 199 gives a float; its BSHandleRefObject base at +0x20)
class CameraTargetReference {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual float v199();

    uint8_t unk08[0x18];
    CameraTargetHandleRefObject handleRef;  // 20
};

// src: RTTI (.?AVHorseCameraState@@, a ThirdPersonState); fields from this function
struct HorseCameraStateUpdateView {
    uint8_t unk000[0x138];
    uint32_t horseHandle;   // 138
    float unk13C;           // 13C (the horse's slot-199 value, 0 without a horse)
};

void ThirdPersonState_Begin(HorseCameraStateUpdateView* state) throw();  // ThirdPersonState's update

// src: RTTI (slot 9 of HorseCameraState's vtable); the function's name is not known. Runs the base update, then keeps
// the horse's slot-199 value (0 without a horse) at +0x13C.
void HorseCameraState_Begin(HorseCameraStateUpdateView* state)
{
    ThirdPersonState_Begin(state);
    HorseReferencePointer pointer;
    pointer.object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(state->horseHandle, pointer);
    HorseReference* horse = pointer.object;
    state->unk13C = horse ? reinterpret_cast<CameraTargetReference*>(horse)->v199() : 0.0f;
    ReleaseHorse(horse);
}
}   // namespace f4m_141247710

// @f4 0x141247980
// HorseCameraState::LoadGame   horsecamerastate.cpp:214
namespace f4m_141247990 {
class HorseCameraStateLoadBuffer;
void BGSLoadGameBuffer_LoadDataEndian(HorseCameraStateLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);  // reads raw bytes
void BGSLoadGameBuffer_LoadFormID(HorseCameraStateLoadBuffer* buffer, uint32_t* handle);                                 // reads a reference handle

// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HorseHandleRefObject {
public:
    virtual ~HorseHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HorseReference {
    uint8_t unk00[0x20];
    HorseHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct HorseReferencePointer {
    HorseReference* object;

};

// src: modding community (the reference's handle reference released)
inline void ReleaseHorse(HorseReference* horse) throw()
{
    if (horse) {
        HorseHandleRefObject* ref = &horse->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}

class PlayerCamera;
extern PlayerCamera* DAT_1458ceb28;  // the player camera (modding community: PlayerCamera singleton)
bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, HorseReferencePointer& reference) throw();  // looks the handle up (modding community: LookupREFRByHandle)
void PlayerCamera_SetCameraTarget(PlayerCamera* camera, HorseReference* horse) throw();             // sets the camera's horse

// src: RTTI (.?AVHorseCameraState@@, a ThirdPersonState); fields from this function
struct HorseCameraStateLoadView {
    uint8_t unk000[0x138];
    uint32_t horseHandle;   // 138
    uint32_t unk13C;        // 13C
    uint8_t unk140;         // 140
};

void ThirdPersonState_LoadGame(HorseCameraStateLoadView* state, HorseCameraStateLoadBuffer* buffer);  // ThirdPersonState's load

// src: RTTI (slot 15 of HorseCameraState's vtable); the function's name is not known. Loads the base state, the byte
// at +0x140, the horse's handle at +0x138 and the field at +0x13C, then hands the horse (when the handle resolves)
// to the player camera.
void HorseCameraState_LoadGame(HorseCameraStateLoadView* state, HorseCameraStateLoadBuffer* buffer)
{
    ThirdPersonState_LoadGame(state, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &state->unk140, 1, 1);
    BGSLoadGameBuffer_LoadFormID(buffer, &state->horseHandle);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &state->unk13C, 4, 4);
    HorseReferencePointer pointer;
    pointer.object = 0;
    bool found = BSPointerHandleManagerInterface_GetSmartPointer(state->horseHandle, pointer);
    HorseReference* horse = pointer.object;
    if (found) {
        PlayerCamera_SetCameraTarget(DAT_1458ceb28, horse);
    }
    ReleaseHorse(horse);
}
}   // namespace f4m_141247990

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
