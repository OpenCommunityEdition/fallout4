#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <new>
#include "BSFixedString.h"

// @f4 0x141c55990
// NiBSplineInterpolator::LoadBinary   nibsplineinterpolator.cpp:140
namespace f4m_141c559a0 {
// src: PC_PDB_2019 0x141c559a0 (declaration types; members are read and written at byte offsets)

bool NiInterpolator_LoadBinary(uint8_t*, uint8_t*);
uint8_t* NiStream_ResolveLinkID(uint8_t*);

void NiBSplineInterpolator_LoadBinary(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint64_t t3;
    uint64_t t4;
    uint64_t r5;
    uint8_t* r6;
    uint64_t t7;
    int32_t r8;
    uint8_t* r9;
    uint64_t t10;
    int32_t r11;
    NiInterpolator_LoadBinary(self, a1);
    t0 = *(uint64_t*)(a1 + 0x398);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x28))(t0, (self + 0x18), 4);
    *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) + r2);
    t3 = *(uint64_t*)(a1 + 0x398);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
    r5 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x28))(t3, (self + 0x1c), 4);
    *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) + r5);
    r6 = NiStream_ResolveLinkID(a1);
    t7 = *(uint64_t*)(self + 0x20);
    if ((t7 != (uint64_t)r6)) {
        if (((uint64_t)r6 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r6 + 0x8));
            v0 = r6;
        } else {
            v0 = 0;
        }
        *(uint64_t*)(self + 0x20) = (uint64_t)v0;
        if ((t7 != (uint64_t)0)) {
            r8 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t7 + 0x8));
            if ((r8 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t7) + 0x8))();
            }
        }
    }
    r9 = NiStream_ResolveLinkID(a1);
    t10 = *(uint64_t*)(self + 0x28);
    if ((t10 != (uint64_t)r9)) {
        if (((uint64_t)r9 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r9 + 0x8));
            v1 = r9;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(self + 0x28) = (uint64_t)v1;
        if ((t10 != (uint64_t)0)) {
            r11 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t10 + 0x8));
            if ((r11 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t10) + 0x8))();
            }
        }
    }
}
}   // namespace f4m_141c559a0

// @f4 0x141c55ae0
// NiBSplineInterpolator::SaveBinary   nibsplineinterpolator.cpp:168
namespace f4m_141c55af0 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class SplineBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: Gamebryo (NiStream: slot 11 saves an object's link ID; its input stream at +0x398, output stream at +0x3A0)
class SplineStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual void SaveLinkID(const void* object);   // slot 11

    uint8_t unk008[0x390];
    SplineBinaryStream* input;    // 398
    SplineBinaryStream* output;   // 3A0
};

// src: modding community (NiStreamSaveBinary, inlined)
template <class T>
inline void SplineSaveBinary(SplineStream& stream, const T& value)
{
    SplineBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiBSplineInterpolator@@); the fields this function streams
struct NiBSplineInterpolatorStreamView {
    uint8_t unk00[0x18];
    float startTime;      // 18
    float endTime;        // 1C
    void* splineData;     // 20
    void* basisData;      // 28
};

void NiInterpolator_SaveBinary(NiBSplineInterpolatorStreamView* interpolator, SplineStream& stream);  // NiInterpolator::SaveBinary

// src: RTTI (slot 30 of NiBSplineInterpolator's vtable) and Gamebryo (NiBSplineInterpolator::SaveBinary): the base
// interpolator, the start and end times, then the links to the spline data and the basis data.
void SaveBinary(NiBSplineInterpolatorStreamView* interpolator, SplineStream& stream)
{
    NiInterpolator_SaveBinary(interpolator, stream);
    SplineSaveBinary(stream, interpolator->startTime);
    SplineSaveBinary(stream, interpolator->endTime);
    stream.SaveLinkID(interpolator->splineData);
    stream.SaveLinkID(interpolator->basisData);
}
}   // namespace f4m_141c55af0

// @f4 0x141c55c90
// NiBSplineInterpolator::GetControlPointCount   nibsplineinterpolator.cpp:96
namespace f4m_141c55ca0 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t);
uint64_t NiBSplineBasisData_GetDegree3Basis(uint64_t);

uint32_t NiBSplineInterpolator_GetControlPointCount(int64_t *argument1,uint16_t argument2)

{
  uint16_t value1;
  int value2;
  uint32_t *value3;
  
  value1 = (uint16_t)((*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x1e0)))((uint64_t)(argument1)));
  if ((argument2 < value1) && (argument1[4] != 0)) {
    value2 = (int)((*reinterpret_cast<const StoredCallback2*>((*argument1 + 0x218)))((uint64_t)(argument1), (uint64_t)(argument2)));
    if (value2 != 0xffff) {
      value3 = (uint32_t *)NiBSplineBasisData_GetDegree3Basis((uint64_t)(argument1[5]));
      return *value3;
    }
  }
  return 0;
}
}   // namespace f4m_141c55ca0

// @f4 0x141c55d10
// NiBSplineInterpolator::GetAllocatedSize   nibsplineinterpolator.cpp:80
namespace f4m_141c55d20 {
// src: PC_PDB_2019 0x141c55d20
class NiBSplineInterpolator
{
private:
    // src: Virtual slot order inferred from the calls below.
    virtual void UnidentifiedVirtualSlot00();
    virtual void UnidentifiedVirtualSlot01();
    virtual void UnidentifiedVirtualSlot02();
    virtual void UnidentifiedVirtualSlot03();
    virtual void UnidentifiedVirtualSlot04();
    virtual void UnidentifiedVirtualSlot05();
    virtual void UnidentifiedVirtualSlot06();
    virtual void UnidentifiedVirtualSlot07();
    virtual void UnidentifiedVirtualSlot08();
    virtual void UnidentifiedVirtualSlot09();
    virtual void UnidentifiedVirtualSlot10();
    virtual void UnidentifiedVirtualSlot11();
    virtual void UnidentifiedVirtualSlot12();
    virtual void UnidentifiedVirtualSlot13();
    virtual void UnidentifiedVirtualSlot14();
    virtual void UnidentifiedVirtualSlot15();
    virtual void UnidentifiedVirtualSlot16();
    virtual void UnidentifiedVirtualSlot17();
    virtual void UnidentifiedVirtualSlot18();
    virtual void UnidentifiedVirtualSlot19();
    virtual void UnidentifiedVirtualSlot20();
    virtual void UnidentifiedVirtualSlot21();
    virtual void UnidentifiedVirtualSlot22();
    virtual void UnidentifiedVirtualSlot23();
    virtual void UnidentifiedVirtualSlot24();
    virtual void UnidentifiedVirtualSlot25();
    virtual void UnidentifiedVirtualSlot26();
    virtual void UnidentifiedVirtualSlot27();
    virtual void UnidentifiedVirtualSlot28();
    virtual void UnidentifiedVirtualSlot29();
    virtual void UnidentifiedVirtualSlot30();
    virtual void UnidentifiedVirtualSlot31();
    virtual void UnidentifiedVirtualSlot32();
    virtual void UnidentifiedVirtualSlot33();
    virtual void UnidentifiedVirtualSlot34();
    virtual void UnidentifiedVirtualSlot35();
    virtual void UnidentifiedVirtualSlot36();
    virtual void UnidentifiedVirtualSlot37();
    virtual void UnidentifiedVirtualSlot38();
    virtual void UnidentifiedVirtualSlot39();
    virtual void UnidentifiedVirtualSlot40();
    virtual void UnidentifiedVirtualSlot41();
    virtual void UnidentifiedVirtualSlot42();
    virtual void UnidentifiedVirtualSlot43();
    virtual void UnidentifiedVirtualSlot44();
    virtual void UnidentifiedVirtualSlot45();
    virtual void UnidentifiedVirtualSlot46();
    virtual void UnidentifiedVirtualSlot47();
    virtual void UnidentifiedVirtualSlot48();
    virtual void UnidentifiedVirtualSlot49();
    virtual void UnidentifiedVirtualSlot50();
    virtual void UnidentifiedVirtualSlot51();
    virtual void UnidentifiedVirtualSlot52();
    virtual void UnidentifiedVirtualSlot53();
    virtual void UnidentifiedVirtualSlot54();
    virtual void UnidentifiedVirtualSlot55();
    virtual void UnidentifiedVirtualSlot56();
    virtual void UnidentifiedVirtualSlot57();
    virtual void UnidentifiedVirtualSlot58();
    virtual void UnidentifiedVirtualSlot59();
    virtual void UnidentifiedVirtualSlot60();

    // src: Reasoned names for the factors in the channel size.
    virtual unsigned int GetControlPointDimension(unsigned short usChannel) const;
    virtual unsigned int GetControlPointCount(unsigned short usChannel) const;

    virtual void UnidentifiedVirtualSlot63();
    virtual void UnidentifiedVirtualSlot64();

    // src: Reasoned name for the choice of control point storage.
    virtual bool IsCompressed() const;

public:
    virtual unsigned int GetAllocatedSize(unsigned short usChannel) const;
};

// src: PC_PDB_2019 0x141c55d20
unsigned int NiBSplineInterpolator::GetAllocatedSize(unsigned short usChannel) const
{
    if (IsCompressed())
    {
        return static_cast<unsigned int>(sizeof(short) * (GetControlPointCount(usChannel) * GetControlPointDimension(usChannel)));
    }

    return static_cast<unsigned int>(sizeof(float) * (GetControlPointCount(usChannel) * GetControlPointDimension(usChannel)));
}
}   // namespace f4m_141c55d20

// @f4 0x142af2300
// `dynamic initializer for 'NiBSplineInterpolator::ms_RTTI''   nibsplineinterpolator.cpp:20
namespace f4m_142af2310 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineInterpolator_ms_RTTI;
extern TypeInfo NiInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineInterpolator type by name.  src: STRING "NiBSplineInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineInterpolator_ms_RTTI, "NiBSplineInterpolator", &NiInterpolator_ms_RTTI);
}
}   // namespace f4m_142af2310
