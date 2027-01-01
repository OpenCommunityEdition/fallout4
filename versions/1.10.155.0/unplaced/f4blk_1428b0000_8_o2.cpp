#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cmath>
#include <cstdint>
#include "NiPoint3.h"


// 1.10.163: 0x1428b85f0
namespace f4m_1428b85f0 {
struct FUN_1428b85f0_Block
{
    uint8_t unk00[0x18];
    void*   value; // 0x18
};

// Reasoned: sets the value of the block kept in 8-byte aligned storage.
void FUN_1428b85f0(void* storage, void* const* value)
{
    void* v = *value;
    FUN_1428b85f0_Block* block = storage == NULL ? NULL : (FUN_1428b85f0_Block*)(((uintptr_t)storage + 7) & ~(uintptr_t)7);
    block->value = v;
}
}   // namespace f4m_1428b85f0

// 1.10.163: 0x1428b8610
namespace f4m_1428b8610 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_1428b8610(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_1428b8610

// 1.10.163: 0x1428b8620
namespace f4m_1428b8620 {
// Writes value at +0x20 of the pointer rounded up to 8 bytes.
void FUN_1428b8620(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x20) = value;
}
}   // namespace f4m_1428b8620

// 1.10.163: 0x1428b8640
namespace f4m_1428b8640 {
// Writes value at +0x18 of the pointer rounded up to 8 bytes.
void FUN_1428b8640(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x18) = value;
}
}   // namespace f4m_1428b8640

// 1.10.163: 0x1428b8660
namespace f4m_1428b8660 {
// src: REASONED copies the observed fields in order.
void CopyDword0To86ACAnd4To86B0And8To86B4(uint32_t* dest, const uint32_t* src) {
    dest[8619] = src[0];
    dest[8620] = src[1];
    dest[8621] = src[2];
}
}   // namespace f4m_1428b8660

// 1.10.163: 0x1428b8680
namespace f4m_1428b8680 {
struct FUN_1428b8680_Block
{
    uint8_t unk00[0x1b0];
    int32_t value; // 0x1b0
};

// Reasoned: sets the value of the block kept in 4-byte aligned storage.
void FUN_1428b8680(void* storage, int32_t value)
{
    int32_t v = value;
    FUN_1428b8680_Block* block = storage == NULL ? NULL : (FUN_1428b8680_Block*)(((uintptr_t)storage + 3) & ~(uintptr_t)3);
    block->value = v;
}
}   // namespace f4m_1428b8680

// 1.10.163: 0x1428b86a0
namespace f4m_1428b86a0 {
inline float* AlignParameters(void* storage)
{
    if (!storage)
        return 0;
    const uintptr_t alignment = sizeof(float);
    const uintptr_t address = reinterpret_cast<uintptr_t>(storage);
    return reinterpret_cast<float*>((address + alignment - 1) & ~(alignment - 1));
}

void FUN_1428b86a0(void* storage, float value)
{
    AlignParameters(storage)[5] = value;
}
}   // namespace f4m_1428b86a0

// 1.10.163: 0x1428b86c0
namespace f4m_1428b86c0 {
// Writes value at +0x20 of the pointer rounded up to 8 bytes.
void FUN_1428b86c0(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x20) = value;
}
}   // namespace f4m_1428b86c0

// 1.10.163: 0x1428b86e0
namespace f4m_1428b86e0 {
// Writes value at +0x10 of the pointer rounded up to 8 bytes.
void FUN_1428b86e0(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x10) = value;
}
}   // namespace f4m_1428b86e0

// 1.10.163: 0x1428b8700
namespace f4m_1428b8700 {
// Writes value at +0x8 of the pointer rounded up to 8 bytes.
void FUN_1428b8700(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x8) = value;
}
}   // namespace f4m_1428b8700

// 1.10.163: 0x1428b8720
namespace f4m_1428b8720 {
// Writes value at +0x38 of the pointer rounded up to 8 bytes.
void FUN_1428b8720(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x38) = value;
}
}   // namespace f4m_1428b8720

// 1.10.163: 0x1428b8740
namespace f4m_1428b8740 {
// Writes value at +0x28 of the pointer rounded up to 8 bytes.
void FUN_1428b8740(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x28) = value;
}
}   // namespace f4m_1428b8740

// 1.10.163: 0x1428b8760
namespace f4m_1428b8760 {
// Writes value at +0x30 of the pointer rounded up to 8 bytes.
void FUN_1428b8760(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x30) = value;
}
}   // namespace f4m_1428b8760

// 1.10.163: 0x1428b8780
namespace f4m_1428b8780 {
// Writes the 8-byte value at the pointer rounded up to 8 bytes.
void FUN_1428b8780(char* pointer, void* value)
{
    void** slot = !pointer ? 0 : reinterpret_cast<void**>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *slot = value;
}
}   // namespace f4m_1428b8780

// 1.10.163: 0x1428b8950
namespace f4m_1428b8950 {
namespace Umbra
{
class GateStateVector
{
 public:
    void setState(int index, bool open);

 private:
    static void setBit(unsigned int* bits, int index)
    {
        bits[index >> 5] |= 1 << (index & 31);
    }

    static void clearBit(unsigned int* bits, int index)
    {
        bits[index >> 5] &= ~(1 << (index & 31));
    }

    unsigned int* m_bits;
};

// src: PDB 1.10.155 0x1428b8950 (Umbra::GateStateVector::setState)
void GateStateVector::setState(int index, bool open)
{
    if (open)
        setBit(m_bits, index);
    else
        clearBit(m_bits, index);
}
}
}   // namespace f4m_1428b8950

// 1.10.163: 0x1428b8990
namespace f4m_1428b8990 {
// Writes value + 1 at +0xa8 of the pointer rounded up to 8 bytes.
void FUN_1428b8990(char* pointer, int32_t value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<int32_t*>(base + 0xA8) = value + 1;
}
}   // namespace f4m_1428b8990

// 1.10.163: 0x1428b89c0
namespace f4m_1428b89c0 {
void FUN_1428a9580();

void FUN_1428b89c0(void)
{
    FUN_1428a9580();
    return;
}
}   // namespace f4m_1428b89c0

// 1.10.163: 0x1428b89d0
namespace f4m_1428b89d0 {
namespace Umbra
{
class Vector4
{
 public:
    float x;
    float y;
    float z;
    float w;
};

class ImpCameraTransform
{
 public:
    void setUserClipPlanes(const Vector4* planes, int count)
    {
        for (int i = 0; i < count; i++)
            m_userPlanes[i] = planes[i];
        m_numUserPlanes = count;
    }

 private:
    unsigned char m_header[0x40];
    Vector4 m_userPlanes[16];
    unsigned char m_pad140[0xc];
    int m_numUserPlanes;
};

class CameraTransform
{
 public:
    void setUserClipPlanes(const Vector4* planes, int count);

 private:
    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428b89d0 (Umbra::CameraTransform::setUserClipPlanes)
void CameraTransform::setUserClipPlanes(const Vector4* planes, int count)
{
    ImpCameraTransform* imp = this ? (ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3) : 0;
    imp->setUserClipPlanes(planes, count);
}
}
}   // namespace f4m_1428b89d0

// 1.10.163: 0x1428b8a20
namespace f4m_1428b8a20 {
// Reasoned: records whether a value is at most 0xE580.
struct FUN_1428b8a20_Object
{
    void FUN_1428b8a20(int32_t value);

    uint8_t unk0000[0x86ba];
    bool    small; // 0x86ba
};

void FUN_1428b8a20_Object::FUN_1428b8a20(int32_t value)
{
    small = value <= 0xE580;
}
}   // namespace f4m_1428b8a20

// 1.10.163: 0x1428b8ba0
namespace f4m_1428b8ba0 {
// Unknown library entry point (no symbol): runs two steps on a 16-byte aligned context with the SSE
// floating-point exceptions masked, and returns a status bit set.

struct AlignedContext
{
    char padding_0[0x598];
    bool bInitialized;
};

bool FUN_1429003c0(AlignedContext* apContext, void* apInput, void* apOutput, void* apUserData) throw();
bool FUN_142900000(AlignedContext* apContext, void* apInput, void* apOutput) throw();

unsigned int FUN_1428b8ba0(void* apHandle, void* apInput, void* apOutput, unsigned int auiFlags, void* apUserData)
{
    AlignedContext* pContext = !apHandle ? 0 : (AlignedContext*)(((uintptr_t)apHandle + 15) & ~(uintptr_t)15);
    if (!pContext->bInitialized)
        return ((auiFlags & 1) << 1) | 1;

    unsigned int uiSavedMask = _mm_getcsr() & _MM_MASK_MASK;
    _mm_setcsr(_mm_getcsr() | _MM_MASK_MASK);
    bool bOk = FUN_1429003c0(pContext, apInput, apOutput, apUserData);
    unsigned int uiResult = bOk ? 1 : 0;
    if (bOk && (auiFlags & 1))
    {
        if (FUN_142900000(pContext, apInput, apOutput))
            uiResult = 3;
    }
    _mm_setcsr((_mm_getcsr() & ~_MM_MASK_MASK) | uiSavedMask);
    return uiResult;
}
}   // namespace f4m_1428b8ba0
