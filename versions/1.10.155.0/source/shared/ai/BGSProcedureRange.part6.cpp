#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stdlib.h>
#include <type_traits>
#include <stdint.h>
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <smmintrin.h>
#include <tmmintrin.h>
#include <stddef.h>
#include <math.h>
#include <stdio.h>
#include <limits.h>

// @f4 0x1400204a0
// hknpClosestHitCollector::operator delete   hknpclosesthitcollector.h:22
namespace f4m_1400204a0 {
extern "C" {
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* TlsGetValue(uint32_t);
}

struct Obj { void* vtbl; };

void hknpClosestHitCollector_op_delete(Obj* self)
{
    if (!self) return;
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** mgr = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*mgr;
    ((void(*)(void*, Obj*, uint32_t))vt[2])(mgr, self, 0x90);
}
}   // namespace f4m_1400204a0

// @f4 0x140027200
// hknpClosestHitCollector::getHits   hknpclosesthitcollector.inl:38
namespace f4m_140027200 {
class hknpCollisionResult;
class hknpClosestHitCollector { public: unsigned __int64 prefix[3]; unsigned char hitStorage[1]; virtual const hknpCollisionResult* getHits() const; };
// src: PC_PDB_2019 0x140027200
const hknpCollisionResult* hknpClosestHitCollector::getHits() const {
 return reinterpret_cast<const hknpCollisionResult*>(hitStorage);
}
}   // namespace f4m_140027200
