#include "f4_common.h"
#include <intrin.h>

// @f4 0x14048e460
// TESFile::GetChunkDataStructStream<TESWeather::WeatherSound>   tesfile.h:638
namespace f4m_14048e470 {
class BGSSoundDescriptorForm;

namespace BSStreamer {
class ScrapAllocator {
protected:
    void Allocate();
    void Free();

public:
    void* pBuffer;      // 0x00
    uint32_t uiSize;    // 0x08
};
}

// Scrap buffer holding one chunk, read back byte by byte.
class ChunkStream : public BSStreamer::ScrapAllocator {
public:
    ChunkStream(uint32_t auiSize, const uint16_t& arVersion)
    {
        uiSize = auiSize;
        Allocate();
        pCursor = static_cast<const char*>(pBuffer);
        usVersion = arVersion;
    }
    ~ChunkStream() { Free(); }

    template <class T>
    void Read(T& arValue)
    {
        char* dest = reinterpret_cast<char*>(&arValue);
        for (uint32_t i = 0; i < sizeof(T); ++i)
            dest[i] = *pCursor++;
    }

    const char* pCursor;    // 0x10
    uint16_t usVersion;     // 0x18
};

class TESWeather {
public:
    enum SoundType {
        ST_DEFAULT = 0
    };

    struct WeatherSound {
        BGSSoundDescriptorForm* pSoundForm;     // 0x00
        SoundType eType;                        // 0x08
    };
};

struct FORM {
    uint32_t form;          // 0x00
    uint32_t length;        // 0x04
    uint32_t flags;         // 0x08
    uint32_t formID;        // 0x0c
    uint32_t versionControl;// 0x10
    uint16_t formVersion;   // 0x14
    uint16_t vcVersion;     // 0x16
};

class TESFile {
public:
    bool GetChunkData(void* apData, uint32_t auiMaxSize);

    template <class T>
    bool GetChunkDataStructStream(T& aStruct);

    uint8_t unk000[0x29c];
    FORM m_currentform;             // 0x29c
    uint32_t m_currentchunkID;      // 0x2b4
    uint32_t m_actualChunkSize;     // 0x2b8
};

// src: PC_PDB_2019 0x14048e470
template <>
bool TESFile::GetChunkDataStructStream<TESWeather::WeatherSound>(TESWeather::WeatherSound& aStruct)
{
    ChunkStream buffer(m_actualChunkSize, m_currentform.formVersion);
    bool result = GetChunkData(buffer.pBuffer, buffer.uiSize);
    if (result) {
        uint32_t formID = 0;
        buffer.Read(formID);
        buffer.Read(aStruct.eType);
        aStruct.pSoundForm = reinterpret_cast<BGSSoundDescriptorForm*>(static_cast<uintptr_t>(formID));
    }
    return result;
}
}   // namespace f4m_14048e470

// @f4 0x14048eaf0
// ImageSpaceLUTData::~ImageSpaceLUTData
namespace f4m_14048eb00 {
class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

namespace BSGraphics
{
struct Texture;
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class NiTexture : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class ImageSpaceLUTData
{
public:
    ~ImageSpaceLUTData();

    BSFixedString pFilenameA[4];
    float fWeightA[4];
    NiPointer<NiTexture> spTextureA[4];
    BSGraphics::Texture* pTextureA[4];
};

// src: PC_PDB_2019 0x14048eb00
ImageSpaceLUTData::~ImageSpaceLUTData()
{
}
}   // namespace f4m_14048eb00
