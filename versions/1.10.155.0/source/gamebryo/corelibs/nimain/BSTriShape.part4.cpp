#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <stddef.h>
#include "NiRefObject.h"
#include <xmmintrin.h>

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
