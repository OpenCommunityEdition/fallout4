#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1400f4230
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_1400f4230 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_1400f4230

// @f4 0x1400f43c0
// AddCellGrassTask::AddCellGrassTask   tes.cpp:10884
namespace f4m_1400f43c0 {
extern "C" void QueuedFile_ctor(void* self, uint32_t a, uint32_t b, bool c);
extern "C" void TESObjectCELL_GetDataXandY(void* a, void* b, void* c);
extern "C" void* DAT_142c55708;

struct AddCellGrassTask_1400f43c0 {
    void* vtable;
    uint8_t unk08[0x58];
    void* ptr60;
    uint32_t unk68;
    uint32_t unk6c;
    uint8_t unk70;
};

extern "C" AddCellGrassTask_1400f43c0* AddCellGrassTask_ctor(AddCellGrassTask_1400f43c0* self, void* arg)
{
    QueuedFile_ctor(self, 4, 0, true);
    self->vtable = &DAT_142c55708;
    self->ptr60 = arg;
    self->unk70 = 0;
    TESObjectCELL_GetDataXandY(arg, &self->unk68, &self->unk6c);
    return self;
}
}   // namespace f4m_1400f43c0

// @f4 0x1400f45a0
// AddCellGrassTask::Run   tes.cpp:10482
namespace f4m_1400f45a0 {
struct Object;

struct Member70_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x60];
	unsigned __int64 u60;
	char pad68[0x8];
	Member70_Object k70;
};

extern unsigned __int64 DAT_1458d0a98;
void BGSGrassManager_AddCellGrass(unsigned __int64, unsigned __int64, void*);

void AddCellGrassTask_Run(Object* apThis)
{
	BGSGrassManager_AddCellGrass(DAT_1458d0a98, apThis->u60, &apThis->k70);
}
}   // namespace f4m_1400f45a0

// @f4 0x1400f46d0
// LoadingStatusChanged::UnregisterForEvent   tes.cpp:493
namespace f4m_1400f46d0 {
struct Object;
struct Owner;
Owner* LoadingStatusChanged_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LoadingStatusChanged_UnregisterForEvent(Object* object)
{
    BSTEventSource_UnregisterSink(LoadingStatusChanged_QEventSource(object), object);
}
}   // namespace f4m_1400f46d0
