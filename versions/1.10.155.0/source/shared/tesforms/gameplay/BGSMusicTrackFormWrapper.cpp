#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>
#include "BSTArray.h"
#include <stdlib.h>
#include <intrin.h>

// @f4 0x1404ba690
// BGSMusicTrackFormWrapper::BGSMusicTrackFormWrapper   bgsmusictrackformwrapper.cpp:26
namespace f4m_1404ba6a0 {
struct TESForm
{
  TESForm();
  virtual void UpdateForm();
  uint64_t field08;
  uint64_t field10;
  uint8_t field18;
  uint8_t field19;
  uint8_t field1a;
  uint8_t field1b;
  uint32_t field1c;
};

struct BSIMusicTrack
{
  BSIMusicTrack() : field28(0) {}
  virtual void UpdateTrack();
  uint32_t field28;
};

struct BGSMusicTrackFormWrapper : TESForm, BSIMusicTrack
{
  BGSMusicTrackFormWrapper();
  uint64_t field30;
};

// src: RTTI
BGSMusicTrackFormWrapper::BGSMusicTrackFormWrapper() : TESForm(), BSIMusicTrack()
{
  field30 = 0;
  field1a = 0x78;
}
}   // namespace f4m_1404ba6a0

// @f4 0x1404ba6d0
// BGSMusicTrackFormWrapper::~BGSMusicTrackFormWrapper   bgsmusictrackformwrapper.cpp:32
namespace f4m_1404ba6e0 {
extern "C" void* DAT_142c911c8;
extern "C" void* DAT_142c91428;
extern "C" void* DAT_142c910f8;
extern "C" void BGSMusicTrackFormWrapper_ClearData(void* self);
extern "C" void TESForm_dtor(void* self);

extern "C" void BGSMusicTrackFormWrapper_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142c911c8;
    *reinterpret_cast<void**>(p + 0x20) = &DAT_142c91428;
    BGSMusicTrackFormWrapper_ClearData(self);
    *reinterpret_cast<void**>(p + 0x20) = &DAT_142c910f8;
    TESForm_dtor(self);
}
}   // namespace f4m_1404ba6e0

// @f4 0x1404ba720
// BGSMusicTrackFormWrapper::Load   bgsmusictrackformwrapper.cpp:72
namespace f4m_1404ba730 {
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
    CHUNK_CNAM = 0x4D414E43,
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
    void MemoryManager_AutoScrapBuffer_ctor(uint32_t size, uint32_t alignment);       // constructor: allocates the buffer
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
    virtual void vf008();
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

class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void Load(TESFile* file);                             // slot 12
};

class MusicTrackCreator
{
public:
    virtual ~MusicTrackCreator();
    virtual BSIMusicTrack* Create();                              // slot 1
};

struct MusicTrackCreatorEntry
{
    uint32_t key;
    MusicTrackCreator* value;
    MusicTrackCreatorEntry* next;
};

struct MusicTrackCreatorHash;
void BSCRC32_GenerateCRC(MusicTrackCreatorHash* hash, uint32_t key, uint32_t seed);

struct MusicTrackCreatorHash
{
    MusicTrackCreatorHash() {}
    uint32_t m_value;
};

class MusicTrackFactory
{
public:
    static MusicTrackFactory* BSTSingletonImplicit_QInstance();                    // singleton

    MusicTrackCreatorEntry* Find(const uint32_t& key)
    {
        MusicTrackCreatorHash hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        if (!m_entries)
            return 0;
        MusicTrackCreatorEntry* entry = &m_entries[hash.m_value & (m_capacity - 1)];
        MusicTrackCreatorEntry* found = 0;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != m_eolist);
        }
        return found;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;                // 0c
    uint8_t pad10[0x18 - 0x10];
    MusicTrackCreatorEntry* m_eolist;   // 18
    uint8_t pad20[0xe0 - 0x20];
    MusicTrackCreatorEntry* m_entries;  // e0
};



class BGSMusicTrackFormWrapper : public TESForm
{
public:
    bool Load(TESFile* file);

    uint8_t pad20[0x30 - 0x20];
    BSIMusicTrack* m_track;             // 30
};

// src: RTTI (BGSMusicTrackFormWrapper vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSMusicTrackFormWrapper::Load(TESFile* file)
{
    bool result = true;
    TESForm_LoadForm(file);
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
        case CHUNK_CNAM: {
            uint32_t type = 0;
            file->TESFile_GetChunkData(&type, 4);
            BSIMusicTrack* track = 0;
            MusicTrackCreatorEntry* entry = MusicTrackFactory::BSTSingletonImplicit_QInstance()->Find(type);
            if (entry && entry->value)
                track = entry->value->Create();
            m_track = track;
            if (track)
                track->Load(file);
            else
                result = false;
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
    return result;
}
}   // namespace f4m_1404ba730

// @f4 0x1404ba9c0
// BGSMusicTrackFormWrapper::InitItemImpl   bgsmusictrackformwrapper.cpp:50
namespace f4m_1404ba9d0 {
// Finishes initializing a music track wrapper the first time: unless form flag bit 3 is already set, hands this
// form to its track's slot 0B and then calls the form step that sets that flag.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESForm
{
public:
    virtual ~TESForm();

    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    void TESForm_SetInitialized(bool value);

    unsigned char unknown008[0x8];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
    unsigned char unknown014[0xC];
};

// BSIMusicTrack's slots 00-0A after CommonLibF4 TESForms.h; slot 0B named by its offset.
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool immediate, float fadeTime);
    virtual float GetDurationImpl() const;
    virtual uint32_t GetType() const;
    virtual bool TestCanPlay() const;
    virtual uint32_t GetMusicStatus() const;
    virtual void DoSetDuckingAttenuation(uint16_t ducking);
    virtual void DoClearDucking();
    virtual void unknown058(TESForm* form);

    unsigned char unknown008[0x8];
};

class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicTrackFormWrapper); bases and trackImpl after CommonLibF4 TESForms.h.
class BGSMusicTrackFormWrapper : public TESForm, public BSIMusicTrack
{
public:
    void BGSMusicTrackFormWrapper_InitItemImpl();

    BGSMusicTrack* trackImpl;
};

void BGSMusicTrackFormWrapper::BGSMusicTrackFormWrapper_InitItemImpl()
{
    if (!TestFlag(3) && trackImpl)
    {
        trackImpl->unknown058(this);
        TESForm_SetInitialized(true);
    }
}
}   // namespace f4m_1404ba9d0

// @f4 0x1404baa00
// BGSMusicTrackFormWrapper::ClearData   bgsmusictrackformwrapper.cpp:40
namespace f4m_1404baa10 {
void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);

class Listener;

class Subject
{
public:
    virtual ~Subject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint32_t GetID();
};

class Listener
{
public:
    virtual ~Listener();
    virtual void Unk01();
    virtual void OnRelease(Subject* subject);
};

struct ListenerEntry
{
    uint32_t key;
    Listener* value;
    ListenerEntry* next;
};

struct ListenerIterator
{
    ListenerEntry* entry;

    ListenerIterator(ListenerEntry* e) : entry(e) {}
};

struct ListenerMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ListenerEntry* sentinel;
    ListenerEntry storage[8];
    ListenerEntry* entries;

    ListenerIterator Find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        ListenerEntry* found = 0;
        if (entries) {
            ListenerEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return ListenerIterator(found);
    }
};

struct ListenerManager
{
    uint64_t unk00;
    ListenerMap listeners;
};

ListenerManager* BSTSingletonImplicit_QInstance();

struct SubjectHolder
{
    uint8_t unk00[0x30];
    Subject* subject;

    void BGSMusicTrackFormWrapper_ClearData();
};

// Tells the listener registered for the held subject's id that it is released, then forgets the subject.
void SubjectHolder::BGSMusicTrackFormWrapper_ClearData()
{
    if (subject) {
        uint32_t id = subject->GetID();
        Subject* released = subject;
        ListenerManager* manager = BSTSingletonImplicit_QInstance();
        ListenerIterator it = manager->listeners.Find(id);
        if (it.entry && it.entry->value)
            it.entry->value->OnRelease(released);
        subject = 0;
    }
}
}   // namespace f4m_1404baa10

// @f4 0x1404baad0
// BGSMusicTrackFormWrapper::DoUpdate   bgsmusictrackformwrapper.cpp:117
namespace f4m_1404baae0 {
// BGSMusicTrackFormWrapper_DoUpdate: calls virtual function 1 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404baae0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_1404baae0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404baae0* inner;  // 10

    void BGSMusicTrackFormWrapper_DoUpdate();
};

void Object_1404baae0::BGSMusicTrackFormWrapper_DoUpdate()
{
    inner->Unk01();
}
}   // namespace f4m_1404baae0

// @f4 0x1404baaf0
// BGSMusicTrackFormWrapper::DoPlay   bgsmusictrackformwrapper.cpp:123
namespace f4m_1404bab00 {
// BGSMusicTrackFormWrapper_DoPlay: calls virtual function 2 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404bab00 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_1404bab00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404bab00* inner;  // 10

    void BGSMusicTrackFormWrapper_DoPlay();
};

void Object_1404bab00::BGSMusicTrackFormWrapper_DoPlay()
{
    inner->Unk02();
}
}   // namespace f4m_1404bab00

// @f4 0x1404bab10
// BGSMusicTrackFormWrapper::DoPause   bgsmusictrackformwrapper.cpp:129
namespace f4m_1404bab20 {
// BGSMusicTrackFormWrapper_DoPause: calls virtual function 3 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404bab20 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();  // 18
};

struct Object_1404bab20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404bab20* inner;  // 10

    void BGSMusicTrackFormWrapper_DoPause();
};

void Object_1404bab20::BGSMusicTrackFormWrapper_DoPause()
{
    inner->Unk03();
}
}   // namespace f4m_1404bab20

// @f4 0x1404bab30
// BGSMusicTrackFormWrapper::DoFinish   bgsmusictrackformwrapper.cpp:135
namespace f4m_1404bab40 {
// BGSMusicTrackFormWrapper_DoFinish: calls virtual function 4 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404bab40 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct Object_1404bab40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404bab40* inner;  // 10

    void BGSMusicTrackFormWrapper_DoFinish();
};

void Object_1404bab40::BGSMusicTrackFormWrapper_DoFinish()
{
    inner->Unk04();
}
}   // namespace f4m_1404bab40

// @f4 0x1404bab50
// BGSMusicTrackFormWrapper::GetDurationImpl   bgsmusictrackformwrapper.cpp:141
namespace f4m_1404bab60 {
// BGSMusicTrackFormWrapper_GetDurationImpl: calls virtual function 5 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404bab60 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct Object_1404bab60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404bab60* inner;  // 10

    void BGSMusicTrackFormWrapper_GetDurationImpl();
};

void Object_1404bab60::BGSMusicTrackFormWrapper_GetDurationImpl()
{
    inner->Unk05();
}
}   // namespace f4m_1404bab60

// @f4 0x1404bab70
// BGSMusicTrackFormWrapper::GetType   bgsmusictrackformwrapper.cpp:147
namespace f4m_1404bab80 {
// BGSMusicTrackFormWrapper_GetType: calls virtual function 6 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404bab80 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object_1404bab80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404bab80* inner;  // 10

    void BGSMusicTrackFormWrapper_GetType();
};

void Object_1404bab80::BGSMusicTrackFormWrapper_GetType()
{
    inner->Unk06();
}
}   // namespace f4m_1404bab80

// @f4 0x1404bab90
// BGSMusicTrackFormWrapper::TestCanPlay   bgsmusictrackformwrapper.cpp:153
namespace f4m_1404baba0 {
// BGSMusicTrackFormWrapper_TestCanPlay: calls virtual function 7 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404baba0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();  // 38
};

struct Object_1404baba0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404baba0* inner;  // 10

    void BGSMusicTrackFormWrapper_TestCanPlay();
};

void Object_1404baba0::BGSMusicTrackFormWrapper_TestCanPlay()
{
    inner->Unk07();
}
}   // namespace f4m_1404baba0

// @f4 0x1404babb0
// BGSMusicTrackFormWrapper::GetMusicStatus   bgsmusictrackformwrapper.cpp:159
namespace f4m_1404babc0 {
// BGSMusicTrackFormWrapper_GetMusicStatus: calls virtual function 8 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404babc0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();  // 40
};

struct Object_1404babc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404babc0* inner;  // 10

    void BGSMusicTrackFormWrapper_GetMusicStatus();
};

void Object_1404babc0::BGSMusicTrackFormWrapper_GetMusicStatus()
{
    inner->Unk08();
}
}   // namespace f4m_1404babc0

// @f4 0x1404babd0
// BGSMusicTrackFormWrapper::DoSetDuckingAttenuation   bgsmusictrackformwrapper.cpp:165
namespace f4m_1404babe0 {
// BGSMusicTrackFormWrapper_DoSetDuckingAttenuation: calls virtual function 9 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404babe0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();  // 48
};

struct Object_1404babe0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404babe0* inner;  // 10

    void BGSMusicTrackFormWrapper_DoSetDuckingAttenuation();
};

void Object_1404babe0::BGSMusicTrackFormWrapper_DoSetDuckingAttenuation()
{
    inner->Unk09();
}
}   // namespace f4m_1404babe0

// @f4 0x1404babf0
// BGSMusicTrackFormWrapper::DoClearDucking   bgsmusictrackformwrapper.cpp:171
namespace f4m_1404bac00 {
// BGSMusicTrackFormWrapper_DoClearDucking: calls virtual function 10 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404bac00 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();  // 50
};

struct Object_1404bac00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404bac00* inner;  // 10

    void BGSMusicTrackFormWrapper_DoClearDucking();
};

void Object_1404bac00::BGSMusicTrackFormWrapper_DoClearDucking()
{
    inner->Unk0A();
}
}   // namespace f4m_1404bac00

// @f4 0x1404bac00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIMusicTrack> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:342
namespace f4m_1404bac10 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1404bac10

// @f4 0x1404bac70
// ConcreteFormFactory<BGSMusicTrackFormWrapper,120>::ConcreteFormFactory<BGSMusicTrackFormWrapper,120>   tesform.h:206
namespace f4m_1404bac80 {
class TESForm;
class BGSMusicTrackFormWrapper;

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
ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(120, this);
}
}   // namespace f4m_1404bac80

// @f4 0x1404bace0
// ConcreteFormFactory<BGSMusicTrackFormWrapper,120>::~ConcreteFormFactory<BGSMusicTrackFormWrapper,120>   tesform.h:207
namespace f4m_1404bacf0 {
class TESForm;
class BGSMusicTrackFormWrapper;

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
ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(120);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1404bacf0

// @f4 0x1404bad50
// ConcreteFormFactory<BGSMusicTrackFormWrapper,120>::`scalar deleting destructor'
namespace f4m_1404bad60 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSMusicTrackFormWrapper (form type 0x78).
struct BGSMusicTrackFormWrapperFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c91488; // ConcreteFormFactory<BGSMusicTrackFormWrapper, 120> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSMusicTrackFormWrapperFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMusicTrackFormWrapper,120> (scalar deleting destructor)
BGSMusicTrackFormWrapperFormFactory* BGSMusicTrackFormWrapperFormFactory_DeletingDestructor(BGSMusicTrackFormWrapperFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c91488;
    IFormFactory_UnregisterFormFactory(0x78);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1404bad60

// @f4 0x1404badc0
// ConcreteObjectFormFactory<BGSMusicTrackFormWrapper,120,77,8>::`scalar deleting destructor'
namespace f4m_1404badd0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void IFormFactory_dtor(void* factory);
void IFormFactory_UnregisterFormFactory(uint8_t formType);

class BGSMusicTrackFormWrapper;

template<class Form, uint32_t FormType>
struct ConcreteFormFactory
{
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }

    virtual Form* Create();
};

struct MusicTrackFactory : ConcreteFormFactory<BGSMusicTrackFormWrapper, 0x78>
{
    MusicTrackFactory* ConcreteObjectFormFactory_scalar_deleting_destructor(uint32_t flags);
};

MusicTrackFactory* MusicTrackFactory::ConcreteObjectFormFactory_scalar_deleting_destructor(uint32_t flags)
{
    this->ConcreteFormFactory::~ConcreteFormFactory();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1404badd0

// @f4 0x1404bae30
// BGSMusicTrackFormWrapper::`scalar deleting destructor'
namespace f4m_1404bae40 {
extern "C" void* DAT_142c911c8;
extern "C" void* DAT_142c91428;
extern "C" void* DAT_142c910f8;
extern "C" void BGSMusicTrackFormWrapper_ClearData(void* self);
extern "C" void TESForm_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct BGSMusicTrackFormWrapper_1404bae40 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* vtable20;
};

extern "C" void* BGSMusicTrackFormWrapper_scalar_deleting_destructor(BGSMusicTrackFormWrapper_1404bae40* self, int flags)
{
    self->vtable = &DAT_142c911c8;
    self->vtable20 = &DAT_142c91428;
    BGSMusicTrackFormWrapper_ClearData(self);
    self->vtable20 = &DAT_142c910f8;
    TESForm_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1404bae40

// @f4 0x1404baee0
// BSTCreateFactoryManager<unsigned int,BSIMusicTrack,8>::Create   bstcreatefactory.h:79
namespace f4m_1404baef0 {
class BSFixedString;
class FactoryManager_1404baef0;

class FactoryCreator_1404baef0
{
public:
    virtual ~FactoryCreator_1404baef0();
    virtual void* Create();
};

FactoryManager_1404baef0* BSTSingletonImplicit_QInstance();
FactoryCreator_1404baef0* BSTFactoryManager_GetFactory(FactoryManager_1404baef0* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1404baef0(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1404baef0* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1404baef0

// @f4 0x1404bafa0
// BSTCreateFactoryManager<unsigned int,BSIMusicTrack,8>::Destroy   bstcreatefactory.h:92
namespace f4m_1404bafb0 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void* BSTFactoryManager_GetFactory(void* self, void* key);

extern "C" void BSTCreateFactoryManager_Destroy(void* self, void* arg)
{
    void* ctx = BSTSingletonImplicit_QInstance();
    void* obj = BSTFactoryManager_GetFactory(ctx, self);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, void*);
        Func func = reinterpret_cast<Func>(vtable[2]);
        func(obj, arg);
    }
}
}   // namespace f4m_1404bafb0

// @f4 0x1404baff0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIMusicTrack> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:301
namespace f4m_1404bb000 {
// A node stored in one of the table's hash buckets.
struct HashNode
{
    uint32_t key;      // +0x00
    uint32_t field04;  // +0x04
    uint64_t field08;  // +0x08
    HashNode* next;    // +0x10
};

// The header of the chained hash table.
struct HashTable
{
    uint32_t field00;  // +0x00
    uint32_t count;    // +0x04
    uint64_t field08;  // +0x08
    HashNode* end;     // +0x10

    HashNode* BSTScatterTableKernel_GetAt_2(HashNode* buckets, uint32_t hash, uint32_t* key);
};

// Looks up a node by key in the bucket selected by the hash, stopping at the
// table's end sentinel.  Returns the matching node, or null.
HashNode* HashTable::BSTScatterTableKernel_GetAt_2(HashNode* buckets, uint32_t hash, uint32_t* key)
{
    HashNode* found = nullptr;
    if (!buckets)
        goto done;

    HashNode* node = &buckets[(this->count - 1) & hash];
    if (!node)
        goto done;
    if (!node->next)
        goto done;

    uint32_t wanted = *key;
    do
    {
        if (node->key == wanted)
        {
            found = node;
            break;
        }
        node = node->next;
        if (!node)
            goto done;
    } while (node != this->end);

done:
    return found;
}
}   // namespace f4m_1404bb000

// @f4 0x1404bb050
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIMusicTrack> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:1133
namespace f4m_1404bb060 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    HashEntry* sentinel;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    HashEntry* entries;

    bool BSTScatterTableBase_GetAtImpl(const uint32_t& key, void*& value) const;
};

bool HashTable::BSTScatterTableBase_GetAtImpl(const uint32_t& key, void*& value) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool ok = found != 0;
    if (ok)
        value = found->value;
    return ok;
}
}   // namespace f4m_1404bb060

// @f4 0x1404bb100
// BSTFactoryManager<unsigned int,IBSTCreator<BSIMusicTrack>,8,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_1404bb110 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_1404bb110 { uint32_t key; void* value; Entry_1404bb110* next; };

struct Table_1404bb110 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1404bb110* sentinel;
    uint8_t pad18[0xc0];
    Entry_1404bb110* entries;

    __forceinline Entry_1404bb110* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1404bb110* result = 0;
        if (entries) {
            Entry_1404bb110* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1404bb110 {
    uint8_t pad0[0x8];
    Table_1404bb110 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1404bb110(Owner_1404bb110* table, const uint32_t& key)
{
    void* value = 0;
    Entry_1404bb110* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1404bb110

// @f4 0x1404bb190
// ConcreteFormFactory<BGSMusicTrackFormWrapper,120>::GetFormID   tesform.h:219
namespace f4m_1404bb1a0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMusicTrackFormWrapper factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMusicTrackFormWrapperFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x78);
}
}   // namespace f4m_1404bb1a0

// @f4 0x1404bb1a0
// ConcreteFormFactory<BGSMusicTrackFormWrapper,120>::GetFormName   tesform.h:215
namespace f4m_1404bb1b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404bb1b0

// @f4 0x1404bb1b0
// ConcreteObjectFormFactory<BGSMusicTrackFormWrapper,120,77,8>::GetObjectCategory   tesform.h:235
namespace f4m_1404bb1c0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMusicTrackFormWrapper factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMusicTrackFormWrapperFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1404bb1c0

// @f4 0x1404bb1c0
// ConcreteObjectFormFactory<BGSMusicTrackFormWrapper,120,77,8>::GetObjectName   tesform.h:233
namespace f4m_1404bb1d0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404bb1d0

// @f4 0x1404bb1d0
// ConcreteObjectFormFactory<BGSMusicTrackFormWrapper,120,77,8>::GetObjectType   tesform.h:234
namespace f4m_1404bb1e0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSMusicTrackFormWrapper factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSMusicTrackFormWrapperFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x4d);
}
}   // namespace f4m_1404bb1e0

// @f4 0x1404bb1e0
// BSIMusicTrack::GetTrackType   bsimusictrack.h:59
namespace f4m_1404bb1f0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
};


void BSIMusicTrack_GetTrackType(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s6();
    return;
}
}   // namespace f4m_1404bb1f0

// @f4 0x1404bb1f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIMusicTrack> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:215
namespace f4m_1404bb200 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1404bb200

// @f4 0x1429d0620
// `anonymous namespace'::`dynamic initializer for 'sMusicTrackFactory''   bgsmusictrackformwrapper.cpp:19
namespace f4m_1429d0630 {
// Form-factory registration for BGSMusicTrackFormWrapper (form id 0x78).
// src: RTTI (ConcreteObjectFormFactory<BGSMusicTrackFormWrapper,...> vtable in the image).

extern "C" {
    extern void* sMusicTrackFactory_f;   // registration slot (holds a factory vtable pointer)
    extern unsigned char DAT_142c914d8;   // ConcreteObjectFormFactory<BGSMusicTrackFormWrapper,...> vtable
    void IFormFactory_RegisterFormFactory(unsigned char, void*);
    void destroy_sMusicTrackFactory();
    void atexit_f(void*);
}

void init_sMusicTrackFactory()
{
    IFormFactory_RegisterFormFactory(0x78, &sMusicTrackFactory_f);
    sMusicTrackFactory_f = (void*)&DAT_142c914d8;
    return atexit_f((void*)&destroy_sMusicTrackFactory);
}
}   // namespace f4m_1429d0630

// @f4 0x142b6be10
// `anonymous namespace'::`dynamic atexit destructor for 'sMusicTrackFactory''
namespace f4m_142b6be20 {
// Registers the BGSMusicTrackFormWrapper form factory with the form factory registry.
void destroy_sMusicTrackFactory();

extern void* sMusicTrackFactory_f;   // current form factory being registered
extern char  DAT_142c91488;   // ConcreteFormFactory<BGSMusicTrackFormWrapper> vtable
extern void IFormFactory_UnregisterFormFactory(unsigned char a);
extern void IFormFactory_dtor(void* a);

void destroy_sMusicTrackFactory()
{
    sMusicTrackFactory_f = &DAT_142c91488;
    IFormFactory_UnregisterFormFactory(0x78u);
    IFormFactory_dtor(&sMusicTrackFactory_f);
}
}   // namespace f4m_142b6be20
