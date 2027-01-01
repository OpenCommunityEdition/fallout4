#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141247550
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141247560 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141247560

// @f4 0x1412475a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412475b0 {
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
}   // namespace f4m_1412475b0

// @f4 0x141247610
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_141247620 {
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
}   // namespace f4m_141247620

// @f4 0x141247670
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_141247680 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_141247680;

class Checker_141247680 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_141247680* a_item);  // 20
};

struct Callback_141247680 {
    bool*              result;   // 00
    Checker_141247680* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_141247680* a_item);
};

uint32_t Callback_141247680::lambda_8070c6ed_op_call(void* a_key, Item_141247680* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_141247680

// @f4 0x1412476b0
// HorseCameraState::HorseCameraState   horsecamerastate.cpp:55
namespace f4m_1412476c0 {
struct TESCamera;

// The default camera-state value.  src: reasoned name
extern "C" int BSUntypedPointerHandle_hNull;

// The third-person camera state base.  src: RTTI
class ThirdPersonState
{
public:
    ThirdPersonState(TESCamera* aCamera, unsigned int a3);
    virtual void Slot00();

    char m_pad08[0x130];  // 0x08
};

// The horse camera state.  src: RTTI (??_7HorseCameraState@@6B@)
class HorseCameraState : public ThirdPersonState
{
public:
    HorseCameraState(TESCamera* aCamera, unsigned int a3);
    virtual void Slot00();

    volatile unsigned int m_138;    // 0x138
    volatile unsigned int m_13c;    // 0x13c
    volatile unsigned char m_b140;  // 0x140
};

// Initialises the horse camera state.
// src: reasoned name
HorseCameraState::HorseCameraState(TESCamera* aCamera, unsigned int a3)
    : ThirdPersonState(aCamera, a3)
{
    m_138 = BSUntypedPointerHandle_hNull;
    m_13c = 0;
    m_b140 = 0;
}
}   // namespace f4m_1412476c0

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

// @f4 0x141247780
// HorseCameraState::End   horsecamerastate.cpp:92
namespace f4m_141247790 {
// An object with a byte flag at +0x140.  src: reasoned name
struct Object {
    char unknown000[0x140];
    uint8_t flag;

    void HorseCameraState_End();
};

void ThirdPersonState_End(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::HorseCameraState_End()
{
    ThirdPersonState_End(this);
    flag = 0;
}
}   // namespace f4m_141247790

// @f4 0x1412477b0
// HorseCameraState::GetFreeRotationMode   horsecamerastate.cpp:100
namespace f4m_1412477c0 {
// The horse camera rotates freely when the third-person state's free rotation is on or the player controls hold the
// toggle-POV state.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESCamera.h and PlayerControls.h.
class PlayerControls;
extern PlayerControls* DAT_1459da218;   // PlayerControls::singleton (src: CommonLibF4 PlayerControls.h, id 544871)

struct PlayerControlsData
{
    unsigned char unknown00[0x46];
    bool togglePOV;
};

class PlayerControls
{
public:
    static PlayerControls* GetSingleton() { return DAT_1459da218; }   // src: CommonLibF4 PlayerControls.h

    unsigned char unknown000[0x44];
    PlayerControlsData data;
};

// src: RTTI (ThirdPersonState)
class ThirdPersonState
{
public:
    virtual ~ThirdPersonState();

    unsigned char unknown008[0x120];
    bool freeRotationEnabled;
};

// src: RTTI (HorseCameraState)
class HorseCameraState : public ThirdPersonState
{
public:
    bool HorseCameraState_GetFreeRotationMode() const;   // GetFreeRotationMode (src: CommonLibF4 TESCamera.h, slot 0x12)
};

bool HorseCameraState::HorseCameraState_GetFreeRotationMode() const
{
    return freeRotationEnabled || PlayerControls::GetSingleton()->data.togglePOV;
}
}   // namespace f4m_1412477c0

// @f4 0x1412477e0
// HorseCameraState::SetFreeRotationMode   horsecamerastate.cpp:158
namespace f4m_1412477f0 {
class HorseCameraState;

void HorseCameraState_SetFreeRotationMode(HorseCameraState*)
{
}
}   // namespace f4m_1412477f0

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

// @f4 0x141247a50
// HorseCameraState::Revert   horsecamerastate.cpp:229
namespace f4m_141247a60 {
// Stand-in for the horse camera state; only the fields this function touches are named.
// src: modding community (CommonLibF4) - BSUntypedPointerHandle: a 32-bit handle assigned from its raw value
struct BSUntypedPointerHandle {
    uint32_t value;
    BSUntypedPointerHandle& operator=(uint32_t handle) { value = handle; return *this; }
};

struct HorseCameraState {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
    uint64_t field_70;
    uint64_t field_78;
    uint64_t field_80;
    uint64_t field_88;
    uint64_t field_90;
    uint64_t field_98;
    uint64_t field_a0;
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
    uint64_t field_c0;
    uint64_t field_c8;
    uint64_t field_d0;
    uint64_t field_d8;
    uint64_t field_e0;
    uint64_t field_e8;
    uint64_t field_f0;
    uint64_t field_f8;
    uint64_t field_100;
    uint64_t field_108;
    uint64_t field_110;
    uint64_t field_118;
    uint64_t field_120;
    uint64_t field_128;
    uint64_t field_130;
    BSUntypedPointerHandle target;
    uint32_t field_13c;
    uint8_t field_140;
};

// src: modding community (F4SE) - g_invalidRefHandle
extern uint32_t BSUntypedPointerHandle_hNull;
void ThirdPersonState_Revert(HorseCameraState* state);

// Resets the horse camera state: runs the base reset, then clears the flag byte and stores the invalid handle
// with a zeroed companion field.
void HorseCameraState_Revert(HorseCameraState* state) {
    ThirdPersonState_Revert(state);
    state->field_140 = 0;
    state->target = BSUntypedPointerHandle_hNull;
    state->field_13c = 0;
}
}   // namespace f4m_141247a60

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

// @f4 0x141247b70
// HorseCameraState::SetMount   horsecamerastate.cpp:60
namespace f4m_141247b80 {
// src: reasoned - copy int from arg2 into 0x138
void HorseCameraState_SetMount(void* self, void* other)
{
    *(int*)((char*)self + 0x138) = *(int*)other;
}
}   // namespace f4m_141247b80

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

// @f4 0x141248080
// <lambda_8109cdb982179831f5da6aba36abcbfb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141248090 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8109cdb9_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141248090

// @f4 0x141248100
// <lambda_00b64369905daa6424c1fa7b36312ccc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141248110 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_00b64369_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141248110

// @f4 0x141248190
// <lambda_a1ef0ed484d297e6fa6e6d07be7c49b7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412481a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_a1ef0ed4_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412481a0

// @f4 0x1412481b0
// <lambda_a1ef0ed484d297e6fa6e6d07be7c49b7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412481c0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_a1ef0ed4(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412481c0

// @f4 0x141248200
// <lambda_8e34e2b4fd9b46490c7187e1984ae022>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141248210 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141248210 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141248210 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141248210* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry141248210* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_8e34e2b4_op_call(void* context, Entry141248210** item)
{
    EntryManager141248210* manager = DAT_1438ccfd0;
    Entry141248210* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141248210

// @f4 0x141248250
// <lambda_8e34e2b4fd9b46490c7187e1984ae022>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141248260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8e34e2b4(ManagedObject* const& object)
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
}   // namespace f4m_141248260

// @f4 0x1412482b0
// HorseCameraState::~HorseCameraState   horsecamerastate.h:27
namespace f4m_1412482c0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* DAT_142d07a38;
extern "C" void* DAT_142c5fba8;

struct RefCounted_14083d2a0 {
    void** vtable;
    volatile long refCount;
};

struct ThirdPersonState_14083d2a0 {
    void* vtable;
    uint8_t unk08[0xC0];
    void* unkC8;
    uint8_t unkD0[0x10];
    RefCounted_14083d2a0* unkE0;
};

extern "C" void HorseCameraState_dtor(ThirdPersonState_14083d2a0* self)
{
    self->vtable = &DAT_142d07a38;
    RefCounted_14083d2a0* ref = self->unkE0;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted_14083d2a0*)>(ref->vtable[1])(ref);
        }
    }
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0xC8);
    self->vtable = &DAT_142c5fba8;
}
}   // namespace f4m_1412482c0

// @f4 0x141248300
// HorseCameraState::`scalar deleting destructor'
namespace f4m_141248310 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Reference-counted scene object (NiRefObject: count at 0x08, slot 1 deletes it).
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    long refCount;  // 0x08
};

// Interned engine string.
struct BSFixedString
{
    const char* data;

    ~BSFixedString() { BSFixedString_dtor(this); }
    static void BSFixedString_dtor(BSFixedString* string) throw();
};

// Receives input events.
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser() {}

    bool inputEventHandlingEnabled;  // 0x08
};

// Base camera state.
class TESCameraState : public BSInputEventUser
{
public:
    uint8_t unk10[0xc8 - 0x10];
};

// Third-person camera state.
class ThirdPersonState : public TESCameraState
{
public:
    ~ThirdPersonState() throw()
    {
        NiRefObject* object = node;
        if (object && !_InterlockedDecrement(&object->refCount))
            object->DeleteThis();
    }

    BSFixedString name;     // 0xc8
    uint8_t unkd0[0x10];
    NiRefObject* node;      // 0xe0
};

// Camera state while riding a horse.
class HorseCameraState : public ThirdPersonState
{
public:
    HorseCameraState* HorseCameraState_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: destroys the object and frees it when asked to.
HorseCameraState* HorseCameraState::HorseCameraState_scalar_deleting_destructor(uint32_t flags)
{
    this->HorseCameraState::~HorseCameraState();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141248310

// @f4 0x142ac3e10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac3e20 {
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
}   // namespace f4m_142ac3e20

// @f4 0x142ac3e40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac3e50 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac3e50

// @f4 0x142ac3e50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac3e60 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac3e60

// @f4 0x142ac3e60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac3e70 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac3e70

// @f4 0x142ac3e70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac3e80 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac3e80

// @f4 0x142ac3e80
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac3e90 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac3e90

// @f4 0x142ac3ea0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac3eb0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac3eb0

// @f4 0x142ac3ec0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac3ed0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac3ed0

// @f4 0x142ac3ed0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac3ee0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac3ee0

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

// @f4 0x142ac3ff0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac4000 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac4000

// @f4 0x142ac42b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac42c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac42c0

// @f4 0x142ac42d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac42e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac42e0

// @f4 0x142ac42f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac4300 {
// Static initializer: fills the global point at vBS2HkScaleSC_f with the scalar at fBS2HkScaleSC_f in all three components.

extern float fBS2HkScaleSC_f;
extern NiPoint3 vBS2HkScaleSC_f;

void bhkConvert_init_vBS2HkScaleSC()
{
	float value = fBS2HkScaleSC_f;
	vBS2HkScaleSC_f.x = value;
	vBS2HkScaleSC_f.y = value;
	vBS2HkScaleSC_f.z = value;
}
}   // namespace f4m_142ac4300

// @f4 0x142ac4320
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac4330 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adb004;
extern float DAT_145adb008;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adb004 = fHk2BSScaleSC;
	DAT_145adb008 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac4330

// @f4 0x142beefa0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142beefb0 {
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
}   // namespace f4m_142beefb0

// @f4 0x142bef000
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bef010 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bef010

// @f4 0x142bef010
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bef020 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bef020

// @f4 0x142bef020
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bef030 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bef030

// @f4 0x142bef030
// `dynamic atexit destructor for 'fHorseMaxAngleBeforeTurn_G''
namespace f4m_142bef040 {
struct INISetting
{
    const void* dispatch;
    uint64_t value;
    const char* name;
};

struct INISettingCollection;
struct INISettingCollectionDispatch
{
    void (*destroy)(INISettingCollection* collection);
    bool (*add)(INISettingCollection* collection, INISetting* setting);
    bool (*remove)(INISettingCollection* collection, INISetting* setting);
};

struct INISettingCollection
{
    const INISettingCollectionDispatch* dispatch;
};

extern INISetting fHorseMaxAngleBeforeTurn_G_f;
extern INISettingCollection* SettingT_pCollection;
extern const char DAT_142c4a930[];

void SettingT_InitCollection();
void Setting_dtor(INISetting* setting);

void destroy_fHorseMaxAngleBeforeTurn_G()
{
    fHorseMaxAngleBeforeTurn_G_f.dispatch = DAT_142c4a930;
    SettingT_InitCollection();
    INISettingCollection* collection = SettingT_pCollection;
    collection->dispatch->remove(collection, &fHorseMaxAngleBeforeTurn_G_f);
    return Setting_dtor(&fHorseMaxAngleBeforeTurn_G_f);
}
}   // namespace f4m_142bef040

// @f4 0x142bef130
// `dynamic atexit destructor for 'fOverShoulderHorsePosZ_G''
namespace f4m_142bef140 {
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
extern void* fOverShoulderHorsePosZ_G_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fOverShoulderHorsePosZ:Camera" (the key of the setting at fOverShoulderHorsePosZ_G_f)
void DestroyINISetting_fOverShoulderHorsePosZ_Camera()
{
	fOverShoulderHorsePosZ_G_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&fOverShoulderHorsePosZ_G_f));
	Setting_dtor(&fOverShoulderHorsePosZ_G_f);
}
}   // namespace f4m_142bef140
