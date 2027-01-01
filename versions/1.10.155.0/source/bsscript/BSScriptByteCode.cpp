#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <algorithm>
#include <intrin.h>

// @f4 0x142788ca0
// BSScript::ByteCode::Argument::operator=   bsscriptbytecode.cpp:79
namespace f4m_142788cb0 {
class BSFixedString;
void BSFixedString_op_assign(BSFixedString* string, const BSFixedString* source) throw();

// A pooled, shared string.  src: modding community
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    BSFixedString& operator=(const BSFixedString& other) throw()
    {
        BSFixedString_op_assign(this, &other);
        return *this;
    }

    void* data;
};

#pragma pack(push, 4)
// A value that is either a string (types 1, 2 and 8) or a plain 32-bit value (types 0 and 3 to 7).
struct TaggedValue {
    static bool IsString(int32_t type) throw() { return type == 1 || type == 2 || type == 8; }

    BSFixedString& Text() throw() { return *reinterpret_cast<BSFixedString*>(storage); }
    const BSFixedString& Text() const throw() { return *reinterpret_cast<const BSFixedString*>(storage); }
    uint32_t& Raw() throw() { return *reinterpret_cast<uint32_t*>(storage); }
    const uint32_t& Raw() const throw() { return *reinterpret_cast<const uint32_t*>(storage); }

    TaggedValue& ByteCode_Argument_op_assign(const TaggedValue& other) throw();

    int32_t type;
    uint8_t storage[8];
};
#pragma pack(pop)

// Takes over the other value, ending or starting the string as the old and new types require.
TaggedValue& TaggedValue::ByteCode_Argument_op_assign(const TaggedValue& other) throw()
{
    int32_t oldType = type;
    type = other.type;
    switch (type) {
    case 1:
    case 2:
    case 8:
        if (IsString(oldType)) {
            Text() = other.Text();
        } else {
            new (&Text()) BSFixedString(other.Text());
        }
        break;
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        if (IsString(oldType)) {
            Text().~BSFixedString();
        }
        Raw() = other.Raw();
        break;
    }
    return *this;
}
}   // namespace f4m_142788cb0

// @f4 0x142788d70
// BSScript::ByteCode::Argument::Swap   bsscriptbytecode.cpp:131
namespace f4m_142788d80 {
extern "C" void* imp_memcpy_s;

extern "C" void ByteCode_Argument_Swap(void* a, void* b)
{
    if (b == a) {
        return;
    }
    void* rbx = a;
    uint32_t r8d = *static_cast<uint32_t*>(b);
    uint32_t eax = *static_cast<uint32_t*>(a);
    *static_cast<uint32_t*>(b) = eax;
    *static_cast<uint32_t*>(a) = r8d;
    void* rdi = static_cast<uint8_t*>(b) + 4;
    uint8_t buf[8];
    reinterpret_cast<void(*)(void*, size_t, const void*, size_t)>(imp_memcpy_s)(buf, 8, rdi, 8);
    reinterpret_cast<void(*)(void*, size_t, const void*, size_t)>(imp_memcpy_s)(rdi, 8, static_cast<uint8_t*>(rbx) + 4, 8);
    reinterpret_cast<void(*)(void*, size_t, const void*, size_t)>(imp_memcpy_s)(static_cast<uint8_t*>(rbx) + 4, 8, buf, 8);
}
}   // namespace f4m_142788d80

// @f4 0x142788df0
// BSScript::ByteCode::Argument::GetVarName   bsscriptbytecode.cpp:146
namespace f4m_142788e00 {
struct Object;

struct Object
{
    int m0; // +0x0
    unsigned char m4; // +0x4
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor(void*, void*);
void BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void ByteCode_Argument_GetVarName(Object* apArg1, void* apArg2)
{
    if (apArg1->m0 != 1)
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 = DAT_1458d4178 | 1;
            BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
            atexit_f(QEmptyString_2_destroy_empty);
        }
        BSFixedString_op_assign(apArg2, DAT_1458d4170);
        return;
    }
    BSFixedString_op_assign(apArg2, &apArg1->m4);
}
}   // namespace f4m_142788e00

// @f4 0x142788e60
// BSScript::ByteCode::Argument::GetStringLiteral   bsscriptbytecode.cpp:156
namespace f4m_142788e70 {
extern "C" void BSFixedString_ctor(void* a, void* b);
extern "C" void atexit_f(void* a);
extern "C" void BSFixedString_op_assign(void* a, void* b);
extern "C" int DAT_1458d4178;
extern "C" char DAT_1458d4170;
extern "C" char DAT_142c4bb83;
extern "C" char QEmptyString_2_destroy_empty_2;

extern "C" void ByteCode_Argument_GetStringLiteral(void* self, void* out)
{
    if (*reinterpret_cast<int*>(self) != 2) {
        int flags = DAT_1458d4178;
        if ((flags & 1) == 0) {
            DAT_1458d4178 = flags | 1;
            BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty_2);
        }
        BSFixedString_op_assign(out, &DAT_1458d4170);
    } else {
        BSFixedString_op_assign(out, reinterpret_cast<char*>(self) + 4);
    }
}
}   // namespace f4m_142788e70

// @f4 0x142788ed0
// BSScript::ByteCode::Argument::GetTypeName   bsscriptbytecode.cpp:166
namespace f4m_142788ee0 {
struct Object;

struct Object
{
    int m0; // +0x0
    unsigned char m4; // +0x4
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor(void*, void*);
void BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void ByteCode_Argument_GetTypeName(Object* apArg1, void* apArg2)
{
    if (apArg1->m0 != 8)
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 = DAT_1458d4178 | 1;
            BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
            atexit_f(QEmptyString_2_destroy_empty);
        }
        BSFixedString_op_assign(apArg2, DAT_1458d4170);
        return;
    }
    BSFixedString_op_assign(apArg2, &apArg1->m4);
}
}   // namespace f4m_142788ee0

// @f4 0x142788f40
// BSScript::ByteCode::Argument::GetIntLiteral   bsscriptbytecode.cpp:176
namespace f4m_142788f50 {
struct Variant_142788f50 {
    uint32_t type;   // 00
    uint32_t value;  // 04
};

// The value when the variant holds type 3, otherwise 0.
void ByteCode_Argument_GetIntLiteral(const Variant_142788f50* variant, uint32_t* result)
{
    if (variant->type != 3) {
        *result = 0;
    } else {
        *result = variant->value;
    }
}
}   // namespace f4m_142788f50

// @f4 0x142788f60
// BSScript::ByteCode::Argument::GetFloatLiteral   bsscriptbytecode.cpp:186
namespace f4m_142788f70 {
struct Variant_142788f70 {
    uint32_t type;   // 00
    uint32_t value;  // 04
};

// The value when the variant holds type 4, otherwise 0.
void ByteCode_Argument_GetFloatLiteral(const Variant_142788f70* variant, uint32_t* result)
{
    if (variant->type != 4) {
        *result = 0;
    } else {
        *result = variant->value;
    }
}
}   // namespace f4m_142788f70

// @f4 0x142788f80
// BSScript::ByteCode::Argument::GetBoolLiteral   bsscriptbytecode.cpp:196
namespace f4m_142788f90 {
struct Variant_142788f90 {
    uint32_t type;   // 00
    uint32_t value;  // 04
};

// True when the variant holds type 5 with a non-zero value.
void ByteCode_Argument_GetBoolLiteral(const Variant_142788f90* variant, bool* result)
{
    if (variant->type == 5 && variant->value) {
        *result = true;
        return;
    }
    *result = false;
}
}   // namespace f4m_142788f90

// @f4 0x142788fa0
// BSScript::ByteCode::Argument::GetLocalVarIndex   bsscriptbytecode.cpp:203
namespace f4m_142788fb0 {
struct Variant_142788fb0 {
    uint32_t type;   // 00
    uint32_t value;  // 04
};

// The value when the variant holds type 6, otherwise -1.
void ByteCode_Argument_GetLocalVarIndex(const Variant_142788fb0* variant, uint32_t* result)
{
    if (variant->type == 6) {
        *result = variant->value;
        return;
    }
    *result = 0xFFFFFFFF;
}
}   // namespace f4m_142788fb0

// @f4 0x142788fc0
// BSScript::ByteCode::Argument::GetMemberVarIndex   bsscriptbytecode.cpp:210
namespace f4m_142788fd0 {
struct Variant_142788fd0 {
    uint32_t type;   // 00
    uint32_t value;  // 04
};

// The value when the variant holds type 7, otherwise -1.
void ByteCode_Argument_GetMemberVarIndex(const Variant_142788fd0* variant, uint32_t* result)
{
    if (variant->type == 7) {
        *result = variant->value;
        return;
    }
    *result = 0xFFFFFFFF;
}
}   // namespace f4m_142788fd0

// @f4 0x142788fe0
// BSScript::ByteCode::Argument::CreateVariable   bsscriptbytecode.cpp:218
namespace f4m_142788ff0 {
struct Value_142788ff0 {
    uint32_t type;   // 00
    uint32_t data;   // 04
    uint32_t extra;  // 08
};
void BSFixedString_op_assign(void* data);

// Initializes to type 1 and runs BSFixedString_op_assign on the payload.
Value_142788ff0* ByteCode_Argument_CreateVariable(Value_142788ff0* value)
{
    uint32_t* data = &value->data;
    *reinterpret_cast<uint64_t*>(data) = 0;
    *data = 0;
    value->type = 1;
    BSFixedString_op_assign(data);
    return value;
}
}   // namespace f4m_142788ff0

// @f4 0x142789010
// BSScript::ByteCode::Argument::CreateStringLiteral   bsscriptbytecode.cpp:229
namespace f4m_142789020 {
uint64_t BSFixedString_op_assign(uint64_t);

uint64_t ByteCode_Argument_CreateStringLiteral(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 4)) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 4)) = 0;
    *reinterpret_cast<uint32_t*>(arg1) = 2;
    BSFixedString_op_assign((arg1 + 4));
    return arg1;
}
}   // namespace f4m_142789020

// @f4 0x142789040
// BSScript::ByteCode::Argument::CreateTypeName   bsscriptbytecode.cpp:240
namespace f4m_142789050 {
uint64_t BSFixedString_op_assign(uint64_t);

uint64_t ByteCode_Argument_CreateTypeName(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 4)) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 4)) = 0;
    *reinterpret_cast<uint32_t*>(arg1) = 8;
    BSFixedString_op_assign((arg1 + 4));
    return arg1;
}
}   // namespace f4m_142789050

// @f4 0x142789070
// BSScript::ByteCode::Argument::CreateIntLiteral   bsscriptbytecode.cpp:251
namespace f4m_142789080 {
struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

Object* ByteCode_Argument_CreateIntLiteral(Object* object, uint32_t value)
{
    memset(&object->unknown004, 0, 8);
    object->unknown000 = 3;
    object->unknown004 = value;
    return object;
}
}   // namespace f4m_142789080

// @f4 0x142789090
// BSScript::ByteCode::Argument::CreateFloatLiteral   bsscriptbytecode.cpp:262
namespace f4m_1427890a0 {
struct Argument
{
    uint32_t kType;
    char cValBuffer[8];
};

Argument ByteCode_Argument_CreateFloatLiteral(float afValue)
{
    Argument result;
    memset(result.cValBuffer, 0, sizeof(result.cValBuffer));
    *(uint64_t*)&result.kType = 4;
    *(float*)result.cValBuffer = afValue;
    return result;
}
}   // namespace f4m_1427890a0

// @f4 0x1427890b0
// BSScript::ByteCode::Argument::CreateBoolLiteral   bsscriptbytecode.cpp:273
namespace f4m_1427890c0 {
#pragma pack(push, 4)
// Reasoned: a typed value (type word, then an 8-byte payload); built as type 5 from a bool.
struct FUN_1427890c0_Value
{
    FUN_1427890c0_Value* ByteCode_Argument_CreateBoolLiteral(bool value);

    uint32_t type; // 0x00
    union
    {
        uint64_t raw; // 0x04 (the struct is 4-byte packed)
        uint32_t u32;
    };
};
#pragma pack(pop)

FUN_1427890c0_Value* FUN_1427890c0_Value::ByteCode_Argument_CreateBoolLiteral(bool value)
{
    raw = 0;
    new (&type) uint32_t(5);
    u32 = value ? 1 : 0;
    return this;
}
}   // namespace f4m_1427890c0

// @f4 0x1427890d0
// BSScript::ByteCode::Argument::CreateLocalVariable   bsscriptbytecode.cpp:284
namespace f4m_1427890e0 {
struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

Object* ByteCode_Argument_CreateLocalVariable(Object* object, uint32_t value)
{
    memset(&object->unknown004, 0, 8);
    object->unknown000 = 6;
    object->unknown004 = value;
    return object;
}
}   // namespace f4m_1427890e0

// @f4 0x1427890f0
// BSScript::ByteCode::Argument::CreateMemberVariable   bsscriptbytecode.cpp:295
namespace f4m_142789100 {
struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

Object* ByteCode_Argument_CreateMemberVariable(Object* object, uint32_t value)
{
    memset(&object->unknown004, 0, 8);
    object->unknown000 = 7;
    object->unknown004 = value;
    return object;
}
}   // namespace f4m_142789100

// @f4 0x142789350
// BSScript::ByteCode::Argument::WriteBitStream   bsscriptbytecode.cpp:407
namespace f4m_142789360 {
class BSBitWriter;

struct FixedString_142789360
{
    uint64_t handle;
};

extern "C" void BSBitWriter_Write(void* writer, int64_t value, int64_t bits);
extern "C" void BSFixedString_ctor_2(FixedString_142789360* dest, const FixedString_142789360* src);

extern uint8_t DAT_140000000[];

// src: PC_PDB_2019 0x142789360
namespace BSScript {
namespace ByteCode {

class Argument {
public:
    int kType;
    char cValBuffer[8];
    static void WriteBitStream(BSBitWriter& arDest, Argument const& arArgument, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);
};

void Argument::WriteBitStream(BSBitWriter& arDest, Argument const& arArgument, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits)
{
    BSBitWriter_Write(&arDest, arArgument.kType, 4);

    switch (arArgument.kType)
    {
    case 1:
    case 2:
    case 8:
    {
        FixedString_142789360 uitempFixedStringStorage;
        BSFixedString_ctor_2(&uitempFixedStringStorage, (const FixedString_142789360*)arArgument.cValBuffer);
        BSBitWriter_Write(&arDest, uitempFixedStringStorage.handle >> 2, 0x3e);
        break;
    }
    case 3:
    {
        int32_t raw = *(int32_t const*)arArgument.cValBuffer;
        uint32_t zipped;
        if (raw >= 0)
            zipped = (uint32_t)raw * 2;
        else
            zipped = 0xffffffffu - (uint32_t)raw * 2;

        if (zipped < 0x20)
        {
            BSBitWriter_Write(&arDest, zipped | 0x20, 6);
        }
        else
        {
            BSBitWriter_Write(&arDest, zipped & 0x1f, 6);
            uint32_t rest = zipped >> 5;
            if (rest < 0x100)
            {
                BSBitWriter_Write(&arDest, rest | 0x100, 9);
            }
            else
            {
                BSBitWriter_Write(&arDest, rest & 0xff, 9);
                BSBitWriter_Write(&arDest, rest >> 8, 0x13);
            }
        }
        break;
    }
    case 4:
        BSBitWriter_Write(&arDest, *(uint32_t const*)arArgument.cValBuffer, 0x20);
        break;
    case 5:
        BSBitWriter_Write(&arDest, *(int32_t const*)arArgument.cValBuffer != 0, 1);
        break;
    case 6:
        BSBitWriter_Write(&arDest, *(int32_t const*)arArgument.cValBuffer, auiLocalVarBits);
        break;
    case 7:
        BSBitWriter_Write(&arDest, *(int32_t const*)arArgument.cValBuffer, auiMemberVarBits);
        break;
    default:
        break;
    }
}

}
}
}   // namespace f4m_142789360

// @f4 0x1427894a0
// BSScript::ByteCode::Argument::ReleaseBitStream   bsscriptbytecode.cpp:502
namespace f4m_1427894b0 {
// BSScript::ByteCode::Argument::ReleaseBitStream: steps a bit reader over one packed instruction argument, releasing the
// pool reference of a string payload.

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    ~BSFixedString();

    BSStringPool::Entry* pData;    // 00
};

class BSBitReader
{
public:
    unsigned __int64 Read(unsigned __int64 auiBits);

    // Reads up to 64 - 7 bits without a call.
    __forceinline unsigned __int64 ReadInline(unsigned __int64 auiBits)
    {
        unsigned __int64* pData = pPtr;
        unsigned __int64 uiEnd = uiBitOffset + auiBits;
        unsigned __int64 uiValue = *pData >> uiBitOffset;
        if (uiEnd > 64)
            uiValue += pData[1] << (64 - uiBitOffset);
        uiBitOffset = uiEnd & 63;
        pPtr = pData + (uiEnd >> 6);
        return uiValue & ((1ui64 << auiBits) - 1);
    }

    void Skip(__int64 aiBits)
    {
        __int64 iEnd = uiBitOffset + aiBits;
        pPtr += iEnd >> 6;
        uiBitOffset = iEnd & 63;
    }

    unsigned __int64* pPtr;          // 00
    unsigned __int64 uiBitOffset;    // 08
};

namespace BSScript
{
    namespace ByteCode
    {
        class Argument
        {
        public:
            enum Type
            {
                kNone = 0,
                kNullType = 1,
                kObject = 2,
                kIdentifier = 3,
                kInt = 4,
                kBool = 5,
                kLocalVar = 6,
                kMemberVar = 7,
                kFloat = 8
            };

            static void ReleaseBitStream(BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

            Type kType;            // 00
            char cValBuffer[8];    // 04
        };
    }
}

// src: PC_PDB_2019 0x1427894b0
void BSScript::ByteCode::Argument::ReleaseBitStream(BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits)
{
    switch ((Type)arStream.ReadInline(4))
    {
    case kNullType:
    case kObject:
    case kFloat:
    {
        BSFixedString kString;
        kString.pData = reinterpret_cast<BSStringPool::Entry*>(arStream.ReadInline(62) << 2);
        break;
    }
    case kIdentifier:
    {
        unsigned int uiLow = (unsigned int)arStream.Read(6);
        if (uiLow & 0x20)
            break;
        unsigned int uiIndex = ((unsigned int)arStream.Read(9) << 5) + uiLow;
        if (uiIndex & 0x2000)
            break;
        arStream.Skip(19);
        break;
    }
    case kInt:
        arStream.Skip(32);
        break;
    case kBool:
        arStream.Skip(1);
        break;
    case kLocalVar:
        arStream.Skip(auiLocalVarBits);
        break;
    case kMemberVar:
        arStream.Skip(auiMemberVarBits);
        break;
    }
}
}   // namespace f4m_1427894b0

// @f4 0x142789630
// BSScript::ByteCode::Argument::SkipBitStream   bsscriptbytecode.cpp:622
namespace f4m_142789640 {
// BSScript::ByteCode::Argument::SkipBitStream: steps a bit reader over one packed instruction argument (a 4-bit type,
// then the type's payload) without decoding it.

class BSBitReader
{
public:
    unsigned __int64 Read(unsigned __int64 auiBits);

    // Reads up to 64 - 7 bits without a call.
    unsigned __int64 ReadInline(unsigned __int64 auiBits)
    {
        unsigned __int64* pData = pPtr;
        unsigned __int64 uiEnd = uiBitOffset + auiBits;
        unsigned __int64 uiValue = *pData >> uiBitOffset;
        if (uiEnd > 64)
            uiValue += pData[1] << (64 - uiBitOffset);
        uiBitOffset = uiEnd & 63;
        pPtr = pData + (uiEnd >> 6);
        return uiValue & ((1ui64 << auiBits) - 1);
    }

    void Skip(__int64 aiBits)
    {
        __int64 iEnd = uiBitOffset + aiBits;
        pPtr += iEnd >> 6;
        uiBitOffset = iEnd & 63;
    }

    unsigned __int64* pPtr;          // 00
    unsigned __int64 uiBitOffset;    // 08
};

namespace BSScript
{
    namespace ByteCode
    {
        class Argument
        {
        public:
            enum Type
            {
                kNone = 0,
                kNullType = 1,
                kObject = 2,
                kIdentifier = 3,
                kInt = 4,
                kBool = 5,
                kLocalVar = 6,
                kMemberVar = 7,
                kFloat = 8
            };

            static void SkipBitStream(BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

            Type kType;            // 00
            char cValBuffer[8];    // 04
        };
    }
}

// src: PC_PDB_2019 0x142789640
void BSScript::ByteCode::Argument::SkipBitStream(BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits)
{
    switch ((Type)arStream.ReadInline(4))
    {
    case kNullType:
    case kObject:
    case kFloat:
        arStream.Skip(62);
        break;
    case kIdentifier:
    {
        unsigned int uiLow = (unsigned int)arStream.Read(6);
        if (uiLow & 0x20)
            break;
        unsigned int uiIndex = (unsigned int)((arStream.Read(9) << 5) + uiLow);
        if (uiIndex & 0x2000)
            break;
        arStream.Skip(19);
        break;
    }
    case kInt:
        arStream.Skip(32);
        break;
    case kBool:
        arStream.Skip(1);
        break;
    case kLocalVar:
        arStream.Skip(auiLocalVarBits);
        break;
    case kMemberVar:
        arStream.Skip(auiMemberVarBits);
        break;
    }
}
}   // namespace f4m_142789640

// @f4 0x142789760
// BSScript::ByteCode::Argument::GetBitStreamSize   bsscriptbytecode.cpp:568
namespace f4m_142789770 {
// src: PC_PDB_2019 0x142789770
// BSScript::ByteCode::Argument::GetBitStreamSize

namespace BSScript
{
namespace ByteCode
{

class Argument
{
public:
    int32_t type;
    int32_t value;

    uint32_t GetBitStreamSize(uint32_t auiLocalVarBits, uint32_t auiMemberVarBits) const;
};

uint32_t Argument::GetBitStreamSize(uint32_t auiLocalVarBits, uint32_t auiMemberVarBits) const
{
    uint32_t uiSize = 4;
    switch (type)
    {
    case 1:
    case 2:
    case 8:
        uiSize = 0x42;
        break;
    case 3:
        {
            int32_t iValue = value;
            uint32_t uiValue;
            if (iValue >= 0)
                uiValue = static_cast<uint32_t>(iValue) * 2;
            else
                uiValue = 0xFFFFFFFE - static_cast<uint32_t>(iValue) * 2;
            uiSize = 0xA;
            if (uiValue >= 0x20)
            {
                uiValue &= 0xFFFFFFE0;
                uiSize = 0x13;
                if (uiValue >= 0x2000)
                    uiSize = 0x26;
            }
        }
        break;
    case 4:
        uiSize = 0x24;
        break;
    case 5:
        uiSize = 5;
        break;
    case 6:
        uiSize = auiLocalVarBits + 4;
        break;
    case 7:
        uiSize = auiMemberVarBits + 4;
        break;
    }
    return uiSize;
}

} // namespace ByteCode
} // namespace BSScript
}   // namespace f4m_142789770

// @f4 0x1427898d0
// BSScript::ByteCode::Argument::WriteToStorage   bsscriptbytecode.cpp:702
namespace f4m_1427898e0 {
namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
struct StreamBuffer {
  size_t Capacity;
  MemoryManager::AutoScrapBuffer Buffer;
  unsigned char *pHead;
};
} // namespace BSStorageDefs

class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual int Seek(unsigned __int64, int) const = 0;
  virtual int Read(unsigned __int64, unsigned char *) const = 0;
  virtual int Write(unsigned __int64, const unsigned char *) = 0;
  unsigned references;

  BSStorageDefs::StreamBuffer *upStreamBuffer;
  bool UseStreamBuffer;

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
  template <class T> BSStorageDefs::ErrorCode Write(T akValue);
  template <class T> int WriteData(T value) {
    int error;
    if (UseStreamBuffer && upStreamBuffer) {
      error = PrepareStreamBuffer(sizeof(T));
      if (!error) {
        BSStorageDefs::StreamBuffer *active = upStreamBuffer;
        *reinterpret_cast<T *>(active->pHead) = value;
        active->pHead += sizeof(T);
      }
    } else {
      error = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    }
    return error;
  }
};

namespace BSScript {
namespace Internal {
class WritableStringTable {
public:
  bool WriteString(BSStorage &arOutput, const BSFixedString &aString) const;
};
} // namespace Internal

} // namespace BSScript

extern void BSFixedString_ctor_3(BSFixedString *);
extern void BSFixedString_ctor(BSFixedString *, const char *);
extern void BSFixedString_dtor(BSFixedString *);
extern BSFixedString &BSFixedString_op_assign(BSFixedString *, const BSFixedString &);
extern void QEmptyString_2_destroy_empty();
extern unsigned DAT_1458d4178;
extern BSFixedString DAT_1458d4170;

namespace BSScript {
namespace ByteCode {
struct ScopedString : BSFixedString {
  ScopedString() { BSFixedString_ctor_3(this); }
  ~ScopedString() { BSFixedString_dtor(this); }
};

class Argument {
  enum Type {
    None,
    Identifier,
    String,
    Integer,
    Float,
    Boolean,
    Local,
    Member,
    Property
  };
  Type kType;
  char cValBuffer[8];
  template <Type T> __forceinline void GetString(BSFixedString &out) const {
    if (kType != T) {
      if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, "");
        atexit(QEmptyString_2_destroy_empty);
      }
      BSFixedString_op_assign(&out, DAT_1458d4170);
    } else
      BSFixedString_op_assign(&out, *reinterpret_cast<const BSFixedString *>(cValBuffer));
  }

public:
  bool WriteToStorage(const Internal::WritableStringTable &, BSStorage &) const
      throw(); // Q14: serialization has no unwind frame
};

// src: PC_PDB_2019 0x1427898e0
bool Argument::WriteToStorage(
    const Internal::WritableStringTable &akStringTable,
    BSStorage &arkOutput) const throw() {
  bool success = arkOutput.WriteData(static_cast<unsigned char>(kType)) == 0;
  switch (kType) {
  case None:
    break;
  case Identifier: {
    ScopedString sstring;
    GetString<Identifier>(sstring);
    success = success && akStringTable.WriteString(arkOutput, sstring);
    break;
  }
  case String: {
    ScopedString sstring;
    GetString<String>(sstring);
    success = success && akStringTable.WriteString(arkOutput, sstring);
    break;
  }
  case Property: {
    ScopedString sstring;
    GetString<Property>(sstring);
    success = success && akStringTable.WriteString(arkOutput, sstring);
    break;
  }
  case Integer:
    success =
        success && !arkOutput.Write(*reinterpret_cast<const int *>(cValBuffer));
    break;
  case Float:
    success = success &&
              !arkOutput.Write(*reinterpret_cast<const float *>(cValBuffer));
    break;
  case Boolean: {
    bool value = *reinterpret_cast<const int *>(cValBuffer) != 0;
    success =
        success && !arkOutput.Write(static_cast<unsigned char>(value ? 1 : 0));
    break;
  }
  default:
    success = false;
  }
  return success;
}
} // namespace ByteCode
} // namespace BSScript
}   // namespace f4m_1427898e0

// @f4 0x14278a030
// BSScript::ByteCode::PackedInstructionStream::PackedInstructionStream   bsscriptbytecode.cpp:867
namespace f4m_14278a040 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* ByteCode_PackedInstructionStream_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_14278a040

// @f4 0x14278a050
// BSScript::ByteCode::PackedInstructionStream::~PackedInstructionStream   bsscriptbytecode.cpp:871
namespace f4m_14278a060 {
void ByteCode_PackedInstructionStream_RemoveInstructions();

void ByteCode_PackedInstructionStream_dtor(void)
{
    ByteCode_PackedInstructionStream_RemoveInstructions();
    return;
}
}   // namespace f4m_14278a060

// @f4 0x14278a060
// BSScript::ByteCode::PackedInstructionStream::Adopt   bsscriptbytecode.cpp:879
namespace f4m_14278a070 {
extern "C" void ByteCode_PackedInstructionStream_RemoveInstructions(void* self);

struct Cls_14278a070 {
    uint32_t f00;
    uint16_t f04;
    uint8_t f06;
    uint8_t f07;
    void* f08;
};

extern "C" uint32_t ByteCode_PackedInstructionStream_Adopt(Cls_14278a070* self, Cls_14278a070* src)
{
    ByteCode_PackedInstructionStream_RemoveInstructions(self);
    self->f00 = src->f00;
    self->f04 = src->f04;
    self->f06 = src->f06;
    self->f07 = src->f07;
    self->f08 = src->f08;
    src->f00 = 0;
    src->f04 = 0;
    src->f06 = 0;
    src->f07 = 0;
    src->f08 = nullptr;
    return 0;
}
}   // namespace f4m_14278a070

// @f4 0x14278a0c0
// BSScript::ByteCode::PackedInstructionStream::GetInstructionCount   bsscriptbytecode.cpp:920
namespace f4m_14278a0d0 {
extern void ByteCode_PackedInstructionStream_GetInstructionNumberForOffset(void* context, unsigned int value);
void ByteCode_PackedInstructionStream_GetInstructionCount(unsigned int* value)
{
    ByteCode_PackedInstructionStream_GetInstructionNumberForOffset(value, *value);
}
}   // namespace f4m_14278a0d0

// @f4 0x14278a0d0
// BSScript::ByteCode::PackedInstructionStream::GetOffsetForInstructionNumber   bsscriptbytecode.cpp:962
namespace f4m_14278a0e0 {
// src: PC_PDB_2019 0x14278a0e0 (BSScript::ByteCode::PackedInstructionStream::GetOffsetForInstructionNumber, BSScript/BSScriptByteCode.cpp)
// Walks the packed instruction bits and returns the bit offset where the given instruction starts
// (the end of the stream if it is past the end or the stream is malformed).

// src: PC_PDB_2019 (BSBitReader: reads a bit stream a 64-bit word at a time)
class BSBitReader
{
public:
    BSBitReader(const void* apData, unsigned int auiBitOffset)
        : pCurrent((const uint64_t*)apData + (auiBitOffset >> 6)), uiBit(auiBitOffset & 63)
    {
    }

    unsigned int GetBitOffset(const void* apStart) const
    {
        return (unsigned int)(((const char*)pCurrent - (const char*)apStart) * 8 + uiBit);
    }

    const uint64_t* pCurrent;   // 00
    uint64_t uiBit;             // 08
};

namespace BSScript
{
namespace ByteCode
{
    // src: PC_PDB_2019 (BSScript::ByteCode::Argument)
    class Argument
    {
    public:
        static void SkipBitStream(BSBitReader& arStream, unsigned int auiA, unsigned int auiB);
    };

    // src: PC_PDB_2019 (BSScript::ByteCode::PackedInstructionStream)
    class PackedInstructionStream
    {
    public:
        unsigned int GetOffsetForInstructionNumber(unsigned int auiInstructionNumber) const;

    private:
        bool ScanInstruction(BSBitReader& arStream, void (*apArgumentFunc)(BSBitReader&, unsigned int, unsigned int)) const;

        unsigned int uiNumInstructionBits;      // 00
        unsigned short usJumpTargetBitCount;    // 04
        unsigned char ubLocalVariableBitCount;  // 06
        unsigned char ubMemberVariableBitCount; // 07
        void* pkInstructions;                   // 08
    };

    unsigned int PackedInstructionStream::GetOffsetForInstructionNumber(unsigned int auiInstructionNumber) const
    {
        unsigned int uiInstruction = 0;
        const void* pStart = pkInstructions;
        BSBitReader stream(pStart, 0);
        bool bValid = true;
        while (bValid && stream.GetBitOffset(pStart) < uiNumInstructionBits && uiInstruction < auiInstructionNumber)
        {
            ++uiInstruction;
            bValid = ScanInstruction(stream, Argument::SkipBitStream);
        }

        if (!bValid || stream.GetBitOffset(pStart) >= uiNumInstructionBits)
            stream = BSBitReader(pStart, uiNumInstructionBits);

        return stream.GetBitOffset(pStart);
    }
}
}
}   // namespace f4m_14278a0e0

// @f4 0x14278a1a0
// BSScript::ByteCode::PackedInstructionStream::GetInstructionNumberForOffset   bsscriptbytecode.cpp:932
namespace f4m_14278a1b0 {
// src: PDB 1.10.155

class BSBitReader
{
public:
    const uint8_t* m_pData;
    uint64_t m_uiBit;
};

namespace BSScript
{
namespace ByteCode
{
class Argument
{
public:
    static void SkipBitStream(BSBitReader& reader, uint32_t arg1, uint32_t arg2);
};

class PackedInstructionStream
{
public:
    int32_t GetInstructionNumberForOffset(uint32_t offset) const;

private:
    bool ScanInstruction(BSBitReader& reader, void (*skipBitStream)(BSBitReader&, uint32_t, uint32_t)) const;

    uint8_t m_reserved[8];
    const uint8_t* m_pData;
};

int32_t PackedInstructionStream::GetInstructionNumberForOffset(uint32_t offset) const
{
    const uint8_t* data = m_pData;
    uint32_t number = 0;
    bool ok = true;
    BSBitReader reader = { data, 0 };

    while (ok && static_cast<uint32_t>(static_cast<uint32_t>(reader.m_pData - data) * 8 + reader.m_uiBit) < offset)
    {
        ++number;
        ok = ScanInstruction(reader, &Argument::SkipBitStream);
    }

    if (ok && static_cast<uint32_t>(static_cast<uint32_t>(reader.m_pData - data) * 8 + reader.m_uiBit) == offset)
        return number;

    return -1;
}
}
}
}   // namespace f4m_14278a1b0

// @f4 0x14278a240
// BSScript::ByteCode::PackedInstructionStream::InstructionFunctor::~InstructionFunctor   bsscriptbytecode.cpp:1106
namespace f4m_14278a250 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143082010[];
}

void PackedInstructionStream_InstructionFunctor_dtor(void* self)
{
    *(void**)self = DAT_143082010;
}
}   // namespace f4m_14278a250

// @f4 0x14278a5e0
// BSScript::ByteCode::PackedInstructionStream::GetChecksum   bsscriptbytecode.cpp:1251
namespace f4m_14278a5f0 {
struct BitArrayView
{
    uint32_t bitCount;
    const uint32_t* words;

    uint32_t ByteCode_PackedInstructionStream_GetChecksum() const;
};

void BSCRC32_GenerateCRC(uint32_t* checksum, const void* data, uint32_t bytes, uint32_t seed);

uint32_t BitArrayView::ByteCode_PackedInstructionStream_GetChecksum() const
{
    const uint32_t* data = words;
    uint32_t checksum = 0;
    if (data && bitCount)
    {
        const uint32_t bytes = ((bitCount + 31) >> 3) & ~3u;
        BSCRC32_GenerateCRC(&checksum, data, bytes, 0);
        return checksum;
    }
    return 0;
}
}   // namespace f4m_14278a5f0

// @f4 0x14278a630
// BSScript::ByteCode::PackedInstructionStream::PackedInstructionStream   bsscriptbytecode.cpp:861
namespace f4m_14278a640 {
struct Key_14278a640 {
    uint32_t id;     // 00
    uint16_t index;  // 04
    uint8_t a;       // 06
    uint8_t b;       // 07
    void* object;    // 08
};

// Fills in all the fields.
Key_14278a640* ByteCode_PackedInstructionStream_ctor_2(Key_14278a640* key, void* object, uint32_t id, uint16_t index, uint8_t a, uint8_t b)
{
    key->id = id;
    key->index = index;
    key->a = a;
    key->object = object;
    key->b = b;
    return key;
}
}   // namespace f4m_14278a640

// @f4 0x14278a660
// BSScript::ByteCode::PackedInstructionStream::ScanInstruction   bsscriptbytecode.cpp:994
namespace f4m_14278a670 {
class BSBitReader {
public:
    unsigned __int64* pPtr;
    unsigned __int64 uiBitOffset;

    unsigned __int64 Read(unsigned __int64 auiBits);

    unsigned __int64 ReadBits(unsigned __int64 auiBits)
    {
        unsigned __int64 end = uiBitOffset + auiBits;
        unsigned __int64 bits = *pPtr >> uiBitOffset;
        if (end > 64)
            bits += pPtr[1] << (64 - uiBitOffset);
        unsigned __int64* next = pPtr + (end >> 6);
        uiBitOffset = end & 0x3f;
        pPtr = next;
        return bits & 0x3f;
    }
};

namespace BSScript {
namespace ByteCode {

class PackedInstructionStream {
public:
    unsigned int uiNumInstructionBits;
    unsigned short usJumpTargetBitCount;
    unsigned char ubLocalVariableBitCount;
    unsigned char ubMemberVariableBitCount;
    void* pkInstructions;

    bool ScanInstruction(BSBitReader& arStream, void (*apFunc)(BSBitReader&, unsigned int, unsigned int)) const;
};

// src: PC_PDB_2019 0x14278a670
bool PackedInstructionStream::ScanInstruction(BSBitReader& arStream, void (*apFunc)(BSBitReader&, unsigned int, unsigned int)) const
{
    bool ok = true;
    int opcode = (int)arStream.ReadBits(6);

    switch (opcode) {
    case 40:
    case 41:
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
    case 34:
    case 35:
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
    case 15: case 16: case 17: case 18: case 19:
    case 27: case 28: case 29: case 32: case 33: case 36: case 38: case 39:
    case 42: case 43: case 45:
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
    case 10: case 11: case 12: case 13: case 14: case 30: case 31:
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
    case 26: case 37: case 44: case 46:
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
    case 0:
        break;
    case 20: {
        unsigned __int64 off = arStream.uiBitOffset + usJumpTargetBitCount;
        arStream.pPtr += (__int64)off >> 6;
        arStream.uiBitOffset = off & 0x3f;
        break;
    }
    case 21:
    case 22: {
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
        unsigned __int64 off = arStream.uiBitOffset + usJumpTargetBitCount;
        arStream.pPtr += (__int64)off >> 6;
        arStream.uiBitOffset = off & 0x3f;
        break;
    }
    case 23:
    case 24:
    case 25: {
        unsigned __int64 count = arStream.Read(9);
        if (opcode != 24)
            apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
        for (unsigned int i = 0; i < count; ++i)
            apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
        break;
    }
    default:
        ok = false;
        break;
    }
    return ok;
}

} // namespace ByteCode
} // namespace BSScript
}   // namespace f4m_14278a670

// @f4 0x14278a870
// BSScript::ByteCode::PackedInstructionStream::RemoveInstructions   bsscriptbytecode.cpp:898
namespace f4m_14278a880 {
typedef uint64_t code_t(...);


extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_Deallocate(uint64_t, uint64_t, int);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void ByteCode_Argument_ReleaseBitStream(int64_t *a1,uint32_t a2,uint64_t a3);
uint64_t ByteCode_PackedInstructionStream_ScanInstruction(int64_t a1,int64_t *a2,code_t *a3);

void ByteCode_PackedInstructionStream_RemoveInstructions(uint32_t *a1)
{
  uint64_t u1;
  char c2;
  uint64_t s18[2];
  
  u1 = *(uint64_t *)(a1 + 2);
  s18[1] = 0;
  s18[0] = u1;
  do {
    if ((uint32_t)((int)s18[1] + ((int)s18[0] - (int)u1) * 8) >= *a1) break;
    c2 = (char)(ByteCode_PackedInstructionStream_ScanInstruction((int64_t)(a1),(int64_t *)(s18),(code_t (__cdecl *))(ByteCode_Argument_ReleaseBitStream)));
  } while (c2 != '\0');
  u1 = *(uint64_t *)(a1 + 2);
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(&DAT_1438cc980),(uint64_t)(&DAT_1438cce00));
  }
  MemoryManager_Deallocate((uint64_t)(&DAT_1438cc980),u1,0);
  a1[2] = 0;
  a1[3] = 0;
  a1[0] = 0;
  a1[1] = 0;
  return;
}
}   // namespace f4m_14278a880

// @f4 0x14278a930
// BSScript::ByteCode::Argument::Argument   bsscriptbytecode.h:223
namespace f4m_14278a940 {
namespace BSScript
{
namespace ByteCode
{
class Argument
{
public:
    enum Type
    {
        kNone = 0
    };

    Argument(Argument&& arOther);
    void Swap(Argument& arOther);

    Type kType;                                             // +0x00
    char cValBuffer[8];                                     // +0x04
};
}
}

// src: PC_PDB_2019 0x14278a940
BSScript::ByteCode::Argument::Argument(BSScript::ByteCode::Argument&& arOther)
    : kType(kNone)
{
    memset(cValBuffer, 0, sizeof(cValBuffer));
    Swap(arOther);
}
}   // namespace f4m_14278a940

// @f4 0x14278a960
// BSScript::ByteCode::Argument::operator=   bsscriptbytecode.h:243
namespace f4m_14278a970 {
void ByteCode_Argument_Swap(void* apThis);

void* ByteCode_Argument_op_assign_2(void* apThis)
{
	ByteCode_Argument_Swap(apThis);
	return apThis;
}
}   // namespace f4m_14278a970

// @f4 0x14278a980
// BSScript::ByteCode::PackedInstructionStream::InstructionFunctor::`scalar deleting destructor'
namespace f4m_14278a990 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143082010[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* PackedInstructionStream_InstructionFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143082010;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14278a990

// @f4 0x142b490d0
// `dynamic initializer for 'BSScript::ByteCode::Argument::NoneArgument''   bsscriptbytecode.cpp:21
namespace f4m_142b490e0 {
struct GlobalState_142b490e0 {
    union {
        uint64_t qwordValue;  
        uint32_t dwordValue;  
    };
};

extern GlobalState_142b490e0 DAT_14671eae4;
extern uint8_t destroy_NoneArgument;

void atexit_f(void* state);

void init_NoneArgument() {
    DAT_14671eae4.qwordValue = 0;
    DAT_14671eae4.dwordValue = 0;
    atexit_f(&destroy_NoneArgument);
}
}   // namespace f4m_142b490e0

// @f4 0x142b490f0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b49100 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142b49100

// @f4 0x142b49120
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b49130 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142b49130

// @f4 0x142b49150
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b49160 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142b49160

// @f4 0x142b49180
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b49190 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142b49190

// @f4 0x142b491b0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b491c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142b491c0

// @f4 0x142c07b80
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c07b90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c07b90

// @f4 0x142c07b90
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c07ba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c07ba0

// @f4 0x142c07ba0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c07bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c07bb0

// @f4 0x142c07bb0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c07bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c07bc0

// @f4 0x142c07bc0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c07bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c07bd0
