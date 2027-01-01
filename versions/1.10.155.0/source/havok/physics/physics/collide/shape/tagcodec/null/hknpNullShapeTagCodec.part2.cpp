#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x14176a6c0
// hknpNullShapeTagCodec::hknpNullShapeTagCodec   hknpnullshapetagcodec.cpp:14
namespace f4m_14176a6d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142dc4808[];

Object* hknpNullShapeTagCodec_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142dc4808;
    return apArg1;
}
}   // namespace f4m_14176a6d0

// @f4 0x14176a6e0
// hknpNullShapeTagCodec::decode   hknpnullshapetagcodec.cpp:21
namespace f4m_14176a6f0 {
class hkBaseObject {
public:
    virtual void hknpNullShapeTagCodec_decode();
};

// src: PC_PDB_2019 0x14176a6f0
void hkBaseObject::hknpNullShapeTagCodec_decode() {}
}   // namespace f4m_14176a6f0

// @f4 0x14176a700
// hknpShapeTagCodec::hknpShapeTagCodec   hknpshapetagcodec.h:44
namespace f4m_14176a710 {
// src: PC_PDB_2019 0x14176a710 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct hkEnum_enum_hknpShapeTagCodec_Type_unsigned_char
{
    hkEnum_enum_hknpShapeTagCodec_Type_unsigned_char(uint8_t aunk00) : unk00(aunk00) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};
    hknpShapeTagCodec(hknpShapeTagCodec::Type);

    hkEnum_enum_hknpShapeTagCodec_Type_unsigned_char m_type;   // 10 hkEnum<enum hknpShapeTagCodec::Type,unsigned char>
};

hknpShapeTagCodec::hknpShapeTagCodec(hknpShapeTagCodec::Type type)
    : m_type((uint8_t)type)
{
}
}   // namespace f4m_14176a710
