#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421240b0
// Scaleform::StringBuffer::AppendChar   sf_string.cpp:940
namespace f4m_1421240c0 {
extern uint64_t security_cookie;
extern void Scaleform_UTF8Util_EncodeChar(uint64_t, uint64_t, uint64_t);
extern void Scaleform_StringBuffer_Resize(uint64_t, uint64_t);

void Scaleform_StringBuffer_AppendChar(int64_t *argument1,uint32_t argument2)
{
  int64_t value1;
  uint8_t buffer48 [32];
  int64_t frame28;
  uint8_t buffer20 [8];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer48;
  value1 = argument1[1];
  frame28 = 0;
  Scaleform_UTF8Util_EncodeChar((uint64_t)(buffer20), (uint64_t)(&frame28), (uint64_t)(argument2));
  Scaleform_StringBuffer_Resize((uint64_t)(argument1), (uint64_t)(frame28 + value1));
  memcpy((void *)(*argument1 + value1), (const void *)(buffer20), (size_t)(frame28));
  return;
}
}   // namespace f4m_1421240c0

// @f4 0x1421253d0
// Scaleform::String::InsertCharAt   sf_string.cpp:520
namespace f4m_1421253e0 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;

    namespace UTF8Util
    {
        void EncodeChar(char* pbuffer, SPInt* pindex, UInt32 ucs_character);
    }

    class String
    {
    public:
        struct DataDesc;

        UPInt InsertCharAt(UInt32 c, UPInt posAt);
        String& Insert(const char* substr, UPInt posAt, SPInt len);

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };
}

// Encodes the character as UTF-8 and inserts it at the given character position; returns its byte length.
// src: PC_PDB_2019 0x1421253e0
Scaleform::UPInt Scaleform::String::InsertCharAt(UInt32 c, UPInt posAt)
{
    char buf[8];
    SPInt index = 0;
    UTF8Util::EncodeChar(buf, &index, c);
    buf[(UPInt)index] = 0;
    Insert(buf, posAt, index);
    return (UPInt)index;
}
}   // namespace f4m_1421253e0

// @f4 0x142125450
// Scaleform::StringBuffer::InsertCharAt   sf_string.cpp:1036
namespace f4m_142125460 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;

    class MemoryHeap;

    namespace UTF8Util
    {
        void EncodeChar(char* pbuffer, SPInt* pindex, UInt32 ucs_character);
    }

    class StringBuffer
    {
    public:
        UPInt InsertCharAt(UInt32 c, UPInt posAt);
        void Insert(const char* substr, UPInt posAt, SPInt len);

        char* pData;
        UPInt Size;
        UPInt BufferSize;
        UPInt GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };
}

// Encodes the character as UTF-8 and inserts it at the given character position; returns its byte length.
// src: PC_PDB_2019 0x142125460
Scaleform::UPInt Scaleform::StringBuffer::InsertCharAt(UInt32 c, UPInt posAt)
{
    char buf[8];
    SPInt len = 0;
    UTF8Util::EncodeChar(buf, &len, c);
    buf[(UPInt)len] = 0;
    Insert(buf, posAt, len);
    return (UPInt)len;
}
}   // namespace f4m_142125460

// @f4 0x142125910
// Scaleform::String::ToLower   sf_string.cpp:463
namespace f4m_142125920 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

int SFtowlower(wchar_t charCode);

namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
void EncodeChar(char* pbuffer, SPInt* pindex, uint32_t ucsCharacter);
}

class String {
public:
    struct DataDesc {
        UPInt Size;
        volatile long RefCount;
        char Data[1];

        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
        UPInt GetSize() const { return Size & 0x7fffffffffffffffull; }
    };

    String();
    String ToLower() const;
    void AppendString(const char* putf8str, SPInt utf8StrSz);

    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<UPInt>(pData) & ~(UPInt)3); }

    DataDesc* pData;
};

}

extern Scaleform::String::DataDesc Scaleform_String_NullData;

namespace Scaleform {

inline String::String() {
    pData = &Scaleform_String_NullData;
    Scaleform_String_NullData.AddRef();
}

// src: PC_PDB_2019 0x142125920
String String::ToLower() const {
    DataDesc* data = GetData();
    const char* psrc = data->Data;
    const char* pend = psrc + data->GetSize();
    String str;
    char buffer[512];
    SPInt bufferOffset = 0;
    while (psrc < pend) {
        do {
            unsigned long c = UTF8Util::DecodeNextChar_Advance0(&psrc);
            UTF8Util::EncodeChar(buffer, &bufferOffset, SFtowlower(static_cast<wchar_t>(c)));
        } while (psrc < pend && bufferOffset < SPInt(sizeof(buffer) - 8));
        str.AppendString(buffer, bufferOffset);
        bufferOffset = 0;
    }
    return str;
}

}
}   // namespace f4m_142125920

// @f4 0x142125a00
// Scaleform::String::ToUpper   sf_string.cpp:439
namespace f4m_142125a10 {
namespace Scaleform {

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

} // namespace Scaleform

extern Scaleform::StringDataDesc Scaleform_String_NullData;

namespace Scaleform {

namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
void EncodeChar(char* pbuffer, int64_t* pindex, uint32_t ucsCharacter);
} // namespace UTF8Util

int32_t SFtowupper(wchar_t charCode);

class String {
public:
    typedef StringDataDesc DataDesc;

    union {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };

    String() {
        pData = &Scaleform_String_NullData;
        _InterlockedExchangeAdd(&Scaleform_String_NullData.RefCount, 1);
    }

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uint64_t>(3));
    }

    void AppendString(const char* putf8str, int64_t sz);
    String ToUpper() const;
};

// src: PC_PDB_2019 0x142125a10
String String::ToUpper() const {
    DataDesc* pdata = GetData();
    const char* psource = pdata->Data;
    const char* pend = psource + (pdata->Size & 0x7fffffffffffffffULL);
    String str;
    int64_t bufferOffset = 0;
    char buffer[512];

    while (psource < pend) {
        do {
            uint32_t c = UTF8Util::DecodeNextChar_Advance0(&psource);
            UTF8Util::EncodeChar(buffer, &bufferOffset, static_cast<uint32_t>(SFtowupper(static_cast<wchar_t>(c))));
        } while (psource < pend && bufferOffset < 512 - 8);
        str.AppendString(buffer, bufferOffset);
        bufferOffset = 0;
    }
    return str;
}

} // namespace Scaleform
}   // namespace f4m_142125a10
