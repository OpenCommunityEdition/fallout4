#pragma once

class NiAVObject;

namespace BSPreCulledObjects {

struct ObjectRecord {
    NiAVObject * pObj;  // 0x0
    unsigned int Flags;  // 0x8
};

}  // namespace BSPreCulledObjects
