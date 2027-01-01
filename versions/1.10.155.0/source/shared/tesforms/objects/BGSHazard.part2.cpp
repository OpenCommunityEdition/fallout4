#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Setting.h"

// @f4 0x1402ef390
// TESFile::GetChunkDataStructStream<BGSHazardData>   tesfile.h:638
namespace f4m_1402ef3a0 {
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer_1402ef3a0
{
    VersionedBuffer_1402ef3a0(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

struct SaveSource_1402ef3a0
{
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint16_t version;    // 2B0
    uint16_t unk2B2;
    uint32_t unk2B4;
    uint32_t dataSize;   // 2B8
};

bool TESFile_GetChunkData(SaveSource_1402ef3a0* a_source, void* a_data, uint32_t a_size);
void BGSHazardData_LoadFrom(void* a_target, VersionedBuffer_1402ef3a0* a_buffer);

bool TESFile_GetChunkDataStructStream(SaveSource_1402ef3a0* a_source, void* a_target)
{
    VersionedBuffer_1402ef3a0 buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        BGSHazardData_LoadFrom(a_target, &buffer);
    }
    return result;
}
}   // namespace f4m_1402ef3a0

// @f4 0x1402ef440
// ConcreteObjectFormFactory<BGSHazard,52,92,6>::ConcreteObjectFormFactory<BGSHazard,52,92,6>   tesform.h:231
namespace f4m_1402ef450 {
// The constructor of ConcreteObjectFormFactory<BGSHazard, 52, 92, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 52 (0x34); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSHazard;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402ef450 {
public:
    IFormFactory_1402ef450(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402ef450();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1402ef450* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402ef450 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402ef450(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSHazard, 52, 92, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1402ef450

// @f4 0x1402ef4e0
// ConcreteObjectFormFactory<BGSHazard,52,92,6>::~ConcreteObjectFormFactory<BGSHazard,52,92,6>
namespace f4m_1402ef4f0 {
// The destructor of ConcreteFormFactory<BGSHazard, 52>: clears the factory slot of form type 52 (0x34), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1402ef4f0 {
public:
    virtual ~FormFactoryBase_1402ef4f0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSHazard;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1402ef4f0 {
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

template void ConcreteFormFactory<BGSHazard, 52>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_1402ef4f0

// @f4 0x1429c1700
// `dynamic initializer for 'fHazardMinimumSpawnInterval''   bgshazard.cpp:66
namespace f4m_1429c1710 {
// src: PC_PDB_2019 0x1429c1710: fHazardMinimumSpawnInterval. One definition, two functions: its dynamic initializer 0x1429c1710 and its atexit
// destructor 0x142b62ca0.
SettingT<GameSettingCollection> fHazardMinimumSpawnInterval("fHazardMinimumSpawnInterval", 0.1f);
}   // namespace f4m_1429c1710

// @f4 0x142b62c50
// `dynamic atexit destructor for 'fHazardDefaultTargetInterval''
namespace f4m_142b62c60 {
// src: PC_PDB_2019 0x1429c16a0: fHazardDefaultTargetInterval. One definition, two functions: its dynamic initializer 0x1429c16a0 and its atexit
// destructor 0x142b62c60.
SettingT<GameSettingCollection> fHazardDefaultTargetInterval("fHazardDefaultTargetInterval", 0.25f);
}   // namespace f4m_142b62c60

// @f4 0x142b62c90
// `dynamic atexit destructor for 'fHazardMinimumSpawnInterval''
namespace f4m_142b62ca0 {
// src: PC_PDB_2019 0x1429c1710: fHazardMinimumSpawnInterval. One definition, two functions: its dynamic initializer 0x1429c1710 and its atexit
// destructor 0x142b62ca0.
SettingT<GameSettingCollection> fHazardMinimumSpawnInterval("fHazardMinimumSpawnInterval", 0.1f);
}   // namespace f4m_142b62ca0

// @f4 0x142b62cd0
// `anonymous namespace'::`dynamic atexit destructor for 'sHazardFactory''
namespace f4m_142b62ce0 {
// Destroys the global ConcreteFormFactory<BGSHazard, 52>: clears the factory slot of form type 52 (0x34), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62ce0 {
public:
    virtual ~FormFactoryBase_142b62ce0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSHazard;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62ce0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSHazard (form type 52).
extern ConcreteFormFactory<BGSHazard, 52> sHazardFactory_f;

// Destroys the global factory at shutdown.
void destroy_sHazardFactory()
{
    sHazardFactory_f.ConcreteFormFactory<BGSHazard, 52>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62ce0
