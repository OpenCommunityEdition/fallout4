#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x1422f6950
// Scaleform::WStringBuffer::WStringBuffer   sf_wstring.cpp:24
namespace f4m_1422f6960 {
extern uint64_t Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

uint64_t * Scaleform_WStringBuffer_ctor(uint64_t *argument1,int64_t *argument2)
{
  char value1;

  *argument1 = 0;
  argument1[1] = 0;
  argument1[2] = 0;
  argument1[3] = 0;
  if (*argument2 != 0) {
    value1 = (char)Scaleform_WStringBuffer_Resize((uint64_t)(argument1), (uint64_t)(argument2[1] + 1));
    if (value1 != '\0') {
      memcpy((void *)(*argument1), (const void *)(*argument2), (size_t)(argument2[1] * 2 + 2));
    }
  }
  return argument1;
}
}   // namespace f4m_1422f6960

// @f4 0x1422f6a40
// Scaleform::WStringBuffer::operator=   sf_wstring.cpp:72
namespace f4m_1422f6a50 {
extern void Scaleform_UTF8Util_DecodeString(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_String_GetLength(uint64_t);
extern uint64_t Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

uint64_t * Scaleform_WStringBuffer_op_assign_2(uint64_t *argument1,uint64_t *argument2)
{
  char value1;
  int64_t value2;

  value2 = Scaleform_String_GetLength((uint64_t)(argument2));
  value1 = (char)Scaleform_WStringBuffer_Resize((uint64_t)(argument1), (uint64_t)(value2));
  if ((value1 != '\0') && (value2 != 0)) {
    Scaleform_UTF8Util_DecodeString((uint64_t)(*argument1), (uint64_t)((int64_t)(*argument2 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument2 & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  }
  return argument1;
}
}   // namespace f4m_1422f6a50

// @f4 0x1422f6b10
// Scaleform::WStringBuffer::operator=   sf_wstring.cpp:88
namespace f4m_1422f6b20 {
uint64_t Scaleform_SFwcslen(const uint16_t* str);
bool Scaleform_WStringBuffer_Resize(void* string, uint64_t length);

struct String_1422f6b20
{
    uint16_t* data;
};

static inline uint64_t CountChars_1422f6b20(const uint16_t* str)
{
    uint64_t length = 0;
    while (*str != 0)
    {
        ++str;
        ++length;
    }
    return length;
}

String_1422f6b20* Scaleform_WStringBuffer_op_assign_4(String_1422f6b20* string, const uint16_t* source)
{
    uint64_t length = CountChars_1422f6b20(source);

    if (length == 0xFFFFFFFFFFFFFFFFULL)
        length = Scaleform_SFwcslen(source);

    if (Scaleform_WStringBuffer_Resize(string, length) && length != 0)
        memcpy(string->data, source, length * 2 + 2);

    return string;
}
}   // namespace f4m_1422f6b20

// @f4 0x1422f6b90
// Scaleform::WStringBuffer::Resize   sf_wstring.cpp:38
namespace f4m_1422f6ba0 {
namespace Scaleform {
class WStringBuffer;
}
namespace Scaleform {
class WStringBuffer {
public:
    bool Resize(unsigned __int64 size);
};
}

extern int64_t * Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x1422f6ba0
bool Scaleform::WStringBuffer::Resize(unsigned __int64 size)
{
    uint8_t *self = (uint8_t *)this;
    int64_t v1;
    int64_t v2;

    if ((size > *(uint64_t *)(self + 8)) && (size >= *(uint64_t *)(self + 0x18))) {
        v2 = (*(int64_t (**)(int64_t *, uint64_t, uint64_t))(*Scaleform_Memory_pGlobalHeap + 0x50))(Scaleform_Memory_pGlobalHeap,size * 2 + 2,0);
        if (v2 != 0) {
            if (*(int64_t *)self != 0) {
                memcpy((void *)(v2),(const void *)(*(int64_t *)self),*(int64_t *)(self + 8) * 2 + 2);
            }
            *(uint16_t *)(v2 + size * 2) = 0;
            v1 = *(int64_t *)self;
            if ((v1 != *(int64_t *)(self + 0x10)) && (v1 != 0)) {
                (*(void (**)(int64_t *, int64_t))(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,v1);
            }
            *(int64_t *)self = v2;
            *(uint64_t *)(self + 8) = size;
            return true;
        }
        return false;
    }
    if (*(int64_t *)self != 0) {
        *(uint16_t *)(*(int64_t *)self + size * 2) = 0;
    }
    *(uint64_t *)(self + 8) = size;
    return true;
}
}   // namespace f4m_1422f6ba0

// @f4 0x1422f6c60
// Scaleform::WStringBuffer::SetString   sf_wstring.cpp:97
namespace f4m_1422f6c70 {
extern void Scaleform_UTF8Util_DecodeString(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_UTF8Util_GetLength(uint64_t, uint64_t);
extern uint64_t Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

void Scaleform_WStringBuffer_SetString(uint64_t *argument1,int64_t argument2,int64_t argument3)
{
  uint64_t value1;
  char value2;

  if (argument3 == -1) {
    argument3 = -1;
    do {
      argument3 = argument3 + 1;
    } while (*(char *)(argument2 + argument3) != '\0');
  }
  value1 = Scaleform_UTF8Util_GetLength((uint64_t)(argument2), (uint64_t)(argument3));
  value2 = (char)Scaleform_WStringBuffer_Resize((uint64_t)(argument1), (uint64_t)(value1));
  if ((value2 != '\0') && (argument3 != 0)) {
    Scaleform_UTF8Util_DecodeString((uint64_t)(*argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  }
  return;
}
}   // namespace f4m_1422f6c70

// @f4 0x1422f6d30
// Scaleform::WStringBuffer::StripTrailingNewLines   sf_wstring.cpp:114
namespace f4m_1422f6d40 {
// void Scaleform::WStringBuffer::StripTrailingNewLines()
// src: PC_PDB_2019 0x1422f6d40
namespace Scaleform {

class WStringBuffer
{
public:
    wchar_t* pText;
    __int64 Length;
    void StripTrailingNewLines();
};

// src: PC_PDB_2019 0x1422f6d40
void WStringBuffer::StripTrailingNewLines()
{
    __int64 len = Length;
    if (len > 0 && pText[len - 1] == 0)
        --len;
    for (__int64 i = len - 1; i >= 0; --i)
    {
        if (pText[i] != '\n' && pText[i] != '\r')
            break;
        --Length;
        pText[i] = 0;
    }
}

}
}   // namespace f4m_1422f6d40
