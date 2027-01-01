#include "f4_common.h"
#include "NiAVObject.h"
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"

// @f4 0x1412be2a0
// UIUtils::PlayPipboySound   uiutils.cpp:109
namespace f4m_1412be2b0 {
// src: modding community (BSSoundHandle)
struct SoundHandle_1412be2b0
{
    uint32_t id;    // 0x00
    bool     unk04;
    uint8_t  state; // 0x05
};

struct AudioManager_1412be2b0
{
    void BSAudioManager_GetSoundHandle(SoundHandle_1412be2b0* handle, void* sound, float unk, uint32_t flags, void* unk2);
};

AudioManager_1412be2b0* BSAudioManager_QInstance();
void                    BSSoundHandle_Play(SoundHandle_1412be2b0* handle);

struct SoundOwner_1412be2b0
{
    uint8_t unk00[0x20];
    uint8_t sound[1]; // 0x20
};

struct Object_1412be2b0
{
    SoundOwner_1412be2b0* BGSAudio_GetSoundDescriptor();
    void                  UIUtils_PlayPipboySound();
};

// Plays the object's sound, when it has one.
void Object_1412be2b0::UIUtils_PlayPipboySound()
{
    SoundOwner_1412be2b0* owner = BGSAudio_GetSoundDescriptor();
    if (owner)
    {
        SoundHandle_1412be2b0 handle;
        handle.id = 0xFFFFFFFF;
        handle.unk04 = false;
        handle.state = 0;
        BSAudioManager_QInstance()->BSAudioManager_GetSoundHandle(&handle, owner->sound, 0.0f, 0x12, NULL);
        BSSoundHandle_Play(&handle);
    }
}
}   // namespace f4m_1412be2b0

// @f4 0x1412be310
// UIUtils::PlayMenuSound   uiutils.cpp:120
namespace f4m_1412be320 {
class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
};

class BGSSoundDescriptor
{
public:
    virtual ~BGSSoundDescriptor();
};

class BGSSoundDescriptorForm : public TESForm, public BGSSoundDescriptor
{
};

class BGSMusicType
{
public:
    virtual ~BGSMusicType();
};

class BGSMusicTypeForm : public TESForm, public BGSMusicType
{
};

class FollowTargetBase
{
public:
    virtual ~FollowTargetBase();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class FollowTarget : public FollowTargetBase, public NiAVObject
{
};

struct BSSoundHandle
{
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;

    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    bool BSSoundHandle_SetOutputModel(NiAVObject* node);
    bool BSSoundHandle_Play();
};

class BSAudioManager
{
public:
    bool BSAudioManager_GetSoundHandle(BSSoundHandle* handle, BGSSoundDescriptor* descriptor, float delay, uint32_t flags, void* extra);
};

struct MusicRequest
{
    BGSMusicType* type;
    uint32_t priority;
    const char* name;
};

BGSSoundDescriptorForm* BGSAudio_GetSoundDescriptor(const char* name);
BSAudioManager* BSAudioManager_QInstance();
FollowTarget* BGSAudio_QUIOutputModel();
TESForm* TESForm_GetFormByEditorID(const char* name);
void BSMusicEvent_ProcessEvent(MusicRequest* request);

// Plays the sound descriptor with this editor ID at the listener, or queues the music type with that ID.
void UIUtils_PlayMenuSound(const char* name)
{
    BGSSoundDescriptorForm* sound = BGSAudio_GetSoundDescriptor(name);
    if (sound)
    {
        BSSoundHandle handle;
        BSAudioManager_QInstance()->BSAudioManager_GetSoundHandle(&handle, sound, 0.0f, 0x12, 0);
        handle.BSSoundHandle_SetOutputModel(BGSAudio_QUIOutputModel());
        handle.BSSoundHandle_Play();
    }
    else
    {
        TESForm* form = TESForm_GetFormByEditorID(name);
        if (form && form->formType == 0x71)
        {
            MusicRequest request = { static_cast<BGSMusicTypeForm*>(form), 0, "" };
            BSMusicEvent_ProcessEvent(&request);
        }
    }
}
}   // namespace f4m_1412be320

// @f4 0x1412be3e0
// UIUtils::PlayMenuSound   uiutils.cpp:140
namespace f4m_1412be3f0 {
// src: Bethesda's BSSoundHandle
struct BSSoundHandle_1412be3f0
{
    BSSoundHandle_1412be3f0() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    void BSSoundHandle_SetOutputModel(void* followObject); // SetObjectToFollow
    bool BSSoundHandle_Play();                   // Play

    uint32_t soundID;       // 0x00
    bool     assumeSuccess; // 0x04
    uint8_t  state;         // 0x05
};

// src: Bethesda's BSAudioManager
struct BSAudioManager_1412be3f0
{
    static BSAudioManager_1412be3f0* BSAudioManager_QInstance(); // GetSingleton
    bool BSAudioManager_GetSoundHandle(BSSoundHandle_1412be3f0* handle, void* descriptor, float delay, uint32_t flags, void* extra);
};

struct FUN_1412be3f0_Node
{
    uint8_t unk00[0x20];
    uint8_t object[8]; // 0x20, the scene object
};

FUN_1412be3f0_Node* BGSAudio_QUIOutputModel(); // the player's node

struct FUN_1412be3f0_Sound
{
    uint8_t unk00[0x20];
    uint8_t descriptor[8]; // 0x20
};

// Reasoned: plays a sound descriptor, optionally following the player.
void UIUtils_PlayMenuSound_2(FUN_1412be3f0_Sound* sound, bool followPlayer)
{
    if (sound)
    {
        BSSoundHandle_1412be3f0 handle;
        BSAudioManager_1412be3f0::BSAudioManager_QInstance()->BSAudioManager_GetSoundHandle(&handle, sound->descriptor, 0.0f, 0x12, NULL);
        if (followPlayer)
        {
            FUN_1412be3f0_Node* node = BGSAudio_QUIOutputModel();
            handle.BSSoundHandle_SetOutputModel(node ? node->object : NULL);
        }
        handle.BSSoundHandle_Play();
    }
}
}   // namespace f4m_1412be3f0

// @f4 0x1412be480
// UIUtils::PlayMenuSound_PreESM   uiutils.cpp:160
namespace f4m_1412be490 {
extern bool Main_bGameDataLoaded;

// A handle to a playing sound.  src: modding community (BSSoundHandle)
struct BSSoundHandle {
    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

// A file path built into a fixed buffer.
struct SoundPath {
    char buffer[0x104];
    const char* text;
};

// A resource id built from a path.
struct ResourceID {
    uint32_t file;
    uint32_t extension;
    uint32_t directory;
};

// The part of the listener that sounds can follow.
struct SoundAnchor {
    uint64_t unknown00;
};

// The object returned as the current listener.
struct Listener {
    uint8_t unknown00[0x30];
};

struct AnchoredListener : Listener, SoundAnchor {
};

const char* BSResource_PrepareName(char* buffer, uint32_t size, const char* name, const char* folder);
void BSResource_ID_ctor(ResourceID* id, const char* path);
void* BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandleByFile(void* manager, BSSoundHandle* handle, const ResourceID* id, uint32_t flags, uint8_t priority, const char* name);
bool BSSoundHandle_IsValid(BSSoundHandle* handle);
void BSSoundHandle_SetStaticAttenuation(BSSoundHandle* handle, uint16_t value);
AnchoredListener* BGSAudio_QMainMenuSoundCategory();
void BSSoundHandle_SetSoundCategory(BSSoundHandle* handle, SoundAnchor* anchor, uint32_t delay);
void BSSoundHandle_Play(BSSoundHandle* handle);

// Plays a sound file from the sound folder, following the listener when that option is on.
void UIUtils_PlayMenuSound_PreESM(const char* name, uint32_t value)
{
    BSSoundHandle handle;
    SoundPath path;
    path.text = BSResource_PrepareName(path.buffer, sizeof(path.buffer), name, "sound\\");
    ResourceID id;
    BSResource_ID_ctor(&id, path.text);
    BSAudioManager_GetSoundHandleByFile(BSAudioManager_QInstance(), &handle, &id, 0x12, 0x80, name);
    if (BSSoundHandle_IsValid(&handle)) {
        BSSoundHandle_SetStaticAttenuation(&handle, static_cast<uint16_t>(value));
        if (Main_bGameDataLoaded) {
            BSSoundHandle_SetSoundCategory(&handle, BGSAudio_QMainMenuSoundCategory(), 1000);
        }
        BSSoundHandle_Play(&handle);
    }
}
}   // namespace f4m_1412be490

// @f4 0x1412bea00
// UIUtils::GetButtonHTMLFromUserEvent   uiutils.cpp:693
namespace f4m_1412bea10 {
struct FixedString {
    const char* text;
};

struct IconEntry {
    FixedString name;
    char glyph;
    IconEntry* next;
};

struct ControllerIconMap {
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const IconEntry* chainEnd;
    size_t allocatorState;
    IconEntry* entries;
};

struct IconKeyPolicy {};
struct InputDeviceManager;
struct ControlMap;
struct LabelOutput;
struct MemoryManager;

extern ControllerIconMap DAT_14380ac50;
extern InputDeviceManager* DAT_145a5f668;
extern ControlMap* DAT_1459da210;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

FixedString* BSFixedStringCS_ctor(FixedString* name, const char* text);
FixedString* BSFixedStringCS_ctor_2(FixedString* name, const FixedString* source);
void BSFixedStringCS_dtor(FixedString* name);
void BSFixedStringCS_ctor_3(FixedString* name);
void BSFixedStringCS_op_assign(FixedString* name, const FixedString* source);
const char* BSFixedStringCS_QString(const FixedString* name);
uint32_t BSFixedStringCS_QLength(const FixedString* name);
FixedString* BSFixedString_ctor(FixedString* name, const char* text);
void BSFixedString_dtor(FixedString* name);
void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(ControllerIconMap* map, IconEntry* entries, uint32_t hash,
                   const FixedString& key, const char& glyph, const IconKeyPolicy& policy);
void BSTScatterTableBase_Rehash(ControllerIconMap* map);
void UIUtils_UpdateGamepadDependentButtonCodes(bool gamepad);
bool BSInputDeviceManager_QUsingGamepad(InputDeviceManager* devices);
bool ControlMap_GetButtonNameFromUserEvent(ControlMap* mappings, const FixedString* action, int32_t device, int32_t binding, FixedString* result);
void BSStringT_SPrintF(LabelOutput* output, const char* format, ...);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct LabelBuffer {
    union {
        char local[16];
        char* heap;
    } text;
    size_t length;
    size_t capacity;

    void Initialize()
    {
        capacity = sizeof(text.local) - 1;
        length = 0;
        text.local[0] = '\0';
    }

    const char* Data() const
    {
        return capacity >= sizeof(text.local) ? text.heap : text.local;
    }

    size_t Find(const char* needle, size_t start, size_t count) const
    {
        if (!count && start <= length)
            return start;
        size_t remaining;
        if (start < length && count <= (remaining = length - start)) {
            remaining -= count - 1;
            const char* cursor = Data() + start;
            const char* found;
            while ((found = std::char_traits<char>::find(cursor, remaining, *needle)) != 0) {
                if (!std::char_traits<char>::compare(found, needle, count))
                    return found - Data();
                remaining -= found - cursor + 1;
                cursor = found + 1;
            }
        }
        return static_cast<size_t>(-1);
    }
    void ReleaseHeap() const
    {
        if (capacity >= sizeof(text.local)) {
            char* storage = text.heap;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
        }
    }
};

void std_basic_string_assign(LabelBuffer* text, const char* data, size_t length);
void std_basic_string_assign_2(LabelBuffer* result, const LabelBuffer* source, size_t offset, size_t count);

bool UIUtils_GetButtonHTMLFromUserEvent(const FixedString* action, LabelOutput* label, uint32_t fontSize)
{
    if ((DAT_14380ac50.capacity - DAT_14380ac50.freeCount) == 0) {
        {
            const char glyph = 'A';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "Xenon_A");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'B';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "Xenon_B");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'C';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "Xenon_X");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'D';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "Xenon_Y");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'E';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "Xenon_Select");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'F';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "Xenon_LS");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'G';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "Xenon_L1");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'H';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "Xenon_L3");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'I';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "Xenon_L2");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'K';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "Xenon_RS");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'L';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "Xenon_R1");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'M';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "Xenon_R3");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'N';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "Xenon_R2");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'O';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "Xenon_Start");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'a';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "PSN_A");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'b';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "PSN_Y");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'c';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "PSN_X");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'd';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "PSN_B");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'f';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "PSN_L3");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'g';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "PSN_L1");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'i';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "PSN_LS");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'j';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "PSN_L2");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'l';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "PSN_R3");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'm';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "PSN_R1");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'n';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "PSN_RS");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'o';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "PSN_R2");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'p';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "PSN_Start");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 's';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "_Dpad_None");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 't';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "DPad_Left");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'u';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "DPad_Right");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'v';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "DPad_Down");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'w';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "DPad_Up");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'z';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor(&name, "PSN_Select");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&name);
        }
        UIUtils_UpdateGamepadDependentButtonCodes(BSInputDeviceManager_QUsingGamepad(DAT_145a5f668));
    }

    FixedString actionName;
    BSFixedStringCS_ctor_2(&actionName, action);
    const char* text = BSFixedStringCS_QString(action);
    LabelBuffer fullName;
    fullName.Initialize();
    const size_t textLength = *text == '\0' ? 0 : strlen(text);
    std_basic_string_assign(&fullName, text, textLength);
    const char separatorChar = ':';
    const size_t separator = fullName.Find(&separatorChar, 0, 1);
    uint32_t bindingIndex = UINT32_MAX;
    if (separator != static_cast<size_t>(-1)) {
        LabelBuffer suffix;
        suffix.Initialize();
        std_basic_string_assign_2(&suffix, &fullName, separator + 1, static_cast<size_t>(-1));
        bindingIndex = atoi(suffix.Data());

        LabelBuffer prefix;
        prefix.Initialize();
        std_basic_string_assign_2(&prefix, &fullName, 0, separator);
        FixedString prefixName;
        BSFixedStringCS_op_assign(&actionName, BSFixedStringCS_ctor(&prefixName, prefix.Data()));
        BSFixedStringCS_dtor(&prefixName);
        prefix.ReleaseHeap();
        suffix.ReleaseHeap();
    }

    FixedString resolvedName;
    BSFixedStringCS_ctor_3(&resolvedName);
    char glyph = '\0';
    bool resolved;
    {
        FixedString lookupName;
        const FixedString* lookup = BSFixedStringCS_ctor(&lookupName, BSFixedStringCS_QString(&actionName));
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, lookup->text, 0);
        IconEntry* initialIcon = nullptr;
        IconEntry* entries = DAT_14380ac50.entries;
        if (entries) {
            const size_t bucket = static_cast<size_t>(DAT_14380ac50.capacity - 1) & hash;
            IconEntry* entry = entries + bucket;
            if (entry && entry->next) {
                const char* key = lookup->text;
                const IconEntry* chainEnd = DAT_14380ac50.chainEnd;
                do {
                    if (entry->name.text == key) {
                        initialIcon = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        resolved = initialIcon != nullptr;
        if (resolved)
            glyph = initialIcon->glyph;
        BSFixedStringCS_dtor(&lookupName);
    }

    if (!resolved) {
        FixedString controlName;
        const FixedString* control = BSFixedString_ctor(&controlName, BSFixedStringCS_QString(&actionName));
        if (BSInputDeviceManager_QUsingGamepad(DAT_145a5f668)) {
            ControlMap_GetButtonNameFromUserEvent(DAT_1459da210, control, 2, bindingIndex, &resolvedName);
        } else if (!ControlMap_GetButtonNameFromUserEvent(DAT_1459da210, control, 0, bindingIndex, &resolvedName)) {
            ControlMap_GetButtonNameFromUserEvent(DAT_1459da210, control, 1, bindingIndex, &resolvedName);
        }
        resolved = BSFixedStringCS_QLength(&resolvedName) != 0;
        BSFixedString_dtor(&controlName);
        if (!resolved)
            BSStringT_SPrintF(label, "[%s]", BSFixedStringCS_QString(&actionName));
    }

    if (resolved) {
        char glyphPattern[260] = { '\0', '\0' };
        if (fontSize)
            strcat_s(glyphPattern, sizeof(glyphPattern), "<font face='$Controller_Buttons_Inverted' size='%u'>%c</font>");
        else
            strcat_s(glyphPattern, sizeof(glyphPattern), "<font face='$Controller_Buttons_Inverted' size='26'>%c</font>");
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, resolvedName.text, 0);
        auto findIcon = [&]() -> IconEntry* {
            IconEntry* found = nullptr;
            IconEntry* entries = DAT_14380ac50.entries;
            if (entries) {
                const size_t bucket = static_cast<size_t>(DAT_14380ac50.capacity - 1) & hash;
                IconEntry* entry = entries + bucket;
                if (entry && entry->next) {
                    const char* key = resolvedName.text;
                    const IconEntry* chainEnd = DAT_14380ac50.chainEnd;
                    do {
                        if (entry->name.text == key) {
                            found = entry;
                            break;
                        }
                        entry = entry->next;
                    } while (entry && entry != chainEnd);
                }
            }
            return found;
        };
        IconEntry* resolvedIcon = findIcon();
        if (resolvedIcon) glyph = resolvedIcon->glyph;
        if (glyph) {
            if (fontSize)
                BSStringT_SPrintF(label, glyphPattern, fontSize, static_cast<int>(glyph));
            else
                BSStringT_SPrintF(label, glyphPattern, static_cast<int>(glyph));
        } else {
            BSStringT_SPrintF(label, "[%s]", BSFixedStringCS_QString(&resolvedName));
        }
    }

    BSFixedStringCS_dtor(&resolvedName);
    fullName.ReleaseHeap();
    fullName.Initialize();
    BSFixedStringCS_dtor(&actionName);
    return resolved;
}
}   // namespace f4m_1412bea10

// @f4 0x1412c05a0
// UIUtils::UpdateGamepadDependentButtonCodes   uiutils.cpp:667
namespace f4m_1412c05b0 {
struct FixedString { const char* data; };
struct DirectionEntry;
struct ReplaceExisting {};
struct DirectionMap {
    uint32_t allocator;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    DirectionEntry* sentinel;
    void* storage;
    DirectionEntry* buckets;
};

extern DirectionMap DAT_14380ac50;
FixedString* BSFixedStringCS_ctor(FixedString* storage, const char* name);
void BSFixedStringCS_dtor(FixedString* storage);
void BSCRC32_GenerateCRC(uint32_t* hash, const char* internedName, uint32_t seed);
bool BSTScatterTableKernel_SetAt(DirectionMap* map, DirectionEntry* buckets, uint32_t hash, const FixedString* name, const uint8_t* value, const ReplaceExisting* replace);
void BSTScatterTableBase_Rehash(DirectionMap* map);

inline uint32_t HashDirection(const FixedString& name) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, name.data, 0);
    return hash;
}

void UIUtils_UpdateGamepadDependentButtonCodes(bool alternate) {
    if (!(DAT_14380ac50.capacity - DAT_14380ac50.freeCount))
        return;
    if (alternate) {
        {
            FixedString key;
            uint8_t code = 0x74;
            const FixedString* direction = BSFixedStringCS_ctor(&key, "Left");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.buckets, keyHash, direction, &code, &replace))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x75;
            const FixedString* direction = BSFixedStringCS_ctor(&key, "Right");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.buckets, keyHash, direction, &code, &replace))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x76;
            const FixedString* direction = BSFixedStringCS_ctor(&key, "Down");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.buckets, keyHash, direction, &code, &replace))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x77;
            const FixedString* direction = BSFixedStringCS_ctor(&key, "Up");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.buckets, keyHash, direction, &code, &replace))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&key);
        }
    } else {
        {
            FixedString key;
            uint8_t code = 0x54;
            const FixedString* direction = BSFixedStringCS_ctor(&key, "Left");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.buckets, keyHash, direction, &code, &replace))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x55;
            const FixedString* direction = BSFixedStringCS_ctor(&key, "Right");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.buckets, keyHash, direction, &code, &replace))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x56;
            const FixedString* direction = BSFixedStringCS_ctor(&key, "Down");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.buckets, keyHash, direction, &code, &replace))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x57;
            const FixedString* direction = BSFixedStringCS_ctor(&key, "Up");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!BSTScatterTableKernel_SetAt(&DAT_14380ac50, DAT_14380ac50.buckets, keyHash, direction, &code, &replace))
                BSTScatterTableBase_Rehash(&DAT_14380ac50);
            BSFixedStringCS_dtor(&key);
        }
    }
}
}   // namespace f4m_1412c05b0

// @f4 0x1412c0b70
// UIUtils::KillScreenEffects   uiutils.cpp:1048
namespace f4m_1412c0b80 {
class TESImageSpaceModifier : public TESForm
{
public:
    virtual ~TESImageSpaceModifier();
};

extern void* pPlayer;
extern char TESImageSpaceModifier_bAllowGetHit;
extern TESImageSpaceModifier* TESImageSpaceModifier_pGetHit;

void PlayerCharacter_StopLowHealthIMod(void* p);
void ImageSpaceModifierInstanceForm_Stop(TESImageSpaceModifier* m);
void ScreenSplatter_Clear();
TESForm* TESForm_GetFormByNumericID(uint32_t id);

static TESImageSpaceModifier* GetModifier()
{
    if (!TESImageSpaceModifier_bAllowGetHit)
        return 0;
    if (!TESImageSpaceModifier_pGetHit)
        TESImageSpaceModifier_pGetHit = dynamic_cast<TESImageSpaceModifier*>(TESForm_GetFormByNumericID(0x162));
    return TESImageSpaceModifier_pGetHit;
}

void UIUtils_KillScreenEffects()
{
    if (pPlayer) {
        PlayerCharacter_StopLowHealthIMod(pPlayer);
        ImageSpaceModifierInstanceForm_Stop(GetModifier());
        ScreenSplatter_Clear();
    }
}
}   // namespace f4m_1412c0b80

// @f4 0x1412c1670
// UIUtils::GetPlayerHPGain   uiutils.cpp:1142
namespace f4m_1412c1680 {
// UIUtils::GetPlayerHPGain: the health the player's active effects will still restore, summed over the effects whose
// conditions hold.

class Actor;
class MagicItem;

class TESObjectREFR;

class TESCondition
{
public:
    bool IsTrue(TESObjectREFR* apSubject, TESObjectREFR* apTarget) const;
};

class EffectSetting
{
public:
    bool CheckConditions(TESObjectREFR* apSubject, TESObjectREFR* apTarget);

    unsigned int QFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x70); }
    bool QHideInUI() const { return ((QFlags() >> 15) & 1) != 0; }
};

class EffectItem
{
public:
    EffectSetting* QEffectSetting() const { return *reinterpret_cast<EffectSetting* const*>(reinterpret_cast<const char*>(this) + 0x10); }
    const TESCondition& QConditions() const { return *reinterpret_cast<const TESCondition*>(reinterpret_cast<const char*>(this) + 0x20); }
};

class ActiveEffect
{
public:

    MagicItem* QSpell() const { return *reinterpret_cast<MagicItem* const*>(reinterpret_cast<const char*>(this) + 0x48); }
    EffectItem* QEffect() const { return *reinterpret_cast<EffectItem* const*>(reinterpret_cast<const char*>(this) + 0x50); }
    float QMagnitude() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x78); }
    unsigned int QFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x84); }
    bool QDispelled() const { return ((QFlags() >> 18) & 1) != 0; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
    struct iterator
    {
        T* p;
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& r) const { return p != r.p; }
    };
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
};

class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> DataA;   // 00
    unsigned char ucIterating;                                               // 18
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual ActiveEffectList* GetActiveEffectList();   // slot 7 (+0x38)

};

class PlayerCharacter
{
public:
    MagicTarget& QMagicTarget() { return *reinterpret_cast<MagicTarget*>(reinterpret_cast<char*>(this) + 0x110); }
    TESObjectREFR* QRef() { return reinterpret_cast<TESObjectREFR*>(this); }
};

extern PlayerCharacter* pPlayer;   // the player

namespace UIUtils
{
    float GetEffectHPGain(MagicItem* apSpell, EffectItem* apEffect, float afMagnitude);
    float GetPlayerHPGain();
}

// src: PC_PDB_2019 0x1412c1680
float UIUtils::GetPlayerHPGain()
{
    float fTotal = 0.0f;
    ActiveEffectList* pList = pPlayer->QMagicTarget().GetActiveEffectList();
    if (pList)
    {
        ++pList->ucIterating;
        typedef BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::iterator It;
        for (It it = pList->DataA.ibegin(), itEnd = pList->DataA.iend(); it != itEnd; ++it)
        {
            EffectItem* pItem = it->get() ? it->get()->QEffect() : 0;
            if (pItem && !pItem->QEffectSetting()->QHideInUI()
                && pItem->QConditions().IsTrue(pPlayer->QRef(), pPlayer->QRef())
                && pItem->QEffectSetting()->CheckConditions(pPlayer->QRef(), pPlayer->QRef()))
            {
                fTotal += GetEffectHPGain(it->get()->QSpell(), pItem, it->get()->QMagnitude());
            }
        }
        --pList->ucIterating;
    }
    return fTotal;
}
}   // namespace f4m_1412c1680

// @f4 0x1412c2110
// <lambda_a727906298793863e413457080424391>::operator()   uiutils.cpp:229
namespace f4m_1412c2120 {
uint8_t UIUtils_ShouldShowModSlot(char*, char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_a7279062_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value3 = *reinterpret_cast<char**>((value2 + 0x8));
    uint8_t result4 = UIUtils_ShouldShowModSlot(arg1, value2, value3, value1);
    char* value5 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint8_t*>(value5) = result4;
    char* value6 = *reinterpret_cast<char**>(arg0);
    uint8_t value7 = *reinterpret_cast<uint8_t*>(value6);
    bool value8 = value7 == 0;
    return value8;
}
}   // namespace f4m_1412c2120

// @f4 0x1412c2a70
// `anonymous namespace'::InitSpecialActorValuePointers   uiutils.cpp:799
namespace f4m_1412c2a80 {
extern void* DAT_145adc6d0;
extern void* DAT_145adc6d8;
extern void* DAT_145adc6e0;
extern void* DAT_145adc6e8;
extern void* DAT_145adc6f0;
extern void* DAT_145adc6f8;
extern void* DAT_145adc700;
void* BSTSingletonImplicit_QInstance_2();

void InitSpecialActorValuePointers_f()
{
    void* ptr1 = BSTSingletonImplicit_QInstance_2();
    DAT_145adc6d0 = *(void**)((uint8_t*)ptr1 + 0x248);
    void* ptr2 = BSTSingletonImplicit_QInstance_2();
    DAT_145adc6d8 = *(void**)((uint8_t*)ptr2 + 0x170);
    void* ptr3 = BSTSingletonImplicit_QInstance_2();
    DAT_145adc6e0 = *(void**)((uint8_t*)ptr3 + 0xc0);
    void* ptr4 = BSTSingletonImplicit_QInstance_2();
    DAT_145adc6e8 = *(void**)((uint8_t*)ptr4 + 0x88);
    void* ptr5 = BSTSingletonImplicit_QInstance_2();
    DAT_145adc6f0 = *(void**)((uint8_t*)ptr5 + 0x100);
    void* ptr6 = BSTSingletonImplicit_QInstance_2();
    DAT_145adc6f8 = *(void**)((uint8_t*)ptr6 + 0x18);
    void* ptr7 = BSTSingletonImplicit_QInstance_2();
    DAT_145adc700 = *(void**)((uint8_t*)ptr7 + 0x140);
}
}   // namespace f4m_1412c2a80

// @f4 0x1412c2c20
// <lambda_0e71b73a7e4b97d5c83f4a72221ea7e3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412c2c30 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0e71b73a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412c2c30

// @f4 0x1412c2ed0
// <lambda_c387a6128bf39464206f47d85752c32d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412c2ee0 {
struct Object
{
    const void* dispatch;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

struct ObjectRegistry
{
    uint8_t storage;
};

struct RegistryOwner
{
    uint8_t ownerState[0x100];
    ObjectRegistry registry;
};

extern RegistryOwner* DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(ObjectRegistry* registry, Object* object);

bool lambda_c387a612_op_call(void*, Object* const& entry)
{
    Object* object = entry;
    RegistryOwner* owner = DAT_1458cd0a0;
    const uint32_t state = object->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(&owner->registry, object);
        (void)object->flags;
    }
    return true;
}
}   // namespace f4m_1412c2ee0

// @f4 0x1412c3b50
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_a727906298793863e413457080424391> >   bgskeyword.h:474
namespace f4m_1412c3b60 {
struct Source_1412c3b60 {
    uint16_t* items;                  
    uint32_t count;                   
};

struct Context_1412c3b60 {
    uint64_t unk00;                   
    void* unk08;                      
};

struct Status_1412c3b60 {
    uint8_t* status;                  
    Context_1412c3b60* context;       
    void* extra;                      
};

void* BGSKeyword_GetTypedKeywordByIndex(int kind, uint16_t value);
uint8_t UIUtils_ShouldShowModSlot(void* object, Context_1412c3b60* context, void* unk08, void* extra);

void BGSTypedKeywordValueArray_ForEachKeyword(Source_1412c3b60* source, Status_1412c3b60* status)
{
    for (uint32_t i = 0; i < source->count; ++i)
    {
        void* object = BGSKeyword_GetTypedKeywordByIndex(2, source->items[i]);
        Context_1412c3b60* context = status->context;
        void* extra = status->extra;
        void* unk08 = context->unk08;
        uint8_t value = UIUtils_ShouldShowModSlot(object, context, unk08, extra);
        *status->status = value;
        if (*status->status != 0)
            break;
    }
}
}   // namespace f4m_1412c3b60

// @f4 0x1412c40a0
// `anonymous namespace'::MainStatusHandler::MainStatusHandler   uiutils.cpp:812
namespace f4m_1412c40b0 {
extern void* DAT_142d8da48[];
void MainStatus_RegisterForStageEvents(void* apThis);

void** MainStatusHandler_ctor(void** apThis)
{
	*apThis = DAT_142d8da48;
	MainStatus_RegisterForStageEvents(apThis);
	return apThis;
}
}   // namespace f4m_1412c40b0

// @f4 0x1412c40d0
// `anonymous namespace'::RobotSelectionCallback::RobotSelectionCallback
namespace f4m_1412c40e0 {
extern const void* const DAT_142d8d828[];

void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* arrayBase);

namespace
{
struct ZeroMember_1412c40e0
{
    ZeroMember_1412c40e0() : value(0) {}
    uint32_t value;
    uint32_t reserved;
};

class PrimaryBase_1412c40e0
{
public:
    PrimaryBase_1412c40e0()
    {
        vtable = DAT_142d8d828;
    }

    const void* const* vtable;
    ZeroMember_1412c40e0 unk08;
};

struct ArrayMember_1412c40e0
{
    ArrayMember_1412c40e0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class RobotSelectionCallback : public PrimaryBase_1412c40e0
{
public:
    RobotSelectionCallback();

private:
    ArrayMember_1412c40e0 array;
    uint32_t unk28;
};

// src: PC_PDB_2019 0x1412c40e0
RobotSelectionCallback::RobotSelectionCallback()
{
    unk28 = 0;
}
}
}   // namespace f4m_1412c40e0

// @f4 0x1412c4320
// `anonymous namespace'::MainStatusHandler::~MainStatusHandler   uiutils.cpp:818
namespace f4m_1412c4330 {
extern void* DAT_142d8da48[];
extern void* DAT_142c4df38[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void MainStatusHandler_dtor(void** apThis)
{
	*apThis = DAT_142d8da48;
	MainStatus_UnregisterForStageEvents(apThis);
	*apThis = DAT_142c4df38;
}
}   // namespace f4m_1412c4330

// @f4 0x1412c4350
// `anonymous namespace'::RobotSelectionCallback::~RobotSelectionCallback
namespace f4m_1412c4360 {
extern void* DAT_142c632f8[];
void BSTArray_dtor(void* apThis);

void RobotSelectionCallback_dtor(void** apThis)
{
	BSTArray_dtor(apThis + 2);
	*apThis = DAT_142c632f8;
}
}   // namespace f4m_1412c4360

// @f4 0x1412c47c0
// UpdateHPGainFunctor::operator()   uiutils.cpp:1121
namespace f4m_1412c47d0 {
// src: PC_PDB_2019 0x1412c47d0 (declaration types; members are read and written at byte offsets)

extern uint64_t pPlayer;
bool EffectSetting_CheckConditions(uint8_t*, uint8_t*, uint8_t*);
bool TESCondition_IsTrue(uint8_t*, uint8_t*, uint8_t*);
float UIUtils_GetEffectHPGain(uint8_t*, uint8_t*, float);

struct Acc50_uint64_t_1412c47d0 {
    uint8_t pad[0x50];
    uint64_t f;
    uint64_t Get() const { return f; }
};

int32_t UpdateHPGainFunctor_op_call(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    bool r1;
    uint64_t t2;
    uint64_t t3;
    bool r4;
    uint64_t t5;
    uint64_t t6;
    float t7;
    float r8;
        v0 = (*(uint64_t*)(a1) != (uint64_t)0) ? ((const Acc50_uint64_t_1412c47d0*)(*(uint64_t*)(a1)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x10) + 0x70) >> (uint8_t)0xf) & (uint8_t)0x1) == (uint8_t)0x0)) {
            t0 = pPlayer;
            r1 = TESCondition_IsTrue((uint8_t*)(v0 + (uint64_t)0x20), (uint8_t*)t0, (uint8_t*)t0);
            if (((uint8_t)r1 != (uint8_t)0x0)) {
                t2 = pPlayer;
                t3 = *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x10);
                r4 = EffectSetting_CheckConditions((uint8_t*)t3, (uint8_t*)t2, (uint8_t*)t2);
                if (((uint8_t)r4 != (uint8_t)0x0)) {
                    t5 = *(uint64_t*)(a1);
                    t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x48);
                    t7 = *(float*)((uint8_t*)(uint8_t*)t5 + 0x78);
                    r8 = UIUtils_GetEffectHPGain((uint8_t*)t6, (uint8_t*)v0, t7);
                    *(float*)(self) = (r8 + *(float*)(self));
                }
            }
        }
        v1 = v0;
    } else {
        v1 = (uint64_t)0;
    }
    return (int32_t)1;
}
}   // namespace f4m_1412c47d0

// @f4 0x1412c48c0
// `anonymous namespace'::MainStatusHandler::`scalar deleting destructor'
namespace f4m_1412c48d0 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142d8da48[];
    extern char DAT_142c4df38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void MainStatus_UnregisterForStageEvents(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct MainStatusHandler_scalar_deleting_destructor {
    void* vptr;

    MainStatusHandler_scalar_deleting_destructor(int flag);
};

MainStatusHandler_scalar_deleting_destructor::MainStatusHandler_scalar_deleting_destructor(int flag)
{
    vptr = DAT_142d8da48;
    MainStatus_UnregisterForStageEvents(this);
    vptr = DAT_142c4df38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1412c48d0

// @f4 0x1412c4930
// `anonymous namespace'::RobotSelectionCallback::`scalar deleting destructor'
namespace f4m_1412c4940 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
void BSTArray_dtor(void* apThis);
extern void* DAT_142c632f8[];

Object* RobotSelectionCallback_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSTArray_dtor(&apThis->k10);
	apThis->pVtable = DAT_142c632f8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1412c4940

// @f4 0x1412c4e50
// Scaleform::UTF8Util::DecodeNextChar   sf_utf8util.h:83
namespace f4m_1412c4e60 {
uint32_t Scaleform_UTF8Util_DecodeNextChar_Advance0();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Scaleform_UTF8Util_DecodeNextChar(char* arg0)
{
    uint32_t result1 = Scaleform_UTF8Util_DecodeNextChar_Advance0();
    if (result1 == 0) {
        *reinterpret_cast<uint64_t*>(arg0) -= 1;
    }
}
}   // namespace f4m_1412c4e60

// @f4 0x1412c5100
// `anonymous namespace'::MainStatusHandler::ProcessEvent   uiutils.cpp:827
namespace f4m_1412c5110 {
void InitSpecialActorValuePointers_f(void* a1);

int MainStatusHandler_ProcessEvent(void* self, const int* status)
{
    if (*status == 2)
        InitSpecialActorValuePointers_f(self);
    return 0;
}
}   // namespace f4m_1412c5110

// @f4 0x142ad16c0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142ad16d0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ad16d0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ad16d0

// @f4 0x142ad1760
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ad1770 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142ad1770

// @f4 0x142ad1770
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ad1780 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_7();

void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_142ad1780

// @f4 0x142ad1780
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ad1790 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_8();

void init_MaxKeyValue_8()
{
    atexit_f(destroy_MaxKeyValue_8);
}
}   // namespace f4m_142ad1790

// @f4 0x142ad1790
// UIUtils::`dynamic initializer for 'ButtonCodeToCharMap''   uiutils.cpp:663
namespace f4m_142ad17a0 {
void atexit_f(void (*)());
void UIUtils_destroy_ButtonCodeToCharMap();

void UIUtils_init_ButtonCodeToCharMap()
{
    atexit_f(UIUtils_destroy_ButtonCodeToCharMap);
}
}   // namespace f4m_142ad17a0

// @f4 0x142ad17f0
// `anonymous namespace'::`dynamic initializer for 'StatusHandler''   uiutils.cpp:835
namespace f4m_142ad1800 {
struct GlobalObject;
extern GlobalObject DAT_14380ac78;
void MainStatus_RegisterForStageEvents(GlobalObject* object);
void destroy_StatusHandler();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_StatusHandler()
{
    MainStatus_RegisterForStageEvents(&DAT_14380ac78);
    return atexit_f(destroy_StatusHandler);
}
}   // namespace f4m_142ad1800

// @f4 0x142ad1810
// UIUtils::`dynamic initializer for 'boundMax''   uiutils.cpp:885
namespace f4m_142ad1820 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float UIUtils_boundMax;
extern float DAT_145adc68c;
extern float DAT_145adc690;

void UIUtils_init_boundMax()
{
    UIUtils_boundMax = NiPoint3_ZERO;
    DAT_145adc68c = DAT_145c08da4;
    DAT_145adc690 = DAT_145c08da8;
}
}   // namespace f4m_142ad1820

// @f4 0x142ad1850
// UIUtils::`dynamic initializer for 'boundMin''   uiutils.cpp:884
namespace f4m_142ad1860 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float UIUtils_boundMin;
extern float DAT_145adc67c;
extern float DAT_145adc680;

void UIUtils_init_boundMin()
{
    UIUtils_boundMin = NiPoint3_ZERO;
    DAT_145adc67c = DAT_145c08da4;
    DAT_145adc680 = DAT_145c08da8;
}
}   // namespace f4m_142ad1860

// @f4 0x142ad1910
// UIUtils::`dynamic initializer for 'hitPos''   uiutils.cpp:886
namespace f4m_142ad1920 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float UIUtils_hitPos;
extern float DAT_145adc69c;
extern float DAT_145adc6a0;

void UIUtils_init_hitPos()
{
    UIUtils_hitPos = NiPoint3_ZERO;
    DAT_145adc69c = DAT_145c08da4;
    DAT_145adc6a0 = DAT_145c08da8;
}
}   // namespace f4m_142ad1920

// @f4 0x142ad1950
// `anonymous namespace'::`dynamic initializer for 'pSPECIAL_ActorValues''   uiutils.cpp:788
namespace f4m_142ad1960 {
struct DefaultObjectSource
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	void* unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	void* unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	void* unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	void* unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	void* unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	void* unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	void* unk248;  // 248
};

DefaultObjectSource* BSTSingletonImplicit_QInstance_2();  // the source singleton

extern void* DAT_145adc6d0[7];  // cached default objects

// src: reasoned - static initializer caching seven entries of the singleton.
void init_pSPECIAL_ActorValues()
{
	DAT_145adc6d0[0] = BSTSingletonImplicit_QInstance_2()->unk248;
	DAT_145adc6d0[1] = BSTSingletonImplicit_QInstance_2()->unk170;
	DAT_145adc6d0[2] = BSTSingletonImplicit_QInstance_2()->unk0C0;
	DAT_145adc6d0[3] = BSTSingletonImplicit_QInstance_2()->unk088;
	DAT_145adc6d0[4] = BSTSingletonImplicit_QInstance_2()->unk100;
	DAT_145adc6d0[5] = BSTSingletonImplicit_QInstance_2()->unk018;
	DAT_145adc6d0[6] = BSTSingletonImplicit_QInstance_2()->unk140;
}
}   // namespace f4m_142ad1960

// @f4 0x142bf6a80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bf6a90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bf6a90

// @f4 0x142bf6a90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf6aa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bf6aa0

// @f4 0x142bf6aa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bf6ab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bf6ab0

// @f4 0x142bf6ab0
// UIUtils::`dynamic atexit destructor for 'ButtonCodeToCharMap''
namespace f4m_142bf6ac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14380ac50;
void BSTScatterTableBase_dtor(void *object);

void UIUtils_destroy_ButtonCodeToCharMap() { BSTScatterTableBase_dtor(&DAT_14380ac50); }
}   // namespace f4m_142bf6ac0

// @f4 0x142bf6ac0
// `anonymous namespace'::`dynamic atexit destructor for 'StatusHandler''
namespace f4m_142bf6ad0 {
extern void* DAT_14380ac78;
extern void* DAT_142d8da48[];
extern void* DAT_142c4df38[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void destroy_StatusHandler()
{
	DAT_14380ac78 = DAT_142d8da48;
	MainStatus_UnregisterForStageEvents(&DAT_14380ac78);
	DAT_14380ac78 = DAT_142c4df38;
}
}   // namespace f4m_142bf6ad0
