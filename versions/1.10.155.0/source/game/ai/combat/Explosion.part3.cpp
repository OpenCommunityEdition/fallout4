#include "f4_common.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSExtraData.h"
#include "BSSimpleList.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSHandleRefObject.h"
#include <utility>
#include "havok_base.h"
#include "TESForm.h"
#include <float.h>
#include <atomic>
#include <stdint.h>
#include <cstdlib>
#include <cstring>

// @f4 0x140fb11b0
// <lambda_675214b84f5e0f6442f9eeb8d1fd7b83>::operator()   aiprocess.h:1380
namespace f4m_140fb11c0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_675214b8_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140fb11c0

// @f4 0x140fb11e0
// <lambda_573db4ab40e379ffd129b80503e83eda>::operator()   aiprocess.h:1395
namespace f4m_140fb11f0 {
struct Target;
void BSTArray_Add_3(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_573db4ab_op_call(Target** slot)
{
    BSTArray_Add_3(*slot);
    return 1;
}
}   // namespace f4m_140fb11f0

// @f4 0x140fb3a50
// <lambda_170040794731642eccede00f7b0e1c10>::operator()   aiprocess.h:1441
namespace f4m_140fb3a60 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_17004079_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140fb3a60

// @f4 0x140fb3a90
// <lambda_6c9791baad61a258b8b7f023e65e6a33>::operator()   aiprocess.h:1453
namespace f4m_140fb3aa0 {
void BSTArray_Add_3(void* apArg1);

int lambda_6c9791ba_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_3(apArg1);
    return 1;
}
}   // namespace f4m_140fb3aa0

// @f4 0x140fb3ad0
// <lambda_4249ffbd3a92db73261fa1a96d0255cb>::operator()   aiprocess.h:1441
namespace f4m_140fb3ae0 {
struct Form_140fb3ae0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140fb3ae0
{
    void* unk00;
};

void BSTArray_Add_3(void* collector, Form_140fb3ae0** form);

struct Functor_140fb3ae0
{
    const uint8_t* formType;
    Collector_140fb3ae0** collector;

    uint32_t operator()(Form_140fb3ae0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_3((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_4249ffbd_op_call(Functor_140fb3ae0* self, Form_140fb3ae0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140fb3ae0
