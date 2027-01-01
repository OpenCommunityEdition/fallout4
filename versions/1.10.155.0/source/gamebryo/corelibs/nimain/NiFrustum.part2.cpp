#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>

// @f4 0x141bae1f0
// NiFrustum::NiFrustum   nifrustum.cpp:32
namespace f4m_141bae200 {
// src: REASONED initializes selected object fields from the argument and defaults.
uint8_t* InitializeFieldsFromArgumentAt18And0And8And10(uint8_t* fields, uint8_t value) {
    fields[24] = value;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    return fields;
}
}   // namespace f4m_141bae200
