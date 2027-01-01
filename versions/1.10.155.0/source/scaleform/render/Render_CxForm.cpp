#include "scaleform/render/render_cxform.h"

namespace Scaleform { namespace Render {

Cxform::Cxform() {
    M[0][0] = 1.0f;
    M[0][1] = 1.0f;
    M[1][1] = 0.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
    M[0][2] = 1.0f;
    M[0][3] = 1.0f;
    M[1][0] = 0.0f;
}

void Cxform::Append_NonOpt(const Cxform &arCxform) {
    M[1][0] = arCxform.M[1][0] + M[1][0] * arCxform.M[0][0];
    M[1][1] = arCxform.M[1][1] + arCxform.M[0][1] * M[1][1];
    M[1][2] = arCxform.M[1][2] + arCxform.M[0][2] * M[1][2];
    M[1][3] = arCxform.M[1][3] + arCxform.M[0][3] * M[1][3];
    M[0][0] = M[0][0] * arCxform.M[0][0];
    float fValue = M[0][2];
    M[0][1] = M[0][1] * arCxform.M[0][1];
    float fValue2 = M[0][3];
    M[0][2] = arCxform.M[0][2] * fValue;
    M[0][3] = arCxform.M[0][3] * fValue2;
}

void Cxform::SetToAppend_NonOpt(const Cxform &arCxform, const Cxform &arCxform2) {
    M[1][0] = arCxform.M[1][0] * arCxform2.M[0][0] + arCxform2.M[1][0];
    M[1][1] = arCxform.M[1][1] * arCxform2.M[0][1] + arCxform2.M[1][1];
    M[1][2] = arCxform.M[1][2] * arCxform2.M[0][2] + arCxform2.M[1][2];
    M[1][3] = arCxform.M[1][3] * arCxform2.M[0][3] + arCxform2.M[1][3];
    M[0][0] = arCxform.M[0][0] * arCxform2.M[0][0];
    M[0][1] = arCxform.M[0][1] * arCxform2.M[0][1];
    M[0][2] = arCxform.M[0][2] * arCxform2.M[0][2];
    M[0][3] = arCxform.M[0][3] * arCxform2.M[0][3];
}

void Cxform::SetIdentity() {
    M[0][0] = 1.0f;
    M[0][1] = 1.0f;
    M[0][2] = 1.0f;
    M[0][3] = 1.0f;
    M[1][0] = 0.0f;
    M[1][1] = 0.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}

}}  // namespace Scaleform::Render
