#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiColor::Clamp() {
    if (r > 1.0f)
        r = 1.0f;
    if (g > 1.0f)
        g = 1.0f;
    if (b > 1.0f)
        b = 1.0f;
}

void NiColor::Scale() {
    float fMax = r;
    if (g > fMax)
        fMax = g;
    if (b > fMax)
        fMax = b;
    if (fMax > 1.0f) {
        float fInvMax = 1.0f / fMax;
        r *= fInvMax;
        g *= fInvMax;
        b *= fInvMax;
    }
}

void NiColorA::Clamp() {
    if (1.0f < r)
        r = 1.0f;
    if (1.0f < g)
        g = 1.0f;
    if (1.0f < b)
        b = 1.0f;
    if (1.0f < a)
        a = 1.0f;
}

void NiColor::LoadBinary(NiStream &stream, NiColor *pkValues, unsigned int uiNumValues) {
    NiBinaryStream *s = &stream.Istr();
    s->Read(pkValues, static_cast<unsigned __int64>(uiNumValues * 3) << 2);
}

void NiColor::SaveBinary(NiStream &stream, NiColor *pkValues, unsigned int uiNumValues) {
    NiBinaryStream *out = &stream.Ostr();
    out->Write(pkValues, uiNumValues * 12);
}

void NiColorA::SaveBinary(NiStream &stream) {
    stream.Ostr().Write(this, 4);
    NiStreamSaveBinary(stream, g);
    NiStreamSaveBinary(stream, b);
    NiStreamSaveBinary(stream, a);
}

void NiColorA::LoadBinary(NiStream &stream, NiColorA *pkValues, unsigned int uiNumValues) {
    NiBinaryStream *child = &stream.Istr();
    child->Read(pkValues, static_cast<unsigned __int64>(uiNumValues * 4) * 4);
}

void NiColorA::SaveBinary(NiStream &stream, NiColorA *pkValues, unsigned int uiNumValues) {
    stream.Ostr().Write(pkValues, uiNumValues << 4);
}
