#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x140373010
// BGSEncounterZone::CreateNoZone   bgsencounterzone.cpp:264
namespace f4m_140373020 {
class TESForm;
struct TESFormVtbl {
    void* pad00[59];
    bool (*SetFormEditorID)(TESForm*, const char*);
    void* pad1e0[5];
    void (*SetFormID)(TESForm*, unsigned, bool);
};

class TESForm {
public:
    TESForm();
    virtual ~TESForm();
    const TESFormVtbl* Methods() const { return *reinterpret_cast<const TESFormVtbl* const*>(this); }
    uint8_t pad08[0x12];
    uint8_t cFormType;
    uint8_t pad1b[5];
};

struct ENCOUNTER_ZONE_DATA {
    ENCOUNTER_ZONE_DATA() : pZoneOwner(0), pLocation(0), iOwnerRank(0), cMinLevel(0), cFlags(0), cMaxLevel(0) {}
    TESForm* pZoneOwner;
    TESForm* pLocation;
    int8_t iOwnerRank;
    uint8_t cMinLevel, cFlags, cMaxLevel;
};

struct ENCOUNTER_ZONE_GAME_DATA {
    unsigned iDetachTime, iAttachTime, iResetTime;
    uint16_t sZoneLevel;
};

extern const char DAT_142c82c80[];
class BGSEncounterZone : public TESForm {
public:
    static void CreateNoZone();
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    virtual ~BGSEncounterZone();
    BGSEncounterZone() {
        cFormType = 0x6a;
        memset(&Data, 0, sizeof(Data));
        memset(&GameData, 0, sizeof(GameData));
    }
    ENCOUNTER_ZONE_DATA Data;
    ENCOUNTER_ZONE_GAME_DATA GameData;
};

class TESDataHandler {
public:
    bool AddFormToDataHandler(TESForm*);
};
extern TESDataHandler* DAT_1458cf080;
extern BGSEncounterZone* BGSEncounterZone_pNoZone;

// src: PC_PDB_2019 0x140373020
void BGSEncounterZone::CreateNoZone()
{
    if (!BGSEncounterZone_pNoZone) {
        BGSEncounterZone_pNoZone = new BGSEncounterZone;
        BGSEncounterZone_pNoZone->Methods()->SetFormID(BGSEncounterZone_pNoZone, 0x1e, true);
        BGSEncounterZone_pNoZone->Methods()->SetFormEditorID(BGSEncounterZone_pNoZone, DAT_142c82c80);
        DAT_1458cf080->AddFormToDataHandler(BGSEncounterZone_pNoZone);
    }
}
}   // namespace f4m_140373020

// @f4 0x1403733b0
// TESFile::GetChunkDataStructStream<ENCOUNTER_ZONE_DATA>   tesfile.h:638
namespace f4m_1403733c0 {
struct ScrapBuffer
{
    void* data;
    uint32_t size;
    const uint8_t* cursor;
    uint16_t version;

    explicit ScrapBuffer(uint32_t a_size) : size(a_size) { BSStreamer_ScrapAllocator_Allocate(); }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    template <class T>
    void Read(T& a_value)
    {
        uint8_t* dst = reinterpret_cast<uint8_t*>(&a_value);
        for (uint32_t i = 0; i < sizeof(T); ++i) {
            dst[i] = *cursor;
            ++cursor;
        }
    }
};

struct SavedRecord
{
    uint64_t first;
    uint64_t second;
    uint32_t third;
};

struct RecordOwner
{
    bool TESFile_GetChunkData(void* a_data, uint32_t a_size);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint16_t version;
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t dataSize;
};

bool TESFile_GetChunkDataStructStream(RecordOwner* a_owner, SavedRecord* a_out)
{
    ScrapBuffer buffer(a_owner->dataSize);
    buffer.cursor = static_cast<const uint8_t*>(buffer.data);
    buffer.version = a_owner->version;
    const bool result = a_owner->TESFile_GetChunkData(buffer.data, buffer.size);
    if (result) {
        uint32_t first = 0;
        uint32_t second = 0;
        buffer.Read(first);
        buffer.Read(second);
        buffer.Read(a_out->third);
        a_out->first = first;
        a_out->second = second;
    }
    return result;
}
}   // namespace f4m_1403733c0

// @f4 0x1403735c0
// ConcreteObjectFormFactory<BGSEncounterZone,106,61,7>::ConcreteObjectFormFactory<BGSEncounterZone,106,61,7>   tesform.h:231
namespace f4m_1403735d0 {
// The constructor of ConcreteObjectFormFactory<BGSEncounterZone, 106, 61, 7>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 106 (0x6a); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSEncounterZone;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1403735d0 {
public:
    IFormFactory_1403735d0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1403735d0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1403735d0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1403735d0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1403735d0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSEncounterZone, 106, 61, 7>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1403735d0

// @f4 0x140373610
// ConcreteFormFactory<BGSEncounterZone,106>::~ConcreteFormFactory<BGSEncounterZone,106>   tesform.h:207
namespace f4m_140373620 {
// The destructor of ConcreteFormFactory<BGSEncounterZone, 106>: clears the factory slot of form type 106 (0x6a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140373620 {
public:
    virtual ~FormFactoryBase_140373620() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSEncounterZone;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140373620 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

template ConcreteFormFactory<BGSEncounterZone, 106>::~ConcreteFormFactory();
}   // namespace f4m_140373620

// @f4 0x140373640
// ConcreteObjectFormFactory<BGSEncounterZone,106,61,7>::~ConcreteObjectFormFactory<BGSEncounterZone,106,61,7>
namespace f4m_140373650 {
// The destructor of ConcreteFormFactory<BGSEncounterZone, 106>: clears the factory slot of form type 106 (0x6a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140373650 {
public:
    virtual ~FormFactoryBase_140373650() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSEncounterZone;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140373650 {
public:
    void ConcreteObjectFormFactory_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSEncounterZone, 106>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_140373650

// @f4 0x1429ca9a0
// `dynamic initializer for 'fLevelScalingMult''   bgsencounterzone.cpp:38
namespace f4m_1429ca9b0 {
// src: PC_PDB_2019 0x1429ca9b0: fLevelScalingMult. One definition, two functions: its dynamic initializer 0x1429ca9b0 and its atexit
// destructor 0x142b67f90.
SettingT<GameSettingCollection> fLevelScalingMult("fLevelScalingMult", 0.6f);
}   // namespace f4m_1429ca9b0

// @f4 0x142b67f80
// `dynamic atexit destructor for 'fLevelScalingMult''
namespace f4m_142b67f90 {
// src: PC_PDB_2019 0x1429ca9b0: fLevelScalingMult. One definition, two functions: its dynamic initializer 0x1429ca9b0 and its atexit
// destructor 0x142b67f90.
SettingT<GameSettingCollection> fLevelScalingMult("fLevelScalingMult", 0.6f);
}   // namespace f4m_142b67f90

// @f4 0x142b67fc0
// `anonymous namespace'::`dynamic atexit destructor for 'sEncounterZoneFactory''
namespace f4m_142b67fd0 {
// Destroys the global ConcreteFormFactory<BGSEncounterZone, 106>: clears the factory slot of form type 106 (0x6a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b67fd0 {
public:
    virtual ~FormFactoryBase_142b67fd0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSEncounterZone;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b67fd0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSEncounterZone (form type 106).
extern ConcreteFormFactory<BGSEncounterZone, 106> sEncounterZoneFactory_f;

// Destroys the global factory at shutdown.
void destroy_sEncounterZoneFactory()
{
    sEncounterZoneFactory_f.ConcreteFormFactory<BGSEncounterZone, 106>::~ConcreteFormFactory();
}
}   // namespace f4m_142b67fd0
