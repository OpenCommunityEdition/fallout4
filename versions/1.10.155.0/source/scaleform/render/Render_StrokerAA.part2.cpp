#include "f4_common.h"
#include <math.h>
#include <cstddef>
#include <cstdint>
#include <string.h>

// @f4 0x142389890
// Scaleform::Render::StrokerAA::StrokerAA   render_strokeraa.cpp:50
namespace f4m_1423898a0 {
extern char DAT_142f00680[];
namespace Scaleform { namespace Render {
class LinearHeap;
class TessBase { public: void* pVTable; };
struct HeapArray
{
    LinearHeap* pHeap;
    unsigned long long a, b, c, d;
    void Init(LinearHeap* h) { a = 0; b = 0; c = 0; d = 0; pHeap = h; }
};
class StrokerAA : public TessBase
{
public:
    StrokerAA(LinearHeap* heap);
    int LineJoin;
    int StartLineCap;
    int EndLineCap;
    float MiterLimit;
    unsigned StyleLeft;
    unsigned StyleRight;
    unsigned unk20;
    unsigned unk24;
    float WidthLeft;
    float WidthRight;
    float AaWidth;
    float Epsilon;
    bool bClosed;
    HeapArray Path;
    HeapArray Vertices;
    HeapArray Triangles;
    unsigned long long unkb8;
    unsigned long long unkc0;
    unsigned SolidL;
    unsigned SolidR;
    unsigned TotalL;
    unsigned TotalR;
};
// src: PC_PDB_2019 0x1423898a0
StrokerAA::StrokerAA(LinearHeap* heap)
{
    pVTable = DAT_142f00680;
    LineJoin = 2;
    StartLineCap = 2;
    EndLineCap = 2;
    MiterLimit = 3.0f;
    StyleLeft = 1;
    StyleRight = 1;
    unk20 = 0;
    unk24 = 0;
    WidthLeft = 0.5f;
    WidthRight = 0.5f;
    AaWidth = 1.0f;
    Epsilon = 0.01f;
    bClosed = false;
    Path.Init(heap);
    Vertices.Init(heap);
    Triangles.Init(heap);
    SolidL = 0x7149f2ca;
    SolidR = 0x7149f2ca;
    TotalL = 0xf149f2ca;
    TotalR = 0xf149f2ca;
}
}}
}   // namespace f4m_1423898a0

// @f4 0x142389a40
// Scaleform::Render::StrokerAA::`scalar deleting destructor'
namespace f4m_142389a50 {
extern void* DAT_142eeade0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Render_StrokerAA_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeade0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142389a50

// @f4 0x142389aa0
// Scaleform::Render::StrokerAA::Clear   render_strokeraa.cpp:54
namespace f4m_142389ab0 {
struct Member40
{
	char data[0x30];
};

struct Object
{
	char pad00[0x38];
	volatile unsigned char u38;
	char pad39[0x7];
	Member40 k40;
	volatile unsigned __int64 u70;
	volatile unsigned __int64 u78;
	volatile unsigned __int64 u80;
	volatile unsigned __int64 u88;
	char pad90[0x8];
	volatile unsigned __int64 u98;
	volatile unsigned __int64 ua0;
	volatile unsigned __int64 ua8;
	volatile unsigned __int64 ub0;
	char padb8[0x10];
	volatile unsigned int uc8;
	volatile unsigned int ucc;
	volatile unsigned int ud0;
	volatile unsigned int ud4;
};
void Render_StrokePath_ClearAndRelease(void* apThis);

void Render_StrokerAA_Clear(Object* apThis)
{
	Render_StrokePath_ClearAndRelease(&apThis->k40);
	apThis->u80 = 0;
	apThis->u78 = 0;
	apThis->u70 = 0;
	apThis->u88 = 0;
	apThis->ua8 = 0;
	apThis->ua0 = 0;
	apThis->u98 = 0;
	apThis->ub0 = 0;
	apThis->u38 = 0;
	apThis->uc8 = 0x7149f2ca;
	apThis->ucc = 0x7149f2ca;
	apThis->ud0 = 0xf149f2ca;
	apThis->ud4 = 0xf149f2ca;
}
}   // namespace f4m_142389ab0

// @f4 0x14238a570
// Scaleform::Render::StrokerAA::GetLastX   render_strokeraa.h:94
namespace f4m_14238a580 {
struct FUN_14238a580_Entry
{
    float    value;
    uint32_t unk04[2];
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct FUN_14238a580_Deque
{
    float Render_StrokerAA_GetLastX() const;

    uint8_t          unk00[0x48];
    uint64_t         count; // 0x48
    uint8_t          unkPad[0x10];
    FUN_14238a580_Entry**   map;   // 0x60
};

float FUN_14238a580_Deque::Render_StrokerAA_GetLastX() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_14238a580

// @f4 0x14238a5a0
// Scaleform::Render::StrokerAA::GetLastY   render_strokeraa.h:95
namespace f4m_14238a5b0 {
struct FUN_14238a5b0_Entry
{
    float    first;
    float    value; // 0x04
    uint32_t unk08[1];
};

// Reasoned: a deque of 16-entry blocks; the value (+4) of the last entry.
struct FUN_14238a5b0_Deque
{
    float Render_StrokerAA_GetLastY() const;

    uint8_t          unk00[0x48];
    uint64_t         count; // 0x48
    uint8_t          unkPad[0x10];
    FUN_14238a5b0_Entry**  map;   // 0x60
};

float FUN_14238a5b0_Deque::Render_StrokerAA_GetLastY() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_14238a5b0

// @f4 0x14238a5d0
// Scaleform::Render::StrokerAA::GetMesh   render_strokeraa.cpp:1479
namespace f4m_14238a5e0 {
struct Arg2;
struct Object;

#pragma pack(push, 1)
struct Arg2
{
	unsigned int u0;
	unsigned __int64 u4;
	unsigned __int64 uc;
	unsigned int u14;
	unsigned int u18;
};
#pragma pack(pop)

struct Object
{
	char pad00[0x70];
	unsigned int u70;
};



void Render_StrokerAA_GetMesh(Object* apThis, void*, Arg2* apArg2)
{
	apArg2->u4 = 1;
	apArg2->u0 = 0;
	apArg2->uc = 0;
	apArg2->u14 = 0;
	unsigned int v0 = apThis->u70;
	apArg2->u18 = v0;
}
}   // namespace f4m_14238a5e0

// @f4 0x14238a600
// Scaleform::Render::StrokerAA::GetMeshTriangleCount   render_strokeraa.h:108
namespace f4m_14238a610 {
struct Obj {
    char m_pad[0x98];
    int m_value;
};

int Render_StrokerAA_GetMeshTriangleCount(Obj* self) { return self->m_value; }
}   // namespace f4m_14238a610

// @f4 0x14238a610
// Scaleform::Render::StrokerAA::GetMeshVertexCount   render_strokeraa.h:107
namespace f4m_14238a620 {
struct Record_14238a620
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
};
int Render_StrokerAA_GetMeshVertexCount(const Record_14238a620* record)
{
    return record->unk70;
}
}   // namespace f4m_14238a620

// @f4 0x14238a6c0
// Scaleform::Render::StrokerAA::GetVertexCount   render_strokeraa.h:105
namespace f4m_14238a6d0 {
struct Record_14238a6d0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
};
int Render_StrokerAA_GetVertexCount(const Record_14238a6d0* record)
{
    return record->unk70;
}
}   // namespace f4m_14238a6d0

// @f4 0x14238a700
// Scaleform::Render::StrokerAA::GetVertices   render_strokeraa.cpp:1491
namespace f4m_14238a710 {
namespace Scaleform {

typedef size_t UPInt;

namespace Render {

class LinearHeap;

struct TessMesh {
    uint32_t MeshIdx;
    uint32_t Style1;
    uint32_t Style2;
    uint32_t Flags1;
    uint32_t Flags2;
    uint32_t StartVertex;
    uint32_t VertexCount;
};

struct TessVertex {
    float x;
    float y;
    uint32_t Idx;
    uint16_t Styles[2];
    uint16_t Flags;
    uint16_t Mesh;
};

class TessBase {
public:
    virtual ~TessBase();
    virtual uint32_t GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const;
};

template <typename T, int PageSh, int PtrPoolInc>
class ArrayPaged {
public:
    enum {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    LinearHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;

    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
};

class StrokerAA : public TessBase {
public:
    struct VertexType {
        float x;
        float y;
        uint16_t style;
        uint16_t alpha;
    };

    uint8_t unk08[0x60];
    ArrayPaged<VertexType, 4, 16> Vertices;

    virtual uint32_t GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const;
};

// src: PC_PDB_2019 0x14238a710
uint32_t StrokerAA::GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const {
    uint32_t n = 0;
    for (; n < num; ++n) {
        if (mesh->StartVertex >= Vertices.GetSize()) {
            break;
        }
        const VertexType& v = Vertices[mesh->StartVertex];
        vertices->x = v.x;
        vertices->y = v.y;
        vertices->Idx = 0;
        vertices->Styles[0] = v.style;
        vertices->Styles[1] = 0;
        vertices->Flags = v.alpha ? 2 : 0;
        ++vertices;
        ++mesh->StartVertex;
    }
    return n;
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_14238a710

// @f4 0x14238a990
// Scaleform::Render::StrokerAA::MitersIntersect   render_strokeraa.cpp:986
namespace f4m_14238a9a0 {
// src: PC_PDB_2019 0x14238a9a0

namespace Scaleform {
namespace Render {

class StrokerAA {
public:
    static bool MitersIntersect(float ax, float ay, float bx, float by,
                                float cx, float cy, float dx, float dy, float epsilon);
};

bool StrokerAA::MitersIntersect(float ax, float ay, float bx, float by,
                                float cx, float cy, float dx, float dy, float epsilon)
{
    float vx = bx - ax;
    float vy = by - ay;
    float wy = dy - cy;
    float wx = dx - cx;

    float denom = wy * vx - wx * vy;
    if (epsilon > fabsf(denom))
        return true;

    float px = ax - cx;
    float py = ay - cy;

    float t = (py * wx - px * wy) / denom;
    float s = (py * vx - px * vy) / denom;

    return t >= 0.0f && t <= 1.0f && s >= 0.0f && s <= 1.0f;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14238a9a0

// @f4 0x14238ae60
// Scaleform::Render::StrokerAA::Transform   render_strokeraa.cpp:1424
namespace f4m_14238ae70 {
namespace Scaleform
{
namespace Render
{

// src: PDB 1.10.155
template <class T, int S, int N>
class ArrayPaged
{
public:
    enum
    {
        PageShift = S,
        PageSize = 1 << S,
        PageMask = PageSize - 1
    };

    unsigned __int64 GetSize() const { return Size; }

    T& operator[](unsigned __int64 i) { return Pages[i >> PageShift][i & PageMask]; }

    void* pHeap;
    unsigned __int64 Size;
    unsigned __int64 NumPages;
    unsigned __int64 MaxPages;
    T** Pages;
};

// src: PDB 1.10.155
template <class T>
class Matrix2x4
{
public:
    void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }

    T M[2][4];
};

typedef Matrix2x4<float> Matrix2F;

const float MaxCoord = 1.0e30f;     // src: PDB 1.10.155
const float MinCoord = -1.0e30f;    // src: PDB 1.10.155

// src: PDB 1.10.155
class StrokerAA
{
public:
    struct VertexType
    {
        float x;
        float y;
        unsigned __int16 style;
        unsigned __int16 alpha;
    };

    struct TriangleType
    {
        unsigned int v1;
        unsigned int v2;
        unsigned int v3;
    };

    char Unknown_00[0x68];              // TessBase, StrokerTypes and the stroke settings
    ArrayPaged<VertexType, 4, 16> Vertices;
    ArrayPaged<TriangleType, 4, 16> Triangles;
    unsigned int SolidL;
    unsigned int SolidR;
    unsigned int TotalL;
    unsigned int TotalR;
    float MinX;
    float MinY;
    float MaxX;
    float MaxY;
};

} // namespace Render
} // namespace Scaleform

// Scaleform::Render::StrokerAA::Transform  // src: PDB 1.10.155
void Render_StrokerAA_Transform(Scaleform::Render::StrokerAA* stroker,
                   const Scaleform::Render::Matrix2F& m)
{
    unsigned __int64 i;
    stroker->MinX = Scaleform::Render::MaxCoord;
    stroker->MinY = Scaleform::Render::MaxCoord;
    stroker->MaxX = Scaleform::Render::MinCoord;
    stroker->MaxY = Scaleform::Render::MinCoord;
    for (i = 0; i < stroker->Vertices.GetSize(); ++i)
    {
        Scaleform::Render::StrokerAA::VertexType& v = stroker->Vertices[i];
        m.Transform(&v.x, &v.y);
        if (v.x < stroker->MinX)
            stroker->MinX = v.x;
        if (v.y < stroker->MinY)
            stroker->MinY = v.y;
        if (v.x > stroker->MaxX)
            stroker->MaxX = v.x;
        if (v.y > stroker->MaxY)
            stroker->MaxY = v.y;
    }
}
}   // namespace f4m_14238ae70

// @f4 0x14238af90
// Scaleform::Render::StrokerAA::addTriangle   render_strokeraa.h:224
namespace f4m_14238afa0 {
// One 12-byte record stored in the chunked table.  src: reasoned name
struct Entry
{
    uint32_t field0;   // +0x00
    uint32_t field4;   // +0x04
    uint32_t field8;   // +0x08

    Entry(uint32_t a, uint32_t b, uint32_t c) : field0(a), field4(b), field8(c) {}
};

// The chunked store: a 64-bit count at +8, capacity at +0x10 and the chunk
// pointer array at +0x20.  src: reasoned name
struct Table
{
    uint8_t  pad000[8];
    uint64_t count;      // +0x08
    uint64_t capacity;   // +0x10
    uint8_t  pad018[8];
    Entry**  chunks;     // +0x20
};

// The object owning the table at +0x90.  src: reasoned name
struct Object
{
    uint8_t pad000[0x90];
    Table   table;   // +0x90
};

extern "C" void Render_ArrayPaged_allocPage(Table* table, uint64_t index);

// Appends one 12-byte record to the chunked store.  src: reasoned name
void Render_StrokerAA_addTriangle(Object* self, uint32_t a2, uint32_t a3, uint32_t a4)
{
    Table* table = &self->table;

    uint64_t index = table->count >> 4;
    if (index >= table->capacity)
        Render_ArrayPaged_allocPage(table, index);

    Entry* entry = &table->chunks[index][table->count & 0xf];
    *entry = Entry(a2, a3, a4);
    ++table->count;
}
}   // namespace f4m_14238afa0

// @f4 0x14238b010
// Scaleform::Render::StrokerAA::addVertex   render_strokeraa.h:218
namespace f4m_14238b020 {
namespace Scaleform { namespace Render {

struct TessBase { char pad00[8]; };
struct StrokerTypes {};

template <class T, unsigned S, unsigned PageSize>
class ArrayPaged
{
public:
    void PushBack(const T& val)
    {
        size_t pageIdx = Size >> 4;
        if (pageIdx >= NumPages)
            allocPage(pageIdx);
        Pages[pageIdx][Size & 15] = val;
        ++Size;
    }
    size_t GetSize() const { return Size; }

private:
    void allocPage(size_t pageIdx);

    size_t MaxPages;        // 0x00
    size_t Size;            // 0x08
    size_t NumPages;        // 0x10
    size_t Reserved;        // 0x18
    T** Pages;              // 0x20
};

class StrokerAA : public TessBase
{
public:
    struct VertexType
    {
        float x, y;
        unsigned short style, alpha;
    };

    unsigned int addVertex(float x, float y, unsigned int style, unsigned int alpha);

    char pad08[0x68 - 8 - 0x8 + 0x8];
    ArrayPaged<VertexType, 4, 16> Vertices;     // 0x68
    char pad90[216 - 0x68 - 40];
};

// src: PC_PDB_2019 0x14238b020
unsigned int StrokerAA::addVertex(float x, float y, unsigned int style, unsigned int alpha)
{
    VertexType v;
    v.x = x;
    v.y = y;
    v.style = (unsigned short)style;
    v.alpha = (unsigned short)alpha;
    Vertices.PushBack(v);
    return (unsigned int)Vertices.GetSize() - 1;
}


}}
}   // namespace f4m_14238b020

// @f4 0x14238b1f0
// Scaleform::Render::StrokerAA::calcBevelJoin   render_strokeraa.cpp:501
namespace f4m_14238b200 {
struct Point { float x, y; };
struct StrokeWidths {
    float solidWidth[2], totalWidth;
    float aaWidth[2], totalAA, halfWidth;
    float ratio[2], solidLimit[2], aaLimit[2];
    bool solid[2], fringe[2], separateStyles;
};
struct EdgeOffsets { Point solid, fringe, nextSolid, nextFringe; Point edge; Point normal; };
struct Join {
    EdgeOffsets side[2];
    float solidDistance[4], cornerState[6];
    Point fringePoint[2]; float fringeLength[2]; Point construction[3];
    Point solidPoint[2]; float solidLength[2]; unsigned short joinState;
    bool cornerFlags[5], leftTurn, transition, splitStart, splitEnd;
};
struct Stroker {
    void* pathState[3]; unsigned style[2]; float strokeState[4]; float tolerance;
    unsigned char tessellationState[0x84]; unsigned solidVertex[2], fringeVertex[2];
};
unsigned Render_StrokerAA_addVertex(Stroker*, float, float, unsigned, unsigned);
void Render_StrokerAA_addTriangle(Stroker*, unsigned, unsigned, unsigned);
static inline float Interpolate(float start, float end, float factor) {
    return (end - start) * factor + start;
}
static inline float Span(float end, float start) {
    float delta = end - start;
    return delta == 0.0f ? 1.0f : delta;
}
// Builds the solid and antialiased triangles of a stroke join.
// src: reasoned from mirrored edge offsets and triangle winding
void Render_StrokerAA_calcBevelJoin(Stroker* stroker, const Point* vertex, const StrokeWidths* widths, const Join* join, int mode) {
    float coreFactor = 0.0f, fringeFactor = 0.0f;
    bool split = join->splitStart | join->splitEnd;
    if (join->leftTurn) {
        float edgeX, edgeY;
        if (split) {
            edgeX = (join->side[1].fringe.x + vertex->x);
            edgeY = (join->side[1].fringe.y + vertex->y);
        } else {
            edgeX = join->fringePoint[1].x;
            edgeY = join->fringePoint[1].y;
        }
        float solidX = Interpolate(vertex->x, edgeX, widths->ratio[1]);
        float solidY = Interpolate(vertex->y, edgeY, widths->ratio[1]);
        unsigned core;
        if (mode == 0) {
            float inner = join->solidDistance[0];
            float span = Span(join->solidLength[0], inner);
            float excess = widths->aaLimit[0] - inner - widths->aaWidth[0] + widths->solidWidth[0];
            if (excess > span) excess = span;
            coreFactor = (widths->solidLimit[0] - inner + excess) / (2 * span);
            float fringe = join->solidDistance[1];
            float fringeSpan = join->fringeLength[0] - fringe;
            if (fringeSpan == 0.0f) fringeSpan = 1.0f;
            fringeFactor = (widths->solidLimit[0] - fringe + widths->aaWidth[0] - widths->solidWidth[0] +
                (widths->aaLimit[0] - fringe)) / (2 * fringeSpan);
            float startX = (vertex->x - join->side[0].solid.x);
            float startY = (vertex->y - join->side[0].solid.y);
            core = Render_StrokerAA_addVertex(stroker,
                Interpolate(startX, join->solidPoint[0].x, coreFactor),
                Interpolate(startY, join->solidPoint[0].y, coreFactor), stroker->style[0], 1);
        } else {
            core = Render_StrokerAA_addVertex(stroker,
                (vertex->x - join->side[0].solid.x),
                (vertex->y - join->side[0].solid.y), stroker->style[0], 1);
            float fringe = join->solidDistance[1];
            float fringeSpan = join->fringeLength[0] - fringe;
            if (fringeSpan == 0.0f) fringeSpan = 1.0f;
            fringeFactor = (join->solidDistance[0] + widths->aaWidth[0] - widths->solidWidth[0] - fringe) /
                fringeSpan;
        }
        unsigned fringe;
        if (widths->fringe[0]) {
            float startX = (vertex->x - join->side[0].fringe.x);
            float startY = (vertex->y - join->side[0].fringe.y);
            fringe = Render_StrokerAA_addVertex(stroker,
                Interpolate(startX, join->fringePoint[0].x, fringeFactor),
                Interpolate(startY, join->fringePoint[0].y, fringeFactor), stroker->style[0], 0);
        } else {
            fringe = core;
        }
        unsigned opposite = widths->separateStyles ? Render_StrokerAA_addVertex(stroker, solidX, solidY, stroker->style[1], 1) : core;
        unsigned oppositeFringe = widths->fringe[1] ? Render_StrokerAA_addVertex(stroker,
            edgeX, edgeY, stroker->style[1], 0) : opposite;
        if (widths->solid[0] || widths->solid[1]) {
            Render_StrokerAA_addTriangle(stroker, stroker->solidVertex[0], opposite, core);
            Render_StrokerAA_addTriangle(stroker, stroker->solidVertex[0], stroker->solidVertex[1], opposite);
        }
        if (widths->fringe[0]) {
            Render_StrokerAA_addTriangle(stroker, stroker->fringeVertex[0], stroker->solidVertex[0], core);
            Render_StrokerAA_addTriangle(stroker, stroker->fringeVertex[0], core, fringe);
        }
        if (widths->fringe[1]) {
            Render_StrokerAA_addTriangle(stroker, stroker->solidVertex[1], oppositeFringe, opposite);
            Render_StrokerAA_addTriangle(stroker, stroker->solidVertex[1], stroker->fringeVertex[1], oppositeFringe);
        }
        stroker->solidVertex[0] = core;
        stroker->solidVertex[1] = opposite;
        stroker->fringeVertex[1] = oppositeFringe;
        stroker->fringeVertex[0] = fringe;
        if (split) {
            stroker->solidVertex[1] = Render_StrokerAA_addVertex(stroker,
                (join->side[1].nextSolid.x + vertex->x), (join->side[1].nextSolid.y + vertex->y), stroker->style[1], 1);
            stroker->fringeVertex[1] = widths->fringe[1] ? Render_StrokerAA_addVertex(stroker,
                (join->side[1].nextFringe.x + vertex->x), (join->side[1].nextFringe.y + vertex->y), stroker->style[1], 0) : opposite;
        }
        if (widths->aaWidth[0] - join->solidDistance[1] > stroker->tolerance * 0.25f * 0.25f) {
            if (widths->separateStyles) {
                if (mode == 0) {
                    float startX = (vertex->x - join->side[0].nextSolid.x);
                    float startY = (vertex->y - join->side[0].nextSolid.y);
                    core = Render_StrokerAA_addVertex(stroker,
                        Interpolate(startX, join->solidPoint[0].x, coreFactor),
                        Interpolate(startY, join->solidPoint[0].y, coreFactor), stroker->style[0], 1);
                } else {
                    core = Render_StrokerAA_addVertex(stroker,
                        (vertex->x - join->side[0].nextSolid.x), (vertex->y - join->side[0].nextSolid.y), stroker->style[0], 1);
                }
            }
            if (widths->fringe[0]) {
                float startX = (vertex->x - join->side[0].nextFringe.x);
                float startY = (vertex->y - join->side[0].nextFringe.y);
                fringe = Render_StrokerAA_addVertex(stroker,
                    Interpolate(startX, join->fringePoint[0].x, fringeFactor),
                    Interpolate(startY, join->fringePoint[0].y, fringeFactor), stroker->style[0], 0);
            } else {
                fringe = core;
            }
            if (widths->solid[0]) Render_StrokerAA_addTriangle(stroker, stroker->solidVertex[1], core, stroker->solidVertex[0]);
            if (widths->fringe[0]) {
                Render_StrokerAA_addTriangle(stroker, stroker->solidVertex[0], core, stroker->fringeVertex[0]);
                Render_StrokerAA_addTriangle(stroker, stroker->fringeVertex[0], core, fringe);
            }
            stroker->solidVertex[0] = core;
            stroker->fringeVertex[0] = fringe;
        }
    } else {
        float edgeX, edgeY;
        if (split) {
            edgeX = (vertex->x - join->side[0].fringe.x);
            edgeY = (vertex->y - join->side[0].fringe.y);
        } else {
            edgeX = join->fringePoint[0].x;
            edgeY = join->fringePoint[0].y;
        }
        float solidX = Interpolate(vertex->x, edgeX, widths->ratio[0]);
        float solidY = Interpolate(vertex->y, edgeY, widths->ratio[0]);
        unsigned core;
        if (mode == 0) {
            float inner = join->solidDistance[2];
            float span = Span(join->solidLength[1], inner);
            float excess = widths->aaLimit[1] - inner - widths->aaWidth[1] + widths->solidWidth[1];
            if (excess > span) excess = span;
            coreFactor = (widths->solidLimit[1] - inner + excess) / (2 * span);
            float fringe = join->solidDistance[3];
            float fringeSpan = join->fringeLength[1] - fringe;
            if (fringeSpan == 0.0f) fringeSpan = 1.0f;
            fringeFactor = (widths->solidLimit[1] - fringe + widths->aaWidth[1] - widths->solidWidth[1] +
                (widths->aaLimit[1] - fringe)) / (2 * fringeSpan);
            float startX = (join->side[1].solid.x + vertex->x);
            float startY = (join->side[1].solid.y + vertex->y);
            core = Render_StrokerAA_addVertex(stroker,
                Interpolate(startX, join->solidPoint[1].x, coreFactor),
                Interpolate(startY, join->solidPoint[1].y, coreFactor), stroker->style[1], 1);
        } else {
            core = Render_StrokerAA_addVertex(stroker,
                (join->side[1].solid.x + vertex->x),
                (join->side[1].solid.y + vertex->y), stroker->style[1], 1);
            float fringe = join->solidDistance[3];
            float fringeSpan = join->fringeLength[1] - fringe;
            if (fringeSpan == 0.0f) fringeSpan = 1.0f;
            fringeFactor = (join->solidDistance[2] + widths->aaWidth[1] - widths->solidWidth[1] - fringe) /
                fringeSpan;
        }
        unsigned fringe;
        if (widths->fringe[1]) {
            float startX = (join->side[1].fringe.x + vertex->x);
            float startY = (join->side[1].fringe.y + vertex->y);
            fringe = Render_StrokerAA_addVertex(stroker,
                Interpolate(startX, join->fringePoint[1].x, fringeFactor),
                Interpolate(startY, join->fringePoint[1].y, fringeFactor), stroker->style[1], 0);
        } else {
            fringe = core;
        }
        unsigned opposite = widths->separateStyles ? Render_StrokerAA_addVertex(stroker, solidX, solidY, stroker->style[0], 1) : core;
        unsigned oppositeFringe = widths->fringe[0] ? Render_StrokerAA_addVertex(stroker,
            edgeX, edgeY, stroker->style[0], 0) : opposite;
        if (widths->solid[0] || widths->solid[1]) {
            Render_StrokerAA_addTriangle(stroker, stroker->solidVertex[1], core, opposite);
            Render_StrokerAA_addTriangle(stroker, stroker->solidVertex[1], opposite, stroker->solidVertex[0]);
        }
        if (widths->fringe[1]) {
            Render_StrokerAA_addTriangle(stroker, stroker->fringeVertex[1], core, stroker->solidVertex[1]);
            Render_StrokerAA_addTriangle(stroker, stroker->fringeVertex[1], fringe, core);
        }
        if (widths->fringe[0]) {
            Render_StrokerAA_addTriangle(stroker, stroker->solidVertex[0], opposite, oppositeFringe);
            Render_StrokerAA_addTriangle(stroker, stroker->solidVertex[0], oppositeFringe, stroker->fringeVertex[0]);
        }
        stroker->solidVertex[0] = opposite;
        stroker->fringeVertex[0] = oppositeFringe;
        stroker->solidVertex[1] = core;
        stroker->fringeVertex[1] = fringe;
        if (split) {
            stroker->solidVertex[0] = Render_StrokerAA_addVertex(stroker,
                (vertex->x - join->side[0].nextSolid.x), (vertex->y - join->side[0].nextSolid.y), stroker->style[0], 1);
            stroker->fringeVertex[0] = widths->fringe[0] ? Render_StrokerAA_addVertex(stroker,
                (vertex->x - join->side[0].nextFringe.x), (vertex->y - join->side[0].nextFringe.y), stroker->style[0], 0) : opposite;
        }
        if (widths->aaWidth[1] - join->solidDistance[3] > stroker->tolerance * 0.25f * 0.25f) {
            if (widths->separateStyles) {
                if (mode == 0) {
                    float startX = (join->side[1].nextSolid.x + vertex->x);
                    float startY = (join->side[1].nextSolid.y + vertex->y);
                    core = Render_StrokerAA_addVertex(stroker,
                        Interpolate(startX, join->solidPoint[1].x, coreFactor),
                        Interpolate(startY, join->solidPoint[1].y, coreFactor), stroker->style[1], 1);
                } else {
                    core = Render_StrokerAA_addVertex(stroker,
                        (join->side[1].nextSolid.x + vertex->x), (join->side[1].nextSolid.y + vertex->y), stroker->style[1], 1);
                }
            }
            if (widths->fringe[1]) {
                float startX = (join->side[1].nextFringe.x + vertex->x);
                float startY = (join->side[1].nextFringe.y + vertex->y);
                fringe = Render_StrokerAA_addVertex(stroker,
                    Interpolate(startX, join->fringePoint[1].x, fringeFactor),
                    Interpolate(startY, join->fringePoint[1].y, fringeFactor), stroker->style[1], 0);
            } else {
                fringe = core;
            }
            if (widths->solid[1]) Render_StrokerAA_addTriangle(stroker, stroker->solidVertex[0], stroker->solidVertex[1], core);
            if (widths->fringe[1]) {
                Render_StrokerAA_addTriangle(stroker, stroker->solidVertex[1], stroker->fringeVertex[1], core);
                Render_StrokerAA_addTriangle(stroker, stroker->fringeVertex[1], fringe, core);
            }
            stroker->solidVertex[1] = core;
            stroker->fringeVertex[1] = fringe;
        }
    }
}
}   // namespace f4m_14238b200

// @f4 0x14238bcb0
// Scaleform::Render::StrokerAA::calcButtCap   render_strokeraa.cpp:87
namespace f4m_14238bcc0 {
namespace Scaleform {
namespace Render {

// src: PDB 1.10.155
struct StrokeVertex
{
    float x;
    float y;
    float dist;
};

// src: PDB 1.10.155
struct WidthsType
{
    float solidWidthL;
    float solidWidthR;
    float solidWidth;
    float totalWidthL;
    float totalWidthR;
    float totalWidth;
    float widthCoeff;
    float solidCoeffL;
    float solidCoeffR;
    float solidLimitL;
    float solidLimitR;
    float totalLimitL;
    float totalLimitR;
    bool solidFlagL;
    bool solidFlagR;
    bool aaFlagL;
    bool aaFlagR;
    bool solidFlag;
    bool rightSideCalc;
};

// src: PDB 1.10.155
class StrokerAA
{
public:
    char unknown00[0x18];
    unsigned int StyleLeft;
    unsigned int StyleRight;
    char unknown20[0x98];
    unsigned int SolidL;
    unsigned int SolidR;
    unsigned int TotalL;
    unsigned int TotalR;

    void calcButtCap(const StrokeVertex& v0, const StrokeVertex& v1,
                     float len, const WidthsType& w, bool endFlag);

private:
    unsigned int addVertex(float x, float y, unsigned int style, unsigned int alpha);
    void addTriangle(unsigned int v1, unsigned int v2, unsigned int v3);
};

} // namespace Render
} // namespace Scaleform

extern "C" const float DAT_142c4b1a0;

template <class T>
static inline void SwapElements(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

// Scaleform::Render::StrokerAA::calcButtCap  // src: PC_PDB_2019 0x14238bcc0
void Scaleform::Render::StrokerAA::calcButtCap(
    const Scaleform::Render::StrokeVertex& v0,
    const Scaleform::Render::StrokeVertex& v1,
    float len,
    const Scaleform::Render::WidthsType& w,
    bool endFlag)
{
    float solidWidthL = endFlag ? w.solidWidthR : w.solidWidthL;
    float solidWidthR = endFlag ? w.solidWidthL : w.solidWidthR;
    float totalWidthL = endFlag ? w.totalWidthR : w.totalWidthL;
    float totalWidthR = endFlag ? w.totalWidthL : w.totalWidthR;

    float dx = (v1.y - v0.y) / len;
    float dy = (v0.x - v1.x) / len;

    float dxSolidL = dx * solidWidthL;
    float dySolidL = dy * solidWidthL;

    float dxSolidR = dx * solidWidthR;
    float dySolidR = dy * solidWidthR;

    float dxTotalL = dx * totalWidthL;
    float dyTotalL = dy * totalWidthL;

    float dxTotalR = dx * totalWidthR;
    float dyTotalR = dy * totalWidthR;

    dx = ((dyTotalL - dySolidL) + (dyTotalR - dySolidR)) * 0.5f;
    dy = ((dxSolidL - dxTotalL) + (dxSolidR - dxTotalR)) * 0.5f;

    unsigned buttSolidL = 0, buttSolidR = 0;
    unsigned buttTotalL = 0, buttTotalR = 0;

    bool aaFlagL = endFlag ? w.aaFlagR : w.aaFlagL;
    bool aaFlagR = endFlag ? w.aaFlagL : w.aaFlagR;

    if (w.aaFlagL || w.aaFlagR)
    {
        buttSolidL = addVertex(v0.x - dxSolidL + dx, v0.y - dySolidL + dy, StyleLeft, 0);
        buttSolidR = w.solidFlag ?
                     addVertex(v0.x + dxSolidR + dx, v0.y + dySolidR + dy, StyleRight, 0) :
                     buttSolidL;

        buttTotalL = aaFlagL ?
                     addVertex(v0.x - dxTotalL + dx, v0.y - dyTotalL + dy, StyleLeft, 0) :
                     buttSolidL;

        buttTotalR = aaFlagR ?
                     addVertex(v0.x + dxTotalR + dx, v0.y + dyTotalR + dy, StyleRight, 0) :
                     buttSolidR;
    }

    if (!endFlag)
    {
        SolidL = addVertex(v0.x - dxSolidL, v0.y - dySolidL, StyleLeft, 1);
        TotalL = w.aaFlagL ?
                   addVertex(v0.x - dxTotalL, v0.y - dyTotalL, StyleLeft, 0) :
                   SolidL;

        SolidR = w.solidFlag ?
                   addVertex(v0.x + dxSolidR, v0.y + dySolidR, StyleRight, 1) :
                   SolidL;

        TotalR = w.aaFlagR ?
                   addVertex(v0.x + dxTotalR, v0.y + dyTotalR, StyleRight, 0) :
                   SolidR;
    }
    else
    {
        SwapElements(TotalL, TotalR);
        SwapElements(SolidL, SolidR);
    }

    if ((w.aaFlagL || w.aaFlagR) && (w.solidFlagL || w.solidFlagR))
    {
        addTriangle(buttSolidL, buttSolidR, SolidL);
        addTriangle(SolidL, buttSolidR, SolidR);
    }

    if (aaFlagL)
    {
        addTriangle(SolidL, TotalL, buttTotalL);
        addTriangle(SolidL, buttTotalL, buttSolidL);
    }

    if (aaFlagR)
    {
        addTriangle(SolidR, buttTotalR, TotalR);
        addTriangle(SolidR, buttSolidR, buttTotalR);
    }
}
}   // namespace f4m_14238bcc0

// @f4 0x14238ce80
// Scaleform::Render::StrokerAA::calcMiterJoin   render_strokeraa.cpp:872
namespace f4m_14238ce90 {
// Scaleform::Render::StrokerAA::calcMiterJoin
// src: PDB 1.10.155 (0x14238ce90)

namespace Scaleform {
namespace Render {

struct StrokeVertex
{
    float x;   // +0x00
    float y;   // +0x04
};

namespace StrokerTypes {

enum LineJoinType : unsigned int
{
    LineJoin_None,
    LineJoin_Miter,
    LineJoin_Bevel,
    LineJoin_Round
};

} // namespace StrokerTypes

class StrokerAA
{
public:
    struct WidthsType
    {
        uint8_t unk00[0x1c];   // +0x00
        float   f1c;           // +0x1c
        float   f20;           // +0x20
        uint8_t unk24[0x08];   // +0x24
        float   f2c;           // +0x2c
        float   f30;           // +0x30
        bool    f34;           // +0x34
        bool    f35;           // +0x35
        bool    f36;           // +0x36
        bool    f37;           // +0x37
        bool    f38;           // +0x38
    };

    struct JoinParamType
    {
        uint8_t unk00[0x08];   // +0x00
        float   f08;           // +0x08
        float   f0c;           // +0x0c
        float   f10;           // +0x10
        float   f14;           // +0x14
        float   f18;           // +0x18
        float   f1c;           // +0x1c
        uint8_t unk20[0x18];   // +0x20
        float   f38;           // +0x38
        float   f3c;           // +0x3c
        float   f40;           // +0x40
        float   f44;           // +0x44
        float   f48;           // +0x48
        float   f4c;           // +0x4c
        uint8_t unk50[0x38];   // +0x50
        float   f88;           // +0x88
        float   f8c;           // +0x8c
        float   f90;           // +0x90
        float   f94;           // +0x94
        float   f98;           // +0x98
        float   f9c;           // +0x9c
        uint8_t unkA0[0x37];   // +0xa0
        bool    fD7;           // +0xd7
        uint8_t unkD8;         // +0xd8
        bool    fD9;           // +0xd9
        bool    fDA;           // +0xda
    };

    void calcMiterJoin(const StrokeVertex& v, const WidthsType& w,
                       const JoinParamType& jp, StrokerTypes::LineJoinType joinType);

private:
    unsigned int addVertex(float x, float y, unsigned int a, unsigned int b);
    void addTriangle(unsigned int a, unsigned int b, unsigned int c);
    void calcBevelJoin(const StrokeVertex& v, const WidthsType& w,
                       const JoinParamType& jp, StrokerTypes::LineJoinType joinType);

    uint8_t      unk00[0x18];  // +0x00
    unsigned int m18;          // +0x18
    unsigned int m1c;          // +0x1c
    uint8_t      unk20[0x98];  // +0x20
    unsigned int mB8;          // +0xb8
    unsigned int mBC;          // +0xbc
    unsigned int mC0;          // +0xc0
    unsigned int mC4;          // +0xc4
};

void StrokerAA::calcMiterJoin(const StrokeVertex& v, const WidthsType& w,
                              const JoinParamType& jp, StrokerTypes::LineJoinType joinType)
{
    const bool b = jp.fD9 | jp.fDA;

    float x1, y1, x2, y2;
    float ax, ay, bx, by;

    if (jp.fD7)
    {
        ax = jp.f88;
        ay = jp.f8c;
        x1 = (ax - v.x) * w.f1c + v.x;
        y1 = (ay - v.y) * w.f1c + v.y;
        if (jp.f98 > w.f2c && joinType <= 1)
        {
            calcBevelJoin(v, w, jp, joinType);
            return;
        }
        bx = b ? v.x + jp.f38 : jp.f90;
        by = b ? v.y + jp.f3c : jp.f94;
        x2 = (bx - v.x) * w.f20 + v.x;
        y2 = (by - v.y) * w.f20 + v.y;
    }
    else
    {
        bx = jp.f90;
        by = jp.f94;
        x2 = (bx - v.x) * w.f20 + v.x;
        y2 = (by - v.y) * w.f20 + v.y;
        if (jp.f9c > w.f30 && joinType <= 1)
        {
            calcBevelJoin(v, w, jp, joinType);
            return;
        }
        ax = b ? v.x - jp.f08 : jp.f88;
        ay = b ? v.y - jp.f0c : jp.f8c;
        x1 = (ax - v.x) * w.f1c + v.x;
        y1 = (ay - v.y) * w.f1c + v.y;
    }

    unsigned int i = addVertex(x1, y1, m18, 1);
    unsigned int j = w.f36 ? addVertex(ax, ay, m18, 0) : i;
    unsigned int k = w.f38 ? addVertex(x2, y2, m1c, 1) : i;
    unsigned int l = w.f37 ? addVertex(bx, by, m1c, 0) : k;

    if (w.f34 || w.f35)
    {
        addTriangle(mB8, k, i);
        addTriangle(mB8, mBC, k);
    }
    if (w.f36)
    {
        addTriangle(mC0, mB8, i);
        addTriangle(mC0, i, j);
    }
    if (w.f37)
    {
        addTriangle(mBC, l, k);
        addTriangle(mBC, mC4, l);
    }

    mC4 = l;
    mC0 = j;
    mB8 = i;
    mBC = k;

    if (b)
    {
        if (jp.fD7)
        {
            mBC = addVertex(jp.f40 + v.x, jp.f44 + v.y, m1c, 1);
            if (w.f37)
                k = addVertex(jp.f48 + v.x, jp.f4c + v.y, m1c, 0);
            mC4 = k;
        }
        else
        {
            mB8 = addVertex(v.x - jp.f10, v.y - jp.f14, m18, 1);
            if (w.f36)
                i = addVertex(v.x - jp.f18, v.y - jp.f1c, m18, 0);
            mC0 = i;
        }
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14238ce90

// @f4 0x14238e120
// Scaleform::Render::StrokerAA::calcWidths   render_strokeraa.cpp:1250
namespace f4m_14238e130 {
// src: PC_PDB_2019 0x14238e130 (function name, class names)
// src: PDB 1.10.155 (members, WidthsType with its members, layouts, base classes)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, WidthsType, calcWidths)
        class StrokerAA : public TessBase
        {
        public:
            struct WidthsType
            {
                float solidWidthL;
                float solidWidthR;
                float solidWidth;
                float totalWidthL;
                float totalWidthR;
                float totalWidth;
                float widthCoeff;
                float solidCoeffL;
                float solidCoeffR;
                float solidLimitL;
                float solidLimitR;
                float totalLimitL;
                float totalLimitR;
                bool solidFlagL;
                bool solidFlagR;
                bool aaFlagL;
                bool aaFlagR;
                bool solidFlag;
                bool rightSideCalc;
            };

            uint8_t unknown008[0xc];
            float MiterLimit;
            unsigned int StyleLeft;
            unsigned int StyleRight;
            float WidthLeft;
            float WidthRight;
            float AaWidthLeft;
            float AaWidthRight;

        private:
            void calcWidths(WidthsType& w) const;
        };

        void StrokerAA::calcWidths(WidthsType& w) const
        {
            // the solid part of each side, never negative
            w.solidWidthL = WidthLeft;
            w.solidWidthR = WidthRight;

            if (w.solidWidthL < 0)
            {
                w.solidWidthL = 0;
            }
            if (w.solidWidthR < 0)
            {
                w.solidWidthR = 0;
            }

            // plus the anti-aliased fringe
            w.totalWidthL = w.solidWidthL + AaWidthLeft;
            w.totalWidthR = w.solidWidthR + AaWidthRight;

            w.solidCoeffL = (w.totalWidthL == 0) ? 1 : w.solidWidthL / w.totalWidthL;
            w.solidCoeffR = (w.totalWidthR == 0) ? 1 : w.solidWidthR / w.totalWidthR;

            w.solidLimitL = MiterLimit * w.solidWidthL;
            w.solidLimitR = MiterLimit * w.solidWidthR;
            w.totalLimitL = MiterLimit * w.totalWidthL;
            w.totalLimitR = MiterLimit * w.totalWidthR;

            w.totalWidth = (w.totalWidthL + w.totalWidthR) / 2;
            w.solidWidth = (w.solidWidthL + w.solidWidthR) / 2;

            w.solidFlagL = w.solidWidthL > 0;
            w.solidFlagR = w.solidWidthR > 0;
            w.aaFlagL = AaWidthLeft > 0;
            w.aaFlagR = AaWidthRight > 0;

            w.solidFlag = w.solidFlagL || w.solidFlagR || (StyleLeft != StyleRight);

            // the wider side's ratio
            w.rightSideCalc = w.totalWidthR > w.totalWidthL;
            w.widthCoeff = w.rightSideCalc ? w.totalWidthL / w.totalWidthR : w.totalWidthR / w.totalWidthL;
        }
    }
}
}   // namespace f4m_14238e130
