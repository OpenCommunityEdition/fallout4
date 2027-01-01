#include "f4_common.h"
#include <cstring>
#include "TESObjectREFR.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <cstdint>

// @f4 0x140d098a0
// BGSSaveGameBuffer::BGSSaveGameBuffer   bgssavegamebuffer.cpp:25
namespace f4m_140d098b0 {
extern const void* const DAT_142d38e78[];

struct SaveGameBuffer
{
    const void* const* dispatch;
    unsigned char* data;
    size_t size;
};

SaveGameBuffer* BGSSaveGameBuffer_ctor(SaveGameBuffer* buffer)
{
    buffer->dispatch = DAT_142d38e78;
    buffer->data = 0;
    buffer->size = 0;
    return buffer;
}
}   // namespace f4m_140d098b0

// @f4 0x140d098c0
// BGSSaveGameBuffer::~BGSSaveGameBuffer   bgssavegamebuffer.cpp:32
namespace f4m_140d098d0 {
extern int DAT_1438cce00;

// src: RTTI (vtable ??_7BGSSaveGameBuffer@@6B@)
struct MemoryManager_x
{
    void MemoryManager_UpdateInitState(int* state) throw();
    void MemoryManager_Deallocate(void* memory, bool aligned) throw();
};
extern MemoryManager_x DAT_1438cc980;

static inline MemoryManager_x& GetMM()
{
    if (DAT_1438cce00 != 2)
        DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
    return DAT_1438cc980;
}
struct SaveBufferStorage_140d098d0
{
    ~SaveBufferStorage_140d098d0() throw()
    {
        char* p = buffer;
        GetMM().MemoryManager_Deallocate(p, false);
        buffer = 0;
    }
    char* buffer;
};
class BGSSaveGameBuffer : public SaveBufferStorage_140d098d0
{
public:
    virtual ~BGSSaveGameBuffer() throw();
};

BGSSaveGameBuffer::~BGSSaveGameBuffer() throw()
{
}
}   // namespace f4m_140d098d0

// @f4 0x140d09930
// BGSSaveGameBuffer::GetVersion   bgssavegamebuffer.cpp:39
namespace f4m_140d09940 {
extern void* pSaveLoadManager;
void BGSSaveLoadManager_GetMinorVersion(void*);

void BGSSaveGameBuffer_GetVersion()
{
    BGSSaveLoadManager_GetMinorVersion(pSaveLoadManager);
}
}   // namespace f4m_140d09940

// @f4 0x140d09950
// BGSSaveGameBuffer::Save   bgssavegamebuffer.cpp:46
namespace f4m_140d09960 {
void SaveGameDataToFileFunction(char*, char*, uint32_t);
void BGSSaveLoadFile_Write(char*, char*, uint32_t);
extern char* pSaveLoadManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveGameBuffer_Save(char* arg0, char* arg1)
{
    SaveGameDataToFileFunction(arg1, (arg0 + 0x14), 4);
    char* value2 = pSaveLoadManager;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x14));
    uint8_t value4 = *reinterpret_cast<uint8_t*>((value2 + 0x3C));
    if (value4 != 0) {
        if (value3 != 0) {
            BGSSaveLoadFile_Write(arg1, 0, value3);
        }
        return;
    }
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value5 != 0) {
        if (value3 != 0) {
            BGSSaveLoadFile_Write(arg1, value5, value3);
        }
    }
}
}   // namespace f4m_140d09960

// @f4 0x140d09a10
// BGSSaveGameBuffer::SaveFormID   bgssavegamebuffer.cpp:118
namespace f4m_140d09a20 {
// src: PC_PDB_2019 0x140d09a20
// Packs a numeric form ID into a 3-byte index and writes it to the buffer.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

class BGSSaveLoadManager {
public:
	uint8_t _pad[0x3c];
	bool bSkipWrites;
};

extern BGSSaveLoadManager* g_145a735c8;

struct BGSNumericIDIndex {
	unsigned char cData1;
	unsigned char cData2;
	unsigned char cData3;

	void SetNumericID(unsigned int aiNumericID);
};

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	void SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg);

protected:
	void ExpandBuffer(unsigned int aiNewSize);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!g_145a735c8->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

void BGSSaveGameBuffer::SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg)
{
	BGSNumericIDIndex formIDIndex;
	formIDIndex.cData1 = 0;
	formIDIndex.cData2 = 0;
	formIDIndex.cData3 = 0;
	formIDIndex.SetNumericID(aiFormID);
	WriteBytes(&formIDIndex, 3, iBufferPosition);
}
}   // namespace f4m_140d09a20

// @f4 0x140d09a90
// BGSSaveGameBuffer::SaveFormID   bgssavegamebuffer.cpp:126
namespace f4m_140d09aa0 {
// src: PC_PDB_2019 0x140d09aa0
// Packs a form's numeric ID into a 3-byte index and writes it to the buffer.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

class BGSSaveLoadManager {
public:
	uint8_t _pad[0x3c];
	bool bSkipWrites;
};

extern BGSSaveLoadManager* g_145a735c8;

struct BGSNumericIDIndex {
	unsigned char cData1;
	unsigned char cData2;
	unsigned char cData3;

	void SetNumericID(unsigned int aiNumericID);
};

class TESForm {
public:
	uint8_t _pad[0x14];
	unsigned int formID;
};

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

protected:
	void ExpandBuffer(unsigned int aiNewSize);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!g_145a735c8->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

void BGSSaveGameBuffer::SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg)
{
	unsigned int formID = apForm ? apForm->formID : 0;
	BGSNumericIDIndex formIDIndex;
	formIDIndex.cData1 = 0;
	formIDIndex.cData2 = 0;
	formIDIndex.cData3 = 0;
	formIDIndex.SetNumericID(formID);
	WriteBytes(&formIDIndex, 3, iBufferPosition);
}
}   // namespace f4m_140d09aa0

// @f4 0x140d09b20
// BGSSaveGameBuffer::SaveString   bgssavegamebuffer.cpp:137
namespace f4m_140d09b30 {
// src: PC_PDB_2019 0x140d09b30
// Writes a 2-byte length, then the string bytes if the length is non-zero.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

class BGSSaveLoadManager {
public:
	uint8_t _pad[0x3c];
	bool bSkipWrites;
};

extern BGSSaveLoadManager* g_145a735c8;

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);

protected:
	void ExpandBuffer(unsigned int aiNewSize);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!g_145a735c8->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

void BGSSaveGameBuffer::SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg)
{
	unsigned short usLength = apString ? static_cast<unsigned short>(strlen(apString)) : 0;
	unsigned short usSavedLength = usLength;
	WriteBytes(&usLength, 2, iBufferPosition);
	if (usSavedLength) {
		unsigned int n = usSavedLength;
		unsigned int pos = iBufferPosition;
		unsigned int end = pos + n;
		if (end > iBufferSize) {
			ExpandBuffer(end);
		}
		if (!g_145a735c8->bSkipWrites) {
			memcpy(Buffer.pData + pos, apString, n);
		}
		if (end > iBufferPosition) {
			iBufferPosition = end;
		}
	}
}
}   // namespace f4m_140d09b30

// @f4 0x140d09c00
// BGSSaveGameBuffer::StartVariableSizedValue   bgssavegamebuffer.cpp:218
namespace f4m_140d09c10 {
// src: PC_PDB_2019 0x140d09c10
// Writes a '#' marker at the current position and returns the prior position.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

class BGSSaveLoadManager {
public:
	uint8_t _pad[0x3c];
	bool bSkipWrites;
};

extern BGSSaveLoadManager* g_145a735c8;

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	unsigned int StartVariableSizedValue();

protected:
	void ExpandBuffer(unsigned int aiNewSize);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!g_145a735c8->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

unsigned int BGSSaveGameBuffer::StartVariableSizedValue()
{
	unsigned int iposition = iBufferPosition;
	char cvalue = 0x23;
	WriteBytes(&cvalue, 1, iBufferPosition);
	return iposition;
}
}   // namespace f4m_140d09c10

// @f4 0x140d09c60
// BGSSaveGameBuffer::SaveVariableSizedValue   bgssavegamebuffer.cpp:230
namespace f4m_140d09c70 {
// src: PC_PDB_2019 0x140d09c70
// Writes the value shifted left by 2 with its size class (1, 2 or 4 bytes) in the low 2 bits.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

class BGSSaveLoadManager {
public:
	uint8_t _pad[0x3c];
	bool bSkipWrites;
};

extern BGSSaveLoadManager* g_145a735c8;
extern const char g_142d36990[];

void SaveGameWarning(const char* apFormat, ...);

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	void SaveVariableSizedValue(unsigned int aiVariableValue);

protected:
	void ExpandBuffer(unsigned int aiNewSize);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!g_145a735c8->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

void BGSSaveGameBuffer::SaveVariableSizedValue(unsigned int aiVariableValue)
{
	if (aiVariableValue < 0x40) {
		unsigned char cvalue = static_cast<unsigned char>(aiVariableValue << 2);
		WriteBytes(&cvalue, 1, iBufferPosition);
	} else if (aiVariableValue < 0x4000) {
		unsigned short svalue = static_cast<unsigned short>((aiVariableValue << 2) | 1);
		WriteBytes(&svalue, 2, iBufferPosition);
	} else if (aiVariableValue < 0x40000000) {
		unsigned int ivalue = (aiVariableValue << 2) | 2;
		WriteBytes(&ivalue, 4, iBufferPosition);
	} else {
		SaveGameWarning(g_142d36990, aiVariableValue);
	}
}
}   // namespace f4m_140d09c70

// @f4 0x140d09d70
// BGSSaveGameBuffer::SaveVariableSizedValue   bgssavegamebuffer.cpp:260
namespace f4m_140d09d80 {
// src: PC_PDB_2019 0x140d09d80
// Writes the value shifted left by 2 with its size class at aiPosition, shifting the buffer when the encoding grows.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

class BGSSaveLoadManager {
public:
	uint8_t _pad[0x3c];
	bool bSkipWrites;
};

extern BGSSaveLoadManager* g_145a735c8;
extern const char g_142d36990[];

void SaveGameWarning(const char* apFormat, ...);

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	void SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition);

protected:
	void ExpandBuffer(unsigned int aiNewSize);
	void ShiftBuffer(unsigned int aiPosition, int aiExtraBytes);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!g_145a735c8->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

void BGSSaveGameBuffer::SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition)
{
	if (aiVariableValue < 0x40) {
		unsigned char cvalue = static_cast<unsigned char>(aiVariableValue << 2);
		WriteBytes(&cvalue, 1, aiPosition);
	} else if (aiVariableValue < 0x4000) {
		ShiftBuffer(aiPosition, 1);
		unsigned short svalue = static_cast<unsigned short>((aiVariableValue << 2) | 1);
		WriteBytes(&svalue, 2, aiPosition);
	} else if (aiVariableValue < 0x40000000) {
		ShiftBuffer(aiPosition, 3);
		unsigned int ivalue = (aiVariableValue << 2) | 2;
		WriteBytes(&ivalue, 4, aiPosition);
	} else {
		SaveGameWarning(g_142d36990, aiVariableValue);
	}
}
}   // namespace f4m_140d09d80

// @f4 0x140d09ea0
// BGSSaveGameBuffer::SaveDataEndian   bgssavegamebuffer.cpp:185
namespace f4m_140d09eb0 {
struct StreamSettings {
    uint8_t unk00[0x3c];
    bool readOnly;
};

extern StreamSettings* pSaveLoadManager;

struct ByteBuffer {
    void BGSSaveGameBuffer_SaveDataEndian(const void* source, uint32_t count);

    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t capacity);

// Appends count bytes, growing as needed.
void ByteBuffer::BGSSaveGameBuffer_SaveDataEndian(const void* source, uint32_t count) {
    uint32_t offset = size;
    uint32_t end = offset + count;
    if (end > capacity) {
        BGSSaveGameBuffer_ExpandBuffer(this, end);
    }
    if (!pSaveLoadManager->readOnly) {
        memcpy(data + offset, source, count);
    }
    if (end > size) {
        size = end;
    }
}
}   // namespace f4m_140d09eb0

// @f4 0x140d09f20
// BGSSaveGameBuffer::SaveData   bgssavegamebuffer.cpp:156
namespace f4m_140d09f30 {
class NiPoint4 {
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
};

class NiQuaternion {
public:
    void FromRotation(const NiMatrix3& arRotation);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    template <class T>
    void SaveData(T aValue) {
        unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize) {
            ExpandBuffer(uiNewPosition);
        }
        *reinterpret_cast<T*>(pBuffer + iBufferPosition) = aValue;
        iBufferPosition = uiNewPosition;
    }

    void SaveData(const NiMatrix3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);

protected:
    void ExpandBuffer(unsigned int auiNewSize);

    char* pBuffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PC_PDB_2019 0x140d09f30
void BGSSaveGameBuffer::SaveData(const NiMatrix3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
    const unsigned int uiCount = auiSize / sizeof(NiMatrix3);
    for (unsigned int i = 0; i < uiCount; ++i) {
        NiQuaternion quat;
        quat.FromRotation(apData[i]);
        SaveData(quat);
    }
}
}   // namespace f4m_140d09f30

// @f4 0x140d09fc0
// BGSSaveGameBuffer::SaveData   bgssavegamebuffer.cpp:172
namespace f4m_140d09fd0 {
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

struct GrowableBuffer
{
    void* unk00;        // 00
    uint8_t* data;      // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14

    void BGSSaveGameBuffer_ExpandBuffer(uint32_t required);
    void BGSSaveGameBuffer_SaveData(const NiPoint4* points, uint32_t byteCount);
};

// Appends the xyz part of each 16-byte point as a packed 12-byte point.
void GrowableBuffer::BGSSaveGameBuffer_SaveData(const NiPoint4* points, uint32_t byteCount)
{
    uint32_t count = byteCount >> 4;
    for (uint32_t i = 0; i < count; ++i)
    {
        float x = points[i].x;
        float y = points[i].y;
        float z = points[i].z;
        uint32_t newSize = size + 12;
        if (newSize > capacity)
            BGSSaveGameBuffer_ExpandBuffer(newSize);
        float* out = reinterpret_cast<float*>(data + size);
        out[0] = x;
        out[1] = y;
        out[2] = z;
        size = newSize;
    }
}
}   // namespace f4m_140d09fd0

// @f4 0x140d0a080
// BGSSaveGameBuffer::SaveDataToBuffer   bgssavegamebuffer.cpp:75
namespace f4m_140d0a090 {
extern "C" void* memcpy_f(void* dst, const void* src, size_t size);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" uint8_t* pSaveLoadManager;

struct Cls_140d0a090 {
    uint8_t unk00[8];
    void* data;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void BGSSaveGameBuffer_SaveDataToBuffer(Cls_140d0a090* self, const void* src, uint32_t offset, uint32_t count)
{
    uint32_t total = offset + count;
    if (total > self->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(self, total);
    }
    if (pSaveLoadManager[0x3c] == 0) {
        memcpy_f(static_cast<uint8_t*>(self->data) + count, src, offset);
    }
    if (total > self->unk14) {
        self->unk14 = total;
    }
}
}   // namespace f4m_140d0a090

// @f4 0x140d0a210
// BGSSaveGameBuffer::ShiftBuffer   bgssavegamebuffer.cpp:332
namespace f4m_140d0a220 {
struct BGSSaveLoadBuffer
{
    uint8_t* pBuffer;
};

class BGSSaveGameBuffer
{
public:
    void* vtable;
    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

protected:
    void ExpandBuffer(unsigned int aiNewSize);
    void ShiftBuffer(unsigned int aiPosition, int aiAmount);
};

struct BGSSaveGameFlagData
{
    unsigned char pad00[0x3c];
    unsigned char flag3c;
};

extern BGSSaveGameFlagData* pSaveLoadManager;

extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dest, size_t destSize, const void* src, size_t count);

// src: PC_PDB_2019 0x140d0a220
void BGSSaveGameBuffer::ShiftBuffer(unsigned int aiPosition, int aiAmount)
{
    int newBufferSize = static_cast<int>(iBufferPosition) + aiAmount;
    if (newBufferSize > 0)
    {
        ExpandBuffer(static_cast<unsigned int>(newBufferSize));
        if (pSaveLoadManager->flag3c == 0)
        {
            BGSSaveLoadBuffer block = Buffer;
            memmove_s(block.pBuffer + aiPosition + aiAmount, iBufferSize - aiPosition - aiAmount, block.pBuffer + aiPosition, iBufferPosition - aiPosition);
        }
        iBufferPosition = static_cast<unsigned int>(newBufferSize);
    }
}
}   // namespace f4m_140d0a220

// @f4 0x140d0a290
// BGSSaveGameBuffer::`scalar deleting destructor'
namespace f4m_140d0a2a0 {
// src: PC_PDB_2019 0x140d0a2a0
// Game/SaveGame/Buffers/BGSSaveGameBuffer.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// The heap block behind a save-game buffer; it frees the block when destroyed.
class BGSSaveLoadBuffer
{
public:
    static void Free(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

    ~BGSSaveLoadBuffer()
    {
        Free(pBuffer);
        pBuffer = 0;
    }

    char* pBuffer;
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer() {}

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// BGSSaveGameBuffer::`scalar deleting destructor'
void* BGSSaveGameBuffer_scalar_deleting_destructor(BGSSaveGameBuffer* p, unsigned int uiFlags)
{
    p->BGSSaveGameBuffer::~BGSSaveGameBuffer();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140d0a2a0

// @f4 0x140d0a330
// BGSSaveGameBuffer::GetActor   bgssavegamebuffer.h:118
namespace f4m_140d0a340 {
class BGSSaveGameBuffer;

int BGSSaveGameBuffer_GetActor(const BGSSaveGameBuffer*)
{
    return 0;
}
}   // namespace f4m_140d0a340

// @f4 0x140d0a340
// BGSSaveGameBuffer::GetForm   bgssavegamebuffer.h:116
namespace f4m_140d0a350 {
class BGSSaveGameBuffer;

int BGSSaveGameBuffer_GetForm(const BGSSaveGameBuffer*)
{
    return 0;
}
}   // namespace f4m_140d0a350

// @f4 0x140d0a350
// BGSSaveGameBuffer::GetReference   bgssavegamebuffer.h:117
namespace f4m_140d0a360 {
class BGSSaveGameBuffer;

int BGSSaveGameBuffer_GetReference(const BGSSaveGameBuffer*)
{
    return 0;
}
}   // namespace f4m_140d0a360
