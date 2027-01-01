#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <stddef.h>
#include "NiRefObject.h"
#include <xmmintrin.h>

// @f4 0x141bb6080
// BSTriShape::CopyMembers   bstrishape.cpp:61
namespace f4m_141bb6090 {
// TransferTrackedRecord: moves a tracked allocation and the trailing scalar fields
// from one record into another.  // src: reasoned name
extern "C" void BSGeometry_CopyMembers(void* a, void* b);
extern "C" void BSGeometry_SetRendererData(void* a, void* p);

struct Allocator {  // src: reasoned name (global memory manager interface)
    virtual void reserve0() = 0;
    virtual void reserve1() = 0;
    virtual void reserve2() = 0;
    virtual void reserve3() = 0;
    virtual void reserve4() = 0;
    virtual void reserve5() = 0;
    virtual void releaseA(void* p) = 0;
    virtual void releaseB(void* p) = 0;
};

extern Allocator* IRendererResourceManager_pInstance;

struct TrackedRecord {  // src: reasoned name
    char pad0[0x148];
    void* ptr;
    char pad1[0x10];
    int count;
    short flags;
};

void TransferTrackedRecord(TrackedRecord* src, TrackedRecord* dst)  // src: reasoned name
{
    BSGeometry_CopyMembers(src, dst);
    if (src->ptr != dst->ptr)
    {
        if (src->ptr)
            IRendererResourceManager_pInstance->releaseA(src->ptr);
        if (dst->ptr)
            IRendererResourceManager_pInstance->releaseB(dst->ptr);
        BSGeometry_SetRendererData(dst, src->ptr);
    }
    dst->count = src->count;
    dst->flags = src->flags;
}
}   // namespace f4m_141bb6090

// @f4 0x141bb6330
// BSTriShape::LinkObject   bstrishape.cpp:123
namespace f4m_141bb6340 {
void BSGeometry_LinkObject();

void BSTriShape_LinkObject(void)
{
    BSGeometry_LinkObject();
    return;
}
}   // namespace f4m_141bb6340

// @f4 0x141bb6340
// BSTriShape::RegisterStreamables   bstrishape.cpp:128
namespace f4m_141bb6350 {
void BSGeometry_RegisterStreamables();

void BSTriShape_RegisterStreamables(void)
{
    BSGeometry_RegisterStreamables();
    return;
}
}   // namespace f4m_141bb6350

// @f4 0x141bb6350
// BSTriShape::SaveBinary   bstrishape.cpp:133
namespace f4m_141bb6360 {
// src: Gamebryo (NiBinaryStream: the absolute position at 0x8; slot 6 writes)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual unsigned __int64 Read(void* apBuffer, unsigned __int64 auiBytes);
    virtual unsigned __int64 Write(const void* apBuffer, unsigned __int64 auiBytes);   // slot 6

    // Writes the bytes and advances the position by what was written.
    unsigned __int64 BinaryWrite(const void* apBuffer, unsigned __int64 auiBytes)
    {
        const unsigned __int64 uiWritten = Write(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiWritten;
        return uiWritten;
    }

    unsigned __int64 uiAbsoluteCurrentPos;   // 0x08
};

// src: PC_PDB_2019 (NiStream: the output stream m_pkOstr at 0x3a0)
class NiStream
{
public:
    virtual ~NiStream();

    char cStreamData[0x3a0 - 0x8];
    NiBinaryStream* m_pkOstr;   // 0x3a0
};

class BSTriShape;

namespace BSGraphics
{
    // src: PC_PDB_2019 (TriShapeDataAccess: CPU access to a shape's vertex and index data)
    class TriShapeDataAccess
    {
    public:
        void* pIndexBuffer;            // 0x00
        char cData08[0x18];
        unsigned int uiIndexOffset;    // 0x20
        char* pVertexData;             // 0x28
        unsigned short* pIndices;      // 0x30

        // The index data: inside the vertex data when the shape has one buffer, otherwise its own copy.
        const void* GetIndexData() const
        {
            return pIndexBuffer ? pVertexData + uiIndexOffset : static_cast<const void*>(pIndices);
        }
    };

    // src: PC_PDB_2019 (BSGraphics::Renderer)
    class Renderer
    {
    public:
        void ReleaseTriShapeDataAccess(TriShapeDataAccess* apAccess);
    };

    namespace Utility
    {
        TriShapeDataAccess* GetTriShapeDataAccess(BSTriShape* apShape, bool abWrite);
    }
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019 (BSGeometry: geometry flags at 0x108, renderer data at 0x148, the geometry type at 0x158)
class BSGeometry
{
public:
    virtual void SaveBinary(NiStream& kStream);

    unsigned __int64 GetVertexDesc() const;
    static unsigned int GetVertexSize(unsigned __int64 auiDesc) { return static_cast<unsigned int>(auiDesc << 2) & 0x3c; }
    bool QFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    char cData08[0x108 - 0x8];
    unsigned __int64 uiFlags;       // 0x108
    char cData110[0x148 - 0x110];
    void* pRendererData;            // 0x148
    char cData150[0x158 - 0x150];
    unsigned char ucType;           // 0x158
};

enum
{
    BSGEOM_TYPE_DYNAMIC_TRISHAPE = 0xf,
};

// src: PC_PDB_2019 (BSTriShape: TriangleCount at 0x160, VertexCount at 0x164)
class BSTriShape : public BSGeometry
{
public:
    virtual void SaveBinary(NiStream& kStream);

    unsigned int TriangleCount;    // 0x160
    unsigned short VertexCount;   // 0x164
};

// Saves the counts, then (unless the shape keeps no data) the size of the vertex and index data and the data itself.
// src: PC_PDB_2019 0x141bb6360
void BSTriShape::SaveBinary(NiStream& kStream)
{
    BSGeometry::SaveBinary(kStream);
    kStream.m_pkOstr->BinaryWrite(&TriangleCount, sizeof(TriangleCount));
    kStream.m_pkOstr->BinaryWrite(&VertexCount, sizeof(VertexCount));
    if (!QFlag(9))
    {
        const unsigned int uiVertexSize = GetVertexSize(GetVertexDesc()) * VertexCount;
        const unsigned int uiIndexSize =
            (ucType == BSGEOM_TYPE_DYNAMIC_TRISHAPE ? 4 : 2) * TriangleCount * 3;
        unsigned int uidatasize = pRendererData ? uiIndexSize + uiVertexSize : 0;
        kStream.m_pkOstr->BinaryWrite(&uidatasize, sizeof(uidatasize));
        if (pRendererData)
        {
            BSGraphics::TriShapeDataAccess* pAccess = BSGraphics::Utility::GetTriShapeDataAccess(this, true);
            kStream.m_pkOstr->BinaryWrite(pAccess->pVertexData, uiVertexSize);
            kStream.m_pkOstr->BinaryWrite(pAccess->GetIndexData(), uiIndexSize / 2 * 2);
            BSGraphics_gRenderer.ReleaseTriShapeDataAccess(pAccess);
        }
    }
    else
    {
        unsigned int uidatasize = 0;
        kStream.m_pkOstr->BinaryWrite(&uidatasize, sizeof(uidatasize));
    }
}
}   // namespace f4m_141bb6360

// @f4 0x141bb6500
// BSTriShape::IsEqual   bstrishape.cpp:169
namespace f4m_141bb6510 {
class BSTriShape;

bool BSTriShape_IsEqual(const BSTriShape*)
{
    return false;
}
}   // namespace f4m_141bb6510

// @f4 0x141bb65e0
// BSTriShape::BSTriShape   bstrishape.cpp:35
namespace f4m_141bb65f0 {
class BSShaderProperty;
class NiAlphaProperty;
class NiSkinInstance;

class __declspec(align(16)) NiAVObject {
public:
    virtual ~NiAVObject();

private:
    unsigned char sceneObjectState[0x118];
};

class BSGeometry : public NiAVObject {
protected:
    enum GeometryType : uint8_t { kTriShape = 3 };
    BSGeometry(void* rendererData, uint64_t vertexDesc);
    ~BSGeometry() override;

private:
    float modelBound[4];
    BSShaderProperty* shaderProperty;
    NiAlphaProperty* alphaProperty;
    NiSkinInstance* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;

protected:
    GeometryType geometryType;

private:
    uint8_t geometryFlags;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape(void* rendererData, uint64_t vertexDesc, unsigned int vertexCount, unsigned int triangleCount);
    ~BSTriShape() override;

private:
    uint32_t numTriangles;
    uint16_t numVertices;
};

static_assert(sizeof(NiAVObject) == 0x120, "Scene object layout");
static_assert(sizeof(BSGeometry) == 0x160, "Geometry layout");

// src: PC_PDB_2019 0x141bb65f0
BSTriShape::BSTriShape(void* rendererData, uint64_t vertexDesc, unsigned int vertexCount, unsigned int triangleCount)
    : BSGeometry(rendererData, vertexDesc), numTriangles(triangleCount), numVertices(static_cast<uint16_t>(vertexCount))
{
    geometryType = kTriShape;
}
}   // namespace f4m_141bb65f0

// @f4 0x141bb6630
// BSTriShape::BSTriShape   bstrishape.cpp:42
namespace f4m_141bb6640 {
struct Object
{
	void** pVtable;
	char pad08[0x150];
	unsigned char u158;
	char pad159[0x7];
	unsigned int u160;
	unsigned short u164;
};
extern void* DAT_142e16ae8[];
void BSGeometry_ctor(Object* apThis);

Object* BSTriShape_ctor(Object* apThis)
{
	BSGeometry_ctor(apThis);
	apThis->pVtable = DAT_142e16ae8;
	apThis->u158 = 3;
	apThis->u160 = 0;
	apThis->u164 = 0;
	return apThis;
}
}   // namespace f4m_141bb6640

// @f4 0x141bb6670
// BSTriShape::~BSTriShape   bstrishape.cpp:47
namespace f4m_141bb6680 {
extern "C" void* DAT_142e16ae8;
extern "C" void* IRendererResourceManager_pInstance;
extern "C" void BSGeometry_SetRendererData(void* self, void* ptr);
extern "C" void BSGeometry_dtor(void* self);

struct BSTriShape_141bb6680 {
    void* vtable;
    uint8_t unk08[0x140];
    void* unk148;
};

extern "C" void BSTriShape_dtor(BSTriShape_141bb6680* self)
{
    void* rdx = self->unk148;
    self->vtable = &DAT_142e16ae8;
    if (rdx != nullptr) {
        void* rcx = IRendererResourceManager_pInstance;
        void** rax = *static_cast<void***>(rcx);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(rax[7]);
        fn(rcx, rdx);
        BSGeometry_SetRendererData(self, nullptr);
    }
    BSGeometry_dtor(self);
}
}   // namespace f4m_141bb6680

// @f4 0x141bb66d0
// BSDynPosData::BSDynPosData   bsdynposdata.h:51
namespace f4m_141bb66e0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
};

extern char BSDynPosData_TagS[];
extern void* DAT_142e16d08[];
void NiExtraData_ctor(Object*, void*);

Object* BSDynPosData_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	NiExtraData_ctor(apThis, BSDynPosData_TagS);
	apThis->u18 = auiArg1;
	apThis->pVtable = DAT_142e16d08;
	return apThis;
}
}   // namespace f4m_141bb66e0

// @f4 0x141bb6710
// BSDynPosData::~BSDynPosData   bsdynposdata.h:53
namespace f4m_141bb6720 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned) throw();

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Engine object base; its teardown runs out of line.
class EngineObject
{
public:
    virtual void* GetRTTI();

    uint8_t pad08[0x10];
};

void NiExtraData_dtor(EngineObject* object) throw();

// Dynamic vertex position data.  src: RTTI
class BSDynPosData : public EngineObject
{
public:
    virtual ~BSDynPosData()
    {
        GameHeapFree(positions);
        positions = 0;
    }

    void* positions;  // 0x18

    void BSDynPosData_dtor();
};

// Destructor: frees the position buffer and tears down the base object.
void BSDynPosData::BSDynPosData_dtor()
{
    this->BSDynPosData::~BSDynPosData();
    NiExtraData_dtor(this);
}
}   // namespace f4m_141bb6720

// @f4 0x141bb6780
// BSDynPosData::`scalar deleting destructor'
namespace f4m_141bb6790 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e16d08[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiExtraData_dtor(Object*);

Object* BSDynPosData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m18;
    apArg1->m0 = DAT_142e16d08;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    apArg1->m18 = 0;
    NiExtraData_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141bb6790

// @f4 0x141bb6830
// BSTriShape::`scalar deleting destructor'
namespace f4m_141bb6840 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x140];
    void* m148; // +0x148
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void* vf7(void*);
};

extern Object2* IRendererResourceManager_pInstance;
extern int DAT_1438cce00;
extern unsigned char DAT_142e16ae8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSGeometry_dtor(Object*);
void* BSGeometry_SetRendererData(Object*, int);

Object* BSTriShape_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m148;
    apArg1->m0 = DAT_142e16ae8;
    if (value != 0)
    {
        IRendererResourceManager_pInstance->vf7(value);
        BSGeometry_SetRendererData(apArg1, 0);
    }
    BSGeometry_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bb6840

// @f4 0x141bb68c0
// BSDynPosData::GetRTTI   bsdynposdata.h:47
namespace f4m_141bb68d0 {
struct NiRTTI;
extern const NiRTTI BSDynPosData_ms_RTTI;

class BSDynPosData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDynPosData::GetRTTI() const
{
    return &BSDynPosData_ms_RTTI;
}
}   // namespace f4m_141bb68d0

// @f4 0x141bb68d0
// BSTriShape::GetRTTI   bstrishape.h:25
namespace f4m_141bb68e0 {
struct NiRTTI;
extern const NiRTTI BSTriShape_ms_RTTI;

class BSTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTriShape::GetRTTI() const
{
    return &BSTriShape_ms_RTTI;
}
}   // namespace f4m_141bb68e0

// @f4 0x141bb68e0
// BSTriShape::IsTriShape   bstrishape.h:45
namespace f4m_141bb68f0 {
class BSTriShape;

BSTriShape* BSTriShape_IsTriShape(BSTriShape* self)
{
    return self;
}
}   // namespace f4m_141bb68f0

// @f4 0x142aef2b0
// `dynamic initializer for 'BSTriShape::ms_RTTI''   bstrishape.cpp:29
namespace f4m_142aef2c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTriShape_ms_RTTI;
extern TypeInfo BSGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTriShape type by name.  src: STRING "BSTriShape"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSTriShape_ms_RTTI, "BSTriShape", &BSGeometry_ms_RTTI);
}
}   // namespace f4m_142aef2c0
