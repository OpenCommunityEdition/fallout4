#include <float.h>
#include <math.h>
#include "bscore/bscoremath.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiPoint3::SaveBinary(NiStream &stream) const {
    NiBinaryStream *pBinaryStream = &stream.Ostr();
    pBinaryStream->Write(this, 4);
    NiBinaryStream *pBinaryStream2 = &stream.Ostr();
    pBinaryStream2->Write(&y, 4);
    NiBinaryStream *pBinaryStream3 = &stream.Ostr();
    pBinaryStream3->Write(&z, 4);
}

float NiPoint3::GetZAngleFromVector() const {
    float fzAngle = const_cast<NiPoint3 *>(this)->GetUnclampedZAngleFromVector();
    if (ValidZAngle()) {
        fzAngle = fmodf(fzAngle, DEG_360);
        if (fzAngle < 0.0f)
            fzAngle += DEG_360;
    }
    return fzAngle;
}

float NiPoint3::GetUnclampedZAngleFromVector() const {
    float fretangle = x;
    float fValue = y;
    if (fValue != 0.0f) {
        fretangle = atanf(fretangle / fValue);
        if (!(0.0f <= fValue))
            return fretangle + 3.1415927f;
    } else {
        if (0.0f < fretangle)
            return DEG_90;
        if (fretangle != 0.0f)
            return DEG_1 * 270.0f;
        fretangle = FLT_MAX;
    }
    return fretangle;
}

bool NiPoint3::IsOk() const {
    if (x != FLT_MAX && !_isnan(x) && _finite(x) && y != FLT_MAX && !_isnan(y) && _finite(y) && z != FLT_MAX && !_isnan(z) && _finite(z))
        return true;
    return false;
}
