#include "f4_common.h"
#include <xmmintrin.h>
#include <cstdint>
#include <intrin.h>
#include <new>
#include <emmintrin.h>

// @f4 0x141e1a940
// hknpFixedClosestHitCollector::hasHit   hknpfixedclosesthitcollector.cpp:12
namespace f4m_141e1a950 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


bool hknpFixedClosestHitCollector_hasHit(Object* apArg1)
{
    return (apArg1->m28 != 0);
}
}   // namespace f4m_141e1a950

// @f4 0x141e1a950
// hknpFixedClosestHitCollector::getNumHits   hknpfixedclosesthitcollector.cpp:14
namespace f4m_141e1a960 {
// src: PC_PDB_2019 0x141e1a960
class hknpFixedClosestHitCollector {
public:
    virtual int getNumHits() const;
};

int hknpFixedClosestHitCollector::getNumHits() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x28);
}
}   // namespace f4m_141e1a960

// @f4 0x141e1a960
// hknpFixedClosestHitCollector::getHits   hknpfixedclosesthitcollector.cpp:16
namespace f4m_141e1a970 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * hknpFixedClosestHitCollector_getHits();
};

// hknpFixedClosestHitCollector_getHits: returns the pointer stored at offset 0x20 of the object.
void * Object20::hknpFixedClosestHitCollector_getHits()
{
    return this->unk20;
}
}   // namespace f4m_141e1a970

// @f4 0x141e1a970
// hknpFixedClosestHitCollector::reset   hknpfixedclosesthitcollector.cpp:18
namespace f4m_141e1a980 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern __m128 DAT_143828670;

struct hknpFixedClosestHitCollector
{
    uint64_t unknown000;
    uint32_t unknown008;
    uint32_t unknown00c;
    __m128 unknown010;
    uint64_t unknown020;
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
    uint32_t unknown034;
};

void hknpFixedClosestHitCollector_reset(hknpFixedClosestHitCollector* object)
{
    object->unknown028 = 0;
    __m128 value = DAT_143828670;
    object->unknown008 = 0;
    object->unknown030 = 0x7fffffff;
    object->unknown010 = value;
}
}   // namespace f4m_141e1a980
