#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141986430
// getVtablehkbStringEventPayload   hkbeventpayloadreflection.cpp:706
namespace f4m_141986440 {
class hkbEventPayload : public hkReferencedObject {
public:
    hkbEventPayload(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
};

class hkbStringEventPayload : public hkbEventPayload {
public:
    hkbStringEventPayload(hkFinishLoadedObjectFlag flag) : hkbEventPayload(flag), m_data(flag) {}
    hkStringPtr m_data;
};

// src: PC_PDB_2019 0x141986440
const void* getVtablehkbStringEventPayload() {
    uint64_t storage[3];
    hkFinishLoadedObjectFlag flag;
    hkbStringEventPayload* u = new (storage) hkbStringEventPayload(flag);
    return *reinterpret_cast<const void* const*>(u);
}
}   // namespace f4m_141986440
