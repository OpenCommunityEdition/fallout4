#include "f4_common.h"


// @f4 0x142af4e10
// `dynamic initializer for 'fBendableSplineSagPct''   bsproceduralgeometry.cpp:29
namespace f4m_142af4e20 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBendableSplineSagPct();
extern "C" uint8_t fBendableSplineSagPct_f[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af4e20() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &fBendableSplineSagPct_f);
    etMemContextS = prev;
    atexit_f(destroy_fBendableSplineSagPct);
}
}   // namespace f4m_142af4e20

// @f4 0x142af4e80
// BSProceduralGeometry::BendableSpline::`dynamic initializer for 'fBendableSplineSegmentLengthPct''   bsproceduralgeometry.cpp:157
namespace f4m_142af4e90 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl BSProceduralGeometry_BendableSpline_destroy_fBendableSplineSegmentLengthPct();
extern "C" uint8_t BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af4e90() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct);
    etMemContextS = prev;
    atexit_f(BSProceduralGeometry_BendableSpline_destroy_fBendableSplineSegmentLengthPct);
}
}   // namespace f4m_142af4e90
