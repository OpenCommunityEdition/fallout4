#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdlib.h>

// @f4 0x1404bb210
// BGSMusicType::DoUpdate   bgsmusictype.cpp:60
namespace f4m_1404bb220 {
enum MusicStatus
{
    MusicIdle = 0,
    MusicStopping = 3,
    MusicStopped = 4
};

struct MusicTrack
{
    virtual void ReservedSlot0();
    virtual void Update();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual MusicStatus GetStatus();
};

struct MusicType
{
    void* dispatch;
    uint32_t flags;
    uint32_t priority;
    float fadeTime;
    uint32_t currentTrack;
    uint8_t trackSettings[24];
    MusicTrack** tracks;
    uint32_t trackCapacity;
    uint32_t trackOrder;
    uint32_t trackCount;
    uint32_t trackPosition;
    MusicStatus status;

    void BGSMusicType_DoUpdate();
};

void MusicType::BGSMusicType_DoUpdate()
{
    const uint32_t repeatFlag = 1;
    const uint32_t completedFlag = 0x10;

    if (trackCount == 0)
    {
        status = MusicStopped;
        return;
    }

    if (status != MusicStopping && status != MusicStopped &&
        tracks[currentTrack]->GetStatus() == MusicStopped)
    {
        if ((reinterpret_cast<const uint8_t&>(flags) & repeatFlag) == 0)
        {
            status = MusicIdle;
        }
        else
        {
            flags |= completedFlag;
            status = MusicStopped;
        }
    }
    else if (status == MusicStopping)
    {
        status = tracks[currentTrack]->GetStatus();
    }

    tracks[currentTrack]->Update();
}
}   // namespace f4m_1404bb220

// @f4 0x1404bb6f0
// BGSMusicType::DoPause   bgsmusictype.cpp:189
namespace f4m_1404bb700 {
// Pauses the music type: its current track pauses when the index is in range, and its status becomes paused (2).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// A BSTArray's layout over the shared headers: its heap block, then its element count.
template <class T>
class BSTArray
{
public:
    uint32_t size() const { return base.size; }
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: CommonLibF4 FormComponents.h (slots 00-03)
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
};

// src: CommonLibF4 FormComponents.h (slots 00-07 and members)
class BSIMusicType
{
public:
    virtual void DoUpdate() = 0;
    virtual void DoPlay() = 0;
    virtual void DoPause() = 0;
    virtual void DoFinish(bool immediate) = 0;
    virtual void DoApplyDuckingAttenuation(uint16_t ducking);
    virtual void DoClearDucking();
    virtual void DoPrepare();
    virtual ~BSIMusicType();

    uint32_t flags;                     // 08
    int8_t priority;                    // 0C
    int8_t padding;                     // 0D
    uint16_t ducksOtherMusicBy;         // 0E
    float fadeTime;                     // 10
    uint32_t currentTrackIndex;         // 14
    BSTArray<uint32_t> trackHistory;    // 18
    BSTArray<BSIMusicTrack*> tracks;    // 30
    int32_t typeStatus;                 // 48 (MUSIC_STATUS)
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSMusicType; BSIMusicType at +0x20)
class BGSMusicType : public TESForm, public BSIMusicType
{
public:
    void DoPause();   // src: CommonLibF4 FormComponents.h (BSIMusicType slot 02; vtable from the f4decomp symbol map)
};

void BGSMusicType::DoPause()
{
    if (currentTrackIndex < tracks.size())
        tracks[currentTrackIndex]->DoPause();
    typeStatus = 2;
}
}   // namespace f4m_1404bb700

// @f4 0x1404bb740
// BGSMusicType::DoFinish   bgsmusictype.cpp:198
namespace f4m_1404bb750 {
// addr: 0x1404bb750
// src: public symbol (BGSMusicType::DoFinish)

class MusicTrack_1404bb750 {
public:
    virtual ~MusicTrack_1404bb750();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool abImmediate, float afFadeTime);
    virtual float GetDurationImpl();
    virtual uint32_t GetType();
    virtual bool TestCanPlay();
    virtual int32_t GetMusicStatus();

    int32_t eTrackStatus;
};

struct TrackArray_1404bb750 : BSTArrayHeapAllocator, BSTArrayBase {
};

class MusicType_1404bb750 {
public:
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void BGSMusicType_DoFinish(bool abImmediate);
    virtual void DoApplyDuckingAttenuation(uint16_t ausDuck);
    virtual void DoClearDucking();
    virtual void DoPrepare();
    virtual ~MusicType_1404bb750();

    uint32_t uiFlags;
    uint8_t ucPriority;
    uint8_t ucPadding;
    uint16_t usDucksOtherMusicBy;
    float fFadeTime;
    uint32_t uiCurrentTrackIndex;
    TrackArray_1404bb750 TrackHistoryA;
    TrackArray_1404bb750 TracksA;
    int32_t eTypeStatus;
};

void MusicType_1404bb750::BGSMusicType_DoFinish(bool abImmediate)
{
    if (uiCurrentTrackIndex < TracksA.size) {
        MusicTrack_1404bb750* pTrack = ((MusicTrack_1404bb750**)TracksA.data)[uiCurrentTrackIndex];
        pTrack->DoFinish(abImmediate, fFadeTime);

        if (abImmediate) {
            eTypeStatus = 4;
            return;
        }

        MusicTrack_1404bb750* pPlaying = ((MusicTrack_1404bb750**)TracksA.data)[uiCurrentTrackIndex];
        eTypeStatus = pPlaying->GetMusicStatus();
    } else {
        eTypeStatus = 4;
    }
}
}   // namespace f4m_1404bb750

// @f4 0x1404bb7c0
// BGSMusicType::DoApplyDuckingAttenuation   bgsmusictype.cpp:112
namespace f4m_1404bb7d0 {
class FUN_1404bb7d0_Item
{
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
    virtual void Run(void* value); // 0x48
};

// Reasoned: runs the item at the cursor (0x14) when it is in range (items at 0x30, count at 0x40).
struct FUN_1404bb7d0_List
{
    void BGSMusicType_DoApplyDuckingAttenuation(void* value);

    uint8_t               unk00[0x14];
    uint32_t              cursor; // 0x14
    uint8_t               unk18[0x18];
    FUN_1404bb7d0_Item** items;  // 0x30
    uint64_t              unk38;
    uint32_t              count;  // 0x40
};

void FUN_1404bb7d0_List::BGSMusicType_DoApplyDuckingAttenuation(void* value)
{
    if (cursor < count)
        items[cursor]->Run(value);
}
}   // namespace f4m_1404bb7d0

// @f4 0x1404bb7f0
// BGSMusicType::DoClearDucking   bgsmusictype.cpp:119
namespace f4m_1404bb800 {
class FUN_1404bb800_Item
{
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
    virtual void Unk009();    virtual void Run(); // 0x50
};

// Reasoned: runs the item at the cursor (0x14) when it is in range (items at 0x30, count at 0x40).
struct FUN_1404bb800_List
{
    void BGSMusicType_DoClearDucking();

    uint8_t               unk00[0x14];
    uint32_t              cursor; // 0x14
    uint8_t               unk18[0x18];
    FUN_1404bb800_Item** items;  // 0x30
    uint64_t              unk38;
    uint32_t              count;  // 0x40
};

void FUN_1404bb800_List::BGSMusicType_DoClearDucking()
{
    if (cursor < count)
        items[cursor]->Run();
}
}   // namespace f4m_1404bb800

// @f4 0x1404bb820
// BGSMusicType::BGSMusicType   bgsmusictype.cpp:48
namespace f4m_1404bb830 {
// BGSMusicType constructor.  src: RTTI (??_7BGSMusicType@@6B@ and the BSIMusicType RTTI base)
extern char DAT_142c91588[];   // BGSMusicType primary vtable
extern char DAT_142c917e8[];   // BGSMusicType secondary (BSIMusicType) vtable

void TESForm_ctor(void* object);
void BSIMusicType_ctor(void* object);
void BSFixedString_ctor(void* object);

struct BGSMusicType
{
    void* vftable;      // 0x00
    uint64_t unk08;     // 0x08
    uint64_t unk10;     // 0x10
    uint16_t unk18;     // 0x18
    uint8_t formType;   // 0x1a
    uint8_t unk1B;      // 0x1b
    uint32_t unk1C;     // 0x1c
    void* musicVftable; // 0x20
    uint64_t unk28;     // 0x28
    uint64_t unk30;     // 0x30
    uint64_t unk38;     // 0x38
    uint64_t unk40;     // 0x40
    uint64_t unk48;     // 0x48
    uint64_t unk50;     // 0x50
    uint64_t unk58;     // 0x58
    uint64_t unk60;     // 0x60
    uint64_t unk68;     // 0x68
    void* unk70;        // 0x70

    BGSMusicType();
};

BGSMusicType::BGSMusicType()
{
    TESForm_ctor(this);
    BSIMusicType_ctor(&musicVftable);
    vftable = DAT_142c91588;
    musicVftable = DAT_142c917e8;
    BSFixedString_ctor(&unk70);
    formType = 0x71;
}
}   // namespace f4m_1404bb830

// @f4 0x1404bb880
// BGSMusicType::~BGSMusicType   bgsmusictype.cpp:54
namespace f4m_1404bb890 {
struct HeapArray_1404bb890
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct MusicType_1404bb890
{
    void* vtable;                      
    uint8_t unk08[0x18];
    void* vtable20;                    
    uint32_t unk28;                    
    uint8_t unk2c;                     
    uint16_t unk2e;                    
    void* unk30;                       
    HeapArray_1404bb890 array38;       
    HeapArray_1404bb890 array50;       
    void* unk68;                       
    void* string70;                    
};

extern void* DAT_142c91588[];
extern void* DAT_142c917e8[];

void BSFixedString_dtor(void* string);
void BSIMusicType_dtor(void* musicType);
void TESForm_dtor(void* form);

static inline void ClearArray_1404bb890(HeapArray_1404bb890* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}

void BGSMusicType_dtor(MusicType_1404bb890* music)
{
    music->vtable = DAT_142c91588;
    music->vtable20 = DAT_142c917e8;

    ClearArray_1404bb890(&music->array50);
    ClearArray_1404bb890(&music->array38);

    music->unk30 = 0;
    music->unk28 = 0;
    music->unk2c = 0x32;
    music->unk2e = 0;

    BSFixedString_dtor(&music->string70);
    BSIMusicType_dtor(&music->vtable20);
    TESForm_dtor(music);
}
}   // namespace f4m_1404bb890

// @f4 0x1404bb920
// BGSMusicType::ClearData   bgsmusictype.cpp:220
namespace f4m_1404bb930 {
struct Array_1404bb930
{
    void Clear()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

// src: RTTI
class BGSMusicType
{
public:
    void BGSMusicType_ClearData();

    uint8_t         unk00[0x28];
    uint32_t        unk28;    // 0x28
    uint8_t         unk2C;    // 0x2C
    uint8_t         unk2D;
    uint16_t        unk2E;    // 0x2E
    uint64_t        unk30;    // 0x30
    Array_1404bb930 first;    // 0x38
    Array_1404bb930 second;   // 0x50
};

// Resets the music type to its defaults.
void BGSMusicType::BGSMusicType_ClearData()
{
    second.Clear();
    first.Clear();
    unk30 = 0;
    unk28 = 0;
    unk2E = 0;
    unk2C = 50;
}
}   // namespace f4m_1404bb930

// @f4 0x1404bb980
// BGSMusicType::Load   bgsmusictype.cpp:273
namespace f4m_1404bb990 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_WNAM = 0x4D414E57,
    CHUNK_TNAM = 0x4D414E54,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool TESFile_GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor(size_t size, uint32_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void TESForm_LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void TESForm_LoadVMData(TESFile* file);                            // loads VMAD
    void TESForm_LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};


class BSIMusicTrack;

// stand-in: BSTArray<BSIMusicTrack*> (the template is not in include/ yet)
class MusicTrackArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void BSTArray_SetSize(uint32_t count);         // resizes the array to count elements

    BSIMusicTrack** data_() const { return static_cast<BSIMusicTrack**>(data); }
};

// The engine-side music type.  src: modding community (BSIMusicType)
class BSIMusicType
{
public:
    virtual ~BSIMusicType();

    uint32_t m_flags;                   // 08
    uint8_t m_priority;                 // 0c
    uint8_t pad0d;
    uint16_t m_duckingDecibels;         // 0e
    float m_fadeDuration;               // 10
    uint8_t pad14[0x30 - 0x14];
    MusicTrackArray m_tracks;           // 30
};

class BGSMusicType : public TESForm, public BSIMusicType
{
public:
    bool Load(TESFile* file);
};

// src: RTTI (BGSMusicType vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSMusicType::Load(TESFile* file)
{
    TESForm_LoadForm(file);
    TESForm_SetInitialized(false);
    ChunkID chunk = file->TESFile_GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->TESFile_GetChunkData(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
            break;
        }
        case CHUNK_FNAM:
            file->TESFile_GetChunkData(&m_flags, 4);
            break;
        case CHUNK_PNAM: {
            uint32_t value = 0;
            file->TESFile_GetChunkData(&value, 4);
            m_priority = (uint8_t)value;
            m_duckingDecibels = (uint16_t)(value >> 16);
            break;
        }
        case CHUNK_WNAM:
            file->TESFile_GetChunkData(&m_fadeDuration, 4);
            break;
        case CHUNK_TNAM: {
            const uint32_t size = file->m_chunkSize;
            const uint32_t count = size >> 2;
            m_tracks.BSTArray_SetSize(count);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(size, 8);
            uint32_t* formIDs = (uint32_t*)buffer.m_data;
            file->TESFile_GetChunkData(formIDs, size);
            for (uint32_t i = 0; i < count; ++i)
                m_tracks.data_()[i] = (BSIMusicTrack*)(uintptr_t)formIDs[i];
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            break;
        }
        case CHUNK_STCP:
            TESForm_LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->TESFile_GetTESChunk();
    }
    return true;
}
}   // namespace f4m_1404bb990

// @f4 0x1404bbc60
// BGSMusicType::InitItemImpl   bgsmusictype.cpp:232
namespace f4m_1404bbc70 {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();
    virtual void InitItemImpl();
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& id, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t id);

    uint8_t GetFormType() const { return formType; }

protected:
    bool IsInitialized() const { return (formFlags >> 3) & 1; }

private:
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void SetDwordBitAt10Mask8(uint32_t* form, bool initialized);

class BSIMusicTrack {
public:
    virtual ~BSIMusicTrack();
};

class BGSMusicTrackFormWrapper : public TESForm, public BSIMusicTrack {};

enum FormType { kMusicTrackForm = 0x78 };

// The loader stores numeric form IDs in the track entries until initialization resolves them.
union MusicTrackEntry {
    BGSMusicTrackFormWrapper* unresolvedTrack;
    BSIMusicTrack* track;
};

class MusicTrackArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    MusicTrackEntry* Data() { return static_cast<MusicTrackEntry*>(data); }
    MusicTrackEntry& operator[](uint32_t index) { return static_cast<MusicTrackEntry*>(data)[index]; }

    void Remove(uint32_t index, uint32_t count) {
        if (count == size) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, index, index + count, size - count - index, sizeof(MusicTrackEntry));
            size -= count;
        }
    }
};

class BSIMusicType {
public:
    virtual ~BSIMusicType();

protected:
    char playbackState[0x28];
    MusicTrackArray tracks;
};

class BGSMusicType : public TESForm, public BSIMusicType {
public:
    virtual void InitItemImpl();

private:
    BGSMusicTrackFormWrapper* ResolveTrack(uint32_t& id) {
        AddCompileIndex(id, GetFile(-1));
        return dynamic_cast<BGSMusicTrackFormWrapper*>(GetFormByNumericID(id));
    }
};

// src: PC_PDB_2019 0x1404bbc70
void BGSMusicType::InitItemImpl() {
    if (!IsInitialized()) {
        uint32_t trackID = 0;
        uint32_t retained = 0;
        uint32_t discarded = 0;
        MusicTrackEntry* entry = nullptr;
        MusicTrackEntry* end;
        if (tracks.size)
            entry = tracks.Data();
        if (!tracks.size)
            end = nullptr;
        else
            end = tracks.Data() + tracks.size;

        for (; entry != end; ++entry) {
            BGSMusicTrackFormWrapper* track = entry->unresolvedTrack;
            trackID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(track));
            if ((!trackID || (track = ResolveTrack(trackID))) &&
                track->GetFormType() == kMusicTrackForm) {
                tracks[retained].track = track;
                ++retained;
            } else {
                ++discarded;
            }
        }
        if (discarded)
            tracks.Remove(retained, discarded);
        SetDwordBitAt10Mask8(reinterpret_cast<uint32_t*>(static_cast<TESForm*>(this)), true);
    }
}
}   // namespace f4m_1404bbc70

// @f4 0x1404bbdb0
// BGSMusicType::GetFormEditorID   bgsmusictype.cpp:341
namespace f4m_1404bbdc0 {
extern "C" {
    void* BSFixedString_QString(void* param_rcx);
    extern void* DAT_142c4bb83;
}

void* BGSMusicType_GetFormEditorID(void* param_rcx)
{
    void* param_rcx_adj = (void*)((uint8_t*)param_rcx + 0x70);
    void* param_rax = BSFixedString_QString(param_rcx_adj);

    void* result = &DAT_142c4bb83;
    if (param_rax != nullptr)
    {
        result = param_rax;
    }

    return result;
}
}   // namespace f4m_1404bbdc0

// @f4 0x1404bbde0
// BGSMusicType::SetFormEditorID   bgsmusictype.cpp:350
namespace f4m_1404bbdf0 {
// BGSMusicType_SetFormEditorID: 20 bytes.
// Forwarder on BGSMusicType (src: RTTI): steps the incoming pointer 0x70
// bytes forward to the subobject the callee works on. Always returns true.

struct BGSMusicType;

void BSFixedString_op_shift_left(BGSMusicType* object);

bool BGSMusicType_SetFormEditorID(BGSMusicType* object)
{
    BSFixedString_op_shift_left(reinterpret_cast<BGSMusicType*>(reinterpret_cast<char*>(object) + 0x70));
    return true;
}
}   // namespace f4m_1404bbdf0

// @f4 0x1404bbe20
// TESForm::InitItemTT<BGSMusicTrackFormWrapper,TESForm::DefaultFormIDResolver<BGSMusicTrackFormWrapper> >   tesform.h:1165
namespace f4m_1404bbe30 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class BGSMusicTrackFormWrapper : public TESForm
{
public:
    virtual ~BGSMusicTrackFormWrapper();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT(BGSMusicTrackFormWrapper** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(aFormID);
        *apSlot = dynamic_cast<BGSMusicTrackFormWrapper*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_1404bbe30

// @f4 0x1404bbea0
// IsInArray<unsigned int,ArrayEqualFunctor<unsigned int,unsigned int>,BSScrapArrayAllocator,unsigned int>   bstarrayalg.h:305
namespace f4m_1404bbeb0 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

bool IsInArray_f(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace f4m_1404bbeb0

// @f4 0x1404bbf00
// IsInArray<unsigned int,BSScrapArrayAllocator,unsigned int>   bstarrayalg.h:310
namespace f4m_1404bbf10 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

bool IsInArray_2(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace f4m_1404bbf10

// @f4 0x1404bbf60
// Shuffle<unsigned int,BSTArrayHeapAllocator>   bstarrayalg.inl:471
namespace f4m_1404bbf70 {
// src: PC_PDB_2019 0x1404bbf70
// Shuffle<unsigned int, BSTArrayHeapAllocator>(BSTArray&) (Shared/TESForms/Gameplay/BGSMusicType.cpp): Fisher-Yates
// shuffle, swapping each element from the back with a random one at or before it.

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);   // src: PC_PDB_2019 0x141b12c80
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

template <class T, class Allocator>
void Shuffle(BSTArray<T, Allocator>& arArray)
{
    uint32_t uiSize = arArray.GetSize();
    if (uiSize > 1) {
        for (uint32_t i = uiSize - 1; i > 0; --i) {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            T& rA = arArray[i];
            T& rB = arArray[j];
            T tmp = rA;
            rA = rB;
            rB = tmp;
        }
    }
}

template void Shuffle<unsigned int, BSTArrayHeapAllocator>(BSTArray<unsigned int, BSTArrayHeapAllocator>& arArray);
}   // namespace f4m_1404bbf70

// @f4 0x1404bbfe0
// ConcreteFormFactory<BGSMusicType,113>::ConcreteFormFactory<BGSMusicType,113>   tesform.h:206
namespace f4m_1404bbff0 {
class TESForm;
class BGSMusicType;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSMusicType, 113>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(113, this);
}
}   // namespace f4m_1404bbff0

// @f4 0x1404bc050
// BSIMusicType::BSIMusicType   bsimusictype.h:89
namespace f4m_1404bc060 {
// src: PC_PDB_2019 0x1404bc060
// Shared/TESForms/Gameplay/BGSMusicType.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

class BSIMusicTrack
{
public:
    enum MUSIC_STATUS
    {
        MUSIC_STATUS_INACTIVE = 0
    };
};

class BSIMusicType
{
public:
    BSIMusicType();
    virtual ~BSIMusicType();

    unsigned int uiFlags;
    unsigned char ucPriority;
    unsigned char ucPadding;
    unsigned short usDucksOtherMusicBy;
    float fFadeTime;
    unsigned int uiCurrentTrackIndex;
    BSTArray<unsigned int, BSTArrayHeapAllocator> TrackHistoryA;
    BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator> TracksA;
    BSIMusicTrack::MUSIC_STATUS eTypeStatus;
};

BSIMusicType::BSIMusicType()
    : uiFlags(0), ucPriority(50), ucPadding(0), usDucksOtherMusicBy(0), fFadeTime(0.0f), uiCurrentTrackIndex(0),
      eTypeStatus(BSIMusicTrack::MUSIC_STATUS_INACTIVE)
{
}
}   // namespace f4m_1404bc060

// @f4 0x1404bc0c0
// ConcreteFormFactory<BGSMusicType,113>::~ConcreteFormFactory<BGSMusicType,113>   tesform.h:207
namespace f4m_1404bc0d0 {
class TESForm;
class BGSMusicType;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSMusicType, 113>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(113);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1404bc0d0

// @f4 0x1404bc120
// BSIMusicType::~BSIMusicType   bsimusictype.h:90
namespace f4m_1404bc130 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Destroy() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class BSIMusicType {
public:
    virtual ~BSIMusicType();

    uint8_t unk08[0x10];
    Array<void*> tracks;
    Array<void*> conditions;
};

BSIMusicType::~BSIMusicType() {
    conditions.Destroy();
    tracks.Destroy();
}
}   // namespace f4m_1404bc130

// @f4 0x1404bc1b0
// TESForm::DefaultFormIDResolver<BGSMusicTrackFormWrapper>::operator()   tesform.h:1147
namespace f4m_1404bc1c0 {
// src: RTTI
class BGSMusicTrackFormWrapper : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMusicTrackFormWrapper.
BGSMusicTrackFormWrapper* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSMusicTrackFormWrapper*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1404bc1c0

// @f4 0x1404bc1f0
// ConcreteFormFactory<BGSMusicType,113>::`scalar deleting destructor'
namespace f4m_1404bc200 {
// ConcreteFormFactory_scalar_deleting_destructor: ConcreteFormFactory<BGSMusicType, 0x71>, virtual function slot 0 (the deleting
// destructor). Unregisters the factory for form type 0x71, runs the factory base teardown, then
// returns the object to its pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

void IFormFactory_UnregisterFormFactory(unsigned char a_formType);
void IFormFactory_dtor(void* a_factory);

class BGSMusicType;

template <class T, int FORM_TYPE>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FORM_TYPE);
        IFormFactory_dtor(this);
    }

    ConcreteFormFactory* ConcreteFormFactory_scalar_deleting_destructor(unsigned int a_flags);
};

template <class T, int FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>* ConcreteFormFactory<T, FORM_TYPE>::ConcreteFormFactory_scalar_deleting_destructor(unsigned int a_flags)
{
    this->ConcreteFormFactory::~ConcreteFormFactory();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}

template class ConcreteFormFactory<BGSMusicType, 0x71>;
}   // namespace f4m_1404bc200

// @f4 0x1404bc260
// ConcreteObjectFormFactory<BGSMusicType,113,68,8>::`scalar deleting destructor'
namespace f4m_1404bc270 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142c91838[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSMusicType; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSMusicType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c91838;
    IFormFactory_UnregisterFormFactory(113);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404bc270

// @f4 0x1404bc2d0
// BGSMusicType::`scalar deleting destructor'
namespace f4m_1404bc2e0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct BGSMusicType
{
    void BGSMusicType_dtor();
    BGSMusicType* BGSMusicType_scalar_deleting_destructor(uint32_t flags);
};

BGSMusicType* BGSMusicType::BGSMusicType_scalar_deleting_destructor(uint32_t flags)
{
    BGSMusicType_dtor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1404bc2e0

// @f4 0x1404bc330
// BSIMusicType::`scalar deleting destructor'
namespace f4m_1404bc340 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSIMusicType_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSIMusicType_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSIMusicType_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404bc340

// @f4 0x1404bc430
// BSIMusicType::DoApplyDuckingAttenuation   bsimusictype.h:69
namespace f4m_1404bc440 {
// Does nothing (an empty override or callback).
void BSIMusicType_DoApplyDuckingAttenuation()
{
}
}   // namespace f4m_1404bc440

// @f4 0x1404bc440
// BSIMusicType::DoClearDucking   bsimusictype.h:70
namespace f4m_1404bc450 {
// Does nothing (an empty override or callback).
void BSIMusicType_DoClearDucking()
{
}
}   // namespace f4m_1404bc450

// @f4 0x1404bc450
// BSIMusicType::DoPrepare   bsimusictype.h:73
namespace f4m_1404bc460 {
// Does nothing (an empty override or callback).
void BSIMusicType_DoPrepare()
{
}
}   // namespace f4m_1404bc460

// @f4 0x1404bc460
// BSIMusicType::GetFlag   bsimusictype.h:75
namespace f4m_1404bc470 {
struct Record_1404bc470
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
bool BSIMusicType_GetFlag(const Record_1404bc470* record, unsigned int mask)
{
    return (record->unk08 & mask) != 0;
}
}   // namespace f4m_1404bc470

// @f4 0x1404bc470
// BGSMusicType::GetFormEditorIDLength   bgsmusictype.h:86
namespace f4m_1404bc480 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

int BSFixedString_QLength(void*);

void BGSMusicType_GetFormEditorIDLength(Object* apArg1)
{
    BSFixedString_QLength(&apArg1->m70);
}
}   // namespace f4m_1404bc480

// @f4 0x1404bc480
// ConcreteFormFactory<BGSMusicType,113>::GetFormID   tesform.h:219
namespace f4m_1404bc490 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMusicType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMusicTypeFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x71);
}
}   // namespace f4m_1404bc490

// @f4 0x1404bc490
// ConcreteFormFactory<BGSMusicType,113>::GetFormName   tesform.h:215
namespace f4m_1404bc4a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404bc4a0

// @f4 0x1404bc4a0
// BSTArray<unsigned int,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_1404bc4b0 {
typedef uint8_t Entry[4];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count4ByteEntriesFrom0To0_1404bc4b0(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[0];
}
}   // namespace f4m_1404bc4b0

// @f4 0x1404bc4b0
// ConcreteObjectFormFactory<BGSMusicType,113,68,8>::GetObjectCategory   tesform.h:235
namespace f4m_1404bc4c0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMusicType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMusicTypeFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1404bc4c0

// @f4 0x1404bc4c0
// ConcreteObjectFormFactory<BGSMusicType,113,68,8>::GetObjectName   tesform.h:233
namespace f4m_1404bc4d0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404bc4d0

// @f4 0x1404bc4d0
// ConcreteObjectFormFactory<BGSMusicType,113,68,8>::GetObjectType   tesform.h:234
namespace f4m_1404bc4e0 {
class BGSMusicType;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8> {
public:
    virtual unsigned ConcreteObjectFormFactory_GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>::ConcreteObjectFormFactory_GetObjectType() const
{
    return 68;
}
}   // namespace f4m_1404bc4e0

// @f4 0x1404bc4e0
// BSIMusicType::QCycleTracks   bsimusictype.h:115
namespace f4m_1404bc4f0 {
struct Record_1404bc4f0
{
    unsigned __int64 unk00;
    unsigned int flags;
};
unsigned char BSIMusicType_QCycleTracks(const Record_1404bc4f0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 2);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1404bc4f0

// @f4 0x1404bc4f0
// BSIMusicType::QFinished   bsimusictype.h:111
namespace f4m_1404bc500 {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool DwordAt48EqualsWith4(const uint32_t* fields) {
    return fields[18] == 0x4;
}
}   // namespace f4m_1404bc500

// @f4 0x1404bc500
// BSIMusicType::QFinishing   bsimusictype.h:110
namespace f4m_1404bc510 {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool DwordAt48EqualsWith3(const uint32_t* fields) {
    return fields[18] == 0x3;
}
}   // namespace f4m_1404bc510

// @f4 0x1404bc510
// BSIMusicType::QPaused   bsimusictype.h:109
namespace f4m_1404bc520 {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool DwordAt48EqualsWith2(const uint32_t* fields) {
    return fields[18] == 0x2;
}
}   // namespace f4m_1404bc520

// @f4 0x1404bc520
// BSIMusicType::QPlaysOnce   bsimusictype.h:113
namespace f4m_1404bc530 {
struct Record_1404bc530
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    bool flag : 1;
};
bool BSIMusicType_QPlaysOnce(const Record_1404bc530* record)
{
    return record->flag;
}
}   // namespace f4m_1404bc530

// @f4 0x1404bc530
// BSIMusicType::QUseTrackOrder   bsimusictype.h:116
namespace f4m_1404bc540 {
struct Record_1404bc540
{
    unsigned __int64 unk00;
    unsigned int flags;
};
unsigned char BSIMusicType_QUseTrackOrder(const Record_1404bc540* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 3);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1404bc540

// @f4 0x1404bc540
// BSTArray<unsigned int,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1404bc550 {
// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1404bc550
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<uint32_t> BSTArray<uint32_t, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<uint32_t>);
}   // namespace f4m_1404bc550

// @f4 0x1404bc600
// BSTArray<BSIMusicTrack *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1404bc610 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1404bc610 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize(PointerArray_1404bc610* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1404bc610

// @f4 0x1429d0650
// `anonymous namespace'::`dynamic initializer for 'sMusicTypeFactory''   bgsmusictype.cpp:31
namespace f4m_1429d0660 {
extern uint8_t sMusicTypeFactory_f[];
extern uint8_t DAT_142c91888[];

void IFormFactory_RegisterFormFactory(uint8_t formType, void* factory);
int atexit_f(void* callback);
void destroy_sMusicTypeFactory();

// Dynamic initializer of the BGSMusicType form factory: registers the singleton with the form-type table, installs its
// vtable and queues its destructor.  src: reasoned name (RTTI: ConcreteObjectFormFactory<BGSMusicType, ...>)
void initializeMusicTypeFormFactory()
{
    IFormFactory_RegisterFormFactory(0x71, sMusicTypeFactory_f);
    *(void**)sMusicTypeFactory_f = DAT_142c91888;
    atexit_f(destroy_sMusicTypeFactory);
}
}   // namespace f4m_1429d0660
