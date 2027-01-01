#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x14171c4c0
// BShkVisibilityController::QAVObjectTarget   bshkvisibilitycontroller.cpp:42
namespace f4m_14171c4d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BShkVisibilityController_QAVObjectTarget(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_14171c4d0

// @f4 0x142ae1280
// `dynamic initializer for 'registerVisController''   bshkvisibilitycontroller.cpp:48
namespace f4m_142ae1290 {
struct Object_142ae1290;

struct Object_142ae1290
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern unsigned char DAT_142dc2110[];
extern unsigned char DAT_142dc2130[];
extern void* registerVisController_f;
Object_142ae1290* BSTSingletonImplicit_QInstance();
void* BSTScatterTableBase_SetAtImpl(void*, void*, void*);
void* BSFixedString_ctor(void*, const char*);
void* BSFixedString_dtor(void*);
void atexit_f(uint32_t* key);
void destroy_registerVisController();

void init_registerVisController()
{
    {
        __int64 tmp;
        void* tmp2;
        void* result = BSFixedString_ctor(&tmp, "hkVis");
        registerVisController_f = DAT_142dc2110;
        tmp2 = &registerVisController_f;
        Object_142ae1290* result2 = (Object_142ae1290*)BSTSingletonImplicit_QInstance();
        BSTScatterTableBase_SetAtImpl(&result2->m8, result, &tmp2);
        registerVisController_f = DAT_142dc2130;
        BSFixedString_dtor(&tmp);
    }
    atexit_f(reinterpret_cast<uint32_t*>(&destroy_registerVisController));
}
}   // namespace f4m_142ae1290

// @f4 0x142bfc9b0
// `dynamic atexit destructor for 'registerVisController''
namespace f4m_142bfc9c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ce9a90;
extern void* registerVisController_f;

void destroy_registerVisController()
{
    registerVisController_f = &DAT_142ce9a90;
}
}   // namespace f4m_142bfc9c0
