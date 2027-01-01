#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418bc6e0
// hkbStateListener::clone   hkbstatelistener.cpp:13
namespace f4m_1418bc6f0 {
// src: PC_PDB_2019 (hkbStateListener), 16 bytes
class hkbStateListener {
public:
    virtual hkbStateListener* clone();
};

// The base listener cannot be copied.
// src: PC_PDB_2019 0x1418bc6f0
hkbStateListener* hkbStateListener::clone()
{
    return NULL;
}
}   // namespace f4m_1418bc6f0
