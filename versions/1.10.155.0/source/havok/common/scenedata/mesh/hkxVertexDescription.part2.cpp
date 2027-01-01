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
