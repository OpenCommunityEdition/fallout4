#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <limits.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>

// @f4 0x1414ae7d0
// hknpClosestHitCollector::addHit   hknpclosesthitcollector.cpp:15
namespace f4m_1414ae7e0 {
union ExtentValue_1414ae7e0
{
    float value;                
    uint32_t bits;              
};

struct BlockPair_1414ae7e0
{
    __m128 first;               
    __m128 second;              
};

struct Source_1414ae7e0
{
    BlockPair_1414ae7e0 blocks;      
    ExtentValue_1414ae7e0 extent;    
    uint32_t unk24;                  
    uint32_t unk28;                  
    uint16_t unk2C;                  
    uint32_t unk30;                  
    uint32_t unk34;                  
    uint64_t unk38;                  
    uint32_t unk40;                  
    uint16_t unk44;                  
    uint32_t unk48;                  
    uint32_t unk4C;                  
    uint64_t unk50;                  
    uint32_t unk58;                  
    uint32_t unk5C;                  
};

struct Dest_1414ae7e0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    __m128 broadcast;                
    BlockPair_1414ae7e0 blocks;      
    ExtentValue_1414ae7e0 extent;    
    uint32_t unk44;                  
    uint32_t unk48;                  
    uint16_t unk4C;                  
    uint32_t unk50;                  
    uint32_t unk54;                  
    uint64_t unk58;                  
    uint32_t unk60;                  
    uint16_t unk64;                  
    uint32_t unk68;                  
    uint32_t unk6C;                  
    uint64_t unk70;                  
    uint32_t unk78;                  
    uint32_t unk7C;                  
    uint8_t flag;                    
};

void hknpClosestHitCollector_addHit(Dest_1414ae7e0* dest, const Source_1414ae7e0* source)
{
    if (dest->extent.value > source->extent.value)
    {
        dest->blocks = source->blocks;
        dest->extent.bits = source->extent.bits;
        dest->unk48 = source->unk28;
        dest->unk4C = source->unk2C;
        dest->unk50 = source->unk30;
        dest->unk54 = source->unk34;
        dest->unk58 = source->unk38;
        dest->unk60 = source->unk40;
        dest->unk64 = source->unk44;
        dest->unk68 = source->unk48;
        dest->unk6C = source->unk4C;
        dest->unk70 = source->unk50;
        dest->unk78 = source->unk58;
        dest->unk7C = source->unk5C;
        (&dest->flag)[0] = 1;
        dest->broadcast = _mm_set1_ps(source->extent.value);
    }
}
}   // namespace f4m_1414ae7e0

// @f4 0x1414ae860
// hkSimdFloat32::load<1>   hkssesimdreal.inl:782
namespace f4m_1414ae870 {
void hkSimdFloat32_load(float* destination, float* source)
{
    __m128 value = _mm_load_ss(source);
    value = _mm_shuffle_ps(value, value, 0);
    _mm_store_ps(destination, value);
}
}   // namespace f4m_1414ae870

// @f4 0x1414ae870
// hkSimdReal_AdvancedInterface::unrollf_load<1>::apply   hkssesimdreal.inl:734
namespace f4m_1414ae880 {
// src: Havok hkVector4
struct hkVector4_1414ae880
{
    void hkSimdReal_AdvancedInterface_unrollf_load_apply(const float& value); // setAll
    __m128 quad;
};

void hkVector4_1414ae880::hkSimdReal_AdvancedInterface_unrollf_load_apply(const float& value)
{
    quad = _mm_set1_ps(value);
}
}   // namespace f4m_1414ae880

// @f4 0x1414ae880
// hkSimdReal_AdvancedInterface::unrollf_load<2>::apply   hkssesimdreal.inl:746
namespace f4m_1414ae890 {
void hkSimdReal_AdvancedInterface_unrollf_load_apply_2(float* destination, float* source)
{
    __m128 value = _mm_load_ss(source);
    value = _mm_shuffle_ps(value, value, 0);
    _mm_store_ps(destination, value);
}
}   // namespace f4m_1414ae890

// @f4 0x1414ae890
// hkSimdReal_AdvancedInterface::unrollf_load<0>::apply   hkssesimdreal.inl:722
namespace f4m_1414ae8a0 {
void hkSimdReal_AdvancedInterface_unrollf_load_apply_3(float* destination, float* source)
{
    __m128 value = _mm_load_ss(source);
    value = _mm_shuffle_ps(value, value, 0);
    _mm_store_ps(destination, value);
}
}   // namespace f4m_1414ae8a0

// @f4 0x1414ae8a0
// hkPadSpu<float>::ref   hkbasetypes.h:873
namespace f4m_1414ae8b0 {
void* hkPadSpu_ref(void* value)
{
    return value;
}
}   // namespace f4m_1414ae8b0
