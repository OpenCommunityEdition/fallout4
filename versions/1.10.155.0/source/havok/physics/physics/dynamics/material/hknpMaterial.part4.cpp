#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <cstdint>
#include <stdint.h>

// @f4 0x1414b0940
// hknpMaterial::hknpMaterial   hknpmaterial.cpp:38
namespace f4m_1414b0950 {
void hkStringPtr_ctor(void* apThis);

void* hknpMaterial_ctor(void* apThis)
{
	hkStringPtr_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1414b0950

// @f4 0x1414b0960
// hknpMaterial::hknpMaterial   hknpmaterial.cpp:43
namespace f4m_1414b0970 {
extern "C" void hkStringPtr_ctor_2(void* self, void* src);
extern "C" void hkStringPtr_op_assign(void* self, void* src);
extern "C" void hkString_memCpy(void* dst, void* src, uint64_t size);

extern "C" void* hknpMaterial_ctor_2(void* self, void* src)
{
    hkStringPtr_ctor_2(self, src);
    hkStringPtr_op_assign(self, src);
    hkString_memCpy(reinterpret_cast<uint8_t*>(self) + 8, reinterpret_cast<uint8_t*>(src) + 8, 0x48);
    return self;
}
}   // namespace f4m_1414b0970

// @f4 0x1414b0e00
// hknpRefMaterial::hknpRefMaterial   hknpmaterial.cpp:140
namespace f4m_1414b0e10 {
extern void* DAT_142dba168[];
void hknpMaterial_ctor(void* apThis);

void** hknpRefMaterial_ctor(void** apThis)
{
	*apThis = DAT_142dba168;
	hknpMaterial_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1414b0e10

// @f4 0x1414b0e30
// hknpMaterialDescriptor::hknpMaterialDescriptor   hknpmaterial.cpp:148
namespace f4m_1414b0e40 {
void hkStringPtr_ctor(void* apThis);

void* hknpMaterialDescriptor_ctor(void* apThis)
{
	hkStringPtr_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1414b0e40

// @f4 0x1414b0f20
// hkMath::max2<hkUFloat8,hkUFloat8>   hkssemathfuncs.inl:823
namespace f4m_1414b0f30 {
// src: PC_PDB_2019 0x1414b0f30
template hkUFloat8 hkMath::max2<hkUFloat8, hkUFloat8>(hkUFloat8, hkUFloat8);
}   // namespace f4m_1414b0f30

// @f4 0x1414b11c0
// hkUFloat8::operator float   hkufloat8.h:86
namespace f4m_1414b11d0 {
uint16_t hkUFloat8_getEncodedFloat(uint8_t v);

union FloatBits_1414b11d0 { uint32_t u; float f; };

struct Src_1414b11d0 { uint8_t v; float hkUFloat8_op_convert(); };
float Src_1414b11d0::hkUFloat8_op_convert()
{
    uint16_t h = hkUFloat8_getEncodedFloat(v);
    FloatBits_1414b11d0 b;
    b.u = ((uint32_t)h + 0x3b800) << 12;
    return h ? b.f : 0.0f;
}
}   // namespace f4m_1414b11d0
