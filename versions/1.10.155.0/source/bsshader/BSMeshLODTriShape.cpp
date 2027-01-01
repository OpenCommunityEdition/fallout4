#include "f4_common.h"
#include <intrin.h>
#include <DirectXMath.h>
#include <string.h>

// @f4 0x1428bcf00
// BSMeshLODTriShape::CopyMembers   bsmeshlodtrishape.cpp:37
namespace f4m_1428bcf10 {
// src: reasoned
struct Object_1428bcf10
{
    void BSMeshLODTriShape_CopyMembers(Object_1428bcf10* clone);

    uint8_t  unk000[0x170];
    uint32_t values[3]; // 0x170
};

void BSTriShape_CopyMembers(Object_1428bcf10* object, Object_1428bcf10* clone); // the base class's CopyMembers

// CopyMembers: the base part, then the three values.
void Object_1428bcf10::BSMeshLODTriShape_CopyMembers(Object_1428bcf10* clone)
{
    BSTriShape_CopyMembers(this, clone);
    clone->values[0] = values[0];
    clone->values[1] = values[1];
    clone->values[2] = values[2];
}
}   // namespace f4m_1428bcf10

// @f4 0x1428bcf50
// BSMeshLODTriShape::LoadBinary   bsmeshlodtrishape.cpp:51
namespace f4m_1428bcf60 {
class Stream_1428bcf60 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual size_t Read(void* buffer, size_t size);  // slot 5
    uint64_t position;  // 08
};
struct Source_1428bcf60 {
    char pad00[0x398];
    Stream_1428bcf60* stream;  // 398
};
struct Object_1428bcf60 {
    char pad00[0x170];
    char header[0xc];  // 170
};
void BSTriShape_LoadBinary(Object_1428bcf60* object, Source_1428bcf60* source);

// Loads the base (BSTriShape_LoadBinary), then reads the 12-byte header at +0x170 from the source's stream.
void BSMeshLODTriShape_LoadBinary(Object_1428bcf60* object, Source_1428bcf60* source)
{
    BSTriShape_LoadBinary(object, source);
    Stream_1428bcf60* stream = source->stream;
    stream->position += stream->Read(object->header, 0xC);
}
}   // namespace f4m_1428bcf60

// @f4 0x1428bcfa0
// BSMeshLODTriShape::LinkObject   bsmeshlodtrishape.cpp:58
namespace f4m_1428bcfb0 {
void BSTriShape_LinkObject();

void BSMeshLODTriShape_LinkObject(void)
{
    BSTriShape_LinkObject();
    return;
}
}   // namespace f4m_1428bcfb0

// @f4 0x1428bcfb0
// BSMeshLODTriShape::RegisterStreamables   bsmeshlodtrishape.cpp:63
namespace f4m_1428bcfc0 {
void BSTriShape_RegisterStreamables();

void BSMeshLODTriShape_RegisterStreamables(void)
{
    BSTriShape_RegisterStreamables();
    return;
}
}   // namespace f4m_1428bcfc0

// @f4 0x1428bcfc0
// BSMeshLODTriShape::SaveBinary   bsmeshlodtrishape.cpp:68
namespace f4m_1428bcfd0 {
struct SaveStream
{
    virtual void Open();
    virtual void Close();
    virtual void Flush();
    virtual void Seek();
    virtual void GetPosition();
    virtual void Read();
    virtual size_t Write(const void* source, size_t size);

    size_t bytesWritten;

    void WriteField(const void* source, size_t size)
    {
        bytesWritten += Write(source, size);
    }
};

struct SaveContext
{
    uint8_t serializationState[0x3a0];
    SaveStream* stream;
};

struct Position
{
    float x, y, z;
};

struct SpatialRecord
{
    uint8_t baseRecord[0x170];
    Position position;
};

void BSTriShape_SaveBinary(SpatialRecord* record, SaveContext* context);

void BSMeshLODTriShape_SaveBinary(SpatialRecord* record, SaveContext* context)
{
    BSTriShape_SaveBinary(record, context);
    context->stream->WriteField(&record->position, sizeof(record->position));
}
}   // namespace f4m_1428bcfd0

// @f4 0x1428bd010
// BSMeshLODTriShape::IsEqual   bsmeshlodtrishape.cpp:75
namespace f4m_1428bd020 {
void BSTriShape_IsEqual();

void BSMeshLODTriShape_IsEqual(void)
{
    BSTriShape_IsEqual();
    return;
}
}   // namespace f4m_1428bd020

// @f4 0x1428bd020
// BSMeshLODTriShape::CreateObject   bsmeshlodtrishape.cpp:48
namespace f4m_1428bd030 {
class NiObject;

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state) throw();

static inline void* HeapAllocate(size_t size, uint32_t alignment) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, alignment, true);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    ~ContextSave() { etMemContextS = old; }
    uint32_t old;
};

struct BSMeshLODTriShapeData {
    void* vftable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    uint64_t flags108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    uint8_t type158;
    uint8_t unk159;
    uint16_t unk15a;
    uint32_t unk15c;
    void* unk160;
    void* unk168;
    uint32_t uiNumPrimitivesA[3];
};

extern const unsigned char DAT_14309bb68[];
void BSTriShape_ctor(void* object) throw();

class BSMeshLODTriShape {
public:
    // src: PC_PDB_2019 0x1428bd030
    static NiObject* CreateObject();
};

NiObject* BSMeshLODTriShape::CreateObject()
{
    ContextSave context(0x3b);
    BSMeshLODTriShapeData* mesh = (BSMeshLODTriShapeData*)HeapAllocate(0x180, 0x10);
    if (mesh != nullptr) {
        BSTriShape_ctor(mesh);
        void** vtableSlot = &mesh->vftable;
        mesh->type158 = 5;
        *vtableSlot = (void*)DAT_14309bb68;
        mesh->flags108 |= 0x1000;
        uint32_t* counts = mesh->uiNumPrimitivesA;
        for (int i = 3; i != 0; --i)
            *counts++ = 0;
        return (NiObject*)mesh;
    }
    return nullptr;
}
}   // namespace f4m_1428bd030

// @f4 0x1428bd100
// BSMeshLODTriShape::BSMeshLODTriShape   bsmeshlodtrishape.cpp:150
namespace f4m_1428bd110 {
extern const void* DAT_14309bb68[];

// BSTriShape -> BSGeometry -> NiAVObject -> NiObjectNET -> NiObject -> NiRefObject (RTTI); only the fields this
// constructor touches are declared.
class BSMeshLODTriShape {
public:
    BSMeshLODTriShape();

    const void* const* vtable;  // 000
};

void BSTriShape_ctor(BSMeshLODTriShape* shape);

// src: RTTI (default constructor: stores the BSMeshLODTriShape vtable after the BSTriShape base constructor)
BSMeshLODTriShape::BSMeshLODTriShape()
{
    BSTriShape_ctor(this);
    uint8_t* object = reinterpret_cast<uint8_t*>(this);
    uint8_t& geometryType = *(object + 0x158);
    geometryType = 5;
    vtable = DAT_14309bb68;
    uint64_t& objectFlags = *reinterpret_cast<uint64_t*>(object + 0x108);
    objectFlags |= 0x1000;
    *reinterpret_cast<void**>(object + 0x170) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x178) = 0;
}
}   // namespace f4m_1428bd110

// @f4 0x1428bd150
// BSMeshLODTriShape::GetStartIndex   bsmeshlodtrishape.cpp:163
namespace f4m_1428bd160 {
class BSMeshLODTriShape {
public:
    unsigned int GetStartIndex(unsigned int aLodLevel) const;

    char pad[0x170];
    unsigned int uiNumPrimitivesA[3];   // 0x170
};

// src: PC_PDB_2019 0x1428bd160
unsigned int BSMeshLODTriShape::GetStartIndex(unsigned int aLodLevel) const
{
    unsigned int start = 0;
    if ((aLodLevel & 0x80) > 0) {
        aLodLevel &= ~0x80;
        for (unsigned int i = 0; i < aLodLevel; ++i)
            start += uiNumPrimitivesA[i];
    }
    return start * 3;
}
}   // namespace f4m_1428bd160

// @f4 0x1428bd1e0
// BSMeshLODTriShape::GetRenderableTris   bsmeshlodtrishape.cpp:233
namespace f4m_1428bd1f0 {
void BSMeshLODTriShape_GetNumPrimitivesAtLodMode();

void BSMeshLODTriShape_GetRenderableTris(void)
{
    BSMeshLODTriShape_GetNumPrimitivesAtLodMode();
    return;
}
}   // namespace f4m_1428bd1f0

// @f4 0x1428bd1f0
// BSMeshLODTriShape::GetRenderable   bsmeshlodtrishape.cpp:244
namespace f4m_1428bd200 {
// A triangle shape whose index buffer holds several levels of detail.  src: RTTI
class BSMeshLODTriShape {
public:
    bool GetRenderable(uint32_t auiLODMode, uint32_t auiFadeLOD, bool abMeshLODFade);
    uint32_t GetNumPrimitivesAtLodMode(uint32_t auiLODMode) const;
};

// Whether the shape has triangles at its level of detail (or at the one it fades to).  src: PC_PDB_2019 0x1428bd200
bool BSMeshLODTriShape::GetRenderable(uint32_t auiLODMode, uint32_t auiFadeLOD, bool abMeshLODFade)
{
    bool bRenderable = GetNumPrimitivesAtLodMode(auiLODMode) != 0;
    if (abMeshLODFade)
        abMeshLODFade = GetNumPrimitivesAtLodMode(auiFadeLOD) != 0;
    return bRenderable || abMeshLODFade;
}
}   // namespace f4m_1428bd200

// @f4 0x1428bd260
// BSMeshLODTriShape::GetNumPrimitivesAtLodMode   bsmeshlodtrishape.cpp:185
namespace f4m_1428bd270 {
class BSMeshLODTriShape {
public:
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;
    unsigned char unk000[0x170];
    unsigned int uiNumPrimitivesA[3];
};

// src: PC_PDB_2019 0x1428bd270
unsigned int BSMeshLODTriShape::GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const
{
    unsigned int count = 0;
    if ((auiLODMode & 0x80u) > 0) {
        count = uiNumPrimitivesA[auiLODMode & ~0x80u];
    } else {
        for (unsigned int i = 0; i < auiLODMode; ++i)
            count += uiNumPrimitivesA[i];
    }
    return count;
}
}   // namespace f4m_1428bd270

// @f4 0x1428bd3c0
// CreateNS_BSMeshLODTriShape::Create   bsmeshlodtrishape.cpp:48
namespace f4m_1428bd3d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSMeshLODTriShape_CreateObject();

void CreateNS_BSMeshLODTriShape_Create(void)
{
    BSMeshLODTriShape_CreateObject();
    return;
}
}   // namespace f4m_1428bd3d0

// @f4 0x1428bd3e0
// BSMeshLODTriShape::`scalar deleting destructor'
namespace f4m_1428bd3f0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct BSMeshLODTriShape;  // src: PDB 1.10.155

void BSTriShape_dtor(BSMeshLODTriShape* self);                   // BSTriShape::~BSTriShape  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool shouldFree); // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);            // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// BSMeshLODTriShape::`scalar deleting destructor' (virtual slot 0)  // src: PDB 1.10.155
BSMeshLODTriShape* BSMeshLODTriShape_scalar_deleting_destructor(BSMeshLODTriShape* self, int flags)
{
    BSTriShape_dtor(self);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, true);
    }
    return self;
}
}   // namespace f4m_1428bd3f0

// @f4 0x1428bd440
// BSMeshLODTriShape::GetRTTI   bsmeshlodtrishape.h:34
namespace f4m_1428bd450 {
class NiRTTI;
class BSMeshLODTriShape;
extern const NiRTTI BSMeshLODTriShape_ms_RTTI;

// src: RTTI identifies the receiver of BSMeshLODTriShape_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSMeshLODTriShape_GetRTTI(const BSMeshLODTriShape*)
{
    return &BSMeshLODTriShape_ms_RTTI;
}
}   // namespace f4m_1428bd450

// @f4 0x142b4f940
// `dynamic initializer for 'BSMeshLODTriShape::ms_RTTI''   bsmeshlodtrishape.cpp:29
namespace f4m_142b4f950 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMeshLODTriShape_ms_RTTI;
extern TypeInfo BSTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMeshLODTriShape type by name.  src: STRING "BSMeshLODTriShape"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSMeshLODTriShape_ms_RTTI, "BSMeshLODTriShape", &BSTriShape_ms_RTTI);
}
}   // namespace f4m_142b4f950
