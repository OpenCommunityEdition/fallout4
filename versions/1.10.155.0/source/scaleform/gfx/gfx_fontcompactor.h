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

template <class T>
class GlyphPathIterator {
public:
    typedef Scaleform::GFx::PathDataDecoder<T> PathDataDecoderType;
    GlyphPathIterator(const T &);
    void ReadBounds(unsigned int);
    bool ValidBounds() const;
    void SetSpaceBounds(unsigned int);
    void StartGlyph(unsigned int);
    Scaleform::Render::Rect<float> & GetBounds(Scaleform::Render::Rect<float> *) const;
    int GetWidth() const;
    int GetHeight() const;
    bool IsFinished() const;
    void AdvancePath();
    int GetMoveX() const;
    int GetMoveY() const;
    bool IsPathFinished() const;
    void ReadEdge(int *);
private:
    void readPathHeader();
    Scaleform::GFx::PathDataDecoder<T> Data;
    unsigned int Pos;
    short XMin;
    short YMin;
    short XMax;
    short YMax;
    int MoveX;
    int MoveY;
    unsigned int NumContours;
    unsigned int NumEdges;
    unsigned int EdgePos;
    bool JumpToPos;
};

template <class T>
class CompactedFont : public Scaleform::RefCountBaseNTS<Scaleform::GFx::CompactedFont<T>, 261> {
public:
    typedef Scaleform::GFx::PathDataDecoder<T> PathDataDecoderType;
    typedef Scaleform::GFx::GlyphPathIterator<T> GlyphPathIteratorType;
private:
    CompactedFont(const Scaleform::GFx::CompactedFont<T> &);
public:
    CompactedFont(const T &);
    unsigned int AcquireFont(unsigned int);
    unsigned int GetNumGlyphs() const;
    int GetGlyphIndex(unsigned short) const;
    unsigned int GetGlyphCode(unsigned int) const;
    unsigned int GetAdvanceInt(unsigned int) const;
    float GetAdvance(unsigned int) const;
    float GetKerningAdjustment(unsigned int, unsigned int) const;
    float GetGlyphWidth(unsigned int) const;
    float GetGlyphHeight(unsigned int) const;
    Scaleform::Render::Rect<float> & GetGlyphBounds(unsigned int, Scaleform::Render::Rect<float> *) const;
    void GetGlyphShape(unsigned int, Scaleform::GFx::GlyphPathIterator<T> *) const;
    float GetAscent() const;
    float GetDescent() const;
    float GetLeading() const;
    const char * GetName() const;
    unsigned int GetFontFlags() const;
    unsigned int GetNominalSize() const;
    bool MatchFont(const char *, unsigned int) const;
private:
    const Scaleform::GFx::CompactedFont<T> & operator=(const Scaleform::GFx::CompactedFont<T> &);
    unsigned int getGlyphPos(unsigned int) const;
    const Scaleform::GFx::PathDataDecoder<T> Decoder;
    unsigned int NumGlyphs;
    unsigned int GlyphInfoTablePos;
    unsigned int KerningTableSize;
    unsigned int KerningTablePos;
    Scaleform::ArrayUnsafePOD<char, 2> Name;
    unsigned int Flags;
    unsigned int NominalSize;
    float Ascent;
    float Descent;
    float Leading;
};

class FontCompactor : public Scaleform::RefCountBaseNTS<Scaleform::GFx::FontCompactor, 261> {
public:
    struct VertexType {
        short x;  // 0x0
        short y;  // 0x2
    };
    struct ContourType {
        unsigned int DataStart;  // 0x0
        unsigned int DataSize;  // 0x4
    };
    struct GlyphInfoType {
        unsigned short GlyphCode;  // 0x0
        short AdvanceX;  // 0x2
        unsigned int GlobalOffset;  // 0x4
    };
    struct ContourKeyType {
        ContourKeyType(const Scaleform::GFx::FontCompactor *, unsigned long, unsigned int);
        ContourKeyType();
        unsigned __int64 operator()(const Scaleform::GFx::FontCompactor::ContourKeyType &) const;
        bool operator==(const Scaleform::GFx::FontCompactor::ContourKeyType &) const;
        const Scaleform::GFx::FontCompactor * pCoord;  // 0x0
        unsigned long HashValue;  // 0x8
        unsigned int DataStart;  // 0xc
    };
    struct GlyphKeyType {
        GlyphKeyType(const Scaleform::GFx::FontCompactor *, unsigned long, unsigned int);
        GlyphKeyType();
        unsigned __int64 operator()(const Scaleform::GFx::FontCompactor::GlyphKeyType &) const;
        bool operator==(const Scaleform::GFx::FontCompactor::GlyphKeyType &) const;
        const Scaleform::GFx::FontCompactor * pFont;  // 0x0
        unsigned long HashValue;  // 0x8
        unsigned int DataStart;  // 0xc
    };
    struct KerningPairType {
        unsigned short Char1;  // 0x0
        unsigned short Char2;  // 0x2
        int Adjustment;  // 0x4
    };
    typedef Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> ContainerType;
    typedef Scaleform::GFx::PathDataEncoder<Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> > PathDataEncoderType;
    typedef Scaleform::GFx::PathDataDecoder<Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> > PathDataDecoderType;
    typedef Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> > GlyphPathIteratorType;
    typedef Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> > CompactedFontType;
    typedef Scaleform::AllocatorGH<Scaleform::GFx::FontCompactor::ContourKeyType, 261> ContainerGlobalAllocator;
    typedef Scaleform::HashSet<Scaleform::GFx::FontCompactor::ContourKeyType, Scaleform::GFx::FontCompactor::ContourKeyType, Scaleform::GFx::FontCompactor::ContourKeyType, Scaleform::AllocatorGH<Scaleform::GFx::FontCompactor::ContourKeyType, 261>, Scaleform::HashsetCachedEntry<Scaleform::GFx::FontCompactor::ContourKeyType, Scaleform::GFx::FontCompactor::ContourKeyType> > ContourHashType;
    typedef Scaleform::HashSet<Scaleform::GFx::FontCompactor::GlyphKeyType, Scaleform::GFx::FontCompactor::GlyphKeyType, Scaleform::GFx::FontCompactor::GlyphKeyType, Scaleform::AllocatorGH<Scaleform::GFx::FontCompactor::ContourKeyType, 261>, Scaleform::HashsetCachedEntry<Scaleform::GFx::FontCompactor::GlyphKeyType, Scaleform::GFx::FontCompactor::GlyphKeyType> > GlyphHashType;
private:
    FontCompactor(const Scaleform::GFx::FontCompactor &);
public:
    FontCompactor(Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> &);
    virtual ~FontCompactor();
    void Clear();
    void StartFont(const char *, unsigned int, unsigned int, int, int, int);
    void StartGlyph();
    void MoveTo(short, short);
    void LineTo(short, short);
    void QuadTo(short, short, short, short);
    void EndGlyph(unsigned int, int, bool);
    void EndGlyph(bool);
    void AssignGlyphInfo(unsigned int, unsigned int, int);
    void AssignGlyphCode(unsigned int, unsigned int);
    void AssignGlyphAdvance(unsigned int, int);
    void AddKerningPair(unsigned int, unsigned int, int);
    void UpdateFlags(unsigned int);
    void UpdateMetrics(int, int, int);
    void EndFont();
    unsigned __int64 GetDataSize() const;
    void Serialize(void *, unsigned int, unsigned int) const;
    unsigned long ComputePathHash(unsigned int) const;
    bool PathsEqual(unsigned int, const Scaleform::GFx::FontCompactor &, unsigned int) const;
    unsigned long ComputeGlyphHash(unsigned int) const;
    bool GlyphsEqual(unsigned int, const Scaleform::GFx::FontCompactor &, unsigned int) const;
private:
    const Scaleform::GFx::FontCompactor & operator=(Scaleform::GFx::FontCompactor &);
    static bool cmpGlyphCodes(const Scaleform::GFx::FontCompactor::GlyphInfoType &, const Scaleform::GFx::FontCompactor::GlyphInfoType &);
    static bool cmpKerningPairs(const Scaleform::GFx::FontCompactor::KerningPairType &, const Scaleform::GFx::FontCompactor::KerningPairType &);
    void normalizeLastContour();
    static void extendBounds(int *, int *, int *, int *, int, int);
    void computeBounds(int *, int *, int *, int *) const;
    unsigned int navigateToEndGlyph(unsigned int) const;
    Scaleform::GFx::PathDataEncoder<Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Encoder;  // 0x10
    Scaleform::GFx::PathDataDecoder<Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Decoder;  // 0x18
    Scaleform::HashSet<Scaleform::GFx::FontCompactor::ContourKeyType, Scaleform::GFx::FontCompactor::ContourKeyType, Scaleform::GFx::FontCompactor::ContourKeyType, Scaleform::AllocatorGH<Scaleform::GFx::FontCompactor::ContourKeyType, 261>, Scaleform::HashsetCachedEntry<Scaleform::GFx::FontCompactor::ContourKeyType, Scaleform::GFx::FontCompactor::ContourKeyType> > ContourHash;  // 0x20
    Scaleform::HashSet<Scaleform::GFx::FontCompactor::GlyphKeyType, Scaleform::GFx::FontCompactor::GlyphKeyType, Scaleform::GFx::FontCompactor::GlyphKeyType, Scaleform::AllocatorGH<Scaleform::GFx::FontCompactor::ContourKeyType, 261>, Scaleform::HashsetCachedEntry<Scaleform::GFx::FontCompactor::GlyphKeyType, Scaleform::GFx::FontCompactor::GlyphKeyType> > GlyphHash;  // 0x28
    Scaleform::ArrayPagedPOD<Scaleform::GFx::FontCompactor::VertexType, 6, 64, 261> TmpVertices;  // 0x30
    Scaleform::ArrayPagedPOD<Scaleform::GFx::FontCompactor::ContourType, 6, 64, 261> TmpContours;  // 0x58
    Scaleform::ArrayPagedPOD<Scaleform::GFx::FontCompactor::VertexType, 6, 64, 261> TmpContour;  // 0x80
    Scaleform::HashSet<unsigned short, Scaleform::FixedSizeHash<unsigned short>, Scaleform::FixedSizeHash<unsigned short>, Scaleform::AllocatorGH<unsigned short, 2>, Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short> > > GlyphCodes;  // 0xa8
    Scaleform::ArrayPagedPOD<Scaleform::GFx::FontCompactor::GlyphInfoType, 6, 64, 261> GlyphInfoTable;  // 0xb0
    Scaleform::ArrayPagedPOD<Scaleform::GFx::FontCompactor::KerningPairType, 6, 64, 261> KerningTable;  // 0xd8
    unsigned int FontMetricsPos;  // 0x100
    unsigned int FontNumGlyphs;  // 0x104
    unsigned int FontTotalGlyphBytes;  // 0x108
    unsigned int FontStartGlyphs;  // 0x10c
};

}  // namespace GFx

}  // namespace Scaleform
