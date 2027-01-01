#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <algorithm>

// @f4 0x1417c4710
// hkClassMember::getArrayType   hkclassmember.cpp:346
namespace f4m_1417c4720 {
struct Record_1417c4720
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned char unk18;
    unsigned char value;
};
unsigned char hkClassMember_getArrayType(const Record_1417c4720* record)
{
    return record->value;
}
}   // namespace f4m_1417c4720

// @f4 0x1417c4cf0
// hkClassMember::getEnumValue   hkclassmember.cpp:407
namespace f4m_1417c4d00 {
struct FlagPair_1417c4d00
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t first;   
    uint8_t second;  
};

void hkVariantDataUtil_getInt(uint8_t first, uint8_t second, void* arg);

void hkClassMember_getEnumValue(FlagPair_1417c4d00* self, void* arg)
{
    hkVariantDataUtil_getInt(self->first, self->second, arg);
}
}   // namespace f4m_1417c4d00

// @f4 0x1417c4d10
// hkClassMember::setEnumValue   hkclassmember.cpp:412
namespace f4m_1417c4d20 {
extern void hkVariantDataUtil_setInt(uint64_t, uint64_t, uint64_t, uint64_t);

void hkClassMember_setEnumValue(int64_t argument1,uint64_t argument2,int argument3)
{
  hkVariantDataUtil_setInt((uint64_t)(*(uint8_t *)(argument1 + 0x18)), (uint64_t)(*(uint8_t *)(argument1 + 0x19)), (uint64_t)(argument2), (uint64_t)((int64_t)argument3));
  return;
}
}   // namespace f4m_1417c4d20

// @f4 0x1417c5190
// isSimpleType   hkclassmember.cpp:242
namespace f4m_1417c51a0 {
// src: PC_PDB_2019 0x1417c51a0
bool isSimpleType_f(int type)
{
    return type == 0 || type == 1 || type == 2 || type == 3 || type == 4 ||
           type == 5 || type == 6 || type == 7 || type == 8 || type == 9 ||
           type == 10 || type == 11 || type == 12 || type == 13 || type == 14 ||
           type == 15 || type == 16 || type == 17 || type == 18 || type == 19 ||
           type == 28 || type == 29 || type == 30 || type == 32 || type == 33;
}
}   // namespace f4m_1417c51a0

// @f4 0x1417c51c0
// getSimpleTypeName   hkclassmember.cpp:251
namespace f4m_1417c51d0 {
extern void* ClassMemberProperties;
void hkStringBuf_op_assign(void* buffer, void* name);
void hkStringBuf_printf(void* buffer, const char* format, void* name, int index);

void getSimpleTypeName_f(int index, int kind, void* buffer)
{
    if (kind == 0)
    {
        void* name = ((void**)&ClassMemberProperties)[index * 3 + 1];
        return hkStringBuf_op_assign(buffer, name);
    }

    void* name = ((void**)&ClassMemberProperties)[index * 3 + 1];
    return hkStringBuf_printf(buffer, "%s[%i]", name, kind);
}
}   // namespace f4m_1417c51d0
