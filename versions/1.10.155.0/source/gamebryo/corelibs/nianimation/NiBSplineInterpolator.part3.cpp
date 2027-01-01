#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <new>
#include "BSFixedString.h"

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
