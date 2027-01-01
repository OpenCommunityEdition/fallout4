#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c73af0
// NiPSysGrowFadeModifier::SaveBinary   nipsysgrowfademodifier.cpp:143
namespace f4m_141c73b00 {
class BinaryStream
{
public:
    virtual ~BinaryStream();
    virtual bool IsOpen() const;
    virtual void Seek(int64_t offset);
    virtual uint64_t Tell() const;
    virtual void Flush();
    virtual uint64_t Read(void* data, uint32_t size);
    virtual uint64_t Write(const void* data, uint32_t size);

    uint64_t position;
};

struct StreamHeader
{
    uint32_t version;
    char author[64];
    char processingScript[64];
    char exportScript[64];
    char sourcePath[260];
};

struct ObjectGroup;
struct StreamGroups
{
    uint32_t capacityAndFlags;
    union
    {
        ObjectGroup* inlineGroups[4];
        ObjectGroup** allocation;
    };
    uint32_t size;
};

template<class Value>
struct StreamArray
{
    void* dispatch;
    Value* data;
    uint32_t capacity;
    uint32_t freeIndex;
    uint32_t count;
    uint32_t growth;
};

struct StreamObject;
struct SearchPath;

struct NiStream
{
    void* dispatch;
    StreamHeader header;
    StreamGroups groups;
    uint32_t fileVersion;
    uint32_t userVersion;
    char fileName[260];
    bool saveLittleEndian;
    bool sourceLittleEndian;
    SearchPath* searchPath;
    StreamArray<StreamObject*> objects;
    StreamArray<uint32_t> objectSizes;
    StreamArray<StreamObject*> topLevelObjects;
    StreamArray<const char*> fixedStrings;
    BinaryStream* inputStream;
    BinaryStream* outputStream;

    template<class Field>
    void Write(const Field& field)
    {
        BinaryStream* output = outputStream;
        output->position += output->Write(&field, sizeof(Field));
    }
};

struct ParticleModifier
{
    void* dispatch;
    uint32_t references;
    const char* name;
    uint32_t order;
    void* target;
    bool active;
};

struct GrowFadeModifier : ParticleModifier
{
    float growTime;
    uint16_t growGeneration;
    float fadeTime;
    uint16_t fadeGeneration;
    float baseScale;
};

void NiPSysModifier_SaveBinary(const ParticleModifier* modifier, NiStream* stream);

void NiPSysGrowFadeModifier_SaveBinary(const GrowFadeModifier* modifier, NiStream* stream)
{
    NiPSysModifier_SaveBinary(modifier, stream);
    stream->Write(modifier->growTime);
    stream->Write(modifier->growGeneration);
    stream->Write(modifier->fadeTime);
    stream->Write(modifier->fadeGeneration);
    stream->Write(modifier->baseScale);
}
}   // namespace f4m_141c73b00

// @f4 0x142af37e0
// `dynamic initializer for 'NiPSysGrowFadeModifier::ms_RTTI''   nipsysgrowfademodifier.cpp:20
namespace f4m_142af37f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysGrowFadeModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysGrowFadeModifier type by name.  src: STRING "NiPSysGrowFadeModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysGrowFadeModifier_ms_RTTI, "NiPSysGrowFadeModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af37f0
