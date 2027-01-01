#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141ac3250
// hkxVertexDescription::hkxVertexDescription   hkxvertexdescription.cpp:13
namespace f4m_141ac3260 {
// src: PC_PDB_2019 0x141ac3260  hkxVertexDescription::hkxVertexDescription(hkFinishLoadedObjectFlag f)
struct hkxVertexDescription_ctor
{
    hkxVertexDescription_ctor();
};

hkxVertexDescription_ctor::hkxVertexDescription_ctor()
{
}
}   // namespace f4m_141ac3260

// @f4 0x141ac3260
// hkxVertexDescription::operator==   hkxvertexdescription.cpp:16
namespace f4m_141ac3270 {
// src: PC_PDB_2019 0x141ac3270
struct hkxVertexDescription {
  struct ElementDecl {
    unsigned int m_byteOffset;
    unsigned short m_type;
    unsigned short m_usage;
    unsigned int m_byteStride;
    unsigned char m_numValues;
    char pad[11];
    bool operator==(const ElementDecl& o) const {
      return m_type == o.m_type && m_usage == o.m_usage && m_byteOffset == o.m_byteOffset
          && m_byteStride == o.m_byteStride && m_numValues == o.m_numValues;
    }
  };
  ElementDecl* m_data;
  int m_size;
  int m_cap;
  bool operator==(const hkxVertexDescription& other) const;
};
bool hkxVertexDescription::operator==(const hkxVertexDescription& other) const
{
  if (m_size == other.m_size) {
    for (int i = 0; i < m_size; i++) {
      if (!(m_data[i] == other.m_data[i])) return false;
    }
    return true;
  }
  return false;
}
}   // namespace f4m_141ac3270

// @f4 0x141ac32d0
// hkArray<hkxVertexDescription::ElementDecl,hkContainerHeapAllocator>::hkArray<hkxVertexDescription::ElementDecl,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141ac32e0 {
// src: PC_PDB_2019 0x141ac32e0  hkArrayBase<hkxVertexDescription::ElementDecl>::hkArrayBase<hkxVertexDescription::ElementDecl>(hkFinishLoadedObjectFlag f)
struct hkArray_ctor
{
    hkArray_ctor();
};

hkArray_ctor::hkArray_ctor()
{
}
}   // namespace f4m_141ac32e0

// @f4 0x141ac32e0
// hkArrayBase<hkxVertexDescription::ElementDecl>::hkArrayBase<hkxVertexDescription::ElementDecl>   hkarray.h:291
namespace f4m_141ac32f0 {
// src: PC_PDB_2019 0x141ac32f0  hkArrayBase<hkxVertexDescription::ElementDecl>::hkArrayBase<hkxVertexDescription::ElementDecl>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_ctor
{
    hkArrayBase_ctor();
};

hkArrayBase_ctor::hkArrayBase_ctor()
{
}
}   // namespace f4m_141ac32f0

// @f4 0x141ac32f0
// hkEnum<enum hkxVertexDescription::DataType,unsigned short>::operator!=   hkbasetypes.h:771
namespace f4m_141ac3300 {
struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkEnum_op_differs(Object* apArg1, Object2* apArg2, unsigned short apArg3)
{
    apArg2->m0 = (apArg1->m0 != apArg3);
    return apArg2;
}
}   // namespace f4m_141ac3300

// @f4 0x141ac3300
// hkEnum<enum hkxVertexDescription::DataUsage,unsigned short>::operator!=   hkbasetypes.h:771
namespace f4m_141ac3310 {
struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkEnum_op_differs_2(Object* apArg1, Object2* apArg2, unsigned short apArg3)
{
    apArg2->m0 = (apArg1->m0 != apArg3);
    return apArg2;
}
}   // namespace f4m_141ac3310
