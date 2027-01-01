#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix.h"
#include "scaleform/render/render_matrix2x4.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

void Matrix::SetMatrix(const Render::Matrix2x4<double> &arMatrix2x4) {
    a = arMatrix2x4.M[0][0];
    b = arMatrix2x4.M[1][0];
    c = arMatrix2x4.M[0][1];
    d = arMatrix2x4.M[1][1];
    tx = arMatrix2x4.M[0][3];
    ty = arMatrix2x4.M[1][3];
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom
