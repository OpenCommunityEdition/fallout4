#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <functional>
#include <new>
#include "BSIntrusiveRefCounted.h"
#include <memory>
#include <ctype.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>
#include <cstdint>
#include <windows.h>
#include <cstdlib>
#include <stddef.h>

// @f4 0x141381470
// BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>::ClearFront   bstobjectarena.h:346
namespace f4m_141381480 {
// src: PC_PDB_2019 0x141381480 (declaration types; members are read and written at byte offsets)

void BSTObjectArenaScrapAlloc_Deallocate(uint8_t*, uint8_t*);

void BSTObjectArena_ClearFront_2(uint8_t* self, bool a1)
{
    uint64_t t0;
    uint64_t t1;
    *(uint64_t*)(self + 0x30) = (*(uint64_t*)(self + 0x30) + (uint64_t)0x1010);
    t0 = *(uint64_t*)((self + 0x8));
    if ((*(uint64_t*)(self + 0x30) >= (t0 + (uint64_t)0x1010))) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x1010));
        if ((t0 == *(uint64_t*)(self + 0x18))) {
            *(uint64_t*)(self + 0x10) = (uint64_t)(self + 0x8);
            *(uint64_t*)(self + 0x28) = (uint64_t)0;
            *(uint64_t*)(self + 0x30) = (uint64_t)0;
            *(uint64_t*)(self + 0x18) = (uint64_t)0;
        } else {
            *(uint64_t*)(self + 0x30) = t1;
        }
        if (((uint8_t)(uint8_t)a1 != (uint8_t)0x0)) {
            BSTObjectArenaScrapAlloc_Deallocate(self, (uint8_t*)t0);
        } else {
            *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x1010)) = *(uint64_t*)(self + 0x20);
            *(uint64_t*)(self + 0x20) = *(uint64_t*)((self + 0x8));
        }
        *(uint64_t*)((self + 0x8)) = t1;
    }
    *(uint32_t*)(self + 0x38) = (*(uint32_t*)(self + 0x38) - 1);
}
}   // namespace f4m_141381480

// @f4 0x142ad5370
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142ad5380 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ad5380()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ad5380

// @f4 0x142ad53f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ad5400 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ad5400

// @f4 0x142ad5400
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ad5410 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ad5410

// @f4 0x142bf7f40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bf7f50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bf7f50

// @f4 0x142bf7f50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf7f60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bf7f60
