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

void NiColor::SaveBinary(NiStream &stream) {
    NiBinaryStream *stream2 = &stream.Ostr();
    stream2->Write(this, 4);
    stream2 = &stream.Ostr();
    stream2->Write(&g, 4);
    stream2 = &stream.Ostr();
    stream2->Write(&b, 4);
}

void NiColor::LoadBinary(NiStream &stream, NiColor *pkValues, unsigned int uiNumValues) {
    NiBinaryStream *s = &stream.Istr();
    s->Read(pkValues, static_cast<unsigned __int64>(uiNumValues * 3) << 2);
}

void NiColor::SaveBinary(NiStream &stream, NiColor *pkValues, unsigned int uiNumValues) {
    NiBinaryStream *out = &stream.Ostr();
    out->Write(pkValues, uiNumValues * 12);
}

void NiColorA::LoadBinary(NiStream &stream) {
    NiBinaryStream *stream2 = &stream.Istr();
    stream2->Read(this, 4);
    stream2 = &stream.Istr();
    stream2->Read(&g, 4);
    stream2 = &stream.Istr();
    stream2->Read(&b, 4);
    stream2 = &stream.Istr();
    stream2->Read(&a, 4);
}

void NiColorA::LoadBinary(NiStream &stream, NiColorA *pkValues, unsigned int uiNumValues) {
    NiBinaryStream *child = &stream.Istr();
    child->Read(pkValues, static_cast<unsigned __int64>(uiNumValues * 4) * 4);
}
