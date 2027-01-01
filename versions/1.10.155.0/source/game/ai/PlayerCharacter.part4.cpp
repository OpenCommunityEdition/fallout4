#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include "BSFixedString.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <type_traits>
#include "Actor.h"
#include "NiPoint3A.h"

// @f4 0x140e9ea60
// PlayerCharacter::UpdateISM   playercharacter.cpp:14029
namespace f4m_140e9ea70 {
// addr: 0x140e9ea70
// src: PC_PDB_2019 0x140e9ea70
// src: public symbol name, PC_PDB_2019 0x140e9ea70

struct TESImageSpaceModifier_140e9ea70;

// ImageSpaceModifierInstanceForm
struct ImageSpaceModifierInstanceForm_140e9ea70
{
    char pad00[0x10];
    float strength;
};

// Trigger
ImageSpaceModifierInstanceForm_140e9ea70* ImageSpaceModifierInstanceForm_Trigger(TESImageSpaceModifier_140e9ea70* aModifier, float aValue, void* aTarget);

// Stop
void ImageSpaceModifierInstanceForm_Stop(TESImageSpaceModifier_140e9ea70* aModifier);

// FormatTextBuffer
int BSsprintf(char* aBuffer, unsigned __int64 aBufferSize, const char* aFormat, ...);

// Look up image space modifier by editor id
TESImageSpaceModifier_140e9ea70* TESForm_GetFormByEditorID(char* aEditorID);

// PlayerCharacter
struct PlayerCharacter_140e9ea70
{
    char pad00[0x780];
    BSTArrayHeapAllocator modifierStorage;
    BSTArrayBase modifierCount;
    BSTArrayHeapAllocator instanceStorage;
    BSTArrayBase instanceCount;
};

// PlayerCharacter::UpdateISM
void PlayerCharacter_UpdateISM(PlayerCharacter_140e9ea70* pThis, unsigned short aIndex, float afValue)
{
    if (aIndex >= pThis->modifierCount.size)
        return;

    if (((TESImageSpaceModifier_140e9ea70**)pThis->modifierStorage.data)[aIndex] == 0 && afValue != 0.0f) {
        char buffer[0x20];
        BSsprintf(buffer, 0x20, "Animation_%02u", aIndex);
        TESImageSpaceModifier_140e9ea70** slot = (TESImageSpaceModifier_140e9ea70**)pThis->modifierStorage.data;
        slot[aIndex] = TESForm_GetFormByEditorID(buffer);
    }

    ImageSpaceModifierInstanceForm_140e9ea70** instances = (ImageSpaceModifierInstanceForm_140e9ea70**)pThis->instanceStorage.data;
    ImageSpaceModifierInstanceForm_140e9ea70* instance = instances[aIndex];
    if (instance == 0) {
        TESImageSpaceModifier_140e9ea70** modifiers = (TESImageSpaceModifier_140e9ea70**)pThis->modifierStorage.data;
        if (((void**)pThis->modifierStorage.data)[aIndex] == instance || afValue == 0.0f)
            return;
        instances[aIndex] = ImageSpaceModifierInstanceForm_Trigger(modifiers[aIndex], afValue, 0);
    } else {
        instance->strength = afValue;
        if (afValue == 0.0f) {
            ImageSpaceModifierInstanceForm_Stop(((TESImageSpaceModifier_140e9ea70**)pThis->modifierStorage.data)[aIndex]);
            ((ImageSpaceModifierInstanceForm_140e9ea70**)pThis->instanceStorage.data)[aIndex] = 0;
        }
    }
}
}   // namespace f4m_140e9ea70

// @f4 0x140ea1c90
// PlayerCharacter::UpdateLevel   playercharacter.cpp:6557
namespace f4m_140ea1ca0 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" uint16_t Actor_GetLevel(void* self);
extern "C" float GamePlayFormulas_GetRequiredExperiencePoints(uint32_t index);
extern "C" void PlayerCharacter_BeginLevelUp(void* self);
extern "C" void PlayerCharacter_FinishLevelUp(void* self);

struct Cls_140ea1ca0 {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" bool PlayerCharacter_UpdateLevel(Cls_140ea1ca0* self)
{
    void* obj = BSTSingletonImplicit_QInstance();
    void** vtbl = *reinterpret_cast<void***>(&self->unk58);
    float f = reinterpret_cast<float(*)(void*, void*)>(vtbl[1])(&self->unk58, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xd0));
    uint16_t idx = Actor_GetLevel(self);
    float limit = GamePlayFormulas_GetRequiredExperiencePoints(static_cast<uint32_t>(idx) + 1);
    bool result = f >= limit;
    if (result) {
        for (;;) {
            PlayerCharacter_BeginLevelUp(self);
            void* obj2 = BSTSingletonImplicit_QInstance();
            void** vtbl2 = *reinterpret_cast<void***>(&self->unk58);
            float f2 = reinterpret_cast<float(*)(void*, void*)>(vtbl2[1])(&self->unk58, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj2) + 0xd0));
            uint16_t idx2 = Actor_GetLevel(self);
            float limit2 = GamePlayFormulas_GetRequiredExperiencePoints(static_cast<uint32_t>(idx2) + 1);
            if (f2 < limit2) {
                break;
            }
        }
        PlayerCharacter_FinishLevelUp(self);
    }
    return result;
}
}   // namespace f4m_140ea1ca0

// @f4 0x140ea28b0
// PlayerCharacter::GetDialogueViewingOffsetAngle   playercharacter.cpp:11551
namespace f4m_140ea28c0 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}

    NiPoint3 operator-(const NiPoint3& right) const
    {
        return NiPoint3(x - right.x, y - right.y, z - right.z);
    }

    float GetZAngleFromVector() const;

private:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};

class TESObjectREFR {
public:
    const NiPoint3& GetLookingAtLocation(NiPoint3& result) const
    {
        return *dispatch->getLookingAtLocation(this, &result);
    }

private:
    struct Dispatch {
        const void* precedingEntries[123];
        NiPoint3* (*getLookingAtLocation)(const TESObjectREFR*, NiPoint3*);
    };
    const Dispatch* dispatch;
};

class MenuTopicManager {
public:
    TESObjectREFR* GetActorIsInDialogue();

    char dialogueData[0x4c];
    bool dialogueActive;
};

class PlayerCamera {
public:
    char cameraData[0x194];
    float yaw;
};

extern "C" MenuTopicManager* DAT_1458ceb30;
extern "C" PlayerCamera* DAT_1458ceb28;
extern "C" bool DAT_1437960cc;

class PlayerCharacter : public TESObjectREFR {
public:
    float GetDialogueViewingOffsetAngle();
};

// src: PC_PDB_2019 0x140ea28c0
float PlayerCharacter::GetDialogueViewingOffsetAngle()
{
    float viewingOffset = FLT_MAX;
    if (DAT_1458ceb30->dialogueActive && DAT_1437960cc) {
        TESObjectREFR* speaker = DAT_1458ceb30->GetActorIsInDialogue();
        if (speaker) {
            NiPoint3 lookAtLocations[2];
            const NiPoint3& playerLookAt = GetLookingAtLocation(lookAtLocations[0]);
            const NiPoint3 displacement = speaker->GetLookingAtLocation(lookAtLocations[1]) - playerLookAt;
            if (displacement.x != 0.0f || displacement.y != 0.0f) {
                const float yaw = DAT_1458ceb28->yaw;
                viewingOffset = displacement.GetZAngleFromVector() - yaw;
                const float pi = 3.14159265358979323846f;
                const float twoPi = 2.0f * pi;
                if (viewingOffset > pi)
                    viewingOffset = fmodf(viewingOffset - (-pi), twoPi) - pi;
                else if (viewingOffset < -pi)
                    viewingOffset = fmodf(viewingOffset - (-pi), twoPi) + pi;
            }
        }
    }
    return viewingOffset;
}
}   // namespace f4m_140ea28c0

// @f4 0x140ea6ae0
// PlayerCharacter::GetHeading   playercharacter.cpp:7863
namespace f4m_140ea6af0 {
extern "C" float Actor_GetHeading(void* self);
extern "C" float fmodf_f(float x, float y);
extern "C" float DEG_360;

struct Obj_140ea6af0 {
    uint8_t unk00[0xBC0];
    float unkBC0;
};

extern "C" float PlayerCharacter_GetHeading(Obj_140ea6af0* self)
{
    float v = Actor_GetHeading(self);
    v += self->unkBC0;
    float r = fmodf_f(v, DEG_360);
    if (r < 0.0f) {
        r += DEG_360;
    }
    return r;
}
}   // namespace f4m_140ea6af0

// @f4 0x140eb0250
// PlayerCharacter::ModGrabUserRotation   playercharacter.cpp:10074
namespace f4m_140eb0260 {
extern "C" float fmodf_f(float x, float y);
extern "C" float DEG_360;

struct Cls_140eb0260 {
    uint8_t unk00[0xb50];
    float f0b50[1];
};

extern "C" void PlayerCharacter_ModGrabUserRotation(Cls_140eb0260* self, uint8_t index, float delta)
{
    float period = DEG_360;
    float v = delta + self->f0b50[index];
    float r = fmodf_f(v, period);
    if (r < 0.0f) {
        r = r + DEG_360;
    }
    self->f0b50[index] = r;
}
}   // namespace f4m_140eb0260

// @f4 0x140eb1cc0
// PlayerCharacter::ModStealWarning   playercharacter.cpp:10890
namespace f4m_140eb1cd0 {
extern float DAT_142c4b1f0;
extern float DAT_143719450;

void PlayerCharacter_ModStealWarning(void *object) {
  char *bytes = static_cast<char *>(object);
  float limit = DAT_142c4b1f0;
  ++*reinterpret_cast<uint32_t *>(bytes + 0xa08);
  if (limit == *reinterpret_cast<const float *>(bytes + 0xa0c)) {
    *reinterpret_cast<float *>(bytes + 0xa0c) = DAT_143719450;
  }
}
}   // namespace f4m_140eb1cd0

// @f4 0x140eb1cf0
// PlayerCharacter::ModPickPocketWarning   playercharacter.cpp:10898
namespace f4m_140eb1d00 {
extern float DAT_142c4b1f0;
extern float DAT_143719450;

float PlayerCharacter_ModPickPocketWarning(uint64_t arg1)
{
    const float value1 = DAT_142c4b1f0;
    *reinterpret_cast<uint32_t*>(arg1 + 0xa10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0xa10) + 1);
    const float value141 = *reinterpret_cast<const float*>(arg1 + 0xa14);
    if (value1 != value141) {
        return value1;
    } else {
        const float value231 = DAT_143719450;
        *reinterpret_cast<float*>(arg1 + 0xa14) = value231;
        return value231;
    }
}
}   // namespace f4m_140eb1d00

// @f4 0x140eb1d20
// PlayerCharacter::QWarnToLeave   playercharacter.cpp:10905
namespace f4m_140eb1d30 {
extern "C" {
    extern float AITimer_fTimer;
}

struct Target_140eb1d30 {
    uint8_t unk00[0xa18];
    float value;
};

extern "C" bool PlayerCharacter_QWarnToLeave(Target_140eb1d30* self)
{
    float val = self->value;
    float sub = AITimer_fTimer;
    val -= sub;
    if (!(val <= 0.0f))
    {
        return false;
    }
    return true;
}
}   // namespace f4m_140eb1d30

// @f4 0x140eb1e30
// PlayerCharacter::IsStandingOnFurniture   playercharacter.cpp:10969
namespace f4m_140eb1e40 {
class NiAVObject;
class Actor;
class PlayerCharacter;
class TESObjectREFR;
class bhkCharacterController;

class RefCountObject140eb1e40
{
public:
    virtual void unk00();
    virtual void deleteThis();
    long refCount;

    void addRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void release()
    {
        long remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((remaining & 0x3ff) == 0)
            deleteThis();
    }
};

class TESObjectREFR
{
public:
    char unk00[0x20];
    RefCountObject140eb1e40 handleRefObject;
    char unk30[0xa8];
    float height;
};

class Actor
{
public:
    char unk00[0xd8];
    float height;
};

class PlayerCharacter : public Actor
{
public:
    bool IsStandingOnFurniture();
};

class bhkNPCollisionObject
{
public:
    char unk00[0x10];
    NiAVObject* sceneObject;
};

bhkCharacterController* Actor_GetCharController(const Actor* actor);
bhkNPCollisionObject* bhkCharacterController_GetSupportBody(const bhkCharacterController* controller);
TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* object);
bool TESObjectREFR_IsFurniture(const TESObjectREFR* reference);

// src: PC_PDB_2019 0x140eb1e40
bool PlayerCharacter::IsStandingOnFurniture()
{
    bool result = false;
    bhkCharacterController* controller = Actor_GetCharController(this);
    if (controller)
    {
        bhkNPCollisionObject* supportBody = bhkCharacterController_GetSupportBody(controller);
        NiAVObject* sceneObject = supportBody ? supportBody->sceneObject : 0;
        TESObjectREFR* reference = TESObjectREFR_FindReferenceFor3D(sceneObject);
        if (reference)
        {
            reference->handleRefObject.addRef();
            if (TESObjectREFR_IsFurniture(reference))
            {
                float supportHeight = reference->height + 20.0f;
                if (supportHeight < this->height)
                    result = true;
            }
            reference->handleRefObject.release();
        }
    }
    return result;
}
}   // namespace f4m_140eb1e40

// @f4 0x140eb2e90
// PlayerCharacter::ShowStealthMeter   playercharacter.cpp:3751
namespace f4m_140eb2ea0 {
class Actor;
class ActorValueInfo;
class TESForm;
class ActorValue {
public:
    char actorValues[0x228];
    ActorValueInfo* pSNEAK;
};
template<class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};
namespace PowerArmor { bool QActorInPowerArmor(const Actor&); }
class ActorState {
public:
    char movementState[12];
    unsigned flags;
    bool HasMoveModeBits(unsigned short bits) const { return DoGetMoveModeBits(bits); }
protected:
    bool DoGetMoveModeBits(unsigned short) const;
};
class Actor {
public:
    struct VTable {
        void* precedingMethods[254];
        bool (*IsInCombat)(const Actor*);
        void* combatMethods[9];
        void (*UseSkill)(Actor*, ActorValueInfo*, float, TESForm*);
    };
    const VTable* methods;
    char referenceState[0x128-8];
    ActorState state;
    bool GetMoving() const;
    bool IsOnMount() const;
    bool IsSneaking() const {
        return (state.flags & 0x3800) == 0x800 &&
            (!state.HasMoveModeBits(0x400) || PowerArmor::QActorInPowerArmor(*this)) && !IsOnMount();
    }
};
class PlayerCharacter : public Actor {
public:
    void ShowStealthMeter(float afDelta);
};
class CombatManager {
public:
    float GetTargetLostPercentage(Actor*) const;
    float GetStealthPoints(Actor*) const;
};
class ProcessLists {
public:
    int RequestHighestDetectionLevelAgainstActor(Actor*, unsigned&);
};
extern BSFixedString* BSFixedString_ctor(BSFixedString*, const char*);
extern BSFixedString* BSFixedString_ctor_2(BSFixedString*, const BSFixedString&);
extern void BSFixedString_dtor(BSFixedString*);
class TutorialEvent {
public:
    BSFixedString name;
    void* data;
    explicit TutorialEvent(const BSFixedString& key) { BSFixedString_ctor_2(&name, key); data = 0; }
    ~TutorialEvent() { BSFixedString_dtor(&name); }
};
template<class T> class BSTEventSource {
public:
    void Notify(const T&) throw(); // Q14: the event notification has no unwind frame.
};
struct ScriptEventSourceHolder {
    char precedingSources[0x120];
    BSTEventSource<TutorialEvent> tutorials;
};
extern ScriptEventSourceHolder* DAT_1458d0898;
extern PlayerCharacter* pPlayer;
extern ProcessLists* DAT_1458cee98;
extern CombatManager* DAT_1459d9dc8;
enum DetectionState { Hidden, Detected, Caution, Danger };
extern DetectionState elastKnownSneakMode;
extern Setting* SneakModeTextA[];
extern float DAT_1437195f0;
namespace SendHUDMessage {
    void ShowStealthMeter(const char*, float, bool);
    void HideStealthMeter();
}
namespace GamePlayFormulas {
    float GetSneakPerSecondSkillUsage(int);
}

// src: PC_PDB_2019 0x140eb2ea0
void PlayerCharacter::ShowStealthMeter(float afDelta) {
    unsigned uiLOSCount = 1;
    bool stationary = false;
    bool warning = false;
    int detection;
    if (methods->IsInCombat(this)) {
        float lost = DAT_1459d9dc8->GetTargetLostPercentage(pPlayer);
        if (lost < 1.0f) {
            detection = static_cast<int>(lost * 100.0f);
            elastKnownSneakMode = Danger;
        } else {
            if (elastKnownSneakMode != Caution) {
                BSFixedString key;
                {
                    TutorialEvent event(*BSFixedString_ctor(&key, "DetectionStateCautionEntered"));
                    DAT_1458d0898->tutorials.Notify(event);
                }
                BSFixedString_dtor(&key);
            }
            detection = static_cast<int>(DAT_1459d9dc8->GetStealthPoints(this));
            elastKnownSneakMode = Caution;
        }
        warning = true;
    } else {
        detection = DAT_1458cee98->RequestHighestDetectionLevelAgainstActor(pPlayer, uiLOSCount);
        elastKnownSneakMode = detection > 0 ? Detected : Hidden;
        if (detection < 0)
            detection *= static_cast<unsigned>(100.0f / DAT_1437195f0);
        stationary = !GetMoving();
    }
    const char* text = SneakModeTextA[elastKnownSneakMode]->uValue.str;
    if (detection > 100)
        detection = 100;
    else if (detection < 0)
        detection = 0;
    float percent = static_cast<float>(detection);
    if (IsSneaking())
        SendHUDMessage::ShowStealthMeter(text, percent, warning);
    else
        SendHUDMessage::HideStealthMeter();
    if (IsSneaking() && uiLOSCount && !stationary) {
        ActorValueInfo* skill = BSTSingletonImplicit<ActorValue>::QInstance().pSNEAK;
        methods->UseSkill(this, skill, GamePlayFormulas::GetSneakPerSecondSkillUsage(detection) * afDelta, 0);
    }
}
}   // namespace f4m_140eb2ea0

// @f4 0x140eb33c0
// PlayerCharacter::GetTimerforAction   playercharacter.cpp:10701
namespace f4m_140eb33d0 {
extern float DAT_142c4b1f0;

struct FUN_140eb33d0_Entry
{
    float value;
    float unk04[2];
};

// Reasoned: the indexed value (12-byte entries at 0xa64), or the default when negative.
struct FUN_140eb33d0_Object
{
    float PlayerCharacter_GetTimerforAction(int32_t index) const;

    uint8_t             unk00[0xa64];
    FUN_140eb33d0_Entry entries[1]; // 0xa64
};

float FUN_140eb33d0_Object::PlayerCharacter_GetTimerforAction(int32_t index) const
{
    float v = entries[index].value;
    if (v < 0.0f)
        return DAT_142c4b1f0;
    return v;
}
}   // namespace f4m_140eb33d0

// @f4 0x140eb3840
// PlayerCharacter::UpdateLowHealthIMod   playercharacter.cpp:12034
namespace f4m_140eb3850 {
extern uint8_t DAT_143796168;
extern float DAT_14372a770;
extern bool DAT_145ac7bb7;
extern float DAT_142c4b1f0;
extern float DAT_143795a00;

bool PlayerCharacter_UpdateLowHealthIMod(void* object, float value)
{
    bool enabled = DAT_143796168 != 0 && value <= DAT_14372a770;
    if (enabled != DAT_145ac7bb7)
    {
        DAT_145ac7bb7 = enabled;
        if (enabled)
            DAT_143795a00 = DAT_142c4b1f0;
    }
    return enabled;
}
}   // namespace f4m_140eb3850

// @f4 0x140eb71e0
// PlayerCharacter::CloseEnoughForPlayerToActivate   playercharacter.cpp:14007
namespace f4m_140eb71f0 {
extern float DAT_143758d90;

struct UI
{
    bool UI_GetMenuOpen(const BSFixedString& name);
};

extern UI* DAT_1458d0898;

struct __declspec(align(16)) NiPoint3A
{
    float x;
    float y;
    float z;
    float w;
};

struct OBJ_REFR
{
    uint8_t pad[0x10];
    NiPoint3A Location;
};

struct TESObjectREFR
{
    uint8_t pad[0xc0];
    OBJ_REFR data;
};

struct PlayerCharacter
{
    uint8_t pad[0xd0];
    NiPoint3A Location;
    uint8_t pad2[0xbf4];
    float fTelekinesisDistance;

    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const;
};

const BSFixedString& InterfaceStrings_QWorkshopMenu();

// src: PC_PDB_2019 0x140eb71f0
bool PlayerCharacter::CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const
{
    bool result = false;
    if (apRef != nullptr)
    {
        UI* ui = DAT_1458d0898;
        if (!ui->UI_GetMenuOpen(InterfaceStrings_QWorkshopMenu()))
        {
            float telek = fTelekinesisDistance;
            float range = DAT_143758d90;
            __m128 delta = _mm_sub_ps(_mm_load_ps(&apRef->data.Location.x), _mm_load_ps(&this->Location.x));
            if (range <= telek)
                range = telek;
            float dx = delta.m128_f32[0];
            float dy = delta.m128_f32[1];
            float dz = delta.m128_f32[2];
            float dist2 = dy * dy;
            dist2 += dx * dx;
            dist2 += dz * dz;
            if (range * range >= dist2)
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_140eb71f0

// @f4 0x140eb91d0
// PlayerCharacter::UpdateDialogueMenuFOV   playercharacter.cpp:15548
namespace f4m_140eb91e0 {
class BGSScene {
public:
  float GetMaxDialogueFOV(float &afChangeRate);
};

class PlayerCamera {
public:
  char pad0[0x168];
  float worldFOV;
  bool QFirstPerson() const { return QCameraEquals(0); }

private:
  bool QCameraEquals(unsigned int auiState) const;
};

class MenuTopicManager {
public:
  char pad0[0x51];
  bool bShutMenu;
};

class PlayerCharacter {
public:
  virtual void Slot00();
  virtual void Slot01();
  virtual void Slot02();
  virtual void Slot03();
  virtual void Slot04();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Slot09();
  virtual void Slot0A();
  virtual void Slot0B();
  virtual void Slot0C();
  virtual void Slot0D();
  virtual void Slot0E();
  virtual void Slot0F();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot1A();
  virtual void Slot1B();
  virtual void Slot1C();
  virtual void Slot1D();
  virtual void Slot1E();
  virtual void Slot1F();
  virtual void Slot20();
  virtual void Slot21();
  virtual void Slot22();
  virtual void Slot23();
  virtual void Slot24();
  virtual void Slot25();
  virtual void Slot26();
  virtual void Slot27();
  virtual void Slot28();
  virtual void Slot29();
  virtual void Slot2A();
  virtual void Slot2B();
  virtual void Slot2C();
  virtual void Slot2D();
  virtual void Slot2E();
  virtual void Slot2F();
  virtual void Slot30();
  virtual void Slot31();
  virtual void Slot32();
  virtual void Slot33();
  virtual void Slot34();
  virtual void Slot35();
  virtual void Slot36();
  virtual void Slot37();
  virtual void Slot38();
  virtual void Slot39();
  virtual void Slot3A();
  virtual void Slot3B();
  virtual void Slot3C();
  virtual void Slot3D();
  virtual void Slot3E();
  virtual void Slot3F();
  virtual void Slot40();
  virtual void Slot41();
  virtual void Slot42();
  virtual void Slot43();
  virtual void Slot44();
  virtual void Slot45();
  virtual void Slot46();
  virtual void Slot47();
  virtual void Slot48();
  virtual void Slot49();
  virtual void Slot4A();
  virtual void Slot4B();
  virtual void Slot4C();
  virtual void Slot4D();
  virtual void Slot4E();
  virtual void Slot4F();
  virtual void Slot50();
  virtual void Slot51();
  virtual void Slot52();
  virtual void Slot53();
  virtual void Slot54();
  virtual void Slot55();
  virtual void Slot56();
  virtual void Slot57();
  virtual void Slot58();
  virtual void Slot59();
  virtual void Slot5A();
  virtual void Slot5B();
  virtual BGSScene *GetCurrentScene();
  bool UpdateDialogueMenuFOV(bool abClose);
  char pad8[0xcdc - 8];
  float fDialogueFOVChangeRate;
};

extern PlayerCharacter *pPlayer;
extern PlayerCamera *DAT_1458ceb28;
extern MenuTopicManager *DAT_1458ceb30;
extern SettingT<GameSettingCollection> fDialogueMenuFOV;
extern SettingT<GameSettingCollection> fDialogueChangeRateFOV;
extern SettingT<INISettingCollection> BSSceneGraph_fDefaultWorldFOV, BSSceneGraph_fDefault1stPersonFOV;

// src: PC_PDB_2019 0x140eb91e0
bool PlayerCharacter::UpdateDialogueMenuFOV(bool abClose) {
  float frate = 0.0f;
  float targetFOV = fDialogueMenuFOV.uValue.f;
  float sceneFOV = pPlayer->GetCurrentScene()
                       ? pPlayer->GetCurrentScene()->GetMaxDialogueFOV(frate)
                       : 0.0f;
  float defaultFOV = BSSceneGraph_fDefaultWorldFOV.uValue.f;
  if (DAT_1458ceb28->QFirstPerson())
    defaultFOV = BSSceneGraph_fDefault1stPersonFOV.uValue.f;
  if (sceneFOV != 0.0f) {
    targetFOV = sceneFOV;
    if (frate > 0.0f)
      fDialogueFOVChangeRate = frate;
  }
  float fov = DAT_1458ceb28->worldFOV;
  if (!abClose) {
    if (fov != targetFOV) {
      if (fov < targetFOV) {
        fov += fDialogueFOVChangeRate;
        if (fov > targetFOV)
          fov = targetFOV;
      } else {
        fov -= fDialogueFOVChangeRate;
        if (fov < targetFOV)
          fov = targetFOV;
      }
      DAT_1458ceb28->worldFOV = fov;
      return false;
    }
  } else {
    if (fov != defaultFOV) {
      if (fov < defaultFOV) {
        fov += fDialogueFOVChangeRate;
        if (fov > defaultFOV)
          fov = defaultFOV;
      } else {
        fov -= fDialogueFOVChangeRate;
        if (fov < defaultFOV)
          fov = defaultFOV;
      }
      DAT_1458ceb28->worldFOV = fov;
      return false;
    }
    fDialogueFOVChangeRate = fDialogueChangeRateFOV.uValue.f;
    DAT_1458ceb30->bShutMenu = true;
  }
  return true;
}
}   // namespace f4m_140eb91e0

// @f4 0x140eba300
// PlayerCharacter::SetVATSCriticalCharge   playercharacter.cpp:16450
namespace f4m_140eba310 {
// src: PC_PDB_2019 0x140eba310

extern float DAT_14372fae8;

class PlayerCharacter
{
public:
	char pad[0xd48];
	float VATSCriticalCharge;

	void SetVATSCriticalCharge(float afCharge);
};

void PlayerCharacter::SetVATSCriticalCharge(float afCharge)
{
	float fMaxCharge = DAT_14372fae8;

	if (afCharge > fMaxCharge)
	{
		afCharge = fMaxCharge;
	}
	else if (afCharge < 0.0f)
	{
		afCharge = 0.0f;
	}

	VATSCriticalCharge = afCharge;
}
}   // namespace f4m_140eba310

// @f4 0x140eba420
// PlayerCharacter::LockOutOfTerminal   playercharacter.cpp:16620
namespace f4m_140eba430 {
extern "C" {
extern int DAT_143796258;
extern void* DAT_1458d0ac0;
extern float DAT_142d458b8;

void BGSEntryPoint_HandleEntryPoint(int index, void* entity, float* value);
float Calendar_GetTimeScale(void* global);
float Calendar_GetHoursPassedExact(void* global);
void BSTArray_Add(void* out, uint32_t* value, float amount);
}

struct Entity_140eba430
{
    uint8_t unk00[0xdb0];
    uint32_t unkdb0;
};

void PlayerCharacter_LockOutOfTerminal(Entity_140eba430* entity, uint32_t* input)
{
    float raw = (float)DAT_143796258;
    float limit = raw < 0.0f ? 0.0f : raw;

    BGSEntryPoint_HandleEntryPoint(0x7f, entity, &limit);

    void* global = DAT_1458d0ac0;
    uint32_t value = *input;
    float scaled = Calendar_GetTimeScale(global) * limit * DAT_142d458b8;
    float result = Calendar_GetHoursPassedExact(global) + scaled;
    BSTArray_Add(&entity->unkdb0, &value, result);
}
}   // namespace f4m_140eba430

// @f4 0x140ebd2e0
// PlayerCharacter::UpdateTimers   playercharacter.cpp:12066
namespace f4m_140ebd2f0 {
// src: PC_PDB_2019 0x140ebd2f0 (declaration types; members are read and written at byte offsets)

extern float DAT_142c4b1ac;
extern float DAT_14371ba08;
extern float DAT_14372b040;
extern float DAT_14372b670;
extern float DAT_143795a00;
extern float DAT_143795a04;
extern float DAT_143796180;
extern float DAT_145b5b6d0;
extern uint32_t BSUntypedPointerHandle_hNull;
extern uint64_t DAT_1458ceb30;
extern uint64_t DAT_1458cee98;
extern uint8_t DAT_145ac7bb7;
extern uint8_t DAT_145ac7bc0;
float TESObjectREFR_GetWeightInContainer(uint8_t*);
float Actor_GetHealthPercentage(uint8_t*);
float AIProcess_GetGreetingTimer(uint8_t*);
float AIProcess_GetDetectionModifierTimer(uint8_t*);
uint8_t* ImageSpaceModifierInstanceForm_Trigger(uint8_t*, float, uint8_t*);
uint8_t* TESImageSpaceModifier_GetConcussion();
void AIProcess_SetDetectionModifier(uint8_t*, float);
void AIProcess_SetGreetingTimer(uint64_t, float);
void AIProcess_ModDetectionModifierTimer(uint8_t*);
void AIProcess_HandleExtraArrow3DUpdate(uint8_t*, uint8_t*, bool);
void AIProcess_UpdateTimers(uint8_t*, uint8_t*, float);
void PlayerCharacter_CheckGetAwayFromGuards(uint8_t*);
void PlayerCharacter_UpdateTopicInfoSayOnce(uint8_t*);
void PlayerCharacter_UpdateRepeatableSpeechChallengeTopicInfo(uint8_t*);
void FireLowHealthIMod_f(float);
void ProcessLists_RebuildActorsCloseToPlayer(uint8_t*);

void PlayerCharacter_UpdateTimers(uint8_t* self, float a1)
{
    float v0;
    float v1;
    float v2;
    float v3;
    float v4;
    float v5;
    float v6;
    float v7;
    float v8;
    float v9;
    float v10;
    float v11;
    float v12;
    float t0;
    float t1;
    uint64_t t2;
    float r3;
    uint64_t t4;
    float t5;
    float t6;
    float t7;
    float t8;
    uint64_t t9;
    float t10;
    float t11;
    float r12;
    float t13;
    float t14;
    uint8_t* r15;
    float t16;
    uint64_t t17;
    float r18;
    uint64_t t19;
    float t20;
    float r21;
    float t22;
    float t23;
    float t24;
    t0 = *(float*)(self + 0x3a0);
    if (!(t0 <= 0.0f)) {
        t1 = DAT_145b5b6d0;
        *(float*)(self + 0x3a0) = (t0 - t1);
        v0 = (t0 - t1);
    } else {
        *(uint32_t*)(self + 0x39c) = 0;
        v0 = t0;
    }
    t2 = *(uint64_t*)(self + 0x300);
    r3 = AIProcess_GetDetectionModifierTimer((uint8_t*)t2);
    t4 = *(uint64_t*)(self + 0x300);
    if (!(r3 <= 0.0f)) {
        AIProcess_ModDetectionModifierTimer((uint8_t*)t4);
    } else {
        AIProcess_SetDetectionModifier((uint8_t*)t4, 0.0f);
    }
    if (((uint8_t)(*(uint8_t*)(self + 0xdfe) & (uint8_t)0x8) != (uint8_t)0x0)) {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)DAT_1458ceb30 + 0x4c) == (uint8_t)0x0)) {
            t5 = *(float*)(self + 0xcbc);
            if (!(t5 > 0.0f)) {
                PlayerCharacter_CheckGetAwayFromGuards(self);
                v1 = DAT_14372b040;
            } else {
                v1 = (t5 - DAT_145b5b6d0);
            }
            *(float*)(self + 0xcbc) = v1;
        }
    }
    t6 = *(float*)(self + 0xa0c);
    if (!(t6 <= 0.0f)) {
        *(float*)(self + 0xa0c) = (t6 - a1);
        v2 = (t6 - a1);
    } else {
        *(uint32_t*)(self + 0xa0c) = 0xbf800000u;
        v2 = t6;
    }
    t7 = *(float*)(self + 0xa14);
    if (!(t7 <= 0.0f)) {
        *(float*)(self + 0xa14) = (t7 - a1);
        v3 = (t7 - a1);
    } else {
        *(uint32_t*)(self + 0xa14) = 0xbf800000u;
        v3 = t7;
    }
    t8 = *(float*)(self + 0xbbc);
    if (!(t8 > 0.0f)) {
        ProcessLists_RebuildActorsCloseToPlayer((uint8_t*)DAT_1458cee98);
        v4 = DAT_14371ba08;
    } else {
        v4 = (t8 - a1);
    }
    t9 = *(uint64_t*)(self + 0x300);
    *(float*)(self + 0xbbc) = v4;
    AIProcess_HandleExtraArrow3DUpdate((uint8_t*)t9, self, true);
    PlayerCharacter_UpdateTopicInfoSayOnce(self);
    PlayerCharacter_UpdateRepeatableSpeechChallengeTopicInfo(self);
    if (((uint8_t)((uint8_t)*(uint8_t*)(self + 0xdfe) & (uint8_t)0x1) == (uint8_t)0x0)) {
        if (((uint8_t)(*(uint8_t*)(self + 0xdfd) & (uint8_t)0x80) == (uint8_t)0x0)) {
            if (((uint8_t)((uint8_t)*(uint8_t*)(self + 0xdfe) & (uint8_t)0x2) == (uint8_t)0x0)) {
                AIProcess_UpdateTimers((uint8_t*)*(uint64_t*)(self + 0x300), self, a1);
            }
        }
    }
    TESObjectREFR_GetWeightInContainer(self);
    t10 = *(float*)(self + 0xb9c);
    if (!(t10 <= 0.0f)) {
        if (!((t10 - a1) >= 0.0f)) {
            v5 = 0.0f;
        } else {
            v5 = (t10 - a1);
        }
        *(float*)(self + 0xb9c) = v5;
        v6 = v5;
    } else {
        v6 = t10;
    }
    if ((DAT_145ac7bb7 != (uint8_t)0x0)) {
        t11 = DAT_143795a00;
        DAT_143795a00 = (t11 - a1);
        if (!((t11 - a1) > 0.0f)) {
            r12 = Actor_GetHealthPercentage(self);
            FireLowHealthIMod_f(r12);
            t13 = DAT_143796180;
            DAT_143795a00 = t13;
            v7 = t13;
        } else {
            v7 = (t11 - a1);
        }
        v8 = v7;
    } else {
        v8 = v6;
    }
    if ((DAT_145ac7bc0 != (uint8_t)0x0)) {
        t14 = DAT_143795a04;
        DAT_143795a04 = (t14 - a1);
        if (!((t14 - a1) >= 0.0f)) {
            r15 = TESImageSpaceModifier_GetConcussion();
            ImageSpaceModifierInstanceForm_Trigger(r15, DAT_142c4b1ac, 0);
            t16 = DAT_14372b670;
            DAT_143795a04 = t16;
            v9 = t16;
        } else {
            v9 = (t14 - a1);
        }
        v10 = v9;
    } else {
        v10 = v8;
    }
    t17 = *(uint64_t*)(self + 0x300);
    r18 = AIProcess_GetGreetingTimer((uint8_t*)t17);
    if (!(r18 <= 0.0f)) {
        t19 = *(uint64_t*)(self + 0x300);
        t20 = DAT_145b5b6d0;
        r21 = AIProcess_GetGreetingTimer((uint8_t*)t19);
        AIProcess_SetGreetingTimer(*(uint64_t*)(self + 0x300), (r21 - t20));
    } else {
        *(uint32_t*)(self + 0xd78) = BSUntypedPointerHandle_hNull;
    }
    t22 = *(float*)(self + 0xd8c);
    if (!(t22 <= 0.0f)) {
        *(float*)(self + 0xd8c) = (t22 - a1);
        v11 = (t22 - a1);
    } else {
        *(uint32_t*)(self + 0xd8c) = 0xbf800000u;
        v11 = t22;
    }
    t23 = *(float*)(self + 0xce0);
    if (!(t23 <= 0.0f)) {
        t24 = DAT_145b5b6d0;
        *(float*)(self + 0xce0) = (t23 - t24);
        v12 = (t23 - t24);
    } else {
        v12 = t23;
    }
}
}   // namespace f4m_140ebd2f0

// @f4 0x140ebdef0
// PlayerCharacter::UpdateNearbyMapMarkers   playercharacter.cpp:14189
namespace f4m_140ebdf00 {
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) throw()
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() throw() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const throw() { return pObject; }
};

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  float w;
  __m128 Packed() const { return _mm_load_ps(&x); }
  NiPoint3A operator-(const NiPoint3A &other) const {
    NiPoint3A result;
    _mm_store_ps(&result.x, _mm_sub_ps(Packed(), other.Packed()));
    return result;
  }
  float SqrLength() const {
    __m128 sq = _mm_mul_ps(Packed(), Packed());
    __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    return _mm_cvtss_f32(_mm_add_ss(sq, yz));
  }
};

class MapMarkerData;
class TESWorldSpace;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xd0 - 0x30];
  NiPoint3A location;
  bool TestFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
  MapMarkerData *GetMapMarkerData() throw();
  TESWorldSpace *GetWorldspace() throw();
  float GetRadius() const throw();
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      aHandle.uiHandle = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class Event> class BSTEventSource {
public:
  void Notify(const Event &arEvent) throw();
};

namespace TravelMarkerStateChange {
struct Event {
  Event(const unsigned &handle, MapMarkerData *apMarkerData) throw() {
    pMarkerData = apMarkerData;
    hMarker = handle;
    eState = 0;
    bFlag = true;
  }
  unsigned int hMarker;
  MapMarkerData *pMarkerData;
  int eState;
  bool bFlag;
};
} // namespace TravelMarkerStateChange

extern BSTEventSource<TravelMarkerStateChange::Event> &TravelMarkerStateChange_QEventSource() throw();

class MapMarkerData {
public:
  bool GetVisible() const throw();
  bool GetTravelLoc() const throw();
  const char *GetLocationName() const throw();
  void SetVisible(bool) throw();
  void SetTravelLoc(bool) throw();
};
class TESObjectWEAP;
class Actor : public TESObjectREFR {
public:
  void RewardExperience(float, bool, TESObjectREFR *, TESObjectWEAP *) throw();
};
struct XPChangeData {
  unsigned playerLevel;
  float initialExperiencePoints, experiencePointsAdded;
  bool syncedXP;
};
template <class T> struct BSTOptional {
  T value;
  bool engaged;
  void Reset() {
    if (engaged) {
      engaged = false;
      value.~T();
    }
  }
};
namespace SendHUDMessage {
void ShowLocationName(const char *) throw();
void ShowDiscoveryNotification(const MapMarkerData &,
                               const XPChangeData &) throw();
} // namespace SendHUDMessage
class BGSEntryPoint {
public:
  enum ENTRY_POINT { ModifyDiscoveryExperience = 0x78 };
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...) throw();
};
class BSPrecisionTimer {
public:
  static __int64 GetTimer() throw();
};
extern BSSpinLock DAT_145ac7c28;
extern TESObjectREFR *pPlayer;
extern unsigned DAT_145ac8b20;
extern __int64 timeout, DAT_145ac8b10;
extern unsigned DAT_145ac8b18;
extern bool DAT_145ac8b1c;
extern float DAT_143795be8, BSPrecisionTimer_fFrequencyMS;
extern int DAT_14372c0f0;
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
class PlayerCharacter : public Actor {
public:
  char actorState[0x738 - 0xe0];
  BSTArray<BSPointerHandle<TESObjectREFR>> CurrentMapMarkers;
  char playerState[0xa54 - 0x750];
  unsigned uiMapMarkerIterator;
  char locationState[0xde0 - 0xa58];
  BSTOptional<XPChangeData> syncedXPChange;
  char discoveryState[0xdfc - 0xde0 - sizeof(BSTOptional<XPChangeData>)];
  bool insideMemoryHUDMode : 1;
  bool xpSyncedWithHUDNotification : 1;

protected:
  void UpdateNearbyMapMarkers() throw();
};
// src: PC_PDB_2019 0x140ebdf00
void PlayerCharacter::UpdateNearbyMapMarkers() throw() {
  BSAutoLock<BSSpinLock> guard(DAT_145ac7c28);
  TESWorldSpace *world = pPlayer->GetWorldspace();
  if (world) {
    unsigned index = uiMapMarkerIterator;
    if (!(DAT_145ac8b20 & 1)) {
      DAT_145ac8b20 |= 1;
      timeout = 0;
      DAT_145ac8b10 = 0;
    }
    float budget = DAT_143795be8;
    DAT_145ac8b18 = 0;
    DAT_145ac8b1c = false;
    timeout = BSPrecisionTimer::GetTimer();
    DAT_145ac8b10 = static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * budget);
    for (; index < CurrentMapMarkers.size; ++index) {
      NiPointer<TESObjectREFR> spref;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::
          GetSmartPointer(CurrentMapMarkers[index], spref);
      if (spref && !spref.pObject->TestFlag(11) &&
          spref.pObject->GetWorldspace() == world) {
        MapMarkerData *marker = spref.pObject->GetMapMarkerData();
        if (marker) {
          float distanceSq = (spref.pObject->location - location).SqrLength();
          float radius = spref.pObject->GetRadius();
          if (distanceSq < radius * radius) {
            if (marker->GetVisible() && marker->GetTravelLoc()) {
              SendHUDMessage::ShowLocationName(marker->GetLocationName());
            } else {
              marker->SetVisible(true);
              marker->SetTravelLoc(true);
              spref.pObject->AddChange(0x80000000);
              float fvalue = static_cast<float>(DAT_14372c0f0);
              BGSEntryPoint::HandleEntryPoint(
                  BGSEntryPoint::ModifyDiscoveryExperience, this, &fvalue);
              xpSyncedWithHUDNotification = true;
              RewardExperience(fvalue, false, 0, 0);
              SendHUDMessage::ShowDiscoveryNotification(*marker,
                                                        syncedXPChange.value);
              xpSyncedWithHUDNotification = false;
              syncedXPChange.Reset();
              const unsigned handle = CurrentMapMarkers[index].uiHandle;
              TravelMarkerStateChange_QEventSource().Notify(
                  TravelMarkerStateChange::Event(handle, marker));
            }
          }
        }
      }
      if (!DAT_145ac8b1c && ++DAT_145ac8b18 >= 5) {
        DAT_145ac8b18 = 0;
        DAT_145ac8b1c =
            BSPrecisionTimer::GetTimer() - timeout > DAT_145ac8b10;
      }
      if (DAT_145ac8b1c)
        break;
    }
    uiMapMarkerIterator = index < CurrentMapMarkers.size ? index : 0;
  }
}
}   // namespace f4m_140ebdf00

// @f4 0x140ec07b0
// PlayerCharacter::UpdateControllerSprint   playercharacter.cpp:13760
namespace f4m_140ec07c0 {
extern "C" long _InterlockedDecrement(volatile long*);

class Actor;
class ActorValueInfo;
class BGSSoundDescriptorForm;
class PlayerCharacter;
class TESObjectCELL;

// src: reasoned names for the currently opaque parts of the object layouts
template <size_t Size, size_t Alignment = 8>
struct OpaqueLayout {
    typename std::aligned_storage<Size, Alignment>::type storage;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}
    void Release()
    {
        if (pointer) {
            BSHandleRefObject* handle = &pointer->handleRefObject;
            if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0)
                handle->DeleteThis();
        }
    }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

// src: PC_PDB_2019
class BGSEquipIndex {
    uint32_t index;
};

extern const BGSEquipIndex BGSEquipIndex_INVALID;

// src: PDB 1.10.155
struct ActorVTable {
    OpaqueLayout<0x470> precedingSlots;
    bool (*Is3rdPersonVisible)(const Actor*);
};

class Actor {
public:
    bool GetControllingActor(NiPointer<Actor>& actor);
    bool GetWantSprinting() const;
    bool CanRun() const;
    bool UseScreenSpaceMovement() const;
    const ActorValueInfo& GetActionCostActorValue() const;
    bool IsOverEncumbered() const;
    bool IsAttacking(BGSEquipIndex equipIndex) const;
    bool IsFalling();

protected:
    const ActorVTable* actorVTable;
    OpaqueLayout<0x18> formData;
public:
    BSHandleRefObject handleRefObject;
protected:
    OpaqueLayout<0x28> referenceEventSources;
    ActorValueOwner actorValueOwner;
    OpaqueLayout<0x70> referenceDataBeforeLocation;
    NiPoint3 location;
    OpaqueLayout<0x58, 4> referenceAndActorState;
    unsigned int : 11;
    unsigned int nStance : 3;
    unsigned int : 18;
    OpaqueLayout<0x358> remainingActorData;
};

class PlayerCharacter : public Actor {
protected:
    void UpdateControllerSprint();

private:
    OpaqueLayout<0x970> playerData;
    unsigned char : 3;
    unsigned char bSprintToggled : 1;
    unsigned char : 4;
};

enum DEFAULT_OBJECT {
    kSprintStart = 0x36,
    kSprintStop = 0x37
};

namespace ActionInput {
enum ACTIONPRIORITY {
    kTry = 2
};
}

// src: PDB 1.10.155
class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT action, ActionInput::ACTIONPRIORITY priority);

    OpaqueLayout<0x44, 4> controlsBeforeMoveInput;
    float moveX;
    float moveY;
};

class TES {
public:
    OpaqueLayout<0x58> worldData;
    TESObjectCELL* interiorCell;
};

// src: reasoned name for the visitor that captures the player
struct SprintCellVisitor {
    PlayerCharacter* player;
};

extern PlayerControls* DAT_1459da218;
extern TES* tes_f;
extern const float DEG_TO_RAD;
extern SettingT<INISettingCollection> fSprintStopSpeedPercentageThreshold_G;
extern SettingT<INISettingCollection> fSprintStopDirectionThresholdDegrees_G;
extern float DAT_143795d38;

namespace PowerArmor {
bool QActorInPowerArmor(const Actor& actor);
void PlaySoundAtPlayer(BGSSoundDescriptorForm& sound);
}

BGSSoundDescriptorForm* PowerArmor_GetBatteryDrainSound();
BGSSoundDescriptorForm* PowerArmor_GetBatteryRechargeSound();
void TES_ForEachLoadedCell(TES* tes, const SprintCellVisitor& visitor, const NiPoint3& center, float radius);

// src: PC_PDB_2019 0x140ec07c0
void PlayerCharacter::UpdateControllerSprint()
{
    NiPointer<Actor> spactor;
    if (GetControllingActor(spactor)) {
        const bool wasSprinting = spactor->GetWantSprinting();
        PlayerControls* controls = DAT_1459da218;
        const bool canSprint =
            CanRun() && static_cast<float>(sqrt(controls->moveX * controls->moveX + controls->moveY * controls->moveY)) >
                            fSprintStopSpeedPercentageThreshold_G.uValue.f;

        const float pi = 3.1415927f;
        const float twoPi = 6.2831855f;
        float direction;
        if (actorVTable->Is3rdPersonVisible(this) && UseScreenSpaceMovement()) {
            direction = 0.0f;
        } else {
            direction = atan2f(controls->moveX, controls->moveY);
            if (direction > pi)
                direction = fmodf(direction - -pi, twoPi) - pi;
            else if (!(direction >= -pi))
                direction = fmodf(direction - -pi, twoPi) + pi;
        }

        const ActorValueInfo& actionCost = GetActionCostActorValue();
        const bool hasActionPoints = actorValueOwner.GetActorValue(actionCost) > 0.0f;
        bSprintToggled = bSprintToggled && canSprint && !spactor->IsOverEncumbered() &&
                         !(static_cast<float>(fabs(direction)) >=
                           fSprintStopDirectionThresholdDegrees_G.uValue.f * DEG_TO_RAD) &&
                         nStance != 1 && !spactor->IsAttacking(BGSEquipIndex_INVALID) && hasActionPoints;

        if (bSprintToggled && !tes_f->interiorCell && DAT_143795d38 > 0.0f) {
            SprintCellVisitor visitor = {this};
            TES_ForEachLoadedCell(tes_f, visitor, location, DAT_143795d38);
        }

        const bool sprinting = bSprintToggled && !spactor->IsFalling();
        if (wasSprinting != sprinting) {
            if (sprinting) {
                if (PowerArmor::QActorInPowerArmor(*this) && PowerArmor_GetBatteryDrainSound())
                    PowerArmor::PlaySoundAtPlayer(*PowerArmor_GetBatteryDrainSound());
                DAT_1459da218->DoAction(kSprintStart, ActionInput::kTry);
            } else {
                if (PowerArmor::QActorInPowerArmor(*this) && PowerArmor_GetBatteryRechargeSound())
                    PowerArmor::PlaySoundAtPlayer(*PowerArmor_GetBatteryRechargeSound());
                DAT_1459da218->DoAction(kSprintStop, ActionInput::kTry);
            }
        }
    }
    spactor.Release();
}
}   // namespace f4m_140ec07c0

// @f4 0x140ec16f0
// PlayerCharacter::FilterControllerOutput   playercharacter.cpp:15745
namespace f4m_140ec1700 {
struct __declspec(align(16)) MovementData
{
    NiPoint3A MovementRotation;
    NiPoint3A RotationSpeed;
    float fMovementSpeed;
};

// The known fields of the camera, controls and world. No complete shared layouts yet.
class TESCameraState
{
public:
    virtual ~TESCameraState();
    long* RefCount() { return reinterpret_cast<long*>(reinterpret_cast<char*>(this) + 0x10); }
    unsigned int QID() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x20); }
    float AngleZ() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0xF4); }
};

class PlayerCamera
{
public:
    bool AllowCharacterRotation() const;
    bool IsCameraDrivingLooking() const;
    TESCameraState* CurrentState() const
    {
        return *reinterpret_cast<TESCameraState* const*>(reinterpret_cast<const char*>(this) + 0x28);
    }
    bool IsFreeRotation() const
    {
        const TESCameraState* state = CurrentState();
        return state ? state->QID() >= 8 : false;
    }
private:
    friend class PlayerCharacter;
    bool QCameraEquals(unsigned int state) const;
};

class PlayerControls
{
public:
    bool IsTogglingPOV() const { return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x8A); }
};

class TESWorldRoot
{
public:
    float CurrentFOV() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x15C); }
};

struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct UserEventEnabledEvent;
struct OtherEventEnabledEvent;
struct TESHitEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }

class IMovementPlayerControlsFilter
{
public:
    virtual void FilterControllerOutput(const MovementData &arPreviousFrameData, MovementData &arInOutData, float afTimeDelta) const = 0;
};

class PlayerCharacter : public Actor,
    public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<MenuModeChangeEvent>,
    public BSTEventSink<UserEventEnabledEvent>,
    public BSTEventSink<OtherEventEnabledEvent>,
    public BSTEventSink<TESHitEvent>,
    public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
    public IMovementPlayerControlsFilter
{
public:
    virtual void FilterControllerOutput(const MovementData &arPreviousFrameData, MovementData &arInOutData, float afTimeDelta) const;
private:
    bool ShouldPivotToFaceCamera() const
    {
        typedef bool (*PivotTest)(const Actor*);
        const Actor* actor = this;
        PivotTest const* methods = *reinterpret_cast<PivotTest const* const*>(actor);
        return methods[277](actor);
    }
};

extern const float DAT_142c49dd8;
extern float DEG_TO_RAD;
extern float DAT_143795fe0;
extern float DAT_143795ff8;
extern float DAT_143796010;
extern float DAT_143796028;
extern float DAT_1438c7bd8;

extern PlayerCamera *DAT_1458ceb28;
extern PlayerControls *DAT_1459da218;
extern TESWorldRoot *Main_spWorldRoot;

void BSWrap(float& arValue, float afMin, float afMax);
extern "C" {
bool Actor_IsOnMount(const Actor *apActor);

}

// src: PC_PDB_2019 0x140ec1700
void PlayerCharacter::FilterControllerOutput(const MovementData &arPreviousFrameData, MovementData &arInOutData, float afTimeDelta) const
{
    if (!DAT_1458ceb28->AllowCharacterRotation())
        arInOutData.RotationSpeed.z = 0.0f;
    if (DAT_1458ceb28->IsCameraDrivingLooking())
        arInOutData.RotationSpeed.x = 0.0f;

    float fTimeScale = 1.0f;

    unsigned int uiGunState = nGunState;

    if (!((uiGunState - 6) & 0xFFFFFFFD))
    {
        float fFOVScale;
        if (DAT_1438c7bd8 > 0.0f)
            fFOVScale = DAT_143796010 * Main_spWorldRoot->CurrentFOV() / DAT_1438c7bd8;
        else
            fFOVScale = 1.0f;

        float fPitchRatio = DAT_143795ff8 * fFOVScale;
        arInOutData.RotationSpeed.z = fFOVScale * arInOutData.RotationSpeed.z;
        arInOutData.RotationSpeed.x = fPitchRatio * arInOutData.RotationSpeed.x;
    }
    else
    {
        arInOutData.RotationSpeed.x = DAT_143795fe0 * arInOutData.RotationSpeed.x;
    }

    if (DAT_1459da218->IsTogglingPOV() || DAT_1458ceb28->QCameraEquals(3))
    {
        _mm_store_ps(&arInOutData.MovementRotation.x, _mm_load_ps(&arPreviousFrameData.MovementRotation.x));
        arInOutData.fMovementSpeed = 0.0f;
    }
    else if (Actor_IsOnMount(this))
    {

        bool bTurning = arPreviousFrameData.fMovementSpeed >= 5.0f
            && DAT_142c49dd8 - fabsf(arPreviousFrameData.MovementRotation.z) < DEG_TO_RAD * DAT_143796028;

        BSWrap(arInOutData.MovementRotation.z, -3.1415927f, DAT_142c49dd8);
        if (fabsf(arInOutData.MovementRotation.z) > 1.5707964f)
            arInOutData.MovementRotation.z = 3.1415927f;

        if (fabsf(arInOutData.MovementRotation.z) > 1.5707964f
            && arPreviousFrameData.fMovementSpeed >= 5.0f
            && !bTurning)
        {
            if (arInOutData.MovementRotation.z > 1.5707964f)
                arInOutData.MovementRotation.z = 1.5707964f;
            else if (arInOutData.MovementRotation.z < -1.5707964f)
                arInOutData.MovementRotation.z = -1.5707964f;
        }
    }

    if (DAT_1458ceb28->IsFreeRotation()
        && ShouldPivotToFaceCamera())
    {
        float fObjectAngleZ = data.Angle.z;

        TESCameraState *pState = DAT_1458ceb28->CurrentState();
        if (pState != nullptr)
            _InterlockedIncrement(pState->RefCount());
        float fCameraAngleZ = pState->AngleZ();
        if (_InterlockedDecrement(pState->RefCount()) == 0)
            delete pState;

        float fAngleZ = fCameraAngleZ - fObjectAngleZ;
        if (fAngleZ > 3.1415927f)
            fAngleZ = fmodf(fAngleZ - -3.1415927f, 6.2831855f) - 3.1415927f;
        else if (fAngleZ < -3.1415927f)
            fAngleZ = fmodf(fAngleZ - -3.1415927f, 6.2831855f) + 3.1415927f;

        if (afTimeDelta > 0.0f)
            fTimeScale = afTimeDelta;

        float fAngleSpeed = fAngleZ / fTimeScale;
        if (fAngleSpeed > 12.566371f)
            arInOutData.RotationSpeed.z = arInOutData.RotationSpeed.z + 12.566371f;
        else if (fAngleSpeed < -12.566371f)
            arInOutData.RotationSpeed.z = arInOutData.RotationSpeed.z - 12.566371f;
        else
            arInOutData.RotationSpeed.z = fAngleSpeed + arInOutData.RotationSpeed.z;

        arInOutData.MovementRotation.z = arInOutData.MovementRotation.z
            - afTimeDelta * arInOutData.RotationSpeed.z * 3.0f;
    }
}
}   // namespace f4m_140ec1700

// @f4 0x140ec1b30
// PlayerCharacter::DampenInput   playercharacter.cpp:15829
namespace f4m_140ec1b40 {
class TESRace;
class MenuOpenCloseEvent;
class MenuModeChangeEvent;
class UserEventEnabledEvent;
class OtherEventEnabledEvent;
class TESHitEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
struct MovementData;

// Player movement dampening settings (names from their atexit destroy functions).
extern SettingT<INISettingCollection> bDampenThirdPlayerControlsSC;
extern SettingT<INISettingCollection> bDampenFirstPlayerControlsSC;
extern SettingT<INISettingCollection> DAT_143795e40;   // fPlayerThirdAccelerationDampenTime_Controls
extern SettingT<INISettingCollection> DAT_143795e58;   // fPlayerThirdDecelerationDampenTime_Controls
extern SettingT<INISettingCollection> DAT_143795e70;   // fPlayerThirdPowerArmorAccelerationDampenTime_Controls
extern SettingT<INISettingCollection> DAT_143795e88;   // fPlayerThirdPowerArmorDecelerationDampenTime_Controls
extern SettingT<INISettingCollection> DAT_143795ea0;   // fPlayerFirstAccelerationDampenTime_Controls
extern SettingT<INISettingCollection> DAT_143795eb8;   // fPlayerFirstDecelerationDampenTime_Controls
extern SettingT<INISettingCollection> DAT_143795ed0;   // fPlayerFirstPowerArmorAccelerationDampenTime_Controls
extern SettingT<INISettingCollection> DAT_143795ee8;   // fPlayerFirstPowerArmorDecelerationDampenTime_Controls

namespace Movement
{
    // 0x70 bytes, zeroed by its constructor. Rows 0-3 are translation speeds, rows 4-6 rotation speeds
    // (from MaxSpeeds::ModifyTranslationSpeeds / ModifyRotationSpeeds).
    struct MaxSpeeds
    {
        enum { DIRECTION_FORWARD = 2 };   // name is a guess
        enum { SPEED_RUN = 2 };           // name is a guess (ModifyRunTranslationSpeeds scales column 2)

        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    fSpeeds[i][j] = 0.0f;
        }

        float fSpeeds[7][4];   // name is a guess
    };
}

class BGSMovementType
{
public:
    enum BaseMoveType { BASE_MOVE_DEFAULT = 0 };   // name is a guess

    // The TESForm part and the name come first: meaning unknown here.
    uint64_t uiUnknown0, uiUnknown8, uiUnknown10, uiUnknown18, uiUnknown20;
    Movement::MaxSpeeds kMaxSpeeds;   // +28 (name is a guess; zeroed by the constructor)
};

class TESRace
{
public:
    BGSMovementType* GetBaseMovementType(BGSMovementType::BaseMoveType aeType) const;
};

class TESObjectREFR
{
public:
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual ~TESObjectREFR();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual void UnknownVirtual460();
    virtual void UnknownVirtual468();
    virtual bool IsInThirdPerson() const;     // name is a guess: picks the third person settings
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual TESRace* GetVisualRace() const;   // name is a guess: power armor race, else the base race

    // meaning unknown
    uint64_t uiUnknown8, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    uint64_t uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    uint64_t uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    uint64_t uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    uint64_t uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    uint64_t uiUnknownF8, uiUnknown100, uiUnknown108;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t uiUnknown8, uiUnknown10;   // meaning unknown
};

struct IMovementState
{
public:
    virtual ~IMovementState();

protected:
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual8() const = 0;
    virtual void UnknownVirtual10() const = 0;
    virtual void UnknownVirtual18() const = 0;
    virtual void UnknownVirtual20() const = 0;
    virtual float DoGetMovementSpeed() const = 0;   // name is a guess (Do* like DoGetCurrentMaxSpeeds)
    virtual void UnknownVirtual30() const = 0;
    virtual void UnknownVirtual38() const = 0;
    virtual void UnknownVirtual40() const = 0;
    virtual void UnknownVirtual48() const = 0;
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arSpeeds) const = 0;
};

class ActorState : public IMovementState
{
public:
    uint64_t uiUnknown8;   // meaning unknown
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    // meaning unknown (event sinks, event sources and Actor members up to 0x490)
    uint64_t uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150, uiUnknown158, uiUnknown160;
    uint64_t uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190;
    uint64_t uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0;
    uint64_t uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0, uiUnknown1E8, uiUnknown1F0;
    uint64_t uiUnknown1F8, uiUnknown200, uiUnknown208, uiUnknown210, uiUnknown218, uiUnknown220;
    uint64_t uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240, uiUnknown248, uiUnknown250;
    uint64_t uiUnknown258, uiUnknown260, uiUnknown268, uiUnknown270, uiUnknown278, uiUnknown280;
    uint64_t uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0, uiUnknown2A8, uiUnknown2B0;
    uint64_t uiUnknown2B8, uiUnknown2C0, uiUnknown2C8, uiUnknown2D0, uiUnknown2D8, uiUnknown2E0;
    uint64_t uiUnknown2E8, uiUnknown2F0, uiUnknown2F8, uiUnknown300, uiUnknown308, uiUnknown310;
    uint64_t uiUnknown318, uiUnknown320, uiUnknown328, uiUnknown330, uiUnknown338, uiUnknown340;
    uint64_t uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360, uiUnknown368, uiUnknown370;
    uint64_t uiUnknown378, uiUnknown380, uiUnknown388, uiUnknown390, uiUnknown398, uiUnknown3A0;
    uint64_t uiUnknown3A8, uiUnknown3B0, uiUnknown3B8, uiUnknown3C0, uiUnknown3C8, uiUnknown3D0;
    uint64_t uiUnknown3D8, uiUnknown3E0, uiUnknown3E8, uiUnknown3F0, uiUnknown3F8, uiUnknown400;
    uint64_t uiUnknown408, uiUnknown410, uiUnknown418, uiUnknown420, uiUnknown428, uiUnknown430;
    uint64_t uiUnknown438, uiUnknown440, uiUnknown448, uiUnknown450, uiUnknown458, uiUnknown460;
    uint64_t uiUnknown468, uiUnknown470, uiUnknown478, uiUnknown480, uiUnknown488;
};

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IMovementPlayerControlsFilter
{
public:
    virtual ~IMovementPlayerControlsFilter();

protected:
    virtual void FilterControllerOutput(const MovementData& arInput, MovementData& arOutput, float afDelta) const = 0;
    virtual bool ShouldPlayLargeDeltas() const = 0;
    virtual void UnknownVirtual18() const = 0;   // placeholder, unused here
    virtual bool DampenRotationInput() const = 0;
    virtual bool DampenInput(float& arAcceleration, float& arDeceleration) const = 0;
};

class PlayerCharacter :
    public Actor,
    public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<MenuModeChangeEvent>,
    public BSTEventSink<UserEventEnabledEvent>,
    public BSTEventSink<OtherEventEnabledEvent>,
    public BSTEventSink<TESHitEvent>,
    public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
    public IMovementPlayerControlsFilter
{
protected:
    virtual bool DampenInput(float& arAcceleration, float& arDeceleration) const;
};

// src: PC_PDB_2019 0x140ec1b40
bool PlayerCharacter::DampenInput(float& arAcceleration, float& arDeceleration) const
{
    bool bThirdPerson = IsInThirdPerson();
    if (!((bThirdPerson && bDampenThirdPlayerControlsSC.uValue.b) || (!bThirdPerson && bDampenFirstPlayerControlsSC.uValue.b)))
        return false;

    bool bPowerArmor = PowerArmor::QActorInPowerArmor(*this);
    float fAccelerationTime;
    float fDecelerationTime;
    if (bThirdPerson)
    {
        if (bPowerArmor)
        {
            fAccelerationTime = DAT_143795e70.uValue.f;
            fDecelerationTime = DAT_143795e88.uValue.f;
        }
        else
        {
            fAccelerationTime = DAT_143795e40.uValue.f;
            fDecelerationTime = DAT_143795e58.uValue.f;
        }
    }
    else if (bPowerArmor)
    {
        fAccelerationTime = DAT_143795ed0.uValue.f;
        fDecelerationTime = DAT_143795ee8.uValue.f;
    }
    else
    {
        fAccelerationTime = DAT_143795ea0.uValue.f;
        fDecelerationTime = DAT_143795eb8.uValue.f;
    }

    if (fAccelerationTime < FLT_EPSILON)
        fAccelerationTime = 0.1f;
    if (fDecelerationTime < FLT_EPSILON)
        fAccelerationTime = 0.1f;   // the game resets the acceleration time here as well

    float fSpeed = DoGetMovementSpeed();
    TESRace* pRace = GetVisualRace();
    BGSMovementType* pMovementType = pRace ? pRace->GetBaseMovementType(BGSMovementType::BASE_MOVE_DEFAULT) : 0;
    if (pMovementType)
    {
        arAcceleration = pMovementType->kMaxSpeeds.fSpeeds[Movement::MaxSpeeds::DIRECTION_FORWARD][Movement::MaxSpeeds::SPEED_RUN] / fAccelerationTime;
        float fMaxSpeed = pMovementType->kMaxSpeeds.fSpeeds[Movement::MaxSpeeds::DIRECTION_FORWARD][Movement::MaxSpeeds::SPEED_RUN];
        arDeceleration = (fMaxSpeed > fSpeed ? fMaxSpeed : fSpeed) / fDecelerationTime;
    }
    else
    {
        Movement::MaxSpeeds maxSpeeds;
        if (DoGetCurrentMaxSpeeds(maxSpeeds))
        {
            float fMaxSpeed = maxSpeeds.fSpeeds[Movement::MaxSpeeds::DIRECTION_FORWARD][Movement::MaxSpeeds::SPEED_RUN];
            arAcceleration = fMaxSpeed / fAccelerationTime;
            arDeceleration = (fMaxSpeed > fSpeed ? fMaxSpeed : fSpeed) / fDecelerationTime;
        }
        else
        {
            arAcceleration = fSpeed * 10.0f;
            arDeceleration = fSpeed * 10.0f;
            return true;
        }
    }
    return true;
}
}   // namespace f4m_140ec1b40

// @f4 0x140ec69d0
// `anonymous namespace'::FireLowHealthIMod   playercharacter.cpp:11985
namespace f4m_140ec69e0 {
// src: PC_PDB_2019 0x140ec69e0

class TESImageSpaceModifier;
class NiAVObject;

class BGSDefaultObjectManager {
public:
    char pad[0x5b0];
    TESImageSpaceModifier* lowHealthIMod;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier*, float, NiAVObject*);
};

extern "C" TESImageSpaceModifier* DAT_145ac7bc8;
extern "C" bool bshouldFlerp;
extern "C" unsigned DAT_145ac8aec;
extern "C" float flerpRatio;

extern "C" float DAT_14372a770;
extern "C" float DAT_14372a788;
extern "C" float DAT_1437961b0;
extern "C" float DAT_143796198;
extern "C" float DAT_142c48d60;

void FireLowHealthIMod(float afHealthPct)
{
    if (!DAT_145ac7bc8)
        DAT_145ac7bc8 = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().lowHealthIMod;

    unsigned guard = DAT_145ac8aec;
    bool shouldFlerp;
    if (!(guard & 1)) {
        guard |= 1;
        DAT_145ac8aec = guard;
        shouldFlerp = (DAT_14372a770 != DAT_14372a788) && (DAT_1437961b0 != DAT_143796198);
        bshouldFlerp = shouldFlerp;
    } else {
        shouldFlerp = bshouldFlerp;
    }

    float ratio;
    if (!(guard & 2)) {
        guard |= 2;
        DAT_145ac8aec = guard;
        ratio = shouldFlerp ? (DAT_1437961b0 - DAT_143796198) / (DAT_14372a788 - DAT_14372a770)
                            : DAT_142c48d60;
        flerpRatio = ratio;
    } else {
        ratio = flerpRatio;
    }

    if (DAT_145ac7bc8) {
        float value = DAT_1437961b0;
        if (shouldFlerp) {
            if (afHealthPct > DAT_14372a770)
                afHealthPct = DAT_14372a770;
            else if (afHealthPct < DAT_14372a788)
                afHealthPct = DAT_14372a788;
            value = (afHealthPct - DAT_14372a770) * ratio + DAT_143796198;
        }
        ImageSpaceModifierInstanceForm::Trigger(DAT_145ac7bc8, value, 0);
    }
}
}   // namespace f4m_140ec69e0

// @f4 0x140ec70d0
// `anonymous namespace'::HandleShowTutorialMenu   playercharacter.cpp:15387
namespace f4m_140ec70e0 {
// src: PC_PDB_2019 0x140ec70e0 (`anonymous namespace'::HandleShowTutorialMenu, Game/AI/PlayerCharacter.cpp)

enum DEFAULT_OBJECT
{
};

class ActorValueInfo;

class ActorValue
{
public:
    char pad000[0xd8];
    ActorValueInfo* pTutorialValue;  // d8, the value whose tutorial waits for a positive percentage
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class UI
{
public:
    char pad000[0x1e0];
    unsigned int uiMenuMode;  // 1e0
};

class TaskQueueInterface
{
public:
    void QueueTutorialMenu(DEFAULT_OBJECT aeMessage);
};

class TutorialMenu
{
public:
    static void OpenTutorialMenu(DEFAULT_OBJECT aeMessage);
};

extern UI* DAT_1458d0898;                    // UI::pinstanceS
extern TaskQueueInterface* TaskQueueInterface_pInstance;    // TaskQueueInterface singleton

bool HandleShowTutorialMenu(const ActorValueInfo& arInfo, float afPercentage, float afThreshold, DEFAULT_OBJECT aeMessage)
{
    if ((&arInfo != BSTSingletonImplicit<ActorValue>::QInstance().pTutorialValue || afPercentage > 0.0f) && afPercentage < afThreshold) {
        if (DAT_1458d0898->uiMenuMode > 0) {
            TutorialMenu::OpenTutorialMenu(aeMessage);
            return true;
        }
        else {
            TaskQueueInterface_pInstance->QueueTutorialMenu(aeMessage);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ec70e0

// @f4 0x140ec71d0
// `anonymous namespace'::ChangeColorSaturation   playercharacter.cpp:15945
namespace f4m_140ec71e0 {
struct NiColor {
    float r, g, b;
};

extern "C" void ChangeColorSaturation_f(NiColor* self, float sat) {
    float g = self->g;
    float r = self->r;
    float b = self->b;
    float lum = sqrtf(g * g * 0.89f + r * r * 0.75f + b * b * 0.8f);
    self->r = (r - lum) * sat + lum;
    self->g = (g - lum) * sat + lum;
    self->b = (b - lum) * sat + lum;
}
}   // namespace f4m_140ec71e0

// @f4 0x140ec72d0
// <lambda_815156861e4a7d0cbf51d9cce21b3f54>::operator()   playercharacter.cpp:15964
namespace f4m_140ec72e0 {
extern SettingT<INISettingCollection> strPipboyScreenGlowEffect;
extern SettingT<INISettingCollection> fPipboyEffectColorSaturationMesh;
extern SettingT<INISettingCollection> bPipboyEffectColorOnLight;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorR;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorG;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorB;

struct NiNode;
struct NiAVObject;
struct BSGeometry;
struct BSShaderMaterial;
extern const char *BSFixedString_QString(const BSFixedString *);

struct NiObjectMethods {
  void *objectMethods[4];
  NiNode *(*IsNode)(NiAVObject *);
  void *sceneObjectMethods[3];
  BSGeometry *(*IsGeometry)(NiAVObject *);
  void *updateMethods[36];
  void (*SetAppCulled)(NiAVObject *, bool);
};
struct NiAVObject {
  NiObjectMethods *methods;
  unsigned __int64 referenceState;
  BSFixedString m_kName;
  char transformAndProperties[0x108 - 0x18];
  unsigned __int64 m_uFlags;
};
struct BSShaderMaterial {
  enum Type { Base, Effect, Lighting, Water };
  struct Methods {
    void *materialMethods[6];
    Type (*GetType)(BSShaderMaterial *);
  } *methods;
  char materialState[0x30];
};
struct NiColorA {
  float r, g, b, a;
};
struct BSEffectShaderMaterial : BSShaderMaterial {
  NiColorA kFalloffData;
  NiColorA kBaseColor;
};
struct BSShaderProperty {
  char propertyState[0x58];
  BSShaderMaterial *pMaterial;
};
struct BSGeometry {
  char geometryState[0x130];
  BSShaderProperty *spProperties[2];
};

struct lambda_815156861e4a7d0cbf51d9cce21b3f54 {
  const bool &recurse;
  const bool &show;
  int operator()(NiAVObject *apChild) const;
};
extern void NiNode_ForEachChild(NiNode *,
                          const lambda_815156861e4a7d0cbf51d9cce21b3f54 &);

static inline float clampChannel(float channel) {
  if (channel > 1.0f)
    return 1.0f;
  if (channel < 0.0f)
    return 0.0f;
  return channel;
}

// src: PC_PDB_2019 0x140ec72e0
int lambda_815156861e4a7d0cbf51d9cce21b3f54::operator()(
    NiAVObject *apChild) const {
  if (apChild) {
    if (apChild->methods->IsNode(apChild)) {
      if (recurse) {
        bool nestedRecurse = recurse;
        bool nestedShow = show;
        NiNode *node = apChild->methods->IsNode(apChild);
        if (node) {
          lambda_815156861e4a7d0cbf51d9cce21b3f54 visit = {nestedRecurse,
                                                           nestedShow};
          NiNode_ForEachChild(node, visit);
        }
      }
    } else {
      const char *prefix = strPipboyScreenGlowEffect.uValue.str;
      size_t length = strlen(prefix);
      if (_strnicmp(BSFixedString_QString(&apChild->m_kName), prefix, length) == 0 &&
          ((static_cast<unsigned char>(apChild->m_uFlags) & 1) != 0) == show) {
        if (show && bPipboyEffectColorOnLight.uValue.b) {
          BSGeometry *shape = apChild->methods->IsGeometry(apChild);
          if (shape && shape->spProperties[1]) {
            BSShaderMaterial *material = shape->spProperties[1]->pMaterial;
            if (material && material->methods->GetType(material) ==
                                BSShaderMaterial::Effect) {
              float r = fPipboyEffectColorR.uValue.f;
              float g = fPipboyEffectColorG.uValue.f;
              float b = fPipboyEffectColorB.uValue.f;
              float brightness =
                  sqrtf(r * r * 0.75f + g * g * 0.89f + b * b * 0.8f);
              r = (r - brightness) * fPipboyEffectColorSaturationMesh.uValue.f +
                  brightness;
              g = (g - brightness) * fPipboyEffectColorSaturationMesh.uValue.f +
                  brightness;
              b = (b - brightness) * fPipboyEffectColorSaturationMesh.uValue.f +
                  brightness;
              r = clampChannel(r);
              g = clampChannel(g);
              b = clampChannel(b);
              BSEffectShaderMaterial *effect =
                  static_cast<BSEffectShaderMaterial *>(material);
              effect->kBaseColor.r = r;
              effect->kBaseColor.g = g;
              effect->kBaseColor.b = b;
            }
          }
        }
        apChild->methods->SetAppCulled(apChild, !show);
      }
    }
  }
  return 1;
}
}   // namespace f4m_140ec72e0

// @f4 0x140ec7580
// PerkUtilities::CheckComponentRadarDistance   playercharacter.cpp:16852
namespace f4m_140ec7590 {
struct Object
{
    void** vtable;
};

extern float DAT_14372c678;
extern float DAT_14372c690;
extern unsigned char DAT_143796270[];
extern void* volatile pPlayer;

void* TESObjectREFR_GetHandle(__int64, void*);
unsigned char BSTScatterTableBase_QContainsKeyImpl(__int64, __int64);
float CombatUtilities_CalculateDistanceSquared(__int64, __int64);
float CombatUtilities_CalculateBoundDistanceSquared(__int64, __int64);

bool PerkUtilities_CheckComponentRadarDistance(Object* arRef, float afRadarDistance)
{
    uint64_t handle;
    bool result = false;
    __int64 ref = (__int64)arRef;
    __int64 vtable = (__int64)arRef->vtable;

    float threshold;
    float boundDistance;

    float radius = afRadarDistance;
    if (((__int64 (*)())*(__int64*)(vtable + 0x460))() != 0)
    {
        float base = DAT_14372c678;
        float dist2 = CombatUtilities_CalculateDistanceSquared(ref, (__int64)pPlayer + 0xd0);
        threshold = base + radius;
        threshold = threshold * threshold;
        if (dist2 < threshold)
        {
            void* handleOut = TESObjectREFR_GetHandle(ref, &handle);
            if (BSTScatterTableBase_QContainsKeyImpl((__int64)DAT_143796270, (__int64)handleOut) != 0)
            {
                threshold = DAT_14372c690;
                threshold = threshold + radius;
            }
            else
            {
                threshold = radius;
            }
            boundDistance = CombatUtilities_CalculateBoundDistanceSquared((__int64)pPlayer, ref);
            threshold = threshold * threshold;
            if (threshold > boundDistance)
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_140ec7590
