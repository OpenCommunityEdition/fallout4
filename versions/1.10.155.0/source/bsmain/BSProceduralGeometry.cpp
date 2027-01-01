#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <math.h>
#include <new>
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <pshpack4.h>
#include <poppack.h>
#include "Setting.h"

// @f4 0x141cd8fb0
// BSProceduralGeometry::Geometry::Clear   bsproceduralgeometry.cpp:37
namespace f4m_141cd8fc0 {
struct Object
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    float m30;
    float m34;
    float m38;
    int m3c;
    unsigned char m40;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiGeometryData_DeallocateVertices(void*);
void NiGeometryData_DeallocateNormals(void*);
void NiGeometryData_DeallocateColors(void*);
void NiGeometryData_DeallocateTextures(void*);

int BSProceduralGeometry_Geometry_Clear(Object* apArg1)
{
    if (apArg1->m40 != 0)
    {
        NiGeometryData_DeallocateVertices(&apArg1->m8);
        NiGeometryData_DeallocateTextures(&apArg1->m10);
        void* value5 = apArg1->m18;
        if (DAT_1438cce00 != 2)
        {
            void* value3 = apArg1->m18;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value5 = value3;
        }
        MemoryManager_Deallocate(DAT_1438cc980, value5, 0);
        NiGeometryData_DeallocateColors(&apArg1->m20);
        NiGeometryData_DeallocateNormals(&apArg1->m28);
    }
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m0 = 0;
    apArg1->m30 = NiPoint3_ZERO;
    apArg1->m34 = DAT_145c08da4;
    (&apArg1->m38)[0] = DAT_145c08da8;
    apArg1->m3c = 0;
    apArg1->m40 = 1;
    return 0;
}
}   // namespace f4m_141cd8fc0

// @f4 0x141cda9e0
// BSProceduralGeometry::Lightning::Instance::operator=   bsproceduralgeometry.cpp:677
namespace f4m_141cda9f0 {
// The dynamic array that is copied through the out-of-line helper.
// src: reasoned name
typedef struct
{
    char unknown[0x20];
} SubArray;

// One entry of the table: a small value block followed by the array.
// src: reasoned name
typedef struct
{
    uint16_t w0;        // 0x00
    uint16_t w2;        // 0x02
    char pad04[4];      // 0x04
    void* p8;           // 0x08
    void* p10;          // 0x10
    void* p18;          // 0x18
    void* p20;          // 0x20
    void* p28;          // 0x28
    uint32_t i30;       // 0x30
    uint32_t i34;       // 0x34
    uint32_t i38;       // 0x38
    float f3c;          // 0x3c
    uint8_t b40;        // 0x40
    uint8_t b41;        // 0x41
    char pad42[0xE];    // 0x42
    SubArray sub;       // 0x50
} Entry;

void BSProceduralGeometry_Geometry_Clear(void* entry);
void BSTArray_CopyTo(const void* src, void* dst);

// Replaces an entry with a copy of another one and returns the destination.
// src: reasoned name
Entry* CopyEntry(Entry* dst, const Entry* src)
{
    BSProceduralGeometry_Geometry_Clear(dst);
    dst->w0 = src->w0;
    dst->w2 = src->w2;
    dst->p8 = src->p8;
    dst->p10 = src->p10;
    dst->p18 = src->p18;
    dst->p20 = src->p20;
    dst->p28 = src->p28;
    float value = src->f3c;
    dst->i30 = src->i30;
    dst->i34 = src->i34;
    dst->i38 = src->i38;
    dst->f3c = value;
    dst->b40 = src->b40;
    dst->b41 = src->b41;
    BSTArray_CopyTo(&src->sub, &dst->sub);
    return dst;
}
}   // namespace f4m_141cda9f0

// @f4 0x141cdaa80
// BSProceduralGeometry::Lightning::GenerationParams::SaveBinary   bsproceduralgeometry.cpp:1024
namespace f4m_141cdaa90 {
class DispatchInterface141cdaa90_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdaa90_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdaa90_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t Lightning_GenerationParams_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141cdaa90_2b*>(value1)->Invoke(arg1, 2);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141cdaa90_49*>(value5)->Invoke(arg1 + 0x2, 2);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cdaa90_67*>(value9)->Invoke(arg1 + 0x4, 2);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141cdaa90

// @f4 0x141cdab10
// BSProceduralGeometry::Lightning::GenerationParams::LoadBinary   bsproceduralgeometry.cpp:1033
namespace f4m_141cdab20 {
class DispatchInterface141cdab20_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdab20_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdab20_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t Lightning_GenerationParams_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141cdab20_2b*>(value1)->Invoke(arg1, 2);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141cdab20_49*>(value5)->Invoke(arg1 + 0x2, 2);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cdab20_67*>(value9)->Invoke(arg1 + 0x4, 2);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141cdab20

// @f4 0x141cdaba0
// BSProceduralGeometry::Lightning::operator==   bsproceduralgeometry.cpp:1041
namespace f4m_141cdabb0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned short u0;
	unsigned short u2;
	unsigned short u4;
};

struct Object
{
	unsigned short u0;
	unsigned short u2;
	unsigned short u4;
};



unsigned char BSProceduralGeometry_Lightning_op_equals(Object* apThis, Arg1* apArg1)
{
	if (apThis->u0 == (unsigned short)apArg1->u0)
	{
	if (apThis->u2 == (unsigned short)apArg1->u2)
	{
	unsigned short v0 = apArg1->u4;
	if (apThis->u4 == (unsigned short)v0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_141cdabb0

// @f4 0x141cdabd0
// BSProceduralGeometry::Lightning::ProcessParams::SaveBinary   bsproceduralgeometry.cpp:1051
namespace f4m_141cdabe0 {
class DispatchInterface141cdabe0_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdabe0_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdabe0_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdabe0_85 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdabe0_a3 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdabe0_c1 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdabe0_df {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdabe0_fd {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t Lightning_ProcessParams_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141cdabe0_2b*>(value1)->Invoke(arg1, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141cdabe0_49*>(value5)->Invoke(arg1 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cdabe0_67*>(value9)->Invoke(arg1 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141cdabe0_85*>(value13)->Invoke(arg1 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value13 + 0x8) = (*reinterpret_cast<const uint64_t*>(value13 + 0x8) + callResult4);
    const uint64_t value17 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141cdabe0_a3*>(value17)->Invoke(arg1 + 0x10, 4);
    *reinterpret_cast<uint64_t*>(value17 + 0x8) = (*reinterpret_cast<const uint64_t*>(value17 + 0x8) + callResult5);
    const uint64_t value21 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141cdabe0_c1*>(value21)->Invoke(arg1 + 0x18, 1);
    *reinterpret_cast<uint64_t*>(value21 + 0x8) = (*reinterpret_cast<const uint64_t*>(value21 + 0x8) + callResult6);
    const uint64_t value25 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface141cdabe0_df*>(value25)->Invoke(arg1 + 0x19, 1);
    *reinterpret_cast<uint64_t*>(value25 + 0x8) = (*reinterpret_cast<const uint64_t*>(value25 + 0x8) + callResult7);
    const uint64_t value29 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult8 = reinterpret_cast<DispatchInterface141cdabe0_fd*>(value29)->Invoke(arg1 + 0x1a, 1);
    *reinterpret_cast<uint64_t*>(value29 + 0x8) = (*reinterpret_cast<const uint64_t*>(value29 + 0x8) + callResult8);
    return callResult8;
}
}   // namespace f4m_141cdabe0

// @f4 0x141cdacf0
// BSProceduralGeometry::Lightning::ProcessParams::LoadBinary   bsproceduralgeometry.cpp:1065
namespace f4m_141cdad00 {
class DispatchInterface141cdad00_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdad00_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdad00_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdad00_85 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdad00_a3 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdad00_c1 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdad00_df {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdad00_fd {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t Lightning_ProcessParams_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141cdad00_2b*>(value1)->Invoke(arg1, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141cdad00_49*>(value5)->Invoke(arg1 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cdad00_67*>(value9)->Invoke(arg1 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141cdad00_85*>(value13)->Invoke(arg1 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value13 + 0x8) = (*reinterpret_cast<const uint64_t*>(value13 + 0x8) + callResult4);
    const uint64_t value17 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141cdad00_a3*>(value17)->Invoke(arg1 + 0x10, 4);
    *reinterpret_cast<uint64_t*>(value17 + 0x8) = (*reinterpret_cast<const uint64_t*>(value17 + 0x8) + callResult5);
    const uint64_t value21 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141cdad00_c1*>(value21)->Invoke(arg1 + 0x18, 1);
    *reinterpret_cast<uint64_t*>(value21 + 0x8) = (*reinterpret_cast<const uint64_t*>(value21 + 0x8) + callResult6);
    const uint64_t value25 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface141cdad00_df*>(value25)->Invoke(arg1 + 0x19, 1);
    *reinterpret_cast<uint64_t*>(value25 + 0x8) = (*reinterpret_cast<const uint64_t*>(value25 + 0x8) + callResult7);
    const uint64_t value29 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult8 = reinterpret_cast<DispatchInterface141cdad00_fd*>(value29)->Invoke(arg1 + 0x1a, 1);
    *reinterpret_cast<uint64_t*>(value29 + 0x8) = (*reinterpret_cast<const uint64_t*>(value29 + 0x8) + callResult8);
    return callResult8;
}
}   // namespace f4m_141cdad00

// @f4 0x141cdae70
// BSProceduralGeometry::Lightning::CreateInstance   bsproceduralgeometry.cpp:737
namespace f4m_141cdae80 {
class NiPoint2 {
public:
  float x, y;
};
class NiColorA {
public:
  float r, g, b, a;
};
template <class T> class TPtrAllocation {
public:
  T *data;
  TPtrAllocation() : data(0) {}
};
extern TPtrAllocation<NiPoint3> NiGeometryData_AllocateVertices(unsigned, unsigned, bool);
extern TPtrAllocation<NiPoint2> NiGeometryData_AllocateTextures(unsigned, unsigned, bool);
extern TPtrAllocation<NiColorA> NiGeometryData_AllocateColors(unsigned, unsigned, bool);
extern void NiGeometryData_DeallocateVertices(TPtrAllocation<NiPoint3> &);
extern void NiGeometryData_DeallocateTextures(TPtrAllocation<NiPoint2> &);
extern void NiGeometryData_DeallocateColors(TPtrAllocation<NiColorA> &);
extern void MemoryManager_CompactCompactingStore(MemoryManager *);
struct TriangleIndex {
  unsigned short value;
  static __forceinline void *operator new[](size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
extern void BSProceduralGeometry_Lightning_CreateBranches(void *, int, unsigned short, unsigned short,
                          unsigned short, unsigned short);
namespace BSProceduralGeometry {
struct __declspec(align(16)) Geometry {
  unsigned short usNumVerts, usNumTris;
  TPtrAllocation<NiPoint3> Verts;
  TPtrAllocation<NiPoint2> TexCoords;
  unsigned short *pTriIndices;
  TPtrAllocation<NiColorA> VertColors;
  TPtrAllocation<NiPoint3> Normals;
  struct {
    NiPoint3 center;
    float radius;
  } Bound;
  bool bFreeResources, bTangentSpace;
};
namespace Lightning {
struct GenerationParams {
  unsigned short usSubdivisions, usNumBranches, usNumBranchesVar;
};
class Instance {
public:
  struct BranchInfo {
    int iParentIndex;
    unsigned short uiVertOffset, usSubdivisions, usNumBranches, usDepth;
    unsigned short triangles() const {
      return (unsigned short)(1 << usSubdivisions) * 4;
    }
    unsigned short vertices() const { return triangles() + 4; }
  };
  struct BranchArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    BranchInfo *begin() const {
      return empty() ? 0 : static_cast<BranchInfo *>(data);
    }
    BranchInfo *end() const {
      return empty() ? 0 : static_cast<BranchInfo *>(data) + size;
    }
  };
  Geometry Resources;
  BranchArray Branches;
};
// src: PC_PDB_2019 0x141cdae80
bool CreateInstance(const GenerationParams &arParams, Instance &arInstance) {
  if (!arParams.usSubdivisions || arParams.usSubdivisions > 12)
    return false;
  Instance::BranchArray &branches = arInstance.Branches;
  if (branches.data) {
    branches.Deallocate();
    branches.size = 0;
  }
  BSProceduralGeometry_Lightning_CreateBranches(&branches, -1, arParams.usNumBranches,
                arParams.usNumBranchesVar, arParams.usSubdivisions, 0);
  unsigned short numVertices = 0, numTriangles = 0;
  for (const Instance::BranchInfo &branch : branches) {
    numVertices += branch.vertices();
    numTriangles += branch.triangles();
  }
  TPtrAllocation<NiPoint3> vertAlloc = NiGeometryData_AllocateVertices(numVertices, 4, false);
  TPtrAllocation<NiPoint2> textAlloc = NiGeometryData_AllocateTextures(numVertices, 4, false);
  TPtrAllocation<NiColorA> colorAlloc = NiGeometryData_AllocateColors(numVertices, 4, false);
  if (!vertAlloc.data || !textAlloc.data || !colorAlloc.data) {
    MemoryManager_CompactCompactingStore(&MemoryManager::Instance());
    if (!vertAlloc.data)
      vertAlloc = NiGeometryData_AllocateVertices(numVertices, 4, false);
    if (!textAlloc.data)
      textAlloc = NiGeometryData_AllocateTextures(numVertices, 4, false);
    if (!colorAlloc.data)
      colorAlloc = NiGeometryData_AllocateColors(numVertices, 4, false);
  }
  if (!vertAlloc.data || !textAlloc.data || !colorAlloc.data) {
    NiGeometryData_DeallocateVertices(vertAlloc);
    NiGeometryData_DeallocateTextures(textAlloc);
    NiGeometryData_DeallocateColors(colorAlloc);
    return false;
  }
  unsigned short *indices =
      (unsigned short *)new TriangleIndex[3 * numTriangles];
  arInstance.Resources.usNumTris = numTriangles;
  arInstance.Resources.usNumVerts = numVertices;
  arInstance.Resources.Verts = vertAlloc;
  arInstance.Resources.TexCoords = textAlloc;
  arInstance.Resources.pTriIndices = indices;
  arInstance.Resources.VertColors = colorAlloc;
  arInstance.Resources.Normals.data = 0;
  arInstance.Resources.bTangentSpace = false;
  const TPtrAllocation<NiPoint3> verts = arInstance.Resources.Verts;
  NiPoint3 *vertex = verts.data;
  unsigned short first = 0;
  for (Instance::BranchInfo &branch : branches) {
    branch.uiVertOffset = (unsigned short)(vertex - verts.data);
    unsigned short segments = 1 << branch.usSubdivisions;
    unsigned short triangles = branch.triangles(), vertices = branch.vertices();
    for (unsigned short i = 0; i < segments; ++i) {
      unsigned short v = first + 4 * i;
      indices[12 * i + 0] = v;
      indices[12 * i + 1] = v + 1;
      indices[12 * i + 2] = v + 4;
      indices[12 * i + 3] = v + 1;
      indices[12 * i + 4] = v + 5;
      indices[12 * i + 5] = v + 4;
      indices[12 * i + 6] = v + 2;
      indices[12 * i + 7] = v + 3;
      indices[12 * i + 8] = v + 6;
      indices[12 * i + 9] = v + 3;
      indices[12 * i + 10] = v + 7;
      indices[12 * i + 11] = v + 6;
    }
    vertex += vertices;
    indices += 3 * triangles;
    first += vertices;
  }
  return true;
}
} // namespace Lightning
} // namespace BSProceduralGeometry
}   // namespace f4m_141cdae80

// @f4 0x141cdbdc0
// BSProceduralGeometry::BendableSpline::AddSegment   bsproceduralgeometry.cpp:171
namespace f4m_141cdbdd0 {
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];
extern const unsigned* NiPoint3_ms_pSqrtTable;
extern const float TWOPI;

struct ScrapFunctor {
    const void* const* vtable;
    void* allocator;
};

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    __forceinline void Add(const T& value) {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            T* slot = &static_cast<T*>(data)[index];
            if (slot)
                *slot = value;
        }
    }
    __forceinline void AddLast(const T& value) {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        if (index != 0xffffffff) {
            T* slot = &static_cast<T*>(data)[index];
            if (slot)
                *slot = value;
        }
    }
};

class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

extern const NiMatrix3 NiMatrix3_IDENTITY;

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
    NiPoint3& operator+=(const NiPoint3& pt) {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }
    NiPoint3& operator-=(const NiPoint3& pt) {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
        return *this;
    }
    NiPoint3 operator*(const NiMatrix3& mat) const {
        return NiPoint3(x * mat.m_pEntry[0][0] + y * mat.m_pEntry[1][0] + z * mat.m_pEntry[2][0],
                        x * mat.m_pEntry[0][1] + y * mat.m_pEntry[1][1] + z * mat.m_pEntry[2][1],
                        x * mat.m_pEntry[0][2] + y * mat.m_pEntry[1][2] + z * mat.m_pEntry[2][2]);
    }
    float InverseLength() const {
        union { float value; unsigned bits; } length;
        length.value = x * x + y * y + z * z;
        if (length.bits == 0)
            return 0.0f;
        short exponent = static_cast<short>((length.bits >> 23) - 127);
        unsigned mantissa = length.bits & 0x7fffff;
        if (exponent & 1)
            mantissa |= 0x800000;
        unsigned index = mantissa >> 16;
        int half = exponent >> 1;
        unsigned rootExponent = static_cast<unsigned>((half + 127) << 23);
        length.bits = NiPoint3_ms_pSqrtTable[index] | rootExponent;
        return 1.0f / length.value;
    }
    void Unitize() {
        float scale = InverseLength();
        x *= scale;
        y *= scale;
        z *= scale;
    }
};

namespace BSProceduralGeometry {
namespace BendableSpline {

// src: PC_PDB_2019 0x141cdbdd0
void AddSegment(BSScrapArray<NiPoint3>& arVerts, BSScrapArray<NiPoint3>& arNorms, BSScrapArray<unsigned short>& arTriIndices,
                unsigned short ausNumSlices, float afRadius, float afHeight, const NiPoint3& arStartPos, const NiPoint3& arEndPos,
                const NiMatrix3& arOrientation)
{
    unsigned short usRing = ausNumSlices + 1;
    NiPoint3 center = (arStartPos + arEndPos) * 0.5f;
    unsigned short usStartVert = arVerts.size;
    float fStep = TWOPI / ausNumSlices;
    float fHalfHeight = afHeight * 0.5f;
    unsigned short usPrevRing;
    if (arVerts.size == 0) {
        usPrevRing = 0;
        for (unsigned short i = 0; i < ausNumSlices; ++i) {
            float fAngle = i * fStep;
            float fX = sinf(fAngle) * afRadius;
            float fY = cosf(fAngle) * afRadius;
            arVerts.Add(NiPoint3(fX, fY, fHalfHeight));
        }
        arVerts.AddLast(arVerts[0]);
    } else {
        usPrevRing = usStartVert - usRing;
        usRing = usStartVert;
    }
    NiPoint3 endVert;
    for (unsigned short i = 0; i < ausNumSlices; ++i) {
        float fAngle = i * fStep;
        float fX = sinf(fAngle) * afRadius;
        float fY = cosf(fAngle) * afRadius;
        arVerts.Add(NiPoint3(fX, fY, -fHalfHeight));
        if (i == 0) {
            endVert.x = fX;
            endVert.y = fY;
            endVert.z = -fHalfHeight;
        }
    }
    arVerts.AddLast(endVert);
    for (unsigned short i = 0; i < ausNumSlices; ++i) {
        unsigned short usTop = usRing + i;
        unsigned short usBottom = usPrevRing + i;
        arTriIndices.Add(usTop);
        arTriIndices.Add(usBottom);
        arTriIndices.Add(usTop + 1);
        arTriIndices.Add(usBottom + 1);
        arTriIndices.Add(usTop + 1);
        arTriIndices.Add(usBottom);
    }
    if (&arOrientation != &NiMatrix3_IDENTITY) {
        for (unsigned short i = usStartVert; i < arVerts.size; ++i)
            arVerts[i] = arVerts[i] * arOrientation;
    }
    for (unsigned short i = usStartVert; i < arVerts.size; ++i) {
        arVerts[i] += center;
        NiPoint3 normal = arVerts[i];
        if (i > ausNumSlices)
            normal -= arEndPos;
        else
            normal -= arStartPos;
        normal.Unitize();
        arNorms.Add(normal);
    }
}

}
}
}   // namespace f4m_141cdbdd0

// @f4 0x141cdc6b0
// BSProceduralGeometry::Lightning::GetBranchSubdivisions   bsproceduralgeometry.cpp:705
namespace f4m_141cdc6c0 {
uint32_t BSProceduralGeometry_Lightning_GetBranchSubdivisions(uint16_t value)
{
    if (value > 1) {
        return value - 1;
    }
    return 0;
}
}   // namespace f4m_141cdc6c0

// @f4 0x141cdc6d0
// BSProceduralGeometry::Lightning::CreateBranches   bsproceduralgeometry.cpp:714
namespace f4m_141cdc6e0 {
extern uint8_t DAT_142c4a948;

struct Entry_141cdc6e0 {
    uint32_t first;
    uint16_t unk04;
    uint16_t third;
    uint16_t fourth;
    uint16_t fifth;
};

struct Array_141cdc6e0 {
    Entry_141cdc6e0* data;
    uint32_t capacity;
    uint32_t unk0c;
    BSTArrayBase base;
};

struct Functor_141cdc6e0 {
    void* vptr;
    BSTArrayHeapAllocator* allocator;
};

extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* array, void* functor, uint32_t capacity, uint32_t elementSize);
extern "C" uint32_t BSRandom_UnsignedInt(uint32_t difference, uint32_t total);
extern "C" uint16_t BSProceduralGeometry_Lightning_GetBranchSubdivisions(uint16_t value);
extern "C" void BSProceduralGeometry_Lightning_CreateBranches(Array_141cdc6e0* array, uint32_t index, uint16_t arg3, uint16_t arg4,
                              uint16_t arg5, uint16_t arg6);

void BSProceduralGeometry_Lightning_CreateBranches(Array_141cdc6e0* array, uint32_t index, uint16_t arg3, uint16_t arg4,
                   uint16_t arg5, uint16_t arg6)
{
    Functor_141cdc6e0 functor;
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(array);
    functor.vptr = &DAT_142c4a948;
    uint32_t newIndex = BSTArrayBase_AddUninitialized(&array->base, &functor, array->capacity, 12);

    if (newIndex != (uint32_t)-1) {
        Entry_141cdc6e0* fresh = array->data + newIndex;
        if (fresh) {
            fresh->first = (uint32_t)-1;
            *(uint64_t*)&fresh->unk04 = 0;
        }
    }

    Entry_141cdc6e0* entry = array->data + newIndex;
    uint32_t difference = arg3 > arg4 ? (uint32_t)(arg3 - arg4) : 0;
    uint32_t high = (uint32_t)arg4 + 1;
    uint32_t total = (uint32_t)arg3 + high;
    uint16_t n = (uint16_t)BSRandom_UnsignedInt(difference, total);
    entry->fourth = n;
    entry->third = arg5;
    entry->fifth = arg6;
    entry->first = index;
    int count = n;

    if (count > 0) {
        ++arg6;
        uint16_t next = BSProceduralGeometry_Lightning_GetBranchSubdivisions(arg5);
        arg5 = next;
        arg4 >>= 1;
        arg3 >>= 1;
        uint16_t i = 0;
        do {
            BSProceduralGeometry_Lightning_CreateBranches(array, newIndex, arg3, arg4, arg5, arg6);
            ++i;
        } while (i < count);
    }
}
}   // namespace f4m_141cdc6e0

// @f4 0x141cdca60
// <lambda_05a7882dafb6abca10bbd4178ccd5b85>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141cdca70 {
struct Item;

// Manager singleton with an item registry at 0x200.
struct ItemManager
{
    uint8_t header[0x200];
    uint8_t registry[0x8];  // 0x200
};

extern ItemManager* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(void* registry, Item* item, uint32_t id);

// Visitor: registers each present item under the visitor's id; never stops the walk.
bool lambda_05a7882d_op_call(const uint32_t* id, Item* const* itemSlot)
{
    Item* item = *itemSlot;
    if (item)
        BSResource_Streamer_RescheduleEntry(DAT_1458d0800->registry, item, *id);
    return false;
}
}   // namespace f4m_141cdca70

// @f4 0x141cdcaf0
// <lambda_7afe24afbde8123d7466b60dadd2485e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141cdcb00 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_7afe24af_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141cdcb00

// @f4 0x141cdcb10
// <lambda_7afe24afbde8123d7466b60dadd2485e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141cdcb20 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458d0800;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_7afe24af(void* item)
{
    BSResource_EntryDB_Force(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_141cdcb20

// @f4 0x141cdcb80
// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo,BSTArrayHeapAllocator>::CopyTo<BSProceduralGeometry::Lightning::Instance::BranchInfo,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_141cdcb90 {
namespace BSProceduralGeometry {
namespace Lightning {
namespace Instance {
struct BranchInfo
{
    uint32_t uiStart;
    uint32_t uiEnd;
    float fWidth;
};
}
}
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x141cdcb90
template <>
template <>
bool BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::CopyTo<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>(BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSProceduralGeometry::Lightning::Instance::BranchInfo)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141cdcb90

// @f4 0x141cdcf10
// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141cdcf20 {
// BSProceduralGeometry::Lightning::Instance::BranchInfo
struct BSProceduralGeometry_Lightning_Instance_BranchInfo {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BSProceduralGeometry_Lightning_Instance_BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSProceduralGeometry_Lightning_Instance_BranchInfo& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSProceduralGeometry_Lightning_Instance_BranchInfoArray::Add(const BSProceduralGeometry_Lightning_Instance_BranchInfo& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSProceduralGeometry_Lightning_Instance_BranchInfo));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSProceduralGeometry_Lightning_Instance_BranchInfo*>(data)[index]) BSProceduralGeometry_Lightning_Instance_BranchInfo(item);
    }
    return index;
}
}   // namespace f4m_141cdcf20

// @f4 0x141cdcf90
// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_141cdcfa0 {
// BSProceduralGeometry::Lightning::Instance::BranchInfo  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct BranchInfo {
    BranchInfo() : parent(-1), first(0), count(0) {}

    int32_t parent;  // src: reasoned (-1: none)
    uint32_t first;  // src: reasoned (0)
    uint32_t count;  // src: reasoned (0)
};

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t BranchInfoArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BranchInfo));
    if (index != (uint32_t)-1) {
        new (&static_cast<BranchInfo*>(data)[index]) BranchInfo;
    }
    return index;
}
}   // namespace f4m_141cdcfa0

// @f4 0x141cdcff0
// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141cdd000 {
struct BSProceduralGeometry_Lightning_Instance_BranchInfo;  // BSProceduralGeometry::Lightning::Instance::BranchInfo

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BSProceduralGeometry_Lightning_Instance_BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSProceduralGeometry_Lightning_Instance_BranchInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSProceduralGeometry::Lightning::Instance::BranchInfo) */);
}
}   // namespace f4m_141cdd000

// @f4 0x141cdd030
// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141cdd040 {
struct BSProceduralGeometry_Lightning_Instance_BranchInfo;  // BSProceduralGeometry::Lightning::Instance::BranchInfo

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BSProceduralGeometry_Lightning_Instance_BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSProceduralGeometry_Lightning_Instance_BranchInfoArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cdd040

// @f4 0x141cdd060
// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141cdd070 {
struct Entry
{
    uint32_t unknown000;
    uint64_t unknown004;
};


struct Object
{
    Entry* entries;
};

void BSTArray_ConstructDefaultItems(Object* object, uint32_t index, uint32_t count)
{
    uint64_t elementIndex = index;
    Entry* entry = object->entries + elementIndex;
    if (count != 0)
    {
        uint64_t remaining = count;
        uint64_t zero = 0;
        do
        {
            if (entry != nullptr)
            {
                entry->unknown000 = 0xffffffff;
                entry->unknown004 = zero;
            }
            ++entry;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_141cdd070

// @f4 0x141cdd0a0
// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141cdd0b0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_141cdd0b0

// @f4 0x141cdd0b0
// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_141cdd0c0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141cdd0c0

// @f4 0x141cdd0c0
// BSProceduralGeometry::Geometry::QBound   bsproceduralgeometry.h:53
namespace f4m_141cdd0d0 {
// lea rax, [rcx + 0x30]. // src: reasoned name

void* BSProceduralGeometry_Geometry_QBound(void* self)
{
    return (char*)self + 0x30;
}
}   // namespace f4m_141cdd0d0

// @f4 0x141cdd0d0
// BSProceduralGeometry::Lightning::Instance::QBranches   bsproceduralgeometry.h:163
namespace f4m_141cdd0e0 {
// lea rax, [rcx + 0x50]. // src: reasoned name

void* Lightning_Instance_QBranches(void* self)
{
    return (char*)self + 0x50;
}
}   // namespace f4m_141cdd0e0

// @f4 0x141cdd0e0
// BSProceduralGeometry::Lightning::Instance::QGeometry   bsproceduralgeometry.h:162
namespace f4m_141cdd0f0 {
// Returns its argument unchanged.
void* Lightning_Instance_QGeometry(void* object)
{
    return object;
}
}   // namespace f4m_141cdd0f0

// @f4 0x141cdd0f0
// BSProceduralGeometry::Geometry::QNormals   bsproceduralgeometry.h:52
namespace f4m_141cdd100 {
// An eight-byte value returned through memory.
struct Value_141cdd100
{
    Value_141cdd100(const Value_141cdd100& other) : value(other.value) {}

    uint64_t value;
};

struct Object_141cdd100
{
    Value_141cdd100 BSProceduralGeometry_Geometry_QNormals() const;

    uint8_t unk00[0x28];
    Value_141cdd100 value; // 0x28
};

// Returns a copy of the value.
Value_141cdd100 Object_141cdd100::BSProceduralGeometry_Geometry_QNormals() const
{
    return value;
}
}   // namespace f4m_141cdd100

// @f4 0x141cdd100
// BSProceduralGeometry::Geometry::QNumTris   bsproceduralgeometry.h:47
namespace f4m_141cdd110 {
struct C {
    unsigned char pad00;
    unsigned char pad01;
    unsigned short unk02;
};

unsigned short BSProceduralGeometry_Geometry_QNumTris(C* self)
{
    return self->unk02;
}
}   // namespace f4m_141cdd110

// @f4 0x141cdd110
// BSProceduralGeometry::Geometry::QNumVerts   bsproceduralgeometry.h:46
namespace f4m_141cdd120 {
unsigned short BSProceduralGeometry_Geometry_QNumVerts(const unsigned short* value)
{
    return *value;
}
}   // namespace f4m_141cdd120

// @f4 0x141cdd120
// BSProceduralGeometry::Geometry::QTangentSpace   bsproceduralgeometry.h:54
namespace f4m_141cdd130 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    unsigned char pad40;
    unsigned char unk41;
};

unsigned char BSProceduralGeometry_Geometry_QTangentSpace(C* self)
{
    return self->unk41;
}
}   // namespace f4m_141cdd130

// @f4 0x141cdd130
// BSProceduralGeometry::Geometry::QTexCoords   bsproceduralgeometry.h:49
namespace f4m_141cdd140 {
// lea rax, [rcx + 0x10]. // src: reasoned name

void* BSProceduralGeometry_Geometry_QTexCoords(void* self)
{
    return (char*)self + 0x10;
}
}   // namespace f4m_141cdd140

// @f4 0x141cdd140
// BSProceduralGeometry::Geometry::QTriIndices   bsproceduralgeometry.h:50
namespace f4m_141cdd150 {
// mov rax, qword ptr [rcx + 0x18]. // src: reasoned name

void* BSProceduralGeometry_Geometry_QTriIndices(void* self, void* a2)
{
    return *(void**)((char*)self + 0x18);
}
}   // namespace f4m_141cdd150

// @f4 0x141cdd150
// BSProceduralGeometry::Geometry::QVertColors   bsproceduralgeometry.h:51
namespace f4m_141cdd160 {
// lea rax, [rcx + 0x20]. // src: reasoned name

void* BSProceduralGeometry_Geometry_QVertColors(void* self)
{
    return (char*)self + 0x20;
}
}   // namespace f4m_141cdd160

// @f4 0x141cdd160
// BSProceduralGeometry::Geometry::QVerts   bsproceduralgeometry.h:48
namespace f4m_141cdd170 {
// lea rax, [rcx + 8]. // src: reasoned name

void* BSProceduralGeometry_Geometry_QVerts(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_141cdd170

// @f4 0x141cdd170
// BSTArray<unsigned short,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141cdd180 {
struct ScrapHeap;
struct ArrayOperations;

struct ScrapWordArray
{
    ScrapHeap* heap;
    uint16_t* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct ArrayAllocation
{
    const ArrayOperations* operations;
    ScrapWordArray* array;

    explicit ArrayAllocation(ScrapWordArray* array);
};

extern const ArrayOperations DAT_142c49db8;

inline ArrayAllocation::ArrayAllocation(ScrapWordArray* storage)
    : operations(&DAT_142c49db8), array(storage) {}

bool BSTArrayBase_SetAllocSize(uint32_t* count, ArrayAllocation* allocation, uint32_t capacity,
                  uint32_t requested, uint32_t elementSize);

bool BSTArray_SetAllocSize(ScrapWordArray* array, uint32_t requested)
{
    const uint32_t capacity = array->capacity;
    ArrayAllocation allocation(array);
    return BSTArrayBase_SetAllocSize(&array->count, &allocation, capacity,
                        requested, sizeof(*array->entries));
}
}   // namespace f4m_141cdd180

// @f4 0x141cdd1b0
// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141cdd1c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_141cdd1c0

// @f4 0x141cdd1f0
// BSTArray<NiPoint3,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141cdd200 {
extern const unsigned char DAT_142c49db8[];

// ScrapHeap  // src: PDB 1.10.155
struct ScrapHeap;

// BSTArray<NiPoint3,BSScrapArrayAllocator> : BSScrapArrayAllocator, BSTArrayBase  // src: PDB 1.10.155
struct NiPoint3Array : BSScrapArrayAllocator, BSTArrayBase
{
    bool BSTArray_SetAllocSize_3(unsigned int aiAllocSize);
};

// ScrapArrayFunctor  // src: PDB 1.10.155
struct ScrapArrayFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  // src: modding community
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, ScrapArrayFunctor* functor, uint32_t uiAllocSize, uint32_t aiAllocSize, uint32_t itemSize);

// BSTArray<NiPoint3,BSScrapArrayAllocator>::SetAllocSize  // src: PDB 1.10.155
bool NiPoint3Array::BSTArray_SetAllocSize_3(unsigned int aiAllocSize)
{
    unsigned int uiAllocSize = this->capacity;
    ScrapArrayFunctor functor;
    functor.vftable = DAT_142c49db8;
    functor.allocator = this;
    return BSTArrayBase_SetAllocSize(this, &functor, uiAllocSize, aiAllocSize, sizeof(NiPoint3));
}
}   // namespace f4m_141cdd200

// @f4 0x141cdd260
// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141cdd270 {
struct BSProceduralGeometry_Lightning_Instance_BranchInfo;  // BSProceduralGeometry::Lightning::Instance::BranchInfo
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BSProceduralGeometry_Lightning_Instance_BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BSProceduralGeometry_Lightning_Instance_BranchInfoArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 12  /* sizeof(BSProceduralGeometry::Lightning::Instance::BranchInfo) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 12  /* sizeof(BSProceduralGeometry::Lightning::Instance::BranchInfo) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_141cdd270

// @f4 0x142af4e00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142af4e10 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142af4e10

// @f4 0x142bfe730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bfe740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfe740

// @f4 0x142bfe740
// `dynamic atexit destructor for 'fBendableSplineSagPct''
namespace f4m_142bfe750 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* fBendableSplineSagPct_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBendableSplineSagPct:General" (the key of the setting at fBendableSplineSagPct_f)
void DestroyINISetting_fBendableSplineSagPct_General()
{
	fBendableSplineSagPct_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&fBendableSplineSagPct_f));
	Setting_dtor(&fBendableSplineSagPct_f);
}
}   // namespace f4m_142bfe750

// @f4 0x142bfe780
// BSProceduralGeometry::BendableSpline::`dynamic atexit destructor for 'fBendableSplineSegmentLengthPct''
namespace f4m_142bfe790 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBendableSplineSegmentLengthPct:General" (the key of the setting at BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct)
void DestroyINISetting_fBendableSplineSegmentLengthPct_General()
{
	BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct));
	Setting_dtor(&BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct);
}
}   // namespace f4m_142bfe790
