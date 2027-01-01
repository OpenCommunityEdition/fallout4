#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "Setting.h"

// @f4 0x14038dc00
// TESFile::GetChunkDataStructStream<BGSReferenceEffect::Data>   tesfile.h:638
namespace f4m_14038dc10 {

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

struct SavedRecord_14038dc10
{
    uint64_t first;
    uint64_t second;
    uint32_t third;
};

struct RecordOwner_14038dc10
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

bool TESFile_GetChunkDataStructStream(RecordOwner_14038dc10* a_owner, SavedRecord_14038dc10* a_out)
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


}   // namespace f4m_14038dc10

// @f4 0x142b685b0
// `anonymous namespace'::`dynamic atexit destructor for 'sRefEffectFactory''
namespace f4m_142b685c0 {
// Destroys the global ConcreteFormFactory<BGSReferenceEffect, 60>: clears the factory slot of form type 60 (0x3c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b685c0 {
public:
    virtual ~FormFactoryBase_142b685c0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSReferenceEffect;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b685c0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSReferenceEffect (form type 60).
extern ConcreteFormFactory<BGSReferenceEffect, 60> sRefEffectFactory_f;

// Destroys the global factory at shutdown.
void destroy_sRefEffectFactory()
{
    sRefEffectFactory_f.ConcreteFormFactory<BGSReferenceEffect, 60>::~ConcreteFormFactory();
}
}   // namespace f4m_142b685c0
