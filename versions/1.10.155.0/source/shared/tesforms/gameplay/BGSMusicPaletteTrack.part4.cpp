#include "f4_common.h"
#include "TESForm.h"
#include <new>
#include "BSTArray.h"
#include <Windows.h>
#include <windows.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>
#include "MemoryManager.h"

// @f4 0x1404b68e0
// BGSMusicPaletteTrack::GetTrackTypeS   bgsmusicpalettetrack.cpp:101
namespace f4m_1404b68f0 {
extern int DAT_1459d9a60;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BGSMusicPaletteTrack_GetTrackTypeS()
{
    if (DAT_1459d9a60 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1459d9a60, "BGSMusicPaletteTrack", 0, 0);
    }
    return DAT_1459d9a60;
}
}   // namespace f4m_1404b68f0

// @f4 0x1404b6920
// BGSMusicPaletteTrack::BGSMusicPaletteTrack   bgsmusicpalettetrack.cpp:112
namespace f4m_1404b6930 {
struct TrackArray_1404b6930
{
    BSTArrayHeapAllocator storage;             
    BSTArrayBase count;                        
};

struct Object_1404b6930
{
    void* vtable;                              
    uint64_t unk08;                            
    uint64_t unk10;                            
    TrackArray_1404b6930 arrays[3];            
    uint32_t field60;                          
    uint32_t field64;                          
    uint32_t field68;                          
    uint32_t field6c;                          
    uint32_t field70;                          
    uint64_t field78;                          
    uint64_t field80;                          
};

extern void* DAT_142c90c58[];

extern "C" void BGSMusicTrack_ctor(Object_1404b6930* object);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* storage);
void BSTArrayBase_ctor(BSTArrayBase* count);

Object_1404b6930* BGSMusicPaletteTrack_ctor(Object_1404b6930* object)
{
    BGSMusicTrack_ctor(object);
    object->vtable = DAT_142c90c58;
    TrackArray_1404b6930* array = object->arrays;
    int index = 2;
    do {
        BSTArrayHeapAllocator_ctor(&array->storage);
        BSTArrayBase_ctor(&array->count);
        ++array;
    } while (--index >= 0);
    object->field6c = 0;
    object->field70 = 0;
    object->field78 = 0;
    object->field80 = 0;
    (&object->field60)[0] = (uint32_t)-1;
    object->field64 = (uint32_t)-1;
    Object_1404b6930* result = object;
    object->field68 = (uint32_t)-1;
    return result;
}
}   // namespace f4m_1404b6930

// @f4 0x1404b6c90
// BGSMusicPaletteTrack::DoUpdate   bgsmusicpalettetrack.cpp:119
namespace f4m_1404b6ca0 {
namespace BSAudioUtil {
unsigned int SecondsToMilliseconds(float seconds);
}

class BSIMusicTrack
{
protected:
    enum PlaybackState { Playing = 1, Paused, Finishing, Finished };

    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool immediate, float fadeOut);
    virtual void DoSetDucking(float ducking);
    virtual void DoClearDucking();
    virtual float GetDuration() const;
    virtual PlaybackState GetPlaybackState() const;

    PlaybackState m_playbackState;

public:
    void Update() { DoUpdate(); }
    void Play() { DoPlay(); }
    void Finish(bool immediate, float fadeOut) { DoFinish(immediate, fadeOut); }
    PlaybackState PlaybackStatus() const { return GetPlaybackState(); }
};

class TESForm;
class TESCondition;
class BGSMusicTrack : public BSIMusicTrack
{
public:
    virtual void InitItem(TESForm* form);

private:
    TESCondition* m_conditions;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

namespace BGSMusicUtil {
bool PickRandomTrack(unsigned int& index, const BSTArray<BSIMusicTrack*>& tracks, bool excludeCurrent,
                     unsigned int currentIndex);
}

class BGSMusicPaletteTrack : public BGSMusicTrack
{
private:
    void DoUpdate() override;

    BSTArray<BSIMusicTrack*> m_tracks[3];
    int m_trackIndices[3];
    float m_duration;
    float m_fadeOut;
    uint64_t m_startTime;
};

// src: PC_PDB_2019 0x1404b6ca0
void BGSMusicPaletteTrack::DoUpdate()
{
    const unsigned int duration = BSAudioUtil::SecondsToMilliseconds(m_duration);
    if (GetPlaybackState() != Finishing && GetPlaybackState() != Finished) {
        for (int group = 0; group < 3; ++group) {
            int& currentIndex = m_trackIndices[group];
            bool selectTrack;
            if (currentIndex >= 0) {
                m_tracks[group][currentIndex]->Update();
                selectTrack = m_tracks[group][currentIndex]->PlaybackStatus() == Finished;
            } else {
                selectTrack = true;
            }
            unsigned int nextIndex = -1;
            if (selectTrack && BGSMusicUtil::PickRandomTrack(nextIndex, m_tracks[group], m_tracks[group].size > 1,
                                                            currentIndex)) {
                currentIndex = nextIndex;
                m_tracks[group][currentIndex]->Play();
            }
        }
        if (GetPlaybackState() == Playing) {
            const uint64_t now = GetTickCount64();
            const unsigned int fadeOut = BSAudioUtil::SecondsToMilliseconds(m_fadeOut);
            if (now - m_startTime > duration - fadeOut)
                Finish(false, m_fadeOut);
        }
    } else if (GetPlaybackState() == Finishing && GetTickCount64() - m_startTime > duration) {
        m_playbackState = Finished;
    }
}
}   // namespace f4m_1404b6ca0

// @f4 0x1404b6e00
// BGSMusicPaletteTrack::DoPlay   bgsmusicpalettetrack.cpp:161
namespace f4m_1404b6e10 {
extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

struct TimedSequence;
struct SequenceItem;

struct SequenceItemMethods
{
    void* lifetimeMethods[2];
    void (*Start)(SequenceItem* item);
};

struct SequenceItem
{
    const SequenceItemMethods* methods;
};

struct SequenceTrack
{
    SequenceItem** items;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct TimedSequenceMethods
{
    void* sequenceMethods[8];
    uint32_t (*GetState)(TimedSequence* sequence);
};

struct TimedSequence
{
    const TimedSequenceMethods* methods;
    uint32_t state;
    uint32_t sequenceFlags;
    void* owner;
    SequenceTrack tracks[3];
    int32_t activeIndices[3];
    void* callback;
    uint64_t elapsed;
    uint64_t startedAt;
};

bool BGSMusicUtil_PickRandomTrack(int32_t* selected, SequenceTrack* track, bool multiple, int32_t previous);

void BGSMusicPaletteTrack_DoPlay(TimedSequence* sequence)
{
    const uint64_t now = GetTickCount64();
    if (sequence->methods->GetState(sequence) == 2)
    {
        sequence->elapsed += now - sequence->startedAt;
    }
    else
    {
        int32_t selected = -1;
        for (uint32_t index = 0; index < 3; ++index)
        {
            const bool multiple = sequence->tracks[index].count > 1;
            int32_t& activeIndex = sequence->activeIndices[index];
            activeIndex = BGSMusicUtil_PickRandomTrack(&selected, &sequence->tracks[index], multiple, activeIndex)
                ? selected : -1;
        }
        sequence->elapsed = now;
    }

    for (uint32_t index = 0; index < 3; ++index)
    {
        const int32_t activeIndex = sequence->activeIndices[index];
        if (activeIndex >= 0)
        {
            SequenceItem* item = sequence->tracks[index].items[static_cast<uint32_t>(activeIndex)];
            item->methods->Start(item);
        }
    }
    sequence->state = 1;
}
}   // namespace f4m_1404b6e10

// @f4 0x1404b6ef0
// BGSMusicPaletteTrack::DoPause   bgsmusicpalettetrack.cpp:187
namespace f4m_1404b6f00 {
// Pauses the palette track: each of its three item lists pauses its selected item (when one is selected), then the
// pause time (GetTickCount64) is kept and the status becomes paused (2).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// A BSTArray's layout over the shared headers: its heap block, then its element count.
template <class T>
class BSTArray
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: CommonLibF4 FormComponents.h (slots 00-0A and member)
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();                                   // 00
    virtual void DoUpdate() = 0;                                // 01
    virtual void DoPlay() = 0;                                  // 02
    virtual void DoPause() = 0;                                 // 03
    virtual void DoFinish(bool immediate, float fadeTime) = 0;  // 04
    virtual float GetDurationImpl() const = 0;                  // 05
    virtual uint32_t GetType() const = 0;                       // 06
    virtual bool TestCanPlay() const;                           // 07
    virtual int32_t GetMusicStatus() const;                     // 08
    virtual void DoSetDuckingAttenuation(uint16_t ducking);     // 09
    virtual void DoClearDucking();                              // 0A

    int32_t trackStatus;   // 08 (MUSIC_STATUS)
};

// src: RTTI (BGSMusicTrack; BSIMusicTrack first)
class BGSMusicTrack : public BSIMusicTrack
{
public:
    unsigned char unknown010[0x8];
};

// src: RTTI (BGSMusicPaletteTrack; BGSMusicTrack first); its fields are named by their offset
class BGSMusicPaletteTrack : public BGSMusicTrack
{
public:
    void DoPause();   // src: CommonLibF4 FormComponents.h (BSIMusicTrack slot 03; vtable from the f4decomp symbol map)

    BSTArray<BSIMusicTrack*> unknown018[3];   // 018
    int32_t unknown060[3];                    // 060
    unsigned char unknown06C[0x14];
    uint64_t unknown080;                      // 080
};

void BGSMusicPaletteTrack::DoPause()
{
    for (uint32_t i = 0; i < 3; ++i)
    {
        if (unknown060[i] >= 0)
            unknown018[i][unknown060[i]]->DoPause();
    }
    unknown080 = GetTickCount64();
    trackStatus = 2;
}
}   // namespace f4m_1404b6f00

// @f4 0x1404b6f70
// BGSMusicPaletteTrack::DoFinish   bgsmusicpalettetrack.cpp:200
namespace f4m_1404b6f80 {
// Finishes the palette track: each of its three item lists finishes its selected item (when one is selected) with the
// same arguments, then the status becomes finished (3).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// A BSTArray's layout over the shared headers: its heap block, then its element count.
template <class T>
class BSTArray
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: CommonLibF4 FormComponents.h (slots 00-0A and member)
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();                                   // 00
    virtual void DoUpdate() = 0;                                // 01
    virtual void DoPlay() = 0;                                  // 02
    virtual void DoPause() = 0;                                 // 03
    virtual void DoFinish(bool immediate, float fadeTime) = 0;  // 04
    virtual float GetDurationImpl() const = 0;                  // 05
    virtual uint32_t GetType() const = 0;                       // 06
    virtual bool TestCanPlay() const;                           // 07
    virtual int32_t GetMusicStatus() const;                     // 08
    virtual void DoSetDuckingAttenuation(uint16_t ducking);     // 09
    virtual void DoClearDucking();                              // 0A

    int32_t trackStatus;   // 08 (MUSIC_STATUS)
};

// src: RTTI (BGSMusicTrack; BSIMusicTrack first)
class BGSMusicTrack : public BSIMusicTrack
{
public:
    unsigned char unknown010[0x8];
};

// src: RTTI (BGSMusicPaletteTrack; BGSMusicTrack first); its fields are named by their offset
class BGSMusicPaletteTrack : public BGSMusicTrack
{
public:
    void DoFinish(bool immediate, float fadeTime);   // src: CommonLibF4 FormComponents.h (BSIMusicTrack slot 04; vtable from the f4decomp symbol map)

    BSTArray<BSIMusicTrack*> unknown018[3];   // 018
    int32_t unknown060[3];                    // 060
    unsigned char unknown06C[0x14];
    uint64_t unknown080;                      // 080
};

void BGSMusicPaletteTrack::DoFinish(bool immediate, float fadeTime)
{
    for (uint32_t i = 0; i < 3; ++i)
    {
        if (unknown060[i] >= 0)
            unknown018[i][unknown060[i]]->DoFinish(immediate, fadeTime);
    }
    trackStatus = 3;
}
}   // namespace f4m_1404b6f80

// @f4 0x1404b7140
// BSTArray<BSIMusicTrack *,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::InitTrackFunctor>   bstarray.h:676
namespace f4m_1404b7150 {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
    char pad08[0x20 - 0x8];
};

class FormSecondBase_1404b7150
{
public:
    virtual void Slot0();
    char pad08[0x10 - 0x8];
};

class FormWithSecondBase_1404b7150 : public TESForm, public FormSecondBase_1404b7150
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);

union FormRef_1404b7150
{
    uint64_t raw;
    uint32_t id;
    TESForm* first;
    FormSecondBase_1404b7150* form;
};

struct FormRefArray_1404b7150
{
    FormRef_1404b7150* data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    FormRef_1404b7150* begin() { return size == 0 ? 0 : data; }
    FormRef_1404b7150* end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach(FormRefArray_1404b7150* array, TESForm** ownerPtr)
{
    FormRef_1404b7150* it = array->begin();
    FormRef_1404b7150* last = array->end();
    for (; it != last; ++it)
    {
        TESForm* form = it->first;
        if (form)
        {
            TESForm* owner = *ownerPtr;
            uint32_t id = (uint32_t)(uint64_t)form;
            if (id && owner)
            {
                TESForm::AddCompileIndex(id, owner->GetFile(-1));
                form = TESForm_GetFormByNumericID(id);
            }
            it->form = static_cast<FormWithSecondBase_1404b7150*>(form);
        }
    }
    return 1;
}
}   // namespace f4m_1404b7150

// @f4 0x1404b71e0
// BGSMusicPaletteTrack::ForEachPlayingSubTrack<`anonymous namespace'::FinishFunctor>   bgsmusicpalettetrack.h:85
namespace f4m_1404b71f0 {
struct Element
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(uint8_t flag, float value) = 0;
};

struct Entry
{
    Element** elements;
    uint8_t unknown008[0x10];
};

struct Source
{
    uint8_t flag;
    uint8_t unknown001[3];
    float value;
};

struct Object
{
    uint8_t unknown000[0x18];
    Entry entries[3];
    uint32_t indices[3];
};

void BGSMusicPaletteTrack_ForEachPlayingSubTrack(Object* object, const Source* source)
{
    for (uint32_t i = 0; i < 3; ++i)
    {
        uint32_t index = object->indices[i];
        if ((int32_t)index >= 0)
        {
            uint8_t flag = source->flag;
            float value = source->value;
            Entry* entry = &object->entries[i];
            Element* element = entry->elements[index];
            element->unknown020(flag, value);
        }
    }
}
}   // namespace f4m_1404b71f0

// @f4 0x1404b7250
// BGSMusicPaletteTrack::ForEachPlayingSubTrack<`anonymous namespace'::PauseFunctor>   bgsmusicpalettetrack.h:85
namespace f4m_1404b7260 {
struct SelectableEntry {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Activate();
};

struct EntryGroup {
    SelectableEntry** entries;
    size_t count;
    size_t capacity;
};

struct EntrySelection {
    EntryGroup defaultGroup;
    EntryGroup groups[3];
    int32_t activeIndices[3];

    void BGSMusicPaletteTrack_ForEachPlayingSubTrack_2();
};

void EntrySelection::BGSMusicPaletteTrack_ForEachPlayingSubTrack_2()
{
    for (size_t group = 0; group < 3; ++group) {
        const int32_t index = activeIndices[group];
        if (index >= 0) {
            groups[group].entries[static_cast<uint32_t>(index)]->Activate();
        }
    }
}
}   // namespace f4m_1404b7260

// @f4 0x1404b72b0
// BGSMusicPaletteTrack::ForEachPlayingSubTrack<`anonymous namespace'::PlayFunctor>   bgsmusicpalettetrack.h:85
namespace f4m_1404b72c0 {
struct ComponentBase_1404b72c0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ComponentSlot_1404b72c0 {
    int32_t index;
};

struct ComponentEntry_1404b72c0 {
    ComponentBase_1404b72c0** items;
    uint64_t unk08;
    uint64_t unk10;
};

struct ComponentOwner_1404b72c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ComponentEntry_1404b72c0 entries[3];
    int32_t slots[3];
};

void BGSMusicPaletteTrack_ForEachPlayingSubTrack_3(ComponentOwner_1404b72c0* owner)
{
    ComponentEntry_1404b72c0* entry = owner->entries;
    int32_t* slot = owner->slots;
    uint64_t remaining = 3;
    do {
        int32_t index = *slot;
        if (index >= 0) {
            uint32_t unsignedIndex = (uint32_t)index;
            ComponentBase_1404b72c0* component = entry->items[unsignedIndex];
            component->unk10();
        }
        ++slot;
        ++entry;
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_1404b72c0

// @f4 0x1404b7310
// BGSMusicPaletteTrack::ForEachSubTrack<`anonymous namespace'::InitTrackFunctor>   bgsmusicpalettetrack.h:95
namespace f4m_1404b7320 {
struct PluginFile;
struct TrackLoadContext
{
    void* fileGroup;
};

struct MusicTrack
{
    const void* vtable;
    uint32_t status;
    uint32_t flags;
    float duration;
    float fadeTime;
};

struct FormHeader
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
};

struct MusicTrackForm
{
    FormHeader form;
    MusicTrack track;
};

struct TrackArrayStorage
{
    MusicTrack** entries;
    uint32_t capacity;
};

struct TrackArray
{
    TrackArrayStorage storage;
    uint32_t count;

    MusicTrack** Begin() const
    {
        return !count ? 0 : storage.entries;
    }

    MusicTrack** End() const
    {
        return !count ? 0 : storage.entries + count;
    }
};

struct TrackCollection
{
    MusicTrack track;
    TrackArray layers[3];
};

PluginFile* TESForm_GetFile(void* fileGroup, int32_t fileIndex);
void TESForm_AddCompileIndex(uint32_t* formId, PluginFile* file);
MusicTrackForm* TESForm_GetFormByNumericID(uint32_t formId);

inline MusicTrackForm* ResolveTrack(MusicTrackForm* form, void* fileGroup)
{
    uint32_t formId = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(form));
    if (formId && fileGroup)
    {
        TESForm_AddCompileIndex(&formId, TESForm_GetFile(fileGroup, -1));
        return TESForm_GetFormByNumericID(formId);
    }
    return form;
}

void BGSMusicPaletteTrack_ForEachSubTrack(TrackCollection* collection, const TrackLoadContext* context)
{
    for (size_t layer = 0; layer < 3; ++layer)
    {
        const TrackArray& tracks = collection->layers[layer];
        MusicTrack** entry = tracks.Begin();
        MusicTrack** end = tracks.End();
        for (; entry != end; ++entry)
        {
            if (*entry)
            {
                MusicTrackForm* form = ResolveTrack(reinterpret_cast<MusicTrackForm*>(*entry), context->fileGroup);
                *entry = form ? &form->track : 0;
            }
        }
    }
}
}   // namespace f4m_1404b7320

// @f4 0x1404b7450
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIMusicTrack> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:438
namespace f4m_1404b7460 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1404b7460

// @f4 0x1404b75c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIMusicTrack> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:1058
namespace f4m_1404b75d0 {
// BSTScatterTableBase_SetAtImpl: inserts a key and its value into a scatter table keyed by 32-bit values that keeps its entries in a
// fixed block inside the table, growing the table until the insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator (field names after CommonLibF4); a private stand-in until
// include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt(Entry* table, uint32_t hash, const uint32_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash();  // grows the table
    void BSTScatterTableBase_SetAtImpl(const uint32_t& key, const uint64_t& value, bool& flag);

    unsigned char unknown000[0xd8];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl(const uint32_t& key, const uint64_t& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_1404b75d0

// @f4 0x1404b7b80
// `anonymous namespace'::FinishFunctor::operator()   bgsmusicpalettetrack.cpp:77
namespace f4m_1404b7b90 {
class FUN_1404b7b90_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Set(uint8_t index, float value); // 0x20
};

// Reasoned: functor; applies the (index, value) pair to the target; continues.
struct FUN_1404b7b90_Functor
{
    int32_t FinishFunctor_op_call(FUN_1404b7b90_Target** target);

    uint8_t index; // 0x00
    float   value; // 0x04
};

int32_t FUN_1404b7b90_Functor::FinishFunctor_op_call(FUN_1404b7b90_Target** target)
{
    (*target)->Set(index, value);
    return 1;
}
}   // namespace f4m_1404b7b90

// @f4 0x1404b7bb0
// `anonymous namespace'::InitTrackFunctor::operator()   bgsmusicpalettetrack.cpp:35
namespace f4m_1404b7bc0 {
// The shared two-word header of a music track form: vtable pointer and status.  src: PDB 1.10.155
struct BSIMusicTrack {
    void *__vftable;
    int eTrackStatus;
};

struct TESForm;
struct TESFile;

TESFile *TESForm_GetFile(TESForm *pOwner, int a_fileIndex);
void TESForm_AddCompileIndex(uint32_t *puiFormID, TESFile *pFile);
TESForm *TESForm_GetFormByNumericID(uint32_t uiFormID);

namespace {
// Resolves a stored track form and replaces the entry with the track object.  src: PDB 1.10.155
struct InitTrackFunctor {
    TESForm *pOwner;  // src: PDB 1.10.155

    int operator()(BSIMusicTrack **apTrack);
};
}  // namespace

int InitTrackFunctor::operator()(BSIMusicTrack **apTrack)
{
    BSIMusicTrack *pTrack = *apTrack;
    if (pTrack != nullptr) {
        TESForm *pOwner = this->pOwner;
        uint32_t uiTrackID = (uint32_t)(uintptr_t)pTrack;
        if (uiTrackID != 0 && pOwner != nullptr) {
            TESFile *pFile = TESForm_GetFile(pOwner, -1);
            TESForm_AddCompileIndex(&uiTrackID, pFile);
            pTrack = (BSIMusicTrack *)TESForm_GetFormByNumericID(uiTrackID);
        }
        *apTrack = pTrack != nullptr ? pTrack + 2 : pTrack;
    }
    return 1;
}
}   // namespace f4m_1404b7bc0

// @f4 0x1404b7c30
// `anonymous namespace'::PauseFunctor::operator()   bgsmusicpalettetrack.cpp:55
namespace f4m_1404b7c40 {
struct Arg1;
class Type1_0;

struct Arg1
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
};



unsigned int PauseFunctor_op_call(void*, Arg1* apArg1)
{
	apArg1->p0->V3();
	return 1;
}
}   // namespace f4m_1404b7c40

// @f4 0x1404b7c50
// `anonymous namespace'::PlayFunctor::operator()   bgsmusicpalettetrack.cpp:65
namespace f4m_1404b7c60 {
struct Arg1;
class Type1_0;

struct Arg1
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};



unsigned int PlayFunctor_op_call(void*, Arg1* apArg1)
{
	apArg1->p0->V2();
	return 1;
}
}   // namespace f4m_1404b7c60

// @f4 0x1404b8020
// BSIMusicTrack::Finish   bsimusictrack.h:55
namespace f4m_1404b8030 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void BSIMusicTrack_Finish(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_1404b8030

// @f4 0x1404b80d0
// BGSMusicPaletteTrack::GetType   bgsmusicpalettetrack.h:75
namespace f4m_1404b80e0 {
extern int DAT_1459d9a60;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BGSMusicPaletteTrack_GetType()
{
    if (DAT_1459d9a60 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1459d9a60, "BGSMusicPaletteTrack", 0, 0);
    }
    return DAT_1459d9a60;
}
}   // namespace f4m_1404b80e0

// @f4 0x1404b8160
// BSIMusicTrack::IsFinished   bsimusictrack.h:66
namespace f4m_1404b8170 {
// Reasoned: whether the kind (virtual 0x40) is 4.
class FUN_1404b8170_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual int32_t GetKind(); // 0x40

    bool BSIMusicTrack_IsFinished();
};

bool FUN_1404b8170_Object::BSIMusicTrack_IsFinished()
{
    return GetKind() == 4;
}
}   // namespace f4m_1404b8170

// @f4 0x1404b8180
// BSIMusicTrack::IsFinishing   bsimusictrack.h:65
namespace f4m_1404b8190 {
// Reasoned: whether the kind (virtual 0x40) is 3.
class FUN_1404b8190_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual int32_t GetKind(); // 0x40

    bool BSIMusicTrack_IsFinishing();
};

bool FUN_1404b8190_Object::BSIMusicTrack_IsFinishing()
{
    return GetKind() == 3;
}
}   // namespace f4m_1404b8190

// @f4 0x1404b81a0
// BSIMusicTrack::IsPaused   bsimusictrack.h:64
namespace f4m_1404b81b0 {
// Reasoned: whether the kind (virtual 0x40) is 2.
class FUN_1404b81b0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual int32_t GetKind(); // 0x40

    bool BSIMusicTrack_IsPaused();
};

bool FUN_1404b81b0_Object::BSIMusicTrack_IsPaused()
{
    return GetKind() == 2;
}
}   // namespace f4m_1404b81b0

// @f4 0x1404b81c0
// BSIMusicTrack::IsPlaying   bsimusictrack.h:63
namespace f4m_1404b81d0 {
// Reasoned: whether the kind (virtual 0x40) is 1.
class FUN_1404b81d0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual int32_t GetKind(); // 0x40

    bool BSIMusicTrack_IsPlaying();
};

bool FUN_1404b81d0_Object::BSIMusicTrack_IsPlaying()
{
    return GetKind() == 1;
}
}   // namespace f4m_1404b81d0

// @f4 0x1404b8220
// BSIMusicTrack::Pause   bsimusictrack.h:48
namespace f4m_1404b8230 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};


void BSIMusicTrack_Pause(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s3();
    return;
}
}   // namespace f4m_1404b8230

// @f4 0x1404b8230
// BSIMusicTrack::Play   bsimusictrack.h:47
namespace f4m_1404b8240 {
// src: PC_PDB_2019 0x1404b8240
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    void Play();

protected:
    // src: reasoned from the virtual slot used by Play
    virtual void UnknownVirtual01();
    virtual void PlayImpl();

    enum MUSIC_STATUS : int;
    MUSIC_STATUS eTrackStatus;
};

// src: PC_PDB_2019 0x1404b8240
void BSIMusicTrack::Play()
{
    PlayImpl();
}
}   // namespace f4m_1404b8240

// @f4 0x1429cffc0
// `dynamic initializer for 'registerBGSMusicPaletteTrack''   bgsmusicpalettetrack.cpp:22
namespace f4m_1429cffd0 {
extern uint32_t DAT_1459d9a60;
extern void* registerBGSMusicPaletteTrack_f;
extern char DAT_142c90d08;
extern char DAT_142c90d28;
extern char destroy_registerBGSMusicPaletteTrack;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void BSCRC32_GenerateCRC(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash(Registry* registry);
int atexit_f(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSMusicPaletteTrack() {
    if (DAT_1459d9a60 == 0) {
        BSCRC32_GenerateCRC(&DAT_1459d9a60, "BGSMusicPaletteTrack", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = DAT_1459d9a60;
        registerBGSMusicPaletteTrack_f = &DAT_142c90d08;
        void* factory = &registerBGSMusicPaletteTrack_f;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_2(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt(registry, registry->table, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash(registry);
        }
    }
    registerBGSMusicPaletteTrack_f = &DAT_142c90d28;
    return atexit_f(&destroy_registerBGSMusicPaletteTrack);
}
}   // namespace f4m_1429cffd0

// @f4 0x142b6bc50
// `dynamic atexit destructor for 'registerBGSMusicPaletteTrack''
namespace f4m_142b6bc60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c90cc8;
extern void* registerBGSMusicPaletteTrack_f;

void destroy_registerBGSMusicPaletteTrack_2()
{
    registerBGSMusicPaletteTrack_f = &DAT_142c90cc8;
}
}   // namespace f4m_142b6bc60
