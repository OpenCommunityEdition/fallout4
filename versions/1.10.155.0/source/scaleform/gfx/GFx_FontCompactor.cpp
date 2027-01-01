#include <string.h>
#include "scaleform/gfx/gfx_fontcompactor.h"
#include "scaleform/gfx/gfx_pathdatastorage.h"
#include "scaleform/kernel/sf_arraypaged.h"

namespace Scaleform { namespace GFx {

FontCompactor::~FontCompactor() {}

void FontCompactor::extendBounds(int *apValue, int *apValue2, int *apValue3, int *apValue4, int aiValue, int aiValue2) {
    if (aiValue < *apValue)
        *apValue = aiValue;
    if (aiValue2 < *apValue2)
        *apValue2 = aiValue2;
    if (aiValue > *apValue3)
        *apValue3 = aiValue;
    if (aiValue2 > *apValue4)
        *apValue4 = aiValue2;
}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::FontCompactor::QuadTo(short cx, short cy, short ax, short ay) {
    ContourType &contour = TmpContours.Back();
    VertexType v;
    if (contour.DataSize) {
        v = TmpVertices.Back();
        v.x >>= 1;
        int cross = (cx - ax) * (ay - v.y) - (cy - ay) * (ax - v.x);
        if (cross < 0)
            cross = -cross;
        if (cross <= 5) {
            LineTo(ax, ay);
            return;
        }
    }
    v.x = cx << 1 | 1;
    v.y = cy;
    TmpVertices.PushBack(v);
    v.x = ax << 1 | 1;
    v.y = ay;
    TmpVertices.PushBack(v);
    TmpContours.Back().DataSize += 2;
}

bool Scaleform::GFx::FontCompactor::PathsEqual(unsigned int pos, const Scaleform::GFx::FontCompactor &cmpPath, unsigned int cmpPos) const {
    unsigned int size;
    unsigned int uiValue;
    unsigned int offset = pos + Decoder.ReadUInt30(pos, &size);
    unsigned int otherOffset = cmpPos + cmpPath.Decoder.ReadUInt30(cmpPos, &uiValue);
    if (size != uiValue)
        return false;
    unsigned char edge[10];
    unsigned char aBuffer[10];
    unsigned int count = size >> 1;
    while (count--) {
        unsigned int length = Decoder.ReadRawEdge(offset, edge);
        unsigned int otherLength = cmpPath.Decoder.ReadRawEdge(otherOffset, aBuffer);
        if (length != otherLength || memcmp(edge, aBuffer, length))
            return false;
        offset += length;
        otherOffset += otherLength;
    }
    return true;
}

unsigned long Scaleform::GFx::FontCompactor::ComputePathHash(unsigned int position) const {
    unsigned int packedCount;
    unsigned long hash = 0;
    position += Decoder.ReadUInt30(position, &packedCount);
    unsigned int edgeCount = packedCount >> 1;
    while (edgeCount) {
        --edgeCount;
        unsigned char edge[16];
        unsigned int edgeSize = Decoder.ReadRawEdge(position, edge);
        position += edgeSize;
        for (unsigned int i = 0; i < edgeSize; ++i)
            hash = hash * 33 ^ edge[i];
    }
    return hash;
}

void Scaleform::GFx::FontCompactor::EndGlyph(unsigned int auiArg1, int auiArg2, bool auiArg3) {
    EndGlyph(auiArg3);
    AssignGlyphInfo(static_cast<unsigned int>(GlyphInfoTable.GetSize()) - 1, auiArg1, auiArg2);
}
