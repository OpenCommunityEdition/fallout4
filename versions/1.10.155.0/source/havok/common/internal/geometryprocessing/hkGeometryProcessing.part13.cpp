#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <float.h>
#include <stddef.h>
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include "havok_base.h"
#include <new>
#include "BSTArray.h"

// @f4 0x14180d230
// hkGeometryProcessing::ConstFunction<hkGeometryProcessing::IFunction<hkVector4f,float> >::`scalar deleting destructor'
namespace f4m_14180d240 {
void op_delete(void *object);

extern void *DAT_142dcb008;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *hkGeometryProcessing_ConstFunction_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142dcb008;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_14180d240

// @f4 0x14180d260
// hkGeometryProcessing::IFunction<hkVector4f,float>::`scalar deleting destructor'
namespace f4m_14180d270 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dcb008[];
void op_delete(Object*, unsigned char);

void* hkGeometryProcessing_IFunction_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142dcb008;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14180d270

// @f4 0x14180eae0
// hkGeometryProcessing::ConstFunction<hkGeometryProcessing::IFunction<hkVector4f,float> >::evaluate   hkgeometryprocessing.h:231
namespace f4m_14180eaf0 {
struct Record_14180eaf0
{
    unsigned __int64 unk00;
    float value;
};
float hkGeometryProcessing_ConstFunction_evaluate(const Record_14180eaf0* record)
{
    return record->value;
}
}   // namespace f4m_14180eaf0
