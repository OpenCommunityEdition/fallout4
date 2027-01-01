#pragma once
#include "game/gameenums.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/formcomponents/tesformdef.h"

class BGSChangeFlags;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSSaveLoadBufferPointer;
class BGSSaveLoadFile;
class BGSUnloadedFormBuffer;

struct BGSUnloadedFormBufferHeader {
    BGSSaveLoadFormInfo FormInfo;
    unsigned char cVersion;
};

class BGSUnloadedFormBuffer {
public:
    typedef BGSSaveLoadBuffer BufferType;
    typedef BGSSaveLoadBufferPointer BufferPointer;
    BGSUnloadedFormBuffer(const BGSUnloadedFormBuffer &arSrc) { Buffer = arSrc.Buffer; }
    BGSUnloadedFormBuffer() {}
    void Save(BGSSaveLoadFile *apFile, unsigned int aiFormID, BGSChangeFlags aiChangeFlags);
    void Load(BGSSaveLoadFile *apFile);
    void SetBuffer(const BGSSaveLoadBuffer &arBuffer) { Buffer = arBuffer; }
    unsigned int CopyData(char *apBuffer, unsigned int auiSize) const;
    void FillLoadFormBuffer(BGSLoadFormBuffer &arBuffer);
    void Initialize(char *apBuffer, unsigned int auiBufferSize, ENUM_FORM_ID aeFormType, unsigned char aucVersion);
    void Initialize(BGSSaveFormBuffer *apSaveGameBuffer);
    bool CheckBuffer() const;

    ENUM_FORM_ID GetFormType() const {
        return reinterpret_cast<BGSSaveLoadFormInfo *>(BufferPointer(Buffer).QBuffer())->GetFormType();
    }

    SIZE_TYPE GetSizeType() const {
        return reinterpret_cast<BGSSaveLoadFormInfo *>(BufferPointer(Buffer).QBuffer())->GetSizeType();
    }

    unsigned char GetVersion() const { return BufferPointer(Buffer).QBuffer()[sizeof(BGSSaveLoadFormInfo)]; }
    unsigned int GetDataSize() const;
    unsigned int GetUncompressedSize() const;
    unsigned int GetOverhead() const;
    void ReleaseBuffer();
    void DeleteBuffer() { Buffer.DeleteBuffer(); }
    bool PageBuffer();
    unsigned int QBufferOffset() const;
    operator bool() const { return !Buffer.QEmpty(); }
protected:
    BGSSaveLoadBuffer Buffer;
};
