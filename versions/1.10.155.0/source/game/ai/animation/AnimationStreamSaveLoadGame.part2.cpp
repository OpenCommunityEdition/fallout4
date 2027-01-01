#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <cstdint>
#include <string.h>
#include <new>

// @f4 0x140f8fae0
// AnimationStreamLoadGame::ReadImpl   animationstreamsaveloadgame.cpp:108
namespace f4m_140f8faf0 {
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* out, uint32_t size, uint32_t elemSize);
};

namespace BSResource {
    struct FileID {
        uint32_t file;
        uint32_t ext;
        FileID() {}
        FileID(uint32_t a, uint32_t b);
    };
    struct ID : public FileID {
        uint32_t dir;
        ID(uint32_t f, uint32_t e, uint32_t d) : FileID(f, e), dir(d) {}
        void SetFile(FileID fid) {
            file = fid.file;
            ext = fid.ext;
        }
    };
}

struct Loader {
    uint64_t pad00;
    BGSLoadGameBuffer* buf;
};

bool AnimationStreamLoadGame_ReadImpl_8(Loader* self, BSResource::ID* out) {
    uint32_t dir;
    uint32_t file;
    uint32_t ext;
    self->buf->LoadDataEndian(&dir, 4, 4);
    self->buf->LoadDataEndian(&file, 4, 4);
    self->buf->LoadDataEndian(&ext, 4, 4);
    BSResource::ID id(file, ext, dir);
    uint64_t packed = (static_cast<uint64_t>(id.ext) << 32) | id.file;
    out->dir = id.dir;
    out->file = static_cast<uint32_t>(packed);
    out->ext = static_cast<uint32_t>(packed >> 32);
    return true;
}
}   // namespace f4m_140f8faf0

// @f4 0x140f8fca0
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:164
namespace f4m_140f8fcb0 {
extern "C" {
    void BGSSaveGameBuffer_SaveString(void* param_rcx, void* param_rdx, uint32_t param_r8);
}

uint8_t AnimationStreamSaveGame_WriteImpl(void* param_rcx, void* param_rdx)
{
    void* param_rdx_deref = *(void**)param_rdx;
    void* param_rcx_deref_1 = *(void**)((uint8_t*)param_rcx + 0x8);

    BGSSaveGameBuffer_SaveString(param_rcx_deref_1, param_rdx_deref, 0);

    return 1;
}
}   // namespace f4m_140f8fcb0

// @f4 0x140f8fcc0
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:173
namespace f4m_140f8fcd0 {
struct AnimationSaveBuffer_140f8fcd0 {
    char unknown[8];
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_ExpandBuffer(AnimationSaveBuffer_140f8fcd0* buffer, uint32_t newCapacity);

struct AnimationStreamSaveGame {
    char unknown[8];
    AnimationSaveBuffer_140f8fcd0* buffer;

    bool AnimationStreamSaveGame_WriteImpl_2(const uint64_t& value);
};

bool AnimationStreamSaveGame::AnimationStreamSaveGame_WriteImpl_2(const uint64_t& value)
{
    AnimationSaveBuffer_140f8fcd0* writer = buffer;
    const uint64_t savedValue = value;
    const uint32_t newSize = writer->size + sizeof(savedValue);
    if (newSize > writer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    }
    memcpy(writer->data + writer->size, &savedValue, sizeof(savedValue));
    writer->size = newSize;
    return true;
}
}   // namespace f4m_140f8fcd0

// @f4 0x140f8fe20
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:208
namespace f4m_140f8fe30 {
struct AnimationSaveBuffer_140f8fe30 {
    char unknown[8];
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_ExpandBuffer(AnimationSaveBuffer_140f8fe30* buffer, uint32_t newCapacity);

struct AnimationStreamSaveGame {
    char unknown[8];
    AnimationSaveBuffer_140f8fe30* buffer;

    bool AnimationStreamSaveGame_WriteImpl_6(const uint16_t& value);
};

bool AnimationStreamSaveGame::AnimationStreamSaveGame_WriteImpl_6(const uint16_t& value)
{
    AnimationSaveBuffer_140f8fe30* writer = buffer;
    const uint16_t savedValue = value;
    const uint32_t newSize = writer->size + sizeof(savedValue);
    if (newSize > writer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    }
    memcpy(writer->data + writer->size, &savedValue, sizeof(savedValue));
    writer->size = newSize;
    return true;
}
}   // namespace f4m_140f8fe30

// @f4 0x140f8ff80
// AnimationStreamSaveGame::WriteImpl   animationstreamsaveloadgame.cpp:241
namespace f4m_140f8ff90 {
namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;   // name guessed: file name hash
        unsigned int uiExt;    // name guessed: extension
    };

    struct ID : public FileID
    {
        unsigned int uiDir;
    };
}

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const unsigned* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            unsigned uiValue = *apValues;
            unsigned uiEnd = uiPosition + sizeof(uiValue);
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned*>(pBuffer + uiPosition) = uiValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, sizeof(unsigned), auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite();
};

class AnimationStreamSaveGame : public IAnimationStreamWrite
{
private:
    virtual bool WriteImpl(const BSResource::ID& arResourceID);

    BGSSaveGameBuffer* apSaveGameBuffer;
};

// src: PC_PDB_2019 0x140f8ff90
bool AnimationStreamSaveGame::WriteImpl(const BSResource::ID& arResourceID)
{
    unsigned int uitemp = arResourceID.uiDir;
    apSaveGameBuffer->SaveData(&uitemp, 1, 4);
    uitemp = arResourceID.uiFile;
    apSaveGameBuffer->SaveData(&uitemp, 1, 4);
    uitemp = arResourceID.uiExt;
    apSaveGameBuffer->SaveData(&uitemp, 1, 4);
    return true;
}
}   // namespace f4m_140f8ff90
