#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstring>

// @f4 0x14241d510
// Scaleform::HeapPT::Starter::Starter   heappt_starter.cpp:28
namespace f4m_14241d520 {
void HeapPT_Granulator_ctor(unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);

unsigned __int64 HeapPT_Starter_ctor(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	HeapPT_Granulator_ctor(auiArg0, auiArg1, 0x100, auiArg2, auiArg3);
	return auiArg0;
}
}   // namespace f4m_14241d520

// @f4 0x14241d540
// Scaleform::HeapPT::Starter::Alloc   heappt_starter.cpp:32
namespace f4m_14241d550 {
void HeapPT_Granulator_Alloc();

void HeapPT_Starter_Alloc(void)
{
    HeapPT_Granulator_Alloc();
    return;
}
}   // namespace f4m_14241d550

// @f4 0x14241d550
// Scaleform::HeapPT::Starter::Free   heappt_starter.cpp:38
namespace f4m_14241d560 {
void HeapPT_Granulator_Free();

void HeapPT_Starter_Free(void)
{
    HeapPT_Granulator_Free();
    return;
}
}   // namespace f4m_14241d560

// @f4 0x14241d560
// Scaleform::HeapPT::Starter::VisitMem   heappt_starter.cpp:44
namespace f4m_14241d570 {
uint64_t HeapPT_Granulator_VisitMem(uint64_t, uint64_t, uint32_t, uint32_t);

uint64_t HeapPT_Starter_VisitMem(uint64_t arg1, uint64_t arg2)
{
    return HeapPT_Granulator_VisitMem(arg1, arg2, static_cast<uint32_t>(static_cast<uint64_t>(3) - 0x1), 3);
}
}   // namespace f4m_14241d570

// @f4 0x14241d570
// Scaleform::HeapPT::Starter::VisitSegments   heappt_starter.cpp:51
namespace f4m_14241d580 {
void* HeapPT_Granulator_VisitSegments(void* a, void* b, uint32_t c, uint32_t d);

// Reasoned: HeapPT_Granulator_VisitSegments with its fixed arguments (2, 0x82).
void* HeapPT_Starter_VisitSegments(void* a, void* b)
{
    return HeapPT_Granulator_VisitSegments(a, b, 2, 0x82);
}
}   // namespace f4m_14241d580
