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

// @f4 0x1412be580
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412be590 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412be590

// @f4 0x1412be5d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412be5e0 {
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
}   // namespace f4m_1412be5e0

// @f4 0x1412be970
// UIUtils::GetButtonFromUserEvent   uiutils.cpp:639
namespace f4m_1412be980 {
extern void* DAT_145a5f668;
extern void* DAT_1459da210;

bool BSInputDeviceManager_QUsingGamepad(void* object);
bool ControlMap_GetButtonNameFromUserEvent(void* manager, void* arg, uint32_t mode, uint32_t flags, void* extra);
int BSFixedStringCS_QLength(void* object);

bool UIUtils_GetButtonFromUserEvent(void* arg, void* object, uint32_t flags)
{
    bool result = BSInputDeviceManager_QUsingGamepad(DAT_145a5f668);
    if (result)
    {
        ControlMap_GetButtonNameFromUserEvent(DAT_1459da210, arg, 2, flags, object);
    }
    else
    {
        if (!ControlMap_GetButtonNameFromUserEvent(DAT_1459da210, arg, 0, flags, object))
            ControlMap_GetButtonNameFromUserEvent(DAT_1459da210, arg, 1, flags, object);
    }
    return BSFixedStringCS_QLength(object) != 0;
}
}   // namespace f4m_1412be980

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

// @f4 0x1412c0ae0
// UIUtils::GetAllButtonsForUserEvent   uiutils.cpp:656
namespace f4m_1412c0af0 {
extern uint64_t DAT_1459da210;
uint64_t ControlMap_GetButtonNameFromUserEvent(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);

void UIUtils_GetAllButtonsForUserEvent(uint64_t argument1,uint64_t argument2,uint64_t argument3)

{
  char value1;
  
  value1 = (char)(ControlMap_GetButtonNameFromUserEvent((uint64_t)(DAT_1459da210),(uint64_t)(argument1),(uint64_t)(0),(uint32_t)(0xffffffff),(uint64_t)(argument2)));
  if (value1 == '\0') {
    ControlMap_GetButtonNameFromUserEvent((uint64_t)(DAT_1459da210),(uint64_t)(argument1),(uint64_t)(1),(uint32_t)(0xffffffff),(uint64_t)(argument2));
  }
  ControlMap_GetButtonNameFromUserEvent((uint64_t)(DAT_1459da210),(uint64_t)(argument1),(uint64_t)(2),(uint32_t)(0xffffffff),(uint64_t)(argument3));
  return;
}
}   // namespace f4m_1412c0af0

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

// @f4 0x1412c1210
// UIUtils::ShowTrainingMenu   uiutils.cpp:628
namespace f4m_1412c1220 {
// Does nothing (an empty override or callback).
void UIUtils_ShowTrainingMenu()
{
}
}   // namespace f4m_1412c1220

// @f4 0x1412c1490
// UIUtils::GetSPECIALActorValueInfo   uiutils.cpp:842
namespace f4m_1412c14a0 {
extern void* DAT_145adc6d0[]; // a global table of pointers

// Reasoned: entry i of the global table.
void* UIUtils_GetSPECIALActorValueInfo(uint32_t index)
{
    return DAT_145adc6d0[index];
}
}   // namespace f4m_1412c14a0

// @f4 0x1412c14b0
// UIUtils::GetSPECIALActorValueInfoByFormID   uiutils.cpp:851
namespace f4m_1412c14c0 {
extern "C" {
    extern void* DAT_145adc6d0[];
}

struct FUN_1412c14c0_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void* UIUtils_GetSPECIALActorValueInfoByFormID(uint32_t ecx)
{
    void** array = DAT_145adc6d0;
    uint32_t idx = 0xFFFFFFFFU;
    uint32_t i = 0;

    do {
        if (idx != 0xFFFFFFFFU) {
            break;
        }

        FUN_1412c14c0_Struct* item = reinterpret_cast<FUN_1412c14c0_Struct*>(array[i]);
        if (item->unk14 == ecx) {
            idx = i;
        }

        ++i;
    } while (i < 7);

    return array[idx];
}
}   // namespace f4m_1412c14c0

// @f4 0x1412c14f0
// UIUtils::GetSPECIALIndex   uiutils.cpp:865
namespace f4m_1412c1500 {
extern void* DAT_145adc6d0[];

int UIUtils_GetSPECIALIndex(void* object)
{
    int result = -1;
    void** array = DAT_145adc6d0;
    uint32_t i = 0;
    do
    {
        if (result != -1)
            break;
        if (*array == object)
            result = i;
        ++i;
        ++array;
    } while (i < 7);
    return result;
}
}   // namespace f4m_1412c1500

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

// @f4 0x1412c1770
// UIUtils::GetMouseScreenPos   uiutils.cpp:910
namespace f4m_1412c1780 {
extern void* UIUtils_pScreenTarget;
extern void* DAT_145a67210;
extern uint8_t UIUtils_bMouseOverScreen;
extern float UIUtils_fMouseScreenX;
extern float UIUtils_fMouseScreenY;

uint8_t UIUtils_GetMouseScreenPos(uint32_t* a, uint32_t* b) {
    *b = 0;
    *a = 0;
    if (UIUtils_pScreenTarget == nullptr) {
        return 0;
    }
    void* host = DAT_145a67210;
    if (*(uint32_t*)((uint8_t*)host + 0x50) > 0) {
        *(float*)a = UIUtils_fMouseScreenX;
        *(float*)b = UIUtils_fMouseScreenY;
        return UIUtils_bMouseOverScreen;
    }
    return 0;
}
}   // namespace f4m_1412c1780

// @f4 0x1412c17c0
// UIUtils::GetRefractionOffset   uiutils.cpp:931
namespace f4m_1412c17d0 {
extern void* UIUtils_pScreenTarget;
extern void* DAT_145a67210;
extern uint8_t UIUtils_bMouseOverScreen;
extern float UIUtils_fRefractionOffsetX;
extern float UIUtils_fRefractionOffsetY;

uint8_t UIUtils_GetRefractionOffset(uint32_t* a, uint32_t* b) {
    *b = 0;
    *a = 0;
    if (UIUtils_pScreenTarget == nullptr) {
        return 0;
    }
    void* host = DAT_145a67210;
    if (*(uint32_t*)((uint8_t*)host + 0x50) > 0) {
        *(float*)a = UIUtils_fRefractionOffsetX;
        *(float*)b = UIUtils_fRefractionOffsetY;
        return UIUtils_bMouseOverScreen;
    }
    return 0;
}
}   // namespace f4m_1412c17d0

// @f4 0x1412c1810
// UIUtils::SetScreenGeometry   uiutils.cpp:900
namespace f4m_1412c1820 {
extern void* UIUtils_pScreenTarget;

void UIUtils_SetScreenGeometry(void* rcx)
{
    UIUtils_pScreenTarget = rcx;
}
}   // namespace f4m_1412c1820

// @f4 0x1412c1cd0
// UIUtils::ShouldShowModSlot   uiutils.cpp:399
namespace f4m_1412c1ce0 {
extern "C" unsigned __int64 DAT_1458cf080;

// Operator() of the two capture objects used below.
extern "C" int lambda_c394edef_op_call(void* captures, const void* element);
extern "C" int lambda_bf8b45bd_op_call(void* captures, const void* form);

// Array of loose-mod container references: src: reasoned
struct LooseModArray {
    char pad0[8];
    const void** pBuffer;
    char pad10[8];
    uint32_t iSize;

    bool empty() const { return iSize == 0; }
    const void** begin() const { return empty() ? nullptr : pBuffer; }
    const void** end() const { return empty() ? nullptr : pBuffer + iSize; }
};

// One form array inside the data handler: src: reasoned
struct FormArray {
    void* pBuffer;
    uint32_t capacity;
    char padC[4];
    uint32_t iSize;

    bool empty() const { return iSize == 0; }
    const void** begin() const { return empty() ? nullptr : (const void**)pBuffer; }
    const void** end() const { return empty() ? nullptr : (const void**)pBuffer + iSize; }
};

struct DataHandler {
    char pad0[0xdd0];
    FormArray forms;
};

// References captured for the two scan helpers: src: reasoned
struct ModSlotCaptures {
    void* firstRef;
    void* secondRef;
    void* thirdRef;
    void* resultRef;
};

// UIUtils::ShouldShowModSlot  // src: PDB 1.10.155
bool UIUtils_ShouldShowModSlot(const void* apKeyword, const void* apItem, const void* apStack,
                   const LooseModArray* arLooseModContainersA)
{
    bool result = false;
    bool bretVal = false;

    ModSlotCaptures captures;
    captures.firstRef = (void*)&apItem;
    captures.secondRef = (void*)&bretVal;
    captures.thirdRef = (void*)&apKeyword;

    const void** pMod = arLooseModContainersA->begin();
    const void** pModEnd = arLooseModContainersA->end();
    if (pMod != pModEnd) {
        do {
            if (lambda_c394edef_op_call(&captures, pMod) != 1)
                break;
            ++pMod;
        } while (pMod != pModEnd);
        result = bretVal;
        if (result)
            goto done;
    }

    captures.firstRef = (void*)&apStack;
    captures.secondRef = (void*)&apKeyword;
    captures.thirdRef = (void*)&apItem;
    captures.resultRef = (void*)&bretVal;

    DataHandler* handler = (DataHandler*)DAT_1458cf080;
    const void** pForm = handler->forms.begin();
    const void** pFormEnd = handler->forms.end();
    if (pForm != pFormEnd) {
        do {
            if (*pForm != nullptr && lambda_bf8b45bd_op_call(&captures, *pForm) == 0)
                break;
            ++pForm;
        } while (pForm != pFormEnd);
        return bretVal;
    }

done:
    return result;
}
}   // namespace f4m_1412c1ce0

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

// @f4 0x1412c2150
// `anonymous namespace'::PlayerHasWeapons   uiutils.cpp:243
namespace f4m_1412c2160 {
struct Query_1412c2160 {
    bool* found;             
    void** value;            
};

struct Task_1412c2160 {
    void* object;            
    Query_1412c2160* query;  
};

struct Context_1412c2160 {
    uint8_t unk00[0x58];     
    void* unk58;             
    uint8_t unk60[0x18];     
    void* unk78;             
};

struct Manager_1412c2160 {
    uint8_t unk00[0xf8];       
    Context_1412c2160* context; 
};

extern Manager_1412c2160* pPlayer;

void BSReadWriteLock_LockForRead(void* listener);
void BSTArray_ForEach(void* notifier, Query_1412c2160* query);
void BSReadWriteLock_UnlockRead(void* listener);
void* TESObjectREFR_HasContainer(Manager_1412c2160* manager);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject(void* object, Task_1412c2160* task);

bool PlayerHasWeapons_f(void* param)
{
    bool found = false;
    Query_1412c2160 query = { &found, &param };

    Manager_1412c2160* manager = pPlayer;
    Context_1412c2160* context = manager->context;
    if (context)
    {
        void* listener = &context->unk78;
        BSReadWriteLock_LockForRead(listener);
        BSTArray_ForEach(&context->unk58, &query);
        if (listener)
            BSReadWriteLock_UnlockRead(listener);
    }
    else
    {
        void* object = TESObjectREFR_HasContainer(manager);
        if (object)
        {
            Task_1412c2160 task;
            task.object = BGSInventoryItem_GetScratchItem();
            task.query = &query;
            TESContainer_ForEachContainerObject(object, &task);
        }
    }
    return found;
}
}   // namespace f4m_1412c2160

// @f4 0x1412c2230
// <lambda_d5ef2ffd6b539c66400767a297e9e346>::operator()   uiutils.cpp:246
namespace f4m_1412c2240 {
uint64_t TESForm_GetFormComponent(uint64_t, uint32_t, bool);
uint64_t HasNullMods_f(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t pPlayer;

bool lambda_d5ef2ffd_op_call(uint64_t arg1, uint64_t arg2)
{
    bool result;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint8_t value191 = *reinterpret_cast<const uint8_t*>(value101 + 0x1a);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint8_t*>(value231) = static_cast<uint8_t>(value191 == 0x2b);
    const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value361 = *reinterpret_cast<const uint8_t*>(value331);
    if (!(value361 == 0)) {
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult491 = TESForm_GetFormComponent(value411, 0x41505041, value191 == 0x2b);
        if (!(callResult491 == 0)) {
            const uint32_t value591 = *reinterpret_cast<const uint32_t*>(callResult491 + 0x10);
            if (!(value591 == 0)) {
                const uint64_t value651 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t value691 = pPlayer;
                const uint64_t value791 = *reinterpret_cast<const uint64_t*>(value651);
                const uint64_t callResult851 = HasNullMods_f(value791, value691, arg2, callResult491);
                const uint64_t value901 = *reinterpret_cast<const uint64_t*>(arg1);
                *reinterpret_cast<uint8_t*>(value901) = static_cast<uint8_t>(callResult851);
            } else {
                const uint64_t value971 = *reinterpret_cast<const uint64_t*>(arg1);
                *reinterpret_cast<uint8_t*>(value971) = 0;
            }
        } else {
            const uint64_t value971 = *reinterpret_cast<const uint64_t*>(arg1);
            *reinterpret_cast<uint8_t*>(value971) = 0;
        }
    }
    const uint64_t value1031 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value1131 = *reinterpret_cast<const uint8_t*>(value1031);
    result = value1131 == static_cast<uint8_t>(0);
    return result;
}
}   // namespace f4m_1412c2240

// @f4 0x1412c22c0
// `anonymous namespace'::ReferenceHasArmor   uiutils.cpp:268
namespace f4m_1412c22d0 {
// src: reasoned names from the inventory entry layout and armor form type.
struct ArmorQuery;
struct FormProperty;
struct InventorySource;
struct ArmorComponent {
    virtual void Unresolved();
    virtual bool Matches(ArmorQuery* query, bool useDefault);
};

struct InventoryObject {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint16_t unknown18;
    uint8_t formType;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t unknown0E0;
    uint64_t unknown0E8;
    uint64_t unknown0F0;
    uint64_t unknown0F8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1A0;
    uint64_t unknown1A8;
    uint64_t unknown1B0;
    uint64_t unknown1B8;
    uint64_t unknown1C0;
    uint64_t unknown1C8;
    uint64_t unknown1D0;
    uint64_t unknown1D8;
    uint64_t unknown1E0;
    uint64_t unknown1E8;
    uint64_t unknown1F0;
    uint64_t unknown1F8;
    uint64_t unknown200;
    uint64_t unknown208;

    ArmorComponent armorComponent;
};

struct InventoryEntry {
    InventoryObject* object;
    void* stacks;
};

// src: reasoned name for the inventory entry iterator.
struct InventoryIterator {
    InventoryEntry* entry;

    bool operator!=(const InventoryIterator& other) const { return entry != other.entry; }
    InventoryEntry& operator*() const { return *entry; }
    InventoryIterator& operator++()
    {
        ++entry;
        return *this;
    }
};

// src: reasoned name for the inventory entry range.
struct InventoryRange {
    InventoryIterator first;
    InventoryIterator last;

    InventoryIterator begin() const { return first; }
    InventoryIterator end() const { return last; }
};

struct AttachParentData {
    uint64_t unknown00;
    uint64_t unknown08;
    uint32_t count;
};

struct InventoryList {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    uint32_t unknown6C;
    uint64_t unknown70;
    BSSpinLock lock;
};

struct InventoryOwner {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    uint64_t unknownA8;
    uint64_t unknownB0;
    uint64_t unknownB8;
    uint64_t unknownC0;
    uint64_t unknownC8;
    uint64_t unknownD0;
    uint64_t unknownD8;
    uint64_t unknownE0;
    uint64_t unknownE8;
    uint64_t unknownF0;

    InventoryList* inventory;
};

AttachParentData* TESForm_GetFormComponent(InventoryObject* object, uint32_t tag);
FormProperty* BGSInventoryItem_GetScratchItem();
ArmorQuery* PowerArmor_GetArmorKeyword();
InventorySource* TESObjectREFR_HasContainer(InventoryOwner* owner);
bool HasNullMods_f(FormProperty* property, InventoryOwner* owner, InventoryEntry* entry,
                  AttachParentData* parents);
void TESContainer_ForEachContainerObject_2(InventorySource* source, const void* visitor);
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// src: modding community for the form type and record tag.
static const uint8_t armorFormType = 0x1D;
static const uint32_t attachParentArrayTag = 0x41505041;

// src: reasoned name for a search through armor entries.
bool ReferenceHasArmor_f(InventoryOwner* owner, bool expected, FormProperty* property)
{
    bool found = false;
    auto visit = [&found, &property, &owner, &expected](InventoryEntry& entry) {
        found = entry.object->formType == armorFormType;
        if (found) {
            AttachParentData* parents = TESForm_GetFormComponent(entry.object, attachParentArrayTag);
            if (parents && parents->count)
                found = HasNullMods_f(property, owner, &entry, parents);
            else
                found = false;
        } else {
            found = false;
        }

        if (found) {
            InventoryObject* object = entry.object;
            const bool actual = object->armorComponent.Matches(PowerArmor_GetArmorKeyword(), false);
            const bool matches = expected == actual;
            found = matches;
            if (matches)
                return true;
        }
        return false;
    };

    InventoryList* inventory = owner->inventory;
    if (inventory) {
        struct LockState {
            BSSpinLock* lock;
        };
        LockState guard = {&inventory->lock};
        BSReadWriteLock_LockForRead(guard.lock);
        InventoryRange range;
        uint32_t count = inventory->entries.size;
        range.last.entry = nullptr;
        range.first = range.last;
        if (count) {
            range.first.entry = static_cast<InventoryEntry*>(inventory->allocator.data);
            range.last.entry = range.first.entry + count;
        }
        for (InventoryEntry& entry : range) {
            if (visit(entry))
                break;
        }
        if (guard.lock)
            BSReadWriteLock_UnlockRead(guard.lock);
    } else {
        InventorySource* source = TESObjectREFR_HasContainer(owner);
        if (source) {
            struct FallbackVisitor {
                FormProperty* property;
                decltype(visit)* visitEntry;
            };
            FallbackVisitor fallback = {BGSInventoryItem_GetScratchItem(), &visit};
            TESContainer_ForEachContainerObject_2(source, &fallback);
        }
    }
    return found;
}
}   // namespace f4m_1412c22d0

// @f4 0x1412c2480
// <lambda_94c0b2517e7c29412a6eff753b05dac9>::operator()   uiutils.cpp:271
namespace f4m_1412c2490 {
struct VObj { void* vt; };
struct Form { char pad[0x1a]; unsigned char formType; char pad2[0x210 - 0x1b]; VObj* comp; };
struct Comp { void* vt; };
struct CompVT { void* v0; char (*Get)(Form**, void*, int); };
struct Data { char pad[0x10]; int count; };
Data* TESForm_GetFormComponent(Form*, unsigned int);
void* PowerArmor_GetArmorKeyword();
bool HasNullMods_f(void*, void*, Form**, Data*);
struct Caps {
    bool* result; void** a; void** b; char* want;
    bool lambda_94c0b251_op_call(Form** form);
};
bool Caps::lambda_94c0b251_op_call(Form** form) {
    *result = (*form)->formType == 0x1d;
    Data* d;
    if (*result && (d = TESForm_GetFormComponent(*form, 0x41505041)) != 0 && d->count) {
        *result = HasNullMods_f(*a, *b, form, d);
    } else {
        *result = false;
    }
    if (*result) {
        Form* f = *form;
        void** vt = (void**)f->comp;
        char v = ((char (*)(void*, void*, int))vt[1])(&f->comp, PowerArmor_GetArmorKeyword(), 0);
        *result = *want == v;
    }
    return !*result;
}
}   // namespace f4m_1412c2490

// @f4 0x1412c26a0
// <lambda_bf8b45bde8bb9bc58baa8f6e0f0d2f9c>::operator()   uiutils.cpp:431
namespace f4m_1412c26b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;

struct Object
{
    uint8_t pad0[0x10];
    unsigned int m10;
    uint8_t pad14[0x6];
    unsigned char m1a;
    uint8_t pad1b[0x3d];
    unsigned char m58;
    uint8_t pad59[0x7];
    Object2* m60;
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
    uint8_t pad1b[0x95];
    unsigned char mb0;
    uint8_t padb1[0xf];
    unsigned short mc0;
};

struct Object3
{
    Object4* m0;
    Object5* m8;
    Object7* m10;
    Object11* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    void* m0;
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    void* m0;
    Object9* m8;
};

struct Object9
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object10
{
    uint8_t pad0[0xb18];
    void* mb18;
};

struct Object11
{
    unsigned char m0;
};

extern void* pPlayer;
extern void* nsUIUtils_pModdedObject;
extern void* nsUIUtils_pModdedInstanceData;
Object10* BSTSingletonImplicit_QInstance();
void* BGSInventoryItem_GetInstanceData(void*, int);
unsigned char Attachment_Mod_CanBeUsedOnForm(void*, void*, void*);
unsigned char BGSTypedKeywordValueArray_HasKeyword(void*, void*);
void* BGSKeyword_GetTypedKeywordByIndex(int, int);
void* ConditionCheckParams_ctor(void*, void*, void*, int);
unsigned char TESCondition_IsTrueForAllButFunction(Object6*, void*, int);

unsigned int lambda_bf8b45bd_op_call(Object3* apArg1, Object* apArg2)
{
    unsigned char tmp[112];
    if (apArg2 != 0 && apArg2->m1a == 0x8f)
    {
        if ((((uint8_t)(apArg2->m10 >> 5) & 1)) == 0)
        {
            void* value15 = apArg2->m60;
            if ((value15 != 0 && apArg2->m60->m1a == 0x90) && apArg1->m0->m0 != 0)
            {
                Object2* value = apArg2->m60;
                void* result = BGSKeyword_GetTypedKeywordByIndex(0 + 2, apArg2->m60->mc0);
                if ((void*)result == (void*)apArg1->m8->m0)
                {
                    Object6* sub = (Object6*)&apArg2->m58;
                    unsigned char value8 = 1;
                    if (sub->m0 != 0)
                    {
                        nsUIUtils_pModdedObject = apArg1->m10->m0->m0;
                        void* result2 = BGSInventoryItem_GetInstanceData(apArg1->m10->m0, 0);
                        nsUIUtils_pModdedInstanceData = result2;
                        ConditionCheckParams_ctor(tmp, pPlayer, pPlayer, 0);
                        value8 = TESCondition_IsTrueForAllButFunction(sub, tmp, 0x11c0);
                        nsUIUtils_pModdedObject = 0;
                        nsUIUtils_pModdedInstanceData = 0;
                    }
                    void* hoist0 = apArg1->m10->m0->m8->m18;
                    unsigned char result5 = Attachment_Mod_CanBeUsedOnForm(value, apArg1->m10->m0->m0, hoist0);
                    Object10* result6 = (Object10*)BSTSingletonImplicit_QInstance();
                    unsigned char result7 = BGSTypedKeywordValueArray_HasKeyword(&value->mb0, result6->mb18);
                    if ((value8 != 0 && result5 != 0) && result7 == 0)
                    {
                        apArg1->m18->m0 = 1;
                    }
                }
            }
        }
    }
    return (apArg1->m18->m0 == 0);
}
}   // namespace f4m_1412c26b0

// @f4 0x1412c2840
// <lambda_e897b7032234fdf5e4fb1febde4e09fb>::operator()   uiutils.cpp:407
namespace f4m_1412c2850 {
inline bool QFormFlag7(const TESForm* apForm) { return ((apForm->iFormFlags >> 7) & 1) != 0; }

class ExtraDataList;
class TESObjectMISC;

class BGSKeyword
{
public:
    enum KeywordType { kAttachPoint = 2 };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};

namespace BGSMod {
namespace Attachment {
class Mod
{
public:
    bool CanBeUsedOnForm(TESForm* apForm, const ExtraDataList& arExtraData) const;
    TESObjectMISC* GetLooseMod() const;

    char pad000[0xc0];
    unsigned short attachPointIndex;
};
}
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

class TESDataHandler
{
public:
    template <class Visitor>
    __forceinline void ForEachMod(const Visitor& arVisitor)
    {
        objectMods.ForEach(arVisitor);
    }

    char pad000[0xde8];
    BSTArray<BGSMod::Attachment::Mod*> objectMods;
};

extern "C" TESDataHandler* DAT_1458cf080;

template <class T>
class BSTSmartPointer
{
public:
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }
    T* pObject;
};

struct InventoryStack
{
    char pad000[0x18];
    BSTSmartPointer<ExtraDataList> extraData;
};

struct InventoryItem
{
    TESForm* form;
    InventoryStack* stack;
};

struct LooseModVisitor
{
    InventoryItem*& item;
    bool& found;
    BGSKeyword*& point;
    TESForm* looseMod;

    __forceinline bool operator()(BGSMod::Attachment::Mod* apMod) const
    {
        const bool canUse = apMod->CanBeUsedOnForm(item->form, *item->stack->extraData);
        found = apMod->GetLooseMod() == reinterpret_cast<TESObjectMISC*>(looseMod) &&
            BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kAttachPoint, apMod->attachPointIndex) == point;
        return !(canUse && found);
    }
};

class lambda_e897b7032234fdf5e4fb1febde4e09fb
{
public:
    int operator()(const InventoryItem& arItem) const;

    InventoryItem** targetItem;
    bool* foundLooseMod;
    BGSKeyword** attachPoint;
};

// src: PC_PDB_2019 0x1412c2850
int lambda_e897b7032234fdf5e4fb1febde4e09fb::operator()(const InventoryItem& arItem) const
{
    const unsigned char kMiscForm = 0x23;
    const unsigned int kLooseModFlag = 1u << 7;
    TESForm* looseMod = arItem.form;
    if (!looseMod || looseMod->cFormType != kMiscForm || !QFormFlag7(looseMod))
        return 0;

    const LooseModVisitor visitor = { *targetItem, *foundLooseMod, *attachPoint, looseMod };
    DAT_1458cf080->ForEachMod(visitor);
    return !*foundLooseMod;
}
}   // namespace f4m_1412c2850

// @f4 0x1412c29c0
// <lambda_e4d29559528f37139c4e6154c9edc57a>::operator()   uiutils.cpp:411
namespace f4m_1412c29d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0; // +0x0
    Object8* m8; // +0x8
    Object5* m10; // +0x10
    Object7* m18; // +0x18
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0xc0];
    unsigned short mc0; // +0xc0
};

struct Object7
{
    void* m0; // +0x0
};

struct Object8
{
    unsigned char m0; // +0x0
};

unsigned char Attachment_Mod_CanBeUsedOnForm(void*, void*, void*);
void* Attachment_Mod_GetLooseMod(void*);
void* BGSKeyword_GetTypedKeywordByIndex(int, int);

int lambda_e4d29559_op_call(Object* apArg1, Object6* apArg2)
{
    int ret_p2;
    void* value5;
    unsigned char result;
    void* result2;
    void* result3;
    void* value8;
    void* hoist0 = apArg1->m0->m0->m8->m18;
    void* hoist1 = apArg1->m0->m0->m0;
    result = Attachment_Mod_CanBeUsedOnForm(apArg2, hoist1, hoist0);
    result2 = Attachment_Mod_GetLooseMod(apArg2);
    int value6;
    if ((void*)result2 == (void*)apArg1->m10->m0)
    {
        result3 = BGSKeyword_GetTypedKeywordByIndex(2, apArg2->mc0);
        if ((void*)result3 != (void*)apArg1->m18->m0)
        {
            value5 = apArg1->m18;
            goto L_63;
        }
        value6 = 1;
    }
    else
    {
        value5 = apArg1->m10;
        L_63: ;
        value6 = 0;
    }
    value8 = apArg1->m8;
    apArg1->m8->m0 = value6;
    if (result != 0 && apArg1->m8->m0 != 0)
    {
        { ret_p2 = 0; goto exit_p2; }
    }
    ret_p2 = 1;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1412c29d0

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

// @f4 0x1412c2b20
// <lambda_6a784c46ae36ce1b43152955b60107d4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412c2b30 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_6a784c46_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1412c2b30

// @f4 0x1412c2ba0
// <lambda_5574676ccc2ec91d0596bd87201a8799>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412c2bb0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5574676c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412c2bb0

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

// @f4 0x1412c2ca0
// <lambda_10caed8b27028add1979e50ae76160fa>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412c2cb0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_10caed8b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412c2cb0

// @f4 0x1412c2d20
// <lambda_d7c043bcee9a8052d8db374716afab68>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412c2d30 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d7c043bc_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412c2d30

// @f4 0x1412c2db0
// <lambda_7404a474da6c8a4ed688a710d9e59df2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412c2dc0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_7404a474_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412c2dc0

// @f4 0x1412c2dd0
// <lambda_7404a474da6c8a4ed688a710d9e59df2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412c2de0 {
struct FUN_1412c2de0_Target;
struct FUN_1412c2de0_Manager;

void BSResource_EntryDB_Force(FUN_1412c2de0_Manager* manager, FUN_1412c2de0_Target* target);

extern FUN_1412c2de0_Manager* DAT_1438ccfd8;

// Forwards the target to the global manager and reports success.
bool lambda_7404a474(FUN_1412c2de0_Target* target)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, target);
    return true;
}
}   // namespace f4m_1412c2de0

// @f4 0x1412c2e20
// <lambda_0726dc077920addbf32a7bcfdf92b5ad>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412c2e30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412c2e30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412c2e30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412c2e30* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1412c2e30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_0726dc07_op_call(void* context, Entry1412c2e30** item)
{
    EntryManager1412c2e30* manager = DAT_1438ccfd0;
    Entry1412c2e30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412c2e30

// @f4 0x1412c2e70
// <lambda_0726dc077920addbf32a7bcfdf92b5ad>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412c2e80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0726dc07(ManagedObject* const& object)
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
}   // namespace f4m_1412c2e80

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

// @f4 0x1412c2f20
// <lambda_c387a6128bf39464206f47d85752c32d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412c2f30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c387a612(ManagedObject* const& object)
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
}   // namespace f4m_1412c2f30

// @f4 0x1412c2f80
// <lambda_1dac9fbb74e48b4c1cf8fc55879e35c1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412c2f90 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_1dac9fbb_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1412c2f90

// @f4 0x1412c2fa0
// <lambda_1dac9fbb74e48b4c1cf8fc55879e35c1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412c2fb0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458d0800;

void BSResource_EntryDB_Force_2(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_1dac9fbb(void* item)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_1412c2fb0

// @f4 0x1412c2fd0
// <lambda_ecb1a0ce21e7239eece239493e622dff>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412c2fe0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_ecb1a0ce_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1412c2fe0

// @f4 0x1412c2ff0
// <lambda_ecb1a0ce21e7239eece239493e622dff>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412c3000 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void BSResource_EntryDB_Force_3(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_ecb1a0ce(void* item)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_1412c3000

// @f4 0x1412c31c0
// BSTArray<NiPointer<TESObjectREFR>,BSScrapArrayAllocator>::Add<TESObjectREFR *>   bstarray.inl:629
namespace f4m_1412c31d0 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject_1412c31d0 {
    void* dispatch;
    uint64_t unk08[4];
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer_1412c31d0 {
    ReferencedObject_1412c31d0* object;

    explicit ObjectPointer_1412c31d0(ReferencedObject_1412c31d0* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
class BSScrapArrayAllocator {
public:
    void* heap;
    ObjectPointer_1412c31d0* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer_1412c31d0 on the scrap allocator.
struct ObjectPointer_1412c31d0Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add(ObjectPointer_1412c31d0Array* array, ReferencedObject_1412c31d0* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer_1412c31d0));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer_1412c31d0(object);
    return index;
}
}   // namespace f4m_1412c31d0

// @f4 0x1412c3500
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_e897b7032234fdf5e4fb1febde4e09fb> >   bstarray.h:712
namespace f4m_1412c3510 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t lambda_e897b703_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_2(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_e897b703_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1412c3510

// @f4 0x1412c3570
// BGSInventoryList::ForEach<<lambda_e897b7032234fdf5e4fb1febde4e09fb> >   bgsinventorylist.h:151
namespace f4m_1412c3580 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1412c3580 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1412c3580* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1412c3580* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1412c3580 {
    explicit ReadLockGuard1412c3580(ReadWriteLock1412c3580* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1412c3580() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1412c3580* lock;
};

struct Collection1412c3580 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1412c3580 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_2(void* items, void* argument) throw();

// Run BSTArray_ForEach_2 on the items under the read lock.
void Collection1412c3580::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard1412c3580 guard(&lock);
    BSTArray_ForEach_2(items, argument);
}
}   // namespace f4m_1412c3580

// @f4 0x1412c35c0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<UpdateHPGainFunctor>   bstarray.h:676
namespace f4m_1412c35d0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int UpdateHPGainFunctor_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_3(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = UpdateHPGainFunctor_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1412c35d0

// @f4 0x1412c3630
// ActiveEffectList::ForEach<UpdateHPGainFunctor>   magictarget.h:62
namespace f4m_1412c3640 {
class TESObjectREFR;

void BSTArray_ForEach_3(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach()
{
    unk18++;
    BSTArray_ForEach_3(this);
    unk18--;
}
}   // namespace f4m_1412c3640

// @f4 0x1412c3650
// MagicTarget::ForEachActiveEffect<UpdateHPGainFunctor>   magictarget.h:258
namespace f4m_1412c3660 {
void BSTArray_ForEach_3(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MagicTarget_ForEachActiveEffect(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[7](arg0);
    if (result2 != 0) {
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) += 1;
        BSTArray_ForEach_3(result2, arg1);
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) -= 1;
    }
}
}   // namespace f4m_1412c3660

// @f4 0x1412c3690
// TESContainer::ForEachContainerObject<<lambda_30b8e0114ab902edc10254d7802258c5> >   tescontainer.h:183
namespace f4m_1412c36a0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_e897b703_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_e897b703_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_3(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1412c36a0

// @f4 0x1412c3720
// TESContainer::ForEachContainerObject<<lambda_486639bd8af526bf10b0f241c949831a> >   tescontainer.h:183
namespace f4m_1412c3840 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_94c0b251_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_94c0b251_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_2(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1412c3840

// @f4 0x1412c37b0
// TESContainer::ForEachContainerObject<<lambda_b99633afcceaf9ba6c15e427ad4cd14e> >   tescontainer.h:183
namespace f4m_1412c3730 {
namespace BSContainer { enum ForEachResult {kStop,kContinue}; }
class TESObjectREFR;
template<unsigned int Bits,unsigned int Flags>class BSUntypedPointerHandle {public:unsigned int value;};
template<class T,class Handle>class BSPointerHandle:public Handle {
public:BSPointerHandle(){}BSPointerHandle(const BSPointerHandle& other){value=other.value;}
 BSPointerHandle& operator=(const BSPointerHandle& other){value=other.value;return *this;}
};
class ExtraDataList {
public:
 void GetUniqueID(unsigned short&,unsigned int&)const;
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > GetOriginalReference()const;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* operator->()const{return pPtr;} T* get()const{return pPtr;}};
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {
public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;
};
class TESBoundObject:public TESForm {};
class BGSNote:public TESBoundObject {};
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 };
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};

template<unsigned int Kind>class BGSTypedKeywordValue;
template<unsigned int Kind>class BGSTypedKeywordValueArray {
public:BGSTypedKeywordValue<Kind>* pArray;unsigned int uiSize;
};
class BGSAttachParentArray:public BaseFormComponent,public BGSTypedKeywordValueArray<2> {};
// TESForm::GetFormComponent; current map has no complete decorated binding.
BaseFormComponent* TESForm_GetFormComponent(TESForm*,unsigned int);
// The anonymous-namespace HasNullMods helper.
bool HasNullMods_f(TESObjectREFR*,TESObjectREFR*,const BGSInventoryItem&,BGSAttachParentArray*);
extern TESObjectREFR* pPlayer;
struct NullModVisitor {
 bool& found;TESObjectREFR*& workbench;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  found=item.pObject->cFormType==0x2b;
  if(found) {
   BGSAttachParentArray* parents=static_cast<BGSAttachParentArray*>(TESForm_GetFormComponent(item.pObject,0x41505041));
   if(parents&&parents->uiSize!=0)found=HasNullMods_f(workbench,pPlayer,item,parents);
   else found=false;
  }
  return found?BSContainer::kStop:BSContainer::kContinue;
 }
};
struct ContainerNullModVisitor {
 BGSInventoryItem& item;NullModVisitor& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x1412c3730
// src: reasoned names for the null-modification visitor and captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerNullModVisitor>(const ContainerNullModVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace f4m_1412c3730

// @f4 0x1412c38c0
// TESDataHandler::ForEachFormOfType<<lambda_bf8b45bde8bb9bc58baa8f6e0f0d2f9c> >   tesdatahandler.h:384
namespace f4m_1412c38d0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_bf8b45bd_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_bf8b45bd_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1412c38d0

// @f4 0x1412c3930
// TESDataHandler::ForEachFormOfType<<lambda_e4d29559528f37139c4e6154c9edc57a> >   tesdatahandler.h:413
namespace f4m_1412c3940 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_e4d29559_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_2(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_e4d29559_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1412c3940

// @f4 0x1412c3ac0
// TESObjectREFR::ForEachInventoryItem<<lambda_e897b7032234fdf5e4fb1febde4e09fb> >   tesobjectrefr.h:1031
namespace f4m_1412c3ad0 {
struct Component;
struct ComponentVisitor;
struct VisitContext;

struct ComponentArray
{
    Component* entries;
    void* allocator;
    uint32_t count;
    uint32_t capacity;
};

struct ComponentLock
{
    uint32_t writerThread;
    uint32_t lockState;
};

struct AttachedComponents
{
    std::aligned_storage<0x58, 8>::type ownerState;
    ComponentArray components;
    void* registry;
    ComponentLock lock;
};

struct ComponentOwner
{
    std::aligned_storage<0xf8, 8>::type ownerState;
    AttachedComponents* attached;
};

struct DeferredVisitor
{
    VisitContext* context;
    ComponentVisitor* visitor;
};

void BSReadWriteLock_LockForRead(ComponentLock* lock);
void BSReadWriteLock_UnlockRead(ComponentLock* lock);
void BSTArray_ForEach_2(ComponentArray* components, ComponentVisitor* visitor);
Component* TESObjectREFR_HasContainer(ComponentOwner* owner);
VisitContext* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_3(Component* component, DeferredVisitor* visitor);

struct ComponentReadAccess
{
    ComponentLock* lock;

    void Enter(ComponentLock* sharedLock)
    {
        lock = sharedLock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
        {
            return BSReadWriteLock_UnlockRead(lock);
        }
    }
};

void TESObjectREFR_ForEachInventoryItem(ComponentOwner* owner, ComponentVisitor* visitor, bool attachedOnly)
{
    AttachedComponents* attached = owner->attached;
    if (attached)
    {
        ComponentReadAccess access;
        access.Enter(&attached->lock);
        BSTArray_ForEach_2(&attached->components, visitor);
        return access.Leave();
    }

    if (!attachedOnly)
    {
        Component* component = TESObjectREFR_HasContainer(owner);
        if (component)
        {
            DeferredVisitor deferred = { BGSInventoryItem_GetScratchItem(), visitor };
            TESContainer_ForEachContainerObject_3(component, &deferred);
        }
    }
}
}   // namespace f4m_1412c3ad0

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

// @f4 0x1412c3bc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:342
namespace f4m_1412c3bd0 {
struct HashNode {
    uint64_t key;
    uint8_t  value;
    uint8_t  pad[7];
    HashNode* next;
};

struct HashTable {
    uint32_t reserved0;
    uint32_t bucketCount;
    uint64_t reserved8;
    HashNode* endSentinel;
};

bool BSTScatterTableKernel_GetAt(HashTable* table, HashNode* buckets, uint32_t key, const uint64_t* searchKey, uint8_t* out)
{
    HashNode* found = 0;
    if (buckets) {
        uint32_t index = key & (table->bucketCount - 1);
        HashNode* node = buckets + index;
        if (node && node->next) {
            uint64_t wanted = *searchKey;
            do {
                if (node->key == wanted) { found = node; break; }
                node = node->next;
            } while (node && node != table->endSentinel);
        }
    }
    bool ok = found != 0;
    if (ok) *out = found->value;
    return ok;
}
}   // namespace f4m_1412c3bd0

// @f4 0x1412c3c50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:962
namespace f4m_1412c3c60 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedStringCS_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedStringCS_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1412c3c60

// @f4 0x1412c3d10
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:438
namespace f4m_1412c3d20 {
struct KeyObj_1412c3d20 { void* pData; };
extern "C" void BSFixedStringCS_ctor_2(KeyObj_1412c3d20* dst, const KeyObj_1412c3d20* src);

struct ScatterEntry_1412c3d20;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1412c3d20* dst, ScatterEntry_1412c3d20* next, const KeyObj_1412c3d20* key, const uint8_t* value);

struct ScatterEntry_1412c3d20 {
    KeyObj_1412c3d20 key;
    uint8_t value;
    ScatterEntry_1412c3d20* next;
    __forceinline ScatterEntry_1412c3d20(ScatterEntry_1412c3d20* nextEntry, const KeyObj_1412c3d20& newKey, const uint8_t& newValue) {
        BSFixedStringCS_ctor_2(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1412c3d20;
extern ScatterEntry_1412c3d20* BSTScatterTableKernel_GetNewEntry(ScatterTable_1412c3d20* table, ScatterEntry_1412c3d20* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1412c3d20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412c3d20* sentinel;
    bool SetAt(ScatterEntry_1412c3d20* entries, uint32_t hash, const KeyObj_1412c3d20* key, const uint8_t* value);
};

// src: PC_PDB_2019 0x1412c3d20
bool ScatterTable_1412c3d20::SetAt(ScatterEntry_1412c3d20* entries, uint32_t hash, const KeyObj_1412c3d20* key, const uint8_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1412c3d20* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1412c3d20(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1412c3d20* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1412c3d20* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1412c3d20* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1412c3d20), entry, sizeof(ScatterEntry_1412c3d20));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412c3d20

// @f4 0x1412c3e80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:1058
namespace f4m_1412c3e90 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1412c3e90

// @f4 0x1412c3f10
// BSTArray<NiPointer<Actor>,BSTArrayHeapAllocator>::BSTArray<NiPointer<Actor>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1412c3f20 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412c3f20

// @f4 0x1412c3fd0
// BSTScatterTableDefaultKVStorage<BSFixedStringCS,char>::BSTScatterTableDefaultKVStorage<BSFixedStringCS,char>   bstscattertable.h:1611
namespace f4m_1412c3fe0 {
void BSFixedStringCS_ctor_2(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableDefaultKVStorage_ctor(char* p0, void* p1, char* p2)
{
    BSFixedStringCS_ctor_2(p0);
    uint8_t v2 = *reinterpret_cast<uint8_t*>(p2);
    *reinterpret_cast<uint8_t*>((p0 + 0x8)) = v2;
    return p0;
}
}   // namespace f4m_1412c3fe0

// @f4 0x1412c4000
// BSTScatterTableEntry<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_1412c4010 {
struct Arg3;
struct Object;

struct Arg3
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
};

void BSFixedStringCS_ctor_2(Object*, unsigned __int64);

Object* BSTScatterTableEntry_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, Arg3* apArg3)
{
	BSFixedStringCS_ctor_2(apThis, auiArg2);
	apThis->u8 = (unsigned char)apArg3->u0;
	apThis->u10 = auiArg1;
	return apThis;
}
}   // namespace f4m_1412c4010

// @f4 0x1412c4070
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::basic_string<char,std::char_traits<char>,std::allocator<char> >   xstring:770
namespace f4m_1412c4080 {
struct Object
{
	volatile unsigned char u0;
	char pad01[0xf];
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
};
void std_basic_string_assign_2(Object* apThis);

Object* std_basic_string_ctor(Object* apThis)
{
	apThis->u18 = 0xf;
	apThis->u10 = 0;
	apThis->u0 = 0;
	std_basic_string_assign_2(apThis);
	return apThis;
}
}   // namespace f4m_1412c4080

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

// @f4 0x1412c4150
// BSTArray<NiPointer<Actor>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<Actor>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1412c4160 {
// A reference-counted base whose low 10 count bits are the strong references.  src: modding community (BSHandleRefObject)
struct BSHandleRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// The data in front of the counted base of the pointed-to objects.
struct HandleOwnerHead
{
    virtual ~HandleOwnerHead();

    void* owner;
    void* data;
    void* extra;
};

// An object that is counted through a BSHandleRefObject base placed after its first 0x20 bytes.
struct HandleCountedObject : HandleOwnerHead, BSHandleRefObject
{
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray of strong pointers to handle-counted objects.
struct HandleCountedObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_dtor();
};

// Destroys the array: releases every element, frees the block and runs the base destructors.
void HandleCountedObjectArray::BSTArray_dtor()
{
    HandleCountedObject** items = (HandleCountedObject**)data;
    if (items)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
        {
            if (items[i])
                items[i]->DecRefHandle();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1412c4160

// @f4 0x1412c4210
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:1024
namespace f4m_1412c4220 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor(TableEntry* entry, void** value);
void BSFixedStringCS_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                entry->next = NULL;
                BSFixedStringCS_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1412c4220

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

// @f4 0x1412c4860
// BSTScatterTableEntry<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1412c4870 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedStringCS_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1412c4870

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

// @f4 0x1412c49a0
// BSTArray<NiPointer<Actor>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1412c49b0 {
// A reference-counted engine object stored by pointer.  Only the reference
// count is touched here; it sits at 0x28 in the engine's layout.
struct RefObject {
    void* vtable;              // 0x00
    uint8_t unk08[0x20];       // 0x08
    long refCount;             // 0x28
};

// An engine array of RefObject pointers: the heap allocator first, then the
// element count.  src: reasoned from the shared BSTArray base types.
class RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Appends a reference and takes its own reference on it, returning the new
// element's index (or -1).  src: reasoned name
uint32_t BSTArray_Add_2(RefArray* array, RefObject* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefObject*));
    if (index != static_cast<uint32_t>(-1)) {
        RefObject** slot = reinterpret_cast<RefObject**>(array->data) + index;
        if (slot) {
            *slot = item;
            RefObject* object = item;
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
            *slot = object;
        }
    }
    return index;
}
}   // namespace f4m_1412c49b0

// @f4 0x1412c4a10
// BSTArray<NiPointer<Actor>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1412c4a20 {
struct NiPointerActor;  // NiPointer<Actor>

// BSTArray<NiPointer<Actor>, BSTArrayHeapAllocator>
struct NiPointerActorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerActorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<Actor>) */);
}
}   // namespace f4m_1412c4a20

// @f4 0x1412c4a50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1412c4a60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412c4a60

// @f4 0x1412c4d40
// BSTArray<NiPointer<Actor>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1412c4d50 {
typedef volatile long AtomicLong;

// A node held by the array: its reference-count sub-object sits at +0x20.
struct RefCountedNode {
    virtual void unkVirtual();
    virtual void Release();
    uint32_t lockCount;  // 0x08
};

struct ArrayNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountedNode ref;  // 0x20
};

// The heap allocator is the leading sub-object, so Deallocate() acts on the
// array itself and the element count follows it.
struct ArrayLike : BSTArrayHeapAllocator {
    uint32_t size;  // 0x10
};

void BSTArray_Clear(ArrayLike* self, bool deallocateBuffer) {
    ArrayNode** elements = static_cast<ArrayNode**>(self->data);
    if (elements == nullptr) return;

    uint32_t count = self->size;
    if (count != 0) {
        for (size_t i = count; i != 0; --i) {
            ArrayNode* node = *elements;
            if (node != nullptr) {
                RefCountedNode* ref = &node->ref;
                if ((_InterlockedDecrement((AtomicLong*)&ref->lockCount) & 0x3ff) == 0) {
                    ref->Release();
                }
            }
            ++elements;
        }
    }

    if (deallocateBuffer) self->Deallocate();
    self->size = 0;
}
}   // namespace f4m_1412c4d50

// @f4 0x1412c4dd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:209
namespace f4m_1412c4de0 {
struct TargetObject
{
    uint8_t unknown000[8];
    uint8_t unknown008;
    uint8_t unknown009[7];
    void* unknown010;
};

void BSFixedStringCS_ctor_2(TargetObject* object, void* data);

void BSTScatterTableKernel_ConstructEntry(TargetObject* object, void* value, void* data, uint8_t* source)
{
    if (object == NULL)
        return;
    BSFixedStringCS_ctor_2(object, data);
    uint8_t byte = *source;
    object->unknown010 = value;
    object->unknown008 = byte;
}
}   // namespace f4m_1412c4de0

// @f4 0x1412c4e10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1412c4e20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412c4e20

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

// @f4 0x1412c4e80
// BSTArray<NiPointer<Actor>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1412c4e90 {
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t refCount;
};

struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct RefPointerArray
{
    TESObjectREFR** data;
};

void BSTArray_DestructItems(RefPointerArray* array, uint32_t start, uint32_t count)
{
    TESObjectREFR** entry = array->data + start;
    for (uint32_t i = 0; i < count; ++i)
    {
        TESObjectREFR* ref = entry[i];
        if (ref)
        {
            BSHandleRefObject* obj = &ref->handleRefObject;
            if ((_InterlockedDecrement((long*)&obj->refCount) & 0x3FF) == 0)
                obj->DeleteThis();
        }
    }
}
}   // namespace f4m_1412c4e90

// @f4 0x1412c4f00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:301
namespace f4m_1412c4f10 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_2(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1412c4f10

// @f4 0x1412c4f60
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:1133
namespace f4m_1412c4f70 {
// BSTScatterTableBase_GetAtImpl: looks a 64-bit key up in a scatter table of one-byte values; when it is there, copies its value out.
// Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef unsigned char uint8_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint8_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl(const uint64_t& key, uint8_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl(const uint64_t& key, uint8_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1412c4f70

// @f4 0x1412c5010
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:236
namespace f4m_1412c5020 {
// BSTScatterTableEntry<BSFixedStringCS, char>: one slot of the hash table.
struct BSFixedStringCSCharEntry {
    void* key;
    uint8_t value;
    BSFixedStringCSCharEntry* next;
};

// BSTScatterTableKernel for keys BSFixedStringCS and values char: the counts of a hash table.
struct BSFixedStringCSCharEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSCharEntry* GetNewEntry(BSFixedStringCSCharEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCSCharEntry* BSFixedStringCSCharEntryKernel::GetNewEntry(BSFixedStringCSCharEntry* entries)
{
    BSFixedStringCSCharEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412c5020

// @f4 0x1412c50f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:148
namespace f4m_1412c5100 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1412c5100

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

// @f4 0x1412c51a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:916
namespace f4m_1412c51b0 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1412c51b0

// @f4 0x1412c52c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:370
namespace f4m_1412c52d0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1412c52d0

// @f4 0x1412c5410
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:1077
namespace f4m_1412c5420 {
struct HashMap_1412c5420
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1412c5420* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1412c5420* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1412c5420* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1412c5420

// @f4 0x1412c5640
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::find_first_of   xstring:1986
namespace f4m_1412c5650 {
struct StringSearchView
{
    union {
        char inlineText[16];
        const char* heapText;
    };
    size_t length;
    size_t capacity;

    const char* Data() const
    {
        return sizeof(inlineText) <= capacity ? std::addressof(*heapText) : inlineText;
    }
};

size_t std_basic_string_find_first_of(const StringSearchView* text, char character, size_t offset)
{
    size_t remaining;
    if (offset < text->length && 1 <= (remaining = text->length - offset)) {
        const char* match;
        for (const char* cursor = text->Data() + offset;
             (match = std::char_traits<char>::find(cursor, remaining, character)) != 0;
             remaining -= match - cursor + 1, cursor = match + 1) {
            if (*match == character)
                return match - text->Data();
        }
    }
    return std::string::npos;
}
}   // namespace f4m_1412c5650

// @f4 0x1412c56f0
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::substr   xstring:2111
namespace f4m_1412c5700 {
void std_basic_string_assign_2(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* std_basic_string_substr(void* p0, char* p1)
{
    *reinterpret_cast<char**>((p1 + 0x18)) = reinterpret_cast<char*>(0xF);
    *reinterpret_cast<char**>((p1 + 0x10)) = 0;
    *reinterpret_cast<uint8_t*>(p1) = 0x0;
    std_basic_string_assign_2(p1, p0);
    return p1;
}
}   // namespace f4m_1412c5700

// @f4 0x142ad1680
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ad1690 {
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
}   // namespace f4m_142ad1690

// @f4 0x142ad16b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ad16c0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ad16c0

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

// @f4 0x142ad1710
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ad1720 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ad1720

// @f4 0x142ad1720
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142ad1730 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ad1730

// @f4 0x142ad1730
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ad1740 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ad1740

// @f4 0x142ad1740
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142ad1750 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ad1750

// @f4 0x142ad1750
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ad1760 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ad1760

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

// @f4 0x142ad17a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad17b0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad17b0

// @f4 0x142ad17c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad17d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad17d0

// @f4 0x142ad17e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad17f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad17f0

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

// @f4 0x142ad1890
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad18a0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad18a0

// @f4 0x142ad18b0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad18c0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad18c0

// @f4 0x142ad18d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad18e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad18e0

// @f4 0x142ad18f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad1900 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad1900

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

// @f4 0x142ad19e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad19f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adc6c4;
extern float DAT_145adc6c8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adc6c4 = fBS2HkScaleSC_f;
	DAT_145adc6c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad19f0

// @f4 0x142ad1a10
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad1a20 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adc6b4;
extern float DAT_145adc6b8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adc6b4 = fHk2BSScaleSC;
	DAT_145adc6b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad1a20

// @f4 0x142bf69d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf69e0 {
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
void DestroyNiPtrArray_142bf69e0() {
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
}   // namespace f4m_142bf69e0

// @f4 0x142bf6a30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf6a40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf6a40

// @f4 0x142bf6a40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bf6a50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf6a50

// @f4 0x142bf6a50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf6a60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bf6a60

// @f4 0x142bf6a60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bf6a70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bf6a70

// @f4 0x142bf6a70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bf6a80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bf6a80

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
