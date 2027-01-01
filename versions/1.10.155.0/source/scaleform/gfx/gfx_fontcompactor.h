#pragma once
#include "scaleform/gfx/gfx_pathdatastorage.h"
#include "scaleform/kernel/sf_arraypaged.h"
#include "scaleform/kernel/sf_arrayunsafe.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { template <class T, class U> class HashsetCachedEntry; template <class T, int U, int V, int W> class ArrayPagedLH_POD; template <class T, int U> struct AllocatorGH; template <class T> class FixedSizeHash; }
namespace Scaleform { namespace GFx { class FontCompactor; template <class T> class CompactedFont; template <class T> class GlyphPathIterator; }}
namespace Scaleform { namespace Render { template <class T> class Rect; }}

namespace Scaleform {

namespace GFx {

// Reads the outline of a glyph: its bounds, then contours of edges. A contour that an earlier glyph has too is only a reference to that.
template <class ContainerType>
class GlyphPathIterator {
public:
    typedef PathDataDecoder<ContainerType> PathDataDecoderType;
    GlyphPathIterator(const ContainerType &data) : Data(data) { }
    void ReadBounds(unsigned pos) {
        int v;
        Pos = pos;
        Pos += Data.ReadSInt15(Pos, &v);
        XMin = short(v);
        Pos += Data.ReadSInt15(Pos, &v);
        YMin = short(v);
        Pos += Data.ReadSInt15(Pos, &v);
        XMax = short(v);
        Pos += Data.ReadSInt15(Pos, &v);
        YMax = short(v);
    }
    bool ValidBounds() const { return XMin < XMax && YMin < YMax; }
    void SetSpaceBounds(unsigned advance) {
        XMin = YMin = YMax = 0;
        XMax = short(advance);
    }
    void StartGlyph(unsigned pos) {
        ReadBounds(pos);
        Pos += Data.ReadUInt15(Pos, &NumContours);
        readPathHeader();
    }
    Render::Rect<float> &GetBounds(Render::Rect<float> *bounds) const {
        *bounds = Render::Rect<float>(XMin, YMin, XMax, YMax);
        return *bounds;
    }
    int GetWidth() const { return XMax - XMin; }
    int GetHeight() const { return YMax - YMin; }
    bool IsFinished() const { return NumContours == 0; }
    void AdvancePath() {
        --NumContours;
        readPathHeader();
    }
    int GetMoveX() const { return MoveX; }
    int GetMoveY() const { return MoveY; }
    bool IsPathFinished() const { return NumEdges == 0; }
    void ReadEdge(int *data) {
        EdgePos += Data.ReadEdge(EdgePos, data);
        switch (data[0]) {
        case PathDataTypes::Edge_HLine:
            MoveX += data[1];
            data[0] = PathDataTypes::Edge_Line;
            data[1] = MoveX;
            data[2] = MoveY;
            break;
        case PathDataTypes::Edge_VLine:
            MoveY += data[1];
            data[0] = PathDataTypes::Edge_Line;
            data[1] = MoveX;
            data[2] = MoveY;
            break;
        case PathDataTypes::Edge_Line:
            MoveX += data[1];
            MoveY += data[2];
            data[1] = MoveX;
            data[2] = MoveY;
            break;
        case PathDataTypes::Edge_Quad:
            MoveX += data[1];
            MoveY += data[2];
            data[1] = MoveX;
            data[2] = MoveY;
            MoveX += data[3];
            MoveY += data[4];
            data[3] = MoveX;
            data[4] = MoveY;
            break;
        }
        if (NumEdges)
            --NumEdges;
        if (NumEdges == 0 && JumpToPos)
            Pos = EdgePos;
    }
private:
    void readPathHeader() {
        if (NumContours) {
            Pos += Data.ReadSInt15(Pos, &MoveX);
            Pos += Data.ReadSInt15(Pos, &MoveY);
            Pos += Data.ReadUInt30(Pos, &NumEdges);
            EdgePos = Pos;
            JumpToPos = true;
            if (NumEdges & 1) {
                EdgePos = NumEdges >> 1;
                EdgePos += Data.ReadUInt30(EdgePos, &NumEdges);
                JumpToPos = false;
            }
            NumEdges >>= 1;
        }
    }
    PathDataDecoder<ContainerType> Data;
    unsigned Pos;
    short XMin;
    short YMin;
    short XMax;
    short YMax;
    int MoveX;
    int MoveY;
    unsigned NumContours;
    unsigned NumEdges;
    unsigned EdgePos;
    bool JumpToPos;
};

template <class ContainerType>
class CompactedFont : public RefCountBaseNTS<CompactedFont<ContainerType>, 261> {
public:
    typedef PathDataDecoder<ContainerType> PathDataDecoderType;
    typedef GlyphPathIterator<ContainerType> GlyphPathIteratorType;
private:
    CompactedFont(const CompactedFont<ContainerType> &);
public:
    CompactedFont(const ContainerType &data) : Decoder(data) { }
    unsigned AcquireFont(unsigned startPos) {
        if (Decoder.GetSize() < startPos + 15)
            return 0;

        unsigned length = 0;
        while (Decoder.ReadChar(startPos + length))
            ++length;
        ++length;
        Name.Resize(length);
        for (unsigned i = 0; i < Name.GetSize(); ++i)
            Name[i] = Decoder.ReadChar(startPos + i);

        unsigned pos = startPos + unsigned(Name.GetSize());
        Flags = Decoder.ReadUInt16fixlen(pos);
        pos += 2;
        NominalSize = Decoder.ReadUInt16fixlen(pos);
        pos += 2;
        Ascent = float(Decoder.ReadSInt16fixlen(pos));
        pos += 2;
        Descent = float(Decoder.ReadSInt16fixlen(pos));
        pos += 2;
        Leading = float(Decoder.ReadSInt16fixlen(pos));
        pos += 2;
        NumGlyphs = Decoder.ReadUInt32fixlen(pos);
        pos += 4;
        const unsigned tablePos = Decoder.ReadUInt32fixlen(pos);
        pos += 4;
        GlyphInfoTablePos = tablePos + pos;

        pos = GlyphInfoTablePos + NumGlyphs * 8;
        pos += Decoder.ReadUInt30(pos, &KerningTableSize);
        KerningTablePos = pos;
        return pos + KerningTableSize * 6 - startPos;
    }

    unsigned GetNumGlyphs() const { return NumGlyphs; }
    int GetGlyphIndex(unsigned short code) const {
        int end = int(NumGlyphs) - 1;
        int beg = 0;
        while (beg <= end) {
            const int mid = (beg + end) / 2;
            const unsigned glyphCode = GetGlyphCode(mid);
            if (glyphCode == code)
                return mid;
            if (code < glyphCode)
                end = mid - 1;
            else
                beg = mid + 1;
        }
        return -1;
    }
    unsigned GetGlyphCode(unsigned glyphIndex) const { return Decoder.ReadUInt16fixlen(GlyphInfoTablePos + glyphIndex * 8); }
    unsigned GetAdvanceInt(unsigned glyphIndex) const { return Decoder.ReadSInt16fixlen(GlyphInfoTablePos + glyphIndex * 8 + 2); }
    float GetAdvance(unsigned glyphIndex) const { return float(GetAdvanceInt(glyphIndex)); }
    float GetKerningAdjustment(unsigned char1, unsigned char2) const {
        int end = int(KerningTableSize) - 1;
        int beg = 0;
        while (beg <= end) {
            const int mid = (beg + end) / 2;
            const unsigned pos = KerningTablePos + mid * 6;
            const unsigned c1 = Decoder.ReadUInt16fixlen(pos);
            const unsigned c2 = Decoder.ReadUInt16fixlen(pos + 2);
            if (char1 == c1 && c2 == char2)
                return float(Decoder.ReadSInt16fixlen(pos + 4));
            const bool less = char1 == c1 ? char2 < c2 : char1 < c1;
            if (less)
                end = mid - 1;
            else
                beg = mid + 1;
        }
        return 0.0f;
    }
    float GetGlyphWidth(unsigned glyphIndex) const {
        GlyphPathIteratorType path(Decoder.GetData());
        const unsigned pos = GlyphInfoTablePos + glyphIndex * 8;
        path.ReadBounds(Decoder.ReadUInt32fixlen(pos + 4));
        if (!path.ValidBounds())
            path.SetSpaceBounds(Decoder.ReadSInt16fixlen(pos + 2));
        return float(path.GetWidth());
    }
    float GetGlyphHeight(unsigned glyphIndex) const {
        GlyphPathIteratorType path(Decoder.GetData());
        const unsigned pos = GlyphInfoTablePos + glyphIndex * 8;
        path.ReadBounds(Decoder.ReadUInt32fixlen(pos + 4));
        if (!path.ValidBounds())
            path.SetSpaceBounds(Decoder.ReadSInt16fixlen(pos + 2));
        return float(path.GetHeight());
    }
    Render::Rect<float> &GetGlyphBounds(unsigned glyphIndex, Render::Rect<float> *bounds) const {
        GlyphPathIteratorType path(Decoder.GetData());
        const unsigned pos = GlyphInfoTablePos + glyphIndex * 8;
        path.ReadBounds(Decoder.ReadUInt32fixlen(pos + 4));
        if (!path.ValidBounds())
            path.SetSpaceBounds(Decoder.ReadSInt16fixlen(pos + 2));
        return path.GetBounds(bounds);
    }
    void GetGlyphShape(unsigned glyphIndex, GlyphPathIterator<ContainerType> *path) const {
        path->StartGlyph(getGlyphPos(glyphIndex));
    }
    float GetAscent() const { return Ascent; }
    float GetDescent() const { return Descent; }
    float GetLeading() const { return Leading; }
    const char *GetName() const { return &Name[0]; }
    unsigned GetFontFlags() const { return Flags; }
    unsigned GetNominalSize() const { return NominalSize; }
    bool MatchFont(const char *, unsigned) const;
private:
    const CompactedFont<ContainerType> &operator=(const CompactedFont<ContainerType> &);
    unsigned getGlyphPos(unsigned glyphIndex) const { return Decoder.ReadUInt32fixlen(GlyphInfoTablePos + glyphIndex * 8 + 4); }
    const PathDataDecoder<ContainerType> Decoder;
    unsigned NumGlyphs;
    unsigned GlyphInfoTablePos;
    unsigned KerningTableSize;
    unsigned KerningTablePos;
    ArrayUnsafePOD<char, 2> Name;
    unsigned Flags;
    unsigned NominalSize;
    float Ascent;
    float Descent;
    float Leading;
};

class FontCompactor : public RefCountBaseNTS<FontCompactor, 261> {
public:
    struct VertexType {
        short x;
        short y;
    };
    struct ContourType {
        unsigned DataStart;
        unsigned DataSize;
    };
    struct GlyphInfoType {
        unsigned short GlyphCode;
        short AdvanceX;
        unsigned GlobalOffset;
    };
    struct ContourKeyType {
        const FontCompactor *pCoord;
        unsigned long HashValue;
        unsigned DataStart;

        ContourKeyType() : pCoord(0), HashValue(0), DataStart(0) { }
        ContourKeyType(const FontCompactor *font, unsigned long hash, unsigned start) : pCoord(font), HashValue(hash), DataStart(start) { }

        UPInt operator()(const ContourKeyType &key) const { return key.HashValue; }
        bool operator==(const ContourKeyType &key) const { return pCoord->PathsEqual(DataStart, *key.pCoord, key.DataStart); }
    };
    struct GlyphKeyType {
        const FontCompactor *pFont;
        unsigned long HashValue;
        unsigned DataStart;

        GlyphKeyType() : pFont(0), HashValue(0), DataStart(0) { }
        GlyphKeyType(const FontCompactor *font, unsigned long hash, unsigned start) : pFont(font), HashValue(hash), DataStart(start) { }

        UPInt operator()(const GlyphKeyType &key) const { return key.HashValue; }
        bool operator==(const GlyphKeyType &key) const { return pFont->GlyphsEqual(DataStart, *key.pFont, key.DataStart); }
    };
    struct KerningPairType {
        unsigned short Char1;
        unsigned short Char2;
        int Adjustment;
    };
    typedef ArrayPagedLH_POD<unsigned char, 12, 256, 261> ContainerType;
    typedef PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > PathDataEncoderType;
    typedef PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > PathDataDecoderType;
    typedef GlyphPathIterator<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > GlyphPathIteratorType;
    typedef CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > CompactedFontType;
    typedef AllocatorGH<FontCompactor::ContourKeyType, 261> ContainerGlobalAllocator;
    typedef HashSet<FontCompactor::ContourKeyType, FontCompactor::ContourKeyType, FontCompactor::ContourKeyType, AllocatorGH<FontCompactor::ContourKeyType, 261>, HashsetCachedEntry<FontCompactor::ContourKeyType, FontCompactor::ContourKeyType> > ContourHashType;
    typedef HashSet<FontCompactor::GlyphKeyType, FontCompactor::GlyphKeyType, FontCompactor::GlyphKeyType, AllocatorGH<FontCompactor::ContourKeyType, 261>, HashsetCachedEntry<FontCompactor::GlyphKeyType, FontCompactor::GlyphKeyType> > GlyphHashType;
    friend struct ContourKeyType;
    friend struct GlyphKeyType;

private:
    FontCompactor(const FontCompactor &);
public:
    FontCompactor(ArrayPagedLH_POD<unsigned char, 12, 256, 261> &);
    virtual ~FontCompactor();
    void Clear();
    void StartFont(const char *, unsigned, unsigned, int, int, int);
    void StartGlyph();
    void MoveTo(short, short);
    void LineTo(short, short);
    void QuadTo(short, short, short, short);
    void EndGlyph(unsigned, int, bool);
    void EndGlyph(bool);
    void AssignGlyphInfo(unsigned, unsigned, int);
    void AssignGlyphCode(unsigned, unsigned);
    void AssignGlyphAdvance(unsigned, int);
    void AddKerningPair(unsigned, unsigned, int);
    void UpdateFlags(unsigned);
    void UpdateMetrics(int, int, int);
    void EndFont();
    UPInt GetDataSize() const;
    void Serialize(void *, unsigned, unsigned) const;
    unsigned long ComputePathHash(unsigned) const;
    bool PathsEqual(unsigned, const FontCompactor &, unsigned) const;
    unsigned long ComputeGlyphHash(unsigned) const;
    bool GlyphsEqual(unsigned, const FontCompactor &, unsigned) const;
private:
    const FontCompactor &operator=(FontCompactor &);
    static bool cmpGlyphCodes(const FontCompactor::GlyphInfoType &, const FontCompactor::GlyphInfoType &);
    static bool cmpKerningPairs(const FontCompactor::KerningPairType & a, const FontCompactor::KerningPairType & b) {
        if (a.Char1 != b.Char1)
            return a.Char1 < b.Char1;
        return a.Char2 < b.Char2;
    }

    void normalizeLastContour();
    static void extendBounds(int *, int *, int *, int *, int, int);
    void computeBounds(int *, int *, int *, int *) const;
    unsigned navigateToEndGlyph(unsigned) const;
    PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Encoder;
    PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Decoder;
    HashSet<FontCompactor::ContourKeyType, FontCompactor::ContourKeyType, FontCompactor::ContourKeyType, AllocatorGH<FontCompactor::ContourKeyType, 261>, HashsetCachedEntry<FontCompactor::ContourKeyType, FontCompactor::ContourKeyType> > ContourHash;
    HashSet<FontCompactor::GlyphKeyType, FontCompactor::GlyphKeyType, FontCompactor::GlyphKeyType, AllocatorGH<FontCompactor::ContourKeyType, 261>, HashsetCachedEntry<FontCompactor::GlyphKeyType, FontCompactor::GlyphKeyType> > GlyphHash;
    ArrayPagedPOD<FontCompactor::VertexType, 6, 64, 261> TmpVertices;
    ArrayPagedPOD<FontCompactor::ContourType, 6, 64, 261> TmpContours;
    ArrayPagedPOD<FontCompactor::VertexType, 6, 64, 261> TmpContour;
    HashSet<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>, AllocatorGH<unsigned short, 2>, HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > > GlyphCodes;
    ArrayPagedPOD<FontCompactor::GlyphInfoType, 6, 64, 261> GlyphInfoTable;
    ArrayPagedPOD<FontCompactor::KerningPairType, 6, 64, 261> KerningTable;
    unsigned FontMetricsPos;
    unsigned FontNumGlyphs;
    unsigned FontTotalGlyphBytes;
    unsigned FontStartGlyphs;
};

}  // namespace GFx

}  // namespace Scaleform
