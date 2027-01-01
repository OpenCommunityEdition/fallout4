#include "f4_common.h"
#include <cstdint>
#include <stdarg.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140cd9d90
// SaveGameWarning   bgssaveloaddefines.cpp:25
namespace f4m_140cd9da0 {
struct Log;
extern Log* pSaveLoadGame;

void BSCoreMessage_DoWarning(int channel, const char* format, va_list* args);
void BGSSaveLoadGame_SaveGameWarningFunction(Log* log, const char* format, va_list args);

// Logs a message on channel 6 and to the open log, if any.
void SaveGameWarning(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSCoreMessage_DoWarning(6, format, &args);
    if (pSaveLoadGame)
        BGSSaveLoadGame_SaveGameWarningFunction(pSaveLoadGame, format, args);
}
}   // namespace f4m_140cd9da0

// @f4 0x140cd9df0
// SaveGameDataToFileFunction   bgssaveloaddefines.cpp:41
namespace f4m_140cd9e00 {
void BGSSaveLoadFile_Write();

void SaveGameDataToFileFunction_f(void)
{
    BGSSaveLoadFile_Write();
    return;
}
}   // namespace f4m_140cd9e00

// @f4 0x140cd9e00
// LoadGameDataFromFileFunction   bgssaveloaddefines.cpp:69
namespace f4m_140cd9e10 {
void BGSSaveLoadFile_Read();

void LoadGameDataFromFileFunction_f(void)
{
    BGSSaveLoadFile_Read();
    return;
}
}   // namespace f4m_140cd9e10

// @f4 0x140cd9e10
// GetSizeTypeForSize   bgssaveloaddefines.cpp:87
namespace f4m_140cd9e20 {
// Returns 0 when the value fits in 8 bits, 1 when it fits in 16 bits, and 2 otherwise.  src: reasoned name
int GetUnsignedWidthClass(unsigned int value)
{
    if (value <= 0xFF) {
        return 0;
    }
    return value > 0xFFFF ? 2 : 1;
}
}   // namespace f4m_140cd9e20

// @f4 0x140cd9e30
// GetSizeTypeSize   bgssaveloaddefines.cpp:97
namespace f4m_140cd9e40 {
extern const uint32_t iSizeTypeSize[]; // a global table

// Reasoned: entry i of the global table.
uint32_t GetSizeTypeSize_f(int32_t index)
{
    return iSizeTypeSize[index];
}
}   // namespace f4m_140cd9e40

// @f4 0x140cd9e50
// SaveGameSizeToFile   bgssaveloaddefines.cpp:102
namespace f4m_140cd9e60 {
struct ByteWriter;
void BGSSaveLoadFile_Write(ByteWriter* writer, const void* data, uint32_t size);

// Writes value as 1, 2 or 4 bytes for size codes 0, 1 and 2.
void SaveGameSizeToFile_f(ByteWriter* writer, uint32_t value, uint32_t sizeCode) {
    switch (sizeCode) {
    case 0: {
        uint8_t byteValue = static_cast<uint8_t>(value);
        BGSSaveLoadFile_Write(writer, &byteValue, 1);
        break;
    }
    case 1: {
        uint16_t wordValue = static_cast<uint16_t>(value);
        BGSSaveLoadFile_Write(writer, &wordValue, 2);
        break;
    }
    case 2:
        BGSSaveLoadFile_Write(writer, &value, 4);
        break;
    }
}
}   // namespace f4m_140cd9e60

// @f4 0x140cd9ec0
// SaveGameSizeToBuffer   bgssaveloaddefines.cpp:133
namespace f4m_140cd9ed0 {
// Reasoned: writes a value of 1, 2 or 4 bytes (size code 0, 1, 2).
void SaveGameSizeToBuffer_f(void* destination, uint32_t value, int32_t sizeCode)
{
    switch (sizeCode)
    {
    case 0:
        *(uint8_t*)destination = (uint8_t)value;
        break;
    case 1:
        *(uint16_t*)destination = (uint16_t)value;
        break;
    case 2:
        *(uint32_t*)destination = value;
        break;
    }
}
}   // namespace f4m_140cd9ed0

// @f4 0x140cd9ee0
// LoadGameSizeFromFile   bgssaveloaddefines.cpp:164
namespace f4m_140cd9ef0 {
extern "C" void BGSSaveLoadFile_Read(void* self, void* out, uint32_t size);

extern "C" uint32_t LoadGameSizeFromFile_f(void* self, uint32_t* out, uint32_t type)
{
    switch (type) {
    case 0: {
        uint8_t buf = 0;
        BGSSaveLoadFile_Read(self, &buf, 1);
        *out = buf;
        return 1;
    }
    case 1: {
        uint16_t buf = 0;
        BGSSaveLoadFile_Read(self, &buf, 2);
        *out = buf;
        return 2;
    }
    case 2:
        BGSSaveLoadFile_Read(self, out, 4);
        return 4;
    default:
        return 0;
    }
}
}   // namespace f4m_140cd9ef0

// @f4 0x140cd9f70
// LoadGameSizeFromBuffer   bgssaveloaddefines.cpp:200
namespace f4m_140cd9f80 {
uint32_t LoadGameSizeFromBuffer_f(const void* source, uint32_t* destination, uint32_t size)
{
    switch (size)
    {
    case 2:
        *destination = *static_cast<const uint32_t*>(source);
        return 4;
    case 1:
        *destination = *static_cast<const uint16_t*>(source);
        return 2;
    case 0:
        *destination = *static_cast<const uint8_t*>(source);
        return 1;
    }
    return 0;
}
}   // namespace f4m_140cd9f80

// @f4 0x140cd9fb0
// GetVariableSizedValueSize   bgssaveloaddefines.cpp:236
namespace f4m_140cd9fc0 {
// Returns how many bytes a value takes in an encoding with a 2-bit length prefix: 1 below 2^6, 2 below 2^14,
// 4 below 2^30, and 0 when the value does not fit.  src: reasoned name
int GetPackedUIntSize(unsigned int value)
{
    int size = 0;
    if (value < 0x40) {
        size = 1;
    } else if (value < 0x4000) {
        size = 2;
    } else if (value < 0x40000000) {
        size = 4;
    }
    return size;
}
}   // namespace f4m_140cd9fc0

// @f4 0x140cd9fe0
// SaveVariableSizedValueToBuffer   bgssaveloaddefines.cpp:253
namespace f4m_140cd9ff0 {
extern void* DAT_142d36990;

void SaveGameWarning_f(void* errorContext);

void SaveVariableSizedValueToBuffer_f(void* out, uint32_t value)
{
    if (value < 0x40)
    {
        *(uint8_t*)out = (uint8_t)(value << 2);
        return;
    }

    if (value < 0x4000)
    {
        *(uint16_t*)out = (uint16_t)((value << 2) | 1);
        return;
    }

    if (value < 0x40000000)
    {
        *(uint32_t*)out = (value << 2) | 2;
        return;
    }

    SaveGameWarning_f(&DAT_142d36990);
}
}   // namespace f4m_140cd9ff0

// @f4 0x140cda030
// LoadVariableSizedValueFromBuffer   bgssaveloaddefines.cpp:292
namespace f4m_140cda040 {
// src: PC_PDB_2019 0x140cda040
unsigned int LoadVariableSizedValueFromBuffer(char* apBuffer, unsigned int& ariVariableValue)
{
    // src: Reasoned names for the decoded payload and the number of bytes it consumed.
    unsigned int bytesRead = 0;
    // Q14: The cursor advances past the tag before each case reads the complete encoded value.
    switch (*apBuffer++ & 3)
    {
    // Q14: The narrow payload is written in its stored width before zero extension.
    case 0:
    {
        bytesRead = sizeof(uint8_t);
        const uint8_t payload = static_cast<uint8_t>(static_cast<uint8_t>(*--apBuffer) >> 2);
        ariVariableValue = 0;
        memcpy(&ariVariableValue, &payload, sizeof(payload));
        ariVariableValue = static_cast<uint8_t>(ariVariableValue);
        break;
    }
    case 1:
    {
        bytesRead = sizeof(uint16_t);
        const uint16_t payload = static_cast<uint16_t>(*reinterpret_cast<const __unaligned uint16_t*>(--apBuffer) >> 2);
        ariVariableValue = 0;
        memcpy(&ariVariableValue, &payload, sizeof(payload));
        ariVariableValue = static_cast<uint16_t>(ariVariableValue);
        break;
    }
    case 2:
        ariVariableValue = *reinterpret_cast<const __unaligned uint32_t*>(--apBuffer) >> 2;
        bytesRead = sizeof(uint32_t);
        break;
    }

    return bytesRead;
}
}   // namespace f4m_140cda040

// @f4 0x140cda080
// SaveGameStringToFile   bgssaveloaddefines.cpp:353
namespace f4m_140cda090 {
extern void BGSSaveLoadFile_Write(void* obj, const void* data, uint32_t len);

// src: reasoned from disassembly
void SaveGameStringToFile_f(void* obj, const char* str) {
    uint16_t len = (uint16_t)(str ? strlen(str) : 0);
    BGSSaveLoadFile_Write(obj, &len, 2);
    if (str) {
        BGSSaveLoadFile_Write(obj, str, len);
    }
}
}   // namespace f4m_140cda090

// @f4 0x140cda0f0
// LoadGameStringFromFile   bgssaveloaddefines.cpp:367
namespace f4m_140cda100 {
// src: symbol map (??4BSFixedString@@QEAAAEAV0@PEBD@Z)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

struct Reader_140cda100
{
    uint64_t BGSSaveLoadFile_Read(void* buffer, uint32_t size);
};

const void* BSFixedString_QEmptyString();
void BSFixedString_op_assign(void* dst, const void* src);
void MemoryManager_AutoScrapBuffer_ctor(char** buffer, uint64_t size, uint32_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(char** buffer);

bool LoadGameStringFromFile_f(Reader_140cda100* reader, BSFixedString* out)
{
    uint16_t length = 0;
    bool ok = reader->BGSSaveLoadFile_Read(&length, 2) == 2;
    if (ok)
    {
        if (length != 0)
        {
            uint64_t n = length;
            char* buffer;
            MemoryManager_AutoScrapBuffer_ctor(&buffer, n + 1, 8);
            char* data = buffer;
            bool read = reader->BGSSaveLoadFile_Read(data, (uint32_t)n) == n;
            if (read)
            {
                data[n] = 0;
                *out = data;
            }
            MemoryManager_AutoScrapBuffer_dtor(&buffer);
            return read;
        }
        BSFixedString_op_assign(out, BSFixedString_QEmptyString());
    }
    return ok;
}
}   // namespace f4m_140cda100

// @f4 0x140cda1c0
// <lambda_25cde21e773ecd8d47d22a304acb792e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cda1d0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_25cde21e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cda1d0

// @f4 0x140cda290
// <lambda_4888e1e8196af2789b2d32bb4fd89a39>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cda2a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4888e1e8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cda2a0

// @f4 0x140cda2b0
// <lambda_4888e1e8196af2789b2d32bb4fd89a39>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cda2c0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_4888e1e8(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cda2c0

// @f4 0x142a9c310
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9c320 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9c320

// @f4 0x142a9c320
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a9c330 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9c330

// @f4 0x142a9c330
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a9c340 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9c340

// @f4 0x142bd7ec0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd7ed0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd7ed0

// @f4 0x142bd7ed0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd7ee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd7ee0

// @f4 0x142bd7ee0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd7ef0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd7ef0
